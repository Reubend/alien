// [Alien pure view (cpp) | 193 fns, 0 structs | 0 effectful]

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
inline std::string al_string_ref(const std::string& s, int64_t idx) {
  const int64_t n = static_cast<int64_t>(s.size()), k = idx < 0 ? idx + n : idx;
  if (k < 0 || k >= n) throw std::out_of_range("al_string_ref");
  return std::string(1, s[static_cast<std::size_t>(k)]);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }

[[nodiscard]] AlVal xal_aval_pat_conds(auto pat, auto sv, auto vmap, auto smap, auto acc);
[[nodiscard]] AlVal xal_aval_pat_binds(auto pat, auto sv, auto vmap, auto smap, auto bnds, auto bvs);
[[nodiscard]] AlVal xal_pat_has_adt_p(auto pat, auto vmap);
[[nodiscard]] AlVal xal_dist_pat_or_alts(auto alts, auto cap, auto acc);
[[nodiscard]] AlVal xal_dist_pat_args(auto args, auto cap);
[[nodiscard]] AlVal xal_cart_cons_pats(auto heads, auto tails, auto cap, auto acc);
[[nodiscard]] AlVal xal_cons_each_tail(auto h, auto tails, auto cap, auto acc);
[[nodiscard]] AlVal xal_wrap_ctor_arg_lists(auto hd, auto arg_lists, auto acc);
[[nodiscard]] AlVal xal_remove_syms(auto syms, auto xs);
[[nodiscard]] AlVal xal_aval_union_preds(auto ms, auto tenv, auto acc);
[[nodiscard]] AlVal xal_aval_type_pred_fn(auto ty, auto tenv);
[[nodiscard]] AlVal xal_emit_expr_primitives(auto hd, auto args, auto nf, auto int_vars, auto tenv, auto bvars);
[[nodiscard]] AlVal xal_emit_expr_call(auto hd, auto args, auto nf, auto int_vars, auto tenv, auto bvars);
[[nodiscard]] AlVal xal_emit_expr(auto expr, auto nf, auto int_vars, auto tenv, auto bvars);
[[nodiscard]] AlVal xal_emit_int_expr(auto expr);
[[nodiscard]] AlVal xal_fmt_params_loop(auto params, auto ty, auto acc);
[[nodiscard]] AlVal xal_type_kind_in(auto ty, auto tp_env, auto smap, auto dmap, auto allow_aval);
[[nodiscard]] AlVal xal_kind_lean_type_inner(auto k, auto top_p);
[[nodiscard]] AlVal xal_kind_lean_type(auto k);
[[nodiscard]] AlVal xal_type_to_lean_inner(auto ty, auto tpset, auto smap, auto dmap, auto top_p);
[[nodiscard]] std::tuple<AlVal, AlVal> xal_decl_decidable_eq_memo(auto tag, auto rec, auto smap, auto dmap, auto depth, auto memo);
[[nodiscard]] std::tuple<AlVal, AlVal> xal_all_decidable_eq_memo(auto ftypes, auto tpset, auto smap, auto dmap, auto depth, auto memo);
[[nodiscard]] AlVal xal_tyexpr_list_has_bool_p(auto tys, auto smap, auto dmap, auto depth);
[[nodiscard]] AlVal xal_variants_have_bool_p(auto vs, auto smap, auto dmap, auto depth);
[[nodiscard]] AlVal xal_kind_decidable_eq_p(auto k, auto smap, auto dmap);
[[nodiscard]] AlVal xal_tparam_ident_clash_p(auto ident, auto tps);
[[nodiscard]] std::tuple<AlVal, AlVal> xal_data_decidable_eq_memo(auto vs, auto tpset, auto smap, auto dmap, auto depth, auto memo);
[[nodiscard]] AlVal xal_data_decidable_eq_p_with(auto vs, auto tpset, auto smap, auto dmap, auto depth);
[[nodiscard]] AlVal xal_safe_const_for_cmp(auto c, auto is_fx);
[[nodiscard]] AlVal xal_vec_known_len_range(auto vexpr, auto vt);
[[nodiscard]] AlVal xal_eq_vlen_neighbors(auto pairs, auto cur, auto acc);

/// Validates `case` clauses, rejecting improper key lists and multiple `else`/`t` defaults.
[[nodiscard]] AlVal xal_valid_case_clauses_p(auto cls, auto seen_def) {
  if (al_is_null(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) &&
      al_truthy(xal_proper_list_p(cl)) &&
      (xal_proper_list_len(cl) >= int64_t{2}))) {
      return nullptr;
    } else {
      const auto k = al_head(cl);
      if (al_eq(k, al_sym("else")) || al_eq(k, true)) {
        if (al_truthy(seen_def)) {
          return nullptr;
        } else {
          return xal_valid_case_clauses_p(al_tail(cls), true);
        }
      } else if (al_is_pair(k) && (!al_truthy(xal_proper_list_p(k)))) {
        return nullptr;
      } else {
        return xal_valid_case_clauses_p(al_tail(cls), seen_def);
      }
    }
  }
}

/// Scans `case` clauses for one keyed by a bare vector literal `#(a ...)`, stopping at the first non-clause.
[[nodiscard]] AlVal xal_case_bare_vec_key_loop(auto cls) {
  if (!al_is_pair(cls)) {
    return nullptr;
  } else if (al_is_pair(al_head(cls)) && al_is_vec(al_head(al_head(cls)))) {
    return true;
  } else {
    return xal_case_bare_vec_key_loop(al_tail(cls));
  }
}

/// Detects a `case` form (given its arguments, scrutinee first) with a bare vector clause key: the compiler reads it as
/// the key list `(__xa_vec_lit a ...)`, which the vector-alternative model would misstate, so extraction fails closed.
[[nodiscard]] AlVal xal_case_bare_vec_key_p(auto args) {
  return al_and(
    al_is_pair(args),
    [&]() -> AlVal {
      return xal_case_bare_vec_key_loop(al_tail(args));
    }
  );
}

/// Runtime `case` key semantics (observed): an atom key is one alternative, a list key is a set of
/// alternatives (each compared with `equal`), nil / () is the empty set (never matches).
/// Collects the alternative datums from a parenthesized `case` key list.
[[nodiscard]] AlVal xal_case_key_list(auto xs, auto acc) {
  if (al_is_pair(xs)) {
    return xal_case_key_list(al_tail(xs), al_cons(al_head(xs), acc));
  } else {
    return al_reverse(acc);
  }
}

/// Normalizes a `case` clause key into its list of `equal`-matched alternatives (empty for `nil`).
[[nodiscard]] AlVal xal_case_key_alts(auto key, auto acc) {
  if (al_is_null(key)) {
    return nullptr;
  } else if (al_is_pair(key)) {
    return xal_case_key_list(key, acc);
  } else {
    return al_list(key);
  }
}

/// Emits nested `aCaseHit __xal_sc [...]` checks for `case` arms, short-circuiting on `else`/`t`.
[[nodiscard]] AlVal xal_emit_case_clauses(auto clauses, auto nf, auto int_vars, auto tenv, auto bvars) {
  if (al_is_null(clauses)) {
    return "AVal.nil";
  } else {
    const auto cl = al_head(clauses);
    const auto key = al_head(cl);
    const auto body = xal_emit_progn(al_tail(cl), nf, int_vars, tenv, bvars);
    if (al_eq(key, al_sym("else")) || al_eq(key, true)) {
      return body;
    } else {
      return al_cat("(if aTruth (aCaseHit __xal_sc [", xal_join(xal_emit_datum_list(xal_case_key_alts(key, nullptr), nullptr), ", "), "])", " then ", body, " else ", xal_emit_case_clauses(al_tail(clauses), nf, int_vars, tenv, bvars), ")");
    }
  }
}

/// Rebuilds a reversed `(list p1 p2 ...)` pattern into nested `(cons p1 (cons p2 nil))` patterns.
[[nodiscard]] AlVal xal_desugar_list_pat_rev(auto rpats, auto acc) {
  if (al_is_null(rpats)) {
    return acc;
  } else {
    return xal_desugar_list_pat_rev(al_tail(rpats), al_list(al_sym("cons"), al_head(rpats), acc));
  }
}

/// Desugars a `match` `(list ...)` pattern into nested `cons` patterns ending in `nil`.
[[nodiscard]] AlVal xal_desugar_list_pat(auto pats) {
  return xal_desugar_list_pat_rev(al_reverse(pats), nullptr);
}

/// Accumulates element-wise `aVecRef` pattern-match conditions across vector/struct/variant fields.
[[nodiscard]] AlVal xal_aval_pat_vec_conds(auto pats, auto sv, auto idx, auto vmap, auto smap, auto acc) {
  if (al_is_null(pats)) {
    return acc;
  } else {
    const auto acc1 = xal_aval_pat_conds(
      al_head(pats),
      al_cat("(aVecRef ", sv, " (AVal.int ", al_str(idx), "))"),
      vmap,
      smap,
      acc
    );
    return xal_aval_pat_vec_conds(al_tail(pats), sv, al_fx_add(idx, int64_t{1}), vmap, smap, acc1);
  }
}

/// Combines a non-empty list of Lean `Option Bool` pattern-condition expressions using `aPatAnd`.
[[nodiscard]] AlVal xal_aval_join_pat_conds(auto conds) {
  return xal_fold_left("aPatAnd", al_tail(conds), al_head(conds));
}

/// Disjunctively combines per-alternative Lean `Option Bool` predicates for an `(or ...)` match pattern.
[[nodiscard]] AlVal xal_aval_or_conds(auto alts, auto sv, auto vmap, auto smap, auto acc) {
  if (al_is_null(alts)) {
    return al_reverse(acc);
  } else {
    const auto cs = al_reverse(xal_aval_pat_conds(al_head(alts), sv, vmap, smap, nullptr));
    const auto cstr = al_if(al_is_null(cs), [&]() { return "(some true)"; }, [&]() { return xal_aval_join_pat_conds(cs); });
    return xal_aval_or_conds(al_tail(alts), sv, vmap, smap, al_cons(cstr, acc));
  }
}

/// Compiles an Alien `match` pattern into Lean `Option Bool` predicates over the scrutinee (`none` means opaque/unmodelled).
[[nodiscard]] AlVal xal_aval_pat_conds(auto pat, auto sv, auto vmap, auto smap, auto acc) {
  if (al_truthy(xal_t18a_pat_p(pat))) {
    return xal_t18a_pat_conds(pat, sv, vmap, smap, acc);
  } else if (al_is_null(pat)) {
    return al_cons(al_cat("(some (decide (", sv, " = AVal.nil)))"), acc);
  } else if (al_eq(pat, true)) {
    return al_cons(al_cat("(some (decide (", sv, " = aTrue)))"), acc);
  } else if (al_is_int(pat) || al_is_str(pat)) {
    return al_cons(al_cat("(some (decide (", sv, " = ", xal_emit_datum(pat), ")))"), acc);
  } else if (al_is_vec(pat)) {
    return al_cons(al_cat("(aPatEq ", sv, " ", xal_emit_datum(pat), ")"), acc);
  } else if (al_is_sym(pat)) {
    if (al_eq(pat, al_sym("_"))) {
      return acc;
    } else if ((!al_is_null(vmap)) && al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat)))) {
      const auto vi = al_get(vmap, pat);
      const auto tag = xal_data_tag(al_at_c<0>(vi), al_at_c<1>(vi));
      const auto c0 = al_cat("(some (aTruth (aVecP ", sv, ")))");
      const auto c1 = al_cat("(some (decide (aVecLen ", sv, " = AVal.int 1)))");
      const auto c2 = al_cat("(aPatDataTag ", sv, " ", xal_lean_str(tag), ")");
      return al_cons(c2, al_cons(c1, al_cons(c0, acc)));
    } else {
      return acc;
    }
  } else if (al_is_pair(pat) && al_truthy(xal_proper_list_p(pat)) && al_is_sym(al_head(pat))) {
    const auto hd = al_head(pat);
    const auto args = al_tail(pat);
    if (al_eq(hd, al_sym("quote")) && (xal_proper_list_len(args) == int64_t{1})) {
      return al_cons(al_cat("(aPatEq ", sv, " ", xal_emit_datum(al_head(args)), ")"), acc);
    } else if (al_eq(hd, al_sym("__xa_vec_lit"))) {
      return al_cons(al_cat("(aPatEq ", sv, " ", xal_emit_datum(pat), ")"), acc);
    } else if (al_eq(hd, al_sym("or"))) {
      if (al_is_null(args)) {
        return al_cons("(some false)", acc);
      } else {
        const auto aconds = xal_aval_or_conds(args, sv, vmap, smap, nullptr);
        return al_cons(xal_fold_left("aPatOr", al_tail(aconds), al_head(aconds)), acc);
      }
    } else if (al_eq(hd, al_sym("list"))) {
      return xal_aval_pat_conds(xal_desugar_list_pat(args), sv, vmap, smap, acc);
    } else if (al_eq(hd, al_sym("cons")) && (xal_proper_list_len(args) == int64_t{2})) {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_cat("(some (aTruth (aPairp ", sv, ")))"), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xal_aval_pat_conds(
        al_nth(int64_t{0}, args),
        al_cat("(aCar ", sv, ")"),
        vmap,
        smap,
        _x_th_2
      );
      return xal_aval_pat_conds(
        al_nth(int64_t{1}, args),
        al_cat("(aCdr ", sv, ")"),
        vmap,
        smap,
        _x_th_3
      );
    } else if (al_eq(hd, al_sym("vec"))) {
      const auto k = xal_proper_list_len(args);
      const auto acc1 = al_cons(al_cat("(some (decide (aVecLen ", sv, " = AVal.int ", al_str(k), ")))"), al_cons(al_cat("(some (aTruth (aVecP ", sv, ")))"), acc));
      return xal_aval_pat_vec_conds(args, sv, int64_t{0}, vmap, smap, acc1);
    } else if ((!al_is_null(vmap)) && al_has(vmap, hd)) {
      const auto vi = al_get(vmap, hd);
      const auto k = xal_proper_list_len(al_at_c<2>(vi));
      if (!(xal_proper_list_len(args) == k)) {
        return al_cons("(some false)", acc);
      } else {
        const auto tag = xal_data_tag(al_at_c<0>(vi), al_at_c<1>(vi));
        const auto c0 = al_cat("(some (aTruth (aVecP ", sv, ")))");
        const auto c1 = al_cat("(some (decide (aVecLen ", sv, " = AVal.int ", al_str(al_fx_add(k, int64_t{1})), ")))");
        const auto c2 = al_cat("(aPatDataTag ", sv, " ", xal_lean_str(tag), ")");
        return xal_aval_pat_vec_conds(
          args,
          sv,
          int64_t{1},
          vmap,
          smap,
          al_cons(c2, al_cons(c1, al_cons(c0, acc)))
        );
      }
    } else if ((!al_is_null(smap)) && al_has(smap, hd)) {
      const auto sr = al_get(smap, hd);
      const auto k = xal_proper_list_len(al_at_c<1>(sr));
      if (!(xal_proper_list_len(args) == k)) {
        return al_cons("(some false)", acc);
      } else {
        const auto gpred = xal_struct_guard_pred(hd, sr);
        const auto c0 = al_cat("(some (", gpred, " ", sv, "))");
        return xal_aval_pat_vec_conds(args, sv, int64_t{1}, vmap, smap, al_cons(c0, acc));
      }
    } else {
      return al_cons("(some false)", acc);
    }
  } else {
    return al_cons("(some false)", acc);
  }
}

/// Accumulates `aVecRef` field bindings for sub-patterns of a vector, struct, or data-variant pattern.
[[nodiscard]] AlVal xal_aval_pat_vec_binds(auto pats, auto sv, auto idx, auto vmap, auto smap, auto bnds, auto bvs) {
  if (al_is_null(pats)) {
    return al_cons(bnds, bvs);
  } else {
    const auto res = xal_aval_pat_binds(
      al_head(pats),
      al_cat("(aVecRef ", sv, " (AVal.int ", al_str(idx), "))"),
      vmap,
      smap,
      bnds,
      bvs
    );
    return xal_aval_pat_vec_binds(
      al_tail(pats),
      sv,
      al_fx_add(idx, int64_t{1}),
      vmap,
      smap,
      al_head(res),
      al_tail(res)
    );
  }
}

/// Extracts Lean `(var . scrutinee-projection)` bindings introduced by a `match` pattern (an `else` left after
/// `xal-mnorm-pat` binds like any variable).
[[nodiscard]] AlVal xal_aval_pat_binds(auto pat, auto sv, auto vmap, auto smap, auto bnds, auto bvs) {
  if (al_truthy(xal_t18a_pat_p(pat))) {
    return xal_t18a_pat_binds(pat, sv, vmap, smap, bnds, bvs);
  } else if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return al_cons(bnds, bvs);
  } else if (al_is_sym(pat)) {
    if (al_eq(pat, al_sym("_")) ||
      ((!al_is_null(vmap)) && al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat))))) {
      return al_cons(bnds, bvs);
    } else {
      return al_cons(al_cons(al_cons(xal_lean_var(pat), sv), bnds), al_cons(pat, bvs));
    }
  } else if (al_is_pair(pat) && al_truthy(xal_proper_list_p(pat)) && al_is_sym(al_head(pat))) {
    const auto hd = al_head(pat);
    const auto args = al_tail(pat);
    if (al_eq(hd, al_sym("quote"))) {
      return al_cons(bnds, bvs);
    } else if (al_eq(hd, al_sym("list"))) {
      return xal_aval_pat_binds(xal_desugar_list_pat(args), sv, vmap, smap, bnds, bvs);
    } else if (al_eq(hd, al_sym("cons")) && (xal_proper_list_len(args) == int64_t{2})) {
      const auto r1 = xal_aval_pat_binds(
        al_nth(int64_t{0}, args),
        al_cat("(aCar ", sv, ")"),
        vmap,
        smap,
        bnds,
        bvs
      );
      return xal_aval_pat_binds(
        al_nth(int64_t{1}, args),
        al_cat("(aCdr ", sv, ")"),
        vmap,
        smap,
        al_head(r1),
        al_tail(r1)
      );
    } else if (al_eq(hd, al_sym("vec"))) {
      return xal_aval_pat_vec_binds(args, sv, int64_t{0}, vmap, smap, bnds, bvs);
    } else if (((!al_is_null(vmap)) && al_has(vmap, hd)) || ((!al_is_null(smap)) && al_has(smap, hd))) {
      return xal_aval_pat_vec_binds(args, sv, int64_t{1}, vmap, smap, bnds, bvs);
    } else {
      return al_cons(bnds, bvs);
    }
  } else {
    return al_cons(bnds, bvs);
  }
}

/// Wraps an emitted match arm body in nested Lean `let` bindings for all pattern variables.
[[nodiscard]] AlVal xal_aval_wrap_binds_rev(auto rbnds, auto bstr) {
  if (al_is_null(rbnds)) {
    return bstr;
  } else {
    const auto b = al_head(rbnds);
    return xal_aval_wrap_binds_rev(
      al_tail(rbnds),
      al_cat("(let ", al_head(b), " := ", al_tail(b), "; ", bstr, ")")
    );
  }
}

/// Reports whether any sub-pattern in an `(or ...)` list matches a declared `data` ADT constructor.
[[nodiscard]] AlVal xal_pat_list_has_adt_p(auto pats, auto vmap) {
  if (al_is_null(pats)) {
    return nullptr;
  } else if (al_truthy(xal_pat_has_adt_p(al_head(pats), vmap))) {
    return true;
  } else {
    return xal_pat_list_has_adt_p(al_tail(pats), vmap);
  }
}

/// Checks whether a single pattern references a `data` variant constructor (including inside `or`).
[[nodiscard]] AlVal xal_pat_has_adt_p(auto pat, auto vmap) {
  if (al_is_sym(pat) &&
    (!(al_eq(pat, true))) &&
    (!(al_eq(pat, al_sym("else")))) &&
    (!(al_eq(pat, al_sym("_")))) &&
    al_has(vmap, pat)) {
    return true;
  } else if (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    al_truthy(xaln_tag_p(pat, al_sym("or"))) &&
    al_truthy(xal_proper_list_p(pat))) {
    return xal_pat_list_has_adt_p(al_tail(pat), vmap);
  } else if (al_is_pair(pat) && al_is_sym(al_head(pat)) && al_has(vmap, al_head(pat))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Detects ADT matches so a bare `t` arm acts as a wildcard fallback matching compiler semantics.
[[nodiscard]] AlVal xal_match_has_adt_p(auto clauses, auto vmap) {
  if (al_is_null(clauses) || al_is_null(vmap)) {
    return nullptr;
  } else {
    const auto cl = al_head(clauses);
    if (!al_is_pair(cl)) {
      return xal_match_has_adt_p(al_tail(clauses), vmap);
    } else if (al_truthy(xal_pat_has_adt_p(al_head(cl), vmap))) {
      return true;
    } else {
      return xal_match_has_adt_p(al_tail(clauses), vmap);
    }
  }
}

/// Recognizes a bare `t` alternative of an `(or ...)` pattern: a literal `t`, never an ADT wildcard (an `else`
/// alternative is an ordinary binder).
[[nodiscard]] AlVal xal_pat_or_lit_t_p(auto pat) {
  return al_eq(pat, true);
}

/// Tags each match clause with whether it originated from an expanded `(or ...)` pattern.
[[nodiscard]] AlVal xal_tag_match_clauses(auto clauses, auto from_or, auto acc) {
  if (al_is_null(clauses)) {
    return al_reverse(acc);
  } else {
    return xal_tag_match_clauses(
      al_tail(clauses),
      from_or,
      al_cons(std::vector<AlVal>{al_head(clauses), from_or}, acc)
    );
  }
}

/// Expands an `(or p1 p2 ...)` arm into individual tagged clauses so `t`/`else` inside `or` stays literal.
[[nodiscard]] AlVal xal_match_expand_or_tagged_rev(auto ralts, auto rest_cl, auto rest) {
  if (al_is_null(ralts)) {
    return rest;
  } else {
    return xal_match_expand_or_tagged_rev(
      al_tail(ralts),
      rest_cl,
      al_cons(std::vector<AlVal>{al_cons(al_head(ralts), rest_cl), true}, rest)
    );
  }
}

/// Expands reversed `(or ...)` pattern alternatives into separate clauses sharing the same guard and body.
[[nodiscard]] AlVal xal_match_expand_or_clauses_rev(auto ralts, auto rest_cl, auto rest) {
  if (al_is_null(ralts)) {
    return rest;
  } else {
    return xal_match_expand_or_clauses_rev(
      al_tail(ralts),
      rest_cl,
      al_cons(al_cons(al_head(ralts), rest_cl), rest)
    );
  }
}

/// Flattens nested top-level `(or ...)` alternatives in order, as the runtime does: `(or (or a b) c)` = `(or a b c)`.
[[nodiscard]] AlVal xal_or_pat_flat_alts(auto pats, auto acc) {
  if (al_is_null(pats)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(pats)) &&
    al_truthy(xal_proper_list_p(al_head(pats))) &&
    al_truthy(xaln_tag_p(al_head(pats), al_sym("or")))) {
    return xal_or_pat_flat_alts(
      al_tail(pats),
      xal_rev_append(xal_or_pat_flat_alts(al_tail(al_head(pats)), nullptr), acc)
    );
  } else {
    return xal_or_pat_flat_alts(al_tail(pats), al_cons(al_head(pats), acc));
  }
}

/// One masked 32-bit FNV-1a mixing step; the mask keeps every intermediate inside the 61-bit fixnum range.
[[nodiscard]] AlVal xal_digest_step(auto h, auto b, auto p) {
  return (al_fx_mul((h ^ b), p) & int64_t{4294967295LL});
}

/// Folds every byte of `s` into four independent 32-bit lanes (distinct primes) so unrelated emitted text
/// practically never shares a digest.
[[nodiscard]] AlVal xal_digest_bytes(auto s, auto i, auto n, auto h0, auto h1, auto h2, auto h3) {
  if (i >= n) {
    return std::vector<AlVal>{h0, h1, h2, h3};
  } else {
    const auto b = al_at(s, i);
    return xal_digest_bytes(
      s,
      al_fx_add(i, int64_t{1}),
      n,
      xal_digest_step(h0, b, int64_t{16777619}),
      xal_digest_step(h1, b, int64_t{16777639}),
      xal_digest_step(h2, b, int64_t{16777213}),
      xal_digest_step(h3, b, int64_t{16777259})
    );
  }
}

/// Digests one match arm's condition, body and fallthrough text into a short decimal tag; the three byte lengths
/// are carried in the tag so no other fragment triple can re-associate into the same digest input.
[[nodiscard]] AlVal xal_arm_digest(auto cstr, auto bstr, auto rstr) {
  const auto h0 = xal_digest_bytes(
    cstr,
    int64_t{0},
    al_len(cstr),
    int64_t{2166136261LL},
    int64_t{2166136287LL},
    int64_t{2166136243LL},
    int64_t{2166136301LL}
  );
  const auto h1 = xal_digest_bytes(
    bstr,
    int64_t{0},
    al_len(bstr),
    al_at_c<0>(h0),
    al_at_c<1>(h0),
    al_at_c<2>(h0),
    al_at_c<3>(h0)
  );
  const auto h2 = xal_digest_bytes(
    rstr,
    int64_t{0},
    al_len(rstr),
    al_at_c<0>(h1),
    al_at_c<1>(h1),
    al_at_c<2>(h1),
    al_at_c<3>(h1)
  );
  return al_cat(al_str(al_len(cstr)), "-", al_str(al_len(bstr)), "-", al_str(al_len(rstr)), "-", al_str(al_at_c<0>(h2)), "-", al_str(al_at_c<1>(h2)), "-", al_str(al_at_c<2>(h2)), "-", al_str(al_at_c<3>(h2)));
}

/// Builds one Lean `match` arm test: a decided pattern result picks the arm body or the fallthrough outright, while an
/// undecidable (`none`) result keeps BOTH branches live behind the model-dependent `aUnmodelled` marker. Collapsing the
/// `none` case to the marker alone would discard every free variable of the arm body, guard and fallthrough, letting
/// the kernel prove unrelated calls equal. `dstr` is the fallthrough text folded into the digest (the emitted `rstr`
/// may be a thunk call), so arms differing only in body or fallthrough never share one opaque condition.
[[nodiscard]] AlVal xal_match_pat_test_as(auto cstr, auto bstr, auto dstr, auto rstr) {
  return al_cat("(if aTruth (aPatTake ", cstr, " (aUnmodelled \"match:", xal_arm_digest(cstr, bstr, dstr), "\" __xal_m)) then ", bstr, " else ", rstr, ")");
}

/// Emits an arm test whose fallthrough text is also the digested fallthrough.
[[nodiscard]] AlVal xal_match_pat_test(auto cstr, auto bstr, auto rstr) {
  return xal_match_pat_test_as(cstr, bstr, rstr, rstr);
}

/// Lowers the alternatives of a guarded `(or ...)` clause (F2): a failed pattern tries the next alternative, but the
/// guard runs once, for the first matching alternative, and on failure calls `__xal_ofall` (the clauses after the
/// whole `or` clause) exactly like the runtime, instead of retrying the guard on later alternatives.
[[nodiscard]] AlVal xal_emit_or_guard_alts(auto alts, auto guard, auto body, auto nf, auto int_vars, auto tenv, auto bvars) {
  if (al_is_null(alts)) {
    return "__xal_ofall ()";
  } else {
    const auto pat = al_head(alts);
    const auto vmap = xal_tenv_vmap(tenv);
    const auto smap = xal_tenv_smap(tenv);
    const auto is_wild = al_eq(pat, al_sym("_"));
    const auto conds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xal_aval_pat_conds(pat, "__xal_m", vmap, smap, nullptr)); });
    const auto bres = al_if(al_truthy(is_wild), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xal_aval_pat_binds(pat, "__xal_m", vmap, smap, nullptr, nullptr); });
    const auto new_bvs = xal_append_fast(al_tail(bres), bvars);
    const auto iv2 = xal_remove_syms(al_tail(bres), int_vars);
    const auto arm = xal_aval_wrap_binds_rev(
      al_head(bres),
      al_cat("(if aTruth ", xal_emit_expr(guard, nf, iv2, tenv, new_bvs), " then ", xal_emit_progn(body, nf, iv2, tenv, new_bvs), " else __xal_ofall ())")
    );
    if (al_is_null(conds)) {
      return arm;
    } else {
      const auto cstr = xal_aval_join_pat_conds(conds);
      const auto rstr = xal_emit_or_guard_alts(al_tail(alts), guard, body, nf, int_vars, tenv, bvars);
      return xal_match_pat_test(cstr, arm, rstr);
    }
  }
}

/// Distributes nested `(or ...)` patterns inside constructor arguments into flat alternatives (bounded by `cap`).
[[nodiscard]] AlVal xal_dist_pat_or(auto pat, auto cap) {
  if (cap <= int64_t{0}) {
    return al_list(pat);
  } else if (al_is_pair(pat) && al_truthy(xal_proper_list_p(pat)) && al_eq(al_head(pat), al_sym("or"))) {
    return xal_dist_pat_or_alts(al_tail(pat), cap, nullptr);
  } else if (al_is_pair(pat) &&
    al_truthy(xal_proper_list_p(pat)) &&
    al_is_sym(al_head(pat)) &&
    (!(al_eq(al_head(pat), al_sym("quote")))) &&
    (!(al_eq(al_head(pat), al_sym("__xa_vec_lit"))))) {
    const auto arg_lists = xal_dist_pat_args(al_tail(pat), cap);
    return xal_wrap_ctor_arg_lists(al_head(pat), arg_lists, nullptr);
  } else {
    return al_list(pat);
  }
}

/// Flattens alternatives of an `(or ...)` pattern during nested-`or` distribution.
[[nodiscard]] AlVal xal_dist_pat_or_alts(auto alts, auto cap, auto acc) {
  if (al_is_null(alts) || (cap <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    const auto xs = xal_dist_pat_or(al_head(alts), cap);
    const auto n = xal_proper_list_len(xs);
    return xal_dist_pat_or_alts(al_tail(alts), al_fx_sub(cap, n), xal_rev_append(xs, acc));
  }
}

/// Cartesian-expands constructor argument lists containing nested `(or ...)` patterns up to `cap`.
[[nodiscard]] AlVal xal_dist_pat_args(auto args, auto cap) {
  if (al_is_null(args)) {
    return al_list(nullptr);
  } else {
    const auto heads = xal_dist_pat_or(al_head(args), cap);
    const auto tails = xal_dist_pat_args(al_tail(args), cap);
    return xal_cart_cons_pats(heads, tails, cap, nullptr);
  }
}

/// Prepends each head pattern onto every tail pattern list up to `cap` total rows.
[[nodiscard]] AlVal xal_cart_cons_pats(auto heads, auto tails, auto cap, auto acc) {
  if (al_is_null(heads) || (cap <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    const auto row = xal_cons_each_tail(al_head(heads), tails, cap, nullptr);
    const auto n = xal_proper_list_len(row);
    return xal_cart_cons_pats(al_tail(heads), tails, al_fx_sub(cap, n), xal_rev_append(row, acc));
  }
}

/// Prepends one head pattern onto each tail list up to `cap` entries.
[[nodiscard]] AlVal xal_cons_each_tail(auto h, auto tails, auto cap, auto acc) {
  if (al_is_null(tails) || (cap <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    return xal_cons_each_tail(
      h,
      al_tail(tails),
      al_fx_sub(cap, int64_t{1}),
      al_cons(al_cons(h, al_head(tails)), acc)
    );
  }
}

/// Wraps each distributed constructor argument list back with its constructor head symbol.
[[nodiscard]] AlVal xal_wrap_ctor_arg_lists(auto hd, auto arg_lists, auto acc) {
  if (al_is_null(arg_lists)) {
    return al_reverse(acc);
  } else {
    return xal_wrap_ctor_arg_lists(
      hd,
      al_tail(arg_lists),
      al_cons(al_cons(hd, al_head(arg_lists)), acc)
    );
  }
}

/// Computes an O(arm)-time Merkle-chained arm digest committing to `cstr`, `bstr`, `rem-len`, and the
/// 128-bit running digest `rh` of the entire remaining fallthrough chain.
// local
[[nodiscard]] std::string xal_arm_digest_merkle(std::string cstr, std::string bstr, int64_t rem_len, auto rh) {
  const auto rsig = al_cat(al_str(rem_len), "-", al_str(al_at_c<0>(rh)), "-", al_str(al_at_c<1>(rh)), "-", al_str(al_at_c<2>(rh)), "-", al_str(al_at_c<3>(rh)));
  const auto h0 = xal_digest_bytes(
    cstr,
    int64_t{0},
    al_len(cstr),
    int64_t{2166136261LL},
    int64_t{2166136287LL},
    int64_t{2166136243LL},
    int64_t{2166136301LL}
  );
  const auto h1 = xal_digest_bytes(
    bstr,
    int64_t{0},
    al_len(bstr),
    al_at_c<0>(h0),
    al_at_c<1>(h0),
    al_at_c<2>(h0),
    al_at_c<3>(h0)
  );
  const auto h2 = xal_digest_bytes(
    rsig,
    int64_t{0},
    al_len(rsig),
    al_at_c<0>(h1),
    al_at_c<1>(h1),
    al_at_c<2>(h1),
    al_at_c<3>(h1)
  );
  return al_cat(al_str(al_len(cstr)), "-", al_str(al_len(bstr)), "-", al_str(rem_len), "-", al_str(al_at_c<0>(h2)), "-", al_str(al_at_c<1>(h2)), "-", al_str(al_at_c<2>(h2)), "-", al_str(al_at_c<3>(h2)));
}

/// Tail-recursively folds <= 64 collected match frames with exact full-fallthrough FNV-1a arm digests.
// local
[[nodiscard]] std::string xal_emit_match_fold_exact(auto frames, std::string acc) {
  if (al_is_null(frames)) {
    return acc;
  } else {
    const auto fr = al_head(frames);
    const auto kind = al_at_c<0>(fr);
    const auto a = al_at_c<1>(fr);
    const auto b = al_at_c<2>(fr);
    const auto nxt = [&]() -> AlVal {
      if (al_eq(kind, al_sym("plain"))) {
        return xal_match_pat_test(a, b, acc);
      } else if (al_eq(kind, al_sym("or-guard"))) {
        return al_cat("(let __xal_ofall := fun (_ : Unit) => ", acc, "; ", a, ")");
      } else if (al_is_null(a)) {
        return al_cat("(let __xal_fall := fun (_ : Unit) => ", acc, "; ", b, ")");
      } else {
        return al_cat("(let __xal_fall := fun (_ : Unit) => ", acc, "; ", xal_match_pat_test_as(a, b, acc, "__xal_fall ()"), ")");
      }
    }();
    return xal_emit_match_fold_exact(al_tail(frames), nxt);
  }
}

/// Tail-recursively folds > 64 collected match frames in O(N) time using Merkle-chained digests and one `bytes-concat`.
// local
[[nodiscard]] std::string xal_emit_match_fold_fast(auto frames, std::string base, int64_t rem_len, auto rh, auto pfxs, auto rev_sfxs) {
  if (al_is_null(frames)) {
    return al_bytes_concat(xal_rev_append(al_reverse(pfxs), al_cons(base, al_reverse(rev_sfxs))));
  } else {
    const auto fr = al_head(frames);
    const auto kind = al_at_c<0>(fr);
    const auto a = al_at_c<1>(fr);
    const auto b = al_at_c<2>(fr);
    const auto ps = [&]() -> AlVal {
      if (al_eq(kind, al_sym("plain"))) {
        const auto tag = xal_arm_digest_merkle(a, b, rem_len, rh);
        return al_cons(al_cat("(if aTruth (aPatTake ", a, " (aUnmodelled \"match:", tag, "\" __xal_m)) then ", b, " else "), ")");
      } else if (al_eq(kind, al_sym("or-guard"))) {
        return al_cons("(let __xal_ofall := fun (_ : Unit) => ", al_cat("; ", a, ")"));
      } else if (al_is_null(a)) {
        return al_cons("(let __xal_fall := fun (_ : Unit) => ", al_cat("; ", b, ")"));
      } else {
        const auto tag = xal_arm_digest_merkle(a, b, rem_len, rh);
        return al_cons("(let __xal_fall := fun (_ : Unit) => ", al_cat("; (if aTruth (aPatTake ", a, " (aUnmodelled \"match:", tag, "\" __xal_m)) then ", b, " else __xal_fall ()))"));
      }
    }();
    const auto pfx = al_head(ps);
    const auto sfx = al_tail(ps);
    const auto nlen = al_fx_add(rem_len, al_fx_add(al_len(pfx), al_len(sfx)));
    const auto h1 = xal_digest_bytes(
      pfx,
      int64_t{0},
      al_len(pfx),
      al_at_c<0>(rh),
      al_at_c<1>(rh),
      al_at_c<2>(rh),
      al_at_c<3>(rh)
    );
    const auto h2 = xal_digest_bytes(
      sfx,
      int64_t{0},
      al_len(sfx),
      al_at_c<0>(h1),
      al_at_c<1>(h1),
      al_at_c<2>(h1),
      al_at_c<3>(h1)
    );
    return xal_emit_match_fold_fast(
      al_tail(frames),
      base,
      nlen,
      h2,
      al_cons(pfx, pfxs),
      al_cons(sfx, rev_sfxs)
    );
  }
}

/// Selects exact FNV-1a folding for <= 64 arms and O(N) Merkle-chained folding for wide matches.
// local
[[nodiscard]] std::string xal_emit_match_finish(auto frames, int64_t n_fr, std::string base) {
  if (n_fr <= int64_t{64}) {
    return xal_emit_match_fold_exact(frames, base);
  } else {
    const auto bh = xal_digest_bytes(
      base,
      int64_t{0},
      al_len(base),
      int64_t{2166136261LL},
      int64_t{2166136287LL},
      int64_t{2166136243LL},
      int64_t{2166136301LL}
    );
    return xal_emit_match_fold_fast(frames, base, al_len(base), bh, nullptr, nullptr);
  }
}

/// Tail-recursively collects compiled match arm frames in O(1) stack before folding onto the fallthrough base.
// local
[[nodiscard]] std::string xal_emit_match_collect(auto clauses, auto nf, auto int_vars, auto tenv, auto bvars, auto is_adt, int64_t n_fr, auto frames) {
  if (al_is_null(clauses)) {
    return xal_emit_match_finish(frames, n_fr, "AVal.nil");
  } else {
    const auto item = al_head(clauses);
    const auto cl = al_if(al_is_vec(item), [&]() { return al_at_c<0>(item); }, [&]() { return item; });
    const auto from_or = al_if(al_is_vec(item), [&]() { return al_at_c<1>(item); }, [&]() { return nullptr; });
    const auto sr = xal_split_match_clause(cl);
    if (al_is_null(al_at_c<0>(sr))) {
      return xal_emit_match_collect(
        al_tail(clauses),
        nf,
        int_vars,
        tenv,
        bvars,
        is_adt,
        n_fr,
        frames
      );
    } else if (al_truthy(xal_t18a_clause_p(sr))) {
      if (al_eq(al_at_c<1>(sr), al_sym("__xt18a_end"))) {
        return xal_emit_match_finish(frames, n_fr, "(AVal.err \"Match failure\")");
      } else {
        const auto pr = xal_t18a_prep_clause(sr, nf, int_vars, tenv, bvars);
        return xal_emit_match_collect(
          al_tail(clauses),
          nf,
          int_vars,
          tenv,
          bvars,
          is_adt,
          al_fx_add(n_fr, int64_t{1}),
          al_cons(std::vector<AlVal>{al_sym("guard"), al_head(pr), al_tail(pr)}, frames)
        );
      }
    } else {
      const auto pat = al_at_c<1>(sr);
      const auto hasg = al_at_c<2>(sr);
      const auto guard = al_at_c<3>(sr);
      const auto body0 = al_at_c<4>(sr);
      const auto body = al_if(al_is_null(body0), [&]() { return al_list(nullptr); }, [&]() { return body0; });
      const auto top_or = al_and(
        al_is_pair(pat),
        [&]() -> AlVal {
          return al_and(xal_proper_list_p(pat), [&]() -> AlVal { return xaln_tag_p(pat, al_sym("or")); });
        }
      );
      const auto nested_or = al_and((!al_truthy(top_or)), [&]() -> AlVal { return xal_pat_has_or_p(pat); });
      if (al_truthy(top_or) || al_truthy(nested_or)) {
        const auto alts = al_if(al_truthy(top_or), [&]() { return al_tail(pat); }, [&]() { return xal_dist_pat_or(pat, int64_t{64}); });
        if (al_is_null(alts)) {
          return xal_emit_match_collect(
            al_tail(clauses),
            nf,
            int_vars,
            tenv,
            bvars,
            is_adt,
            n_fr,
            frames
          );
        } else if (al_truthy(hasg)) {
          const auto ob = xal_emit_or_guard_alts(
            xal_or_pat_flat_alts(alts, nullptr),
            guard,
            body,
            nf,
            int_vars,
            tenv,
            bvars
          );
          return xal_emit_match_collect(
            al_tail(clauses),
            nf,
            int_vars,
            tenv,
            bvars,
            is_adt,
            al_fx_add(n_fr, int64_t{1}),
            al_cons(std::vector<AlVal>{al_sym("or-guard"), ob, ""}, frames)
          );
        } else {
          return xal_emit_match_collect(
            xal_match_expand_or_tagged_rev(al_reverse(alts), al_tail(cl), al_tail(clauses)),
            nf,
            int_vars,
            tenv,
            bvars,
            is_adt,
            n_fr,
            frames
          );
        }
      } else {
        const auto vmap = xal_tenv_vmap(tenv);
        const auto smap = xal_tenv_smap(tenv);
        const auto is_wild = al_or(
          al_eq(pat, al_sym("_")),
          [&]() -> AlVal {
            return al_and(
              (!al_truthy(from_or)),
              [&]() -> AlVal {
                return al_and(al_eq(pat, true), [&]() -> AlVal { return is_adt; });
              }
            );
          }
        );
        const auto conds = al_if(al_truthy(is_wild), [&]() { return nullptr; }, [&]() { return al_reverse(xal_aval_pat_conds(pat, "__xal_m", vmap, smap, nullptr)); });
        const auto bres = al_if(al_truthy(is_wild), [&]() { return al_cons(nullptr, nullptr); }, [&]() { return xal_aval_pat_binds(pat, "__xal_m", vmap, smap, nullptr, nullptr); });
        const auto rbnds = al_head(bres);
        const auto new_bvs = xal_append_fast(al_tail(bres), bvars);
        const auto iv2 = xal_remove_syms(al_tail(bres), int_vars);
        const auto raw_bstr = xal_emit_progn(body, nf, iv2, tenv, new_bvs);
        if (al_truthy(hasg)) {
          const auto gstr = xal_emit_expr(guard, nf, iv2, tenv, new_bvs);
          const auto gbody = xal_aval_wrap_binds_rev(
            rbnds,
            al_cat("(if aTruth ", gstr, " then ", raw_bstr, " else __xal_fall ())")
          );
          const auto cstr = al_if(al_is_null(conds), [&]() { return nullptr; }, [&]() { return xal_aval_join_pat_conds(conds); });
          return xal_emit_match_collect(
            al_tail(clauses),
            nf,
            int_vars,
            tenv,
            bvars,
            is_adt,
            al_fx_add(n_fr, int64_t{1}),
            al_cons(std::vector<AlVal>{al_sym("guard"), cstr, gbody}, frames)
          );
        } else {
          const auto bstr = xal_aval_wrap_binds_rev(rbnds, raw_bstr);
          if (al_is_null(conds)) {
            return xal_emit_match_finish(frames, n_fr, bstr);
          } else {
            return xal_emit_match_collect(
              al_tail(clauses),
              nf,
              int_vars,
              tenv,
              bvars,
              is_adt,
              al_fx_add(n_fr, int64_t{1}),
              al_cons(std::vector<AlVal>{al_sym("plain"), xal_aval_join_pat_conds(conds), bstr}, frames)
            );
          }
        }
      }
    }
  }
}

/// Compiles `match` clauses (including `:when` guards and `or` patterns) into Lean conditionals with fallthrough thunks.
[[nodiscard]] AlVal xal_emit_match_clauses(auto clauses, auto nf, auto int_vars, auto tenv, auto bvars, auto is_adt) {
  return xal_emit_match_collect(clauses, nf, int_vars, tenv, bvars, is_adt, int64_t{0}, nullptr);
}

/// Translates a `match` form into Lean, propagating `AVal.err` scrutinees before testing pattern arms.
[[nodiscard]] AlVal xal_emit_match(auto scrut, auto clauses, auto nf, auto int_vars, auto tenv, auto bvars) {
  const auto is_adt = xal_match_has_adt_p(clauses, xal_tenv_vmap(tenv));
  return al_cat("(let __xal_m := ", xal_emit_expr(scrut, nf, int_vars, tenv, bvars), "; if aIsErr __xal_m then __xal_m else ", xal_emit_match_clauses(
    xal_tag_match_clauses(clauses, nullptr, nullptr),
    nf,
    int_vars,
    tenv,
    bvars,
    is_adt
  ), ")");
}

/// Removes every occurrence of a shadowed symbol from a variable list (such as `int-vars`).
[[nodiscard]] AlVal xal_remove_sym(auto sym, auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xal_remove_sym(
      sym,
      al_tail(xs),
      al_if(al_truthy(xaln_tag_p(xs, sym)), [&]() { return acc; }, [&]() { return al_cons(al_head(xs), acc); })
    );
  }
}

/// Removes a list of newly bound symbols from an outer variable list to preserve lexical shadowing.
[[nodiscard]] AlVal xal_remove_syms(auto syms, auto xs) {
  if (al_is_null(syms) || al_is_null(xs)) {
    return xs;
  } else {
    return xal_remove_syms(al_tail(syms), xal_remove_sym(al_head(syms), xs, nullptr));
  }
}

/// Emits sequential `let*` bindings as nested Lean `let` expressions while tracking shadowed vars.
[[nodiscard]] AlVal xal_emit_let_star(auto binds, auto body, auto nf, auto int_vars, auto tenv, auto bvars) {
  if (al_is_null(binds)) {
    return xal_emit_progn(body, nf, int_vars, tenv, bvars);
  } else {
    const auto b = al_head(binds);
    const auto vsym = xal_let_lhs_sym(al_head(b));
    const auto vname = xal_lean_var(vsym);
    const auto vexpr = xal_emit_expr(al_head(al_tail(b)), nf, int_vars, tenv, bvars);
    const auto iv2 = xal_remove_sym(vsym, int_vars, nullptr);
    return al_cat("(let ", vname, " := ", vexpr, "; ", xal_emit_let_star(al_tail(binds), body, nf, iv2, tenv, al_cons(vsym, bvars)), ")");
  }
}

/// Collects encoded Lean local parameter names for a parallel `let` binding header.
[[nodiscard]] AlVal xal_let_param_names(auto binds, auto acc) {
  if (al_is_null(binds)) {
    return al_reverse(acc);
  } else {
    return xal_let_param_names(
      al_tail(binds),
      al_cons(xal_lean_var(xal_let_lhs_sym(al_head(al_head(binds)))), acc)
    );
  }
}

/// Emits all parallel `let` initializer expressions under the outer lexical environment.
[[nodiscard]] AlVal xal_let_val_exprs(auto binds, auto nf, auto int_vars, auto tenv, auto bvars, auto acc) {
  if (al_is_null(binds)) {
    return al_reverse(acc);
  } else {
    return xal_let_val_exprs(
      al_tail(binds),
      nf,
      int_vars,
      tenv,
      bvars,
      al_cons(xal_emit_expr(al_head(al_tail(al_head(binds))), nf, int_vars, tenv, bvars), acc)
    );
  }
}

/// Translates parallel `let`/`par-let` as an immediately applied Lean lambda so bindings do not see each other.
[[nodiscard]] AlVal xal_emit_let(auto binds, auto body, auto nf, auto int_vars, auto tenv, auto bvars) {
  if (al_is_null(binds)) {
    return xal_emit_progn(body, nf, int_vars, tenv, bvars);
  } else if (al_is_null(al_tail(binds))) {
    return xal_emit_let_star(binds, body, nf, int_vars, tenv, bvars);
  } else {
    const auto pnames = xal_let_param_names(binds, nullptr);
    const auto vexprs = xal_let_val_exprs(binds, nf, int_vars, tenv, bvars, nullptr);
    const auto bns = xal_bind_names(binds, nullptr);
    const auto bvars2 = xal_append_fast(bns, bvars);
    const auto iv2 = xal_remove_syms(bns, int_vars);
    const auto bstr = xal_emit_progn(body, nf, iv2, tenv, bvars2);
    return al_cat("((fun ", xal_join(pnames, " "), " => ", bstr, ") ", xal_join(vexprs, " "), ")");
  }
}

/// Emits `__xal_mvN` temporary `let` bindings for each produced value of a `mv-let`/`bind` form.
[[nodiscard]] AlVal xal_emit_mv_tmp_binds(auto es, auto idx, auto acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    return xal_emit_mv_tmp_binds(
      al_tail(es),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cat("let __xal_mv", al_str(idx), " := ", al_head(es), "; "), acc)
    );
  }
}

/// Runtime semantics (observed): the first variable gets the producer's first value, the remaining
/// variables get the remaining values of a literal (values ...) producer or nil; a producer that is not a
/// (values ...) form yields exactly one value.  Extra values are ignored, missing ones are nil.
[[nodiscard]] AlVal xal_emit_mv_vars(auto vars, auto idx, auto nvals, auto bstr) {
  if (al_is_null(vars)) {
    return bstr;
  } else {
    const auto v = xal_lean_var(al_head(vars));
    return al_cat("(let ", v, " := ", al_if((idx < nvals), [&]() { return al_cat("__xal_mv", al_str(idx)); }, [&]() { return "AVal.nil"; }), "; ", xal_emit_mv_vars(al_tail(vars), al_fx_add(idx, int64_t{1}), nvals, bstr), ")");
  }
}

/// Collects Lean `aIsDataTag` disjunct strings for every variant of an ADT declaration.
[[nodiscard]] AlVal xal_aval_data_tag_preds(auto tname, auto vs, auto acc) {
  if (al_is_null(vs)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(vs);
    const auto tag = xal_data_tag(tname, al_at_c<0>(v));
    return xal_aval_data_tag_preds(
      tname,
      al_tail(vs),
      al_cons(al_cat("aIsDataTag ", xal_lean_str(tag), " __xal_v"), acc)
    );
  }
}

/// Maps one union member type to a total `AVal -> Bool` Lean guard predicate, using model-dependent predicates for unmodeled tags.
[[nodiscard]] AlVal xal_aval_union_member_pred(auto m, auto tenv) {
  const auto smap = xal_tenv_smap(tenv);
  const auto dmap = xal_tenv_dmap(tenv);
  const auto tps = al_if(((!al_is_null(tenv)) && (al_len(tenv) >= int64_t{5})), [&]() { return al_at_c<4>(tenv); }, [&]() { return nullptr; });
  if (al_is_null(m)) {
    return "(fun __xal_v => match __xal_v with | AVal.nil => true | _ => false)";
  } else if (al_is_sym(m)) {
    if ((!al_is_null(tps)) && (!(al_is_null(al_member(m, tps))))) {
      return "(fun _ => true)";
    } else {
      const auto s = xal_unbang_type_str(m);
      if (al_equal(s, "any") || al_equal(s, "val")) {
        return "(fun _ => true)";
      } else if (al_equal(s, "bool") || al_equal(s, "boolean")) {
        return "aIsBoolMember";
      } else if (al_equal(s, "pid")) {
        return "aIsPid";
      } else if (al_equal(s, "fn") ||
        al_equal(s, "function") ||
        al_equal(s, "slice") ||
        al_equal(s, "future")) {
        return al_cat("(aIsUnmodelledTag ", xal_lean_str(s), ")");
      } else {
        const auto p = xal_aval_type_pred_fn(m, tenv);
        if (al_is_null(p)) {
          return "(aIsUnmodelledTag \"unknown\")";
        } else {
          return p;
        }
      }
    }
  } else if (al_is_pair(m) && al_truthy(xal_proper_list_p(m)) && al_is_sym(al_head(m))) {
    const auto args = al_tail(m);
    const auto s = xal_unbang_type_str(al_head(m));
    if (al_equal(s, "pid")) {
      return "aIsPid";
    } else if (al_equal(s, "?")) {
      return al_cat("(aIsOpt ", xal_aval_union_member_pred(al_head(args), tenv), ")");
    } else if (al_equal(s, "or")) {
      return al_cat("(aIsUnion [", xal_join(xal_aval_union_preds(args, tenv, nullptr), ", "), "])");
    } else if (al_equal(s, "fn") ||
      al_equal(s, "function") ||
      al_equal(s, "future") ||
      al_equal(s, "values")) {
      return al_cat("(aIsUnmodelledTag ", xal_lean_str(s), ")");
    } else if (al_equal(s, "struct")) {
      const auto nm = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
      if (al_is_sym(nm) &&
        (((!al_is_null(smap)) && al_has(smap, nm)) || ((!al_is_null(dmap)) && al_has(dmap, nm)))) {
        return xal_aval_union_member_pred(nm, tenv);
      } else {
        return "(aIsUnmodelledTag \"unknown\")";
      }
    } else {
      const auto p = xal_aval_type_pred_fn(m, tenv);
      if (al_is_null(p)) {
        return "(aIsUnmodelledTag \"unknown\")";
      } else {
        return p;
      }
    }
  } else {
    return "(aIsUnmodelledTag \"unknown\")";
  }
}

/// Maps a list of union member types to Lean `AVal -> Bool` predicate expressions for `aIsUnion`.
[[nodiscard]] AlVal xal_aval_union_preds(auto ms, auto tenv, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    return xal_aval_union_preds(
      al_tail(ms),
      tenv,
      al_cons(xal_aval_union_member_pred(al_head(ms), tenv), acc)
    );
  }
}

/// Maps an Alien type expression to its Lean `AVal -> Bool` runtime guard predicate (nil when no runtime check exists).
[[nodiscard]] AlVal xal_aval_type_pred_fn(auto ty, auto tenv) {
  const auto smap = xal_tenv_smap(tenv);
  const auto dmap = xal_tenv_dmap(tenv);
  const auto tps = al_if(((!al_is_null(tenv)) && (al_len(tenv) >= int64_t{5})), [&]() { return al_at_c<4>(tenv); }, [&]() { return nullptr; });
  if (al_is_null(ty)) {
    return nullptr;
  } else if (!al_is_null(xal_t12_symlit_name(ty))) {
    return al_cat("(fun __xal_v => decide (__xal_v = AVal.sym ", xal_lean_str(xal_t12_symlit_name(ty)), "))");
  } else if (al_is_sym(ty)) {
    if ((!al_is_null(tps)) && (!(al_is_null(al_member(ty, tps))))) {
      return nullptr;
    } else {
      const auto s = xal_unbang_type_str(ty);
      if ((al_equal(s, "num") || al_equal(s, "number")) && (!al_is_null(smap)) && al_has(smap, ty)) {
        return xal_struct_guard_pred(ty, al_get(smap, ty));
      } else if ((al_equal(s, "num") || al_equal(s, "number")) && (!al_is_null(dmap)) && al_has(dmap, ty)) {
        const auto disjs = xal_aval_data_tag_preds(ty, al_at_c<1>(al_get(dmap, ty)), nullptr);
        if (al_is_null(disjs)) {
          return "(fun _ => false)";
        } else {
          return al_cat("(fun __xal_v => ", xal_join(disjs, " || "), ")");
        }
      } else if (al_equal(s, "i64") || al_equal(s, "fixnum")) {
        return "aIn61";
      } else if (al_truthy(xal_t15_rec_sym_ok_p(s))) {
        return al_cat("aIsRec_", al_sub(s, int64_t{10}, al_len(s)));
      } else if (al_equal(s, "int") || al_equal(s, "integer")) {
        return "aIsInt";
      } else if (al_equal(s, "num") || al_equal(s, "number")) {
        return "aIsNum";
      } else if (al_equal(s, "f64") || al_equal(s, "float")) {
        return "aIsFloat";
      } else if (al_equal(s, "str") || al_equal(s, "string")) {
        return "aIsStr";
      } else if (al_equal(s, "sym") || al_equal(s, "symbol")) {
        return "aIsSym";
      } else if (al_equal(s, "bool") || al_equal(s, "boolean") || al_equal(s, "any") || al_equal(s, "val")) {
        return nullptr;
      } else if (al_equal(s, "pid")) {
        return "aIsPid";
      } else if (al_equal(s, "pair")) {
        return "aIsPair";
      } else if (al_equal(s, "list")) {
        return "aIsList";
      } else if (al_equal(s, "vec") || al_equal(s, "vector")) {
        return "aIsVec";
      } else if (al_equal(s, "pvec")) {
        return "aIsPvec";
      } else if (al_equal(s, "map")) {
        return "aIsMap";
      } else if (al_equal(s, "i64-vec")) {
        return "aIsI64Vec";
      } else if (al_equal(s, "f64-vec")) {
        return "aIsF64Vec";
      } else if (al_equal(s, "f32-vec")) {
        return "aIsF32Vec";
      } else if (al_equal(s, "i32-vec")) {
        return "aIsI32Vec";
      } else if (al_equal(s, "u8-vec")) {
        return "aIsU8Vec";
      } else if (al_equal(s, "strbuf")) {
        return "aIsStrbuf";
      } else if ((!al_is_null(smap)) && al_has(smap, ty)) {
        return xal_struct_guard_pred(ty, al_get(smap, ty));
      } else if ((!al_is_null(dmap)) && al_has(dmap, ty)) {
        const auto disjs = xal_aval_data_tag_preds(ty, al_at_c<1>(al_get(dmap, ty)), nullptr);
        if (al_is_null(disjs)) {
          return "(fun _ => false)";
        } else {
          return al_cat("(fun __xal_v => ", xal_join(disjs, " || "), ")");
        }
      } else {
        return nullptr;
      }
    }
  } else if (al_is_pair(ty) && al_truthy(xal_proper_list_p(ty)) && al_is_sym(al_head(ty))) {
    const auto hd = al_head(ty);
    const auto args = al_tail(ty);
    const auto s = xal_unbang_type_str(al_head(ty));
    if (al_truthy(xal_t18_ctr_type_p(ty))) {
      return xal_t18_ctr_aval_pred(ty);
    } else if (al_equal(s, "?")) {
      const auto ip = xal_aval_type_pred_fn(al_head(args), tenv);
      if (al_is_null(ip)) {
        return nullptr;
      } else {
        return al_cat("(aIsOpt ", ip, ")");
      }
    } else if (al_equal(s, "pid")) {
      return "aIsPid";
    } else if (al_equal(s, "or")) {
      return al_cat("(aIsUnion [", xal_join(xal_aval_union_preds(args, tenv, nullptr), ", "), "])");
    } else if (al_equal(s, "tuple")) {
      return al_cat("(aIsTuple ", al_str(xal_proper_list_len(args)), ")");
    } else if (al_equal(s, "list")) {
      return "aIsList";
    } else if (al_equal(s, "pair")) {
      return "aIsPair";
    } else if (al_equal(s, "vec")) {
      if ((xal_proper_list_len(args) == int64_t{2}) &&
        al_truthy(xal_vec_len_lit_p(al_head(al_tail(args))))) {
        return al_cat("(aIsVecLen ", al_str(al_head(al_tail(args))), ")");
      } else {
        return "aIsVec";
      }
    } else if (al_equal(s, "vector")) {
      return "aIsVec";
    } else if (al_equal(s, "i64-vec")) {
      if ((xal_proper_list_len(args) == int64_t{1}) && al_truthy(xal_vec_len_lit_p(al_head(args)))) {
        return al_cat("(aIsI64VecLen ", al_str(al_head(args)), ")");
      } else {
        return "aIsI64Vec";
      }
    } else if (al_equal(s, "i32-vec")) {
      if ((xal_proper_list_len(args) == int64_t{1}) && al_truthy(xal_vec_len_lit_p(al_head(args)))) {
        return al_cat("(aIsI32VecLen ", al_str(al_head(args)), ")");
      } else {
        return "aIsI32Vec";
      }
    } else if (al_equal(s, "u8-vec")) {
      if ((xal_proper_list_len(args) == int64_t{1}) && al_truthy(xal_vec_len_lit_p(al_head(args)))) {
        return al_cat("(aIsU8VecLen ", al_str(al_head(args)), ")");
      } else {
        return "aIsU8Vec";
      }
    } else if (al_equal(s, "f64-vec")) {
      if ((xal_proper_list_len(args) == int64_t{1}) && al_truthy(xal_vec_len_lit_p(al_head(args)))) {
        return al_cat("(aIsF64VecLen ", al_str(al_head(args)), ")");
      } else {
        return "aIsF64Vec";
      }
    } else if (al_equal(s, "f32-vec")) {
      if ((xal_proper_list_len(args) == int64_t{1}) && al_truthy(xal_vec_len_lit_p(al_head(args)))) {
        return al_cat("(aIsF32VecLen ", al_str(al_head(args)), ")");
      } else {
        return "aIsF32Vec";
      }
    } else if (al_equal(s, "pvec")) {
      return "aIsPvec";
    } else if (al_equal(s, "map")) {
      return "aIsMap";
    } else if (al_equal(s, "struct")) {
      const auto nm = al_if(al_is_pair(args), [&]() { return al_head(args); }, [&]() { return nullptr; });
      if (al_is_sym(nm) &&
        (((!al_is_null(smap)) && al_has(smap, nm)) || ((!al_is_null(dmap)) && al_has(dmap, nm)))) {
        return xal_aval_type_pred_fn(nm, tenv);
      } else {
        return nullptr;
      }
    } else if ((!al_is_null(smap)) && al_has(smap, hd)) {
      return xal_struct_guard_pred(hd, al_get(smap, hd));
    } else if ((!al_is_null(dmap)) && al_has(dmap, hd)) {
      const auto disjs = xal_aval_data_tag_preds(hd, al_at_c<1>(al_get(dmap, hd)), nullptr);
      if (al_is_null(disjs)) {
        return "(fun _ => false)";
      } else {
        return al_cat("(fun __xal_v => ", xal_join(disjs, " || "), ")");
      }
    } else {
      return "(fun _ => false)";
    }
  } else {
    return "(fun _ => false)";
  }
}

/// Wraps `body-expr` with an AOT-faithful runtime type guard on `val-expr` for type `ty`, using `aGuard` for
/// bare `i64` (preserving `"i64-range"`), `aGuardUnion` for unions, `aGuardTy` for boolean/pid/struct/ADT/tuple checks,
/// and model-dependent `aGuardUnmodelled` for unmodeled runtime tags.
[[nodiscard]] AlVal xal_aval_wrap_val_guard(auto ty, auto val_expr, auto body_expr, auto tenv, auto allow_big) {
  const auto smap = xal_tenv_smap(tenv);
  const auto dmap = xal_tenv_dmap(tenv);
  const auto tps = al_if(((!al_is_null(tenv)) && (al_len(tenv) >= int64_t{5})), [&]() { return al_at_c<4>(tenv); }, [&]() { return nullptr; });
  const auto u = xal_unwrap_opt_type(ty, nullptr);
  const auto is_opt = al_head(u);
  const auto raw = al_tail(u);
  const auto inner = xal_unwrap_struct_type(
    al_if(al_truthy(xal_t14_ref_type_p(raw)), [&]() { return al_head(al_tail(raw)); }, [&]() { return raw; }),
    tenv
  );
  const auto unm_fn = (al_truthy(is_opt) ? "aGuardOptUnmodelled" : "aGuardUnmodelled");
  if (al_is_null(inner)) {
    return body_expr;
  } else if (al_is_sym(inner)) {
    if ((!al_is_null(tps)) && (!(al_is_null(al_member(inner, tps))))) {
      return body_expr;
    } else {
      const auto s = xal_unbang_type_str(inner);
      if (al_equal(s, "i64") || al_equal(s, "fixnum")) {
        if (al_truthy(is_opt)) {
          return al_cat("(aGuardTy (aIsOpt aIn61 ", val_expr, ") ", val_expr, " ", body_expr, ")");
        } else {
          return al_cat("(aGuard (", (al_truthy(allow_big) ? "aIn64" : "aIn61"), " ", val_expr, ") ", body_expr, ")");
        }
      } else if (al_equal(s, "bool") || al_equal(s, "boolean") || al_equal(s, "any") || al_equal(s, "val")) {
        return body_expr;
      } else if (al_equal(s, "fn") ||
        al_equal(s, "function") ||
        al_equal(s, "slice") ||
        al_equal(s, "future")) {
        return al_cat("(", unm_fn, " ", xal_lean_str(al_cat("guard-", s)), " ", val_expr, " ", body_expr, ")");
      } else {
        const auto p = xal_aval_type_pred_fn(inner, tenv);
        if (al_is_null(p)) {
          return al_cat("(", unm_fn, " \"guard-unknown\" ", val_expr, " ", body_expr, ")");
        } else if (al_truthy(is_opt)) {
          return al_cat("(aGuardTy (aIsOpt ", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")");
        } else {
          return al_cat("(aGuardTy (", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")");
        }
      }
    }
  } else if (al_is_pair(inner) && al_truthy(xal_proper_list_p(inner)) && al_is_sym(al_head(inner))) {
    const auto hd = al_head(inner);
    const auto args = al_tail(inner);
    const auto s = xal_unbang_type_str(al_head(inner));
    if (al_truthy(xal_t18_ctr_type_p(inner))) {
      const auto p = xal_t18_ctr_aval_pred(inner);
      if (al_truthy(is_opt)) {
        return al_cat("(aGuardTy (aIsOpt ", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")");
      } else {
        return al_cat("(aGuardTy (", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")");
      }
    } else if (!al_is_null(xal_t12_symlit_name(inner))) {
      const auto p = xal_aval_type_pred_fn(inner, tenv);
      if (al_truthy(is_opt)) {
        return al_cat("(aGuardTy (aIsOpt ", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")");
      } else {
        return al_cat("(aGuardTy (", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")");
      }
    } else if (al_equal(s, "values") || al_equal(s, "struct")) {
      return body_expr;
    } else if (al_equal(s, "pid")) {
      if (al_truthy(is_opt)) {
        return al_cat("(aGuardTy (aIsOpt aIsPid ", val_expr, ") ", val_expr, " ", body_expr, ")");
      } else {
        return al_cat("(aGuardTy (aIsPid ", val_expr, ") ", val_expr, " ", body_expr, ")");
      }
    } else if (al_equal(s, "or")) {
      const auto p = xal_aval_type_pred_fn(inner, tenv);
      if (al_truthy(is_opt)) {
        return al_cat("(aGuardUnion (aIsOpt ", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")");
      } else {
        return al_cat("(aGuardUnion (", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")");
      }
    } else if (al_equal(s, "tuple")) {
      const auto n = xal_proper_list_len(args);
      if (al_truthy(is_opt)) {
        return al_cat("(aGuardTy (aIsOpt (aIsTuple ", al_str(n), ") ", val_expr, ") ", val_expr, " ", body_expr, ")");
      } else {
        return al_cat("(aGuardTy (aIsTuple ", al_str(n), " ", val_expr, ") ", val_expr, " ", body_expr, ")");
      }
    } else if (al_equal(s, "fn") || al_equal(s, "function") || al_equal(s, "future")) {
      return al_cat("(", unm_fn, " ", xal_lean_str(al_cat("guard-", s)), " ", val_expr, " ", body_expr, ")");
    } else if (al_equal(s, "list") ||
      al_equal(s, "pair") ||
      al_equal(s, "vec") ||
      al_equal(s, "vector") ||
      al_equal(s, "pvec") ||
      al_equal(s, "map") ||
      al_truthy(xal_packed_vec_base_p(s)) ||
      ((!al_is_null(smap)) && al_has(smap, hd)) ||
      ((!al_is_null(dmap)) && al_has(dmap, hd))) {
      const auto p = xal_aval_type_pred_fn(inner, tenv);
      if (al_is_null(p)) {
        return al_cat("(", unm_fn, " \"guard-unknown\" ", val_expr, " ", body_expr, ")");
      } else if (al_truthy(is_opt)) {
        return al_cat("(aGuardTy (aIsOpt ", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")");
      } else {
        return al_cat("(aGuardTy (", p, " ", val_expr, ") ", val_expr, " ", body_expr, ")");
      }
    } else {
      return al_cat("(", unm_fn, " \"guard-unknown\" ", val_expr, " ", body_expr, ")");
    }
  } else {
    return al_cat("(", unm_fn, " \"guard-unknown\" ", val_expr, " ", body_expr, ")");
  }
}

/// Wraps `body-expr` with parameter or field runtime guards in order for parallel `(names, types)` lists.
[[nodiscard]] AlVal xal_aval_wrap_params_guards(auto names, auto types, auto body_expr, auto tenv, auto allow_big) {
  if (al_is_null(names) || (!al_is_pair(types))) {
    return body_expr;
  } else {
    const auto inner = xal_aval_wrap_params_guards(al_tail(names), al_tail(types), body_expr, tenv, allow_big);
    return xal_aval_wrap_val_guard(al_head(types), al_head(names), inner, tenv, allow_big);
  }
}

/// Wraps a `def`, `lambda`, or struct getter return expression with an AOT-faithful single-evaluation runtime type guard (using `aRet61` for bare `i64`).
[[nodiscard]] AlVal xal_aval_wrap_ret_guard_def(auto ret_ty, auto bstr, auto tenv) {
  if (al_is_null(ret_ty)) {
    return bstr;
  } else if (al_truthy(xal_i64_type_p(ret_ty))) {
    return al_cat("(aRet61 ", bstr, ")");
  } else {
    const auto g = xal_aval_wrap_val_guard(ret_ty, "__xal_ret", "__xal_ret", tenv, nullptr);
    if (al_equal(g, "__xal_ret")) {
      return bstr;
    } else {
      return al_cat("(let __xal_ret := ", bstr, "; ", g, ")");
    }
  }
}

/// Translates `mv-let`/`bind`, binding multiple values from a direct `(values ...)` producer with zero runtime guards (matching AOT).
[[nodiscard]] AlVal xal_emit_mv_let(auto vars, auto prod, auto body, auto nf, auto int_vars, auto tenv, auto bvars) {
  const auto vs = xal_mv_binder_syms(vars, nullptr);
  const auto lit_vals = al_and(
    al_is_pair(prod),
    [&]() -> AlVal {
      return al_and(
        xaln_tag_p(prod, al_sym("values")),
        [&]() -> AlVal {
          return xal_proper_list_p(prod);
        }
      );
    }
  );
  const auto pes = al_if(al_truthy(lit_vals), [&]() { return xal_emit_expr_list(al_tail(prod), nf, int_vars, tenv, bvars, nullptr); }, [&]() { return al_list(xal_emit_expr(prod, nf, int_vars, tenv, bvars)); });
  const auto bvars2 = xal_append_fast(vs, bvars);
  const auto iv2 = xal_remove_syms(vs, int_vars);
  const auto bstr = xal_emit_progn(body, nf, iv2, tenv, bvars2);
  const auto nvals = xal_proper_list_len(pes);
  return al_cat("(", xal_join(xal_emit_mv_tmp_binds(pes, int64_t{0}, nullptr), ""), xal_emit_mv_vars(vs, int64_t{0}, nvals, bstr), ")");
}

/// Folds key-value pairs from a `(map k1 v1 ...)` literal into nested `aMapPut` calls over `aMapEmpty`.
[[nodiscard]] AlVal xal_emit_map_lit(auto es, auto acc) {
  if (al_is_null(es)) {
    return acc;
  } else if (al_is_null(al_tail(es))) {
    return acc;
  } else {
    return xal_emit_map_lit(
      al_tail(al_tail(es)),
      al_cat("(aMapPut ", acc, " ", al_head(es), " ", al_head(al_tail(es)), ")")
    );
  }
}

/// Maps 1-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
[[nodiscard]] AlVal xal_builtin_unary(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("car"))) {
    return "aCar";
  } else if (al_equal(xar_case_k, al_sym("cdr"))) {
    return "aCdr";
  } else if (al_equal(xar_case_k, al_sym("cadr"))) {
    return "aCadr";
  } else if (al_equal(xar_case_k, al_sym("cddr"))) {
    return "aCddr";
  } else if (al_equal(xar_case_k, al_sym("caar"))) {
    return "aCaar";
  } else if (al_equal(xar_case_k, al_sym("cdar"))) {
    return "aCdar";
  } else if (al_equal(xar_case_k, al_sym("null"))) {
    return "aNull";
  } else if (al_equal(xar_case_k, al_sym("not"))) {
    return "aNot";
  } else if (al_equal(xar_case_k, al_sym("pairp"))) {
    return "aPairp";
  } else if (al_equal(xar_case_k, al_sym("numberp"))) {
    return "aNumP";
  } else if (al_equal(xar_case_k, al_sym("fixnump"))) {
    return "aIsFix61";
  } else if (al_equal(xar_case_k, al_sym("symbolp"))) {
    return "aSymP";
  } else if (al_equal(xar_case_k, al_sym("stringp"))) {
    return "aStrP";
  } else if (al_equal(xar_case_k, al_sym("vecp"))) {
    return "aVecP";
  } else if (al_equal(xar_case_k, al_sym("mapp"))) {
    return "aMapP";
  } else if (al_equal(xar_case_k, al_sym("reverse"))) {
    return "aReverse";
  } else if (al_equal(xar_case_k, al_sym("length"))) {
    return "aLength";
  } else if (al_equal(xar_case_k, al_sym("vec-len"))) {
    return "aVecLen";
  } else if (al_equal(xar_case_k, al_sym("vec-tail"))) {
    return "aVecTail";
  } else if (al_equal(xar_case_k, al_sym("map-len"))) {
    return "aMapLen";
  } else if (al_equal(xar_case_k, al_sym("len"))) {
    return "aLen";
  } else if (al_equal(xar_case_k, al_sym("string-length"))) {
    return "aStrLen";
  } else if (al_equal(xar_case_k, al_sym("symbol-to-string"))) {
    return "aSymToStr";
  } else if (al_equal(xar_case_k, al_sym("string-to-symbol"))) {
    return "aStrToSym";
  } else if (al_equal(xar_case_k, al_sym("sym"))) {
    return "aSym";
  } else if (al_equal(xar_case_k, al_sym("number-to-string"))) {
    return "aNumToStr";
  } else if (al_equal(xar_case_k, al_sym("str"))) {
    return "aStr";
  } else if (al_equal(xar_case_k, al_sym("string-to-number"))) {
    return "aInt";
  } else if (al_equal(xar_case_k, al_sym("int"))) {
    return "aInt";
  } else if (al_equal(xar_case_k, al_sym("i64-vec-from-list"))) {
    return "aI64VecFromList";
  } else if (al_equal(xar_case_k, al_sym("i64-vec-len"))) {
    return "aI64VecLen";
  } else if (al_equal(xar_case_k, al_sym("i64-vec-sum"))) {
    return "aI64VecSum";
  } else if (al_equal(xar_case_k, al_sym("i64-vecp"))) {
    return "aI64VecP";
  } else if (al_equal(xar_case_k, al_sym("f64-vecp"))) {
    return "aF64VecP";
  } else if (al_equal(xar_case_k, al_sym("f32-vec-from-list"))) {
    return "aF32VecFromList";
  } else if (al_equal(xar_case_k, al_sym("f32-vec-len"))) {
    return "aF32VecLen";
  } else if (al_equal(xar_case_k, al_sym("f32-vec-sum"))) {
    return "aF32VecSum";
  } else if (al_equal(xar_case_k, al_sym("f32-vecp"))) {
    return "aF32VecP";
  } else if (al_equal(xar_case_k, al_sym("i32-vec-from-list"))) {
    return "aI32VecFromList";
  } else if (al_equal(xar_case_k, al_sym("i32-vec-len"))) {
    return "aI32VecLen";
  } else if (al_equal(xar_case_k, al_sym("i32-vec-sum"))) {
    return "aI32VecSum";
  } else if (al_equal(xar_case_k, al_sym("i32-vecp"))) {
    return "aI32VecP";
  } else if (al_equal(xar_case_k, al_sym("u8-vec-from-list"))) {
    return "aU8VecFromList";
  } else if (al_equal(xar_case_k, al_sym("u8-vec-len"))) {
    return "aU8VecLen";
  } else if (al_equal(xar_case_k, al_sym("u8-vec-sum"))) {
    return "aU8VecSum";
  } else if (al_equal(xar_case_k, al_sym("u8-vecp"))) {
    return "aU8VecP";
  } else {
    return xal_bytes_builtin_unary(op);
  }
}

/// Maps 2-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
[[nodiscard]] AlVal xal_builtin_binary(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("cons"))) {
    return "aCons";
  } else if (al_equal(xar_case_k, al_sym("/"))) {
    return "aDiv";
  } else if (al_equal(xar_case_k, al_sym("mod"))) {
    return "aMod";
  } else if (al_equal(xar_case_k, al_sym("fx/"))) {
    return "aFxDiv";
  } else if (al_equal(xar_case_k, al_sym("fxmod"))) {
    return "aFxMod";
  } else if (al_equal(xar_case_k, al_sym("fxand"))) {
    return "aFxAnd";
  } else if (al_equal(xar_case_k, al_sym("fxor"))) {
    return "aFxOr";
  } else if (al_equal(xar_case_k, al_sym("fxxor"))) {
    return "aFxXor";
  } else if (al_equal(xar_case_k, al_sym("fxshl"))) {
    return "aFxShl";
  } else if (al_equal(xar_case_k, al_sym("fxshr"))) {
    return "aFxShr";
  } else if (al_equal(xar_case_k, al_sym("fxmulhi"))) {
    return "aFxMulHi";
  } else if (al_equal(xar_case_k, al_sym("<"))) {
    return "aLt";
  } else if (al_equal(xar_case_k, al_sym(">"))) {
    return "aGt";
  } else if (al_equal(xar_case_k, al_sym("<="))) {
    return "aLe";
  } else if (al_equal(xar_case_k, al_sym(">="))) {
    return "aGe";
  } else if (al_equal(xar_case_k, al_sym("="))) {
    return "aNumEq";
  } else if (al_equal(xar_case_k, al_sym("fx<"))) {
    return "aFxLt";
  } else if (al_equal(xar_case_k, al_sym("fx>"))) {
    return "aFxGt";
  } else if (al_equal(xar_case_k, al_sym("fx<="))) {
    return "aFxLe";
  } else if (al_equal(xar_case_k, al_sym("fx>="))) {
    return "aFxGe";
  } else if (al_equal(xar_case_k, al_sym("fx="))) {
    return "aFxEq";
  } else if (al_equal(xar_case_k, al_sym("eq"))) {
    return "aEq";
  } else if (al_equal(xar_case_k, al_sym("equal"))) {
    return "aEqual";
  } else if (al_equal(xar_case_k, al_sym("map-get"))) {
    return "aMapGet";
  } else if (al_equal(xar_case_k, al_sym("get"))) {
    return "aMapGet";
  } else if (al_equal(xar_case_k, al_sym("map-has"))) {
    return "aMapHas";
  } else if (al_equal(xar_case_k, al_sym("has"))) {
    return "aMapHas";
  } else if (al_equal(xar_case_k, al_sym("map-del"))) {
    return "aMapDel";
  } else if (al_equal(xar_case_k, al_sym("del"))) {
    return "aMapDel";
  } else if (al_equal(xar_case_k, al_sym("char-code-at"))) {
    return "aCharCodeAt";
  } else if (al_equal(xar_case_k, al_sym("byte"))) {
    return "aCharCodeAt";
  } else if (al_equal(xar_case_k, al_sym("vec-ref"))) {
    return "aVecRef";
  } else if (al_equal(xar_case_k, al_sym("vec-append"))) {
    return "aVecAppend";
  } else if (al_equal(xar_case_k, al_sym("vec-push"))) {
    return "aVecPush";
  } else if (al_equal(xar_case_k, al_sym("vec-take"))) {
    return "aVecTake";
  } else if (al_equal(xar_case_k, al_sym("vec-drop"))) {
    return "aVecDrop";
  } else if (al_equal(xar_case_k, al_sym("at"))) {
    return "aAt";
  } else if (al_equal(xar_case_k, al_sym("nth"))) {
    return "aNth";
  } else if (al_equal(xar_case_k, al_sym("assoc"))) {
    return "aAssoc";
  } else if (al_equal(xar_case_k, al_sym("member"))) {
    return "aMember";
  } else if (al_equal(xar_case_k, al_sym("list-head-or"))) {
    return "aListHeadOr";
  } else if (al_equal(xar_case_k, al_sym("i64-vec-make"))) {
    return "aI64VecMake";
  } else if (al_equal(xar_case_k, al_sym("i64-vec-ref"))) {
    return "aI64VecRef";
  } else if (al_equal(xar_case_k, al_sym("f32-vec-make"))) {
    return "aF32VecMake";
  } else if (al_equal(xar_case_k, al_sym("f32-vec-ref"))) {
    return "aF32VecRef";
  } else if (al_equal(xar_case_k, al_sym("f32-vec-dot"))) {
    return "aF32VecDot";
  } else if (al_equal(xar_case_k, al_sym("f32-vec-add"))) {
    return "aF32VecAdd";
  } else if (al_equal(xar_case_k, al_sym("f32-vec-scale"))) {
    return "aF32VecScale";
  } else if (al_equal(xar_case_k, al_sym("i32-vec-make"))) {
    return "aI32VecMake";
  } else if (al_equal(xar_case_k, al_sym("i32-vec-ref"))) {
    return "aI32VecRef";
  } else if (al_equal(xar_case_k, al_sym("i32-vec-add"))) {
    return "aI32VecAdd";
  } else if (al_equal(xar_case_k, al_sym("i32-vec-dot"))) {
    return "aI32VecDot";
  } else if (al_equal(xar_case_k, al_sym("u8-vec-make"))) {
    return "aU8VecMake";
  } else if (al_equal(xar_case_k, al_sym("u8-vec-ref"))) {
    return "aU8VecRef";
  } else {
    return xal_bytes_builtin_binary(op);
  }
}

/// Maps 3-argument typed-vector Alien builtins to their Lean `AVal` prelude function names.
[[nodiscard]] AlVal xal_builtin_ternary(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("map-get-or"))) {
    return "aMapGetOr";
  } else if (al_equal(xar_case_k, al_sym("get-or"))) {
    return "aMapGetOr";
  } else if (al_equal(xar_case_k, al_sym("vec-get-or"))) {
    return "aVecGetOr";
  } else if (al_equal(xar_case_k, al_sym("vec-sub"))) {
    return "aVecSub";
  } else if (al_equal(xar_case_k, al_sym("f32-vec-set"))) {
    return "aF32VecSet";
  } else if (al_equal(xar_case_k, al_sym("i32-vec-set"))) {
    return "aI32VecSet";
  } else if (al_equal(xar_case_k, al_sym("u8-vec-set"))) {
    return "aU8VecSet";
  } else if (al_equal(xar_case_k, al_sym("u8-vec-find"))) {
    return "aU8VecFind";
  } else {
    return xal_bytes_builtin_ternary(op);
  }
}

/// Maps 4-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
[[nodiscard]] AlVal xal_builtin_quaternary(auto op) {
  return xal_bytes_builtin_quaternary(op);
}

/// Maps 5-argument pure Alien builtins to their corresponding Lean `AVal` prelude function names.
[[nodiscard]] AlVal xal_builtin_quinary(auto op) {
  return xal_bytes_builtin_quinary(op);
}

/// Emits deduplicated in-scope bound variable values so distinct closures carry distinct captured environments.
[[nodiscard]] AlVal xal_emit_lambda_capture_vals(auto bvars, auto seen, auto int_vars, auto acc) {
  if (al_is_null(bvars)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(bvars);
    if (al_has(seen, v)) {
      return xal_emit_lambda_capture_vals(al_tail(bvars), seen, int_vars, acc);
    } else {
      const auto vstr = al_if(((!al_is_null(int_vars)) && al_truthy(al_member(v, int_vars))), [&]() { return al_cat("(AVal.int ", xal_lean_var(v), ")"); }, [&]() { return xal_lean_var(v); });
      return xal_emit_lambda_capture_vals(
        al_tail(bvars),
        al_put(seen, v, true),
        int_vars,
        al_cons(vstr, acc)
      );
    }
  }
}

/// Translates a parsed lambda body into an `AVal` term wrapped with runtime type guards for all typed params and return.
[[nodiscard]] AlVal xal_emit_lambda_guarded(auto li, auto nf, auto int_vars, auto tenv, auto bvars) {
  const auto params = al_at_c<0>(li);
  const auto ptypes = al_at_c<1>(li);
  const auto has_ret = al_at_c<2>(li);
  const auto ret_ty = al_at_c<3>(li);
  const auto body = al_at_c<4>(li);
  const auto pnames = xal_list_map(
    [=](auto p) -> AlVal {
      return xal_lean_var(p);
    },
    params
  );
  const auto bvars2 = xal_append_fast(params, bvars);
  const auto iv2 = xal_remove_syms(params, int_vars);
  const auto raw = xal_emit_progn(body, nf, iv2, tenv, bvars2);
  const auto rbody = al_if(al_truthy(has_ret), [&]() { return xal_aval_wrap_ret_guard_def(ret_ty, raw, tenv); }, [&]() { return raw; });
  return xal_aval_wrap_params_guards(pnames, ptypes, rbody, tenv, nullptr);
}

/// Lower the scoped and control-flow forms before considering ordinary value calls.
// local
[[nodiscard]] AlVal xal_emit_expr_special(auto hd, auto expr, auto args, auto nf, auto int_vars, auto tenv, auto bvars) {
  if (al_is_pair(hd) && al_eq(al_head(hd), al_sym("lambda"))) {
    const auto li = xal_parse_lambda_form(hd);
    if (al_is_null(li)) {
      return "(aUnmodelled \"lambda\" AVal.nil)";
    } else {
      const auto params = al_at_c<0>(li);
      const auto gbody = xal_emit_lambda_guarded(li, nf, int_vars, tenv, bvars);
      if (al_is_null(params)) {
        return gbody;
      } else {
        const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
        return al_cat("((fun ", xal_fmt_params_loop(params, "AVal", nullptr), " => ", gbody, ") ", xal_join(es, " "), ")");
      }
    }
  } else if (al_eq(hd, al_sym("quote"))) {
    return xal_emit_datum(al_head(args));
  } else if (al_eq(hd, al_sym("__xa_vec_lit")) && al_truthy(xal_proper_list_p(args))) {
    return al_cat("(AVal.vec [", xal_join(xal_emit_datum_list(args, nullptr), ", "), "])");
  } else if (al_eq(hd, al_sym("lambda"))) {
    const auto li = xal_parse_lambda_form(expr);
    if (al_is_null(li)) {
      return al_cat("(aUnmodelled ", xal_lean_str(al_cat("lambda:", al_format_sexp(expr))), " AVal.nil)");
    } else {
      const auto params = al_at_c<0>(li);
      const auto gbody = xal_emit_lambda_guarded(li, nf, int_vars, tenv, bvars);
      const auto tag = xal_lean_str(al_cat("lambda:", al_format_sexp(expr)));
      const auto caps = xal_emit_lambda_capture_vals(bvars, AlMap{}, int_vars, nullptr);
      const auto cval = al_if(al_is_null(caps), [&]() { return "AVal.nil"; }, [&]() { return al_cat("(AVal.vec [", xal_join(caps, ", "), "])"); });
      if (al_is_null(params)) {
        return al_cat("(let _ : Unit -> AVal := fun () => ", gbody, "; aUnmodelled ", tag, " ", cval, ")");
      } else {
        return al_cat("(let _ := fun ", xal_fmt_params_loop(params, "AVal", nullptr), " => ", gbody, "; aUnmodelled ", tag, " ", cval, ")");
      }
    }
  } else if (al_eq(hd, al_sym("if"))) {
    const auto c = xal_emit_expr(al_nth(int64_t{0}, args), nf, int_vars, tenv, bvars);
    const auto tbr = xal_emit_expr(al_nth(int64_t{1}, args), nf, int_vars, tenv, bvars);
    const auto fbr = al_if((xal_proper_list_len(args) >= int64_t{3}), [&]() { return xal_emit_expr(al_nth(int64_t{2}, args), nf, int_vars, tenv, bvars); }, [&]() { return "AVal.nil"; });
    return al_cat("(if aTruth ", c, " then ", tbr, " else ", fbr, ")");
  } else if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let"))) {
    return xal_emit_let(al_head(args), al_tail(args), nf, int_vars, tenv, bvars);
  } else if (al_eq(hd, al_sym("let*"))) {
    return xal_emit_let_star(al_head(args), al_tail(args), nf, int_vars, tenv, bvars);
  } else if (al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) {
    return xal_emit_mv_let(
      al_head(args),
      al_head(al_tail(args)),
      al_tail(al_tail(args)),
      nf,
      int_vars,
      tenv,
      bvars
    );
  } else if (al_eq(hd, al_sym("values"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    if (al_is_null(es)) {
      return "AVal.nil";
    } else if (al_is_null(al_tail(es))) {
      return al_head(es);
    } else {
      return al_cat("(aList [", xal_join(es, ", "), "])");
    }
  } else if (al_eq(hd, al_sym("progn")) || al_eq(hd, al_sym("with-arena"))) {
    return xal_emit_progn(args, nf, int_vars, tenv, bvars);
  } else if (al_eq(hd, al_sym("and"))) {
    return xal_emit_and(args, nf, int_vars, tenv, bvars);
  } else if (al_eq(hd, al_sym("or"))) {
    return xal_emit_or(args, nf, int_vars, tenv, bvars);
  } else if (al_eq(hd, al_sym("cond"))) {
    return xal_emit_cond(args, nf, int_vars, tenv, bvars);
  } else if (al_eq(hd, al_sym("case"))) {
    return al_cat("(let __xal_sc := ", xal_emit_expr(al_head(args), nf, int_vars, tenv, bvars), "; ", xal_emit_case_clauses(al_tail(args), nf, int_vars, tenv, bvars), ")");
  } else if (al_eq(hd, al_sym("match"))) {
    return xal_emit_match(al_head(args), al_tail(args), nf, int_vars, tenv, bvars);
  } else {
    return xal_emit_expr_primitives(hd, args, nf, int_vars, tenv, bvars);
  }
}

/// Emit variadic arithmetic, list and map forms, and specialized updates.
// local
[[nodiscard]] AlVal xal_emit_expr_primitives(auto hd, auto args, auto nf, auto int_vars, auto tenv, auto bvars) {
  if (al_eq(hd, al_sym("+"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    if (al_is_null(es)) {
      return "(AVal.int 0)";
    } else if (al_is_null(al_tail(es))) {
      return al_head(es);
    } else {
      return xal_fold_left("aAdd", al_tail(es), al_head(es));
    }
  } else if (al_eq(hd, al_sym("fx+"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    if (al_is_null(es)) {
      return "(AVal.int 0)";
    } else if (al_is_null(al_tail(es))) {
      return al_cat("(aFxAdd (AVal.int 0) ", al_head(es), ")");
    } else {
      return xal_fold_left("aFxAdd", al_tail(es), al_head(es));
    }
  } else if (al_eq(hd, al_sym("*"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    if (al_is_null(es)) {
      return "(AVal.int 1)";
    } else if (al_is_null(al_tail(es))) {
      return al_head(es);
    } else {
      return xal_fold_left("aMul", al_tail(es), al_head(es));
    }
  } else if (al_eq(hd, al_sym("fx*"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    if (al_is_null(es)) {
      return "(AVal.int 1)";
    } else if (al_is_null(al_tail(es))) {
      return al_cat("(aFxMul (AVal.int 1) ", al_head(es), ")");
    } else {
      return xal_fold_left("aFxMul", al_tail(es), al_head(es));
    }
  } else if (al_eq(hd, al_sym("-"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    if (al_is_null(es)) {
      return "(AVal.int 0)";
    } else if (al_is_null(al_tail(es))) {
      return al_cat("(aSub (AVal.int 0) ", al_head(es), ")");
    } else {
      return xal_fold_left("aSub", al_tail(es), al_head(es));
    }
  } else if (al_eq(hd, al_sym("fx-"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    if (al_is_null(es)) {
      return "(AVal.int 0)";
    } else if (al_is_null(al_tail(es))) {
      return al_cat("(aFxSub (AVal.int 0) ", al_head(es), ")");
    } else {
      return xal_fold_left("aFxSub", al_tail(es), al_head(es));
    }
  } else if (al_eq(hd, al_sym("list"))) {
    return al_cat("(aList [", xal_join(xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr), ", "), "])");
  } else if (al_eq(hd, al_sym("vec"))) {
    return al_cat("(AVal.vec [", xal_join(xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr), ", "), "])");
  } else if (al_eq(hd, al_sym("append"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    if (al_is_null(es)) {
      return "AVal.nil";
    } else if (al_is_null(al_tail(es))) {
      return al_head(es);
    } else {
      const auto rev = al_reverse(es);
      return xal_fold_right_rev("aAppend", al_tail(rev), al_head(rev));
    }
  } else if (al_eq(hd, al_sym("string-append")) || al_eq(hd, al_sym("cat"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    if (al_is_null(es)) {
      return "(AVal.str [])";
    } else if (al_is_null(al_tail(es))) {
      return al_head(es);
    } else {
      return xal_fold_left("aStrAppend", al_tail(es), al_head(es));
    }
  } else if (al_eq(hd, al_sym("substring")) || al_eq(hd, al_sym("sub"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    return al_cat("(aSubstring ", xal_join(es, " "), ")");
  } else if (al_eq(hd, al_sym("make-map"))) {
    return "aMapEmpty";
  } else if (al_eq(hd, al_sym("map"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    return xal_emit_map_lit(es, "aMapEmpty");
  } else if (al_eq(hd, al_sym("map-put"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    return al_cat("(aMapPut ", xal_join(es, " "), ")");
  } else if (al_eq(hd, al_sym("put"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    return al_cat("(aPut ", xal_join(es, " "), ")");
  } else if (al_eq(hd, al_sym("vec-set"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    return al_cat("(aVecSet ", xal_join(es, " "), ")");
  } else if (al_eq(hd, al_sym("i64-vec-set"))) {
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    return al_cat("(aI64VecSet ", xal_join(es, " "), ")");
  } else {
    return xal_emit_expr_call(hd, args, nf, int_vars, tenv, bvars);
  }
}

/// Resolve builtin arities, data constructors, and user function calls with optional fuel.
// local
[[nodiscard]] AlVal xal_emit_expr_call(auto hd, auto args, auto nf, auto int_vars, auto tenv, auto bvars) {
  if (al_eq(hd, al_sym("pidp")) && (xal_proper_list_len(args) == int64_t{1})) {
    return al_cat("(if aIsPid ", xal_emit_expr(al_head(args), nf, int_vars, tenv, bvars), " then aTrue else AVal.nil)");
  } else if ((!al_is_null(xal_builtin_unary(hd))) && (xal_proper_list_len(args) == int64_t{1})) {
    return al_cat("(", xal_builtin_unary(hd), " ", xal_emit_expr(al_head(args), nf, int_vars, tenv, bvars), ")");
  } else if ((al_eq(hd, al_sym("fxshl")) || al_eq(hd, al_sym("fxshr"))) &&
    (xal_proper_list_len(args) == int64_t{2}) &&
    al_is_int(al_nth(int64_t{1}, args)) &&
    (!(al_truthy(xal_safe_const_for_cmp(al_nth(int64_t{1}, args), true))))) {
    return al_cat("(", (al_eq(hd, al_sym("fxshl")) ? "aFxShlLit" : "aFxShrLit"), " ", xal_emit_expr(al_nth(int64_t{0}, args), nf, int_vars, tenv, bvars), " ", xal_lean_int(al_nth(int64_t{1}, args)), ")");
  } else if ((!al_is_null(xal_builtin_binary(hd))) && (xal_proper_list_len(args) == int64_t{2})) {
    return al_cat("(", xal_builtin_binary(hd), " ", xal_emit_expr(al_nth(int64_t{0}, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(al_nth(int64_t{1}, args), nf, int_vars, tenv, bvars), ")");
  } else if ((!al_is_null(xal_builtin_ternary(hd))) && (xal_proper_list_len(args) == int64_t{3})) {
    return al_cat("(", xal_builtin_ternary(hd), " ", xal_emit_expr(al_nth(int64_t{0}, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(al_nth(int64_t{1}, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(al_nth(int64_t{2}, args), nf, int_vars, tenv, bvars), ")");
  } else if ((!al_is_null(xal_builtin_quaternary(hd))) && (xal_proper_list_len(args) == int64_t{4})) {
    return al_cat("(", xal_builtin_quaternary(hd), " ", xal_emit_expr(al_nth(int64_t{0}, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(al_nth(int64_t{1}, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(al_nth(int64_t{2}, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(al_nth(int64_t{3}, args), nf, int_vars, tenv, bvars), ")");
  } else if ((!al_is_null(xal_builtin_quinary(hd))) && (xal_proper_list_len(args) == int64_t{5})) {
    return al_cat("(", xal_builtin_quinary(hd), " ", xal_emit_expr(al_nth(int64_t{0}, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(al_nth(int64_t{1}, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(al_nth(int64_t{2}, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(al_nth(int64_t{3}, args), nf, int_vars, tenv, bvars), " ", xal_emit_expr(al_nth(int64_t{4}, args), nf, int_vars, tenv, bvars), ")");
  } else if (al_truthy([&]() -> AlVal {
    const auto vmap = xal_tenv_vmap(tenv);
    return ((!al_is_null(vmap)) &&
      al_has(vmap, hd) &&
      (xal_proper_list_len(args) == xal_proper_list_len(al_at_c<2>(al_get(vmap, hd)))));
  }())) {
    const auto vi = al_get(xal_tenv_vmap(tenv), hd);
    const auto tag = xal_data_tag(al_at_c<0>(vi), al_at_c<1>(vi));
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    const auto tenv_v = xal_tenv_with_tparams(tenv, al_at_c<4>(vi));
    return xal_data_ctor_wrap(tag, al_at_c<3>(vi), es, tenv_v);
  } else {
    const auto lname = xal_lean_ident(hd);
    const auto es = xal_emit_expr_list(args, nf, int_vars, tenv, bvars, nullptr);
    const auto need_f = al_has(nf, hd);
    const auto all_args = al_if(al_truthy(need_f), [&]() { return al_cons("fuel", es); }, [&]() { return es; });
    if (al_is_null(all_args)) {
      return lname;
    } else {
      return al_cat("(", lname, " ", xal_join(all_args, " "), ")");
    }
  }
}

/// Core AST-to-Lean `AVal` expression translator handling special forms, builtins, ADT ctors, and fuel-passing calls.
[[nodiscard]] AlVal xal_emit_expr(auto expr, auto nf, auto int_vars, auto tenv, auto bvars) {
  if (al_is_null(expr)) {
    return "AVal.nil";
  } else if (al_eq(expr, true)) {
    return "aTrue";
  } else if (al_is_int(expr)) {
    return al_cat("(AVal.int ", xal_lean_int(expr), ")");
  } else if (al_is_str(expr)) {
    return al_cat("(AVal.str ", xal_lean_bytes(expr), ")");
  } else if (al_is_sym(expr)) {
    if ((!al_is_null(int_vars)) && al_truthy(al_member(expr, int_vars))) {
      return al_cat("(AVal.int ", xal_lean_var(expr), ")");
    } else if (al_truthy(al_member(expr, bvars))) {
      return xal_lean_var(expr);
    } else {
      const auto vmap = xal_tenv_vmap(tenv);
      if ((!al_is_null(vmap)) && al_has(vmap, expr) && al_is_null(al_at_c<2>(al_get(vmap, expr)))) {
        return "(aUnmodelled \"nullary-ctor-fn\" AVal.nil)";
      } else {
        return xal_lean_ident(expr);
      }
    }
  } else if (al_is_vec(expr)) {
    return xal_emit_datum(expr);
  } else if (!al_is_pair(expr)) {
    return "AVal.nil";
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    return xal_emit_expr_special(hd, expr, args, nf, int_vars, tenv, bvars);
  }
}

/// Direct unboxed Int expression emitter (for auto-detected pure integer functions)
/// Maps fixnum binary operators to their unboxed Lean `Int -> Int -> Int` wrapping helpers.
[[nodiscard]] AlVal xal_fx_bin_int_fn(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("fx+"))) {
    return "aFxAddInt";
  } else if (al_equal(xar_case_k, al_sym("fx-"))) {
    return "aFxSubInt";
  } else if (al_equal(xar_case_k, al_sym("fx*"))) {
    return "aFxMulInt";
  } else if (al_equal(xar_case_k, al_sym("fx/"))) {
    return "aFxDivInt";
  } else if (al_equal(xar_case_k, al_sym("fxmod"))) {
    return "aFxModInt";
  } else if (al_equal(xar_case_k, al_sym("fxand"))) {
    return "aFxAndInt";
  } else if (al_equal(xar_case_k, al_sym("fxor"))) {
    return "aFxOrInt";
  } else if (al_equal(xar_case_k, al_sym("fxxor"))) {
    return "aFxXorInt";
  } else if (al_equal(xar_case_k, al_sym("fxshl"))) {
    return "aFxShlInt";
  } else if (al_equal(xar_case_k, al_sym("fxshr"))) {
    return "aFxShrInt";
  } else if (al_equal(xar_case_k, al_sym("fxmulhi"))) {
    return "aFxMulHiInt";
  } else {
    return nullptr;
  }
}

/// Identifies fixnum comparison operators whose unboxed `Int` operands must be wrapped with `aFxWrap`.
[[nodiscard]] AlVal xal_fx_cmp_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("fx<"))) {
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

/// Maps unbounded arithmetic and comparison operators to Lean infix operator tokens.
[[nodiscard]] AlVal xal_int_op_str(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("+"))) {
    return "+";
  } else if (al_equal(xar_case_k, al_sym("-"))) {
    return "-";
  } else if (al_equal(xar_case_k, al_sym("*"))) {
    return "*";
  } else if (al_equal(xar_case_k, al_sym("<"))) {
    return "<";
  } else if (al_equal(xar_case_k, al_sym("fx<"))) {
    return "<";
  } else if (al_equal(xar_case_k, al_sym(">"))) {
    return ">";
  } else if (al_equal(xar_case_k, al_sym("fx>"))) {
    return ">";
  } else if (al_equal(xar_case_k, al_sym("<="))) {
    return "<=";
  } else if (al_equal(xar_case_k, al_sym("fx<="))) {
    return "<=";
  } else if (al_equal(xar_case_k, al_sym(">="))) {
    return ">=";
  } else if (al_equal(xar_case_k, al_sym("fx>="))) {
    return ">=";
  } else if (al_equal(xar_case_k, al_sym("="))) {
    return "=";
  } else if (al_equal(xar_case_k, al_sym("fx="))) {
    return "=";
  } else {
    return "+";
  }
}

/// Translates a list of pure-Int argument expressions into unboxed Lean `Int` terms.
[[nodiscard]] AlVal xal_emit_int_args(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xal_emit_int_args(al_tail(xs), al_cons(xal_emit_int_expr(al_head(xs)), acc));
  }
}

/// Left-folds an infix Lean operator string across emitted `Int` operand strings.
[[nodiscard]] AlVal xal_fold_infix(auto op, auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    return xal_fold_infix(op, al_tail(items), al_cat("(", acc, " ", op, " ", al_head(items), ")"));
  }
}

/// Emits sequential `let*` bindings inside unboxed `Int` companion functions.
[[nodiscard]] AlVal xal_emit_int_let_star(auto binds, auto body) {
  if (al_is_null(binds)) {
    return xal_emit_int_expr(body);
  } else {
    const auto b = al_head(binds);
    return al_cat("(let ", xal_lean_var(xal_let_lhs_sym(al_head(b))), " := ", xal_emit_int_expr(al_head(al_tail(b))), "; ", xal_emit_int_let_star(al_tail(binds), body), ")");
  }
}

/// Emits all initializer expressions of a parallel `let` inside an unboxed `Int` companion.
[[nodiscard]] AlVal xal_int_let_val_exprs(auto binds, auto acc) {
  if (al_is_null(binds)) {
    return al_reverse(acc);
  } else {
    return xal_int_let_val_exprs(
      al_tail(binds),
      al_cons(xal_emit_int_expr(al_head(al_tail(al_head(binds)))), acc)
    );
  }
}

/// Emits parallel `let`/`par-let` as an immediately applied lambda in unboxed `Int` companions.
[[nodiscard]] AlVal xal_emit_int_let(auto binds, auto body) {
  if (al_is_null(binds)) {
    return xal_emit_int_expr(body);
  } else if (al_is_null(al_tail(binds))) {
    return xal_emit_int_let_star(binds, body);
  } else {
    const auto pnames = xal_let_param_names(binds, nullptr);
    const auto vexprs = xal_int_let_val_exprs(binds, nullptr);
    const auto bstr = xal_emit_int_expr(body);
    return al_cat("((fun ", xal_join(pnames, " "), " => ", bstr, ") ", xal_join(vexprs, " "), ")");
  }
}

/// Translates a verified pure-Int expression directly into unboxed Lean `Int` arithmetic.
[[nodiscard]] AlVal xal_emit_int_expr(auto expr) {
  if (al_is_int(expr)) {
    return xal_lean_int(expr);
  } else if (al_is_sym(expr)) {
    return xal_lean_var(expr);
  } else if (al_is_pair(expr)) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (al_eq(hd, al_sym("if"))) {
      const auto c = al_nth(int64_t{0}, args);
      const auto cop = xal_int_op_str(al_head(c));
      const auto cl0 = xal_emit_int_expr(al_nth(int64_t{1}, c));
      const auto cr0 = xal_emit_int_expr(al_nth(int64_t{2}, c));
      const auto is_fx = xal_fx_cmp_op_p(al_head(c));
      const auto cl = al_if(al_truthy(is_fx), [&]() { return al_cat("(aFxWrap ", cl0, ")"); }, [&]() { return cl0; });
      const auto cr = al_if(al_truthy(is_fx), [&]() { return al_cat("(aFxWrap ", cr0, ")"); }, [&]() { return cr0; });
      return al_cat("(if ", cl, " ", cop, " ", cr, " then ", xal_emit_int_expr(al_nth(int64_t{1}, args)), " else ", xal_emit_int_expr(al_nth(int64_t{2}, args)), ")");
    } else if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let"))) {
      return xal_emit_int_let(al_head(args), al_head(al_tail(args)));
    } else if (al_eq(hd, al_sym("let*"))) {
      return xal_emit_int_let_star(al_head(args), al_head(al_tail(args)));
    } else if (al_eq(hd, al_sym("-")) && (xal_proper_list_len(args) == int64_t{1})) {
      return al_cat("(0 - ", xal_emit_int_expr(al_head(args)), ")");
    } else if (al_eq(hd, al_sym("fx-")) && (xal_proper_list_len(args) == int64_t{1})) {
      return al_cat("(aFxSubInt 0 ", xal_emit_int_expr(al_head(args)), ")");
    } else if (al_eq(hd, al_sym("/"))) {
      const auto es = xal_emit_int_args(args, nullptr);
      return al_cat("(Int.fdiv ", al_nth(int64_t{0}, es), " ", al_nth(int64_t{1}, es), ")");
    } else if (al_eq(hd, al_sym("mod"))) {
      const auto es = xal_emit_int_args(args, nullptr);
      return al_cat("(Int.fmod ", al_nth(int64_t{0}, es), " ", al_nth(int64_t{1}, es), ")");
    } else if (!al_is_null(xal_fx_bin_int_fn(hd))) {
      const auto es = xal_emit_int_args(args, nullptr);
      const auto fxop = xal_fx_bin_int_fn(hd);
      if (al_is_null(al_tail(es))) {
        return al_cat("(aFxWrap ", al_head(es), ")");
      } else {
        return xal_fold_left(fxop, al_tail(es), al_head(es));
      }
    } else {
      const auto es = xal_emit_int_args(args, nullptr);
      if (al_is_null(al_tail(es))) {
        return al_head(es);
      } else {
        return xal_fold_infix(xal_int_op_str(hd), al_tail(es), al_head(es));
      }
    }
  } else {
    return "0";
  }
}

/// Formats a parameter list as Lean typed binders `(__xal_var_x : Ty)` separated by spaces.
[[nodiscard]] AlVal xal_fmt_params_loop(auto params, auto ty, auto acc) {
  if (al_is_null(params)) {
    return xal_join(al_reverse(acc), " ");
  } else {
    return xal_fmt_params_loop(
      al_tail(params),
      ty,
      al_cons(al_cat("(", xal_lean_var(al_head(params)), " : ", ty, ")"), acc)
    );
  }
}

/// Converts hyphen/underscore/slash-separated symbol bytes into a PascalCase Lean type identifier.
[[nodiscard]] AlVal xal_lean_pascal_loop(auto s, auto i, auto n, auto cap, auto acc) {
  if (i >= n) {
    const auto res = al_bytes_concat(al_reverse(acc));
    if (al_len(res) == int64_t{0}) {
      return "StructVal";
    } else {
      return res;
    }
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{45}) || (c == int64_t{95}) || (c == int64_t{46}) || (c == int64_t{47})) {
      return xal_lean_pascal_loop(s, al_fx_add(i, int64_t{1}), n, true, acc);
    } else if (al_truthy(cap) && (c >= int64_t{97}) && (c <= int64_t{122})) {
      return xal_lean_pascal_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        nullptr,
        al_cons(al_bytes_byte(al_fx_sub(c, int64_t{32})), acc)
      );
    } else if (al_truthy(xal_is_ident_char(c))) {
      return xal_lean_pascal_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        nullptr,
        al_cons(al_string_ref(s, i), acc)
      );
    } else {
      return xal_lean_pascal_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        nullptr,
        al_cons(xal_san_char(c), acc)
      );
    }
  }
}

/// Builds a PascalCase Lean identifier for structs/ADTs, prefixing `S` if it would start with a digit.
[[nodiscard]] AlVal xal_lean_pascal_ident(auto sym) {
  const auto raw = al_if(al_is_sym(sym), [&]() { return al_str(sym); }, [&]() { return sym; });
  const auto p = xal_lean_pascal_loop(raw, int64_t{0}, al_len(raw), true, nullptr);
  const auto c0 = al_at_c<0>(p);
  if ((c0 >= int64_t{48}) && (c0 <= int64_t{57})) {
    return al_cat("S", p);
  } else {
    return p;
  }
}

/// Maps an Alien struct or data type name to a PascalCase Lean type name, avoiding Lean builtin type collisions.
[[nodiscard]] AlVal xal_lean_type_ident(auto sym) {
  const auto p = xal_lean_pascal_ident(sym);
  if (al_equal(p, "Type") ||
    al_equal(p, "Prop") ||
    al_equal(p, "Sort") ||
    al_equal(p, "Int") ||
    al_equal(p, "Bool") ||
    al_equal(p, "String") ||
    al_equal(p, "Float") ||
    al_equal(p, "Nat") ||
    al_equal(p, "List") ||
    al_equal(p, "Option") ||
    al_equal(p, "AVal") ||
    al_equal(p, "Unit") ||
    al_equal(p, "Char")) {
    return al_cat(p, "Val");
  } else {
    return p;
  }
}

/// Sanitizes an ADT variant constructor name into a valid Lean inductive constructor identifier.
[[nodiscard]] AlVal xal_lean_variant_ident(auto sym) {
  return xal_lean_ident(sym);
}

/// Maps scalar Alien type symbols (`i64`/`int`/`fixnum`, `f64`/`float`, `bool`, `str`/`string`) to internal kind tags.
[[nodiscard]] AlVal xal_scalar_kind(auto ty) {
  if (!al_is_sym(ty)) {
    return nullptr;
  } else {
    const auto s = al_string_downcase(al_str(ty));
    if (al_equal(s, "i64") ||
      al_equal(s, "int") ||
      al_equal(s, "integer") ||
      al_equal(s, "fixnum")) {
      return al_sym("int");
    } else if (al_equal(s, "f64") || al_equal(s, "float")) {
      return al_sym("float");
    } else if (al_equal(s, "bool")) {
      return al_sym("bool");
    } else if (al_equal(s, "str") || al_equal(s, "string")) {
      return al_sym("str");
    } else if (al_equal(s, "sym") || al_equal(s, "symbol")) {
      return al_sym("sym");
    } else {
      return nullptr;
    }
  }
}

/// Tests whether an internal type-kind descriptor represents a homogeneous typed `(list T)`.
[[nodiscard]] AlVal xal_list_kind_p(auto k) {
  return al_and(al_is_pair(k), [&]() -> AlVal { return xaln_tag_p(k, al_sym("list")); });
}

/// Tests whether an internal type-kind descriptor represents a typed nullable `(? T)` (`Option <LeanType>`).
[[nodiscard]] AlVal xal_opt_kind_p(auto k) {
  return al_and(
    al_is_pair(k),
    [&]() -> AlVal {
      return al_and(
        xaln_tag_p(k, al_sym("opt")),
        [&]() -> AlVal {
          return (al_is_pair(al_tail(k)) && al_is_null(al_tail(al_tail(k))));
        }
      );
    }
  );
}

/// Extracts instantiated type-argument kinds from a parameterized `(data ...)` or `(struct ...)` kind.
[[nodiscard]] AlVal xal_kind_targs(auto k) {
  if (al_is_pair(k) &&
    (al_truthy(xaln_tag_p(k, al_sym("data"))) || al_truthy(xaln_tag_p(k, al_sym("struct")))) &&
    al_is_pair(al_tail(k)) &&
    al_is_pair(al_tail(al_tail(k)))) {
    return al_nth(int64_t{2}, k);
  } else {
    return nullptr;
  }
}

/// Resolves a list of Alien type arguments into internal type-kind descriptors, failing on any unsupported arg.
[[nodiscard]] AlVal xal_type_kind_list(auto tys, auto tp_env, auto smap, auto dmap, auto allow_aval, auto acc) {
  if (al_is_null(tys)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto k = xal_type_kind_in(al_head(tys), tp_env, smap, dmap, allow_aval);
    if (al_is_null(k)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xal_type_kind_list(al_tail(tys), tp_env, smap, dmap, allow_aval, al_cons(k, acc));
    }
  }
}

/// Returns the ordered header parameter list (type + effect params) of a parsed struct record.
// local
[[nodiscard]] AlVal xal_srec_all_params(auto srec) {
  if (al_len(srec) >= int64_t{7}) {
    return al_at_c<6>(srec);
  } else {
    return al_at_c<4>(srec);
  }
}

/// Returns the ordered header parameter list (type + effect params) of a parsed data record.
// local
[[nodiscard]] AlVal xal_darec_all_params(auto darec) {
  if (al_len(darec) >= int64_t{5}) {
    return al_at_c<4>(darec);
  } else {
    return al_at_c<2>(darec);
  }
}

/// Resolves an Alien type expression under generic type-parameter bindings into an internal kind descriptor.
[[nodiscard]] AlVal xal_type_kind_in(auto ty, auto tp_env, auto smap, auto dmap, auto allow_aval) {
  if (al_truthy(xal_t18_ctr_type_p(ty))) {
    return xal_t18_ctr_kind(ty);
  } else if (al_truthy(xal_t14_ref_type_p(ty))) {
    return al_or(
      xal_t14_ref_kind(ty, tp_env, smap, dmap),
      [&]() -> AlVal {
        return xal_type_kind_in(al_head(al_tail(ty)), tp_env, smap, dmap, allow_aval);
      }
    );
  } else if (al_is_null(ty)) {
    if (al_truthy(allow_aval)) {
      return al_sym("aval");
    } else {
      return nullptr;
    }
  } else if (al_is_sym(ty)) {
    if ((!al_is_null(tp_env)) && al_has(tp_env, ty)) {
      return al_get(tp_env, ty);
    } else {
      const auto sk = xal_scalar_kind(ty);
      if (!al_is_null(sk)) {
        return sk;
      } else {
        const auto s = xal_unbang_type_str(ty);
        if (al_truthy(xal_t15_rec_sym_ok_p(s))) {
          return al_list(al_sym("rec"), s);
        } else if (al_equal(s, "i64-vec")) {
          return al_sym("i64vec");
        } else if (al_equal(s, "f64-vec")) {
          return al_sym("f64vec");
        } else if (al_equal(s, "f32-vec")) {
          return al_sym("f32vec");
        } else if (al_equal(s, "i32-vec")) {
          return al_sym("i32vec");
        } else if (al_equal(s, "u8-vec")) {
          return al_sym("u8vec");
        } else if (al_equal(s, "list")) {
          return al_list(al_sym("list"), al_sym("aval"));
        } else if ((!al_is_null(dmap)) &&
          al_has(dmap, ty) &&
          al_is_null(xal_darec_all_params(al_get(dmap, ty)))) {
          return al_list(al_sym("data"), ty, nullptr);
        } else if ((!al_is_null(smap)) &&
          al_has(smap, ty) &&
          al_truthy(al_at_c<3>(al_get(smap, ty))) &&
          al_is_null(xal_srec_all_params(al_get(smap, ty)))) {
          return al_list(al_sym("struct"), ty, nullptr);
        } else {
          if (al_truthy(allow_aval)) {
            return al_sym("aval");
          } else {
            return nullptr;
          }
        }
      }
    }
  } else if (al_is_pair(ty) && al_truthy(xal_proper_list_p(ty)) && al_is_sym(al_head(ty))) {
    const auto hd = al_head(ty);
    const auto targs = al_tail(ty);
    const auto tlen = xal_proper_list_len(al_tail(ty));
    const auto hs = xal_unbang_type_str(al_head(ty));
    if (!al_is_null(xal_t12_symset_kind(ty))) {
      return xal_t12_symset_kind(ty);
    } else if (al_equal(al_string_downcase(al_str(hd)), "list") && (tlen == int64_t{1})) {
      const auto ik = xal_type_kind_in(al_head(targs), tp_env, smap, dmap, true);
      return al_list(
        al_sym("list"),
        al_if(al_is_null(ik), [&]() { return al_sym("aval"); }, [&]() { return ik; })
      );
    } else if (al_equal(hs, "i64-vec") &&
      (tlen == int64_t{1}) &&
      al_truthy(xal_t21c_len_slot_k_p(al_head(targs)))) {
      return al_sym("i64vec");
    } else if (al_equal(hs, "f64-vec") &&
      (tlen == int64_t{1}) &&
      al_truthy(xal_t21c_len_slot_k_p(al_head(targs)))) {
      return al_sym("f64vec");
    } else if (al_equal(hs, "f32-vec") &&
      (tlen == int64_t{1}) &&
      al_truthy(xal_t21c_len_slot_k_p(al_head(targs)))) {
      return al_sym("f32vec");
    } else if (al_equal(hs, "i32-vec") &&
      (tlen == int64_t{1}) &&
      al_truthy(xal_t21c_len_slot_k_p(al_head(targs)))) {
      return al_sym("i32vec");
    } else if (al_equal(hs, "u8-vec") &&
      (tlen == int64_t{1}) &&
      al_truthy(xal_t21c_len_slot_k_p(al_head(targs)))) {
      return al_sym("u8vec");
    } else if (al_is_null(allow_aval) &&
      al_equal(hs, "vec") &&
      (tlen == int64_t{2}) &&
      (al_truthy(xal_t12_len_sym_p(al_head(al_tail(targs)))) ||
        al_truthy(xal_t21c_lin_shape_p(al_head(al_tail(targs)))))) {
      return al_sym("bvec");
    } else if (al_is_null(allow_aval) && al_equal(hs, "?") && (tlen == int64_t{1})) {
      const auto ik = xal_type_kind_in(al_head(targs), tp_env, smap, dmap, nullptr);
      if ((!al_is_null(ik)) &&
        (al_eq(ik, al_sym("int")) ||
          al_eq(ik, al_sym("str")) ||
          al_eq(ik, al_sym("float")) ||
          al_eq(ik, al_sym("sym")) ||
          al_truthy(xal_t12_symset_kind_p(ik)) ||
          al_truthy(xal_t21a_nt_opt_inner_p(ik, smap)))) {
        return al_list(al_sym("opt"), ik);
      } else {
        return nullptr;
      }
    } else if ((al_equal(hs, "vec") && ((tlen == int64_t{1}) || (tlen == int64_t{2}))) ||
      ((al_equal(hs, "pvec") || al_equal(hs, "?") || al_equal(hs, "pid")) && (tlen == int64_t{1})) ||
      ((al_equal(hs, "map") || al_equal(hs, "pair")) && (tlen == int64_t{2})) ||
      ((al_equal(hs, "tuple") || al_equal(hs, "values")) && (tlen >= int64_t{1})) ||
      (al_equal(hs, "or") && (tlen >= int64_t{2}))) {
      if (al_truthy(allow_aval)) {
        return al_sym("aval");
      } else {
        return nullptr;
      }
    } else if ((!al_is_null(dmap)) && al_has(dmap, hd)) {
      const auto all_ps = xal_darec_all_params(al_get(dmap, hd));
      if ((!al_is_null(all_ps)) &&
        (tlen == xal_proper_list_len(all_ps)) &&
        al_truthy(xal_eff_args_pure_p(targs, all_ps))) {
        const auto vtargs = xal_filter_type_args(targs, all_ps, nullptr);
        return xal_let_ok_nil(
          (ksr(xal_type_kind_list(vtargs, tp_env, smap, dmap, allow_aval, nullptr)))(),
          al_list(al_sym("data"), hd, ksr)
        );
      } else {
        return nullptr;
      }
    } else if ((!al_is_null(smap)) && al_has(smap, hd) && al_truthy(al_at_c<3>(al_get(smap, hd)))) {
      const auto all_ps = xal_srec_all_params(al_get(smap, hd));
      if ((!al_is_null(all_ps)) &&
        (tlen == xal_proper_list_len(all_ps)) &&
        al_truthy(xal_eff_args_pure_p(targs, all_ps))) {
        const auto vtargs = xal_filter_type_args(targs, all_ps, nullptr);
        return xal_let_ok_nil(
          (ksr(xal_type_kind_list(vtargs, tp_env, smap, dmap, allow_aval, nullptr)))(),
          al_list(al_sym("struct"), hd, ksr)
        );
      } else {
        return nullptr;
      }
    } else {
      if (al_truthy(allow_aval)) {
        return al_sym("aval");
      } else {
        return nullptr;
      }
    }
  } else {
    if (al_truthy(allow_aval)) {
      return al_sym("aval");
    } else {
      return nullptr;
    }
  }
}

/// Resolves a monomorphic Alien type expression into an internal kind descriptor (failing on unmodeled types).
[[nodiscard]] AlVal xal_type_kind(auto ty, auto smap, auto dmap) {
  return xal_type_kind_in(ty, nullptr, smap, dmap, nullptr);
}

/// Resolves a struct or ADT field type into an internal kind, defaulting untyped or opaque fields to `'aval`.
[[nodiscard]] AlVal xal_field_type_kind_in(auto ty, auto tp_env, auto smap, auto dmap) {
  if (al_is_null(ty)) {
    return al_sym("aval");
  } else {
    const auto k = xal_type_kind_in(ty, tp_env, smap, dmap, true);
    if (al_is_null(k)) {
      return al_sym("aval");
    } else {
      return k;
    }
  }
}

/// Detects whether a struct/variant field type is erased to `AVal` or drops a length guard in `_typed` despite enforcing a runtime field guard.
[[nodiscard]] AlVal xal_aval_field_guarded_p(auto ty, auto tps, auto tp_env, auto smap, auto dmap) {
  if (al_truthy(xal_t14_ref_type_p(ty))) {
    return al_and(
      al_is_null(xal_t14_ref_kind(ty, tp_env, smap, dmap)),
      [&]() -> AlVal {
        return xal_aval_field_guarded_p(al_head(al_tail(ty)), tps, tp_env, smap, dmap);
      }
    );
  } else if (al_is_null(ty)) {
    return nullptr;
  } else if (!al_is_null(xal_vec_type_len(ty))) {
    return true;
  } else if (al_is_sym(ty)) {
    if ((!al_is_null(tps)) && (!(al_is_null(al_member(ty, tps))))) {
      return nullptr;
    } else {
      const auto s = xal_unbang_type_str(ty);
      if (al_equal(s, "any") || al_equal(s, "val") || al_equal(s, "bool") || al_equal(s, "boolean")) {
        return nullptr;
      } else {
        return al_is_null(xal_type_kind_in(ty, tp_env, smap, dmap, nullptr));
      }
    }
  } else {
    return al_is_null(xal_type_kind_in(ty, tp_env, smap, dmap, nullptr));
  }
}

/// Checks whether any field in a struct or data variant has an `AVal`-erased runtime-guarded type.
[[nodiscard]] AlVal xal_any_aval_field_guarded_p(auto ftypes, auto tps, auto tp_env, auto smap, auto dmap) {
  if (al_is_null(ftypes)) {
    return nullptr;
  } else if (al_truthy(xal_aval_field_guarded_p(al_head(ftypes), tps, tp_env, smap, dmap))) {
    return true;
  } else {
    return xal_any_aval_field_guarded_p(al_tail(ftypes), tps, tp_env, smap, dmap);
  }
}

/// Resolves a monomorphic struct/variant field type into an internal kind with `'aval` fallback.
[[nodiscard]] AlVal xal_field_type_kind(auto ty, auto smap, auto dmap) {
  return xal_field_type_kind_in(ty, nullptr, smap, dmap);
}

/// Renders a list of type-argument kinds as parenthesized Lean type argument strings.
[[nodiscard]] AlVal xal_kind_lean_args(auto ks, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    return xal_kind_lean_args(
      al_tail(ks),
      al_cons(xal_kind_lean_type_inner(al_head(ks), nullptr), acc)
    );
  }
}

/// Renders an internal type-kind descriptor to Lean 4 type syntax, parenthesizing compound types in arg position.
[[nodiscard]] AlVal xal_kind_lean_type_inner(auto k, auto top_p) {
  if (al_is_pair(k) && al_truthy(xaln_tag_p(k, al_sym("utd")))) {
    return xal_kind_lean_type_inner(al_tail(k), top_p);
  } else if (al_truthy(xal_t14_ref_kind_p(k))) {
    return al_cat("(Subtype (α := ", xal_kind_lean_type(al_head(al_tail(k))), ") ", al_head(al_tail(al_tail(k))), ")");
  } else if (al_eq(k, al_sym("int"))) {
    return "Int";
  } else if (al_eq(k, al_sym("float"))) {
    return "Float";
  } else if (al_eq(k, al_sym("bool")) || al_eq(k, al_sym("tbool"))) {
    return "Bool";
  } else if (al_eq(k, al_sym("str"))) {
    if (al_truthy(top_p)) {
      return "List UInt8";
    } else {
      return "(List UInt8)";
    }
  } else if (al_eq(k, al_sym("aval"))) {
    return "AVal";
  } else if (al_eq(k, al_sym("i64vec")) || al_eq(k, al_sym("i32vec")) || al_eq(k, al_sym("u8vec"))) {
    if (al_truthy(top_p)) {
      return "List Int";
    } else {
      return "(List Int)";
    }
  } else if (al_eq(k, al_sym("bvec"))) {
    if (al_truthy(top_p)) {
      return "List AVal";
    } else {
      return "(List AVal)";
    }
  } else if (al_eq(k, al_sym("f32vec")) || al_eq(k, al_sym("f64vec"))) {
    if (al_truthy(top_p)) {
      return "List Float";
    } else {
      return "(List Float)";
    }
  } else if (al_truthy(xal_opt_kind_p(k))) {
    const auto inner = al_cat("Option ", xal_kind_lean_type_inner(al_head(al_tail(k)), nullptr));
    if (al_truthy(top_p)) {
      return inner;
    } else {
      return al_cat("(", inner, ")");
    }
  } else if (al_truthy(xal_list_kind_p(k))) {
    const auto inner = al_cat("List ", xal_kind_lean_type_inner(al_head(al_tail(k)), nullptr));
    if (al_truthy(top_p)) {
      return inner;
    } else {
      return al_cat("(", inner, ")");
    }
  } else if (al_is_pair(k) &&
    (al_truthy(xaln_tag_p(k, al_sym("data"))) || al_truthy(xaln_tag_p(k, al_sym("struct"))))) {
    const auto base = xal_lean_type_ident(al_head(al_tail(k)));
    const auto targs = xal_kind_targs(k);
    if (al_is_null(targs)) {
      return base;
    } else {
      const auto inner = al_cat(base, " ", xal_join(xal_kind_lean_args(targs, nullptr), " "));
      if (al_truthy(top_p)) {
        return inner;
      } else {
        return al_cat("(", inner, ")");
      }
    }
  } else {
    return "AVal";
  }
}

/// Renders a top-level internal type-kind descriptor as a Lean 4 type string.
[[nodiscard]] AlVal xal_kind_lean_type(auto k) {
  return xal_kind_lean_type_inner(k, true);
}

/// Translates a list of Alien type expressions into non-top-level Lean type argument strings.
[[nodiscard]] AlVal xal_type_to_lean_args(auto tys, auto tpset, auto smap, auto dmap, auto acc) {
  if (al_is_null(tys)) {
    return al_reverse(acc);
  } else {
    return xal_type_to_lean_args(
      al_tail(tys),
      tpset,
      smap,
      dmap,
      al_cons(xal_type_to_lean_inner(al_head(tys), tpset, smap, dmap, nullptr), acc)
    );
  }
}

/// Translates an Alien type expression (with generic type variables in scope) into Lean 4 type syntax.
[[nodiscard]] AlVal xal_type_to_lean_inner(auto ty, auto tpset, auto smap, auto dmap, auto top_p) {
  if (al_truthy(xal_t14_ref_type_p(ty))) {
    const auto k = xal_t14_ref_kind(ty, nullptr, smap, dmap);
    if (al_is_null(k)) {
      return xal_type_to_lean_inner(al_head(al_tail(ty)), tpset, smap, dmap, top_p);
    } else {
      return xal_kind_lean_type(k);
    }
  } else if (al_is_null(ty)) {
    return "AVal";
  } else if (al_is_sym(ty)) {
    if ((!al_is_null(tpset)) && (!(al_is_null(al_member(ty, tpset))))) {
      return xal_lean_ident(ty);
    } else {
      const auto s = xal_unbang_type_str(ty);
      if (al_equal(s, "i64") ||
        al_equal(s, "int") ||
        al_equal(s, "integer") ||
        al_equal(s, "fixnum")) {
        return "Int";
      } else if (al_equal(s, "bool")) {
        return "Bool";
      } else if (al_equal(s, "str") || al_equal(s, "string")) {
        if (al_truthy(top_p)) {
          return "List UInt8";
        } else {
          return "(List UInt8)";
        }
      } else if (al_equal(s, "f64") || al_equal(s, "float")) {
        return "Float";
      } else if (al_equal(s, "i64-vec") || al_equal(s, "i32-vec") || al_equal(s, "u8-vec")) {
        if (al_truthy(top_p)) {
          return "List Int";
        } else {
          return "(List Int)";
        }
      } else if (al_equal(s, "f32-vec") || al_equal(s, "f64-vec")) {
        if (al_truthy(top_p)) {
          return "List Float";
        } else {
          return "(List Float)";
        }
      } else if (al_equal(s, "list")) {
        if (al_truthy(top_p)) {
          return "List AVal";
        } else {
          return "(List AVal)";
        }
      } else if ((!al_is_null(smap)) &&
        al_has(smap, ty) &&
        al_is_null(xal_srec_all_params(al_get(smap, ty)))) {
        return xal_lean_type_ident(ty);
      } else if ((!al_is_null(dmap)) &&
        al_has(dmap, ty) &&
        al_is_null(xal_darec_all_params(al_get(dmap, ty)))) {
        return xal_lean_type_ident(ty);
      } else {
        return "AVal";
      }
    }
  } else if (al_is_pair(ty) && al_truthy(xal_proper_list_p(ty)) && al_is_sym(al_head(ty))) {
    const auto hd = al_head(ty);
    const auto targs = al_tail(ty);
    const auto tlen = xal_proper_list_len(al_tail(ty));
    const auto hs = xal_unbang_type_str(al_head(ty));
    if (al_equal(al_string_downcase(al_str(hd)), "list") && (tlen == int64_t{1})) {
      const auto inner = al_cat("List ", xal_type_to_lean_inner(al_head(targs), tpset, smap, dmap, nullptr));
      if (al_truthy(top_p)) {
        return inner;
      } else {
        return al_cat("(", inner, ")");
      }
    } else if ((al_equal(hs, "i64-vec") || al_equal(hs, "i32-vec") || al_equal(hs, "u8-vec")) &&
      (tlen == int64_t{1}) &&
      al_truthy(xal_t21c_len_slot_k_p(al_head(targs)))) {
      if (al_truthy(top_p)) {
        return "List Int";
      } else {
        return "(List Int)";
      }
    } else if ((al_equal(hs, "f32-vec") || al_equal(hs, "f64-vec")) &&
      (tlen == int64_t{1}) &&
      al_truthy(xal_t21c_len_slot_k_p(al_head(targs)))) {
      if (al_truthy(top_p)) {
        return "List Float";
      } else {
        return "(List Float)";
      }
    } else if ((al_equal(hs, "vec") && ((tlen == int64_t{1}) || (tlen == int64_t{2}))) ||
      ((al_equal(hs, "pvec") || al_equal(hs, "?") || al_equal(hs, "pid")) && (tlen == int64_t{1})) ||
      ((al_equal(hs, "map") || al_equal(hs, "pair")) && (tlen == int64_t{2})) ||
      ((al_equal(hs, "tuple") || al_equal(hs, "values")) && (tlen >= int64_t{1})) ||
      (al_equal(hs, "or") && (tlen >= int64_t{2}))) {
      return "AVal";
    } else if ((!al_is_null(dmap)) &&
      al_has(dmap, hd) &&
      (tlen == xal_proper_list_len(xal_darec_all_params(al_get(dmap, hd))))) {
      const auto base = xal_lean_type_ident(hd);
      const auto vtargs = xal_filter_type_args(targs, xal_darec_all_params(al_get(dmap, hd)), nullptr);
      const auto astrs = xal_type_to_lean_args(vtargs, tpset, smap, dmap, nullptr);
      if (al_is_null(astrs)) {
        return base;
      } else {
        const auto inner = al_cat(base, " ", xal_join(astrs, " "));
        if (al_truthy(top_p)) {
          return inner;
        } else {
          return al_cat("(", inner, ")");
        }
      }
    } else if ((!al_is_null(smap)) &&
      al_has(smap, hd) &&
      al_truthy(al_at_c<3>(al_get(smap, hd))) &&
      (tlen == xal_proper_list_len(xal_srec_all_params(al_get(smap, hd))))) {
      const auto base = xal_lean_type_ident(hd);
      const auto vtargs = xal_filter_type_args(targs, xal_srec_all_params(al_get(smap, hd)), nullptr);
      const auto astrs = xal_type_to_lean_args(vtargs, tpset, smap, dmap, nullptr);
      if (al_is_null(astrs)) {
        return base;
      } else {
        const auto inner = al_cat(base, " ", xal_join(astrs, " "));
        if (al_truthy(top_p)) {
          return inner;
        } else {
          return al_cat("(", inner, ")");
        }
      }
    } else {
      return "AVal";
    }
  } else {
    return "AVal";
  }
}

/// Translates a monomorphic Alien type expression into a parenthesized Lean 4 argument-position type.
[[nodiscard]] AlVal xal_type_to_lean(auto ty, auto smap, auto dmap) {
  return xal_type_to_lean_inner(ty, nullptr, smap, dmap, nullptr);
}

/// Translates a monomorphic Alien type expression into an unparenthesized top-level Lean 4 type.
[[nodiscard]] AlVal xal_type_to_lean_top(auto ty, auto smap, auto dmap) {
  return xal_type_to_lean_inner(ty, nullptr, smap, dmap, true);
}

/// Check Lean `DecidableEq` eligibility, threading the memo through recursive declarations.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_type_decidable_eq_memo(auto ty, auto tpset, auto smap, auto dmap, auto depth, auto memo) {
  if (depth <= int64_t{0}) {
    return std::make_tuple(true, memo);
  } else if (al_is_null(ty)) {
    return std::make_tuple(true, memo);
  } else if (al_is_sym(ty)) {
    if ((!al_is_null(tpset)) && (!(al_is_null(al_member(ty, tpset))))) {
      return std::make_tuple(true, memo);
    } else {
      const auto s = xal_unbang_type_str(ty);
      if (al_equal(s, "f64") ||
        al_equal(s, "float") ||
        al_equal(s, "f32-vec") ||
        al_equal(s, "f64-vec")) {
        return std::make_tuple(nullptr, memo);
      } else if ((!al_is_null(smap)) &&
        al_has(smap, ty) &&
        al_truthy(al_at_c<3>(al_get(smap, ty))) &&
        al_is_null(xal_srec_all_params(al_get(smap, ty)))) {
        return xal_decl_decidable_eq_memo(
          al_sym("struct"),
          al_get(smap, ty),
          smap,
          dmap,
          al_fx_sub(depth, int64_t{1}),
          memo
        );
      } else if ((!al_is_null(dmap)) &&
        al_has(dmap, ty) &&
        al_is_null(xal_darec_all_params(al_get(dmap, ty)))) {
        return xal_decl_decidable_eq_memo(
          al_sym("data"),
          al_get(dmap, ty),
          smap,
          dmap,
          al_fx_sub(depth, int64_t{1}),
          memo
        );
      } else {
        return std::make_tuple(true, memo);
      }
    }
  } else if (al_is_pair(ty) && al_truthy(xal_proper_list_p(ty)) && al_is_sym(al_head(ty))) {
    const auto hd = al_head(ty);
    const auto targs = al_tail(ty);
    const auto tlen = xal_proper_list_len(al_tail(ty));
    const auto hs = xal_unbang_type_str(al_head(ty));
    if (al_equal(al_string_downcase(al_str(hd)), "list") && (tlen == int64_t{1})) {
      return xal_type_decidable_eq_memo(
        al_head(targs),
        tpset,
        smap,
        dmap,
        al_fx_sub(depth, int64_t{1}),
        memo
      );
    } else if ((al_equal(hs, "f32-vec") || al_equal(hs, "f64-vec")) &&
      (tlen == int64_t{1}) &&
      al_truthy(xal_t21c_len_slot_k_p(al_head(targs)))) {
      return std::make_tuple(nullptr, memo);
    } else if ((al_equal(hs, "i64-vec") || al_equal(hs, "i32-vec") || al_equal(hs, "u8-vec")) &&
      (tlen == int64_t{1}) &&
      al_truthy(xal_t21c_len_slot_k_p(al_head(targs)))) {
      return std::make_tuple(true, memo);
    } else if ((al_equal(hs, "vec") && ((tlen == int64_t{1}) || (tlen == int64_t{2}))) ||
      ((al_equal(hs, "pvec") || al_equal(hs, "?") || al_equal(hs, "pid")) && (tlen == int64_t{1})) ||
      ((al_equal(hs, "map") || al_equal(hs, "pair")) && (tlen == int64_t{2})) ||
      ((al_equal(hs, "tuple") || al_equal(hs, "values")) && (tlen >= int64_t{1})) ||
      (al_equal(hs, "or") && (tlen >= int64_t{2}))) {
      return std::make_tuple(true, memo);
    } else if ((!al_is_null(smap)) &&
      al_has(smap, hd) &&
      al_truthy(al_at_c<3>(al_get(smap, hd))) &&
      (tlen == xal_proper_list_len(xal_srec_all_params(al_get(smap, hd))))) {
      const auto vtargs = xal_filter_type_args(targs, xal_srec_all_params(al_get(smap, hd)), nullptr);
      const auto [ok, next] = xal_decl_decidable_eq_memo(
        al_sym("struct"),
        al_get(smap, hd),
        smap,
        dmap,
        al_fx_sub(depth, int64_t{1}),
        memo
      );
      if (al_truthy(ok)) {
        return xal_all_decidable_eq_memo(vtargs, tpset, smap, dmap, al_fx_sub(depth, int64_t{1}), next);
      } else {
        return std::make_tuple(nullptr, next);
      }
    } else if ((!al_is_null(dmap)) &&
      al_has(dmap, hd) &&
      (tlen == xal_proper_list_len(xal_darec_all_params(al_get(dmap, hd))))) {
      const auto vtargs = xal_filter_type_args(targs, xal_darec_all_params(al_get(dmap, hd)), nullptr);
      const auto [ok, next] = xal_decl_decidable_eq_memo(
        al_sym("data"),
        al_get(dmap, hd),
        smap,
        dmap,
        al_fx_sub(depth, int64_t{1}),
        memo
      );
      if (al_truthy(ok)) {
        return xal_all_decidable_eq_memo(vtargs, tpset, smap, dmap, al_fx_sub(depth, int64_t{1}), next);
      } else {
        return std::make_tuple(nullptr, next);
      }
    } else {
      return std::make_tuple(true, memo);
    }
  } else {
    return std::make_tuple(true, memo);
  }
}

/// Cache completed declaration checks only. Remaining depth preserves the original cycle cutoff.
/// Fields use the declaration's own type parameters; caller type arguments are checked separately.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_decl_decidable_eq_memo(auto tag, auto rec, auto smap, auto dmap, auto depth, auto memo) {
  const auto key = al_list(tag, al_at_c<0>(rec), depth);
  const auto hit = al_get(memo, key);
  if (al_is_null(hit)) {
    const auto [ok, next] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_eq(tag, al_sym("struct"))) {
        return xal_all_decidable_eq_memo(al_at_c<2>(rec), al_at_c<4>(rec), smap, dmap, depth, memo);
      } else {
        return xal_data_decidable_eq_memo(al_at_c<1>(rec), al_at_c<2>(rec), smap, dmap, depth, memo);
      }
    }();
    return std::make_tuple(ok, al_put(next, key, (al_truthy(ok) ? al_sym("yes") : al_sym("no"))));
  } else {
    return std::make_tuple(al_eq(hit, al_sym("yes")), memo);
  }
}

/// Check every field in order, keeping memo entries from earlier siblings.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_all_decidable_eq_memo(auto ftypes, auto tpset, auto smap, auto dmap, auto depth, auto memo) {
  if (al_is_null(ftypes)) {
    return std::make_tuple(true, memo);
  } else {
    const auto [ok, next] = xal_type_decidable_eq_memo(al_head(ftypes), tpset, smap, dmap, depth, memo);
    if (al_truthy(ok)) {
      return xal_all_decidable_eq_memo(al_tail(ftypes), tpset, smap, dmap, depth, next);
    } else {
      return std::make_tuple(nullptr, next);
    }
  }
}

/// Check equality eligibility for the fields of a struct using a fresh memo.
[[nodiscard]] AlVal xal_all_decidable_eq_p_with(auto ftypes, auto tpset, auto smap, auto dmap, auto depth) {
  const auto [ok, _memo] = xal_all_decidable_eq_memo(ftypes, tpset, smap, dmap, depth, AlMap{});
  return ok;
}

/// Checks whether all instantiated type-argument kinds support faithful structural `DecidableEq` (excluding bool/float).
[[nodiscard]] AlVal xal_kind_list_decidable_eq_p(auto ks, auto smap, auto dmap) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_eq(al_head(ks), al_sym("bool")) || al_eq(al_head(ks), al_sym("tbool"))) {
    return nullptr;
  } else if (al_truthy(xal_kind_decidable_eq_p(al_head(ks), smap, dmap))) {
    return xal_kind_list_decidable_eq_p(al_tail(ks), smap, dmap);
  } else {
    return nullptr;
  }
}

/// Does a (struct/data) type expression mention `bool` anywhere (transitively)?  Stored bools may hold
/// any truthy value at runtime, so structural equality over them is not modelled by Lean Bool equality.
[[nodiscard]] AlVal xal_tyexpr_has_bool_p(auto ty, auto smap, auto dmap, auto depth) {
  if (depth <= int64_t{0}) {
    return true;
  } else if (al_is_null(ty)) {
    return nullptr;
  } else if (al_is_sym(ty)) {
    const auto s = xal_unbang_type_str(ty);
    if (al_equal(s, "bool")) {
      return true;
    } else if ((!al_is_null(smap)) && al_has(smap, ty) && al_truthy(al_at_c<3>(al_get(smap, ty)))) {
      return xal_tyexpr_list_has_bool_p(
        al_at_c<2>(al_get(smap, ty)),
        smap,
        dmap,
        al_fx_sub(depth, int64_t{1})
      );
    } else if ((!al_is_null(dmap)) && al_has(dmap, ty)) {
      return xal_variants_have_bool_p(
        al_at_c<1>(al_get(dmap, ty)),
        smap,
        dmap,
        al_fx_sub(depth, int64_t{1})
      );
    } else {
      return nullptr;
    }
  } else if (al_is_pair(ty)) {
    return al_or(
      xal_tyexpr_has_bool_p(al_head(ty), smap, dmap, depth),
      [&]() -> AlVal {
        return xal_tyexpr_has_bool_p(al_tail(ty), smap, dmap, depth);
      }
    );
  } else {
    return nullptr;
  }
}

/// Checks whether any type expression in a list transitively contains a `bool` field.
[[nodiscard]] AlVal xal_tyexpr_list_has_bool_p(auto tys, auto smap, auto dmap, auto depth) {
  if (al_is_null(tys)) {
    return nullptr;
  } else if (al_truthy(xal_tyexpr_has_bool_p(al_head(tys), smap, dmap, depth))) {
    return true;
  } else {
    return xal_tyexpr_list_has_bool_p(al_tail(tys), smap, dmap, depth);
  }
}

/// Checks whether any variant of a `data` declaration transitively stores a `bool` field.
[[nodiscard]] AlVal xal_variants_have_bool_p(auto vs, auto smap, auto dmap, auto depth) {
  if (al_is_null(vs)) {
    return nullptr;
  } else if (al_truthy(xal_tyexpr_list_has_bool_p(al_at_c<2>(al_head(vs)), smap, dmap, depth))) {
    return true;
  } else {
    return xal_variants_have_bool_p(al_tail(vs), smap, dmap, depth);
  }
}

/// Determines whether an internal type kind has sound Lean structural equality matching runtime `equal`.
[[nodiscard]] AlVal xal_kind_decidable_eq_p(auto k, auto smap, auto dmap) {
  if (al_eq(k, al_sym("float")) ||
    al_eq(k, al_sym("f32vec")) ||
    al_eq(k, al_sym("f64vec")) ||
    al_eq(k, al_sym("tbool"))) {
    return nullptr;
  } else if (al_truthy(xal_list_kind_p(k))) {
    return al_and(
      (!(al_eq(al_head(al_tail(k)), al_sym("bool")))),
      [&]() -> AlVal {
        return al_and(
          (!(al_eq(al_head(al_tail(k)), al_sym("tbool")))),
          [&]() -> AlVal {
            return xal_kind_decidable_eq_p(al_head(al_tail(k)), smap, dmap);
          }
        );
      }
    );
  } else if (al_is_pair(k) && al_truthy(xaln_tag_p(k, al_sym("struct")))) {
    const auto sn = al_head(al_tail(k));
    const auto targs = xal_kind_targs(k);
    if ((!al_is_null(smap)) && al_has(smap, sn)) {
      return al_and(
        (!(al_truthy(xal_tyexpr_list_has_bool_p(al_at_c<2>(al_get(smap, sn)), smap, dmap, int64_t{16})))),
        [&]() -> AlVal {
          return al_and(
            xal_all_decidable_eq_p_with(
              al_at_c<2>(al_get(smap, sn)),
              al_at_c<4>(al_get(smap, sn)),
              smap,
              dmap,
              int64_t{16}
            ),
            [&]() -> AlVal {
              return xal_kind_list_decidable_eq_p(targs, smap, dmap);
            }
          );
        }
      );
    } else {
      return nullptr;
    }
  } else if (al_is_pair(k) && al_truthy(xaln_tag_p(k, al_sym("data")))) {
    const auto tn = al_head(al_tail(k));
    const auto targs = xal_kind_targs(k);
    if ((!al_is_null(dmap)) && al_has(dmap, tn)) {
      return al_and(
        (!(al_truthy(xal_variants_have_bool_p(al_at_c<1>(al_get(dmap, tn)), smap, dmap, int64_t{16})))),
        [&]() -> AlVal {
          return al_and(
            xal_data_decidable_eq_p_with(
              al_at_c<1>(al_get(dmap, tn)),
              al_at_c<2>(al_get(dmap, tn)),
              smap,
              dmap,
              int64_t{16}
            ),
            [&]() -> AlVal {
              return xal_kind_list_decidable_eq_p(targs, smap, dmap);
            }
          );
        }
      );
    } else {
      return nullptr;
    }
  } else {
    return true;
  }
}

/// Formats parameter types into arrow-separated segments for Lean `/-- Alien type: ... -/` doc comments.
[[nodiscard]] XalStrlist xal_fmt_doc_params_loop(XalSymlist params, std::vector<AlVal> ptypes, auto tpset, auto smap, auto dmap, XalStrlist acc) {
  if (al_is_null(params)) {
    return al_reverse(acc);
  } else {
    const auto pn = xal_lean_ident(al_head(params));
    const auto pt = al_list_head_or(ptypes, nullptr);
    const auto pt_str = xal_type_to_lean_inner(pt, tpset, smap, dmap, true);
    const auto seg = al_cat("(", pn, " : ", pt_str, ") -> ");
    return xal_fmt_doc_params_loop(
      al_tail(params),
      al_if(al_is_pair(ptypes), [&]() { return al_tail(ptypes); }, [&]() { return nullptr; }),
      tpset,
      smap,
      dmap,
      al_cons(seg, acc)
    );
  }
}

/// Emits a Lean doc comment recording the original Alien type signature above typed `AVal` definitions.
[[nodiscard]] AlVal xal_emit_defun_doc(auto d, auto smap, auto dmap) {
  if (al_is_null(al_at_c<5>(d))) {
    return "";
  } else {
    const auto params = al_at_c<1>(d);
    const auto ptypes = al_at_c<3>(d);
    const auto ret_ty = al_at_c<4>(d);
    const auto tpset = al_at_c<12>(d);
    const auto psegs = xal_fmt_doc_params_loop(params, ptypes, tpset, smap, dmap, nullptr);
    const auto rstr = xal_type_to_lean_inner(ret_ty, tpset, smap, dmap, true);
    return al_cat("/-- Alien type: ", al_bytes_concat(psegs), rstr, " -/\n");
  }
}

/// Typed / Untyped Defstruct & Inductive Data ADT Emission
/// Formats generic type parameters as Lean `(T : Type)` declaration binders.
[[nodiscard]] AlVal xal_fmt_tparam_binders_loop(auto tps, auto acc) {
  if (al_is_null(tps)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xal_fmt_tparam_binders_loop(
      al_tail(tps),
      al_cons(al_cat(" (", xal_lean_ident(al_head(tps)), " : Type)"), acc)
    );
  }
}

/// Formats generic type parameters as space-prefixed type arguments for inductive return signatures.
[[nodiscard]] AlVal xal_fmt_tparam_app_loop(auto tps, auto acc) {
  if (al_is_null(tps)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xal_fmt_tparam_app_loop(
      al_tail(tps),
      al_cons(al_cat(" ", xal_lean_ident(al_head(tps))), acc)
    );
  }
}

/// Emits Lean `structure` field declarations (`field : LeanType`) for a typed `defstruct`.
[[nodiscard]] std::string xal_struct_field_lines(XalSymlist fields, std::vector<AlVal> ftypes, auto tpset, auto smap, auto dmap, XalStrlist acc) {
  if (al_is_null(fields)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto fn = xal_lean_ident(al_head(fields));
    const auto ft = al_list_head_or(ftypes, nullptr);
    const auto lt = xal_type_to_lean_inner(ft, tpset, smap, dmap, true);
    const auto ln = al_cat("  ", fn, " : ", lt, "\n");
    return xal_struct_field_lines(
      al_tail(fields),
      al_if(al_is_pair(ftypes), [&]() { return al_tail(ftypes); }, [&]() { return nullptr; }),
      tpset,
      smap,
      dmap,
      al_cons(ln, acc)
    );
  }
}

/// Encodes struct field names as Lean parameter variables for the `AVal` vector constructor.
[[nodiscard]] XalStrlist xal_struct_mk_elems(XalSymlist fields, XalStrlist acc) {
  return xal_rev_append(
    acc,
    xal_list_map(
      [=](auto f) -> AlVal {
        return xal_lean_var(f);
      },
      fields
    )
  );
}

/// Emits `AVal` struct getter (`aVecRef`) and type-guarded functional updater (`aVecSet`) definitions using AOT's layout guard.
[[nodiscard]] AlVal xal_struct_acc_fns(auto sn, auto gpred, auto fields, auto ftypes, auto allow_big, auto tenv_s, auto idx, auto acc) {
  if (al_is_null(fields)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto aname = xal_lean_ident(xal_struct_op_sym_get(sn, al_head(fields)));
    const auto uname = xal_lean_ident(xal_struct_op_sym_set(sn, al_head(fields)));
    const auto istr = al_str(idx);
    const auto ft = al_list_head_or(ftypes, nullptr);
    const auto rref = al_cat("(aVecRef v (AVal.int ", istr, "))");
    const auto rbody = al_if(al_truthy(allow_big), [&]() { return rref; }, [&]() { return xal_aval_wrap_ret_guard_def(ft, rref, tenv_s); });
    const auto adef = al_cat("@[simp] def ", aname, " (v : AVal) : AVal := match v with | AVal.err _ => aVecRef v (AVal.int ", istr, ") | _ => aGuardTy (", gpred, " v) v ", rbody, "\n");
    const auto setv = al_cat("(aVecSet v (AVal.int ", istr, ") nv)");
    const auto uinner = xal_aval_wrap_val_guard(ft, "nv", setv, tenv_s, allow_big);
    const auto udef = al_cat("@[simp] def ", uname, " (v : AVal) (nv : AVal) : AVal := aGuardTy (", gpred, " v) v ", uinner, "\n");
    return xal_struct_acc_fns(
      sn,
      gpred,
      al_tail(fields),
      al_if(al_is_pair(ftypes), [&]() { return al_tail(ftypes); }, [&]() { return nullptr; }),
      allow_big,
      tenv_s,
      al_fx_add(idx, int64_t{1}),
      al_cons(udef, al_cons(adef, acc))
    );
  }
}

/// Builds a list of `_` wildcard patterns matching the field arity of a struct type predicate.
[[nodiscard]] XalStrlist xal_struct_wilds(int64_t n, XalStrlist acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xal_struct_wilds(al_fx_sub(n, int64_t{1}), al_cons("_", acc));
  }
}

/// Emits a Lean `structure` (when typed) plus `AVal` constructor, predicate, getters, and `-with-` updaters.
[[nodiscard]] AlVal xal_emit_struct(auto srec, auto smap, auto dmap) {
  const auto sn = al_at_c<0>(srec);
  const auto pname = xal_lean_type_ident(sn);
  const auto fields = al_at_c<1>(srec);
  const auto ftypes = al_at_c<2>(srec);
  const auto has_t = al_at_c<3>(srec);
  const auto tparams = al_at_c<4>(srec);
  const auto tp_bind = xal_fmt_tparam_binders_loop(tparams, nullptr);
  const auto tag = al_cat("__struct_", al_str(sn));
  const auto nf = xal_proper_list_len(fields);
  const auto sdef = [&]() -> AlVal {
    if (al_truthy(has_t)) {
      const auto der = (al_truthy(xal_all_decidable_eq_p_with(ftypes, tparams, smap, dmap, int64_t{16})) ? "deriving Repr, DecidableEq\n\n" : "deriving Repr\n\n");
      return al_cat("structure ", pname, tp_bind, " where\n", xal_struct_field_lines(fields, ftypes, tparams, smap, dmap, nullptr), "  ", der);
    } else {
      return "";
    }
  }();
  const auto mk_lname = xal_lean_ident(xal_struct_op_sym_make(sn));
  const auto p_lname = xal_lean_ident(xal_struct_op_sym_pred(sn));
  const auto mk_pstr = xal_fmt_params_loop(fields, "AVal", nullptr);
  const auto field_vars = xal_struct_mk_elems(fields, nullptr);
  const auto tenv_s = std::vector<AlVal>{smap, dmap, nullptr, nullptr, tparams};
  const auto is_raw_i64 = xal_struct_raw_i64_p(srec);
  const auto is_raw_f64 = xal_struct_raw_f64_p(srec);
  const auto allow_big = is_raw_i64;
  const auto mk_val = [&]() -> AlVal {
    if (al_truthy(is_raw_i64)) {
      return al_cat("(AVal.rawStruct 0 ", xal_lean_str(tag), " [", xal_join(field_vars, ", "), "])");
    } else if (al_truthy(is_raw_f64)) {
      return al_cat("(AVal.rawStruct 1 ", xal_lean_str(tag), " [", xal_join(field_vars, ", "), "])");
    } else {
      return al_cat("(AVal.vec [", xal_join(al_cons(al_cat("AVal.sym ", xal_lean_str(tag)), field_vars), ", "), "])");
    }
  }();
  const auto mk_body = xal_field_conds(ftypes, field_vars, mk_val, tenv_s, allow_big);
  const auto mk_def = al_if((al_len(mk_pstr) == int64_t{0}), [&]() { return al_cat("@[simp] def ", mk_lname, " : AVal := ", mk_body, "\n"); }, [&]() { return al_cat("@[simp] def ", mk_lname, " ", mk_pstr, " : AVal := ", mk_body, "\n"); });
  const auto wilds = xal_struct_wilds(nf, nullptr);
  const auto pat_elems = al_cons(al_cat("AVal.sym ", xal_lean_str(tag)), wilds);
  const auto p_def = [&]() -> AlVal {
    if (al_truthy(is_raw_i64)) {
      return al_cat("@[simp] def ", p_lname, " : AVal -> AVal\n", "  | AVal.rawStruct 0 ", xal_lean_str(tag), " [", xal_join(wilds, ", "), "] => aTrue\n", "  | _ => AVal.nil\n");
    } else if (al_truthy(is_raw_f64)) {
      return al_cat("@[simp] def ", p_lname, " : AVal -> AVal\n", "  | AVal.rawStruct 1 ", xal_lean_str(tag), " [", xal_join(wilds, ", "), "] => aTrue\n", "  | _ => AVal.nil\n");
    } else {
      return al_cat("@[simp] def ", p_lname, " : AVal -> AVal\n", "  | AVal.vec [", xal_join(pat_elems, ", "), "] => aTrue\n", "  | _ => AVal.nil\n");
    }
  }();
  const auto gpred = xal_struct_guard_pred(sn, srec);
  const auto fdefs = xal_struct_acc_fns(sn, gpred, fields, ftypes, allow_big, tenv_s, int64_t{1}, nullptr);
  if (al_truthy(xal_t21a_nt_srec_p(srec))) {
    return al_cat(sdef, xal_t21a_emit_nt_aval(srec, smap, dmap));
  } else {
    return al_cat(sdef, mk_def, p_def, fdefs, "\n");
  }
}

/// Formats an ADT variant's fields as Lean `(field : Type)` ctor params, renaming a binder that spells a type
/// parameter (it would capture it in the result type, e.g. `(Err (err err))`; fields are positional).
[[nodiscard]] XalStrlist xal_data_ctor_params(XalSymlist fields, std::vector<AlVal> ftypes, auto tpset, auto smap, auto dmap, XalStrlist acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    const auto fn0 = xal_lean_ident(al_head(fields));
    const auto fn = al_if(al_truthy(xal_tparam_ident_clash_p(fn0, tpset)), [&]() { return al_cat("__xal_f_", fn0); }, [&]() { return fn0; });
    const auto ft = al_list_head_or(ftypes, nullptr);
    const auto lt = xal_type_to_lean_inner(ft, tpset, smap, dmap, true);
    const auto seg = al_cat("(", fn, " : ", lt, ")");
    return xal_data_ctor_params(
      al_tail(fields),
      al_if(al_is_pair(ftypes), [&]() { return al_tail(ftypes); }, [&]() { return nullptr; }),
      tpset,
      smap,
      dmap,
      al_cons(seg, acc)
    );
  }
}

/// Does a Lean identifier coincide with the Lean name of one of a declaration's type parameters?
[[nodiscard]] AlVal xal_tparam_ident_clash_p(auto ident, auto tps) {
  if (!al_is_pair(tps)) {
    return nullptr;
  } else if (al_equal(ident, xal_lean_ident(al_head(tps)))) {
    return true;
  } else {
    return xal_tparam_ident_clash_p(ident, al_tail(tps));
  }
}

/// Emits all `| Ctor ... : TypeName` constructor lines of a Lean `inductive` ADT declaration.
[[nodiscard]] AlVal xal_data_variant_lines(auto tret_str, auto vs, auto tpset, auto smap, auto dmap, auto acc) {
  if (al_is_null(vs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto v = al_head(vs);
    const auto vn = xal_lean_variant_ident(al_at_c<0>(v));
    const auto fields = al_at_c<1>(v);
    const auto ftypes = al_at_c<2>(v);
    const auto pstrs = xal_data_ctor_params(fields, ftypes, tpset, smap, dmap, nullptr);
    const auto line = al_if(al_is_null(pstrs), [&]() { return al_cat("  | ", vn, " : ", tret_str, "\n"); }, [&]() { return al_cat("  | ", vn, " ", xal_join(pstrs, " "), " : ", tret_str, "\n"); });
    return xal_data_variant_lines(tret_str, al_tail(vs), tpset, smap, dmap, al_cons(line, acc));
  }
}

/// Check all variants, sharing completed type checks across their fields.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_data_decidable_eq_memo(auto vs, auto tpset, auto smap, auto dmap, auto depth, auto memo) {
  if (al_is_null(vs)) {
    return std::make_tuple(true, memo);
  } else {
    const auto [ok, next] = xal_all_decidable_eq_memo(al_at_c<2>(al_head(vs)), tpset, smap, dmap, depth, memo);
    if (al_truthy(ok)) {
      return xal_data_decidable_eq_memo(al_tail(vs), tpset, smap, dmap, depth, next);
    } else {
      return std::make_tuple(nullptr, next);
    }
  }
}

/// Check equality eligibility for an inductive type using a fresh memo.
[[nodiscard]] AlVal xal_data_decidable_eq_p_with(auto vs, auto tpset, auto smap, auto dmap, auto depth) {
  const auto [ok, _memo] = xal_data_decidable_eq_memo(vs, tpset, smap, dmap, depth, AlMap{});
  return ok;
}

/// Emits a Lean `inductive` declaration (with `Repr` and optional `DecidableEq`) for an Alien `data` type.
[[nodiscard]] AlVal xal_emit_data(auto darec, auto smap, auto dmap) {
  const auto tn = al_at_c<0>(darec);
  const auto tname_str = xal_lean_type_ident(tn);
  const auto vs = al_at_c<1>(darec);
  const auto tparams = al_at_c<2>(darec);
  const auto tp_bind = xal_fmt_tparam_binders_loop(tparams, nullptr);
  const auto tret_str = al_cat(tname_str, xal_fmt_tparam_app_loop(tparams, nullptr));
  const auto der = (al_truthy(xal_data_decidable_eq_p_with(vs, tparams, smap, dmap, int64_t{16})) ? "  deriving Repr, DecidableEq\n\n" : "  deriving Repr\n\n");
  return al_cat("inductive ", tname_str, tp_bind, " where\n", xal_data_variant_lines(tret_str, vs, tparams, smap, dmap, nullptr), der);
}

/// Emits all topologically sorted struct and data declarations in dependency order.
[[nodiscard]] AlVal xal_emit_type_decls_loop(auto tdecls, auto smap, auto dmap, auto acc) {
  if (al_is_null(tdecls)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto td = al_head(tdecls);
    const auto s = al_if(al_truthy(xaln_tag_p(td, al_sym("data"))), [&]() { return xal_emit_data(al_tail(td), smap, dmap); }, [&]() { return xal_emit_struct(al_tail(td), smap, dmap); });
    return xal_emit_type_decls_loop(al_tail(tdecls), smap, dmap, al_cons(s, acc));
  }
}

/// Non-zero divisor tracking inside vt (integer keys 0=nz-int, 1=nz-fx, disjoint from symbol keys)
/// Retrieves the map of symbols proven nonzero (either unbounded int or mod-2^61 fixnum) from the value-typing env.
[[nodiscard]] std::unordered_map<AlVal, AlVal> xal_vt_get_nz_map(std::unordered_map<AlVal, AlVal> vt, bool is_fx) {
  return al_narrow<std::unordered_map<AlVal, AlVal>>(al_map_get_or(vt, (is_fx ? int64_t{1} : int64_t{0}), AlMap{}));
}

/// Tests whether a variable symbol is statically known to be nonzero in the current branch.
[[nodiscard]] bool xal_vt_is_nz_p(std::unordered_map<AlVal, AlVal> vt, AlVal sym, bool is_fx) {
  return (al_is_sym(sym) && al_has(xal_vt_get_nz_map(vt, is_fx), sym));
}

/// Records that a variable symbol is proven nonzero under the current branch condition.
[[nodiscard]] std::unordered_map<AlVal, AlVal> xal_vt_mark_nz(std::unordered_map<AlVal, AlVal> vt, AlVal sym, bool is_fx) {
  const auto k = (is_fx ? int64_t{1} : int64_t{0});
  return al_put(vt, k, al_put(xal_vt_get_nz_map(vt, is_fx), sym, true));
}

/// Retrieves the map of variables proven to lie inside the 61-bit signed fixnum range from `vt`.
[[nodiscard]] std::unordered_map<AlVal, AlVal> xal_vt_get_fix_map(std::unordered_map<AlVal, AlVal> vt) {
  return al_narrow<std::unordered_map<AlVal, AlVal>>(al_map_get_or(vt, int64_t{2}, AlMap{}));
}

/// Tests whether a variable is statically known to be a valid 61-bit fixnum.
[[nodiscard]] bool xal_vt_is_fix_p(std::unordered_map<AlVal, AlVal> vt, AlVal sym) {
  return (al_is_sym(sym) && al_has(xal_vt_get_fix_map(vt), sym));
}

/// Records that a variable is proven to be within the 61-bit signed fixnum range.
[[nodiscard]] std::unordered_map<AlVal, AlVal> xal_vt_mark_fix(std::unordered_map<AlVal, AlVal> vt, AlVal sym) {
  return al_put(vt, int64_t{2}, al_put(xal_vt_get_fix_map(vt), sym, true));
}

/// Records that a variable's declared type is the exact arbitrary-precision `int`, which carries NO fix61
/// range: such a variable may hold a bigint at runtime, so no wrap/trap assumption is available for it.
[[nodiscard]] std::unordered_map<AlVal, AlVal> xal_vt_mark_exact_int(std::unordered_map<AlVal, AlVal> vt, AlVal sym) {
  return al_put(vt, int64_t{16}, al_put(al_map_get_or(vt, int64_t{16}, AlMap{}), sym, true));
}

/// Tests whether a variable was declared with the exact arbitrary-precision `int` type.
[[nodiscard]] bool xal_vt_is_exact_int_p(std::unordered_map<AlVal, AlVal> vt, AlVal sym) {
  return (al_is_sym(sym) && al_has(al_map_get_or(vt, int64_t{16}, AlMap{}), sym));
}

/// Vector bounds & integer interval tracking inside vt (integer keys:
/// 3=nonneg, 4=cap-ok(i64vec), 5=lt-vlen/lt-sym alist, 6=vlen-min map,
/// 7=vlen-alias alist, 9=int-bounds map, 10=le-vlen/le-sym alist,
/// 11=vlen-exact map, 12=eq-vlen-pairs alist, 13=vlen-sym map, 14=fn ret-vlens map,
/// 15=i64-returning typed fns map)
/// Maximum safe element count (2^25) accepted for `i64-vec-make` without risking runtime allocation traps.
[[nodiscard]] AlVal xal_i64vec_max_len() {
  return int64_t{33554432};
}

/// Maximum safe element count accepted for `i32-vec-make` in typed vector bounds tracking.
[[nodiscard]] AlVal xal_i32vec_max_len() {
  return int64_t{134217724};
}

/// Maximum safe element count accepted for `f32-vec-make` in typed vector bounds tracking.
[[nodiscard]] AlVal xal_f32vec_max_len() {
  return int64_t{134217724};
}

/// Maximum safe element count (2^28) accepted for `u8-vec-make` in typed vector bounds tracking.
[[nodiscard]] AlVal xal_u8vec_max_len() {
  return int64_t{268435456};
}

/// Lowest packed i64 lane, used to bound writes and reads in the extractor.
[[nodiscard]] AlVal xal_i64_min_val() {
  return int64_t{-9223372036854775807LL-1};
}

/// Highest packed i64 lane, used to bound writes and reads in the extractor.
[[nodiscard]] AlVal xal_i64_max_val() {
  return int64_t{9223372036854775807LL};
}

/// Minimum signed 32-bit integer value (-2^31) used by i32 interval and wrapping checks.
[[nodiscard]] AlVal xal_i32_min_val() {
  return (int64_t{0} - int64_t{2147483648LL});
}

/// Maximum signed 32-bit integer value (2^31 - 1) used by i32 interval and wrapping checks.
[[nodiscard]] AlVal xal_i32_max_val() {
  return int64_t{2147483647};
}

/// Fetches a keyed sub-map from the `vt` refinement environment, defaulting to an empty map.
[[nodiscard]] std::unordered_map<AlVal, AlVal> xal_vt_get_map_k(std::unordered_map<AlVal, AlVal> vt, int64_t k) {
  return al_narrow<std::unordered_map<AlVal, AlVal>>(al_map_get_or(vt, k, AlMap{}));
}

/// Fetches a keyed association list (e.g. `<`/`<=` length relations) from the `vt` refinement environment.
[[nodiscard]] AlVal xal_vt_get_list_k(auto vt, auto k) {
  return al_get(vt, k);
}

/// Tests whether a variable is statically known to be non-negative in `vt`.
[[nodiscard]] AlVal xal_vt_is_nonneg_p(auto vt, auto sym) {
  return (al_is_sym(sym) &&
    al_has(xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{3}), sym));
}

/// Records a non-negativity fact for a variable in `vt`.
[[nodiscard]] AlVal xal_vt_mark_nonneg(auto vt, auto sym) {
  return al_put(vt, int64_t{3}, al_put(xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{3}), sym, true));
}

/// Tests whether a variable is known to be within the safe `i64-vec` capacity cap.
[[nodiscard]] AlVal xal_vt_is_cap_ok_p(auto vt, auto sym) {
  return (al_is_sym(sym) &&
    al_has(xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{4}), sym));
}

/// Marks a variable as bounded below the `i64-vec` allocation limit.
[[nodiscard]] AlVal xal_vt_mark_cap_ok(auto vt, auto sym) {
  return al_put(vt, int64_t{4}, al_put(xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{4}), sym, true));
}

/// Checks whether an `(a . b)` symbol pair appears in a relational fact list.
[[nodiscard]] AlVal xal_alist_has_pair_p(auto xs, auto a, auto b) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto p = al_head(xs);
    if (al_truthy(xaln_tag_p(p, a)) && al_eq(al_tail(p), b)) {
      return true;
    } else {
      return xal_alist_has_pair_p(al_tail(xs), a, b);
    }
  }
}

/// Drops every relational pair mentioning a shadowed symbol from a `vt` association list.
[[nodiscard]] AlVal xal_alist_drop_sym(auto xs, auto sym, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(xs);
    if (al_truthy(xaln_tag_p(p, sym)) || al_eq(al_tail(p), sym)) {
      return xal_alist_drop_sym(al_tail(xs), sym, acc);
    } else {
      return xal_alist_drop_sym(al_tail(xs), sym, al_cons(p, acc));
    }
  }
}

/// Looks up the target symbol associated with a key in a `vt` association list (e.g. vector length aliases).
[[nodiscard]] AlVal xal_alist_get_sym(auto xs, auto sym) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xaln_tag_p(al_head(xs), sym))) {
    return al_tail(al_head(xs));
  } else {
    return xal_alist_get_sym(al_tail(xs), sym);
  }
}

/// Records the strict inequality `isym < len(vsym)` (or `isym < sym`) in `vt` for vector bounds proofs.
[[nodiscard]] AlVal xal_vt_mark_lt_vlen(auto vt, auto isym, auto vsym) {
  const auto xs = xal_vt_get_list_k(vt, int64_t{5});
  if (al_truthy(xal_alist_has_pair_p(xs, isym, vsym))) {
    return vt;
  } else {
    return al_put(vt, int64_t{5}, al_cons(al_cons(isym, vsym), xs));
  }
}

/// Queries whether `isym` is statically known to be strictly less than `vsym`'s length.
[[nodiscard]] AlVal xal_vt_is_lt_vlen_p(auto vt, auto isym, auto vsym) {
  return al_and(
    al_is_sym(isym),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(vsym),
        [&]() -> AlVal {
          return xal_alist_has_pair_p(xal_vt_get_list_k(vt, int64_t{5}), isym, vsym);
        }
      );
    }
  );
}

/// Records the non-strict inequality `isym <= len(vsym)` (or `isym <= sym`) in `vt`.
[[nodiscard]] AlVal xal_vt_mark_le_vlen(auto vt, auto isym, auto vsym) {
  const auto xs = xal_vt_get_list_k(vt, int64_t{10});
  if (al_truthy(xal_alist_has_pair_p(xs, isym, vsym))) {
    return vt;
  } else {
    return al_put(vt, int64_t{10}, al_cons(al_cons(isym, vsym), xs));
  }
}

/// Queries whether `isym` is known to be `<=` (or `<`) `vsym`'s length.
[[nodiscard]] AlVal xal_vt_is_le_vlen_p(auto vt, auto isym, auto vsym) {
  return al_and(
    al_is_sym(isym),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(vsym),
        [&]() -> AlVal {
          return al_or(
            xal_alist_has_pair_p(xal_vt_get_list_k(vt, int64_t{10}), isym, vsym),
            [&]() -> AlVal {
              return xal_alist_has_pair_p(xal_vt_get_list_k(vt, int64_t{5}), isym, vsym);
            }
          );
        }
      );
    }
  );
}

/// Returns the statically known minimum length of a vector symbol, defaulting to 0.
[[nodiscard]] AlVal xal_vt_get_vlen_min(auto vt, auto vsym) {
  if (!al_is_sym(vsym)) {
    return int64_t{0};
  } else {
    const auto v = al_get(xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{6}), vsym);
    if (al_is_null(v)) {
      return int64_t{0};
    } else {
      return v;
    }
  }
}

/// Tightens the known minimum length of a vector symbol monotonically in `vt`.
[[nodiscard]] AlVal xal_vt_mark_vlen_min(auto vt, auto vsym, auto k) {
  const auto m = xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{6});
  const auto cur = al_get(m, vsym);
  const auto best = al_if(((!al_is_null(cur)) && (cur >= k)), [&]() { return cur; }, [&]() { return k; });
  return al_put(vt, int64_t{6}, al_put(m, vsym, best));
}

/// Returns the statically known exact length of a vector symbol, or nil if unknown.
[[nodiscard]] AlVal xal_vt_get_vlen_exact(auto vt, auto vsym) {
  if (!al_is_sym(vsym)) {
    return nullptr;
  } else {
    return al_get(xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{11}), vsym);
  }
}

/// Records an exact known length for a vector symbol and updates its minimum-length bound.
[[nodiscard]] AlVal xal_vt_mark_vlen_exact(auto vt, auto vsym, auto k) {
  const auto vt1 = xal_vt_mark_vlen_min(vt, vsym, k);
  return al_put(vt1, int64_t{11}, al_put(xal_vt_get_map_k(vt1, int64_t{11}), vsym, k));
}

/// Records that a bound vector symbol shares the same length as an existing base vector symbol.
[[nodiscard]] AlVal xal_vt_mark_vlen_alias(auto vt, auto asym, auto tsym) {
  const auto xs = xal_vt_get_list_k(vt, int64_t{7});
  return al_put(vt, int64_t{7}, al_cons(al_cons(asym, tsym), xs));
}

/// Records that two vector symbols have equal length and propagates any known exact length between them.
[[nodiscard]] AlVal xal_vt_mark_eq_vlen(auto vt, auto a, auto b) {
  if ((!al_is_sym(a)) || (!al_is_sym(b)) || al_eq(a, b)) {
    return vt;
  } else {
    const auto xs = xal_vt_get_list_k(vt, int64_t{12});
    const auto vt1 = al_if((al_truthy(xal_alist_has_pair_p(xs, a, b)) || al_truthy(xal_alist_has_pair_p(xs, b, a))), [&]() { return vt; }, [&]() { return al_put(vt, int64_t{12}, al_cons(al_cons(a, b), xs)); });
    const auto ea = xal_vt_get_vlen_exact(vt1, a);
    const auto eb = xal_vt_get_vlen_exact(vt1, b);
    if (!al_is_null(ea)) {
      return xal_vt_mark_vlen_exact(vt1, b, ea);
    } else if (!al_is_null(eb)) {
      return xal_vt_mark_vlen_exact(vt1, a, eb);
    } else {
      return vt1;
    }
  }
}

/// Returns the integer variable symbol known to equal a vector's length, if any.
[[nodiscard]] AlVal xal_vt_get_vlen_sym(auto vt, auto vsym) {
  if (!al_is_sym(vsym)) {
    return nullptr;
  } else {
    return al_get(xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{13}), vsym);
  }
}

/// Links a vector with every other vector bound to the same symbolic length variable via `eq-vlen`.
[[nodiscard]] AlVal xal_vt_link_vlen_sym_loop(auto keys, auto m, auto vsym, auto lsym, auto vt) {
  if (al_is_null(keys)) {
    return vt;
  } else {
    const auto k = al_head(keys);
    const auto vt1 = al_if(((!(al_eq(k, vsym))) && al_eq(al_get(m, k), lsym)), [&]() { return xal_vt_mark_eq_vlen(vt, vsym, k); }, [&]() { return vt; });
    return xal_vt_link_vlen_sym_loop(al_tail(keys), m, vsym, lsym, vt1);
  }
}

/// Associates a vector with its symbolic length variable and equates it with peer vectors sharing that variable.
[[nodiscard]] AlVal xal_vt_mark_vlen_sym(auto vt, auto vsym, auto lsym) {
  if ((!al_is_sym(vsym)) || (!al_is_sym(lsym))) {
    return vt;
  } else {
    const auto m = xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{13});
    const auto m1 = al_put(m, vsym, lsym);
    const auto vt1 = al_put(vt, int64_t{13}, m1);
    return xal_vt_link_vlen_sym_loop(al_map_keys(m1), m1, vsym, lsym, vt1);
  }
}

/// Returns the `(lo . hi)` integer interval for a symbol, incorporating nonneg and capacity flags.
[[nodiscard]] AlVal xal_vt_get_ibound(auto vt, auto sym) {
  if (!al_is_sym(sym)) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto b = al_get(xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{9}), sym);
    const auto lo0 = al_if(al_is_null(b), [&]() { return nullptr; }, [&]() { return al_head(b); });
    const auto hi0 = al_if(al_is_null(b), [&]() { return nullptr; }, [&]() { return al_tail(b); });
    const auto lo1 = al_if((al_is_null(lo0) && al_truthy(xal_vt_is_nonneg_p(vt, sym))), [&]() { return int64_t{0}; }, [&]() { return lo0; });
    const auto hi1 = al_if((al_is_null(hi0) && al_truthy(xal_vt_is_cap_ok_p(vt, sym))), [&]() { return xal_i64vec_max_len(); }, [&]() { return hi0; });
    return al_cons(lo1, hi1);
  }
}

/// Intersects a symbol's integer interval with `[nlo, nhi]` and updates derived nonneg and capacity flags.
[[nodiscard]] AlVal xal_vt_refine_ibound(auto vt, auto sym, auto nlo, auto nhi) {
  if (!al_is_sym(sym)) {
    return vt;
  } else {
    const auto cur = xal_vt_get_ibound(vt, sym);
    const auto clo = al_head(cur);
    const auto chi = al_tail(cur);
    const auto lo = [&]() -> AlVal {
      if (al_is_null(nlo)) {
        return clo;
      } else if (al_is_null(clo)) {
        return nlo;
      } else if (clo >= nlo) {
        return clo;
      } else {
        return nlo;
      }
    }();
    const auto hi = [&]() -> AlVal {
      if (al_is_null(nhi)) {
        return chi;
      } else if (al_is_null(chi)) {
        return nhi;
      } else if (chi <= nhi) {
        return chi;
      } else {
        return nhi;
      }
    }();
    const auto vt1 = al_put(vt, int64_t{9}, al_put(xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{9}), sym, al_cons(lo, hi)));
    const auto vt2 = al_if(((!al_is_null(lo)) && (lo >= int64_t{0})), [&]() { return xal_vt_mark_nonneg(vt1, sym); }, [&]() { return vt1; });
    if ((!al_is_null(hi)) && (hi <= xal_i64vec_max_len())) {
      return xal_vt_mark_cap_ok(vt2, sym);
    } else {
      return vt2;
    }
  }
}

/// Removes any `vlen-sym` entry whose vector key or length-variable value is shadowed by a new binding.
[[nodiscard]] AlVal xal_map_drop_vlen_sym_val(auto keys, auto m, auto sym, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    const auto v = al_get(m, k);
    if (al_eq(k, sym) || al_eq(v, sym)) {
      return xal_map_drop_vlen_sym_val(al_tail(keys), m, sym, acc);
    } else {
      return xal_map_drop_vlen_sym_val(al_tail(keys), m, sym, al_put(acc, k, v));
    }
  }
}

/// Invalidates all refinement facts (nonzero, fixnum, bounds, length aliases) mentioning a newly shadowed variable.
[[nodiscard]] AlVal xal_vt_clear_nz(auto vt, auto sym) {
  const auto m0 = xal_vt_get_nz_map(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), false);
  const auto m1 = xal_vt_get_nz_map(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), true);
  const auto m2 = xal_vt_get_fix_map(al_narrow<std::unordered_map<AlVal, AlVal>>(vt));
  const auto m3 = xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{3});
  const auto m4 = xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{4});
  const auto l5 = xal_vt_get_list_k(vt, int64_t{5});
  const auto m6 = xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{6});
  const auto l7 = xal_vt_get_list_k(vt, int64_t{7});
  const auto m9 = xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{9});
  const auto l10 = xal_vt_get_list_k(vt, int64_t{10});
  const auto m11 = xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{11});
  const auto l12 = xal_vt_get_list_k(vt, int64_t{12});
  const auto m13 = xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{13});
  const auto vt1 = al_if(al_has(m0, sym), [&]() { return al_put(vt, int64_t{0}, al_del(m0, sym)); }, [&]() { return vt; });
  const auto vt2 = al_if(al_has(m1, sym), [&]() { return al_put(vt1, int64_t{1}, al_del(m1, sym)); }, [&]() { return vt1; });
  const auto vt3 = al_if(al_has(m2, sym), [&]() { return al_put(vt2, int64_t{2}, al_del(m2, sym)); }, [&]() { return vt2; });
  const auto vt4 = al_if(al_has(m3, sym), [&]() { return al_put(vt3, int64_t{3}, al_del(m3, sym)); }, [&]() { return vt3; });
  const auto vt5 = al_if(al_has(m4, sym), [&]() { return al_put(vt4, int64_t{4}, al_del(m4, sym)); }, [&]() { return vt4; });
  const auto vt6 = al_if(al_is_null(l5), [&]() { return vt5; }, [&]() { return al_put(vt5, int64_t{5}, xal_alist_drop_sym(l5, sym, nullptr)); });
  const auto vt7 = al_if(al_has(m6, sym), [&]() { return al_put(vt6, int64_t{6}, al_del(m6, sym)); }, [&]() { return vt6; });
  const auto vt8 = al_if(al_is_null(l7), [&]() { return vt7; }, [&]() { return al_put(vt7, int64_t{7}, xal_alist_drop_sym(l7, sym, nullptr)); });
  const auto vt9 = al_if(al_has(m9, sym), [&]() { return al_put(vt8, int64_t{9}, al_del(m9, sym)); }, [&]() { return vt8; });
  const auto vt10 = al_if(al_is_null(l10), [&]() { return vt9; }, [&]() { return al_put(vt9, int64_t{10}, xal_alist_drop_sym(l10, sym, nullptr)); });
  const auto vt11 = al_if(al_has(m11, sym), [&]() { return al_put(vt10, int64_t{11}, al_del(m11, sym)); }, [&]() { return vt10; });
  const auto vt12 = al_if(al_is_null(l12), [&]() { return vt11; }, [&]() { return al_put(vt11, int64_t{12}, xal_alist_drop_sym(l12, sym, nullptr)); });
  const auto vt13 = al_if(al_list_empty(al_map_keys(m13)), [&]() { return vt12; }, [&]() { return al_put(vt12, int64_t{13}, xal_map_drop_vlen_sym_val(al_map_keys(m13), m13, sym, AlMap{})); });
  const auto vt14 = xal_t18_vt_clear(vt13, sym);
  if (al_has(vt14, sym)) {
    return al_del(vt14, sym);
  } else {
    return vt14;
  }
}

/// Clears refinement facts for a list of newly bound symbols to keep lexical shadowing sound.
[[nodiscard]] AlVal xal_vt_clear_syms(auto vt, auto syms) {
  if (al_is_null(syms)) {
    return vt;
  } else {
    return xal_vt_clear_syms(xal_vt_clear_nz(vt, al_head(syms)), al_tail(syms));
  }
}

/// Binds a variable to a type kind in `vt` after clearing stale refinement facts for that symbol.
[[nodiscard]] AlVal xal_vt_put_var(auto vt, auto sym, auto kind) {
  return al_put(xal_vt_clear_nz(vt, sym), sym, kind);
}

/// Returns the maximum runtime element capacity associated with a typed vector length primitive.
[[nodiscard]] AlVal xal_vec_len_op_max(auto hd) {
  if (al_eq(hd, al_sym("i64-vec-len"))) {
    return xal_i64vec_max_len();
  } else if (al_eq(hd, al_sym("i32-vec-len")) || al_eq(hd, al_sym("f32-vec-len"))) {
    return xal_i32vec_max_len();
  } else if (al_eq(hd, al_sym("u8-vec-len"))) {
    return xal_u8vec_max_len();
  } else {
    return nullptr;
  }
}

/// Traces length-preserving vector updates (`*-vec-set`, `*-vec-add`, `f32-vec-scale`) back to their base vector symbol.
[[nodiscard]] AlVal xal_vec_base_sym(auto vexpr, auto vt) {
  if (al_is_sym(vexpr)) {
    const auto al = xal_alist_get_sym(xal_vt_get_list_k(vt, int64_t{7}), vexpr);
    if (al_is_null(al)) {
      return vexpr;
    } else {
      return al;
    }
  } else if (al_is_pair(vexpr) && al_truthy(xal_proper_list_p(vexpr))) {
    const auto hd = al_head(vexpr);
    const auto alen = xal_proper_list_len(vexpr);
    if (((al_eq(hd, al_sym("i64-vec-set")) ||
          al_eq(hd, al_sym("i32-vec-set")) ||
          al_eq(hd, al_sym("u8-vec-set")) ||
          al_eq(hd, al_sym("f32-vec-set"))) &&
        (alen == int64_t{4})) ||
      (al_eq(hd, al_sym("vec-set")) &&
        (alen == int64_t{4}) &&
        al_truthy([&]() -> AlVal {
          const auto b = xal_vec_base_sym(al_nth(int64_t{1}, vexpr), vt);
          return ((!al_is_null(b)) &&
            al_is_pair(al_map_get_or(vt, b, nullptr)) &&
            al_eq(al_head(al_map_get_or(vt, b, nullptr)), al_sym("rvec")));
        }())) ||
      ((al_eq(hd, al_sym("i32-vec-add")) ||
          al_eq(hd, al_sym("f32-vec-add")) ||
          al_eq(hd, al_sym("f32-vec-scale"))) &&
        (alen == int64_t{3}))) {
      return xal_vec_base_sym(al_nth(int64_t{1}, vexpr), vt);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Alias delegating base-vector symbol resolution to `xal-vec-base-sym`.
[[nodiscard]] AlVal xal_i64vec_base_sym(auto vexpr, auto vt) {
  return xal_vec_base_sym(vexpr, vt);
}

/// Extracts the underlying vector symbol from a `(len v)` or `(*-vec-len v)` expression.
[[nodiscard]] AlVal xal_vec_len_expr_sym(auto expr, auto vt) {
  if (al_is_pair(expr) &&
    al_truthy(xal_proper_list_p(expr)) &&
    (xal_proper_list_len(expr) == int64_t{2}) &&
    (al_truthy(xaln_tag_p(expr, al_sym("i64-vec-len"))) ||
      al_truthy(xaln_tag_p(expr, al_sym("i32-vec-len"))) ||
      al_truthy(xaln_tag_p(expr, al_sym("u8-vec-len"))) ||
      al_truthy(xaln_tag_p(expr, al_sym("f32-vec-len"))) ||
      al_truthy(xaln_tag_p(expr, al_sym("vec-len"))) ||
      al_truthy(xaln_tag_p(expr, al_sym("len"))))) {
    return xal_vec_base_sym(al_nth(int64_t{1}, expr), vt);
  } else {
    return nullptr;
  }
}

/// Alias delegating length-expression vector symbol extraction to `xal-vec-len-expr-sym`.
[[nodiscard]] AlVal xal_i64vec_len_expr_sym(auto expr, auto vt) {
  return xal_vec_len_expr_sym(expr, vt);
}

/// Extracts an integer constant value from a numeric literal or unary `(- n)` literal.
[[nodiscard]] AlVal xal_const_int_val(auto e) {
  if (al_is_int(e)) {
    return e;
  } else if (al_is_pair(e) &&
    al_truthy(xaln_tag_p(e, al_sym("-"))) &&
    al_is_pair(al_tail(e)) &&
    al_is_null(al_tail(al_tail(e))) &&
    al_is_int(al_head(al_tail(e)))) {
    return (int64_t{0} - al_head(al_tail(e)));
  } else {
    return nullptr;
  }
}

/// Ensures a constant used in fixnum comparison refinement lies within the 61-bit signed fixnum range.
[[nodiscard]] AlVal xal_safe_const_for_cmp(auto c, auto is_fx) {
  return al_and(
    al_is_int(c),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        if (al_truthy(is_fx)) {
          const auto half = xal_fx_half_const();
          return ((c >= (int64_t{0} - half)) && (c < half));
        } else {
          return true;
        }
      }();
    }
  );
}

/// Checks whether a non-nil interval endpoint can soundly refine a fixnum or unbounded integer comparison.
[[nodiscard]] AlVal xal_safe_bound_for_cmp(auto c, auto is_fx) {
  if (al_is_null(c)) {
    return nullptr;
  } else if (al_truthy(is_fx)) {
    return xal_safe_const_for_cmp(c, true);
  } else {
    return true;
  }
}

/// Performs lightweight interval analysis over integer arithmetic, typed vector reads, lengths, and `if` branches.
[[nodiscard]] AlVal xal_expr_ibound(auto expr, auto vt) {
  if (al_is_int(expr)) {
    return al_cons(expr, expr);
  } else if (al_is_sym(expr)) {
    return xal_vt_get_ibound(vt, expr);
  } else if (al_is_pair(expr) && al_truthy(xal_proper_list_p(expr)) && al_is_sym(al_head(expr))) {
    const auto hd = al_head(expr);
    const auto alen = xal_proper_list_len(expr);
    if (al_eq(hd, al_sym("-")) && (alen == int64_t{2})) {
      const auto b = xal_expr_ibound(al_nth(int64_t{1}, expr), vt);
      return al_cons(al_if(al_is_null(al_tail(b)), [&]() { return nullptr; }, [&]() { return (int64_t{0} - al_tail(b)); }), al_if(al_is_null(al_head(b)), [&]() { return nullptr; }, [&]() { return (int64_t{0} - al_head(b)); }));
    } else if (al_eq(hd, al_sym("+")) && (alen == int64_t{3})) {
      const auto ba = xal_expr_ibound(al_nth(int64_t{1}, expr), vt);
      const auto bb = xal_expr_ibound(al_nth(int64_t{2}, expr), vt);
      return al_cons(al_if((al_is_null(al_head(ba)) || al_is_null(al_head(bb))), [&]() { return nullptr; }, [&]() { return (al_head(ba) + al_head(bb)); }), al_if((al_is_null(al_tail(ba)) || al_is_null(al_tail(bb))), [&]() { return nullptr; }, [&]() { return (al_tail(ba) + al_tail(bb)); }));
    } else if (al_eq(hd, al_sym("-")) && (alen == int64_t{3})) {
      const auto ba = xal_expr_ibound(al_nth(int64_t{1}, expr), vt);
      const auto bb = xal_expr_ibound(al_nth(int64_t{2}, expr), vt);
      return al_cons(al_if((al_is_null(al_head(ba)) || al_is_null(al_tail(bb))), [&]() { return nullptr; }, [&]() { return (al_head(ba) - al_tail(bb)); }), al_if((al_is_null(al_tail(ba)) || al_is_null(al_head(bb))), [&]() { return nullptr; }, [&]() { return (al_tail(ba) - al_head(bb)); }));
    } else if (al_eq(hd, al_sym("u8-vec-ref")) && (alen == int64_t{3})) {
      return al_cons(int64_t{0}, int64_t{255});
    } else if (al_eq(hd, al_sym("i64-vec-ref")) && (alen == int64_t{3})) {
      return al_cons(xal_i64_min_val(), xal_i64_max_val());
    } else if (al_eq(hd, al_sym("i32-vec-ref")) && (alen == int64_t{3})) {
      return al_cons(xal_i32_min_val(), xal_i32_max_val());
    } else {
      const auto lmax = al_if((alen == int64_t{2}), [&]() { return xal_vec_len_op_max(hd); }, [&]() { return nullptr; });
      if (!al_is_null(lmax)) {
        const auto r = xal_vec_known_len_range(al_nth(int64_t{1}, expr), vt);
        if (!al_is_null(al_tail(r))) {
          return al_cons(al_tail(r), al_tail(r));
        } else {
          return al_cons(al_head(r), lmax);
        }
      } else if ((al_eq(hd, al_sym("len")) ||
          al_eq(hd, al_sym("length")) ||
          al_eq(hd, al_sym("string-length"))) &&
        (alen == int64_t{2})) {
        return al_cons(int64_t{0}, nullptr);
      } else if (al_eq(hd, al_sym("if")) && (alen == int64_t{4})) {
        const auto bt = xal_expr_ibound(
          al_nth(int64_t{2}, expr),
          xal_vt_add_nz_from_pred(al_nth(int64_t{1}, expr), vt)
        );
        const auto bf = xal_expr_ibound(
          al_nth(int64_t{3}, expr),
          xal_vt_add_nz_from_pred(al_list(al_sym("not"), al_nth(int64_t{1}, expr)), vt)
        );
        const auto lo = [&]() -> AlVal {
          if (al_is_null(al_head(bt)) || al_is_null(al_head(bf))) {
            return nullptr;
          } else if (al_head(bt) <= al_head(bf)) {
            return al_head(bt);
          } else {
            return al_head(bf);
          }
        }();
        const auto hi = [&]() -> AlVal {
          if (al_is_null(al_tail(bt)) || al_is_null(al_tail(bf))) {
            return nullptr;
          } else if (al_tail(bt) >= al_tail(bf)) {
            return al_tail(bt);
          } else {
            return al_tail(bf);
          }
        }();
        return al_cons(lo, hi);
      } else {
        return al_cons(nullptr, nullptr);
      }
    }
  } else {
    return al_cons(nullptr, nullptr);
  }
}

/// Returns the maximum safe allocation length for a typed `*-vec-make` constructor.
[[nodiscard]] AlVal xal_vec_make_max(auto hd) {
  if (al_eq(hd, al_sym("i64-vec-make"))) {
    return xal_i64vec_max_len();
  } else if (al_eq(hd, al_sym("i32-vec-make")) || al_eq(hd, al_sym("f32-vec-make"))) {
    return xal_i32vec_max_len();
  } else if (al_eq(hd, al_sym("u8-vec-make"))) {
    return xal_u8vec_max_len();
  } else {
    return nullptr;
  }
}

/// Extracts compile-time element expressions from a quoted list or `(list ...)` literal for `*-vec-from-list` checks.
[[nodiscard]] AlVal xal_literal_list_elems(auto expr) {
  if (al_is_null(expr)) {
    return al_cons(true, nullptr);
  } else if (al_is_pair(expr) && al_truthy(xal_proper_list_p(expr))) {
    const auto hd = al_head(expr);
    if (al_eq(hd, al_sym("quote")) &&
      al_is_pair(al_tail(expr)) &&
      al_is_null(al_tail(al_tail(expr)))) {
      const auto q = al_head(al_tail(expr));
      if (al_is_null(q) || (al_is_pair(q) && al_truthy(xal_proper_list_p(q)))) {
        return al_cons(true, q);
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else if (al_eq(hd, al_sym("list"))) {
      return al_cons(true, al_tail(expr));
    } else {
      return al_cons(nullptr, nullptr);
    }
  } else {
    return al_cons(nullptr, nullptr);
  }
}

/// Returns the maximum safe length accepted for a typed `*-vec-from-list` constructor.
[[nodiscard]] AlVal xal_vec_from_list_max(auto hd) {
  if (al_eq(hd, al_sym("i64-vec-from-list"))) {
    return xal_i64vec_max_len();
  } else if (al_eq(hd, al_sym("i32-vec-from-list")) || al_eq(hd, al_sym("f32-vec-from-list"))) {
    return xal_i32vec_max_len();
  } else if (al_eq(hd, al_sym("u8-vec-from-list"))) {
    return xal_u8vec_max_len();
  } else {
    return nullptr;
  }
}

/// Computes `(min-len . exact-len)` for a typed vector expression across constructors, aliases, and length-preserving ops.
[[nodiscard]] AlVal xal_vec_known_len_range(auto vexpr, auto vt) {
  if (al_is_sym(vexpr)) {
    const auto al0 = xal_alist_get_sym(xal_vt_get_list_k(vt, int64_t{7}), vexpr);
    const auto al = al_if(al_is_null(al0), [&]() { return vexpr; }, [&]() { return al0; });
    const auto d = xal_vt_get_vlen_min(vt, vexpr);
    const auto a = xal_vt_get_vlen_min(vt, al);
    const auto ml = al_if((d >= a), [&]() { return d; }, [&]() { return a; });
    const auto ed = xal_vt_get_vlen_exact(vt, vexpr);
    const auto ea = xal_vt_get_vlen_exact(vt, al);
    const auto ex = al_if((!al_is_null(ed)), [&]() { return ed; }, [&]() { return ea; });
    const auto ml2 = al_if(((!al_is_null(ex)) && (ex > ml)), [&]() { return ex; }, [&]() { return ml; });
    return al_cons(ml2, ex);
  } else if (al_is_pair(vexpr) && al_truthy(xal_proper_list_p(vexpr))) {
    const auto hd = al_head(vexpr);
    const auto alen = xal_proper_list_len(vexpr);
    const auto mmax = al_if((alen == int64_t{3}), [&]() { return xal_vec_make_max(hd); }, [&]() { return nullptr; });
    if (!al_is_null(mmax)) {
      const auto nb = xal_expr_ibound(al_nth(int64_t{1}, vexpr), vt);
      const auto lo = al_head(nb);
      const auto hi = al_tail(nb);
      if ((!al_is_null(lo)) && (lo >= int64_t{0}) && (!al_is_null(hi)) && (hi <= mmax)) {
        return al_cons(lo, al_if((lo == hi), [&]() { return lo; }, [&]() { return nullptr; }));
      } else {
        return al_cons(int64_t{0}, nullptr);
      }
    } else {
      const auto flmax = al_if((alen == int64_t{2}), [&]() { return xal_vec_from_list_max(hd); }, [&]() { return nullptr; });
      if (!al_is_null(flmax)) {
        const auto lr = xal_literal_list_elems(al_nth(int64_t{1}, vexpr));
        if (al_truthy(al_head(lr))) {
          const auto k = xal_proper_list_len(al_tail(lr));
          if ((k >= int64_t{0}) && (k <= flmax)) {
            return al_cons(k, k);
          } else {
            return al_cons(int64_t{0}, nullptr);
          }
        } else {
          return al_cons(int64_t{0}, nullptr);
        }
      } else if (((al_eq(hd, al_sym("i64-vec-set")) ||
            al_eq(hd, al_sym("i32-vec-set")) ||
            al_eq(hd, al_sym("u8-vec-set")) ||
            al_eq(hd, al_sym("f32-vec-set"))) &&
          (alen == int64_t{4})) ||
        (al_eq(hd, al_sym("f32-vec-scale")) && (alen == int64_t{3}))) {
        return xal_vec_known_len_range(al_nth(int64_t{1}, vexpr), vt);
      } else if ((al_eq(hd, al_sym("i32-vec-add")) || al_eq(hd, al_sym("f32-vec-add"))) &&
        (alen == int64_t{3})) {
        const auto ra = xal_vec_known_len_range(al_nth(int64_t{1}, vexpr), vt);
        const auto rb = xal_vec_known_len_range(al_nth(int64_t{2}, vexpr), vt);
        const auto ml = al_if((al_head(ra) >= al_head(rb)), [&]() { return al_head(ra); }, [&]() { return al_head(rb); });
        const auto ex = al_if((!al_is_null(al_tail(ra))), [&]() { return al_tail(ra); }, [&]() { return al_tail(rb); });
        return al_cons(ml, ex);
      } else if (al_truthy(xal_t21c_vecx_op_p(hd))) {
        return xal_t21c_vec_known_len_range(hd, al_tail(vexpr), vt);
      } else if (al_is_sym(hd) &&
        al_has(xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{14}), hd)) {
        const auto ent = al_get(xal_vt_get_map_k(al_narrow<std::unordered_map<AlVal, AlVal>>(vt), int64_t{14}), hd);
        const auto fn_len = al_head(ent);
        const auto pvlens = al_tail(ent);
        if ((!al_is_null(fn_len)) &&
          al_truthy(xal_call_vlens_ok_p(al_tail(vexpr), pvlens, vt, nullptr))) {
          return al_cons(fn_len, fn_len);
        } else {
          return al_cons(int64_t{0}, nullptr);
        }
      } else {
        return al_cons(int64_t{0}, nullptr);
      }
    }
  } else {
    return al_cons(int64_t{0}, nullptr);
  }
}

/// Returns the statically guaranteed minimum length of a vector expression.
[[nodiscard]] AlVal xal_i64vec_known_min_len(auto vexpr, auto vt) {
  return al_head(xal_vec_known_len_range(vexpr, vt));
}

/// Recovers a symbolic integer variable known to equal a vector expression's length.
[[nodiscard]] AlVal xal_vec_expr_len_sym(auto vexpr, auto vt) {
  const auto bs = xal_vec_base_sym(vexpr, vt);
  const auto s1 = al_if(al_is_sym(vexpr), [&]() { return xal_vt_get_vlen_sym(vt, vexpr); }, [&]() { return nullptr; });
  if (!al_is_null(s1)) {
    return s1;
  } else {
    const auto s2 = al_if((!al_is_null(bs)), [&]() { return xal_vt_get_vlen_sym(vt, bs); }, [&]() { return nullptr; });
    if (!al_is_null(s2)) {
      return s2;
    } else if (al_is_pair(vexpr) && al_truthy(xal_proper_list_p(vexpr))) {
      const auto hd = al_head(vexpr);
      const auto alen = xal_proper_list_len(vexpr);
      if ((alen == int64_t{3}) &&
        (!al_is_null(xal_vec_make_max(hd))) &&
        al_is_sym(al_nth(int64_t{1}, vexpr))) {
        return al_nth(int64_t{1}, vexpr);
      } else if (((al_eq(hd, al_sym("i64-vec-set")) ||
            al_eq(hd, al_sym("i32-vec-set")) ||
            al_eq(hd, al_sym("u8-vec-set")) ||
            al_eq(hd, al_sym("f32-vec-set"))) &&
          (alen == int64_t{4})) ||
        ((al_eq(hd, al_sym("i32-vec-add")) ||
            al_eq(hd, al_sym("f32-vec-add")) ||
            al_eq(hd, al_sym("f32-vec-scale"))) &&
          (alen == int64_t{3}))) {
        return xal_vec_expr_len_sym(al_nth(int64_t{1}, vexpr), vt);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Runs BFS over equal-length vector pairs in `vt` to decide whether two vectors share equal length transitively.
[[nodiscard]] AlVal xal_eq_vlen_reach_loop(auto work, auto visited, auto target, auto pairs) {
  if (al_is_null(work)) {
    return nullptr;
  } else {
    const auto cur = al_head(work);
    const auto rem = al_tail(work);
    if (al_eq(cur, target)) {
      return true;
    } else if (al_has(visited, cur)) {
      return xal_eq_vlen_reach_loop(rem, visited, target, pairs);
    } else {
      const auto next = xal_eq_vlen_neighbors(pairs, cur, rem);
      return xal_eq_vlen_reach_loop(next, al_put(visited, cur, true), target, pairs);
    }
  }
}

/// Collects direct undirected neighbors of a vector symbol in the `eq-vlen` pair graph.
[[nodiscard]] AlVal xal_eq_vlen_neighbors(auto pairs, auto cur, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    const auto p = al_head(pairs);
    const auto a = al_head(p);
    const auto b = al_tail(p);
    const auto acc1 = [&]() -> AlVal {
      if (al_eq(a, cur)) {
        return al_cons(b, acc);
      } else if (al_eq(b, cur)) {
        return al_cons(a, acc);
      } else {
        return acc;
      }
    }();
    return xal_eq_vlen_neighbors(al_tail(pairs), cur, acc1);
  }
}

/// Proves that two typed vectors have identical length (by exact size, base alias, `eq-vlen` graph, or shared len var).
[[nodiscard]] AlVal xal_vec_same_len_p(auto va, auto vb, auto vt) {
  const auto ra = xal_vec_known_len_range(va, vt);
  const auto rb = xal_vec_known_len_range(vb, vt);
  if ((!al_is_null(al_tail(ra))) && (!al_is_null(al_tail(rb))) && (al_tail(ra) == al_tail(rb))) {
    return true;
  } else {
    const auto ba = xal_vec_base_sym(va, vt);
    const auto bb = xal_vec_base_sym(vb, vt);
    if ((!al_is_null(ba)) &&
      (!al_is_null(bb)) &&
      (al_eq(ba, bb) ||
        al_truthy(xal_eq_vlen_reach_loop(al_list(ba), AlMap{}, bb, xal_vt_get_list_k(vt, int64_t{12}))))) {
      return true;
    } else {
      const auto sa = xal_vec_expr_len_sym(va, vt);
      const auto sb = xal_vec_expr_len_sym(vb, vt);
      return ((!al_is_null(sa)) && (!al_is_null(sb)) && al_eq(sa, sb));
    }
  }
}

/// Transfers vector length ranges, aliases, length symbols, and integer intervals onto a newly bound `let`/`let*` variable.
[[nodiscard]] AlVal xal_vt_bind_i64vec_info_in(auto vt, auto sym, auto val_expr, auto ev_vt, auto bound_set) {
  const auto rg = xal_vec_known_len_range(val_expr, ev_vt);
  const auto ml = al_head(rg);
  const auto ex = al_tail(rg);
  const auto bs = xal_vec_base_sym(val_expr, ev_vt);
  const auto lsym = xal_vec_expr_len_sym(val_expr, ev_vt);
  const auto vt1 = al_if((ml > int64_t{0}), [&]() { return xal_vt_mark_vlen_min(vt, sym, ml); }, [&]() { return vt; });
  const auto vt2 = al_if((!al_is_null(ex)), [&]() { return xal_vt_mark_vlen_exact(vt1, sym, ex); }, [&]() { return vt1; });
  const auto vt3 = [&]() -> AlVal {
    if ((!al_is_null(bs)) &&
      (!(al_eq(bs, sym))) &&
      (al_is_null(bound_set) || (!(al_has(bound_set, bs))))) {
      return xal_vt_mark_vlen_alias(vt2, sym, bs);
    } else {
      return vt2;
    }
  }();
  const auto vt4 = [&]() -> AlVal {
    if ((!al_is_null(lsym)) &&
      (!(al_eq(lsym, sym))) &&
      (al_is_null(bound_set) || (!(al_has(bound_set, lsym))))) {
      return xal_vt_mark_vlen_sym(vt3, sym, lsym);
    } else {
      return vt3;
    }
  }();
  const auto vt5 = [&]() -> AlVal {
    if (al_is_pair(val_expr) &&
      al_truthy(xal_proper_list_p(val_expr)) &&
      (xal_proper_list_len(val_expr) == int64_t{2}) &&
      (!al_is_null(xal_vec_len_op_max(al_head(val_expr))))) {
      const auto arg1 = al_nth(int64_t{1}, val_expr);
      const auto varg = xal_vec_base_sym(arg1, ev_vt);
      if ((!al_is_null(varg)) &&
        (!(al_eq(varg, sym))) &&
        (al_is_null(bound_set) ||
          ((!(al_has(bound_set, varg))) && (!(al_is_sym(arg1) && al_has(bound_set, arg1)))))) {
        return xal_vt_mark_vlen_sym(vt4, varg, sym);
      } else {
        return vt4;
      }
    } else {
      return vt4;
    }
  }();
  const auto ib = xal_expr_ibound(val_expr, ev_vt);
  if (al_is_null(bs) && ((!al_is_null(al_head(ib))) || (!al_is_null(al_tail(ib))))) {
    return xal_vt_refine_ibound(vt5, sym, al_head(ib), al_tail(ib));
  } else {
    return vt5;
  }
}

/// Convenience wrapper propagating vector/interval facts for a single sequential binding.
[[nodiscard]] AlVal xal_vt_bind_i64vec_info(auto vt, auto sym, auto val_expr, auto ev_vt) {
  return xal_vt_bind_i64vec_info_in(vt, sym, val_expr, ev_vt, nullptr);
}

