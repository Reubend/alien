// [Alien pure view (cpp) | 179 fns, 0 structs | 25 effectful]
// effects: sys-exec=3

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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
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
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline AlVal al_print(const AlVal&) { return nullptr; }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;
  }
  return i;
}
inline int64_t al_bytes_scan_atom(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c <= 32 || c == '(' || c == ')' || c == '"' || c == ';') break;
    ++i;
  }
  return i;
}
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<AlVal> al_pmap(const AlVal&, const AlVal&) { return {}; }

[[nodiscard]] AlVal xat_phase0_regress_lint_loop(auto rdir, auto files);
[[nodiscard]] AlVal xat_sl_skip_rare(auto s, auto m, auto n, auto depth, auto po, auto pc, auto pq, auto ps, auto pb, auto le);
[[nodiscard]] AlVal xat_sl_pimpl_y_p(auto s, auto k, auto n);
[[nodiscard]] AlVal xat_sl_base_name(auto h);
[[nodiscard]] AlVal xat_sl_last_slash(auto h, auto i, auto best);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_sl_hdr_list(auto s, auto j, auto n);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_sl_hdr_tys(auto s, auto i, auto n, auto tr, auto acc, auto j0);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_sl_skip_list(auto s, auto j, auto n, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_sl_body(auto s, auto i, auto n, auto mode, auto scope, auto mname, auto acc);
[[nodiscard]] AlVal xat_sl_waiver(auto s, auto p);
[[nodiscard]] AlVal xat_sl_max_span(auto a, auto b);
[[nodiscard]] AlVal xat_sl_min_load(auto gs, auto m);
[[nodiscard]] AlVal xat_sl_add_at(auto gs, auto x, auto lo, auto acc);
[[nodiscard]] AlVal xat_sl_group_facts_loop(auto items, auto acc);
[[nodiscard]] AlVal xat_sl_index_pairs(auto ps, auto m);
[[nodiscard]] AlVal xat_sl_rep_list(auto x, auto k, auto acc);
[[nodiscard]] AlVal xat_ms_line_bare_var_p(auto line, auto var_name, auto vlen, auto i, auto n);
[[nodiscard]] AlVal xat_ms_ident_byte_p(auto c);
[[nodiscard]] AlVal xat_ms_skip_hws(auto txt, auto i, auto end);
[[nodiscard]] AlVal xat_ms_prefix_words(auto xs, auto pfx, auto acc);
[[nodiscard]] AlVal xat_t18_mods_loop(auto root, auto mods);
[[nodiscard]] bool xat_member_str_p(std::string s, std::vector<std::string> xs);
[[nodiscard]] AlVal xat_t18_pat_rich_p(auto stk);
[[nodiscard]] AlVal xat_t18_push(auto xs, auto stk);
[[nodiscard]] AlVal xat_t18_scan(auto stk, auto n);
[[nodiscard]] AlVal xat_sl_def_strs_loop(auto ds, auto acc);
[[nodiscard]] AlVal xat_phase0_t18c_borrow_guard(auto forms);
[[nodiscard]] AlVal xat_t18c_guard_loop(auto stk);
[[nodiscard]] AlVal xat_phase0_t18c_guard_selfcheck();
[[nodiscard]] AlVal xat_fm_push_pat_args(auto xs, auto pstk);
[[nodiscard]] AlVal xat_phase0_forward_macro_guard_compiler(auto raw_forms);
[[nodiscard]] AlVal xat_phase0_forward_macro_selfcheck();

/// Verify Phase 0 auditor handles Wave T7 forms (typed lambda/bind, effect-poly def, ?/tuple/future/values) while catching bugs and non-tail recursion.
[[nodiscard]] AlVal xat_phase0_t7_selfcheck() {
  const auto ok_src = al_cat("(type xa-OptInt (? i64))\n", "(type xa-PairIS (tuple i64 str))\n", "(type xa-FutInt (future i64))\n", "(type xa-MvIS (values i64 str))\n", "(struct xa-s-opt (v ?))\n", "(struct xa-s-tup (v tuple))\n", "(struct xa-s-fut (v future))\n", "(struct xa-s-val (v values))\n", "(def (xa-t7-poly a !e) ((x a) (f (fn (a) a !e))) -> a !e (funcall f x))\n", "(def (xa-t7-poly2 a !e) ((x a) (f (fn (a) a !e))) -> a (!io !e) (funcall f x))\n", "(def xa-t7-tail-bind ((x i64)) -> i64\n", "  (if (fx<= x 0) 0 (bind ((a i64)) (values (fx- x 1)) (xa-t7-tail-bind a))))\n", "(def xa-t7-use ((o (? i64)) (p (tuple i64 str)) (fut (future i64))) -> (values i64 str)\n", "  (let ((inc (lambda ((n i64) d) -> i64 (+ n d)))\n", "        (so (make-xa-s-opt o))\n", "        (st (make-xa-s-tup p))\n", "        (sf (make-xa-s-fut fut))\n", "        (sv (make-xa-s-val (values 1 2))))\n", "    (bind ((a i64) (b str)) (values (funcall inc (if (null o) 0 o) (at p 0)) (at p 1))\n", "      (mv-let ((k i64) s) (values (+ a (force fut)) b)\n", "        (let ((_keep (list so st sf sv)))\n", "          (values (xa-t7-poly k inc) s))))))\n");
  const auto btr = xat_audit_tail_rec(xa_std_parse_lisp(al_cat("(def xa-t7-nt-lam ((x i64)) -> i64 (let ((f (lambda ((y i64)) -> i64 (xa-t7-nt-lam y)))) (funcall f x)))\n", "(def xa-t7-nt-bind1 ((x i64)) -> i64 (bind ((a i64)) (values (xa-t7-nt-bind1 x)) a))\n", "(def xa-t7-nt-bind2 ((x i64)) -> i64 (bind ((a i64)) (values x) (+ 1 (xa-t7-nt-bind2 a))))\n")));
  const auto bst = xat_sc_audit(xa_std_parse_lisp(al_cat("(def xa-t7-ub-lam ((x i64)) -> i64 (funcall (lambda ((y i64)) -> i64 (+ y z)) x))\n", "(def xa-t7-ub-bind ((x i64)) -> i64 (bind ((a i64)) (values x) (+ a w)))\n", "(def xa-t7-bad-lu () (lambda ((v !vec)) (at v 0)))\n", "(def xa-t7-bad-lup () (lambda ((v (!vec i64))) (at v 0)))\n", "(def xa-t7-bad-lus () (lambda ((v \"!vec\")) (at v 0)))\n", "(def xa-t7-bad-lret () (lambda ((x i64)) -> !vec x))\n", "(def xa-t7-bad-ldup () (lambda ((x i64) x) x))\n", "(def xa-t7-bad-lnb () (lambda ((x i64)) -> i64))\n", "(def xa-t7-bad-bu () (bind ((v !vec)) (values (vec 1)) v))\n", "(def xa-t7-bad-bus () (bind ((v \"!vec\")) (values (vec 1)) v))\n", "(def xa-t7-bad-bd () (bind ((a i64) (a str)) (values 1 \"x\") a))\n", "(def (xa-t7-bad-cl a !e) ((x a)) -> a (!io missing-v) x)\n", "(type (xa-t7-bad-te !io) i64)\n", "(struct (xa-t7-bad-se !vec) (x i64))\n", "(data (xa-t7-bad-de !dyn) (xa-c i64))\n")));
  const auto bcap = xat_static_audit(xa_std_parse_lisp("(def (xa-t7-bad-cap !io) ((x i64)) x)\n"), AlMap{});
  const auto buniq = xat_static_audit(
    xa_std_parse_lisp("(def (xa-t7-bad-uniq !vec) ((x i64)) x)\n"),
    AlMap{}
  );
  const auto bemp = xat_static_audit(xa_std_parse_lisp("(def (xa-t7-bad-empty !) ((x i64)) x)\n"), AlMap{});
  const auto [ok_err, _ar, _names, _tnames] = xat_sc_positive("t7 positive", ok_src);
  if (al_truthy(ok_err)) {
    return ok_err;
  } else if (al_truthy(xat_missing_any(btr, al_list("xa-t7-nt-lam", "xa-t7-nt-bind1", "xa-t7-nt-bind2")))) {
    return "t7 missed non-tail self-rec in typed lambda or bind";
  } else if (al_truthy(xat_missing_any(
    bst,
    al_list(
      "xa-t7-ub-lam:unbound:z",
      "xa-t7-ub-bind:unbound:w",
      "xa-t7-bad-cl:unbound:missing-v"
    )
  ))) {
    return "t7 missed unbound var in typed lambda, bind, or malformed cap list";
  } else if (al_truthy(xat_missing_any(
    bst,
    al_list(
      "xa-t7-bad-lu:bad_lambda",
      "xa-t7-bad-lup:bad_lambda",
      "xa-t7-bad-lus:bad_lambda",
      "xa-t7-bad-lret:bad_lambda",
      "xa-t7-bad-ldup:bad_lambda",
      "xa-t7-bad-lnb:bad_lambda",
      "xa-t7-bad-bu:bad_mv_let",
      "xa-t7-bad-bus:bad_mv_let",
      "xa-t7-bad-bd:bad_mv_let"
    )
  ))) {
    return "t7 missed invalid typed lambda or bind form";
  } else if (al_is_null(al_member("def:bad_hdr", bcap)) ||
    al_is_null(al_member("def:bad_hdr", buniq)) ||
    al_is_null(al_member("def:bad_hdr", bemp)) ||
    al_truthy(xat_missing_any(bst, al_list("type:bad_decl", "struct:bad_hdr", "data:bad_hdr")))) {
    return "t7 missed invalid effect/type parameter header";
  } else {
    return nullptr;
  }
}

/// Verify the Phase 0 auditor reads Wave-T9A forms (typed &rest binders, typed actors (pid M), closed unions)
/// cleanly: no false static issues, arity counts only the fixed leading parameters, a variadic call with
/// any number of rest arguments passes, and under-application plus bad rest/lambda shapes are still caught.
[[nodiscard]] AlVal xat_phase0_t9a_selfcheck() {
  const auto ok_src = al_cat("(type xa-t9a-u (or i64 str))\n", "(type xa-t9a-ou (? (or i64 str)))\n", "(struct xa-s-t9a (v (or i64 str)) (p (pid i64)))\n", "(def xa-t9a-pick ((x (or i64 str))) -> (or i64 str) x)\n", "(def xa-t9a-pid ((p (pid i64))) -> (pid i64) p)\n", "(def xa-t9a-rest ((a i64) &rest (xs (list i64))) -> i64 (fx+ a (len xs)))\n", "(def xa-t9a-rest-bare ((a i64) &rest xs) -> i64 (fx+ a (len xs)))\n", "(def xa-t9a-use ((n i64) (p (pid i64))) -> i64\n", "  (let ((f (lambda ((a i64) &rest (zs (list i64))) -> i64 (fx+ a (len zs)))))\n", "    (fx+ (xa-t9a-rest n)\n", "         (fx+ (xa-t9a-rest n n n)\n", "              (fx+ (xa-t9a-rest-bare n n)\n", "                   (fx+ (funcall f n n n)\n", "                        (len (list (xa-t9a-pick n)\n", "                                   (make-xa-s-t9a n (xa-t9a-pid p))))))))))\n");
  const auto bad_iss = xat_sc_audit(xa_std_parse_lisp(al_cat("(def xa-t9a-bad-lu () (lambda ((a i64) &rest (zs !vec)) a))\n", "(def xa-t9a-bad-ub ((a i64) &rest (zs (list i64))) (fx+ a (len qq)))\n")));
  const auto ba_iss = xat_sc_audit(xa_std_parse_lisp(al_cat("(def xa-t9a-r2 ((a i64) &rest (xs (list i64))) -> i64 a)\n", "(def xa-t9a-f1 ((a i64)) -> i64 a)\n", "(def xa-t9a-call3 ((a i64)) -> i64 (xa-t9a-r2 a a a))\n", "(def xa-t9a-call1 ((a i64)) -> i64 (xa-t9a-r2 a))\n", "(def xa-t9a-call0 () -> i64 (xa-t9a-r2))\n", "(def xa-t9a-call2 ((a i64)) -> i64 (xa-t9a-f1 a a))\n")));
  const auto [ok_err, ok_ar, _names, _tnames] = xat_sc_positive("t9a positive", ok_src);
  if (al_truthy(ok_err)) {
    return ok_err;
  } else if (!(al_map_get_or(ok_ar, "xa-t9a-rest", int64_t{-1}) == int64_t{1})) {
    return "t9a &rest arity must count only the fixed leading parameters";
  } else if (!(al_map_get_or(ok_ar, "xa-t9a-rest-bare", int64_t{-1}) == int64_t{1})) {
    return "t9a bare &rest arity must count only the fixed leading parameters";
  } else if (!(al_has(ok_ar, xat_varfn_key("xa-t9a-rest")))) {
    return "t9a arity table lost the variadic marker for a typed &rest def";
  } else if (!(al_has(ok_ar, xat_varfn_key("xa-t9a-rest-bare")))) {
    return "t9a arity table lost the variadic marker for a bare &rest def";
  } else if (al_has(ok_ar, xat_varfn_key("xa-t9a-pick"))) {
    return "t9a marked a fixed-arity def as variadic";
  } else if (al_is_null(al_member("xa-t9a-bad-lu:bad_lambda", bad_iss))) {
    return "t9a missed a !unique typed &rest lambda binder";
  } else if (al_is_null(al_member("xa-t9a-bad-ub:unbound:qq", bad_iss))) {
    return "t9a missed an unbound variable in a typed &rest def body";
  } else if (!(al_is_null(al_member("xa-t9a-call3:arity:xa-t9a-r2", ba_iss)))) {
    return "t9a flagged a valid variadic call with two rest arguments as over-application";
  } else if (!(al_is_null(al_member("xa-t9a-call1:arity:xa-t9a-r2", ba_iss)))) {
    return "t9a flagged a valid variadic call with zero rest arguments as an arity error";
  } else if (al_is_null(al_member("xa-t9a-call0:arity:xa-t9a-r2", ba_iss))) {
    return "t9a missed an under-applied call to a typed &rest def";
  } else if (al_is_null(al_member("xa-t9a-call2:arity:xa-t9a-f1", ba_iss))) {
    return "t9a missed an over-applied call to a fixed-arity def";
  } else {
    return nullptr;
  }
}

/// Verify the Phase 0 auditor handles Wave-T9B forms (effect-parameterized struct/data/type headers and
/// length-indexed vector annotations) while still catching body bugs and rejecting concrete capability binders.
[[nodiscard]] AlVal xat_phase0_t9b_selfcheck() {
  const auto ok_src = al_cat("(type (xa-t9b-handler !e) (fn (i64) i64 !e))\n", "(type xa-t9b-v4 (f64-vec 4))\n", "(struct (xa-s-t9b !e) (h (fn (i64) i64 !e)) (v (f64-vec 4)))\n", "(data (xa-d-t9b !e) (xa-t9b-mk (f (fn () i64 !e))))\n", "(def (xa-t9b-run !e) ((s (xa-s-t9b !e)) (x i64)) -> i64 !e (funcall (xa-s-t9b-h s) x))\n", "(def xa-t9b-lanes ((v (f64-vec 4)) (w (vec i64 3)) (b (!i64-vec 2))) -> i64\n", "  (fx+ (f64-vec-len v) (fx+ (len w) (i64-vec-len b))))\n", "(def xa-t9b-use ((s (xa-s-t9b !io)) (v xa-t9b-v4) (w (vec i64 3)) (b (!i64-vec 2))) -> i64\n", "  (fx+ (xa-t9b-run s 1) (xa-t9b-lanes v w b)))\n");
  const auto bad_iss = xat_sc_audit(xa_std_parse_lisp("(def xa-t9b-bad-ub ((v (f64-vec 4))) -> i64 (fx+ (f64-vec-len v) qq))\n"));
  const auto bad_hdr_tnames = xat_collect_type_names_loop(
    xa_std_parse_lisp(al_cat("(struct (xa-s-t9b-bad !io) (x i64))\n", "(type (xa-t9b-bad-u !vec) i64)\n", "(struct (xa-s-t9b-dup !e !e) (x i64))\n")),
    nullptr
  );
  const auto [ok_err, ok_ar, _names, ok_tnames] = xat_sc_positive("t9b positive", ok_src);
  if (al_truthy(ok_err)) {
    return ok_err;
  } else if (al_is_null(al_member("xa-s-t9b", ok_tnames))) {
    return "t9b dropped an effect-parameterized struct type name";
  } else if (al_is_null(al_member("xa-t9b-handler", ok_tnames))) {
    return "t9b dropped an effect-parameterized type alias name";
  } else if (!(al_map_get_or(ok_ar, "xa-t9b-run", int64_t{-1}) == int64_t{2})) {
    return "t9b miscounted the arity of a def taking an effect-parameterized struct";
  } else if (!(al_map_get_or(ok_ar, "xa-t9b-lanes", int64_t{-1}) == int64_t{3})) {
    return "t9b miscounted the arity of a def taking length-indexed vector parameters";
  } else if (!(al_map_get_or(ok_ar, "make-xa-s-t9b", int64_t{-1}) == int64_t{2})) {
    return "t9b miscounted the constructor arity of an effect-parameterized struct";
  } else if (!(al_map_get_or(ok_ar, "xa-s-t9b-h", int64_t{-1}) == int64_t{1})) {
    return "t9b lost a field accessor of an effect-parameterized struct";
  } else if (!al_is_null(bad_hdr_tnames)) {
    return "t9b accepted a concrete capability, uniqueness, or duplicate effect binder in a type header";
  } else if (al_is_null(al_member("xa-t9b-bad-ub:unbound:qq", bad_iss))) {
    return "t9b missed an unbound variable in a length-indexed vector def body";
  } else {
    return nullptr;
  }
}

/// Verify the Phase 0 auditor handles Wave-T9C forms (trait declarations, impl method clauses, and
/// trait-constrained generic def headers) while still catching body bugs, non-tail impl recursion, and
/// malformed trait/impl declarations.
/// Verify the Phase 0 auditor handles Wave T11 syntax: `int`/`num` primitive type annotations, a trait header
/// carrying `:super <spec>`, default `(def ...)` methods inside a trait body, and parameterized
/// `(impl ((a Ord)) (Ord (list a)) ...)` blocks, while still catching real bugs inside both of the new shapes.
[[nodiscard]] AlVal xat_phase0_t11_selfcheck() {
  const auto ok_src = al_cat("(struct xa-t11-pi (v int))\n", "(struct xa-t11-pn (v num))\n", "(trait (xa-t11-eq a) (xa-t11-eqp ((x a) (y a)) -> bool))\n", "(trait (xa-t11-ord a) :super (xa-t11-eq a)\n", "  (xa-t11-cmp ((x a) (y a)) -> int)\n", "  (def xa-t11-lt ((x a) (y a)) -> bool (fx< (xa-t11-cmp x y) 0)))\n", "(impl (xa-t11-ord i64)\n", "  (def xa-t11-cmp ((x int) (y int)) -> int (fx- x y)))\n", "(impl ((a xa-t11-ord)) (xa-t11-ord (list a))\n", "  (def xa-t11-cmp ((x (list a)) (y (list a))) -> int 0))\n", "(def xa-t11-scale ((x num) (k num)) -> num (* x k))\n", "(def (xa-t11-max (a xa-t11-ord)) ((x a) (y a)) -> a (if (xa-t11-lt x y) y x))\n");
  const auto bad_iss = xat_sc_audit(xa_std_parse_lisp(al_cat("(trait (xa-t11-ord a)\n", "  (xa-t11-cmp ((x a) (y a)) -> int)\n", "  (def xa-t11-lt ((x a) (y a)) -> bool (fx< (xa-t11-cmp x y) 0)))\n", "(impl ((a xa-t11-ord)) (xa-t11-ord (list a))\n", "  (def xa-t11-cmp ((x (list a)) (y (list a))) -> int (fx+ 1 zz)))\n", "(def xa-t11-call ((x int)) -> bool (xa-t11-lt x))\n")));
  const auto bad_def_iss = xat_sc_audit(xa_std_parse_lisp(al_cat("(trait (xa-t11-bad a) :super (xa-t11-eq a)\n", "  (def xa-t11-dflt ((x a)) -> int (fx+ 1 ww)))\n")));
  const auto bad_tr = xat_audit_tail_rec(xa_std_parse_lisp(al_cat("(trait (xa-t11-num a)\n", "  (def xa-t11-dbl ((x a)) -> int (if (fx= x 0) 0 (fx+ 1 (xa-t11-dbl (fx- x 1))))))\n", "(impl ((a xa-t11-num)) (xa-t11-num (list a))\n", "  (def xa-t11-tri ((x (list a))) -> int (fx+ 1 (xa-t11-tri x))))\n")));
  const auto bad_decl_iss = xat_sc_audit(xa_std_parse_lisp(al_cat("(trait (xa-t11-bad2 a) :super (xa-t11-eq a) (xa-t11-m))\n", "(impl ((a xa-t11-bad2)) xa-t11-bad2 (def xa-t11-m ((x int)) -> int 1))\n")));
  const auto [ok_err, ok_ar, ok_names, ok_tnames] = xat_sc_positive("t11 positive", ok_src);
  if (al_truthy(ok_err)) {
    return ok_err;
  } else if (!(al_map_get_or(ok_ar, "make-xa-t11-pi", int64_t{-1}) == int64_t{1})) {
    return "t11 misread an `int` struct field type as a second field";
  } else if (!(al_map_get_or(ok_ar, "make-xa-t11-pn", int64_t{-1}) == int64_t{1})) {
    return "t11 misread a `num` struct field type as a second field";
  } else if (al_is_null(al_member("xa-t11-ord", ok_tnames))) {
    return "t11 dropped the type name of a trait declaring a supertrait";
  } else if (!(al_map_get_or(ok_ar, "xa-t11-cmp", int64_t{-1}) == int64_t{2})) {
    return "t11 miscounted the declared arity of a trait method past a :super entry";
  } else if (!(al_map_get_or(ok_ar, "xa-t11-lt", int64_t{-1}) == int64_t{2})) {
    return "t11 miscounted the arity of a trait default method";
  } else if (al_is_null(al_member("xa-t11-lt", ok_names))) {
    return "t11 dropped a trait default method from the namespace audit";
  } else if (al_has(ok_ar, "def")) {
    return "t11 registered a trait default method under the `def` keyword";
  } else if (al_is_null(al_member("xa-t11-cmp:unbound:zz", bad_iss))) {
    return "t11 missed an unbound variable in a parameterized impl method body";
  } else if (al_is_null(al_member("xa-t11-call:arity:xa-t11-lt", bad_iss))) {
    return "t11 missed an under-applied call to a trait default method";
  } else if (al_is_null(al_member("xa-t11-dflt:unbound:ww", bad_def_iss))) {
    return "t11 missed an unbound variable in a trait default method body";
  } else if (al_is_null(al_member("xa-t11-dbl", bad_tr))) {
    return "t11 missed non-tail direct self-recursion in a trait default method";
  } else if (al_is_null(al_member("xa-t11-tri", bad_tr))) {
    return "t11 missed non-tail direct self-recursion in a parameterized impl method";
  } else if (al_is_null(al_member("trait:bad_hdr", bad_decl_iss))) {
    return "t11 accepted a trait method signature with no parameter list past a :super entry";
  } else if (al_is_null(al_member("impl:bad_hdr", bad_decl_iss))) {
    return "t11 accepted a parameterized impl with no (Trait Type) header";
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xat_phase0_t9c_selfcheck() {
  const auto ok_src = al_cat("(trait (xa-t9c-ord a) (xa-t9c-cmp ((x a) (y a)) -> i64))\n", "(trait (xa-t9c-show b) (xa-t9c-shw ((x b)) -> str))\n", "(impl (xa-t9c-ord i64)\n", "  (def xa-t9c-cmp ((x i64) (y i64)) -> i64 (if (fx< x y) -1 1)))\n", "(impl (xa-t9c-show sym)\n", "  (def xa-t9c-shw ((x sym)) -> str (str x)))\n", "(def (xa-t9c-max (a xa-t9c-ord) (b xa-t9c-show) !e) ((x a) (y a) (tg b)) -> str !e\n", "  (cat (xa-t9c-shw tg) (str (if (fx> (xa-t9c-cmp x y) 0) x y))))\n");
  const auto bad_iss = xat_sc_audit(xa_std_parse_lisp(al_cat("(trait (xa-t9c-ord a) (xa-t9c-cmp ((x a) (y a)) -> i64))\n", "(impl (xa-t9c-ord i64)\n", "  (def xa-t9c-cmp ((x i64) (y i64)) -> i64 (fx+ x qq)))\n", "(def xa-t9c-call ((x i64)) -> i64 (xa-t9c-cmp x))\n")));
  const auto bad_tr = xat_audit_tail_rec(xa_std_parse_lisp(al_cat("(trait (xa-t9c-num a) (xa-t9c-dbl ((x a)) -> a))\n", "(impl (xa-t9c-num i64)\n", "  (def xa-t9c-dbl ((x i64)) -> i64 (if (fx= x 0) 0 (fx+ 1 (xa-t9c-dbl (fx- x 1))))))\n")));
  const auto bad_decl_iss = xat_sc_audit(xa_std_parse_lisp(al_cat("(trait xa-t9c-flat (xa-t9c-m ((x a)) -> i64))\n", "(impl xa-t9c-ord (def xa-t9c-m ((x i64)) -> i64 1))\n")));
  const auto mod_src = al_cat("(trait (xa-t9cm/ord a) (xa-t9cm/cmp ((x a) (y a)) -> i64))\n", "(struct xa-t9cm/pt (x i64))\n", "(impl (xa-t9cm/ord xa-t9cm/pt)\n", "  (def xa-t9cm/cmp ((p xa-t9cm/pt) (q xa-t9cm/pt)) -> i64\n", "    (fx- (xa-t9cm/pt-x p) (xa-t9cm/pt-x q))))\n", "(def (xa-t9cm/max (a xa-t9cm/ord)) ((x a) (y a)) -> a\n", "  (if (fx> (xa-t9cm/cmp x y) 0) x y))\n");
  const auto [ok_err, ok_ar, ok_names, ok_tnames] = xat_sc_positive("t9c positive", ok_src);
  const auto [mod_err, mod_ar, mod_names, mod_tnames] = xat_sc_positive("t9c module-scoped", mod_src);
  if (al_truthy(ok_err)) {
    return ok_err;
  } else if (al_is_null(al_member("xa-t9c-ord", ok_tnames))) {
    return "t9c dropped a trait declaration type name";
  } else if (!(al_map_get_or(ok_ar, "xa-t9c-cmp", int64_t{-1}) == int64_t{2})) {
    return "t9c miscounted the declared arity of a trait method";
  } else if (!(al_map_get_or(ok_ar, "xa-t9c-max", int64_t{-1}) == int64_t{3})) {
    return "t9c miscounted the arity of a trait-constrained generic def";
  } else if (al_is_null(al_member("xa-t9c-cmp", ok_names))) {
    return "t9c dropped a trait method from the namespace audit";
  } else if (al_truthy(mod_err)) {
    return mod_err;
  } else if (al_is_null(al_member("xa-t9cm/ord", mod_tnames))) {
    return "t9c dropped the type name of a trait declared inside a module";
  } else if (!(al_map_get_or(mod_ar, "xa-t9cm/cmp", int64_t{-1}) == int64_t{2})) {
    return "t9c miscounted the declared arity of a module trait method";
  } else if (!(al_map_get_or(mod_ar, "xa-t9cm/max", int64_t{-1}) == int64_t{2})) {
    return "t9c miscounted the arity of a module constrained generic def";
  } else if (al_is_null(al_member("xa-t9cm/cmp", mod_names))) {
    return "t9c dropped a module trait method from the namespace audit";
  } else if (al_is_null(al_member("xa-t9c-cmp:unbound:qq", bad_iss))) {
    return "t9c missed an unbound variable in an impl method body";
  } else if (al_is_null(al_member("xa-t9c-call:arity:xa-t9c-cmp", bad_iss))) {
    return "t9c missed an under-applied call to a trait method";
  } else if (al_is_null(al_member("xa-t9c-dbl", bad_tr))) {
    return "t9c missed non-tail direct self-recursion in an impl method body";
  } else if (al_is_null(al_member("trait:bad_hdr", bad_decl_iss))) {
    return "t9c accepted a trait declaration without a (Name a) header";
  } else if (al_is_null(al_member("impl:bad_hdr", bad_decl_iss))) {
    return "t9c accepted an impl declaration without a (Trait Type) header";
  } else {
    return nullptr;
  }
}

/// Phase 0 lint of the Phase 23 corpus: a missing or malformed `;; regress:` header or NAME.expected fails here, in the
/// cheap static gate, instead of only in a full corpus run. Returns nil, or the first problem found.
// effects: !fs-ro
[[nodiscard]] AlVal xat_phase0_regress_lint(auto rdir) {
  const auto st = al_sys_stat(rdir);
  if (al_is_null(st) || (!((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{16384}))) {
    return nullptr;
  } else {
    return xat_phase0_regress_lint_loop(rdir, xat_rg_collect_files(sys_readdir(rdir), nullptr));
  }
}

/// Applies Phase 23's case checks (header prefix, strict mode list, NAME.expected) to each corpus file in turn.
// effects: !fs-ro
[[nodiscard]] AlVal xat_phase0_regress_lint_loop(auto rdir, auto files) {
  if (al_is_null(files)) {
    return nullptr;
  } else {
    const auto f = al_head(files);
    const auto name = al_sub(f, int64_t{0}, al_fx_sub(al_len(f), int64_t{4}));
    const auto hdr = xat_first_line(al_read_file(xat_path_join(rdir, f)));
    const auto hdr_ok = xat_startswith(hdr, ";; regress:");
    const auto mpos = al_string_find(hdr, "modes=", int64_t{0});
    const auto mres = [&]() -> AlVal {
      if (al_truthy(hdr_ok)) {
        return xat_rg_modes_loop(
          al_if((mpos < int64_t{0}), [&]() { return "o1,o2,gc64k,eval"; }, [&]() { return al_sub(hdr, al_fx_add(mpos, int64_t{6}), al_len(hdr)); }),
          nullptr
        );
      } else {
        return al_cons(nullptr, nullptr);
      }
    }();
    if (!al_truthy(hdr_ok)) {
      return al_cat(f, ": first line must be ';; regress: modes=o1,o2,gc64k,eval' (got '", xat_trunc(hdr, int64_t{80}), "')");
    } else if (!al_is_null(al_head(mres))) {
      return al_cat(f, ": bad header modes: ", al_head(mres));
    } else if (al_is_null(al_tail(mres))) {
      return al_cat(f, ": no modes would execute");
    } else if (!(al_truthy(xat_stat_exists(xat_path_join(rdir, al_cat(name, ".expected")))))) {
      return al_cat(f, ": missing ", name, ".expected");
    } else {
      return xat_phase0_regress_lint_loop(rdir, al_tail(files));
    }
  }
}

/// Map the Phase 0 `--dir` source directory to its checkout root (`.` for a bare relative `src`).
[[nodiscard]] AlVal xat_sl_root(auto dir) {
  const auto d = al_sub(dir, int64_t{0}, xat_strip_trailing_slash(dir, al_len(dir)));
  if (al_truthy(xat_contains(d, "/"))) {
    return xat_dirname(d);
  } else {
    return ".";
  }
}

/// Return the smaller of two fixnum indices.
// local
[[nodiscard]] AlVal xat_sl_min(auto a, auto b) {
  if (a < b) {
    return a;
  } else {
    return b;
  }
}

/// Return the next index >= i of byte b (n when absent), reusing a cached hit p that is still at or past i.
// local
[[nodiscard]] AlVal xat_sl_next(auto s, auto i, auto n, auto b, auto p) {
  if (p >= i) {
    return p;
  } else {
    const auto q = al_bytes_find_byte(s, i, b);
    if (q < int64_t{0}) {
      return n;
    } else {
      return q;
    }
  }
}

/// Recognize the shared reader's atom delimiters: whitespace, `"`, `'`, `(`, `)`, `,`, `;` and backtick.
// local
[[nodiscard]] AlVal xat_sl_delim_p(auto cc) {
  return ((cc == int64_t{32}) ||
    (cc == int64_t{10}) ||
    (cc == int64_t{9}) ||
    (cc == int64_t{13}) ||
    (cc == int64_t{34}) ||
    (cc == int64_t{39}) ||
    (cc == int64_t{40}) ||
    (cc == int64_t{41}) ||
    (cc == int64_t{44}) ||
    (cc == int64_t{59}) ||
    (cc == int64_t{96}));
}

/// Count the run of backslashes ending just before index q, stopping at lo.
// local
[[nodiscard]] AlVal xat_sl_bs_run(auto s, auto q, auto lo, auto k) {
  if ((q > lo) && (al_at(s, al_fx_sub(q, int64_t{1})) == int64_t{92})) {
    return xat_sl_bs_run(s, al_fx_sub(q, int64_t{1}), lo, al_fx_add(k, int64_t{1}));
  } else {
    return k;
  }
}

/// Return the index just past the closing `term` of a `"..."` or `|...|` body starting at lo; a `term` preceded by an
/// odd backslash run is escaped (the shared reader's backslash-escapes-next-byte rule). -1 when unterminated.
// local
[[nodiscard]] AlVal xat_sl_delim_end(auto s, auto i, auto lo, auto term) {
  const auto q = al_bytes_find_byte(s, i, term);
  if (q < int64_t{0}) {
    return int64_t{-1};
  } else if ((xat_sl_bs_run(s, q, lo, int64_t{0}) & int64_t{1}) == int64_t{0}) {
    return al_fx_add(q, int64_t{1});
  } else {
    return xat_sl_delim_end(s, al_fx_add(q, int64_t{1}), lo, term);
  }
}

/// Report whether a `|` at m opens a quoted symbol: only at a token start (after a delimiter, a `,@` prefix, or the
/// end le of the previous string or `|sym|` token), since the reader keeps a mid-atom `|` inside the atom.
// local
[[nodiscard]] AlVal xat_sl_bar_start_p(auto s, auto m, auto le) {
  return al_or(
    (m == int64_t{0}),
    [&]() -> AlVal {
      return al_or(
        (m == le),
        [&]() -> AlVal {
          return al_or(
            xat_sl_delim_p(al_at(s, al_fx_sub(m, int64_t{1}))),
            [&]() -> AlVal {
              return ((m >= int64_t{2}) &&
                (al_at(s, al_fx_sub(m, int64_t{1})) == int64_t{64}) &&
                (al_at(s, al_fx_sub(m, int64_t{2})) == int64_t{44}));
            }
          );
        }
      );
    }
  );
}

/// Return the index just past the `)` closing the list being skipped at the given depth, hopping between cached next
/// `(` po, `)` pc, `"` pq, `;` ps and `|` pb hits (each the first at or after the cursor, n when absent); -1 when
/// unterminated. Parens refresh only their own cache; xat-sl-skip-rare handles the reader's other tokens.
// local
[[nodiscard]] AlVal xat_sl_skip(auto s, auto n, auto depth, auto po, auto pc, auto pq, auto ps, auto pb, auto le) {
  const auto m = xat_sl_min(xat_sl_min(xat_sl_min(po, pc), xat_sl_min(pq, ps)), pb);
  if (m >= n) {
    return int64_t{-1};
  } else if (m == po) {
    const auto q = al_bytes_find_byte(s, al_fx_add(m, int64_t{1}), int64_t{40});
    return xat_sl_skip(
      s,
      n,
      al_fx_add(depth, int64_t{1}),
      al_if((q < int64_t{0}), [&]() { return n; }, [&]() { return q; }),
      pc,
      pq,
      ps,
      pb,
      le
    );
  } else if (m == pc) {
    if (depth == int64_t{1}) {
      return al_fx_add(m, int64_t{1});
    } else {
      const auto q = al_bytes_find_byte(s, al_fx_add(m, int64_t{1}), int64_t{41});
      return xat_sl_skip(
        s,
        n,
        al_fx_sub(depth, int64_t{1}),
        po,
        al_if((q < int64_t{0}), [&]() { return n; }, [&]() { return q; }),
        pq,
        ps,
        pb,
        le
      );
    }
  } else {
    return xat_sl_skip_rare(s, m, n, depth, po, pc, pq, ps, pb, le);
  }
}

/// Handle a `;` comment, a `"..."` string, or a `|` (a quoted symbol only at a token start) at m inside a skipped
/// list, then resume xat-sl-skip with every stale cache refreshed past the consumed token.
// local
[[nodiscard]] AlVal xat_sl_skip_rare(auto s, auto m, auto n, auto depth, auto po, auto pc, auto pq, auto ps, auto pb, auto le) {
  const auto c = al_at(s, m);
  const auto m1 = al_fx_add(m, int64_t{1});
  const auto e = [&]() -> AlVal {
    if (c == int64_t{59}) {
      const auto nl = al_bytes_find_byte(s, m1, int64_t{10});
      if (nl < int64_t{0}) {
        return int64_t{-1};
      } else {
        return al_fx_add(nl, int64_t{1});
      }
    } else if ((c == int64_t{124}) && (!(al_truthy(xat_sl_bar_start_p(s, m, le))))) {
      return m1;
    } else {
      return xat_sl_delim_end(s, m1, m1, c);
    }
  }();
  if (e < int64_t{0}) {
    return int64_t{-1};
  } else {
    return xat_sl_skip(
      s,
      n,
      depth,
      xat_sl_next(s, e, n, int64_t{40}, po),
      xat_sl_next(s, e, n, int64_t{41}, pc),
      xat_sl_next(s, e, n, int64_t{34}, pq),
      xat_sl_next(s, e, n, int64_t{59}, ps),
      xat_sl_next(s, e, n, int64_t{124}, pb),
      al_if(((c == int64_t{34}) || ((c == int64_t{124}) && (!(e == m1)))), [&]() { return e; }, [&]() { return le; })
    );
  }
}

/// Skip the rest of a list from body index i (depth 1), where le is the end of a just-read string or `|sym|` token.
// local
[[nodiscard]] AlVal xat_sl_skip_from(auto s, auto i, auto n, auto le) {
  return xat_sl_skip(
    s,
    n,
    int64_t{1},
    xat_sl_next(s, i, n, int64_t{40}, int64_t{-1}),
    xat_sl_next(s, i, n, int64_t{41}, int64_t{-1}),
    xat_sl_next(s, i, n, int64_t{34}, int64_t{-1}),
    xat_sl_next(s, i, n, int64_t{59}, int64_t{-1}),
    xat_sl_next(s, i, n, int64_t{124}, int64_t{-1}),
    le
  );
}

/// Skip whitespace and `;` line comments from i, returning the next datum index (n at EOF).
// local
[[nodiscard]] AlVal xat_sl_ws(auto s, auto i, auto n) {
  const auto j = al_bytes_skip_ws(s, i);
  if ((j < n) && (al_at(s, j) == int64_t{59})) {
    const auto e = al_bytes_find_byte(s, j, int64_t{10});
    if (e < int64_t{0}) {
      return n;
    } else {
      return xat_sl_ws(s, al_fx_add(e, int64_t{1}), n);
    }
  } else {
    return j;
  }
}

/// Return the index just past the datum at i (after any `'`, backtick, `,` or `,@` prefixes), or -1 when it is missing
/// or unterminated.
// local
[[nodiscard]] AlVal xat_sl_skip_datum(auto s, auto i, auto n) {
  const auto j = xat_sl_ws(s, i, n);
  if (j >= n) {
    return int64_t{-1};
  } else {
    const auto c = al_at(s, j);
    const auto j1 = al_fx_add(j, int64_t{1});
    if (c == int64_t{40}) {
      return xat_sl_skip_from(s, j1, n, int64_t{-1});
    } else if (c == int64_t{41}) {
      return int64_t{-1};
    } else if ((c == int64_t{35}) && (j1 < n) && (al_at(s, j1) == int64_t{40})) {
      return xat_sl_skip_from(s, al_fx_add(j, int64_t{2}), n, int64_t{-1});
    } else if ((c == int64_t{39}) || (c == int64_t{96})) {
      return xat_sl_skip_datum(s, j1, n);
    } else if (c == int64_t{44}) {
      return xat_sl_skip_datum(
        s,
        al_if(((j1 < n) && (al_at(s, j1) == int64_t{64})), [&]() { return al_fx_add(j, int64_t{2}); }, [&]() { return j1; }),
        n
      );
    } else if ((c == int64_t{34}) || (c == int64_t{124})) {
      return xat_sl_delim_end(s, j1, j1, c);
    } else {
      return al_bytes_scan_atom(s, j);
    }
  }
}

/// Read the symbol at i (bare atom or unescaped `|sym|`) as `(values text end)`; text is nil for any other datum.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xat_sl_token(auto s, auto i, auto n) {
  const auto j = xat_sl_ws(s, i, n);
  if (j >= n) {
    return std::make_tuple(nullptr, j);
  } else {
    const auto c = al_at(s, j);
    if (c == int64_t{124}) {
      const auto [ni, sv] = xa_std_read_delimited(s, al_fx_add(j, int64_t{1}), n, int64_t{124});
      if (al_is_null(ni)) {
        return std::make_tuple(nullptr, n);
      } else {
        return std::make_tuple(sv, ni);
      }
    } else if (al_truthy(xat_sl_delim_p(c))) {
      return std::make_tuple(nullptr, j);
    } else {
      const auto e = al_bytes_scan_atom(s, j);
      return std::make_tuple(al_sub(s, j, e), e);
    }
  }
}

/// Recognize the definition heads the fn cap applies to (`def`, `def-`, `defun`, `defun-local`, `defmacro`).
// local
[[nodiscard]] AlVal xat_sl_def_head_p(auto h) {
  return (al_equal(h, "def") ||
    al_equal(h, "def-") ||
    al_equal(h, "defun") ||
    al_equal(h, "defun-local") ||
    al_equal(h, "defmacro"));
}

/// Return the name after a definition head, also inside a generic `(name a !e)` header, or nil.
// local
[[nodiscard]] AlVal xat_sl_def_name(auto s, auto i, auto n) {
  const auto j = xat_sl_ws(s, i, n);
  const auto [nm, _e] = xat_sl_token(
    s,
    al_if(((j < n) && (al_at(s, j) == int64_t{40})), [&]() { return al_fx_add(j, int64_t{1}); }, [&]() { return j; }),
    n
  );
  return nm;
}

/// Parse an `impl` header at i into `(values trait types end)` (trait nil when malformed): the concrete
/// `(Trait T1 ... Tn)` or, for a parameterized `(impl (vars ...) (Trait P1 ... Pn) ...)`, the trait application after
/// the variable list (the shared Wave-T15 rule: the second element is a list headed by a symbol that is no
/// definition keyword and no keyword). Each target keeps its raw source text, the tuple space-joined, so distinct
/// instantiations never share a scope and a single-target key reads exactly as before.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_sl_impl_hdr(auto s, auto i, auto n) {
  const auto j = xat_sl_ws(s, i, n);
  if ((j >= n) || (!(al_at(s, j) == int64_t{40}))) {
    return std::make_tuple(nullptr, nullptr, j);
  } else {
    const auto xe = xat_sl_skip_datum(s, j, n);
    const auto k = al_if((xe < int64_t{0}), [&]() { return n; }, [&]() { return xat_sl_ws(s, xe, n); });
    if (al_truthy(xat_sl_pimpl_y_p(s, k, n))) {
      return xat_sl_hdr_list(s, k, n);
    } else {
      return xat_sl_hdr_list(s, j, n);
    }
  }
}

/// Report whether the datum at k is a list headed by a symbol that is no definition keyword (by base name) and no
/// keyword: the trait application of a parameterized impl.
// local
[[nodiscard]] AlVal xat_sl_pimpl_y_p(auto s, auto k, auto n) {
  return al_and(
    (k < n),
    [&]() -> AlVal {
      return al_and(
        (al_at(s, k) == int64_t{40}),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto [h, _he] = xat_sl_token(s, al_fx_add(k, int64_t{1}), n);
            return ((!al_is_null(h)) &&
              (al_len(h) > int64_t{0}) &&
              (!(al_at_c<0>(h) == int64_t{58})) &&
              (!al_truthy(xat_sl_def_head_p(al_string_downcase(xat_sl_base_name(h))))));
          }();
        }
      );
    }
  );
}

/// Base name of a possibly module-qualified symbol text: everything after its last `/`.
// local
[[nodiscard]] AlVal xat_sl_base_name(auto h) {
  const auto sl = xat_sl_last_slash(h, int64_t{0}, int64_t{-1});
  if (sl < int64_t{0}) {
    return h;
  } else {
    return al_sub(h, al_fx_add(sl, int64_t{1}), al_len(h));
  }
}

/// Index of the last `/` of a string, or -1.
// local
[[nodiscard]] AlVal xat_sl_last_slash(auto h, auto i, auto best) {
  if (i >= al_len(h)) {
    return best;
  } else if (al_at(h, i) == int64_t{47}) {
    return xat_sl_last_slash(h, al_fx_add(i, int64_t{1}), i);
  } else {
    return xat_sl_last_slash(h, al_fx_add(i, int64_t{1}), best);
  }
}

/// Read the trait application list at j as `(values trait "T1 ... Tn" end)`, trait nil when malformed or empty.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_sl_hdr_list(auto s, auto j, auto n) {
  const auto [tr, te] = xat_sl_token(s, al_fx_add(j, int64_t{1}), n);
  if (al_is_null(tr)) {
    return std::make_tuple(nullptr, nullptr, j);
  } else {
    return xat_sl_hdr_tys(s, te, n, tr, nullptr, j);
  }
}

/// Collect the raw target texts of a trait application up to its `)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_sl_hdr_tys(auto s, auto i, auto n, auto tr, auto acc, auto j0) {
  const auto k = xat_sl_ws(s, i, n);
  if (k >= n) {
    return std::make_tuple(nullptr, nullptr, j0);
  } else if (al_at(s, k) == int64_t{41}) {
    if (al_is_null(acc)) {
      return std::make_tuple(nullptr, nullptr, j0);
    } else {
      return std::make_tuple(tr, al_string_join(al_reverse(acc), " "), al_fx_add(k, int64_t{1}));
    }
  } else {
    const auto ke = xat_sl_skip_datum(s, k, n);
    if (ke < int64_t{0}) {
      return std::make_tuple(nullptr, nullptr, j0);
    } else {
      return xat_sl_hdr_tys(s, ke, n, tr, al_cons(al_sub(s, k, ke), acc), j0);
    }
  }
}

/// Classify the list at j by its head: a definition is recorded as `(vec scope name start end)` and skipped whole (so
/// quoted templates inside it never count), `module`/`impl` bodies are walked at their allowed depth, and any other list
/// is skipped; returns `(values end acc err)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_sl_form(auto s, auto j, auto n, auto mode, auto scope, auto mname, auto acc) {
  const auto [head, he] = xat_sl_token(s, al_fx_add(j, int64_t{1}), n);
  const auto h = al_if(al_is_null(head), [&]() { return ""; }, [&]() { return al_string_downcase(head); });
  if (al_truthy(xat_sl_def_head_p(h))) {
    const auto e = xat_sl_skip_from(s, he, n, he);
    if (e < int64_t{0}) {
      return std::make_tuple(n, acc, "unterminated definition");
    } else {
      const auto nm = xat_sl_def_name(s, he, n);
      return std::make_tuple(e, al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_cons(std::vector<AlVal>{scope, al_string_downcase(nm), j, e}, acc); }), nullptr);
    }
  } else if ((mode == int64_t{0}) && al_equal(h, "module")) {
    const auto [mn, me] = xat_sl_token(s, he, n);
    if (al_is_null(mn)) {
      return xat_sl_skip_list(s, j, n, acc);
    } else {
      return xat_sl_body(s, me, n, int64_t{1}, al_format_sexp(al_list(al_sym("mod"), mn)), mn, acc);
    }
  } else if ((mode < int64_t{2}) && al_equal(h, "impl")) {
    const auto [tr, ty, ie] = xat_sl_impl_hdr(s, he, n);
    if (al_is_null(tr)) {
      return xat_sl_skip_list(s, j, n, acc);
    } else if (mode == int64_t{0}) {
      return xat_sl_body(
        s,
        ie,
        n,
        int64_t{2},
        al_format_sexp(al_list(al_sym("impl"), tr, ty)),
        mname,
        acc
      );
    } else {
      return xat_sl_body(
        s,
        ie,
        n,
        int64_t{3},
        al_format_sexp(al_list(al_sym("mod-impl"), mname, tr, ty)),
        mname,
        acc
      );
    }
  } else {
    return xat_sl_skip_list(s, j, n, acc);
  }
}

/// Skip the uninteresting list opening at j, returning `(values end acc err)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_sl_skip_list(auto s, auto j, auto n, auto acc) {
  const auto e = xat_sl_skip_from(s, al_fx_add(j, int64_t{1}), n, int64_t{-1});
  if (e < int64_t{0}) {
    return std::make_tuple(n, acc, "unterminated list");
  } else {
    return std::make_tuple(e, acc, nullptr);
  }
}

/// Walk a form sequence from i (mode 0 top level to EOF; 1 module, 2 impl, 3 module impl bodies ending at their `)`),
/// collecting definitions onto acc; returns `(values end acc err)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_sl_body(auto s, auto i, auto n, auto mode, auto scope, auto mname, auto acc) {
  const auto j = xat_sl_ws(s, i, n);
  if (j >= n) {
    return std::make_tuple(n, acc, al_if((mode == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_cat("unterminated ", scope, " body"); }));
  } else {
    const auto c = al_at(s, j);
    if (c == int64_t{41}) {
      if (mode == int64_t{0}) {
        return std::make_tuple(j, acc, "unbalanced ')'");
      } else {
        return std::make_tuple(al_fx_add(j, int64_t{1}), acc, nullptr);
      }
    } else if (c == int64_t{40}) {
      const auto [e, acc2, err] = xat_sl_form(s, j, n, mode, scope, mname, acc);
      if (al_is_null(err)) {
        return xat_sl_body(s, e, n, mode, scope, mname, acc2);
      } else {
        return std::make_tuple(j, acc2, err);
      }
    } else {
      const auto e = xat_sl_skip_datum(s, j, n);
      if (e < int64_t{0}) {
        return std::make_tuple(j, acc, "unterminated datum");
      } else {
        return xat_sl_body(s, e, n, mode, scope, mname, acc);
      }
    }
  }
}

/// Count LF bytes in s[i, lim) by hopping between hits, accumulating onto acc.
// local
[[nodiscard]] AlVal xat_sl_count_nl(auto s, auto i, auto lim, auto acc) {
  const auto q = al_bytes_find_byte(s, i, int64_t{10});
  if ((q < int64_t{0}) || (q >= lim)) {
    return acc;
  } else {
    return xat_sl_count_nl(s, al_fx_add(q, int64_t{1}), lim, al_fx_add(acc, int64_t{1}));
  }
}

/// Physical line count with `wc -l` semantics plus one for a non-empty final line lacking its LF.
[[nodiscard]] AlVal xat_sl_loc(auto s) {
  const auto n = al_len(s);
  const auto k = xat_sl_count_nl(s, int64_t{0}, n, int64_t{0});
  if ((n > int64_t{0}) && (!(al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{10}))) {
    return al_fx_add(k, int64_t{1});
  } else {
    return k;
  }
}

/// Scan one source text into `(values defs err)` with defs in source order, skipping a line-0 `#!` like the reader.
[[nodiscard]] std::tuple<AlVal, AlVal> xat_sl_scan_defs(auto s) {
  const auto n = al_len(s);
  const auto e0 = (((n >= int64_t{2}) && al_string_eq_at(s, int64_t{0}, "#!")) ? al_bytes_find_byte(s, int64_t{0}, int64_t{10}) : int64_t{0});
  const auto i0 = al_if((e0 < int64_t{0}), [&]() { return n; }, [&]() { return e0; });
  const auto [e, acc, err] = xat_sl_body(s, i0, n, int64_t{0}, "top", "", nullptr);
  return std::make_tuple(al_reverse(acc), al_if(al_is_null(err), [&]() { return nullptr; }, [&]() { return al_cat(err, " near line ", al_str(al_fx_add(xat_sl_count_nl(s, int64_t{0}, xat_sl_min(e, n), int64_t{0}), int64_t{1}))); }));
}

/// Attach line facts to ordered definitions with one forward LF cursor: each becomes `(vec scope name line span w)`,
/// where w is the docblock waiver state (0, 1, or an error string) when wok says the text has a waiver marker.
// local
[[nodiscard]] AlVal xat_sl_spans(auto s, auto defs, auto pos, auto line, auto wok, auto acc) {
  if (al_is_null(defs)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(defs);
    const auto st = al_at_c<2>(d);
    const auto cl = al_fx_sub(al_at_c<3>(d), int64_t{1});
    const auto l1 = xat_sl_count_nl(s, pos, st, line);
    const auto l2 = xat_sl_count_nl(s, st, cl, l1);
    return xat_sl_spans(
      s,
      al_tail(defs),
      cl,
      l2,
      wok,
      al_cons(std::vector<AlVal>{
        al_at_c<0>(d),
        al_at_c<1>(d),
        al_fx_add(l1, int64_t{1}),
        al_fx_add(al_fx_sub(l2, l1), int64_t{1}),
        al_if(al_truthy(wok), [&]() { return xat_sl_waiver(s, st); }, [&]() { return int64_t{0}; }),
      }, acc)
    );
  }
}

/// Pure per-file facts for the lint fold (run in parallel): `(vec path loc scan-err defs)` with spanned definitions.
// local
[[nodiscard]] AlVal xat_sl_file_facts(auto src) {
  const auto path = al_head(src);
  const auto s = al_tail(src);
  const auto loc = xat_sl_loc(s);
  const auto [defs, err] = xat_sl_scan_defs(s);
  if (al_is_null(err)) {
    return std::vector<AlVal>{
      path,
      loc,
      nullptr,
      xat_sl_spans(
        s,
        defs,
        int64_t{0},
        int64_t{0},
        xat_contains(s, "lint:allow-long-fn"),
        nullptr
      ),
    };
  } else {
    return std::vector<AlVal>{path, loc, err, nullptr};
  }
}

/// Return the index of the first byte of the line containing p.
// local
[[nodiscard]] AlVal xat_sl_line_start(auto s, auto p) {
  if (p <= int64_t{0}) {
    return int64_t{0};
  } else if (al_at(s, al_fx_sub(p, int64_t{1})) == int64_t{10}) {
    return p;
  } else {
    return xat_sl_line_start(s, al_fx_sub(p, int64_t{1}));
  }
}

/// Report whether s[i, j) holds only spaces and tabs.
// local
[[nodiscard]] AlVal xat_sl_blank_p(auto s, auto i, auto j) {
  if (i >= j) {
    return true;
  } else if ((al_at(s, i) == int64_t{32}) || (al_at(s, i) == int64_t{9})) {
    return xat_sl_blank_p(s, al_fx_add(i, int64_t{1}), j);
  } else {
    return nullptr;
  }
}

/// Walk the contiguous `;;` docblock ending just above line start ls (a blank or code line ends it); returns found
/// (0 none, 1 waived) or an error string for a waiver marker without a reason.
// local
[[nodiscard]] AlVal xat_sl_doc_waiver(auto s, auto ls, auto found) {
  if (ls <= int64_t{0}) {
    return found;
  } else {
    const auto ps = xat_sl_line_start(s, al_fx_sub(ls, int64_t{1}));
    const auto ln = xat_trim(al_sub(s, ps, al_fx_sub(ls, int64_t{1})));
    if (!(al_truthy(xat_startswith(ln, ";;")))) {
      return found;
    } else if (al_truthy(xat_startswith(ln, ";; lint:allow-long-fn"))) {
      const auto rest = al_sub(ln, int64_t{21}, al_len(ln));
      if (al_equal(xat_trim(rest), "") || (!al_truthy(xat_is_ws_cc(al_at_c<0>(rest))))) {
        return "`;; lint:allow-long-fn` waiver needs a non-empty reason";
      } else {
        return xat_sl_doc_waiver(s, ps, int64_t{1});
      }
    } else {
      return xat_sl_doc_waiver(s, ps, found);
    }
  }
}

/// Waiver state of the definition starting at p: its `(` must lead its line so the adjacent docblock attaches.
// local
[[nodiscard]] AlVal xat_sl_waiver(auto s, auto p) {
  const auto ls = xat_sl_line_start(s, p);
  if (al_truthy(xat_sl_blank_p(s, ls, p))) {
    return xat_sl_doc_waiver(s, ls, int64_t{0});
  } else {
    return int64_t{0};
  }
}

/// File LOC cap for a repo-relative path: 2,000 under lib/, 3,000 under src/ and tools/.
// local
[[nodiscard]] AlVal xat_sl_file_cap(auto p) {
  if (al_truthy(xat_startswith(p, "lib/"))) {
    return int64_t{2000};
  } else {
    return int64_t{3000};
  }
}

/// Report whether a ratchet path is canonical: relative, `.aln`, under src/, tools/ or lib/, with no `./`, `..` or `//`.
// local
[[nodiscard]] AlVal xat_sl_canon_path_p(auto p) {
  return al_and(
    al_is_str(p),
    [&]() -> AlVal {
      return al_and(
        (al_len(p) > int64_t{4}),
        [&]() -> AlVal {
          return al_and(
            xat_endswith(p, ".aln"),
            [&]() -> AlVal {
              return al_and(
                al_or(
                  xat_startswith(p, "src/"),
                  [&]() -> AlVal {
                    return al_or(xat_startswith(p, "tools/"), [&]() -> AlVal { return xat_startswith(p, "lib/"); });
                  }
                ),
                [&]() -> AlVal {
                  return ((!(al_truthy(xat_contains(p, "//")))) &&
                    (!(al_truthy(xat_contains(p, "/./")))) &&
                    (!(al_truthy(xat_contains(p, "..")))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Report whether every element of a proper list is a string.
// local
[[nodiscard]] AlVal xat_sl_all_str_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_is_str(al_head(xs))) {
    return xat_sl_all_str_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Validate a ratchet scope datum (`top`, `(mod M)`, `(impl T Ty)`, `(mod-impl M T Ty)`, string fields) and return its
/// canonical printed text (the same text the scanner builds), or nil.
// local
[[nodiscard]] AlVal xat_sl_scope_text(auto sc) {
  if (al_is_sym(sc)) {
    if (al_equal(al_str(sc), "top")) {
      return "top";
    } else {
      return nullptr;
    }
  } else if (al_is_pair(sc) && al_is_sym(al_head(sc)) && al_truthy(xat_sl_all_str_p(al_tail(sc)))) {
    const auto h = al_str(al_head(sc));
    const auto k = xat_list_len(al_tail(sc));
    if ((al_equal(h, "mod") && (k == int64_t{1})) ||
      (al_equal(h, "impl") && (k == int64_t{2})) ||
      (al_equal(h, "mod-impl") && (k == int64_t{3}))) {
      return al_format_sexp(sc);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Report whether x is an integer limit in (lo, 10^9].
// local
[[nodiscard]] AlVal xat_sl_limit_p(auto x, auto lo) {
  return (al_is_int(x) && (!al_is_f64(x)) && (x > lo) && (x <= int64_t{1000000000}));
}

/// Join the path, scope text and lowercase name of a definition into its ratchet map key.
// local
[[nodiscard]] AlVal xat_sl_key(auto path, auto scope, auto name) {
  return al_cat(path, "\t", scope, "\t", name);
}

/// Validate `(files ...)` entries `("path" ceiling)` into `(values err fmap order)`, rejecting non-canonical paths,
/// duplicates and ceilings that do not exceed the path's file cap.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_sl_parse_files(auto es, auto fmap, auto order) {
  if (al_is_null(es)) {
    return std::make_tuple(nullptr, fmap, al_reverse(order));
  } else {
    const auto e = al_head(es);
    const auto txt = al_format_sexp(e);
    const auto ok = al_and(
      al_is_pair(e),
      [&]() -> AlVal {
        return al_and(
          (xat_list_len(e) == int64_t{2}),
          [&]() -> AlVal {
            return al_and(
              xat_sl_canon_path_p(al_head(e)),
              [&]() -> AlVal {
                return xat_sl_limit_p(al_nth(int64_t{1}, e), int64_t{0});
              }
            );
          }
        );
      }
    );
    if (!al_truthy(ok)) {
      return std::make_tuple(al_cat("bad (files ...) entry ", txt, " (want (\"<canonical path>\" <positive ceiling>))"), fmap, order);
    } else if (al_has(fmap, al_head(e))) {
      return std::make_tuple(al_cat("duplicate (files ...) entry ", txt), fmap, order);
    } else if (al_nth(int64_t{1}, e) <= xat_sl_file_cap(al_head(e))) {
      return std::make_tuple(al_cat("(files ...) entry ", txt, " is within the ", al_str(xat_sl_file_cap(al_head(e))), "-LOC cap; remove it"), fmap, order);
    } else {
      return xat_sl_parse_files(
        al_tail(es),
        al_put(fmap, al_head(e), al_nth(int64_t{1}, e)),
        al_cons(al_head(e), order)
      );
    }
  }
}

/// Validate `(funcs ...)` entries `("path" scope "name" ceiling)` into `(values err fnmap order)`, rejecting bad scopes,
/// non-lowercase names, duplicate keys and ceilings that do not exceed the 150-LOC fn cap.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_sl_parse_funcs(auto es, auto fnmap, auto order) {
  if (al_is_null(es)) {
    return std::make_tuple(nullptr, fnmap, al_reverse(order));
  } else {
    const auto e = al_head(es);
    const auto txt = al_format_sexp(e);
    const auto ok = al_and(
      al_is_pair(e),
      [&]() -> AlVal {
        return al_and(
          (xat_list_len(e) == int64_t{4}),
          [&]() -> AlVal {
            return al_and(
              xat_sl_canon_path_p(al_head(e)),
              [&]() -> AlVal {
                return al_and(
                  (!(al_is_null(xat_sl_scope_text(al_nth(int64_t{1}, e))))),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_str(al_nth(int64_t{2}, e)),
                      [&]() -> AlVal {
                        return al_and(
                          (al_len(al_nth(int64_t{2}, e)) > int64_t{0}),
                          [&]() -> AlVal {
                            return al_and(
                              al_equal(al_nth(int64_t{2}, e), al_string_downcase(al_nth(int64_t{2}, e))),
                              [&]() -> AlVal {
                                return xat_sl_limit_p(al_nth(int64_t{3}, e), int64_t{0});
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
    const auto key = al_if(al_truthy(ok), [&]() { return xat_sl_key(al_head(e), xat_sl_scope_text(al_nth(int64_t{1}, e)), al_nth(int64_t{2}, e)); }, [&]() { return ""; });
    if (!al_truthy(ok)) {
      return std::make_tuple(al_cat("bad (funcs ...) entry ", txt, " (want (\"<canonical path>\" <scope> \"<lowercase name>\" <ceiling>))"), fnmap, order);
    } else if (al_has(fnmap, key)) {
      return std::make_tuple(al_cat("duplicate (funcs ...) entry ", txt), fnmap, order);
    } else if (al_nth(int64_t{3}, e) <= int64_t{150}) {
      return std::make_tuple(al_cat("(funcs ...) entry ", txt, " is within the 150-LOC fn cap; remove it"), fnmap, order);
    } else {
      return xat_sl_parse_funcs(
        al_tail(es),
        al_put(fnmap, key, al_nth(int64_t{3}, e)),
        al_cons(std::vector<AlVal>{key, txt, al_nth(int64_t{3}, e), al_head(e)}, order)
      );
    }
  }
}

/// Report whether form f is a list headed by the symbol named h.
// local
[[nodiscard]] AlVal xat_sl_head_p(auto f, auto h) {
  return (al_is_pair(f) && al_is_sym(al_head(f)) && al_equal(al_str(al_head(f)), h));
}

/// Parse and validate tools/size_ratchet.sexp text into a state map (`max-waivers`, `fmap`, `forder`, `fnmap`,
/// `fnorder`) or an error string, enforcing the exact `(size-ratchet (caps ...) (max-waivers N) (files ...) (funcs ...))`
/// shape with the fixed caps.
[[nodiscard]] AlVal xat_sl_parse_ratchet(auto txt) {
  const auto r = al_try_parse_lisp(txt);
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return al_cat("tools/size_ratchet.sexp: unreadable: ", al_at_c<1>(r));
  } else {
    const auto forms = al_at_c<1>(r);
    const auto f = al_if((al_is_pair(forms) && al_is_null(al_tail(forms))), [&]() { return al_head(forms); }, [&]() { return nullptr; });
    const auto ok = al_and(
      xat_sl_head_p(f, "size-ratchet"),
      [&]() -> AlVal {
        return al_and(
          (xat_list_len(f) == int64_t{5}),
          [&]() -> AlVal {
            return al_and(
              xat_sl_head_p(al_nth(int64_t{1}, f), "caps"),
              [&]() -> AlVal {
                return al_and(
                  xat_sl_head_p(al_nth(int64_t{2}, f), "max-waivers"),
                  [&]() -> AlVal {
                    return al_and(
                      xat_sl_head_p(al_nth(int64_t{3}, f), "files"),
                      [&]() -> AlVal {
                        return xat_sl_head_p(al_nth(int64_t{4}, f), "funcs");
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
    const auto mw = al_if(al_truthy(ok), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return nullptr; });
    if (!al_truthy(ok)) {
      return "tools/size_ratchet.sexp: want exactly one (size-ratchet (caps ...) (max-waivers N) (files ...) (funcs ...)) form";
    } else if (!(al_equal(al_format_sexp(al_nth(int64_t{1}, f)), "(caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))"))) {
      return "tools/size_ratchet.sexp: (caps ...) must stay exactly (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))";
    } else if (!((xat_list_len(mw) == int64_t{2}) &&
      al_truthy(xat_sl_limit_p(al_nth(int64_t{1}, mw), int64_t{-1})))) {
      return "tools/size_ratchet.sexp: want (max-waivers <non-negative integer>)";
    } else {
      const auto [e1, fmap, forder] = xat_sl_parse_files(al_tail(al_nth(int64_t{3}, f)), AlMap{}, nullptr);
      const auto [e2, fnmap, fnorder] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
        if (al_is_null(e1)) {
          return xat_sl_parse_funcs(al_tail(al_nth(int64_t{4}, f)), AlMap{}, nullptr);
        } else {
          return std::make_tuple(nullptr, nullptr, nullptr);
        }
      }();
      if (!al_is_null(e1)) {
        return al_cat("tools/size_ratchet.sexp: ", e1);
      } else if (!al_is_null(e2)) {
        return al_cat("tools/size_ratchet.sexp: ", e2);
      } else {
        const auto m = al_put(AlMap{}, "max-waivers", al_nth(int64_t{1}, mw));
        const auto m_2 = al_put(m, "fmap", fmap);
        const auto m_3 = al_put(m_2, "forder", forder);
        const auto m_4 = al_put(m_3, "fnmap", fnmap);
        return al_put(m_4, "fnorder", fnorder);
      }
    }
  }
}

/// Push one violation onto the lint state's error list.
// local
[[nodiscard]] AlVal xat_sl_err(auto st, auto msg) {
  return al_put(st, "errs", al_cons(msg, al_get(st, "errs")));
}

/// Check one definition: waiver accounting, ratcheted keys (max span recorded for the final pass, looked up only in
/// files with funcs entries) and the fn cap.
// local
[[nodiscard]] AlVal xat_sl_check_def(auto st, auto path, auto d, auto rat) {
  const auto scope = al_at_c<0>(d);
  const auto nm = al_at_c<1>(d);
  const auto span = al_at_c<3>(d);
  const auto wr = al_at_c<4>(d);
  const auto w = al_if(al_is_str(wr), [&]() { return int64_t{0}; }, [&]() { return wr; });
  const auto key = al_if(al_truthy(rat), [&]() { return xat_sl_key(path, scope, nm); }, [&]() { return ""; });
  const auto st_2 = al_if((w == int64_t{1}), [&]() { return al_put(st, "waivers", al_fx_add(al_get(st, "waivers"), int64_t{1})); }, [&]() { return st; });
  if (al_is_str(wr)) {
    return xat_sl_err(
      st_2,
      al_cat(path, ":", al_str(al_at_c<2>(d)), " ", scope, " \"", nm, "\": ", wr)
    );
  } else if (al_truthy(rat) && al_has(al_get(st_2, "fnmap"), key)) {
    const auto fs = al_get(st_2, "fspan");
    return al_put(st_2, "fspan", al_put(fs, key, [&]() -> AlVal {
      if (w == int64_t{1}) {
        return int64_t{-1};
      } else if (al_has(fs, key)) {
        return xat_sl_max_span(al_get(fs, key), span);
      } else {
        return span;
      }
    }()));
  } else if ((span > int64_t{150}) && (w == int64_t{0})) {
    return xat_sl_err(
      st_2,
      al_cat(path, ":", al_str(al_at_c<2>(d)), " ", scope, " \"", nm, "\": ", al_str(span), " LOC exceeds the 150-LOC fn cap (decompose it into named helpers;", " tools/size_ratchet.sexp admits no new exemptions)")
    );
  } else {
    return st_2;
  }
}

/// Combine two recorded spans for a duplicated key, keeping the waiver sentinel -1 sticky.
// local
[[nodiscard]] AlVal xat_sl_max_span(auto a, auto b) {
  if (a < int64_t{0}) {
    return a;
  } else if (a > b) {
    return a;
  } else {
    return b;
  }
}

/// Fold xat-sl-check-def over a file's definitions.
// local
[[nodiscard]] AlVal xat_sl_check_defs(auto st, auto path, auto ds, auto rat) {
  if (al_is_null(ds)) {
    return st;
  } else {
    return xat_sl_check_defs(xat_sl_check_def(st, path, al_head(ds), rat), path, al_tail(ds), rat);
  }
}

/// Fold one file's facts: record ratcheted file LOC, flag new over-cap files and scan errors, then check definitions.
// local
[[nodiscard]] AlVal xat_sl_check_file(auto st, auto f) {
  const auto path = al_at_c<0>(f);
  const auto loc = al_at_c<1>(f);
  const auto cap = xat_sl_file_cap(path);
  const auto st_2 = al_put(st, "nfiles", al_fx_add(al_get(st, "nfiles"), int64_t{1}));
  const auto st_3 = [&]() -> AlVal {
    if (al_has(al_get(st_2, "fmap"), path)) {
      return al_put(st_2, "floc", al_put(al_get(st_2, "floc"), path, loc));
    } else if (loc > cap) {
      return xat_sl_err(
        st_2,
        al_cat(path, ": ", al_str(loc), " LOC exceeds the ", al_str(cap), "-LOC file cap (split it; tools/size_ratchet.sexp admits no new exemptions)")
      );
    } else {
      return st_2;
    }
  }();
  if (!al_is_null(al_at_c<2>(f))) {
    return xat_sl_err(st_3, al_cat(path, ": size-lint scanner: ", al_at_c<2>(f)));
  } else {
    return xat_sl_check_defs(
      al_put(st_3, "ndefs", al_fx_add(al_get(st_3, "ndefs"), xat_list_len(al_at_c<3>(f)))),
      path,
      al_at_c<3>(f),
      al_has(al_get(st_3, "fnpaths"), path)
    );
  }
}

/// Final pass over `(files ...)` entries in ratchet order: stale, now-under-cap, and over-ceiling checks.
// local
[[nodiscard]] AlVal xat_sl_final_files(auto st, auto ps) {
  if (al_is_null(ps)) {
    return st;
  } else {
    const auto p = al_head(ps);
    const auto c = al_get(al_get(st, "fmap"), p);
    const auto cap = xat_sl_file_cap(p);
    const auto fl = al_get(st, "floc");
    const auto st_2 = [&]() -> AlVal {
      if (!(al_has(fl, p))) {
        return xat_sl_err(
          st,
          al_cat("stale tools/size_ratchet.sexp (files ...) entry ", p, ": file not found; remove it")
        );
      } else if (al_get(fl, p) <= cap) {
        return xat_sl_err(
          st,
          al_cat(p, ": ", al_str(al_get(fl, p)), " LOC is now within the ", al_str(cap), "-LOC cap; remove its (files ...) entry from tools/size_ratchet.sexp")
        );
      } else if (al_get(fl, p) > c) {
        return xat_sl_err(
          st,
          al_cat(p, ": ", al_str(al_get(fl, p)), " LOC exceeds its tools/size_ratchet.sexp ceiling ", al_str(c), " (ceilings only ratchet down)")
        );
      } else {
        return st;
      }
    }();
    return xat_sl_final_files(st_2, al_tail(ps));
  }
}

/// Final pass over `(funcs ...)` entries in ratchet order: stale, waived, now-under-cap, and over-ceiling checks.
// local
[[nodiscard]] AlVal xat_sl_final_funcs(auto st, auto es) {
  if (al_is_null(es)) {
    return st;
  } else {
    const auto e = al_head(es);
    const auto key = al_at_c<0>(e);
    const auto txt = al_at_c<1>(e);
    const auto c = al_at_c<2>(e);
    const auto fs = al_get(st, "fspan");
    const auto sp = al_if(al_has(fs, key), [&]() { return al_get(fs, key); }, [&]() { return int64_t{0}; });
    const auto st_2 = [&]() -> AlVal {
      if (!(al_has(fs, key))) {
        return xat_sl_err(
          st,
          al_cat("stale tools/size_ratchet.sexp (funcs ...) entry ", txt, ": definition not found; remove it")
        );
      } else if (sp < int64_t{0}) {
        return xat_sl_err(
          st,
          al_cat(txt, ": waived definition must not also have a (funcs ...) entry")
        );
      } else if (sp <= int64_t{150}) {
        return xat_sl_err(
          st,
          al_cat(txt, ": ", al_str(sp), " LOC is now within the 150-LOC fn cap;", " remove its (funcs ...) entry from tools/size_ratchet.sexp")
        );
      } else if (sp > c) {
        return xat_sl_err(
          st,
          al_cat(txt, ": ", al_str(sp), " LOC exceeds its tools/size_ratchet.sexp ceiling ", al_str(c), " (ceilings only ratchet down)")
        );
      } else {
        return st;
      }
    }();
    return xat_sl_final_funcs(st_2, al_tail(es));
  }
}

/// Fold xat-sl-check-file over the facts list in source order.
// local
[[nodiscard]] AlVal xat_sl_check_files(auto st, auto fs) {
  if (al_is_null(fs)) {
    return st;
  } else {
    return xat_sl_check_files(xat_sl_check_file(st, al_head(fs)), al_tail(fs));
  }
}

/// Insert an `(idx size . src)` item into a list kept in descending size order.
// local
[[nodiscard]] AlVal xat_sl_ins_desc(auto x, auto xs, auto acc) {
  if (al_is_null(xs) || (al_head(al_tail(x)) >= al_head(al_tail(al_head(xs))))) {
    return xat_rev_prepend(acc, al_cons(x, xs));
  } else {
    return xat_sl_ins_desc(x, al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Tag each source with its index and byte size, sorted largest first for longest-processing-time packing.
// local
[[nodiscard]] AlVal xat_sl_by_size(auto srcs, auto i, auto acc) {
  if (al_is_null(srcs)) {
    return acc;
  } else {
    return xat_sl_by_size(
      al_tail(srcs),
      al_fx_add(i, int64_t{1}),
      xat_sl_ins_desc(
        al_cons(i, al_cons(al_len(al_tail(al_head(srcs))), al_head(srcs))),
        acc,
        nullptr
      )
    );
  }
}

/// Add item x to the least-loaded `(load . items)` group (first on ties), rebuilding the group list.
// local
[[nodiscard]] AlVal xat_sl_add_min(auto gs, auto x) {
  const auto lo = xat_sl_min_load(gs, al_head(al_head(gs)));
  return xat_sl_add_at(gs, x, lo, nullptr);
}

/// Return the smallest group load.
// local
[[nodiscard]] AlVal xat_sl_min_load(auto gs, auto m) {
  if (al_is_null(gs)) {
    return m;
  } else {
    return xat_sl_min_load(al_tail(gs), xat_sl_min(m, al_head(al_head(gs))));
  }
}

/// Put x into the first group whose load equals lo.
// local
[[nodiscard]] AlVal xat_sl_add_at(auto gs, auto x, auto lo, auto acc) {
  const auto g = al_head(gs);
  if (al_head(g) == lo) {
    return xat_rev_prepend(
      acc,
      al_cons(al_cons(al_fx_add(lo, al_head(al_tail(x))), al_cons(x, al_tail(g))), al_tail(gs))
    );
  } else {
    return xat_sl_add_at(al_tail(gs), x, lo, al_cons(g, acc));
  }
}

/// Pack size-sorted items greedily into the least-loaded group.
// local
[[nodiscard]] AlVal xat_sl_pack(auto items, auto gs) {
  if (al_is_null(items)) {
    return gs;
  } else {
    return xat_sl_pack(al_tail(items), xat_sl_add_min(gs, al_head(items)));
  }
}

/// Pure worker: facts for one packed group as `(idx . facts)` pairs.
// local
[[nodiscard]] AlVal xat_sl_group_facts(auto g) {
  return xat_sl_group_facts_loop(al_tail(g), nullptr);
}

/// Accumulate `(idx . facts)` for each `(idx size . src)` item of a group.
// local
[[nodiscard]] AlVal xat_sl_group_facts_loop(auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto x = al_head(items);
    return xat_sl_group_facts_loop(
      al_tail(items),
      al_cons(al_cons(al_head(x), xat_sl_file_facts(al_tail(al_tail(x)))), acc)
    );
  }
}

/// Index every `(idx . facts)` pair of every group result into one map.
// local
[[nodiscard]] AlVal xat_sl_index_facts(auto rs, auto i, auto m) {
  if (i >= al_len(rs)) {
    return m;
  } else {
    return xat_sl_index_facts(
      rs,
      al_fx_add(i, int64_t{1}),
      xat_sl_index_pairs(al_vec_ref(rs, i), m)
    );
  }
}

/// Insert a group's `(idx . facts)` pairs into the index map.
// local
[[nodiscard]] AlVal xat_sl_index_pairs(auto ps, auto m) {
  if (al_is_null(ps)) {
    return m;
  } else {
    return xat_sl_index_pairs(al_tail(ps), al_put(m, al_head(al_head(ps)), al_tail(al_head(ps))));
  }
}

/// Rebuild the facts list in source order from the index map.
// local
[[nodiscard]] AlVal xat_sl_facts_in_order(auto m, auto i, auto acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xat_sl_facts_in_order(m, al_fx_sub(i, int64_t{1}), al_cons(al_get(m, i), acc));
  }
}

/// Compute per-file facts in parallel: files are packed largest first into 32 byte-balanced groups (pmap-vec splits
/// its input into contiguous chunks, so one group per chunk keeps the critical path near the largest file).
// local
[[nodiscard]] AlVal xat_sl_facts_par(auto srcs) {
  const auto n = xat_list_len(srcs);
  const auto gs = xat_sl_pack(
    xat_sl_by_size(srcs, int64_t{0}, nullptr),
    xat_sl_rep_list(al_cons(int64_t{0}, nullptr), int64_t{32}, nullptr)
  );
  const auto rs = al_pmap(xat_sl_group_facts, al_vec_from_list(gs));
  return xat_sl_facts_in_order(
    xat_sl_index_facts(rs, int64_t{0}, AlMap{}),
    al_fx_sub(n, int64_t{1}),
    nullptr
  );
}

/// Build a list of k copies of x.
// local
[[nodiscard]] AlVal xat_sl_rep_list(auto x, auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xat_sl_rep_list(x, al_fx_sub(k, int64_t{1}), al_cons(x, acc));
  }
}

/// Collect the set of paths that own at least one `(funcs ...)` entry.
// local
[[nodiscard]] AlVal xat_sl_fn_paths(auto es, auto m) {
  if (al_is_null(es)) {
    return m;
  } else {
    return xat_sl_fn_paths(al_tail(es), al_put(m, al_at_c<3>(al_head(es)), true));
  }
}

/// Pure size-lint core over ratchet text and `(path . text)` sources: returns the final state map whose "errs" holds
/// every violation in order (empty when the tree conforms), or a ratchet schema error string.
[[nodiscard]] AlVal xat_sl_check(auto rtxt, auto srcs) {
  const auto st0 = xat_sl_parse_ratchet(rtxt);
  if (al_is_str(st0)) {
    return st0;
  } else {
    const auto st = al_put(al_put(al_put(st0, "errs", nullptr), "floc", AlMap{}), "fspan", AlMap{});
    const auto st_2 = al_put(al_put(al_put(st, "waivers", int64_t{0}), "nfiles", int64_t{0}), "ndefs", int64_t{0});
    const auto st_3 = al_put(st_2, "fnpaths", xat_sl_fn_paths(al_get(st_2, "fnorder"), AlMap{}));
    const auto st_4 = xat_sl_check_files(st_3, xat_sl_facts_par(srcs));
    const auto st_5 = xat_sl_final_files(st_4, al_get(st_4, "forder"));
    const auto st_6 = xat_sl_final_funcs(st_5, al_get(st_5, "fnorder"));
    const auto st_7 = [&]() -> AlVal {
      if (al_get(st_6, "waivers") > al_get(st_6, "max-waivers")) {
        return xat_sl_err(
          st_6,
          al_cat(al_str(al_get(st_6, "waivers")), " `;; lint:allow-long-fn` waivers exceed (max-waivers ", al_str(al_get(st_6, "max-waivers")), ") in tools/size_ratchet.sexp")
        );
      } else {
        return st_6;
      }
    }();
    return al_put(st_7, "errs", al_reverse(al_get(st_7, "errs")));
  }
}

/// Return the violation list of a lint result (a schema error string becomes a one-element list).
[[nodiscard]] AlVal xat_sl_errs(auto res) {
  if (al_is_str(res)) {
    return al_list(res);
  } else {
    return al_get(res, "errs");
  }
}

/// Take at most k leading elements of a list.
// local
[[nodiscard]] AlVal xat_sl_take(auto xs, auto k, auto acc) {
  if (al_is_null(xs) || (k <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    return xat_sl_take(al_tail(xs), al_fx_sub(k, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Report whether a path names a generated compiler source exempt from the size policy.
// local
[[nodiscard]] AlVal xat_sl_generated_p(auto p) {
  return al_or(
    al_equal(p, "src/xa_compiler_all.aln"),
    [&]() -> AlVal {
      return xat_startswith(p, "src/xa_air_rt_x64_tmpl_");
    }
  );
}

/// Split entries into `prefix/name` `.aln` files (minus generated ones) and visible subdirectories that are not symlinks.
// local
// effects: !fs-ro
[[nodiscard]] std::tuple<AlVal, AlVal> xat_sl_ls(auto dir, auto prefix, auto ents, auto files, auto dirs) {
  if (al_is_null(ents)) {
    return std::make_tuple(files, dirs);
  } else {
    const auto e = al_head(ents);
    const auto st = al_if(al_truthy(xat_startswith(e, ".")), [&]() { return nullptr; }, [&]() { return al_sys_stat(xat_path_join(dir, e)); });
    if (al_is_null(st)) {
      return xat_sl_ls(dir, prefix, al_tail(ents), files, dirs);
    } else if (al_truthy(al_nth(int64_t{3}, st))) {
      return xat_sl_ls(
        dir,
        prefix,
        al_tail(ents),
        files,
        al_if(al_truthy(al_nth(int64_t{3}, sys_lstat(xat_path_join(dir, e)))), [&]() { return al_cons(e, dirs); }, [&]() { return dirs; })
      );
    } else if (al_truthy(xat_endswith(e, ".aln")) &&
      (!(al_truthy(xat_sl_generated_p(al_cat(prefix, e)))))) {
      return xat_sl_ls(dir, prefix, al_tail(ents), al_cons(al_cat(prefix, e), files), dirs);
    } else {
      return xat_sl_ls(dir, prefix, al_tail(ents), files, dirs);
    }
  }
}

/// Prefix each name with `pfx`.
// local
[[nodiscard]] AlVal xat_sl_prefix_all(auto pfx, auto names, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xat_sl_prefix_all(pfx, al_tail(names), al_cons(al_cat(pfx, al_head(names)), acc));
  }
}

/// Collect `.aln` files of each pending repo-relative directory, recursing into every subdirectory when deep.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_sl_walk(auto root, auto pend, auto deep, auto acc) {
  const auto abs = al_if(al_is_null(pend), [&]() { return ""; }, [&]() { return xat_path_join(root, al_head(pend)); });
  if (al_is_null(pend)) {
    return acc;
  } else if (!al_truthy(xat_stat_exists(abs))) {
    return xat_sl_walk(root, al_tail(pend), deep, acc);
  } else {
    const auto [fs, ds] = xat_sl_ls(abs, al_cat(al_head(pend), "/"), sys_readdir(abs), nullptr, nullptr);
    return xat_sl_walk(
      root,
      xat_append_list(
        al_if(al_truthy(deep), [&]() { return xat_sl_prefix_all(al_cat(al_head(pend), "/"), ds, nullptr); }, [&]() { return nullptr; }),
        al_tail(pend)
      ),
      deep,
      xat_append_list(fs, acc)
    );
  }
}

/// Discover every policy-scoped hand-written `.aln` file (src/*.aln, tools/** and lib/** at any depth), sorted.
// effects: !fs-ro
[[nodiscard]] AlVal xat_sl_discover(auto root) {
  return xat_sort_strs(
    xat_append_list(
      xat_sl_walk(root, al_list("src"), nullptr, nullptr),
      xat_sl_walk(root, al_list("tools", "lib"), true, nullptr)
    )
  );
}

/// Read each repo-relative path into a `(path . text)` pair, preserving order.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_sl_read_all(auto root, auto rels, auto acc) {
  if (al_is_null(rels)) {
    return al_reverse(acc);
  } else {
    return xat_sl_read_all(
      root,
      al_tail(rels),
      al_cons(al_cons(al_head(rels), al_read_file(xat_path_join(root, al_head(rels)))), acc)
    );
  }
}

/// Phase 0 size ratchet lint (docs/REFACTORING-PLAN.md sections 2.1 and 2.2): nil when every policy-scoped file and
/// definition conforms to tools/size_ratchet.sexp, else a summary; a missing ratchet fails closed if a Makefile exists.
// effects: !fs-ro
[[nodiscard]] AlVal xat_phase0_size_lint(auto root) {
  const auto rp = xat_path_join(root, "tools/size_ratchet.sexp");
  if (!al_truthy(xat_stat_exists(rp))) {
    if (al_truthy(xat_stat_exists(xat_path_join(root, "Makefile")))) {
      return al_cat(rp, " is missing from a checkout (fail closed)");
    } else {
      return nullptr;
    }
  } else {
    const auto errs = xat_sl_errs(xat_sl_check(al_read_file(rp), xat_sl_read_all(root, xat_sl_discover(root), nullptr)));
    if (al_is_null(errs)) {
      return nullptr;
    } else {
      return al_cat(al_str(xat_list_len(errs)), " violation(s): ", al_string_join(xat_sl_take(errs, int64_t{8}, nullptr), "; "), ((xat_list_len(errs) > int64_t{8}) ? "; ..." : ""));
    }
  }
}

/// Strip an optional `src/` prefix and `.aln` suffix from a module path, yielding its bare `xa_*` stem.
// local
[[nodiscard]] AlVal xat_ms_stem(auto p) {
  const auto a = al_if(al_truthy(xat_startswith(p, "src/")), [&]() { return al_sub(p, int64_t{4}, al_len(p)); }, [&]() { return p; });
  if (al_truthy(xat_endswith(a, ".aln"))) {
    return al_sub(a, int64_t{0}, al_fx_sub(al_len(a), int64_t{4}));
  } else {
    return a;
  }
}

/// Map module paths to stems, adding an `xa_` prefix to bare Makefile names.
// local
[[nodiscard]] AlVal xat_ms_stems(auto ps, auto pfx, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    return xat_ms_stems(
      al_tail(ps),
      pfx,
      al_if(al_equal(al_head(ps), ""), [&]() { return acc; }, [&]() { return al_cons(al_cat(pfx, xat_ms_stem(al_head(ps))), acc); })
    );
  }
}

/// Return the index of the first ASCII whitespace byte (space, tab, LF, VT, FF, CR) in s[i, n), or n.
// local
[[nodiscard]] AlVal xat_ms_word_end(auto s, auto i, auto n) {
  if ((i >= n) ||
    (al_at(s, i) == int64_t{32}) ||
    ((al_at(s, i) >= int64_t{9}) && (al_at(s, i) <= int64_t{13}))) {
    return i;
  } else {
    return xat_ms_word_end(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Split s[i, n) on runs of ASCII whitespace into non-empty words.
// local
[[nodiscard]] AlVal xat_ms_words(auto s, auto i, auto n, auto acc) {
  const auto e = xat_ms_word_end(s, i, n);
  if (i >= n) {
    return al_reverse(acc);
  } else if (e == i) {
    return xat_ms_words(s, al_fx_add(i, int64_t{1}), n, acc);
  } else {
    return xat_ms_words(s, e, n, al_cons(al_sub(s, i, e), acc));
  }
}

/// Extract the ordered `COMPILER_MODULES` stems from the Makefile's single-line `$(addprefix src/xa_,...)`, or nil.
// local
[[nodiscard]] AlVal xat_ms_makefile_mods(auto txt) {
  const auto pat = "\nCOMPILER_MODULES := $(addprefix src/xa_,";
  const auto p = al_string_find(txt, pat, int64_t{0});
  if (p < int64_t{0}) {
    return nullptr;
  } else {
    const auto st = al_fx_add(p, al_len(pat));
    const auto en = al_bytes_find_byte(txt, st, int64_t{41});
    const auto nl = al_bytes_find_byte(txt, st, int64_t{10});
    if ((en < int64_t{0}) || ((nl >= int64_t{0}) && (nl < en))) {
      return nullptr;
    } else {
      return xat_ms_stems(xat_ms_words(txt, st, en, nullptr), "xa_", nullptr);
    }
  }
}

/// Return the module stems of the first top-level definition named name among a text's scanned defs, or nil.
// local
[[nodiscard]] AlVal xat_ms_def_mods_in(auto txt, auto defs, auto name) {
  if (al_is_null(defs)) {
    return nullptr;
  } else if (!(al_equal(al_at_c<0>(al_head(defs)), "top") && al_equal(al_at_c<1>(al_head(defs)), name))) {
    return xat_ms_def_mods_in(txt, al_tail(defs), name);
  } else {
    const auto r = al_try_parse_lisp(al_sub(txt, al_at_c<2>(al_head(defs)), al_at_c<3>(al_head(defs))));
    if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return xat_ms_stems(al_reverse(xat_collect_strs(al_head(al_at_c<1>(r)), nullptr)), "", nullptr);
    } else {
      return nullptr;
    }
  }
}

/// Return the ordered module stems listed by the top-level `(def name ...)` in a source text (any line, head case or
/// spacing, via the size lint's scanner), or nil when absent.
// local
[[nodiscard]] AlVal xat_ms_def_mods(auto txt, auto name) {
  const auto [defs, err] = xat_sl_scan_defs(txt);
  if (al_is_null(err)) {
    return xat_ms_def_mods_in(txt, defs, name);
  } else {
    return nullptr;
  }
}

/// Describe the first ordered difference between two module lists, or nil when equal.
// local
[[nodiscard]] AlVal xat_ms_diff(auto a, auto b, auto k) {
  if (al_is_null(a) && al_is_null(b)) {
    return nullptr;
  } else if (al_is_null(a)) {
    return al_cat("extra module ", al_head(b), " at position ", al_str(k));
  } else if (al_is_null(b)) {
    return al_cat("missing module ", al_head(a), " at position ", al_str(k));
  } else if (al_equal(al_head(a), al_head(b))) {
    return xat_ms_diff(al_tail(a), al_tail(b), al_fx_add(k, int64_t{1}));
  } else {
    return al_cat("position ", al_str(k), ": Makefile has ", al_head(a), " but found ", al_head(b));
  }
}

/// Check each `(rel-path . def-name)` list source against the Makefile order, returning the first mismatch.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_ms_check_all(auto root, auto want, auto srcs) {
  if (al_is_null(srcs)) {
    return nullptr;
  } else {
    const auto rel = al_head(al_head(srcs));
    const auto p = xat_path_join(root, rel);
    const auto got = al_if(al_truthy(xat_stat_exists(p)), [&]() { return xat_ms_def_mods(al_read_file(p), al_tail(al_head(srcs))); }, [&]() { return nullptr; });
    const auto d = al_if(al_is_null(got), [&]() { return "list not found"; }, [&]() { return xat_ms_diff(want, got, int64_t{0}); });
    if (al_is_null(d)) {
      return xat_ms_check_all(root, want, al_tail(srcs));
    } else {
      return al_cat(rel, " (", al_tail(al_head(srcs)), "): ", d);
    }
  }
}

/// Extract the substring of `txt` for `(routine "<rname>" ...` up to the next `(routine "` or EOF.
// local
[[nodiscard]] AlVal xat_r2_routine_slice(auto txt, auto rname) {
  const auto needle = al_cat("(routine \"", al_cat(rname, "\""));
  const auto s = al_string_find(txt, needle, int64_t{0});
  if (s < int64_t{0}) {
    return "";
  } else {
    const auto e = al_string_find(txt, "(routine \"", al_fx_add(s, al_len(needle)));
    if (e < int64_t{0}) {
      return al_sub(txt, s, al_len(txt));
    } else {
      return al_sub(txt, s, e);
    }
  }
}

/// Parse a non-negative decimal integer starting at index `i` in `s`, returning `(val . next-i)` or `nil`.
// local
[[nodiscard]] AlVal xat_r2_parse_nat(auto s, auto i, auto acc, auto any) {
  if (i >= al_len(s)) {
    if (al_truthy(any)) {
      return al_cons(acc, i);
    } else {
      return nullptr;
    }
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xat_r2_parse_nat(
        s,
        al_fx_add(i, int64_t{1}),
        al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(c, int64_t{48})),
        true
      );
    } else if (al_truthy(any)) {
      return al_cons(acc, i);
    } else {
      return nullptr;
    }
  }
}

/// Scan all `(+ tc <N>)` raw offsets in `txt` and fail if any 8-byte access overlaps TC+73728..73759.
// local
[[nodiscard]] AlVal xat_r2_scan_raw_tc_offs(auto rel, auto txt, auto pos) {
  const auto hit = al_string_find(txt, "(+ tc ", pos);
  if (hit < int64_t{0}) {
    return nullptr;
  } else {
    const auto p0 = al_fx_add(hit, int64_t{6});
    const auto pr = xat_r2_parse_nat(txt, p0, int64_t{0}, nullptr);
    if ((!al_is_null(pr)) && (al_head(pr) >= int64_t{73721}) && (al_head(pr) <= int64_t{73759})) {
      return al_cat(rel, ": raw (+ tc ", al_cat(al_str(al_head(pr)), ") overlaps TC+73728..73759 (ext-bytes slots)"));
    } else {
      return xat_r2_scan_raw_tc_offs(rel, txt, p0);
    }
  }
}

/// Check one file for stale pre-R2 bitmasks and (optionally) forbidden raw `(+ tc N)` overlaps.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_r2_kind64_check_file(auto root, auto rel, auto chk_tc) {
  const auto p = xat_path_join(root, rel);
  const auto txt = al_if(al_truthy(xat_stat_exists(p)), [&]() { return al_read_file(p); }, [&]() { return ""; });
  if (al_len(txt) == int64_t{0}) {
    return nullptr;
  } else if (al_truthy(xat_contains(txt, "38305832"))) {
    return al_cat(rel, ": stale one-slot bitmask 38305832 (missing kind 64 -> 38306088)");
  } else if (al_truthy(xat_contains(txt, "577282104"))) {
    return al_cat(rel, ": stale ptr-bearing bitmask 577282104 (missing kind 64 -> 577282360)");
  } else if (al_truthy(xat_contains(txt, "577282106"))) {
    return al_cat(rel, ": stale freeze bitmask 577282106 (missing kind 64 -> 577282362)");
  } else if (al_truthy(chk_tc)) {
    return xat_r2_scan_raw_tc_offs(rel, txt, int64_t{0});
  } else {
    return nullptr;
  }
}

/// Verify each `(rel rname token)` entry contains `token` inside that specific routine's body.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_r2_check_routines(auto root, auto specs) {
  if (al_is_null(specs)) {
    return nullptr;
  } else {
    const auto sp = al_head(specs);
    const auto rel = al_nth(int64_t{0}, sp);
    const auto rname = al_nth(int64_t{1}, sp);
    const auto tok = al_nth(int64_t{2}, sp);
    const auto p = xat_path_join(root, rel);
    const auto txt = al_if(al_truthy(xat_stat_exists(p)), [&]() { return al_read_file(p); }, [&]() { return ""; });
    if (al_len(txt) == int64_t{0}) {
      return xat_r2_check_routines(root, al_tail(specs));
    } else {
      const auto body = xat_r2_routine_slice(txt, rname);
      if (al_len(body) == int64_t{0}) {
        return al_cat(rel, ": missing expected R2 scanner routine ", rname);
      } else if (!(al_truthy(xat_contains(body, tok)))) {
        return al_cat(rel, ": routine ", al_cat(rname, al_cat(" missing kind-64 marker ", tok)));
      } else {
        return xat_r2_check_routines(root, al_tail(specs));
      }
    }
  }
}

/// Scan the R2 kind-64 inventory files and return the first violation, or nil.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_r2_kind64_loop(auto root, auto files, auto chk_tc) {
  if (al_is_null(files)) {
    return nullptr;
  } else {
    const auto e = xat_r2_kind64_check_file(root, al_head(files), chk_tc);
    if (al_is_null(e)) {
      return xat_r2_kind64_loop(root, al_tail(files), chk_tc);
    } else {
      return e;
    }
  }
}

/// Verify TC+73728..73759 named slots exist in src/xa_air.aln and no other TC slot or raw (+ tc N) overlaps them.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_r2_tc_overlap_check(auto root) {
  const auto air_p = xat_path_join(root, "src/xa_air.aln");
  const auto air_s = al_if(al_truthy(xat_stat_exists(air_p)), [&]() { return al_read_file(air_p); }, [&]() { return ""; });
  if (al_len(air_s) == int64_t{0}) {
    return nullptr;
  } else if (!(al_truthy(xat_contains(air_s, "\"ext-bytes-owner-id\"")) &&
    al_truthy(xat_contains(air_s, "(73728 nil)")) &&
    al_truthy(xat_contains(air_s, "\"ext-bytes-tab-ptr\"")) &&
    al_truthy(xat_contains(air_s, "(73736 nil)")) &&
    al_truthy(xat_contains(air_s, "\"ext-bytes-tab-cap\"")) &&
    al_truthy(xat_contains(air_s, "(73744 nil)")) &&
    al_truthy(xat_contains(air_s, "\"ext-bytes-live-cnt\"")) &&
    al_truthy(xat_contains(air_s, "(73752 nil)")))) {
    return "src/xa_air.aln: missing ext-bytes TC+73728..73759 named slot definitions";
  } else {
    return xat_r2_kind64_loop(
      root,
      al_list(
        "src/xa_acr_runtime_core.aln",
        "src/xa_acr_runtime.aln",
        "src/xa_acr_par.aln",
        "src/xa_air_rt_core.aln",
        "src/xa_air_rt_w1_sys_gc.aln",
        "src/xa_air_rt_w1_sys_gc_b.aln",
        "src/xa_air_rt_w2_par.aln",
        "src/xa_air_rt_w2_par_lock.aln",
        "src/xa_air_rt_w2_par_pool.aln",
        "src/xa_air_rt_w2_par_tcp.aln",
        "src/xa_air_rt_w2_sb.aln",
        "src/xa_air_rt_w2_sb_iso.aln",
        "src/xa_air_rt_w1_data_hamt_a.aln",
        "src/xa_air_rt_w1_data_poly.aln"
      ),
      true
    );
  }
}

/// Combined Phase 0 R2 lint returning nil on success or an error message.
// effects: !fs-ro
[[nodiscard]] AlVal xat_phase0_r2_lint(auto root) {
  const auto rerr = xat_r2_check_routines(
    root,
    al_list(
      al_list("src/xa_air_rt_core.aln", "rt_gc_scan_obj", "38306088"),
      al_list("src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_gc_scan_obj_2gen", "(== sub 64)"),
      al_list("src/xa_air_rt_w1_sys_gc.aln", "rt_w1s_evac_slots", "(== sub 64)"),
      al_list("src/xa_air_rt_w1_sys_gc.aln", "rt_w1s_remset_ptr_obj_p", "(== sub 64)"),
      al_list("src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_gc_scan_obj_minor", "(== sub 64)"),
      al_list("src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_freeze_copy_nolock", "577282362"),
      al_list("src/xa_air_rt_w1_sys_gc_b.aln", "rt_w1s_fwd_obj", "38306088"),
      al_list("src/xa_air_rt_w2_par_tcp.aln", "rt_w2p_xf_fields", "(== sub 64)"),
      al_list("src/xa_air_rt_w2_par_tcp.aln", "rt_w2p_xf_reloc_range", "(== sub 64)"),
      al_list("src/xa_air_rt_w2_sb_iso.aln", "rt_w2s_jev_rec", "(== sub 64)"),
      al_list("src/xa_air_rt_w2_sb.aln", "rt_w2s_iso_enc_val", "(== sub 64)"),
      al_list(
        "src/xa_air_rt_w1_data_siv.aln",
        "rt_ext_bytes_prescan_no_host_chk",
        "(== sub 64)"
      )
    )
  );
  if (al_is_null(rerr)) {
    return xat_r2_tc_overlap_check(root);
  } else {
    return rerr;
  }
}

/// True when non-comment line txt[pos..end) contains a bare (non-`$(...)`/`${...}`) occurrence of `var-name`.
/// Only lines whose first non-whitespace byte is `#` are treated as comments, so mid-line `\#$(eval ...)` is scanned.
// local
[[nodiscard]] AlVal xat_ms_line_assigns_var_p(auto txt, auto var_name, auto pos, auto end) {
  const auto i = xat_ms_skip_hws(txt, pos, end);
  if ((i >= end) || (al_at(txt, i) == int64_t{35})) {
    return nullptr;
  } else {
    const auto line = al_sub(txt, i, end);
    return xat_ms_line_bare_var_p(line, var_name, al_len(var_name), int64_t{0}, al_len(line));
  }
}

/// Count consecutive backslashes immediately before index `j` in `txt` (for Make `\` line-continuation detection).
// local
[[nodiscard]] AlVal xat_ms_trailing_bs(auto txt, auto j, auto acc) {
  if ((j >= int64_t{0}) && (al_at(txt, j) == int64_t{92})) {
    return xat_ms_trailing_bs(txt, al_fx_sub(j, int64_t{1}), al_fx_add(acc, int64_t{1}));
  } else {
    return acc;
  }
}

/// True when the line immediately preceding newline index `p` in `padded` ends with an odd count of backslashes.
// local
[[nodiscard]] AlVal xat_ms_prev_line_continued_p(auto padded, auto p) {
  if (p <= int64_t{0}) {
    return nullptr;
  } else {
    const auto j0 = al_fx_sub(p, int64_t{1});
    const auto j = al_if(((j0 >= int64_t{0}) && (al_at(padded, j0) == int64_t{13})), [&]() { return al_fx_sub(j0, int64_t{1}); }, [&]() { return j0; });
    return ((xat_ms_trailing_bs(padded, j, int64_t{0}) & int64_t{1}) == int64_t{1});
  }
}

/// Scan `line` from `i` for a whole-word occurrence of `var-name` not immediately preceded by `$(` or `${`.
// local
[[nodiscard]] AlVal xat_ms_line_bare_var_p(auto line, auto var_name, auto vlen, auto i, auto n) {
  const auto hit = al_string_find(line, var_name, i);
  if (hit < int64_t{0}) {
    return nullptr;
  } else {
    const auto after = al_fx_add(hit, vlen);
    const auto prev_ok = ((hit == int64_t{0}) ||
      (!(al_truthy(xat_ms_ident_byte_p(al_at(line, al_fx_sub(hit, int64_t{1})))))));
    const auto next_ok = ((after >= n) || (!(al_truthy(xat_ms_ident_byte_p(al_at(line, after))))));
    const auto is_ref = ((hit >= int64_t{2}) &&
      (al_at(line, al_fx_sub(hit, int64_t{2})) == int64_t{36}) &&
      ((al_at(line, al_fx_sub(hit, int64_t{1})) == int64_t{40}) ||
        (al_at(line, al_fx_sub(hit, int64_t{1})) == int64_t{123})));
    if (al_truthy(prev_ok) && al_truthy(next_ok) && (!al_truthy(is_ref))) {
      return true;
    } else {
      return xat_ms_line_bare_var_p(line, var_name, vlen, al_fx_add(hit, int64_t{1}), n);
    }
  }
}

/// True when byte `c` is an ASCII identifier character (`A-Z`, `a-z`, `0-9`, `_`).
// local
[[nodiscard]] AlVal xat_ms_ident_byte_p(auto c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{97}) && (c <= int64_t{122})) ||
    ((c >= int64_t{48}) && (c <= int64_t{57})) ||
    (c == int64_t{95}));
}

/// Count non-comment Makefile lines containing a bare (non-`$(...)`) occurrence of `var-name` (catches `override`, `!=`, `+=`, `\#$(eval ...)`, etc.).
// local
[[nodiscard]] AlVal xat_ms_count_var_assigns(auto txt, auto var_name, auto pos, auto n, auto acc) {
  if (pos >= n) {
    return acc;
  } else {
    const auto nl = al_bytes_find_byte(txt, pos, int64_t{10});
    const auto end = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    const auto hit = xat_ms_line_assigns_var_p(txt, var_name, pos, end);
    return xat_ms_count_var_assigns(
      txt,
      var_name,
      al_fx_add(end, int64_t{1}),
      n,
      al_if(al_truthy(hit), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Skip leading spaces and tabs in txt[i..end).
// local
[[nodiscard]] AlVal xat_ms_skip_hws(auto txt, auto i, auto end) {
  if ((i < end) && ((al_at(txt, i) == int64_t{32}) || (al_at(txt, i) == int64_t{9}))) {
    return xat_ms_skip_hws(txt, al_fx_add(i, int64_t{1}), end);
  } else {
    return i;
  }
}

/// Extract the ordered `COMPILER_SELFTEST_MODULES` relative paths from the Makefile's unique single-line
/// `$(addprefix tests/compiler/selftest/xa_,...)`, or nil on missing/duplicate/continued/malformed assignments.
// local
[[nodiscard]] AlVal xat_ms_makefile_selftest_mods(auto txt) {
  if (!(xat_ms_count_var_assigns(
    txt,
    "COMPILER_SELFTEST_MODULES",
    int64_t{0},
    al_len(txt),
    int64_t{0}
  ) == int64_t{1})) {
    return nullptr;
  } else {
    const auto padded = al_cat("\n", txt);
    const auto pat = "\nCOMPILER_SELFTEST_MODULES := $(addprefix tests/compiler/selftest/xa_,";
    const auto p = al_string_find(padded, pat, int64_t{0});
    if ((p < int64_t{0}) || al_truthy(xat_ms_prev_line_continued_p(padded, p))) {
      return nullptr;
    } else {
      const auto st = al_fx_add(p, al_len(pat));
      const auto en = al_bytes_find_byte(padded, st, int64_t{41});
      const auto nl = al_bytes_find_byte(padded, st, int64_t{10});
      const auto raw_end = al_if((nl < int64_t{0}), [&]() { return al_len(padded); }, [&]() { return nl; });
      const auto line_end = [&]() -> AlVal {
        if ((nl >= int64_t{0}) &&
          (raw_end > st) &&
          (al_at(padded, al_fx_sub(raw_end, int64_t{1})) == int64_t{13})) {
          return al_fx_sub(raw_end, int64_t{1});
        } else {
          return raw_end;
        }
      }();
      const auto trail = al_if((en < int64_t{0}), [&]() { return line_end; }, [&]() { return xat_ms_skip_hws(padded, al_fx_add(en, int64_t{1}), line_end); });
      if ((en < int64_t{0}) ||
        (en >= line_end) ||
        ((trail < line_end) && (!(al_at(padded, trail) == int64_t{35})))) {
        return nullptr;
      } else {
        return xat_ms_prefix_words(
          xat_ms_words(padded, st, en, nullptr),
          "tests/compiler/selftest/xa_",
          nullptr
        );
      }
    }
  }
}

/// Prepend prefix to each word in xs, returning the resulting list in order.
// local
[[nodiscard]] AlVal xat_ms_prefix_words(auto xs, auto pfx, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xat_ms_prefix_words(al_tail(xs), pfx, al_cons(al_cat(pfx, al_head(xs)), acc));
  }
}

/// Keep only strings in xs that begin with prefix pfx, preserving order.
// local
[[nodiscard]] AlVal xat_ms_filter_prefix(auto xs, auto pfx, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(xs);
    return xat_ms_filter_prefix(
      al_tail(xs),
      pfx,
      al_if(al_truthy(xat_startswith(s, pfx)), [&]() { return al_cons(s, acc); }, [&]() { return acc; })
    );
  }
}

/// Extract ordered selftest module paths from the first definition matching scope and name in defs, or nil.
// local
[[nodiscard]] AlVal xat_ms_selftest_mods_in(auto txt, auto defs, auto scope, auto name) {
  if (al_is_null(defs)) {
    return nullptr;
  } else if (!(al_equal(al_at_c<0>(al_head(defs)), scope) && al_equal(al_at_c<1>(al_head(defs)), name))) {
    return xat_ms_selftest_mods_in(txt, al_tail(defs), scope, name);
  } else {
    const auto r = al_try_parse_lisp(al_sub(txt, al_at_c<2>(al_head(defs)), al_at_c<3>(al_head(defs))));
    if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return xat_ms_filter_prefix(
        al_reverse(xat_collect_strs(al_head(al_at_c<1>(r)), nullptr)),
        "tests/compiler/selftest/",
        nullptr
      );
    } else {
      return nullptr;
    }
  }
}

/// Return ordered selftest module paths from `(def name ...)` at `scope` in source text `txt`, or nil.
// local
[[nodiscard]] AlVal xat_ms_def_selftest_mods(auto txt, auto scope, auto name) {
  const auto [defs, err] = xat_sl_scan_defs(txt);
  if (al_is_null(err)) {
    return xat_ms_selftest_mods_in(txt, defs, scope, name);
  } else {
    return nullptr;
  }
}

/// Verify every selftest module path in `paths` exists on disk under `root`, returning the first missing error or nil.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_ms_selftest_check_files(auto root, auto paths) {
  if (al_is_null(paths)) {
    return nullptr;
  } else if (!(al_truthy(xat_stat_exists(xat_path_join(root, al_head(paths)))))) {
    return al_cat("COMPILER_SELFTEST_MODULES: missing file ", al_head(paths));
  } else {
    return xat_ms_selftest_check_files(root, al_tail(paths));
  }
}

/// Check each `(rel-path scope def-name)` selftest list against Makefile order, returning the first mismatch.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_ms_selftest_check_all(auto root, auto want, auto srcs) {
  if (al_is_null(srcs)) {
    return nullptr;
  } else {
    const auto sp = al_head(srcs);
    const auto rel = al_nth(int64_t{0}, sp);
    const auto scope = al_nth(int64_t{1}, sp);
    const auto dname = al_nth(int64_t{2}, sp);
    const auto p = xat_path_join(root, rel);
    const auto got = al_if(al_truthy(xat_stat_exists(p)), [&]() { return xat_ms_def_selftest_mods(al_read_file(p), scope, dname); }, [&]() { return nullptr; });
    const auto d = al_if(al_is_null(got), [&]() { return "list not found"; }, [&]() { return xat_ms_diff(want, got, int64_t{0}); });
    if (al_is_null(d)) {
      return xat_ms_selftest_check_all(root, want, al_tail(srcs));
    } else {
      return al_cat(rel, " (", dname, "): ", d);
    }
  }
}

/// Verify Makefile COMPILER_SELFTEST_MODULES exists on disk and matches all hardcoded copies in exact order.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_phase0_selftest_modlist_sync(auto root, auto mk_txt) {
  const auto want = xat_ms_makefile_selftest_mods(mk_txt);
  if (al_is_null(want)) {
    return "Makefile: single-line COMPILER_SELFTEST_MODULES := $(addprefix tests/compiler/selftest/xa_,...) not found";
  } else {
    const auto f_err = xat_ms_selftest_check_files(root, want);
    if (!al_is_null(f_err)) {
      return f_err;
    } else {
      return xat_ms_selftest_check_all(
        root,
        want,
        al_list(
          al_list("lib/testkit.aln", "(mod \"testkit\")", "selftest-inputs"),
          al_list("tools/xa_run_tests.aln", "top", "xrt-compiler-selftest-modules"),
          al_list("tools/self_test/xa_st_phases18plus.aln", "top", "xat-rg-selftest-modules")
        )
      );
    }
  }
}

/// Phase 0 module-list parity (docs/REFACTORING-PLAN.md section 3.1): Makefile COMPILER_MODULES and
/// COMPILER_SELFTEST_MODULES must equal, in order, every hardcoded copy; fails closed if Makefile is absent.
// effects: !fs-ro
[[nodiscard]] AlVal xat_phase0_modlist_sync(auto root) {
  const auto mk = xat_path_join(root, "Makefile");
  if (!al_truthy(xat_stat_exists(mk))) {
    return "Makefile: missing (cannot verify COMPILER_MODULES and COMPILER_SELFTEST_MODULES)";
  } else {
    const auto mk_txt = al_read_file(mk);
    const auto want = xat_ms_makefile_mods(mk_txt);
    const auto self = al_if(al_is_null(want), [&]() { return nullptr; }, [&]() { return xat_ms_diff(want, xat_compiler_modules(), int64_t{0}); });
    if (al_is_null(want)) {
      return "Makefile: single-line COMPILER_MODULES := $(addprefix src/xa_,...) not found";
    } else if (!al_is_null(self)) {
      return al_cat("tools/xa_self_test.aln (xat-compiler-modules): ", self);
    } else {
      const auto c_err = xat_ms_check_all(
        root,
        want,
        al_list(
          al_cons("tools/xa_cli.aln", "xac-compiler-modules"),
          al_cons("tools/xa_run_tests.aln", "xrt-compiler-modules"),
          al_cons("tests/run_air_m5b_selftest.aln", "compiler-module-paths"),
          al_cons("tests/run_alien_s_num_selftest.aln", "compiler-modules")
        )
      );
      if (!al_is_null(c_err)) {
        return c_err;
      } else {
        return xat_phase0_selftest_modlist_sync(root, mk_txt);
      }
    }
  }
}

/// Wave-T18 Stage-0 source guard: compiler modules may not use record or type patterns, the four optional binding
/// forms, `pack-dyn` or a borrow type (exact symbols, so `&rest` / `&open` never trip it). Returns nil or a message.
// effects: !fs-ro
[[nodiscard]] AlVal xat_phase0_t18_selfcheck(auto root) {
  if (!(al_truthy(xat_stat_exists(xat_path_join(root, "Makefile"))))) {
    return nullptr;
  } else {
    return xat_t18_mods_loop(root, xat_compiler_modules());
  }
}

/// Scans each compiler module in turn for a Wave-T18 form.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_t18_mods_loop(auto root, auto mods) {
  if (al_is_null(mods)) {
    return nullptr;
  } else {
    const auto rel = al_cat("src/", al_head(mods), ".aln");
    const auto hit = xat_t18_scan(xa_std_parse_lisp(al_read_file(xat_path_join(root, rel))), int64_t{0});
    if (al_is_null(hit)) {
      return xat_t18_mods_loop(root, al_tail(mods));
    } else {
      return al_cat(rel, ": ", hit);
    }
  }
}

/// True for a symbol spelling one of the Wave-T18 forms or borrow types a compiler module may not use.
// local
[[nodiscard]] bool xat_t18_bad_sym_p(std::string s) {
  return xat_member_str_p(
    s,
    std::vector<std::string>{
      "if-some",
      "when-some",
      "if-match",
      "when-match",
      "pack-dyn",
      "&vec",
      "&map",
      "&record",
      "&strbuf",
      "&i64-vec",
      "&f64-vec",
      "&f32-vec",
      "&i32-vec",
      "&u8-vec",
    }
  );
}

/// True when `s` is `equal` to an element of `xs`.
// local
[[nodiscard]] bool xat_member_str_p(std::string s, std::vector<std::string> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_equal(s, al_head(xs))) {
    return true;
  } else {
    return xat_member_str_p(s, al_tail(xs));
  }
}

/// Lowercased head name of a list form, or "".
// local
[[nodiscard]] AlVal xat_t18_head(auto x) {
  if (al_is_pair(x) && al_is_sym(al_head(x)) && (!al_is_null(al_head(x)))) {
    return al_string_downcase(al_str(al_head(x)));
  } else {
    return "";
  }
}

/// True when a `match` clause list holds a record or type pattern at any depth of a clause pattern.
// local
[[nodiscard]] AlVal xat_t18_cls_rich_p(auto cls) {
  if (al_is_null(al_is_pair(cls))) {
    return nullptr;
  } else if (al_is_pair(al_head(cls)) && al_truthy(xat_t18_pat_rich_p(al_list(al_head(al_head(cls)))))) {
    return true;
  } else {
    return xat_t18_cls_rich_p(al_tail(cls));
  }
}

/// Explicit-stack scan of patterns for a `record` or `:` head (quoted data skipped).
// local
[[nodiscard]] AlVal xat_t18_pat_rich_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xat_t18_pat_rich_p(al_tail(stk));
  } else if (xat_member_str_p(xat_t18_head(al_head(stk)), std::vector<std::string>{"record", ":"})) {
    return true;
  } else if (xat_member_str_p(
    xat_t18_head(al_head(stk)),
    std::vector<std::string>{"quote", "__xa_vec_lit"}
  )) {
    return xat_t18_pat_rich_p(al_tail(stk));
  } else {
    return xat_t18_pat_rich_p(xat_t18_push(al_tail(al_head(stk)), al_tail(stk)));
  }
}

/// Pushes the elements of a (possibly dotted) list.
// local
[[nodiscard]] AlVal xat_t18_push(auto xs, auto stk) {
  if (al_is_pair(xs)) {
    return xat_t18_push(al_tail(xs), al_cons(al_head(xs), stk));
  } else if (al_is_null(xs)) {
    return stk;
  } else {
    return al_cons(xs, stk);
  }
}

/// Explicit-stack scan of forms: a banned symbol anywhere outside quoted data, or a rich `match` clause pattern.
// local
[[nodiscard]] AlVal xat_t18_scan(auto stk, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_sym(al_head(stk))) {
    if ((!al_is_null(al_head(stk))) && xat_t18_bad_sym_p(al_string_downcase(al_str(al_head(stk))))) {
      return al_cat("Wave-T18 form ", al_str(al_head(stk)), " is not allowed in a Stage-0 compiler module");
    } else {
      return xat_t18_scan(al_tail(stk), n);
    }
  } else if (al_is_null(al_is_pair(al_head(stk)))) {
    return xat_t18_scan(al_tail(stk), n);
  } else if (xat_member_str_p(
    xat_t18_head(al_head(stk)),
    std::vector<std::string>{"quote", "__xa_vec_lit"}
  )) {
    return xat_t18_scan(al_tail(stk), n);
  } else if (al_equal(xat_t18_head(al_head(stk)), "match") &&
    al_is_pair(al_tail(al_head(stk))) &&
    al_truthy(xat_t18_cls_rich_p(al_tail(al_tail(al_head(stk)))))) {
    return "a record or type pattern is not allowed in a Stage-0 compiler module";
  } else {
    return xat_t18_scan(xat_t18_push(al_head(stk), al_tail(stk)), (n + int64_t{1}));
  }
}

/// Build size-ratchet text with the fixed caps, a waiver budget, and raw `(files ...)` / `(funcs ...)` entry text.
// local
[[nodiscard]] AlVal xat_sl_rt(auto maxw, auto files, auto funcs) {
  return al_cat("(size-ratchet\n  (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))\n  (max-waivers ", al_str(maxw), ")\n  (files", files, ")\n  (funcs", funcs, "))\n");
}

/// Repeat a string k times.
// local
[[nodiscard]] AlVal xat_sl_rep(auto s, auto k, auto acc) {
  if (k <= int64_t{0}) {
    return al_string_join(acc, "");
  } else {
    return xat_sl_rep(s, al_fx_sub(k, int64_t{1}), al_cons(s, acc));
  }
}

/// Build an n-line (n >= 2) `(head name () ...)` definition ending in a newline, as a lint fixture.
// local
[[nodiscard]] AlVal xat_sl_fake_fn(auto head, auto name, auto n) {
  return al_cat("(", head, " ", name, " ()\n", xat_sl_rep("  1\n", al_fx_sub(n, int64_t{2}), nullptr), "  0)\n");
}

/// Report whether any string in xs contains needle.
// local
[[nodiscard]] AlVal xat_sl_any_has(auto xs, auto needle) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_truthy(xat_contains(al_head(xs), needle))) {
    return true;
  } else {
    return xat_sl_any_has(al_tail(xs), needle);
  }
}

/// Run one lint fixture: a nil needle demands zero violations, otherwise some violation must contain needle.
// local
[[nodiscard]] AlVal xat_sl_expect(auto label, auto rtxt, auto srcs, auto needle) {
  const auto errs = xat_sl_errs(xat_sl_check(rtxt, srcs));
  if (al_is_null(needle)) {
    if (al_is_null(errs)) {
      return nullptr;
    } else {
      return al_cat(label, ": unexpected violation: ", al_head(errs));
    }
  } else if (al_truthy(xat_sl_any_has(errs, needle))) {
    return nullptr;
  } else {
    return al_cat(label, ": expected a violation containing '", needle, "', got ", al_if(al_is_null(errs), [&]() { return "none"; }, [&]() { return al_head(errs); }));
  }
}

/// Ratchet schema fixtures: modified caps, unknown forms, duplicates, non-canonical paths, bad limits and scopes.
// local
[[nodiscard]] AlVal xat_sl_selfcheck_schema() {
  const auto ok = al_list(al_cons("src/a.aln", "(def a () 1)\n"));
  const auto caps = "(caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 150))";
  return xat_first_err(
    al_list(
      xat_sl_expect("schema-clean", xat_sl_rt(int64_t{0}, "", ""), ok, nullptr),
      xat_sl_expect(
        "caps-modified",
        "(size-ratchet (caps (lib-file 2000) (src-file 3000) (tools-file 3000) (fn 200)) (max-waivers 0) (files) (funcs))",
        ok,
        "(caps ...) must stay"
      ),
      xat_sl_expect(
        "unknown-form",
        al_cat("(size-ratchet ", caps, " (max-waivers 0) (files) (funcs) (extra 1))"),
        ok,
        "want exactly one"
      ),
      xat_sl_expect(
        "second-top-form",
        al_cat(xat_sl_rt(int64_t{0}, "", ""), "(files)"),
        ok,
        "want exactly one"
      ),
      xat_sl_expect(
        "bad-max-waivers",
        al_cat("(size-ratchet ", caps, " (max-waivers -1) (files) (funcs))"),
        ok,
        "max-waivers <non-negative"
      ),
      xat_sl_expect("unreadable", "(size-ratchet", ok, "unreadable"),
      xat_sl_expect(
        "dup-file",
        xat_sl_rt(int64_t{0}, " (\"src/b.aln\" 3100) (\"src/b.aln\" 3200)", ""),
        ok,
        "duplicate (files"
      ),
      xat_sl_expect(
        "dup-func",
        xat_sl_rt(
          int64_t{0},
          "",
          " (\"src/b.aln\" top \"f\" 170) (\"src/b.aln\" top \"f\" 180)"
        ),
        ok,
        "duplicate (funcs"
      ),
      xat_sl_expect(
        "path-dot",
        xat_sl_rt(int64_t{0}, " (\"./src/b.aln\" 3100)", ""),
        ok,
        "bad (files"
      ),
      xat_sl_expect(
        "path-abs",
        xat_sl_rt(int64_t{0}, " (\"/src/b.aln\" 3100)", ""),
        ok,
        "bad (files"
      ),
      xat_sl_expect(
        "path-dslash",
        xat_sl_rt(int64_t{0}, " (\"src//b.aln\" 3100)", ""),
        ok,
        "bad (files"
      ),
      xat_sl_expect(
        "path-dotdot",
        xat_sl_rt(int64_t{0}, " (\"src/../b.aln\" 3100)", ""),
        ok,
        "bad (files"
      ),
      xat_sl_expect(
        "path-func",
        xat_sl_rt(int64_t{0}, "", " (\"tools/./x.aln\" top \"f\" 170)"),
        ok,
        "bad (funcs"
      ),
      xat_sl_expect(
        "limit-zero",
        xat_sl_rt(int64_t{0}, " (\"src/b.aln\" 0)", ""),
        ok,
        "bad (files"
      ),
      xat_sl_expect(
        "limit-neg",
        xat_sl_rt(int64_t{0}, "", " (\"src/b.aln\" top \"f\" -3)"),
        ok,
        "bad (funcs"
      ),
      xat_sl_expect(
        "limit-float",
        xat_sl_rt(int64_t{0}, " (\"src/b.aln\" 3100.5)", ""),
        ok,
        "bad (files"
      ),
      xat_sl_expect(
        "file-ceiling-at-cap",
        xat_sl_rt(int64_t{0}, " (\"src/b.aln\" 3000)", ""),
        ok,
        "-LOC cap; remove it"
      ),
      xat_sl_expect(
        "lib-ceiling-at-cap",
        xat_sl_rt(int64_t{0}, " (\"lib/b.aln\" 2000)", ""),
        ok,
        "2000-LOC cap; remove it"
      ),
      xat_sl_expect(
        "fn-ceiling-at-cap",
        xat_sl_rt(int64_t{0}, "", " (\"src/b.aln\" top \"f\" 150)"),
        ok,
        "fn cap; remove it"
      ),
      xat_sl_expect(
        "bad-scope",
        xat_sl_rt(int64_t{0}, "", " (\"src/b.aln\" (mod) \"f\" 170)"),
        ok,
        "bad (funcs"
      ),
      xat_sl_expect(
        "bad-scope-sym",
        xat_sl_rt(int64_t{0}, "", " (\"src/b.aln\" module \"f\" 170)"),
        ok,
        "bad (funcs"
      ),
      xat_sl_expect(
        "upper-name",
        xat_sl_rt(int64_t{0}, "", " (\"src/b.aln\" top \"F\" 170)"),
        ok,
        "bad (funcs"
      ),
      xat_sl_expect(
        "short-entry",
        xat_sl_rt(int64_t{0}, "", " (\"src/b.aln\" top 170)"),
        ok,
        "bad (funcs"
      )
    )
  );
}

/// Cap, ceiling, stale, under-cap and waiver fixtures over synthetic sources.
// local
[[nodiscard]] AlVal xat_sl_selfcheck_caps() {
  const auto big = xat_sl_fake_fn("def", "xa-big", int64_t{155});
  const auto one = al_list(al_cons("src/a.aln", al_cat("(def a () 1)\n", big)));
  const auto rt0 = xat_sl_rt(int64_t{0}, "", "");
  const auto doc = ";; Declarative opcode table.\n";
  const auto w_ok = al_cat(doc, ";; lint:allow-long-fn declarative opcode table\n", big);
  return xat_first_err(
    al_list(
      xat_sl_expect("new-long-fn", rt0, one, "\"xa-big\": 155 LOC exceeds the 150-LOC fn cap"),
      xat_sl_expect(
        "fn-150-ok",
        rt0,
        al_list(al_cons("src/a.aln", xat_sl_fake_fn("def-", "xa-ok", int64_t{150}))),
        nullptr
      ),
      xat_sl_expect(
        "fn-ratcheted",
        xat_sl_rt(int64_t{0}, "", " (\"src/a.aln\" top \"xa-big\" 165)"),
        one,
        nullptr
      ),
      xat_sl_expect(
        "fn-over-ceiling",
        xat_sl_rt(int64_t{0}, "", " (\"src/a.aln\" top \"xa-big\" 154)"),
        one,
        "ceiling 154"
      ),
      xat_sl_expect(
        "fn-under-cap",
        xat_sl_rt(
          int64_t{0},
          "",
          " (\"src/a.aln\" top \"xa-big\" 165) (\"src/a.aln\" top \"a\" 160)"
        ),
        one,
        "now within the 150-LOC fn cap"
      ),
      xat_sl_expect(
        "fn-stale",
        xat_sl_rt(
          int64_t{0},
          "",
          " (\"src/a.aln\" top \"xa-big\" 165) (\"src/a.aln\" top \"gone\" 160)"
        ),
        one,
        "definition not found"
      ),
      xat_sl_expect(
        "fn-wrong-scope",
        xat_sl_rt(int64_t{0}, "", " (\"src/a.aln\" (mod \"m\") \"xa-big\" 165)"),
        one,
        "definition not found"
      ),
      xat_sl_expect(
        "file-stale",
        xat_sl_rt(int64_t{0}, " (\"src/gone.aln\" 3100)", ""),
        al_list(al_cons("src/a.aln", "1\n")),
        "file not found"
      ),
      xat_sl_expect(
        "file-under-cap",
        xat_sl_rt(int64_t{0}, " (\"src/a.aln\" 3100)", ""),
        al_list(al_cons("src/a.aln", "1\n")),
        "now within the 3000-LOC cap"
      ),
      xat_sl_expect(
        "lib-over-cap",
        rt0,
        al_list(al_cons("lib/x.aln", xat_sl_rep("1\n", int64_t{2001}, nullptr))),
        "2001 LOC exceeds the 2000-LOC"
      ),
      xat_sl_expect(
        "lib-at-cap",
        rt0,
        al_list(al_cons("lib/x.aln", xat_sl_rep("1\n", int64_t{2000}, nullptr))),
        nullptr
      ),
      xat_sl_expect(
        "lib-ratcheted",
        xat_sl_rt(int64_t{0}, " (\"lib/x.aln\" 2100)", ""),
        al_list(al_cons("lib/x.aln", xat_sl_rep("1\n", int64_t{2001}, nullptr))),
        nullptr
      ),
      xat_sl_expect(
        "tools-over-cap",
        rt0,
        al_list(al_cons("tools/x/y.aln", al_cat(xat_sl_rep("1\n", int64_t{3000}, nullptr), "2"))),
        "3001 LOC exceeds"
      ),
      xat_sl_expect(
        "file-over-ceiling",
        xat_sl_rt(int64_t{0}, " (\"src/a.aln\" 3050)", ""),
        al_list(al_cons("src/a.aln", xat_sl_rep("1\n", int64_t{3100}, nullptr))),
        "ceiling 3050"
      ),
      xat_sl_expect(
        "waiver-ok",
        xat_sl_rt(int64_t{1}, "", ""),
        al_list(al_cons("src/a.aln", w_ok)),
        nullptr
      ),
      xat_sl_expect(
        "waiver-budget",
        rt0,
        al_list(al_cons("src/a.aln", w_ok)),
        "exceed (max-waivers 0)"
      ),
      xat_sl_expect(
        "waiver-blank-line",
        xat_sl_rt(int64_t{1}, "", ""),
        al_list(al_cons("src/a.aln", al_cat(doc, ";; lint:allow-long-fn declarative table\n\n", big))),
        "150-LOC fn cap"
      ),
      xat_sl_expect(
        "waiver-empty-reason",
        xat_sl_rt(int64_t{1}, "", ""),
        al_list(al_cons("src/a.aln", al_cat(doc, ";; lint:allow-long-fn   \n", big))),
        "non-empty reason"
      ),
      xat_sl_expect(
        "waiver-glued",
        xat_sl_rt(int64_t{1}, "", ""),
        al_list(al_cons("src/a.aln", al_cat(";; lint:allow-long-fnx reason\n", big))),
        "non-empty reason"
      ),
      xat_sl_expect(
        "waiver-and-entry",
        xat_sl_rt(int64_t{1}, "", " (\"src/a.aln\" top \"xa-big\" 165)"),
        al_list(al_cons("src/a.aln", w_ok)),
        "must not also have"
      )
    )
  );
}

/// Render scanned definitions as `scope name line span` strings for exact scanner assertions.
// local
[[nodiscard]] AlVal xat_sl_def_strs(auto s) {
  const auto [defs, err] = xat_sl_scan_defs(s);
  if (!al_is_null(err)) {
    return al_list(al_cat("ERR ", err));
  } else {
    return xat_sl_def_strs_loop(
      xat_sl_spans(s, defs, int64_t{0}, int64_t{0}, nullptr, nullptr),
      nullptr
    );
  }
}

/// Accumulate the rendering of each spanned definition in order.
// local
[[nodiscard]] AlVal xat_sl_def_strs_loop(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(ds);
    return xat_sl_def_strs_loop(
      al_tail(ds),
      al_cons(al_cat(al_at_c<0>(d), " ", al_at_c<1>(d), " ", al_str(al_at_c<2>(d)), " ", al_str(al_at_c<3>(d))), acc)
    );
  }
}

/// Compare a fixture's scanned definitions with the expected renderings.
// local
[[nodiscard]] AlVal xat_sl_expect_defs(auto label, auto s, auto want) {
  const auto got = xat_sl_def_strs(s);
  if (al_equal(got, want)) {
    return nullptr;
  } else {
    return al_cat(label, ": scanned ", al_format_sexp(got), " want ", al_format_sexp(want));
  }
}

/// Reader-compatibility and scope fixtures: strings, comments, `|sym|`, mid-atom bars, `#(`, quote prefixes, macro
/// templates, generic headers, and module / impl / module-impl nesting.
// local
[[nodiscard]] AlVal xat_sl_selfcheck_scan() {
  const auto big = xat_sl_fake_fn("def", "xa-big", int64_t{155});
  const auto tricky = al_cat("#!/usr/bin/env alien-run\n(def a () \"(def x) \\\" ) (\")\n; (def y (\n", "(def b () '|odd ) \\| sym| x|y #(1 2 \")\") `(def w ,@(list 1)) ,@|p)|)\n", "'(def q () 1)\n`(def r () 1)\n,(def u () 1)\n#((def v))\n\"(def s)\"\n|(def t|\n", "(defmacro c (x)\n  `(def ,x ()\n     (def inner () 1)))\n(DEF-  Up () 1)\n", "(def (xa-gen a !e) (x) 1)\n(defun-local |Bar Name| () 1)\n(foo (def nested () 1))\n");
  const auto nest = al_cat("(module m (export xa-big)\n  (def- f () 1)\n  (impl (Ord str)\n    (def cmp (x y) 0))\n", "  (foo (def no () 1)))\n(impl (Show (list i64))\n  (def show (x) \"s\"))\n(defun g () 2)\n");
  const auto rt0 = xat_sl_rt(int64_t{0}, "", "");
  return xat_first_err(
    al_list(
      xat_sl_expect_defs(
        "scan-tricky",
        tricky,
        al_list(
          "top a 2 1",
          "top b 4 1",
          "top c 11 3",
          "top up 14 1",
          "top xa-gen 15 1",
          "top bar name 16 1"
        )
      ),
      xat_sl_expect_defs(
        "scan-nest",
        nest,
        al_list(
          "(mod \"m\") f 2 1",
          "(mod-impl \"m\" \"Ord\" \"str\") cmp 4 1",
          "(impl \"Show\" \"(list i64)\") show 7 1",
          "top g 8 1"
        )
      ),
      xat_sl_expect_defs(
        "scan-unterminated",
        "(def a ()\n  \"oops)\n",
        al_list("ERR unterminated definition near line 1")
      ),
      xat_sl_expect_defs(
        "scan-stray-close",
        "(def a () 1))\n",
        al_list("ERR unbalanced ')' near line 1")
      ),
      xat_sl_expect(
        "macro-template",
        rt0,
        al_list(al_cons("src/a.aln", al_cat("(defmacro xa-m (x)\n  `(def ,x ()\n", xat_sl_rep("  1\n", int64_t{100}, nullptr), "  0))\n'", big, "`", big, "\"", big, "\"\n"))),
        nullptr
      ),
      xat_sl_expect(
        "module-long",
        rt0,
        al_list(al_cons("src/a.aln", al_cat("(module m\n", big, ")\n"))),
        "(mod \"m\") \"xa-big\": 155 LOC"
      ),
      xat_sl_expect(
        "module-ratcheted",
        xat_sl_rt(int64_t{0}, "", " (\"src/a.aln\" (mod \"m\") \"xa-big\" 170)"),
        al_list(al_cons("src/a.aln", al_cat("(module m\n", big, ")\n"))),
        nullptr
      ),
      xat_sl_expect(
        "impl-long",
        rt0,
        al_list(al_cons("src/a.aln", al_cat("(impl (Show i64)\n", big, ")\n"))),
        "(impl \"Show\" \"i64\") \"xa-big\": 155 LOC"
      ),
      xat_sl_expect(
        "impl-nary-long",
        rt0,
        al_list(al_cons("src/a.aln", al_cat("(impl (Convert i64 str)\n", big, ")\n"))),
        "(impl \"Convert\" \"i64 str\") \"xa-big\": 155 LOC"
      ),
      xat_sl_expect(
        "impl-param-151",
        rt0,
        al_list(al_cons("src/a.aln", al_cat("(impl ((a Show) b) (Convert (pair a b) str)\n", xat_sl_fake_fn("def", "xa-p", int64_t{151}), ")\n"))),
        "(impl \"Convert\" \"(pair a b) str\") \"xa-p\": 151 LOC"
      ),
      xat_sl_expect(
        "impl-param-150-ok",
        rt0,
        al_list(al_cons("src/a.aln", al_cat("(impl (a) (Seq (list a))\n  (:type Elem a)\n", xat_sl_fake_fn("def", "xa-p", int64_t{150}), ")\n"))),
        nullptr
      ),
      xat_sl_expect(
        "impl-defminus-151",
        rt0,
        al_list(al_cons("src/a.aln", al_cat("(impl (T i64)\n", xat_sl_fake_fn("def-", "xa-q", int64_t{151}), ")\n"))),
        "(impl \"T\" \"i64\") \"xa-q\": 151 LOC"
      ),
      xat_sl_expect(
        "mod-impl-long",
        rt0,
        al_list(al_cons("lib/a.aln", al_cat("(module m\n  (impl (Ord str)\n", big, "))\n"))),
        "(mod-impl \"m\" \"Ord\" \"str\") \"xa-big\": 155 LOC"
      ),
      xat_sl_expect(
        "generic-long",
        rt0,
        al_list(al_cons("tools/t.aln", xat_sl_fake_fn("def", "(xa-gen a !e)", int64_t{155}))),
        "top \"xa-gen\": 155 LOC"
      ),
      xat_sl_expect(
        "defmacro-long",
        rt0,
        al_list(al_cons("tools/t.aln", xat_sl_fake_fn("defmacro", "xa-mac", int64_t{151}))),
        "top \"xa-mac\": 151 LOC"
      )
    )
  );
}

/// Return top-level `def`/`def-` forms in `forms` whose name is in `names`.
// local
[[nodiscard]] AlVal xat_irvp_defs(auto forms, auto names, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    return xat_irvp_defs(
      al_tail(forms),
      names,
      [&]() -> AlVal {
        if (al_is_pair(f) &&
          al_is_pair(al_tail(f)) &&
          al_is_sym(al_head(f)) &&
          al_is_sym(al_head(al_tail(f))) &&
          (al_equal(al_str(al_head(f)), "def") || al_equal(al_str(al_head(f)), "def-")) &&
          xat_member_str_p(
            al_str(al_head(al_tail(f))),
            al_narrow<std::vector<std::string>>(names)
          )) {
          return al_cons(f, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Collect string literals inside S-expression worklist `todo` matching predicate `pred` into set map `acc`.
// local
[[nodiscard]] AlVal xat_irvp_strs(auto todo, auto pred, auto acc) {
  if (al_is_null(todo)) {
    return acc;
  } else {
    const auto x = al_head(todo);
    const auto r = al_tail(todo);
    if (al_is_str(x)) {
      return xat_irvp_strs(
        r,
        pred,
        al_if(al_truthy(pred(x)), [&]() { return al_put(acc, x, true); }, [&]() { return acc; })
      );
    } else if (al_is_pair(x)) {
      return xat_irvp_strs(al_cons(al_head(x), al_cons(al_tail(x), r)), pred, acc);
    } else {
      return xat_irvp_strs(r, pred, acc);
    }
  }
}

/// True when string `s` is an `rt_*` runtime symbol literal.
// local
[[nodiscard]] AlVal xat_irvp_rt_p(auto s) {
  return ((al_len(s) > int64_t{3}) && al_equal(al_sub(s, int64_t{0}, int64_t{3}), "rt_"));
}

/// Return the first key in list `ks` absent from map `have`, or nil.
// local
[[nodiscard]] AlVal xat_irvp_first_missing(auto ks, auto have) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_is_null(al_get(have, al_head(ks)))) {
    return al_head(ks);
  } else {
    return xat_irvp_first_missing(al_tail(ks), have);
  }
}

/// Collect `(builtin-name . "rt_clo_...")` pairs from `xa-builtin-info` clauses in worklist `todo`.
// local
[[nodiscard]] AlVal xat_irvp_bi_pairs(auto todo, auto acc) {
  if (al_is_null(todo)) {
    return acc;
  } else {
    const auto x = al_head(todo);
    const auto r = al_tail(todo);
    if (!al_is_pair(x)) {
      return xat_irvp_bi_pairs(r, acc);
    } else {
      const auto hit = al_and(
        al_is_pair(al_head(x)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(x)),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_head(al_tail(x))),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(al_tail(al_tail(x))),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto tst = al_head(x);
                        const auto res = al_head(al_tail(x));
                        return (al_eq(al_head(tst), al_sym("equal")) &&
                          al_is_pair(al_tail(tst)) &&
                          al_eq(al_head(al_tail(tst)), al_sym("name")) &&
                          al_is_pair(al_tail(al_tail(tst))) &&
                          al_is_str(al_nth(int64_t{2}, tst)) &&
                          al_eq(al_head(res), al_sym("list")) &&
                          (xat_list_len(res) == int64_t{4}) &&
                          al_is_str(al_nth(int64_t{3}, res)) &&
                          (al_len(al_nth(int64_t{3}, res)) > int64_t{7}) &&
                          al_equal(al_sub(al_nth(int64_t{3}, res), int64_t{0}, int64_t{7}), "rt_clo_"));
                      }();
                    }
                  );
                }
              );
            }
          );
        }
      );
      return xat_irvp_bi_pairs(
        al_cons(al_head(x), al_cons(al_tail(x), r)),
        al_if(al_truthy(hit), [&]() { return al_cons(al_cons(al_nth(int64_t{2}, al_head(x)), al_nth(int64_t{3}, al_head(al_tail(x)))), acc); }, [&]() { return acc; })
      );
    }
  }
}

/// Collect `"rt_clo_<name>"` keys from `xa-air-rt-bclo-table-{a,b}` descriptors in worklist `todo`.
// local
[[nodiscard]] AlVal xat_irvp_bclo_descs(auto todo, auto acc) {
  if (al_is_null(todo)) {
    return acc;
  } else {
    const auto x = al_head(todo);
    const auto r = al_tail(todo);
    if (!al_is_pair(x)) {
      return xat_irvp_bclo_descs(r, acc);
    } else {
      const auto acc1 = al_if((al_is_str(al_head(x)) && al_is_pair(al_tail(x)) && al_is_int(al_head(al_tail(x)))), [&]() { return al_put(acc, al_cat("rt_clo_", al_head(x)), true); }, [&]() { return acc; });
      return xat_irvp_bclo_descs(al_cons(al_head(x), al_cons(al_tail(x), r)), acc1);
    }
  }
}

/// Return the first builtin in `pairs` whose closure is in `descs` but whose name is absent from `have`, or nil.
// local
[[nodiscard]] AlVal xat_irvp_bclo_missing(auto pairs, auto descs, auto have) {
  if (al_is_null(pairs)) {
    return nullptr;
  } else {
    const auto p = al_head(pairs);
    if ((!(al_is_null(al_get(descs, al_tail(p))))) && al_is_null(al_get(have, al_head(p)))) {
      return al_head(p);
    } else {
      return xat_irvp_bclo_missing(al_tail(pairs), descs, have);
    }
  }
}

/// Parse top-level forms of `rel` under `root` and extract definitions named in `names`.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_irvp_read_defs(auto root, auto rel, auto names) {
  return xat_irvp_defs(xa_std_parse_lisp(al_read_file(xat_path_join(root, rel))), names, nullptr);
}

/// True when string `s` is an `l.*` AIR-L opcode literal.
// local
[[nodiscard]] AlVal xat_irvp_lop_p(auto s) {
  return ((al_len(s) > int64_t{2}) && al_equal(al_sub(s, int64_t{0}, int64_t{2}), "l."));
}

/// Return the first relative path in `rels` missing under `root`, or nil.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_irvp_missing_file(auto root, auto rels) {
  if (al_is_null(rels)) {
    return nullptr;
  } else if (!(al_truthy(xat_stat_exists(xat_path_join(root, al_head(rels)))))) {
    return al_head(rels);
  } else {
    return xat_irvp_missing_file(root, al_tail(rels));
  }
}

/// Check bidirectional AArch64 NHR runtime-exclusion and forbidden `l.*` opcode parity between compiler and verifier.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_irvp_check_nhr(auto root) {
  const auto nhr_src = xat_irvp_strs(
    al_append(xat_irvp_read_defs(root, "src/xa_be_a64_peep.aln", al_list("xa-be-a64-rt-nhr-p")), xat_irvp_read_defs(root, "src/xa_be_a64_abi.aln", al_list("xa-be-a64-rt-variadic-p"))),
    xat_irvp_rt_p,
    AlMap{}
  );
  const auto nhr_irv = xat_irvp_strs(
    xat_irvp_read_defs(
      root,
      "tools/ir_verify/xa_irv_a64_csp.aln",
      al_list("xav-a64-csp-rt-nhr-excl-p")
    ),
    xat_irvp_rt_p,
    AlMap{}
  );
  const auto m_nhr = xat_irvp_first_missing(al_map_keys(nhr_src), nhr_irv);
  const auto x_nhr = xat_irvp_first_missing(al_map_keys(nhr_irv), nhr_src);
  const auto lop_src = xat_irvp_strs(
    xat_irvp_read_defs(root, "src/xa_be_a64_peep.aln", al_list("xa-be-a64-nhr-l-op-ok-p")),
    xat_irvp_lop_p,
    AlMap{}
  );
  const auto lop_irv = xat_irvp_strs(
    xat_irvp_read_defs(
      root,
      "tools/ir_verify/xa_irv_a64_csp.aln",
      al_list("xav-a64-csp-nhr-l-bad-p")
    ),
    xat_irvp_lop_p,
    AlMap{}
  );
  const auto m_lop = xat_irvp_first_missing(al_map_keys(lop_src), lop_irv);
  const auto x_lop = xat_irvp_first_missing(al_map_keys(lop_irv), lop_src);
  if (al_len(nhr_src) < int64_t{20}) {
    return "failed to extract AArch64 NHR exclusions from src/";
  } else if (al_len(lop_src) < int64_t{10}) {
    return "failed to extract AArch64 NHR forbidden l.* ops from src/xa_be_a64_peep.aln";
  } else if (!al_is_null(m_nhr)) {
    return al_cat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nhr-excl-p) missing compiler NHR exclusion: ", m_nhr);
  } else if (!al_is_null(x_nhr)) {
    return al_cat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nhr-excl-p) has stale NHR exclusion absent from src/: ", x_nhr);
  } else if (!al_is_null(m_lop)) {
    return al_cat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-nhr-l-bad-p) missing forbidden NHR l.* op: ", m_lop);
  } else if (!al_is_null(x_lop)) {
    return al_cat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-nhr-l-bad-p) has stale NHR l.* op absent from src/: ", x_lop);
  } else {
    return nullptr;
  }
}

/// Self-check for the Phase 0 compiler<->verifier helper-table parity helpers (both directions & fail-closed guards).
// local
[[nodiscard]] AlVal xat_irvp_selfcheck() {
  const auto src_m = xat_irvp_strs(
    xat_irvp_defs(
      xa_std_parse_lisp("(def f () (or (equal x \"rt_a\") (equal x \"rt_b\")))"),
      al_list("f"),
      nullptr
    ),
    xat_irvp_rt_p,
    AlMap{}
  );
  const auto lop_m = xat_irvp_strs(
    xat_irvp_defs(
      xa_std_parse_lisp("(def g () (or (equal op \"l.alloc\") (equal op \"l.sys\")))"),
      al_list("g"),
      nullptr
    ),
    xat_irvp_lop_p,
    AlMap{}
  );
  const auto irv_ok = al_put(al_put(AlMap{}, "rt_a", true), "rt_b", true);
  const auto irv_miss = al_put(AlMap{}, "rt_a", true);
  const auto irv_extra = al_put(al_put(al_put(AlMap{}, "rt_a", true), "rt_b", true), "rt_stale", true);
  return xat_first_err(
    al_list(
      al_if(al_is_null(xat_irvp_first_missing(al_map_keys(src_m), irv_ok)), [&]() { return nullptr; }, [&]() { return "irv-parity false positive"; }),
      al_if(al_equal(xat_irvp_first_missing(al_map_keys(src_m), irv_miss), "rt_b"), [&]() { return nullptr; }, [&]() { return "irv-parity missed dropped rt_b"; }),
      al_if(al_equal(xat_irvp_first_missing(al_map_keys(irv_extra), src_m), "rt_stale"), [&]() { return nullptr; }, [&]() { return "irv-parity missed stale verifier helper"; }),
      al_if(al_equal(xat_irvp_first_missing(al_map_keys(lop_m), al_put(AlMap{}, "l.alloc", true)), "l.sys"), [&]() { return nullptr; }, [&]() { return "irv-parity missed dropped l.sys"; }),
      [&]() -> AlVal {
        if (al_equal(xat_irvp_bclo_missing(
          al_list(al_cons("foo", "rt_clo_foo")),
          al_put(AlMap{}, "rt_clo_foo", true),
          AlMap{}
        ), "foo")) {
          return nullptr;
        } else {
          return "irv-parity missed dropped builtin closure";
        }
      }()
    )
  );
}

/// Phase 0 compiler<->verifier helper-table parity gate: verifies bidirectional AArch64 nogc & NHR equality,
/// x86-64 fpx-soft nogc coverage, and bclo builtin closure parity; fails closed on missing verifier files or empty defs.
// effects: !fs-ro
[[nodiscard]] AlVal xat_phase0_irv_parity(auto root) {
  if (!(al_truthy(xat_stat_exists(xat_path_join(root, "src/xa_be_a64_abi.aln"))))) {
    return nullptr;
  } else {
    const auto miss_f = xat_irvp_missing_file(
      root,
      al_list(
        "src/xa_be_a64_peep.aln",
        "src/xa_air.aln",
        "src/xa_comp_word.aln",
        "src/xa_be_x64.aln",
        "src/xa_comp_mac.aln",
        "src/xa_air_rt_link.aln",
        "tools/ir_verify/xa_irv_a64_csp.aln",
        "tools/ir_verify/xa_irv_core.aln",
        "tools/ir_verify/xa_irv_air.aln"
      )
    );
    if (!al_is_null(miss_f)) {
      return al_cat("missing required compiler/verifier parity source file: ", miss_f);
    } else {
      const auto a64_src = xat_irvp_strs(
        al_append(xat_irvp_read_defs(root, "src/xa_be_a64_abi.aln", al_list("xa-be-a64-rt-nogc-p")), al_append(xat_irvp_read_defs(root, "src/xa_air.aln", al_list("xa-air-ffi-nogc-p")), xat_irvp_read_defs(
          root,
          "src/xa_comp_word.aln",
          al_list("xa-word-rt-nogc-p", "xa-word-rt-fix-p", "xa-word-rt-bitop-p")
        ))),
        xat_irvp_rt_p,
        AlMap{}
      );
      const auto a64_irv = xat_irvp_strs(
        xat_irvp_read_defs(
          root,
          "tools/ir_verify/xa_irv_a64_csp.aln",
          al_list("xav-a64-csp-rt-nogc-names")
        ),
        xat_irvp_rt_p,
        AlMap{}
      );
      const auto m_a64 = xat_irvp_first_missing(al_map_keys(a64_src), a64_irv);
      const auto x_a64 = xat_irvp_first_missing(al_map_keys(a64_irv), a64_src);
      const auto nhr_err = xat_irvp_check_nhr(root);
      const auto fpx_src = xat_irvp_strs(
        xat_irvp_read_defs(root, "src/xa_be_x64.aln", al_list("xa-be-x64-fpx-soft-nogc-p")),
        xat_irvp_rt_p,
        AlMap{}
      );
      const auto fpx_irv = xat_irvp_strs(
        xat_irvp_read_defs(
          root,
          "tools/ir_verify/xa_irv_core.aln",
          al_list("xav-rt-strict-noalloc-set")
        ),
        xat_irvp_rt_p,
        AlMap{}
      );
      const auto m_fpx = xat_irvp_first_missing(al_map_keys(fpx_src), fpx_irv);
      const auto bi_pairs = xat_irvp_bi_pairs(
        xa_std_parse_lisp(al_read_file(xat_path_join(root, "src/xa_comp_mac.aln"))),
        nullptr
      );
      const auto bclo_descs = xat_irvp_bclo_descs(
        al_append(xat_irvp_read_defs(
          root,
          "src/xa_air_rt_link.aln",
          al_list("xa-air-rt-bclo-table-a", "xa-air-rt-bclo-table-b")
        ), xat_irvp_read_defs(root, "src/xa_comp_word.aln", al_list("xa-word-u64-bclo-specs"))),
        AlMap{}
      );
      const auto bclo_irv = xat_irvp_strs(
        xat_irvp_read_defs(
          root,
          "tools/ir_verify/xa_irv_air.aln",
          al_list("xav-air-builtin-clo-names")
        ),
        [=](auto s) -> AlVal {
          return al_is_str(s);
        },
        AlMap{}
      );
      const auto m_bclo = xat_irvp_bclo_missing(bi_pairs, bclo_descs, bclo_irv);
      if (al_len(a64_src) < int64_t{150}) {
        return "failed to extract AArch64 nogc helpers from src/ (check predicate names)";
      } else if (al_len(fpx_src) < int64_t{8}) {
        return "failed to extract x86-64 fpx-soft nogc helpers from src/xa_be_x64.aln";
      } else if (xat_list_len(bi_pairs) < int64_t{100}) {
        return "failed to extract xa-builtin-info clauses from src/xa_comp_mac.aln";
      } else if (al_len(bclo_descs) < int64_t{100}) {
        return "failed to extract xa-air-rt-bclo-table descriptors from src/xa_air_rt_link.aln";
      } else if (!al_is_null(m_a64)) {
        return al_cat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nogc-names) missing compiler nogc helper: ", m_a64);
      } else if (!al_is_null(x_a64)) {
        return al_cat("tools/ir_verify/xa_irv_a64_csp.aln (xav-a64-csp-rt-nogc-names) has stale/unsound nogc helper absent from src/: ", x_a64);
      } else if (!al_is_null(nhr_err)) {
        return nhr_err;
      } else if (!al_is_null(m_fpx)) {
        return al_cat("tools/ir_verify/xa_irv_core.aln (xav-rt-strict-noalloc-set) missing fpx-soft nogc helper: ", m_fpx);
      } else if (!al_is_null(m_bclo)) {
        return al_cat("tools/ir_verify/xa_irv_air.aln (xav-air-builtin-clo-names) missing bclo builtin: ", m_bclo);
      } else {
        return nullptr;
      }
    }
  }
}

/// Phase 0 unit self-test for the size ratchet lint and module-list parity helpers (positive and negative fixtures).
[[nodiscard]] AlVal xat_phase0_size_lint_selfcheck() {
  const auto mk = "all:\nCOMPILER_MODULES := $(addprefix src/xa_,ir_asm.aln obj_elf.aln)\nX := 1\n";
  const auto src = "x\n(def xx-mods ()\n  (list \"src/xa_ir_asm.aln\" ;; first\n        \"xa_obj_elf\"))\n";
  return xat_first_err(
    al_list(
      al_if(al_equal(al_list(xat_sl_loc(""), xat_sl_loc("a"), xat_sl_loc("a\n"), xat_sl_loc("a\n\nb")), al_list(int64_t{0}, int64_t{1}, int64_t{1}, int64_t{3})), [&]() { return nullptr; }, [&]() { return "xat-sl-loc disagrees with wc -l semantics"; }),
      al_if(al_equal(al_list(xat_sl_root("src"), xat_sl_root("/r/x/src/"), xat_sl_root("./src")), al_list(".", "/r/x", ".")), [&]() { return nullptr; }, [&]() { return "xat-sl-root mis-derived the checkout root"; }),
      al_if(al_equal(xat_ms_makefile_mods(mk), al_list("xa_ir_asm", "xa_obj_elf")), [&]() { return nullptr; }, [&]() { return "Makefile COMPILER_MODULES parse"; }),
      al_if(al_equal(xat_ms_def_mods(src, "xx-mods"), al_list("xa_ir_asm", "xa_obj_elf")), [&]() { return nullptr; }, [&]() { return "def module-list parse"; }),
      [&]() -> AlVal {
        if (al_equal(xat_ms_makefile_mods("\nCOMPILER_MODULES := $(addprefix src/xa_,a\tb \t\r c)\n"), al_list("xa_a", "xa_b", "xa_c")) &&
          al_equal(xat_ms_def_mods(
            "(DEF xx-mods\t()\n (list \"xa_a\"))\n(def xx-mods-b () (list \"xa_b\"))",
            "xx-mods"
          ), al_list("xa_a"))) {
          return nullptr;
        } else {
          return "COMPILER_MODULES tab/CR split or line-1 DEF module-list parse";
        }
      }(),
      al_if(al_is_null(xat_ms_diff(al_list("a", "b"), al_list("a", "b"), int64_t{0})), [&]() { return nullptr; }, [&]() { return "modlist diff false positive"; }),
      al_if(al_is_null(xat_ms_diff(al_list("a", "b"), al_list("b", "a"), int64_t{0})), [&]() { return "modlist diff missed a reorder"; }, [&]() { return nullptr; }),
      al_if(al_is_null(xat_ms_diff(al_list("a", "b"), al_list("a"), int64_t{0})), [&]() { return "modlist diff missed a dropped module"; }, [&]() { return nullptr; }),
      xat_sl_selfcheck_schema(),
      xat_sl_selfcheck_caps(),
      xat_sl_selfcheck_scan(),
      xat_irvp_selfcheck()
    )
  );
}

/// Init-prefix budget in bytes: the heap `xa_init_program` builds before any `--call` code runs (interned symbols and
/// the quotes below `xa-qs-min-cells`), read as ALLOC_BYTES of an allocation-free call. 0.80 MiB when this gate landed;
/// quotes split under the old 1,024-cell static-image bound had grown it to 8.1 MiB (docs/internals.md).
[[nodiscard]] AlVal xat_phase0_init_prefix_budget() {
  return int64_t{1572864};
}

/// True on host OS/arch combinations whose native ELF `_start` prints `ALLOC_BYTES=` under `--gc-stats`
/// and whose compiler emits global static-quote DAG images.
[[nodiscard]] AlVal xat_phase0_init_prefix_host_p(auto sm) {
  return (al_equal(sm, "Linux x86_64\n") || al_equal(sm, "Linux aarch64\n"));
}

/// Phase 0 init-prefix gate: run the compiler's allocation-free `--gc-stats --call xa-qs-min-cells` and check its
/// ALLOC_BYTES against the budget. Returns the byte count, -1 where it does not apply (no compiler binary, or a host
/// outside Linux x86_64 / Linux aarch64), or a failure string.
// effects: (!fs-ro !exec)
[[nodiscard]] AlVal xat_phase0_init_prefix(auto comp) {
  if ((!al_truthy(xat_stat_exists(comp))) ||
    (!(al_truthy(xat_phase0_init_prefix_host_p(al_head(al_tail(al_sys_exec(al_list("uname", "-sm"), "")))))))) {
    return int64_t{-1};
  } else {
    const auto res = al_sys_exec(al_list(comp, "--gc-stats", "--call", "xa-qs-min-cells"), "");
    const auto ab = xat_extract_int_after(al_nth(int64_t{2}, res), "ALLOC_BYTES=");
    if ((!(al_head(res) == int64_t{0})) || (ab < int64_t{0})) {
      return al_cat("probe `", comp, " --gc-stats --call xa-qs-min-cells` failed (rc ", al_str(al_head(res)), "): ", xat_trunc(xat_trim(al_nth(int64_t{2}, res)), int64_t{200}));
    } else if (ab > xat_phase0_init_prefix_budget()) {
      return al_cat("compiler init prefix ", al_str(ab), " B exceeds the ", al_str(xat_phase0_init_prefix_budget()), " B budget; quoted data or symbols built at startup grew (see xa-qs-min-cells in src/xa_comp_mod_m4b.aln)");
    } else {
      return ab;
    }
  }
}

/// Phase 0: verify module assembly, embedded-stdlib parity, static/tail-rec/namespace audits, objdump self-check, 0 src/tools
/// collisions (tools/<subdir> shards included), tests/regress headers, the size ratchet lint, module-list parity, and the
/// compiler init-prefix budget.
// effects: (!io !fs-ro !exec)
[[nodiscard]] AlVal xat_run_phase0(auto cfg) {
  const auto t0 = al_sys_time_ns();
  const auto dir = al_get(cfg, "dir");
  const auto comp = al_get(cfg, "compiler");
  const auto parent_dir = xat_dirname(dir);
  const auto all_path = xat_path_join(dir, "xa_compiler_all.aln");
  const auto assembled = xat_read_mods_loop(dir, xat_compiler_modules(), nullptr);
  const auto existing = al_if(al_truthy(xat_stat_exists(all_path)), [&]() { return al_read_file(all_path); }, [&]() { return ""; });
  if ((!(al_equal(existing, ""))) && (!(al_equal(assembled, existing)))) {
    return al_cat("Phase 0: ", al_str(xat_list_len(xat_compiler_modules())), "-module concat != xa_compiler_all.aln (", al_str(al_len(assembled)), " vs ", al_str(al_len(existing)), ")");
  } else {
    const auto raw_forms = xa_std_parse_lisp(assembled);
    const auto has_mac = xat_forms_has_defmacro(raw_forms);
    const auto bad_mns = al_if(al_truthy(has_mac), [&]() { return xat_check_defmacro_ns(raw_forms); }, [&]() { return nullptr; });
    if (!al_is_null(bad_mns)) {
      return al_cat("Phase 0 defmacro namespace violation: ", bad_mns);
    } else {
      const auto exp_res = [&]() -> AlVal {
        if (al_truthy(has_mac)) {
          if (al_equal(existing, "")) {
            return al_cons(nullptr, al_cat("Phase 0: missing ", all_path, " (run make assemble first)"));
          } else {
            const auto ex = al_sys_exec(al_list(
              comp,
              "--call",
              "xa-expand-program",
              "--aln-file-arg",
              all_path,
              "--format-program"
            ), "");
            const auto rc = al_nth(int64_t{0}, ex);
            if (rc == int64_t{0}) {
              return al_cons(true, xa_std_parse_lisp(al_nth(int64_t{1}, ex)));
            } else {
              return al_cons(nullptr, al_cat("Phase 0 defmacro expansion failed: ", xat_trim(al_nth(int64_t{2}, ex))));
            }
          }
        } else {
          return al_cons(true, raw_forms);
        }
      }();
      if (al_is_null(al_head(exp_res))) {
        return al_tail(exp_res);
      } else {
        const auto forms = al_tail(exp_res);
        const auto tnames = xat_collect_type_names_loop(forms, nullptr);
        const auto tdecls = xat_map_put_list(AlMap{}, tnames);
        const auto [arities, names] = xat_collect_arities_loop(forms, AlMap{}, nullptr, tdecls);
        const auto ndefs = xat_list_len(names);
        const auto dup_defs = xat_find_dup_names_loop(names, AlMap{}, nullptr);
        const auto dup_types = xat_find_dup_names_loop(tnames, AlMap{}, nullptr);
        const auto issues = xat_static_audit(forms, arities);
        const auto bad_tr = xat_audit_tail_rec(forms);
        const auto bad_ns = xat_append_list(
          xat_check_ns_loop(names, nullptr),
          xat_check_type_ns_loop(tnames, nullptr)
        );
        const auto bor_g = xat_phase0_t21_selfcheck(raw_forms);
        const auto fm_g = al_or(
          xat_phase0_forward_macro_selfcheck(),
          [&]() -> AlVal {
            return xat_phase0_forward_macro_guard_compiler(raw_forms);
          }
        );
        const auto t18g = al_or(
          xat_phase0_t18c_guard_selfcheck(),
          [&]() -> AlVal {
            return al_or(
              xat_phase0_t18c_borrow_guard(raw_forms),
              [&]() -> AlVal {
                return xat_phase0_t21a_guard(raw_forms);
              }
            );
          }
        );
        if (al_truthy(bor_g)) {
          return al_cat("Phase 0 linear length source guard: ", bor_g);
        } else if (al_truthy(fm_g)) {
          return al_cat("Phase 0 forward-macro ordering guard: ", fm_g);
        } else if (al_truthy(t18g)) {
          return al_cat("Phase 0 Wave-T18 borrow source guard: ", t18g);
        } else if (!al_is_null(dup_defs)) {
          return al_cat("Phase 0 duplicate def: ", al_head(dup_defs));
        } else if (!al_is_null(dup_types)) {
          return al_cat("Phase 0 duplicate type alias: ", al_head(dup_types));
        } else if (!al_is_null(issues)) {
          return al_cat("Phase 0 static issues (", al_str(xat_list_len(issues)), "): ", al_string_join(issues, ", "));
        } else if (!al_is_null(bad_tr)) {
          return al_cat("Phase 0 non-tail self-rec: ", al_head(bad_tr));
        } else if (!al_is_null(bad_ns)) {
          return al_cat("Phase 0 namespace violation: ", al_head(bad_ns));
        } else {
          const auto tools_dir = al_if(al_truthy(xat_contains(dir, "/")), [&]() { return xat_path_join(parent_dir, "tools"); }, [&]() { return "tools"; });
          const auto entries = sys_readdir(tools_dir);
          const auto [sib_map0, fcnt0] = xat_scan_siblings_loop(tools_dir, entries, AlMap{}, int64_t{0});
          const auto [sib_map, fcnt] = xat_scan_tool_subdirs_loop(tools_dir, entries, sib_map0, fcnt0);
          const auto dups = xat_find_collisions_loop(names, sib_map, nullptr);
          const auto w12_sc = xat_phase0_wave12_selfcheck();
          const auto t7_sc = xat_phase0_t7_selfcheck();
          const auto t9a_sc = xat_phase0_t9a_selfcheck();
          const auto t9b_sc = xat_phase0_t9b_selfcheck();
          const auto t9c_sc = xat_phase0_t9c_selfcheck();
          const auto t11_sc = xat_phase0_t11_selfcheck();
          const auto sl_sc = xat_phase0_size_lint_selfcheck();
          const auto obj_err = [&]() -> AlVal {
            if (al_truthy(dups) ||
              al_truthy(w12_sc) ||
              al_truthy(t7_sc) ||
              al_truthy(t9a_sc) ||
              al_truthy(t9b_sc) ||
              al_truthy(t9c_sc) ||
              al_truthy(t11_sc) ||
              al_truthy(sl_sc)) {
              return nullptr;
            } else {
              return xat_objdump_selfcheck();
            }
          }();
          const auto embed_err = [&]() -> AlVal {
            if (al_truthy(dups) ||
              al_truthy(w12_sc) ||
              al_truthy(t7_sc) ||
              al_truthy(t9a_sc) ||
              al_truthy(t9b_sc) ||
              al_truthy(t9c_sc) ||
              al_truthy(t11_sc) ||
              al_truthy(sl_sc) ||
              al_truthy(obj_err)) {
              return nullptr;
            } else {
              return xat_check_std_embed_parity(dir);
            }
          }();
          const auto rg_err = [&]() -> AlVal {
            if (al_truthy(dups) ||
              al_truthy(w12_sc) ||
              al_truthy(t7_sc) ||
              al_truthy(t9a_sc) ||
              al_truthy(t9b_sc) ||
              al_truthy(t9c_sc) ||
              al_truthy(t11_sc) ||
              al_truthy(sl_sc) ||
              al_truthy(obj_err) ||
              al_truthy(embed_err)) {
              return nullptr;
            } else {
              return xat_phase0_regress_lint(al_get(cfg, "regress-dir"));
            }
          }();
          const auto root = xat_sl_root(dir);
          const auto t_sl = al_sys_time_ns();
          const auto ml_err = [&]() -> AlVal {
            if (al_truthy(dups) ||
              al_truthy(w12_sc) ||
              al_truthy(t7_sc) ||
              al_truthy(t9a_sc) ||
              al_truthy(t9b_sc) ||
              al_truthy(t9c_sc) ||
              al_truthy(t11_sc) ||
              al_truthy(sl_sc) ||
              al_truthy(obj_err) ||
              al_truthy(embed_err) ||
              al_truthy(rg_err)) {
              return nullptr;
            } else {
              return xat_phase0_modlist_sync(root);
            }
          }();
          const auto t18_err = [&]() -> AlVal {
            if (al_truthy(dups) ||
              al_truthy(w12_sc) ||
              al_truthy(t7_sc) ||
              al_truthy(t9a_sc) ||
              al_truthy(t9b_sc) ||
              al_truthy(t9c_sc) ||
              al_truthy(t11_sc) ||
              al_truthy(sl_sc) ||
              al_truthy(obj_err) ||
              al_truthy(embed_err) ||
              al_truthy(rg_err) ||
              al_truthy(ml_err)) {
              return nullptr;
            } else {
              return xat_phase0_t18_selfcheck(root);
            }
          }();
          const auto size_err = [&]() -> AlVal {
            if (al_truthy(dups) ||
              al_truthy(w12_sc) ||
              al_truthy(t7_sc) ||
              al_truthy(t9a_sc) ||
              al_truthy(t9b_sc) ||
              al_truthy(t9c_sc) ||
              al_truthy(t11_sc) ||
              al_truthy(sl_sc) ||
              al_truthy(obj_err) ||
              al_truthy(embed_err) ||
              al_truthy(rg_err) ||
              al_truthy(ml_err) ||
              al_truthy(t18_err)) {
              return nullptr;
            } else {
              return xat_phase0_size_lint(root);
            }
          }();
          const auto r2_err = [&]() -> AlVal {
            if (al_truthy(dups) ||
              al_truthy(w12_sc) ||
              al_truthy(t7_sc) ||
              al_truthy(t9a_sc) ||
              al_truthy(t9b_sc) ||
              al_truthy(t9c_sc) ||
              al_truthy(t11_sc) ||
              al_truthy(sl_sc) ||
              al_truthy(obj_err) ||
              al_truthy(embed_err) ||
              al_truthy(rg_err) ||
              al_truthy(ml_err) ||
              al_truthy(t18_err) ||
              al_truthy(size_err)) {
              return nullptr;
            } else {
              return xat_phase0_r2_lint(root);
            }
          }();
          const auto irvp_err = [&]() -> AlVal {
            if (al_truthy(dups) ||
              al_truthy(w12_sc) ||
              al_truthy(t7_sc) ||
              al_truthy(t9a_sc) ||
              al_truthy(t9b_sc) ||
              al_truthy(t9c_sc) ||
              al_truthy(t11_sc) ||
              al_truthy(sl_sc) ||
              al_truthy(obj_err) ||
              al_truthy(embed_err) ||
              al_truthy(rg_err) ||
              al_truthy(ml_err) ||
              al_truthy(t18_err) ||
              al_truthy(size_err) ||
              al_truthy(r2_err)) {
              return nullptr;
            } else {
              return xat_phase0_irv_parity(root);
            }
          }();
          const auto sl_ms = xat_ms_since(t_sl);
          const auto ip = [&]() -> AlVal {
            if (al_truthy(dups) ||
              al_truthy(w12_sc) ||
              al_truthy(t7_sc) ||
              al_truthy(t9a_sc) ||
              al_truthy(t9b_sc) ||
              al_truthy(t9c_sc) ||
              al_truthy(t11_sc) ||
              al_truthy(sl_sc) ||
              al_truthy(obj_err) ||
              al_truthy(embed_err) ||
              al_truthy(rg_err) ||
              al_truthy(ml_err) ||
              al_truthy(t18_err) ||
              al_truthy(size_err) ||
              al_truthy(r2_err) ||
              al_truthy(irvp_err)) {
              return nullptr;
            } else {
              return xat_phase0_init_prefix(comp);
            }
          }();
          const auto ms = xat_ms_since(t0);
          if (!al_is_null(dups)) {
            return al_cat("Phase 0 tools/src name collision: ", al_head(dups));
          } else if (!al_is_null(w12_sc)) {
            return al_cat("Phase 0 Wave 1+2 auditor self-check: ", w12_sc);
          } else if (!al_is_null(t7_sc)) {
            return al_cat("Phase 0 Wave T7 auditor self-check: ", t7_sc);
          } else if (!al_is_null(t9a_sc)) {
            return al_cat("Phase 0 Wave T9A auditor self-check: ", t9a_sc);
          } else if (!al_is_null(t9b_sc)) {
            return al_cat("Phase 0 Wave T9B auditor self-check: ", t9b_sc);
          } else if (!al_is_null(t9c_sc)) {
            return al_cat("Phase 0 Wave T9C auditor self-check: ", t9c_sc);
          } else if (!al_is_null(t11_sc)) {
            return al_cat("Phase 0 Wave T11 auditor self-check: ", t11_sc);
          } else if (!al_is_null(sl_sc)) {
            return al_cat("Phase 0 size-lint self-check: ", sl_sc);
          } else if (al_truthy(obj_err)) {
            return al_cat("Phase 0 objdump sanity self-check: ", obj_err);
          } else if (al_truthy(embed_err)) {
            return embed_err;
          } else if (al_truthy(rg_err)) {
            return al_cat("Phase 0 regress corpus lint: ", rg_err);
          } else if (al_truthy(ml_err)) {
            return al_cat("Phase 0 compiler module-list parity: ", ml_err);
          } else if (al_truthy(t18_err)) {
            return al_cat("Phase 0 Wave-T18 Stage-0 source guard: ", t18_err);
          } else if (al_truthy(size_err)) {
            return al_cat("Phase 0 size ratchet (docs/REFACTORING-PLAN.md section 2): ", size_err);
          } else if (al_truthy(r2_err)) {
            return al_cat("Phase 0 R2 kind-64 / TC-offset lint: ", r2_err);
          } else if (al_truthy(irvp_err)) {
            return al_cat("Phase 0 compiler<->ir-verify helper-table parity: ", irvp_err);
          } else if (al_is_str(ip)) {
            return al_cat("Phase 0 init-prefix budget (docs/internals.md): ", ip);
          } else if (fcnt < int64_t{8}) {
            return al_cat("Phase 0 tools scan found only ", al_str(fcnt), " tools/*.aln files (expected >= 8) in ", tools_dir);
          } else {
            (void)(al_print(al_cat("  [PASS] Phase 0 (", al_str(ms), " ms): ", al_str(ndefs), " defuns (", al_str(al_len(assembled)), " B), ", al_str(xat_list_len(xat_compiler_modules())), "-mod==all, stdlib==embed, 0 static, 0 non-tail, xa- ns, 0 src/tools name collisions across ", al_str(al_len(sib_map)), " tool defuns (", al_str(fcnt), " tools/*.aln + tools/<subdir>/*.aln files), tests/regress headers OK, ", al_if((ip < int64_t{0}), [&]() { return "init prefix skipped (unsupported host), "; }, [&]() { return al_cat("init prefix ", al_str(ip), " B <= ", al_str(xat_phase0_init_prefix_budget()), " B, "); }), (al_truthy(xat_stat_exists(xat_path_join(root, "tools/size_ratchet.sexp"))) ? "module lists in sync + size ratchet OK (" : "module lists + size ratchet skipped (scratch --dir without a Makefile) ("), al_str(sl_ms), " ms)")));
            return nullptr;
          }
        }
      }
    }
  }
}

/// Build the serialized IR/data/BSS program exercising x86-64 IR opcodes 0..75 (RIP-rel, SIB, rep-movsq, popcnt, lock atomics, pause).
[[nodiscard]] AlVal xat_ir_test_args_str() {
  return al_format_sexp(al_list(
    sexp(
      sexp("label", "_start"),
      sexp("push", int64_t{5}),
      sexp("mov-rr", int64_t{5}, int64_t{4}),
      sexp("sub-ri", int64_t{4}, int64_t{64}),
      sexp("lea-rip", int64_t{12}, "xa_bss_base"),
      sexp("mov-ri", int64_t{8}, int64_t{100}),
      sexp("mov-ripr", "g_slot", int64_t{8}),
      sexp("mov-rrip", int64_t{9}, "g_slot"),
      sexp("cmp-ri", int64_t{9}, int64_t{100}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-mr", int64_t{12}, int64_t{0}, int64_t{9}),
      sexp("mov-rm", int64_t{10}, int64_t{12}, int64_t{0}),
      sexp("mov-rr", int64_t{13}, int64_t{12}),
      sexp("mov-mr", int64_t{13}, int64_t{0}, int64_t{10}),
      sexp("mov-rm", int64_t{11}, int64_t{13}, int64_t{0}),
      sexp("mov-mr", int64_t{5}, int64_t{-8}, int64_t{11}),
      sexp("mov-rm", int64_t{14}, int64_t{5}, int64_t{-8}),
      sexp("mov-mr", int64_t{4}, int64_t{16}, int64_t{14}),
      sexp("mov-rm", int64_t{15}, int64_t{4}, int64_t{16}),
      sexp("cmp-rr", int64_t{15}, int64_t{8}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-ri", int64_t{1}, int64_t{3}),
      sexp("mov-ri", int64_t{0}, int64_t{305419896}),
      sexp("mov-xr32", int64_t{12}, int64_t{1}, int64_t{0}),
      sexp("mov-rx32", int64_t{2}, int64_t{12}, int64_t{1}),
      sexp("cmp-rr", int64_t{2}, int64_t{0}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-ri", int64_t{0}, int64_t{18838586676582LL}),
      sexp("mov-xr64", int64_t{12}, int64_t{1}, int64_t{0}),
      sexp("mov-rx64", int64_t{2}, int64_t{12}, int64_t{1}),
      sexp("cmp-rr", int64_t{2}, int64_t{0}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-ri", int64_t{0}, int64_t{0}),
      sexp("mov-ri", int64_t{8}, int64_t{0}),
      sexp("mov-ri", int64_t{15}, int64_t{0}),
      sexp("cmp-rr", int64_t{0}, int64_t{15}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-ri", int64_t{3}, int64_t{7}),
      sexp("test-ri", int64_t{3}, int64_t{7}),
      sexp("jcc", "e", "fail_exit"),
      sexp("mov-ri", int64_t{7}, int64_t{8}),
      sexp("test-ri", int64_t{7}, int64_t{7}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-ri", int64_t{15}, int64_t{16}),
      sexp("test-ri", int64_t{15}, int64_t{7}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("push-i", int64_t{7}),
      sexp("pop", int64_t{0}),
      sexp("cmp-ri", int64_t{0}, int64_t{7}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("push-i", int64_t{1000}),
      sexp("pop", int64_t{0}),
      sexp("cmp-ri", int64_t{0}, int64_t{1000}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-ri", int64_t{0}, int64_t{18838586676582LL}),
      sexp("mov-mr", int64_t{12}, int64_t{64}, int64_t{0}),
      sexp("mov-mr", int64_t{12}, int64_t{72}, int64_t{0}),
      sexp("lea-rm", int64_t{6}, int64_t{12}, int64_t{64}),
      sexp("lea-rm", int64_t{7}, int64_t{12}, int64_t{96}),
      sexp("mov-ri", int64_t{1}, int64_t{2}),
      sexp("rep-movsq"),
      sexp("mov-rm", int64_t{2}, int64_t{12}, int64_t{104}),
      sexp("cmp-rr", int64_t{2}, int64_t{0}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("align16"),
      sexp("lea-rip", int64_t{3}, "sum_sq"),
      sexp("mov-ri", int64_t{7}, int64_t{10}),
      sexp("call-r", int64_t{3}),
      sexp("cmp-ri", int64_t{0}, int64_t{385}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-ri", int64_t{0}, int64_t{-17}),
      sexp("cqo"),
      sexp("mov-ri", int64_t{1}, int64_t{5}),
      sexp("idiv-r", int64_t{1}),
      sexp("cmp-ri", int64_t{0}, int64_t{-3}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("cmp-ri", int64_t{2}, int64_t{-2}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-ri", int64_t{0}, int64_t{7}),
      sexp("shl-ri", int64_t{0}, int64_t{3}),
      sexp("sar-ri", int64_t{0}, int64_t{1}),
      sexp("neg-r", int64_t{0}),
      sexp("cmp-ri", int64_t{0}, int64_t{-28}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-ri", int64_t{8}, int64_t{21930}),
      sexp("popcnt-rr", int64_t{9}, int64_t{8}),
      sexp("cmp-ri", int64_t{9}, int64_t{8}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-ri", int64_t{0}, int64_t{10}),
      sexp("mov-mr", int64_t{12}, int64_t{128}, int64_t{0}),
      sexp("mov-ri", int64_t{1}, int64_t{5}),
      sexp("lock-xadd-mr", int64_t{12}, int64_t{128}, int64_t{1}),
      sexp("cmp-ri", int64_t{1}, int64_t{10}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-rm", int64_t{0}, int64_t{12}, int64_t{128}),
      sexp("cmp-ri", int64_t{0}, int64_t{15}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-ri", int64_t{1}, int64_t{20}),
      sexp("lock-xchg-mr", int64_t{12}, int64_t{128}, int64_t{1}),
      sexp("cmp-ri", int64_t{1}, int64_t{15}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-ri", int64_t{0}, int64_t{20}),
      sexp("mov-ri", int64_t{1}, int64_t{33}),
      sexp("lock-cmpxchg-mr", int64_t{12}, int64_t{128}, int64_t{1}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("mov-rm", int64_t{0}, int64_t{12}, int64_t{128}),
      sexp("cmp-ri", int64_t{0}, int64_t{33}),
      sexp("jcc", "ne", "fail_exit"),
      sexp("pause"),
      sexp("lea-rip", int64_t{6}, "msg_ok"),
      sexp("mov-ri", int64_t{1}, int64_t{0}),
      sexp("label", "cp_loop"),
      sexp("cmp-ri", int64_t{1}, int64_t{7}),
      sexp("jcc", "ge", "cp_done"),
      sexp("movzx-rx8", int64_t{0}, int64_t{6}, int64_t{1}),
      sexp("mov-xr8", int64_t{12}, int64_t{1}, int64_t{0}),
      sexp("add-ri", int64_t{1}, int64_t{1}),
      sexp("jmp", "cp_loop"),
      sexp("label", "cp_done"),
      sexp("mov-ri", int64_t{0}, int64_t{1}),
      sexp("mov-ri", int64_t{7}, int64_t{1}),
      sexp("mov-rr", int64_t{6}, int64_t{12}),
      sexp("mov-ri", int64_t{2}, int64_t{7}),
      sexp("syscall"),
      sexp("mov-ri", int64_t{0}, int64_t{60}),
      sexp("mov-ri", int64_t{7}, int64_t{42}),
      sexp("syscall"),
      sexp("label", "fail_exit"),
      sexp("mov-ri", int64_t{0}, int64_t{60}),
      sexp("mov-ri", int64_t{7}, int64_t{1}),
      sexp("syscall"),
      sexp("label", "sum_sq"),
      sexp("mov-ri", int64_t{0}, int64_t{0}),
      sexp("label", "sq_loop"),
      sexp("cmp-ri", int64_t{7}, int64_t{0}),
      sexp("jcc", "le", "sq_done"),
      sexp("mov-rr", int64_t{1}, int64_t{7}),
      sexp("imul-rr", int64_t{1}, int64_t{7}),
      sexp("add-rr", int64_t{0}, int64_t{1}),
      sexp("sub-ri", int64_t{7}, int64_t{1}),
      sexp("jmp", "sq_loop"),
      sexp("label", "sq_done"),
      sexp("ret")
    ),
    sexp(
      sexp("label", "g_slot"),
      sexp("quad-data", int64_t{0}),
      sexp("label", "msg_ok"),
      sexp("ascii", "OK:385\n"),
      sexp("align8")
    ),
    int64_t{256}
  ));
}

/// True for an exact Wave-T18 borrow head name (lowercased): never a prefix match, so `&rest` and `&open` are not.
[[nodiscard]] bool xat_t18c_bor_head_p(std::string s) {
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

/// Wave-T18 Stage-0 source guard (docs/WAVE-T18-DESIGN.md Section 11.5, borrow part): no compiler module may use a
/// `&` borrow type, so the cold bootstrap never needs to understand one. String literals naming the heads (the
/// compiler's own tables) are not symbols and pass. Returns an error string or nil.
[[nodiscard]] AlVal xat_phase0_t18c_borrow_guard(auto forms) {
  return xat_t18c_guard_loop(al_list(forms));
}

/// Explicit-stack worker of `xat-phase0-t18c-borrow-guard`: a message naming the offending symbol, or nil.
[[nodiscard]] AlVal xat_t18c_guard_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    if (al_is_pair(x)) {
      return xat_t18c_guard_loop(al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))));
    } else if (al_is_sym(x) && (!al_is_null(x)) && xat_t18c_bor_head_p(al_string_downcase(al_str(x)))) {
      return al_cat("borrow type ", al_cat(al_str(x), " used in a compiler module"));
    } else {
      return xat_t18c_guard_loop(al_tail(stk));
    }
  }
}

/// Self-check of the borrow guard: a `(&vec i64)` parameter is caught, while `&rest`, `&open` and a string are not.
[[nodiscard]] AlVal xat_phase0_t18c_guard_selfcheck() {
  if (al_is_null(xat_phase0_t18c_borrow_guard(xa_std_parse_lisp("(def xa-f ((v (&vec i64))) 0)")))) {
    return "auditor self-check: a (&vec i64) parameter was not caught";
  } else if (al_truthy(xat_phase0_t18c_borrow_guard(xa_std_parse_lisp("(def xa-g (a &rest r) (list a \"&vec\" (quote &open)))")))) {
    return "auditor self-check: &rest, &open or a string literal was taken for a borrow type";
  } else {
    return nullptr;
  }
}

/// Lowercase symbol name string, or nil when `x` is not a non-nil symbol.
// local
[[nodiscard]] AlVal xat_fm_sym_name(auto x) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    return al_string_downcase(al_str(x));
  } else {
    return nullptr;
  }
}

/// Collect `(defmacro <name> ...)` inside a `(module <name> <body...>)` form, failing on duplicate `defmacro`.
// local
[[nodiscard]] AlVal xat_fm_collect_mod_defs(auto body, int64_t idx, auto defs) {
  if (!al_is_pair(body)) {
    return al_cons(true, defs);
  } else {
    const auto f = al_head(body);
    const auto h = al_if(al_is_pair(f), [&]() { return xat_fm_sym_name(al_head(f)); }, [&]() { return nullptr; });
    if (al_equal(h, "defmacro") && al_is_pair(al_tail(f))) {
      const auto mn = xat_fm_sym_name(al_head(al_tail(f)));
      if (al_is_null(mn)) {
        return xat_fm_collect_mod_defs(al_tail(body), idx, defs);
      } else if (al_has(defs, mn)) {
        return al_cons(nullptr, al_cat("duplicate defmacro ", mn, " inside module at top-level form #", al_str(idx), " (first defined at form #", al_str(al_get(defs, mn)), ")"));
      } else {
        return xat_fm_collect_mod_defs(al_tail(body), idx, al_put(defs, mn, idx));
      }
    } else {
      return xat_fm_collect_mod_defs(al_tail(body), idx, defs);
    }
  }
}

/// Collect top-level and module-level `(defmacro <name> ...)` first definition indices; fails on duplicate `defmacro`.
// local
[[nodiscard]] AlVal xat_fm_collect_defs(auto forms, int64_t idx, auto defs) {
  if (al_is_null(forms)) {
    return al_cons(true, defs);
  } else {
    const auto f = al_head(forms);
    const auto h = al_if(al_is_pair(f), [&]() { return xat_fm_sym_name(al_head(f)); }, [&]() { return nullptr; });
    if (al_equal(h, "defmacro") && al_is_pair(al_tail(f))) {
      const auto mn = xat_fm_sym_name(al_head(al_tail(f)));
      if (al_is_null(mn)) {
        return xat_fm_collect_defs(al_tail(forms), al_fx_add(idx, int64_t{1}), defs);
      } else if (al_has(defs, mn)) {
        return al_cons(nullptr, al_cat("duplicate defmacro ", mn, " at top-level form #", al_str(idx), " (first defined at form #", al_str(al_get(defs, mn)), ")"));
      } else {
        return xat_fm_collect_defs(al_tail(forms), al_fx_add(idx, int64_t{1}), al_put(defs, mn, idx));
      }
    } else if (al_equal(h, "module") && al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
      const auto mr = xat_fm_collect_mod_defs(al_tail(al_tail(f)), idx, defs);
      if (al_is_null(al_head(mr))) {
        return mr;
      } else {
        return xat_fm_collect_defs(al_tail(forms), al_fx_add(idx, int64_t{1}), al_tail(mr));
      }
    } else {
      return xat_fm_collect_defs(al_tail(forms), al_fx_add(idx, int64_t{1}), defs);
    }
  }
}

/// Bind parameter names from a `def`/`lambda`/`fn` parameter list (supporting typed `(p T)` and `&rest`) into `env`.
// local
[[nodiscard]] AlVal xat_fm_bind_params(auto ps, auto env) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    const auto pn = [&]() -> AlVal {
      if (al_is_sym(p)) {
        return xat_fm_sym_name(p);
      } else if (al_is_pair(p) && al_is_sym(al_head(p))) {
        return xat_fm_sym_name(al_head(p));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(pn) || al_equal(pn, "&rest")) {
      return xat_fm_bind_params(al_tail(ps), env);
    } else {
      return xat_fm_bind_params(al_tail(ps), al_put(env, pn, true));
    }
  }
}

/// Skip optional `-> <ret>` and `!cap` / `(!cap ...)` effect specs at the start of a `def` body.
// local
[[nodiscard]] AlVal xat_fm_skip_def_sig(auto body) {
  const auto b1 = [&]() -> AlVal {
    if (al_is_pair(body) &&
      al_equal(xat_fm_sym_name(al_head(body)), "->") &&
      al_is_pair(al_tail(body))) {
      return al_tail(al_tail(body));
    } else {
      return body;
    }
  }();
  const auto h = al_if(al_is_pair(b1), [&]() { return al_head(b1); }, [&]() { return nullptr; });
  const auto is_eff = ((al_is_sym(h) &&
      (!al_is_null(h)) &&
      (al_len(al_str(h)) > int64_t{1}) &&
      (al_at_c<0>(al_str(h)) == int64_t{33})) ||
    (al_is_pair(h) &&
      al_is_sym(al_head(h)) &&
      (!al_is_null(al_head(h))) &&
      (al_len(al_str(al_head(h))) > int64_t{1}) &&
      (al_at_c<0>(al_str(al_head(h))) == int64_t{33})));
  if (al_truthy(is_eff) && al_is_pair(al_tail(b1))) {
    return al_tail(b1);
  } else {
    return b1;
  }
}

/// Push every expression in `xs` onto the forward-macro walker stack with `(env . qq-depth)`.
// local
[[nodiscard]] AlVal xat_fm_push_all(auto xs, auto env, int64_t qq, auto stk) {
  if (!al_is_pair(xs)) {
    return stk;
  } else {
    return xat_fm_push_all(
      al_tail(xs),
      env,
      qq,
      al_cons(std::vector<AlVal>{al_head(xs), env, qq}, stk)
    );
  }
}

/// Push `let` binding init expressions in `env` and collect bound variable names into `env2`.
// local
[[nodiscard]] AlVal xat_fm_push_let(auto binds, auto env, auto stk, auto env2) {
  if (!al_is_pair(binds)) {
    return al_cons(stk, env2);
  } else {
    const auto b = al_head(binds);
    if (al_is_pair(b) && al_is_sym(al_head(b))) {
      const auto vn = xat_fm_sym_name(al_head(b));
      const auto stk1 = al_if(al_is_pair(al_tail(b)), [&]() { return al_cons(std::vector<AlVal>{al_head(al_tail(b)), env, int64_t{0}}, stk); }, [&]() { return stk; });
      return xat_fm_push_let(
        al_tail(binds),
        env,
        stk1,
        al_if(al_truthy(vn), [&]() { return al_put(env2, vn, true); }, [&]() { return env2; })
      );
    } else if (al_is_sym(b)) {
      const auto vn = xat_fm_sym_name(b);
      return xat_fm_push_let(
        al_tail(binds),
        env,
        stk,
        al_if(al_truthy(vn), [&]() { return al_put(env2, vn, true); }, [&]() { return env2; })
      );
    } else {
      return xat_fm_push_let(al_tail(binds), env, stk, env2);
    }
  }
}

/// Push `let*` binding init expressions sequentially, extending `env` after each binding.
// local
[[nodiscard]] AlVal xat_fm_push_let_star(auto binds, auto env, auto stk) {
  if (!al_is_pair(binds)) {
    return al_cons(stk, env);
  } else {
    const auto b = al_head(binds);
    if (al_is_pair(b) && al_is_sym(al_head(b))) {
      const auto vn = xat_fm_sym_name(al_head(b));
      const auto stk1 = al_if(al_is_pair(al_tail(b)), [&]() { return al_cons(std::vector<AlVal>{al_head(al_tail(b)), env, int64_t{0}}, stk); }, [&]() { return stk; });
      return xat_fm_push_let_star(
        al_tail(binds),
        al_if(al_truthy(vn), [&]() { return al_put(env, vn, true); }, [&]() { return env; }),
        stk1
      );
    } else if (al_is_sym(b)) {
      const auto vn = xat_fm_sym_name(b);
      return xat_fm_push_let_star(
        al_tail(binds),
        al_if(al_truthy(vn), [&]() { return al_put(env, vn, true); }, [&]() { return env; }),
        stk
      );
    } else {
      return xat_fm_push_let_star(al_tail(binds), env, stk);
    }
  }
}

/// Push `cond` clause test and body expressions onto `stk` without treating clause heads as calls.
// local
[[nodiscard]] AlVal xat_fm_push_cond(auto clauses, auto env, auto stk) {
  if (!al_is_pair(clauses)) {
    return stk;
  } else {
    const auto cl = al_head(clauses);
    return xat_fm_push_cond(
      al_tail(clauses),
      env,
      al_if(al_is_pair(cl), [&]() { return xat_fm_push_all(cl, env, int64_t{0}, stk); }, [&]() { return stk; })
    );
  }
}

/// Push `case` clause body expressions onto `stk` while skipping quoted key datums.
// local
[[nodiscard]] AlVal xat_fm_push_case(auto clauses, auto env, auto stk) {
  if (!al_is_pair(clauses)) {
    return stk;
  } else {
    const auto cl = al_head(clauses);
    return xat_fm_push_case(
      al_tail(clauses),
      env,
      al_if((al_is_pair(cl) && al_is_pair(al_tail(cl))), [&]() { return xat_fm_push_all(al_tail(cl), env, int64_t{0}, stk); }, [&]() { return stk; })
    );
  }
}

/// Bind pattern variable names from a `match` pattern (skipping `_`, literals, and constructor heads) into `env`.
// local
[[nodiscard]] AlVal xat_fm_bind_pat_stk(auto pstk, auto env) {
  if (al_is_null(pstk)) {
    return env;
  } else {
    const auto p = al_head(pstk);
    const auto rest = al_tail(pstk);
    if (al_is_sym(p) && (!al_is_null(p))) {
      const auto pn = xat_fm_sym_name(p);
      if (al_is_null(pn) || al_equal(pn, "_") || al_equal(pn, "t") || al_equal(pn, "nil")) {
        return xat_fm_bind_pat_stk(rest, env);
      } else {
        return xat_fm_bind_pat_stk(rest, al_put(env, pn, true));
      }
    } else if (al_is_pair(p)) {
      return xat_fm_bind_pat_stk(xat_fm_push_pat_args(al_tail(p), rest), env);
    } else {
      return xat_fm_bind_pat_stk(rest, env);
    }
  }
}

/// Push sub-patterns of a compound `match` pattern onto the pattern-binding stack.
// local
[[nodiscard]] AlVal xat_fm_push_pat_args(auto xs, auto pstk) {
  if (!al_is_pair(xs)) {
    return pstk;
  } else {
    return xat_fm_push_pat_args(al_tail(xs), al_cons(al_head(xs), pstk));
  }
}

/// Push `match` clause bodies onto `stk` with each clause's pattern variables bound in `env`.
// local
[[nodiscard]] AlVal xat_fm_push_match(auto clauses, auto env, auto stk) {
  if (!al_is_pair(clauses)) {
    return stk;
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_is_pair(al_tail(cl))) {
      const auto env2 = xat_fm_bind_pat_stk(al_list(al_head(cl)), env);
      return xat_fm_push_match(
        al_tail(clauses),
        env,
        xat_fm_push_all(al_tail(cl), env2, int64_t{0}, stk)
      );
    } else {
      return xat_fm_push_match(al_tail(clauses), env, stk);
    }
  }
}

/// Explicit-stack worker checking one top-level form at `idx` for calls to any `defmacro` defined at `def-idx > idx`.
/// Returns `(cons err used)` where `err` is nil on success and `used` tracks hit allowlist keys.
// local
[[nodiscard]] AlVal xat_fm_walk(auto stk, int64_t idx, std::string caller, auto defs, auto allow, auto used) {
  if (al_is_null(stk)) {
    return al_cons(nullptr, used);
  } else {
    const auto item = al_head(stk);
    const auto rest = al_tail(stk);
    const auto ex = al_at_c<0>(item);
    const auto env = al_at_c<1>(item);
    const auto qq = al_at_c<2>(item);
    if (!al_is_pair(ex)) {
      return xat_fm_walk(rest, idx, caller, defs, allow, used);
    } else {
      const auto h = xat_fm_sym_name(al_head(ex));
      const auto args = al_tail(ex);
      if (qq > int64_t{0}) {
        if (al_equal(h, "quasiquote")) {
          return xat_fm_walk(
            al_if(al_is_pair(args), [&]() { return al_cons(std::vector<AlVal>{al_head(args), env, al_fx_add(qq, int64_t{1})}, rest); }, [&]() { return rest; }),
            idx,
            caller,
            defs,
            allow,
            used
          );
        } else if (al_equal(h, "unquote") || al_equal(h, "unquote-splicing")) {
          return xat_fm_walk(
            al_if(al_is_pair(args), [&]() { return al_cons(std::vector<AlVal>{al_head(args), env, al_fx_sub(qq, int64_t{1})}, rest); }, [&]() { return rest; }),
            idx,
            caller,
            defs,
            allow,
            used
          );
        } else {
          return xat_fm_walk(
            al_cons(std::vector<AlVal>{al_head(ex), env, qq}, al_cons(std::vector<AlVal>{args, env, qq}, rest)),
            idx,
            caller,
            defs,
            allow,
            used
          );
        }
      } else if (al_equal(h, "quote") ||
        al_equal(h, "defmacro") ||
        al_equal(h, "struct") ||
        al_equal(h, "defstruct")) {
        return xat_fm_walk(rest, idx, caller, defs, allow, used);
      } else if (al_equal(h, "quasiquote")) {
        return xat_fm_walk(
          al_if(al_is_pair(args), [&]() { return al_cons(std::vector<AlVal>{al_head(args), env, int64_t{1}}, rest); }, [&]() { return rest; }),
          idx,
          caller,
          defs,
          allow,
          used
        );
      } else if (al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local")) {
        if (al_is_pair(args) && al_is_pair(al_tail(args))) {
          const auto env2 = xat_fm_bind_params(al_head(al_tail(args)), env);
          const auto body = xat_fm_skip_def_sig(al_tail(al_tail(args)));
          return xat_fm_walk(
            xat_fm_push_all(body, env2, int64_t{0}, rest),
            idx,
            caller,
            defs,
            allow,
            used
          );
        } else {
          return xat_fm_walk(rest, idx, caller, defs, allow, used);
        }
      } else if (al_equal(h, "lambda") || al_equal(h, "fn")) {
        if (al_is_pair(args)) {
          const auto env2 = xat_fm_bind_params(al_head(args), env);
          return xat_fm_walk(
            xat_fm_push_all(al_tail(args), env2, int64_t{0}, rest),
            idx,
            caller,
            defs,
            allow,
            used
          );
        } else {
          return xat_fm_walk(rest, idx, caller, defs, allow, used);
        }
      } else if (al_equal(h, "let")) {
        if (al_is_pair(args)) {
          if (al_is_sym(al_head(args)) && (!al_is_null(al_head(args))) && al_is_pair(al_tail(args))) {
            const auto ln = xat_fm_sym_name(al_head(args));
            const auto lr = xat_fm_push_let(
              al_head(al_tail(args)),
              env,
              rest,
              al_if(al_truthy(ln), [&]() { return al_put(env, ln, true); }, [&]() { return env; })
            );
            return xat_fm_walk(
              xat_fm_push_all(al_tail(al_tail(args)), al_tail(lr), int64_t{0}, al_head(lr)),
              idx,
              caller,
              defs,
              allow,
              used
            );
          } else {
            const auto lr = xat_fm_push_let(al_head(args), env, rest, env);
            return xat_fm_walk(
              xat_fm_push_all(al_tail(args), al_tail(lr), int64_t{0}, al_head(lr)),
              idx,
              caller,
              defs,
              allow,
              used
            );
          }
        } else {
          return xat_fm_walk(rest, idx, caller, defs, allow, used);
        }
      } else if (al_equal(h, "let*")) {
        if (al_is_pair(args)) {
          const auto lr = xat_fm_push_let_star(al_head(args), env, rest);
          return xat_fm_walk(
            xat_fm_push_all(al_tail(args), al_tail(lr), int64_t{0}, al_head(lr)),
            idx,
            caller,
            defs,
            allow,
            used
          );
        } else {
          return xat_fm_walk(rest, idx, caller, defs, allow, used);
        }
      } else if (al_equal(h, "bind")) {
        if (al_is_pair(args) && al_is_pair(al_tail(args))) {
          const auto env2 = xat_fm_bind_params(al_head(args), env);
          const auto stk1 = al_cons(std::vector<AlVal>{al_head(al_tail(args)), env, int64_t{0}}, rest);
          return xat_fm_walk(
            xat_fm_push_all(al_tail(al_tail(args)), env2, int64_t{0}, stk1),
            idx,
            caller,
            defs,
            allow,
            used
          );
        } else {
          return xat_fm_walk(rest, idx, caller, defs, allow, used);
        }
      } else if (al_equal(h, "cond")) {
        return xat_fm_walk(xat_fm_push_cond(args, env, rest), idx, caller, defs, allow, used);
      } else if (al_equal(h, "case")) {
        if (al_is_pair(args)) {
          const auto stk1 = al_cons(std::vector<AlVal>{al_head(args), env, int64_t{0}}, xat_fm_push_case(al_tail(args), env, rest));
          return xat_fm_walk(stk1, idx, caller, defs, allow, used);
        } else {
          return xat_fm_walk(rest, idx, caller, defs, allow, used);
        }
      } else if (al_equal(h, "match")) {
        if (al_is_pair(args)) {
          const auto stk1 = al_cons(std::vector<AlVal>{al_head(args), env, int64_t{0}}, xat_fm_push_match(al_tail(args), env, rest));
          return xat_fm_walk(stk1, idx, caller, defs, allow, used);
        } else {
          return xat_fm_walk(rest, idx, caller, defs, allow, used);
        }
      } else if ((!al_is_null(h)) && al_has(defs, h) && (!(al_has(env, h))) && (idx < al_get(defs, h))) {
        const auto akey = al_cat(caller, ":", h);
        if (al_truthy(allow) && al_has(allow, akey)) {
          return xat_fm_walk(
            xat_fm_push_all(args, env, int64_t{0}, rest),
            idx,
            caller,
            defs,
            allow,
            al_put(used, akey, true)
          );
        } else {
          return al_cons(al_cat("forward macro call (", h, ") in ", caller, " (top-level form #", al_str(idx), ") before (defmacro ", h, " ...) at form #", al_str(al_get(defs, h))), used);
        }
      } else {
        const auto stk1 = al_if(al_is_pair(al_head(ex)), [&]() { return al_cons(std::vector<AlVal>{al_head(ex), env, int64_t{0}}, rest); }, [&]() { return rest; });
        return xat_fm_walk(
          xat_fm_push_all(args, env, int64_t{0}, stk1),
          idx,
          caller,
          defs,
          allow,
          used
        );
      }
    }
  }
}

/// Extract a human-readable top-level caller name for diagnostics.
// local
[[nodiscard]] std::string xat_fm_caller_name(auto f, int64_t idx) {
  const auto h = al_if(al_is_pair(f), [&]() { return xat_fm_sym_name(al_head(f)); }, [&]() { return nullptr; });
  if ((al_equal(h, "def") ||
      al_equal(h, "def-") ||
      al_equal(h, "defun") ||
      al_equal(h, "defun-local")) &&
    al_is_pair(al_tail(f))) {
    const auto hdr = al_head(al_tail(f));
    if (al_is_sym(hdr)) {
      return al_str(hdr);
    } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr))) {
      return al_str(al_head(hdr));
    } else {
      return al_cat("top-level#", al_str(idx));
    }
  } else {
    return al_cat("top-level#", al_str(idx));
  }
}

/// Verify every key in `allow` was exercised by the scan so stale allowlist entries fail closed as a ratchet.
// local
[[nodiscard]] AlVal xat_fm_check_stale_allow(auto keys, auto used) {
  if (al_is_null(keys)) {
    return nullptr;
  } else {
    const auto k = al_head(keys);
    if (!(al_has(used, k))) {
      return al_cat("stale forward-macro allowlist entry: ", k, " (remove from allowlist)");
    } else {
      return xat_fm_check_stale_allow(al_tail(keys), used);
    }
  }
}

/// Scan all top-level forms in order, failing on any forward macro invocation or stale allowlist entry.
// local
[[nodiscard]] AlVal xat_fm_scan_forms(auto forms, int64_t idx, auto defs, auto allow, auto used) {
  if (al_is_null(forms)) {
    if (al_truthy(allow)) {
      return xat_fm_check_stale_allow(al_map_keys(allow), used);
    } else {
      return nullptr;
    }
  } else {
    const auto f = al_head(forms);
    const auto caller = xat_fm_caller_name(f, idx);
    const auto wr = xat_fm_walk(
      al_list(std::vector<AlVal>{f, AlMap{}, int64_t{0}}),
      idx,
      caller,
      defs,
      allow,
      used
    );
    if (al_truthy(al_head(wr))) {
      return al_head(wr);
    } else {
      return xat_fm_scan_forms(al_tail(forms), al_fx_add(idx, int64_t{1}), defs, allow, al_tail(wr));
    }
  }
}

/// Run the forward-macro ordering guard with an optional allowlist (ratcheted for stale entries).
// local
[[nodiscard]] AlVal xat_fm_run_guard(auto raw_forms, auto allow) {
  const auto dr = xat_fm_collect_defs(raw_forms, int64_t{0}, AlMap{});
  if (al_is_null(al_head(dr))) {
    return al_tail(dr);
  } else if (al_len(al_tail(dr)) == int64_t{0}) {
    if (al_truthy(allow)) {
      return xat_fm_check_stale_allow(al_map_keys(allow), AlMap{});
    } else {
      return nullptr;
    }
  } else {
    return xat_fm_scan_forms(raw_forms, int64_t{0}, al_tail(dr), allow, AlMap{});
  }
}

/// Phase 0 static forward-macro ordering guard (strict, zero allowlist): every call to a `defmacro` must appear
/// after its `(defmacro ...)` definition so cold Stage-0 bootstrap never fails where warm Stage-2 passes.
[[nodiscard]] AlVal xat_phase0_forward_macro_guard(auto raw_forms) {
  return xat_fm_run_guard(raw_forms, nullptr);
}

/// Compiler-tree wrapper for `xat-phase0-forward-macro-guard`: strictly zero waivers (`nil` allowlist).
[[nodiscard]] AlVal xat_phase0_forward_macro_guard_compiler(auto raw_forms) {
  return xat_fm_run_guard(raw_forms, nullptr);
}

/// Self-check of the forward-macro ordering guard covering post-def use, forward use, lexical shadowing,
/// struct/match/named-let forms, quote/quasiquote data, duplicate defmacro (top & module), and stale allowlist.
[[nodiscard]] AlVal xat_phase0_forward_macro_selfcheck() {
  const auto ok_post = "(defmacro xa-m (x) x) (def xa-f (a) (xa-m a))";
  const auto bad_fwd = "(def xa-f (a) (xa-m a)) (defmacro xa-m (x) x)";
  const auto ok_shadow = "(def xa-f (xa-m) (xa-m 1)) (def xa-g (x) (let ((xa-m x)) (xa-m 1))) (def xa-h (x) (let* ((xa-m x)) (xa-m 1))) (def xa-k () (lambda (xa-m) (xa-m 1))) (defmacro xa-m (x) x)";
  const auto ok_forms = "(struct xa-s (xa-m i64)) (defstruct xa-s2 (xa-m i64)) (def xa-f (v) (match v ((Some xa-m) (xa-m 1)))) (def xa-g () (let xa-m ((n 0)) (if (= n 0) 0 (xa-m 0)))) (defmacro xa-m (x) x)";
  const auto ok_quote = "(def xa-f () (list '(xa-m 1) `(xa-m 2))) (defmacro xa-m (x) x)";
  const auto bad_unq = "(def xa-f () `(ok ,(xa-m 1))) (defmacro xa-m (x) x)";
  const auto bad_dup = "(defmacro xa-m (x) x) (defmacro xa-m (x) x)";
  const auto bad_mdup = "(module M (defmacro xa-m (x) x) (defmacro xa-m (y) y))";
  if (al_truthy(xat_phase0_forward_macro_guard(xa_std_parse_lisp(ok_post)))) {
    return "forward-macro self-check: valid post-defmacro use was rejected";
  } else if (al_is_null(xat_phase0_forward_macro_guard(xa_std_parse_lisp(bad_fwd)))) {
    return "forward-macro self-check: forward macro call before defmacro was not caught";
  } else if (al_truthy(xat_phase0_forward_macro_guard(xa_std_parse_lisp(ok_shadow)))) {
    return "forward-macro self-check: lexically shadowed macro name was falsely rejected";
  } else if (al_truthy(xat_phase0_forward_macro_guard(xa_std_parse_lisp(ok_forms)))) {
    return "forward-macro self-check: struct/match/named-let binding was falsely rejected";
  } else if (al_truthy(xat_phase0_forward_macro_guard(xa_std_parse_lisp(ok_quote)))) {
    return "forward-macro self-check: quoted/quasiquoted macro name was falsely rejected";
  } else if (al_is_null(xat_phase0_forward_macro_guard(xa_std_parse_lisp(bad_unq)))) {
    return "forward-macro self-check: unquoted forward macro call inside quasiquote was not caught";
  } else if (al_is_null(xat_phase0_forward_macro_guard(xa_std_parse_lisp(bad_dup)))) {
    return "forward-macro self-check: duplicate defmacro was not caught";
  } else if (al_is_null(xat_phase0_forward_macro_guard(xa_std_parse_lisp(bad_mdup)))) {
    return "forward-macro self-check: duplicate defmacro inside module was not caught";
  } else if (al_is_null(xat_fm_run_guard(xa_std_parse_lisp(ok_post), AlMap{{"xa-f:xa-m", true}}))) {
    return "forward-macro self-check: stale allowlist entry was not caught";
  } else {
    return nullptr;
  }
}

