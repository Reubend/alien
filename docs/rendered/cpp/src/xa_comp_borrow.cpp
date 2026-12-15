// [Alien pure view (cpp) | 130 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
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

[[nodiscard]] AlVal xa_bor_uniq_only_loop(auto pu, auto acc);
[[nodiscard]] AlVal xa_bor_exp_param_tys(auto ps, auto ctx, auto acc);
[[nodiscard]] AlVal xa_air_opt_loop_has_fbip_insts_p(auto ins, int64_t i, int64_t n);
[[nodiscard]] AlVal xa_air_ptw_root_insts_twin_p(auto insts, int64_t i, int64_t n, auto twins);
[[nodiscard]] AlVal xa_air_ptw_root_inst_kmap(auto insts, int64_t i, int64_t n, auto twins, auto prov_m, auto kmap);
[[nodiscard]] AlVal xa_air_ptw_root_xfer(auto insts, int64_t i, int64_t n, auto cold_ok, auto st, auto env, auto uses, auto valtbl, auto rw_p, int64_t nrt, auto acc);

/// True for the exact borrow head names (lowercased). Matching is by whole name, never by prefix, so `&rest`,
/// `&open` and other `&` markers are never mistaken for a borrow type.
[[nodiscard]] AlVal xa_bor_head_p(auto s) {
  return xa_str_in(
    s,
    "&vec",
    "&map",
    "&record",
    "&strbuf",
    "&i64-vec",
    "&f64-vec",
    "&f32-vec",
    "&i32-vec",
    "&u8-vec"
  );
}

/// True when a raw type expression is a borrow type: a bare borrow symbol (`&strbuf`) or an application headed by
/// one (`(&vec i64)`).
[[nodiscard]] AlVal xa_bor_type_p(auto typ) {
  if (al_truthy(xa_nt_ntb_p(typ))) {
    return true;
  } else if (al_is_sym(typ) && (!al_is_null(typ))) {
    return xa_bor_head_p(al_string_downcase(al_str(typ)));
  } else if (al_is_pair(typ) && al_is_sym(al_head(typ)) && (!al_is_null(al_head(typ)))) {
    return xa_bor_head_p(al_string_downcase(al_str(al_head(typ))));
  } else {
    return nullptr;
  }
}

/// Name of a borrow head with its leading `&` removed (`&vec` -> `vec`).
[[nodiscard]] AlVal xa_bor_tail(auto s) {
  const auto n = al_str(s);
  return al_sub(n, int64_t{1}, al_len(n));
}

/// The base type a borrow type erases to: `(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`, `(&record ...)` ->
/// `(record ...)`. Any other type is returned unchanged.
[[nodiscard]] AlVal xa_bor_erase(auto typ) {
  if (al_truthy(xa_nt_ntb_p(typ))) {
    return al_nth(int64_t{1}, typ);
  } else if (al_is_null(xa_bor_type_p(typ))) {
    return typ;
  } else if (al_is_pair(typ)) {
    return al_cons(al_sym(xa_bor_tail(al_head(typ))), al_tail(typ));
  } else {
    return al_sym(xa_bor_tail(typ));
  }
}

/// The `!` spelling of a borrow type, whose shape rules `xa-type-unique-base` already enforces.
[[nodiscard]] AlVal xa_bor_to_bang(auto typ) {
  if (al_is_pair(typ)) {
    return al_cons(al_sym(al_cat("!", xa_bor_tail(al_head(typ)))), al_tail(typ));
  } else {
    return al_sym(al_cat("!", xa_bor_tail(typ)));
  }
}

/// True when the `!` spelling of a borrow type is a well-formed unique type (the same arities `!` accepts), so
/// `xa-type-unique-base` on it cannot fail.
[[nodiscard]] AlVal xa_bor_valid_bang_p(auto bang) {
  if (al_is_pair(bang)) {
    return al_and(
      xa_asm_proper_list_p(bang),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto s = al_string_downcase(al_str(al_head(bang)));
          const auto base = al_sub(s, int64_t{1}, al_len(s));
          const auto argc = xa_list_len(al_tail(bang));
          if (al_equal(base, "record")) {
            return true;
          } else if (al_equal(base, "vec")) {
            return (al_equal(argc, int64_t{1}) ||
              (al_equal(argc, int64_t{2}) && (!al_is_null(xa_vecn_parse(bang)))));
          } else if (al_equal(base, "map")) {
            return al_equal(argc, int64_t{2});
          } else if (al_truthy(xa_vecn_packed_kind_p(base))) {
            return (al_equal(argc, int64_t{1}) && (!al_is_null(xa_vecn_parse(bang))));
          } else {
            return nullptr;
          }
        }();
      }
    );
  } else {
    const auto s = al_string_downcase(al_str(bang));
    return xa_type_fbip_base_p(al_sub(s, int64_t{1}, al_len(s)));
  }
}

/// Container base code of a borrow type (`"vec"`, `"map"`, `"strbuf"`, a packed kind), raising
/// `Type error: invalid borrow type <t>` for a malformed one.
[[nodiscard]] AlVal xa_bor_base(auto typ) {
  const auto bang = al_if(al_truthy(xa_nt_ntb_p(typ)), [&]() { return xa_bor_to_bang(al_nth(int64_t{2}, typ)); }, [&]() { return xa_bor_to_bang(typ); });
  if (al_truthy(xa_bor_valid_bang_p(bang))) {
    return xa_type_unique_base(bang);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: invalid borrow type ", al_str(typ))));
  }
}

/// Message for a borrow type outside the top level of a `def` parameter.
[[nodiscard]] AlVal xa_bor_pos_msg() {
  return "Type error: borrow annotation & is only allowed at the top level of a def parameter";
}

/// Rejects a borrow type in a non-parameter position (a return, binder, field or `&rest` type): returns `t`
/// when `typ` is not a borrow type.
[[nodiscard]] AlVal xa_bor_chk_not_here(auto typ) {
  if (al_truthy(xa_bor_type_p(typ))) {
    throw std::runtime_error(al_str(xa_bor_pos_msg()));
  } else {
    return true;
  }
}

/// Rejects a borrow type on a lambda or `bind` parameter.
[[nodiscard]] AlVal xa_bor_chk_lambda_param(auto typ) {
  if (al_truthy(xa_bor_type_p(typ))) {
    throw std::runtime_error(al_str("Type error: borrow annotation & is not supported in lambda/bind"));
  } else {
    return true;
  }
}

/// True for a borrow slot: `(bor . base)` in a uniqueness table or `(bor base fname)` in a checker environment.
[[nodiscard]] AlVal xa_bor_slot_p(auto x) {
  return (al_is_pair(x) && al_eq(al_head(x), al_sym("bor")));
}

/// Uniqueness-table slot for a borrow parameter of container base `base`.
[[nodiscard]] AlVal xa_bor_mk_slot(auto base) {
  return al_cons(al_sym("bor"), base);
}

/// Uniqueness-table slot of one parameter's raw type: a base string for `!`, `(bor . base)` for `&`, else nil.
[[nodiscard]] AlVal xa_bor_param_slot(auto rawt) {
  if (al_truthy(xa_type_is_unique_p(rawt))) {
    return xa_type_unique_base(rawt);
  } else if (al_truthy(xa_bor_type_p(rawt))) {
    return xa_bor_mk_slot(xa_bor_base(rawt));
  } else {
    return nullptr;
  }
}

/// 60-bit borrow mask of a uniqueness list: bit `i` set for a borrow slot at parameter index `i < 60`. A borrow at
/// index 60 or above is checked inside its unit but never published (a cross-unit caller then consumes, which is
/// sound).
[[nodiscard]] AlVal xa_bor_mask(auto pu, auto idx, auto acc) {
  if (al_is_null(pu) || (idx >= int64_t{60})) {
    return acc;
  } else if (al_truthy(xa_bor_slot_p(al_head(pu)))) {
    return xa_bor_mask(al_tail(pu), (idx + int64_t{1}), (acc | al_shl(int64_t{1}, idx)));
  } else {
    return xa_bor_mask(al_tail(pu), (idx + int64_t{1}), acc);
  }
}

/// Decodes a cross-unit borrow mask into a uniqueness list of arity `ar`, keeping every slot `pu0` already gives
/// and turning a set bit over a nil slot into `(bor . "!any")`.
[[nodiscard]] AlVal xa_bor_mask_merge(auto bmask, auto pu0, auto idx, auto ar, auto acc) {
  if (idx >= ar) {
    return al_reverse(acc);
  } else {
    const auto s0 = al_if(al_is_pair(pu0), [&]() { return al_head(pu0); }, [&]() { return nullptr; });
    const auto bit = ((idx < int64_t{60}) && (!(al_equal((bmask & al_shl(int64_t{1}, idx)), int64_t{0}))));
    const auto s1 = al_if((al_truthy(bit) && al_is_null(s0)), [&]() { return xa_bor_mk_slot("!any"); }, [&]() { return s0; });
    return xa_bor_mask_merge(
      bmask,
      al_if(al_is_pair(pu0), [&]() { return al_tail(pu0); }, [&]() { return nullptr; }),
      (idx + int64_t{1}),
      ar,
      al_cons(s1, acc)
    );
  }
}

/// Checker-environment form of a function's uniqueness list: every borrow slot `(bor . base)` becomes
/// `(bor base fname)` so later diagnostics can name the borrowing function.
[[nodiscard]] AlVal xa_bor_env_pu(auto pu, auto fname, auto acc) {
  if (al_is_null(pu)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(pu);
    return xa_bor_env_pu(
      al_tail(pu),
      fname,
      al_cons(al_if(al_truthy(xa_bor_slot_p(s)), [&]() { return al_list(al_sym("bor"), al_tail(s), fname); }, [&]() { return s; }), acc)
    );
  }
}

/// True for a `ubor` checker value (a borrowed container read outside a borrow position).
[[nodiscard]] AlVal xa_bor_val_p(auto v) {
  return (al_is_pair(v) && al_eq(al_head(v), al_sym("ubor")));
}

/// Raises the borrow-escape diagnostic for value `v` with `verb` (`be returned`, `be stored in vec` ...).
[[nodiscard]] AlVal xa_bor_err(auto v, auto verb) {
  throw std::runtime_error(al_str(al_cat("Borrow error: borrowed parameter ", al_cat(al_nth(int64_t{3}, v), al_cat(" of ", al_cat(al_nth(int64_t{4}, v), al_cat(" cannot ", verb)))))));
}

/// Raises the borrow-escape diagnostic for a borrowed environment entry slot `(bor base fname)` read as `nm`.
[[nodiscard]] AlVal xa_bor_err_slot(auto nm, auto slot, auto verb) {
  return xa_bor_err(
    al_list(
      al_sym("ubor"),
      al_nth(int64_t{1}, slot),
      int64_t{0},
      nm,
      al_nth(int64_t{2}, slot)
    ),
    verb
  );
}

/// Reads a borrowed variable: a read inside a closure body is a capture (checked first, so even a borrow position
/// inside a `lambda` is rejected); a borrow position yields `'shared`; anything else yields a `ubor` value.
[[nodiscard]] AlVal xa_bor_read(auto nm, auto slot, auto vuid, auto borrow_p, auto env) {
  if (vuid < xa_uq_env_lamfloor(env)) {
    return xa_bor_err_slot(nm, slot, "be captured by a closure");
  } else if (al_truthy(borrow_p)) {
    return al_sym("shared");
  } else {
    return al_list(al_sym("ubor"), al_nth(int64_t{1}, slot), vuid, nm, al_nth(int64_t{2}, slot));
  }
}

/// Environment slot 0 of a borrowed alias bound from `ubor` value `v`: the alias obeys the same rules.
[[nodiscard]] AlVal xa_bor_alias_slot(auto v) {
  return al_list(al_sym("bor"), al_nth(int64_t{1}, v), al_nth(int64_t{4}, v));
}

/// Binds every name of `pnames` as a borrowed alias with slot `slot` (an `mv-let` destructuring a borrowed value).
[[nodiscard]] AlVal xa_bor_bind_alias_list(auto pnames, auto vars, auto ld, auto ad, auto uid, auto slot) {
  if (al_is_null(pnames)) {
    return al_cons(vars, uid);
  } else {
    return xa_bor_bind_alias_list(
      al_tail(pnames),
      xa_avl_put(al_str(al_head(pnames)), al_list(slot, ld, ad, uid), vars),
      ld,
      ad,
      (uid + int64_t{1}),
      slot
    );
  }
}

/// Builtins that store an argument inside the container they build or update.
[[nodiscard]] AlVal xa_bor_store_ctor_p(auto fname) {
  return al_and(
    al_is_str(fname),
    [&]() -> AlVal {
      return xa_str_in(
        fname,
        "cons",
        "list",
        "list*",
        "vec",
        "map",
        "make-map",
        "pvec",
        "pvec-conj",
        "pvec-set",
        "append",
        "put",
        "map-put",
        "vec-set",
        "vec-set!",
        "vec-push",
        "vec-make",
        "__xa_par_vec",
        "make-vec",
        "hash-set",
        "send",
        "spawn",
        "atom",
        "reset!",
        "box",
        "set-box!"
      );
    }
  );
}

/// Decides a `ubor` value reaching a call argument of `fname` at 1-based index `i` with uniqueness slot `pt`:
/// a borrow slot re-lends (accepted, `t`); a result-position form (`return-val`, `values`, `catch-return`)
/// returns it; a constructor stores it; any other slot passes it to a non-borrowing parameter.
[[nodiscard]] AlVal xa_bor_call_arg(auto v, auto pt, auto i, auto fname) {
  if (al_truthy(xa_bor_slot_p(pt))) {
    return true;
  } else if (al_truthy(xa_str_in(
    al_if(al_is_str(fname), [&]() { return fname; }, [&]() { return ""; }),
    "return-val",
    "values",
    "catch-return"
  ))) {
    return xa_bor_err(v, "be returned");
  } else if (al_is_null(pt) && al_truthy(xa_bor_store_ctor_p(fname))) {
    return xa_bor_err(v, al_cat("be stored in ", fname));
  } else {
    return xa_bor_err(
      v,
      al_cat("be passed to non-borrowing parameter ", al_cat(al_str(i), al_cat(" of ", al_if(al_is_str(fname), [&]() { return fname; }, [&]() { return "funcall"; }))))
    );
  }
}

/// Collects `(vuid . name)` for every bare-symbol `!T` variable an argument list lends to a borrow slot of `pu`,
/// so the call's `chk-borrows` frame rejects a sibling argument that consumes or updates it.
[[nodiscard]] AlVal xa_bor_collect_lent(auto args, auto pu, auto env, auto acc) {
  if (al_is_null(args) || al_is_null(pu)) {
    return acc;
  } else {
    const auto a0 = al_head(args);
    if (al_truthy(xa_bor_slot_p(al_head(pu))) && al_is_sym(a0) && (!al_is_null(a0))) {
      const auto hit = xa_avl_get(al_str(a0), xa_uq_env_vars(env));
      if ((!al_is_null(hit)) && al_is_str(al_nth(int64_t{0}, al_tail(hit)))) {
        return xa_bor_collect_lent(
          al_tail(args),
          al_tail(pu),
          env,
          al_cons(al_cons(al_nth(int64_t{3}, al_tail(hit)), al_str(a0)), acc)
        );
      } else {
        return xa_bor_collect_lent(al_tail(args), al_tail(pu), env, acc);
      }
    } else {
      return xa_bor_collect_lent(al_tail(args), al_tail(pu), env, acc);
    }
  }
}

/// Binder name of the `let` / `let*` frame directly under a `uniq-cast` frame, for the unique-binder diagnostic.
[[nodiscard]] AlVal xa_bor_cast_binder(auto rem) {
  if (al_is_null(rem)) {
    return "?";
  } else {
    const auto fr = al_head(rem);
    if (al_eq(al_head(fr), al_sym("let-bnd")) || al_eq(al_head(fr), al_sym("letstar-bnd"))) {
      return al_str(xa_mac_bnd_var(al_nth(int64_t{1}, fr)));
    } else if (al_eq(al_head(fr), al_sym("par-branch"))) {
      return al_cat("par-let branch ", al_str(al_nth(int64_t{1}, fr)));
    } else {
      return "?";
    }
  }
}

/// Uniqueness-table update for the cross-unit borrow masks ` ?xb <name>` the linker seeded into `globs`: a callee
/// without a local entry in `utbl0` (no XIF1 stub) gets `(bor . "!any")` slots, merged with any ` ?xu` slots
/// `utbl` already holds for it, so a caller lends rather than consumes.
[[nodiscard]] AlVal xa_bor_build_ext(auto ks, auto globs, auto funs, auto utbl0, auto utbl) {
  if (al_is_null(ks)) {
    return utbl;
  } else {
    const auto k = al_head(ks);
    if (al_is_str(k) && (al_len(k) >= int64_t{6}) && al_string_eq_at(k, int64_t{0}, " ?xb ")) {
      const auto nm = al_sub(k, int64_t{5}, al_len(k));
      const auto vhit = xa_sb_get(k, globs);
      const auto bmask = al_if(al_is_null(vhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(vhit); });
      const auto fhit = xa_sb_get(nm, funs);
      if (al_is_int(bmask) &&
        (bmask > int64_t{0}) &&
        (!al_is_null(fhit)) &&
        al_is_null(xa_sb_has_p(nm, utbl0)) &&
        (al_nth(int64_t{1}, al_tail(fhit)) > int64_t{0})) {
        const auto old = xa_sb_get_val(nm, utbl);
        const auto pu0 = al_if(al_is_pair(old), [&]() { return al_head(old); }, [&]() { return nullptr; });
        const auto pu = xa_bor_mask_merge(bmask, pu0, int64_t{0}, al_nth(int64_t{1}, al_tail(fhit)), nullptr);
        const auto ut1 = xa_sb_put(
          " ?has_uniq",
          true,
          xa_sb_put(
            nm,
            al_cons(pu, al_if(al_is_pair(old), [&]() { return al_tail(old); }, [&]() { return nullptr; })),
            utbl
          )
        );
        return xa_bor_build_ext(al_tail(ks), globs, funs, utbl0, ut1);
      } else {
        return xa_bor_build_ext(al_tail(ks), globs, funs, utbl0, utbl);
      }
    } else {
      return xa_bor_build_ext(al_tail(ks), globs, funs, utbl0, utbl);
    }
  }
}

/// Value of a `drop-shared` frame tagged `tag`: a `ubor` value assigned by `__xa_setq` escapes (`be stored by
/// assignment`), one that is the value arm of `and` / `or` stays borrowed for the enclosing join, and every other
/// dropped value is `'shared`.
[[nodiscard]] AlVal xa_bor_drop(auto val, auto tag) {
  if (al_is_null(xa_bor_val_p(val))) {
    return al_sym("shared");
  } else if (al_eq(tag, al_sym("setq"))) {
    return xa_bor_err(val, "be stored by assignment");
  } else if (al_eq(tag, al_sym("andor"))) {
    return val;
  } else {
    return al_sym("shared");
  }
}

/// Value a body-less `cond` clause contributes: its test value when that is borrowed (the clause returns it), else
/// `'shared`.
[[nodiscard]] AlVal xa_bor_tv(auto val) {
  if (al_truthy(xa_bor_val_p(val))) {
    return val;
  } else {
    return al_sym("shared");
  }
}

/// Explicit-stack scan: true when any symbol inside a type tree is a borrow head, for positions such as trait method
/// signatures where a borrow may appear at no depth.
[[nodiscard]] AlVal xa_bor_tree_has_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    if (al_is_sym(x) && (!al_is_null(x))) {
      if (al_truthy(xa_bor_head_p(al_string_downcase(al_str(x))))) {
        return true;
      } else {
        return xa_bor_tree_has_loop(al_tail(stk));
      }
    } else if (al_is_pair(x)) {
      return xa_bor_tree_has_loop(al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))));
    } else {
      return xa_bor_tree_has_loop(al_tail(stk));
    }
  }
}

/// Rejects a borrow type anywhere in a trait method's parameter or return types.
[[nodiscard]] AlVal xa_bor_chk_trait_sig(auto ps, auto ret, auto mdisp, auto tdisp) {
  if (al_truthy(xa_bor_tree_has_loop(al_list(ps, ret)))) {
    throw std::runtime_error(al_str(al_cat("Trait error: borrow annotation & is not supported in the signature of method ", al_cat(mdisp, al_cat(" of trait ", tdisp)))));
  } else {
    return true;
  }
}

/// Rejects a user type name beginning with `&` (borrow heads are reserved spellings).
[[nodiscard]] AlVal xa_bor_chk_type_name(auto nm) {
  if (al_is_str(nm) && (al_len(nm) > int64_t{0}) && al_equal(al_at_c<0>(nm), int64_t{38})) {
    throw std::runtime_error(al_str("Struct error: type names may not begin with &"));
  } else {
    return true;
  }
}

/// The `!T` part of a uniqueness list: borrow slots become nil, and a list with no `!T` slot left becomes nil, for
/// consumers (contract pre-state copies) that only track owned parameters.
[[nodiscard]] AlVal xa_bor_uniq_only(auto pu) {
  if (al_is_null(xa_uq_any_nonnull_p(pu))) {
    return nullptr;
  } else {
    return xa_bor_uniq_only_loop(pu, nullptr);
  }
}

/// Worker of `xa-bor-uniq-only`.
[[nodiscard]] AlVal xa_bor_uniq_only_loop(auto pu, auto acc) {
  if (al_is_null(pu)) {
    return al_reverse(acc);
  } else {
    return xa_bor_uniq_only_loop(
      al_tail(pu),
      al_cons(al_if(al_is_str(al_head(pu)), [&]() { return al_head(pu); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// `(name . bmask)` pairs of every public function `names` whose uniqueness slots carry a borrow (`UNIQ_BORROW`).
[[nodiscard]] AlVal xa_bor_collect_bexp(auto names, auto utbl, auto acc) {
  if (al_is_null(names) || al_is_null(utbl)) {
    return acc;
  } else {
    const auto fname = al_head(names);
    const auto uhit = [&]() -> AlVal {
      const auto h1 = xa_sb_get(fname, utbl);
      if (al_is_null(h1)) {
        return xa_sb_get(al_string_downcase(fname), utbl);
      } else {
        return h1;
      }
    }();
    const auto bm = al_if((al_is_null(uhit) || al_is_null(al_tail(uhit))), [&]() { return int64_t{0}; }, [&]() { return xa_bor_mask(al_head(al_tail(uhit)), int64_t{0}, int64_t{0}); });
    return xa_bor_collect_bexp(
      al_tail(names),
      utbl,
      al_if((bm > int64_t{0}), [&]() { return al_cons(al_cons(al_string_downcase(fname), bm), acc); }, [&]() { return acc; })
    );
  }
}

/// `(name . bmask)` pairs of the ` ?xb <name>` extern borrow masks this unit's callers were checked against
/// (`UNIQ_BORROW_CHECKED`).
[[nodiscard]] AlVal xa_bor_collect_bchk(auto ks, auto globs, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    if (al_is_str(k) && (al_len(k) >= int64_t{6}) && al_string_eq_at(k, int64_t{0}, " ?xb ")) {
      const auto vhit = xa_sb_get(k, globs);
      const auto bm = al_if(al_is_null(vhit), [&]() { return int64_t{0}; }, [&]() { return al_tail(vhit); });
      return xa_bor_collect_bchk(
        al_tail(ks),
        globs,
        al_if((al_is_int(bm) && (bm > int64_t{0})), [&]() { return al_cons(al_cons(al_sub(k, int64_t{5}, al_len(k)), bm), acc); }, [&]() { return acc; })
      );
    } else {
      return xa_bor_collect_bchk(al_tail(ks), globs, acc);
    }
  }
}

/// Checked borrow pairs of a module (empty without globals).
[[nodiscard]] AlVal xa_bor_mod_bchk(auto mod) {
  const auto globs = xa_cmod_xcmglobs(mod);
  if (al_is_null(globs)) {
    return nullptr;
  } else {
    return xa_bor_collect_bchk(al_map_keys(globs), globs, nullptr);
  }
}

/// Prepends one `<tag> <name> <mask>` XAO1 line per pair (sorted by name) onto `acc`.
[[nodiscard]] AlVal xa_bor_emit_lines(auto tag, auto pairs, auto acc) {
  if (al_is_null(pairs)) {
    return acc;
  } else {
    const auto p = al_head(pairs);
    return xa_bor_emit_lines(
      tag,
      al_tail(pairs),
      al_cons(xa_cat5(tag, xa_xao_esc(al_head(p)), " ", al_str(al_tail(p)), "\n"), acc)
    );
  }
}

/// XAO1 borrow lines of a unit: `UNIQ_BORROW` for public borrowing functions, `UNIQ_BORROW_CHECKED` for checked
/// externs, each only for a non-zero mask (a borrow-free unit's XAO1 text is unchanged).
[[nodiscard]] AlVal xa_bor_fmt_xao(auto pubs, auto mod, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_bor_emit_lines(
    "UNIQ_BORROW ",
    xa_xao_sort_pairs(xa_bor_collect_bexp(pubs, xa_cmod_utbl(mod), nullptr), nullptr),
    _x_th_1
  );
  return xa_bor_emit_lines(
    "UNIQ_BORROW_CHECKED ",
    xa_xao_sort_pairs(xa_bor_mod_bchk(mod), nullptr),
    _x_th_2
  );
}

/// Records an imported sibling's published borrow mask under ` ?xb <name>` (from its XIF1 stub), so this unit's
/// `UNIQ_BORROW_CHECKED` names every borrow its callers relied on. A `&` at index 60 or above has no bit: the stub's
/// slot is dropped to an ordinary parameter by `xa-bor-cap60`.
[[nodiscard]] AlVal xa_bor_record_xb(auto name, auto pu, auto mod) {
  const auto bm = xa_bor_mask(pu, int64_t{0}, int64_t{0});
  if (bm > int64_t{0}) {
    return xa_cmod_upd(
      mod,
      al_sym(":globs"),
      xa_sb_put(al_cat(" ?xb ", al_string_downcase(name)), bm, xa_cmod_xcmglobs(mod))
    );
  } else {
    return mod;
  }
}

/// A cross-unit uniqueness list with every borrow slot at index 60 or above turned into an ordinary parameter: such a
/// borrow is never published, so a caller in another unit must consume rather than lend (sound, only less precise).
[[nodiscard]] AlVal xa_bor_cap60(auto pu, auto idx, auto acc) {
  if (al_is_null(pu)) {
    return al_reverse(acc);
  } else {
    return xa_bor_cap60(
      al_tail(pu),
      (idx + int64_t{1}),
      al_cons(al_if(((idx >= int64_t{60}) && al_truthy(xa_bor_slot_p(al_head(pu)))), [&]() { return nullptr; }, [&]() { return al_head(pu); }), acc)
    );
  }
}

/// Alias-expanded twin of `xa-bor-chk-trait-sig` over a parsed trait method record `(mlow mdisp params ret ...)`
/// (`params` as `(name . type)` pairs): Pass A runs before alias expansion, so a `(type BV (&vec i64))` alias in a
/// method signature is expanded through the trait context's alias table before the borrow ban is applied.
[[nodiscard]] AlVal xa_bor_chk_trait_rec(auto rec, auto tdisp, auto ctx) {
  return xa_bor_chk_trait_sig(
    xa_bor_exp_param_tys(al_nth(int64_t{2}, rec), ctx, nullptr),
    xa_tr_exp_ty(al_nth(int64_t{3}, rec), nullptr, ctx),
    al_nth(int64_t{1}, rec),
    tdisp
  );
}

/// Alias-expanded types of `(name . type)` parameter pairs.
[[nodiscard]] AlVal xa_bor_exp_param_tys(auto ps, auto ctx, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xa_bor_exp_param_tys(
      al_tail(ps),
      ctx,
      al_if(al_is_pair(p), [&]() { return al_cons(xa_tr_exp_ty(al_tail(p), nullptr, ctx), acc); }, [&]() { return acc; })
    );
  }
}

/// 60-bit borrow mask of `fname` in uniqueness table `ut` (0 when `ut` is nil or `fname` has no `&` parameters).
[[nodiscard]] AlVal xa_bor_utbl_bmask(auto fname, auto ut) {
  if (al_is_null(ut)) {
    return int64_t{0};
  } else {
    const auto uhit = xa_uq_utbl_get(fname, ut);
    if (al_is_pair(uhit) && al_is_pair(al_tail(uhit)) && al_is_pair(al_head(al_tail(uhit)))) {
      return xa_bor_mask(al_head(al_tail(uhit)), int64_t{0}, int64_t{0});
    } else {
      return int64_t{0};
    }
  }
}

/// Returns `cmod` with cross-unit ` ?xu`/` ?xb` masks merged into its uniqueness table (a no-op when absent).
[[nodiscard]] AlVal xa_bor_cmod_with_ext(auto cmod) {
  const auto ut0 = xa_cmod_utbl(cmod);
  const auto ut1 = xa_uq_build_tbl(xa_cmod_xcmfuns(cmod), ut0, xa_cmod_xcmglobs(cmod));
  if (al_eq(ut1, ut0)) {
    return cmod;
  } else {
    return xa_cmod_set_utbl(cmod, ut1);
  }
}

/// True when `th` is a zero-arg compiler-generated `par-let` thunk `(lambda () body)`.
[[nodiscard]] AlVal xa_borp_thunk_p(auto th) {
  return (al_is_pair(th) &&
    al_is_sym(al_head(th)) &&
    al_equal(al_str(al_head(th)), "lambda") &&
    al_is_pair(al_tail(th)) &&
    al_is_null(al_nth(int64_t{1}, th)) &&
    al_is_pair(al_tail(al_tail(th))) &&
    al_is_null(al_tail(al_tail(al_tail(th)))));
}

/// True when every element of `ths` is a `(lambda () body)` thunk.
[[nodiscard]] AlVal xa_borp_thunks_p(auto ths) {
  if (al_is_null(ths)) {
    return true;
  } else if (al_is_null(al_is_pair(ths))) {
    return nullptr;
  } else if (al_truthy(xa_borp_thunk_p(al_head(ths)))) {
    return xa_borp_thunks_p(al_tail(ths));
  } else {
    return nullptr;
  }
}

/// True when `args` of `__xa_par_run` is the compiler-generated shape `((__xa_par_vec (lambda () body) ...))`.
[[nodiscard]] AlVal xa_borp_shape_p(auto args) {
  return al_and(
    al_is_pair(args),
    [&]() -> AlVal {
      return al_and(
        al_is_null(al_tail(args)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto v = al_head(args);
            return al_and(
              al_is_pair(v),
              [&]() -> AlVal {
                return al_and(
                  al_is_sym(al_head(v)),
                  [&]() -> AlVal {
                    return al_and(
                      al_equal(al_str(al_head(v)), "__xa_par_vec"),
                      [&]() -> AlVal {
                        return al_and(al_is_pair(al_tail(v)), [&]() -> AlVal { return xa_borp_thunks_p(al_tail(v)); });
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

/// True when `kstk` contains an enclosing `par-branch` frame (lexically nested `par-let`).
[[nodiscard]] AlVal xa_borp_in_branch_p(auto kstk) {
  if (al_is_null(kstk)) {
    return nullptr;
  } else if (al_is_pair(al_head(kstk)) && al_eq(al_head(al_head(kstk)), al_sym("par-branch"))) {
    return true;
  } else {
    return xa_borp_in_branch_p(al_tail(kstk));
  }
}

/// Raises one of the exact Pillar B diagnostics (B1, B2, B3) for a branch index.
[[nodiscard]] AlVal xa_borp_err(auto kind, auto ctx, auto vnm) {
  throw std::runtime_error(al_str([&]() -> AlVal {
  if (al_eq(kind, al_sym("b1"))) {
    return al_cat("Borrow error: par-let branch ", al_cat(al_str(ctx), al_cat(" cannot return the borrowed variable ", vnm)));
  } else if (al_eq(kind, al_sym("b2"))) {
    return al_cat("Borrow error: par-let branch ", al_cat(al_str(ctx), al_cat(" cannot consume or update the outer unique variable ", al_cat(vnm, "; par-let branches may only read it"))));
  } else {
    return al_cat("Borrow error: par-let branch ", al_cat(al_str(ctx), al_cat(" cannot assign the outer variable ", vnm)));
  }
}()));
}

/// Enters a compiler-generated `par-let` under the outer lambda floor, or falls back to closure capture when lexically nested.
[[nodiscard]] AlVal xa_borp_eval(auto args, auto env, auto dead, auto uid, auto kstk, auto state) {
  if (al_truthy(xa_borp_in_branch_p(kstk))) {
    return xa_uq_eval_fn_args(
      args,
      int64_t{0},
      nullptr,
      "__xa_par_run",
      env,
      dead,
      uid,
      al_cons(al_list(al_sym("ret-shared")), kstk),
      state
    );
  } else {
    const auto bodies = xa_mpat_field_subs(al_tail(al_head(args)), nullptr);
    return xa_uq_eval(
      al_head(bodies),
      nullptr,
      env,
      dead,
      uid,
      al_cons(al_list(al_sym("par-branch"), int64_t{1}, al_tail(bodies), dead, uid, env), kstk),
      state
    );
  }
}

/// Rejects a `par-let` branch result that is a borrowed `ubor` or an outer `!T` owner (`vuid < floor`) with B1.
[[nodiscard]] AlVal xa_borp_chk_result(auto i, auto val, auto floor) {
  if (al_truthy(xa_bor_val_p(val))) {
    return xa_borp_err(al_sym("b1"), i, al_nth(int64_t{3}, val));
  } else if (al_is_pair(val) &&
    al_eq(al_head(val), al_sym("uvar")) &&
    (al_nth(int64_t{2}, val) < floor)) {
    return xa_borp_err(al_sym("b1"), i, al_nth(int64_t{3}, val));
  } else {
    return true;
  }
}

/// Finds the outer variable name bound to `target-uid` in `vars` (or `"?"` if absent).
[[nodiscard]] AlVal xa_borp_uid_name(auto ks, auto vars, auto target_uid) {
  if (al_is_null(ks)) {
    return "?";
  } else {
    const auto k = al_head(ks);
    const auto ent = al_get(vars, k);
    if (al_is_pair(ent) && al_equal(al_nth(int64_t{3}, ent), target_uid)) {
      return k;
    } else {
      return xa_borp_uid_name(al_tail(ks), vars, target_uid);
    }
  }
}

/// Rejects any outer unique variable (`uid < floor` live before `par-let`) consumed inside branch `i` with B2.
[[nodiscard]] AlVal xa_borp_outer_dead(auto i, auto us, auto stop, auto pre_dead, auto floor, auto env, auto found) {
  if (al_is_null(us) || al_eq(us, stop)) {
    if (al_is_null(found)) {
      return true;
    } else {
      const auto vars = xa_uq_env_vars(env);
      return xa_borp_err(
        al_sym("b2"),
        i,
        xa_borp_uid_name(
          al_if(al_is_null(vars), [&]() { return nullptr; }, [&]() { return al_map_keys(vars); }),
          vars,
          found
        )
      );
    }
  } else {
    const auto u = al_head(us);
    const auto hit = ((u < floor) && al_is_null(xa_uq_dead_has_p(u, pre_dead)));
    return xa_borp_outer_dead(
      i,
      al_tail(us),
      stop,
      pre_dead,
      floor,
      env,
      al_if(al_truthy(hit), [&]() { return u; }, [&]() { return found; })
    );
  }
}

/// Continuation for a `par-branch` frame: enforces B1/B2 on branch `i`, then advances to the next branch or exits with `'shared`.
[[nodiscard]] AlVal xa_borp_cont(auto fr, auto val, auto dead, auto uid, auto rem, auto state) {
  const auto i = al_nth(int64_t{1}, fr);
  const auto bodies = al_nth(int64_t{2}, fr);
  const auto pre_dead = al_nth(int64_t{3}, fr);
  const auto floor = al_nth(int64_t{4}, fr);
  const auto env = al_nth(int64_t{5}, fr);
  [[maybe_unused]] const auto _rchk = xa_borp_chk_result(i, val, floor);
  [[maybe_unused]] const auto _dchk = xa_borp_outer_dead(i, al_tail(dead), al_tail(pre_dead), pre_dead, floor, env, nullptr);
  if (al_is_null(bodies)) {
    return xa_uq_cont(al_sym("shared"), pre_dead, uid, rem, state);
  } else {
    return xa_uq_eval(
      al_head(bodies),
      nullptr,
      env,
      pre_dead,
      uid,
      al_cons(al_list(al_sym("par-branch"), (i + int64_t{1}), al_tail(bodies), pre_dead, uid, env), rem),
      state
    );
  }
}

/// Rejects `__xa_setq` of a global (`hit` nil) or outer local (`vuid < floor`) inside any enclosing `par-branch` with B3.
[[nodiscard]] AlVal xa_borp_chk_setq(auto vn, auto hit, auto kstk) {
  if (al_is_null(kstk)) {
    return true;
  } else if (al_is_pair(al_head(kstk)) && al_eq(al_head(al_head(kstk)), al_sym("par-branch"))) {
    const auto fr = al_head(kstk);
    const auto i = al_nth(int64_t{1}, fr);
    const auto floor = al_nth(int64_t{4}, fr);
    if (al_is_null(hit) || (al_nth(int64_t{3}, al_tail(hit)) < floor)) {
      return xa_borp_err(al_sym("b3"), i, vn);
    } else {
      return xa_borp_chk_setq(vn, hit, al_tail(kstk));
    }
  } else {
    return xa_borp_chk_setq(vn, hit, al_tail(kstk));
  }
}

/// True when `sk` holds at least one valid PTW container kind (single kind symbol or non-empty `pidx -> kind` map).
[[nodiscard]] AlVal xa_air_ptw_sk_nonempty_p(auto sk) {
  if (al_is_null(sk)) {
    return nullptr;
  } else if (al_is_sym(sk)) {
    return xa_air_ptw_kind_ok_p(sk);
  } else if (al_is_map(sk)) {
    return (al_len(sk) > int64_t{0});
  } else {
    return nullptr;
  }
}

/// Uniform kind symbol when every entry in `kmap` shares one kind, else nil (heterogeneous `'mix` or empty).
// local
[[nodiscard]] AlVal xa_air_ptw_kmap_uniform(auto ks, auto kmap, auto cur) {
  if (al_is_null(ks)) {
    return cur;
  } else {
    const auto k = al_get(kmap, al_head(ks));
    if (al_is_null(k)) {
      return nullptr;
    } else if (al_is_null(cur)) {
      return xa_air_ptw_kmap_uniform(al_tail(ks), kmap, k);
    } else if (al_eq(k, cur)) {
      return xa_air_ptw_kmap_uniform(al_tail(ks), kmap, cur);
    } else {
      return nullptr;
    }
  }
}

/// Return the single uniform kind symbol of `sk` (for GFP return-kind seeding), or nil for heterogeneous `'mix` maps.
[[nodiscard]] AlVal xa_air_ptw_sk_uniform(auto sk) {
  if (al_is_null(sk)) {
    return nullptr;
  } else if (al_is_sym(sk)) {
    if (al_truthy(xa_air_ptw_kind_ok_p(sk))) {
      return sk;
    } else {
      return nullptr;
    }
  } else if (al_is_map(sk)) {
    return xa_air_ptw_kmap_uniform(al_map_keys(sk), sk, nullptr);
  } else {
    return nullptr;
  }
}

/// True when at least two entries of `plist` require the same container kind `want-k` (requiring disjoint provenance roots).
[[nodiscard]] AlVal xa_air_ptw_kind_dup_p(auto plist, auto sk, auto want_k, auto seen) {
  if (al_is_null(plist)) {
    return nullptr;
  } else if (al_eq(xa_air_ptw_param_kind(sk, al_head(al_head(plist))), want_k)) {
    if (al_truthy(seen)) {
      return true;
    } else {
      return xa_air_ptw_kind_dup_p(al_tail(plist), sk, want_k, true);
    }
  } else {
    return xa_air_ptw_kind_dup_p(al_tail(plist), sk, want_k, seen);
  }
}

/// Seed entry provenance state `pnm -> ('any . pidx)` for local demand-driven writable-param discovery.
// local
[[nodiscard]] AlVal xa_air_ptw_seed_prov(auto vps, auto acc) {
  if (al_is_null(vps)) {
    return acc;
  } else {
    const auto p = al_head(vps);
    return xa_air_ptw_seed_prov(
      al_tail(vps),
      al_put(acc, al_tail(p), al_cons(al_sym("any"), al_head(p)))
    );
  }
}

/// Transfer one block's instructions for local provenance discovery (propagates entry param index across copies and FBIP sets).
// local
[[nodiscard]] AlVal xa_air_ptw_prov_xfer(auto insts, auto i, auto n, auto st) {
  if (i >= n) {
    return st;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dst = xa_air_pwf_dst(ins);
    if (al_equal(op, "l.copy") || al_equal(op, "h.refine")) {
      const auto v = al_if(al_is_pair(args), [&]() { return xa_air_pwf_var(al_head(args)); }, [&]() { return nullptr; });
      const auto vk = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
      const auto st1 = [&]() -> AlVal {
        if (al_is_null(dst)) {
          return st;
        } else if (al_is_null(vk)) {
          return xa_air_pwf_kill(st, dst);
        } else {
          return al_put(st, dst, vk);
        }
      }();
      return xa_air_ptw_prov_xfer(insts, al_fx_add(i, int64_t{1}), n, st1);
    } else if (al_equal(op, "l.select") && (xa_list_len(args) == int64_t{3}) && (!al_is_null(dst))) {
      const auto va = xa_air_pwf_var(al_nth(int64_t{1}, args));
      const auto vb = xa_air_pwf_var(al_nth(int64_t{2}, args));
      const auto mv = al_if((al_is_null(va) || al_is_null(vb)), [&]() { return nullptr; }, [&]() { return xa_air_ptw_meet_val(al_get(st, va), al_get(st, vb)); });
      const auto st1 = al_if(al_is_null(mv), [&]() { return xa_air_pwf_kill(st, dst); }, [&]() { return al_put(st, dst, mv); });
      return xa_air_ptw_prov_xfer(insts, al_fx_add(i, int64_t{1}), n, st1);
    } else if (al_equal(op, "call.rt") && al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args)))) {
      const auto v = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_pwf_var(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
      const auto ve = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
      const auto st1 = al_if(((!al_is_null(ve)) && (!al_is_null(dst))), [&]() { return al_put(st, dst, ve); }, [&]() { return xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st); });
      return xa_air_ptw_prov_xfer(insts, al_fx_add(i, int64_t{1}), n, st1);
    } else {
      return xa_air_ptw_prov_xfer(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st)
      );
    }
  }
}

/// Single RPO pass for local entry-parameter provenance discovery.
// local
[[nodiscard]] AlVal xa_air_ptw_prov_pass(auto rpo, auto blocks, auto preds, auto deadf, auto exits, auto entry_st, auto strict_p) {
  if (al_is_null(rpo)) {
    return exits;
  } else {
    const auto b = al_head(rpo);
    if (al_has(deadf, b)) {
      return xa_air_ptw_prov_pass(al_tail(rpo), blocks, preds, deadf, exits, entry_st, strict_p);
    } else {
      const auto blk = al_vec_ref(blocks, b);
      const auto es = al_get(preds, b);
      const auto bps = xa_air_blk_params(blk);
      const auto st0 = [&]() -> AlVal {
        if ((b == int64_t{0}) && al_is_null(es)) {
          return entry_st;
        } else if (b == int64_t{0}) {
          return al_tail(xa_air_ptw_join_edges(es, exits, bps, entry_st, AlMap{}, nullptr, strict_p, deadf));
        } else {
          const auto jr = xa_air_ptw_join_edges(es, exits, bps, AlMap{}, AlMap{}, true, strict_p, deadf);
          return xa_air_r2m_merge_map(
            al_map_keys(al_tail(jr)),
            al_tail(jr),
            xa_air_ptw_kill_params(bps, al_head(jr))
          );
        }
      }();
      const auto insts = xa_air_blk_insts(blk);
      const auto st1 = xa_air_ptw_prov_xfer(insts, int64_t{0}, xa_air_v_ninsts(insts), st0);
      return xa_air_ptw_prov_pass(
        al_tail(rpo),
        blocks,
        preds,
        deadf,
        al_put(exits, b, st1),
        entry_st,
        strict_p
      );
    }
  }
}

/// Bounded fixpoint for local entry-parameter provenance discovery.
// local
[[nodiscard]] AlVal xa_air_ptw_prov_fp(auto rpo, auto blocks, auto preds, auto deadf, auto est, auto exits, auto prev, auto rounds) {
  if (rounds <= int64_t{0}) {
    return nullptr;
  } else {
    const auto nex = xa_air_ptw_prov_pass(rpo, blocks, preds, deadf, exits, est, (!al_is_null(prev)));
    if ((!al_is_null(prev)) && al_equal(nex, prev)) {
      return nex;
    } else {
      return xa_air_ptw_prov_fp(
        rpo,
        blocks,
        preds,
        deadf,
        est,
        nex,
        nex,
        al_fx_sub(rounds, int64_t{1})
      );
    }
  }
}

/// Flatten per-block provenance exits `ex` into a `var -> pidx` map for caller-to-callee argument resolution.
// local
[[nodiscard]] AlVal xa_air_ptw_flat_st(auto ks, auto st, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto r = xa_air_ptw_vroot(al_get(st, k));
    return xa_air_ptw_flat_st(
      al_tail(ks),
      st,
      al_if(al_is_int(r), [&]() { return al_put(acc, k, r); }, [&]() { return acc; })
    );
  }
}

/// Collect `var -> pidx` across all converged blocks in `ex` (seeded with direct entry params `vps`).
// local
[[nodiscard]] AlVal xa_air_ptw_flat_exits(auto bs, auto ex, auto acc) {
  if (al_is_null(bs)) {
    return acc;
  } else {
    const auto st = al_get(ex, al_head(bs));
    return xa_air_ptw_flat_exits(
      al_tail(bs),
      ex,
      al_if(al_is_null(st), [&]() { return acc; }, [&]() { return xa_air_ptw_flat_st(al_map_keys(st), st, acc); })
    );
  }
}

/// Map each local setter site's container root to its required kind in `kmap`; returns `(kmap . unmatched-p)` or `'conflict`.
// local
[[nodiscard]] AlVal xa_air_ptw_sites_kmap(auto sites, auto ex, auto kmap, auto unm) {
  if (al_is_null(sites)) {
    return al_cons(kmap, unm);
  } else {
    const auto s = al_head(sites);
    const auto st = al_get(ex, al_nth(int64_t{0}, s));
    const auto ve = al_if(al_is_null(st), [&]() { return nullptr; }, [&]() { return al_get(st, al_nth(int64_t{4}, s)); });
    const auto pidx = xa_air_ptw_vroot(ve);
    const auto sk = al_nth(int64_t{5}, s);
    if (!al_is_int(pidx)) {
      return xa_air_ptw_sites_kmap(al_tail(sites), ex, kmap, true);
    } else {
      const auto old = al_get(kmap, pidx);
      if ((!al_is_null(old)) && (!(al_eq(old, sk)))) {
        return al_sym("conflict");
      } else if (al_is_null(old) && (al_len(kmap) >= int64_t{4})) {
        return al_sym("conflict");
      } else {
        return xa_air_ptw_sites_kmap(al_tail(sites), ex, al_put(kmap, pidx, sk), unm);
      }
    }
  }
}

/// Take at most `n` entries from list `xs` in order.
// local
[[nodiscard]] AlVal xa_air_ptw_take_n(auto xs, int64_t n, auto acc) {
  if (al_is_null(xs) || (n <= int64_t{0})) {
    return al_reverse(acc);
  } else {
    return xa_air_ptw_take_n(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Build a uniform `pidx -> sk` map for every `(pidx . _)` in `plist`.
// local
[[nodiscard]] AlVal xa_air_ptw_uniform_kmap(auto plist, auto sk, auto acc) {
  if (al_is_null(plist)) {
    return acc;
  } else {
    return xa_air_ptw_uniform_kmap(al_tail(plist), sk, al_put(acc, al_head(al_head(plist)), sk));
  }
}

/// Try uniform-kind prefixes of `vps` of lengths `k..4` in ascending order so unannotated non-container tail params stay out.
// local
[[nodiscard]] AlVal xa_air_ptw_try_uniform_prefix(auto k, auto rpo, auto blocks, auto preds, auto deadf, auto sites, auto vps, auto sk0) {
  if (k > int64_t{4}) {
    return nullptr;
  } else {
    const auto vk = xa_air_ptw_take_n(vps, al_narrow<int64_t>(k), nullptr);
    if (al_truthy(xa_air_ptw_local_sites_ok_p(rpo, blocks, preds, deadf, sites, vk, sk0))) {
      return al_list(vk, xa_air_ptw_uniform_kmap(vk, sk0, AlMap{}));
    } else if (xa_list_len(vk) < k) {
      return nullptr;
    } else {
      return xa_air_ptw_try_uniform_prefix(
        al_fx_add(k, int64_t{1}),
        rpo,
        blocks,
        preds,
        deadf,
        sites,
        vps,
        sk0
      );
    }
  }
}

/// Discover exact `(plist kmap prov-m)` for one PTW candidate (supports `'mix` kinds and up to 4 writable params), or nil.
/// Uses forward RPO pass `ex1` to seed `prov-m` (and callee-rejoined loop-param sites) so back-edges fed by callee twin
/// returns do not erase entry-param provenance before `prop-kinds`; `xa-air-ptw-verify-fp` enforces full strict soundness.
[[nodiscard]] AlVal xa_air_ptw_infer_local(auto rpo, auto blocks, auto preds, auto deadf, auto sites, auto vps, auto callees) {
  const auto est = xa_air_ptw_seed_prov(vps, AlMap{});
  const auto ex1 = xa_air_ptw_prov_pass(rpo, blocks, preds, deadf, AlMap{}, est, nullptr);
  const auto ex = xa_air_ptw_prov_fp(rpo, blocks, preds, deadf, est, ex1, ex1, int64_t{7});
  const auto pm0 = xa_air_ptw_flat_st(al_map_keys(est), est, AlMap{});
  const auto pm1 = xa_air_ptw_flat_exits(al_map_keys(ex1), ex1, pm0);
  const auto prov_m = al_if(al_is_null(ex), [&]() { return pm1; }, [&]() { return xa_air_ptw_flat_exits(al_map_keys(ex), ex, pm1); });
  if (al_is_null(sites)) {
    return al_list(nullptr, AlMap{}, prov_m);
  } else if (al_is_null(ex)) {
    return nullptr;
  } else {
    const auto kr0 = xa_air_ptw_sites_kmap(sites, ex, AlMap{}, nullptr);
    const auto kr = al_if((al_is_pair(kr0) && al_truthy(al_tail(kr0)) && al_is_pair(callees)), [&]() { return xa_air_ptw_sites_kmap(sites, ex1, AlMap{}, nullptr); }, [&]() { return kr0; });
    if (al_eq(kr, al_sym("conflict"))) {
      return nullptr;
    } else if (!al_truthy(al_tail(kr))) {
      const auto km = al_head(kr);
      if (al_len(km) == int64_t{0}) {
        return nullptr;
      } else {
        return al_list(xa_air_ptw_filter_vps(vps, km, nullptr), km, prov_m);
      }
    } else if (al_is_pair(callees)) {
      return al_list(xa_air_ptw_filter_vps(vps, al_head(kr), nullptr), al_head(kr), prov_m);
    } else {
      const auto sk0 = xa_air_ptw_sites_kind(sites, nullptr);
      if (al_is_null(sk0) || al_eq(sk0, al_sym("mix"))) {
        return nullptr;
      } else {
        const auto pr = xa_air_ptw_try_uniform_prefix(int64_t{1}, rpo, blocks, preds, deadf, sites, vps, sk0);
        if (al_is_null(pr)) {
          return nullptr;
        } else {
          return al_list(al_nth(int64_t{0}, pr), al_nth(int64_t{1}, pr), prov_m);
        }
      }
    }
  }
}

/// Merge callee `cplist`/`csk` parameter demands for call args `cargs` into caller `kmap`, or return `'conflict`.
// local
[[nodiscard]] AlVal xa_air_ptw_prop_merge_args(auto cplist, auto cargs, auto csk, auto prov_m, auto kmap) {
  if (al_is_null(cplist) || al_eq(kmap, al_sym("conflict"))) {
    return kmap;
  } else {
    const auto cidx = al_head(al_head(cplist));
    const auto ck = xa_air_ptw_param_kind(csk, cidx);
    const auto ca = al_nth(cidx, cargs);
    const auto cv = al_if(al_is_null(ca), [&]() { return nullptr; }, [&]() { return xa_air_pwf_var(ca); });
    const auto pidx = al_if(al_is_null(cv), [&]() { return nullptr; }, [&]() { return al_get(prov_m, cv); });
    if (al_is_null(ck) || (!al_is_int(pidx))) {
      return xa_air_ptw_prop_merge_args(al_tail(cplist), cargs, csk, prov_m, kmap);
    } else {
      const auto old = al_get(kmap, pidx);
      if ((!al_is_null(old)) && (!(al_eq(old, ck)))) {
        return al_sym("conflict");
      } else if (al_is_null(old) && (al_len(kmap) >= int64_t{4})) {
        return al_sym("conflict");
      } else {
        return xa_air_ptw_prop_merge_args(al_tail(cplist), cargs, csk, prov_m, al_put(kmap, pidx, ck));
      }
    }
  }
}

/// Propagate per-param writable kind demands from candidate callees `cs` into caller `kmap` (up to 4 writable params).
[[nodiscard]] AlVal xa_air_ptw_prop_callees(auto cs, auto cands, auto prov_m, auto kmap) {
  if (al_is_null(cs) || al_eq(kmap, al_sym("conflict"))) {
    return kmap;
  } else {
    const auto c = al_head(cs);
    const auto cr = al_get(cands, al_head(al_tail(c)));
    if (al_is_null(cr) || (!al_truthy(xa_air_ptw_sk_nonempty_p(al_at_c<3>(cr))))) {
      return xa_air_ptw_prop_callees(al_tail(cs), cands, prov_m, kmap);
    } else {
      return xa_air_ptw_prop_callees(
        al_tail(cs),
        cands,
        prov_m,
        xa_air_ptw_prop_merge_args(
          al_at_c<1>(cr),
          al_tail(al_tail(c)),
          al_at_c<3>(cr),
          prov_m,
          kmap
        )
      );
    }
  }
}

/// Self-test helper verifying 3-param same-kind pairwise aliasing rejection (`0==1`, `0==2`, `1==2`) and heterogeneous
/// `'mix` kind-map validation (including mixed `{i64, f64, f64}` aliasing rejection) in `xa-air-ptw-call-args-ok-p`.
[[nodiscard]] AlVal xa_air_ptw_st_mix3_ok_p() {
  const auto st = al_put(al_put(al_put(al_put(al_put(AlMap{}, "a", al_cons(al_sym("f64"), "ra")), "b", al_cons(al_sym("f64"), "rb")), "c", al_cons(al_sym("f64"), "rc")), "iv", al_cons(al_sym("i64"), "ri")), "uv", al_cons(al_sym("u8"), "ru"));
  const auto pl3 = al_list(al_cons(int64_t{0}, "p0"), al_cons(int64_t{1}, "p1"), al_cons(int64_t{2}, "p2"));
  const auto km3 = al_put(al_put(al_put(AlMap{}, int64_t{0}, al_sym("i64")), int64_t{1}, al_sym("f64")), int64_t{2}, al_sym("u8"));
  const auto km_dup = al_put(al_put(al_put(AlMap{}, int64_t{0}, al_sym("i64")), int64_t{1}, al_sym("f64")), int64_t{2}, al_sym("f64"));
  return al_and(
    xa_air_ptw_call_args_ok_p(
      pl3,
      al_list(
        al_list(al_sym("var"), "a"),
        al_list(al_sym("var"), "b"),
        al_list(al_sym("var"), "c")
      ),
      st,
      al_sym("f64")
    ),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xa_air_ptw_call_args_ok_p(
          pl3,
          al_list(
            al_list(al_sym("var"), "a"),
            al_list(al_sym("var"), "a"),
            al_list(al_sym("var"), "c")
          ),
          st,
          al_sym("f64")
        )))),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_air_ptw_call_args_ok_p(
              pl3,
              al_list(
                al_list(al_sym("var"), "a"),
                al_list(al_sym("var"), "b"),
                al_list(al_sym("var"), "a")
              ),
              st,
              al_sym("f64")
            )))),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_air_ptw_call_args_ok_p(
                  pl3,
                  al_list(
                    al_list(al_sym("var"), "a"),
                    al_list(al_sym("var"), "b"),
                    al_list(al_sym("var"), "b")
                  ),
                  st,
                  al_sym("f64")
                )))),
                [&]() -> AlVal {
                  return al_and(
                    xa_air_ptw_call_args_ok_p(
                      pl3,
                      al_list(
                        al_list(al_sym("var"), "iv"),
                        al_list(al_sym("var"), "a"),
                        al_list(al_sym("var"), "uv")
                      ),
                      st,
                      km3
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_air_ptw_call_args_ok_p(
                          pl3,
                          al_list(
                            al_list(al_sym("var"), "a"),
                            al_list(al_sym("var"), "iv"),
                            al_list(al_sym("var"), "uv")
                          ),
                          st,
                          km3
                        )))),
                        [&]() -> AlVal {
                          return al_and(
                            xa_air_ptw_call_args_ok_p(
                              pl3,
                              al_list(
                                al_list(al_sym("var"), "iv"),
                                al_list(al_sym("var"), "a"),
                                al_list(al_sym("var"), "b")
                              ),
                              st,
                              km_dup
                            ),
                            [&]() -> AlVal {
                              return (!(al_truthy(xa_air_ptw_call_args_ok_p(
                                pl3,
                                al_list(
                                  al_list(al_sym("var"), "iv"),
                                  al_list(al_sym("var"), "a"),
                                  al_list(al_sym("var"), "a")
                                ),
                                st,
                                km_dup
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

/// Self-test helper verifying root-PTW `cold-ok` `fbox` alignment (rejecting `fbox` after `call ro_id`, accepting clean `fbox`)
/// and `ext-tc` kill-on-return in `xa-air-ptw-root-xfer`.
[[nodiscard]] AlVal xa_air_ptw_st_root_fbox_ok_p() {
  const auto i_ro = xa_air_mk_inst(
    sexp(sexp("y", "i64")),
    "call",
    sexp(sexp(al_sym("imm-sym"), "ro_id"), sexp(al_sym("var"), "i")),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i_al = xa_air_mk_inst(
    sexp(sexp("p0", "ptr")),
    "l.alloc",
    sexp(sexp(al_sym("imm-i"), int64_t{16}), sexp(al_sym("imm-i"), int64_t{4312})),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i_st = xa_air_mk_inst(
    nullptr,
    "l.store",
    sexp(
      sexp(al_sym("imm-type"), "f64"),
      sexp(al_sym("var"), "p0"),
      sexp(al_sym("imm-i"), int64_t{8}),
      sexp(al_sym("var"), "fv")
    ),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i_tg = xa_air_mk_inst(
    sexp(sexp("bx", "val")),
    "l.tag",
    sexp(sexp(al_sym("var"), "p0"), sexp(al_sym("imm-i"), int64_t{5})),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i_fb = xa_air_mk_inst(
    sexp(sexp("v1", "val")),
    "call.rt",
    sexp(
      sexp(al_sym("imm-sym"), "rt_fbip_f64_vec_set"),
      sexp(al_sym("var"), "v"),
      sexp(al_sym("var"), "i"),
      sexp(al_sym("var"), "bx")
    ),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i_lf = xa_air_mk_inst(
    sexp(sexp("v2", "val")),
    "call",
    sexp(
      sexp(al_sym("imm-sym"), "leaf_f"),
      sexp(al_sym("var"), "v1"),
      sexp(al_sym("var"), "i")
    ),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i_ex = xa_air_mk_inst(
    sexp(sexp("c", "val")),
    "call",
    sexp(sexp(al_sym("imm-sym"), "b_ext"), sexp(al_sym("var"), "v")),
    nullptr,
    nullptr,
    nullptr
  );
  const auto i_l2 = xa_air_mk_inst(
    sexp(sexp("v3", "val")),
    "call",
    sexp(
      sexp(al_sym("imm-sym"), "leaf_f"),
      sexp(al_sym("var"), "v"),
      sexp(al_sym("var"), "i")
    ),
    nullptr,
    nullptr,
    nullptr
  );
  const auto rec_l = std::vector<AlVal>{
    nullptr,
    sexp(al_cons(int64_t{0}, "v")),
    nullptr,
    al_sym("f64"),
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
  };
  const auto tw = al_put(al_put(AlMap{}, "leaf_f", rec_l), "b_ext", rec_l);
  const auto env = al_list(
    tw,
    al_put(AlMap{}, "ro_id", true),
    al_put(AlMap{}, "leaf_f", al_sym("f64")),
    al_put(AlMap{}, "b_ext", true)
  );
  const auto st0 = al_put(AlMap{}, "v", al_cons(al_sym("f64"), "v"));
  const auto uses = al_put(al_put(AlMap{}, "p0", int64_t{2}), "bx", int64_t{1});
  const auto r_neg = xa_air_ptw_root_xfer(
    std::vector<AlVal>{i_ro, i_al, i_st, i_tg, i_fb, i_lf},
    int64_t{0},
    int64_t{6},
    true,
    st0,
    env,
    uses,
    AlMap{},
    nullptr,
    int64_t{0},
    nullptr
  );
  const auto r_pos = xa_air_ptw_root_xfer(
    std::vector<AlVal>{i_al, i_st, i_tg, i_fb, i_lf},
    int64_t{0},
    int64_t{5},
    true,
    st0,
    env,
    uses,
    AlMap{},
    nullptr,
    int64_t{0},
    nullptr
  );
  const auto r_ext = xa_air_ptw_root_xfer(
    std::vector<AlVal>{i_ex, i_l2},
    int64_t{0},
    int64_t{2},
    nullptr,
    st0,
    env,
    uses,
    AlMap{},
    nullptr,
    int64_t{0},
    nullptr
  );
  return ((al_len(al_head(r_neg)) == int64_t{0}) &&
    (al_head(al_tail(r_neg)) == int64_t{0}) &&
    (al_len(al_head(r_pos)) > int64_t{0}) &&
    (al_head(al_tail(r_pos)) == int64_t{1}) &&
    (al_len(al_head(r_ext)) == int64_t{0}) &&
    (al_head(al_tail(r_ext)) == int64_t{1}));
}

/// Construct a prefixed fresh block/SSA name `<pfx><tag>_<sfx>`.
[[nodiscard]] AlVal xa_air_ptw_nm_p(auto pfx, auto s, auto fs) {
  return al_cat(pfx, al_cat(s, al_cat("_", fs)));
}

/// True when operand `op` is a `var` carrying the `"fix"` fact in `valtbl`.
[[nodiscard]] AlVal xa_air_ptw_val_fix_p(auto op, auto valtbl) {
  return al_and(
    (!al_is_null(valtbl)),
    [&]() -> AlVal {
      return al_and(
        al_eq(xa_air_v_op_tag(op), al_sym("var")),
        [&]() -> AlVal {
          return xa_air_opt_licm_tag_p(xa_air_v_val_facts(xa_air_v_op_arg1(op), valtbl), "fix");
        }
      );
    }
  );
}

/// Match a 4-inst cold `fbox` sequence (`l.alloc 16 4312`, `l.store f64`, `l.tag 5`, `call.rt rt_fbip_f{64,32}_vec_set`)
/// starting at `insts[k]`, verifying local-only uses of `p0` (2) and `bx` (1); returns `(kind v idx fv dst)` or nil.
[[nodiscard]] AlVal xa_air_ptw_match_fbox_at(auto insts, int64_t k, int64_t n, auto uses) {
  if (al_fx_add(k, int64_t{4}) > n) {
    return nullptr;
  } else {
    const auto i0 = xa_air_v_inst_at(insts, k);
    const auto i1 = xa_air_v_inst_at(insts, al_fx_add(k, int64_t{1}));
    const auto i2 = xa_air_v_inst_at(insts, al_fx_add(k, int64_t{2}));
    const auto i3 = xa_air_v_inst_at(insts, al_fx_add(k, int64_t{3}));
    const auto a0 = xa_air_inst_args(i0);
    const auto a1 = xa_air_inst_args(i1);
    const auto a2 = xa_air_inst_args(i2);
    const auto a3 = xa_air_inst_args(i3);
    const auto p0 = xa_air_pwf_dst(i0);
    const auto bx = xa_air_pwf_dst(i2);
    const auto dst = xa_air_pwf_dst(i3);
    const auto rtn = [&]() -> AlVal {
      if (al_equal(xa_air_pwf_op(i3), "call.rt") &&
        (xa_list_len(a3) == int64_t{4}) &&
        (!al_is_null(dst))) {
        return xa_air_v_callee_name(a3);
      } else {
        return nullptr;
      }
    }();
    const auto kind = [&]() -> AlVal {
      if (al_equal(rtn, "rt_fbip_f64_vec_set")) {
        return al_sym("f64");
      } else if (al_equal(rtn, "rt_fbip_f32_vec_set")) {
        return al_sym("f32");
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(kind)) &&
      (!al_is_null(p0)) &&
      (!al_is_null(bx)) &&
      al_is_null(xa_air_inst_attrs(i0)) &&
      al_is_null(xa_air_inst_attrs(i1)) &&
      al_is_null(xa_air_inst_attrs(i2)) &&
      al_is_null(xa_air_inst_attrs(i3)) &&
      al_equal(xa_air_pwf_op(i0), "l.alloc") &&
      al_equal(a0, sexp(sexp(al_sym("imm-i"), int64_t{16}), sexp(al_sym("imm-i"), int64_t{4312}))) &&
      al_equal(xa_air_pwf_op(i1), "l.store") &&
      (xa_list_len(a1) == int64_t{4}) &&
      al_equal(al_nth(int64_t{0}, a1), sexp(al_sym("imm-type"), "f64")) &&
      al_equal(xa_air_pwf_var(al_nth(int64_t{1}, a1)), p0) &&
      al_equal(al_nth(int64_t{2}, a1), sexp(al_sym("imm-i"), int64_t{8})) &&
      al_equal(xa_air_pwf_op(i2), "l.tag") &&
      (xa_list_len(a2) == int64_t{2}) &&
      al_equal(xa_air_pwf_var(al_nth(int64_t{0}, a2)), p0) &&
      al_equal(al_nth(int64_t{1}, a2), sexp(al_sym("imm-i"), int64_t{5})) &&
      al_equal(xa_air_pwf_var(al_nth(int64_t{3}, a3)), bx) &&
      (xa_air_ipa_get_cnt(uses, p0) == int64_t{2}) &&
      (xa_air_ipa_get_cnt(uses, bx) == int64_t{1})) {
      return al_list(
        kind,
        al_nth(int64_t{1}, a3),
        al_nth(int64_t{2}, a3),
        al_nth(int64_t{3}, a1),
        dst
      );
    } else {
      return nullptr;
    }
  }
}

/// Add a `"fix"` fact to `vt` for every `l.fix.word` result of `insts[i..n)` (a fixnum by construction).
// local
[[nodiscard]] AlVal xa_air_ptw_fixword_vt_insts(auto insts, int64_t i, int64_t n, auto vt) {
  if (i >= n) {
    return vt;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto d = xa_air_pwf_dst(ins);
    const auto e = al_if(al_is_null(d), [&]() { return nullptr; }, [&]() { return al_get(vt, d); });
    return xa_air_ptw_fixword_vt_insts(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      [&]() -> AlVal {
        if ((!al_is_null(d)) && al_equal(xa_air_pwf_op(ins), "l.fix.word")) {
          return al_put(vt, d, [&]() -> AlVal {
            if (al_is_pair(e)) {
              return al_list(
                al_nth(int64_t{0}, e),
                al_nth(int64_t{1}, e),
                al_cons("fix", al_nth(int64_t{2}, e))
              );
            } else {
              return al_list(d, "val", al_list("fix"));
            }
          }());
        } else {
          return vt;
        }
      }()
    );
  }
}

/// Fixnum-augmented value table over `blocks[b..nb)` for cold `rt_fbip_i64_vec_set` expansion.
[[nodiscard]] AlVal xa_air_ptw_fixword_vt(auto blocks, int64_t b, int64_t nb, auto vt) {
  if (b >= nb) {
    return vt;
  } else {
    const auto insts = xa_air_blk_insts(al_vec_ref(blocks, b));
    return xa_air_ptw_fixword_vt(
      blocks,
      al_fx_add(b, int64_t{1}),
      nb,
      xa_air_ptw_fixword_vt_insts(insts, int64_t{0}, xa_air_v_ninsts(insts), vt)
    );
  }
}

/// Match an expandable 1-inst `rt_fbip_*_vec_set` at `insts[k]`: `(tag rk v idx val dst width)` or nil.
[[nodiscard]] AlVal xa_air_ptw_match_fbip1_at(auto insts, int64_t k, auto valtbl) {
  const auto ins = xa_air_v_inst_at(insts, k);
  const auto args = xa_air_inst_args(ins);
  const auto dst = xa_air_pwf_dst(ins);
  const auto rtn = [&]() -> AlVal {
    if (al_equal(xa_air_pwf_op(ins), "call.rt") &&
      al_is_null(xa_air_inst_attrs(ins)) &&
      (xa_list_len(args) == int64_t{4}) &&
      (!al_is_null(dst))) {
      return xa_air_v_callee_name(args);
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(rtn)) {
    return nullptr;
  } else if (al_equal(rtn, "rt_fbip_i32_vec_set")) {
    return al_list(
      al_sym("i32"),
      al_sym("i32"),
      al_nth(int64_t{1}, args),
      al_nth(int64_t{2}, args),
      al_nth(int64_t{3}, args),
      dst,
      int64_t{0}
    );
  } else if (al_equal(rtn, "rt_fbip_u8_vec_set")) {
    return al_list(
      al_sym("u8"),
      al_sym("u8"),
      al_nth(int64_t{1}, args),
      al_nth(int64_t{2}, args),
      al_nth(int64_t{3}, args),
      dst,
      int64_t{0}
    );
  } else if (al_equal(rtn, "rt_fbip_i64_vec_set") &&
    al_truthy(xa_air_ptw_val_fix_p(al_nth(int64_t{3}, args), valtbl))) {
    return al_list(
      al_sym("i64"),
      al_sym("i64"),
      al_nth(int64_t{1}, args),
      al_nth(int64_t{2}, args),
      al_nth(int64_t{3}, args),
      dst,
      int64_t{0}
    );
  } else if (al_equal(rtn, "rt_fbip_u8_vec_set_u16")) {
    return al_list(
      al_sym("u8w"),
      al_sym("u8"),
      al_nth(int64_t{1}, args),
      al_nth(int64_t{2}, args),
      al_nth(int64_t{3}, args),
      dst,
      int64_t{2}
    );
  } else if (al_equal(rtn, "rt_fbip_u8_vec_set_u32")) {
    return al_list(
      al_sym("u8w"),
      al_sym("u8"),
      al_nth(int64_t{1}, args),
      al_nth(int64_t{2}, args),
      al_nth(int64_t{3}, args),
      dst,
      int64_t{4}
    );
  } else if (al_equal(rtn, "rt_fbip_u8_vec_set_u56")) {
    return al_list(
      al_sym("u8w"),
      al_sym("u8"),
      al_nth(int64_t{1}, args),
      al_nth(int64_t{2}, args),
      al_nth(int64_t{3}, args),
      dst,
      int64_t{7}
    );
  } else {
    return nullptr;
  }
}

/// Match any expandable cold FBIP setter at `insts[k]` whose container is proven of matching kind in `b-st`.
/// Returns `(tag step rk v idx val-or-fv dst width)` or nil.
[[nodiscard]] AlVal xa_air_ptw_match_cold_at(auto insts, int64_t k, int64_t n, auto b_st, auto uses, auto valtbl) {
  const auto fb = xa_air_ptw_match_fbox_at(insts, k, n, uses);
  if (!al_is_null(fb)) {
    const auto vnm = xa_air_pwf_var(al_nth(int64_t{1}, fb));
    if ((!al_is_null(vnm)) && al_eq(xa_air_ptw_vk(al_get(b_st, vnm)), al_nth(int64_t{0}, fb))) {
      return al_list(
        al_sym("fbox"),
        int64_t{4},
        al_nth(int64_t{0}, fb),
        al_nth(int64_t{1}, fb),
        al_nth(int64_t{2}, fb),
        al_nth(int64_t{3}, fb),
        al_nth(int64_t{4}, fb),
        int64_t{0}
      );
    } else {
      return nullptr;
    }
  } else {
    const auto f1 = xa_air_ptw_match_fbip1_at(insts, k, valtbl);
    if (al_is_null(f1)) {
      return nullptr;
    } else {
      const auto vnm = xa_air_pwf_var(al_nth(int64_t{2}, f1));
      if ((!al_is_null(vnm)) && al_eq(xa_air_ptw_vk(al_get(b_st, vnm)), al_nth(int64_t{1}, f1))) {
        return al_list(
          al_nth(int64_t{0}, f1),
          int64_t{1},
          al_nth(int64_t{1}, f1),
          al_nth(int64_t{2}, f1),
          al_nth(int64_t{3}, f1),
          al_nth(int64_t{4}, f1),
          al_nth(int64_t{5}, f1),
          al_nth(int64_t{6}, f1)
        );
      } else {
        return nullptr;
      }
    }
  }
}

/// Emit prefixed `u8` word-store instructions for `width` in `{2, 4, 7}`.
// local
[[nodiscard]] AlVal xa_air_ptw_u8w_st_p(auto width, auto v_op, auto v_bi, auto v_iv, auto pfx, auto fs) {
  const auto t1 = xa_air_ptw_nm_p(pfx, "wt1", fs);
  const auto s1 = xa_air_ptw_nm_p(pfx, "ws1", fs);
  const auto t2 = xa_air_ptw_nm_p(pfx, "wt2", fs);
  const auto s2 = xa_air_ptw_nm_p(pfx, "ws2", fs);
  const auto t3 = xa_air_ptw_nm_p(pfx, "wt3", fs);
  if (width == int64_t{2}) {
    return al_list(
      xa_air_mk_inst(
        al_list(al_list(t1, "i16")),
        "l.trunc",
        al_list(al_list(al_sym("imm-type"), "i16"), al_list(al_sym("var"), v_iv)),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        nullptr,
        "l.storex",
        al_list(
          al_list(al_sym("imm-type"), "i16"),
          v_op,
          al_list(al_sym("var"), v_bi),
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{11}),
          al_list(al_sym("var"), t1)
        ),
        nullptr,
        nullptr,
        nullptr
      )
    );
  } else if (width == int64_t{4}) {
    return al_list(
      xa_air_mk_inst(
        al_list(al_list(t1, "i32")),
        "l.trunc",
        al_list(al_list(al_sym("imm-type"), "i32"), al_list(al_sym("var"), v_iv)),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        nullptr,
        "l.storex",
        al_list(
          al_list(al_sym("imm-type"), "i32"),
          v_op,
          al_list(al_sym("var"), v_bi),
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{11}),
          al_list(al_sym("var"), t1)
        ),
        nullptr,
        nullptr,
        nullptr
      )
    );
  } else {
    return al_list(
      xa_air_mk_inst(
        al_list(al_list(t1, "i32")),
        "l.trunc",
        al_list(al_list(al_sym("imm-type"), "i32"), al_list(al_sym("var"), v_iv)),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        nullptr,
        "l.storex",
        al_list(
          al_list(al_sym("imm-type"), "i32"),
          v_op,
          al_list(al_sym("var"), v_bi),
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{11}),
          al_list(al_sym("var"), t1)
        ),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        al_list(al_list(s1, "i64")),
        "l.shr",
        al_list(al_list(al_sym("var"), v_iv), al_list(al_sym("imm-i"), int64_t{32})),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        al_list(al_list(t2, "i16")),
        "l.trunc",
        al_list(al_list(al_sym("imm-type"), "i16"), al_list(al_sym("var"), s1)),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        nullptr,
        "l.storex",
        al_list(
          al_list(al_sym("imm-type"), "i16"),
          v_op,
          al_list(al_sym("var"), v_bi),
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{15}),
          al_list(al_sym("var"), t2)
        ),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        al_list(al_list(s2, "i64")),
        "l.shr",
        al_list(al_list(al_sym("var"), v_iv), al_list(al_sym("imm-i"), int64_t{48})),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        al_list(al_list(t3, "i8")),
        "l.trunc",
        al_list(al_list(al_sym("imm-type"), "i8"), al_list(al_sym("var"), s2)),
        nullptr,
        nullptr,
        nullptr
      ),
      xa_air_mk_inst(
        nullptr,
        "l.storex",
        al_list(
          al_list(al_sym("imm-type"), "i8"),
          v_op,
          al_list(al_sym("var"), v_bi),
          al_list(al_sym("imm-i"), int64_t{1}),
          al_list(al_sym("imm-i"), int64_t{17}),
          al_list(al_sym("var"), t3)
        ),
        nullptr,
        nullptr,
        nullptr
      )
    );
  }
}

/// Build zero-alloc `nogc` index-check + negative-wrap prefix `(b0 b1 b2 b2b b-oob)` jumping to `b-ok(bi)` or `b-oob`.
// local
[[nodiscard]] AlVal xa_air_ptw_exp_idx_blks(auto enm, auto bid, auto v_op, auto idx_op, auto b_ok, auto pfx, auto fs) {
  const auto b_idx = xa_air_ptw_nm_p(pfx, "idx", fs);
  const auto b_neg = xa_air_ptw_nm_p(pfx, "neg", fs);
  const auto b_ng2 = xa_air_ptw_nm_p(pfx, "ng2", fs);
  const auto b_oob = xa_air_ptw_nm_p(pfx, "oob", fs);
  const auto v_wi = xa_air_ptw_nm_p(pfx, "wi", fs);
  const auto v_itg = xa_air_ptw_nm_p(pfx, "itg", fs);
  const auto v_iok = xa_air_ptw_nm_p(pfx, "iok", fs);
  const auto v_i = xa_air_ptw_nm_p(pfx, "i", fs);
  const auto v_n = xa_air_ptw_nm_p(pfx, "n", fs);
  const auto v_ic = xa_air_ptw_nm_p(pfx, "ic", fs);
  const auto v_lt0 = xa_air_ptw_nm_p(pfx, "lt0", fs);
  const auto v_i2 = xa_air_ptw_nm_p(pfx, "i2", fs);
  const auto v_u2 = xa_air_ptw_nm_p(pfx, "u2", fs);
  const auto b0 = xa_air_mk_blk(
    bid,
    enm,
    nullptr,
    xa_air_list_to_vec(
      al_list(
        xa_air_mk_inst(
          al_list(al_list(v_wi, "i64")),
          "l.val.bits",
          al_list(idx_op),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(v_itg, "i64")),
          "l.and",
          al_list(al_list(al_sym("var"), v_wi), al_list(al_sym("imm-i"), int64_t{7})),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(v_iok, "b1")),
          "l.eq",
          al_list(al_list(al_sym("var"), v_itg), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          nullptr,
          nullptr
        )
      )
    ),
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), v_iok),
        al_list(al_sym("blk-ref"), b_idx, nullptr),
        al_list(al_sym("blk-ref"), b_oob, nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_list("cold")
  );
  const auto b1 = xa_air_mk_blk(
    int64_t{0},
    b_idx,
    nullptr,
    xa_air_list_to_vec(
      al_list(
        xa_air_mk_inst(
          al_list(al_list(v_i, "i64")),
          "l.sar",
          al_list(al_list(al_sym("var"), v_wi), al_list(al_sym("imm-i"), int64_t{3})),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(v_n, "i64")),
          "l.load",
          al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{3})),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(v_ic, "b1")),
          "l.ult",
          al_list(al_list(al_sym("var"), v_i), al_list(al_sym("var"), v_n)),
          nullptr,
          nullptr,
          nullptr
        )
      )
    ),
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), v_ic),
        al_list(al_sym("blk-ref"), b_ok, al_list(al_list(al_sym("var"), v_i))),
        al_list(al_sym("blk-ref"), b_neg, nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_list("cold")
  );
  const auto b2 = xa_air_mk_blk(
    int64_t{0},
    b_neg,
    nullptr,
    xa_air_list_to_vec(
      al_list(
        xa_air_mk_inst(
          al_list(al_list(v_lt0, "b1")),
          "l.lt",
          al_list(al_list(al_sym("var"), v_i), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          nullptr,
          nullptr
        )
      )
    ),
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), v_lt0),
        al_list(al_sym("blk-ref"), b_ng2, nullptr),
        al_list(al_sym("blk-ref"), b_oob, nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_list("cold")
  );
  const auto b2b = xa_air_mk_blk(
    int64_t{0},
    b_ng2,
    nullptr,
    xa_air_list_to_vec(
      al_list(
        xa_air_mk_inst(
          al_list(al_list(v_i2, "i64")),
          "l.add",
          al_list(al_list(al_sym("var"), v_i), al_list(al_sym("var"), v_n)),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(v_u2, "b1")),
          "l.ult",
          al_list(al_list(al_sym("var"), v_i2), al_list(al_sym("var"), v_n)),
          nullptr,
          nullptr,
          nullptr
        )
      )
    ),
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), v_u2),
        al_list(al_sym("blk-ref"), b_ok, al_list(al_list(al_sym("var"), v_i2))),
        al_list(al_sym("blk-ref"), b_oob, nullptr)
      ),
      nullptr,
      nullptr
    ),
    al_list("cold")
  );
  const auto b_ob = xa_air_mk_blk(
    int64_t{0},
    b_oob,
    nullptr,
    xa_air_list_to_vec(nullptr),
    xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "bounds")), nullptr, nullptr),
    al_list("cold")
  );
  return al_list(b0, b1, b2, b2b, b_ob);
}

/// Build zero-alloc `nogc` blocks for an `i32`/`u8`/`i64` cold FBIP match `m`, jumping to `(blk-ref jbn jargs)`.
// local
[[nodiscard]] AlVal xa_air_ptw_exp_int_blks(auto m, auto enm, auto bid, auto pfx, auto fs, auto jbn, auto jargs) {
  const auto tag = al_nth(int64_t{0}, m);
  const auto v_op = al_nth(int64_t{3}, m);
  const auto idx_op = al_nth(int64_t{4}, m);
  const auto val_op = al_nth(int64_t{5}, m);
  const auto is_i32 = al_eq(tag, al_sym("i32"));
  const auto is_i64 = al_eq(tag, al_sym("i64"));
  const auto b_cv = xa_air_ptw_nm_p(pfx, "cv", fs);
  const auto b_nv = xa_air_ptw_nm_p(pfx, "nv", fs);
  const auto b_rg = xa_air_ptw_nm_p(pfx, "rg", fs);
  const auto b_st = xa_air_ptw_nm_p(pfx, "st", fs);
  const auto b_ti = xa_air_ptw_nm_p(pfx, "ti", fs);
  const auto b_rng = xa_air_ptw_nm_p(pfx, "rng", fs);
  const auto v_bi = xa_air_ptw_nm_p(pfx, "bi", fs);
  const auto v_wv = xa_air_ptw_nm_p(pfx, "wv", fs);
  const auto v_vtg = xa_air_ptw_nm_p(pfx, "vtg", fs);
  const auto v_vok = xa_air_ptw_nm_p(pfx, "vok", fs);
  const auto v_big = xa_air_ptw_nm_p(pfx, "big", fs);
  const auto v_iv = xa_air_ptw_nm_p(pfx, "iv", fs);
  const auto v_tr = xa_air_ptw_nm_p(pfx, "tr", fs);
  const auto v_sx = xa_air_ptw_nm_p(pfx, "sx", fs);
  const auto v_rok = xa_air_ptw_nm_p(pfx, "rok", fs);
  const auto ib = xa_air_ptw_exp_idx_blks(enm, bid, v_op, idx_op, b_cv, pfx, fs);
  const auto b3 = xa_air_mk_blk(
    int64_t{0},
    b_cv,
    al_list(al_list(v_bi, "i64", nullptr)),
    xa_air_list_to_vec(
      al_list(
        xa_air_mk_inst(
          al_list(al_list(v_wv, "i64")),
          "l.val.bits",
          al_list(val_op),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(v_vtg, "i64")),
          "l.and",
          al_list(al_list(al_sym("var"), v_wv), al_list(al_sym("imm-i"), int64_t{7})),
          nullptr,
          nullptr,
          nullptr
        ),
        xa_air_mk_inst(
          al_list(al_list(v_vok, "b1")),
          "l.eq",
          al_list(al_list(al_sym("var"), v_vtg), al_list(al_sym("imm-i"), int64_t{0})),
          nullptr,
          nullptr,
          nullptr
        )
      )
    ),
    xa_air_mk_term(
      "br",
      al_list(
        al_list(al_sym("var"), v_vok),
        al_list(
          al_sym("blk-ref"),
          al_if(al_truthy(is_i64), [&]() { return b_st; }, [&]() { return b_rg; }),
          nullptr
        ),
        al_list(
          al_sym("blk-ref"),
          al_if(al_truthy(is_i64), [&]() { return b_ti; }, [&]() { return b_nv; }),
          nullptr
        )
      ),
      nullptr,
      nullptr
    ),
    al_list("cold")
  );
  const auto b6 = xa_air_mk_blk(
    int64_t{0},
    b_st,
    nullptr,
    xa_air_list_to_vec(
      [&]() -> AlVal {
        if (al_truthy(is_i64)) {
          return al_list(
            xa_air_mk_inst(
              al_list(al_list(v_iv, "i64")),
              "l.sar",
              al_list(al_list(al_sym("var"), v_wv), al_list(al_sym("imm-i"), int64_t{3})),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              nullptr,
              "l.storex",
              al_list(
                al_list(al_sym("imm-type"), "i64"),
                v_op,
                al_list(al_sym("var"), v_bi),
                al_list(al_sym("imm-i"), int64_t{8}),
                al_list(al_sym("imm-i"), int64_t{11}),
                al_list(al_sym("var"), v_iv)
              ),
              nullptr,
              nullptr,
              nullptr
            )
          );
        } else if (al_truthy(is_i32)) {
          return al_list(
            xa_air_mk_inst(
              nullptr,
              "l.storex",
              al_list(
                al_list(al_sym("imm-type"), "i32"),
                v_op,
                al_list(al_sym("var"), v_bi),
                al_list(al_sym("imm-i"), int64_t{4}),
                al_list(al_sym("imm-i"), int64_t{11}),
                al_list(al_sym("var"), v_tr)
              ),
              nullptr,
              nullptr,
              nullptr
            )
          );
        } else {
          return al_list(
            xa_air_mk_inst(
              al_list(al_list(v_tr, "i8")),
              "l.trunc",
              al_list(al_list(al_sym("imm-type"), "i8"), al_list(al_sym("var"), v_iv)),
              nullptr,
              nullptr,
              nullptr
            ),
            xa_air_mk_inst(
              nullptr,
              "l.storex",
              al_list(
                al_list(al_sym("imm-type"), "i8"),
                v_op,
                al_list(al_sym("var"), v_bi),
                al_list(al_sym("imm-i"), int64_t{1}),
                al_list(al_sym("imm-i"), int64_t{11}),
                al_list(al_sym("var"), v_tr)
              ),
              nullptr,
              nullptr,
              nullptr
            )
          );
        }
      }()
    ),
    xa_air_mk_term(
      "jump",
      al_list(al_list(al_sym("blk-ref"), jbn, jargs)),
      nullptr,
      nullptr
    ),
    al_list("cold")
  );
  const auto b8 = xa_air_mk_blk(
    int64_t{0},
    b_ti,
    nullptr,
    xa_air_list_to_vec(nullptr),
    xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "int")), nullptr, nullptr),
    al_list("cold")
  );
  if (al_truthy(is_i64)) {
    return al_cons(al_head(ib), xa_append_fast(al_tail(ib), al_list(b3, b6, b8)));
  } else {
    const auto b4 = xa_air_mk_blk(
      int64_t{0},
      b_nv,
      nullptr,
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list(v_big, "b1")),
            "l.eq",
            al_list(al_list(al_sym("var"), v_vtg), al_list(al_sym("imm-i"), int64_t{6})),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), v_big),
          al_list(al_sym("blk-ref"), b_rng, nullptr),
          al_list(al_sym("blk-ref"), b_ti, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_list("cold")
    );
    const auto b5 = xa_air_mk_blk(
      int64_t{0},
      b_rg,
      nullptr,
      xa_air_list_to_vec(
        [&]() -> AlVal {
          if (al_truthy(is_i32)) {
            return al_list(
              xa_air_mk_inst(
                al_list(al_list(v_iv, "i64")),
                "l.sar",
                al_list(al_list(al_sym("var"), v_wv), al_list(al_sym("imm-i"), int64_t{3})),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(v_tr, "i32")),
                "l.trunc",
                al_list(al_list(al_sym("imm-type"), "i32"), al_list(al_sym("var"), v_iv)),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(v_sx, "i64")),
                "l.sext",
                al_list(al_list(al_sym("imm-type"), "i64"), al_list(al_sym("var"), v_tr)),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(v_rok, "b1")),
                "l.eq",
                al_list(al_list(al_sym("var"), v_sx), al_list(al_sym("var"), v_iv)),
                nullptr,
                nullptr,
                nullptr
              )
            );
          } else {
            return al_list(
              xa_air_mk_inst(
                al_list(al_list(v_iv, "i64")),
                "l.sar",
                al_list(al_list(al_sym("var"), v_wv), al_list(al_sym("imm-i"), int64_t{3})),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                al_list(al_list(v_rok, "b1")),
                "l.ule",
                al_list(al_list(al_sym("var"), v_iv), al_list(al_sym("imm-i"), int64_t{255})),
                nullptr,
                nullptr,
                nullptr
              )
            );
          }
        }()
      ),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), v_rok),
          al_list(al_sym("blk-ref"), b_st, nullptr),
          al_list(al_sym("blk-ref"), b_rng, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_list("cold")
    );
    const auto b9 = xa_air_mk_blk(
      int64_t{0},
      b_rng,
      nullptr,
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            nullptr,
            "call.rt",
            al_list(al_list(al_sym("imm-sym"), (al_truthy(is_i32) ? "rt_err_i32_rng" : "rt_err_u8_rng"))),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term("unreachable", nullptr, nullptr, nullptr),
      al_list("cold")
    );
    return al_cons(al_head(ib), xa_append_fast(al_tail(ib), al_list(b3, b4, b5, b6, b8, b9)));
  }
}

/// Build zero-alloc `nogc` blocks for an `fbox` or `u8w` cold FBIP match `m`, jumping to `(blk-ref jbn jargs)`.
// local
[[nodiscard]] AlVal xa_air_ptw_exp_other_blks(auto m, auto enm, auto bid, auto pfx, auto fs, auto jbn, auto jargs) {
  const auto tag = al_nth(int64_t{0}, m);
  const auto rk = al_nth(int64_t{2}, m);
  const auto v_op = al_nth(int64_t{3}, m);
  const auto idx_op = al_nth(int64_t{4}, m);
  const auto val_op = al_nth(int64_t{5}, m);
  const auto w = al_nth(int64_t{7}, m);
  if (al_eq(tag, al_sym("fbox"))) {
    const auto b_st = xa_air_ptw_nm_p(pfx, "fst", fs);
    const auto v_bi = xa_air_ptw_nm_p(pfx, "fbi", fs);
    const auto v_f32 = xa_air_ptw_nm_p(pfx, "ff32", fs);
    const auto ib = xa_air_ptw_exp_idx_blks(enm, bid, v_op, idx_op, b_st, pfx, fs);
    const auto bst = xa_air_mk_blk(
      int64_t{0},
      b_st,
      al_list(al_list(v_bi, "i64", nullptr)),
      xa_air_list_to_vec(
        [&]() -> AlVal {
          if (al_eq(rk, al_sym("f64"))) {
            return al_list(
              xa_air_mk_inst(
                nullptr,
                "l.storex",
                al_list(
                  al_list(al_sym("imm-type"), "f64"),
                  v_op,
                  al_list(al_sym("var"), v_bi),
                  al_list(al_sym("imm-i"), int64_t{8}),
                  al_list(al_sym("imm-i"), int64_t{11}),
                  val_op
                ),
                nullptr,
                nullptr,
                nullptr
              )
            );
          } else {
            return al_list(
              xa_air_mk_inst(
                al_list(al_list(v_f32, "f32")),
                "l.cvt.f32.f64",
                al_list(val_op),
                nullptr,
                nullptr,
                nullptr
              ),
              xa_air_mk_inst(
                nullptr,
                "l.storex",
                al_list(
                  al_list(al_sym("imm-type"), "f32"),
                  v_op,
                  al_list(al_sym("var"), v_bi),
                  al_list(al_sym("imm-i"), int64_t{4}),
                  al_list(al_sym("imm-i"), int64_t{11}),
                  al_list(al_sym("var"), v_f32)
                ),
                nullptr,
                nullptr,
                nullptr
              )
            );
          }
        }()
      ),
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), jbn, jargs)),
        nullptr,
        nullptr
      ),
      al_list("cold")
    );
    return al_cons(al_head(ib), xa_append_fast(al_tail(ib), al_list(bst)));
  } else {
    const auto b_i1 = xa_air_ptw_nm_p(pfx, "wi1", fs);
    const auto b_i2 = xa_air_ptw_nm_p(pfx, "wi2", fs);
    const auto b_cv = xa_air_ptw_nm_p(pfx, "wcv", fs);
    const auto b_st = xa_air_ptw_nm_p(pfx, "wst", fs);
    const auto b_oob = xa_air_ptw_nm_p(pfx, "woob", fs);
    const auto b_ti = xa_air_ptw_nm_p(pfx, "wti", fs);
    const auto v_wi = xa_air_ptw_nm_p(pfx, "wwi", fs);
    const auto v_itg = xa_air_ptw_nm_p(pfx, "wit", fs);
    const auto v_iok = xa_air_ptw_nm_p(pfx, "wik", fs);
    const auto v_i = xa_air_ptw_nm_p(pfx, "wi", fs);
    const auto v_n = xa_air_ptw_nm_p(pfx, "wn", fs);
    const auto v_okn = xa_air_ptw_nm_p(pfx, "won", fs);
    const auto v_lim = xa_air_ptw_nm_p(pfx, "wlm", fs);
    const auto v_ic = xa_air_ptw_nm_p(pfx, "wic", fs);
    const auto v_wv = xa_air_ptw_nm_p(pfx, "wwv", fs);
    const auto v_vtg = xa_air_ptw_nm_p(pfx, "wvt", fs);
    const auto v_vok = xa_air_ptw_nm_p(pfx, "wvk", fs);
    const auto v_iv = xa_air_ptw_nm_p(pfx, "wiv", fs);
    const auto b0 = xa_air_mk_blk(
      bid,
      enm,
      nullptr,
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list(v_wi, "i64")),
            "l.val.bits",
            al_list(idx_op),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_itg, "i64")),
            "l.and",
            al_list(al_list(al_sym("var"), v_wi), al_list(al_sym("imm-i"), int64_t{7})),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_iok, "b1")),
            "l.eq",
            al_list(al_list(al_sym("var"), v_itg), al_list(al_sym("imm-i"), int64_t{0})),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), v_iok),
          al_list(al_sym("blk-ref"), b_i1, nullptr),
          al_list(al_sym("blk-ref"), b_oob, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_list("cold")
    );
    const auto b1 = xa_air_mk_blk(
      int64_t{0},
      b_i1,
      nullptr,
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list(v_i, "i64")),
            "l.sar",
            al_list(al_list(al_sym("var"), v_wi), al_list(al_sym("imm-i"), int64_t{3})),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_n, "i64")),
            "l.load",
            al_list(al_list(al_sym("imm-type"), "i64"), v_op, al_list(al_sym("imm-i"), int64_t{3})),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_okn, "b1")),
            "l.ule",
            al_list(al_list(al_sym("imm-i"), al_fx_sub(w, int64_t{1})), al_list(al_sym("var"), v_n)),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), v_okn),
          al_list(al_sym("blk-ref"), b_i2, nullptr),
          al_list(al_sym("blk-ref"), b_oob, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_list("cold")
    );
    const auto b2 = xa_air_mk_blk(
      int64_t{0},
      b_i2,
      nullptr,
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list(v_lim, "i64")),
            "l.sub",
            al_list(al_list(al_sym("var"), v_n), al_list(al_sym("imm-i"), al_fx_sub(w, int64_t{1}))),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_ic, "b1")),
            "l.ult",
            al_list(al_list(al_sym("var"), v_i), al_list(al_sym("var"), v_lim)),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), v_ic),
          al_list(al_sym("blk-ref"), b_cv, nullptr),
          al_list(al_sym("blk-ref"), b_oob, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_list("cold")
    );
    const auto b3 = xa_air_mk_blk(
      int64_t{0},
      b_cv,
      nullptr,
      xa_air_list_to_vec(
        al_list(
          xa_air_mk_inst(
            al_list(al_list(v_wv, "i64")),
            "l.val.bits",
            al_list(val_op),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_vtg, "i64")),
            "l.and",
            al_list(al_list(al_sym("var"), v_wv), al_list(al_sym("imm-i"), int64_t{7})),
            nullptr,
            nullptr,
            nullptr
          ),
          xa_air_mk_inst(
            al_list(al_list(v_vok, "b1")),
            "l.eq",
            al_list(al_list(al_sym("var"), v_vtg), al_list(al_sym("imm-i"), int64_t{0})),
            nullptr,
            nullptr,
            nullptr
          )
        )
      ),
      xa_air_mk_term(
        "br",
        al_list(
          al_list(al_sym("var"), v_vok),
          al_list(al_sym("blk-ref"), b_st, nullptr),
          al_list(al_sym("blk-ref"), b_ti, nullptr)
        ),
        nullptr,
        nullptr
      ),
      al_list("cold")
    );
    const auto b4 = xa_air_mk_blk(
      int64_t{0},
      b_st,
      nullptr,
      xa_air_list_to_vec(
        al_cons(xa_air_mk_inst(
          al_list(al_list(v_iv, "i64")),
          "l.sar",
          al_list(al_list(al_sym("var"), v_wv), al_list(al_sym("imm-i"), int64_t{3})),
          nullptr,
          nullptr,
          nullptr
        ), xa_air_ptw_u8w_st_p(w, v_op, v_i, v_iv, pfx, fs))
      ),
      xa_air_mk_term(
        "jump",
        al_list(al_list(al_sym("blk-ref"), jbn, jargs)),
        nullptr,
        nullptr
      ),
      al_list("cold")
    );
    const auto b5 = xa_air_mk_blk(
      int64_t{0},
      b_oob,
      nullptr,
      xa_air_list_to_vec(nullptr),
      xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "bounds")), nullptr, nullptr),
      al_list("cold")
    );
    const auto b6 = xa_air_mk_blk(
      int64_t{0},
      b_ti,
      nullptr,
      xa_air_list_to_vec(nullptr),
      xa_air_mk_term("trap", al_list(al_list(al_sym("imm-sym"), "int")), nullptr, nullptr),
      al_list("cold")
    );
    return al_cons(b0, al_list(b1, b2, b3, b4, b5, b6));
  }
}

/// Dispatch cold expansion block construction for any match `m` from `xa-air-ptw-match-cold-at`.
// local
[[nodiscard]] AlVal xa_air_ptw_build_exp_blks(auto m, auto enm, auto bid, auto pfx, auto fs, auto jbn, auto jargs) {
  const auto tag = al_nth(int64_t{0}, m);
  if (al_eq(tag, al_sym("i32")) || al_eq(tag, al_sym("u8")) || al_eq(tag, al_sym("i64"))) {
    return xa_air_ptw_exp_int_blks(m, enm, bid, pfx, fs, jbn, jargs);
  } else {
    return xa_air_ptw_exp_other_blks(m, enm, bid, pfx, fs, jbn, jargs);
  }
}

/// Step proven-writable state `st` across one non-matched prefix instruction `ins` inside a cold block (kills on unsafe ops).
// local
[[nodiscard]] AlVal xa_air_ptw_cold_step_st(auto ins, auto st) {
  const auto op = xa_air_pwf_op(ins);
  const auto args = xa_air_inst_args(ins);
  const auto dst = xa_air_pwf_dst(ins);
  if (al_equal(op, "l.copy") || al_equal(op, "h.refine")) {
    const auto v = al_if(al_is_pair(args), [&]() { return xa_air_pwf_var(al_head(args)); }, [&]() { return nullptr; });
    const auto vk = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
    if (al_is_null(dst)) {
      return st;
    } else if (al_is_null(vk)) {
      return xa_air_pwf_kill(st, dst);
    } else {
      return al_put(st, dst, vk);
    }
  } else if (al_equal(op, "l.select") && (xa_list_len(args) == int64_t{3}) && (!al_is_null(dst))) {
    const auto va = xa_air_pwf_var(al_nth(int64_t{1}, args));
    const auto vb = xa_air_pwf_var(al_nth(int64_t{2}, args));
    const auto mv = al_if((al_is_null(va) || al_is_null(vb)), [&]() { return nullptr; }, [&]() { return xa_air_ptw_meet_val(al_get(st, va), al_get(st, vb)); });
    if (al_is_null(mv)) {
      return xa_air_pwf_kill(st, dst);
    } else {
      return al_put(st, dst, mv);
    }
  } else if (al_truthy(xa_air_pwf_safe_inst_p(ins)) ||
    al_truthy(xa_air_ptw_ovf_alu_p(op)) ||
    (al_equal(op, "call.rt") &&
      (al_truthy(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(args))) ||
        al_truthy(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(args)))))) {
    return xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st);
  } else {
    return AlMap{};
  }
}

/// Collect instruction slice `insts[i..n)` into a list.
// local
[[nodiscard]] AlVal xa_air_ptw_inst_slice(auto insts, int64_t i, int64_t n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_air_ptw_inst_slice(
      insts,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_air_v_inst_at(insts, i), acc)
    );
  }
}

/// Find the first expandable cold FBIP setter in `insts[k..n)`: returns `(k m st-at-k)` or nil.
// local
[[nodiscard]] AlVal xa_air_ptw_find_cold_split(auto insts, int64_t k, int64_t n, auto st, auto uses, auto valtbl) {
  if ((k >= n) || (al_len(st) == int64_t{0})) {
    return nullptr;
  } else {
    const auto m = xa_air_ptw_match_cold_at(insts, k, n, st, uses, valtbl);
    if (!al_is_null(m)) {
      return al_list(k, m, st);
    } else {
      return xa_air_ptw_find_cold_split(
        insts,
        al_fx_add(k, int64_t{1}),
        n,
        xa_air_ptw_cold_step_st(xa_air_v_inst_at(insts, k), st),
        uses,
        valtbl
      );
    }
  }
}

/// Strictly tail-recursive cold-block split loop accumulating `(head . extras)` in reverse into `acc`.
// local
[[nodiscard]] AlVal xa_air_ptw_split_cold_loop(auto blk, int64_t b, auto b_st, auto uses, auto valtbl, auto pfx, int64_t step, auto acc) {
  if ((step >= int64_t{64}) ||
    al_is_null(b_st) ||
    (al_len(b_st) == int64_t{0}) ||
    (!(al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")))) ||
    (!al_is_null(xa_air_blk_params(blk)))) {
    if (al_is_null(acc)) {
      return nullptr;
    } else {
      const auto rs = al_reverse(al_cons(blk, acc));
      return al_cons(al_head(rs), al_tail(rs));
    }
  } else {
    const auto insts = xa_air_blk_insts(blk);
    const auto n = xa_air_v_ninsts(insts);
    const auto hit = xa_air_ptw_find_cold_split(insts, int64_t{0}, n, b_st, uses, valtbl);
    if (al_is_null(hit)) {
      if (al_is_null(acc)) {
        return nullptr;
      } else {
        const auto rs = al_reverse(al_cons(blk, acc));
        return al_cons(al_head(rs), al_tail(rs));
      }
    } else {
      const auto k = al_nth(int64_t{0}, hit);
      const auto m = al_nth(int64_t{1}, hit);
      const auto st = al_nth(int64_t{2}, hit);
      const auto slen = al_nth(int64_t{1}, m);
      const auto v_op = al_nth(int64_t{3}, m);
      const auto dst = al_nth(int64_t{6}, m);
      const auto term = xa_air_blk_term(blk);
      const auto targs = al_if(al_is_null(term), [&]() { return nullptr; }, [&]() { return xa_air_term_args(term); });
      const auto fs = al_if((step == int64_t{0}), [&]() { return al_str(b); }, [&]() { return al_cat(al_str(b), al_cat("_", al_str(step))); });
      const auto sole_jump = ((k == int64_t{0}) &&
        (slen == n) &&
        (!al_is_null(term)) &&
        al_equal(al_str(xa_air_term_op(term)), "jump") &&
        al_is_pair(targs) &&
        al_is_null(al_tail(targs)) &&
        al_eq(xa_air_v_op_tag(al_head(targs)), al_sym("blk-ref")) &&
        (xa_air_ipa_get_cnt(uses, dst) == xa_air_ptw_count_var_ops(xa_air_v_op_arg2(al_head(targs)), dst, int64_t{0})));
      if (al_truthy(sole_jump)) {
        const auto jbn = xa_air_v_op_arg1(al_head(targs));
        const auto jargs = xa_air_opt_subst_ops(
          xa_air_v_op_arg2(al_head(targs)),
          al_put(AlMap{}, dst, v_op),
          nullptr
        );
        const auto er = xa_air_ptw_build_exp_blks(
          m,
          xa_air_blk_name(blk),
          (al_is_null(acc) ? b : int64_t{0}),
          pfx,
          fs,
          jbn,
          jargs
        );
        if (al_is_null(acc)) {
          return er;
        } else {
          const auto rs = xa_append_fast(al_reverse(acc), al_cons(al_head(er), al_tail(er)));
          return al_cons(al_head(rs), al_tail(rs));
        }
      } else {
        const auto ct_nm = xa_air_ptw_nm_p(pfx, "ct", fs);
        const auto copy_i = xa_air_mk_inst(
          al_list(al_list(dst, "val")),
          "h.refine",
          al_list(
            v_op,
            al_list(al_sym("imm-fact"), al_list("kind", xa_air_ptw_kind_str(al_nth(int64_t{2}, m))))
          ),
          nullptr,
          nullptr,
          nullptr
        );
        const auto ct_ins = xa_air_list_to_vec(al_cons(copy_i, xa_air_ptw_inst_slice(insts, al_fx_add(k, slen), n, nullptr)));
        const auto ct_blk = xa_air_mk_blk(int64_t{0}, ct_nm, nullptr, ct_ins, term, al_list("cold"));
        const auto vnm = xa_air_pwf_var(v_op);
        const auto st1 = al_put(st, dst, al_get(st, vnm));
        if (k == int64_t{0}) {
          const auto er = xa_air_ptw_build_exp_blks(
            m,
            xa_air_blk_name(blk),
            (al_is_null(acc) ? b : int64_t{0}),
            pfx,
            fs,
            ct_nm,
            nullptr
          );
          return xa_air_ptw_split_cold_loop(
            ct_blk,
            b,
            st1,
            uses,
            valtbl,
            pfx,
            al_fx_add(step, int64_t{1}),
            xa_rev_prepend(al_cons(al_head(er), al_tail(er)), acc)
          );
        } else {
          const auto en_nm = xa_air_ptw_nm_p(pfx, "en", fs);
          const auto hd_blk = xa_air_mk_blk(
            (al_is_null(acc) ? b : int64_t{0}),
            xa_air_blk_name(blk),
            nullptr,
            xa_air_list_to_vec(xa_air_ptw_inst_slice(insts, int64_t{0}, k, nullptr)),
            xa_air_mk_term(
              "jump",
              al_list(al_list(al_sym("blk-ref"), en_nm, nullptr)),
              nullptr,
              nullptr
            ),
            xa_air_blk_attrs(blk)
          );
          const auto er = xa_air_ptw_build_exp_blks(m, en_nm, int64_t{0}, pfx, fs, ct_nm, nullptr);
          return xa_air_ptw_split_cold_loop(
            ct_blk,
            b,
            st1,
            uses,
            valtbl,
            pfx,
            al_fx_add(step, int64_t{1}),
            xa_rev_prepend(al_cons(hd_blk, al_cons(al_head(er), al_tail(er))), acc)
          );
        }
      }
    }
  }
}

/// Generalized cold FBIP block splitter/expander: handles 1-inst, 4-inst fbox, prefix-sunk, and cfg-dce-merged
/// cold blocks (up to 16 splits/block), returning `(head-blk . extra-blks)` or nil when no expansion applies.
[[nodiscard]] AlVal xa_air_ptw_split_cold_blk(auto blk, int64_t b, auto b_st, auto uses, auto valtbl, auto pfx, int64_t step) {
  return xa_air_ptw_split_cold_loop(blk, b, b_st, uses, valtbl, pfx, step, nullptr);
}

/// Expand all proven cold FBIP blocks across `blocks[b..nb)` using `xa-air-ptw-split-cold-blk`.
[[nodiscard]] AlVal xa_air_ptw_inline_cold_blks_ex(auto blocks, int64_t b, int64_t nb, auto name_st, auto uses, auto valtbl, auto pfx, auto acc, auto extra) {
  if (b >= nb) {
    return xa_air_list_to_vec(xa_append_fast(al_reverse(acc), extra));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto b_st = al_get(name_st, xa_air_blk_name(blk));
    const auto er = xa_air_ptw_split_cold_blk(blk, b, b_st, uses, valtbl, pfx, int64_t{0});
    if (al_is_null(er)) {
      return xa_air_ptw_inline_cold_blks_ex(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        name_st,
        uses,
        valtbl,
        pfx,
        al_cons(blk, acc),
        extra
      );
    } else {
      return xa_air_ptw_inline_cold_blks_ex(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        name_st,
        uses,
        valtbl,
        pfx,
        al_cons(al_head(er), acc),
        xa_append_fast(extra, al_tail(er))
      );
    }
  }
}

/// Compute block-name -> entry-state map from converged `exits`, `preds`, `est`, and `deadf`.
[[nodiscard]] AlVal xa_air_ptw_name_entries(auto blocks, int64_t i, int64_t nb, auto preds, auto exits, auto est, auto deadf, auto acc) {
  if (i >= nb) {
    return acc;
  } else if (al_has(deadf, i)) {
    return xa_air_ptw_name_entries(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      preds,
      exits,
      est,
      deadf,
      acc
    );
  } else {
    const auto blk = al_vec_ref(blocks, i);
    const auto es = al_get(preds, i);
    const auto bps = xa_air_blk_params(blk);
    const auto st0 = [&]() -> AlVal {
      if ((i == int64_t{0}) && al_is_null(es)) {
        return est;
      } else if (i == int64_t{0}) {
        return al_tail(xa_air_ptw_join_edges(es, exits, bps, est, AlMap{}, nullptr, true, deadf));
      } else {
        const auto jr = xa_air_ptw_join_edges(es, exits, bps, AlMap{}, AlMap{}, true, true, deadf);
        return xa_air_r2m_merge_map(
          al_map_keys(al_tail(jr)),
          al_tail(jr),
          xa_air_ptw_kill_params(bps, al_head(jr))
        );
      }
    }();
    return xa_air_ptw_name_entries(
      blocks,
      al_fx_add(i, int64_t{1}),
      nb,
      preds,
      exits,
      est,
      deadf,
      al_if((al_len(st0) > int64_t{0}), [&]() { return al_put(acc, xa_air_blk_name(blk), st0); }, [&]() { return acc; })
    );
  }
}

/// Scan one reachable body block `insts[i..n)` for `lv-wdisp` safety, allowing expandable cold FBIP setters.
// local
[[nodiscard]] AlVal xa_air_opt_loop_wf_scan_insts(auto insts, int64_t i, int64_t n, auto cold_p, auto uses, auto valtbl, auto exp_calls, auto exp_reqs, auto has_exp) {
  if (i >= n) {
    return al_list(true, exp_calls, exp_reqs, has_exp);
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    if (al_truthy(xa_air_pwf_safe_inst_p(ins))) {
      return xa_air_opt_loop_wf_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cold_p,
        uses,
        valtbl,
        exp_calls,
        exp_reqs,
        has_exp
      );
    } else if (al_equal(op, "call.rt") &&
      (al_truthy(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(args))) ||
        al_truthy(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(args))))) {
      return xa_air_opt_loop_wf_scan_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cold_p,
        uses,
        valtbl,
        exp_calls,
        exp_reqs,
        has_exp
      );
    } else if (al_truthy(cold_p)) {
      const auto fb = xa_air_ptw_match_fbox_at(insts, i, n, uses);
      if ((!al_is_null(fb)) && (!(al_is_null(xa_air_pwf_var(al_nth(int64_t{1}, fb)))))) {
        return xa_air_opt_loop_wf_scan_insts(
          insts,
          al_fx_add(i, int64_t{4}),
          n,
          cold_p,
          uses,
          valtbl,
          al_put(exp_calls, al_nth(int64_t{4}, fb), al_nth(int64_t{1}, fb)),
          al_cons(al_cons(xa_air_pwf_var(al_nth(int64_t{1}, fb)), al_nth(int64_t{0}, fb)), exp_reqs),
          true
        );
      } else {
        const auto f1 = xa_air_ptw_match_fbip1_at(insts, i, valtbl);
        if ((!al_is_null(f1)) && (!(al_is_null(xa_air_pwf_var(al_nth(int64_t{2}, f1)))))) {
          return xa_air_opt_loop_wf_scan_insts(
            insts,
            al_fx_add(i, int64_t{1}),
            n,
            cold_p,
            uses,
            valtbl,
            al_put(exp_calls, al_nth(int64_t{5}, f1), al_nth(int64_t{2}, f1)),
            al_cons(al_cons(xa_air_pwf_var(al_nth(int64_t{2}, f1)), al_nth(int64_t{1}, f1)), exp_reqs),
            true
          );
        } else {
          return al_sym("no");
        }
      }
    } else {
      return al_sym("no");
    }
  }
}

/// True when terminator `term` is safe inside a writable-versioned loop body.
// local
[[nodiscard]] AlVal xa_air_opt_loop_wf_term_ok_p(auto term) {
  const auto top = al_if(al_is_null(term), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(term)); });
  return (al_equal(top, "jump") ||
    al_equal(top, "br") ||
    al_equal(top, "switch") ||
    al_equal(top, "ret") ||
    al_equal(top, "trap") ||
    al_equal(top, "unreachable") ||
    al_equal(top, "tailcall"));
}

/// Scan all reachable body blocks `ids` for `lv-wdisp` safety + expandable cold FBIP blocks; returns `(exp-blks exp-calls exp-reqs)` or `'no`.
[[nodiscard]] AlVal xa_air_opt_loop_wf_scan_rs(auto ids, auto blocks, auto uses, auto valtbl, auto exp_blks, auto exp_calls, auto exp_reqs) {
  if (al_is_null(ids)) {
    return al_list(exp_blks, exp_calls, exp_reqs);
  } else {
    const auto b = al_head(ids);
    const auto blk = al_vec_ref(blocks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto cold_p = al_and(
      xa_air_v_has_attr_p(at, "cold"),
      [&]() -> AlVal {
        return al_is_null(xa_air_blk_params(blk));
      }
    );
    if (al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      (!al_truthy(xa_air_opt_loop_wf_term_ok_p(xa_air_blk_term(blk))))) {
      return al_sym("no");
    } else {
      const auto insts = xa_air_blk_insts(blk);
      const auto r = xa_air_opt_loop_wf_scan_insts(
        insts,
        int64_t{0},
        al_len(insts),
        cold_p,
        uses,
        valtbl,
        exp_calls,
        exp_reqs,
        nullptr
      );
      if (al_eq(r, al_sym("no"))) {
        return al_sym("no");
      } else {
        return xa_air_opt_loop_wf_scan_rs(
          al_tail(ids),
          blocks,
          uses,
          valtbl,
          al_if(al_truthy(al_nth(int64_t{3}, r)), [&]() { return al_put(exp_blks, b, true); }, [&]() { return exp_blks; }),
          al_nth(int64_t{1}, r),
          al_nth(int64_t{2}, r)
        );
      }
    }
  }
}

/// O(N) memoized identity worklist resolving `ws` to one common length-stable header param `hp`, stepping through `exp-calls`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_ident_ex_wl(auto ws, auto lp, auto fx, auto rs, auto exp_calls, auto seen, auto hp, int64_t n) {
  if (al_is_null(ws)) {
    return hp;
  } else if ((n > int64_t{256}) || (!al_truthy(xa_air_opt_licm_var_p(al_head(ws))))) {
    return nullptr;
  } else {
    const auto vn = al_nth(int64_t{1}, al_head(ws));
    if (al_has(seen, vn)) {
      return xa_air_opt_loop_ident_ex_wl(al_tail(ws), lp, fx, rs, exp_calls, seen, hp, n);
    } else {
      const auto site = xa_air_opt_licm_site(vn, al_at_c<2>(fx), al_at_c<0>(fx));
      const auto b = al_if(al_is_pair(site), [&]() { return al_nth(int64_t{0}, site); }, [&]() { return nullptr; });
      const auto ins = al_if(al_is_pair(site), [&]() { return al_nth(int64_t{1}, site); }, [&]() { return nullptr; });
      if (al_is_null(b)) {
        return nullptr;
      } else if (!al_is_null(ins)) {
        const auto op = xa_air_opt_licm_opstr(xa_air_inst_op(ins));
        const auto args = xa_air_inst_args(ins);
        const auto ec = al_get(exp_calls, vn);
        if (!al_is_null(ec)) {
          return xa_air_opt_loop_ident_ex_wl(
            al_cons(ec, al_tail(ws)),
            lp,
            fx,
            rs,
            exp_calls,
            al_put(seen, vn, true),
            hp,
            al_fx_add(n, int64_t{1})
          );
        } else if ((al_equal(op, "l.copy") || al_equal(op, "h.refine")) && al_is_pair(args)) {
          return xa_air_opt_loop_ident_ex_wl(
            al_cons(al_head(args), al_tail(ws)),
            lp,
            fx,
            rs,
            exp_calls,
            al_put(seen, vn, true),
            hp,
            al_fx_add(n, int64_t{1})
          );
        } else if (al_equal(op, "l.select") && (xa_list_len(args) == int64_t{3})) {
          return xa_air_opt_loop_ident_ex_wl(
            al_cons(al_nth(int64_t{1}, args), al_cons(al_nth(int64_t{2}, args), al_tail(ws))),
            lp,
            fx,
            rs,
            exp_calls,
            al_put(seen, vn, true),
            hp,
            al_fx_add(n, int64_t{1})
          );
        } else {
          return nullptr;
        }
      } else if (b == al_at_c<0>(lp)) {
        if (!al_is_null(hp)) {
          if (al_equal(hp, vn)) {
            return xa_air_opt_loop_ident_ex_wl(al_tail(ws), lp, fx, rs, exp_calls, seen, hp, n);
          } else {
            return nullptr;
          }
        } else if (al_truthy(xa_air_opt_loop_lenstable_p(vn, lp, fx))) {
          return xa_air_opt_loop_ident_ex_wl(al_tail(ws), lp, fx, rs, exp_calls, seen, vn, n);
        } else {
          return nullptr;
        }
      } else if (!(al_has(al_at_c<1>(lp), b))) {
        return nullptr;
      } else {
        const auto blk = al_vec_ref(al_at_c<0>(fx), b);
        const auto as = xa_air_opt_loop_in_args(
          xa_air_opt_loop_param_idx(xa_air_blk_params(blk), vn, int64_t{0}),
          xa_air_opt_licm_body_order(al_get(al_at_c<3>(fx), b), rs, nullptr),
          al_at_c<0>(fx),
          xa_air_blk_name(blk),
          nullptr
        );
        if (al_eq(as, al_sym("no")) || al_is_null(as)) {
          return nullptr;
        } else {
          return xa_air_opt_loop_ident_ex_wl(
            xa_append_fast(as, al_tail(ws)),
            lp,
            fx,
            rs,
            exp_calls,
            al_put(seen, vn, true),
            hp,
            al_fx_add(n, int64_t{1})
          );
        }
      }
    }
  }
}

/// Resolve every `(vnm . rk)` in `reqs` (setter sites + cold FBIP blocks) to length-stable `hps` (<= 4) with exact kind facts.
[[nodiscard]] AlVal xa_air_opt_loop_wf_hps_ex(auto reqs, auto lp, auto fx, auto rs, auto exp_calls, auto acc, auto kmap) {
  if (al_is_null(reqs)) {
    if (al_is_null(acc)) {
      return al_sym("no");
    } else {
      return al_cons(acc, kmap);
    }
  } else {
    const auto req = al_head(reqs);
    const auto vnm = al_head(req);
    const auto rk = al_tail(req);
    const auto kstr = xa_air_ptw_kind_str(rk);
    const auto hp = [&]() -> AlVal {
      if (al_is_null(kstr)) {
        return nullptr;
      } else {
        return xa_air_opt_loop_ident_ex_wl(
          al_list(al_list(al_sym("var"), vnm)),
          lp,
          fx,
          rs,
          exp_calls,
          AlMap{},
          nullptr,
          int64_t{0}
        );
      }
    }();
    const auto k = [&]() -> AlVal {
      if (al_is_null(hp)) {
        return int64_t{-1};
      } else {
        return xa_air_opt_loop_param_idx(
          xa_air_blk_params(al_vec_ref(al_at_c<0>(fx), al_at_c<0>(lp))),
          hp,
          int64_t{0}
        );
      }
    }();
    const auto la = al_if((k < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_nth(k, al_at_c<6>(lp)); });
    const auto la_ok = al_and(
      (!al_is_null(hp)),
      [&]() -> AlVal {
        return al_and(
          xa_air_opt_licm_var_p(la),
          [&]() -> AlVal {
            return al_equal([&]() -> AlVal {
              if (al_equal(al_nth(int64_t{1}, la), hp)) {
                return hp;
              } else {
                return xa_air_opt_loop_ident_ex_wl(
                  al_list(la),
                  lp,
                  fx,
                  rs,
                  exp_calls,
                  AlMap{},
                  nullptr,
                  int64_t{0}
                );
              }
            }(), hp);
          }
        );
      }
    );
    const auto kind_ok = al_and(
      la_ok,
      [&]() -> AlVal {
        return xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(hp, al_at_c<2>(fx)), kstr);
      }
    );
    const auto old_k = al_if(al_truthy(kind_ok), [&]() { return al_get(kmap, hp); }, [&]() { return nullptr; });
    if ((!al_truthy(kind_ok)) || ((!al_is_null(old_k)) && (!(al_eq(old_k, rk))))) {
      return al_sym("no");
    } else if (!al_is_null(old_k)) {
      return xa_air_opt_loop_wf_hps_ex(al_tail(reqs), lp, fx, rs, exp_calls, acc, kmap);
    } else if (al_len(kmap) >= int64_t{4}) {
      return al_sym("no");
    } else {
      return xa_air_opt_loop_wf_hps_ex(
        al_tail(reqs),
        lp,
        fx,
        rs,
        exp_calls,
        al_cons(hp, acc),
        al_put(kmap, hp, rk)
      );
    }
  }
}

/// Collect `(v . kind)` requirements from setter sites `sites` onto `acc`.
[[nodiscard]] AlVal xa_air_opt_loop_wf_site_reqs(auto sites, auto acc) {
  if (al_is_null(sites)) {
    return acc;
  } else {
    return xa_air_opt_loop_wf_site_reqs(
      al_tail(sites),
      al_cons(al_cons(al_nth(int64_t{4}, al_head(sites)), al_nth(int64_t{5}, al_head(sites))), acc)
    );
  }
}

/// True when no key in map `m` starts with `pfx`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_pfx_free_m(auto m, auto pfx) {
  return xa_air_opt_bw_pfx_free_m(m, pfx);
}

/// Pick a fresh `"lvw<k>_"` prefix absent from `blkidx`, `valtbl`, and `taken`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_lvw_pfx(int64_t k, auto blkidx, auto valtbl, auto taken) {
  const auto p = al_cat("lvw", al_cat(al_str(k), "_"));
  if (al_truthy(xa_air_opt_loop_pfx_free_m(blkidx, p)) &&
    al_truthy(xa_air_opt_loop_pfx_free_m(valtbl, p)) &&
    al_truthy(xa_air_opt_loop_pfx_free_m(taken, p))) {
    return p;
  } else {
    return xa_air_opt_loop_lvw_pfx(al_fx_add(k, int64_t{1}), blkidx, valtbl, taken);
  }
}

/// Build cloned `c-bst` (`cloned_v -> (rk . hp)`) from `exp-reqs`, `vmap`, and `kmap`.
// local
[[nodiscard]] AlVal xa_air_opt_loop_wf_clone_st(auto exp_reqs, auto vmap, auto lp, auto fx, auto rs, auto exp_calls, auto kmap, auto acc) {
  if (al_is_null(exp_reqs)) {
    return acc;
  } else {
    const auto req = al_head(exp_reqs);
    const auto ov = al_head(req);
    const auto rk = al_tail(req);
    const auto hp = xa_air_opt_loop_ident_ex_wl(
      al_list(al_list(al_sym("var"), ov)),
      lp,
      fx,
      rs,
      exp_calls,
      AlMap{},
      nullptr,
      int64_t{0}
    );
    const auto cv0 = al_get(vmap, ov);
    const auto cv = al_if(al_is_null(cv0), [&]() { return ov; }, [&]() { return xa_air_pwf_var(cv0); });
    return xa_air_opt_loop_wf_clone_st(
      al_tail(exp_reqs),
      vmap,
      lp,
      fx,
      rs,
      exp_calls,
      kmap,
      al_if((al_is_str(cv) && (!al_is_null(hp)) && al_eq(al_get(kmap, hp), rk)), [&]() { return al_put(acc, cv, al_cons(rk, hp)); }, [&]() { return acc; })
    );
  }
}

/// Copy `"fix"` facts across `vmap` into cloned `valtbl` so `rt_fbip_i64_vec_set` expansion sees cloned `fix` vars.
// local
[[nodiscard]] AlVal xa_air_opt_loop_wf_clone_vt(auto ks, auto vmap, auto vt0, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto ov = al_head(ks);
    const auto cv0 = al_get(vmap, ov);
    const auto cv = al_if(al_is_null(cv0), [&]() { return nullptr; }, [&]() { return xa_air_pwf_var(cv0); });
    const auto ent = al_get(vt0, ov);
    return xa_air_opt_loop_wf_clone_vt(
      al_tail(ks),
      vmap,
      vt0,
      al_if((al_is_str(cv) && al_is_pair(ent)), [&]() { return al_put(acc, cv, ent); }, [&]() { return acc; })
    );
  }
}

/// True when any instruction in `blks` still calls an `rt_fbip_*_vec_set` routine (fail-closed expansion check).
// local
[[nodiscard]] AlVal xa_air_opt_loop_has_fbip_blks_p(auto blks) {
  if (al_is_null(blks)) {
    return nullptr;
  } else {
    const auto ins = xa_air_blk_insts(al_head(blks));
    const auto n = al_len(ins);
    if (al_truthy(xa_air_opt_loop_has_fbip_insts_p(ins, int64_t{0}, n))) {
      return true;
    } else {
      return xa_air_opt_loop_has_fbip_blks_p(al_tail(blks));
    }
  }
}

/// True when any instruction in `ins[i..n)` calls an `rt_fbip_*_vec_set` runtime routine.
// local
[[nodiscard]] AlVal xa_air_opt_loop_has_fbip_insts_p(auto ins, int64_t i, int64_t n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto in0 = al_vec_ref(ins, i);
    if (al_equal(xa_air_pwf_op(in0), "call.rt") &&
      al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(xa_air_inst_args(in0))))) {
      return true;
    } else {
      return xa_air_opt_loop_has_fbip_insts_p(ins, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Walk cloned blocks `cblks`, expanding every block in `cm` via `xa-air-ptw-split-cold-blk` (fails closed -> `'fail`).
// local
[[nodiscard]] AlVal xa_air_opt_loop_wf_exp_walk(auto cblks, auto cm, auto c_bst, auto uses, auto vt, auto pfx, int64_t bid, auto acc, auto extra) {
  if (al_is_null(cblks)) {
    return xa_append_fast(al_reverse(acc), extra);
  } else {
    const auto blk = al_head(cblks);
    const auto bn = xa_air_blk_name(blk);
    if (!(al_has(cm, bn))) {
      return xa_air_opt_loop_wf_exp_walk(
        al_tail(cblks),
        cm,
        c_bst,
        uses,
        vt,
        pfx,
        al_fx_add(bid, int64_t{1}),
        al_cons(blk, acc),
        extra
      );
    } else {
      const auto er = xa_air_ptw_split_cold_blk(blk, bid, c_bst, uses, vt, pfx, int64_t{0});
      if (al_is_null(er) ||
        al_truthy(xa_air_opt_loop_has_fbip_blks_p(al_cons(al_head(er), al_tail(er))))) {
        return al_sym("fail");
      } else {
        return xa_air_opt_loop_wf_exp_walk(
          al_tail(cblks),
          cm,
          c_bst,
          uses,
          vt,
          pfx,
          al_fx_add(bid, int64_t{1}),
          al_cons(al_head(er), acc),
          xa_append_fast(extra, al_tail(er))
        );
      }
    }
  }
}

/// Map original block ids `ids` through `blocks` and `bmap` into a set of cloned block names.
// local
[[nodiscard]] AlVal xa_air_opt_loop_wf_clone_bset(auto ids, auto blocks, auto bmap, auto acc) {
  if (al_is_null(ids)) {
    return acc;
  } else {
    const auto cn = al_get(bmap, xa_air_blk_name(al_vec_ref(blocks, al_head(ids))));
    return xa_air_opt_loop_wf_clone_bset(
      al_tail(ids),
      blocks,
      bmap,
      al_if(al_is_null(cn), [&]() { return acc; }, [&]() { return al_put(acc, cn, true); })
    );
  }
}

/// Expand reachable cold FBIP blocks in fast-clone `cblks` under writable plan `wf`; returns expanded `cblks` or `'fail`.
[[nodiscard]] AlVal xa_air_opt_loop_wf_expand_clone(auto cblks, auto wf, auto lp, auto fx, auto blocks, auto bmap, auto vmap, auto taken) {
  const auto exp_blks = al_nth(int64_t{4}, wf);
  if (al_is_null(exp_blks) || (al_len(exp_blks) == int64_t{0})) {
    return cblks;
  } else {
    const auto cv = xa_air_list_to_vec(cblks);
    const auto uses = xa_air_pwf_uses(cv, int64_t{0}, al_len(cv), AlMap{});
    const auto vt = xa_air_opt_loop_wf_clone_vt(al_map_keys(vmap), vmap, al_at_c<2>(fx), al_at_c<2>(fx));
    const auto c_bst = xa_air_opt_loop_wf_clone_st(
      al_nth(int64_t{7}, wf),
      vmap,
      lp,
      fx,
      al_nth(int64_t{8}, wf),
      al_nth(int64_t{5}, wf),
      al_nth(int64_t{6}, wf),
      AlMap{}
    );
    const auto cm = xa_air_opt_loop_wf_clone_bset(al_map_keys(exp_blks), blocks, bmap, AlMap{});
    const auto pfx = xa_air_opt_loop_lvw_pfx(int64_t{0}, al_at_c<1>(fx), al_at_c<2>(fx), taken);
    return xa_air_opt_loop_wf_exp_walk(
      cblks,
      cm,
      c_bst,
      uses,
      vt,
      pfx,
      int64_t{0},
      nullptr,
      nullptr
    );
  }
}

/// True when `fn` is already a whole-function zero-alloc leaf PTW candidate (PTW hoists writability at function entry
/// without duplicating the loop inside the wrapper or blocking `uiv_` induction-variable descaling).
// local
[[nodiscard]] AlVal xa_air_opt_loop_wbce_ptw_insts_p(auto insts, int64_t i, int64_t n, auto cold_p, auto uses) {
  if (i >= n) {
    return true;
  } else {
    const auto ins = al_vec_ref(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    if (al_truthy(xa_air_pwf_safe_inst_p(ins)) || al_truthy(xa_air_ptw_ovf_alu_p(op))) {
      return xa_air_opt_loop_wbce_ptw_insts_p(insts, al_fx_add(i, int64_t{1}), n, cold_p, uses);
    } else if (al_equal(op, "call.rt") &&
      al_truthy([&]() -> AlVal {
        const auto rtn = xa_air_v_callee_name(args);
        return al_or(
          xa_air_ptw_trap_rt_p(rtn),
          [&]() -> AlVal {
            return al_or(xa_air_ptw_fbip_rt_p(rtn), [&]() -> AlVal { return xa_air_ptw_ro_rt_p(rtn); });
          }
        );
      }())) {
      return xa_air_opt_loop_wbce_ptw_insts_p(insts, al_fx_add(i, int64_t{1}), n, cold_p, uses);
    } else if (al_truthy(cold_p) && (!(al_is_null(xa_air_ptw_match_fbox_at(insts, i, n, uses))))) {
      return xa_air_opt_loop_wbce_ptw_insts_p(insts, al_fx_add(i, int64_t{4}), n, cold_p, uses);
    } else {
      return nullptr;
    }
  }
}

/// True when every block in `blocks[b..nb)` is a safe zero-alloc leaf block for whole-function PTW hoisting.
// local
[[nodiscard]] AlVal xa_air_opt_loop_wbce_ptw_blks_p(auto blocks, int64_t b, int64_t nb, auto uses) {
  if (b >= nb) {
    return true;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto at = xa_air_blk_attrs(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto top = al_if(al_is_null(tm), [&]() { return ""; }, [&]() { return al_str(xa_air_term_op(tm)); });
    const auto cold_p = al_and(
      xa_air_v_has_attr_p(at, "cold"),
      [&]() -> AlVal {
        return al_is_null(xa_air_blk_params(blk));
      }
    );
    if (al_truthy(xa_air_v_has_attr_p(at, "handler")) ||
      (!(al_equal(top, "jump") ||
        al_equal(top, "br") ||
        al_equal(top, "switch") ||
        al_equal(top, "ret") ||
        al_equal(top, "trap") ||
        al_equal(top, "unreachable")))) {
      return nullptr;
    } else {
      const auto ins = xa_air_blk_insts(blk);
      if (al_truthy(xa_air_opt_loop_wbce_ptw_insts_p(ins, int64_t{0}, al_len(ins), cold_p, uses))) {
        return xa_air_opt_loop_wbce_ptw_blks_p(blocks, al_fx_add(b, int64_t{1}), nb, uses);
      } else {
        return nullptr;
      }
    }
  }
}

/// Skip pre-PTW `'wbce` loop duplication when `fn` is already a self-contained zero-alloc leaf PTW candidate.
[[nodiscard]] AlVal xa_air_opt_loop_wbce_skip_ptw_p(auto fn) {
  const auto nm = xa_air_fn_name(fn);
  const auto nl = al_len(nm);
  const auto at = xa_air_fn_attrs(fn);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  return al_and(
    (nb >= int64_t{2}),
    [&]() -> AlVal {
      return al_and(
        xa_air_v_has_attr_p(at, "loop-opt"),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_air_v_has_attr_p(at, "entry")))),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xa_air_v_has_attr_p(at, "wproof-calls")))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))),
                        [&]() -> AlVal {
                          return al_and(
                            (!al_truthy(xa_air_ptw_forbid_attr_p(fn))),
                            [&]() -> AlVal {
                              return al_and(
                                (!((nl >= int64_t{5}) && al_string_eq_at(nm, al_fx_sub(nl, int64_t{5}), "__pwf"))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!al_truthy(xa_air_ptw_has_pfx_p(al_map_keys(xa_air_fn_blkidx(fn))))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!al_truthy(xa_air_ptw_has_pfx_p(al_map_keys(xa_air_fn_valtbl(fn))))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!(al_is_null(xa_air_ptw_pick_params(
                                              xa_air_blk_params(al_at_c<0>(blocks)),
                                              int64_t{0},
                                              int64_t{8},
                                              nullptr
                                            )))),
                                            [&]() -> AlVal {
                                              return xa_air_opt_loop_wbce_ptw_blks_p(
                                                blocks,
                                                int64_t{0},
                                                nb,
                                                xa_air_pwf_uses(blocks, int64_t{0}, nb, AlMap{})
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
              );
            }
          );
        }
      );
    }
  );
}

/// IV-free writable-only loop versioning (`'wbce`) for non-counted/indirect loops: hoists `sandbox != 2`,
/// `rt_w1d_vec_writable`, and pairwise disjointness into one `lv-wdisp` block and expands cold FBIP blocks in the clone.
[[nodiscard]] AlVal xa_air_opt_loop_wbce(auto fn, auto fx, auto lp) {
  const auto wf = xa_air_opt_loop_wf_plan(fx, lp, nullptr, nullptr, nullptr);
  if (al_is_null(wf)) {
    return nullptr;
  } else {
    const auto blocks = al_at_c<0>(fx);
    const auto rg = xa_air_opt_loop_region(lp, fx);
    const auto defs = xa_air_opt_loop_defs(al_tail(rg), blocks, AlMap{});
    const auto us = al_map_keys(xa_air_opt_loop_out_uses(blocks, int64_t{0}, al_len(blocks), al_head(rg), defs, AlMap{}));
    const auto lc = al_if(al_list_empty(us), [&]() { return al_cons(AlMap{}, AlMap{}); }, [&]() { return xa_air_opt_loop_lcssa_multi(lp, fx, rg, defs, AlMap{}); });
    if (al_eq(lc, al_sym("no"))) {
      return nullptr;
    } else {
      const auto dk = xa_air_opt_loop_disp(lp, fx, al_tail(lc));
      const auto wc = xa_air_opt_loop_wf_conds(
        wf,
        al_at_c<2>(dk),
        xa_air_opt_loop_ms(al_at_c<3>(dk)),
        nullptr,
        fx
      );
      const auto ok = al_if(al_is_null(wc), [&]() { return nullptr; }, [&]() { return xa_air_opt_loop_all(al_head(wc), al_tail(wc), fx); });
      if (al_is_null(ok)) {
        return nullptr;
      } else {
        const auto ms = al_tail(ok);
        const auto cl = xa_air_opt_loop_clone(
          xa_air_opt_loop_cur_blks(al_tail(rg), al_head(lc), blocks, nullptr),
          fx,
          "_lf",
          al_at_c<1>(ms)
        );
        const auto bmap = al_at_c<1>(cl);
        const auto hn = al_at_c<5>(lp);
        const auto fh = al_get(bmap, hn);
        const auto cb1 = xa_air_opt_loop_wf_force(
          al_nth(int64_t{0}, wf),
          al_at_c<0>(cl),
          blocks,
          bmap,
          al_nth(int64_t{3}, wf)
        );
        const auto cb2 = xa_air_opt_loop_wf_expand_clone(
          cb1,
          wf,
          lp,
          fx,
          blocks,
          bmap,
          al_at_c<2>(cl),
          al_at_c<3>(cl)
        );
        if (al_eq(cb2, al_sym("fail"))) {
          return nullptr;
        } else {
          const auto cb3 = xa_air_opt_loop_mark_fh(cb2, fh);
          const auto dps = xa_air_sroa_param_vars(al_at_c<1>(dk), nullptr);
          const auto d1 = xa_air_mk_blk(
            int64_t{-1},
            al_at_c<0>(dk),
            al_at_c<1>(dk),
            xa_air_list_to_vec(al_reverse(al_at_c<0>(ms))),
            xa_air_mk_term(
              "br",
              al_list(
                al_head(ok),
                al_list(al_sym("blk-ref"), fh, dps),
                al_list(al_sym("blk-ref"), hn, dps)
              ),
              nullptr,
              nullptr
            ),
            al_list("lv-wdisp")
          );
          return al_cons(xa_air_opt_loop_assemble(fn, fx, lp, al_head(lc), al_cons(d1, cb3), al_at_c<0>(dk)), al_list(hn, fh));
        }
      }
    }
  }
}

/// True when any block in `blocks[b..nb)` has a `"handler"` attribute.
// local
[[nodiscard]] AlVal xa_air_ptw_root_has_handler_p(auto blocks, int64_t b, int64_t nb) {
  if (b >= nb) {
    return nullptr;
  } else if (al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(al_vec_ref(blocks, b)), "handler"))) {
    return true;
  } else {
    return xa_air_ptw_root_has_handler_p(blocks, al_fx_add(b, int64_t{1}), nb);
  }
}

/// True when any instruction or tailcall in `blocks[b..nb)` directly calls a function in `twins`.
// local
[[nodiscard]] AlVal xa_air_ptw_root_has_twin_call_p(auto blocks, int64_t b, int64_t nb, auto twins) {
  if ((b >= nb) || (al_len(twins) == int64_t{0})) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ins = xa_air_blk_insts(blk);
    const auto tm = xa_air_blk_term(blk);
    const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto tc_hit = ((!al_is_null(tm)) &&
      al_equal(al_str(xa_air_term_op(tm)), "tailcall") &&
      al_is_pair(ta) &&
      al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("imm-sym")) &&
      al_has(twins, al_str(xa_air_v_op_arg1(al_head(ta)))));
    if (al_truthy(tc_hit) ||
      al_truthy(xa_air_ptw_root_insts_twin_p(ins, int64_t{0}, xa_air_v_ninsts(ins), twins))) {
      return true;
    } else {
      return xa_air_ptw_root_has_twin_call_p(blocks, al_fx_add(b, int64_t{1}), nb, twins);
    }
  }
}

/// True when any direct `call` in `insts[i..n)` targets a function present in `twins`.
// local
[[nodiscard]] AlVal xa_air_ptw_root_insts_twin_p(auto insts, int64_t i, int64_t n, auto twins) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto in0 = xa_air_v_inst_at(insts, i);
    const auto as = xa_air_inst_args(in0);
    if (al_equal(xa_air_pwf_op(in0), "call") &&
      al_is_pair(as) &&
      al_eq(xa_air_v_op_tag(al_head(as)), al_sym("imm-sym")) &&
      al_has(twins, al_str(xa_air_v_op_arg1(al_head(as))))) {
      return true;
    } else {
      return xa_air_ptw_root_insts_twin_p(insts, al_fx_add(i, int64_t{1}), n, twins);
    }
  }
}

/// Discovery-only kill-on-unsafe transfer for root PTW candidates (`env = (twins ro-fns retp ext-tc)`).
// local
[[nodiscard]] AlVal xa_air_ptw_root_prov_insts(auto insts, int64_t i, int64_t n, auto cold_ok, auto st, auto env, auto uses, auto valtbl) {
  if ((i >= n) || (al_len(st) == int64_t{0})) {
    return st;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dst = xa_air_pwf_dst(ins);
    const auto twins = al_nth(int64_t{0}, env);
    const auto ro_fns = al_nth(int64_t{1}, env);
    const auto retp = al_nth(int64_t{2}, env);
    const auto ext_tc = al_nth(int64_t{3}, env);
    const auto fb = al_if((al_truthy(cold_ok) && (i < int64_t{64})), [&]() { return xa_air_ptw_match_fbox_at(insts, i, n, uses); }, [&]() { return nullptr; });
    if (!al_is_null(fb)) {
      const auto v = xa_air_pwf_var(al_nth(int64_t{1}, fb));
      const auto ve = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
      if (!al_is_null(ve)) {
        return xa_air_ptw_root_prov_insts(
          insts,
          al_fx_add(i, int64_t{4}),
          n,
          cold_ok,
          al_put(st, al_nth(int64_t{4}, fb), ve),
          env,
          uses,
          valtbl
        );
      } else {
        return AlMap{};
      }
    } else if (al_equal(op, "l.copy") || al_equal(op, "h.refine")) {
      const auto v = al_if(al_is_pair(args), [&]() { return xa_air_pwf_var(al_head(args)); }, [&]() { return nullptr; });
      const auto vk = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
      return xa_air_ptw_root_prov_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cold_ok,
        [&]() -> AlVal {
          if (al_is_null(dst)) {
            return st;
          } else if (al_is_null(vk)) {
            return xa_air_pwf_kill(st, dst);
          } else {
            return al_put(st, dst, vk);
          }
        }(),
        env,
        uses,
        valtbl
      );
    } else if (al_equal(op, "l.select") && (xa_list_len(args) == int64_t{3}) && (!al_is_null(dst))) {
      const auto va = xa_air_pwf_var(al_nth(int64_t{1}, args));
      const auto vb = xa_air_pwf_var(al_nth(int64_t{2}, args));
      const auto mv = al_if((al_is_null(va) || al_is_null(vb)), [&]() { return nullptr; }, [&]() { return xa_air_ptw_meet_val(al_get(st, va), al_get(st, vb)); });
      return xa_air_ptw_root_prov_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cold_ok,
        al_if(al_is_null(mv), [&]() { return xa_air_pwf_kill(st, dst); }, [&]() { return al_put(st, dst, mv); }),
        env,
        uses,
        valtbl
      );
    } else if (al_equal(op, "call.rt") && al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args)))) {
      const auto v = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_pwf_var(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
      const auto ve = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
      const auto exp_ok = al_and(
        cold_ok,
        [&]() -> AlVal {
          return (!(al_is_null(xa_air_ptw_match_fbip1_at(insts, i, valtbl))));
        }
      );
      if (al_is_null(ve)) {
        return AlMap{};
      } else {
        return xa_air_ptw_root_prov_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          exp_ok,
          al_if(al_is_null(dst), [&]() { return st; }, [&]() { return al_put(st, dst, ve); }),
          env,
          uses,
          valtbl
        );
      }
    } else if (al_truthy(xa_air_pwf_safe_inst_p(ins)) ||
      al_truthy(xa_air_ptw_ovf_alu_p(op)) ||
      (al_equal(op, "call.rt") &&
        (al_truthy(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(args))) ||
          al_truthy(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(args)))))) {
      return xa_air_ptw_root_prov_insts(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cold_ok,
        xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st),
        env,
        uses,
        valtbl
      );
    } else if (al_equal(op, "call") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "wproof"))))) {
      const auto cn = al_str(xa_air_v_op_arg1(al_head(args)));
      const auto cr = al_get(twins, cn);
      if ((!al_is_null(cr)) && al_has(ext_tc, cn)) {
        return AlMap{};
      } else if (!al_is_null(cr)) {
        const auto rk = al_get(retp, cn);
        const auto cpl = al_at_c<1>(cr);
        const auto c0 = al_if(((!al_is_null(rk)) && al_is_pair(cpl) && al_is_null(al_tail(cpl))), [&]() { return al_nth(al_head(al_head(cpl)), al_tail(args)); }, [&]() { return nullptr; });
        const auto cv = al_if(al_is_null(c0), [&]() { return nullptr; }, [&]() { return xa_air_pwf_var(c0); });
        const auto ve = al_if(al_is_null(cv), [&]() { return nullptr; }, [&]() { return al_get(st, cv); });
        const auto st1 = [&]() -> AlVal {
          if (al_is_null(dst)) {
            return st;
          } else if (!al_is_null(ve)) {
            return al_put(st, dst, ve);
          } else {
            return xa_air_pwf_kill(st, dst);
          }
        }();
        return xa_air_ptw_root_prov_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          nullptr,
          st1,
          env,
          uses,
          valtbl
        );
      } else if (al_has(ro_fns, cn)) {
        return xa_air_ptw_root_prov_insts(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          nullptr,
          xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st),
          env,
          uses,
          valtbl
        );
      } else {
        return AlMap{};
      }
    } else {
      return AlMap{};
    }
  }
}

/// Single RPO provenance discovery pass for root PTW candidates.
// local
[[nodiscard]] AlVal xa_air_ptw_root_prov_pass(auto rpo, auto blocks, auto preds, auto exits, auto est, auto env, auto uses, auto valtbl) {
  if (al_is_null(rpo)) {
    return exits;
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto es = al_get(preds, b);
    const auto bps = xa_air_blk_params(blk);
    const auto cold_p = al_and(
      xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
      [&]() -> AlVal {
        return al_is_null(bps);
      }
    );
    const auto st0 = [&]() -> AlVal {
      if ((b == int64_t{0}) && al_is_null(es)) {
        return est;
      } else if (b == int64_t{0}) {
        return al_tail(xa_air_ptw_join_edges(es, exits, bps, est, AlMap{}, nullptr, nullptr, AlMap{}));
      } else {
        const auto jr = xa_air_ptw_join_edges(es, exits, bps, AlMap{}, AlMap{}, true, nullptr, AlMap{});
        return xa_air_r2m_merge_map(
          al_map_keys(al_tail(jr)),
          al_tail(jr),
          xa_air_ptw_kill_params(bps, al_head(jr))
        );
      }
    }();
    const auto insts = xa_air_blk_insts(blk);
    const auto st1 = xa_air_ptw_root_prov_insts(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      cold_p,
      st0,
      env,
      uses,
      valtbl
    );
    return xa_air_ptw_root_prov_pass(
      al_tail(rpo),
      blocks,
      preds,
      al_put(exits, b, st1),
      est,
      env,
      uses,
      valtbl
    );
  }
}

/// Collect `kmap` demands from direct twin calls/tailcalls across `blocks[b..nb)` using flattened `prov-m`.
// local
[[nodiscard]] AlVal xa_air_ptw_root_call_kmap(auto blocks, int64_t b, int64_t nb, auto twins, auto prov_m, auto kmap) {
  if ((b >= nb) || al_eq(kmap, al_sym("conflict"))) {
    return kmap;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto ins = xa_air_blk_insts(blk);
    const auto km1 = xa_air_ptw_root_inst_kmap(ins, int64_t{0}, xa_air_v_ninsts(ins), twins, prov_m, kmap);
    const auto tm = xa_air_blk_term(blk);
    const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto km2 = [&]() -> AlVal {
      if ((!(al_eq(km1, al_sym("conflict")))) &&
        (!al_is_null(tm)) &&
        al_equal(al_str(xa_air_term_op(tm)), "tailcall") &&
        al_is_pair(ta) &&
        al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("imm-sym")) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_term_attrs(tm), "wproof"))))) {
        const auto cr = al_get(twins, al_str(xa_air_v_op_arg1(al_head(ta))));
        if (al_is_null(cr)) {
          return km1;
        } else {
          return xa_air_ptw_prop_merge_args(al_at_c<1>(cr), al_tail(ta), al_at_c<3>(cr), prov_m, km1);
        }
      } else {
        return km1;
      }
    }();
    return xa_air_ptw_root_call_kmap(blocks, al_fx_add(b, int64_t{1}), nb, twins, prov_m, km2);
  }
}

/// Accumulate `kmap` demands from direct `twins` calls across `insts[i..n)`.
// local
[[nodiscard]] AlVal xa_air_ptw_root_inst_kmap(auto insts, int64_t i, int64_t n, auto twins, auto prov_m, auto kmap) {
  if ((i >= n) || al_eq(kmap, al_sym("conflict"))) {
    return kmap;
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto args = xa_air_inst_args(ins);
    const auto cr = [&]() -> AlVal {
      if (al_equal(xa_air_pwf_op(ins), "call") &&
        al_is_pair(args) &&
        al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
        (!(al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "wproof"))))) {
        return al_get(twins, al_str(xa_air_v_op_arg1(al_head(args))));
      } else {
        return nullptr;
      }
    }();
    const auto km1 = al_if(al_is_null(cr), [&]() { return kmap; }, [&]() { return xa_air_ptw_prop_merge_args(al_at_c<1>(cr), al_tail(args), al_at_c<3>(cr), prov_m, kmap); });
    return xa_air_ptw_root_inst_kmap(insts, al_fx_add(i, int64_t{1}), n, twins, prov_m, km1);
  }
}

/// Strict kill-on-unsafe instruction transfer for root PTW verification and call-site retargeting.
/// `cold-ok` stays true only while every earlier op in the cold block is accepted by `xa-air-ptw-cold-step-st`/expander;
/// non-tail calls to `ext-tc` twins retarget the call itself but kill `st1` to `(map)` on return.
// local
[[nodiscard]] AlVal xa_air_ptw_root_xfer(auto insts, int64_t i, int64_t n, auto cold_ok, auto st, auto env, auto uses, auto valtbl, auto rw_p, int64_t nrt, auto acc) {
  if (i >= n) {
    return al_cons(st, al_cons(nrt, acc));
  } else {
    const auto ins = xa_air_v_inst_at(insts, i);
    const auto op = xa_air_pwf_op(ins);
    const auto args = xa_air_inst_args(ins);
    const auto dst = xa_air_pwf_dst(ins);
    const auto twins = al_nth(int64_t{0}, env);
    const auto ro_fns = al_nth(int64_t{1}, env);
    const auto retp = al_nth(int64_t{2}, env);
    const auto ext_tc = al_nth(int64_t{3}, env);
    const auto fb = al_if((al_truthy(cold_ok) && (i < int64_t{64}) && (al_len(st) > int64_t{0})), [&]() { return xa_air_ptw_match_fbox_at(insts, i, n, uses); }, [&]() { return nullptr; });
    if ((!al_is_null(fb)) &&
      al_truthy([&]() -> AlVal {
        const auto v = xa_air_pwf_var(al_nth(int64_t{1}, fb));
        return ((!al_is_null(v)) && al_eq(xa_air_ptw_vk(al_get(st, v)), al_nth(int64_t{0}, fb)));
      }())) {
      const auto v = xa_air_pwf_var(al_nth(int64_t{1}, fb));
      const auto ve = al_get(st, v);
      const auto acc1 = al_if(al_truthy(rw_p), [&]() { return al_cons(xa_air_v_inst_at(insts, al_fx_add(i, int64_t{3})), al_cons(xa_air_v_inst_at(insts, al_fx_add(i, int64_t{2})), al_cons(xa_air_v_inst_at(insts, al_fx_add(i, int64_t{1})), al_cons(ins, acc)))); }, [&]() { return acc; });
      return xa_air_ptw_root_xfer(
        insts,
        al_fx_add(i, int64_t{4}),
        n,
        cold_ok,
        al_put(st, al_nth(int64_t{4}, fb), ve),
        env,
        uses,
        valtbl,
        rw_p,
        nrt,
        acc1
      );
    } else if (al_equal(op, "l.copy") || al_equal(op, "h.refine")) {
      const auto v = al_if(al_is_pair(args), [&]() { return xa_air_pwf_var(al_head(args)); }, [&]() { return nullptr; });
      const auto vk = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
      const auto st1 = [&]() -> AlVal {
        if (al_is_null(dst)) {
          return st;
        } else if (al_is_null(vk)) {
          return xa_air_pwf_kill(st, dst);
        } else {
          return al_put(st, dst, vk);
        }
      }();
      return xa_air_ptw_root_xfer(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cold_ok,
        st1,
        env,
        uses,
        valtbl,
        rw_p,
        nrt,
        al_if(al_truthy(rw_p), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
      );
    } else if (al_equal(op, "l.select") && (xa_list_len(args) == int64_t{3}) && (!al_is_null(dst))) {
      const auto va = xa_air_pwf_var(al_nth(int64_t{1}, args));
      const auto vb = xa_air_pwf_var(al_nth(int64_t{2}, args));
      const auto mv = al_if((al_is_null(va) || al_is_null(vb)), [&]() { return nullptr; }, [&]() { return xa_air_ptw_meet_val(al_get(st, va), al_get(st, vb)); });
      const auto st1 = al_if(al_is_null(mv), [&]() { return xa_air_pwf_kill(st, dst); }, [&]() { return al_put(st, dst, mv); });
      return xa_air_ptw_root_xfer(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cold_ok,
        st1,
        env,
        uses,
        valtbl,
        rw_p,
        nrt,
        al_if(al_truthy(rw_p), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
      );
    } else if (al_equal(op, "call.rt") && al_truthy(xa_air_ptw_fbip_rt_p(xa_air_v_callee_name(args)))) {
      const auto fk = xa_air_pwf_rt_kind(xa_air_v_callee_name(args));
      const auto v = al_if((al_is_pair(args) && al_is_pair(al_tail(args))), [&]() { return xa_air_pwf_var(al_nth(int64_t{1}, args)); }, [&]() { return nullptr; });
      const auto ve = al_if(al_is_null(v), [&]() { return nullptr; }, [&]() { return al_get(st, v); });
      const auto ok = ((!al_is_null(v)) && al_eq(xa_air_ptw_vk(ve), fk));
      const auto exp_ok = al_and(
        cold_ok,
        [&]() -> AlVal {
          return al_and(
            ok,
            [&]() -> AlVal {
              return (!(al_is_null(xa_air_ptw_match_fbip1_at(insts, i, valtbl))));
            }
          );
        }
      );
      const auto st1 = [&]() -> AlVal {
        if (al_truthy(ok)) {
          if (al_is_null(dst)) {
            return st;
          } else {
            return al_put(st, dst, ve);
          }
        } else {
          return AlMap{};
        }
      }();
      return xa_air_ptw_root_xfer(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        exp_ok,
        st1,
        env,
        uses,
        valtbl,
        rw_p,
        nrt,
        al_if(al_truthy(rw_p), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
      );
    } else if (al_truthy(xa_air_pwf_safe_inst_p(ins)) ||
      al_truthy(xa_air_ptw_ovf_alu_p(op)) ||
      (al_equal(op, "call.rt") &&
        (al_truthy(xa_air_ptw_trap_rt_p(xa_air_v_callee_name(args))) ||
          al_truthy(xa_air_ptw_ro_rt_p(xa_air_v_callee_name(args)))))) {
      return xa_air_ptw_root_xfer(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        cold_ok,
        xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st),
        env,
        uses,
        valtbl,
        rw_p,
        nrt,
        al_if(al_truthy(rw_p), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
      );
    } else if (al_equal(op, "call") &&
      al_is_pair(args) &&
      al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-sym")) &&
      (!(al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(ins), "wproof"))))) {
      const auto cn = al_str(xa_air_v_op_arg1(al_head(args)));
      const auto cr = al_get(twins, cn);
      const auto ok = al_and(
        (!al_is_null(cr)),
        [&]() -> AlVal {
          return xa_air_ptw_call_args_ok_p(al_at_c<1>(cr), al_tail(args), st, al_at_c<3>(cr));
        }
      );
      if (al_truthy(ok)) {
        const auto rk = al_get(retp, cn);
        const auto st1 = [&]() -> AlVal {
          if (al_has(ext_tc, cn)) {
            return AlMap{};
          } else if (al_is_null(dst)) {
            return st;
          } else if (al_is_null(rk)) {
            return xa_air_pwf_kill(st, dst);
          } else {
            return al_put(st, dst, al_cons(rk, nullptr));
          }
        }();
        const auto nins = [&]() -> AlVal {
          if (al_truthy(rw_p)) {
            return xa_air_mk_inst(
              xa_air_inst_dsts(ins),
              xa_air_inst_op(ins),
              al_cons(al_list(al_sym("imm-sym"), al_cat(cn, "__pwf")), al_tail(args)),
              xa_air_inst_facts(ins),
              xa_air_inst_src(ins),
              xa_air_inst_attrs(ins)
            );
          } else {
            return ins;
          }
        }();
        return xa_air_ptw_root_xfer(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          nullptr,
          st1,
          env,
          uses,
          valtbl,
          rw_p,
          al_fx_add(nrt, int64_t{1}),
          al_if(al_truthy(rw_p), [&]() { return al_cons(nins, acc); }, [&]() { return acc; })
        );
      } else if (al_has(ro_fns, cn)) {
        return xa_air_ptw_root_xfer(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          nullptr,
          xa_air_ptw_kill_dsts(xa_air_inst_dsts(ins), st),
          env,
          uses,
          valtbl,
          rw_p,
          nrt,
          al_if(al_truthy(rw_p), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
        );
      } else {
        return xa_air_ptw_root_xfer(
          insts,
          al_fx_add(i, int64_t{1}),
          n,
          nullptr,
          AlMap{},
          env,
          uses,
          valtbl,
          rw_p,
          nrt,
          al_if(al_truthy(rw_p), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
        );
      }
    } else {
      return xa_air_ptw_root_xfer(
        insts,
        al_fx_add(i, int64_t{1}),
        n,
        nullptr,
        AlMap{},
        env,
        uses,
        valtbl,
        rw_p,
        nrt,
        al_if(al_truthy(rw_p), [&]() { return al_cons(ins, acc); }, [&]() { return acc; })
      );
    }
  }
}

/// Single RPO pass for strict kill-on-unsafe root PTW verification; returns `(exits . n-retargeted)`.
// local
[[nodiscard]] AlVal xa_air_ptw_root_vpass(auto rpo, auto blocks, auto preds, auto exits, auto est, auto strict_p, auto env, auto uses, auto valtbl, int64_t nrt) {
  if (al_is_null(rpo)) {
    return al_cons(exits, nrt);
  } else {
    const auto b = al_head(rpo);
    const auto blk = al_vec_ref(blocks, b);
    const auto es = al_get(preds, b);
    const auto bps = xa_air_blk_params(blk);
    const auto cold_p = al_and(
      xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
      [&]() -> AlVal {
        return al_is_null(bps);
      }
    );
    const auto st0 = [&]() -> AlVal {
      if ((b == int64_t{0}) && al_is_null(es)) {
        return est;
      } else if (b == int64_t{0}) {
        return al_tail(xa_air_ptw_join_edges(es, exits, bps, est, AlMap{}, nullptr, strict_p, AlMap{}));
      } else {
        const auto jr = xa_air_ptw_join_edges(es, exits, bps, AlMap{}, AlMap{}, true, strict_p, AlMap{});
        return xa_air_r2m_merge_map(
          al_map_keys(al_tail(jr)),
          al_tail(jr),
          xa_air_ptw_kill_params(bps, al_head(jr))
        );
      }
    }();
    const auto insts = xa_air_blk_insts(blk);
    const auto xr = xa_air_ptw_root_xfer(
      insts,
      int64_t{0},
      xa_air_v_ninsts(insts),
      cold_p,
      st0,
      env,
      uses,
      valtbl,
      nullptr,
      int64_t{0},
      nullptr
    );
    const auto st1 = al_head(xr);
    const auto nrt1 = al_fx_add(nrt, al_head(al_tail(xr)));
    const auto twins = al_nth(int64_t{0}, env);
    const auto tm = xa_air_blk_term(blk);
    const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
    const auto tc_ok = al_and(
      (!al_is_null(tm)),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_str(xa_air_term_op(tm)), "tailcall"),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(ta),
              [&]() -> AlVal {
                return al_and(
                  al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("imm-sym")),
                  [&]() -> AlVal {
                    return al_and(
                      (!(al_truthy(xa_air_v_has_attr_p(xa_air_term_attrs(tm), "wproof")))),
                      [&]() -> AlVal {
                        return [&]() -> AlVal {
                          const auto cr = al_get(twins, al_str(xa_air_v_op_arg1(al_head(ta))));
                          return al_and(
                            (!al_is_null(cr)),
                            [&]() -> AlVal {
                              return xa_air_ptw_call_args_ok_p(al_at_c<1>(cr), al_tail(ta), st1, al_at_c<3>(cr));
                            }
                          );
                        }();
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
    return xa_air_ptw_root_vpass(
      al_tail(rpo),
      blocks,
      preds,
      al_put(exits, b, st1),
      est,
      strict_p,
      env,
      uses,
      valtbl,
      al_if(al_truthy(tc_ok), [&]() { return al_fx_add(nrt1, int64_t{1}); }, [&]() { return nrt1; })
    );
  }
}

/// Bounded fixpoint for strict kill-on-unsafe root PTW verification; returns `(exits . n-retargeted)` or nil.
// local
[[nodiscard]] AlVal xa_air_ptw_root_vfp(auto rpo, auto blocks, auto preds, auto est, auto exits, auto prev, auto env, auto uses, auto valtbl, int64_t rounds) {
  if (rounds <= int64_t{0}) {
    return nullptr;
  } else {
    const auto pr = xa_air_ptw_root_vpass(
      rpo,
      blocks,
      preds,
      exits,
      est,
      (!al_is_null(prev)),
      env,
      uses,
      valtbl,
      int64_t{0}
    );
    const auto nex = al_head(pr);
    if ((!al_is_null(prev)) && al_equal(nex, prev)) {
      return pr;
    } else {
      return xa_air_ptw_root_vfp(
        rpo,
        blocks,
        preds,
        est,
        nex,
        nex,
        env,
        uses,
        valtbl,
        al_fx_sub(rounds, int64_t{1})
      );
    }
  }
}

/// Filter `sites` down to only those proven writable of their required kind at block `h` in `exits`.
// local
[[nodiscard]] AlVal xa_air_ptw_root_proven_sites(auto sites, auto exits, auto acc) {
  if (al_is_null(sites)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(sites);
    const auto st = al_get(exits, al_nth(int64_t{0}, s));
    return xa_air_ptw_root_proven_sites(
      al_tail(sites),
      exits,
      [&]() -> AlVal {
        if ((!al_is_null(st)) &&
          al_eq(xa_air_ptw_vk(al_get(st, al_nth(int64_t{4}, s))), al_nth(int64_t{5}, s))) {
          return al_cons(s, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Retarget only verified `call`/`tailcall` sites to `twins` in `blocks[b..nb)` using `name-entries` + forward transfer.
// local
[[nodiscard]] AlVal xa_air_ptw_root_retarget_blks(auto blocks, int64_t b, int64_t nb, auto nent, auto env, auto uses, auto valtbl, auto acc) {
  if (b >= nb) {
    return xa_air_list_to_vec(al_reverse(acc));
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto st0 = al_get(nent, xa_air_blk_name(blk));
    if (al_is_null(st0) || (al_len(st0) == int64_t{0})) {
      return xa_air_ptw_root_retarget_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        nent,
        env,
        uses,
        valtbl,
        al_cons(blk, acc)
      );
    } else {
      const auto insts = xa_air_blk_insts(blk);
      const auto bps = xa_air_blk_params(blk);
      const auto cold_p = al_and(
        xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold"),
        [&]() -> AlVal {
          return al_is_null(bps);
        }
      );
      const auto xr = xa_air_ptw_root_xfer(
        insts,
        int64_t{0},
        xa_air_v_ninsts(insts),
        cold_p,
        st0,
        env,
        uses,
        valtbl,
        true,
        int64_t{0},
        nullptr
      );
      const auto st1 = al_head(xr);
      const auto nins = xa_air_list_to_vec(al_reverse(al_tail(al_tail(xr))));
      const auto twins = al_nth(int64_t{0}, env);
      const auto tm = xa_air_blk_term(blk);
      const auto ta = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return xa_air_term_args(tm); });
      const auto ntm = [&]() -> AlVal {
        if ((!al_is_null(tm)) &&
          al_equal(al_str(xa_air_term_op(tm)), "tailcall") &&
          al_is_pair(ta) &&
          al_eq(xa_air_v_op_tag(al_head(ta)), al_sym("imm-sym")) &&
          (!(al_truthy(xa_air_v_has_attr_p(xa_air_term_attrs(tm), "wproof"))))) {
          const auto cn = al_str(xa_air_v_op_arg1(al_head(ta)));
          const auto cr = al_get(twins, cn);
          if ((!al_is_null(cr)) &&
            al_truthy(xa_air_ptw_call_args_ok_p(al_at_c<1>(cr), al_tail(ta), st1, al_at_c<3>(cr)))) {
            return xa_air_mk_term(
              "tailcall",
              al_cons(al_list(al_sym("imm-sym"), al_cat(cn, "__pwf")), al_tail(ta)),
              xa_air_term_src(tm),
              xa_air_term_attrs(tm)
            );
          } else {
            return tm;
          }
        } else {
          return tm;
        }
      }();
      const auto nblk = xa_air_mk_blk(
        xa_air_blk_id(blk),
        xa_air_blk_name(blk),
        bps,
        nins,
        ntm,
        xa_air_blk_attrs(blk)
      );
      return xa_air_ptw_root_retarget_blks(
        blocks,
        al_fx_add(b, int64_t{1}),
        nb,
        nent,
        env,
        uses,
        valtbl,
        al_cons(nblk, acc)
      );
    }
  }
}

/// Fail-closed check: true when any proven cold block in `blocks[b..nb)` still holds an unexpanded matched `fbox`.
// local
[[nodiscard]] AlVal xa_air_ptw_root_unexp_fbox_p(auto blocks, int64_t b, int64_t nb, auto nent, auto uses, auto valtbl) {
  if (b >= nb) {
    return nullptr;
  } else {
    const auto blk = al_vec_ref(blocks, b);
    const auto st = al_get(nent, xa_air_blk_name(blk));
    const auto hit = [&]() -> AlVal {
      if ((!al_is_null(st)) &&
        (al_len(st) > int64_t{0}) &&
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(blk), "cold")) &&
        al_is_null(xa_air_blk_params(blk))) {
        const auto ins = xa_air_blk_insts(blk);
        return xa_air_ptw_find_cold_split(ins, int64_t{0}, xa_air_v_ninsts(ins), st, uses, valtbl);
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(hit)) && al_eq(al_nth(int64_t{0}, al_nth(int64_t{1}, hit)), al_sym("fbox"))) {
      return true;
    } else {
      return xa_air_ptw_root_unexp_fbox_p(blocks, al_fx_add(b, int64_t{1}), nb, nent, uses, valtbl);
    }
  }
}

/// Analyze one non-`twins` function as a root (exit-allocating) PTW candidate; returns `(rec psites exits nent)` or nil.
// local
[[nodiscard]] AlVal xa_air_ptw_root_analyze(auto fn, auto all_names, auto env) {
  const auto twins = al_nth(int64_t{0}, env);
  const auto nm = xa_air_fn_name(fn);
  const auto nl = al_len(nm);
  const auto at = xa_air_fn_attrs(fn);
  const auto blocks = xa_air_fn_blocks(fn);
  const auto nb = (al_is_vec(blocks) ? al_len(blocks) : int64_t{0});
  const auto elig = al_and(
    (nb >= int64_t{2}),
    [&]() -> AlVal {
      return al_and(
        xa_air_v_has_attr_p(at, "loop-opt"),
        [&]() -> AlVal {
          return al_and(
            (!(al_truthy(xa_air_v_has_attr_p(at, "opt-size")))),
            [&]() -> AlVal {
              return al_and(
                (!(al_truthy(xa_air_v_has_attr_p(at, "wasm-compact")))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_truthy(xa_air_v_has_attr_p(at, "entry")))),
                    [&]() -> AlVal {
                      return al_and(
                        (!(al_truthy(xa_air_v_has_attr_p(at, "acr-preempt")))),
                        [&]() -> AlVal {
                          return al_and(
                            (!(al_truthy(xa_air_v_has_attr_p(at, "wproof-calls")))),
                            [&]() -> AlVal {
                              return al_and(
                                (!(al_truthy(xa_air_v_has_attr_p(at, "ffi-export")))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!al_truthy(xa_air_ptw_forbid_attr_p(fn))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        (!((nl >= int64_t{5}) && al_string_eq_at(nm, al_fx_sub(nl, int64_t{5}), "__pwf"))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            (!(al_has(all_names, al_cat(nm, "__pwf")))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                (!al_truthy(xa_air_ptw_has_pfx_p(al_map_keys(xa_air_fn_blkidx(fn))))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    (!al_truthy(xa_air_ptw_has_pfx_p(al_map_keys(xa_air_fn_valtbl(fn))))),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xa_air_ptw_has_loop_p(blocks, int64_t{0}, nb),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            (!(al_truthy(xa_air_ptw_root_has_handler_p(blocks, int64_t{0}, nb)))),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                xa_air_pwf_any_probe_p(blocks, int64_t{0}, nb),
                                                                [&]() -> AlVal {
                                                                  return xa_air_ptw_root_has_twin_call_p(blocks, int64_t{0}, nb, twins);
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
  if (!al_truthy(elig)) {
    return nullptr;
  } else {
    const auto vps = xa_air_ptw_pick_params(
      xa_air_blk_params(al_at_c<0>(blocks)),
      int64_t{0},
      int64_t{8},
      nullptr
    );
    if (al_is_null(vps)) {
      return nullptr;
    } else {
      const auto blkidx = xa_air_fn_blkidx(fn);
      const auto preds = al_head(xa_air_pwf_cfg(blocks, int64_t{0}, nb, blkidx, AlMap{}, AlMap{}));
      const auto defs = xa_air_pwf_defs(blocks, int64_t{0}, nb, nullptr, int64_t{0}, AlMap{});
      const auto uses = xa_air_pwf_uses(blocks, int64_t{0}, nb, AlMap{});
      const auto sites = xa_air_pwf_sites(blocks, int64_t{0}, nb, preds, defs, uses, blkidx, nullptr);
      if ((!al_truthy(xa_air_ptw_sites_kind_ok_p(sites))) ||
        ((xa_list_len(sites) < int64_t{2}) &&
          (!(al_truthy(xa_air_ptw_root_has_twin_call_p(blocks, int64_t{0}, nb, twins)))))) {
        return nullptr;
      } else {
        const auto rr = xa_air_opt_blks_rpo(blocks, blkidx);
        const auto rpo = al_head(rr);
        const auto vt = xa_air_ptw_fixword_vt(blocks, int64_t{0}, nb, xa_air_fn_valtbl(fn));
        const auto pest = xa_air_ptw_seed_prov(vps, AlMap{});
        const auto ex1 = xa_air_ptw_root_prov_pass(rpo, blocks, preds, AlMap{}, pest, env, uses, vt);
        const auto pm = xa_air_ptw_flat_exits(
          al_map_keys(ex1),
          ex1,
          xa_air_ptw_flat_st(al_map_keys(pest), pest, AlMap{})
        );
        const auto kr = al_if(al_is_null(sites), [&]() { return al_cons(AlMap{}, nullptr); }, [&]() { return xa_air_ptw_sites_kmap(sites, ex1, AlMap{}, nullptr); });
        const auto km0 = al_if(al_eq(kr, al_sym("conflict")), [&]() { return al_sym("conflict"); }, [&]() { return xa_air_ptw_root_call_kmap(blocks, int64_t{0}, nb, twins, pm, al_head(kr)); });
        if (al_eq(km0, al_sym("conflict")) || (al_len(km0) == int64_t{0})) {
          return nullptr;
        } else {
          const auto pl = xa_air_ptw_filter_vps(vps, km0, nullptr);
          const auto est = al_if(((!al_is_null(pl)) && (xa_list_len(pl) <= int64_t{4})), [&]() { return xa_air_ptw_seed_est(pl, km0, AlMap{}); }, [&]() { return nullptr; });
          const auto vp = [&]() -> AlVal {
            if (al_is_null(est)) {
              return nullptr;
            } else {
              return xa_air_ptw_root_vfp(
                rpo,
                blocks,
                preds,
                est,
                AlMap{},
                nullptr,
                env,
                uses,
                vt,
                int64_t{16}
              );
            }
          }();
          if (al_is_null(vp)) {
            return nullptr;
          } else {
            const auto psites = xa_air_ptw_root_proven_sites(sites, al_head(vp), nullptr);
            if ((xa_list_len(psites) < int64_t{2}) && (al_tail(vp) < int64_t{1})) {
              return nullptr;
            } else {
              const auto nent = xa_air_ptw_name_entries(
                blocks,
                int64_t{0},
                nb,
                preds,
                al_head(vp),
                est,
                AlMap{},
                AlMap{}
              );
              const auto rec = std::vector<AlVal>{fn, pl, vps, km0, psites, nullptr, blkidx, rr, preds, AlMap{}, pm};
              return al_list(rec, psites, al_head(vp), nent);
            }
          }
        }
      }
    }
  }
}

/// Build a root (exit-allocating) `<fn>__pwf` twin from verified `rinfo`, returning nil fail-closed if any proven `fbox` stays unexpanded.
// local
[[nodiscard]] AlVal xa_air_ptw_build_root_twin(auto rinfo, auto env) {
  const auto rec = al_nth(int64_t{0}, rinfo);
  const auto psites = al_nth(int64_t{1}, rinfo);
  const auto exits = al_nth(int64_t{2}, rinfo);
  const auto nent = al_nth(int64_t{3}, rinfo);
  const auto fn = al_at_c<0>(rec);
  const auto sk = al_at_c<3>(rec);
  const auto blocks0 = xa_air_fn_blocks(fn);
  const auto nb = al_len(blocks0);
  const auto uses0 = xa_air_pwf_uses(blocks0, int64_t{0}, nb, AlMap{});
  const auto bv1 = [&]() -> AlVal {
    if (al_is_null(psites)) {
      return blocks0;
    } else {
      const auto decs = xa_air_ptw_all_decs(psites, nullptr);
      const auto sr = xa_air_pwf_rw_sites(
        decs,
        blocks0,
        uses0,
        al_list(int64_t{0}, nullptr, xa_air_fn_valtbl(fn), xa_air_fn_blkidx(fn), AlMap{}),
        AlMap{},
        nullptr,
        nb
      );
      return xa_air_pwf_assemble(
        blocks0,
        int64_t{0},
        nb,
        al_nth(int64_t{1}, sr),
        al_nth(int64_t{2}, sr),
        nullptr
      );
    }
  }();
  const auto uses1 = xa_air_pwf_uses(bv1, int64_t{0}, al_len(bv1), AlMap{});
  const auto vt1 = xa_air_ptw_fixword_vt(bv1, int64_t{0}, al_len(bv1), xa_air_fn_valtbl(fn));
  const auto bv2 = xa_air_ptw_root_retarget_blks(
    bv1,
    int64_t{0},
    al_len(bv1),
    nent,
    env,
    uses1,
    vt1,
    nullptr
  );
  const auto tr = xa_air_ptw_tag_plist(al_at_c<1>(rec), rec, exits, sk, bv2, xa_air_fn_params(fn));
  const auto bv3 = al_head(tr);
  const auto nparams = al_tail(tr);
  const auto tfn0 = xa_air_mk_fn(
    al_cat(xa_air_fn_name(fn), "__pwf"),
    nparams,
    xa_air_fn_rets(fn),
    xa_air_fn_effects(fn),
    xa_air_fn_caps(fn),
    bv3,
    AlMap{},
    nullptr,
    AlMap{},
    xa_air_ptw_twin_attrs(xa_air_fn_attrs(fn), nullptr)
  );
  const auto tfn1 = xa_air_opt_l_cfg_dce(xa_air_opt_rebuild_fn(tfn0, bv3));
  const auto b1 = xa_air_fn_blocks(tfn1);
  const auto b1b = xa_air_ptw_elide_lv_wdisp(b1, int64_t{0}, al_len(b1), nent, nullptr);
  const auto uses2 = xa_air_pwf_uses(b1b, int64_t{0}, al_len(b1b), AlMap{});
  const auto vt2 = xa_air_ptw_fixword_vt(b1b, int64_t{0}, al_len(b1b), xa_air_fn_valtbl(tfn1));
  const auto b2 = xa_air_ptw_inline_cold_blks_ex(
    b1b,
    int64_t{0},
    al_len(b1b),
    nent,
    uses2,
    vt2,
    "ptw_",
    nullptr,
    nullptr
  );
  const auto uses3 = xa_air_pwf_uses(b2, int64_t{0}, al_len(b2), AlMap{});
  if (al_truthy(xa_air_ptw_root_unexp_fbox_p(b2, int64_t{0}, al_len(b2), nent, uses3, vt2))) {
    return nullptr;
  } else {
    const auto tfn2 = xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(tfn1, b2));
    return xa_air_opt_l_cfg_dce(xa_air_opt_bw_fn(xa_air_opt_licm_fn(xa_air_opt_l_fn_core(xa_air_opt_l_cfg_dce(tfn2)))));
  }
}

/// Collect root (exit-allocating) PTW candidates across `fns` not already in `twins` (`env = (twins ro-fns retp ext-tc)`).
[[nodiscard]] AlVal xa_air_ptw_root_collect(auto fns, auto all_names, auto env, auto acc) {
  if (al_is_null(fns)) {
    return acc;
  } else {
    const auto fn = al_head(fns);
    const auto nm = xa_air_fn_name(fn);
    const auto ri = al_if(al_has(al_nth(int64_t{0}, env), nm), [&]() { return nullptr; }, [&]() { return xa_air_ptw_root_analyze(fn, all_names, env); });
    return xa_air_ptw_root_collect(
      al_tail(fns),
      all_names,
      env,
      al_if(al_is_null(ri), [&]() { return acc; }, [&]() { return al_put(acc, nm, ri); })
    );
  }
}

/// Apply root PTW wrappers + twins across `fns`, appending newly built root twins onto `extra` (fail-closed if twin returns nil).
[[nodiscard]] AlVal xa_air_ptw_root_apply(auto fns, auto roots, auto env, auto acc, auto extra) {
  if (al_is_null(fns)) {
    return xa_append_fast(al_reverse(acc), al_reverse(extra));
  } else {
    const auto fn = al_head(fns);
    const auto ri = al_get(roots, xa_air_fn_name(fn));
    const auto tw = al_if(al_is_null(ri), [&]() { return nullptr; }, [&]() { return xa_air_ptw_build_root_twin(ri, env); });
    if (al_is_null(tw)) {
      return xa_air_ptw_root_apply(al_tail(fns), roots, env, al_cons(fn, acc), extra);
    } else {
      return xa_air_ptw_root_apply(
        al_tail(fns),
        roots,
        env,
        al_cons(xa_air_ptw_wrap_orig(al_nth(int64_t{0}, ri)), acc),
        al_cons(tw, extra)
      );
    }
  }
}

