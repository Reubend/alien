// [Alien pure view (cpp) | 98 fns, 0 structs | 0 effectful]

#include <any>
#include <bit>
#include <cmath>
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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline double al_f64_fma(double a, double b, double c) { return std::fma(a, b, c); }
inline double al_f64_floor(double x) { return std::floor(x); }
inline double al_f64_ceil(double x) { return std::ceil(x); }
inline double al_f64_trunc(double x) { return std::trunc(x); }
inline double al_f32_fma(double a, double b, double c) {
  return std::fma(static_cast<float>(a), static_cast<float>(b), static_cast<float>(c));
}
inline double al_f16_widen(int64_t h) {
  uint64_t sign = (static_cast<uint64_t>(h) & 0x8000) << 48;
  uint64_t frac = h & 1023;
  unsigned exp = (h >> 10) & 31;
  if (exp == 0) return (sign ? -1.0 : 1.0) * (static_cast<double>(frac) * 0x1p-24);
  if (exp == 31 && frac != 0) frac |= 512; // Quiet, preserving sign and payload.
  return std::bit_cast<double>(sign | (uint64_t(exp == 31 ? 2047 : exp + 1008) << 52) | (frac << 42));
}
inline int64_t al_f16_narrow(double x) {
  uint32_t bits = std::bit_cast<uint32_t>(static_cast<float>(x));
  uint32_t sign = (bits >> 16) & 0x8000, exp = (bits >> 23) & 255, frac = bits & 0x7fffff;
  if (exp == 255 && frac != 0) return 0x7e00;
  if (exp >= 143) return sign | 0x7c00;
  if (exp < 102) return sign;
  unsigned shift = exp >= 113 ? 13 : 126 - exp;
  uint32_t mant = exp >= 113 ? frac : frac | 0x800000;
  uint32_t base = exp >= 113 ? (exp - 112) << 10 : 0;
  // Add half minus one, plus the retained bit for ties-to-even.
  uint32_t rounded = (mant + ((1u << (shift - 1)) - 1) + ((mant >> shift) & 1)) >> shift;
  return sign | (base + rounded);
}

[[nodiscard]] AlVal xar_case_if_cond(auto kvar, auto keys, auto eq_op, auto or_op, auto lang, auto acc);
[[nodiscard]] AlVal xar_render_rust_case_match(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto has_else, auto acc);
[[nodiscard]] AlVal xar_stmt_needs_block_p(auto expr, auto wrap_arena);
[[nodiscard]] AlVal xar_render_stmts(auto stmts, auto mode, auto lvl, auto env, auto stbl, auto lang, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_bind_params(auto ps, auto env, auto stbl, auto lang);
[[nodiscard]] AlVal xar_rust_struct_ctor(auto sname_raw, auto cname, auto tgen, auto fnames, auto ftypes, auto env, auto kw);

/// Emit the Python float bridge. FastTwoSum and round-to-odd leave only one binary32 rounding.
// local
[[nodiscard]] std::string xar_py_fpx_prelude(AlMap used) {
  return al_cat(al_if((al_has(used, "al_f32_fma") || al_has(used, "al_f16_narrow")), [&]() { return al_cat("def al_round_f32(x):\n", "    import math, struct\n", "    try:\n        return struct.unpack('>f', struct.pack('>f', x))[0]\n", "    except OverflowError:\n        return math.copysign(math.inf, x)\n"); }, [&]() { return ""; }), xar_pjtr_m_prelude(
    used,
    "al_f64_fma"(al_cat("def al_f64_fma(a, b, c):\n", "    from math import fma  # Python 3.13+; no unfused fallback.\n", "    return fma(a, b, c)\n")),
    "al_f64_floor"(al_cat("def al_f64_floor(x):\n", "    import math\n", "    return x if (not math.isfinite(x) or x == 0.0) else float(math.floor(x))\n")),
    "al_f64_ceil"(al_cat("def al_f64_ceil(x):\n", "    import math\n", "    if not math.isfinite(x) or x == 0.0: return x\n", "    r = float(math.ceil(x))\n", "    return -0.0 if (r == 0.0 and x < 0.0) else r\n")),
    "al_f64_trunc"(al_cat("def al_f64_trunc(x):\n", "    import math\n", "    if not math.isfinite(x) or x == 0.0: return x\n", "    r = float(math.trunc(x))\n", "    return -0.0 if (r == 0.0 and x < 0.0) else r\n")),
    "al_f32_fma"(al_cat("def al_f32_fma(a, b, c):\n", "    import math, struct\n", "    a, b, c = al_round_f32(a), al_round_f32(b), al_round_f32(c)\n", "    p = a * b  # The binary32 product is exact in binary64.\n", "    if abs(p) < abs(c): p, c = c, p\n", "    s = p + c\n", "    if not math.isfinite(s): return s\n", "    err = c - (s - p)  # FastTwoSum residual.\n", "    if err != 0 and struct.pack('>d', s)[-1] & 1 == 0:\n", "        s = math.nextafter(s, math.copysign(math.inf, err))\n", "    return al_round_f32(s)\n")),
    "al_f16_widen"(al_cat("def al_f16_widen(h):\n", "    import struct\n", "    sign, exp, frac = (h & 0x8000) << 48, (h >> 10) & 31, h & 1023\n", "    if exp == 0: return (-1.0 if sign else 1.0) * (frac * (2.0 ** -24))\n", "    if exp == 31 and frac: frac |= 512  # Quiet, preserving sign and payload.\n", "    bits = sign | ((2047 if exp == 31 else exp + 1008) << 52) | (frac << 42)\n", "    return struct.unpack('>d', struct.pack('>Q', bits))[0]\n")),
    "al_f16_narrow"(al_cat("def al_f16_narrow(x):\n", "    import math, struct\n", "    x = al_round_f32(x)\n", "    if math.isnan(x): return 0x7e00\n", "    try:\n        return int.from_bytes(struct.pack('>e', x), 'big')\n", "    except OverflowError:\n        return 0xfc00 if x < 0.0 else 0x7c00\n"))
  ));
}

/// Emit typed Rust helpers without relying on an unstable f16 type or casting a fused f64 result to f32.
// local
[[nodiscard]] std::string xar_rust_fpx_prelude(AlMap used) {
  return xar_pjtr_m_prelude(
    used,
    "al_f64_fma"("fn al_f64_fma(a: f64, b: f64, c: f64) -> f64 { f64::mul_add(a, b, c) }\n"),
    "al_f64_floor"("fn al_f64_floor(x: f64) -> f64 { f64::floor(x) }\n"),
    "al_f64_ceil"("fn al_f64_ceil(x: f64) -> f64 { f64::ceil(x) }\n"),
    "al_f64_trunc"("fn al_f64_trunc(x: f64) -> f64 { f64::trunc(x) }\n"),
    "al_f32_fma"(al_cat("fn al_f32_fma(a: f64, b: f64, c: f64) -> f64 {\n", "    f32::mul_add(a as f32, b as f32, c as f32) as f64\n}\n")),
    "al_f16_widen"(al_cat("fn al_f16_widen(h: i64) -> f64 {\n", "    let sign = ((h as u64) & 0x8000) << 48;\n", "    let exp = ((h as u64) >> 10) & 31;\n", "    let mut frac = (h as u64) & 1023;\n", "    if exp == 0 { return f64::from_bits(sign | ((frac as f64) / 16777216.0).to_bits()); }\n", "    if exp == 31 && frac != 0 { frac |= 512; } // Quiet, preserving sign and payload.\n", "    f64::from_bits(sign | ((if exp == 31 { 2047 } else { exp + 1008 }) << 52) | (frac << 42))\n}\n")),
    "al_f16_narrow"(al_cat("fn al_f16_narrow(x: f64) -> i64 {\n", "    let bits = (x as f32).to_bits();\n", "    let (sign, exp, frac) = ((bits >> 16) & 0x8000, (bits >> 23) & 255, bits & 0x7fffff);\n", "    if exp == 255 && frac != 0 { return 0x7e00; }\n", "    if exp >= 143 { return (sign | 0x7c00) as i64; }\n", "    if exp < 102 { return sign as i64; }\n", "    let (base, shift, mant) = if exp >= 113 { ((exp - 112) << 10, 13, frac) }\n", "        else { (0, 126 - exp, frac | 0x800000) };\n", "    // Add half minus one, plus the retained bit for ties-to-even.\n", "    let rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >> shift) & 1)) >> shift;\n", "    (sign | (base + rounded)) as i64\n}\n"))
  );
}

/// Align exact signed significands as BigInts and round once to the requested format, including subnormals.
// local
[[nodiscard]] std::string xar_js_soft_fma(bool ts) {
  const auto num = (ts ? ": number" : "");
  return al_cat("function al_soft_fma(a", num, ", b", num, ", c", num, ", p", num, ", minExp", num, ")", num, " {\n", "  if (!Number.isFinite(a) || !Number.isFinite(b)) return a * b + c;\n", "  if (!Number.isFinite(c)) return c;\n", "  const view = new DataView(new ArrayBuffer(8));\n", "  function unpack(x", num, ")", (ts ? ": [bigint, number, boolean]" : ""), " {\n", "    view.setFloat64(0, x);\n", "    const bits = view.getBigUint64(0), e = Number((bits >> 52n) & 2047n);\n", "    const negative = (bits >> 63n) !== 0n;\n", "    const m = (bits & ((1n << 52n) - 1n)) | (e === 0 ? 0n : 1n << 52n);\n", "    return [negative ? -m : m, Math.max(1, e) - 1075, negative];\n", "  }\n", "  const [am, ae, an] = unpack(a), [bm, be, bn] = unpack(b), [cm, ce, cn] = unpack(c);\n", "  const pe = ae + be, base = Math.min(pe, ce);\n", "  const sum = ((am * bm) << BigInt(pe - base)) + (cm << BigInt(ce - base));\n", "  if (sum === 0n) return an !== bn && cn ? -0 : 0;\n", "  const mag = sum < 0n ? -sum : sum;\n", "  const shift = Math.max(0, mag.toString(2).length - p, minExp - base);\n", "  let q = mag >> BigInt(shift);\n", "  if (shift > 0) {\n", "    const half = 1n << BigInt(shift - 1), rem = mag - (q << BigInt(shift));\n", "    if (rem > half || (rem === half && (q & 1n) !== 0n)) q += 1n;\n", "  }\n", "  const e = base + shift;\n", "  // Construct the scale exactly (including subnormal powers of two).\n", "  view.setBigUint64(0, e < -1022 ? 1n << BigInt(e + 1074) : BigInt(Math.min(e, 1024) + 1023) << 52n);\n", "  const rounded = Number(q) * view.getFloat64(0);\n", "  return sum < 0n ? -rounded : rounded;\n", "}\n");
}

/// Emit JS/TS wrappers over the exact core and half converters using explicit IEEE bit layouts.
// local
[[nodiscard]] std::string xar_js_fpx_prelude(AlMap used, bool ts) {
  const auto num = (ts ? ": number" : "");
  const auto big = (ts ? ": bigint" : "");
  return al_cat(al_if((al_has(used, "al_f64_fma") || al_has(used, "al_f32_fma")), [&]() { return xar_js_soft_fma(ts); }, [&]() { return ""; }), xar_pjtr_m_prelude(
    used,
    "al_f64_fma"(al_cat("function al_f64_fma(a", num, ", b", num, ", c", num, ")", num, " {\n", "  return al_soft_fma(a, b, c, 53, -1074);\n}\n")),
    "al_f64_floor"(al_cat("function al_f64_floor(x", num, ")", num, " { return Math.floor(x); }\n")),
    "al_f64_ceil"(al_cat("function al_f64_ceil(x", num, ")", num, " { return Math.ceil(x); }\n")),
    "al_f64_trunc"(al_cat("function al_f64_trunc(x", num, ")", num, " { return Math.trunc(x); }\n")),
    "al_f32_fma"(al_cat("function al_f32_fma(a", num, ", b", num, ", c", num, ")", num, " {\n", "  return Math.fround(al_soft_fma(Math.fround(a), Math.fround(b), Math.fround(c), 24, -149));\n}\n")),
    "al_f16_widen"(al_cat("function al_f16_widen(h", big, ")", num, " {\n", "  const sign = (h & 0x8000n) << 48n, exp = (h >> 10n) & 31n;\n", "  let frac = h & 1023n;\n", "  if (exp === 0n) return (sign !== 0n ? -1 : 1) * (Number(frac) / 16777216);\n", "  if (exp === 31n && frac !== 0n) frac |= 512n; // Quiet, preserving sign and payload where exposed by the engine.\n", "  const view = new DataView(new ArrayBuffer(8));\n", "  view.setBigUint64(0, sign | ((exp === 31n ? 2047n : exp + 1008n) << 52n) | (frac << 42n));\n", "  return view.getFloat64(0);\n}\n")),
    "al_f16_narrow"(al_cat("function al_f16_narrow(x", num, ")", big, " {\n", "  const view = new DataView(new ArrayBuffer(4));\n", "  view.setFloat32(0, x);\n", "  const bits = view.getUint32(0);\n", "  const sign = (bits >>> 16) & 0x8000, exp = (bits >>> 23) & 255, frac = bits & 0x7fffff;\n", "  if (exp === 255 && frac !== 0) return 0x7e00n;\n", "  if (exp >= 143) return BigInt(sign | 0x7c00);\n", "  if (exp < 102) return BigInt(sign);\n", "  const shift = exp >= 113 ? 13 : 126 - exp;\n", "  const mant = exp >= 113 ? frac : frac | 0x800000;\n", "  const base = exp >= 113 ? (exp - 112) << 10 : 0;\n", "  // Add half minus one, plus the retained bit for ties-to-even.\n", "  const rounded = (mant + ((1 << (shift - 1)) - 1) + ((mant >>> shift) & 1)) >>> shift;\n", "  return BigInt(sign | (base + rounded));\n}\n"))
  ));
}

/// Select the float prelude without adding helpers to files that do not call these builtins.
[[nodiscard]] std::string xar_pjtr_fpx_prelude(AlMap used, std::string lang) {
  if (al_equal(lang, "py")) {
    return xar_py_fpx_prelude(used);
  } else if (al_equal(lang, "rust")) {
    return xar_rust_fpx_prelude(used);
  } else {
    return xar_js_fpx_prelude(used, al_equal(lang, "ts"));
  }
}

/// Format paired `(name, optional-type)` lists as `<pfx><name>: <ty|dflt><sfx>` joined by `jsep`.
// local
[[nodiscard]] std::string xar_pjtr_m_fmt_fields(auto fs, auto ts, std::string dflt, std::string pfx, std::string sfx, std::string jsep, XarStrlist acc) {
  if (al_is_null(fs)) {
    if (al_len(jsep) == int64_t{0}) {
      return al_bytes_concat(al_reverse(acc));
    } else {
      return al_string_join(al_reverse(acc), jsep);
    }
  } else {
    const auto ty = al_if(al_is_null(al_head(ts)), [&]() { return dflt; }, [&]() { return al_head(ts); });
    return xar_pjtr_m_fmt_fields(
      al_tail(fs),
      al_tail(ts),
      dflt,
      pfx,
      sfx,
      jsep,
      al_cons(al_cat(pfx, al_head(fs), ": ", ty, sfx), acc)
    );
  }
}

/// Emit rendered trait method signatures for Python, JS, TS, or Rust.
// local
[[nodiscard]] std::string xar_pjtr_m_trait_methods(auto ms, std::string tyvar, auto env, auto stbl_tp, std::string lang, auto kw, XarStrlist acc) {
  if (al_is_null(ms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto d = al_head(ms);
    const auto [nm, ps, rt] = xar_trait_method_sig(d, env, stbl_tp, lang, kw);
    const auto line = [&]() -> AlVal {
      if (al_truthy(xar_str_eq2(lang, "py", "rust")) && al_truthy(xar_trait_dflt_of(d, stbl_tp))) {
        return xar_trait_default_method_code(
          d,
          xar_trait_dflt_of(d, stbl_tp),
          nm,
          ps,
          rt,
          env,
          stbl_tp,
          lang,
          kw
        );
      } else if (al_equal(lang, "py")) {
        return al_cat("    def ", nm, "(self", al_if((al_len(ps) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(", ", ps); }), ")", al_if(al_is_null(rt), [&]() { return ""; }, [&]() { return al_cat(" -> ", rt); }), ": ...\n");
      } else if (al_equal(lang, "js")) {
        return al_cat(" * @property {(", xar_sanitize_comment(ps, true), ") => ", xar_sanitize_comment(
          al_if(al_is_null(rt), [&]() { return "any"; }, [&]() { return rt; }),
          true
        ), "} ", nm, "\n");
      } else if (al_equal(lang, "ts")) {
        return al_cat("  ", nm, "(", ps, "): ", al_if(al_is_null(rt), [&]() { return "unknown"; }, [&]() { return rt; }), ";\n");
      } else {
        const auto sized = (al_truthy(xar_trait_method_needs_sized_p(d, tyvar)) ? " where Self: Sized" : "");
        return al_cat("    fn ", nm, "(", ps, ") -> ", al_if(al_is_null(rt), [&]() { return "Val"; }, [&]() { return rt; }), sized, ";\n");
      }
    }();
    return xar_pjtr_m_trait_methods(al_tail(ms), tyvar, env, stbl_tp, lang, kw, al_cons(line, acc));
  }
}

/// Emit a rendered expression as a void statement, a `result = ...` contract binding, or a function
/// return expression.
[[nodiscard]] AlVal xar_emit_ret_str(auto s, auto mode, auto lvl, auto lang) {
  const auto pad = xar_lang_indent(lang, lvl);
  const auto s2 = xar_indent_cont(s, pad);
  if (al_equal(mode, "void")) {
    if (al_equal(lang, "py")) {
      return al_cat(pad, s2, "\n");
    } else {
      return al_cat(pad, s2, ";\n");
    }
  } else if (al_equal(mode, "result")) {
    if (al_equal(lang, "py")) {
      return al_cat(pad, "result = ", s2, "\n");
    } else {
      return al_cat(pad, "let result = ", s2, ";\n");
    }
  } else if (al_equal(lang, "py")) {
    return al_cat(pad, "return ", s2, "\n");
  } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    return al_cat(pad, "return ", s2, ";\n");
  } else {
    return al_cat(pad, s2, "\n");
  }
}

/// Emit an empty-body fallback (`return nil` in value modes, `pass` in Python void mode, or empty
/// string in brace languages).
[[nodiscard]] AlVal xar_emit_pass(auto mode, auto lvl, auto lang) {
  const auto pad = xar_lang_indent(lang, lvl);
  if (!(al_equal(mode, "void"))) {
    return xar_emit_ret_str(xar_lit_nil(lang), mode, lvl, lang);
  } else if (al_equal(lang, "py")) {
    return al_cat(pad, "pass\n");
  } else {
    return "";
  }
}

/// Unwrap an Alien function type `(fn (P...) R [eff])` (ignoring `!` or `(struct ...)` wrappers) into
/// `(values t param-types ret-type)`, or `(values nil nil nil)` for non-function types.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_unwrap_fn_type(auto ty) {
  if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    const auto args = al_tail(ty);
    if (al_equal(hn, "struct") && al_is_pair(args) && al_is_null(al_tail(args))) {
      return xar_unwrap_fn_type(al_head(args));
    } else if (al_truthy(xar_str_eq2(hn, "fn", "function")) &&
      al_is_pair(args) &&
      al_truthy(xar_proper_list_p(al_head(args))) &&
      al_is_pair(al_tail(args)) &&
      (al_is_null(al_tail(al_tail(args))) ||
        (al_is_null(al_tail(al_tail(al_tail(args)))) &&
          al_truthy(xar_eff_spec_valid_p(al_head(al_tail(al_tail(args)))))))) {
      return std::make_tuple(true, al_head(args), al_head(al_tail(args)));
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  } else {
    return std::make_tuple(nullptr, nullptr, nullptr);
  }
}

/// Format Rust closure parameters with explicit `: Type` annotations (`p0: T0, p1: T1`).
[[nodiscard]] AlVal xar_fmt_rust_closure_params(auto ps, auto ptys, auto acc) {
  if (al_is_null(ps)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    return xar_fmt_rust_closure_params(
      al_tail(ps),
      al_tail(ptys),
      al_cons(al_cat(al_head(ps), ": ", al_head(ptys)), acc)
    );
  }
}

/// Render a Rust `(lambda ...)` bound to a local `(fn (P...) R)` type with explicit closure parameter
/// and concrete return types so omitting `: impl Fn(...)` on `let` still guides `rustc` inference.
[[nodiscard]] AlVal xar_render_rust_typed_lambda(auto params, auto rest, auto fn_ptys, auto fn_rty, auto env, auto stbl) {
  const auto [_has_ret, _raw_ret, body] = xar_split_defun_body(rest);
  const auto [ps, has_rest, env2] = xar_bind_params(params, env, stbl, "rust");
  const auto kw = xar_env_kw(env);
  const auto stbl_dyn = xar_stbl_rust_dyn(stbl, "rust");
  const auto rptys = xar_render_type_list_in(fn_ptys, "rust", kw, env, stbl_dyn, nullptr);
  if ((!al_truthy(has_rest)) && (xar_proper_list_len(ps) == xar_proper_list_len(rptys))) {
    const auto [r_is_fn, _rp, _rr] = xar_unwrap_fn_type(fn_rty);
    const auto pstr = xar_fmt_rust_closure_params(ps, rptys, nullptr);
    const auto rstr = al_if(al_truthy(r_is_fn), [&]() { return ""; }, [&]() { return al_cat(" -> ", xar_render_type_in(fn_rty, "rust", kw, env, stbl_dyn)); });
    const auto b1 = al_if(al_is_null(body), [&]() { return al_list(nullptr); }, [&]() { return body; });
    const auto stbl_b = xar_stbl_lambda_tys(stbl, params, "rust");
    const auto bstr = xar_render_stmts(b1, "ret", int64_t{1}, env2, stbl_b, "rust", nullptr);
    return al_cat("(|", pstr, "|", rstr, " {\n", bstr, "})");
  } else {
    return xar_render_lambda_expr(params, rest, env, stbl, "rust");
  }
}

/// True when rendered type-parameter name `tv` appears in any trait's bounded-parameter list in `bm`.
[[nodiscard]] bool xar_bounds_has_tv_loop(std::vector<std::string> ks, auto bm, std::string tv) {
  if (al_list_empty(ks)) {
    return false;
  } else if (al_truthy(xar_str_in_list_p(tv, al_get(bm, al_head(ks))))) {
    return true;
  } else {
    return xar_bounds_has_tv_loop(al_tail(ks), bm, tv);
  }
}

/// True when `rhs` is a bare symbol bound to an enclosing Rust type parameter carrying a trait
/// bound (and therefore `+ Clone`), so aliasing it in `let` clones instead of moving.
[[nodiscard]] bool xar_rust_rhs_bounded_var_p(auto rhs, auto stbl) {
  if ((!al_is_null(stbl)) &&
    al_has(stbl, "__cur_bounds") &&
    al_is_sym(rhs) &&
    (!al_is_null(rhs)) &&
    (!(al_eq(rhs, true)))) {
    const auto aty = xar_infer_arg_ty(rhs, stbl);
    const auto tpset = xar_eff_tpset(nullptr, stbl);
    const auto bm = al_get(stbl, "__cur_bounds");
    return (al_is_sym(aty) &&
      (!al_is_null(tpset)) &&
      (!al_is_null(bm)) &&
      al_truthy([&]() -> AlVal {
        const auto [_isb, nm] = xar_strip_bang(al_string_downcase(al_str(aty)));
        const auto tv = al_get(tpset, nm);
        return ((!al_is_null(tv)) && xar_bounds_has_tv_loop(al_map_keys(bm), bm, tv));
      }()));
  } else {
    return false;
  }
}

/// Render a `let`/`let*`/`par-let` RHS expression, propagating Rust `(fn ...)` binding types onto
/// direct `(lambda ...)` initializers when the local `: impl Fn(...)` annotation is elided, and
/// cloning bare bounded-type-parameter aliases in Rust so the source variable stays usable.
[[nodiscard]] AlVal xar_render_let_rhs(auto rhs, auto has_ty, auto ty, auto env, auto stbl, auto lang) {
  if (al_truthy(has_ty) &&
    al_equal(lang, "rust") &&
    al_is_pair(rhs) &&
    al_is_sym(al_head(rhs)) &&
    al_equal(al_str(al_head(rhs)), "lambda") &&
    al_is_pair(al_tail(rhs))) {
    const auto [is_fn, ptys, rty] = xar_unwrap_fn_type(ty);
    if (al_truthy(is_fn)) {
      return xar_render_rust_typed_lambda(
        al_head(al_tail(rhs)),
        al_tail(al_tail(rhs)),
        ptys,
        rty,
        env,
        stbl
      );
    } else {
      return xar_render_expr(rhs, env, stbl, lang);
    }
  } else if (al_equal(lang, "rust") && xar_rust_rhs_bounded_var_p(rhs, stbl)) {
    return al_cat(xar_render_expr(rhs, env, stbl, lang), ".clone()");
  } else {
    return xar_render_expr(rhs, env, stbl, lang);
  }
}

/// Render a local `let`/`let*`/`par-let` type annotation, omitting top-level Rust `impl Fn(...)`
/// types that `rustc` rejects with E0562 while preserving concrete and container types.
[[nodiscard]] AlVal xar_render_let_type(auto ty, auto lang, auto kw, auto env, auto stbl) {
  const auto ts = xar_render_type_in(ty, lang, kw, env, stbl);
  if (al_equal(lang, "rust") &&
    (al_len(ts) >= int64_t{5}) &&
    al_equal(al_sub(ts, int64_t{0}, int64_t{5}), "impl ")) {
    return nullptr;
  } else {
    return ts;
  }
}

/// Flatten `let` bindings into statements (parallel evaluation on outer-env!)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_let_prep_loop(auto bnds, auto outer_env, auto env, auto stbl, auto lang, auto dedup, auto acc_bnds) {
  if (al_is_null(bnds)) {
    return std::make_tuple(al_reverse(acc_bnds), env);
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto [sym, has_ty, ty] = xar_split_let_lhs(lhs);
    const auto rstr = xar_render_let_rhs(rhs, has_ty, ty, outer_env, stbl, lang);
    const auto [nm, env2] = xar_env_alloc_wild(sym, env, lang, dedup);
    const auto ty_s = al_if(al_truthy(has_ty), [&]() { return xar_render_let_type(ty, lang, xar_env_kw(env), outer_env, stbl); }, [&]() { return nullptr; });
    const auto is_u = al_and(has_ty, [&]() -> AlVal { return xar_ty_is_unique_p(ty); });
    return xar_let_prep_loop(
      al_tail(bnds),
      outer_env,
      env2,
      stbl,
      lang,
      dedup,
      al_cons(std::vector<AlVal>{nm, rstr, ty_s, is_u}, acc_bnds)
    );
  }
}

/// Format a single local binding line with optional gradual type annotation and `!unique` trailing
/// comment.
[[nodiscard]] AlVal xar_emit_let_line(auto nm, auto rstr, auto ty_s, auto is_u, auto pad, auto lang) {
  const auto r2 = xar_indent_cont(rstr, pad);
  const auto tann = al_if(al_is_null(ty_s), [&]() { return ""; }, [&]() { return al_cat(": ", ty_s); });
  const auto ucmt = [&]() -> AlVal {
    if (al_truthy(is_u)) {
      if (al_equal(lang, "py")) {
        return "  # !unique";
      } else {
        return " // !unique";
      }
    } else {
      return "";
    }
  }();
  if (al_equal(lang, "py")) {
    return al_cat(pad, nm, tann, " = ", r2, ucmt, "\n");
  } else if (al_equal(lang, "js")) {
    return al_cat(pad, "const ", nm, " = ", r2, ";", ucmt, "\n");
  } else if (al_equal(lang, "ts")) {
    return al_cat(pad, "const ", nm, tann, " = ", r2, ";", ucmt, "\n");
  } else {
    return al_cat(pad, "let ", nm, tann, " = ", r2, ";", ucmt, "\n");
  }
}

/// Render a prepared list of parallel `let` bindings into indented target-language declaration
/// statements.
[[nodiscard]] AlVal xar_emit_let_bnds(auto pbnds, auto lvl, auto lang, auto acc) {
  if (al_is_null(pbnds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto b = al_head(pbnds);
    const auto nm = al_at_c<0>(b);
    const auto rstr = al_at_c<1>(b);
    const auto ty_s = al_at_c<2>(b);
    const auto is_u = al_vec_get_or(b, int64_t{3}, nullptr);
    const auto pad = xar_lang_indent(lang, lvl);
    const auto line = xar_emit_let_line(nm, rstr, ty_s, is_u, pad, lang);
    return xar_emit_let_bnds(al_tail(pbnds), lvl, lang, al_cons(line, acc));
  }
}

/// Flatten `let*` bindings sequentially (tail-recursive!)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_letstar_emit_loop(auto bnds, auto lvl, auto env, auto stbl, auto lang, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(env, al_bytes_concat(al_reverse(acc)));
  } else {
    const auto b = al_head(bnds);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto rhs = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto [sym, has_ty, ty] = xar_split_let_lhs(lhs);
    const auto rstr = xar_render_let_rhs(rhs, has_ty, ty, env, stbl, lang);
    const auto ty_s = al_if(al_truthy(has_ty), [&]() { return xar_render_let_type(ty, lang, xar_env_kw(env), env, stbl); }, [&]() { return nullptr; });
    const auto is_u = al_and(has_ty, [&]() -> AlVal { return xar_ty_is_unique_p(ty); });
    const auto [nm, env2] = xar_env_alloc_wild(sym, env, lang, true);
    const auto pad = xar_lang_indent(lang, lvl);
    const auto line = xar_emit_let_line(nm, rstr, ty_s, is_u, pad, lang);
    const auto stbl2 = xar_t15_pjtr_let_tys(stbl, al_list(b), nullptr, env, lang);
    return xar_letstar_emit_loop(al_tail(bnds), lvl, env2, stbl2, lang, al_cons(line, acc));
  }
}

/// Replace nil entries in a list of optional type strings with a target fallback (e.g. `unknown` in TS, `_` in Rust).
[[nodiscard]] AlVal xar_fill_default_tys(auto tys, auto dflt, auto acc) {
  if (al_is_null(tys)) {
    return al_reverse(acc);
  } else {
    return xar_fill_default_tys(
      al_tail(tys),
      dflt,
      al_cons(al_if(al_is_null(al_head(tys)), [&]() { return dflt; }, [&]() { return al_head(tys); }), acc)
    );
  }
}

/// Allocate fresh lexical binder names and optional rendered types for each target variable of an `mv-let`/`bind` destructuring.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_mvlet_bind_loop(auto vars, auto env, auto stbl, auto lang, auto acc_n, auto acc_t) {
  if (al_is_null(vars)) {
    return std::make_tuple(al_reverse(acc_n), al_reverse(acc_t), env);
  } else {
    const auto [sym, has_ty, ty] = xar_split_let_lhs(al_head(vars));
    const auto [nm, env2] = xar_env_alloc_wild(sym, env, lang, true);
    const auto ty_s = al_if(al_truthy(has_ty), [&]() { return xar_render_let_type(ty, lang, xar_env_kw(env), env, stbl); }, [&]() { return nullptr; });
    return xar_mvlet_bind_loop(
      al_tail(vars),
      env2,
      stbl,
      lang,
      al_cons(nm, acc_n),
      al_cons(ty_s, acc_t)
    );
  }
}

/// Render a multiple-value `mv-let`/`bind` statement as Python tuple unpacking, JS/TS array
/// destructuring, or Rust tuple destructuring, preserving optional gradual types where supported.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_emit_mvlet(auto vars, auto prod, auto lvl, auto env, auto stbl, auto lang) {
  const auto pstr = xar_render_expr(prod, env, stbl, lang);
  const auto pad = xar_lang_indent(lang, lvl);
  if (al_is_null(vars) || (!al_truthy(xar_proper_list_p(vars)))) {
    return std::make_tuple(env, xar_emit_ret_str(pstr, "void", lvl, lang));
  } else {
    const auto [nms, tys, env2] = xar_mvlet_bind_loop(vars, env, stbl, lang, nullptr, nullptr);
    const auto has_ty = xar_any_bounds_p(tys);
    const auto line = [&]() -> AlVal {
      if (al_equal(lang, "py")) {
        if (al_is_null(al_tail(nms))) {
          if (!al_is_null(al_head(tys))) {
            return al_cat(pad, al_head(nms), ": ", al_head(tys), " = ", pstr, "\n");
          } else {
            return al_cat(pad, al_head(nms), " = ", pstr, "\n");
          }
        } else {
          return al_cat(pad, al_string_join(nms, ", "), " = ", pstr, "\n");
        }
      } else if (al_equal(lang, "js")) {
        if (al_is_null(al_tail(nms))) {
          return al_cat(pad, "const ", al_head(nms), " = ", pstr, ";\n");
        } else {
          return al_cat(pad, "const [", al_string_join(nms, ", "), "] = ", pstr, ";\n");
        }
      } else if (al_equal(lang, "ts")) {
        if (al_is_null(al_tail(nms))) {
          if (!al_is_null(al_head(tys))) {
            return al_cat(pad, "const ", al_head(nms), ": ", al_head(tys), " = ", pstr, ";\n");
          } else {
            return al_cat(pad, "const ", al_head(nms), " = ", pstr, ";\n");
          }
        } else if (al_truthy(has_ty)) {
          return al_cat(pad, "const [", al_string_join(nms, ", "), "]: [", al_string_join(xar_fill_default_tys(tys, "unknown", nullptr), ", "), "] = ", pstr, ";\n");
        } else {
          return al_cat(pad, "const [", al_string_join(nms, ", "), "] = ", pstr, ";\n");
        }
      } else {
        if (al_truthy(has_ty)) {
          if (al_is_null(al_tail(nms))) {
            return al_cat(pad, "let ", al_head(nms), ": ", al_head(tys), " = ", pstr, ";\n");
          } else {
            return al_cat(pad, "let (", al_string_join(nms, ", "), "): (", al_string_join(xar_fill_default_tys(tys, "_", nullptr), ", "), ") = ", pstr, ";\n");
          }
        } else {
          return al_cat(pad, "let (", al_string_join(nms, ", "), ") = ", pstr, ";\n");
        }
      }
    }();
    return std::make_tuple(env2, line);
  }
}

/// Return `(tst thn els)` when EXPR is a statement-position `(if ...)` with >= 2 args, else nil.
[[nodiscard]] AlVal xar_if_parts(auto expr) {
  if (al_is_pair(expr) &&
    al_is_sym(al_head(expr)) &&
    al_eq(al_head(expr), al_sym("if")) &&
    (xar_proper_list_len(al_tail(expr)) >= int64_t{2})) {
    const auto ea = al_tail(expr);
    return std::vector<AlVal>{
      al_head(ea),
      al_head(al_tail(ea)),
      al_if(al_is_pair(al_tail(al_tail(ea))), [&]() { return al_head(al_tail(al_tail(ea))); }, [&]() { return nullptr; }),
    };
  } else {
    return nullptr;
  }
}

/// Push statement(s) onto the tail-recursive if/cond worklist, unpacking single nested `if`/`cond` forms.
[[nodiscard]] AlVal xar_ifcond_push_body(auto body, int64_t lvl, auto rest) {
  if (al_is_pair(body) && al_is_null(al_tail(body))) {
    return al_cons(std::vector<AlVal>{al_sym("stmt"), al_head(body), lvl}, rest);
  } else {
    return al_cons(std::vector<AlVal>{al_sym("stmts"), body, lvl}, rest);
  }
}

/// Tail-recursively render arbitrarily deep nested `if`/`cond` statements in O(1) stack and O(N) time.
// local
[[nodiscard]] std::string xar_render_ifcond_loop(auto work, auto mode, auto env, auto stbl, auto lang, auto acc) {
  if (al_is_null(work)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto fr = al_head(work);
    const auto rem = al_tail(work);
    const auto tag = al_at_c<0>(fr);
    if (al_eq(tag, al_sym("raw"))) {
      return xar_render_ifcond_loop(rem, mode, env, stbl, lang, al_cons(al_at_c<1>(fr), acc));
    } else if (al_eq(tag, al_sym("stmts"))) {
      return xar_render_ifcond_loop(
        rem,
        mode,
        env,
        stbl,
        lang,
        al_cons(xar_render_stmts(al_at_c<1>(fr), mode, al_at_c<2>(fr), env, stbl, lang, nullptr), acc)
      );
    } else if (al_eq(tag, al_sym("stmt"))) {
      const auto e = al_at_c<1>(fr);
      const auto lvl = al_at_c<2>(fr);
      const auto ip = xar_if_parts(e);
      if (!al_is_null(ip)) {
        return xar_render_ifcond_loop(
          al_cons(std::vector<AlVal>{
            al_sym("if-chain"),
            al_at_c<0>(ip),
            al_at_c<1>(ip),
            al_at_c<2>(ip),
            lvl,
            true,
          }, rem),
          mode,
          env,
          stbl,
          lang,
          acc
        );
      } else if (al_is_pair(e) && al_is_sym(al_head(e)) && al_eq(al_head(e), al_sym("cond"))) {
        return xar_render_ifcond_loop(
          al_cons(std::vector<AlVal>{al_sym("cond-chain"), al_tail(e), lvl, true}, rem),
          mode,
          env,
          stbl,
          lang,
          acc
        );
      } else {
        return xar_render_ifcond_loop(
          rem,
          mode,
          env,
          stbl,
          lang,
          al_cons(xar_render_stmts(al_list(e), mode, lvl, env, stbl, lang, nullptr), acc)
        );
      }
    } else if (al_eq(tag, al_sym("if-chain"))) {
      const auto tst = al_at_c<1>(fr);
      const auto thn = al_at_c<2>(fr);
      const auto els = al_at_c<3>(fr);
      const auto lvl = al_at_c<4>(fr);
      const auto is_first = al_at_c<5>(fr);
      const auto pad = xar_lang_indent(lang, lvl);
      const auto cstr = xar_render_cond(tst, env, stbl, lang);
      const auto hdr = xar_fmt_if_hdr(
        pad,
        [&]() -> AlVal {
          if (al_truthy(is_first)) {
            return "if";
          } else if (al_equal(lang, "py")) {
            return "elif";
          } else {
            return "} else if";
          }
        }(),
        cstr,
        lang
      );
      const auto eip = xar_if_parts(els);
      const auto after = [&]() -> AlVal {
        if (!al_is_null(eip)) {
          return al_cons(std::vector<AlVal>{
            al_sym("if-chain"),
            al_at_c<0>(eip),
            al_at_c<1>(eip),
            al_at_c<2>(eip),
            lvl,
            nullptr,
          }, rem);
        } else if (al_is_null(els) && al_equal(mode, "void")) {
          if (al_equal(lang, "py")) {
            return rem;
          } else {
            return al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "}\n")}, rem);
          }
        } else {
          const auto ehdr = al_if(al_equal(lang, "py"), [&]() { return al_cat(pad, "else:\n"); }, [&]() { return al_cat(pad, "} else {\n"); });
          const auto r1 = al_if(al_equal(lang, "py"), [&]() { return rem; }, [&]() { return al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "}\n")}, rem); });
          return al_cons(std::vector<AlVal>{al_sym("raw"), ehdr}, al_cons(std::vector<AlVal>{al_sym("stmt"), els, al_fx_add(lvl, int64_t{1})}, r1));
        }
      }();
      return xar_render_ifcond_loop(
        al_cons(std::vector<AlVal>{al_sym("stmt"), thn, al_fx_add(lvl, int64_t{1})}, after),
        mode,
        env,
        stbl,
        lang,
        al_cons(hdr, acc)
      );
    } else {
      const auto clauses = al_at_c<1>(fr);
      const auto lvl = al_at_c<2>(fr);
      const auto is_first = al_at_c<3>(fr);
      if (!al_is_pair(clauses)) {
        const auto tail = [&]() -> AlVal {
          if (!(al_equal(mode, "void"))) {
            const auto pad = xar_lang_indent(lang, lvl);
            const auto ret_s = xar_emit_ret_str(xar_lit_nil(lang), mode, al_fx_add(lvl, int64_t{1}), lang);
            if (al_equal(lang, "py")) {
              if (al_truthy(is_first)) {
                return xar_emit_ret_str(xar_lit_nil(lang), mode, lvl, lang);
              } else {
                return al_cat(pad, "else:\n", ret_s);
              }
            } else {
              if (al_truthy(is_first)) {
                return xar_emit_ret_str(xar_lit_nil(lang), mode, lvl, lang);
              } else {
                return al_cat(pad, "} else {\n", ret_s, pad, "}\n");
              }
            }
          } else if (al_truthy(is_first) || al_equal(lang, "py")) {
            return "";
          } else {
            return al_cat(xar_lang_indent(lang, lvl), "}\n");
          }
        }();
        return xar_render_ifcond_loop(
          rem,
          mode,
          env,
          stbl,
          lang,
          al_if((al_len(tail) == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(tail, acc); })
        );
      } else {
        const auto cl = al_head(clauses);
        const auto crem = al_tail(clauses);
        if (!al_is_pair(cl)) {
          return xar_render_ifcond_loop(
            al_cons(std::vector<AlVal>{al_sym("cond-chain"), crem, lvl, is_first}, rem),
            mode,
            env,
            stbl,
            lang,
            acc
          );
        } else {
          const auto tst = al_head(cl);
          const auto body = al_if(al_is_null(al_tail(cl)), [&]() { return al_list(tst); }, [&]() { return al_tail(cl); });
          const auto is_else = ((al_eq(tst, true) && al_is_null(al_get(xar_env_rmap(env), "t"))) ||
            (al_is_pair(tst) &&
              al_eq(al_head(tst), al_sym("quote")) &&
              al_eq(al_head(al_tail(tst)), true)));
          const auto pad = xar_lang_indent(lang, lvl);
          if (al_truthy(is_else)) {
            if (al_truthy(is_first)) {
              return xar_render_ifcond_loop(xar_ifcond_push_body(body, lvl, rem), mode, env, stbl, lang, acc);
            } else {
              const auto hdr = al_if(al_equal(lang, "py"), [&]() { return al_cat(pad, "else:\n"); }, [&]() { return al_cat(pad, "} else {\n"); });
              const auto r1 = al_if(al_equal(lang, "py"), [&]() { return rem; }, [&]() { return al_cons(std::vector<AlVal>{al_sym("raw"), al_cat(pad, "}\n")}, rem); });
              return xar_render_ifcond_loop(
                xar_ifcond_push_body(body, al_fx_add(lvl, int64_t{1}), r1),
                mode,
                env,
                stbl,
                lang,
                al_cons(hdr, acc)
              );
            }
          } else {
            const auto cstr = xar_render_cond(tst, env, stbl, lang);
            const auto hdr = xar_fmt_if_hdr(
              pad,
              [&]() -> AlVal {
                if (al_truthy(is_first)) {
                  return "if";
                } else if (al_equal(lang, "py")) {
                  return "elif";
                } else {
                  return "} else if";
                }
              }(),
              cstr,
              lang
            );
            return xar_render_ifcond_loop(
              xar_ifcond_push_body(
                body,
                al_fx_add(lvl, int64_t{1}),
                al_cons(std::vector<AlVal>{al_sym("cond-chain"), crem, lvl, nullptr}, rem)
              ),
              mode,
              env,
              stbl,
              lang,
              al_cons(hdr, acc)
            );
          }
        }
      }
    }
  }
}

/// If / Cond statement renderer (with elif / else if flattening!)
/// Render nested `(if c a (if c2 b d))` statements as flat `if`/`elif`/`else` (or `if`/`else
/// if`/`else`) chains in O(1) stack and O(N) time.
[[nodiscard]] AlVal xar_render_if_chain(auto tst, auto thn, auto els, auto mode, auto lvl, auto env, auto stbl, auto lang, auto is_first, auto acc) {
  return xar_render_ifcond_loop(
    al_list(std::vector<AlVal>{al_sym("if-chain"), tst, thn, els, lvl, is_first}),
    mode,
    env,
    stbl,
    lang,
    acc
  );
}

/// Lower a statement-position `(cond ...)` into a flat `if`/`elif`/`else` chain, treating `(t ...)` as
/// the final `else` branch in O(1) stack and O(N) time.
[[nodiscard]] AlVal xar_render_cond_chain(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto lang, auto is_first, auto acc) {
  return xar_render_ifcond_loop(
    al_list(std::vector<AlVal>{al_sym("cond-chain"), clauses, lvl, is_first}),
    mode,
    env,
    stbl,
    lang,
    acc
  );
}

/// `case` statement helpers
/// Check whether a `case` key is a literal (`nil`, `t`, integer, finite f64, or string) directly
/// expressible in Python/Rust native `match`.
[[nodiscard]] AlVal xar_py_lit_key_p(auto k) {
  return al_or(
    al_is_null(k),
    [&]() -> AlVal {
      return al_or(
        al_eq(k, true),
        [&]() -> AlVal {
          return al_or(
            al_is_int(k),
            [&]() -> AlVal {
              return al_or(xar_finite_f64_p(k), [&]() -> AlVal { return al_is_str(k); });
            }
          );
        }
      );
    }
  );
}

/// Check whether every key in a multi-key `case` clause is a native-matchable literal.
[[nodiscard]] AlVal xar_py_lit_keys_p(auto ks) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_is_pair(ks) && al_truthy(xar_py_lit_key_p(al_head(ks)))) {
    return xar_py_lit_keys_p(al_tail(ks));
  } else {
    return nullptr;
  }
}

/// Verify that a `case` form can emit native Python/Rust `match` (all literal keys, non-empty key
/// lists, default only in last position).
[[nodiscard]] AlVal xar_py_case_match_ok_p(auto clauses) {
  if (al_is_null(clauses)) {
    return true;
  } else if (!al_is_pair(clauses)) {
    return nullptr;
  } else {
    const auto cl = al_head(clauses);
    if (!al_is_pair(cl)) {
      return nullptr;
    } else {
      const auto kpat = al_head(cl);
      if (al_truthy(xar_case_default_p(kpat))) {
        return al_is_null(al_tail(clauses));
      } else if (al_is_null(kpat)) {
        return nullptr;
      } else if (al_is_pair(kpat)) {
        return al_and(
          (!al_is_null(kpat)),
          [&]() -> AlVal {
            return al_and(
              xar_py_lit_keys_p(kpat),
              [&]() -> AlVal {
                return xar_py_case_match_ok_p(al_tail(clauses));
              }
            );
          }
        );
      } else {
        return al_and(
          xar_py_lit_key_p(kpat),
          [&]() -> AlVal {
            return xar_py_case_match_ok_p(al_tail(clauses));
          }
        );
      }
    }
  }
}

/// Render a single literal `case` key into a Python `match` pattern token.
[[nodiscard]] AlVal xar_py_lit_pat_str(auto k) {
  if (al_is_null(k)) {
    return "None";
  } else if (al_eq(k, true)) {
    return "True";
  } else if (al_is_int(k) || al_is_f64(k)) {
    return xar_num_lit(k, "py");
  } else if (al_is_str(k)) {
    return xar_escape_str(k);
  } else {
    return "_";
  }
}

/// Join multiple literal `case` keys into a Python `k1 | k2` OR-pattern.
[[nodiscard]] AlVal xar_py_lit_pat_list(auto ks, auto acc) {
  if (!al_is_pair(ks)) {
    return al_string_join(al_reverse(acc), " | ");
  } else {
    return xar_py_lit_pat_list(al_tail(ks), al_cons(xar_py_lit_pat_str(al_head(ks)), acc));
  }
}

/// Emit Python 3.10+ `case` clauses for a literal-key `(case ...)`, adding a `case _: return None`
/// default in value modes.
[[nodiscard]] AlVal xar_render_py_case_match(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto has_else, auto acc) {
  if (!al_is_pair(clauses)) {
    const auto acc2 = al_if(((!al_truthy(has_else)) && (!(al_equal(mode, "void")))), [&]() { return al_cons(al_cat(xar_indent(lvl), "case _:\n", xar_emit_ret_str("None", mode, al_fx_add(lvl, int64_t{1}), "py")), acc); }, [&]() { return acc; });
    return al_bytes_concat(al_reverse(acc2));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_render_py_case_match(rem, mode, lvl, env, stbl, has_else, acc);
    } else {
      const auto kpat = al_head(cl);
      const auto body = al_if(al_is_null(al_tail(cl)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(cl); });
      const auto is_else = xar_case_default_p(kpat);
      const auto pstr = al_if(al_truthy(is_else), [&]() { return "_"; }, [&]() { return xar_py_lit_pat_list(xar_case_keys(kpat), nullptr); });
      const auto hdr = al_cat(xar_indent(lvl), "case ", pstr, ":\n");
      const auto bstr = xar_render_stmts(body, mode, al_fx_add(lvl, int64_t{1}), env, stbl, "py", nullptr);
      return xar_render_py_case_match(
        rem,
        mode,
        lvl,
        env,
        stbl,
        al_or(has_else, [&]() -> AlVal { return is_else; }),
        al_cons(bstr, al_cons(hdr, acc))
      );
    }
  }
}

/// Lower `(case ...)` into an `if`/`elif`/`else` chain when keys include symbols, empty key lists, or
/// a non-final default clause.
[[nodiscard]] AlVal xar_render_case_if(auto kvar, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto lang, auto first, auto acc) {
  if (!al_is_pair(clauses)) {
    if (!(al_equal(mode, "void"))) {
      const auto pad = xar_lang_indent(lang, lvl);
      if (al_equal(lang, "py")) {
        const auto tail = al_if(al_truthy(first), [&]() { return xar_emit_ret_str("None", mode, lvl, lang); }, [&]() { return al_cat(pad, "else:\n", xar_emit_ret_str("None", mode, al_fx_add(lvl, int64_t{1}), lang)); });
        return al_bytes_concat(al_reverse(al_cons(tail, acc)));
      } else {
        const auto tail = al_if(al_truthy(first), [&]() { return xar_emit_ret_str(xar_t12_case_fallback(lang), mode, lvl, lang); }, [&]() { return al_cat(pad, "} else {\n", xar_emit_ret_str(xar_t12_case_fallback(lang), mode, al_fx_add(lvl, int64_t{1}), lang), pad, "}\n"); });
        return al_bytes_concat(al_reverse(al_cons(tail, acc)));
      }
    } else if (al_truthy(first) || al_equal(lang, "py")) {
      return al_bytes_concat(al_reverse(acc));
    } else {
      return al_bytes_concat(al_reverse(al_cons(al_cat(xar_lang_indent(lang, lvl), "}\n"), acc)));
    }
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_render_case_if(kvar, rem, mode, lvl, env, stbl, lang, first, acc);
    } else {
      const auto kpat = al_head(cl);
      const auto body = al_if(al_is_null(al_tail(cl)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(cl); });
      const auto is_else = xar_case_default_p(kpat);
      const auto pad = xar_lang_indent(lang, lvl);
      if (al_truthy(is_else)) {
        if (al_truthy(first)) {
          const auto b0 = xar_render_stmts(body, mode, lvl, env, stbl, lang, nullptr);
          return al_bytes_concat(al_reverse(al_cons(b0, acc)));
        } else {
          const auto hdr = al_if(al_equal(lang, "py"), [&]() { return al_cat(pad, "else:\n"); }, [&]() { return al_cat(pad, "} else {\n"); });
          const auto bstr = xar_render_stmts(body, mode, al_fx_add(lvl, int64_t{1}), env, stbl, lang, nullptr);
          const auto acc2 = al_cons(bstr, al_cons(hdr, acc));
          if (al_equal(lang, "py")) {
            return al_bytes_concat(al_reverse(acc2));
          } else {
            return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "}\n"), acc2)));
          }
        }
      } else {
        const auto keys = xar_case_keys(kpat);
        const auto eq_op = (al_truthy(xar_str_eq2(lang, "js", "ts")) ? " === " : " == ");
        const auto or_op = (al_equal(lang, "py") ? " or " : " || ");
        const auto cond_s = al_if(al_is_null(keys), [&]() { return xar_lit_false(lang); }, [&]() { return xar_case_if_cond(kvar, keys, eq_op, or_op, lang, nullptr); });
        const auto hdr = [&]() -> AlVal {
          if (al_equal(lang, "py")) {
            return al_cat(pad, (al_truthy(first) ? "if " : "elif "), cond_s, ":\n");
          } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
            return al_cat(pad, (al_truthy(first) ? "if (" : "} else if ("), cond_s, ") {\n");
          } else {
            return al_cat(pad, (al_truthy(first) ? "if " : "} else if "), cond_s, " {\n");
          }
        }();
        const auto bstr = xar_render_stmts(body, mode, al_fx_add(lvl, int64_t{1}), env, stbl, lang, nullptr);
        return xar_render_case_if(
          kvar,
          rem,
          mode,
          lvl,
          env,
          stbl,
          lang,
          nullptr,
          al_cons(bstr, al_cons(hdr, acc))
        );
      }
    }
  }
}

/// Build a disjunction of equality checks (`k == key1 or k == key2`) for a `case`-as-`if` clause.
[[nodiscard]] AlVal xar_case_if_cond(auto kvar, auto keys, auto eq_op, auto or_op, auto lang, auto acc) {
  if (!al_is_pair(keys)) {
    return al_string_join(al_reverse(acc), or_op);
  } else {
    const auto chk = al_if(al_equal(lang, "py"), [&]() { return al_cat("al_equal(", kvar, ", ", xar_render_quote(al_head(keys), lang), ")"); }, [&]() { return al_cat(kvar, eq_op, xar_render_quote(al_head(keys), lang)); });
    return xar_case_if_cond(kvar, al_tail(keys), eq_op, or_op, lang, al_cons(chk, acc));
  }
}

/// Emit stacked JS/TS `case <quoted-key>:` labels for a multi-key `case` branch.
[[nodiscard]] AlVal xar_js_switch_labels(auto keys, auto pad, auto lang, auto acc) {
  if (!al_is_pair(keys)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_js_switch_labels(
      al_tail(keys),
      pad,
      lang,
      al_cons(al_cat(pad, "case ", xar_render_quote(al_head(keys), lang), ":\n"), acc)
    );
  }
}

/// Emit JS/TS `switch` cases, dropping unreachable clauses after `else`/`t` so JS `default:` semantics
/// match Alien's ordered dispatch.
[[nodiscard]] AlVal xar_render_js_switch(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto lang, auto has_def, auto acc) {
  if (!al_is_pair(clauses)) {
    const auto acc2 = al_if(((!al_truthy(has_def)) && al_equal(mode, "ret")), [&]() { return al_cons(al_cat(xar_lang_indent(lang, lvl), "default: {\n", xar_lang_indent(lang, al_fx_add(lvl, int64_t{1})), "return null;\n", xar_lang_indent(lang, lvl), "}\n"), acc); }, [&]() { return acc; });
    return al_bytes_concat(al_reverse(acc2));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_render_js_switch(rem, mode, lvl, env, stbl, lang, has_def, acc);
    } else {
      const auto kpat = al_head(cl);
      const auto body = al_if(al_is_null(al_tail(cl)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(cl); });
      const auto is_else = xar_case_default_p(kpat);
      const auto pad = xar_lang_indent(lang, lvl);
      const auto keys = al_if(al_truthy(is_else), [&]() { return nullptr; }, [&]() { return xar_case_keys(kpat); });
      if ((!al_truthy(is_else)) && al_is_null(keys)) {
        return xar_render_js_switch(rem, mode, lvl, env, stbl, lang, has_def, acc);
      } else if (al_truthy(is_else) && al_truthy(has_def)) {
        return xar_render_js_switch(nullptr, mode, lvl, env, stbl, lang, has_def, acc);
      } else {
        const auto lbls = al_if(al_truthy(is_else), [&]() { return al_cat(pad, "default:\n"); }, [&]() { return xar_js_switch_labels(keys, pad, lang, nullptr); });
        const auto open = al_cat(pad, "{\n");
        const auto bstr = xar_render_stmts(body, mode, al_fx_add(lvl, int64_t{1}), env, stbl, lang, nullptr);
        const auto brk = al_if((al_equal(mode, "void") && (!al_truthy(is_else))), [&]() { return al_cat(xar_lang_indent(lang, al_fx_add(lvl, int64_t{1})), "break;\n"); }, [&]() { return ""; });
        const auto cls = al_cat(pad, "}\n");
        return xar_render_js_switch(
          al_if(al_truthy(is_else), [&]() { return nullptr; }, [&]() { return rem; }),
          mode,
          lvl,
          env,
          stbl,
          lang,
          al_or(has_def, [&]() -> AlVal { return is_else; }),
          al_cons(cls, al_cons(brk, al_cons(bstr, al_cons(open, al_cons(lbls, acc)))))
        );
      }
    }
  }
}

/// Python PEP 634 `case 0:` / `case 1:` matches bool (`False`/`True`) and floats (`0.0`/`1.0`),
/// so only use Python `match` for `case` when no numeric literal keys are present; otherwise use al_equal if-chain.
[[nodiscard]] AlVal xar_py_case_no_num_key_p(auto k) {
  return (al_is_null(k) || al_eq(k, true) || al_is_str(k));
}

[[nodiscard]] AlVal xar_py_case_no_num_keys_p(auto ks) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_is_pair(ks) && al_truthy(xar_py_case_no_num_key_p(al_head(ks)))) {
    return xar_py_case_no_num_keys_p(al_tail(ks));
  } else {
    return nullptr;
  }
}

[[nodiscard]] AlVal xar_py_case_match_safe_p(auto clauses) {
  if (al_is_null(clauses)) {
    return true;
  } else if (!al_is_pair(clauses)) {
    return nullptr;
  } else {
    const auto cl = al_head(clauses);
    if (!al_is_pair(cl)) {
      return nullptr;
    } else {
      const auto kpat = al_head(cl);
      if (al_truthy(xar_case_default_p(kpat))) {
        return al_is_null(al_tail(clauses));
      } else if (al_is_null(kpat)) {
        return nullptr;
      } else if (al_is_pair(kpat)) {
        return al_and(
          xar_py_case_no_num_keys_p(kpat),
          [&]() -> AlVal {
            return xar_py_case_match_safe_p(al_tail(clauses));
          }
        );
      } else {
        return al_and(
          xar_py_case_no_num_key_p(kpat),
          [&]() -> AlVal {
            return xar_py_case_match_safe_p(al_tail(clauses));
          }
        );
      }
    }
  }
}

/// Dispatch statement-position `(case ...)` to native Python/Rust `match`, JS/TS `switch`, or an
/// `if`/`elif` fallback.
[[nodiscard]] AlVal xar_render_case_stmt(auto key, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto lang) {
  const auto kstr = xar_render_expr(key, env, stbl, lang);
  const auto pad = xar_lang_indent(lang, lvl);
  if (al_equal(lang, "py")) {
    if (al_truthy(xar_py_case_match_safe_p(clauses))) {
      return al_cat(pad, "match ", kstr, ":\n", xar_render_py_case_match(
        clauses,
        mode,
        al_fx_add(lvl, int64_t{1}),
        env,
        stbl,
        nullptr,
        nullptr
      ));
    } else {
      const auto [kv, env2] = xar_env_alloc(al_sym("__xar_case_k"), env, "py", true);
      return al_cat(pad, kv, " = ", kstr, "\n", xar_render_case_if(kv, clauses, mode, lvl, env2, stbl, "py", true, nullptr));
    }
  } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    return al_cat(pad, "switch (", kstr, ") {\n", xar_render_js_switch(
      clauses,
      mode,
      al_fx_add(lvl, int64_t{1}),
      env,
      stbl,
      lang,
      nullptr,
      nullptr
    ), pad, "}\n");
  } else {
    if (al_truthy(xar_py_case_match_ok_p(clauses))) {
      return al_cat(pad, "match ", kstr, " {\n", xar_render_rust_case_match(
        clauses,
        mode,
        al_fx_add(lvl, int64_t{1}),
        env,
        stbl,
        nullptr,
        nullptr
      ), pad, "}\n");
    } else {
      const auto [kv, env2] = xar_env_alloc(al_sym("__xar_case_k"), env, "rust", true);
      return al_cat(pad, "let ", kv, " = ", kstr, ";\n", xar_render_case_if(kv, clauses, mode, lvl, env2, stbl, "rust", true, nullptr));
    }
  }
}

/// Render a single literal `case` key into a Rust `match` pattern token.
[[nodiscard]] AlVal xar_rust_lit_pat_str(auto k) {
  if (al_is_null(k)) {
    return "None";
  } else if (al_eq(k, true)) {
    return "true";
  } else if (al_is_int(k) || al_is_f64(k)) {
    return xar_num_lit(k, "rust");
  } else if (al_is_str(k)) {
    return xar_escape_str(k);
  } else {
    return "_";
  }
}

/// Join multiple literal `case` keys into a Rust `k1 | k2` pattern.
[[nodiscard]] AlVal xar_rust_lit_pat_list(auto ks, auto acc) {
  if (!al_is_pair(ks)) {
    return al_string_join(al_reverse(acc), " | ");
  } else {
    return xar_rust_lit_pat_list(al_tail(ks), al_cons(xar_rust_lit_pat_str(al_head(ks)), acc));
  }
}

/// Emit Rust `match` arms for a literal-key `(case ...)`, appending an exhaustive `_ =>` arm when no
/// default clause exists.
[[nodiscard]] AlVal xar_render_rust_case_match(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto has_else, auto acc) {
  if (!al_is_pair(clauses)) {
    const auto acc2 = al_if((!al_truthy(has_else)), [&]() { return al_cons(al_cat(xar_indent(lvl), "_ => ", (al_equal(mode, "ret") ? "None,\n" : "{},\n")), acc); }, [&]() { return acc; });
    return al_bytes_concat(al_reverse(acc2));
  } else {
    const auto cl = al_head(clauses);
    const auto rem = al_tail(clauses);
    if (!al_is_pair(cl)) {
      return xar_render_rust_case_match(rem, mode, lvl, env, stbl, has_else, acc);
    } else {
      const auto kpat = al_head(cl);
      const auto body = al_if(al_is_null(al_tail(cl)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(cl); });
      const auto is_else = xar_case_default_p(kpat);
      const auto pstr = al_if(al_truthy(is_else), [&]() { return "_"; }, [&]() { return xar_rust_lit_pat_list(xar_case_keys(kpat), nullptr); });
      const auto pad = xar_indent(lvl);
      const auto hdr = al_cat(pad, pstr, " => {\n");
      const auto bstr = xar_render_stmts(body, mode, al_fx_add(lvl, int64_t{1}), env, stbl, "rust", nullptr);
      const auto cls = al_cat(pad, "}\n");
      return xar_render_rust_case_match(
        rem,
        mode,
        lvl,
        env,
        stbl,
        al_or(has_else, [&]() -> AlVal { return is_else; }),
        al_cons(cls, al_cons(bstr, al_cons(hdr, acc)))
      );
    }
  }
}

/// Render `match` clauses against an already-bound scrutinee variable, choosing native `match` or
/// `if`-chain per target.
[[nodiscard]] AlVal xar_render_match_clauses_on_var(auto mv, auto clauses, auto mode, auto lvl, auto env2, auto stbl, auto lang, auto is_adt) {
  if (al_equal(lang, "py")) {
    if (al_truthy(xar_py_match_all_ok_in_p(clauses, env2, stbl))) {
      return al_cat(xar_lang_indent(lang, lvl), "match ", mv, ":\n", xar_render_py_match_clauses(
        clauses,
        mode,
        al_fx_add(lvl, int64_t{1}),
        env2,
        stbl,
        is_adt,
        nullptr
      ));
    } else {
      return xar_render_if_match_clauses(
        mv,
        clauses,
        mode,
        lvl,
        env2,
        stbl,
        "py",
        true,
        is_adt,
        nullptr
      );
    }
  } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    return xar_render_if_match_clauses(
      mv,
      clauses,
      mode,
      lvl,
      env2,
      stbl,
      lang,
      true,
      is_adt,
      nullptr
    );
  } else if (al_truthy(xar_rust_match_all_ok_in_p(clauses, env2, stbl))) {
    return al_cat(xar_lang_indent(lang, lvl), "match ", mv, " {\n", xar_render_rust_match_clauses(
      clauses,
      mode,
      al_fx_add(lvl, int64_t{1}),
      env2,
      stbl,
      is_adt,
      nullptr,
      nullptr
    ), xar_lang_indent(lang, lvl), "}\n");
  } else {
    return xar_render_if_match_clauses(
      mv,
      clauses,
      mode,
      lvl,
      env2,
      stbl,
      "rust",
      true,
      is_adt,
      nullptr
    );
  }
}

/// Evaluate a `match` scrutinee once and dispatch its clauses to Python `match`, Rust `match`, or a
/// JS/TS/fallback `if`-chain.
[[nodiscard]] AlVal xar_render_match_stmt(auto scrut, auto clauses, auto mode, auto lvl, auto env, auto stbl, auto lang) {
  const auto sstr = xar_render_expr(scrut, env, stbl, lang);
  const auto pad = xar_lang_indent(lang, lvl);
  const auto is_adt = xar_match_adt_in_p(clauses, env, stbl);
  if (al_equal(lang, "py")) {
    if (al_truthy(xar_py_match_all_ok_in_p(clauses, env, stbl))) {
      return al_cat(pad, "match ", sstr, ":\n", xar_render_py_match_clauses(
        clauses,
        mode,
        al_fx_add(lvl, int64_t{1}),
        env,
        stbl,
        is_adt,
        nullptr
      ));
    } else {
      const auto [mv, env2] = xar_env_alloc(al_sym("__xar_m"), env, "py", true);
      return al_cat(pad, mv, " = ", sstr, "\n", xar_render_if_match_clauses(
        mv,
        clauses,
        mode,
        lvl,
        env2,
        stbl,
        "py",
        true,
        is_adt,
        nullptr
      ));
    }
  } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
    const auto [mv, env2] = xar_env_alloc(al_sym("__xar_m"), env, lang, true);
    return al_cat(pad, "const ", mv, " = ", sstr, ";\n", xar_render_if_match_clauses(
      mv,
      clauses,
      mode,
      lvl,
      env2,
      stbl,
      lang,
      true,
      is_adt,
      nullptr
    ));
  } else if (al_truthy(xar_rust_match_all_ok_in_p(clauses, env, stbl))) {
    const auto stbl_m = al_if(((!al_is_null(stbl)) && (al_has(stbl, "__cur_bounds") || al_has(stbl, "__has_traits"))), [&]() { return al_put(stbl, "__cur_match_scrut_ty", xar_infer_arg_ty(scrut, stbl)); }, [&]() { return stbl; });
    return al_cat(pad, "match ", sstr, " {\n", xar_render_rust_match_clauses(
      clauses,
      mode,
      al_fx_add(lvl, int64_t{1}),
      env,
      stbl_m,
      is_adt,
      nullptr,
      nullptr
    ), pad, "}\n");
  } else {
    const auto [mv, env2] = xar_env_alloc(al_sym("__xar_m"), env, "rust", true);
    const auto stbl_m = al_if(((!al_is_null(stbl)) && (al_has(stbl, "__cur_bounds") || al_has(stbl, "__has_traits"))), [&]() { return al_put(stbl, "__cur_match_scrut_ty", xar_infer_arg_ty(scrut, stbl)); }, [&]() { return stbl; });
    return al_cat(pad, "let ", mv, " = ", sstr, ";\n", xar_render_if_match_clauses(
      mv,
      clauses,
      mode,
      lvl,
      env2,
      stbl_m,
      "rust",
      true,
      is_adt,
      nullptr
    ));
  }
}

/// Render an actor `(recv-match ...)` statement using `recv()` or `recv_timeout(...)` with optional
/// `:after` timeout handling.
[[nodiscard]] AlVal xar_render_recv_match_stmt(auto clauses, auto mode, auto lvl, auto env, auto stbl, auto lang) {
  const auto [pcls, has_after, to_e, abody] = xar_split_recv_clauses(clauses, nullptr);
  const auto pad = xar_lang_indent(lang, lvl);
  const auto is_adt = xar_match_adt_in_p(pcls, env, stbl);
  const auto stbl_r = al_if(al_equal(lang, "rust"), [&]() { return xar_stbl_clear_match_scrut(stbl); }, [&]() { return stbl; });
  if (!al_truthy(has_after)) {
    const auto [mv, env2] = xar_env_alloc(al_sym("__xar_msg"), env, lang, true);
    if (al_equal(lang, "py")) {
      return al_cat(pad, mv, " = recv()  # recv-match\n", al_if(al_is_null(pcls), [&]() { return xar_emit_pass(mode, lvl, lang); }, [&]() { return xar_render_match_clauses_on_var(mv, pcls, mode, lvl, env2, stbl, lang, is_adt); }));
    } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
      return al_cat(pad, "const ", mv, " = recv(); // recv-match\n", al_if(al_is_null(pcls), [&]() { return xar_emit_pass(mode, lvl, lang); }, [&]() { return xar_render_match_clauses_on_var(mv, pcls, mode, lvl, env2, stbl, lang, is_adt); }));
    } else {
      return al_cat(pad, "let ", mv, " = recv(); // recv-match\n", al_if(al_is_null(pcls), [&]() { return xar_emit_pass(mode, lvl, lang); }, [&]() { return xar_render_match_clauses_on_var(mv, pcls, mode, lvl, env2, stbl_r, lang, is_adt); }));
    }
  } else {
    const auto [msgv, env1] = xar_env_alloc(al_sym("__xar_msg"), env, lang, true);
    const auto [mv, env2] = xar_env_alloc(al_sym("__xar_m"), env1, lang, true);
    const auto tstr = xar_render_expr(to_e, env, stbl, lang);
    const auto pad1 = xar_lang_indent(lang, al_fx_add(lvl, int64_t{1}));
    const auto astr = xar_render_stmts(abody, mode, al_fx_add(lvl, int64_t{1}), env1, stbl, lang, nullptr);
    const auto mstr = [&]() -> AlVal {
      if (al_is_null(pcls)) {
        return xar_emit_pass(mode, al_fx_add(lvl, int64_t{1}), lang);
      } else {
        return xar_render_match_clauses_on_var(
          mv,
          pcls,
          mode,
          al_fx_add(lvl, int64_t{1}),
          env2,
          stbl_r,
          lang,
          is_adt
        );
      }
    }();
    if (al_equal(lang, "py")) {
      return al_cat(pad, msgv, " = recv_timeout(", tstr, ")  # recv-match\n", pad, "if ", msgv, " is None:\n", astr, pad, "else:\n", al_if(al_is_null(pcls), [&]() { return ""; }, [&]() { return al_cat(pad1, mv, " = ", msgv, "[1]\n"); }), mstr);
    } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
      return al_cat(pad, "const ", msgv, " = recvTimeout(", tstr, "); // recv-match\n", pad, "if (", msgv, " === null) {\n", astr, pad, "} else {\n", al_if(al_is_null(pcls), [&]() { return ""; }, [&]() { return al_cat(pad1, "const ", mv, " = ", msgv, "[1];\n"); }), mstr, pad, "}\n");
    } else {
      const auto astr2 = xar_render_stmts(abody, mode, al_fx_add(lvl, int64_t{2}), env1, stbl, "rust", nullptr);
      const auto mstr2 = [&]() -> AlVal {
        if (al_is_null(pcls)) {
          return xar_emit_pass(mode, al_fx_add(lvl, int64_t{2}), lang);
        } else {
          return xar_render_match_clauses_on_var(
            mv,
            pcls,
            mode,
            al_fx_add(lvl, int64_t{2}),
            env2,
            stbl_r,
            "rust",
            is_adt
          );
        }
      }();
      const auto pad2 = xar_lang_indent(lang, al_fx_add(lvl, int64_t{2}));
      return al_cat(pad, "let ", msgv, " = recv_timeout(", tstr, "); // recv-match\n", pad, "match ", msgv, " {\n", pad1, "None => {\n", astr2, pad1, "}\n", pad1, "Some(", mv, ") => {\n", al_if(al_is_null(pcls), [&]() { return pad2; }, [&]() { return ""; }), mstr2, pad1, "}\n", pad, "}\n");
    }
  }
}

/// Return true if any statement in a sequence emits block-level local declarations.
[[nodiscard]] AlVal xar_stmts_any_need_block_p(auto xs, auto wrap_arena) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_truthy(xar_stmt_needs_block_p(al_head(xs), wrap_arena))) {
    return true;
  } else {
    return xar_stmts_any_need_block_p(al_tail(xs), wrap_arena);
  }
}

/// Return true when B is a valid 2-element `(var expr)` binding pair with a binder symbol.
// local
[[nodiscard]] bool xar_monadic_pair_bnd_p(auto b) {
  return (al_is_pair(b) &&
    al_is_pair(al_tail(b)) &&
    al_is_null(al_tail(al_tail(b))) &&
    al_is_sym(al_head(b)) &&
    (!al_is_null(al_head(b))) &&
    (!(al_eq(al_head(b), true))));
}

/// Return true when BNDS is a proper list of valid `(var expr)` binding pairs.
// local
[[nodiscard]] bool xar_monadic_pair_bnds_p(auto bnds) {
  if (al_is_null(bnds)) {
    return true;
  } else if (al_is_pair(bnds) && xar_monadic_pair_bnd_p(al_head(bnds))) {
    return xar_monadic_pair_bnds_p(al_tail(bnds));
  } else {
    return false;
  }
}

/// Parse `(let-result|let-some [(C1 C2)] ((v e) ...) body...)`, returning `(values ok bnds body)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_monadic_parse_adt_let(auto args) {
  if (!al_is_pair(args)) {
    return std::make_tuple(nullptr, nullptr, nullptr);
  } else {
    const auto a0 = al_head(args);
    const auto rem = al_tail(args);
    const auto has_ctors = (al_is_pair(a0) &&
      al_is_pair(al_tail(a0)) &&
      al_is_null(al_tail(al_tail(a0))) &&
      al_is_sym(al_head(a0)) &&
      (!al_is_null(al_head(a0))) &&
      (!(al_eq(al_head(a0), true))) &&
      al_is_sym(al_head(al_tail(a0))) &&
      (!al_is_null(al_head(al_tail(a0)))) &&
      (!(al_eq(al_head(al_tail(a0)), true))));
    if (al_truthy(has_ctors)) {
      if (al_is_pair(rem) &&
        al_is_pair(al_tail(rem)) &&
        al_truthy(xar_proper_list_p(al_tail(rem))) &&
        xar_monadic_pair_bnds_p(al_head(rem))) {
        return std::make_tuple(true, al_head(rem), al_tail(rem));
      } else {
        return std::make_tuple(nullptr, nullptr, nullptr);
      }
    } else if (al_is_pair(rem) && al_truthy(xar_proper_list_p(rem)) && xar_monadic_pair_bnds_p(a0)) {
      return std::make_tuple(true, a0, rem);
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  }
}

/// Parse bare or module-qualified `os-let`, `os-try`, `let-result`, or `let-some` forms into `(values kind pfx bnds body)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_monadic_parse(auto expr) {
  if (!(al_is_pair(expr) && al_is_sym(al_head(expr)))) {
    return std::make_tuple("", "", nullptr, nullptr);
  } else {
    const auto [pfx, bare] = xar_bare_head(al_str(al_head(expr)));
    const auto args = al_tail(expr);
    if (al_equal(bare, "os-let")) {
      if (al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_truthy(xar_proper_list_p(al_tail(args))) &&
        xar_monadic_pair_bnds_p(al_head(args))) {
        return std::make_tuple("os-let", pfx, al_head(args), al_tail(args));
      } else {
        return std::make_tuple("", "", nullptr, nullptr);
      }
    } else if (al_equal(bare, "os-try")) {
      if (al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_truthy(xar_proper_list_p(al_tail(args))) &&
        xar_monadic_pair_bnd_p(al_head(args))) {
        return std::make_tuple("os-try", pfx, al_list(al_head(args)), al_tail(args));
      } else {
        return std::make_tuple("", "", nullptr, nullptr);
      }
    } else if (al_truthy(xar_str_eq2(bare, "let-result", "let-some"))) {
      const auto [ok, bnds, body] = xar_monadic_parse_adt_let(args);
      if (al_truthy(ok)) {
        return std::make_tuple(bare, pfx, bnds, body);
      } else {
        return std::make_tuple("", "", nullptr, nullptr);
      }
    } else {
      return std::make_tuple("", "", nullptr, nullptr);
    }
  }
}

/// Return true when EXPR is a structurally valid bare or qualified `os-let`/`os-try`/`let-result`/`let-some` form.
[[nodiscard]] bool xar_monadic_form_p(auto expr) {
  const auto [kind, _pfx, _bnds, _body] = xar_monadic_parse(expr);
  return (al_len(kind) > int64_t{0});
}

/// Format the optional module qualifier prefix (`os::` in Rust, `os.` in Py/JS/TS, or `""` if bare).
// local
[[nodiscard]] std::string xar_monadic_qual(std::string pfx, auto env, std::string lang) {
  if (al_len(pfx) == int64_t{0}) {
    return "";
  } else {
    const auto al = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_aliases(env); });
    const auto ts_al = al_if((al_equal(lang, "ts") && (!al_is_null(al))), [&]() { return al_get(al, al_cat("__ts_alias_", al_string_downcase(pfx))); }, [&]() { return nullptr; });
    const auto q = al_if((!al_is_null(ts_al)), [&]() { return ts_al; }, [&]() { return xar_fmt_mod_path(pfx, lang, xar_env_kw(env)); });
    return al_cat(q, (al_equal(lang, "rust") ? "::" : "."));
  }
}

/// Wrap one rendered monadic RHS expression for `os-let`, `os-try`, `let-result`, or `let-some`.
// local
[[nodiscard]] std::string xar_monadic_wrap_rhs(std::string kind, std::string qual, std::string rstr, std::string lang) {
  if (al_equal(kind, "os-let")) {
    return al_cat(qual, (al_truthy(xar_is_camel(lang)) ? "osStep(" : "os_step("), rstr, ")");
  } else if (al_equal(kind, "os-try")) {
    return al_cat(qual, (al_truthy(xar_is_camel(lang)) ? "osTry(" : "os_try("), rstr, ")");
  } else if (al_equal(lang, "rust")) {
    const auto needs_p = al_or(
      ((al_len(rstr) >= int64_t{3}) && al_string_eq_at(rstr, int64_t{0}, "if ")),
      [&]() -> AlVal {
        return ((al_len(rstr) > int64_t{0}) && (al_at_c<0>(rstr) == int64_t{45}));
      }
    );
    if (al_truthy(needs_p)) {
      return al_cat("(", rstr, ")?");
    } else {
      return al_cat(rstr, "?");
    }
  } else if (al_equal(kind, "let-result")) {
    return al_cat((al_truthy(xar_is_camel(lang)) ? "unwrapOk(" : "unwrap_ok("), rstr, ")");
  } else {
    return al_cat((al_truthy(xar_is_camel(lang)) ? "unwrapSome(" : "unwrap_some("), rstr, ")");
  }
}

/// Allocate a sequential monadic binder, keeping `_` unrenamed in Python/Rust while deduplicating in JS/TS.
// local
[[nodiscard]] AlVal xar_monadic_alloc_var(auto vsym, auto env, std::string lang) {
  const auto dedup = [&]() -> AlVal {
    if (al_is_sym(vsym) &&
      al_equal(al_str(vsym), "_") &&
      (!(al_truthy(xar_str_eq2(lang, "js", "ts"))))) {
      return nullptr;
    } else {
      return true;
    }
  }();
  return xar_env_alloc_wild(vsym, env, lang, dedup);
}

/// Emit the one-line explanatory comment heading a flattened monadic binding block.
// local
[[nodiscard]] std::string xar_monadic_comment(std::string kind, std::string pad, std::string lang) {
  const auto pfx = (al_equal(lang, "py") ? "# " : "// ");
  if (al_equal(kind, "os-let")) {
    return al_cat(pad, pfx, "os-let: sequential kernel requests (exits 1 on capability denial)\n");
  } else if (al_equal(kind, "let-result")) {
    return al_cat(pad, pfx, "let-result: short-circuits on Err\n");
  } else if (al_equal(kind, "let-some")) {
    return al_cat(pad, pfx, "let-some: short-circuits on None\n");
  } else {
    return "";
  }
}

/// Sequentially bind monadic `(var rhs)` pairs in `env` at indentation level `lvl`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_monadic_emit_loop(auto bnds, std::string kind, std::string qual, int64_t lvl, auto env, auto stbl, std::string lang, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(env, al_bytes_concat(al_reverse(acc)));
  } else {
    const auto b = al_head(bnds);
    const auto vsym = al_head(b);
    const auto rhs = al_head(al_tail(b));
    const auto rstr = xar_render_expr(rhs, env, stbl, lang);
    const auto wrapped = xar_monadic_wrap_rhs(kind, qual, rstr, lang);
    const auto [nm, env2] = xar_monadic_alloc_var(vsym, env, lang);
    const auto pad = xar_lang_indent(lang, lvl);
    const auto line = xar_emit_let_line(nm, wrapped, nullptr, nullptr, pad, lang);
    return xar_monadic_emit_loop(
      al_tail(bnds),
      kind,
      qual,
      lvl,
      env2,
      stbl,
      lang,
      al_cons(line, acc)
    );
  }
}

/// Flatten `os-let`, `os-try`, `let-result`, or `let-some` into sequential statements at level `lvl`.
// local
[[nodiscard]] AlVal xar_render_monadic_stmt(auto expr, auto mode, int64_t lvl, auto env, auto stbl, std::string lang, auto acc) {
  const auto [kind, pfx, bnds, body] = xar_monadic_parse(expr);
  const auto qual = xar_monadic_qual(pfx, env, lang);
  const auto pad = xar_lang_indent(lang, lvl);
  const auto cmt = al_if(al_is_null(bnds), [&]() { return ""; }, [&]() { return xar_monadic_comment(kind, pad, lang); });
  const auto [env2, bstr] = xar_monadic_emit_loop(bnds, kind, qual, lvl, env, stbl, lang, nullptr);
  const auto hdr = al_cat(cmt, bstr);
  return xar_render_stmts(
    body,
    mode,
    lvl,
    env2,
    stbl,
    lang,
    al_if((al_len(hdr) == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(hdr, acc); })
  );
}

/// Lower expression-position monadic bindings in Python into nested immediately invoked lambdas.
// local
[[nodiscard]] AlVal xar_py_monadic_expr_loop(auto bnds, std::string kind, std::string qual, auto body, auto env, auto stbl) {
  if (al_is_null(bnds)) {
    return xar_render_progn_expr(body, env, stbl, "py");
  } else {
    const auto b = al_head(bnds);
    const auto vsym = al_head(b);
    const auto rhs = al_head(al_tail(b));
    const auto rstr = xar_render_expr(rhs, env, stbl, "py");
    const auto wrapped = xar_monadic_wrap_rhs(kind, qual, rstr, "py");
    const auto [nm, env2] = xar_env_alloc_wild(vsym, env, "py", true);
    const auto inner = xar_py_monadic_expr_loop(al_tail(bnds), kind, qual, body, env2, stbl);
    return xar_py_fmt_iife_lambda(nm, inner, wrapped);
  }
}

/// Lower expression-position `os-let`/`os-try`/`let-result`/`let-some` in Python via nested lambdas.
[[nodiscard]] AlVal xar_py_monadic_expr(auto expr, auto env, auto stbl) {
  const auto [kind, pfx, bnds, body] = xar_monadic_parse(expr);
  return xar_py_monadic_expr_loop(bnds, kind, xar_monadic_qual(pfx, env, "py"), body, env, stbl);
}

/// Return true when a non-tail statement emits block-level local declarations that need `{ ... }`
/// scoping in brace-delimited targets (JS/TS/Rust/Go) to avoid duplicate bindings across siblings.
[[nodiscard]] AlVal xar_stmt_needs_block_p(auto expr, auto wrap_arena) {
  if (al_is_pair(expr) && al_is_sym(al_head(expr))) {
    const auto hn = al_str(al_head(expr));
    if (al_equal(hn, "let") ||
      al_equal(hn, "par-let") ||
      al_equal(hn, "let*") ||
      al_equal(hn, "mv-let") ||
      al_equal(hn, "bind") ||
      al_equal(hn, "->>") ||
      al_equal(hn, "match") ||
      al_equal(hn, "case") ||
      al_equal(hn, "recv-match") ||
      xar_monadic_form_p(expr)) {
      return true;
    } else if (al_equal(hn, "progn")) {
      return xar_stmts_any_need_block_p(al_tail(expr), wrap_arena);
    } else if (al_truthy(wrap_arena) && al_equal(hn, "with-arena")) {
      return xar_stmts_any_need_block_p(al_tail(expr), wrap_arena);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Emit the arena annotation and target-specific block while preserving return mode.
// local
[[nodiscard]] std::string xar_render_stmt_arena(auto args, auto mode, int64_t lvl, auto env, auto stbl, std::string lang, XarStrlist acc) {
  const auto pad = xar_lang_indent(lang, lvl);
  const auto cbody = al_if(al_is_null(args), [&]() { return al_list(nullptr); }, [&]() { return args; });
  if (al_equal(lang, "py")) {
    return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "# with-arena\n", xar_render_stmts(cbody, mode, lvl, env, stbl, "py", nullptr)), acc)));
  } else if (al_truthy(xar_str_eq2(lang, "js", "ts")) && (!(al_equal(mode, "result")))) {
    const auto pad1 = xar_lang_indent(lang, al_fx_add(lvl, int64_t{1}));
    const auto bstr = xar_render_stmts(cbody, mode, al_fx_add(lvl, int64_t{1}), env, stbl, lang, nullptr);
    return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "{\n", pad1, "// with-arena\n", bstr, pad, "}\n"), acc)));
  } else if (al_equal(lang, "rust")) {
    const auto pad1 = xar_lang_indent(lang, al_fx_add(lvl, int64_t{1}));
    const auto bstr = xar_render_stmts(cbody, mode, al_fx_add(lvl, int64_t{1}), env, stbl, "rust", nullptr);
    return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "{\n", pad1, "// with-arena\n", bstr, pad, "}\n"), acc)));
  } else {
    return al_bytes_concat(al_reverse(al_cons(al_cat(pad, "// with-arena\n", xar_render_stmts(cbody, mode, lvl, env, stbl, lang, nullptr)), acc)));
  }
}

/// Emit the target exception boundary with its return-value handling.
// local
[[nodiscard]] std::string xar_render_stmt_catch_return(auto args, auto mode, int64_t lvl, auto env, auto stbl, std::string lang, XarStrlist acc) {
  const auto pad = xar_lang_indent(lang, lvl);
  const auto cbody = al_if(al_is_null(args), [&]() { return al_list(nullptr); }, [&]() { return args; });
  const auto bstr = xar_render_stmts(cbody, mode, al_fx_add(lvl, int64_t{1}), env, stbl, lang, nullptr);
  const auto s = [&]() -> AlVal {
    if (al_equal(lang, "py")) {
      return al_cat(pad, "try:\n", bstr, pad, "except ReturnVal as _rv:\n", xar_indent(al_fx_add(lvl, int64_t{1})), [&]() -> AlVal {
        if (al_equal(mode, "ret")) {
          return "return _rv.value\n";
        } else if (al_equal(mode, "result")) {
          return "result = _rv.value\n";
        } else {
          return "_rv.value\n";
        }
      }());
    } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
      return al_cat(pad, "try {\n", bstr, pad, "} catch (_rv) {\n", xar_indent2(al_fx_add(lvl, int64_t{1})), (al_equal(mode, "ret") ? "return _rv;\n" : "void _rv;\n"), pad, "}\n");
    } else {
      return al_cat(pad, "catch_return(|| {\n", bstr, pad, "})\n");
    }
  }();
  return al_bytes_concat(al_reverse(al_cons(s, acc)));
}

/// Render statement sequences, flattening tail bindings and sequencing in constant stack space.
[[nodiscard]] AlVal xar_render_stmts(auto stmts, auto mode, auto lvl, auto env, auto stbl, auto lang, auto acc) {
  if (!al_is_pair(stmts)) {
    return al_bytes_concat(al_reverse(al_cons(xar_emit_pass(mode, lvl, lang), acc)));
  } else {
    const auto cur = al_head(stmts);
    const auto rem = al_tail(stmts);
    if (al_is_pair(rem)) {
      const auto s1 = [&]() -> AlVal {
        if ((!(al_equal(lang, "py"))) && al_truthy(xar_stmt_needs_block_p(cur, nullptr))) {
          const auto pad = xar_lang_indent(lang, lvl);
          return al_cat(pad, "{\n", xar_render_stmts(
            al_list(cur),
            "void",
            al_fx_add(lvl, int64_t{1}),
            env,
            stbl,
            lang,
            nullptr
          ), pad, "}\n");
        } else {
          return xar_render_stmts(al_list(cur), "void", lvl, env, stbl, lang, nullptr);
        }
      }();
      return xar_render_stmts(rem, mode, lvl, env, stbl, lang, al_cons(s1, acc));
    } else if (al_is_pair(cur) && al_is_sym(al_head(cur))) {
      const auto hn = al_str(al_head(cur));
      const auto args = al_tail(cur);
      if (al_equal(hn, "progn")) {
        if (al_is_null(args)) {
          return al_bytes_concat(al_reverse(al_cons(xar_emit_pass(mode, lvl, lang), acc)));
        } else {
          return xar_render_stmts(args, mode, lvl, env, stbl, lang, acc);
        }
      } else if (al_equal(hn, "with-arena")) {
        return xar_render_stmt_arena(
          args,
          mode,
          al_narrow<int64_t>(lvl),
          env,
          stbl,
          al_narrow<std::string>(lang),
          al_narrow<XarStrlist>(acc)
        );
      } else if (al_truthy(xar_str_eq2(hn, "let", "par-let")) && al_is_pair(args)) {
        const auto bnds = al_head(args);
        const auto body = al_if(al_is_null(al_tail(args)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(args); });
        const auto is_par = al_equal(hn, "par-let");
        const auto pad = xar_lang_indent(lang, lvl);
        if (!al_truthy(xar_proper_list_p(bnds))) {
          return xar_render_stmts(body, mode, lvl, env, stbl, lang, acc);
        } else {
          const auto dedup = true;
          const auto [pbnds, env2] = xar_let_prep_loop(bnds, env, env, stbl, lang, dedup, nullptr);
          const auto cmt = al_if(al_truthy(is_par), [&]() { return al_cat(pad, (al_equal(lang, "py") ? "# par-let\n" : "// par-let\n")); }, [&]() { return ""; });
          const auto bstr = al_cat(cmt, xar_emit_let_bnds(pbnds, lvl, lang, nullptr));
          const auto stbl2 = xar_t15_pjtr_let_tys(stbl, bnds, nullptr, env, lang);
          return xar_render_stmts(body, mode, lvl, env2, stbl2, lang, al_cons(bstr, acc));
        }
      } else if (al_equal(hn, "let*") && al_is_pair(args)) {
        const auto bnds = al_head(args);
        const auto body = al_if(al_is_null(al_tail(args)), [&]() { return al_list(nullptr); }, [&]() { return al_tail(args); });
        if (!al_truthy(xar_proper_list_p(bnds))) {
          return xar_render_stmts(body, mode, lvl, env, stbl, lang, acc);
        } else {
          const auto [env2, bstr] = xar_letstar_emit_loop(bnds, lvl, env, stbl, lang, nullptr);
          const auto stbl2 = xar_t15_pjtr_let_tys(stbl, bnds, true, env, lang);
          return xar_render_stmts(body, mode, lvl, env2, stbl2, lang, al_cons(bstr, acc));
        }
      } else if (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto vars = al_head(args);
        const auto prod = al_head(al_tail(args));
        const auto body = al_if(al_is_null(al_tail(al_tail(args))), [&]() { return al_list(nullptr); }, [&]() { return al_tail(al_tail(args)); });
        const auto [env2, bstr] = xar_emit_mvlet(vars, prod, lvl, env, stbl, lang);
        const auto stbl2 = xar_t15_pjtr_mvlet_tys(stbl, vars, prod, lang);
        return xar_render_stmts(body, mode, lvl, env2, stbl2, lang, al_cons(bstr, acc));
      } else if (al_equal(hn, "if")) {
        const auto n = xar_proper_list_len(args);
        if (n < int64_t{2}) {
          return al_bytes_concat(al_reverse(al_cons(xar_emit_pass(mode, lvl, lang), acc)));
        } else {
          const auto tst = al_head(args);
          const auto thn = al_head(al_tail(args));
          const auto els = al_if((n >= int64_t{3}), [&]() { return al_head(al_tail(al_tail(args))); }, [&]() { return nullptr; });
          const auto s = xar_render_if_chain(tst, thn, els, mode, lvl, env, stbl, lang, true, nullptr);
          return al_bytes_concat(al_reverse(al_cons(s, acc)));
        }
      } else if (al_equal(hn, "cond")) {
        const auto s = xar_render_cond_chain(args, mode, lvl, env, stbl, lang, true, nullptr);
        return al_bytes_concat(al_reverse(al_cons(s, acc)));
      } else if (al_equal(hn, "->>")) {
        return xar_render_stmts(
          al_list(xar_desugar_thread(args, env)),
          mode,
          lvl,
          env,
          stbl,
          lang,
          acc
        );
      } else if (al_equal(hn, "case") && al_is_pair(args)) {
        const auto s = xar_render_case_stmt(al_head(args), al_tail(args), mode, lvl, env, stbl, lang);
        return al_bytes_concat(al_reverse(al_cons(s, acc)));
      } else if (al_equal(hn, "match") && al_is_pair(args)) {
        const auto s = xar_render_match_stmt(al_head(args), al_tail(args), mode, lvl, env, stbl, lang);
        return al_bytes_concat(al_reverse(al_cons(s, acc)));
      } else if (al_equal(hn, "recv-match") && al_is_pair(args)) {
        const auto s = xar_render_recv_match_stmt(args, mode, lvl, env, stbl, lang);
        return al_bytes_concat(al_reverse(al_cons(s, acc)));
      } else if (al_equal(hn, "error")) {
        const auto pad = xar_lang_indent(lang, lvl);
        const auto vals = xar_render_expr_list(args, env, stbl, lang, nullptr);
        const auto arg_s = al_if(al_is_null(vals), [&]() { return "\"error\""; }, [&]() { return al_string_join(vals, ", "); });
        const auto line = [&]() -> AlVal {
          if (al_equal(lang, "py")) {
            return al_cat(pad, "raise RuntimeError(", arg_s, ")\n");
          } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
            return al_cat(pad, "throw new Error(", arg_s, ");\n");
          } else {
            return al_cat(pad, "panic!(\"{}\", ", al_list_head_or(vals, "\"error\""), ");\n");
          }
        }();
        return al_bytes_concat(al_reverse(al_cons(line, acc)));
      } else if (al_equal(hn, "catch-return")) {
        return xar_render_stmt_catch_return(
          args,
          mode,
          al_narrow<int64_t>(lvl),
          env,
          stbl,
          al_narrow<std::string>(lang),
          al_narrow<XarStrlist>(acc)
        );
      } else if (al_equal(hn, "return-val")) {
        const auto pad = xar_lang_indent(lang, lvl);
        const auto vstr = al_if(al_is_null(args), [&]() { return xar_lit_nil(lang); }, [&]() { return xar_render_expr(al_head(args), env, stbl, lang); });
        const auto line = [&]() -> AlVal {
          if (al_equal(lang, "py")) {
            return al_cat(pad, "raise ReturnVal(", vstr, ")\n");
          } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
            return al_cat(pad, "throw ", vstr, ";\n");
          } else {
            return al_cat(pad, "return ", vstr, ";\n");
          }
        }();
        return al_bytes_concat(al_reverse(al_cons(line, acc)));
      } else if (al_equal(hn, "values")) {
        const auto vals = xar_render_expr_list(args, env, stbl, lang, nullptr);
        const auto vstr = [&]() -> AlVal {
          if (xar_proper_list_len(vals) == int64_t{1}) {
            return al_head(vals);
          } else if (al_truthy(xar_str_eq2(lang, "js", "ts"))) {
            return al_cat("[", al_string_join(vals, ", "), "]");
          } else if (xar_proper_list_len(vals) == int64_t{0}) {
            return "()";
          } else {
            return al_cat("(", al_string_join(vals, ", "), ")");
          }
        }();
        return al_bytes_concat(al_reverse(al_cons(xar_emit_ret_str(vstr, mode, lvl, lang), acc)));
      } else if (al_is_null(al_get(xar_env_rmap(env), hn)) && xar_monadic_form_p(cur)) {
        return xar_render_monadic_stmt(
          cur,
          mode,
          al_narrow<int64_t>(lvl),
          env,
          stbl,
          al_narrow<std::string>(lang),
          acc
        );
      } else {
        const auto estr = xar_render_expr(cur, env, stbl, lang);
        return al_bytes_concat(al_reverse(al_cons(xar_emit_ret_str(estr, mode, lvl, lang), acc)));
      }
    } else {
      const auto estr = xar_render_expr(cur, env, stbl, lang);
      return al_bytes_concat(al_reverse(al_cons(xar_emit_ret_str(estr, mode, lvl, lang), acc)));
    }
  }
}

/// Unwrap a typed `&rest` annotation to the per-element type every target's variadic syntax expects:
/// a bare type alias is expanded first (so `(type Ids (list i64))` yields `i64`, never `Vec<Ids>`),
/// `(list T)`, `(vec T)`, and `(pvec T)` yield `T`, and a bare or empty sequence annotation yields
/// `any` so the element type is never wrapped in a sequence twice.
[[nodiscard]] AlVal xar_rest_elem_ty(auto ty, auto env, auto stbl) {
  const auto ety = xar_expand_ty_alias(ty, env, stbl, int64_t{8});
  if (al_is_sym(ety) &&
    al_truthy([&]() -> AlVal {
      const auto nm = al_string_downcase(al_str(ety));
      return (al_equal(nm, "list") ||
        al_equal(nm, "vec") ||
        al_equal(nm, "vector") ||
        al_equal(nm, "pvec"));
    }())) {
    return al_sym("any");
  } else if (al_is_pair(ety) &&
    al_is_sym(al_head(ety)) &&
    al_truthy(xar_proper_list_p(ety)) &&
    al_truthy([&]() -> AlVal {
      const auto hn = al_string_downcase(al_str(al_head(ety)));
      return (al_equal(hn, "list") || al_equal(hn, "vec") || al_equal(hn, "pvec"));
    }())) {
    if (al_is_pair(al_tail(ety))) {
      return al_head(al_tail(ety));
    } else {
      return al_sym("any");
    }
  } else {
    return ty;
  }
}

/// Bind function parameters in lexical scope while collecting rendered types, `&rest`/dotted
/// variadic flags, parameter refinement predicates, and `!unique` notes.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xar_bind_typed_params_rest(auto ps, auto is_macro, auto env, auto stbl, auto lang, auto acc_n, auto acc_t, auto acc_p, auto acc_u) {
  const auto kw = xar_env_kw(env);
  if (al_is_null(ps)) {
    return std::make_tuple(al_reverse(acc_n), al_reverse(acc_t), nullptr, al_reverse(acc_p), al_reverse(acc_u), env);
  } else if (al_is_pair(ps) &&
    al_is_sym(al_head(ps)) &&
    al_equal(al_string_downcase(al_str(al_head(ps))), "&rest")) {
    if (al_is_pair(al_tail(ps))) {
      const auto [sym, has_ty, ty, has_pred, pred] = xar_split_typed_param(al_head(al_tail(ps)));
      const auto [nm, env2] = xar_env_alloc_wild(sym, env, lang, true);
      const auto stbl_r = al_if(al_equal(lang, "rust"), [&]() { return xar_stbl_rust_dyn(stbl, lang); }, [&]() { return stbl; });
      const auto tys = al_if(al_truthy(has_ty), [&]() { return xar_render_type_in(xar_rest_elem_ty(ty, env, stbl), lang, kw, env, stbl_r); }, [&]() { return nullptr; });
      const auto nacc_p = al_if(al_truthy(has_pred), [&]() { return al_cons(pred, acc_p); }, [&]() { return acc_p; });
      const auto nacc_u = al_if((al_truthy(has_ty) && al_truthy(xar_ty_is_unique_p(ty))), [&]() { return al_cons(al_cat(nm, ": ", al_str(ty)), acc_u); }, [&]() { return acc_u; });
      return std::make_tuple(al_reverse(al_cons(nm, acc_n)), al_reverse(al_cons(tys, acc_t)), true, al_reverse(nacc_p), al_reverse(nacc_u), env2);
    } else {
      return std::make_tuple(al_reverse(acc_n), al_reverse(acc_t), nullptr, al_reverse(acc_p), al_reverse(acc_u), env);
    }
  } else if (al_is_pair(ps)) {
    const auto [sym, has_ty, ty, has_pred, pred] = xar_split_typed_param(al_head(ps));
    const auto [nm, env2] = xar_env_alloc_wild(sym, env, lang, true);
    const auto tys = al_if(al_truthy(has_ty), [&]() { return xar_t21_bor_view(ty, lang, kw, env, stbl); }, [&]() { return nullptr; });
    const auto nacc_p = al_if(al_truthy(has_pred), [&]() { return al_cons(pred, acc_p); }, [&]() { return acc_p; });
    const auto nacc_u = al_if((al_truthy(has_ty) && al_truthy(xar_ty_is_unique_p(ty))), [&]() { return al_cons(al_cat(nm, ": ", al_str(ty)), acc_u); }, [&]() { return acc_u; });
    return xar_bind_typed_params_rest(
      al_tail(ps),
      is_macro,
      env2,
      stbl,
      lang,
      al_cons(nm, acc_n),
      al_cons(tys, acc_t),
      nacc_p,
      nacc_u
    );
  } else if (al_is_sym(ps)) {
    const auto [nm, env2] = xar_env_alloc_wild(ps, env, lang, true);
    return std::make_tuple(al_reverse(al_cons(nm, acc_n)), al_reverse(al_cons(nullptr, acc_t)), is_macro, al_reverse(acc_p), al_reverse(acc_u), env2);
  } else {
    return std::make_tuple(al_reverse(acc_n), al_reverse(acc_t), nullptr, al_reverse(acc_p), al_reverse(acc_u), env);
  }
}

/// Bind function parameters and return `(values param-names param-types has-rest new-env)` without
/// refinement or uniqueness lists (non-macro).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_bind_typed_params_loop(auto ps, auto env, auto stbl, auto lang, auto acc_n, auto acc_t) {
  const auto [nms, tys, has_rest, _ps, _us, env2] = xar_bind_typed_params_rest(ps, nullptr, env, stbl, lang, acc_n, acc_t, nullptr, nullptr);
  return std::make_tuple(nms, tys, has_rest, env2);
}

/// Bind parameter names and variadic rest flag in lexical scope, discarding type annotations (used for
/// untyped lambdas).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_bind_params(auto ps, auto env, auto stbl, auto lang) {
  const auto [nms, _tys, has_rest, env2] = xar_bind_typed_params_loop(ps, env, stbl, lang, nullptr, nullptr);
  return std::make_tuple(nms, has_rest, env2);
}

/// Format Python function parameters, emitting `*name` for trailing `&rest` params and `: Type` where
/// annotated.
[[nodiscard]] AlVal xar_fmt_py_params_ex(auto pnames, auto ptypes, auto has_rest, auto acc) {
  if (al_is_null(pnames)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    const auto pfx = ((al_truthy(has_rest) && al_is_null(al_tail(pnames))) ? "*" : "");
    const auto entry = al_if(al_is_null(ty), [&]() { return al_cat(pfx, nm); }, [&]() { return al_cat(pfx, nm, ": ", ty); });
    return xar_fmt_py_params_ex(al_tail(pnames), al_tail(ptypes), has_rest, al_cons(entry, acc));
  }
}

/// Format JavaScript function parameters, emitting `...name` for a trailing `&rest` parameter.
[[nodiscard]] AlVal xar_fmt_js_params(auto pnames, auto has_rest, auto acc) {
  if (al_is_null(pnames)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto nm = al_head(pnames);
    const auto entry = al_if((al_truthy(has_rest) && al_is_null(al_tail(pnames))), [&]() { return al_cat("...", nm); }, [&]() { return nm; });
    return xar_fmt_js_params(al_tail(pnames), has_rest, al_cons(entry, acc));
  }
}

/// Format TypeScript function parameters, emitting `...name: readonly T[]` for trailing `&rest` params
/// and defaulting untyped params to `unknown`.
[[nodiscard]] AlVal xar_fmt_ts_params_ex(auto pnames, auto ptypes, auto has_rest, auto acc) {
  if (al_is_null(pnames)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    const auto et = al_if(al_is_null(ty), [&]() { return "unknown"; }, [&]() { return ty; });
    const auto is_rest = al_and(has_rest, [&]() -> AlVal { return al_is_null(al_tail(pnames)); });
    const auto entry = [&]() -> AlVal {
      if (al_truthy(is_rest)) {
        const auto arr = [&]() -> AlVal {
          if (al_truthy(xar_str_contains_p(et, "=>")) ||
            al_truthy(xar_str_contains_p(et, " | ")) ||
            ((al_len(et) >= int64_t{9}) && al_equal(al_sub(et, int64_t{0}, int64_t{9}), "readonly "))) {
            return al_cat("readonly (", et, ")[]");
          } else {
            return al_cat("readonly ", et, "[]");
          }
        }();
        return al_cat("...", nm, ": ", arr);
      } else {
        return al_cat(nm, ": ", et);
      }
    }();
    return xar_fmt_ts_params_ex(al_tail(pnames), al_tail(ptypes), has_rest, al_cons(entry, acc));
  }
}

/// Format TypeScript function parameters, defaulting untyped parameters to `unknown`.
[[nodiscard]] AlVal xar_fmt_ts_params(auto pnames, auto ptypes, auto acc) {
  return xar_fmt_ts_params_ex(pnames, ptypes, nullptr, acc);
}

/// Format Rust function parameters, wrapping typed `&rest` params in `Vec<T>` and defaulting untyped
/// parameters to `Val`.
[[nodiscard]] AlVal xar_fmt_rust_params_ex(auto pnames, auto ptypes, auto has_rest, auto acc) {
  if (al_is_null(pnames)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    const auto is_rest = al_and(has_rest, [&]() -> AlVal { return al_is_null(al_tail(pnames)); });
    const auto rt = [&]() -> AlVal {
      if (al_is_null(ty)) {
        return "Val";
      } else if (al_truthy(is_rest)) {
        return al_cat("Vec<", ty, ">");
      } else {
        return ty;
      }
    }();
    return xar_fmt_rust_params_ex(
      al_tail(pnames),
      al_tail(ptypes),
      has_rest,
      al_cons(al_cat(nm, ": ", rt), acc)
    );
  }
}

/// Extend a function's lexical scope with `result -> result` so `(ensures ...)` postconditions
/// reference the captured return value.
[[nodiscard]] AlVal xar_make_ens_env(auto env, [[maybe_unused]] auto lang) {
  const auto rmap = xar_env_rmap(env);
  const auto used = xar_env_used(env);
  const auto kw = xar_env_kw(env);
  return std::vector<AlVal>{
    al_put(rmap, "result", "result"),
    al_put(used, "result", true),
    kw,
    xar_env_curmod(env),
    xar_env_aliases(env),
    xar_env_unqual(env),
  };
}

/// Copy key/value entries from a map into a module-context map under a given key prefix (`__al_` or
/// `__uq_`).
[[nodiscard]] AlVal xar_ctx_add_kv_loop(auto m, auto pfx, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xar_ctx_add_kv_loop(
      m,
      pfx,
      al_tail(ks),
      al_put(acc, al_cat(pfx, al_head(ks)), al_get(m, al_head(ks)))
    );
  }
}

/// Project the module, alias, and unqualified-import fields of a render environment into the flat map
/// format expected by type-context lookups.
[[nodiscard]] AlVal xar_env_to_mod_ctx(auto env) {
  if (al_is_null(env)) {
    return AlMap{};
  } else {
    const auto cm = xar_env_curmod(env);
    const auto al = xar_env_aliases(env);
    const auto uq = xar_env_unqual(env);
    const auto c0 = al_if(al_is_null(cm), [&]() { return AlMap{}; }, [&]() { return al_put(AlMap{}, "__curmod", cm); });
    const auto c1 = al_if(al_is_null(al), [&]() { return c0; }, [&]() { return xar_ctx_add_kv_loop(al, "__al_", al_map_keys(al), c0); });
    if (al_is_null(uq)) {
      return c1;
    } else {
      return xar_ctx_add_kv_loop(uq, "__uq_", al_map_keys(uq), c1);
    }
  }
}

/// Register explicitly listed `:only` symbols from an `(import ...)` in the unqualified-import lookup
/// map.
[[nodiscard]] AlVal xar_env_add_only(auto uq, auto tm, auto xs) {
  if (al_is_null(xs)) {
    return uq;
  } else if (al_is_pair(xs)) {
    return xar_env_add_only(
      al_if(al_is_sym(al_head(xs)), [&]() { return al_put(uq, al_string_downcase(al_str(al_head(xs))), tm); }, [&]() { return uq; }),
      tm,
      al_tail(xs)
    );
  } else {
    return uq;
  }
}

/// Tail-recursively map a list of lowercased member names to their defining inline module.
[[nodiscard]] AlVal xar_env_add_keys(auto uq, auto tm, auto ks) {
  if (al_is_null(ks)) {
    return uq;
  } else {
    return xar_env_add_keys(al_put(uq, al_head(ks), tm), tm, al_tail(ks));
  }
}

/// Reserve sanitized imported identifier names in the `used` set so local variables do not collide
/// with imported symbols.
[[nodiscard]] AlVal xar_add_used_idents(auto ks, auto lang, auto kw, auto used) {
  if (al_is_null(ks)) {
    return used;
  } else {
    return xar_add_used_idents(
      al_tail(ks),
      lang,
      kw,
      al_put(used, xar_sanitize_ident(al_head(ks), lang, kw), true)
    );
  }
}

/// Bind disambiguated TypeScript external `:only` imported symbols in `rmap` when hoisted aliases
/// needed a `_2` suffix to avoid colliding with another external import or inline module root.
[[nodiscard]] AlVal xar_ts_bind_only_rmap(auto onlys, auto tm, auto kw, auto stbl, auto rmap) {
  if (!al_is_pair(onlys)) {
    return rmap;
  } else {
    const auto s = al_head(onlys);
    if (al_is_sym(s)) {
      const auto raw = al_str(s);
      const auto san = xar_sanitize_ident(raw, "ts", kw);
      const auto chosen = al_if(al_is_null(stbl), [&]() { return san; }, [&]() { return al_map_get_or(stbl, al_cat("__ts_ext_only_", tm, ":", san), san); });
      const auto rm1 = al_if(al_equal(chosen, san), [&]() { return rmap; }, [&]() { return al_put(rmap, raw, chosen); });
      return xar_ts_bind_only_rmap(al_tail(onlys), tm, kw, stbl, rm1);
    } else {
      return xar_ts_bind_only_rmap(al_tail(onlys), tm, kw, stbl, rmap);
    }
  }
}

/// Apply an `(import ...)` form to the lexical scope environment, updating aliases, unqualified
/// imports, disambiguated TypeScript external import bindings, and reserved `used` names.
[[nodiscard]] AlVal xar_env_apply_import(auto env, auto f, auto stbl, auto lang) {
  if (!(al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f))))) {
    return env;
  } else {
    const auto tm = al_string_downcase(al_str(al_head(al_tail(f))));
    const auto [has_al, alias, has_on, onlys] = xar_parse_import_opts(al_tail(al_tail(f)), nullptr, nullptr, nullptr, nullptr);
    const auto apfx = al_if(al_truthy(has_al), [&]() { return al_string_downcase(al_str(alias)); }, [&]() { return tm; });
    const auto kw = xar_env_kw(env);
    const auto al0 = xar_env_aliases(env);
    const auto al1a = al_put(al_if(al_is_null(al0), [&]() { return AlMap{}; }, [&]() { return al0; }), apfx, tm);
    const auto is_ts_ext = (al_equal(lang, "ts") && (!(al_truthy(xar_inline_mod_p(tm, stbl)))));
    const auto has_only_l = al_and(
      has_on,
      [&]() -> AlVal {
        return al_and(xar_proper_list_p(onlys), [&]() -> AlVal { return (!al_is_null(onlys)); });
      }
    );
    const auto al1 = [&]() -> AlVal {
      if (al_truthy(is_ts_ext) && (!al_truthy(has_only_l))) {
        const auto want_id = al_if(al_truthy(has_al), [&]() { return xar_sanitize_ident(al_str(alias), "ts", kw); }, [&]() { return xar_sanitize_ident(al_str(al_head(al_tail(f))), "ts", kw); });
        const auto chosen = al_if(al_is_null(stbl), [&]() { return want_id; }, [&]() { return al_map_get_or(stbl, al_cat("__ts_ext_id_", tm, ":", want_id), want_id); });
        return al_put(al1a, al_cat("__ts_alias_", apfx), chosen);
      } else {
        return al1a;
      }
    }();
    const auto rm1 = al_if((al_truthy(is_ts_ext) && al_truthy(has_only_l)), [&]() { return xar_ts_bind_only_rmap(onlys, tm, kw, stbl, xar_env_rmap(env)); }, [&]() { return xar_env_rmap(env); });
    const auto uq0 = [&]() -> AlVal {
      const auto m = xar_env_unqual(env);
      if (al_is_null(m)) {
        return AlMap{};
      } else {
        return m;
      }
    }();
    const auto uq1 = [&]() -> AlVal {
      if (al_truthy(has_on) && al_truthy(xar_proper_list_p(onlys))) {
        return xar_env_add_only(uq0, tm, onlys);
      } else if (al_truthy(has_al)) {
        return uq0;
      } else {
        const auto exp_all = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_exp_all_", tm)); });
        const auto exps = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_exps_", tm)); });
        if ((!al_truthy(exp_all)) && (!al_is_null(exps))) {
          return xar_env_add_keys(uq0, tm, al_map_keys(exps));
        } else {
          const auto defs = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__mod_defs_", tm)); });
          if (al_is_null(defs)) {
            return uq0;
          } else {
            return xar_env_add_keys(uq0, tm, al_map_keys(defs));
          }
        }
      }
    }();
    const auto u1 = xar_add_used_idents(al_map_keys(uq1), lang, kw, xar_env_used(env));
    const auto u2 = al_put(u1, xar_sanitize_ident(apfx, lang, kw), true);
    return std::vector<AlVal>{rm1, u2, kw, xar_env_curmod(env), al1, uq1};
  }
}

/// Render `(requires ...)` or `(ensures ...)` contract clauses as Python `assert` or Rust
/// `debug_assert!` statements.
[[nodiscard]] AlVal xar_render_contract_asserts(auto exprs, auto kind, auto env, auto stbl, auto lang, auto acc) {
  if (al_is_null(exprs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto es = xar_render_cond(al_head(exprs), env, stbl, lang);
    const auto line = al_if(al_equal(lang, "py"), [&]() { return al_cat("    assert ", es, ", \"", kind, "\"\n"); }, [&]() { return al_cat("    debug_assert!(", es, ");\n"); });
    return xar_render_contract_asserts(al_tail(exprs), kind, env, stbl, lang, al_cons(line, acc));
  }
}

/// Format contract predicates as sanitized JSDoc `@requires` / `@ensures` tags for JS and TS.
[[nodiscard]] AlVal xar_jsdoc_contract_tags(auto exprs, auto tag, auto env, auto stbl, auto lang, auto acc) {
  if (al_is_null(exprs)) {
    return al_reverse(acc);
  } else {
    const auto es = xar_sanitize_comment(xar_render_cond(al_head(exprs), env, stbl, lang), true);
    return xar_jsdoc_contract_tags(
      al_tail(exprs),
      tag,
      env,
      stbl,
      lang,
      al_cons(al_cat("@", tag, " ", es), acc)
    );
  }
}

/// Assemble a single-line JSDoc `/** ... */` block combining `@param` (with a `...` rest marker on a
/// variadic tail), `@returns`, `@caps`, `@unique`, and contract tags.
[[nodiscard]] AlVal xar_js_jsdoc_tags(auto pnames, auto ptypes, auto has_ret, auto ret_ty, auto has_rest, auto extra_tags, auto acc) {
  if (al_is_null(pnames)) {
    const auto acc1 = xar_rev_append(extra_tags, acc);
    const auto acc2 = al_if(al_truthy(has_ret), [&]() { return al_cons(al_cat("@returns {", ret_ty, "}"), acc1); }, [&]() { return acc1; });
    if (al_is_null(acc2)) {
      return "";
    } else {
      return al_cat("/** ", xar_sanitize_comment(al_string_join(al_reverse(acc2), " "), true), " */\n");
    }
  } else {
    const auto nm = al_head(pnames);
    const auto ty = al_head(ptypes);
    const auto dots = ((al_truthy(has_rest) && al_is_null(al_tail(pnames))) ? "..." : "");
    return xar_js_jsdoc_tags(
      al_tail(pnames),
      al_tail(ptypes),
      has_ret,
      ret_ty,
      has_rest,
      extra_tags,
      al_if(al_is_null(ty), [&]() { return acc; }, [&]() { return al_cons(al_cat("@param {", dots, ty, "} ", nm), acc); })
    );
  }
}

/// Render `(decreases ...)` termination measures as indented comments at the top of a function body.
[[nodiscard]] AlVal xar_render_decreases_comments(auto decs, auto env, auto stbl, auto lang, auto acc) {
  if (al_is_null(decs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto es = xar_sanitize_comment(xar_render_expr(al_head(decs), env, stbl, lang), nullptr);
    const auto pad = xar_lang_indent(lang, int64_t{1});
    const auto cmt = (al_equal(lang, "py") ? "# decreases: " : "// decreases: ");
    const auto line = al_cat(pad, cmt, es, "\n");
    return xar_render_decreases_comments(al_tail(decs), env, stbl, lang, al_cons(line, acc));
  }
}

/// Render a function's static capability annotation (`!caps: ...`) as a preceding header comment for
/// Python and Rust.
[[nodiscard]] AlVal xar_render_cap_comment(auto cap_s, auto lang) {
  if (al_is_null(cap_s) || (al_len(cap_s) == int64_t{0})) {
    return "";
  } else {
    const auto cmt = (al_equal(lang, "py") ? "# " : "// ");
    const auto clean = xar_sanitize_comment(cap_s, nullptr);
    return al_cat(cmt, "!caps: ", clean, "\n");
  }
}

/// Render `!unique` ownership annotations on parameters and return types as a preceding header comment
/// for Python and Rust.
[[nodiscard]] AlVal xar_render_uniq_comment(auto uniq_notes, auto lang) {
  if (al_is_null(uniq_notes)) {
    return "";
  } else {
    const auto cmt = (al_equal(lang, "py") ? "# " : "// ");
    return al_cat(cmt, "!unique: ", xar_sanitize_comment(al_string_join(uniq_notes, ", "), nullptr), "\n");
  }
}

/// Allocate function parameters cleanly without colliding with top-level `used` names, then merge
/// top-level `used` back for the body, keeping the parameter env's own entries (including the
/// `__xar_loc_*` shadow markers) so a parameter always masks a same-named global.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal, AlVal> xar_bind_defun_params_keep_used(auto params, auto is_macro, auto env0, auto stbl, auto lang) {
  const auto top_used = xar_env_used(env0);
  const auto param_env0 = xar_env_with_used(env0, AlMap{});
  const auto [pnames, ptypes, has_rest, param_reqs, uniq_ps, env1_raw] = xar_bind_typed_params_rest(
    params,
    is_macro,
    param_env0,
    stbl,
    lang,
    nullptr,
    nullptr,
    nullptr,
    nullptr
  );
  const auto env1 = xar_env_with_used(
    env1_raw,
    xar_merge_used_loop(
      pnames,
      xar_merge_used_loop(xar_env_loc_marks(xar_env_used(env1_raw)), top_used)
    )
  );
  return std::make_tuple(pnames, ptypes, has_rest, param_reqs, uniq_ps, env1);
}

/// Render a `def`/`defun`/`def-`/`defun-local`/`defmacro` form with optional generic type parameters,
/// effect parameters, gradual types, capabilities, `!unique` notes, contracts, and inline-module prefixing.
/// Extend a declaration's own type-parameter map with the enclosing scope's parameters (a
/// parameterized impl's `A`, or a trait's type variable spelled `Self`), own parameters winning.
[[nodiscard]] AlVal xar_outer_tpset(auto otps, auto onames, auto kw, auto tpset) {
  if (al_is_null(otps)) {
    return tpset;
  } else {
    const auto nm = al_head(otps);
    const auto base = al_if(al_is_null(tpset), [&]() { return AlMap{}; }, [&]() { return tpset; });
    return xar_outer_tpset(
      al_tail(otps),
      onames,
      kw,
      al_if(al_has(base, nm), [&]() { return base; }, [&]() { return al_put(base, nm, al_map_get_or(al_if(al_is_null(onames), [&]() { return AlMap{}; }, [&]() { return onames; }), nm, xar_pascal_ident(nm, kw))); })
    );
  }
}

/// Render one definition. A symbol table carrying `__outer_tparams` (and optional `__outer_tp_names`)
/// scopes and bounds those enclosing type parameters without declaring them on this definition.
[[nodiscard]] AlVal xar_render_defun_env_ex(auto form, auto is_local, auto is_macro, auto env0, auto stbl, auto lang) {
  const auto [_fn_sym, fn_raw, tparams0] = xar_split_fn_hdr(al_head(al_tail(form)));
  const auto [tparams_all, evars] = xar_partition_tparams(tparams0);
  const auto lenvs = xar_t12_len_tparams(form, tparams_all);
  const auto tparams = xar_t12_strip_len_tps(tparams_all, lenvs, nullptr);
  const auto params = al_head(al_tail(al_tail(form)));
  const auto rest = al_tail(al_tail(al_tail(form)));
  const auto kw = xar_env_kw(env0);
  const auto cm = xar_env_curmod(env0);
  const auto cmap = xar_hdr_constraints(al_head(al_tail(form)));
  const auto in_trait_impl = ((!al_is_null(stbl)) && al_has(stbl, "__in_trait_impl"));
  const auto base_fn0 = xar_sanitize_ident(fn_raw, lang, kw);
  const auto base_fn = al_if((al_equal(lang, "rust") && al_equal(base_fn0, "_")), [&]() { return "_wild"; }, [&]() { return base_fn0; });
  const auto fn_name = al_if(((!al_is_null(cm)) && al_truthy(xar_str_eq2(lang, "py", "js"))), [&]() { return xar_fix_ident_head(al_cat(xar_mod_flat_pfx(cm, lang, kw), "__", base_fn), kw); }, [&]() { return base_fn; });
  const auto mod_ctx = xar_env_to_mod_ctx(env0);
  const auto [tvars, tpset0] = xar_disambig_tparams(tparams, kw, nullptr);
  const auto outer = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__outer_tparams"); });
  const auto otps = xar_tparam_strs(outer, nullptr);
  const auto onames = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__outer_tp_names"); });
  const auto tpset = xar_t12_tpset_with_lens(xar_outer_tpset(otps, onames, kw, tpset0), lenvs);
  const auto stbl_in = al_if(al_is_null(outer), [&]() { return stbl; }, [&]() { return al_del(al_del(stbl, "__outer_tparams"), "__outer_tp_names"); });
  const auto evset = al_if(al_is_null(evars), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(evars, AlMap{}); });
  const auto bounds = xar_tparam_bounds(tparams, cmap, nullptr);
  const auto has_bounds = xar_any_bounds_p(bounds);
  const auto all_tps = xar_append_fast(otps, tparams);
  const auto all_bounds = xar_tparam_bounds(all_tps, xar_hdr_constraints_loop(outer, cmap), nullptr);
  const auto has_all_bounds = xar_any_bounds_p(all_bounds);
  const auto bnote = al_if(al_truthy(has_bounds), [&]() { return xar_bounds_note_in(tvars, bounds, env0, stbl, kw, lang, nullptr); }, [&]() { return ""; });
  const auto stbl_tp0 = xar_stbl_with_evset(xar_stbl_with_tpset(stbl_in, tpset), evset);
  const auto stbl_tp1 = al_if(al_truthy(has_all_bounds), [&]() { return xar_stbl_with_bounds_in(stbl_tp0, env0, all_tps, all_bounds, tpset); }, [&]() { return stbl_tp0; });
  const auto stbl_tp2 = xar_t18_rust_fn_types(lang, rest, has_all_bounds, stbl_tp1, params);
  const auto tgen_py0 = xar_py_tgen(tvars, bounds, env0, stbl, kw, nullptr);
  const auto tgen_ts0 = xar_br_tgen(tvars, bounds, env0, stbl, kw, "ts", nullptr);
  const auto tgen_rs = xar_br_tgen(tvars, bounds, env0, stbl, kw, "rust", nullptr);
  const auto req_cmt = al_if((al_truthy(has_bounds) && al_equal(lang, "py") && al_truthy(xar_multi_bound_p(bounds))), [&]() { return al_cat("# requires: ", xar_sanitize_comment(bnote, true), "\n"); }, [&]() { return ""; });
  const auto tmpl_acc0 = [&]() -> AlVal {
    if (al_is_null(tvars)) {
      return nullptr;
    } else {
      const auto base = al_list(al_cat("@template ", al_string_join(tvars, ", ")));
      if (al_len(bnote) > int64_t{0}) {
        return xar_append_fast(base, al_list(al_cat("@requires ", xar_sanitize_comment(bnote, true))));
      } else {
        return base;
      }
    }
  }();
  const auto [tgen_py, tgen_ts, w_ps, w_docs, rs_where, stbl_tp] = xar_t15_pjtr_defun_where(
    al_head(al_tail(form)),
    params,
    env0,
    stbl_tp2,
    lang,
    kw,
    tgen_py0,
    tgen_ts0,
    tpset
  );
  const auto tgen_br = al_if(al_equal(lang, "rust"), [&]() { return tgen_rs; }, [&]() { return tgen_ts; });
  const auto tmpl_acc = xar_append_fast(tmpl_acc0, w_docs);
  const auto [has_ret, raw_ret, has_cap, cap_spec, reqs0, ens0, decs, body] = xar_split_defun_parts_ev(rest, evset);
  const auto [ret_ty_expr, has_rpred, rpred] = [&]() -> std::tuple<AlVal, AlVal, AlVal> {
    if (al_truthy(has_ret)) {
      return xar_split_ret_refinement_tp(raw_ret, stbl_tp, tpset, mod_ctx);
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  }();
  const auto [pnames, ptypes, has_rest, param_reqs, uniq_ps, env1] = xar_bind_defun_params_keep_used(params, is_macro, env0, stbl_tp, lang);
  const auto reqs = xar_append_fast(param_reqs, reqs0);
  const auto ens = al_if(al_truthy(has_rpred), [&]() { return al_cons(rpred, ens0); }, [&]() { return ens0; });
  const auto ret_ty = al_if(al_truthy(has_ret), [&]() { return xar_render_type_in(ret_ty_expr, lang, kw, env1, stbl_tp); }, [&]() { return nullptr; });
  const auto uniq_all = al_if((al_truthy(has_ret) && al_truthy(xar_ty_is_unique_p(ret_ty_expr))), [&]() { return xar_append_fast(uniq_ps, al_list(al_cat("-> ", al_str(ret_ty_expr)))); }, [&]() { return uniq_ps; });
  const auto cap_s = [&]() -> AlVal {
    if (al_truthy(has_cap)) {
      return xar_fmt_cap_spec(cap_spec);
    } else if (!al_is_null(evars)) {
      return al_string_join(evars, " ");
    } else {
      return nullptr;
    }
  }();
  const auto cap_tag = al_if(al_is_null(cap_s), [&]() { return nullptr; }, [&]() { return al_list(al_cat("@caps ", xar_sanitize_comment(cap_s, true))); });
  const auto uniq_tag = al_if(al_is_null(uniq_all), [&]() { return nullptr; }, [&]() { return al_list(al_cat("@unique ", xar_sanitize_comment(al_string_join(uniq_all, ", "), true))); });
  const auto ens_env = xar_make_ens_env(env1, lang);
  const auto dec_s = xar_render_decreases_comments(decs, env1, stbl_tp, lang, nullptr);
  const auto pstr0 = [&]() -> AlVal {
    if (al_equal(lang, "py")) {
      return xar_fmt_py_params_ex(pnames, ptypes, has_rest, nullptr);
    } else if (al_equal(lang, "ts")) {
      return xar_fmt_ts_params_ex(pnames, ptypes, has_rest, nullptr);
    } else if (al_equal(lang, "rust")) {
      return xar_fmt_rust_params_ex(pnames, ptypes, has_rest, nullptr);
    } else {
      return xar_fmt_js_params(pnames, has_rest, nullptr);
    }
  }();
  const auto pstr = xar_t15_pjtr_prepend_params(w_ps, pstr0);
  const auto loc_cmt = [&]() -> AlVal {
    if (al_truthy(in_trait_impl)) {
      return "";
    } else if (al_truthy(is_macro)) {
      if (al_equal(lang, "py")) {
        return "# macro\n";
      } else {
        return "// macro\n";
      }
    } else if (al_truthy(is_local)) {
      if (al_equal(lang, "py")) {
        return "# local\n";
      } else {
        return "// local\n";
      }
    } else {
      return "";
    }
  }();
  if (al_equal(lang, "py")) {
    const auto cap_cmt = xar_render_cap_comment(cap_s, "py");
    const auto uniq_cmt = xar_render_uniq_comment(uniq_all, "py");
    const auto ret_ann = al_if(al_truthy(has_ret), [&]() { return al_cat(" -> ", ret_ty); }, [&]() { return ""; });
    const auto req_s = xar_render_contract_asserts(reqs, "requires", env1, stbl_tp, "py", nullptr);
    const auto bstr = al_if(al_is_null(ens), [&]() { return xar_render_stmts(body, "ret", int64_t{1}, env1, stbl_tp, "py", nullptr); }, [&]() { return al_cat(xar_render_stmts(body, "result", int64_t{1}, env1, stbl_tp, "py", nullptr), xar_render_contract_asserts(ens, "ensures", ens_env, stbl_tp, "py", nullptr), "    return result\n"); });
    return al_cat(loc_cmt, req_cmt, cap_cmt, uniq_cmt, "def ", fn_name, tgen_py, "(", pstr, ")", ret_ann, ":\n", dec_s, req_s, bstr, "\n");
  } else if (al_equal(lang, "js")) {
    const auto ctags = xar_append_fast(
      cap_tag,
      xar_append_fast(
        uniq_tag,
        xar_append_fast(
          xar_jsdoc_contract_tags(reqs, "requires", env1, stbl_tp, "js", nullptr),
          xar_jsdoc_contract_tags(ens, "ensures", ens_env, stbl_tp, "js", nullptr)
        )
      )
    );
    const auto jsdoc = xar_js_jsdoc_tags(pnames, ptypes, has_ret, ret_ty, has_rest, ctags, tmpl_acc);
    const auto bstr = xar_render_stmts(body, "ret", int64_t{1}, env1, stbl_tp, lang, nullptr);
    return al_cat(loc_cmt, jsdoc, "function ", fn_name, "(", pstr, ") {\n", dec_s, bstr, "}\n\n");
  } else if (al_equal(lang, "ts")) {
    const auto exp2 = ((al_truthy(is_local) || al_truthy(in_trait_impl)) ? "" : "export ");
    const auto ret_ann = al_if(al_truthy(has_ret), [&]() { return ret_ty; }, [&]() { return "unknown"; });
    const auto ctags = xar_append_fast(
      cap_tag,
      xar_append_fast(
        uniq_tag,
        xar_append_fast(
          xar_jsdoc_contract_tags(reqs, "requires", env1, stbl_tp, "ts", nullptr),
          xar_jsdoc_contract_tags(ens, "ensures", ens_env, stbl_tp, "ts", nullptr)
        )
      )
    );
    const auto jsdoc = al_if(al_is_null(ctags), [&]() { return ""; }, [&]() { return al_cat("/** ", xar_sanitize_comment(al_string_join(ctags, " "), true), " */\n"); });
    const auto bstr = xar_render_stmts(body, "ret", int64_t{1}, env1, stbl_tp, lang, nullptr);
    return al_cat(loc_cmt, jsdoc, exp2, "function ", fn_name, tgen_br, "(", pstr, "): ", ret_ann, " {\n", dec_s, bstr, "}\n\n");
  } else {
    const auto stbl_rs = xar_t21_rust_bor_vars(params, stbl_tp);
    const auto cap_cmt = xar_render_cap_comment(cap_s, "rust");
    const auto uniq_cmt = xar_render_uniq_comment(uniq_all, "rust");
    const auto pub = ((al_truthy(is_local) || al_truthy(in_trait_impl)) ? "" : "pub ");
    const auto ret_ann = al_if(al_truthy(has_ret), [&]() { return ret_ty; }, [&]() { return "Val"; });
    const auto req_s = xar_render_contract_asserts(reqs, "requires", env1, stbl_rs, "rust", nullptr);
    const auto bstr = [&]() -> AlVal {
      if (al_is_null(ens)) {
        return xar_render_stmts(body, "ret", int64_t{1}, env1, stbl_rs, "rust", nullptr);
      } else {
        const auto res_bind = al_if(al_is_null(al_tail(body)), [&]() { return al_cat("    let result = ", xar_indent_cont(xar_render_expr(al_head(body), env1, stbl_rs, "rust"), "    "), ";\n"); }, [&]() { return al_cat("    let result = {\n", xar_render_stmts(body, "ret", int64_t{2}, env1, stbl_rs, "rust", nullptr), "    };\n"); });
        return al_cat(res_bind, xar_render_contract_asserts(ens, "ensures", ens_env, stbl_rs, "rust", nullptr), "    result\n");
      }
    }();
    return al_cat(loc_cmt, req_cmt, cap_cmt, uniq_cmt, pub, "fn ", fn_name, tgen_br, "(", pstr, ") -> ", ret_ann, rs_where, " {\n", dec_s, req_s, bstr, "}\n\n");
  }
}

/// Render a `def`/`defun`/`def-`/`defun-local` form with optional generic type parameters, gradual
/// types, capabilities, `!unique` notes, contracts, and inline-module prefixing.
[[nodiscard]] AlVal xar_render_defun_env(auto form, auto is_local, auto env0, auto stbl, auto lang) {
  return xar_render_defun_env_ex(form, is_local, nullptr, env0, stbl, lang);
}

/// Sanitize struct/variant field names and render their optional gradual types within the active
/// scope.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_prep_struct_fields_in(auto fields, auto env, auto stbl, auto lang, auto kw, auto acc_n, auto acc_t) {
  if (!al_is_pair(fields)) {
    return std::make_tuple(al_reverse(acc_n), al_reverse(acc_t));
  } else {
    const auto [fsym, has_ty, ty] = xar_split_typed_item(al_head(fields));
    const auto fnm = xar_sanitize_ident(al_str(fsym), lang, kw);
    const auto fty = al_if(al_truthy(has_ty), [&]() { return xar_render_type_in(ty, lang, kw, env, stbl); }, [&]() { return nullptr; });
    return xar_prep_struct_fields_in(
      al_tail(fields),
      env,
      stbl,
      lang,
      kw,
      al_cons(fnm, acc_n),
      al_cons(fty, acc_t)
    );
  }
}

/// Convert generic type-parameter names into keyword-safe PascalCase identifiers (e.g. `a` -> `A`).
[[nodiscard]] AlVal xar_pascal_tparams(auto tparams, auto kw, auto acc) {
  if (al_is_null(tparams)) {
    return al_reverse(acc);
  } else {
    return xar_pascal_tparams(
      al_tail(tparams),
      kw,
      al_cons(xar_pascal_ident(al_head(tparams), kw), acc)
    );
  }
}

/// Render a `struct`/`defstruct` declaration as a frozen Python dataclass, frozen JS class, TS
/// interface, or Rust struct plus its `make_*` constructor.
[[nodiscard]] AlVal xar_render_defstruct_env(auto form, auto env, auto stbl, auto lang) {
  const auto [_ssym, sname_raw, tparams] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto kw = xar_env_kw(env);
  const auto cname = xar_lookup_pascal_in(sname_raw, env, stbl, kw, lang);
  const auto [tvars, tpset] = xar_disambig_tparams(tparams, kw, nullptr);
  const auto stbl_tp = xar_stbl_rust_dyn(xar_stbl_with_hdr_params(stbl, tpset, tparams), lang);
  const auto tgen_py = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("(Generic[", al_string_join(tvars, ", "), "])"); });
  const auto tgen_br = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(tvars, ", "), ">"); });
  const auto fields = xar_struct_fields_ctx(
    form,
    stbl_tp,
    al_if(al_is_null(tpset), [&]() { return AlMap{}; }, [&]() { return tpset; }),
    xar_env_to_mod_ctx(env)
  );
  const auto [fnames, ftypes] = xar_prep_struct_fields_in(fields, env, stbl_tp, lang, kw, nullptr, nullptr);
  if (al_equal(lang, "py")) {
    const auto flines = al_if(al_is_null(fnames), [&]() { return "    pass\n"; }, [&]() { return xar_pjtr_m_fmt_fields(fnames, ftypes, "object", "    ", "\n", "", nullptr); });
    return al_cat("@dataclass(frozen=True)\nclass ", cname, tgen_py, ":\n", flines, "\n");
  } else if (al_equal(lang, "js")) {
    const auto tmpl = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("/** @template ", al_string_join(tvars, ", "), " */\n"); });
    const auto args = al_string_join(fnames, ", ");
    const auto assigns = xar_js_struct_assigns(fnames, nullptr);
    return al_cat(tmpl, "class ", cname, " {\n  constructor(", args, ") {\n", assigns, "    Object.freeze(this);\n  }\n}\n\n");
  } else if (al_equal(lang, "ts")) {
    const auto flines = xar_pjtr_m_fmt_fields(fnames, ftypes, "unknown", "  readonly ", ";\n", "", nullptr);
    return al_cat("export interface ", cname, tgen_br, " {\n", flines, "}\n\n");
  } else {
    const auto flines = xar_pjtr_m_fmt_fields(fnames, ftypes, "Val", "    pub ", ",\n", "", nullptr);
    return al_cat(xar_t18b_rust_struct_derive(form, env, stbl), "pub struct ", cname, tgen_br, " {\n", flines, "}\n\n", xar_rust_struct_ctor(sname_raw, cname, tgen_br, fnames, ftypes, env, kw));
  }
}

/// Emit the Rust `make_*` struct constructor (the counterpart of the Go and Erlang ones) so rendered
/// `(make-X ...)` calls resolve, skipping it when the program defines that function itself.
[[nodiscard]] AlVal xar_rust_struct_ctor(auto sname_raw, auto cname, auto tgen, auto fnames, auto ftypes, auto env, auto kw) {
  const auto make_raw = al_cat("make-", sname_raw);
  if (!(al_is_null(al_get(xar_env_rmap(env), make_raw)))) {
    return "";
  } else {
    return al_cat("pub fn ", xar_sanitize_ident(make_raw, "rust", kw), tgen, "(", xar_pjtr_m_fmt_fields(fnames, ftypes, "Val", "", "", ", ", nullptr), ") -> ", cname, tgen, " {\n", "    ", cname, " {", al_if(al_is_null(fnames), [&]() { return ""; }, [&]() { return al_cat(" ", al_string_join(fnames, ", "), " "); }), "}\n}\n\n");
  }
}

/// Scoped symbol table and rendered spelling of a trait's type variable: inside a Rust trait it is
/// `Self`, every other target binds it to a PascalCase type parameter. Keep top-level `(fn ...)`
/// parameters as `impl Fn(...)` in Rust so trait declarations match their `impl` blocks.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_trait_tp_stbl(auto tyvar, auto lang, auto kw, auto stbl) {
  if (al_equal(tyvar, "")) {
    return std::make_tuple(stbl, "");
  } else {
    const auto tv = al_if(al_equal(lang, "rust"), [&]() { return "Self"; }, [&]() { return xar_pascal_ident(tyvar, kw); });
    return std::make_tuple(xar_stbl_with_tpset(stbl, al_put(AlMap{}, tyvar, tv)), tv);
  }
}

