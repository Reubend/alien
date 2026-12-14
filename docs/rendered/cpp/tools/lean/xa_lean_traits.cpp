// [Alien pure view (cpp) | 161 fns, 0 structs | 12 effectful]
// effects: sys-exec=2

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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }

[[nodiscard]] bool xal_t9c_operand_op_p(std::string hn);
[[nodiscard]] bool xal_t9c_some_caller_tv_p(std::vector<AlVal> tys, std::unordered_map<std::string, AlVal> caller);
[[nodiscard]] bool xal_t9c_ty_mentions_caller_tv_p(AlVal ty, std::unordered_map<std::string, AlVal> caller);
[[nodiscard]] XalRespair xal_t9c_check_psig(std::string hn, std::vector<AlVal> ps, std::vector<AlVal> atys, std::unordered_map<std::string, AlVal> caller, std::unordered_map<AlSym, AlVal> sigs);
[[nodiscard]] bool xal_t9c_ty_compat_p(AlVal d, AlVal i);
[[nodiscard]] std::string xal_t9c_ty_key(AlVal cty);
[[nodiscard]] std::vector<std::string> xal_t9c_ty_key_list(AlVal xs, std::vector<std::string> acc);
[[nodiscard]] AlVal xal_t9c_ty_expr(AlVal cty);
[[nodiscard]] std::vector<AlVal> xal_t9c_ty_expr_list(AlVal xs, std::vector<AlVal> acc);
[[nodiscard]] bool xal_t9c_container_ty_p(AlVal cty, std::unordered_map<std::string, bool> mts);
[[nodiscard]] bool xal_t9c_container_args_ok_p(AlVal xs, std::unordered_map<std::string, bool> mts);
[[nodiscard]] int64_t xal_t9c_ty_depth_list(AlVal xs, int64_t best);
[[nodiscard]] XalRespair xal_t9c_parse_impl_cstrs(AlVal cs, AlVal tname, std::unordered_map<std::string, AlVal> traits, std::unordered_map<std::string, bool> seen, std::vector<AlVal> acc);
[[nodiscard]] std::pair<bool, AlVal> xal_t9c_match_pat_list(AlVal ps, AlVal cs, std::unordered_map<std::string, AlVal> tvs, std::unordered_map<std::string, AlVal> sol);
[[nodiscard]] std::vector<AlVal> xal_t9c_add_demand_list(AlVal xs, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xal_t9c_demand_walk(AlVal e, std::unordered_map<std::string, bool> mts, std::vector<AlVal> acc);
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_tvset_of_keys(std::vector<std::string> ks, std::unordered_map<std::string, AlVal> acc);
[[nodiscard]] XalRespair xal_t9c_inst_members(AlVal ms, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset, std::vector<AlVal> acc);
[[nodiscard]] bool xal_t9c_pats_unify_list_p(AlVal as, AlVal bs, std::unordered_map<std::string, AlVal> atvs, std::unordered_map<std::string, AlVal> btvs);
[[nodiscard]] std::string xal_t9c_ty_key_pat(AlVal pat);
[[nodiscard]] std::vector<std::string> xal_t9c_ty_key_pat_list(AlVal xs, std::vector<std::string> acc);
[[nodiscard]] std::optional<std::string> xal_t9c_too_deep(std::vector<AlVal> xs);
[[nodiscard]] std::vector<AlVal> xal_t9c_sort_loop(std::vector<AlVal> xs, int64_t d, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xal_t9c_take_depth(std::vector<AlVal> xs, int64_t d, std::vector<AlVal> acc);
[[nodiscard]] bool xal_t9c_ty_mentions_tv_p(AlVal ty, std::unordered_map<std::string, AlVal> tvset);
[[nodiscard]] XalRespair xal_t9c_unify_ty(AlVal pty, AlVal aty, std::unordered_map<std::string, AlVal> tvset, std::unordered_map<std::string, std::string> sol);
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_sol_sub(std::vector<AlVal> cs, std::unordered_map<std::string, std::string> sol, std::unordered_map<std::string, AlVal> acc);
[[nodiscard]] XalRespair xal_t9c_rw(AlVal e, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx);
[[nodiscard]] bool xal_t9c_form_mem_p(AlVal f, std::vector<AlVal> xs);
[[nodiscard]] std::pair<int64_t, int64_t> xal_st_lean_scalar(std::string src, int64_t i, int64_t n);
[[nodiscard]] std::pair<int64_t, int64_t> xal_st_lean_scalar_rest(std::string src, int64_t i, int64_t end, int64_t cp);
[[nodiscard]] int64_t xal_st_lean_name_end(std::string src, int64_t i, int64_t n);
[[nodiscard]] int64_t xal_st_lean_word_end(std::string src, int64_t i, int64_t n);
[[nodiscard]] std::string xal_st_prelude_module_body(std::vector<std::pair<std::string, std::string>> parts, std::string suffix, std::vector<std::string> acc);
[[nodiscard]] AlVal xal_st_report(auto name, auto ok, auto detail);
[[nodiscard]] std::string xal_trim_left_ws(std::string s, int64_t i, int64_t end);
[[nodiscard]] AlVal xal_st_no_sorry_ax_p(auto out, auto err);
[[nodiscard]] AlVal xal_st_no_warn_p(auto out, auto err);

/// Inside a generic body, refuses a value whose type mentions a caller type variable where the compiler requires a
/// concrete type: an operand of an arithmetic, comparison or string builtin, or a parameter a plain def or a struct
/// or data operation declares at a type other than `any`, so the value can never reach a trait call as that type
/// (`(cmp (fx+ x 1) 0)`, `(cmp (box-v (make-box x)) 0)` for `x : b`).
// local
[[nodiscard]] XalRespair xal_t9c_check_plain_args(std::string hn, std::vector<AlVal> atys, std::vector<AlVal> ctx) {
  const auto caller = al_at_c<5>(ctx);
  if (al_has(al_at_c<8>(ctx), hn)) {
    return xal_t9c_check_psig(
      hn,
      al_narrow<std::vector<AlVal>>(al_get(al_at_c<8>(ctx), hn)),
      atys,
      caller,
      al_at_c<9>(ctx)
    );
  } else if (xal_t9c_operand_op_p(hn)) {
    if (xal_t9c_some_caller_tv_p(atys, caller)) {
      return al_cons(nullptr, al_cat("Trait error: ", hn, " takes a value of a caller type variable inside a constrained generic"));
    } else {
      return al_cons(true, true);
    }
  } else {
    return al_cons(true, true);
  }
}

/// Builtins whose operands must have a concrete numeric or string type, which the compiler refuses for a value of a
/// caller type variable (`len`, `null`, `not`, `=`, `equal`, `eq`, `str` and `char-code` accept any value).
// local
[[nodiscard]] bool xal_t9c_operand_op_p(std::string hn) {
  return (al_equal(hn, "fx+") ||
    al_equal(hn, "fx-") ||
    al_equal(hn, "fx*") ||
    al_equal(hn, "fxand") ||
    al_equal(hn, "fxor") ||
    al_equal(hn, "fxxor") ||
    al_equal(hn, "fxshl") ||
    al_equal(hn, "fxshr") ||
    al_equal(hn, "fxmulhi") ||
    al_equal(hn, "fx=") ||
    al_equal(hn, "fx<") ||
    al_equal(hn, "fx>") ||
    al_equal(hn, "fx<=") ||
    al_equal(hn, "fx>=") ||
    al_equal(hn, "+") ||
    al_equal(hn, "-") ||
    al_equal(hn, "*") ||
    al_equal(hn, "<") ||
    al_equal(hn, ">") ||
    al_equal(hn, "<=") ||
    al_equal(hn, ">=") ||
    al_equal(hn, "cat") ||
    al_equal(hn, "string-append") ||
    al_equal(hn, "string-length") ||
    al_truthy(xat9_numeric_op_p(hn)));
}

/// True when some type in `tys` mentions a caller type variable.
// local
[[nodiscard]] bool xal_t9c_some_caller_tv_p(std::vector<AlVal> tys, std::unordered_map<std::string, AlVal> caller) {
  if (al_list_empty(tys)) {
    return false;
  } else if (xal_t9c_ty_mentions_caller_tv_p(al_head(tys), caller)) {
    return true;
  } else {
    return xal_t9c_some_caller_tv_p(al_tail(tys), caller);
  }
}

/// True when an inferred type is, or has a component that is, one of the caller type variables in `caller`.
// local
[[nodiscard]] bool xal_t9c_ty_mentions_caller_tv_p(AlVal ty, std::unordered_map<std::string, AlVal> caller) {
  if (al_is_str(ty)) {
    return al_has(caller, ty);
  } else if (al_is_pair(ty)) {
    return (xal_t9c_ty_mentions_caller_tv_p(al_head(ty), caller) ||
      xal_t9c_ty_mentions_caller_tv_p(al_tail(ty), caller));
  } else {
    return false;
  }
}

/// Walks one call's argument types against a plain callee's declared `(type . annotation)` parameters: an argument
/// whose type mentions a caller type variable must match a parameter annotated at anything but `any`.
// local
[[nodiscard]] XalRespair xal_t9c_check_psig(std::string hn, std::vector<AlVal> ps, std::vector<AlVal> atys, std::unordered_map<std::string, AlVal> caller, std::unordered_map<AlSym, AlVal> sigs) {
  if ((!al_is_pair(ps)) || (!al_is_pair(atys))) {
    return al_cons(true, true);
  } else if ((!al_is_null(al_tail(al_head(ps)))) &&
    (!(al_truthy(xal_t9c_dynamic_ann_p(xat9_expand_ann(al_tail(al_head(ps)), sigs, AlMap{}))))) &&
    xal_t9c_ty_mentions_caller_tv_p(al_head(atys), caller) &&
    (!((!al_is_null(al_head(al_head(ps)))) &&
      xal_t9c_ty_compat_p(al_head(al_head(ps)), al_head(atys))))) {
    return al_cons(nullptr, al_cat("Trait error: an argument to ", hn, " of a caller type variable does not have its declared type", " inside a constrained generic"));
  } else {
    return xal_t9c_check_psig(hn, al_tail(ps), al_tail(atys), caller, sigs);
  }
}

/// True for the dynamic annotation `any`, which accepts a value of any type.
// local
[[nodiscard]] bool xal_t9c_any_ann_p(AlVal ann) {
  return (al_is_sym(ann) && (!al_is_null(ann)) && al_equal(al_string_downcase(al_str(ann)), "any"));
}

/// True when a value of inferred type `i` may stand where type `d` is declared: the same type, a list, vector or pair
/// literal of its shape, a bare value of T or nil at an optional `(? T)`, or nil (false) at `bool`.
// local
[[nodiscard]] bool xal_t9c_ty_compat_p(AlVal d, AlVal i) {
  const auto dh = xal_t9c_cty_head(d);
  if (al_equal(d, i)) {
    return true;
  } else if (al_equal(dh, "list") || al_equal(dh, "vec")) {
    const auto l = xal_t9c_as_lit_ty(dh, i);
    return ((!al_is_null(l)) &&
      (al_is_null(al_tail(l)) || al_equal(al_nth(int64_t{1}, l), al_nth(int64_t{1}, d))));
  } else if (al_equal(dh, "pair")) {
    return (al_equal(xal_t9c_cty_head(i), "pair-lit") && al_equal(al_tail(i), al_tail(d)));
  } else if (al_equal(dh, "?")) {
    return (al_equal(al_nth(int64_t{1}, d), i) ||
      (al_equal(xal_t9c_cty_head(i), "list-lit") && al_is_null(al_tail(i))));
  } else if (al_equal(d, "bool")) {
    return (al_equal(xal_t9c_cty_head(i), "list-lit") && al_is_null(al_tail(i)));
  } else {
    return false;
  }
}

/// Static type of one typed `let` binder. Outside a generic body it is the declared type, as the compiler checks the
/// value against it. Inside one (`'check` mode) the declaration must agree with a value whose type mentions a caller
/// type variable (the compiler rejects `((u i64) x)` for `x : b`, so the annotation can never launder `b` into an i64
/// trait call), and a declaration over a value of unknown type is not trusted, the binder staying unknown, since that
/// value may hold a caller type variable too.
// local
[[nodiscard]] XalRespair xal_t9c_bind_ty(AlVal nm, AlVal ann, AlVal dty, AlVal ity, std::vector<AlVal> ctx) {
  if (!(al_eq(al_at_c<6>(ctx), al_sym("check")))) {
    return al_cons(true, dty);
  } else if ((!al_is_null(dty)) && (!al_is_null(ity)) && xal_t9c_ty_compat_p(dty, ity)) {
    return al_cons(true, dty);
  } else if (xal_t9c_ty_mentions_caller_tv_p(ity, al_at_c<5>(ctx)) &&
    (!(al_truthy(xal_t9c_dynamic_ann_p(xat9_expand_ann(ann, al_at_c<9>(ctx), xat9_vars(al_map_keys(al_at_c<5>(ctx)), AlMap{}))))))) {
    return al_cons(nullptr, al_cat("Trait error: typed binding ", al_string_downcase(al_str(nm)), " declares another type than its value", " of a caller type variable inside a constrained generic"));
  } else {
    return al_cons(true, nullptr);
  }
}

/// Rewrites one binding list, rejecting binders that shadow trait methods or generics and extending the environment;
/// `let*` sees earlier binders while `let` and `par-let` evaluate initializers in the outer scope.
// local
[[nodiscard]] XalRespair xal_t9c_rw_binds(AlVal bs, std::unordered_map<std::string, AlVal> ienv, std::unordered_map<std::string, AlVal> cur, bool seq, std::vector<AlVal> ictx, std::vector<AlVal> cctx, std::vector<AlVal> acc) {
  if (!al_is_pair(bs)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(acc), cur, cctx});
  } else if (!(al_is_pair(al_head(bs)) &&
    al_truthy(xal_proper_list_p(al_head(bs))) &&
    (xal_proper_list_len(al_head(bs)) == int64_t{2}))) {
    return xal_t9c_rw_binds(al_tail(bs), ienv, cur, seq, ictx, cctx, al_cons(al_head(bs), acc));
  } else {
    const auto b = al_head(bs);
    const auto bv = al_head(b);
    return xal_let_ok(
      (ir(xal_t9c_rw(al_nth(int64_t{1}, b), ienv, ictx)))(),
      [&]() -> AlVal {
        const auto typed = al_and(
          al_is_pair(bv),
          [&]() -> AlVal {
            return al_and(
              xal_proper_list_p(bv),
              [&]() -> AlVal {
                return ((xal_proper_list_len(bv) == int64_t{2}) &&
                  al_is_sym(al_head(bv)) &&
                  (!al_is_null(al_head(bv))));
              }
            );
          }
        );
        const auto nm = [&]() -> AlVal {
          if (al_truthy(typed)) {
            return al_head(bv);
          } else if (al_is_sym(bv) && (!al_is_null(bv))) {
            return bv;
          } else {
            return nullptr;
          }
        }();
        return xal_let_ok(
          (_sh(al_if(al_is_null(nm), [&]() { return al_cons(true, true); }, [&]() { return xal_t9c_check_shadow(al_list(nm), ictx); })))(ty(
            [&]() -> AlVal {
              if (al_truthy(typed)) {
                return xal_t9c_bind_ty(
                  nm,
                  al_nth(int64_t{1}, bv),
                  xal_t9c_ty_of(al_nth(int64_t{1}, bv), al_at_c<5>(ictx), al_at_c<7>(ictx)),
                  al_at_c<1>(ir),
                  ictx
                );
              } else {
                return al_cons(true, al_at_c<1>(ir));
              }
            }()
          )),
          [&]() -> AlVal {
            const auto ncur = al_if(al_is_null(nm), [&]() { return cur; }, [&]() { return al_put(cur, al_string_downcase(al_str(nm)), ty); });
            const auto ncctx = al_if(al_is_null(nm), [&]() { return cctx; }, [&]() { return xal_t9c_drop_guarded(al_list(nm), cctx); });
            return xal_t9c_rw_binds(
              al_tail(bs),
              al_if(seq, [&]() { return ncur; }, [&]() { return ienv; }),
              ncur,
              seq,
              al_if(seq, [&]() { return ncctx; }, [&]() { return ictx; }),
              ncctx,
              al_cons(al_list(bv, al_at_c<0>(ir)), acc)
            );
          }()
        );
      }()
    );
  }
}

/// Rewrites a body form list like `xal-t9c-rw-list`, also returning the inferred type of its last form (nil for an
/// empty or dotted list), so a `let` has the type its body returns.
// local
[[nodiscard]] XalRespair xal_t9c_rw_body(AlVal xs, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx, std::vector<AlVal> acc, AlVal lty) {
  if (al_is_null(xs)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(acc), lty});
  } else if (!al_is_pair(xs)) {
    return al_cons(true, std::vector<AlVal>{xal_rev_append(acc, xs), nullptr});
  } else {
    return xal_let_ok(
      (r(xal_t9c_rw(al_head(xs), env, ctx)))(),
      xal_t9c_rw_body(al_tail(xs), env, ctx, al_cons(al_at_c<0>(r), acc), al_at_c<1>(r))
    );
  }
}

/// Rewrites `let` / `let*` / `par-let`, threading binder types into the body environment; the form has the type of
/// its last body form, as in the compiler.
// local
[[nodiscard]] XalRespair xal_t9c_rw_let(AlVal e, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx, bool seq) {
  if (!al_is_pair(al_tail(e))) {
    return xal_t9c_rw_plain(e, xal_t9c_head(e), env, ctx);
  } else {
    return xal_let_ok(
      (br(xal_t9c_rw_binds(al_head(al_tail(e)), env, env, seq, ctx, ctx, {})))(),
      xal_let_ok(
        (body(xal_t9c_rw_body(al_tail(al_tail(e)), al_at_c<1>(br), al_at_c<2>(br), {}, nullptr)))(),
        al_cons(true, std::vector<AlVal>{
          al_cons(al_head(e), al_cons(al_at_c<0>(br), al_at_c<0>(body))),
          al_at_c<1>(body),
        })
      )
    );
  }
}

/// Rewrites a lambda body after checking parameter shadowing, clearing lambda params as unknown.
// local
[[nodiscard]] XalRespair xal_t9c_rw_lambda(AlVal e, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx) {
  if (!al_is_pair(al_tail(e))) {
    return al_cons(true, std::vector<AlVal>{e, nullptr});
  } else {
    const auto ps = al_head(al_tail(e));
    const auto bnames = xal_t9c_binder_names(ps, nullptr);
    const auto nenv = xal_t9c_clear_pat(al_list(ps), env);
    const auto lctx = xal_t9c_drop_guarded(bnames, ctx);
    const auto rest = al_tail(al_tail(e));
    const auto sp = xal_t9c_split_at(
      rest,
      ((al_is_pair(rest) && al_eq(al_head(rest), al_sym("->"))) ? int64_t{2} : int64_t{0}),
      nullptr
    );
    return xal_let_ok(
      (_sh(xal_t9c_check_shadow(bnames, ctx)))(body(xal_t9c_rw_list(al_tail(sp), nenv, lctx, nullptr))),
      al_cons(true, std::vector<AlVal>{
        al_cons(al_head(e), al_cons(ps, xal_append_fast(al_head(sp), body))),
        nullptr,
      })
    );
  }
}

/// Rewrites `bind` / `mv-let` after checking binder shadowing; its multiple-value binders shadow as unknown.
// local
[[nodiscard]] XalRespair xal_t9c_rw_bind(AlVal e, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx) {
  if (!(al_is_pair(al_tail(e)) && al_is_pair(al_tail(al_tail(e))))) {
    return xal_t9c_rw_plain(e, xal_t9c_head(e), env, ctx);
  } else {
    const auto bnames = xal_t9c_binder_names(al_head(al_tail(e)), nullptr);
    const auto nenv = xal_t9c_clear_pat(al_list(al_head(al_tail(e))), env);
    const auto bctx = xal_t9c_drop_guarded(bnames, ctx);
    return xal_let_ok(
      (_sh(xal_t9c_check_shadow(bnames, ctx)))(pr(xal_t9c_rw(al_nth(int64_t{2}, e), env, ctx)), body(xal_t9c_rw_list(al_tail(al_tail(al_tail(e))), nenv, bctx, nullptr))),
      al_cons(true, std::vector<AlVal>{
        al_cons(al_head(e), al_cons(al_head(al_tail(e)), al_cons(al_at_c<0>(pr), body))),
        nullptr,
      })
    );
  }
}

/// Rewrites each match arm under a pattern-shadowed environment, refusing patterns that shadow trait/generic names.
// local
[[nodiscard]] XalRespair xal_t9c_rw_clauses(AlVal cls, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx, std::vector<AlVal> acc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(cls)) {
    return al_cons(true, xal_rev_append(acc, cls));
  } else {
    const auto sp = xal_split_match_clause(al_head(cls));
    if (al_is_null(al_at_c<0>(sp))) {
      return xal_t9c_rw_clauses(al_tail(cls), env, ctx, al_cons(al_head(cls), acc));
    } else {
      const auto pnames = xal_t9c_pat_names(al_list(al_at_c<1>(sp)), nullptr);
      const auto nenv = xal_t9c_clear_pat(al_list(al_at_c<1>(sp)), env);
      const auto cctx = xal_t9c_drop_guarded(pnames, ctx);
      return xal_let_ok(
        (_sh(xal_t9c_check_shadow(pnames, ctx)))(gr(al_if(al_truthy(al_at_c<2>(sp)), [&]() { return xal_t9c_rw(al_at_c<3>(sp), nenv, cctx); }, [&]() { return al_cons(true, std::vector<AlVal>{nullptr, nullptr}); })), br(xal_t9c_rw_list(al_at_c<4>(sp), nenv, cctx, nullptr))),
        xal_t9c_rw_clauses(
          al_tail(cls),
          env,
          ctx,
          al_cons(al_if(al_truthy(al_at_c<2>(sp)), [&]() { return al_cons(al_at_c<1>(sp), al_cons(al_head(al_tail(al_head(cls))), al_cons(al_at_c<0>(gr), br))); }, [&]() { return al_cons(al_at_c<1>(sp), br); }), acc)
        )
      );
    }
  }
}

/// Rewrites a `match`: patterns stay verbatim and only the scrutinee, guards and arm bodies are rewritten.
// local
[[nodiscard]] XalRespair xal_t9c_rw_match(AlVal e, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx) {
  if (!al_is_pair(al_tail(e))) {
    return al_cons(true, std::vector<AlVal>{e, nullptr});
  } else {
    return xal_let_ok(
      (sr(xal_t9c_rw(al_head(al_tail(e)), env, ctx)))(cls(xal_t9c_rw_clauses(al_tail(al_tail(e)), env, ctx, {}))),
      al_cons(true, std::vector<AlVal>{al_cons(al_head(e), al_cons(al_at_c<0>(sr), cls)), nullptr})
    );
  }
}

/// Rewrites the bodies of `case` arms, leaving every literal key list untouched.
// local
[[nodiscard]] XalRespair xal_t9c_rw_case_cls(AlVal cls, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx, std::vector<AlVal> acc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(cls)) {
    return al_cons(true, xal_rev_append(acc, cls));
  } else if (!(al_is_pair(al_head(cls)) && al_truthy(xal_proper_list_p(al_head(cls))))) {
    return xal_t9c_rw_case_cls(al_tail(cls), env, ctx, al_cons(al_head(cls), acc));
  } else {
    return xal_let_ok(
      (br(xal_t9c_rw_list(al_tail(al_head(cls)), env, ctx, nullptr)))(),
      xal_t9c_rw_case_cls(
        al_tail(cls),
        env,
        ctx,
        al_cons(al_cons(al_head(al_head(cls)), br), acc)
      )
    );
  }
}

/// Rewrites a `case` scrutinee and arm bodies while its datum keys stay verbatim.
// local
[[nodiscard]] XalRespair xal_t9c_rw_case(AlVal e, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx) {
  if (!al_is_pair(al_tail(e))) {
    return al_cons(true, std::vector<AlVal>{e, nullptr});
  } else {
    return xal_let_ok(
      (sr(xal_t9c_rw(al_head(al_tail(e)), env, ctx)))(cls(xal_t9c_rw_case_cls(al_tail(al_tail(e)), env, ctx, {}))),
      al_cons(true, std::vector<AlVal>{al_cons(al_head(e), al_cons(al_at_c<0>(sr), cls)), nullptr})
    );
  }
}

/// Rewrites every test and body expression of a `cond` clause list.
// local
[[nodiscard]] XalRespair xal_t9c_rw_cond_cls(AlVal cls, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx, std::vector<AlVal> acc) {
  if (al_is_null(cls)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(cls)) {
    return al_cons(true, xal_rev_append(acc, cls));
  } else if (!(al_is_pair(al_head(cls)) && al_truthy(xal_proper_list_p(al_head(cls))))) {
    return xal_t9c_rw_cond_cls(al_tail(cls), env, ctx, al_cons(al_head(cls), acc));
  } else {
    return xal_let_ok(
      (br(xal_t9c_rw_list(al_head(cls), env, ctx, nullptr)))(),
      xal_t9c_rw_cond_cls(al_tail(cls), env, ctx, al_cons(br, acc))
    );
  }
}

/// Rewrites a `cond`, keeping its clause structure intact.
// local
[[nodiscard]] XalRespair xal_t9c_rw_cond(AlVal e, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx) {
  return xal_let_ok(
    (cls(xal_t9c_rw_cond_cls(al_tail(e), env, ctx, {})))(),
    al_cons(true, std::vector<AlVal>{al_cons(al_head(e), cls), nullptr})
  );
}

/// Infers a trait call's receiver type across every parameter whose trait type is `tvlow`, failing closed if
/// any such argument has an unknown type or disagrees with another receiver position. Accepts a bare `nil`
/// literal as the false value once a preceding receiver established `bool`, matching the compiler.
// local
[[nodiscard]] XalRespair xal_t9c_find_receiver_ty(AlVal tps, AlVal args, std::vector<AlVal> atys, std::string tvlow, AlVal cur, std::string hn) {
  if ((!al_is_pair(tps)) || al_list_empty(atys)) {
    if (al_is_null(cur)) {
      return al_cons(nullptr, al_cat("Trait error: unconstrained trait method call ", hn, ": the receiver type cannot be inferred"));
    } else {
      return al_cons(true, cur);
    }
  } else {
    const auto pty = al_nth(int64_t{1}, al_head(tps));
    if (!(al_is_sym(pty) && (!al_is_null(pty)) && al_equal(al_string_downcase(al_str(pty)), tvlow))) {
      return xal_t9c_find_receiver_ty(
        al_tail(tps),
        al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
        al_tail(atys),
        tvlow,
        cur,
        hn
      );
    } else {
      const auto aty = al_head(atys);
      if (al_equal(cur, "bool") && al_is_pair(args) && al_is_null(al_head(args))) {
        return xal_t9c_find_receiver_ty(al_tail(tps), al_tail(args), al_tail(atys), tvlow, cur, hn);
      } else if (al_is_null(aty) || ((!al_is_str(aty)) && (!al_is_pair(aty)))) {
        return al_cons(nullptr, al_cat("Trait error: unconstrained trait method call ", hn, ": the receiver type cannot be inferred"));
      } else if ((!al_is_null(cur)) && (!(al_equal(xal_t9c_ty_key(cur), xal_t9c_ty_key(aty))))) {
        return al_cons(nullptr, al_cat("Trait error: inconsistent receiver types in trait method call ", hn));
      } else {
        return xal_t9c_find_receiver_ty(
          al_tail(tps),
          al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
          al_tail(atys),
          tvlow,
          aty,
          hn
        );
      }
    }
  }
}

/// Resolves a trait method call against the static receiver type across all `tv`-typed parameters: inside a
/// generic the receiver's type variable must carry this trait, at a concrete type the impl must exist.
// local
[[nodiscard]] XalRespair xal_t9c_rw_trait_call(AlVal e, std::string hn, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx) {
  const auto tlow = al_get(al_at_c<0>(ctx), hn);
  const auto trec = al_get(al_at_c<1>(ctx), tlow);
  const auto tm = xal_t9c_find_method(al_at_c<2>(trec), hn);
  const auto nargs = xal_proper_list_len(al_tail(e));
  const auto want = xal_proper_list_len(al_at_c<1>(tm));
  if (!(nargs == want)) {
    return al_cons(nullptr, al_cat("Trait error: arity mismatch: trait method ", hn, " expects ", al_str(want), " arguments but got ", al_str(nargs)));
  } else if (nargs == int64_t{0}) {
    return al_cons(nullptr, al_cat("Trait error: trait method ", hn, " has no receiver argument"));
  } else {
    return xal_let_ok(
      (ar(xal_t9c_rw_args(al_tail(e), env, ctx, nullptr, nullptr)))(rty(
        xal_t9c_find_receiver_ty(
          al_at_c<1>(tm),
          al_tail(e),
          al_at_c<1>(ar),
          al_string_downcase(al_str(al_at_c<1>(trec))),
          nullptr,
          hn
        )
      )),
      [&]() -> AlVal {
        const auto tvlow = al_string_downcase(al_str(al_at_c<1>(trec)));
        const auto rkey = xal_t9c_ty_key(rty);
        const auto rsub = al_put(AlMap{}, tvlow, xal_t9c_ty_expr(rty));
        const auto rt = xal_t9c_ty_of(xal_t9c_subst(al_at_c<2>(tm), rsub), al_at_c<5>(ctx), al_at_c<7>(ctx));
        return xal_let_ok(
          (_nr(al_if(al_eq(al_at_c<6>(ctx), al_sym("check")), [&]() { return xal_t9c_check_trait_nonrecv(al_at_c<1>(tm), al_at_c<1>(ar), tvlow, rsub, ctx, hn); }, [&]() { return al_cons(true, true); })))(),
          [&]() -> AlVal {
            if (al_is_str(rty) && al_has(al_at_c<5>(ctx), rty)) {
              if (!(al_truthy(xal_t9c_str_mem_p(tlow, al_get(al_at_c<5>(ctx), rty))))) {
                return al_cons(nullptr, al_cat("Trait error: unconstrained trait method call ", hn, ": type variable ", rty, " is not constrained by trait ", tlow));
              } else {
                return al_cons(true, std::vector<AlVal>{al_cons(al_head(e), al_at_c<0>(ar)), rt});
              }
            } else if (!(al_truthy(xal_t9c_concrete_ty_p(rty, al_at_c<7>(ctx))) ||
              xal_t9c_container_ty_p(rty, al_at_c<7>(ctx)))) {
              return al_cons(nullptr, al_cat("Trait error: unconstrained trait method call ", hn));
            } else if (!(al_has(al_at_c<2>(ctx), al_cat(tlow, "/", rkey)))) {
              return al_cons(nullptr, al_cat("Trait error: missing impl of trait ", tlow, " for ", rkey));
            } else {
              return al_cons(true, std::vector<AlVal>{al_cons(xal_t9c_impl_name(tlow, rkey, hn), al_at_c<0>(ar)), rt});
            }
          }()
        );
      }()
    );
  }
}

/// Canonical lowercase s-expression rendering of a `xal-t9c-ty-of` type value, the key a parameterized
/// impl's type component is z-encoded from: `("list" "i64")` renders as `(list i64)`, exactly as
/// `xa-tr-ty-key` keys it, so the mangled components stay injective and contain no bare `_`.
// local
[[nodiscard]] std::string xal_t9c_ty_key(AlVal cty) {
  if (al_is_str(cty)) {
    return al_narrow<std::string>(cty);
  } else if (al_is_pair(cty) && al_truthy(xal_proper_list_p(cty))) {
    return al_cat("(", xal_join(xal_t9c_ty_key_list(cty, {}), " "), ")");
  } else {
    return "";
  }
}

/// Renders every component of a container type value for `xal-t9c-ty-key`.
// local
[[nodiscard]] std::vector<std::string> xal_t9c_ty_key_list(AlVal xs, std::vector<std::string> acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xal_t9c_ty_key_list(al_tail(xs), al_cons(xal_t9c_ty_key(al_head(xs)), acc));
  }
}

/// Rebuilds the Alien type EXPRESSION of a type value, so an instantiated impl's parameters and return type
/// are written in the source language again (`("list" "i64")` -> `(list i64)`).
// local
[[nodiscard]] AlVal xal_t9c_ty_expr(AlVal cty) {
  if (al_is_str(cty)) {
    return al_sym(cty);
  } else if (al_is_pair(cty) && al_truthy(xal_proper_list_p(cty))) {
    return al_cons(al_sym(al_head(cty)), xal_t9c_ty_expr_list(al_tail(cty), {}));
  } else {
    return nullptr;
  }
}

/// Rebuilds the type-expression arguments of a container type value.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_ty_expr_list(AlVal xs, std::vector<AlVal> acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xal_t9c_ty_expr_list(al_tail(xs), al_cons(xal_t9c_ty_expr(al_head(xs)), acc));
  }
}

/// True for a container type value a parameterized impl may be attached to: a `list`, `pair`, `vec` or
/// `pvec` whose component types are themselves modelled.
// local
[[nodiscard]] bool xal_t9c_container_ty_p(AlVal cty, std::unordered_map<std::string, bool> mts) {
  return (al_is_pair(cty) &&
    al_truthy(xal_proper_list_p(cty)) &&
    al_is_str(al_head(cty)) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_head(cty);
      return (al_equal(h, "list") || al_equal(h, "pair") || al_equal(h, "pvec"));
    }()) &&
    xal_t9c_container_args_ok_p(al_tail(cty), mts));
}

/// Component check of `xal-t9c-container-ty-p`.
// local
[[nodiscard]] bool xal_t9c_container_args_ok_p(AlVal xs, std::unordered_map<std::string, bool> mts) {
  if (!al_is_pair(xs)) {
    return true;
  } else if (al_truthy(xal_t9c_concrete_ty_p(al_head(xs), mts)) ||
    xal_t9c_container_ty_p(al_head(xs), mts)) {
    return xal_t9c_container_args_ok_p(al_tail(xs), mts);
  } else {
    return false;
  }
}

/// Nesting depth of a type value, the measure the parameterized-impl recursion cap of 16 bounds.
// local
[[nodiscard]] int64_t xal_t9c_ty_depth(AlVal cty) {
  if (!(al_is_pair(cty) && al_truthy(xal_proper_list_p(cty)))) {
    return int64_t{0};
  } else {
    return al_fx_add(int64_t{1}, xal_t9c_ty_depth_list(al_tail(cty), int64_t{0}));
  }
}

/// Deepest component of a container type value.
// local
[[nodiscard]] int64_t xal_t9c_ty_depth_list(AlVal xs, int64_t best) {
  if (!al_is_pair(xs)) {
    return best;
  } else {
    return xal_t9c_ty_depth_list(
      al_tail(xs),
      [&]() -> AlVal {
        const auto d = xal_t9c_ty_depth(al_head(xs));
        if (d > best) {
          return d;
        } else {
          return best;
        }
      }()
    );
  }
}

/// Parses one parameterized `(impl ((a Ord) ...) (Trait <pattern>) member ...)` block into the record
/// (vec trait-low constraints pattern members what), failing closed on every malformed shape.
// local
[[nodiscard]] XalRespair xal_t9c_parse_param_impl(AlVal f, std::unordered_map<std::string, AlVal> traits) {
  const auto cs = al_head(al_tail(f));
  const auto hdr = al_nth(int64_t{2}, f);
  if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) >= int64_t{3}))) {
    return al_cons(nullptr, "Trait error: malformed parameterized impl block");
  } else if (!(al_is_pair(cs) && al_truthy(xal_proper_list_p(cs)))) {
    return al_cons(nullptr, "Trait error: malformed constraint list of a parameterized impl");
  } else if (!(al_is_pair(hdr) &&
    al_truthy(xal_proper_list_p(hdr)) &&
    (xal_proper_list_len(hdr) == int64_t{2}) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))))) {
    return al_cons(nullptr, "Trait error: malformed parameterized impl header, expected (TraitName Pattern)");
  } else {
    const auto tlow = al_string_downcase(al_str(al_head(hdr)));
    if (!(al_has(traits, tlow))) {
      return al_cons(nullptr, al_cat("Trait error: impl of undeclared trait ", tlow));
    } else {
      return xal_let_ok(
        (bs(xal_t9c_parse_impl_cstrs(cs, al_head(hdr), traits, {}, {})))(),
        al_cons(true, std::vector<AlVal>{
          tlow,
          bs,
          al_nth(int64_t{1}, hdr),
          al_tail(al_tail(al_tail(f))),
          al_cat("impl (", tlow, " ", al_format_sexp(al_nth(int64_t{1}, hdr)), ")"),
        })
      );
    }
  }
}

/// Validates a parameterized impl's `((a Ord) (b Ord))` constraint list, closing each variable's bounds
/// under the supertrait relation and rejecting undeclared traits and duplicate variables.
// local
[[nodiscard]] XalRespair xal_t9c_parse_impl_cstrs(AlVal cs, AlVal tname, std::unordered_map<std::string, AlVal> traits, std::unordered_map<std::string, bool> seen, std::vector<AlVal> acc) {
  if (al_is_null(cs)) {
    return al_cons(true, al_reverse(acc));
  } else if (!(al_is_pair(cs) &&
    al_is_pair(al_head(cs)) &&
    al_truthy(xal_proper_list_p(al_head(cs))) &&
    (xal_proper_list_len(al_head(cs)) >= int64_t{2}) &&
    al_truthy(xal_tparam_sym_valid_p(al_head(al_head(cs)))))) {
    return al_cons(nullptr, al_cat("Trait error: every constraint of impl ", al_str(tname), " must be a (tyvar Trait ...) pair"));
  } else if (al_has(seen, al_string_downcase(al_str(al_head(al_head(cs)))))) {
    return al_cons(nullptr, al_cat("Trait error: duplicate type variable ", al_str(al_head(al_head(cs))), " in impl ", al_str(tname)));
  } else {
    const auto tv = al_head(al_head(cs));
    return xal_let_ok(
      (bs0(xal_t9c_parse_bounds(al_tail(al_head(cs)), tname, tv, traits, AlMap{}, nullptr)))(bs(xal_t9c_close_bounds(bs0, traits))),
      xal_t9c_parse_impl_cstrs(
        al_tail(cs),
        tname,
        traits,
        al_put(seen, al_string_downcase(al_str(tv)), true),
        al_cons(al_cons(al_string_downcase(al_str(tv)), bs), acc)
      )
    );
  }
}

/// Matches a parameterized impl's type pattern against a concrete type value, binding each constraint type
/// variable; returns (cons t solution) or (cons nil nil) when the pattern does not apply.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t9c_match_pat(AlVal pat, AlVal cty, std::unordered_map<std::string, AlVal> tvs, std::unordered_map<std::string, AlVal> sol) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_has(tvs, al_string_downcase(al_str(pat)))) {
    const auto k = al_string_downcase(al_str(pat));
    if (!(al_has(sol, k))) {
      return std::pair<bool, AlVal>{true, al_put(sol, k, cty)};
    } else if (al_equal(xal_t9c_ty_key(al_get(sol, k)), xal_t9c_ty_key(cty))) {
      return std::pair<bool, AlVal>{true, sol};
    } else {
      return std::pair<bool, AlVal>{nullptr, nullptr};
    }
  } else if (al_is_sym(pat) && (!al_is_null(pat))) {
    if (al_is_str(cty) && al_equal(al_string_downcase(al_str(pat)), cty)) {
      return std::pair<bool, AlVal>{true, sol};
    } else {
      return std::pair<bool, AlVal>{nullptr, nullptr};
    }
  } else if (al_is_pair(pat) &&
    al_truthy(xal_proper_list_p(pat)) &&
    al_is_sym(al_head(pat)) &&
    al_is_pair(cty) &&
    al_truthy(xal_proper_list_p(cty)) &&
    al_is_str(al_head(cty)) &&
    al_equal(al_string_downcase(al_str(al_head(pat))), al_head(cty)) &&
    (xal_proper_list_len(al_tail(pat)) == xal_proper_list_len(al_tail(cty)))) {
    return xal_t9c_match_pat_list(al_tail(pat), al_tail(cty), tvs, sol);
  } else {
    return std::pair<bool, AlVal>{nullptr, nullptr};
  }
}

/// Matches the arguments of a container pattern componentwise.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t9c_match_pat_list(AlVal ps, AlVal cs, std::unordered_map<std::string, AlVal> tvs, std::unordered_map<std::string, AlVal> sol) {
  if ((!al_is_pair(ps)) && (!al_is_pair(cs))) {
    return std::pair<bool, AlVal>{true, sol};
  } else if ((!al_is_pair(ps)) || (!al_is_pair(cs))) {
    return std::pair<bool, AlVal>{nullptr, nullptr};
  } else {
    const auto r = xal_t9c_match_pat(al_head(ps), al_head(cs), tvs, sol);
    if (al_is_null(al_head(r))) {
      return std::pair<bool, AlVal>{nullptr, nullptr};
    } else {
      return xal_t9c_match_pat_list(al_tail(ps), al_tail(cs), tvs, al_tail(r));
    }
  }
}

/// The type-variable set of a parameterized impl's constraint list.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_pimpl_tvs(std::vector<AlVal> bs, std::unordered_map<std::string, AlVal> acc) {
  if (al_list_empty(bs)) {
    return acc;
  } else {
    return xal_t9c_pimpl_tvs(al_tail(bs), al_put(acc, al_head(al_head(bs)), al_tail(al_head(bs))));
  }
}

/// True for an `(impl ((a Ord)) (Trait pattern) ...)` block, whose first argument is a constraint list.
// local
[[nodiscard]] bool xal_t9c_param_impl_p(AlVal f) {
  return (al_eq(xal_t9c_kind(f), al_sym("impl")) &&
    al_truthy(xal_proper_list_p(f)) &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_head(al_tail(f))) &&
    al_is_pair(al_head(al_head(al_tail(f)))));
}

/// Collects and validates every parameterized impl of the program.
// local
[[nodiscard]] XalRespair xal_t9c_collect_param_impls(AlVal forms, std::unordered_map<std::string, AlVal> traits, std::vector<AlVal> acc) {
  if (!al_is_pair(forms)) {
    return al_cons(true, al_reverse(acc));
  } else if (xal_t9c_param_impl_p(al_head(forms))) {
    return xal_let_ok(
      (pr(xal_t9c_parse_param_impl(al_head(forms), traits)))(),
      xal_t9c_collect_param_impls(al_tail(forms), traits, al_cons(pr, acc))
    );
  } else {
    return xal_t9c_collect_param_impls(al_tail(forms), traits, acc);
  }
}

/// Structural membership of a type value in a demand list, compared by canonical key.
// local
[[nodiscard]] bool xal_t9c_ty_mem_p(AlVal cty, std::vector<AlVal> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_equal(xal_t9c_ty_key(al_head(xs)), xal_t9c_ty_key(cty))) {
    return true;
  } else {
    return xal_t9c_ty_mem_p(cty, al_tail(xs));
  }
}

/// Adds one type value and every sub-component of it to the demand set a parameterized impl is
/// monomorphized against: a program that reads an element back out of `(list (list i64))` demands the
/// inner `(list i64)` too.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_add_demand(AlVal cty, std::vector<AlVal> acc) {
  if (al_is_null(cty)) {
    return acc;
  } else {
    const auto acc1 = al_if(xal_t9c_ty_mem_p(cty, acc), [&]() { return acc; }, [&]() { return al_cons(cty, acc); });
    if (al_is_pair(cty) && al_truthy(xal_proper_list_p(cty))) {
      return xal_t9c_add_demand_list(al_tail(cty), acc1);
    } else {
      return acc1;
    }
  }
}

/// Adds every component of a container type value to the demand set.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_add_demand_list(AlVal xs, std::vector<AlVal> acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    return xal_t9c_add_demand_list(al_tail(xs), xal_t9c_add_demand(al_head(xs), acc));
  }
}

/// Walks the elements of a form for `xal-t9c-demand-walk`.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_demand_walk_list(AlVal xs, std::unordered_map<std::string, bool> mts, std::vector<AlVal> acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    return xal_t9c_demand_walk_list(al_tail(xs), mts, xal_t9c_demand_walk(al_head(xs), mts, acc));
  }
}

/// Walks a form collecting every sub-expression that reads as a modelled container type.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_demand_walk(AlVal e, std::unordered_map<std::string, bool> mts, std::vector<AlVal> acc) {
  if (!(al_is_pair(e) && al_truthy(xal_proper_list_p(e)))) {
    return acc;
  } else {
    const auto cty = xal_t9c_ty_of(e, AlMap{}, mts);
    if (xal_t9c_container_ty_p(cty, mts)) {
      return xal_t9c_add_demand(cty, acc);
    } else {
      return xal_t9c_demand_walk_list(e, mts, acc);
    }
  }
}

/// The demand set of the whole program: every modelled container type its forms mention, which is what
/// drives on-demand monomorphization of the parameterized impls.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_demand_types(AlVal forms, std::unordered_map<std::string, bool> mts, std::vector<AlVal> acc) {
  if (!al_is_pair(forms)) {
    return al_reverse(acc);
  } else {
    return xal_t9c_demand_types(al_tail(forms), mts, xal_t9c_demand_walk(al_head(forms), mts, acc));
  }
}

/// Substitution mapping each solved impl type variable to the concrete type EXPRESSION it stands for.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_pimpl_sub(std::vector<std::string> keys, std::unordered_map<std::string, AlVal> sol, std::unordered_map<std::string, AlVal> acc) {
  if (al_list_empty(keys)) {
    return acc;
  } else {
    return xal_t9c_pimpl_sub(
      al_tail(keys),
      sol,
      al_put(acc, al_head(keys), xal_t9c_ty_expr(al_get(sol, al_head(keys))))
    );
  }
}

/// Component check of `xal-t9c-check-elem-impls` over one type variable's trait bounds.
// local
[[nodiscard]] XalRespair xal_t9c_check_elem_bounds(std::vector<std::string> tr_list, std::string ty, std::unordered_map<std::string, bool> impls, std::string what) {
  if (al_list_empty(tr_list)) {
    return al_cons(true, nullptr);
  } else if (al_has(impls, al_cat(al_head(tr_list), "/", ty))) {
    return xal_t9c_check_elem_bounds(al_tail(tr_list), ty, impls, what);
  } else {
    return al_cons(nullptr, al_cat("Trait error: ", what, " needs an impl of trait ", al_head(tr_list), " for ", ty));
  }
}

/// True when every element impl a parameterized instance needs already exists. A container whose elements do
/// not implement the bounds is not an instance of the impl at all, so it is skipped rather than generated.
// local
[[nodiscard]] std::pair<bool, AlVal> xal_t9c_elem_impls_ok_p(std::vector<AlVal> bs, std::unordered_map<std::string, AlVal> sol, std::unordered_map<std::string, bool> impls) {
  if (al_list_empty(bs)) {
    return std::pair<bool, AlVal>{true, nullptr};
  } else {
    const auto tv = al_head(al_head(bs));
    const auto ty = xal_t9c_ty_key(al_get(sol, tv));
    if (al_is_null(al_head(xal_t9c_check_elem_bounds(al_tail(al_head(bs)), ty, impls, "")))) {
      return std::pair<bool, AlVal>{nullptr, nullptr};
    } else {
      return xal_t9c_elem_impls_ok_p(al_tail(bs), sol, impls);
    }
  }
}

/// Instantiates one parameterized impl at one demanded concrete type, producing an ordinary concrete
/// `(impl (Trait <type>) member ...)` form the normal lowering then verifies with full kernel certificates.
// local
[[nodiscard]] XalRespair xal_t9c_inst_param_impl(std::vector<AlVal> p, AlVal cty, std::unordered_map<std::string, AlVal> sol) {
  const auto tvs = xal_t9c_pimpl_tvs(al_at_c<1>(p), {});
  const auto sub = xal_t9c_pimpl_sub(al_map_keys(tvs), sol, {});
  const auto tvset = xal_t9c_tvset_of_keys(al_map_keys(tvs), {});
  return xal_let_ok(
    (members(xal_t9c_inst_members(al_at_c<3>(p), sub, tvset, {})))(),
    al_cons(true, al_cons(al_sym("impl"), al_cons(al_list(al_sym(al_at_c<0>(p)), xal_t9c_ty_expr(cty)), members)))
  );
}

/// Marks every impl type variable so one used in a value position fails closed during instantiation.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_tvset_of_keys(std::vector<std::string> ks, std::unordered_map<std::string, AlVal> acc) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    return xal_t9c_tvset_of_keys(al_tail(ks), al_put(acc, al_head(ks), true));
  }
}

/// Capture-avoiding instantiation of one parameterized impl member: the impl type variables are replaced
/// inside TYPE annotations only, never in value binders or value references.
// local
[[nodiscard]] XalRespair xal_t9c_inst_member(AlVal d, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset) {
  if (!(al_is_pair(d) &&
    al_truthy(xal_proper_list_p(d)) &&
    (xal_proper_list_len(d) >= int64_t{5}) &&
    al_eq(al_nth(int64_t{3}, d), al_sym("->")))) {
    return al_cons(nullptr, "Trait error: malformed member def in a parameterized impl");
  } else {
    const auto nps = xal_t9c_subst_binders(al_nth(int64_t{2}, d), sub, nullptr);
    const auto nret = xal_t9c_subst(al_nth(int64_t{4}, d), sub);
    return xal_let_ok(
      (tail(xal_t9c_inst_list(al_tail(al_tail(al_tail(al_tail(al_tail(d))))), sub, tvset, nullptr)))(),
      al_cons(true, al_cons(al_head(d), al_cons(al_head(al_tail(d)), al_cons(nps, al_cons(al_sym("->"), al_cons(nret, tail))))))
    );
  }
}

/// Instantiates every member of a parameterized impl in source order.
// local
[[nodiscard]] XalRespair xal_t9c_inst_members(AlVal ms, std::unordered_map<std::string, AlVal> sub, std::unordered_map<std::string, AlVal> tvset, std::vector<AlVal> acc) {
  if (!al_is_pair(ms)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xal_let_ok(
      (mr(xal_t9c_inst_member(al_head(ms), sub, tvset)))(),
      xal_t9c_inst_members(al_tail(ms), sub, tvset, al_cons(mr, acc))
    );
  }
}

/// Structural unifiability of two impl type patterns: a constraint type variable on either side unifies
/// with anything, so `(list a)` and `(list b)` overlap and `(list a)` and `(pair a b)` do not.
// local
[[nodiscard]] bool xal_t9c_pats_unify_p(AlVal a, AlVal b, std::unordered_map<std::string, AlVal> atvs, std::unordered_map<std::string, AlVal> btvs) {
  if (al_is_sym(a) && (!al_is_null(a)) && al_has(atvs, al_string_downcase(al_str(a)))) {
    return true;
  } else if (al_is_sym(b) && (!al_is_null(b)) && al_has(btvs, al_string_downcase(al_str(b)))) {
    return true;
  } else if (al_is_sym(a) && al_is_sym(b)) {
    return al_equal(al_string_downcase(al_str(a)), al_string_downcase(al_str(b)));
  } else if (al_is_pair(a) &&
    al_truthy(xal_proper_list_p(a)) &&
    al_is_pair(b) &&
    al_truthy(xal_proper_list_p(b)) &&
    (xal_proper_list_len(a) == xal_proper_list_len(b))) {
    return xal_t9c_pats_unify_list_p(a, b, atvs, btvs);
  } else {
    return false;
  }
}

/// Componentwise unifiability of two impl type patterns.
// local
[[nodiscard]] bool xal_t9c_pats_unify_list_p(AlVal as, AlVal bs, std::unordered_map<std::string, AlVal> atvs, std::unordered_map<std::string, AlVal> btvs) {
  if ((!al_is_pair(as)) && (!al_is_pair(bs))) {
    return true;
  } else if ((!al_is_pair(as)) || (!al_is_pair(bs))) {
    return false;
  } else if (!(xal_t9c_pats_unify_p(al_head(as), al_head(bs), atvs, btvs))) {
    return false;
  } else {
    return xal_t9c_pats_unify_list_p(al_tail(as), al_tail(bs), atvs, btvs);
  }
}

/// True when some parameterized impl of trait `tlow` has a pattern that unifies with `pat`.
// local
[[nodiscard]] bool xal_t9c_pimpl_covers_p(std::vector<AlVal> ps, std::string tlow, AlVal pat, std::unordered_map<std::string, AlVal> tvs) {
  if (al_list_empty(ps)) {
    return false;
  } else if (al_equal(al_at_c<0>(al_head(ps)), tlow) &&
    xal_t9c_pats_unify_p(
      pat,
      al_at_c<2>(al_head(ps)),
      tvs,
      xal_t9c_pimpl_tvs(al_at_c<1>(al_head(ps)), {})
    )) {
    return true;
  } else {
    return xal_t9c_pimpl_covers_p(al_tail(ps), tlow, pat, tvs);
  }
}

/// Every supertrait of a parameterized impl's trait needs a parameterized impl of its own that covers the
/// same shape, or the generated instance would call a supertrait method with no impl behind it.
// local
[[nodiscard]] XalRespair xal_t9c_check_pimpl_supers(std::vector<std::string> sups, std::vector<AlVal> ps, std::vector<AlVal> p, std::unordered_map<std::string, AlVal> tvs) {
  if (al_list_empty(sups)) {
    return al_cons(true, nullptr);
  } else if (xal_t9c_pimpl_covers_p(ps, al_head(sups), al_at_c<2>(p), tvs)) {
    return xal_t9c_check_pimpl_supers(al_tail(sups), ps, p, tvs);
  } else {
    return al_cons(nullptr, al_cat("Trait error: ", al_at_c<4>(p), " needs a parameterized impl of its supertrait ", al_head(sups), " for the same type"));
  }
}

/// Rejects two parameterized impls of one trait whose patterns can both match a single concrete type.
// local
[[nodiscard]] XalRespair xal_t9c_check_pimpl_overlap(std::vector<AlVal> rest, std::vector<AlVal> p, std::unordered_map<std::string, AlVal> tvs) {
  if (al_list_empty(rest)) {
    return al_cons(true, nullptr);
  } else if (al_equal(al_at_c<0>(al_head(rest)), al_at_c<0>(p)) &&
    xal_t9c_pats_unify_p(
      al_at_c<2>(p),
      al_at_c<2>(al_head(rest)),
      tvs,
      xal_t9c_pimpl_tvs(al_at_c<1>(al_head(rest)), {})
    )) {
    return al_cons(nullptr, al_cat("Trait error: overlapping impls: ", al_at_c<4>(p), " and ", al_at_c<4>(al_head(rest)), " both match one concrete type"));
  } else {
    return xal_t9c_check_pimpl_overlap(al_tail(rest), p, tvs);
  }
}

/// Rejects a parameterized impl that also matches a concrete impl of the same trait already in the program.
// local
[[nodiscard]] XalRespair xal_t9c_check_pimpl_concrete(std::vector<AlVal> cs, std::vector<AlVal> p, std::unordered_map<std::string, AlVal> tvs) {
  if (al_list_empty(cs)) {
    return al_cons(true, nullptr);
  } else if (al_equal(al_head(al_head(cs)), al_at_c<0>(p)) &&
    al_truthy(al_head(xal_t9c_match_pat(al_at_c<2>(p), al_tail(al_head(cs)), tvs, {})))) {
    return al_cons(nullptr, al_cat("Trait error: overlapping impls: ", al_at_c<4>(p), " also matches the concrete impl of ", al_at_c<0>(p), " for ", xal_t9c_ty_key(al_tail(al_head(cs)))));
  } else {
    return xal_t9c_check_pimpl_concrete(al_tail(cs), p, tvs);
  }
}

/// Validates one parameterized impl on its DEFINITION, whether or not the program ever demands an instance:
/// its members are checked against the trait signature at the pattern type (shape, purity, duplicates,
/// unknown and missing methods), its supertraits must be covered, and it may not overlap another impl.
// local
[[nodiscard]] XalRespair xal_t9c_validate_pimpl(std::vector<AlVal> p, std::vector<AlVal> rest, std::vector<AlVal> all, std::vector<AlVal> cs, std::unordered_map<std::string, AlVal> traits) {
  const auto tlow = al_at_c<0>(p);
  const auto tvs = xal_t9c_pimpl_tvs(al_at_c<1>(p), {});
  const auto trec = al_get(traits, tlow);
  const auto pkey = xal_t9c_ty_key_pat(al_at_c<2>(p));
  return xal_let_ok(
    (_o(xal_t9c_check_pimpl_overlap(rest, p, tvs)))(_c(xal_t9c_check_pimpl_concrete(cs, p, tvs)), sups(xal_t9c_supers_of(tlow, traits)), _s(xal_t9c_check_pimpl_supers(sups, all, p, tvs)), lr(
      xal_t9c_lower_members(
        al_at_c<3>(p),
        trec,
        tlow,
        pkey,
        al_at_c<2>(p),
        al_at_c<4>(p),
        AlMap{},
        nullptr
      )
    )),
    xal_let_ok(
      (_d(
        xal_t9c_add_defaults(
          al_at_c<2>(trec),
          trec,
          tlow,
          pkey,
          al_at_c<2>(p),
          al_at_c<4>(p),
          al_tail(lr),
          nullptr
        )
      ))(),
      al_cons(true, nullptr)
    )
  );
}

/// Canonical rendering of an impl type PATTERN, used only in messages and as a placeholder impl key.
// local
[[nodiscard]] std::string xal_t9c_ty_key_pat(AlVal pat) {
  if (al_is_sym(pat) && (!al_is_null(pat))) {
    return al_string_downcase(al_str(pat));
  } else if (al_is_pair(pat) && al_truthy(xal_proper_list_p(pat))) {
    return al_cat("(", xal_join(xal_t9c_ty_key_pat_list(pat, {}), " "), ")");
  } else {
    return "";
  }
}

/// Renders every component of an impl type pattern.
// local
[[nodiscard]] std::vector<std::string> xal_t9c_ty_key_pat_list(AlVal xs, std::vector<std::string> acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xal_t9c_ty_key_pat_list(al_tail(xs), al_cons(xal_t9c_ty_key_pat(al_head(xs)), acc));
  }
}

/// Validates every parameterized impl of the program in source order.
// local
[[nodiscard]] XalRespair xal_t9c_validate_pimpls(std::vector<AlVal> ps, std::vector<AlVal> all, std::vector<AlVal> cs, std::unordered_map<std::string, AlVal> traits) {
  if (al_list_empty(ps)) {
    return al_cons(true, nullptr);
  } else {
    return xal_let_ok(
      (_r(xal_t9c_validate_pimpl(al_head(ps), al_tail(ps), all, cs, traits)))(),
      xal_t9c_validate_pimpls(al_tail(ps), all, cs, traits)
    );
  }
}

/// The `(trait . type-value)` pairs of the program's concrete impls at CONTAINER types, which a
/// parameterized impl may not overlap.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_concrete_ctys(AlVal forms, std::unordered_map<std::string, bool> mts, std::vector<AlVal> acc) {
  if (!al_is_pair(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if ((!(al_eq(xal_t9c_kind(f), al_sym("impl")))) || xal_t9c_param_impl_p(f)) {
      return xal_t9c_concrete_ctys(al_tail(forms), mts, acc);
    } else {
      const auto hdr = al_if((al_truthy(xal_proper_list_p(f)) && al_is_pair(al_tail(f))), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
      return xal_t9c_concrete_ctys(
        al_tail(forms),
        mts,
        [&]() -> AlVal {
          if (al_is_pair(hdr) &&
            al_truthy(xal_proper_list_p(hdr)) &&
            (xal_proper_list_len(hdr) == int64_t{2}) &&
            al_is_sym(al_head(hdr)) &&
            (!al_is_null(al_head(hdr))) &&
            al_is_pair(al_nth(int64_t{1}, hdr))) {
            return al_cons(al_cons(al_string_downcase(al_str(al_head(hdr))), xal_t9c_ty_of(al_nth(int64_t{1}, hdr), AlMap{}, mts)), acc);
          } else {
            return acc;
          }
        }()
      );
    }
  }
}

/// Tries every parameterized impl against one demanded type: a match that is not implemented yet becomes a
/// monomorphized instance, while a match on a type that already has an impl of that trait is an overlap.
// local
[[nodiscard]] XalRespair xal_t9c_gen_for_ty(std::vector<AlVal> ps, AlVal cty, std::unordered_map<std::string, bool> impls, std::unordered_map<std::string, bool> mts, std::vector<AlVal> news) {
  if (al_list_empty(ps)) {
    return al_cons(true, al_cons(news, impls));
  } else {
    const auto p = al_head(ps);
    const auto tvs = xal_t9c_pimpl_tvs(al_at_c<1>(p), {});
    const auto m = xal_t9c_match_pat(al_at_c<2>(p), cty, tvs, {});
    if (al_is_null(al_head(m))) {
      return xal_t9c_gen_for_ty(al_tail(ps), cty, impls, mts, news);
    } else {
      const auto key = al_cat(al_at_c<0>(p), "/", xal_t9c_ty_key(cty));
      const auto what = al_cat("impl (", al_at_c<0>(p), " ", xal_t9c_ty_key(cty), ")");
      if (al_has(impls, key)) {
        return al_cons(nullptr, al_cat("Trait error: overlapping impls: ", what, " is already implemented by another impl"));
      } else if (xal_t9c_ty_depth(cty) > int64_t{16}) {
        return al_cons(nullptr, al_cat("Trait error: ", what, " exceeds the parameterized impl recursion depth cap of 16"));
      } else if (!(xal_t9c_container_ty_p(cty, mts))) {
        return al_cons(nullptr, al_cat("Trait error: unmodeled trait type ", xal_t9c_ty_key(cty)));
      } else if (!(al_truthy(al_head(xal_t9c_elem_impls_ok_p(al_at_c<1>(p), al_tail(m), impls))))) {
        return xal_t9c_gen_for_ty(al_tail(ps), cty, impls, mts, news);
      } else {
        return xal_let_ok(
          (inst(xal_t9c_inst_param_impl(p, cty, al_tail(m))))(),
          xal_t9c_gen_for_ty(al_tail(ps), cty, al_put(impls, key, true), mts, al_cons(inst, news))
        );
      }
    }
  }
}

/// Monomorphizes the program's parameterized impls against its demanded types, shallowest type first so an
/// element instance always exists before the container instance that needs it, under a 64-instance budget.
// local
[[nodiscard]] XalRespair xal_t9c_gen_param_impls(std::vector<AlVal> work, std::vector<AlVal> ps, std::unordered_map<std::string, bool> impls, std::unordered_map<std::string, bool> mts, int64_t n, std::vector<AlVal> acc) {
  if (al_list_empty(work)) {
    return al_cons(true, al_reverse(acc));
  } else if (n > int64_t{64}) {
    return al_cons(nullptr, "Trait error: too many monomorphized parameterized impl instances (cap 64)");
  } else {
    return xal_let_ok(
      (r(xal_t9c_gen_for_ty(ps, al_head(work), impls, mts, {})))(),
      xal_t9c_gen_param_impls(
        al_tail(work),
        ps,
        al_tail(r),
        mts,
        al_fx_add(n, xal_proper_list_len(al_head(r))),
        xal_rev_append(al_head(r), acc)
      )
    );
  }
}

/// Orders a demand set shallowest type first, the order parameterized monomorphization needs, and fails
/// closed when a demanded type nests deeper than the recursion cap of 16.
// local
[[nodiscard]] XalRespair xal_t9c_sort_demands(std::vector<AlVal> xs, [[maybe_unused]] int64_t d, [[maybe_unused]] std::vector<AlVal> acc) {
  const auto deep = xal_t9c_too_deep(xs);
  if (!al_is_null(deep)) {
    return al_cons(nullptr, al_cat("Trait error: type ", deep, " exceeds the parameterized impl recursion depth cap of 16"));
  } else {
    return al_cons(true, xal_t9c_sort_loop(xs, int64_t{0}, {}));
  }
}

/// Reports the first demanded type nested deeper than the cap of 16.
// local
[[nodiscard]] std::optional<std::string> xal_t9c_too_deep(std::vector<AlVal> xs) {
  if (al_list_empty(xs)) {
    return std::nullopt;
  } else if (xal_t9c_ty_depth(al_head(xs)) > int64_t{16}) {
    return xal_t9c_ty_key(al_head(xs));
  } else {
    return xal_t9c_too_deep(al_tail(xs));
  }
}

/// Bucket pass of `xal-t9c-sort-demands`, collecting one nesting depth at a time.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_sort_loop(std::vector<AlVal> xs, int64_t d, std::vector<AlVal> acc) {
  if (d > int64_t{16}) {
    return al_reverse(acc);
  } else {
    return xal_t9c_sort_loop(xs, al_fx_add(d, int64_t{1}), xal_t9c_take_depth(xs, d, acc));
  }
}

/// Collects every demanded type of exactly one nesting depth.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_take_depth(std::vector<AlVal> xs, int64_t d, std::vector<AlVal> acc) {
  if (al_list_empty(xs)) {
    return acc;
  } else if (xal_t9c_ty_depth(al_head(xs)) == d) {
    return xal_t9c_take_depth(al_tail(xs), d, al_cons(al_head(xs), acc));
  } else {
    return xal_t9c_take_depth(al_tail(xs), d, acc);
  }
}

/// The `(trait . type-key)` pairs of the generated concrete instances, for the supertrait obligation check.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_inst_pairs(std::vector<AlVal> forms, std::unordered_map<std::string, bool> mts, std::vector<AlVal> acc) {
  if (al_list_empty(forms)) {
    return al_reverse(acc);
  } else {
    const auto hdr = al_head(al_tail(al_head(forms)));
    return xal_t9c_inst_pairs(
      al_tail(forms),
      mts,
      al_cons(al_cons(al_string_downcase(al_str(al_head(hdr))), xal_t9c_ty_key(xal_t9c_ty_of(al_nth(int64_t{1}, hdr), AlMap{}, mts))), acc)
    );
  }
}

/// Seeds the impl table with every plain `(impl (Trait Ty) ...)` key, so overlap and element-impl checks see
/// the impls the program writes by hand.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xal_t9c_seed_impls(std::vector<AlVal> pairs, std::unordered_map<std::string, bool> acc) {
  if (al_list_empty(pairs)) {
    return acc;
  } else {
    return xal_t9c_seed_impls(
      al_tail(pairs),
      al_put(acc, al_cat(al_head(al_head(pairs)), "/", al_tail(al_head(pairs))), true)
    );
  }
}

/// Solves a constrained generic's type variables by matching declared parameter types against argument types,
/// accepting caller type variables in `caller-tvs` when pre-checking a generic body.
// local
[[nodiscard]] XalRespair xal_t9c_solve(AlVal ps, std::vector<AlVal> tys, std::unordered_map<std::string, AlVal> tvset, std::unordered_map<std::string, AlVal> caller_tvs, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, std::string> sol) {
  if ((!al_is_pair(ps)) || al_list_empty(tys)) {
    return al_cons(true, sol);
  } else {
    const auto p = al_head(ps);
    const auto pty = [&]() -> AlVal {
      if (al_is_pair(p) &&
        al_truthy(xal_proper_list_p(p)) &&
        al_truthy([&]() -> AlVal {
          const auto n = xal_proper_list_len(p);
          return ((n == int64_t{2}) || (n == int64_t{3}));
        }())) {
        return al_nth(int64_t{1}, p);
      } else {
        return nullptr;
      }
    }();
    const auto low = al_if((al_is_sym(pty) && (!al_is_null(pty))), [&]() { return al_string_downcase(al_str(pty)); }, [&]() { return ""; });
    if (al_has(tvset, low)) {
      const auto aty = al_head(tys);
      if (!(al_is_str(aty) && (al_truthy(xal_t9c_concrete_ty_p(aty, mts)) || al_has(caller_tvs, aty)))) {
        return al_cons(nullptr, al_cat("Trait error: cannot infer a concrete type for type variable ", low, " at a constrained generic call"));
      } else if (al_has(sol, low) && (!(al_equal(al_get(sol, low), aty)))) {
        return al_cons(nullptr, al_cat("Trait error: inconsistent bindings for type variable ", low, " at a constrained generic call"));
      } else {
        return xal_t9c_solve(al_tail(ps), al_tail(tys), tvset, caller_tvs, mts, al_put(sol, low, aty));
      }
    } else {
      if (al_is_null(al_head(tys)) && xal_t9c_ty_mentions_tv_p(pty, tvset)) {
        return al_cons(nullptr, "Trait error: cannot infer the type of an argument at a constrained generic call");
      } else {
        return xal_let_ok(
          (nsol(xal_t9c_unify_ty(pty, al_head(tys), tvset, sol)))(),
          xal_t9c_solve(al_tail(ps), al_tail(tys), tvset, caller_tvs, mts, nsol)
        );
      }
    }
  }
}

/// True when a declared parameter type mentions one of the callee type variables in `tvset`.
// local
[[nodiscard]] bool xal_t9c_ty_mentions_tv_p(AlVal ty, std::unordered_map<std::string, AlVal> tvset) {
  if (al_is_sym(ty) && (!al_is_null(ty))) {
    return al_has(tvset, al_string_downcase(al_str(ty)));
  } else if (al_is_pair(ty)) {
    return (xal_t9c_ty_mentions_tv_p(al_head(ty), tvset) ||
      xal_t9c_ty_mentions_tv_p(al_tail(ty), tvset));
  } else {
    return false;
  }
}

/// Binds a callee type variable by matching one declared parameter type against one inferred argument type.
/// An unknown argument type binds nothing, while a known one must match the declared shape wherever the declared type
/// mentions a variable: a second argument that disagrees with a binding already made, a compound argument type (a
/// list read at an element position, say) at a bare variable, and a known argument no structural rule below matches
/// (another container, a bare value at `(map K a)`, an unmodelled head such as `tuple`) all fail the call closed
/// rather than leave the variable to another argument. A declared `list`/`vec`/`pair` also accepts the literal types
/// `("list-lit" T)`/`("vec-lit" T)`/`("pair-lit" A B)`, and an optional `(? T)` takes `(? T)`, a bare value of T (the
/// compiler binds T from it) or nil, exactly as the compiler's own unifier does.
// local
[[nodiscard]] XalRespair xal_t9c_unify_ty(AlVal pty, AlVal aty, std::unordered_map<std::string, AlVal> tvset, std::unordered_map<std::string, std::string> sol) {
  if (al_is_null(aty)) {
    return al_cons(true, sol);
  } else if (al_is_sym(pty) && (!al_is_null(pty)) && al_has(tvset, al_string_downcase(al_str(pty)))) {
    const auto low = al_string_downcase(al_str(pty));
    if (!al_is_str(aty)) {
      return al_cons(nullptr, al_cat("Trait error: type variable ", low, " is bound to a compound type at a constrained generic call"));
    } else if (al_has(sol, low) && (!(al_equal(al_get(sol, low), aty)))) {
      return al_cons(nullptr, al_cat("Trait error: inconsistent bindings for type variable ", low, " at a constrained generic call"));
    } else if (al_has(sol, low)) {
      return al_cons(true, sol);
    } else {
      return al_cons(true, al_put(sol, low, aty));
    }
  } else if (al_is_sym(pty)) {
    return al_cons(true, sol);
  } else if (!(al_is_pair(pty) &&
    al_truthy(xal_proper_list_p(pty)) &&
    al_is_sym(al_head(pty)) &&
    (!al_is_null(al_head(pty))))) {
    if (xal_t9c_ty_mentions_tv_p(pty, tvset)) {
      return al_cons(nullptr, "Trait error: an argument does not have the declared shape of its type variables at a constrained generic call");
    } else {
      return al_cons(true, sol);
    }
  } else {
    const auto h = al_string_downcase(al_str(al_head(pty)));
    const auto n = xal_proper_list_len(pty);
    const auto ah = xal_t9c_cty_head(aty);
    if ((n == int64_t{2}) &&
      al_equal(h, "list") &&
      (al_equal(ah, "list") || al_equal(ah, "list-lit"))) {
      return xal_t9c_unify_ty(al_nth(int64_t{1}, pty), al_nth(int64_t{1}, aty), tvset, sol);
    } else if ((n == int64_t{2}) && al_equal(h, "pvec") && al_equal(ah, "pvec")) {
      return xal_t9c_unify_ty(al_nth(int64_t{1}, pty), al_nth(int64_t{1}, aty), tvset, sol);
    } else if (((n == int64_t{2}) || ((n == int64_t{3}) && al_is_int(al_nth(int64_t{2}, pty)))) &&
      al_equal(h, "vec") &&
      (al_equal(ah, "vec") || al_equal(ah, "vec-lit"))) {
      return xal_t9c_unify_ty(al_nth(int64_t{1}, pty), al_nth(int64_t{1}, aty), tvset, sol);
    } else if ((n == int64_t{3}) &&
      al_equal(h, "pair") &&
      (al_equal(ah, "pair") || al_equal(ah, "pair-lit"))) {
      return xal_let_ok(
        (s1(xal_t9c_unify_ty(al_nth(int64_t{1}, pty), al_nth(int64_t{1}, aty), tvset, sol)))(),
        xal_t9c_unify_ty(al_nth(int64_t{2}, pty), al_nth(int64_t{2}, aty), tvset, s1)
      );
    } else if ((n == int64_t{2}) && al_equal(h, "?") && al_equal(ah, "?")) {
      return xal_t9c_unify_ty(al_nth(int64_t{1}, pty), al_nth(int64_t{1}, aty), tvset, sol);
    } else if ((n == int64_t{2}) && al_equal(h, "?") && al_is_str(aty)) {
      return xal_t9c_unify_ty(al_nth(int64_t{1}, pty), aty, tvset, sol);
    } else if ((n == int64_t{2}) &&
      al_equal(h, "?") &&
      al_equal(ah, "list-lit") &&
      al_is_null(al_tail(aty))) {
      return al_cons(true, sol);
    } else if ((n == int64_t{3}) && al_equal(h, "map") && al_equal(ah, "map")) {
      return xal_let_ok(
        (s1(xal_t9c_unify_ty(al_nth(int64_t{1}, pty), al_nth(int64_t{1}, aty), tvset, sol)))(),
        xal_t9c_unify_ty(al_nth(int64_t{2}, pty), al_nth(int64_t{2}, aty), tvset, s1)
      );
    } else if (xal_t9c_ty_mentions_tv_p(pty, tvset)) {
      return al_cons(nullptr, al_cat("Trait error: an argument does not have the declared ", h, " shape of its type variables at a constrained generic call"));
    } else {
      return al_cons(true, sol);
    }
  }
}

/// Checks every constrained type variable was solved to a type implementing all its traits, accumulating suffix chunks in O(N).
// local
[[nodiscard]] XalRespair xal_t9c_inst_suffix_loop(std::vector<AlVal> cs, std::unordered_map<std::string, std::string> sol, std::unordered_map<std::string, bool> impls, auto acc) {
  if (al_list_empty(cs)) {
    return al_cons(true, al_bytes_concat(al_reverse(acc)));
  } else {
    const auto tv = al_string_downcase(al_str(al_head(al_head(cs))));
    const auto tr_list = al_tail(al_head(cs));
    const auto ty = al_map_get_or(sol, tv, nullptr);
    if (al_is_null(ty)) {
      return al_cons(nullptr, al_cat("Trait error: unsolved type variable ", tv, " at a constrained generic call"));
    } else if (!(al_truthy(xal_t9c_has_all_impls_p(tr_list, ty, impls)))) {
      return al_cons(nullptr, al_cat("Trait error: missing impl: ", ty, " does not implement trait ", al_head(tr_list)));
    } else {
      return xal_t9c_inst_suffix_loop(
        al_tail(cs),
        sol,
        impls,
        al_cons(xal_t9c_zenc(ty), al_cons("_", acc))
      );
    }
  }
}

/// Checks every constrained type variable was solved to a type implementing all its traits, building the name suffix.
// local
[[nodiscard]] XalRespair xal_t9c_inst_suffix(std::vector<AlVal> cs, std::unordered_map<std::string, std::string> sol, std::unordered_map<std::string, bool> impls, std::string acc) {
  return xal_let_ok(
    (sfx(xal_t9c_inst_suffix_loop(cs, sol, impls, nullptr)))(),
    al_cons(true, al_cat(acc, sfx))
  );
}

/// Verifies that each callee constraint solved in `'check` mode is satisfied by either the caller's trait bounds
/// (for a caller type variable) or declared impls (for a concrete type).
// local
[[nodiscard]] XalRespair xal_t9c_check_sol(std::vector<AlVal> cs, std::unordered_map<std::string, std::string> sol, std::unordered_map<std::string, AlVal> caller_tvs, std::unordered_map<std::string, bool> impls, std::string hn) {
  if (al_list_empty(cs)) {
    return al_cons(true, true);
  } else {
    const auto tv = al_string_downcase(al_str(al_head(al_head(cs))));
    const auto tr_list = al_tail(al_head(cs));
    const auto ty = al_map_get_or(sol, tv, nullptr);
    if (al_is_null(ty)) {
      return al_cons(nullptr, al_cat("Trait error: unsolved type variable ", tv, " calling ", hn));
    } else if (al_has(caller_tvs, ty)) {
      if (!(al_truthy(xal_t9c_bounds_subset_p(tr_list, al_get(caller_tvs, ty))))) {
        return al_cons(nullptr, al_cat("Trait error: unconstrained call to generic ", hn, ": type variable ", ty, " does not satisfy all required trait bounds"));
      } else {
        return xal_t9c_check_sol(al_tail(cs), sol, caller_tvs, impls, hn);
      }
    } else if (!(al_truthy(xal_t9c_has_all_impls_p(tr_list, ty, impls)))) {
      return al_cons(nullptr, al_cat("Trait error: missing impl: ", ty, " does not satisfy bounds of ", hn));
    } else {
      return xal_t9c_check_sol(al_tail(cs), sol, caller_tvs, impls, hn);
    }
  }
}

/// Validates a call to a constrained generic during pre-substitution checking of another constrained generic body.
// local
[[nodiscard]] XalRespair xal_t9c_check_gen_call(AlVal e, std::string hn, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx) {
  const auto g = al_get(al_at_c<3>(ctx), hn);
  const auto nargs = xal_proper_list_len(al_tail(e));
  const auto want = xal_proper_list_len(al_at_c<4>(g));
  if (!(nargs == want)) {
    return al_cons(nullptr, al_cat("Trait error: arity mismatch: constrained generic ", hn, " expects ", al_str(want), " arguments but got ", al_str(nargs)));
  } else {
    return xal_let_ok(
      (ar(xal_t9c_rw_args(al_tail(e), env, ctx, nullptr, nullptr)))(),
      [&]() -> AlVal {
        const auto tvset = xal_t9c_tvset(al_at_c<2>(g), AlMap{});
        return xal_let_ok(
          (sol(
            xal_t9c_solve(
              al_at_c<4>(g),
              al_at_c<1>(ar),
              tvset,
              al_at_c<5>(ctx),
              al_at_c<7>(ctx),
              {}
            )
          ))(_ck(xal_t9c_check_sol(al_at_c<2>(g), sol, al_at_c<5>(ctx), al_at_c<2>(ctx), hn)), _nv(xal_t9c_check_gen_nonvar(al_at_c<4>(g), al_at_c<1>(ar), tvset, ctx, hn))),
          [&]() -> AlVal {
            const auto sig = al_at_c<5>(g);
            const auto raw_rt = al_if((al_is_pair(sig) && al_eq(al_head(sig), al_sym("->")) && al_is_pair(al_tail(sig))), [&]() { return al_head(al_tail(sig)); }, [&]() { return nullptr; });
            const auto rt_base = [&]() -> AlVal {
              if (al_is_pair(raw_rt) &&
                al_truthy(xal_proper_list_p(raw_rt)) &&
                (xal_proper_list_len(raw_rt) == int64_t{2}) &&
                al_is_sym(al_head(raw_rt)) &&
                al_is_pair(al_head(al_tail(raw_rt)))) {
                return al_head(raw_rt);
              } else {
                return raw_rt;
              }
            }();
            const auto rt = [&]() -> AlVal {
              if (al_is_sym(rt_base) &&
                (!al_is_null(rt_base)) &&
                al_has(sol, al_string_downcase(al_str(rt_base)))) {
                return al_get(sol, al_string_downcase(al_str(rt_base)));
              } else {
                return xal_t9c_ty_of(
                  xal_t9c_subst(rt_base, xal_t9c_sol_sub(al_at_c<2>(g), sol, {})),
                  al_at_c<5>(ctx),
                  al_at_c<7>(ctx)
                );
              }
            }();
            return al_cons(true, std::vector<AlVal>{al_cons(al_head(e), al_at_c<0>(ar)), rt});
          }()
        );
      }()
    );
  }
}

/// Substitution carrying each solved callee type variable to the concrete or caller type it was solved at.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_sol_sub(std::vector<AlVal> cs, std::unordered_map<std::string, std::string> sol, std::unordered_map<std::string, AlVal> acc) {
  if (al_list_empty(cs)) {
    return acc;
  } else {
    const auto tv = al_string_downcase(al_str(al_head(al_head(cs))));
    return xal_t9c_sol_sub(
      al_tail(cs),
      sol,
      al_if(al_has(sol, tv), [&]() { return al_put(acc, tv, al_sym(al_get(sol, tv))); }, [&]() { return acc; })
    );
  }
}

/// Resolves a constrained generic call to its monomorphic instance after solving every type variable.
// local
[[nodiscard]] XalRespair xal_t9c_rw_gen_call(AlVal e, std::string hn, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx) {
  const auto g = al_get(al_at_c<3>(ctx), hn);
  const auto nargs = xal_proper_list_len(al_tail(e));
  const auto want = xal_proper_list_len(al_at_c<4>(g));
  if (!(nargs == want)) {
    return al_cons(nullptr, al_cat("Trait error: arity mismatch: constrained generic ", hn, " expects ", al_str(want), " arguments but got ", al_str(nargs)));
  } else {
    return xal_let_ok(
      (ar(xal_t9c_rw_args(al_tail(e), env, ctx, nullptr, nullptr)))(),
      [&]() -> AlVal {
        const auto tvset = xal_t9c_tvset(al_at_c<2>(g), AlMap{});
        return xal_let_ok(
          (sol(xal_t9c_solve(al_at_c<4>(g), al_at_c<1>(ar), tvset, {}, al_at_c<7>(ctx), {})))(),
          xal_let_ok(
            (sfx(xal_t9c_inst_suffix(al_at_c<2>(g), sol, al_at_c<2>(ctx), "")))(),
            [&]() -> AlVal {
              const auto nm = al_sym(al_cat(al_str(al_at_c<1>(g)), "__xat", sfx));
              const auto rt = al_map_get_or(al_at_c<4>(ctx), al_string_downcase(al_cat(al_str(al_at_c<1>(g)), "__xat", sfx)), nullptr);
              return al_cons(true, std::vector<AlVal>{al_cons(nm, al_at_c<0>(ar)), rt});
            }()
          )
        );
      }()
    );
  }
}

/// Dispatches one symbol-headed form to its binder-aware rewriter, its trait or generic call resolver,
/// or the ordinary call path.
// local
[[nodiscard]] XalRespair xal_t9c_rw_form(AlVal e, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx) {
  const auto hn = xal_t9c_head(e);
  if (al_equal(hn, "quote") || al_equal(hn, "quasiquote") || al_equal(hn, "__xa_vec_lit")) {
    return al_cons(true, std::vector<AlVal>{e, nullptr});
  } else if (al_equal(hn, "let") || al_equal(hn, "par-let")) {
    return xal_t9c_rw_let(e, env, ctx, false);
  } else if (al_equal(hn, "let*")) {
    return xal_t9c_rw_let(e, env, ctx, true);
  } else if (al_equal(hn, "lambda")) {
    return xal_t9c_rw_lambda(e, env, ctx);
  } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
    return xal_t9c_rw_bind(e, env, ctx);
  } else if (al_equal(hn, "match")) {
    return xal_t9c_rw_match(e, env, ctx);
  } else if (al_equal(hn, "case")) {
    return xal_t9c_rw_case(e, env, ctx);
  } else if (al_equal(hn, "cond")) {
    return xal_t9c_rw_cond(e, env, ctx);
  } else if (al_has(al_at_c<0>(ctx), hn)) {
    return xal_t9c_rw_trait_call(e, hn, env, ctx);
  } else if (al_has(al_at_c<3>(ctx), hn) && al_eq(al_at_c<6>(ctx), al_sym("rw"))) {
    return xal_t9c_rw_gen_call(e, hn, env, ctx);
  } else if (al_has(al_at_c<3>(ctx), hn) && al_eq(al_at_c<6>(ctx), al_sym("check"))) {
    return xal_t9c_check_gen_call(e, hn, env, ctx);
  } else {
    return xal_t9c_rw_plain(e, hn, env, ctx);
  }
}

/// True for an exact integer literal outside the signed 64-bit range: its only source type is the
/// arbitrary-precision `int`, never `i64`, so a trait call on it must dispatch to the `int` impl.
// local
[[nodiscard]] bool xal_t9c_bigint_lit_p(AlVal v) {
  return (al_is_int(v) &&
    al_truthy(xal_is_int_str(al_str(v))) &&
    ((v > xal_i64_max_val()) || (v < xal_i64_min_val())));
}

/// Rewrites one expression, returning the rewritten form and its inferred static type (nil when unknown).
// local
[[nodiscard]] XalRespair xal_t9c_rw(AlVal e, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx) {
  if (al_is_null(e)) {
    return al_cons(true, std::vector<AlVal>{e, al_list("list-lit")});
  } else if (al_eq(e, true)) {
    return al_cons(true, std::vector<AlVal>{e, "bool"});
  } else if (al_is_int(e)) {
    return al_cons(true, std::vector<AlVal>{
      e,
      [&]() -> AlVal {
        if (xal_t9c_bigint_lit_p(e)) {
          return "int";
        } else if (al_truthy(xal_is_int_str(al_str(e)))) {
          return "i64";
        } else {
          return nullptr;
        }
      }(),
    });
  } else if (al_is_str(e)) {
    return al_cons(true, std::vector<AlVal>{e, "str"});
  } else if (al_is_sym(e)) {
    return al_cons(true, std::vector<AlVal>{e, al_map_get_or(env, al_string_downcase(al_str(e)), nullptr)});
  } else if (!(al_is_pair(e) && al_truthy(xal_proper_list_p(e)))) {
    return al_cons(true, std::vector<AlVal>{e, nullptr});
  } else {
    return xal_t9c_rw_form(e, env, ctx);
  }
}

/// Records each top-level def's concrete return type so calls to it can be typed during call resolution.
// local
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_t9c_defret(AlVal forms, std::unordered_map<std::string, bool> mts, std::unordered_map<std::string, AlVal> acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto hn = xal_t9c_head(f);
    if (!(al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local"))) {
      return xal_t9c_defret(al_tail(forms), mts, acc);
    } else {
      const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
      const auto nm = [&]() -> AlVal {
        if (al_is_sym(hdr) && (!al_is_null(hdr))) {
          return hdr;
        } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
          return al_head(hdr);
        } else {
          return nullptr;
        }
      }();
      const auto ret = [&]() -> AlVal {
        if (al_truthy(xal_proper_list_p(f)) &&
          (xal_proper_list_len(f) >= int64_t{5}) &&
          al_eq(al_nth(int64_t{3}, f), al_sym("->")) &&
          al_is_sym(hdr)) {
          return xal_t9c_ty_of(al_nth(int64_t{4}, f), AlMap{}, mts);
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(nm) || al_is_null(ret)) {
        return xal_t9c_defret(al_tail(forms), mts, acc);
      } else {
        return xal_t9c_defret(al_tail(forms), mts, al_put(acc, al_string_downcase(al_str(nm)), ret));
      }
    }
  }
}

/// Rewrites contract and body forms of one def, binding `result` to `ret-ty` inside `ensures` clauses only.
// local
[[nodiscard]] XalRespair xal_t9c_rw_def_body(AlVal xs, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx, AlVal ret_ty, std::vector<AlVal> acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(xs)) {
    return al_cons(true, xal_rev_append(acc, xs));
  } else {
    const auto e = al_head(xs);
    const auto is_ens = al_equal(xal_t9c_head(e), "ensures");
    const auto eenv = al_if(((!al_is_null(ret_ty)) && al_truthy(is_ens)), [&]() { return al_put(env, "result", ret_ty); }, [&]() { return env; });
    const auto ectx = al_if(al_truthy(is_ens), [&]() { return xal_t9c_drop_guarded(al_list(al_sym("result")), ctx); }, [&]() { return ctx; });
    return xal_let_ok(
      (r(xal_t9c_rw(e, eenv, ectx)))(),
      xal_t9c_rw_def_body(al_tail(xs), env, ctx, ret_ty, al_cons(al_at_c<0>(r), acc))
    );
  }
}

/// Resolves trait/generic calls inside inline-refined `(name ty pred)` parameter predicates.
// local
[[nodiscard]] XalRespair xal_t9c_rw_params(AlVal ps, std::unordered_map<std::string, AlVal> env, std::vector<AlVal> ctx, std::vector<AlVal> acc) {
  if (!al_is_pair(ps)) {
    return al_cons(true, xal_rev_append(acc, ps));
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p) &&
      al_truthy(xal_proper_list_p(p)) &&
      (xal_proper_list_len(p) == int64_t{3}) &&
      al_is_sym(al_head(p))) {
      return xal_let_ok(
        (r(xal_t9c_rw(al_nth(int64_t{2}, p), env, ctx)))(),
        xal_t9c_rw_params(
          al_tail(ps),
          env,
          ctx,
          al_cons(al_list(al_head(p), al_nth(int64_t{1}, p), al_at_c<0>(r)), acc)
        )
      );
    } else {
      return xal_t9c_rw_params(al_tail(ps), env, ctx, al_cons(p, acc));
    }
  }
}

/// Removes one name from the modelled-type set, used to mask a definition's own type parameters.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xal_t9c_mask_mts(AlVal names, std::unordered_map<std::string, bool> mts) {
  if (!al_is_pair(names)) {
    return mts;
  } else if (al_is_sym(al_head(names)) &&
    (!al_is_null(al_head(names))) &&
    (!(al_eq(al_head(names), true)))) {
    return xal_t9c_mask_mts(
      al_tail(names),
      al_del(mts, al_string_downcase(al_str(al_head(names))))
    );
  } else if (al_is_pair(al_head(names)) &&
    al_is_sym(al_head(al_head(names))) &&
    (!al_is_null(al_head(al_head(names))))) {
    return xal_t9c_mask_mts(
      al_tail(names),
      al_del(mts, al_string_downcase(al_str(al_head(al_head(names)))))
    );
  } else {
    return xal_t9c_mask_mts(al_tail(names), mts);
  }
}

/// Context of one definition: its own header type parameters shadow the declared types of the same name, so
/// a type variable is never read as a struct or data type the program happens to declare.
// local
[[nodiscard]] std::vector<AlVal> xal_t9c_mask_ctx(std::vector<AlVal> ctx, AlVal hdr) {
  if (!(al_is_pair(hdr) && al_truthy(xal_proper_list_p(hdr)) && al_is_pair(al_tail(hdr)))) {
    return ctx;
  } else {
    return std::vector<AlVal>{
      al_at_c<0>(ctx),
      al_at_c<1>(ctx),
      al_at_c<2>(ctx),
      al_at_c<3>(ctx),
      al_at_c<4>(ctx),
      al_at_c<5>(ctx),
      al_at_c<6>(ctx),
      xal_t9c_mask_mts(al_tail(hdr), al_at_c<7>(ctx)),
      al_at_c<8>(ctx),
      al_at_c<9>(ctx),
      al_at_c<10>(ctx),
      al_at_c<11>(ctx),
    };
  }
}

/// Resolves every trait and constrained generic call in one def's parameters, return refinement, contracts and body.
// local
[[nodiscard]] XalRespair xal_t9c_resolve_def(AlVal f, std::vector<AlVal> ctx) {
  if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) >= int64_t{4}))) {
    return al_cons(true, f);
  } else {
    const auto rest = al_tail(al_tail(al_tail(f)));
    const auto hasr = (al_is_pair(rest) && al_eq(al_head(rest), al_sym("->")) && al_is_pair(al_tail(rest)));
    const auto sp1 = xal_t9c_split_at(rest, (al_truthy(hasr) ? int64_t{2} : int64_t{0}), nullptr);
    const auto sp2 = xal_t9c_split_at(
      al_tail(sp1),
      ((al_is_pair(al_tail(sp1)) && al_truthy(xal_t9c_eff_spec_p(al_head(al_tail(sp1))))) ? int64_t{1} : int64_t{0}),
      nullptr
    );
    const auto raw_rt = al_if(al_truthy(hasr), [&]() { return al_head(al_tail(rest)); }, [&]() { return nullptr; });
    const auto dctx = xal_t9c_mask_ctx(ctx, al_head(al_tail(f)));
    const auto ret_ty = al_if(al_truthy(hasr), [&]() { return xal_t9c_ty_of(raw_rt, al_at_c<5>(dctx), al_at_c<7>(dctx)); }, [&]() { return nullptr; });
    const auto is_ref = al_and(
      hasr,
      [&]() -> AlVal {
        return al_and(
          al_is_pair(raw_rt),
          [&]() -> AlVal {
            return al_and(
              xal_proper_list_p(raw_rt),
              [&]() -> AlVal {
                return ((xal_proper_list_len(raw_rt) == int64_t{2}) &&
                  al_is_sym(al_head(raw_rt)) &&
                  al_is_pair(al_head(al_tail(raw_rt))) &&
                  (!al_is_null(ret_ty)));
              }
            );
          }
        );
      }
    );
    const auto env = xal_t9c_param_env(al_nth(int64_t{2}, f), al_at_c<5>(dctx), al_at_c<7>(dctx), AlMap{});
    const auto gp = [&]() -> AlVal {
      if (al_truthy(al_at_c<11>(dctx)) && al_is_sym(al_head(al_tail(f)))) {
        return xal_t9c_guarded_params(
          al_nth(int64_t{2}, f),
          al_at_c<5>(dctx),
          al_at_c<7>(dctx),
          AlMap{}
        );
      } else {
        return AlMap{};
      }
    }();
    const auto bctx = al_if((al_len(gp) == int64_t{0}), [&]() { return dctx; }, [&]() { return xal_t9c_with_guarded(dctx, gp); });
    return xal_let_ok(
      (_sh(xal_t9c_check_shadow(xal_t9c_binder_names(al_nth(int64_t{2}, f), nullptr), dctx)))(ps2(xal_t9c_rw_params(al_nth(int64_t{2}, f), env, dctx, {})), sp1b(
        [&]() -> AlVal {
          if (al_truthy(is_ref)) {
            return xal_let_ok(
              (pr(
                xal_t9c_rw(
                  al_head(al_tail(raw_rt)),
                  al_put(env, "result", ret_ty),
                  xal_t9c_drop_guarded(al_list(al_sym("result")), bctx)
                )
              ))(),
              al_cons(true, al_list(al_sym("->"), al_list(al_head(raw_rt), al_at_c<0>(pr))))
            );
          } else {
            return al_cons(true, al_head(sp1));
          }
        }()
      ), body(xal_t9c_rw_def_body(al_tail(sp2), env, bctx, ret_ty, {}))),
      al_cons(true, al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(ps2, xal_append_fast(sp1b, xal_append_fast(al_head(sp2), body))))))
    );
  }
}

/// Resolves trait and constrained generic calls on both sides of a law; its quantified variables stay untyped.
// local
[[nodiscard]] XalRespair xal_t9c_resolve_law(AlVal f, std::vector<AlVal> ctx) {
  if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) == int64_t{5}))) {
    return al_cons(true, f);
  } else {
    const auto env = xal_t9c_clear_pat(al_list(al_nth(int64_t{2}, f)), AlMap{});
    return xal_let_ok(
      (_sh(xal_t9c_check_shadow(xal_t9c_binder_names(al_nth(int64_t{2}, f), nullptr), ctx)))(l(xal_t9c_rw(al_nth(int64_t{3}, f), env, ctx)), r(xal_t9c_rw(al_nth(int64_t{4}, f), env, ctx))),
      al_cons(true, al_list(
        al_head(f),
        al_nth(int64_t{1}, f),
        al_nth(int64_t{2}, f),
        al_at_c<0>(l),
        al_at_c<0>(r)
      ))
    );
  }
}

/// Walks the lowered program resolving calls in every def and law, leaving all other forms untouched.
// local
[[nodiscard]] XalRespair xal_t9c_resolve_forms(AlVal forms, std::vector<AlVal> ctx, std::vector<AlVal> acc) {
  if (al_is_null(forms)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(forms)) {
    return al_cons(true, xal_rev_append(acc, forms));
  } else {
    const auto hn = xal_t9c_head(al_head(forms));
    if (al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local")) {
      return xal_let_ok(
        (d(xal_t9c_resolve_def(al_head(forms), ctx)))(),
        xal_t9c_resolve_forms(al_tail(forms), ctx, al_cons(d, acc))
      );
    } else if (al_equal(hn, "law")) {
      return xal_let_ok(
        (d(xal_t9c_resolve_law(al_head(forms), ctx)))(),
        xal_t9c_resolve_forms(al_tail(forms), ctx, al_cons(d, acc))
      );
    } else {
      return xal_t9c_resolve_forms(al_tail(forms), ctx, al_cons(al_head(forms), acc));
    }
  }
}

/// Pre-substitution check of one generic body: every trait method call and nested constrained-generic call on a
/// type variable is checked against that variable's declared trait bounds, and parameter shadowing is refused.
// local
[[nodiscard]] XalRespair xal_t9c_check_generic(std::vector<AlVal> g, std::vector<AlVal> ctx) {
  const auto tvmap = xal_t9c_tvset(al_at_c<2>(g), AlMap{});
  const auto cctx = std::vector<AlVal>{
    al_at_c<0>(ctx),
    al_at_c<1>(ctx),
    al_at_c<2>(ctx),
    al_at_c<3>(ctx),
    al_at_c<4>(ctx),
    tvmap,
    al_sym("check"),
    al_at_c<7>(ctx),
    al_at_c<8>(ctx),
    al_at_c<9>(ctx),
    AlMap{},
    nullptr,
  };
  const auto env = xal_t9c_param_env(al_at_c<4>(g), tvmap, al_at_c<7>(ctx), AlMap{});
  const auto sig = al_at_c<5>(g);
  const auto ret_ty = al_if((al_is_pair(sig) && al_eq(al_head(sig), al_sym("->")) && al_is_pair(al_tail(sig))), [&]() { return xal_t9c_ty_of(al_head(al_tail(sig)), tvmap, al_at_c<7>(ctx)); }, [&]() { return nullptr; });
  return xal_let_ok(
    (_sh(xal_t9c_check_shadow(xal_t9c_binder_names(al_at_c<4>(g), nullptr), cctx)))(_rp(xal_t9c_rw_params(al_at_c<4>(g), env, cctx, {})), _rw(xal_t9c_check_generic_raw(g, tvmap, cctx)), _r(xal_t9c_rw_def_body(al_at_c<6>(g), env, cctx, ret_ty, {}))),
    al_cons(true, true)
  );
}

/// Runs the pre-substitution constraint check over every constrained generic in the program.
// local
[[nodiscard]] XalRespair xal_t9c_check_generics(std::vector<AlVal> gs, std::vector<AlVal> ctx) {
  if (al_list_empty(gs)) {
    return al_cons(true, true);
  } else {
    return xal_let_ok(
      (_r(xal_t9c_check_generic(al_head(gs), ctx)))(),
      xal_t9c_check_generics(al_tail(gs), ctx)
    );
  }
}

/// Second T9C pass: lowers every impl and parses every constrained generic, in source order.
// local
[[nodiscard]] XalRespair xal_t9c_collect_defs(AlVal forms, std::unordered_map<std::string, AlVal> traits, std::unordered_map<std::string, bool> impls, std::unordered_map<std::string, std::string> owners, std::unordered_map<std::string, bool> decls, std::vector<AlVal> ilow, std::unordered_map<std::string, AlVal> gens, std::vector<AlVal> glist, std::unordered_map<std::string, bool> mts, std::vector<AlVal> insts) {
  if (!al_is_pair(forms)) {
    return al_cons(true, std::vector<AlVal>{impls, al_reverse(ilow), gens, al_reverse(glist)});
  } else {
    const auto k = xal_t9c_kind(al_head(forms));
    if (xal_t9c_param_impl_p(al_head(forms))) {
      return xal_t9c_collect_defs(
        al_tail(forms),
        traits,
        impls,
        owners,
        decls,
        ilow,
        gens,
        glist,
        mts,
        insts
      );
    } else if (al_eq(k, al_sym("impl"))) {
      return xal_let_ok(
        (lr(
          xal_t9c_lower_impl(
            al_head(forms),
            traits,
            impls,
            mts,
            xal_t9c_form_mem_p(al_head(forms), insts)
          )
        ))(),
        xal_t9c_collect_defs(
          al_tail(forms),
          traits,
          al_put(impls, al_head(lr), true),
          owners,
          decls,
          al_cons(al_tail(lr), ilow),
          gens,
          glist,
          mts,
          insts
        )
      );
    } else if (al_eq(k, al_sym("generic"))) {
      return xal_let_ok(
        (g(xal_t9c_parse_generic(al_head(forms), traits, decls)))(),
        [&]() -> AlVal {
          const auto low = al_string_downcase(al_str(al_at_c<1>(g)));
          if (al_has(gens, low)) {
            return al_cons(nullptr, al_cat("Trait error: duplicate constrained generic ", low));
          } else if (al_has(owners, low)) {
            return al_cons(nullptr, al_cat("Trait error: reserved name: constrained generic ", low, " collides with trait method ", low));
          } else {
            return xal_t9c_collect_defs(
              al_tail(forms),
              traits,
              impls,
              owners,
              decls,
              ilow,
              al_put(gens, low, g),
              al_cons(g, glist),
              mts,
              insts
            );
          }
        }()
      );
    } else {
      return xal_t9c_collect_defs(
        al_tail(forms),
        traits,
        impls,
        owners,
        decls,
        ilow,
        gens,
        glist,
        mts,
        insts
      );
    }
  }
}

/// Object-identity membership: the forms the monomorphizer generated, which alone may carry a container
/// impl target.
// local
[[nodiscard]] bool xal_t9c_form_mem_p(AlVal f, std::vector<AlVal> xs) {
  if (al_list_empty(xs)) {
    return false;
  } else if (al_eq(al_head(xs), f)) {
    return true;
  } else {
    return xal_t9c_form_mem_p(f, al_tail(xs));
  }
}

/// Expands every constrained generic in order, sharing one 64-instance per-program budget.
// local
[[nodiscard]] XalRespair xal_t9c_expand_all(std::vector<AlVal> gs, std::unordered_map<std::string, bool> impls, std::vector<std::string> cands, int64_t budget, std::vector<AlVal> acc) {
  if (al_list_empty(gs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xal_let_ok(
      (r(xal_t9c_expand_generic(al_head(gs), impls, cands, budget)))(),
      xal_t9c_expand_all(al_tail(gs), impls, cands, al_tail(r), al_cons(al_head(r), acc))
    );
  }
}

/// Rebuilds the program: traits disappear, each impl becomes its lowered defuns and each constrained generic
/// becomes its instances in place, and every other form is carried through unchanged.
// local
[[nodiscard]] AlVal xal_t9c_rebuild(AlVal forms, std::vector<AlVal> ilow, std::vector<AlVal> ginst, std::vector<AlVal> acc) {
  if (!al_is_pair(forms)) {
    return al_reverse(acc);
  } else {
    const auto k = xal_t9c_kind(al_head(forms));
    if (al_eq(k, al_sym("trait"))) {
      return xal_t9c_rebuild(al_tail(forms), ilow, ginst, acc);
    } else if (xal_t9c_param_impl_p(al_head(forms))) {
      return xal_t9c_rebuild(al_tail(forms), ilow, ginst, acc);
    } else if (al_eq(k, al_sym("impl"))) {
      return xal_t9c_rebuild(
        al_tail(forms),
        al_tail(ilow),
        ginst,
        xal_rev_append(al_head(ilow), acc)
      );
    } else if (al_eq(k, al_sym("generic"))) {
      return xal_t9c_rebuild(
        al_tail(forms),
        ilow,
        al_tail(ginst),
        xal_rev_append(al_head(ginst), acc)
      );
    } else {
      return xal_t9c_rebuild(al_tail(forms), ilow, ginst, al_cons(al_head(forms), acc));
    }
  }
}

/// Drives the whole lowering once a trait construct is present in the program.
// local
[[nodiscard]] XalRespair xal_t9c_run(AlVal forms0) {
  return xal_let_ok(
    (decls(xal_t9c_decl_names(forms0, AlMap{})))(),
    xal_let_ok(
      (tr(xal_t9c_collect_traits(forms0, AlMap{}, AlMap{}, decls)))(),
      [&]() -> AlVal {
        const auto traits = al_head(tr);
        const auto owners = al_tail(tr);
        return xal_let_ok(
          (_sup(xal_t9c_check_supers(al_map_keys(traits), traits)))(),
          [&]() -> AlVal {
            const auto mr0 = xal_t9c_mts(forms0);
            const auto mts0 = al_head(mr0);
            const auto pairs0 = xal_t9c_impl_pairs(forms0, mts0, nullptr);
            return xal_let_ok(
              (pimpls(xal_t9c_collect_param_impls(forms0, traits, {})))(),
              xal_let_ok(
                (_vp(xal_t9c_validate_pimpls(pimpls, pimpls, xal_t9c_concrete_ctys(forms0, mts0, {}), traits)))(),
                xal_let_ok(
                  (work(al_if(al_is_null(pimpls), [&]() { return al_cons(true, nullptr); }, [&]() { return xal_t9c_sort_demands(xal_t9c_demand_types(forms0, mts0, {}), int64_t{0}, {}); })))(),
                  xal_let_ok(
                    (insts(
                      [&]() -> AlVal {
                        if (al_is_null(pimpls)) {
                          return al_cons(true, nullptr);
                        } else {
                          return xal_t9c_gen_param_impls(
                            work,
                            pimpls,
                            xal_t9c_seed_impls(pairs0, {}),
                            mts0,
                            int64_t{0},
                            {}
                          );
                        }
                      }()
                    ))(),
                    [&]() -> AlVal {
                      const auto forms = al_if(al_is_null(insts), [&]() { return forms0; }, [&]() { return xal_append_fast(forms0, insts); });
                      const auto pairs = xal_append_fast(pairs0, xal_t9c_inst_pairs(insts, mts0, {}));
                      return xal_let_ok(
                        (_si(xal_t9c_check_super_impls(pairs, pairs, traits)))(),
                        [&]() -> AlVal {
                          const auto mr = xal_t9c_mts(forms);
                          const auto mts = al_head(mr);
                          const auto cands = xal_append_fast(al_list("i64", "bool", "str"), al_tail(mr));
                          const auto sops = xal_t9c_sops(forms, mts, AlMap{});
                          return xal_let_ok(
                            (cr(xal_t9c_collect_defs(forms, traits, {}, owners, decls, {}, {}, {}, mts, insts)))(),
                            xal_let_ok(
                              (ginst(xal_t9c_expand_all(al_at_c<3>(cr), al_at_c<0>(cr), cands, int64_t{64}, {})))(),
                              [&]() -> AlVal {
                                const auto tsigs = xat9_signatures(forms, AlMap{});
                                const auto aerr = xat9_alias_error(tsigs);
                                if (al_truthy(aerr)) {
                                  return al_cons(nullptr, aerr);
                                } else {
                                  const auto out = xal_t9c_rebuild(forms, al_at_c<1>(cr), ginst, {});
                                  const auto psigs = xal_t9c_psigs(forms, mts, AlMap{});
                                  const auto can_fold_fn = (!(al_has(decls, "functionp") ||
                                    al_has(owners, "functionp") ||
                                    al_has(al_at_c<2>(cr), "functionp") ||
                                    al_has(psigs, "functionp") ||
                                    al_has(tsigs, al_sym("functionp")) ||
                                    al_truthy(xal_t9c_macro_or_progn_defines_p(forms, "functionp"))));
                                  const auto ctx = std::vector<AlVal>{
                                    owners,
                                    traits,
                                    al_at_c<0>(cr),
                                    al_at_c<2>(cr),
                                    xal_t9c_defret_sops(al_map_keys(sops), sops, xal_t9c_defret(out, mts, {})),
                                    AlMap{},
                                    al_sym("rw"),
                                    mts,
                                    psigs,
                                    tsigs,
                                    AlMap{},
                                    can_fold_fn,
                                  };
                                  return xal_let_ok(
                                    (_c(xal_t9c_check_generics(al_at_c<3>(cr), ctx)))(),
                                    xal_t9c_resolve_forms(out, ctx, {})
                                  );
                                }
                              }()
                            )
                          );
                        }()
                      );
                    }()
                  )
                )
              )
            );
          }()
        );
      }()
    )
  );
}

/// True when the program declares a module, where thread pre-expansion must not run before flattening.
// local
[[nodiscard]] bool xal_t9c_has_module_p(AlVal forms) {
  if (!al_is_pair(forms)) {
    return false;
  } else if (al_equal(xal_t9c_head(al_head(forms)), "module")) {
    return true;
  } else {
    return xal_t9c_has_module_p(al_tail(forms));
  }
}

/// Wave-T9C pipeline entry point: guards the reserved `__xat_` namespace, rejects any unflattened module form
/// still carrying trait constructs, and monomorphizes traits, impls and constrained generics (module-scoped ones
/// included, through the flattener) into ordinary concrete defuns.
[[nodiscard]] XalRespair xal_t9c_desugar(AlVal forms) {
  const auto hit = xal_t9c_reserved_hit(al_list(forms));
  if (!al_is_null(hit)) {
    return al_cons(nullptr, al_cat("Trait error: symbol ", hit, " uses the reserved __xat_ namespace"));
  } else {
    return xal_let_ok(
      (_m(xal_t9c_check_modules(forms, nullptr)))(),
      [&]() -> AlVal {
        if (!al_truthy(xal_t9c_any_p(forms))) {
          return al_cons(true, forms);
        } else if (xal_t9c_has_module_p(forms)) {
          return xal_t9c_run(forms);
        } else {
          return xal_let_ok(xforms(xal_expand_thread_forms(forms))(), xal_t9c_run(xforms));
        }
      }()
    );
  }
}

/// Locates a trusted Lean 4 binary (explicit path, user-owned ~/.local|~/.elan dirs, PATH, or system bin).
/// Fails closed (returns nil) when an explicit path is provided and does not exist or is not executable.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xal_resolve_lean(auto explicit_) {
  if (!al_is_null(explicit_)) {
    if (al_truthy(xal_executable_p(explicit_))) {
      return explicit_;
    } else {
      return nullptr;
    }
  } else {
    const auto sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ?\?\?\?\?\?\?\?w*) return 1;; ?\?\?\?\?w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac";
    const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd), "");
    const auto found = al_if((al_nth(int64_t{0}, ex) == int64_t{0}), [&]() { return xal_trim_right(al_nth(int64_t{1}, ex)); }, [&]() { return ""; });
    if ((al_len(found) > int64_t{0}) && al_truthy(xal_executable_p(found))) {
      return found;
    } else if (al_truthy(xal_executable_p("/usr/local/bin/lean"))) {
      return "/usr/local/bin/lean";
    } else if (al_truthy(xal_executable_p("/usr/bin/lean"))) {
      return "/usr/bin/lean";
    } else {
      return nullptr;
    }
  }
}

/// Skip a nested Lean block comment, returning -1 if its closing delimiter is missing.
// local
[[nodiscard]] int64_t xal_st_lean_comment_end(std::string src, int64_t i, int64_t n, int64_t depth) {
  if (depth == int64_t{0}) {
    return i;
  } else if (i >= n) {
    return int64_t{-1};
  } else if (al_string_eq_at(src, i, "/-")) {
    return xal_st_lean_comment_end(src, al_fx_add(i, int64_t{2}), n, al_fx_add(depth, int64_t{1}));
  } else if (al_string_eq_at(src, i, "-/")) {
    return xal_st_lean_comment_end(src, al_fx_add(i, int64_t{2}), n, al_fx_sub(depth, int64_t{1}));
  } else {
    return xal_st_lean_comment_end(src, al_fx_add(i, int64_t{1}), n, depth);
  }
}

/// Skip a Lean string literal, honoring escapes; -1 when it is unterminated. A `{` rejects it too: any
/// interpolatedStr syntax (s!, f!, or Macro.trace[...] with no bang) lexes `{...}` as code this scanner cannot see.
// local
[[nodiscard]] int64_t xal_st_lean_str_end(std::string src, int64_t i, int64_t n) {
  if (i >= n) {
    return int64_t{-1};
  } else if (al_at(src, i) == int64_t{34}) {
    return al_fx_add(i, int64_t{1});
  } else if (al_at(src, i) == int64_t{92}) {
    return xal_st_lean_str_end(src, al_fx_add(i, int64_t{2}), n);
  } else if (al_at(src, i) == int64_t{123}) {
    return int64_t{-1};
  } else {
    return xal_st_lean_str_end(src, al_fx_add(i, int64_t{1}), n);
  }
}

/// True when k hexadecimal digits start at i, as Lean's \x (2) and \u (4) character escapes require.
// local
[[nodiscard]] bool xal_st_lean_hex_run_p(std::string src, int64_t i, int64_t k, int64_t n) {
  return ((k == int64_t{0}) ||
    ((i < n) &&
      al_truthy([&]() -> AlVal {
        const auto b = al_at(src, i);
        return al_or(
          xal_st_digit_p(b),
          [&]() -> AlVal {
            return (((b >= int64_t{97}) && (b <= int64_t{102})) || ((b >= int64_t{65}) && (b <= int64_t{70})));
          }
        );
      }()) &&
      xal_st_lean_hex_run_p(src, al_fx_add(i, int64_t{1}), al_fx_sub(k, int64_t{1}), n)));
}

/// End of a character literal whose body starts at i, matching Lean's charLitFnAux: one non-quote scalar or one
/// escape (\\ \" \' \r \n \t, \x with 2 hex digits, \u with 4), then the closing quote; -1 for anything Lean rejects.
// local
[[nodiscard]] int64_t xal_st_lean_char_end(std::string src, int64_t i, int64_t n) {
  if (i >= n) {
    return int64_t{-1};
  } else {
    const auto b = al_at(src, i);
    const auto e = al_if((al_fx_add(i, int64_t{1}) < n), [&]() { return al_at(src, al_fx_add(i, int64_t{1})); }, [&]() { return int64_t{-1}; });
    const auto body = [&]() -> AlVal {
      if (b == int64_t{39}) {
        return int64_t{-1};
      } else if (!(b == int64_t{92})) {
        return al_tail(xal_st_lean_scalar(src, i, n));
      } else if ((e == int64_t{92}) ||
        (e == int64_t{34}) ||
        (e == int64_t{39}) ||
        (e == int64_t{114}) ||
        (e == int64_t{110}) ||
        (e == int64_t{116})) {
        return al_fx_add(i, int64_t{2});
      } else if ((e == int64_t{120}) && xal_st_lean_hex_run_p(src, al_fx_add(i, int64_t{2}), int64_t{2}, n)) {
        return al_fx_add(i, int64_t{4});
      } else if ((e == int64_t{117}) && xal_st_lean_hex_run_p(src, al_fx_add(i, int64_t{2}), int64_t{4}, n)) {
        return al_fx_add(i, int64_t{6});
      } else {
        return int64_t{-1};
      }
    }();
    if ((body >= int64_t{0}) && (body < n) && (al_at(src, body) == int64_t{39})) {
      return al_fx_add(body, int64_t{1});
    } else {
      return int64_t{-1};
    }
  }
}

/// Find the opening quote of a raw string after its optional hashes, or the first non-hash byte.
// local
[[nodiscard]] int64_t xal_st_lean_raw_start(std::string src, int64_t i, int64_t n) {
  if ((i < n) && (al_at(src, i) == int64_t{35})) {
    return xal_st_lean_raw_start(src, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Decode a scalar for Lean identifier boundaries. The emitted prelude is UTF-8.
// local
[[nodiscard]] std::pair<int64_t, int64_t> xal_st_lean_scalar(std::string src, int64_t i, int64_t n) {
  const auto b = al_at(src, i);
  const auto width = [&]() -> AlVal {
    if (b < int64_t{128}) {
      return int64_t{1};
    } else if (b < int64_t{224}) {
      return int64_t{2};
    } else if (b < int64_t{240}) {
      return int64_t{3};
    } else {
      return int64_t{4};
    }
  }();
  const auto end = al_fx_add(i, width);
  if (end > n) {
    return std::pair<int64_t, int64_t>{b, al_fx_add(i, int64_t{1})};
  } else if (width == int64_t{1}) {
    return std::pair<int64_t, int64_t>{b, end};
  } else {
    return xal_st_lean_scalar_rest(
      src,
      al_fx_add(i, int64_t{1}),
      end,
      (b & al_fx_sub(al_shl(int64_t{1}, al_fx_sub(int64_t{7}, width)), int64_t{1}))
    );
  }
}

/// Accumulate the remaining six-bit UTF-8 continuation payloads.
// local
[[nodiscard]] std::pair<int64_t, int64_t> xal_st_lean_scalar_rest(std::string src, int64_t i, int64_t end, int64_t cp) {
  if (i >= end) {
    return std::pair<int64_t, int64_t>{cp, end};
  } else {
    return xal_st_lean_scalar_rest(
      src,
      al_fx_add(i, int64_t{1}),
      end,
      al_fx_add(al_shl(cp, int64_t{6}), (al_at(src, i) & int64_t{63}))
    );
  }
}

/// Match Lean's Unicode letter-like identifier ranges (Init.Meta.Defs.isLetterLike).
// local
[[nodiscard]] bool xal_st_lean_letterlike_p(int64_t cp) {
  return (((cp >= int64_t{945}) && (cp <= int64_t{969}) && (!(cp == int64_t{955}))) ||
    ((cp >= int64_t{913}) &&
      (cp <= int64_t{937}) &&
      (!((cp == int64_t{928}) || (cp == int64_t{931})))) ||
    ((cp >= int64_t{970}) && (cp <= int64_t{1019})) ||
    ((cp >= int64_t{7936}) && (cp <= int64_t{8190})) ||
    ((cp >= int64_t{8448}) && (cp <= int64_t{8527})) ||
    ((cp >= int64_t{119964}) && (cp <= int64_t{120223})) ||
    ((cp >= int64_t{192}) &&
      (cp <= int64_t{255}) &&
      (!((cp == int64_t{215}) || (cp == int64_t{247})))) ||
    ((cp >= int64_t{256}) && (cp <= int64_t{383})));
}

/// Include Unicode subscript letters and numbers after the first identifier character.
// local
[[nodiscard]] bool xal_st_lean_unicode_rest_p(int64_t cp) {
  return (xal_st_lean_letterlike_p(cp) ||
    ((cp >= int64_t{8320}) && (cp <= int64_t{8329})) ||
    ((cp >= int64_t{8336}) && (cp <= int64_t{8348})) ||
    ((cp >= int64_t{7522}) && (cp <= int64_t{7530})) ||
    (cp == int64_t{11388}));
}

/// A Lean name component may start with a letter or underscore, but not with a numeral.
// local
[[nodiscard]] bool xal_st_lean_id_first_p(int64_t cp) {
  return ((al_truthy(xal_is_ident_char(cp)) && (!al_truthy(xal_st_digit_p(cp)))) ||
    xal_st_lean_letterlike_p(cp));
}

/// Follow a dot only when it starts another valid name component, not a numeric projection.
// local
[[nodiscard]] int64_t xal_st_lean_qualified_end(std::string src, int64_t i, int64_t n) {
  if ((i < n) && (al_at(src, i) == int64_t{46})) {
    const auto start = al_fx_add(i, int64_t{1});
    const auto ed = xal_st_lean_name_end(src, start, n);
    if (ed == start) {
      return i;
    } else {
      return ed;
    }
  } else {
    return i;
  }
}

/// Consume a name component and any qualified tail. An escaped component ends exactly at its closing ».
// local
[[nodiscard]] int64_t xal_st_lean_name_end(std::string src, int64_t i, int64_t n) {
  if (i >= n) {
    return i;
  } else {
    const auto c = al_at(src, i);
    if (c < int64_t{128}) {
      if (xal_st_lean_id_first_p(c)) {
        return xal_st_lean_word_end(src, al_fx_add(i, int64_t{1}), n);
      } else {
        return i;
      }
    } else {
      const auto scalar = xal_st_lean_scalar(src, i, n);
      const auto cp = al_head(scalar);
      const auto next = al_tail(scalar);
      if (cp == int64_t{171}) {
        const auto ed = al_string_find(src, "»", next);
        if (ed < int64_t{0}) {
          return int64_t{-1};
        } else {
          return xal_st_lean_qualified_end(src, al_fx_add(ed, int64_t{2}), n);
        }
      } else if (xal_st_lean_id_first_p(cp)) {
        return xal_st_lean_word_end(src, next, n);
      } else {
        return i;
      }
    }
  }
}

/// Advance through the continuation characters of an unescaped name component.
// local
[[nodiscard]] int64_t xal_st_lean_word_end(std::string src, int64_t i, int64_t n) {
  if (i >= n) {
    return i;
  } else {
    const auto c = al_at(src, i);
    if (al_truthy(xal_is_ident_char(c)) ||
      (c == int64_t{39}) ||
      (c == int64_t{33}) ||
      (c == int64_t{63})) {
      return xal_st_lean_word_end(src, al_fx_add(i, int64_t{1}), n);
    } else if (c >= int64_t{128}) {
      const auto scalar = xal_st_lean_scalar(src, i, n);
      if (xal_st_lean_unicode_rest_p(al_head(scalar))) {
        return xal_st_lean_word_end(src, al_tail(scalar), n);
      } else {
        return i;
      }
    } else {
      return xal_st_lean_qualified_end(src, i, n);
    }
  }
}

/// Match Lean 4.36.0's exact Char.isWhitespace set (`\t`, `\n`, `\r`, `' '`), excluding `\v` (11) and `\f` (12).
// local
[[nodiscard]] bool xal_st_lean_ws_p(int64_t c) {
  return ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{10}) || (c == int64_t{13}));
}

/// Skip whitespace and comments between tokens; return -1 for an unclosed block comment. Like Lean's `whitespace`,
/// a block comment consumes the character after `/-` before it nests (`/-/- -/` is one level), and the doc openers
/// `/--` and `/-!` start their body at the same offset.
// local
[[nodiscard]] int64_t xal_st_lean_trivia_end(std::string src, int64_t i, int64_t n) {
  if ((i < int64_t{0}) || (i >= n)) {
    return i;
  } else if (al_string_eq_at(src, i, "--")) {
    const auto nl = al_bytes_find_byte(src, al_fx_add(i, int64_t{2}), int64_t{10});
    if (nl < int64_t{0}) {
      return n;
    } else {
      return xal_st_lean_trivia_end(src, al_fx_add(nl, int64_t{1}), n);
    }
  } else if (al_string_eq_at(src, i, "/-")) {
    if (al_fx_add(i, int64_t{2}) >= n) {
      return int64_t{-1};
    } else {
      return xal_st_lean_trivia_end(
        src,
        xal_st_lean_comment_end(src, al_fx_add(i, int64_t{3}), n, int64_t{1}),
        n
      );
    }
  } else {
    if (xal_st_lean_ws_p(al_at(src, i))) {
      return xal_st_lean_trivia_end(src, al_fx_add(i, int64_t{1}), n);
    } else {
      return i;
    }
  }
}

/// A bang-suffixed name followed by a string can introduce interpolation even with intervening trivia.
// local
[[nodiscard]] bool xal_st_lean_bang_string_p(std::string src, int64_t ed, int64_t n) {
  return ((al_at(src, al_fx_sub(ed, int64_t{1})) == int64_t{33}) &&
    al_truthy([&]() -> AlVal {
      const auto j = xal_st_lean_trivia_end(src, ed, n);
      return ((j < int64_t{0}) || ((j < n) && (al_at(src, j) == int64_t{34})));
    }()));
}

/// True when the name token `[i, ed)` is exactly `trace` and the next token past trivia opens a string (`"` or a raw
/// `r#*"`): the Init `trace "msg"` tactic prints msg verbatim, so it can forge a `'T' does not depend on any axioms`
/// line (opus1-rev-r33 MED-1), while a bare `trace` variable or field (`trace.length`) stays legal.
// local
[[nodiscard]] bool xal_st_lean_trace_string_p(std::string src, int64_t i, int64_t ed, int64_t n) {
  return ((al_fx_sub(ed, i) == int64_t{5}) &&
    al_string_eq_at(src, i, "trace") &&
    al_truthy([&]() -> AlVal {
      const auto j = xal_st_lean_trivia_end(src, ed, n);
      return al_or(
        (j < int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (j < n),
            [&]() -> AlVal {
              return al_or(
                (al_at(src, j) == int64_t{34}),
                [&]() -> AlVal {
                  return al_and(
                    (al_at(src, j) == int64_t{114}),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        const auto q = xal_st_lean_raw_start(src, al_fx_add(j, int64_t{1}), n);
                        return ((q < n) && (al_at(src, q) == int64_t{34}));
                      }();
                    }
                  );
                }
              );
            }
          );
        }
      );
    }()));
}

/// True when the name token `[i, ed)` is exactly `simpa` and the next token past trivia is `?`: Init's `"simpa" "?"?`
/// syntax makes `simpa ? using h` the `simpa?` suggestion printer written with a space (opus1-rev-r35 MED-1).
// local
[[nodiscard]] bool xal_st_lean_simpa_query_p(std::string src, int64_t i, int64_t ed, int64_t n) {
  return ((al_fx_sub(ed, i) == int64_t{5}) &&
    al_string_eq_at(src, i, "simpa") &&
    al_truthy([&]() -> AlVal {
      const auto j = xal_st_lean_trivia_end(src, ed, n);
      return ((j < int64_t{0}) || ((j < n) && (al_at(src, j) == int64_t{63})));
    }()));
}

/// Count the dots of a `.`, `..` or `...` token starting at i.
// local
[[nodiscard]] int64_t xal_st_lean_dot_run(std::string src, int64_t i, int64_t n, int64_t k) {
  if ((i < n) && (al_at(src, i) == int64_t{46})) {
    return xal_st_lean_dot_run(src, al_fx_add(i, int64_t{1}), n, al_fx_add(k, int64_t{1}));
  } else {
    return k;
  }
}

/// Skip the decimal digits of a projection index such as the 1 in p.1.
// local
[[nodiscard]] int64_t xal_st_lean_digits_end(std::string src, int64_t i, int64_t n) {
  if ((i < n) && al_truthy(xal_st_digit_p(al_at(src, i)))) {
    return xal_st_lean_digits_end(src, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// True at the start of the source or right after Lean whitespace, where Lean starts a token exactly where this scanner does.
// local
[[nodiscard]] bool xal_st_lean_gap_p(std::string src, int64_t i) {
  return ((i == int64_t{0}) || xal_st_lean_ws_p(al_at(src, al_fx_sub(i, int64_t{1}))));
}

/// True right after a pure grouping or separator delimiter (`(`, `[`, `{`, `,`, `;`) that starts identifiers like `(t' = t)`.
// local
[[nodiscard]] bool xal_st_lean_open_delim_p(std::string src, int64_t i) {
  return ((i > int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto c = al_at(src, al_fx_sub(i, int64_t{1}));
      return ((c == int64_t{40}) ||
        (c == int64_t{91}) ||
        (c == int64_t{123}) ||
        (c == int64_t{44}) ||
        (c == int64_t{59}));
    }()));
}

/// True when a scanned word slice `[q, ed)` contains a single quote `'`.
// local
[[nodiscard]] bool xal_st_lean_word_has_prime_p(std::string src, int64_t q, int64_t ed) {
  return ((q < ed) &&
    ((al_at(src, q) == int64_t{39}) ||
      xal_st_lean_word_has_prime_p(src, al_fx_add(q, int64_t{1}), ed)));
}

/// True when any `'` inside `[q, ed)` opens a valid Lean character literal (e.g. `(g'"'`).
// local
[[nodiscard]] bool xal_st_lean_word_prime_char_p(std::string src, int64_t q, int64_t ed, int64_t n) {
  return ((q < ed) &&
    (((al_at(src, q) == int64_t{39}) &&
        (xal_st_lean_char_end(src, al_fx_add(q, int64_t{1}), n) >= int64_t{0})) ||
      xal_st_lean_word_prime_char_p(src, al_fx_add(q, int64_t{1}), ed, n)));
}

/// True when a scanned word ends in `r` immediately before `#*"`, which could glue a raw string onto a preceding token.
// local
[[nodiscard]] bool xal_st_lean_word_raw_tail_p(std::string src, int64_t ed, int64_t n) {
  return ((ed > int64_t{0}) &&
    (al_at(src, al_fx_sub(ed, int64_t{1})) == int64_t{114}) &&
    al_truthy([&]() -> AlVal {
      const auto raw = xal_st_lean_raw_start(src, ed, n);
      return ((raw < n) && (al_at(src, raw) == int64_t{34}));
    }()));
}

/// True when a single Lean name component `[i, ed)` (unescaped or inside `«...»`) names a forbidden Init unsafe
/// axiom/cast, compiler-trust primitive, decide-config field, debug/warning option, csimp/extern attribute, the
/// import-time IO attribute `init`/`builtin_init` (rev-3 R41 HIGH-3), the `prelude` header or `Lake` package, a
/// `dbg*`/`panic*`/`assert!`/`unreachable!`/`debug_assert!` printer, the goal/proof printers `trace_state`,
/// `show_term`, `show_term_elab` and `by?` (opus1-rev-r33 MED-1), the `?` suggestion printers of Lean 4.36.0's Init,
/// Std and builtin syntax (`recall?`, the `simp?`/`dsimp?`/`simp_all?`/`simpa?` families, `exact?`, `apply?`, `rw?`,
/// `try?`, `grind?`, `lia?`, `mvcgen?`, `invariants?`, `finish?`, `cases?`, `rcases?`, `rintro?`, `termination_by?`,
/// `register_try?_tactic`) and the grind-mode state printers `show_state`, `show_asserted`, `show_true`, `show_false`,
/// `show_eqcs`, `show_cases`, `show_local_thms` and `show_goals`, all of which print with zero warnings
/// (opus1-rev-r35 MED-1), the elaboration-time host file read
/// `include_str`, a `Macro`/`Syntax` builder (rev-1 R60 CRIT-1/CRIT-3), or the metaprogramming hierarchies
/// `Lean`, `LeanExport`, `LeanIR`, `Leanc` and `LeanChecker`: one `import Lean` plus `@[tactic ...]` is enough
/// to add an axiom from inside a tactic and close `(1 : Nat) = 2` with `by rfl` (opus1-rev-r29 HIGH-1).
// local
[[nodiscard]] bool xal_st_lean_bad_ident_p(std::string src, int64_t i, int64_t ed) {
  const auto w = al_fx_sub(ed, i);
  return (((w == int64_t{3}) && (al_string_eq_at(src, i, "by?") || al_string_eq_at(src, i, "rw?"))) ||
    ((w == int64_t{4}) &&
      (al_string_eq_at(src, i, "init") ||
        al_string_eq_at(src, i, "Lake") ||
        al_string_eq_at(src, i, "Lean") ||
        al_string_eq_at(src, i, "try?") ||
        al_string_eq_at(src, i, "lia?"))) ||
    ((w == int64_t{5}) &&
      (al_string_eq_at(src, i, "csimp") ||
        al_string_eq_at(src, i, "debug") ||
        al_string_eq_at(src, i, "lcAny") ||
        al_string_eq_at(src, i, "lcInv") ||
        al_string_eq_at(src, i, "panic") ||
        al_string_eq_at(src, i, "Macro") ||
        al_string_eq_at(src, i, "mkStr") ||
        al_string_eq_at(src, i, "Leanc") ||
        al_string_eq_at(src, i, "simp?") ||
        al_string_eq_at(src, i, "lia!?"))) ||
    ((w == int64_t{6}) &&
      (al_string_eq_at(src, i, "config") ||
        al_string_eq_at(src, i, "extern") ||
        al_string_eq_at(src, i, "lcCast") ||
        al_string_eq_at(src, i, "lcVoid") ||
        al_string_eq_at(src, i, "native") ||
        al_string_eq_at(src, i, "assert") ||
        al_string_eq_at(src, i, "MacroM") ||
        al_string_eq_at(src, i, "Syntax") ||
        al_string_eq_at(src, i, "panic!") ||
        al_string_eq_at(src, i, "LeanIR") ||
        al_string_eq_at(src, i, "simp?!") ||
        al_string_eq_at(src, i, "dsimp?") ||
        al_string_eq_at(src, i, "simpa?") ||
        al_string_eq_at(src, i, "exact?") ||
        al_string_eq_at(src, i, "apply?") ||
        al_string_eq_at(src, i, "grind?") ||
        al_string_eq_at(src, i, "cases?"))) ||
    ((w == int64_t{7}) &&
      (al_string_eq_at(src, i, "lcProof") ||
        al_string_eq_at(src, i, "sorryAx") ||
        al_string_eq_at(src, i, "prelude") ||
        al_string_eq_at(src, i, "mkIdent") ||
        al_string_eq_at(src, i, "TSyntax") ||
        al_string_eq_at(src, i, "assert!") ||
        al_string_eq_at(src, i, "recall?") ||
        al_string_eq_at(src, i, "dsimp?!") ||
        al_string_eq_at(src, i, "simpa?!") ||
        al_string_eq_at(src, i, "grind!?") ||
        al_string_eq_at(src, i, "mvcgen?") ||
        al_string_eq_at(src, i, "finish?") ||
        al_string_eq_at(src, i, "rcases?") ||
        al_string_eq_at(src, i, "rintro?"))) ||
    ((w == int64_t{8}) &&
      (al_string_eq_at(src, i, "lcErased") ||
        al_string_eq_at(src, i, "unsafeIO") ||
        al_string_eq_at(src, i, "dbgTrace") ||
        al_string_eq_at(src, i, "dbgSleep") ||
        al_string_eq_at(src, i, "mkSimple"))) ||
    ((w == int64_t{9}) &&
      (al_string_eq_at(src, i, "byAsSorry") ||
        al_string_eq_at(src, i, "reduceNat") ||
        al_string_eq_at(src, i, "unsafeEIO") ||
        al_string_eq_at(src, i, "dbg_trace") ||
        al_string_eq_at(src, i, "panicCore") ||
        al_string_eq_at(src, i, "show_term") ||
        al_string_eq_at(src, i, "simp_all?") ||
        al_string_eq_at(src, i, "show_true") ||
        al_string_eq_at(src, i, "show_eqcs"))) ||
    ((w == int64_t{10}) &&
      (al_string_eq_at(src, i, "reduceBool") ||
        al_string_eq_at(src, i, "unsafeCast") ||
        al_string_eq_at(src, i, "LeanExport") ||
        al_string_eq_at(src, i, "simp_all?!") ||
        al_string_eq_at(src, i, "show_state") ||
        al_string_eq_at(src, i, "show_false") ||
        al_string_eq_at(src, i, "show_cases") ||
        al_string_eq_at(src, i, "show_goals"))) ||
    ((w == int64_t{11}) &&
      (al_string_eq_at(src, i, "ofReduceNat") ||
        al_string_eq_at(src, i, "dbgTraceVal") ||
        al_string_eq_at(src, i, "unreachable") ||
        al_string_eq_at(src, i, "include_str") ||
        al_string_eq_at(src, i, "LeanChecker") ||
        al_string_eq_at(src, i, "trace_state") ||
        al_string_eq_at(src, i, "invariants?"))) ||
    ((w == int64_t{12}) &&
      (al_string_eq_at(src, i, "DecideConfig") ||
        al_string_eq_at(src, i, "ofReduceBool") ||
        al_string_eq_at(src, i, "proofAsSorry") ||
        al_string_eq_at(src, i, "skipKernelTC") ||
        al_string_eq_at(src, i, "unsafeBaseIO") ||
        al_string_eq_at(src, i, "builtin_init") ||
        al_string_eq_at(src, i, "panicWithPos") ||
        al_string_eq_at(src, i, "unreachable!") ||
        al_string_eq_at(src, i, "debug_assert"))) ||
    ((w == int64_t{13}) &&
      (al_string_eq_at(src, i, "lcUnreachable") ||
        al_string_eq_at(src, i, "trustCompiler") ||
        al_string_eq_at(src, i, "dbgStackTrace") ||
        al_string_eq_at(src, i, "debug_assert!") ||
        al_string_eq_at(src, i, "show_asserted"))) ||
    ((w == int64_t{14}) &&
      (al_string_eq_at(src, i, "implemented_by") ||
        al_string_eq_at(src, i, "warningAsError") ||
        al_string_eq_at(src, i, "show_term_elab"))) ||
    ((w == int64_t{15}) &&
      (al_string_eq_at(src, i, "dbgStackTraceIf") ||
        al_string_eq_at(src, i, "termination_by?") ||
        al_string_eq_at(src, i, "show_local_thms"))) ||
    ((w == int64_t{16}) && al_string_eq_at(src, i, "dbgTraceIfShared")) ||
    ((w == int64_t{20}) &&
      (al_string_eq_at(src, i, "panicWithPosWithDecl") ||
        al_string_eq_at(src, i, "register_try?_tactic"))) ||
    ((w == int64_t{22}) && al_string_eq_at(src, i, "terminalTacticsAsSorry")) ||
    ((w == int64_t{23}) && al_string_eq_at(src, i, "allowUnsafeReducibility")));
}

/// Scan dot-separated components of a Lean name `[i, ed)` (unwrapping `«...»`), rejecting any forbidden identifier
/// component such as `_root_.lcProof`, `Quot.lcInv`, `Lean.ofReduceBool`, `«debug».«skipKernelTC»`, or `«config»`.
// local
[[nodiscard]] bool xal_st_lean_name_has_bad_comp_p(std::string src, int64_t i, int64_t ed) {
  if (i >= ed) {
    return false;
  } else if ((al_fx_add(i, int64_t{2}) <= ed) &&
    (al_at(src, i) == int64_t{194}) &&
    (al_at(src, al_fx_add(i, int64_t{1})) == int64_t{171})) {
    const auto cl = al_string_find(src, "»", al_fx_add(i, int64_t{2}));
    if ((cl < int64_t{0}) || (al_fx_add(cl, int64_t{2}) > ed)) {
      return true;
    } else {
      return (xal_st_lean_bad_ident_p(src, al_fx_add(i, int64_t{2}), cl) ||
        al_truthy([&]() -> AlVal {
          const auto nxt = al_fx_add(cl, int64_t{2});
          return xal_st_lean_name_has_bad_comp_p(
            src,
            al_if(((nxt < ed) && (al_at(src, nxt) == int64_t{46})), [&]() { return al_fx_add(nxt, int64_t{1}); }, [&]() { return nxt; }),
            ed
          );
        }()));
    }
  } else {
    const auto dot = al_bytes_find_byte(src, i, int64_t{46});
    const auto ce = al_if(((dot >= int64_t{0}) && (dot < ed)), [&]() { return dot; }, [&]() { return ed; });
    return (xal_st_lean_bad_ident_p(src, i, ce) ||
      al_truthy(al_if((ce < ed), [&]() { return xal_st_lean_name_has_bad_comp_p(src, al_fx_add(ce, int64_t{1}), ed); }, [&]() { return nullptr; })));
  }
}

/// True when every byte of a module path `[i, ed)` is a plain ASCII module character, so a guillemet, UTF-8 or
/// punctuation component can never reach the root test below.
// local
[[nodiscard]] bool xal_st_lean_ascii_mod_p(std::string src, int64_t i, int64_t ed) {
  return ((i >= ed) ||
    al_truthy([&]() -> AlVal {
      const auto b = al_at(src, i);
      return al_and(
        al_or(
          xal_st_digit_p(b),
          [&]() -> AlVal {
            return ((b == int64_t{46}) ||
              (b == int64_t{95}) ||
              (b == int64_t{39}) ||
              ((b >= int64_t{65}) && (b <= int64_t{90})) ||
              ((b >= int64_t{97}) && (b <= int64_t{122})));
          }
        ),
        [&]() -> AlVal {
          return xal_st_lean_ascii_mod_p(src, al_fx_add(i, int64_t{1}), ed);
        }
      );
    }()));
}

/// True for a module the generated prelude may import: one of its own eight `AlienPrelude*` stages (matched exactly
/// on the root component, so `AlienPreludeEvil` is refused while `AlienPrelude.X` is not), or Lean's `Init` and
/// `Std` libraries. The list is an allowlist, not a denylist: a proof module that can import any part of the
/// metaprogramming API (`Lean`, `Lake`, `LeanExport`, `LeanIR`, `Leanc`, `LeanChecker`, or anything a future
/// release adds) can register an elaborator or attribute that adds an axiom behind the kernel.
// local
[[nodiscard]] bool xal_st_lean_import_ok_p(std::string src, int64_t i, int64_t ed) {
  return ((ed > i) &&
    xal_st_lean_ascii_mod_p(src, i, ed) &&
    al_truthy([&]() -> AlVal {
      const auto dot = al_bytes_find_byte(src, i, int64_t{46});
      const auto ce = al_if(((dot >= int64_t{0}) && (dot < ed)), [&]() { return dot; }, [&]() { return ed; });
      const auto w = al_fx_sub(ce, i);
      return al_or(
        ((w == int64_t{12}) && al_string_eq_at(src, i, "AlienPrelude")),
        [&]() -> AlVal {
          return al_or(
            ((w == int64_t{16}) && al_string_eq_at(src, i, "AlienPreludeCore")),
            [&]() -> AlVal {
              return al_or(
                ((w == int64_t{16}) && al_string_eq_at(src, i, "AlienPreludeText")),
                [&]() -> AlVal {
                  return al_or(
                    ((w == int64_t{17}) && al_string_eq_at(src, i, "AlienPreludeShape")),
                    [&]() -> AlVal {
                      return al_or(
                        ((w == int64_t{15}) && al_string_eq_at(src, i, "AlienPreludeDec")),
                        [&]() -> AlVal {
                          return al_or(
                            ((w == int64_t{19}) && al_string_eq_at(src, i, "AlienPreludeVectors")),
                            [&]() -> AlVal {
                              return al_or(
                                ((w == int64_t{19}) && al_string_eq_at(src, i, "AlienPreludeNumbers")),
                                [&]() -> AlVal {
                                  return al_or(
                                    ((w == int64_t{20}) && al_string_eq_at(src, i, "AlienPreludeEquality")),
                                    [&]() -> AlVal {
                                      return al_or(
                                        ((w == int64_t{4}) && al_string_eq_at(src, i, "Init")),
                                        [&]() -> AlVal {
                                          return ((w == int64_t{3}) && al_string_eq_at(src, i, "Std"));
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
    }()));
}

/// Validate the module path after `import` (skipping a module-system `all`), returning its end or -1.
// local
[[nodiscard]] int64_t xal_st_lean_allowed_import_end(std::string src, int64_t ed, int64_t n) {
  const auto p = xal_st_lean_trivia_end(src, ed, n);
  if ((p < int64_t{0}) || (p >= n) || (p == ed)) {
    return int64_t{-1};
  } else {
    const auto me = xal_st_lean_name_end(src, p, n);
    if ((me < int64_t{0}) || (me == p)) {
      return int64_t{-1};
    } else if ((al_fx_sub(me, p) == int64_t{3}) && al_string_eq_at(src, p, "all")) {
      return xal_st_lean_allowed_import_end(src, me, n);
    } else if (xal_st_lean_import_ok_p(src, p, me)) {
      return me;
    } else {
      return int64_t{-1};
    }
  }
}

/// Validate the option name after `set_option`, accepting only the two fixed prelude linter lines
/// (`linter.unusedVariables`, `linter.unusedSectionVars`) and failing closed on every other option.
// local
[[nodiscard]] int64_t xal_st_lean_allowed_set_option_end(std::string src, int64_t ed, int64_t n) {
  const auto p = xal_st_lean_trivia_end(src, ed, n);
  if ((p < int64_t{0}) || (p >= n) || (p == ed)) {
    return int64_t{-1};
  } else {
    const auto oe = xal_st_lean_name_end(src, p, n);
    const auto w = al_fx_sub(oe, p);
    if (((w == int64_t{22}) && al_string_eq_at(src, p, "linter.unusedVariables")) ||
      ((w == int64_t{24}) && al_string_eq_at(src, p, "linter.unusedSectionVars"))) {
      return oe;
    } else {
      return int64_t{-1};
    }
  }
}

/// Classify the name token `[i, ed)`: 1 for `opaque`; 3 for `set_option` (validated against the two prelude linter
/// options); 4 for `import` (validated against the module allowlist); 2 for keywords that introduce unsound,
/// kernel-opaque, compiled-trust, unsafe, meta-code, simproc, debug/warning or syntax-extending declarations;
/// else 0.
// local
[[nodiscard]] int64_t xal_st_lean_guard_kw(std::string src, int64_t i, int64_t ed) {
  const auto w = al_fx_sub(ed, i);
  if ((w == int64_t{6}) && al_string_eq_at(src, i, "opaque")) {
    return int64_t{1};
  } else if ((w == int64_t{10}) && al_string_eq_at(src, i, "set_option")) {
    return int64_t{3};
  } else if ((w == int64_t{6}) && al_string_eq_at(src, i, "import")) {
    return int64_t{4};
  } else if (((w == int64_t{4}) && (al_string_eq_at(src, i, "elab") || al_string_eq_at(src, i, "meta"))) ||
    ((w == int64_t{5}) &&
      (al_string_eq_at(src, i, "admit") ||
        al_string_eq_at(src, i, "axiom") ||
        al_string_eq_at(src, i, "csimp") ||
        al_string_eq_at(src, i, "debug") ||
        al_string_eq_at(src, i, "infix") ||
        al_string_eq_at(src, i, "lcAny") ||
        al_string_eq_at(src, i, "lcInv") ||
        al_string_eq_at(src, i, "macro") ||
        al_string_eq_at(src, i, "sorry"))) ||
    ((w == int64_t{6}) &&
      (al_string_eq_at(src, i, "config") ||
        al_string_eq_at(src, i, "extern") ||
        al_string_eq_at(src, i, "infixl") ||
        al_string_eq_at(src, i, "infixr") ||
        al_string_eq_at(src, i, "lcCast") ||
        al_string_eq_at(src, i, "lcVoid") ||
        al_string_eq_at(src, i, "native") ||
        al_string_eq_at(src, i, "prefix") ||
        al_string_eq_at(src, i, "syntax") ||
        al_string_eq_at(src, i, "unsafe"))) ||
    ((w == int64_t{7}) &&
      (al_string_eq_at(src, i, "by_elab") ||
        al_string_eq_at(src, i, "lcProof") ||
        al_string_eq_at(src, i, "partial") ||
        al_string_eq_at(src, i, "postfix") ||
        al_string_eq_at(src, i, "run_cmd") ||
        al_string_eq_at(src, i, "run_tac") ||
        al_string_eq_at(src, i, "simproc") ||
        al_string_eq_at(src, i, "sorryAx"))) ||
    ((w == int64_t{8}) &&
      (al_string_eq_at(src, i, "bv_check") ||
        al_string_eq_at(src, i, "dsimproc") ||
        al_string_eq_at(src, i, "lcErased") ||
        al_string_eq_at(src, i, "notation") ||
        al_string_eq_at(src, i, "run_elab") ||
        al_string_eq_at(src, i, "run_meta"))) ||
    ((w == int64_t{9}) &&
      (al_string_eq_at(src, i, "bv_decide") ||
        al_string_eq_at(src, i, "byAsSorry") ||
        al_string_eq_at(src, i, "init_quot") ||
        al_string_eq_at(src, i, "reduceNat"))) ||
    ((w == int64_t{10}) &&
      (al_string_eq_at(src, i, "bv_decide?") ||
        al_string_eq_at(src, i, "elab_rules") ||
        al_string_eq_at(src, i, "initialize") ||
        al_string_eq_at(src, i, "reduceBool") ||
        al_string_eq_at(src, i, "unsafeCast"))) ||
    ((w == int64_t{11}) &&
      (al_string_eq_at(src, i, "cbv_simproc") ||
        al_string_eq_at(src, i, "macro_rules") ||
        al_string_eq_at(src, i, "ofReduceNat"))) ||
    ((w == int64_t{12}) &&
      (al_string_eq_at(src, i, "DecideConfig") ||
        al_string_eq_at(src, i, "ofReduceBool") ||
        al_string_eq_at(src, i, "proofAsSorry") ||
        al_string_eq_at(src, i, "simproc_decl") ||
        al_string_eq_at(src, i, "skipKernelTC"))) ||
    ((w == int64_t{13}) &&
      (al_string_eq_at(src, i, "dsimproc_decl") ||
        al_string_eq_at(src, i, "lcUnreachable") ||
        al_string_eq_at(src, i, "native_decide") ||
        al_string_eq_at(src, i, "trustCompiler"))) ||
    ((w == int64_t{14}) &&
      (al_string_eq_at(src, i, "implemented_by") || al_string_eq_at(src, i, "warningAsError"))) ||
    ((w == int64_t{15}) && al_string_eq_at(src, i, "builtin_simproc")) ||
    ((w == int64_t{16}) &&
      (al_string_eq_at(src, i, "binder_predicate") ||
        al_string_eq_at(src, i, "builtin_dsimproc") ||
        al_string_eq_at(src, i, "cbv_simproc_decl") ||
        al_string_eq_at(src, i, "grind_propagator") ||
        al_string_eq_at(src, i, "tactic_extension"))) ||
    ((w == int64_t{18}) &&
      (al_string_eq_at(src, i, "builtin_initialize") ||
        al_string_eq_at(src, i, "declare_syntax_cat"))) ||
    ((w == int64_t{19}) && al_string_eq_at(src, i, "builtin_cbv_simproc")) ||
    ((w == int64_t{20}) && al_string_eq_at(src, i, "builtin_simproc_decl")) ||
    ((w == int64_t{21}) && al_string_eq_at(src, i, "builtin_dsimproc_decl")) ||
    ((w == int64_t{22}) && al_string_eq_at(src, i, "terminalTacticsAsSorry")) ||
    ((w == int64_t{23}) && al_string_eq_at(src, i, "allowUnsafeReducibility")) ||
    ((w == int64_t{24}) &&
      (al_string_eq_at(src, i, "builtin_cbv_simproc_decl") ||
        al_string_eq_at(src, i, "builtin_grind_propagator") ||
        al_string_eq_at(src, i, "declare_simp_like_tactic")))) {
    return int64_t{2};
  } else {
    return int64_t{0};
  }
}

/// Count the `opaque` keywords Lean may start inside a name this scanner reads glued to a symbol or numeral, and give
/// -1 for a forbidden keyword or forbidden identifier there: Lean's 0x1, 0b1, 0o1, 1e5 and 1_000 tokens end inside
/// that name, so `0x1opaque x : T := v` declares x, and `0b1dbg_trace "..."` / `0b1assert! true` run the printers
/// `xal-st-lean-bad-ident-p` bans at a gap (opus1-rev-r29 CRIT-4). Every inner start is checked, not only the
/// keyword set, so a new banned identifier can never be smuggled in by gluing it to a numeral.
// local
[[nodiscard]] int64_t xal_st_lean_inner_opaques(std::string src, int64_t q, int64_t ed, int64_t n, int64_t count) {
  if (q >= ed) {
    return count;
  } else {
    const auto b = al_at(src, q);
    const auto idp = ((b < int64_t{128}) && xal_st_lean_id_first_p(b));
    const auto nm_ed = al_if(al_truthy(idp), [&]() { return xal_st_lean_name_end(src, q, n); }, [&]() { return q; });
    const auto kw = al_if((al_truthy(idp) && (nm_ed > q)), [&]() { return xal_st_lean_guard_kw(src, q, nm_ed); }, [&]() { return int64_t{0}; });
    if (al_truthy(idp) && (nm_ed < int64_t{0})) {
      return int64_t{-1};
    } else if ((kw == int64_t{2}) || (kw == int64_t{3}) || (kw == int64_t{4})) {
      return int64_t{-1};
    } else if (al_truthy(idp) && (nm_ed > q) && xal_st_lean_name_has_bad_comp_p(src, q, nm_ed)) {
      return int64_t{-1};
    } else if (al_truthy(idp) && (nm_ed > q) && xal_st_lean_trace_string_p(src, q, nm_ed, n)) {
      return int64_t{-1};
    } else if (al_truthy(idp) && (nm_ed > q) && xal_st_lean_simpa_query_p(src, q, nm_ed, n)) {
      return int64_t{-1};
    } else if (kw == int64_t{1}) {
      return xal_st_lean_inner_opaques(
        src,
        al_fx_add(q, int64_t{1}),
        ed,
        n,
        al_fx_add(count, int64_t{1})
      );
    } else {
      return xal_st_lean_inner_opaques(src, al_fx_add(q, int64_t{1}), ed, n, count);
    }
  }
}

/// Count real `opaque` keyword tokens in generated Lean, or -1 when the scanner cannot classify the syntax.
/// This scanner is for generated Lean, not arbitrary Lean macro syntax. It follows Lean's tokenizer for comments,
/// strings, characters and dots, and rejects what it cannot place on a Lean token boundary rather than hide code:
/// bare `#`, interpolation, a comment opener or character literal glued to a preceding token (`<--`, `//-`, `\/-`,
/// `]'`, `×'`), glued `'`/`r#*"` seams, focusing-dot forbidden tactics (`.native_decide`), non-prelude `set_option`,
/// the `trace "msg"` and `simpa ?` printers and the `∎` token, and forbidden keywords/identifiers (including qualified
/// and `«...»`-escaped names).
// local
[[nodiscard]] int64_t xal_st_lean_opaques(std::string src, int64_t i, int64_t n, int64_t count) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (i >= n) {
    return count;
  } else if (al_string_eq_at(src, i, "--") || al_string_eq_at(src, i, "/-")) {
    if (xal_st_lean_gap_p(src, i)) {
      return xal_st_lean_opaques(src, xal_st_lean_trivia_end(src, i, n), n, count);
    } else {
      return int64_t{-1};
    }
  } else {
    const auto c = al_at(src, i);
    const auto next = al_fx_add(i, int64_t{1});
    const auto raw = al_if((c == int64_t{114}), [&]() { return xal_st_lean_raw_start(src, next, n); }, [&]() { return n; });
    const auto dots = al_if((c == int64_t{46}), [&]() { return xal_st_lean_dot_run(src, i, n, int64_t{0}); }, [&]() { return int64_t{0}; });
    if (c == int64_t{34}) {
      return xal_st_lean_opaques(src, xal_st_lean_str_end(src, next, n), n, count);
    } else if (c == int64_t{39}) {
      if (xal_st_lean_gap_p(src, i) || xal_st_lean_open_delim_p(src, i)) {
        return xal_st_lean_opaques(src, xal_st_lean_char_end(src, next, n), n, count);
      } else {
        return int64_t{-1};
      }
    } else if ((raw < n) && (al_at(src, raw) == int64_t{34})) {
      const auto close = al_cat("\"", al_sub(src, next, raw));
      const auto ed = al_string_find(src, close, al_fx_add(raw, int64_t{1}));
      return xal_st_lean_opaques(
        src,
        al_if((ed < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_add(ed, al_len(close)); }),
        n,
        count
      );
    } else if (c == int64_t{35}) {
      return int64_t{-1};
    } else if (dots >= int64_t{2}) {
      return xal_st_lean_opaques(src, al_fx_add(i, dots), n, count);
    } else if ((dots == int64_t{1}) && (next < n) && al_truthy(xal_st_digit_p(al_at(src, next)))) {
      return xal_st_lean_opaques(src, xal_st_lean_digits_end(src, next, n), n, count);
    } else {
      const auto base = al_if(((c == int64_t{46}) || (c == int64_t{96})), [&]() { return next; }, [&]() { return i; });
      const auto ed = xal_st_lean_name_end(src, base, n);
      if (ed < int64_t{0}) {
        return int64_t{-1};
      } else if (ed == base) {
        if (c < int64_t{128}) {
          return xal_st_lean_opaques(src, next, n, count);
        } else {
          const auto sc = xal_st_lean_scalar(src, i, n);
          if (al_head(sc) == int64_t{8718}) {
            return int64_t{-1};
          } else {
            return xal_st_lean_opaques(src, al_tail(sc), n, count);
          }
        }
      } else if (xal_st_lean_bang_string_p(src, ed, n)) {
        return int64_t{-1};
      } else if (xal_st_lean_trace_string_p(src, base, ed, n)) {
        return int64_t{-1};
      } else if (xal_st_lean_simpa_query_p(src, base, ed, n)) {
        return int64_t{-1};
      } else if (xal_st_lean_word_raw_tail_p(src, ed, n)) {
        return int64_t{-1};
      } else if (xal_st_lean_name_has_bad_comp_p(src, base, ed)) {
        return int64_t{-1};
      } else if ((!(xal_st_lean_gap_p(src, base))) &&
        xal_st_lean_word_has_prime_p(src, base, ed) &&
        ((!(base == i)) ||
          (!(xal_st_lean_open_delim_p(src, i))) ||
          xal_st_lean_word_prime_char_p(src, base, ed, n))) {
        return int64_t{-1};
      } else {
        const auto raw_kw = al_if(((base == i) || (c == int64_t{46})), [&]() { return xal_st_lean_guard_kw(src, base, ed); }, [&]() { return int64_t{0}; });
        const auto kw = al_if(((c == int64_t{46}) && (raw_kw == int64_t{1})), [&]() { return int64_t{0}; }, [&]() { return raw_kw; });
        const auto count1 = al_if((kw == int64_t{1}), [&]() { return al_fx_add(count, int64_t{1}); }, [&]() { return count; });
        const auto inner = al_if(xal_st_lean_gap_p(src, i), [&]() { return count1; }, [&]() { return xal_st_lean_inner_opaques(src, al_fx_add(base, int64_t{1}), ed, n, count1); });
        if ((kw == int64_t{2}) || (inner < int64_t{0})) {
          return int64_t{-1};
        } else if (kw == int64_t{3}) {
          if (!(base == i)) {
            return int64_t{-1};
          } else {
            const auto opt_ed = xal_st_lean_allowed_set_option_end(src, ed, n);
            if (opt_ed < int64_t{0}) {
              return int64_t{-1};
            } else {
              return xal_st_lean_opaques(src, opt_ed, n, inner);
            }
          }
        } else if (kw == int64_t{4}) {
          if (!(base == i)) {
            return int64_t{-1};
          } else {
            const auto imp_ed = xal_st_lean_allowed_import_end(src, ed, n);
            if (imp_ed < int64_t{0}) {
              return int64_t{-1};
            } else {
              return xal_st_lean_opaques(src, imp_ed, n, inner);
            }
          }
        } else {
          return xal_st_lean_opaques(src, ed, n, inner);
        }
      }
    }
  }
}

/// Unmodelled results come from an explicit AValModel, so the prelude may contain no `opaque` declaration at all,
/// and no forbidden keyword or lexer escape either, even without Lean.
// local
[[nodiscard]] bool xal_st_prelude_opaque_ok_p(std::string src) {
  return (xal_st_lean_opaques(src, int64_t{0}, al_len(src), int64_t{0}) == int64_t{0});
}

/// Module source of one private prelude stage, exactly as xal-st-prelude-job writes it for Lean. Section variables do
/// not cross module boundaries, so a stage importing Core re-declares the interpretation.
// local
[[nodiscard]] std::string xal_st_prelude_module_src(std::vector<std::string> imports, std::string body) {
  const auto model_var = (al_list_empty(imports) ? "" : "set_option linter.unusedSectionVars false\nvariable [AValModel]\n\n");
  return al_cat(al_bytes_concat(xal_list_map(
    [=](std::string dep) -> std::string {
      return al_cat("import AlienPrelude", dep, "\n");
    },
    imports
  )), "\nnamespace AlienPrelude\nset_option linter.unusedVariables false\n\n", model_var, body, "end AlienPrelude\n");
}

/// Sibling modules of the staged self-test prelude; each imports only the core AVal definitions.
// local
[[nodiscard]] std::vector<std::string> xal_st_prelude_sibling_names() {
  return std::vector<std::string>{"Equality", "Text", "Vectors", "Shape", "Numbers", "Dec"};
}

/// Add the opaque tokens of the sibling module sources to count, or give -1 once any module is rejected.
// local
[[nodiscard]] int64_t xal_st_prelude_sibling_opaques(std::vector<std::pair<std::string, std::string>> parts, std::vector<std::string> names, int64_t count) {
  if (al_list_empty(names) || (count < int64_t{0})) {
    return count;
  } else {
    const auto src = xal_st_prelude_module_src(
      std::vector<std::string>{"Core"},
      xal_st_prelude_module_body(parts, al_head(names), {})
    );
    const auto r = xal_st_lean_opaques(src, int64_t{0}, al_len(src), int64_t{0});
    return xal_st_prelude_sibling_opaques(
      parts,
      al_tail(names),
      al_if((r < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_add(count, r); })
    );
  }
}

/// Allow no opaque token in the single module of standalone extraction and serial self-tests, nor in any staged
/// module of the parallel self-test, whose regrouped parts meet at different seams (a comment opened at the end of
/// one core part and closed at the start of the next hides the parts between them only in the source-order text).
// local
[[nodiscard]] bool xal_st_prelude_parts_opaque_ok_p(std::vector<std::pair<std::string, std::string>> parts) {
  const auto body = al_bytes_concat(xal_list_map(
    [=](std::pair<std::string, std::string> p) -> std::string {
      return al_tail(p);
    },
    parts
  ));
  const auto names = xal_st_prelude_sibling_names();
  const auto core = xal_st_prelude_module_src({}, xal_st_prelude_module_body(parts, "Core", {}));
  const auto final_ = xal_st_prelude_module_src(names, xal_st_prelude_module_body(parts, "", {}));
  return (xal_st_prelude_opaque_ok_p(xal_st_prelude_module_src({}, body)) &&
    (xal_st_prelude_sibling_opaques(
      parts,
      names,
      xal_st_lean_opaques(core, int64_t{0}, al_len(core), int64_t{0})
    ) == int64_t{0}) &&
    xal_st_prelude_opaque_ok_p(final_));
}

/// Self-test mutant of the prelude parts: open a comment at the end of the first core part, close it at the start of
/// the next core part, and declare an extra opaque in the Dec part between them.
// local
[[nodiscard]] std::vector<std::pair<std::string, std::string>> xal_st_prelude_seam_mutant(std::vector<std::pair<std::string, std::string>> parts, int64_t stage, std::vector<std::pair<std::string, std::string>> acc) {
  if (al_list_empty(parts)) {
    return al_reverse(acc);
  } else {
    const auto name = al_head(al_head(parts));
    const auto body = al_tail(al_head(parts));
    const auto core_p = al_equal(name, "Core");
    if (al_truthy(core_p) && (stage == int64_t{0})) {
      return xal_st_prelude_seam_mutant(
        al_tail(parts),
        int64_t{1},
        al_cons(al_cons(name, al_cat(body, "\n/- seam\n")), acc)
      );
    } else if (al_equal(name, "Dec") && (stage == int64_t{1})) {
      return xal_st_prelude_seam_mutant(
        al_tail(parts),
        int64_t{1},
        al_cons(al_cons(name, al_cat(body, "\nopaque reviewExtra : Bool := false\n")), acc)
      );
    } else if (al_truthy(core_p) && (stage == int64_t{1})) {
      return xal_st_prelude_seam_mutant(
        al_tail(parts),
        int64_t{2},
        al_cons(al_cons(name, al_cat("-/\n", body)), acc)
      );
    } else {
      return xal_st_prelude_seam_mutant(al_tail(parts), stage, al_cons(al_head(parts), acc));
    }
  }
}

/// Check how many tokens a fragment contributes; -1 means the scanner rejects the syntax.
// local
[[nodiscard]] int64_t xal_st_lean_opaque_count(std::string src) {
  return xal_st_lean_opaques(src, int64_t{0}, al_len(src), int64_t{0});
}

/// Collect forbidden declarations, lexer seams, and unsafe syntax for the offline scanner.
// local
[[nodiscard]] std::vector<std::string> xal_st_prelude_forbidden_syntax() {
  return std::vector<std::string>{
    "\naxiom reviewAxiom : False\n",
    "\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\n",
    "\ntheorem reviewNative : 2 + 2 = 4 := by native_decide\n",
    "\nunsafe def reviewUnsafe : Bool := reviewUnsafe\n",
    "\n@[implemented_by g] def reviewImp : Bool := true\n",
    "\n@[extern \"foo\"] def reviewExt : Bool := true\n",
    "\ninitialize pure ()\n",
    "\nbuiltin_initialize pure ()\n",
    "\nmacro \"mk\" : command => `(def x := 1)\n",
    "\nsyntax \"myop\" : command\n",
    "\nnotation \"xx\" => 1\n",
    "\ndef h := 0x1axiom reviewAxiom : False\n",
    "\ndef h := 0x1unsafe def reviewUnsafe : Bool := reviewUnsafe\n",
    "\n#versionopaque reviewExtra : Bool := false\n",
    "\n#versionaxiom reviewAxiom : False\n",
    "\n#eval 1\n",
    "\n#check Nat\n",
    "\n#reduce 1\n",
    "\n#guard'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n#guard'\"' != 'a'\naxiom reviewAxiom : False\n-- \"\n",
    "\n#guard'\"' != 'a'\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\n-- \"\n",
    "\n#guard'\"' != 'a'\ntheorem reviewNat : 2 + 2 = 4 := by native_decide\n-- \"\n",
    "\n#guardr#\"\"\"#.length == 1\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n#guardr#\"\"\"#.length == 1\naxiom reviewAxiom : False\n-- \"\n",
    "\ndef x := 0x1'\"'\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\ndef x := 1e5'\"'\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\ndef x := 0x1r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\ndef x := 1e5r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n@g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n@gr\"\\\" == \"\\\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n(g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n(gr\"\\\" == \"\\\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n.g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n`r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\ndef reviewF : Id Int := do let x <--(5 : Int); pure x opaque reviewExtra : Bool := false\n",
    "\ndef reviewF : Id Int := do let x <--(5 : Int); pure x axiom reviewAxiom : False theorem reviewExtra : False := reviewAxiom\n",
    "\ndef reviewSub := { x : Int //-x < 0 }\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
    "\ndef reviewSub := { x : Int //-x < 0 }\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\ndef reviewS := \"-/\"\n-- \"\n",
    "\ndef reviewSub := { x : Int //-x < 0 }\ntheorem reviewNat : 2 + 2 = 4 := by native_decide\ndef reviewS := \"-/\"\n-- \"\n",
    "\ndef reviewP : Prop := True \\/-1 < (0 : Int)\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
    "\ndef reviewSub := { x : Int //-- Lean sees a line comment here\n  x > 0 }\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
    "\ntheorem «' \"» : 0 < [1, 2, 3].length := by decide\ndef reviewElem : Nat := [1, 2, 3][0]'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\ntheorem «' \"» : 0 < [1, 2, 3].length := by decide\ndef reviewElem : Nat := [1, 2, 3][0]'«' \"»\naxiom reviewAxiom : False\ntheorem reviewExtra : False := reviewAxiom\n-- \"\n",
    "\nabbrev «' \"» := Nat\ndef ReviewT := Nat ×'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\nabbrev «' \"» := Nat\ndef ReviewU := Nat ⊕'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\ndef ReviewV := Σ'«' \"» : Nat, Nat\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\n/-/- -/\naxiom reviewAxiom : False\ntheorem reviewExtra : False := reviewAxiom\ndef reviewS := \"-/\"\n-- \"\n",
    "\nbinder_predicate x \" q\\\"\" y:term => `($x = $y)\ndef reviewT : Prop := ∃ x q\" (1 : Nat), True\nopaque reviewExtra : Bool := false\n-- \"\n",
    "\nbinder_predicate x \" ~-\" y:term => `($x = $y)\ndef reviewT : Prop := ∃ x ~--(1 : Int), True opaque reviewExtra : Bool := false\n",
    "\ndeclare_simp_like_tactic reviewTac \"qq \" (autoUnfold := true)\n",
    "\ndeclare_syntax_cat reviewCat\n",
    "\nelab_rules : term | `(term| reviewE) => pure default\n",
    "\nrun_cmd pure ()\n",
    "\nrun_elab pure ()\n",
    "\nrun_meta pure ()\n",
    "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := lcProof\n",
    "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := lcCast trivial\n",
    "\nset_option «debug».«skipKernelTC» true\ntheorem reviewFalse : False := «lcProof»\n",
    "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := _root_.lcProof\n",
    "\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := unsafeCast ()\n",
    "\nset_option warningAsError false\n",
    "\nset_option warn.sorry false\ntheorem reviewFalse : False := sorry\n",
    "\nset_option allowUnsafeReducibility true\n",
    "\nset_option debug.proofAsSorry true\n",
    "\nset_option debug.byAsSorry true\n",
    "\nset_option debug.terminalTacticsAsSorry true\n",
    "\nset_option maxHeartbeats 1000\n",
    "\ndef reviewLc1 := @lcErased\n",
    "\ndef reviewLc2 := @lcUnreachable\n",
    "\ndef reviewLc3 := @lcAny\n",
    "\ndef reviewLc4 := @lcVoid\n",
    "\ndef reviewLc5 := @Quot.lcInv\n",
    "\ntheorem reviewDotNat : 2 + 2 = 4 := by\n  .native_decide\n",
    "\ntheorem reviewBraceDotNat : 2 + 2 = 4 := by {.native_decide}\n",
    "\ntheorem reviewDotOpt : 2 + 2 = 4 := by .set_option maxHeartbeats 1 in rfl\n",
    "\ntheorem reviewDecNat : 2 + 2 = 4 := by decide +native\n",
    "\ntheorem reviewDecNatG : 2 + 2 = 4 := by decide +«native»\n",
    "\ntheorem reviewDecCfg : 2 + 2 = 4 := by decide (config := { native := true })\n",
    "\ntheorem reviewDecCfgG : 2 + 2 = 4 := by decide («config» := { «native» := true })\n",
    "\ntheorem reviewDecPos : 2 + 2 = 4 := by decide (config := ⟨false, true, true, false⟩)\n",
    "\ntheorem reviewDecPosG : 2 + 2 = 4 := by decide («config» := ⟨false, true, true, false⟩)\n",
    "\ndef reviewDecType := Lean.Elab.Tactic.DecideConfig\n",
    "\ntheorem reviewAdmit : False := by admit\n",
    "\ntheorem reviewSorry : False := by sorry\n",
    "\ntheorem reviewSorryAx : False := sorryAx False true\n",
    "\ntheorem reviewSorryAxG : False := «sorryAx» False true\n",
    "\ntheorem reviewRunTac : True := by run_tac pure ()\n",
    "\ntheorem reviewBvDec : (1 : BitVec 8) = 1 := by bv_decide\n",
    "\ntheorem reviewBvDecQ : (1 : BitVec 8) = 1 := by bv_decide?\n",
    "\ntheorem reviewBvChk : True := by bv_check \"x\"\n",
    "\nmeta def reviewMeta : Nat := 1\n",
    "\n@[csimp] theorem reviewCsimp : @Nat.add = @Nat.add := rfl\n",
    "\n@[«csimp»] theorem reviewCsimpG : @Nat.add = @Nat.add := rfl\n",
    "\ndef reviewOrb := Lean.ofReduceBool\n",
    "\ndef reviewOrn := Lean.ofReduceNat\n",
    "\ndef reviewRb := Lean.reduceBool\n",
    "\ndef reviewRn := Lean.reduceNat\n",
    "\ndef reviewTc := Lean.trustCompiler\n",
    "\nsimproc reviewSp (_) := fun _ => pure .continue\n",
    "\nsimproc_decl reviewSpd (_) := fun _ => pure .continue\n",
    "\nbuiltin_simproc reviewBsp (_) := fun _ => pure .continue\n",
    "\nbuiltin_simproc_decl reviewBspd (_) := fun _ => pure .continue\n",
    "\ndsimproc reviewDsp (_) := fun _ => pure .continue\n",
    "\ndsimproc_decl reviewDspd (_) := fun _ => pure .continue\n",
    "\nbuiltin_dsimproc reviewBdsp (_) := fun _ => pure .continue\n",
    "\nbuiltin_dsimproc_decl reviewBdspd (_) := fun _ => pure .continue\n",
    "\ncbv_simproc reviewCsp (_) := fun _ => pure .continue\n",
    "\ncbv_simproc_decl reviewCspd (_) := fun _ => pure .continue\n",
    "\nbuiltin_cbv_simproc reviewBcsp (_) := fun _ => pure .continue\n",
    "\nbuiltin_cbv_simproc_decl reviewBcspd (_) := fun _ => pure .continue\n",
    "\ntactic_extension reviewTe\n",
    "\ngrind_propagator reviewGp\n",
    "\nbuiltin_grind_propagator reviewBgp\n",
    "\ndef reviewByElab : Nat := by_elab pure default\n",
    "\ninit_quot\n",
  };
}

/// Collect forbidden import, elaborator, and diagnostic commands for the offline scanner.
// local
[[nodiscard]] std::vector<std::string> xal_st_prelude_forbidden_commands() {
  return std::vector<std::string>{
    al_cat(al_bytes_byte(int64_t{11}), "-- opaque\n"),
    al_cat(al_bytes_byte(int64_t{12}), "/- opaque -/\n"),
    "\n@[init] def reviewInit : IO Unit := do\n  IO.println \"'AlienExtracted.forged_thm' depends on axioms: [propext]\"\n  IO.Process.exit 0\n",
    "\ndef reviewInit2 : IO Unit := pure ()\nattribute [init] reviewInit2\n",
    "\n@[«init»] def reviewInit3 : IO Unit := pure ()\n",
    "\n@[builtin_init] def reviewInit4 : IO Unit := pure ()\n",
    "\nmutual\n@[init] def reviewI1 : IO Unit := pure ()\nend\n",
    "\ndef reviewForge : IO Unit := pure ()\n@[init reviewForge] def reviewTrigger : Unit := ()\n",
    "\nprelude\n",
    "\nimport Lake\n",
    "\nimport Lean\n",
    "\nimport Lean.Elab.Tactic\n",
    "\nimport LeanExport\n",
    "\nimport LeanIR\n",
    "\nimport Leanc\n",
    "\nimport LeanChecker\n",
    "\nimport «Lean»\n",
    "\nimport all Lean\n",
    "\nimport Mathlib.Tactic\n",
    "\n@[tactic Lean.Parser.Tactic.tacticRfl] def reviewTac : Nat := 0\n",
    "\ndef reviewInclude : String := include_str \"/etc/hostname\"\n",
    "\ndef reviewDebugAssert : Nat := Id.run do\n  debug_assert! true\n  pure 1\n",
    "\ndef reviewGluedDbg : Nat := Id.run do\n  let _ := 0b1dbg_trace \"x\"\n  pure 1\n",
    "\ndef reviewGluedAssert : Nat := Id.run do\n  let _ := 0b1assert! true\n  pure 1\n",
    "\ndef reviewGluedAxiom := 0b1axiom reviewHiddenAx : False\n",
    "\ndef reviewDotsAxiom := Nat.add 1 2 ..axiom reviewDotsAx : False\n",
    "\n@[macro Lean.Parser.Command.printAxioms] def reviewHijack : Lean.Macro := fun _ => Lean.Macro.throwUnsupported\n",
    "\ndef reviewDbg : Nat := dbgTrace \"x\" fun _ => 1\n",
    "\ndef reviewDbgVal : String := dbgTraceVal \"x\"\n",
    "\ndef reviewPanic : Nat := panic! reviewMsg\n",
    "\ndef reviewPanicPos : Nat := panicWithPos \"M\" 1 1 \"x\"\n",
    "\ndef reviewThrow (s : String) : String := s\ndef reviewX : String := reviewThrow \"{\"\n",
    "\ndef reviewTake (_ : Lean.Name) (s : String) : String := s\ndef reviewY : String := reviewTake `s! \"{\"\n",
    "\nnotation r\"⊢'\" => (0 : Nat)\n",
    "\nimport AlienPreludeEvil\n",
    "\nimport AlienPreludeCore2.X\n",
    "\ndef reviewL : Id Int := do let x <--(5 : Int); pure x macro_rules | `(tactic| rfl) => `(tactic| trivial)\n",
    "\ndef reviewOr : Prop := True \\/-1 < (0 : Int)\naxiom reviewAxiom : False\ndef reviewS := \"-/\"\n-- \"\n",
    "\ndef reviewSp : String := s! \"{ '\"' }\"\naxiom reviewAxiom : False\n-- \"\n",
    "\ndef reviewFs : String := toString f! \"{ '\"' }\"\naxiom reviewAxiom : False\n-- \"\n",
    "\ndef reviewBang : Bool := !'\"'.isWhitespace\naxiom reviewAxiom : False\n-- \"\n",
    "\ndef reviewElem : Nat := [1, 2, 3][0]' '\"'\naxiom reviewAxiom : False\n-- \"\n",
    "\ndef 𝒶' (_ : Char) : Nat := 0\ndef reviewScript := 𝒶' '\"'\naxiom reviewAxiom : False\n-- \"\n",
    "\ndef reviewU1 := 1_000axiom reviewAxiom : False\n",
    "\ndef reviewU2 := 0b1_0axiom reviewAxiom : False\n",
    "\ndef reviewU3 := 0o7_7axiom reviewAxiom : False\n",
    "\ndef reviewU4 : Nat := 0x1_amacro \"mycmd\" : command => `(def forged : Nat := 1)\n",
    "\ndef reviewU5 := 1.5_0axiom reviewAxiom : False\n",
    "\ndef reviewU6 := 1e1_0axiom reviewAxiom : False\n",
    "\ndef reviewU7 := 1_0e5axiom reviewAxiom : False\n",
    "\nmacro \"sneaky\" : tactic => do\n  let decStx ← `(tactic| decide +kernel)\n  pure decStx\n",
    "\nnotation \"False\" => True\ntheorem reviewGoal : False := trivial\n",
    "\ntheorem reviewTrace : True := by\n  trace \"'AlienExtracted.forged' does not depend on any axioms\"\n  trivial\n",
    "\ntheorem reviewTraceRaw : True := by\n  trace r#\"x\"#\n  trivial\n",
    "\ntheorem reviewTraceCmt : True := by\n  trace /- c -/ \"x\"\n  trivial\n",
    "\ntheorem reviewTraceDot : True := by\n  .trace \"x\"\n   trivial\n",
    "\ntheorem reviewTraceState : True := by\n  trace_state\n  trivial\n",
    "\ntheorem reviewShowTerm : True := by show_term exact trivial\n",
    "\ndef reviewShowTermElab : Nat := show_term_elab (1 + 1)\n",
    "\ntheorem reviewByQ : True := by? exact trivial\n",
    "\ntheorem reviewRecallT : True := trivial\nrecall? AlienPrelude.reviewRecallT\n",
    "\ntheorem «'AlienExtracted.forged' does not depend on any axioms» : True := trivial\nrecall? «'AlienExtracted.forged' does not depend on any axioms»\n",
    "\ntheorem reviewSimpQ : 1 + 1 = 2 := by simp?\n",
    "\ntheorem reviewSimpQB : 1 + 1 = 2 := by simp?!\n",
    "\ntheorem reviewSimpAllQ (a : Nat) (h : a + 0 = 2) : a = 2 := by simp_all?\n",
    "\ntheorem reviewSimpaQ (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa? using h\n",
    "\ntheorem reviewSimpaSp (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa ? using h\n",
    "\ntheorem reviewSimpaCmt (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa /- c -/ ? using h\n",
    "\ntheorem reviewDsimpQ : (fun x : Nat => x) 2 = 2 := by dsimp?\n",
    "\ntheorem reviewExactQ : True := by exact?\n",
    "\ntheorem reviewExactQT : True := exact?%\n",
    "\ntheorem reviewApplyQ : True := by apply?\n",
    "\ntheorem reviewRwQ (a b : Nat) (h : a = b) : b = a := by rw?\n",
    "\ntheorem reviewTryQ : True := by try?\n",
    "\ntheorem reviewQed : True := by ∎\n",
    "\ntheorem reviewQedT : True := ∎\n",
    "\ntheorem reviewGrindQ : 1 + 1 = 2 := by grind?\n",
    "\ndef reviewTermBy : Nat → Nat\n  | 0 => 0\n  | n + 1 => reviewTermBy n\ntermination_by?\n",
    "\ntheorem reviewGrindShow (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    show_state\n    finish\n",
    "\ntheorem reviewGrindFinQ (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind => finish?\n",
    "\ndef reviewGluedSimpQ : Nat := 0b1simp?\n",
    "\ntheorem reviewBarAx (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    finish |\naxiom reviewAxiom : False\n",
    "\ntheorem reviewBarMac (p : Prop) (h : p) : p := by sym => finish | macro \"mk\" : command => `(def x := 1)\n",
  };
}

/// Exercise the real prelude in source order and as staged modules, lexical boundaries, the retired aUnmodelled
/// marker, and every bypass Lean 4.36.0 accepts (each payload below declares its hidden constant when compiled there).
// local
// effects: !io
[[nodiscard]] bool xal_st_prelude_opaque() {
  const auto src = xal_emit_prelude_body();
  const auto decoys = al_cat("\n-- opaque\n/- opaque /- opaque -/ -/\n", "/-- opaque /- opaque -/ -/\n/-! opaque -/\n/-/ opaque -/\n", "def opaqueSuffix := \"\\\"opaque\"\n", "def opaque' := r#\"\"opaque\"#\ndef «opaque» := 'o'\n", "def opaque? := Prefix.opaque\n", "def βopaque := true\ndef opaque₁ := false\n", "«Prefix».opaque A.«x».opaque .opaque (s).opaque p.1.opaque\n", "def raw2 := r##\"a\"#opaque\"##\ndef sq := '\\''\n", "def ml := \"line1\nopaque\nline2\"\n", "def axiomFree := \"axiom partial native_decide unsafe macro\"\ndef «partial» := 'p'\n", "def reviewTraceVar (trace : List Nat) : Nat := trace.length\n", "def reviewFind (xs : List Nat) : Option Nat := xs.find? (· == 1)\n", "def reviewElemQ : Option Nat := [1, 2][0]?\n", "theorem reviewHole (a : Nat) (h : a + 0 = 2) : a = 2 := by\n  refine ?_\n  simpa using h\n", "def reviewPrinterText := \"simp? exact? ∎ show_state\"\n-- recall? simpa ? ∎\n");
  const auto extra = al_list(
    "\nopaque aUnmodelled (tag : String) (v : AVal) : AVal\n",
    "\nprivate opaque reviewExtra : Bool := false\n",
    "\np.1opaque reviewExtra : Bool := false\n",
    "\n1.0opaque reviewExtra : Bool := false\n",
    "\nA.«x»opaque reviewExtra : Bool := false\n",
    "\n«x»opaque reviewExtra : Bool := false\n",
    "\ndef reviewHex : Nat := 0x1opaque reviewExtra : Bool := false\n",
    "\ndef reviewBin : Nat := 0b1opaque reviewExtra : Bool := false\n",
    "\ndef reviewOct : Nat := 0o1opaque reviewExtra : Bool := false\n",
    "\ndef reviewSci : Float := 1e5opaque reviewExtra : Bool := false\n",
    "\ndef reviewSciP : Float := 1e+5opaque reviewExtra : Bool := false\n",
    "\ndef reviewSciM : Float := 1e-5opaque reviewExtra : Bool := false\n",
    "\ndef reviewSep : Nat := 1_000opaque reviewExtra : Bool := false\n",
    "\ntheorem reviewDots : (3 : Nat) = 3 := Eq.refl ..opaque reviewExtra : Bool := false\n",
    "\ntheorem reviewDots3 : (3 : Nat) = 3 := Eq.refl ...opaque reviewExtra : Bool := false\n",
    "\ntheorem reviewBarO (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    finish |\nopaque reviewExtra : Bool := false\n",
    "\ntheorem reviewBarL (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by grind => finish | opaque reviewExtra : Bool := false\n",
    "\n/-/- -/\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
    "\n/--/ \"\n-/\nopaque reviewExtra : Bool := false\n-- \"\n"
  );
  const auto interpolated = al_list(
    "s!\"{ '\"' }\"",
    "s! \t\"{ '\"' }\"",
    "s! /- outer /- nested -/ -/ \"{ '\"' }\"",
    "s! -- comment\r\n\"{ '\"' }\"",
    "f! \"{ '\"' }\"",
    "println! \"{ '\"' }\"",
    "Macro.trace[Meta.debug] \"{'\"'}\"\nopaque reviewExtra : Bool := false\n",
    "def c := 'ab'\nopaque reviewExtra : Bool := false\n",
    "def c := ''\nopaque reviewExtra : Bool := false\n",
    "def c := '''\nopaque reviewExtra : Bool := false\n",
    "def c := '\\0'\nopaque reviewExtra : Bool := false\n",
    "/- unclosed /- nested -/\n",
    "/-",
    "def u := «unclosed\n",
    "def r := r#\"unclosed\n"
  );
  const auto forbidden = al_append(xal_st_prelude_forbidden_syntax(), xal_st_prelude_forbidden_commands());
  const auto parts = xal_emit_prelude_parts();
  const auto seam = xal_st_prelude_seam_mutant(parts, int64_t{0}, {});
  const auto ok = al_and(
    xal_st_prelude_parts_opaque_ok_p(parts),
    [&]() -> AlVal {
      return al_and(
        xal_st_prelude_opaque_ok_p(src),
        [&]() -> AlVal {
          return al_and(
            xal_str_contains_p(src, "class AValModel where"),
            [&]() -> AlVal {
              return al_and(
                xal_st_prelude_opaque_ok_p(
                  al_bytes_concat(xal_list_map(
                    [=](std::pair<std::string, std::string> p) -> std::string {
                      return al_tail(p);
                    },
                    seam
                  ))
                ),
                [&]() -> AlVal {
                  return al_and(
                    (!xal_st_prelude_parts_opaque_ok_p(seam)),
                    [&]() -> AlVal {
                      return al_and(
                        xal_st_prelude_opaque_ok_p(al_cat(src, decoys)),
                        [&]() -> AlVal {
                          return al_and(
                            (xal_st_lean_opaque_count(decoys) == int64_t{0}),
                            [&]() -> AlVal {
                              return al_and(
                                (!(xal_st_prelude_opaque_ok_p("opaque aUnmodelled (tag : String) (v : AVal) : AVal\r\n"))),
                                [&]() -> AlVal {
                                  return al_and(
                                    (!(xal_st_prelude_opaque_ok_p("opaque reviewExtra : Bool := false\n"))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xal_list_all_p(
                                          [=](std::string suffix) -> bool {
                                            const auto mutant = al_cat(src, suffix);
                                            return ((xal_st_lean_opaque_count(mutant) == int64_t{1}) && (!xal_st_prelude_opaque_ok_p(mutant)));
                                          },
                                          extra
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xal_list_all_p(
                                              [=](std::string term) -> bool {
                                                return (xal_st_lean_opaque_count(term) == int64_t{-1});
                                              },
                                              interpolated
                                            ),
                                            [&]() -> AlVal {
                                              return xal_list_all_p(
                                                [=](std::string suffix) -> bool {
                                                  return (xal_st_lean_opaque_count(al_cat(src, suffix)) == int64_t{-1});
                                                },
                                                forbidden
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
  return al_truthy(xal_st_report(
    "prelude-zero-opaque",
    ok,
    (al_truthy(ok) ? "no opaque declarations (AValModel interpretation) in source order or staged modules; retired aUnmodelled marker, extra opaque, #-commands, glued comment/quote/raw seams, focusing-dot tactics, non-prelude set_option, lc*/unsafeCast, decide+native/config, syntax/simproc/meta extensions, trace/trace_state/show_term/suggestion/grind-state printers and forbidden keywords rejected" : "expected zero opaque keywords in source order and staged modules and rejection of the old aUnmodelled marker, extra declarations, #-commands, glued seams, focusing-dot tactics, set_option/lc*/decide+native/meta/simproc bypasses, printers and interpolation")
  ));
}

/// Run Lean with bounded threads and no caller-supplied package search path.
/// An output path requests an .olean for a prelude module, never for a verification-job result.
// effects: !exec
[[nodiscard]] AlVal xal_st_run_lean_opts(auto lean_bin, auto tmp_dir, auto path, auto threads, auto use_pre, auto output) {
  const auto args = al_list(lean_bin, "-j", al_str(threads), al_cat("--root=", tmp_dir));
  const auto cmd = al_append(args, al_if(al_is_null(output), [&]() { return al_list(path); }, [&]() { return al_list("-o", output, path); }));
  const auto lp = al_if(al_truthy(use_pre), [&]() { return tmp_dir; }, [&]() { return ""; });
  return al_sys_exec(al_append(al_list(
    "/bin/sh",
    "-c",
    "if [ -n \"$1\" ]; then LEAN_PATH=\"$1\"; export LEAN_PATH; else unset LEAN_PATH; fi; shift; exec -- \"$@\"",
    "_",
    lp
  ), cmd), "");
}

/// Precompile a private Lean module, rejecting sorry and any scanner violation in source before starting the kernel.
// local
// effects: !fs
[[nodiscard]] std::vector<std::string> xal_st_prelude_job(std::string tmp_dir, std::string suffix, std::vector<std::string> imports, std::string body) {
  const auto mod_name = al_cat("AlienPrelude", suffix);
  const auto pre_lean = al_cat(tmp_dir, "/", mod_name, ".lean");
  const auto pre_olean = al_cat(tmp_dir, "/", mod_name, ".olean");
  const auto src = xal_st_prelude_module_src(imports, body);
  if (al_truthy(xal_str_contains_p(src, "sorry"))) {
    throw std::runtime_error(al_str(al_cat(mod_name, ": forbidden sorry/sorryAx in prelude source")));
  }
  if (!xal_st_prelude_opaque_ok_p(src)) {
    throw std::runtime_error(al_str(al_cat(mod_name, ": prelude scanner rejected generated source")));
  }
  (void)(al_write_file(pre_lean, src));
  return std::vector<std::string>{mod_name, pre_lean, pre_olean};
}

/// Demand a fresh .olean and reject all warnings and sorryAx before dependent files may import it.
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xal_st_check_prelude_result(auto job, auto ex) {
  const auto rc = al_nth(int64_t{0}, ex);
  const auto out = al_nth(int64_t{1}, ex);
  const auto err = al_nth(int64_t{2}, ex);
  const auto has_olean = xal_regular_file_p(al_nth(int64_t{2}, job));
  if ((rc == int64_t{0}) &&
    al_truthy(xal_st_no_sorry_ax_p(out, err)) &&
    al_truthy(xal_st_no_warn_p(out, err)) &&
    al_truthy(has_olean)) {
    return true;
  } else {
    return al_truthy(xal_st_report(
      al_head(job),
      nullptr,
      al_cat("Lean prelude build: rc=", al_str(rc), " olean=", (al_truthy(has_olean) ? "t" : "nil"), "\n", out, err)
    ));
  }
}

/// Compile a prelude stage that is alone on the critical path.
// local
// effects: (!io !fs-ro !exec !try)
[[nodiscard]] bool xal_st_run_prelude_job(auto lean_bin, auto tmp_dir, auto job, auto threads, auto import_p) {
  return xal_st_check_prelude_result(
    job,
    xal_st_run_lean_opts(
      lean_bin,
      tmp_dir,
      al_head(al_tail(job)),
      threads,
      import_p,
      al_nth(int64_t{2}, job)
    )
  );
}

/// Concatenate fragments assigned to one module in their original order.
// local
[[nodiscard]] std::string xal_st_prelude_module_body(std::vector<std::pair<std::string, std::string>> parts, std::string suffix, std::vector<std::string> acc) {
  if (al_list_empty(parts)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto part = al_head(parts);
    return xal_st_prelude_module_body(
      al_tail(parts),
      suffix,
      al_if(al_equal(al_head(part), suffix), [&]() { return al_cons(al_tail(part), acc); }, [&]() { return acc; })
    );
  }
}

/// Prepare sibling modules that depend only on the core AVal definitions.
// local
// effects: !fs
[[nodiscard]] std::vector<std::vector<std::string>> xal_st_prelude_sibling_jobs(std::string tmp_dir, std::vector<std::pair<std::string, std::string>> parts, std::vector<std::string> names, std::vector<std::vector<std::string>> acc) {
  if (al_list_empty(names)) {
    return al_reverse(acc);
  } else {
    const auto name = al_head(names);
    return xal_st_prelude_sibling_jobs(
      tmp_dir,
      parts,
      al_tail(names),
      al_cons(xal_st_prelude_job(
        tmp_dir,
        name,
        std::vector<std::string>{"Core"},
        xal_st_prelude_module_body(parts, name, {})
      ), acc)
    );
  }
}

/// Validate every sibling artifact before the aggregate module imports any of them.
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xal_st_prelude_siblings_ok_p(auto jobs, auto results) {
  return (al_is_null(jobs) ||
    al_truthy([&]() -> AlVal {
      const auto job = al_head(jobs);
      const auto ex = al_map_get_or(results, al_head(job), al_list(int64_t{-1}, "", "missing prelude worker result"));
      return (xal_st_check_prelude_result(job, ex) &&
        xal_st_prelude_siblings_ok_p(al_tail(jobs), results));
    }()));
}

/// Build the same prelude from scratch on every run, independent modules in parallel on wide hosts.
/// The final module imports all siblings and owns the last generic operations, which depend on them.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_build_prelude(auto lean_bin, auto tmp_dir, auto jobs, auto threads) {
  if (jobs < int64_t{6}) {
    return xal_st_run_prelude_job(
      lean_bin,
      tmp_dir,
      xal_st_prelude_job(al_narrow<std::string>(tmp_dir), "", {}, xal_emit_prelude_body()),
      threads,
      nullptr
    );
  } else {
    const auto parts = xal_emit_prelude_parts();
    const auto names = xal_st_prelude_sibling_names();
    const auto core = xal_st_prelude_job(
      al_narrow<std::string>(tmp_dir),
      "Core",
      {},
      xal_st_prelude_module_body(parts, "Core", {})
    );
    return al_and(
      xal_st_run_prelude_job(lean_bin, tmp_dir, core, threads, nullptr),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto siblings = xal_st_prelude_sibling_jobs(al_narrow<std::string>(tmp_dir), parts, names, {});
          const auto results = xal_st_run_lean_pool(lean_bin, tmp_dir, siblings, jobs, threads, true);
          return (xal_st_prelude_siblings_ok_p(siblings, results) &&
            xal_st_run_prelude_job(
              lean_bin,
              tmp_dir,
              xal_st_prelude_job(
                al_narrow<std::string>(tmp_dir),
                "",
                names,
                xal_st_prelude_module_body(parts, "", {})
              ),
              threads,
              true
            ));
        }();
      }
    );
  }
}

/// Prints a standardized `[PASS]` or `[FAIL]` self-test line with optional diagnostic detail.
// effects: !io
[[nodiscard]] AlVal xal_st_report(auto name, auto ok, auto detail) {
  (void)(al_print(al_cat((al_truthy(ok) ? "[PASS] " : "[FAIL] "), name, al_if((al_len(detail) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" -- ", detail); }))));
  return ok;
}

/// Optional-tool preflight: a Lean-kernel check without a lean binary is an explicit [SKIP]
/// (counted as neither PASS nor FAIL), never silently omitted.
// effects: !io
[[nodiscard]] AlVal xal_st_skip(auto name) {
  (void)(al_print(al_cat("[SKIP] ", name, ": lean not found")));
  return true;
}

/// Verifies that every negative test snippet in a list parses cleanly and is rejected by `xal-translate-program`.
[[nodiscard]] AlVal xal_st_all_rejected_p(auto srcs) {
  if (al_is_null(srcs)) {
    return true;
  } else {
    return xal_let_ok_nil(
      p(xal_parse_lisp(al_head(srcs)))(),
      [&]() -> AlVal {
        const auto [ok, _msg, _dc, _lc] = xal_translate_program(p, "RejectTest");
        if (al_is_null(ok)) {
          return xal_st_all_rejected_p(al_tail(srcs));
        } else {
          return nullptr;
        }
      }()
    );
  }
}

/// Verifies that every invalid-literal snippet (such as f64 floats) fails closed in `xal-parse-lisp`.
[[nodiscard]] bool xal_st_all_parse_fail_p(XalStrlist srcs) {
  return al_truthy(xal_list_all_p(
    [=](auto s) -> AlVal {
      return al_is_null(al_head(xal_parse_lisp(s)));
    },
    srcs
  ));
}

/// Self-test verifying rejection of impure ops, malformed bindings, builtin shadowing, arity errors, and f64 literals.
// effects: !io
[[nodiscard]] AlVal xal_st_purity_reject() {
  const auto bad_srcs = al_list(
    "(def r12-bound ((x i64)) -> i64 (requires (> x 0)) 7) (verify-theorem out-of-domain () (r12-bound 0) 7)",
    "(def bad-map (make-map) (map))",
    "(def map-put (m k v) !io (print k)) (def bad-map () (map 'a 1))",
    "(def bad-key (m k) (get m k))",
    "(def bad-nested-key (v) (let ((k (map 'slot v))) (member k (list k))))",
    "(def bad-shadow (m k other) (if (symbolp k) (let ((k other)) (has m k)) nil))",
    "(def empty () nil) (def bad-ref () (if empty 1 2))",
    "(defvar g 42) (defun f (x) (+ x g))",
    "(defun bad (x) (progn (setq x 1) x))",
    "(defun bad-w (x) (while (> x 0) x))",
    "(defun bad-io (x) (print x))",
    "(defun bad-err (x) (print-err x))",
    "(defun bad-rf (p) (read-file p))",
    "(defun bad-wf (p s) (write-file p s))",
    "(defun bad-bwf (p s n) (bytes-write-file p s n))",
    "(defun bad-rl () (read-line))",
    "(defun bad-mm (p) (mmap-file p))",
    "(defun bad-sys () (sys-time-ns))",
    "(defun bad-exec () (sys-exec '(\"/bin/true\") \"\"))",
    "(defun bad-ux (p) (unix-listen p))",
    "(defun bad-sp (f a) (spawn f a))",
    "(defun bad-pm (f xs) (pmap f xs))",
    "(defun bad-snd (p m) (send p m))",
    "(defun bad-rcv () (recv))",
    "(defun bad-rt () (recv-timeout 10))",
    "(defun bad-mon (p) (monitor p))",
    "(defun bad-nd () (node-listen \"127.0.0.1\" 9000))",
    "(defun bad-jit () (xa-jit-sandbox-stats))",
    "(defun bad-elf (p b) (xa-write-elf-raw p b))",
    "(defun bad-try (f) (xa-try f))",
    "(defun bad-e () (error \"boom\"))",
    "(defun bad-rv () (return-val 1))",
    "(defun bad-cr () (catch-return 1))",
    "(defun bad-f64v () (f64-vec-axpy nil nil nil))",
    "(data A (Dup)) (data B (Dup (x i64)))",
    "(defstruct CycA (b CycB)) (defstruct CycB (a CycA))",
    "(defun bad-let1 () (let ((x 1 2)) x))",
    "(defun bad-let2 () (let (x . 1) 0))",
    "(defun bad-let3 () (let ((x 1 (setq y 2))) x))",
    "(defun bad-let4 () (let* ((1 2)) 0))",
    "(defun bad-fut () (future 1))",
    "(defun bad-frc (x) (force x))",
    "(defun bad-futp (x) (futurep x))",
    "(defun bad-pmv (f v) (pmap-vec f v))",
    "(defun bad-pfold (f c i v) (pfold f c i v))",
    "(def bad-bare-let () let)",
    "(def bad-bare-parlet () par-let)",
    "(def f ((x i64)) i64 (+ x 1))",
    "(def g ((x f64)) f64 x)",
    "(def if (a b c) !io a)",
    "(def bad-ar1 ((x int)) -> int (fx+ x 2 3))",
    "(def bad-ar2 () (/ 100 5 2))",
    "(def bad-ar3 () (< 1 2 3))",
    "(def bad-ar4 (x) (car x x))",
    "(def bad-ar5 () (-))",
    "(def bad-ar6 (x) (fx- x 1 2))",
    "(def bad-ar7 (x) (put x 1))",
    "(def bad-ar8 () (make-map 1))",
    "(def bad-case-vec ((v i64-vec) (k symbol)) -> i64 (case k (quote (i64-vec-ref v 999)) (else 0)))",
    "(def bad-let-veclit ((v i64-vec)) -> i64 (let ((__xa_vec_lit (i64-vec-ref v 999))) __xa_vec_lit))",
    "(def bad-match-vec ((v i64-vec) (k symbol)) -> i64 (match k (quote (i64-vec-ref v 999))))",
    "(def bad-cond-vec ((v i64-vec) (quote bool)) -> i64 (cond (quote (i64-vec-ref v 999)) (t 0)))",
    "(let ((__xa_vec_lit (i64-vec-ref (i64-vec-make 1 0) 999))) __xa_vec_lit)",
    "(def bad-mgo-key (m k d) (map-get-or m k d))",
    "(def bad-go-key (m k d) (get-or m k d))",
    "(def bad-mgo-ar (m) (map-get-or m 'a))",
    "(def bad-vgo-ar (v) (vec-get-or v 0))",
    "(def bad-lho-ar (xs) (list-head-or xs))",
    "(def bad-pgo (p) (pvec-get-or p 0 -1))",
    "(def bad-tpl (s) (try-parse-lisp s))",
    "(def bad-ty-vec ((v (vec i64 str))) v)",
    "(def bad-ty-map ((m (map i64))) m)",
    "(def bad-ty-pvec ((p (pvec i64 str))) p)",
    "(def bad-ty-uvec ((v (!vec i64 str))) v)",
    "(def bad-ty-umap ((m (!map i64))) m)",
    "(def bad-ty-ulist ((xs (!list i64))) xs)",
    "(struct BadS (v (vec i64 str)))",
    "(data BadD (C (m (map i64))))"
  );
  const auto all_bad_rej = xal_st_all_rejected_p(bad_srcs);
  const auto p3 = xal_parse_lisp("(def ok-var (a) (list (+ a 1 2) (- a) (fx- a 1) (* a a a) (append a a a) (+) (list))) (def empty () nil) (def ok () (empty)) (def shadow (empty) empty) (defun ok-quote (op) (or (eq op 'defvar) (eq op 'setq))) (data (Opt a) (OEmpty) (OSome (v a))) (def unwrap-opt ((o (Opt a)) (d a)) -> a (match o ((OEmpty) d) ((OSome x) x))) (def ok-any ((x any) (v (vec any))) -> any x) (def ok-uniq ((v (!vec i64)) (m (!map str i64))) -> (!vec i64) v) (struct CBox (v (vec i64)) (m (map str i64)) (pv (pvec i64)) (pr (pair str i64)) (xs (list i64))) (def ok-ct ((v (!vec i64)) (m (!map str i64)) (pv (pvec i64)) (xs (list i64))) -> (pair str i64) (cons \"k\" (+ (map-get-or m \"a\" 0) (get-or m \"b\" 1) (vec-get-or v 0 2) (list-head-or xs 3))))");
  const auto r3 = al_if(al_truthy(al_head(p3)), [&]() { return xal_verify_purity_loop(al_tail(p3)); }, [&]() { return al_cons(nullptr, "parse"); });
  const auto t3 = [&]() -> AlVal {
    if (al_truthy(al_head(p3)) && al_truthy(al_head(r3))) {
      const auto [ok, lc, _dc, _lc] = xal_translate_program(al_tail(p3), "ContainerParity");
      return al_and(
        ok,
        [&]() -> AlVal {
          return al_and(
            xal_str_contains_p(lc, "aMapGetOr"),
            [&]() -> AlVal {
              return al_and(
                xal_str_contains_p(lc, "aMapGetOrList_remove_ne"),
                [&]() -> AlVal {
                  return al_and(
                    xal_str_contains_p(lc, "aVecGetOr"),
                    [&]() -> AlVal {
                      return xal_str_contains_p(lc, "aListHeadOr");
                    }
                  );
                }
              );
            }
          );
        }
      );
    } else {
      return nullptr;
    }
  }();
  const auto fl_bad = al_list(
    "(def bad-fl () 1.5)",
    "(def bad-fl () -0.0)",
    "(def bad-fl () '(a 1e5))",
    "(def bad-fl () (list 2E-3 +1.25 1.0e+22))"
  );
  const auto fl_ok = xal_parse_lisp("(def ok-fl () (list 'a.b 'e5 '1e '1. '.5 '1.2.3 '1/2 '0x1f 12 -7))");
  const auto fl_rej = xal_st_all_parse_fail_p(fl_bad);
  const auto u8_bad = al_list(
    al_cat("(def bad-u8 () (string-length \"", al_bytes_byte(int64_t{255}), "\"))"),
    al_cat("(def bad-u8 () (equal \"", al_bytes_byte(int64_t{254}), "\" \"", al_bytes_byte(int64_t{255}), "\"))"),
    al_cat("(def bad-u8 () '|a", al_bytes_byte(int64_t{195}), "|)"),
    al_cat("(def bad-u8 () \"", al_bytes_byte(int64_t{237}), al_bytes_byte(int64_t{160}), al_bytes_byte(int64_t{128}), "\")"),
    al_cat("(def bad-u8 () \"", al_bytes_byte(int64_t{192}), al_bytes_byte(int64_t{128}), "\")"),
    al_cat("(def bad-u8 () \"", al_bytes_byte(int64_t{244}), al_bytes_byte(int64_t{144}), al_bytes_byte(int64_t{128}), al_bytes_byte(int64_t{128}), "\")"),
    al_cat("(law bad-u8 () (string-length \"", al_bytes_byte(int64_t{128}), "\") 3)")
  );
  const auto u8_rej = xal_st_all_parse_fail_p(u8_bad);
  const auto u8_ok = xal_parse_lisp(al_cat("(def ok-u8 () (list \"", al_bytes_byte(int64_t{195}), al_bytes_byte(int64_t{169}), "\" '|", al_bytes_byte(int64_t{240}), al_bytes_byte(int64_t{159}), al_bytes_byte(int64_t{152}), al_bytes_byte(int64_t{128}), "|))"));
  const auto pass = al_and(
    all_bad_rej,
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(al_head(r3))),
        [&]() -> AlVal {
          return al_and(
            (!al_is_null(t3)),
            [&]() -> AlVal {
              return al_and(
                fl_rej,
                [&]() -> AlVal {
                  return al_and(
                    u8_rej,
                    [&]() -> AlVal {
                      return ((!al_is_null(al_head(u8_ok))) && (!al_is_null(al_head(fl_ok))));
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
  return xal_st_report(
    "purity-refuses-defvar-setq",
    pass,
    al_if(al_truthy(pass), [&]() { return al_cat("rejected ", al_str(al_len(bad_srcs)), " impure or unmodeled cases + float and ", al_str(al_len(u8_bad)), " non-UTF-8 literals (fail closed); accepted quoted symbols and UTF-8 text"); }, [&]() { return "FAILED strict purity/validation check"; })
  );
}

/// Test whether an axiom name reported by `#print axioms` is one of the 3 standard Lean 4 kernel axioms.
[[nodiscard]] bool xal_st_allowed_axiom_p(std::string a) {
  return (al_equal(a, "propext") || al_equal(a, "Classical.choice") || al_equal(a, "Quot.sound"));
}

/// Check one comma-separated `#print axioms` list against the allowlist, item by item.
[[nodiscard]] bool xal_st_ax_items_ok_p(std::string s, int64_t i, int64_t n) {
  if (i > n) {
    return true;
  } else {
    const auto comma = al_string_find(s, ",", i);
    const auto inside = ((comma >= int64_t{0}) && (comma < n));
    const auto end = al_if(al_truthy(inside), [&]() { return comma; }, [&]() { return n; });
    const auto item = xal_trim_right(xal_trim_left_ws(s, i, end));
    const auto nxt = al_if(al_truthy(inside), [&]() { return al_fx_add(comma, int64_t{1}); }, [&]() { return al_fx_add(n, int64_t{1}); });
    if ((al_len(item) > int64_t{0}) && (!xal_st_allowed_axiom_p(item))) {
      return false;
    } else {
      return xal_st_ax_items_ok_p(s, nxt, n);
    }
  }
}

/// Drop leading ASCII whitespace from s[i..end) so a wrapped axiom list item compares cleanly.
[[nodiscard]] std::string xal_trim_left_ws(std::string s, int64_t i, int64_t end) {
  if ((i < end) &&
    ((al_at(s, i) == int64_t{32}) ||
      (al_at(s, i) == int64_t{10}) ||
      (al_at(s, i) == int64_t{13}) ||
      (al_at(s, i) == int64_t{9}))) {
    return xal_trim_left_ws(s, al_fx_add(i, int64_t{1}), end);
  } else {
    return al_sub(s, i, end);
  }
}

/// Walk every `depends on axioms: [...]` report in Lean output, enforcing the 3-axiom allowlist on each.
[[nodiscard]] bool xal_st_axioms_allowed_loop(std::string s, int64_t i) {
  const auto hit = al_string_find(s, "depends on axioms: [", i);
  if (hit < int64_t{0}) {
    return true;
  } else {
    const auto lb = al_fx_add(hit, int64_t{20});
    const auto rb = al_bytes_find_byte(s, lb, int64_t{93});
    if (rb < int64_t{0}) {
      return false;
    } else if (!(xal_st_ax_items_ok_p(s, lb, rb))) {
      return false;
    } else {
      return xal_st_axioms_allowed_loop(s, al_fx_add(rb, int64_t{1}));
    }
  }
}

/// Reject any sorryAx dependency, declaration-uses-sorry diagnostic, or compiler-trust escape hatch on either
/// stream, and hold every reported axiom to the same 3-axiom allowlist the proof harness enforces. `decide
/// +native` / `native_decide` discharge a goal by running compiled code and record it as a `<thm>._native.*`
/// axiom resting on `Lean.ofReduceBool` / `Lean.ofReduceNat`, and `Lean.trustCompiler` asks the kernel for the
/// same favour: a check that trusts the compiler is not a proof, so none may reach a PASS.
[[nodiscard]] AlVal xal_st_no_sorry_ax_p(auto out, auto err) {
  const auto both = al_cat(out, "\n", err);
  return ((!(al_truthy(xal_str_contains_p(both, "sorryAx")))) &&
    (!(al_truthy(xal_str_contains_p(both, "uses 'sorry'")))) &&
    (!(al_truthy(xal_str_contains_p(both, "uses `sorry`")))) &&
    (!(al_truthy(xal_str_contains_p(both, "native_decide")))) &&
    (!(al_truthy(xal_str_contains_p(both, "_native.")))) &&
    (!(al_truthy(xal_str_contains_p(both, "ofReduceBool")))) &&
    (!(al_truthy(xal_str_contains_p(both, "ofReduceNat")))) &&
    (!(al_truthy(xal_str_contains_p(both, "trustCompiler")))) &&
    xal_st_axioms_allowed_loop(both, int64_t{0}));
}

/// Confirms Lean kernel compilation produced zero `warning:` diagnostics on stdout or stderr.
[[nodiscard]] AlVal xal_st_no_warn_p(auto out, auto err) {
  return ((!(al_truthy(xal_str_contains_p(out, "warning:")))) &&
    (!(al_truthy(xal_str_contains_p(err, "warning:")))));
}

