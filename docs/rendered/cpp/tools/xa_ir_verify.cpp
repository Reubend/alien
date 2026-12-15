// [Alien pure view (cpp) | 40 fns, 0 structs | 18 effectful]
// effects: sys-exec=1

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
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_parse_lisp(const std::string&) { return {}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] XaiStrList xav_ct_split_specs(std::string s);
[[nodiscard]] XaiStrList xav_ct_segs(std::string s, int64_t i, int64_t start, int64_t depth, XaiStrList acc);
[[nodiscard]] XaiStrList xav_ct_merge_segs(XaiStrList segs, XaiStrList acc);
[[nodiscard]] int64_t xav_ct_tok_end(std::string s, int64_t i);

/// The --self-test usage line, counted from the live suites so it cannot drift: AIR/M4b targets, -O2 AIR targets,
/// the AIR regress jobs (each xav-air-reg3-tags source air/m4b/-O2, plus reg_gql and reg_tailfall air/m4b), AIR
/// negatives (including the 2 extra trailing-form and handler-omit checks), gcd units and stub-hoist pass units.
[[nodiscard]] std::string xav_self_test_usage() {
  return al_cat("  --self-test         Run AIR/MIR (", al_str(xav_list_len(xav_air_self_test_targets())), "x2+", al_str(xav_list_len(xav_air_o2_self_test_targets())), "xO2 + ", al_str(al_fx_add(al_fx_mul(int64_t{3}, xav_list_len(xav_air_reg3_tags())), int64_t{4})), " regress + ", al_str(al_fx_add(xav_list_len(xav_air_negative_tests()), int64_t{2})), " neg), ", al_str(xav_list_len(xav_gcd_unit_cases())), " gcd + ", al_str(xav_list_len(xav_sh_unit_cases())), " stub-hoist + ", al_str(xav_list_len(xcl_unit_cases())), " ct-leaf units & encoder cross-check");
}

/// Print CLI usage and option descriptions for alien-ir-verify.
// effects: !io
[[nodiscard]] AlVal xav_print_help() {
  (void)(al_print("Alien Pure Native AIR/MIR CFG Verifier & 0..179 (177-Opcode) Encoder Cross-Checker"));
  (void)(al_print(""));
  (void)(al_print("Usage: alien-ir-verify [options]"));
  (void)(al_print("  --file <aln>        Dump & verify AIR-H/AIR-L CFG/SSA/P1 and x86-64/AArch64 MIR at -O1 and -O2"));
  (void)(al_print("  --lib-dir <dir>     Library modules of a --file importing modules it does not define (flattened by the"));
  (void)(al_print("                      sibling alien CLI, modules beside the file first; default: the lib/ beside this tool)"));
  (void)(al_print("  --arch <arch>       Target architecture for --file / --air-file: x86-64 (default) or aarch64"));
  (void)(al_print("  --target <triple>   Target triple: hosted (x86_64-linux, x86-64-linux, aarch64-linux) or freestanding"));
  (void)(al_print("                      (x86-64-none, x86_64-none, x86_64-unknown-none, x86-64-unknown-none, x86_64-none-elf,"));
  (void)(al_print("                       aarch64-none, arm64-none, aarch64-unknown-none, aarch64-none-elf)"));
  (void)(al_print("  --air-file <dump>   Directly verify a dumped AIR, x86-64 MIR, or AArch64 MIR S-expression file"));
  (void)(al_print("  --verify-elf-mir <elf>  Bind a closed packed x86-64 ELF to --air-file <mir> under strict MIR policy"));
  (void)(al_print("  --strict-unpriv     Enforce Tier B capability-free MIR policy (reject FFI, JIT, I/O, and effectful closures)"));
  (void)(al_print("  --allow-priv-isa    With --strict-unpriv: permit only the narrow Typed Alien-S l.isa MIR lowering matrix"));
  (void)(al_print("  --check-encoder     Run exhaustive opcode size + ELF64 vs GAS cross-check"));
  (void)(al_print("  --ct-check <fn>:<i,j,...>"));
  (void)(al_print("                      Two-level constant-time taint check of <fn> with secret parameters i,j,... over"));
  (void)(al_print("                      AIR-L (Level A) and post-RA x86-64 or AArch64 (--arch aarch64) MIR (Level B) of --file"));
  (void)(al_print("                      (-O1 and -O2) or --air-file (an xa-air-a64-mir-dump selects the AArch64 model)"));
  (void)(al_print("                      Repeatable; one value may also list several specs (a:0s,1s,b:0x). Each report shows"));
  (void)(al_print("                      ISA, -O level, function, secret parameters and, per violation, its class and a fix hint;"));
  (void)(al_print("                      the exit code is nonzero on any violation, so one line can gate CI"));
  (void)(al_print("  --ct-check-all      With --file: check every def whose ;; docblock has a ';; ct-check: <i,j,...>' line"));
  (void)(al_print("                      (a ';; ct-declassify' docblock line declassifies that def)"));
  (void)(al_print("  --ct-declassify <fn> Allow secret branches in <fn> that only select its returned value (repeatable)"));
  (void)(al_print("  --ct-level <a|b|both> Restrict --ct-check to one level (default: both)"));
  (void)(al_print("  --ct-leaf <elf>     Decode and audit the machine code of every hand-emitted crypto leaf symbol of a -g"));
  (void)(al_print("                      x86-64 or AArch64 ELF: allowlisted opcodes, no secret branches or addresses, wiped"));
  (void)(al_print("                      vector registers and stack frame at every ret"));
  (void)(al_print("  --ct-leaf-hex <hex> Audit a raw instruction stream for --arch (default x86-64)"));
  (void)(al_print("  --leaf <sym>        With --ct-leaf: audit exactly these symbols (repeatable, each must exist); with"));
  (void)(al_print("                      --ct-leaf-hex: use the policy of this known leaf"));
  (void)(al_print(xav_self_test_usage()));
  (void)(al_print("  --selftest          Alias for --self-test"));
  (void)(al_print("  --jobs <N>          Parallel worker threads for --self-test (1..16, default: 8)"));
  (void)(al_print("  --compiler <path>   Compiler binary (default: next to this executable)"));
  (void)(al_print("  --legacy-dump       Accept historical -v1 MIR dump roots (reserved; no gate passes it)"));
  (void)(al_print("  --strict-binding    Reject an AArch64 csp-v1 AIR binding the post-emission passes left inconsistent"));
  (void)(al_print("  --image <exe>       Verify linked x86-64 ELF against --air-file <dump> (rt-air-v1) or inspect layout with --x64-edge-table"));
  (void)(al_print("  --x64-edge-table    Print the x86-64 lowering edge table and check that every row is well formed"));
  (void)(al_print("  --verbose, -v       Print per-target verification details"));
  (void)(al_print("  --help, -h          Show this help message"));
  return int64_t{0};
}

/// Default helper binaries are siblings of this executable (kernel view via /proc, symlinks
/// resolved), never CWD-relative: running a tool inside an untrusted checkout must not
/// execute that checkout's build/ binaries.  Explicit --flag <path> overrides still win.
/// Find the index of the final '/' separator in a path string, or -1 if none.
[[nodiscard]] int64_t xav_last_slash(std::string s, int64_t i) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{47}) {
    return i;
  } else {
    return xav_last_slash(s, al_fx_sub(i, int64_t{1}));
  }
}

/// Resolve the directory containing the running verifier binary via /proc/$PPID/exe.
// effects: !exec
[[nodiscard]] AlVal xav_self_dir() {
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", "/bin/readlink -f \"/proc/$PPID/exe\" 2>/dev/null"), "");
  const auto raw = al_nth(int64_t{1}, ex);
  const auto n0 = al_len(raw);
  const auto out = al_if(((n0 > int64_t{0}) && (al_at(raw, al_fx_sub(n0, int64_t{1})) == int64_t{10})), [&]() { return al_sub(raw, int64_t{0}, al_fx_sub(n0, int64_t{1})); }, [&]() { return raw; });
  const auto n = al_len(out);
  if ((al_nth(int64_t{0}, ex) == int64_t{0}) &&
    (n > int64_t{1}) &&
    (al_at_c<0>(out) == int64_t{47})) {
    const auto i = xav_last_slash(out, al_fx_sub(n, int64_t{1}));
    if (i > int64_t{0}) {
      return al_sub(out, int64_t{0}, i);
    } else {
      return "/";
    }
  } else {
    return nullptr;
  }
}

/// Build a sibling binary path under the verifier's own install directory.
[[nodiscard]] std::string xav_default_path(auto dir, std::string name) {
  if (al_is_null(dir)) {
    return "";
  } else if (al_equal(dir, "/")) {
    return al_cat("/", name);
  } else {
    return al_cat(dir, "/", name);
  }
}

/// Populate the default sibling alien-compiler path when --compiler was not supplied.
// effects: !exec
[[nodiscard]] XaiCfgMap xav_fill_defaults(XaiCfgMap cfg) {
  if (al_is_null(al_get(cfg, "compiler"))) {
    return al_put(cfg, "compiler", xav_default_path(xav_self_dir(), "alien-compiler"));
  } else {
    return cfg;
  }
}

/// Construct the default CLI configuration map before argument parsing.
[[nodiscard]] XaiCfgMap xav_default_cfg() {
  const auto m = AlMap{};
  const auto m_2 = al_put(m, "file", nullptr);
  const auto m_3 = al_put(m_2, "lib-dir", nullptr);
  const auto m_4 = al_put(m_3, "air-file", nullptr);
  const auto m_5 = al_put(m_4, "elf-mir", nullptr);
  const auto m_6 = al_put(m_5, "check-encoder", nullptr);
  const auto m_7 = al_put(m_6, "self-test", nullptr);
  const auto m_8 = al_put(m_7, "compiler", nullptr);
  const auto m_9 = al_put(m_8, "jobs", int64_t{8});
  const auto m_10 = al_put(m_9, "verbose", nullptr);
  const auto m_11 = al_put(m_10, "strict-unpriv", nullptr);
  const auto m_12 = al_put(m_11, "allow-priv-isa", nullptr);
  const auto m_13 = al_put(m_12, "arch", "x86-64");
  const auto m_14 = al_put(m_13, "arch-explicit", nullptr);
  const auto m_15 = al_put(m_14, "arch-val", nullptr);
  const auto m_16 = al_put(m_15, "target-val", nullptr);
  const auto m_17 = al_put(m_16, "target-arch", nullptr);
  const auto m_18 = al_put(m_17, "fs-target", nullptr);
  const auto m_19 = al_put(m_18, "help", nullptr);
  const auto m_20 = al_put(m_19, "ct-specs", nullptr);
  const auto m_21 = al_put(m_20, "ct-declass", nullptr);
  const auto m_22 = al_put(m_21, "ct-level", "both");
  const auto m_23 = al_put(m_22, "ct-leaf", nullptr);
  const auto m_24 = al_put(m_23, "ct-leaf-hex", nullptr);
  const auto m_25 = al_put(m_24, "leaves", nullptr);
  return m_25;
}

/// Parse a strictly positive decimal integer string for --jobs (capped at 16 to avoid 61-bit wraparound), returning nil on non-digits or overflow.
[[nodiscard]] AlVal xav_parse_pos_int_loop(std::string s, int64_t i, int64_t n, int64_t acc) {
  if (acc > int64_t{16}) {
    return nullptr;
  } else if (i >= n) {
    return acc;
  } else {
    const auto c = al_at(s, i);
    if ((c >= int64_t{48}) && (c <= int64_t{57})) {
      return xav_parse_pos_int_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(al_fx_mul(acc, int64_t{10}), al_fx_sub(c, int64_t{48}))
      );
    } else {
      return nullptr;
    }
  }
}

/// Map a supported hosted or freestanding `--target` triple string to `(arch . fs-target-p)`, or nil when unknown.
[[nodiscard]] std::optional<std::pair<std::string, bool>> xav_parse_target_triple(std::string s) {
  if (al_equal(s, "x86_64-linux") || al_equal(s, "x86-64-linux")) {
    return al_cons("x86-64", nullptr);
  } else if (al_equal(s, "aarch64-linux")) {
    return al_cons("aarch64", nullptr);
  } else if (al_equal(s, "x86-64-none") ||
    al_equal(s, "x86_64-none") ||
    al_equal(s, "x86_64-unknown-none") ||
    al_equal(s, "x86-64-unknown-none") ||
    al_equal(s, "x86_64-none-elf")) {
    return al_cons("x86-64", true);
  } else if (al_equal(s, "aarch64-none") ||
    al_equal(s, "arm64-none") ||
    al_equal(s, "aarch64-unknown-none") ||
    al_equal(s, "aarch64-none-elf")) {
    return al_cons("aarch64", true);
  } else {
    return std::nullopt;
  }
}

/// Parse CLI flags and option values into the configuration map, rejecting unknown or incomplete flags.
[[nodiscard]] std::pair<bool, AlVal> xav_parse_args_loop(XaiStrList args, XaiCfgMap cfg) {
  if (al_is_null(args)) {
    if (al_truthy(al_get(cfg, "help"))) {
      return std::pair<bool, AlVal>{true, cfg};
    } else if (al_truthy(al_get(cfg, "allow-priv-isa")) && (!(al_truthy(al_get(cfg, "strict-unpriv"))))) {
      return std::pair<bool, AlVal>{nullptr, "--allow-priv-isa requires --strict-unpriv"};
    } else if (al_truthy(al_get(cfg, "allow-priv-isa")) && (!(al_truthy(al_get(cfg, "fs-target"))))) {
      return std::pair<bool, AlVal>{nullptr, "--allow-priv-isa requires a freestanding *-none --target (x86-64-none or aarch64-none)"};
    } else if (al_truthy(al_get(cfg, "fs-target")) && (!(al_truthy(al_get(cfg, "strict-unpriv"))))) {
      return std::pair<bool, AlVal>{nullptr, al_cat("freestanding --target ", al_str(al_get(cfg, "target-val")), " requires --strict-unpriv")};
    } else {
      return std::pair<bool, AlVal>{true, cfg};
    }
  } else {
    const auto a = al_head(args);
    const auto rem = al_tail(args);
    if (al_equal(a, "--help") || al_equal(a, "-h")) {
      return xav_parse_args_loop(rem, al_put(cfg, "help", true));
    } else if (al_equal(a, "--verbose")) {
      return xav_parse_args_loop(rem, al_put(cfg, "verbose", true));
    } else if (al_equal(a, "-v")) {
      return xav_parse_args_loop(rem, al_put(cfg, "verbose", true));
    } else if (al_equal(a, "--strict-unpriv")) {
      return xav_parse_args_loop(rem, al_put(cfg, "strict-unpriv", true));
    } else if (al_equal(a, "--allow-priv-isa")) {
      return xav_parse_args_loop(rem, al_put(cfg, "allow-priv-isa", true));
    } else if (al_equal(a, "--arch")) {
      if (al_is_null(rem) ||
        (!(al_equal(al_head(rem), "x86-64") || al_equal(al_head(rem), "aarch64")))) {
        return std::pair<bool, AlVal>{nullptr, "invalid --arch value (expected x86-64 or aarch64)"};
      } else {
        const auto av = al_head(rem);
        const auto tv = al_get(cfg, "target-val");
        if (!(al_is_null(al_get(cfg, "arch-val")))) {
          return std::pair<bool, AlVal>{nullptr, "duplicate --arch flag"};
        } else if ((!al_is_null(tv)) && (!(al_equal(av, al_get(cfg, "target-arch"))))) {
          return std::pair<bool, AlVal>{nullptr, al_cat("--arch ", av, " conflicts with --target ", tv)};
        } else if ((!al_is_null(tv)) && al_truthy(al_get(cfg, "fs-target"))) {
          return std::pair<bool, AlVal>{nullptr, al_cat("--arch cannot override freestanding --target ", tv)};
        } else {
          return xav_parse_args_loop(
            al_tail(rem),
            al_put(al_put(al_put(cfg, "arch", av), "arch-explicit", true), "arch-val", av)
          );
        }
      }
    } else if (al_equal(a, "--target")) {
      const auto tp = al_if(al_is_pair(rem), [&]() { return xav_parse_target_triple(al_head(rem)); }, [&]() { return nullptr; });
      if (al_is_null(tp)) {
        return std::pair<bool, AlVal>{nullptr, "invalid --target value (expected x86_64-linux, x86-64-linux, aarch64-linux, x86-64-none, or aarch64-none)"};
      } else {
        const auto tv = al_head(rem);
        const auto av = al_get(cfg, "arch-val");
        if (!(al_is_null(al_get(cfg, "target-val")))) {
          return std::pair<bool, AlVal>{nullptr, "duplicate --target flag"};
        } else if ((!al_is_null(av)) && (!(al_equal(al_head(tp), av)))) {
          return std::pair<bool, AlVal>{nullptr, al_cat("--target ", tv, " conflicts with --arch ", av)};
        } else if ((!al_is_null(av)) && al_truthy(al_tail(tp))) {
          return std::pair<bool, AlVal>{nullptr, al_cat("--arch cannot be combined with freestanding --target ", tv)};
        } else {
          return xav_parse_args_loop(
            al_tail(rem),
            al_put(al_put(al_put(al_put(al_put(cfg, "arch", al_head(tp)), "arch-explicit", true), "fs-target", al_tail(tp)), "target-val", tv), "target-arch", al_head(tp))
          );
        }
      }
    } else if (al_equal(a, "--check-encoder")) {
      return xav_parse_args_loop(rem, al_put(cfg, "check-encoder", true));
    } else if (al_equal(a, "--self-test") || al_equal(a, "--selftest")) {
      return xav_parse_args_loop(rem, al_put(cfg, "self-test", true));
    } else if (al_equal(a, "--jobs")) {
      if (al_is_null(rem)) {
        return std::pair<bool, AlVal>{nullptr, "missing value for --jobs"};
      } else {
        const auto sv = al_head(rem);
        const auto jv = al_if((al_len(sv) == int64_t{0}), [&]() { return nullptr; }, [&]() { return xav_parse_pos_int_loop(sv, int64_t{0}, al_len(sv), int64_t{0}); });
        if (al_is_null(jv) || (jv < int64_t{1}) || (jv > int64_t{16})) {
          return std::pair<bool, AlVal>{nullptr, al_cat("invalid --jobs value (expected 1..16): ", sv)};
        } else {
          return xav_parse_args_loop(al_tail(rem), al_put(cfg, "jobs", jv));
        }
      }
    } else if (al_equal(a, "--file")) {
      if (al_is_null(rem)) {
        return std::pair<bool, AlVal>{nullptr, "missing value for --file"};
      } else {
        return xav_parse_args_loop(al_tail(rem), al_put(cfg, "file", al_head(rem)));
      }
    } else if (al_equal(a, "--lib-dir")) {
      if (al_is_null(rem)) {
        return std::pair<bool, AlVal>{nullptr, "missing value for --lib-dir"};
      } else {
        return xav_parse_args_loop(al_tail(rem), al_put(cfg, "lib-dir", al_head(rem)));
      }
    } else if (al_equal(a, "--air-file")) {
      if (al_is_null(rem) || al_truthy(al_get(cfg, "air-file"))) {
        return std::pair<bool, AlVal>{nullptr, "expected one --air-file <dump>"};
      } else {
        return xav_parse_args_loop(al_tail(rem), al_put(cfg, "air-file", al_head(rem)));
      }
    } else if (al_equal(a, "--verify-elf-mir")) {
      if (al_is_null(rem) || al_truthy(al_get(cfg, "elf-mir"))) {
        return std::pair<bool, AlVal>{nullptr, "expected one --verify-elf-mir <elf>"};
      } else {
        return xav_parse_args_loop(al_tail(rem), al_put(cfg, "elf-mir", al_head(rem)));
      }
    } else if (al_equal(a, "--ct-check")) {
      if (al_is_null(rem)) {
        return std::pair<bool, AlVal>{nullptr, "missing value for --ct-check"};
      } else {
        return xav_parse_args_loop(
          al_tail(rem),
          al_put(cfg, "ct-specs", xav_append_fast(al_get(cfg, "ct-specs"), xav_ct_split_specs(al_head(rem))))
        );
      }
    } else if (al_equal(a, "--ct-check-all")) {
      return xav_parse_args_loop(rem, al_put(cfg, "ct-all", true));
    } else if (al_equal(a, "--ct-declassify")) {
      if (al_is_null(rem)) {
        return std::pair<bool, AlVal>{nullptr, "missing value for --ct-declassify"};
      } else {
        return xav_parse_args_loop(
          al_tail(rem),
          al_put(cfg, "ct-declass", al_cons(al_head(rem), al_get(cfg, "ct-declass")))
        );
      }
    } else if (al_equal(a, "--ct-level")) {
      if (al_is_null(rem) ||
        (!(al_equal(al_head(rem), "a") ||
          al_equal(al_head(rem), "b") ||
          al_equal(al_head(rem), "both")))) {
        return std::pair<bool, AlVal>{nullptr, "invalid --ct-level value (expected a, b or both)"};
      } else {
        return xav_parse_args_loop(al_tail(rem), al_put(cfg, "ct-level", al_head(rem)));
      }
    } else if (al_equal(a, "--ct-leaf")) {
      if (al_is_null(rem)) {
        return std::pair<bool, AlVal>{nullptr, "missing value for --ct-leaf"};
      } else {
        return xav_parse_args_loop(al_tail(rem), al_put(cfg, "ct-leaf", al_head(rem)));
      }
    } else if (al_equal(a, "--ct-leaf-hex")) {
      if (al_is_null(rem)) {
        return std::pair<bool, AlVal>{nullptr, "missing value for --ct-leaf-hex"};
      } else {
        return xav_parse_args_loop(al_tail(rem), al_put(cfg, "ct-leaf-hex", al_head(rem)));
      }
    } else if (al_equal(a, "--leaf")) {
      if (al_is_null(rem)) {
        return std::pair<bool, AlVal>{nullptr, "missing value for --leaf"};
      } else {
        return xav_parse_args_loop(
          al_tail(rem),
          al_put(cfg, "leaves", xav_append_fast(al_get(cfg, "leaves"), al_list(al_head(rem))))
        );
      }
    } else if (al_equal(a, "--compiler")) {
      if (al_is_null(rem)) {
        return std::pair<bool, AlVal>{nullptr, "missing value for --compiler"};
      } else {
        return xav_parse_args_loop(al_tail(rem), al_put(cfg, "compiler", al_head(rem)));
      }
    } else if (al_equal(a, "--legacy-dump")) {
      return xav_parse_args_loop(rem, al_put(cfg, "legacy-dump", true));
    } else if (al_equal(a, "--strict-binding")) {
      return xav_parse_args_loop(rem, al_put(cfg, "strict-binding", true));
    } else if (al_equal(a, "--image")) {
      if (al_is_null(rem) || al_truthy(al_get(cfg, "image"))) {
        return std::pair<bool, AlVal>{nullptr, "expected one --image <exe>"};
      } else {
        return xav_parse_args_loop(al_tail(rem), al_put(cfg, "image", al_head(rem)));
      }
    } else if (al_equal(a, "--x64-edge-table")) {
      return xav_parse_args_loop(rem, al_put(cfg, "x64-edge-table", true));
    } else {
      return std::pair<bool, AlVal>{nullptr, al_cat("unknown argument: ", a)};
    }
  }
}

/// Clean up the scratch directory, print timed PASS/FAIL summary, and return exit code 0 or 1.
// effects: (!io !fs-ro !exec)
[[nodiscard]] int64_t xav_finish(auto td, auto t0, bool ok_p, std::string msg) {
  [[maybe_unused]] const auto _rm = xav_rm_rf(td);
  const auto ms = xav_ms_since(t0);
  if (ok_p) {
    (void)(al_print(al_cat("IR-VERIFY PASS (", al_str(ms), " ms): ", msg)));
    return int64_t{0};
  } else {
    (void)(xav_write_stderr(al_cat("IR-VERIFY FAIL (", al_str(ms), " ms): ", msg, "\n")));
    return int64_t{1};
  }
}

/// Lowercase name of the symbol `x`, or nil.
[[nodiscard]] std::optional<std::string> xav_sym_name(auto x) {
  if (al_is_sym(x)) {
    return al_string_downcase(al_str(x));
  } else {
    return std::nullopt;
  }
}

/// Explicit-stack collector for module names defined and imported across nested `(module ...)` forms.
// local
[[nodiscard]] std::pair<std::unordered_map<std::string, bool>, std::vector<AlVal>> xav_mod_names_stk(auto fs, auto stk, std::unordered_map<std::string, bool> dm, std::vector<AlVal> im) {
  if (!al_is_pair(fs)) {
    if (al_is_null(stk)) {
      return std::pair<std::unordered_map<std::string, bool>, std::vector<AlVal>>{dm, im};
    } else {
      return xav_mod_names_stk(al_head(stk), al_tail(stk), dm, im);
    }
  } else {
    const auto f = al_head(fs);
    const auto rem = al_tail(fs);
    const auto h = al_if(al_is_pair(f), [&]() { return xav_sym_name(al_head(f)); }, [&]() { return nullptr; });
    const auto nm = al_if((al_is_str(h) && al_is_pair(al_tail(f))), [&]() { return xav_sym_name(al_nth(int64_t{1}, f)); }, [&]() { return nullptr; });
    if (al_equal(h, "import") && al_is_str(nm)) {
      return xav_mod_names_stk(rem, stk, dm, al_cons(nm, im));
    } else if (al_equal(h, "module") && al_is_str(nm)) {
      return xav_mod_names_stk(
        al_tail(al_tail(f)),
        al_if(al_is_pair(rem), [&]() { return al_cons(rem, stk); }, [&]() { return stk; }),
        al_put(dm, nm, true),
        im
      );
    } else {
      return xav_mod_names_stk(rem, stk, dm, im);
    }
  }
}

/// Module names the forms `fs` define and import, as (defined-set . imported-list).
[[nodiscard]] std::pair<std::unordered_map<std::string, bool>, std::vector<AlVal>> xav_mod_names(auto fs, std::unordered_map<std::string, bool> dm, std::vector<AlVal> im) {
  return xav_mod_names_stk(fs, nullptr, dm, im);
}

/// True when some name of `im` is missing from defined-module set `dm`.
[[nodiscard]] bool xav_names_missing_p(auto im, std::unordered_map<std::string, bool> dm) {
  if (al_is_null(im)) {
    return false;
  } else if (al_has(dm, al_head(im))) {
    return xav_names_missing_p(al_tail(im), dm);
  } else {
    return true;
  }
}

/// True when the source file `lp` reads and parses and imports a module that it does not define itself (modules
/// defined in the same file are resolved by the compiler, so such a file is verified as is).
// effects: (!fs-ro !try)
[[nodiscard]] bool xav_file_imports_p(std::string lp) {
  const auto rf = al_try([=]() -> std::string {
    return al_read_file(lp);
  });
  return (al_is_vec(rf) &&
    al_eq(al_at_c<0>(rf), al_sym("ok")) &&
    al_truthy([&]() -> AlVal {
      const auto pr = al_try([=]() -> AlVal {
        return al_parse_lisp(al_at_c<1>(rf));
      });
      return al_and(
        al_is_vec(pr),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_at_c<0>(pr), al_sym("ok")),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto r = xav_mod_names(al_at_c<1>(pr), {}, {});
                return xav_names_missing_p(al_tail(r), al_head(r));
              }();
            }
          );
        }
      );
    }()));
}

/// Executable `alien` CLI beside the compiler `comp`, else beside this verifier, else nil (never a CWD-relative
/// binary, like every other default helper of this tool).
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::optional<std::string> xav_sibling_cli(std::string comp) {
  const auto i = xav_last_slash(comp, al_fx_sub(al_len(comp), int64_t{1}));
  const auto p1 = [&]() -> AlVal {
    if (i > int64_t{0}) {
      return al_cat(al_sub(comp, int64_t{0}, i), "/alien");
    } else if (i == int64_t{0}) {
      return "/alien";
    } else {
      return "";
    }
  }();
  const auto p2 = xav_default_path(xav_self_dir(), "alien");
  if ((al_len(p1) > int64_t{0}) && al_truthy(xav_executable_p(p1))) {
    return p1;
  } else if ((al_len(p2) > int64_t{0}) && al_truthy(xav_executable_p(p2))) {
    return p2;
  } else {
    return std::nullopt;
  }
}

/// Library directory for flattening imports: --lib-dir, else the `lib` directory beside this verifier's directory (the
/// repository's lib/ for build/alien-ir-verify) when it exists, else nil (modules beside the source only).
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::optional<std::string> xav_lib_dir(XaiCfgMap cfg) {
  if (!(al_is_null(al_get(cfg, "lib-dir")))) {
    return al_narrow<std::optional<std::string>>(al_get(cfg, "lib-dir"));
  } else {
    const auto sd = xav_self_dir();
    const auto i = al_if(al_is_null(sd), [&]() { return int64_t{-1}; }, [&]() { return xav_last_slash(sd, al_fx_sub(al_len(sd), int64_t{1})); });
    const auto p = al_if((i > int64_t{0}), [&]() { return al_cat(al_sub(sd, int64_t{0}, i), "/lib"); }, [&]() { return ""; });
    const auto sr = [&]() -> AlVal {
      if (al_len(p) > int64_t{0}) {
        return al_try([=]() -> AlVal {
          return al_sys_stat(p);
        });
      } else {
        return nullptr;
      }
    }();
    const auto st = al_if((al_is_vec(sr) && al_eq(al_at_c<0>(sr), al_sym("ok"))), [&]() { return al_at_c<1>(sr); }, [&]() { return nullptr; });
    if ((!al_is_null(st)) && al_truthy(al_nth(int64_t{3}, st))) {
      return p;
    } else {
      return std::nullopt;
    }
  }
}

/// The configuration the --file dump steps use. The compiler resolves no module paths, so a source that imports a
/// module it does not define is first flattened to one file by the `alien` CLI (`--expand-macros`, modules beside the
/// source, then the library directory) under `td`; "file" then names that copy and "file-label" the original. Returns
/// (ok . cfg-or-msg).
// effects: (!fs-ro !exec !try)
[[nodiscard]] std::pair<bool, AlVal> xav_resolve_file_cfg(XaiCfgMap cfg, std::string td) {
  const auto lp = al_get(cfg, "file");
  if (al_is_null(lp) || (!al_truthy(xav_file_exists_p(lp))) || (!xav_file_imports_p(lp))) {
    return std::pair<bool, AlVal>{true, cfg};
  } else {
    const auto cli = xav_sibling_cli(al_narrow<std::string>(al_get(cfg, "compiler")));
    const auto ld = xav_lib_dir(cfg);
    const auto out = xav_path_join(td, "flat_src.aln");
    if (al_is_null(cli)) {
      return std::pair<bool, AlVal>{nullptr, al_cat(lp, " imports modules, but no alien CLI was found next to the compiler or this verifier")};
    } else {
      const auto [ok, msg] = xav_run_cmd(
        al_append(al_append(al_list(cli, "--compiler", al_get(cfg, "compiler")), al_if(al_is_null(ld), [&]() { return nullptr; }, [&]() { return al_list("--lib-dir", ld); })), al_list("--file", lp, "--expand-macros", "--out", out)),
        al_cat("flatten imports of ", lp)
      );
      if (al_truthy(ok)) {
        return std::pair<bool, AlVal>{true, al_put(al_put(cfg, "file", out), "file-label", lp)};
      } else {
        return std::pair<bool, AlVal>{nullptr, al_if(al_is_null(ld), [&]() { return al_cat(msg, " (pass --lib-dir <dir> for library modules)"); }, [&]() { return msg; })};
      }
    }
  }
}

/// The --file path to report: the original source when its flattened copy is the one verified.
[[nodiscard]] std::string xav_file_label(XaiCfgMap cfg) {
  if (al_is_null(al_get(cfg, "file-label"))) {
    return al_narrow<std::string>(al_get(cfg, "file"));
  } else {
    return al_narrow<std::string>(al_get(cfg, "file-label"));
  }
}

/// Verify a source file's AIR-H, AIR-L, and MIR in both baseline and shaken -O2 builds.
// effects: (!io !fs-ro !exec !try)
[[nodiscard]] int64_t xav_run_file_mode(XaiCfgMap cfg, std::string td, auto t0) {
  const auto comp = al_get(cfg, "compiler");
  const auto lp = al_get(cfg, "file");
  const auto lbl = xav_file_label(cfg);
  if (!al_truthy(xav_file_exists_p(lp))) {
    return xav_finish(td, t0, false, al_cat("source file not found: ", lp));
  } else {
    const auto rt_tbls = xav_make_rt_tables_opts(al_get(cfg, "strict-unpriv"));
    const auto [ok1, m1, af1, mf1, mi1] = xav_verify_lisp_air_rt(comp, lp, td, "file_air", nullptr, rt_tbls);
    if (al_is_null(ok1)) {
      return xav_finish(td, t0, false, al_cat(lbl, " (AIR): ", m1));
    } else {
      const auto [ok2, m2, af2, mf2, mi2] = xav_verify_lisp_air_rt(comp, lp, td, "file_m4b", true, rt_tbls);
      if (al_is_null(ok2)) {
        return xav_finish(td, t0, false, al_cat(lbl, " (AIR m4b): ", m2));
      } else {
        const auto [ok3, m3, af3, mf3, mi3] = xav_verify_lisp_air_o2_rt(comp, lp, td, "file_air_o2", rt_tbls);
        if (al_is_null(ok3)) {
          return xav_finish(td, t0, false, al_cat(lbl, " (AIR -O2): ", m3));
        } else {
          const auto [ok4, m4, af4, mf4, mi4] = xav_verify_lisp_air_m4b_o2_rt(comp, lp, td, "file_air_m4b_o2", rt_tbls);
          if (al_is_null(ok4)) {
            return xav_finish(td, t0, false, al_cat(lbl, " (AIR m4b -O2): ", m4));
          } else {
            return xav_finish(
              td,
              t0,
              true,
              al_cat("file=", lbl, " air(air_fns=", al_str(af1), ",mir_fns=", al_str(mf1), ",mir_insts=", al_str(mi1), ")", " air-m4b(air_fns=", al_str(af2), ",mir_fns=", al_str(mf2), ",mir_insts=", al_str(mi2), ")", " air-o2(air_fns=", al_str(af3), ",mir_fns=", al_str(mf3), ",mir_insts=", al_str(mi3), ")", " air-m4b-o2(air_fns=", al_str(af4), ",mir_fns=", al_str(mf4), ",mir_insts=", al_str(mi4), ")")
            );
          }
        }
      }
    }
  }
}

/// Source-file mode for the selected --arch, after imports are resolved (xav-resolve-file-cfg).
// effects: (!io !fs-ro !exec !try)
[[nodiscard]] int64_t xav_run_file_modes(XaiCfgMap cfg, std::string td, auto t0) {
  const auto rc = xav_resolve_file_cfg(cfg, td);
  if (!al_truthy(al_head(rc))) {
    return xav_finish(td, t0, false, al_tail(rc));
  } else if (al_equal(al_get(cfg, "arch"), "aarch64")) {
    return xav_a64_run_file_mode(al_tail(rc), td, t0);
  } else {
    return xav_run_file_mode(al_tail(rc), td, t0);
  }
}

/// Split one --ct-check value into specs: a comma at bracket depth 0 starts a new spec only when the next segment
/// names a function ("fn:..."), so "f:0s,1s" stays one spec and "f:0s,1s,g:0x" yields two.
// local
[[nodiscard]] XaiStrList xav_ct_split_specs(std::string s) {
  return xav_ct_merge_segs(xav_ct_segs(s, int64_t{0}, int64_t{0}, int64_t{0}, nullptr), nullptr);
}

/// Depth-0 comma segments of s from i (start = current segment start).
// local
[[nodiscard]] XaiStrList xav_ct_segs(std::string s, int64_t i, int64_t start, int64_t depth, XaiStrList acc) {
  if (i >= al_len(s)) {
    return al_reverse(al_cons(al_sub(s, start, i), acc));
  } else if (al_at(s, i) == int64_t{91}) {
    return xav_ct_segs(s, al_fx_add(i, int64_t{1}), start, al_fx_add(depth, int64_t{1}), acc);
  } else if (al_at(s, i) == int64_t{93}) {
    return xav_ct_segs(s, al_fx_add(i, int64_t{1}), start, al_fx_sub(depth, int64_t{1}), acc);
  } else if ((al_at(s, i) == int64_t{44}) && (depth == int64_t{0})) {
    return xav_ct_segs(
      s,
      al_fx_add(i, int64_t{1}),
      al_fx_add(i, int64_t{1}),
      depth,
      al_cons(al_sub(s, start, i), acc)
    );
  } else {
    return xav_ct_segs(s, al_fx_add(i, int64_t{1}), start, depth, acc);
  }
}

/// Rejoin segments: a segment with ':' opens a spec, any other segment continues the open spec's index list.
// local
[[nodiscard]] XaiStrList xav_ct_merge_segs(XaiStrList segs, XaiStrList acc) {
  if (al_is_null(segs)) {
    return al_reverse(acc);
  } else if (al_is_null(acc) || (al_string_find(al_head(segs), ":", int64_t{0}) >= int64_t{0})) {
    return xav_ct_merge_segs(al_tail(segs), al_cons(al_head(segs), acc));
  } else {
    return xav_ct_merge_segs(
      al_tail(segs),
      al_cons(al_cat(al_head(acc), ",", al_head(segs)), al_tail(acc))
    );
  }
}

/// Name defined by a trimmed source line "(def name ..." / "(def- name ..." (non-generic headers), else nil.
// local
[[nodiscard]] AlVal xav_ct_def_name(std::string ln) {
  const auto k = [&]() -> AlVal {
    if (al_truthy(xav_str_starts_with_p(ln, "(def "))) {
      return int64_t{5};
    } else if (al_truthy(xav_str_starts_with_p(ln, "(def- "))) {
      return int64_t{6};
    } else {
      return int64_t{-1};
    }
  }();
  if ((k < int64_t{0}) || (k >= al_len(ln)) || (al_at(ln, k) == int64_t{40})) {
    return nullptr;
  } else {
    const auto e = xav_ct_tok_end(ln, k);
    if (e > k) {
      return al_sub(ln, k, e);
    } else {
      return nullptr;
    }
  }
}

/// End of the symbol token of s starting at i (stops at whitespace or a paren).
// local
[[nodiscard]] int64_t xav_ct_tok_end(std::string s, int64_t i) {
  if ((i >= al_len(s)) ||
    al_truthy(xav_is_ws(al_at(s, i))) ||
    (al_at(s, i) == int64_t{40}) ||
    (al_at(s, i) == int64_t{41})) {
    return i;
  } else {
    return xav_ct_tok_end(s, al_fx_add(i, int64_t{1}));
  }
}

/// Scan source lines for ';; ct-check: <indices>' and ';; ct-declassify' docblock lines and attach them to the def that
/// follows: (values specs declassified-names orphan-line). An annotation whose docblock does not end at a
/// "(def name" / "(def- name" header is an orphan (orphan-line = its 1-based line, else 0), so it fails closed; an
/// empty or duplicate ';; ct-check:' line returns -line. ';; ct-declassify' must match exactly; at = newest annotation line.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_ct_annots(XaiStrList lines, int64_t no, int64_t at, std::string pend, bool dc, XaiStrList specs, XaiStrList decl, int64_t orph) {
  const auto open_p = al_or(dc, [&]() -> AlVal { return (al_len(pend) > int64_t{0}); });
  if (al_is_null(lines)) {
    return std::make_tuple(al_reverse(specs), decl, (((orph == int64_t{0}) && al_truthy(open_p)) ? at : orph));
  } else {
    const auto ln = xav_trim(al_head(lines));
    const auto n1 = al_fx_add(no, int64_t{1});
    if (al_truthy(xav_str_starts_with_p(ln, ";; ct-check:"))) {
      const auto p = xav_trim(al_sub(ln, int64_t{12}, al_len(ln)));
      if ((al_len(p) == int64_t{0}) || (al_len(pend) > int64_t{0})) {
        return std::make_tuple(nullptr, nullptr, al_fx_sub(int64_t{0}, n1));
      } else {
        return xav_ct_annots(al_tail(lines), n1, n1, p, dc, specs, decl, orph);
      }
    } else if (al_equal(ln, ";; ct-declassify")) {
      return xav_ct_annots(al_tail(lines), n1, n1, pend, true, specs, decl, orph);
    } else if (al_truthy(xav_str_starts_with_p(ln, ";"))) {
      return xav_ct_annots(al_tail(lines), n1, at, pend, dc, specs, decl, orph);
    } else {
      const auto nm = xav_ct_def_name(ln);
      return xav_ct_annots(
        al_tail(lines),
        n1,
        int64_t{0},
        "",
        false,
        al_if((al_is_str(nm) && (al_len(pend) > int64_t{0})), [&]() { return al_cons(al_cat(nm, ":", pend), specs); }, [&]() { return specs; }),
        al_if((al_is_str(nm) && dc), [&]() { return al_cons(nm, decl); }, [&]() { return decl; }),
        (((orph == int64_t{0}) && al_is_null(nm) && al_truthy(open_p)) ? at : orph)
      );
    }
  }
}

/// Add the --ct-check-all source annotations of --file to the spec and declassify lists: (pair ok-p cfg-or-error).
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::pair<bool, AlVal> xav_ct_add_annots(XaiCfgMap cfg) {
  const auto f = al_get(cfg, "file");
  if (!(al_truthy(al_get(cfg, "ct-all")))) {
    return std::pair<bool, AlVal>{true, cfg};
  } else if (al_is_null(f) || (!al_truthy(xav_file_exists_p(f)))) {
    return std::pair<bool, AlVal>{nullptr, "--ct-check-all requires an existing --file <aln>"};
  } else {
    const auto rf = al_try([=]() -> std::string {
      return al_read_file(f);
    });
    if (!(al_is_vec(rf) && al_eq(al_at_c<0>(rf), al_sym("ok")))) {
      return std::pair<bool, AlVal>{nullptr, al_cat("--ct-check-all: cannot read ", f, ": ", al_str(al_if(al_is_vec(rf), [&]() { return al_at_c<1>(rf); }, [&]() { return rf; })))};
    } else {
      const auto [specs, decl, orph] = xav_ct_annots(
        xav_split_lines(al_at_c<1>(rf)),
        int64_t{0},
        int64_t{0},
        "",
        false,
        nullptr,
        nullptr,
        int64_t{0}
      );
      if (orph < int64_t{0}) {
        return std::pair<bool, AlVal>{nullptr, al_cat("--ct-check-all: ", f, ":", al_str(al_fx_sub(int64_t{0}, orph)), ": empty ';; ct-check:' annotation or a second ", "';; ct-check:' line in the same docblock (put every spec on one line: ';; ct-check: 0s,1s')")};
      } else if (orph > int64_t{0}) {
        return std::pair<bool, AlVal>{nullptr, al_cat("--ct-check-all: ", f, ":", al_str(orph), ": ct-check / ct-declassify annotation is not attached to a ", "(def name ...) or (def- name ...) header (the docblock must end directly above it)")};
      } else if (al_is_null(specs)) {
        return std::pair<bool, AlVal>{nullptr, al_cat("--ct-check-all: no ';; ct-check: <i,j,...>' docblock annotations in ", f)};
      } else {
        return std::pair<bool, AlVal>{true, al_put(al_put(cfg, "ct-specs", xav_append_fast(al_get(cfg, "ct-specs"), specs)), "ct-declass", xav_append_fast(decl, al_get(cfg, "ct-declass")))};
      }
    }
  }
}

/// Final CI verdict line over all reports: "CT-CHECK SUMMARY PASS|FAIL: ..." naming the ISA, -O levels and CT levels.
// local
// effects: !io
[[nodiscard]] int64_t xav_ct_summary(std::pair<int64_t, int64_t> r, std::string isa, std::string opts, std::string lvl) {
  const auto n = al_fx_add(al_head(r), al_tail(r));
  const auto lv = [&]() -> AlVal {
    if (al_equal(lvl, "a")) {
      return "Level A AIR-L";
    } else if (al_equal(lvl, "b")) {
      return "Level B post-RA MIR";
    } else {
      return "Level A AIR-L + Level B post-RA MIR";
    }
  }();
  (void)(al_print(al_cat("CT-CHECK SUMMARY ", ((al_tail(r) == int64_t{0}) ? "PASS" : "FAIL"), ": ", al_str(al_head(r)), " of ", al_str(n), " checks passed, ", al_str(al_tail(r)), " failed (isa=", isa, ", ", opts, ", ", lv, ")")));
  if (al_tail(r) == int64_t{0}) {
    return int64_t{0};
  } else {
    return int64_t{1};
  }
}

/// Constant-time taint mode: check every --ct-check spec (and --ct-check-all annotation) against --air-file, or against
/// the -O1 and -O2 dumps of --file produced by the compiler; prints a summary and exits 0 only when every check passes.
// effects: (!io !fs-ro !exec !try)
[[nodiscard]] int64_t xav_run_ct_mode(XaiCfgMap cfg0, [[maybe_unused]] auto t0) {
  const auto ar = xav_ct_add_annots(cfg0);
  if (al_is_null(al_head(ar))) {
    return xav_err(al_tail(ar));
  } else {
    const auto cfg = al_tail(ar);
    const auto specs = al_get(cfg, "ct-specs");
    const auto lvl = al_get(cfg, "ct-level");
    const auto dc = al_get(cfg, "ct-declass");
    const auto isa = (al_equal(al_get(cfg, "arch"), "aarch64") ? "aarch64" : "x86-64");
    if (!(al_is_null(al_get(cfg, "air-file")))) {
      return xav_ct_summary(
        xcb_run_dump(al_get(cfg, "air-file"), specs, "dump", lvl, dc, xav_make_rt_tables()),
        "from dump",
        "dump",
        lvl
      );
    } else if (al_is_null(al_get(cfg, "file"))) {
      return xav_err("--ct-check requires --file <aln> or --air-file <dump>");
    } else if (!(al_truthy(xav_file_exists_p(al_get(cfg, "file"))))) {
      return xav_err(al_cat("source file not found: ", al_get(cfg, "file")));
    } else if (!(al_truthy(xav_file_exists_p(al_get(cfg, "compiler"))))) {
      return xav_err(al_cat("compiler not found: ", al_get(cfg, "compiler")));
    } else {
      const auto td_res = xav_mktemp_dir();
      if (al_is_null(al_head(td_res))) {
        return xav_err(al_tail(td_res));
      } else {
        const auto rc = xav_resolve_file_cfg(cfg, al_tail(td_res));
        const auto r = [&]() -> AlVal {
          if (al_truthy(al_head(rc))) {
            return xcb_run_file(
              al_get(cfg, "compiler"),
              al_get(al_tail(rc), "file"),
              al_tail(td_res),
              specs,
              lvl,
              dc,
              al_equal(isa, "aarch64")
            );
          } else {
            return nullptr;
          }
        }();
        (void)(xav_rm_rf(al_tail(td_res)));
        if (al_truthy(al_head(rc))) {
          return xav_ct_summary(r, isa, "-O1 and -O2", lvl);
        } else {
          return xav_err(al_tail(rc));
        }
      }
    }
  }
}

/// Dispatch binary binding before the dump-only and CT modes so it cannot accidentally report their PASS.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xav_run_elf_mir_mode(XaiCfgMap cfg, auto t0) {
  const auto elf = al_get(cfg, "elf-mir");
  const auto mir = al_get(cfg, "air-file");
  const auto comp = al_get(cfg, "compiler");
  if (al_is_null(mir) ||
    (!(al_equal(al_get(cfg, "arch"), "x86-64"))) ||
    al_truthy(al_get(cfg, "file")) ||
    al_truthy(al_get(cfg, "check-encoder")) ||
    al_truthy(al_get(cfg, "self-test")) ||
    al_truthy(al_get(cfg, "ct-leaf")) ||
    al_truthy(al_get(cfg, "ct-leaf-hex")) ||
    al_truthy(al_get(cfg, "ct-specs")) ||
    al_truthy(al_get(cfg, "ct-all"))) {
    return xav_err("--verify-elf-mir requires --air-file <x86-64 MIR dump> and no other verifier mode");
  } else if (!al_truthy(xav_file_exists_p(elf))) {
    return xav_err(al_cat("ELF file not found: ", elf));
  } else if (!al_truthy(xav_file_exists_p(mir))) {
    return xav_err(al_cat("MIR dump not found: ", mir));
  } else if (!al_truthy(xav_executable_p(comp))) {
    return xav_err(al_cat("encoder compiler not executable: ", comp));
  } else {
    const auto td = xav_mktemp_dir();
    if (!al_truthy(al_head(td))) {
      return xav_err(al_tail(td));
    } else {
      const auto err = xav_elf_bind_files(elf, mir, comp, al_tail(td));
      return xav_finish(
        al_tail(td),
        t0,
        al_equal(err, ""),
        (al_equal(err, "") ? al_str("packed ELF text and jump-table bytes match verified MIR") : al_str(err))
      );
    }
  }
}

/// `--x64-edge-table`: print the x86-64 lowering edge table and every runtime name it accounts for as S-expressions
/// (read by tests/compiler/w13_x64_edge_table_test.aln), passing only when every row is well formed; with
/// `--image <exe>` also print the linked-image layout (xav-elf-image-layout) and require a supported one.
// local
// effects: (!io !fs-ro !exec !try)
[[nodiscard]] int64_t xav_run_x64_edge_table_mode(XaiCfgMap cfg, auto t0) {
  const auto rows = xav_x64_lower_edges();
  const auto err0 = xav_x64_lower_edges_err(rows);
  const auto img = al_get(cfg, "image");
  const auto uerr = al_if((al_equal(err0, "") && al_is_null(img)), [&]() { return xav_fpre_decoder_unit_tests(); }, [&]() { return ""; });
  const auto img_rf = [&]() -> AlVal {
    if (al_is_null(img) || (!al_truthy(xav_file_exists_p(img)))) {
      return nullptr;
    } else {
      return al_try([=]() -> std::string {
        return al_read_file(img);
      });
    }
  }();
  const auto lay = al_if((al_is_vec(img_rf) && al_eq(al_at_c<0>(img_rf), al_sym("ok"))), [&]() { return xav_elf_image_layout(al_at_c<1>(img_rf)); }, [&]() { return nullptr; });
  const auto err = [&]() -> AlVal {
    if (!(al_equal(err0, ""))) {
      return err0;
    } else if (!(al_equal(uerr, ""))) {
      return uerr;
    } else if ((!al_is_null(img)) && (al_is_null(lay) || (al_at_c<0>(lay) == int64_t{0}))) {
      return al_cat("unsupported linked image layout: ", img);
    } else {
      return "";
    }
  }();
  (void)(al_print(al_format_sexp(al_list(
    al_sym("x64-lower-edges"),
    al_cons(al_sym("rows"), rows),
    al_cons(al_sym("names"), xav_x64_lower_edge_names(rows, nullptr))
  ))));
  if (al_is_null(lay)) {
    (void)(nullptr);
  } else {
    (void)(al_print(al_format_sexp(al_list(
      al_sym("image-layout"),
      al_at_c<0>(lay),
      al_at_c<1>(lay),
      al_at_c<2>(lay),
      al_at_c<3>(lay),
      al_at_c<4>(lay)
    ))));
  }
  return xav_finish(
    nullptr,
    t0,
    al_equal(err, ""),
    (al_equal(err, "") ? al_str(al_cat("x64-edge-table rows=", al_str(xav_list_len(rows)))) : al_str(err))
  );
}

/// `--air-file <dump> --image <exe>`: verify a linked x86-64 ELF against its `(rt-air-v1 ...)` MIR dump.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xav_run_image_mode(XaiCfgMap cfg, auto t0) {
  const auto img = al_get(cfg, "image");
  const auto ap = al_get(cfg, "air-file");
  const auto comp = al_get(cfg, "compiler");
  if (al_is_null(ap)) {
    return xav_err("--image requires --air-file <dump> or --x64-edge-table");
  } else if (!al_truthy(xav_file_exists_p(img))) {
    return xav_err(al_cat("ELF image not found: ", img));
  } else if (!al_truthy(xav_file_exists_p(ap))) {
    return xav_err(al_cat("MIR dump not found: ", ap));
  } else if (!al_truthy(xav_executable_p(comp))) {
    return xav_err(al_cat("encoder compiler not executable: ", comp));
  } else {
    const auto td = xav_mktemp_dir();
    if (!al_truthy(al_head(td))) {
      return xav_err(al_tail(td));
    } else {
      const auto err = xav_fpre_verify_image_files(img, ap, comp, al_tail(td));
      return xav_finish(
        al_tail(td),
        t0,
        al_equal(err, ""),
        (al_equal(err, "") ? al_str(al_cat("linked image verified: ", img)) : al_str(err))
      );
    }
  }
}

/// Decode a dump root form once into `(isa . kind)` (`("x86-64" . "mir")`, `("aarch64" . "mir")`, `("any" . "air")`), or nil.
[[nodiscard]] std::optional<std::pair<std::string, std::string>> xav_dump_root_isa_kind(auto form) {
  if (!al_is_pair(form)) {
    return std::nullopt;
  } else {
    const auto id = xav_air_id(al_head(form));
    if (al_equal(id, "xa-air-mir-dump") || al_equal(id, "xa-air-mir-dump-v2")) {
      return al_cons("x86-64", "mir");
    } else if (al_equal(id, "xa-air-a64-mir-dump-v2") || al_equal(id, "xa-air-a64-mir-dump")) {
      return al_cons("aarch64", "mir");
    } else if (al_equal(id, "air-module")) {
      return al_cons("any", "air");
    } else {
      return std::nullopt;
    }
  }
}

/// Verify one parsed dump form with format-preserving `(isa, kind)` binding when `req-arch` is non-nil (`fs-target-p` enforces MIR root).
[[nodiscard]] std::tuple<bool, std::string, int64_t, int64_t, int64_t> xav_verify_dump_form_bound_rt(auto form, std::vector<AlVal> rt_tbls, auto req_arch, bool fs_target_p) {
  const auto rk = xav_dump_root_isa_kind(form);
  if ((!al_is_null(req_arch)) &&
    fs_target_p &&
    (al_is_null(rk) || (!(al_equal(al_tail(rk), "mir"))))) {
    return std::make_tuple(false, al_cat("freestanding target ", al_str(req_arch), " requires a MIR dump (got ", [&]() -> AlVal {
      if (al_is_null(rk)) {
        if (al_is_pair(form)) {
          return al_str(al_head(form));
        } else {
          return "non-list";
        }
      } else {
        return al_tail(rk);
      }
    }(), ")"), int64_t{0}, int64_t{0}, int64_t{0});
  } else if ((!al_is_null(req_arch)) &&
    (!al_is_null(rk)) &&
    (!(al_equal(al_head(rk), "any"))) &&
    (!(al_equal(al_head(rk), req_arch)))) {
    return std::make_tuple(false, al_cat("dump root ISA ", al_head(rk), " does not match requested target/arch ", al_str(req_arch)), int64_t{0}, int64_t{0}, int64_t{0});
  } else if ((!al_is_null(req_arch)) &&
    fs_target_p &&
    (!al_is_null(rk)) &&
    al_equal(al_tail(rk), "mir") &&
    (xav_list_len(form) >= int64_t{5}) &&
    al_is_null(al_nth(int64_t{4}, form))) {
    return std::make_tuple(false, al_cat("freestanding target ", al_str(req_arch), " requires MIR functions in dump"), int64_t{0}, int64_t{0}, int64_t{0});
  } else if ((!al_is_null(rk)) && al_equal(al_head(rk), "aarch64")) {
    return xav_a64_verify_form_rt(form, rt_tbls);
  } else {
    return xav_verify_air_form_rt(form, rt_tbls);
  }
}

/// Read, parse once, and verify an `--air-file` dump with optional explicit ISA / freestanding MIR-root binding.
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<bool, std::string, int64_t, int64_t, int64_t> xav_verify_air_file_bound_rt(std::string air_path, std::vector<AlVal> rt_tbls, auto req_arch, bool fs_target_p) {
  if (!al_truthy(xav_file_exists_p(air_path))) {
    return std::make_tuple(false, al_cat("AIR file not found: ", air_path), int64_t{0}, int64_t{0}, int64_t{0});
  } else {
    const auto rf = al_try([=]() -> std::string {
      return al_read_file(air_path);
    });
    if (!(al_is_vec(rf) && al_eq(al_at_c<0>(rf), al_sym("ok")))) {
      return std::make_tuple(false, al_cat("AIR read error in ", air_path, ": ", al_str(al_at_c<1>(rf))), int64_t{0}, int64_t{0}, int64_t{0});
    } else {
      const auto pr = al_try_parse_lisp(al_at_c<1>(rf));
      if (!(al_is_vec(pr) && al_eq(al_at_c<0>(pr), al_sym("ok")))) {
        return std::make_tuple(false, al_cat("AIR parse error in ", air_path, ": ", al_str(al_at_c<1>(pr))), int64_t{0}, int64_t{0}, int64_t{0});
      } else {
        const auto forms = al_at_c<1>(pr);
        if (al_is_null(forms)) {
          return std::make_tuple(false, al_cat("empty AIR file: ", air_path), int64_t{0}, int64_t{0}, int64_t{0});
        } else if (!al_is_null(al_tail(forms))) {
          return std::make_tuple(false, al_cat("unexpected top-level forms after the AIR dump in ", air_path), int64_t{0}, int64_t{0}, int64_t{0});
        } else {
          return xav_verify_dump_form_bound_rt(al_head(forms), rt_tbls, req_arch, fs_target_p);
        }
      }
    }
  }
}

/// Build a D-deep nested `(module mN ...)` form in O(1) stack for `xav-mod-names` regression testing.
// local
[[nodiscard]] AlVal xav_nest_mod_form(int64_t n, AlVal inner) {
  if (n <= int64_t{0}) {
    return inner;
  } else {
    return xav_nest_mod_form(
      al_fx_sub(n, int64_t{1}),
      al_list(al_sym("module"), al_sym(al_cat("m", al_str(n))), inner)
    );
  }
}

/// Verify explicit-stack O(N) `xav-mod-names` on 2000-deep nested modules and missing-import detection.
// local
[[nodiscard]] bool xav_cli_hardening_ok_p() {
  const auto f_ok = al_list(xav_nest_mod_form(int64_t{2000}, sexp(al_sym("import"), al_sym("m1"))));
  const auto r_ok = xav_mod_names(f_ok, {}, {});
  const auto f_miss = al_list(xav_nest_mod_form(int64_t{2000}, sexp(al_sym("import"), al_sym("ext_mod"))));
  const auto r_miss = xav_mod_names(f_miss, {}, {});
  return ((!(xav_names_missing_p(al_tail(r_ok), al_head(r_ok)))) &&
    xav_names_missing_p(al_tail(r_miss), al_head(r_miss)));
}

/// Exported CLI entrypoint dispatching dump, binary binding, source and self-test modes.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xa_cli_main() {
  const auto t0 = al_sys_time_ns();
  const auto pres = xav_parse_args_loop(al_tail(al_sys_argv()), xav_default_cfg());
  if (al_is_null(al_head(pres))) {
    return xav_err(al_tail(pres));
  } else {
    const auto cfg = xav_fill_defaults(al_tail(pres));
    if (al_truthy(al_get(cfg, "help"))) {
      return xav_print_help();
    } else if (al_truthy(al_get(cfg, "x64-edge-table")) &&
      (al_truthy(al_get(cfg, "air-file")) ||
        al_truthy(al_get(cfg, "elf-mir")) ||
        al_truthy(al_get(cfg, "file")))) {
      return xav_err("--x64-edge-table cannot verify a MIR dump or Alien source");
    } else if (al_truthy(al_get(cfg, "x64-edge-table"))) {
      return xav_run_x64_edge_table_mode(cfg, t0);
    } else if (al_truthy(al_get(cfg, "image"))) {
      return xav_run_image_mode(cfg, t0);
    } else if (al_truthy(al_get(cfg, "elf-mir"))) {
      return xav_run_elf_mir_mode(cfg, t0);
    } else if (!(al_is_null(al_get(cfg, "ct-leaf")))) {
      if (!(al_truthy(xav_file_exists_p(al_get(cfg, "ct-leaf"))))) {
        return xav_err(al_cat("ELF file not found: ", al_get(cfg, "ct-leaf")));
      } else {
        return xav_finish(
          nullptr,
          t0,
          al_truthy(xcl_run_elf(al_get(cfg, "ct-leaf"), al_get(cfg, "leaves"))),
          al_cat("ct-leaf ", al_get(cfg, "ct-leaf"))
        );
      }
    } else if (!(al_is_null(al_get(cfg, "ct-leaf-hex")))) {
      return xav_finish(
        nullptr,
        t0,
        al_truthy(xcl_run_hex(
          al_get(cfg, "ct-leaf-hex"),
          al_get(cfg, "arch"),
          al_if(al_is_null(al_get(cfg, "leaves")), [&]() { return nullptr; }, [&]() { return al_head(al_get(cfg, "leaves")); })
        )),
        "ct-leaf-hex"
      );
    } else if (al_truthy(al_get(cfg, "ct-all")) || (!(al_is_null(al_get(cfg, "ct-specs"))))) {
      return xav_run_ct_mode(cfg, t0);
    } else if (!(al_is_null(al_get(cfg, "air-file")))) {
      const auto ap = al_get(cfg, "air-file");
      const auto rt0 = xav_make_rt_tables_opts(al_get(cfg, "strict-unpriv"));
      const auto rt1 = al_if(al_truthy(al_get(cfg, "allow-priv-isa")), [&]() { return xav_rt_with_allow_priv_isa(rt0); }, [&]() { return rt0; });
      const auto rt2 = al_if(al_truthy(al_get(cfg, "legacy-dump")), [&]() { return xav_a64_csp_legacy_tbls(rt1); }, [&]() { return rt1; });
      const auto rt_tbls = al_if(al_truthy(al_get(cfg, "strict-binding")), [&]() { return xav_a64_csp_strict_tbls(rt2); }, [&]() { return rt2; });
      const auto req_arch = al_if(al_truthy(al_get(cfg, "arch-explicit")), [&]() { return al_get(cfg, "arch"); }, [&]() { return nullptr; });
      const auto fs_p = (!(al_is_null(al_get(cfg, "fs-target"))));
      const auto [ok, msg, af, mf, mi] = xav_verify_air_file_bound_rt(ap, rt_tbls, req_arch, al_truthy(fs_p));
      if (al_truthy(ok)) {
        return xav_finish(
          nullptr,
          t0,
          true,
          al_cat("air-file=", ap, " air_fns=", al_str(af), " mir_fns=", al_str(mf), " mir_insts=", al_str(mi))
        );
      } else {
        return xav_finish(nullptr, t0, false, al_cat(ap, ": ", msg));
      }
    } else if (al_truthy(al_get(cfg, "self-test")) ||
      al_truthy(al_get(cfg, "check-encoder")) ||
      (!(al_is_null(al_get(cfg, "file"))))) {
      const auto comp = al_get(cfg, "compiler");
      if (!al_truthy(xav_file_exists_p(comp))) {
        return xav_err(al_cat("compiler not found: ", comp));
      } else {
        const auto td_res = xav_mktemp_dir();
        if (al_is_null(al_head(td_res))) {
          return xav_err(al_tail(td_res));
        } else {
          const auto td = al_tail(td_res);
          if (al_truthy(al_get(cfg, "self-test"))) {
            if (!xav_cli_hardening_ok_p()) {
              return xav_finish(td, t0, false, "xav-mod-names deep module regression check failed");
            } else {
              const auto [ok, msg] = xav_run_self_test(comp, td, al_get(cfg, "verbose"), al_get(cfg, "jobs"));
              return xav_finish(td, t0, al_truthy(ok), msg);
            }
          } else if (al_truthy(al_get(cfg, "check-encoder"))) {
            const auto [ok, msg] = xav_run_check_encoder(comp, td);
            return xav_finish(td, t0, al_truthy(ok), msg);
          } else {
            return xav_run_file_modes(cfg, td, t0);
          }
        }
      }
    } else {
      (void)(xav_print_help());
      return int64_t{1};
    }
  }
}

