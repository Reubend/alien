// [Alien pure view (cpp) | 37 fns, 0 structs | 12 effectful]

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
template <typename T> inline bool al_is_str(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_same_v<D, std::string> || std::is_same_v<D, const char*> || std::is_same_v<D, std::string_view>) { (void)x; return true; }
  else if constexpr (requires { x.is_str(); }) return x.is_str();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_str(*x);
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
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline AlVal al_print(const AlVal&) { return nullptr; }
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] int64_t xac_dispatch_build_st(XacOpts opts, std::string self_dir, int64_t t0, AlVal file_st);
[[nodiscard]] bool xac_rc_must_parse_loop(XacStrlist items);
[[nodiscard]] int64_t xac_reader_self_test();
[[nodiscard]] int64_t xac_output_mode_count(XacOpts opts);
[[nodiscard]] AlVal xac_active_non_compile_flag(XacOpts opts);

/// Return the compiler module names in Makefile COMPILER_MODULES order for --assemble.
[[nodiscard]] XacStrlist xac_compiler_modules() {
  return al_list(
    "xa_ir_asm.aln",
    "xa_ir_asm_enc.aln",
    "xa_obj_elf.aln",
    "xa_obj_macho.aln",
    "xa_obj_coff.aln",
    "xa_obj_wasm.aln",
    "xa_stdlib.aln",
    "xa_stdlib_embed.aln",
    "xa_air.aln",
    "xa_air_fmt.aln",
    "xa_air_verify.aln",
    "xa_air_verify_term.aln",
    "xa_air_verify_b.aln",
    "xa_air_lower.aln",
    "xa_air_lower_plan.aln",
    "xa_air_lower_expr.aln",
    "xa_air_lower_mod.aln",
    "xa_air_lower_dual.aln",
    "xa_air_lower_h2l.aln",
    "xa_air_lower_h2l_ops.aln",
    "xa_air_lower_h2l_flow.aln",
    "xa_air_lower_tvec.aln",
    "xa_ffi_abi.aln",
    "xa_air_rt.aln",
    "xa_air_rt_expand.aln",
    "xa_air_rt_core.aln",
    "xa_air_rt_core_str.aln",
    "xa_air_rt_link.aln",
    "xa_air_rt_link_b.aln",
    "xa_air_rt_pal.aln",
    "xa_air_rt_pal_ffi.aln",
    "xa_air_rt_pal_lib.aln",
    "xa_air_rt_pal_win.aln",
    "xa_air_rt_w1_num.aln",
    "xa_air_rt_w1_num_big.aln",
    "xa_air_rt_w1_data.aln",
    "xa_air_rt_w1_data_hamt_a.aln",
    "xa_air_rt_w1_data_hamt_b.aln",
    "xa_air_rt_w1_data_str.aln",
    "xa_air_rt_w1_data_pvec.aln",
    "xa_air_rt_w1_data_bytes.aln",
    "xa_air_rt_w1_data_poly.aln",
    "xa_air_rt_w1_data_aead.aln",
    "xa_air_rt_w1_data_blake2b.aln",
    "xa_air_rt_w1_data_sha1.aln",
    "xa_air_rt_w1_data_hmac.aln",
    "xa_air_rt_w1_data_modexp.aln",
    "xa_air_rt_w1_data_siv.aln",
    "xa_air_rt_w1_sys.aln",
    "xa_air_rt_w1_sys_gc.aln",
    "xa_air_rt_w1_sys_gc_b.aln",
    "xa_air_rt_w1_sys_io.aln",
    "xa_air_rt_w1_fd.aln",
    "xa_air_rt_w1_r5.aln",
    "xa_air_rt_w1_uring.aln",
    "xa_air_rt_w2_sb.aln",
    "xa_air_rt_w2_sb_iso.aln",
    "xa_air_rt_w2_par.aln",
    "xa_air_rt_w2_par_lock.aln",
    "xa_air_rt_w2_par_pool.aln",
    "xa_air_rt_w2_par_tcp.aln",
    "xa_air_rt_x64_tmpl.aln",
    "xa_air_rt_x64_tmpl_core.aln",
    "xa_air_rt_x64_tmpl_num.aln",
    "xa_air_rt_x64_tmpl_data.aln",
    "xa_air_rt_x64_tmpl_sys.aln",
    "xa_air_rt_x64_tmpl_sb.aln",
    "xa_air_rt_x64_tmpl_par.aln",
    "xa_air_rt_x64_tmpl_pal.aln",
    "xa_air_opt.aln",
    "xa_air_opt_b.aln",
    "xa_air_opt_airh.aln",
    "xa_air_opt_sroa.aln",
    "xa_air_opt_ipa.aln",
    "xa_air_opt_ipa_ret.aln",
    "xa_air_opt_airl_a.aln",
    "xa_air_opt_airl_a2.aln",
    "xa_air_opt_licm.aln",
    "xa_air_opt_loop.aln",
    "xa_air_opt_loop_vec.aln",
    "xa_air_opt_loop_vec_u8.aln",
    "xa_air_opt_loop_slp.aln",
    "xa_air_opt_loop_bw.aln",
    "xa_air_opt_kb.aln",
    "xa_air_opt_airl_c.aln",
    "xa_air_opt_airl_b.aln",
    "xa_air_opt_pwf.aln",
    "xa_air_ra.aln",
    "xa_air_ra_live.aln",
    "xa_air_ra_alloc.aln",
    "xa_air_ra_emit.aln",
    "xa_be_x64.aln",
    "xa_be_x64_isel_a.aln",
    "xa_be_x64_isel_a2.aln",
    "xa_be_x64_isel_b.aln",
    "xa_be_x64_isel_c.aln",
    "xa_be_x64_term.aln",
    "xa_be_x64_peep.aln",
    "xa_be_x64_peep_b.aln",
    "xa_be_x64_opts_a.aln",
    "xa_be_x64_opts_a2.aln",
    "xa_be_x64_opts_b.aln",
    "xa_be_x64_api.aln",
    "xa_be_x64_api_b.aln",
    "xa_be_x64_tramp.aln",
    "xa_be_x64_leaf.aln",
    "xa_be_leaf_iv.aln",
    "xa_be_leaf_rw.aln",
    "xa_be_leaf_rw2.aln",
    "xa_be_leaf_rw3.aln",
    "xa_be_leaf_unify.aln",
    "xa_be_leaf_splice.aln",
    "xa_be_leaf_frame.aln",
    "xa_be_leaf_mir.aln",
    "xa_be_leaf_a64.aln",
    "xa_be_leaf_unwind.aln",
    "xa_be_leaf_meta.aln",
    "xa_be_x64_media_leaf.aln",
    "xa_be_x64_r5_leaf.aln",
    "xa_be_a64.aln",
    "xa_be_a64_asm_a.aln",
    "xa_be_a64_asm_b.aln",
    "xa_be_a64_elf.aln",
    "xa_be_a64_abi.aln",
    "xa_be_a64_isel_a.aln",
    "xa_be_a64_isel_b.aln",
    "xa_be_a64_term.aln",
    "xa_be_a64_api_a.aln",
    "xa_be_a64_api_b.aln",
    "xa_be_a64_peep.aln",
    "xa_be_a64_prog_a.aln",
    "xa_be_a64_prog_b.aln",
    "xa_be_a64_media_leaf.aln",
    "xa_be_a64_r5_leaf.aln",
    "xa_be_a64_r5_leaf_b.aln",
    "xa_be_a64_tramp.aln",
    "xa_be_wasm.aln",
    "xa_be_wasm_isel.aln",
    "xa_be_wasm_isel_b.aln",
    "xa_be_wasm_vec.aln",
    "xa_be_wasm_vec_b.aln",
    "xa_be_wasm_diet.aln",
    "xa_be_wasm_cfg.aln",
    "xa_be_wasm_media_leaf.aln",
    "xa_be_wasm_r5_leaf.aln",
    "xa_comp_mac.aln",
    "xa_comp_mac_struct.aln",
    "xa_comp_newtype.aln",
    "xa_comp_mac_match.aln",
    "xa_comp_mpat.aln",
    "xa_comp_mac_expand.aln",
    "xa_comp_mac_expand_b.aln",
    "xa_comp_mac_hygiene.aln",
    "xa_comp_mac_module.aln",
    "xa_comp_traits.aln",
    "xa_comp_traits_mono.aln",
    "xa_comp_traits_prepass.aln",
    "xa_comp_traits_mp.aln",
    "xa_comp_traits_at.aln",
    "xa_comp_traits_xu.aln",
    "xa_comp_tref.aln",
    "xa_comp_trdyn.aln",
    "xa_comp_types.aln",
    "xa_comp_types_unify.aln",
    "xa_comp_types_join.aln",
    "xa_comp_types_bipoly.aln",
    "xa_comp_types_apply.aln",
    "xa_comp_types_chk.aln",
    "xa_comp_types_strict.aln",
    "xa_comp_nt_erase.aln",
    "xa_comp_o2.aln",
    "xa_comp_o2_rewrite.aln",
    "xa_comp_o2_fbip.aln",
    "xa_air_opt_r2.aln",
    "xa_air_opt_r3.aln",
    "xa_air_opt_r4.aln",
    "xa_air_opt_lsr.aln",
    "xa_air_opt_r5.aln",
    "xa_air_opt_r6.aln",
    "xa_air_opt_r7.aln",
    "xa_air_opt_r8.aln",
    "xa_comp_o2_noalloc.aln",
    "xa_comp_caps.aln",
    "xa_comp_caps_check.aln",
    "xa_comp_borrow.aln",
    "xa_comp_effclaim.aln",
    "xa_comp_sym.aln",
    "xa_comp_vecn.aln",
    "xa_comp_vecn_lin.aln",
    "xa_comp_vecn_unify.aln",
    "xa_comp_refine.aln",
    "xa_comp_refine_ctr.aln",
    "xa_comp_rec.aln",
    "xa_comp_rec_ty.aln",
    "xa_comp_mty.aln",
    "xa_comp_mod.aln",
    "xa_comp_mod_b.aln",
    "xa_comp_mod_xao.aln",
    "xa_comp_mod_iface.aln",
    "xa_comp_mod_macro.aln",
    "xa_comp_mod_mprelude.aln",
    "xa_comp_mod_mir.aln",
    "xa_comp_mod_tramp.aln",
    "xa_comp_mod_m4b.aln",
    "xa_comp_mod_m4b_b.aln",
    "xa_comp_mod_obj.aln",
    "xa_comp_mod_freestanding.aln",
    "xa_comp_modscope.aln",
    "xa_comp_word.aln",
    "xa_comp_aead_x64.aln",
    "xa_comp_aead_simd_x64.aln",
    "xa_comp_aead_a64.aln",
    "xa_dwarf_cfi.aln",
    "xa_dwarf.aln",
    "xa_dwarf_obj.aln",
    "xa_dwarf_stmt.aln",
    "xa_dwarf_a64.aln",
    "xa_dwarf_loc.aln",
    "xa_acr_driver.aln",
    "xa_acr_x64_switch.aln",
    "xa_acr_a64_switch.aln",
    "xa_acr_links.aln",
    "xa_acr_runtime.aln",
    "xa_acr_runtime_core.aln",
    "xa_acr_runtime_sched.aln",
    "xa_acr_dirty_io.aln",
    "xa_acr_dirty_io_pool.aln",
    "xa_acr_reactor.aln",
    "xa_acr_reactor_uring.aln",
    "xa_acr_reactor_core.aln",
    "xa_acr_reactor_net.aln",
    "xa_acr_reactor_node.aln",
    "xa_acr_reactor_tcp.aln",
    "xa_acr_uring_pbuf.aln",
    "xa_acr_par.aln",
    "xa_acr_pass.aln",
    "xa_acr_compile.aln",
    "xa_acr_compile_a64.aln"
  );
}

/// Whitelist option keys permitted alongside --fmt / --fmt-in-place / --fmt-check.
[[nodiscard]] bool xac_fmt_allowed_key_p(std::string k) {
  return (al_equal(k, "lean-out-flag") ||
    al_equal(k, "fmt") ||
    al_equal(k, "fmt-in-place") ||
    al_equal(k, "fmt-check") ||
    al_equal(k, "fmt-bin") ||
    al_equal(k, "no-letstar") ||
    al_equal(k, "no-thread") ||
    al_equal(k, "no-cond") ||
    al_equal(k, "no-and") ||
    al_equal(k, "file") ||
    al_equal(k, "orig-file") ||
    al_equal(k, "json"));
}

/// Convert an internal options map key back into its user-facing '--flag' spelling for error messages.
[[nodiscard]] std::string xac_flag_for_key(XacOpts opts, std::string k) {
  if (al_equal(k, "lean-out")) {
    return al_narrow<std::string>(al_map_get_or(opts, "lean-out-flag", "--lean-out"));
  } else if (al_equal(k, "aln-manifest")) {
    return "--aln-manifest";
  } else if (al_equal(k, "link-libs-rev")) {
    return "--link-lib";
  } else if (al_equal(k, "link-dirs-rev")) {
    return "--link-dir";
  } else if (al_equal(k, "quoted-defs-rev")) {
    return "--quoted-def";
  } else if (al_equal(k, "sources-rev")) {
    return "--source";
  } else if (al_equal(k, "a64-lse")) {
    if (al_equal(al_get(opts, "a64-lse"), "off")) {
      return "--no-a64-lse";
    } else {
      return "--a64-lse";
    }
  } else if (al_equal(k, "a64-dotprod")) {
    if (al_equal(al_get(opts, "a64-dotprod"), "off")) {
      return "--no-a64-dotprod";
    } else {
      return "--a64-dotprod";
    }
  } else {
    return al_cat("--", k);
  }
}

/// Find the first active CLI option key incompatible with --fmt mode.
[[nodiscard]] AlVal xac_fmt_bad_key(XacStrlist ks, XacOpts opts) {
  return xac_find_bad_opt_key(ks, opts, xac_fmt_allowed_key_p);
}

/// Reject formatter-only flags (--fmt-bin, --no-letstar/thread/cond/and) when --fmt is not enabled.
[[nodiscard]] AlVal xac_fmt_only_opt_err(XacOpts opts) {
  if (al_truthy(al_get(opts, "fmt"))) {
    return nullptr;
  } else if (!(al_is_null(al_get(opts, "fmt-bin")))) {
    return "--fmt-bin is only valid with --fmt/--fmt-in-place/--fmt-check";
  } else if (al_truthy(al_get(opts, "no-letstar"))) {
    return "--no-letstar is only valid with --fmt/--fmt-in-place/--fmt-check";
  } else if (al_truthy(al_get(opts, "no-thread"))) {
    return "--no-thread is only valid with --fmt/--fmt-in-place/--fmt-check";
  } else if (al_truthy(al_get(opts, "no-cond"))) {
    return "--no-cond is only valid with --fmt/--fmt-in-place/--fmt-check";
  } else if (al_truthy(al_get(opts, "no-and"))) {
    return "--no-and is only valid with --fmt/--fmt-in-place/--fmt-check";
  } else {
    return nullptr;
  }
}

/// Reject mode-specific flags (--out/--lean-out/--render-out, --dry-run, --annotate, --module/--lean-module)
/// when their owning mode is not selected so options are never silently ignored.
// local
[[nodiscard]] AlVal xac_mode_only_opt_err(XacOpts opts) {
  if ((!(al_is_null(al_get(opts, "lean-out")))) &&
    (!(al_truthy(al_get(opts, "fmt")))) &&
    (!(al_truthy(al_get(opts, "lean")))) &&
    al_is_null(al_get(opts, "render")) &&
    (!(al_truthy(al_get(opts, "expand-macros")))) &&
    (!(al_truthy(al_get(opts, "emit-air")))) &&
    (!(al_truthy(al_get(opts, "emit-air-l"))))) {
    return al_cat(xac_flag_for_key(opts, "lean-out"), " is only valid with --lean, --render, --expand-macros, or --emit-air/--emit-air-l (use --bin/--out-elf for executables)");
  } else if (al_truthy(al_get(opts, "dry-run")) && al_is_null(al_get(opts, "setup-git-diff"))) {
    return "--dry-run is only valid with --setup-git-diff";
  } else if (al_truthy(al_get(opts, "annotate")) && al_is_null(al_get(opts, "render"))) {
    return "--annotate is only valid with --render";
  } else if ((!(al_is_null(al_get(opts, "lean-module")))) && (!(al_truthy(al_get(opts, "lean"))))) {
    return "--module/--lean-module is only valid with --lean";
  } else {
    return nullptr;
  }
}

/// Reject mutually exclusive or incompatible flag combinations with --fmt mode.
[[nodiscard]] AlVal xac_fmt_conflict_err(XacOpts opts) {
  if (al_truthy(al_get(opts, "fmt-in-place")) && al_truthy(al_get(opts, "fmt-check"))) {
    return "--fmt-in-place and --fmt-check are mutually exclusive";
  } else if (al_truthy(al_get(opts, "o1-set"))) {
    return "--fmt cannot be combined with -O1";
  } else if (!(al_is_null(al_get(opts, "manifest")))) {
    return "--fmt cannot be combined with --aln-manifest (use --file <path>)";
  } else {
    const auto badk = xac_fmt_bad_key(al_map_keys(opts), opts);
    if (al_is_null(badk)) {
      return nullptr;
    } else {
      return al_cat("--fmt cannot be combined with ", xac_flag_for_key(opts, badk));
    }
  }
}

/// Check for tool modes that bypass AOT compilation, even if a source input is present.
[[nodiscard]] bool xac_non_compile_mode_p(XacOpts opts) {
  return (al_truthy(al_get(opts, "reader-self-test")) ||
    al_truthy(al_get(opts, "verify")) ||
    al_truthy(al_get(opts, "verify-native")) ||
    al_truthy(al_get(opts, "compile-daemon")) ||
    al_truthy(al_get(opts, "daemon-start")) ||
    al_truthy(al_get(opts, "daemon-stop")) ||
    al_truthy(al_get(opts, "daemon-status")) ||
    al_truthy(al_get(opts, "eval-fast")) ||
    al_truthy(al_get(opts, "setup-git-diff")) ||
    al_truthy(al_get(opts, "jit-aln")) ||
    al_truthy(al_get(opts, "lean")) ||
    al_truthy(al_get(opts, "expand-macros")) ||
    al_truthy(al_get(opts, "emit-air")) ||
    al_truthy(al_get(opts, "emit-air-l")) ||
    al_truthy(al_get(opts, "render")) ||
    al_truthy(al_get(opts, "fmt")));
}

/// Check whether assembly can chain into another mode or an AOT compile.
[[nodiscard]] bool xac_has_action_after_assemble(XacOpts opts) {
  return (xac_non_compile_mode_p(opts) ||
    al_truthy(al_get(opts, "file")) ||
    al_truthy(al_get(opts, "manifest")));
}

/// Reject incompatible source inputs before dispatch, stream reads, or other side effects.
[[nodiscard]] AlVal xac_source_output_conflict_err(XacOpts opts) {
  const auto file_p = al_get(opts, "file");
  const auto man_p = al_get(opts, "manifest");
  const auto auto_xao = al_get(opts, "auto-xao");
  if (al_truthy(file_p) && al_truthy(man_p)) {
    return "--file and --aln-manifest are mutually exclusive";
  } else if (al_truthy(al_get(opts, "jit-aln")) && (al_truthy(file_p) || al_truthy(man_p))) {
    return "--jit-aln is mutually exclusive with --file and --aln-manifest";
  } else if (al_truthy(auto_xao) && al_truthy(man_p)) {
    return "--auto-xao cannot be combined with --aln-manifest (use --file <path>)";
  } else {
    return nullptr;
  }
}

/// Reject --check-only without a source or with any artifact, run, ACR or non-compile mode (it never publishes or runs).
// local
[[nodiscard]] AlVal xac_check_only_conflict_err(XacOpts opts) {
  const auto nc = xac_active_non_compile_flag(opts);
  if (!(al_truthy(al_get(opts, "check-only")))) {
    return nullptr;
  } else if (al_is_null(al_get(opts, "file")) && al_is_null(al_get(opts, "manifest"))) {
    return "--check-only requires --file <path> or --aln-manifest <path>";
  } else if (!al_is_null(nc)) {
    return al_cat("--check-only cannot be combined with ", nc);
  } else if (xac_output_mode_count(opts) > int64_t{0}) {
    return "--check-only cannot be combined with --bin/--out-elf, --out-obj, --link-exe, --link-shared, or --link-staticlib";
  } else if (!(al_is_null(al_get(opts, "run")))) {
    return "--check-only cannot be combined with --run";
  } else if (al_truthy(al_get(opts, "acr"))) {
    return "--check-only cannot be combined with --acr";
  } else if (al_truthy(al_get(opts, "lib"))) {
    return "--check-only cannot be combined with --lib";
  } else if (!(al_is_null(al_get(opts, "lib-tc")))) {
    return "--check-only cannot be combined with --lib-tc";
  } else if (al_truthy(al_get(opts, "win64-leaf-tier2"))) {
    return "--check-only cannot be combined with --win64-leaf-tier2";
  } else if (al_truthy(al_get(opts, "strict-c-abi"))) {
    return "--check-only cannot be combined with --strict-c-abi";
  } else if (!(al_is_null(al_get(opts, "a64-lse")))) {
    return al_cat("--check-only cannot be combined with ", (al_equal(al_get(opts, "a64-lse"), "off") ? "--no-a64-lse" : "--a64-lse"));
  } else if (!(al_is_null(al_get(opts, "a64-dotprod")))) {
    return al_cat("--check-only cannot be combined with ", (al_equal(al_get(opts, "a64-dotprod"), "off") ? "--no-a64-dotprod" : "--a64-dotprod"));
  } else if (!(al_is_null(al_get(opts, "assemble")))) {
    return "--check-only cannot be combined with --assemble";
  } else {
    return nullptr;
  }
}

/// Top-level mode dispatcher with optional cached sys-stat tuple for --file.
// local
// effects: (!io !fs !net !exec !try)
[[nodiscard]] int64_t xac_dispatch_st(XacOpts opts, std::string self_dir, int64_t t0, AlVal file_st) {
  if (al_truthy(al_get(opts, "help"))) {
    return xac_print_help();
  } else if (al_truthy(xac_freestanding_target_p(opts)) && (!(al_truthy(al_get(opts, "lean"))))) {
    return xac_dispatch_freestanding(opts, self_dir, t0);
  } else if (al_truthy(al_get(opts, "native")) &&
    al_is_null(al_get(opts, "verify")) &&
    al_is_null(al_get(opts, "verify-native"))) {
    return xac_err_opts(
      opts,
      "cli",
      "--native is only valid with --verify (use --verify --native or --verify-native)",
      int64_t{1},
      t0
    );
  } else if (al_truthy(al_get(opts, "verify-native")) ||
    (al_truthy(al_get(opts, "verify")) && al_truthy(al_get(opts, "native")))) {
    return xac_do_verify_native(opts, self_dir, t0);
  } else {
    const auto asm_dir = al_get(opts, "assemble");
    if (!al_is_null(asm_dir)) {
      const auto has_next = xac_has_action_after_assemble(opts);
      const auto emit_asm = (al_is_null(al_get(opts, "json")) || (!al_truthy(has_next)));
      const auto arc = xac_do_assemble(asm_dir, opts, emit_asm, t0);
      if ((!(arc == int64_t{0})) || (!al_truthy(has_next))) {
        return arc;
      } else {
        return xac_dispatch_build_st(opts, self_dir, t0, nullptr);
      }
    } else {
      return xac_dispatch_build_st(opts, self_dir, t0, file_st);
    }
  }
}

/// Dispatch parsed CLI options with optional cached sys-stat tuple for --file.
// local
// effects: (!io !fs !net !exec !try)
[[nodiscard]] int64_t xac_dispatch_build_st(XacOpts opts, std::string self_dir, int64_t t0, AlVal file_st) {
  if (al_truthy(xac_freestanding_target_p(opts)) && (!(al_truthy(al_get(opts, "lean"))))) {
    return xac_dispatch_freestanding(opts, self_dir, t0);
  } else if (al_truthy(al_get(opts, "reader-self-test"))) {
    return xac_reader_self_test();
  } else if (al_truthy(al_get(opts, "native")) &&
    al_is_null(al_get(opts, "verify")) &&
    al_is_null(al_get(opts, "verify-native"))) {
    return xac_err_opts(
      opts,
      "cli",
      "--native is only valid with --verify (use --verify --native or --verify-native)",
      int64_t{1},
      t0
    );
  } else if (al_truthy(al_get(opts, "verify-native"))) {
    return xac_do_verify_native(opts, self_dir, t0);
  } else if (al_truthy(al_get(opts, "verify"))) {
    return xac_do_verify(opts, self_dir, t0);
  } else if (al_truthy(al_get(opts, "compile-daemon"))) {
    return xac_do_daemon(opts, self_dir, t0);
  } else if (al_truthy(al_get(opts, "daemon-start"))) {
    return xac_do_daemon_start(opts, self_dir, t0);
  } else if (al_truthy(al_get(opts, "daemon-stop"))) {
    return xac_do_daemon_stop(opts, t0);
  } else if (al_truthy(al_get(opts, "daemon-status"))) {
    return xac_do_daemon_status(opts, t0);
  } else if (!(al_is_null(al_get(opts, "eval-fast")))) {
    return xac_do_eval_fast(opts, self_dir, t0);
  } else if (!(al_is_null(al_get(opts, "setup-git-diff")))) {
    return xac_do_setup_git_diff(opts, self_dir, t0);
  } else if (!(al_is_null(al_get(opts, "jit-aln")))) {
    return xac_do_jit(opts, self_dir, t0);
  } else if (al_truthy(al_get(opts, "lean"))) {
    return xac_do_lean(opts, self_dir, t0);
  } else if (al_truthy(al_get(opts, "expand-macros"))) {
    return xac_do_expand_macros(opts, self_dir, t0);
  } else if (al_truthy(al_get(opts, "emit-air")) || al_truthy(al_get(opts, "emit-air-l"))) {
    return xac_do_emit_air(opts, self_dir, t0);
  } else if (!(al_is_null(al_get(opts, "render")))) {
    return xac_do_render(opts, self_dir, t0);
  } else if (al_truthy(al_get(opts, "fmt"))) {
    return xac_do_fmt(opts, self_dir, t0);
  } else {
    return xac_do_compile_st(opts, self_dir, t0, file_st);
  }
}

/// Return embedded reader edge-case snippets (|...| escapes, quasiquote, BOM/NBSP/CR comments, shebang, malformed forms) for --reader-self-test.
[[nodiscard]] XacStrlist xac_rc_snippets() {
  return al_list(
    "(def f (x) (+ x 1) '|;| (+ x 1000))",
    "(def zz () '|nil)|) (def y () 1)",
    "(a |b c| d) |;| |\"| |)| |(| 1.5 -0.0 1e5 a.b 1. .5",
    "(a . b) (a |.| b) '|x| #(|y| 1.5) ''q",
    "\"str \\\" ; | (\" (x) ; comment | \" ( \n (y)",
    "; only a comment |\n",
    "`(a ,x ,@xs) `(a `(b ,(c ,d)))",
    "'(a,b a`b a,@b ,,c `,d ,@e x# y#z)",
    "#!/usr/bin/env alien-run\n(+ 1 2)",
    "#!/bin/sh",
    "#!/bin/sh\n; comment\n(list 1 2)",
    "#!/bin/sh (unclosed \"quote\n(+ 3 4)",
    " #!/bin/sh\n(a)",
    "(a)\n#!/bin/sh",
    al_cat(al_bytes_byte(int64_t{239}), al_bytes_byte(int64_t{187}), al_bytes_byte(int64_t{191}), "#!/bin/sh\n(a)"),
    " #!/bin/sh (\n1",
    "(a)\n#!/bin/sh (\n",
    al_cat("(a", al_bytes_byte(int64_t{12}), "b", al_bytes_byte(int64_t{11}), "c ", al_bytes_byte(int64_t{194}), al_bytes_byte(int64_t{160}), "d ", al_bytes_byte(int64_t{239}), al_bytes_byte(int64_t{187}), al_bytes_byte(int64_t{191}), "e)"),
    al_cat(al_bytes_byte(int64_t{239}), al_bytes_byte(int64_t{187}), al_bytes_byte(int64_t{191}), "(a) (b)"),
    al_cat("(a) ; c", al_bytes_byte(int64_t{13}), "(b)", al_bytes_byte(int64_t{10}), "(d)"),
    al_cat("(a) ; c", al_bytes_byte(int64_t{12}), "(b)", al_bytes_byte(int64_t{11}), "(c)", al_bytes_byte(int64_t{10}), "(d)"),
    "(a",
    "\"abc",
    "(a |b)",
    ")",
    "#(a . b)",
    "'",
    "(a '(",
    "|"
  );
}

/// Agreed behaviour (readers review): these must be ACCEPTED by the native reader (agreement alone would also
/// pass if every reader rejected them).  \f, \v, NBSP and the BOM are ordinary symbol bytes; `;` comments end only at \n;
/// `#!` at byte offset 0 skips to `\n` or EOF.
// effects: !try
[[nodiscard]] bool xac_rc_must_parse_p() {
  return xac_rc_must_parse_loop(
    al_list(
      "`(a ,x ,@xs) `(a `(b ,(c ,d)))",
      "'(a,b a`b a,@b ,,c `,d ,@e x# y#z)",
      "#!/usr/bin/env alien-run\n(+ 1 2)",
      "#!/bin/sh",
      "#!/bin/sh\n; comment\n(list 1 2)",
      "#!/bin/sh (unclosed \"quote\n(+ 3 4)",
      al_cat("(a", al_bytes_byte(int64_t{12}), "b", al_bytes_byte(int64_t{11}), "c)"),
      al_cat("(", al_bytes_byte(int64_t{194}), al_bytes_byte(int64_t{160}), "d)"),
      al_cat(al_bytes_byte(int64_t{239}), al_bytes_byte(int64_t{187}), al_bytes_byte(int64_t{191}), "(a) (b)"),
      al_cat("(a) ; c", al_bytes_byte(int64_t{13}), "(b)", al_bytes_byte(int64_t{10}), "(d)")
    )
  );
}

/// Verify every snippet in the required-acceptance list parses cleanly under builtin parse-lisp.
// effects: !try
[[nodiscard]] bool xac_rc_must_parse_loop(XacStrlist items) {
  if (al_is_null(items)) {
    return true;
  } else if (al_eq(al_at_c<0>(al_try([=]() -> AlVal {
    return al_parse_lisp(al_head(items));
  })), al_sym("ok"))) {
    return xac_rc_must_parse_loop(al_tail(items));
  } else {
    return false;
  }
}

/// Assert exact parsed form counts for form-feed, CR-in-comment, comma-in-quoted-list, and line-0-only shebang edge cases.
// effects: !try
[[nodiscard]] bool xac_rc_form_count_ok_p() {
  const auto a = al_try([=]() -> AlVal {
    return al_parse_lisp(al_cat("(a", al_bytes_byte(int64_t{12}), "b)"));
  });
  const auto c = al_try([=]() -> AlVal {
    return al_parse_lisp(al_cat("(a) ; c", al_bytes_byte(int64_t{13}), "(b)", al_bytes_byte(int64_t{10}), "(d)"));
  });
  const auto q = al_try([=]() -> AlVal {
    return al_parse_lisp("'(a,b)");
  });
  const auto sb1 = al_try([=]() -> AlVal {
    return al_parse_lisp("#!/usr/bin/env alien-run\n(+ 1 2)");
  });
  const auto sb0 = al_try([=]() -> AlVal {
    return al_parse_lisp("#!/bin/sh");
  });
  const auto sbs = al_try([=]() -> AlVal {
    return al_parse_lisp(" #!/bin/sh\n(a)");
  });
  const auto sb2 = al_try([=]() -> AlVal {
    return al_parse_lisp("(a)\n#!/bin/sh");
  });
  const auto sbb = al_try([=]() -> AlVal {
    return al_parse_lisp(al_cat(al_bytes_byte(int64_t{239}), al_bytes_byte(int64_t{187}), al_bytes_byte(int64_t{191}), "#!/bin/sh\n(a)"));
  });
  const auto sbe1 = al_try([=]() -> AlVal {
    return al_parse_lisp(" #!/bin/sh (\n1");
  });
  const auto sbe2 = al_try([=]() -> AlVal {
    return al_parse_lisp("(a)\n#!/bin/sh (\n");
  });
  return (al_eq(al_at_c<0>(a), al_sym("ok")) &&
    al_eq(al_at_c<0>(c), al_sym("ok")) &&
    al_eq(al_at_c<0>(q), al_sym("ok")) &&
    al_eq(al_at_c<0>(sb1), al_sym("ok")) &&
    al_eq(al_at_c<0>(sb0), al_sym("ok")) &&
    al_eq(al_at_c<0>(sbs), al_sym("ok")) &&
    al_eq(al_at_c<0>(sb2), al_sym("ok")) &&
    al_eq(al_at_c<0>(sbb), al_sym("ok")) &&
    (!(al_eq(al_at_c<0>(sbe1), al_sym("ok")))) &&
    (!(al_eq(al_at_c<0>(sbe2), al_sym("ok")))) &&
    (al_len(al_head(al_at_c<1>(a))) == int64_t{1}) &&
    (al_len(al_at_c<1>(c)) == int64_t{2}) &&
    (al_len(al_head(al_tail(al_head(al_at_c<1>(q))))) == int64_t{2}) &&
    (al_len(al_at_c<1>(sb1)) == int64_t{1}) &&
    al_equal(al_head(al_at_c<1>(sb1)), sexp(al_sym("+"), int64_t{1}, int64_t{2})) &&
    al_is_null(al_at_c<1>(sb0)) &&
    (al_len(al_at_c<1>(sbs)) == int64_t{2}) &&
    (al_len(al_at_c<1>(sb2)) == int64_t{2}) &&
    (al_len(al_at_c<1>(sbb)) == int64_t{2}));
}

/// Check that two parsed ASTs are structurally equal and format identically via format-program.
[[nodiscard]] bool xac_rc_same(AlVal a, AlVal b) {
  return (al_equal(a, b) && al_equal(format_program(a), format_program(b)));
}

/// Compare xac-parse-lisp against builtin parse-lisp on one input, requiring matching accept/reject and AST.
// effects: !try
[[nodiscard]] AlVal xac_rc_check(std::string txt) {
  const auto b = al_try([=]() -> AlVal {
    return al_parse_lisp(txt);
  });
  const auto m = xac_parse_lisp(txt);
  if (al_eq(al_at_c<0>(b), al_sym("ok"))) {
    if (al_is_null(al_head(m))) {
      return "tool rejects input the compiler accepts";
    } else if (xac_rc_same(al_at_c<1>(b), al_tail(m))) {
      return nullptr;
    } else {
      return "AST differs from the compiler's reader";
    }
  } else if (al_truthy(al_head(m))) {
    return "tool accepts input the compiler rejects";
  } else {
    return nullptr;
  }
}

/// Run reader-parity checks over every embedded snippet, returning the first failure message or nil.
// effects: !try
[[nodiscard]] AlVal xac_rc_check_all(XacStrlist items, int64_t i) {
  if (al_is_null(items)) {
    return nullptr;
  } else {
    const auto e = xac_rc_check(al_head(items));
    if (al_is_null(e)) {
      return xac_rc_check_all(al_tail(items), al_fx_add(i, int64_t{1}));
    } else {
      return al_cat("snippet ", al_str(i), ": ", e);
    }
  }
}

/// Locate tests/reader_corpus.aln from the repo root or one directory below.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_rc_corpus_path() {
  if (!al_is_null(al_sys_stat("tests/reader_corpus.aln"))) {
    return "tests/reader_corpus.aln";
  } else if (!al_is_null(al_sys_stat("../tests/reader_corpus.aln"))) {
    return "../tests/reader_corpus.aln";
  } else {
    return nullptr;
  }
}

/// Handle --reader-self-test: verify CLI reader parity and import prescan against the compiler's builtin reader.
// effects: (!io !fs-ro !try)
[[nodiscard]] int64_t xac_reader_self_test() {
  const auto e1 = xac_rc_check_all(xac_rc_snippets(), int64_t{0});
  const auto imp_ok = al_and(
    xac_may_have_import_p("(def a () '|\"|) (import m)"),
    [&]() -> AlVal {
      return al_and(
        xac_may_have_import_p("(def a () '|;|) (IMPORT m)"),
        [&]() -> AlVal {
          return al_and(
            xac_may_have_import_p("(ImPoRt m)"),
            [&]() -> AlVal {
              return al_and(
                xac_may_have_import_p("(|i\\mport| m)"),
                [&]() -> AlVal {
                  return al_and(
                    xac_may_have_import_p("\\"),
                    [&]() -> AlVal {
                      return (!(al_truthy(xac_may_have_import_p("(def a () 1)"))));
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
  const auto args_ok = al_and(
    al_head(xac_validate_args("")),
    [&]() -> AlVal {
      return al_and(
        al_head(xac_validate_args("  ")),
        [&]() -> AlVal {
          return al_and(
            al_head(xac_validate_args("; comment")),
            [&]() -> AlVal {
              return al_and(
                al_head(xac_validate_args("()")),
                [&]() -> AlVal {
                  return al_and(
                    al_head(xac_validate_args("(|a b| 2.5) ; comment")),
                    [&]() -> AlVal {
                      return (al_is_null(al_head(xac_validate_args("(42) (43)"))) &&
                        al_is_null(al_head(xac_validate_args("(42) tail"))) &&
                        al_is_null(al_head(xac_validate_args("(42 . 43)"))));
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
  const auto cp = xac_rc_corpus_path();
  const auto e2 = al_if(al_is_null(cp), [&]() { return nullptr; }, [&]() { return xac_rc_check(al_read_file(cp)); });
  const auto e3 = al_if((xac_rc_must_parse_p() && xac_rc_form_count_ok_p()), [&]() { return nullptr; }, [&]() { return "agreed reader syntax or whitespace bytes not accepted"; });
  const auto b_ok = [&]() -> AlVal {
    const auto b1 = xac_concat_pair_contents_loop(
      al_list(
        al_cons("a.aln", "(module a (export f) (def f () 1))"),
        al_cons("b.aln", "#!/usr/bin/env alien\n(import a)\n(def main () (a/f))")
      ),
      nullptr
    );
    const auto p1 = al_try([=]() -> AlVal {
      return al_parse_lisp(b1);
    });
    const auto b2 = xac_concat_pair_contents_loop(
      al_list(al_cons("a.aln", "#!/bin/sh\n#!/not-a-shebang\n(a)")),
      nullptr
    );
    const auto p2 = al_try([=]() -> AlVal {
      return al_parse_lisp(b2);
    });
    return (al_eq(al_at_c<0>(p1), al_sym("ok")) &&
      (al_len(al_at_c<1>(p1)) == int64_t{3}) &&
      al_eq(al_at_c<0>(p2), al_sym("ok")) &&
      (al_len(al_at_c<1>(p2)) == int64_t{2}));
  }();
  const auto dup_ok = [&]() -> AlVal {
    const auto f1 = al_tail(xac_parse_lisp("(def (gid a) ((x a)) -> a x)"));
    const auto f2 = al_tail(xac_parse_lisp("(def (gid a) ((x a)) -> a x)"));
    const auto s1 = xac_dup_scan_forms(f1, "a.aln", AlMap{}, nullptr);
    const auto r2 = al_if(al_is_map(s1), [&]() { return xac_dup_scan_forms(f2, "b.aln", s1, nullptr); }, [&]() { return ""; });
    return (al_is_str(r2) &&
      (al_string_find(r2, "Duplicate definition of gid", int64_t{0}) >= int64_t{0}));
  }();
  const auto mode_opt_ok = [&]() -> AlVal {
    const auto p = [=](XacStrlist xs) -> AlVal {
      const auto r = xac_parse_args_loop(xs, xac_default_opts());
      if (al_truthy(al_head(r))) {
        return xac_mode_only_opt_err(al_tail(r));
      } else {
        return "parse-err";
      }
    };
    return (al_is_str(p(al_list("--file", "a.aln", "--out", "b"))) &&
      al_is_str(p(al_list("--file", "a.aln", "--lean-out", "b"))) &&
      al_is_str(p(al_list("--file", "a.aln", "--render-out", "b"))) &&
      al_is_str(p(al_list("--file", "a.aln", "--dry-run"))) &&
      al_is_str(p(al_list("--file", "a.aln", "--annotate"))) &&
      al_is_str(p(al_list("--file", "a.aln", "--module", "M"))) &&
      al_is_null(p(al_list("--file", "a.aln", "--lean", "--out", "b", "--module", "M"))) &&
      al_is_null(p(al_list("--file", "a.aln", "--render", "py", "--out", "b", "--annotate"))) &&
      al_is_null(p(al_list("--file", "a.aln", "--expand-macros", "--out", "b"))) &&
      al_is_null(p(al_list("--file", "a.aln", "--emit-air", "--out", "b"))) &&
      al_is_null(p(al_list("--setup-git-diff", "py", "--dry-run"))));
  }();
  if (al_is_null(cp)) {
    (void)(al_print("[SKIP] reader-corpus: tests/reader_corpus.aln not found (run from the repo root)"));
  } else {
    (void)(al_print(al_cat((al_is_null(e2) ? "[PASS] " : "[FAIL] "), "reader-corpus ", cp, al_if(al_is_null(e2), [&]() { return ""; }, [&]() { return al_cat(": ", e2); }))));
  }
  (void)(al_print(al_cat((al_is_null(e1) ? "[PASS] " : "[FAIL] "), "reader-snippets", al_if(al_is_null(e1), [&]() { return ""; }, [&]() { return al_cat(": ", e1); }))));
  (void)(al_print(al_cat((al_is_null(e3) ? "[PASS] " : "[FAIL] "), "reader-agreed-syntax", al_if(al_is_null(e3), [&]() { return ""; }, [&]() { return al_cat(": ", e3); }))));
  (void)(al_print(al_cat((al_truthy(imp_ok) ? "[PASS] " : "[FAIL] "), "import-prescan sees import after |...| tokens")));
  (void)(al_print(al_cat((al_truthy(b_ok) ? "[PASS] " : "[FAIL] "), "bundle-concat strips per-file byte-0 shebangs safely")));
  (void)(al_print(al_cat((al_truthy(args_ok) ? "[PASS] " : "[FAIL] "), "--args accepts one proper list")));
  (void)(al_print(al_cat((al_truthy(dup_ok) ? "[PASS] " : "[FAIL] "), "dup-scan detects cross-file generic (def (f a) ...) duplicates")));
  (void)(al_print(al_cat((al_truthy(mode_opt_ok) ? "[PASS] " : "[FAIL] "), "mode-only flags fail closed outside their owning modes")));
  if (al_is_null(e1) &&
    al_is_null(e2) &&
    al_is_null(e3) &&
    al_truthy(imp_ok) &&
    al_truthy(b_ok) &&
    al_truthy(args_ok) &&
    al_truthy(dup_ok) &&
    al_truthy(mode_opt_ok)) {
    return int64_t{0};
  } else {
    return int64_t{1};
  }
}

/// Reject --strict-types when combined with --no-typecheck or with non-compiling modes.
[[nodiscard]] AlVal xac_strict_types_conflict_err(XacOpts opts) {
  if (al_is_null(al_get(opts, "strict-types"))) {
    return nullptr;
  } else if (al_truthy(al_get(opts, "no-typecheck"))) {
    return al_cons("cli", "--strict-types cannot be combined with --no-typecheck");
  } else if (al_truthy(al_get(opts, "lean"))) {
    return al_cons("lean", "--lean cannot be combined with --strict-types");
  } else if (!(al_is_null(al_get(opts, "render")))) {
    return al_cons("render", "--render cannot be combined with --strict-types");
  } else if (al_truthy(al_get(opts, "daemon-start"))) {
    return al_cons("daemon-start", "--daemon-start cannot be combined with --strict-types (pass --strict-types per request on --fast or --eval-fast)");
  } else if (al_truthy(al_get(opts, "daemon-stop"))) {
    return al_cons("daemon-stop", "--daemon-stop cannot be combined with --strict-types");
  } else if (al_truthy(al_get(opts, "daemon-status"))) {
    return al_cons("daemon-status", "--daemon-status cannot be combined with --strict-types");
  } else if (!(al_is_null(al_get(opts, "setup-git-diff")))) {
    return al_cons("setup-git-diff", "--setup-git-diff cannot be combined with --strict-types");
  } else if (al_truthy(al_get(opts, "reader-self-test"))) {
    return al_cons("cli", "--reader-self-test cannot be combined with --strict-types");
  } else if ((!(al_is_null(al_get(opts, "assemble")))) && (!xac_has_action_after_assemble(opts))) {
    return al_cons("assemble", "--assemble cannot be combined with --strict-types");
  } else {
    return nullptr;
  }
}

/// Map a stock ACR compile entry onto its `--acr-rt-qos` variant (mirrors xa-acr-rt-qos-entry in
/// src/xa_acr_driver.aln), so the flag swaps exactly the compiler `--call` target and nothing else.
[[nodiscard]] std::string xac_acr_rt_qos_entry(std::string base) {
  if (al_equal(base, "xa-acr-compile-elf-packed")) {
    return "xa-acr-compile-elf-rt-qos-packed";
  } else if (al_equal(base, "xa-acr-compile-elf-o2-packed")) {
    return "xa-acr-compile-elf-o2-rt-qos-packed";
  } else if (al_equal(base, "xa-acr-compile-elf-coop-packed")) {
    return "xa-acr-compile-elf-coop-rt-qos-packed";
  } else if (al_equal(base, "xa-acr-compile-a64-elf-packed")) {
    return "xa-acr-compile-a64-elf-rt-qos-packed";
  } else if (al_equal(base, "xa-acr-compile-a64-elf-o2-packed")) {
    return "xa-acr-compile-a64-elf-o2-rt-qos-packed";
  } else if (al_equal(base, "xa-acr-compile-a64-elf-coop-packed")) {
    return "xa-acr-compile-a64-elf-coop-rt-qos-packed";
  } else {
    throw std::runtime_error(al_str(al_cat("--acr-rt-qos: no rt-qos variant of ", base)));
  }
}

/// Reject invalid --acr option combinations and ACR-only flags used without --acr.
[[nodiscard]] AlVal xac_acr_conflict_err(XacOpts opts) {
  if (al_is_null(al_get(opts, "acr"))) {
    if (al_truthy(al_get(opts, "acr-coop"))) {
      return al_cons("cli", "--acr-coop requires --acr (or --runtime acr)");
    } else if (al_truthy(al_get(opts, "acr-rt-qos"))) {
      return al_cons("cli", "--acr-rt-qos requires --acr (or --runtime acr)");
    } else if (!(al_is_null(al_get(opts, "acr-workers")))) {
      return al_cons("cli", "--acr-workers requires --acr (or --runtime acr)");
    } else if (al_truthy(al_get(opts, "no-actor-fastpath"))) {
      return al_cons("cli", "--no-actor-fastpath requires --acr (or --runtime acr)");
    } else {
      return nullptr;
    }
  } else if (!(al_is_null(al_get(opts, "lib-tc")))) {
    return al_cons("compile", al_cat("--acr cannot be combined with --lib-tc=", al_get(opts, "lib-tc")));
  } else if (al_truthy(al_get(opts, "win64-leaf-tier2"))) {
    return al_cons("compile", "--acr cannot be combined with --win64-leaf-tier2");
  } else if (al_truthy(xac_acr_obj_target_p(opts)) && (!al_truthy(xac_obj_mode_p(opts)))) {
    return al_cons("compile", al_cat("--acr on ", al_get(opts, "target"), " builds ", xac_acr_obj_kind(opts), " object: use --out-obj (or --link-*)"));
  } else if (al_truthy(xac_acr_obj_target_p(opts)) &&
    (al_truthy(al_get(opts, "acr-coop")) || al_truthy(al_get(opts, "acr-rt-qos")))) {
    return al_cons("compile", al_cat("--acr-coop and --acr-rt-qos are not supported for ", al_get(opts, "target"), " ACR objects"));
  } else if (al_truthy(xac_acr_obj_target_p(opts)) &&
    ((!(al_is_null(al_get(opts, "acr-workers")))) ||
      al_truthy(al_get(opts, "no-actor-fastpath")))) {
    return al_cons("cli", "--acr-workers / --no-actor-fastpath apply to --acr runs; set ALIEN_ACR_WORKERS in the host process");
  } else if (al_truthy(xac_acr_obj_target_p(opts)) &&
    ((!(al_is_null(al_get(opts, "manifest")))) ||
      (!(al_is_null(al_get(opts, "minos")))) ||
      (!(al_is_null(al_get(opts, "sdk-version")))))) {
    return al_cons("compile", al_cat("--acr on ", al_get(opts, "target"), " supports --file, --lib, --lib-prefix, --emit-header, --emit-modulemap, --gc-size,", " --strict-types, --strict-c-abi and -O2"));
  } else if (al_truthy(xac_acr_obj_target_p(opts)) && al_truthy(al_get(opts, "no-typecheck"))) {
    return al_cons("compile", al_cat("--acr on ", al_get(opts, "target"), " does not support --no-typecheck"));
  } else if (al_truthy(xac_acr_obj_target_p(opts)) &&
    (al_truthy(al_get(opts, "check-contracts")) ||
      al_truthy(al_get(opts, "debug-info")) ||
      ((!(al_is_null(al_get(opts, "caps")))) && (!(al_equal(al_get(opts, "caps"), "all")))))) {
    return al_cons("compile", al_cat("--acr on ", al_or(al_get(opts, "target"), [&]() -> AlVal { return "x86-64-linux"; }), " does not support --caps (other than all), --check-contracts or -g"));
  } else if ((!al_truthy(xac_acr_obj_target_p(opts))) && (!al_truthy(xac_elf_exe_target_p(opts)))) {
    return al_cons("compile", al_cat("--acr is not supported on ", al_get(opts, "target"), " (ACR targets: x86-64-linux, aarch64-linux, and Apple / Android --out-obj objects)"));
  } else if ((!al_truthy(xac_acr_obj_target_p(opts))) &&
    (al_truthy(xac_obj_mode_p(opts)) || al_truthy(al_get(opts, "lib")))) {
    return al_cons("compile", "--acr can only be used with ELF compilation (--file or --aln-manifest)");
  } else if (al_truthy(al_get(opts, "acr-coop")) && al_truthy(al_get(opts, "o2"))) {
    return al_cons("compile", "--acr-coop cannot be combined with -O2");
  } else if (!(al_is_null(al_get(opts, "jit-aln")))) {
    return al_cons("cli", "--acr cannot be combined with --jit-aln");
  } else if (al_truthy(al_get(opts, "sandbox")) || al_truthy(al_get(opts, "safe-jit"))) {
    return al_cons("cli", "--acr cannot be combined with --sandbox or --safe-jit");
  } else if (al_truthy(al_get(opts, "fast"))) {
    return al_cons("compile", "--acr cannot be combined with --fast");
  } else if ((al_truthy(al_get(opts, "xao-cache")) || al_truthy(al_get(opts, "auto-xao"))) &&
    (!(al_equal(xac_xao_link_target(opts), "x86_64-linux")))) {
    return al_cons("compile", "--acr with --xao-cache or --auto-xao is currently supported for x86-64-linux only");
  } else if ((al_truthy(al_get(opts, "xao-cache")) || al_truthy(al_get(opts, "auto-xao"))) &&
    al_truthy(al_get(opts, "acr-rt-qos"))) {
    return al_cons("compile", "--acr-rt-qos cannot be combined with --xao-cache or --auto-xao");
  } else if (!(al_is_null(al_get(opts, "eval-fast")))) {
    return al_cons("cli", "--acr cannot be combined with --eval-fast");
  } else if (al_truthy(al_get(opts, "compile-daemon")) ||
    al_truthy(al_get(opts, "daemon-start")) ||
    al_truthy(al_get(opts, "daemon-stop")) ||
    al_truthy(al_get(opts, "daemon-status"))) {
    return al_cons("cli", "--acr cannot be combined with daemon modes");
  } else if (al_truthy(al_get(opts, "verify")) ||
    al_truthy(al_get(opts, "verify-native")) ||
    al_truthy(al_get(opts, "lean")) ||
    (!(al_is_null(al_get(opts, "render")))) ||
    al_truthy(al_get(opts, "fmt")) ||
    al_truthy(al_get(opts, "expand-macros")) ||
    al_truthy(al_get(opts, "emit-air")) ||
    al_truthy(al_get(opts, "emit-air-l")) ||
    (!(al_is_null(al_get(opts, "setup-git-diff")))) ||
    al_truthy(al_get(opts, "reader-self-test"))) {
    return al_cons("cli", "--acr can only be used with ELF compilation (--file or --aln-manifest)");
  } else if (!(al_is_null(al_get(opts, "trace")))) {
    return al_cons("compile", "--acr does not support --trace");
  } else if (al_truthy(al_get(opts, "profile"))) {
    return al_cons("compile", (al_truthy(al_get(opts, "profile-json")) ? "--acr does not support --profile-json" : "--acr does not support --profile"));
  } else {
    return nullptr;
  }
}

/// Name the batch-compile, daemon-control or warm-eval mode selected in opts (the CLI stage label), or nil.
[[nodiscard]] AlVal xac_daemon_like_mode(XacOpts opts) {
  if (al_truthy(al_get(opts, "compile-daemon"))) {
    return "compile-daemon";
  } else if (al_truthy(al_get(opts, "daemon-start"))) {
    return "daemon-start";
  } else if (al_truthy(al_get(opts, "daemon-stop"))) {
    return "daemon-stop";
  } else if (al_truthy(al_get(opts, "daemon-status"))) {
    return "daemon-status";
  } else if (!(al_is_null(al_get(opts, "eval-fast")))) {
    return "eval-fast";
  } else {
    return nullptr;
  }
}

/// First per-build flag in opts that mode cannot honor, as it would be spelled on the command line, or nil:
/// `--compile-daemon` serves every batch request with the default packed x86-64 `-O1` shaken build and all capabilities,
/// the daemon controls build nothing, and `--eval-fast` runs in the daemon's sandboxed eval worker (which validates
/// `--caps` itself).
[[nodiscard]] AlVal xac_daemon_dropped_flag(XacOpts opts, std::string mode) {
  const auto caps = al_get(opts, "caps");
  if ((!al_is_null(caps)) && (!(al_equal(mode, "eval-fast"))) && (!(al_equal(caps, "all")))) {
    return al_cat("--caps ", caps);
  } else if (al_truthy(al_get(opts, "check-contracts"))) {
    return "--check-contracts";
  } else if (!(al_is_null(al_get(opts, "trace")))) {
    return "--trace";
  } else if (al_truthy(al_get(opts, "profile"))) {
    if (al_truthy(al_get(opts, "profile-json"))) {
      return "--profile-json";
    } else {
      return "--profile";
    }
  } else if (al_truthy(al_get(opts, "opt-size"))) {
    return "-Os";
  } else if (al_truthy(al_get(opts, "o2"))) {
    return "-O2";
  } else if (al_truthy(xac_non_x64_target_p(opts))) {
    return al_cat("--target ", al_get(opts, "target"));
  } else if (al_truthy(al_get(opts, "no-shake"))) {
    return "--no-shake";
  } else if (al_truthy(al_get(opts, "shake")) && (!(al_equal(mode, "compile-daemon")))) {
    return "--shake";
  } else if (al_truthy(al_get(opts, "debug-info"))) {
    return "-g";
  } else {
    return nullptr;
  }
}

/// Fail closed instead of silently dropping a capability restriction, contract checks, tracing, profiling, -O2, an
/// AArch64 target or a shake setting that the batch compile daemon, the daemon controls or `--eval-fast` cannot apply.
[[nodiscard]] AlVal xac_daemon_flags_conflict_err(XacOpts opts) {
  const auto mode = xac_daemon_like_mode(opts);
  const auto bad = al_if(al_is_null(mode), [&]() { return nullptr; }, [&]() { return xac_daemon_dropped_flag(opts, mode); });
  if (al_is_null(bad)) {
    return nullptr;
  } else if (al_equal(mode, "compile-daemon")) {
    return al_cons(mode, al_cat("--compile-daemon does not support ", bad, " (batch requests always build the default x86-64 -O1 binary with all capabilities)"));
  } else if (al_equal(mode, "eval-fast")) {
    return al_cons(mode, al_cat("--eval-fast does not support ", bad));
  } else {
    return al_cons(mode, al_cat("--", mode, " does not support ", bad, " (pass build flags per request on --fast)"));
  }
}

/// Reject --no-typecheck in verification, extraction, rendering, daemon-control, and non-compiling modes.
[[nodiscard]] AlVal xac_no_typecheck_conflict_err(XacOpts opts) {
  if (al_is_null(al_get(opts, "no-typecheck"))) {
    return nullptr;
  } else if (al_truthy(al_get(opts, "verify"))) {
    return al_cons("verify", "--verify cannot be combined with --no-typecheck: closed-world and refinement proofs assume a typechecked program");
  } else if (al_truthy(al_get(opts, "lean"))) {
    return al_cons("lean", "--lean cannot be combined with --no-typecheck (formal verification/extraction requires full static type checking)");
  } else if (!(al_is_null(al_get(opts, "render")))) {
    return al_cons("render", "--render cannot be combined with --no-typecheck");
  } else if (al_truthy(al_get(opts, "daemon-start"))) {
    return al_cons("daemon-start", "--daemon-start cannot be combined with --no-typecheck (pass --no-typecheck per request on --fast or --eval-fast)");
  } else if (al_truthy(al_get(opts, "daemon-stop"))) {
    return al_cons("daemon-stop", "--daemon-stop cannot be combined with --no-typecheck");
  } else if (al_truthy(al_get(opts, "daemon-status"))) {
    return al_cons("daemon-status", "--daemon-status cannot be combined with --no-typecheck");
  } else if (!(al_is_null(al_get(opts, "setup-git-diff")))) {
    return al_cons("setup-git-diff", "--setup-git-diff cannot be combined with --no-typecheck");
  } else if (al_truthy(al_get(opts, "reader-self-test"))) {
    return al_cons("cli", "--reader-self-test cannot be combined with --no-typecheck");
  } else if ((!(al_is_null(al_get(opts, "assemble")))) && (!xac_has_action_after_assemble(opts))) {
    return al_cons("assemble", "--assemble cannot be combined with --no-typecheck");
  } else {
    return nullptr;
  }
}

/// Count how many mutually exclusive primary build output flags are set in opts.
[[nodiscard]] int64_t xac_output_mode_count(XacOpts opts) {
  return al_fx_add(((!(al_is_null(al_get(opts, "bin")))) ? int64_t{1} : int64_t{0}), al_fx_add(((!(al_is_null(al_get(opts, "out-obj")))) ? int64_t{1} : int64_t{0}), al_fx_add(((!(al_is_null(al_get(opts, "link-exe")))) ? int64_t{1} : int64_t{0}), al_fx_add(((!(al_is_null(al_get(opts, "link-shared")))) ? int64_t{1} : int64_t{0}), ((!(al_is_null(al_get(opts, "link-staticlib")))) ? int64_t{1} : int64_t{0})))));
}

/// Return the first active `--wasm-*` flag name in opts, or nil if none is set.
// local
[[nodiscard]] AlVal xac_first_wasm_flag(XacOpts opts) {
  if (al_truthy(al_get(opts, "wasm-no-eh"))) {
    return "--wasm-no-eh";
  } else if (al_truthy(al_get(opts, "wasm-no-simd"))) {
    return "--wasm-no-simd";
  } else if (al_truthy(al_get(opts, "wasm-no-tail-call"))) {
    return "--wasm-no-tail-call";
  } else if (al_truthy(al_get(opts, "wasm-compact"))) {
    return "--wasm-compact";
  } else if (al_truthy(al_get(opts, "wasm-strip"))) {
    return "--wasm-strip";
  } else if (al_truthy(al_get(opts, "wasm-embedded"))) {
    return "--wasm-embedded";
  } else if (al_truthy(al_get(opts, "wasm-import-memory"))) {
    return "--wasm-import-memory";
  } else if (!(al_is_null(al_get(opts, "wasm-min-pages")))) {
    return "--wasm-min-pages";
  } else if (!(al_is_null(al_get(opts, "wasm-max-pages")))) {
    return "--wasm-max-pages";
  } else if (!(al_is_null(al_get(opts, "wasm-stack-size")))) {
    return "--wasm-stack-size";
  } else {
    return nullptr;
  }
}

/// Return the first active multi-target/object/link flag name in opts, or nil if none is set.
[[nodiscard]] AlVal xac_first_mt_flag(XacOpts opts) {
  if (!(al_is_null(al_get(opts, "out-obj")))) {
    return "--out-obj";
  } else if (!(al_is_null(al_get(opts, "link-exe")))) {
    return "--link-exe";
  } else if (!(al_is_null(al_get(opts, "link-shared")))) {
    return "--link-shared";
  } else if (!(al_is_null(al_get(opts, "link-staticlib")))) {
    return "--link-staticlib";
  } else if (al_truthy(al_get(opts, "lib"))) {
    return "--lib";
  } else if (al_truthy(al_get(opts, "strict-c-abi"))) {
    return "--strict-c-abi";
  } else if (!(al_is_null(al_get(opts, "lib-prefix")))) {
    return "--lib-prefix";
  } else if (!(al_is_null(al_get(opts, "lib-tc")))) {
    return "--lib-tc";
  } else if (al_truthy(al_get(opts, "win64-leaf-tier2"))) {
    return "--win64-leaf-tier2";
  } else if (!(al_is_null(al_get(opts, "emit-header")))) {
    return "--emit-header";
  } else if (!(al_is_null(al_get(opts, "emit-modulemap")))) {
    return "--emit-modulemap";
  } else if (!(al_is_null(al_get(opts, "android-api")))) {
    return "--android-api";
  } else if (!(al_is_null(al_get(opts, "minos")))) {
    return "--minos";
  } else if (!(al_is_null(al_get(opts, "sdk-version")))) {
    return "--sdk-version";
  } else if (!(al_is_null(al_get(opts, "link-libs-rev")))) {
    return "--link-lib";
  } else if (!(al_is_null(al_get(opts, "link-dirs-rev")))) {
    return "--link-dir";
  } else if (al_truthy(xac_wasm_flags_p(opts))) {
    return xac_first_wasm_flag(opts);
  } else if (!(al_is_null(al_get(opts, "a64-lse")))) {
    if (al_equal(al_get(opts, "a64-lse"), "off")) {
      return "--no-a64-lse";
    } else {
      return "--a64-lse";
    }
  } else if (!(al_is_null(al_get(opts, "a64-dotprod")))) {
    if (al_equal(al_get(opts, "a64-dotprod"), "off")) {
      return "--no-a64-dotprod";
    } else {
      return "--a64-dotprod";
    }
  } else {
    return nullptr;
  }
}

/// Return the active non-compile mode flag name for conflict diagnostics, or nil.
[[nodiscard]] AlVal xac_active_non_compile_flag(XacOpts opts) {
  if (al_truthy(al_get(opts, "emit-air"))) {
    return "--emit-air";
  } else if (al_truthy(al_get(opts, "emit-air-l"))) {
    return "--emit-air-l";
  } else if (al_truthy(al_get(opts, "lean"))) {
    return "--lean";
  } else if (!(al_is_null(al_get(opts, "render")))) {
    return "--render";
  } else if (al_truthy(al_get(opts, "fmt"))) {
    return "--fmt";
  } else if (al_truthy(al_get(opts, "verify"))) {
    return "--verify";
  } else if (al_truthy(al_get(opts, "verify-native"))) {
    return "--verify-native";
  } else if (al_truthy(al_get(opts, "expand-macros"))) {
    return "--expand-macros";
  } else if (!(al_is_null(al_get(opts, "jit-aln")))) {
    return "--jit-aln";
  } else if (al_truthy(al_get(opts, "compile-daemon"))) {
    return "--compile-daemon";
  } else if (al_truthy(al_get(opts, "daemon-start"))) {
    return "--daemon-start";
  } else if (al_truthy(al_get(opts, "daemon-stop"))) {
    return "--daemon-stop";
  } else if (al_truthy(al_get(opts, "daemon-status"))) {
    return "--daemon-status";
  } else if (!(al_is_null(al_get(opts, "eval-fast")))) {
    return "--eval-fast";
  } else if (!(al_is_null(al_get(opts, "setup-git-diff")))) {
    return "--setup-git-diff";
  } else if (al_truthy(al_get(opts, "reader-self-test"))) {
    return "--reader-self-test";
  } else {
    return nullptr;
  }
}

/// Reject modes that do not compile user code through a verified backend.
// local
[[nodiscard]] AlVal xac_verify_ir_conflict_err(XacOpts opts) {
  if (al_truthy(al_get(opts, "verify-ir"))) {
    const auto other = al_or(
      xac_active_non_compile_flag(opts),
      [&]() -> AlVal {
        return al_or(
          al_if(al_truthy(al_get(opts, "check-only")), [&]() { return "--check-only"; }, [&]() { return nullptr; }),
          [&]() -> AlVal {
            return al_or(
              al_if(al_truthy(al_get(opts, "assemble")), [&]() { return "--assemble"; }, [&]() { return nullptr; }),
              [&]() -> AlVal {
                return al_if(al_truthy(al_get(opts, "acr")), [&]() { return "--acr"; }, [&]() { return nullptr; });
              }
            );
          }
        );
      }
    );
    if (al_truthy(other)) {
      return al_cons("cli", al_cat("--verify-ir cannot be combined with ", other));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Validate multi-target, --out-obj, --lib, Apple version, and --link-* flag combinations fail-closed.
// effects: !exec
[[nodiscard]] AlVal xac_mt_conflict_err(XacOpts opts) {
  const auto apple = xac_apple_target_p(opts);
  const auto ios = xac_ios_target_p(opts);
  const auto tgt = xac_target_name(opts);
  const auto nc_flag = xac_active_non_compile_flag(opts);
  const auto mt_flag = xac_first_mt_flag(opts);
  const auto wasm = xac_wasm_target_p(opts);
  const auto xtgt = al_or(
    xac_android_target_p(opts),
    [&]() -> AlVal {
      return al_or(xac_windows_target_p(opts), [&]() -> AlVal { return wasm; });
    }
  );
  if (al_truthy(apple) && al_truthy(al_get(opts, "safe-jit"))) {
    return al_cons("jit", al_cat("--safe-jit is not supported on ", tgt));
  } else if (al_truthy(apple) && al_truthy(al_get(opts, "sandbox"))) {
    return al_cons("jit", al_cat("--sandbox is not supported on ", tgt));
  } else if (al_truthy(apple) && (!(al_is_null(al_get(opts, "jit-aln"))))) {
    return al_cons("jit", al_cat("--jit-aln is not supported on ", tgt));
  } else if (al_truthy(xtgt) && al_truthy(al_get(opts, "safe-jit"))) {
    return al_cons("jit", al_cat("--safe-jit is not supported on ", tgt));
  } else if (al_truthy(xtgt) && al_truthy(al_get(opts, "sandbox"))) {
    return al_cons("jit", al_cat("--sandbox is not supported on ", tgt));
  } else if (al_truthy(xtgt) && (!(al_is_null(al_get(opts, "jit-aln"))))) {
    return al_cons("jit", al_cat("--jit-aln is not supported on ", tgt));
  } else if ((!al_is_null(nc_flag)) && (!al_is_null(mt_flag))) {
    return al_cons("cli", al_cat(mt_flag, " cannot be combined with ", nc_flag));
  } else if ((!(al_is_null(al_get(opts, "assemble")))) &&
    (!xac_has_action_after_assemble(opts)) &&
    (!al_is_null(mt_flag))) {
    return al_cons("cli", al_cat(mt_flag, " cannot be combined with --assemble"));
  } else if ((!al_truthy(xac_elf_exe_target_p(opts))) &&
    (!(al_is_null(al_get(opts, "bin")))) &&
    (!(((!(al_is_null(al_get(opts, "xao-cache")))) || al_truthy(al_get(opts, "auto-xao"))) &&
      al_truthy(xac_xao_target_p(opts))))) {
    return al_cons("compile", al_cat("--out-elf is not supported on ", tgt, " (", xac_obj_only_hint(opts), ")"));
  } else if (al_truthy(wasm) && (!al_is_null(xac_link_mode(opts)))) {
    return al_cons("compile", al_cat("--", xac_link_mode(opts), " is not supported on ", tgt, " (wasm32 has no native link step; the --out-obj <path.wasm> module is the final artifact)"));
  } else if (al_truthy(xtgt) && (!al_truthy(ios)) && (!(al_is_null(al_get(opts, "run"))))) {
    return al_cons("run", al_cat("--run is not supported on ", tgt, " (cross-compiled artifact; run it on the target host)"));
  } else if ((!(al_is_null(al_get(opts, "android-api")))) && (!al_truthy(xac_android_target_p(opts)))) {
    return al_cons("cli", al_cat("--android-api is only supported on Android targets (aarch64-linux-android, x86-64-linux-android); got ", tgt));
  } else if ((!(al_is_null(al_get(opts, "a64-lse")))) && (!al_truthy(xac_any_a64_target_p(opts)))) {
    return al_cons("cli", al_cat((al_equal(al_get(opts, "a64-lse"), "off") ? "--no-a64-lse" : "--a64-lse"), " is only supported on AArch64 targets; got ", tgt));
  } else if ((!(al_is_null(al_get(opts, "a64-dotprod")))) && (!al_truthy(xac_any_a64_target_p(opts)))) {
    return al_cons("cli", al_cat((al_equal(al_get(opts, "a64-dotprod"), "off") ? "--no-a64-dotprod" : "--a64-dotprod"), " is only supported on AArch64 targets; got ", tgt));
  } else if ((!(al_is_null(al_get(opts, "emit-modulemap")))) && al_is_null(al_get(opts, "emit-header"))) {
    return al_cons("cli", "--emit-modulemap requires --emit-header <path>");
  } else if (al_truthy(ios) && (!(al_is_null(al_get(opts, "link-exe"))))) {
    return al_cons("compile", al_cat("--link-exe is not supported on ", tgt, " (iOS targets are library-only; use --out-obj or --link-staticlib)"));
  } else if (al_truthy(ios) && (!(al_is_null(al_get(opts, "run"))))) {
    return al_cons("run", al_cat("--run is not supported on ", tgt, " (iOS targets are library-only)"));
  } else if (al_truthy(xac_darwin_target_p(opts)) &&
    (!(al_is_null(al_get(opts, "run")))) &&
    (!al_truthy(xac_host_darwin_p()))) {
    return al_cons("run", "--run on aarch64-apple-darwin is not supported on a non-Darwin host");
  } else if ((!(al_is_null(al_get(opts, "minos")))) && (!al_truthy(apple))) {
    return al_cons("cli", al_cat("--minos is only supported on Apple targets (aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim); got ", tgt));
  } else if ((!(al_is_null(al_get(opts, "sdk-version")))) && (!al_truthy(apple))) {
    return al_cons("cli", al_cat("--sdk-version is only supported on Apple targets (aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim); got ", tgt));
  } else if ((!(al_is_null(al_get(opts, "out-obj")))) && (!(al_is_null(al_get(opts, "bin"))))) {
    return al_cons("cli", "--out-obj cannot be combined with --out-elf/--bin");
  } else if (xac_output_mode_count(opts) > int64_t{1}) {
    return al_cons("cli", "--out-elf/--bin, --out-obj, --link-exe, --link-shared, and --link-staticlib are mutually exclusive");
  } else if (al_truthy(al_get(opts, "lib")) && (!(al_is_null(al_get(opts, "bin"))))) {
    return al_cons("cli", "--lib cannot be combined with --out-elf (use --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>)");
  } else if (al_truthy(al_get(opts, "lib")) && (!(al_is_null(al_get(opts, "link-exe"))))) {
    return al_cons("cli", "--lib cannot be combined with --link-exe (use --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>)");
  } else if (al_truthy(al_get(opts, "lib")) && (!al_truthy(xac_obj_mode_p(opts)))) {
    return al_cons("cli", "--lib requires --out-obj <path.o>, --link-shared <path>, or --link-staticlib <path>");
  } else if ((!(al_is_null(al_get(opts, "lib-prefix")))) && (!al_truthy(xac_effective_lib_p(opts)))) {
    return al_cons("cli", "--lib-prefix requires --lib (or --link-shared/--link-staticlib, or an iOS target)");
  } else if ((!(al_is_null(al_get(opts, "lib-tc")))) && (!al_truthy(xac_effective_lib_p(opts)))) {
    return al_cons("cli", "--lib-tc requires --lib (or --link-shared/--link-staticlib)");
  } else if ((!(al_is_null(al_get(opts, "lib-tc")))) && (!(al_equal(tgt, "x86-64-linux")))) {
    return al_cons("cli", al_cat("--lib-tc is only supported on x86-64-linux --lib; got ", tgt));
  } else if ((!(al_is_null(al_get(opts, "lib-tc")))) && al_truthy(al_get(opts, "freestanding"))) {
    return al_cons("cli", "--lib-tc cannot be combined with --freestanding");
  } else if (al_equal(al_get(opts, "lib-tc"), "r15") &&
    (al_truthy(al_get(opts, "safe-jit")) || al_truthy(al_get(opts, "sandbox")))) {
    return al_cons("jit", "--lib-tc=r15 cannot be combined with --safe-jit or --sandbox");
  } else if (al_truthy(al_get(opts, "win64-leaf-tier2")) &&
    (!(al_truthy(xac_obj_mode_p(opts)) && al_truthy(xac_effective_lib_p(opts))))) {
    return al_cons("cli", "--win64-leaf-tier2 requires --lib with --out-obj (or --link-shared/--link-staticlib)");
  } else if (al_truthy(al_get(opts, "win64-leaf-tier2")) &&
    (!(al_equal(tgt, "x86-64-pc-windows-msvc")))) {
    return al_cons("cli", al_cat("--win64-leaf-tier2 is only supported on x86-64-pc-windows-msvc --lib; got ", tgt));
  } else if (al_truthy(al_get(opts, "win64-leaf-tier2")) && al_truthy(al_get(opts, "freestanding"))) {
    return al_cons("cli", "--win64-leaf-tier2 cannot be combined with --freestanding");
  } else if ((!(al_is_null(al_get(opts, "emit-header")))) && (!al_truthy(xac_obj_mode_p(opts)))) {
    return al_cons("cli", "--emit-header requires --out-obj, --link-exe, --link-shared, or --link-staticlib");
  } else if (al_truthy(al_get(opts, "strict-c-abi")) && (!al_truthy(xac_obj_mode_p(opts)))) {
    return al_cons("cli", "--strict-c-abi requires --out-obj, --link-exe, --link-shared, or --link-staticlib");
  } else if (((!(al_is_null(al_get(opts, "link-libs-rev")))) ||
      (!(al_is_null(al_get(opts, "link-dirs-rev"))))) &&
    al_is_null(al_get(opts, "link-exe")) &&
    al_is_null(al_get(opts, "link-shared"))) {
    return al_cons("cli", "--link-lib and --link-dir require --link-exe or --link-shared");
  } else if ((!(al_is_null(al_get(opts, "run")))) &&
    ((!(al_is_null(al_get(opts, "out-obj")))) ||
      (!(al_is_null(al_get(opts, "link-shared")))) ||
      (!(al_is_null(al_get(opts, "link-staticlib")))) ||
      al_truthy(al_get(opts, "lib")))) {
    return al_cons("cli", "--run cannot be combined with --out-obj, --lib, --link-shared, or --link-staticlib");
  } else if (((!(al_is_null(al_get(opts, "xao-cache")))) || al_truthy(al_get(opts, "auto-xao"))) &&
    (al_truthy(xac_obj_mode_p(opts)) || (!al_truthy(xac_xao_target_p(opts))))) {
    return al_cons("compile", "--xao-cache/--auto-xao supports Linux ELF64, Apple Silicon (darwin/ios/ios-sim), and Windows x64 COFF targets (without --out-obj/--link-*/--lib)");
  } else if (((!(al_is_null(al_get(opts, "xao-cache")))) || al_truthy(al_get(opts, "auto-xao"))) &&
    (!al_truthy(xac_elf_exe_target_p(opts))) &&
    (!(al_is_null(al_get(opts, "gc-size"))))) {
    return al_cons("compile", "--gc-size cannot be combined with --xao-cache/--auto-xao on Apple Silicon or Windows targets");
  } else if ((!al_truthy(xac_elf_exe_target_p(opts))) &&
    al_is_null(nc_flag) &&
    (!al_truthy(xac_obj_mode_p(opts))) &&
    (!(((!(al_is_null(al_get(opts, "xao-cache")))) || al_truthy(al_get(opts, "auto-xao"))) &&
      al_truthy(xac_xao_target_p(opts)))) &&
    ((!(al_is_null(al_get(opts, "file")))) || (!(al_is_null(al_get(opts, "manifest")))))) {
    return al_cons("compile", al_cat("--out-elf is not supported on ", tgt, " (", xac_obj_only_hint(opts), ")"));
  } else {
    return nullptr;
  }
}

/// Apply ALIEN_A64_LSE=1|0 only for AArch64 compile invocations after non-compile mode conflict checks pass.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacOpts xac_apply_lse_env(XacOpts opts) {
  if (al_is_null(al_get(opts, "a64-lse")) &&
    al_is_null(xac_active_non_compile_flag(opts)) &&
    (!(al_truthy(al_get(opts, "check-only")))) &&
    (!(al_truthy(al_get(opts, "assemble")))) &&
    (!(al_truthy(al_get(opts, "help")))) &&
    (!al_truthy(xac_freestanding_target_p(opts))) &&
    al_truthy(xac_any_a64_target_p(opts))) {
    const auto lse_env = xac_getenv("ALIEN_A64_LSE");
    if (al_equal(lse_env, "1")) {
      return al_put(opts, "a64-lse", "on");
    } else if (al_equal(lse_env, "0")) {
      return al_put(opts, "a64-lse", "off");
    } else {
      return opts;
    }
  } else {
    return opts;
  }
}

/// Exported standalone xa_cli entrypoint: handle internal daemon RPC worker, parse/validate args, snapshot streams, and dispatch.
// effects: (!io !fs !net !exec !try)
[[nodiscard]] int64_t xa_cli_main() {
  const auto t0 = al_sys_time_ns();
  const auto argv = al_sys_argv();
  const auto argv0 = al_list_head_or(argv, "");
  const auto args = al_if(al_is_null(argv), [&]() { return nullptr; }, [&]() { return al_tail(argv); });
  const auto self_dir = argv0;
  if (al_equal(al_head(args), "--internal-daemon-rpc")) {
    const auto ms = xac_parse_uint(al_nth(int64_t{2}, args));
    if ((!al_is_null(al_head(al_tail(args)))) &&
      al_truthy(ms) &&
      (ms >= int64_t{1}) &&
      (ms <= int64_t{60000})) {
      return xac_ux_rpc_worker(
        al_head(al_tail(args)),
        ms,
        al_equal(al_list_head_or(al_tail(al_tail(al_tail(args))), nullptr), "pipe")
      );
    } else {
      return int64_t{1};
    }
  } else if (al_is_null(args)) {
    return xac_err("no arguments given (use --help for usage)");
  } else {
    return xac_let_ok_with(
      e(al_if(al_truthy(xac_list_contains_p(args, "--json")), [&]() { return xac_emit_json_err("cli", e, int64_t{1}, t0); }, [&]() { return xac_err(e); })),
      (opts0(xac_host_darwin_result(xac_parse_args_loop(args, xac_default_opts()))))(_args(xac_validate_args(al_get(opts0, "args")))),
      [&]() -> AlVal {
        const auto source_output_err = xac_source_output_conflict_err(opts0);
        const auto ir_err = xac_verify_ir_conflict_err(opts0);
        const auto pre_err = [&]() -> AlVal {
          if (al_truthy(al_get(opts0, "help"))) {
            return nullptr;
          } else if (al_truthy(al_get(opts0, "lean")) && al_truthy(al_get(opts0, "alien-s"))) {
            return xac_lean_alien_s_pre_err(opts0);
          } else if (al_truthy(xac_freestanding_target_p(opts0)) && al_truthy(al_get(opts0, "lean"))) {
            return al_cons("lean", al_cat("--lean on freestanding target ", al_get(opts0, "target"), " requires --alien-s"));
          } else if (al_truthy(xac_freestanding_target_p(opts0))) {
            return xac_fs_pre_err(opts0);
          } else if (!al_is_null(xac_hosted_fs_flag_err(opts0))) {
            return xac_hosted_fs_flag_err(opts0);
          } else if (al_truthy(al_get(opts0, "strict-types")) && al_truthy(al_get(opts0, "no-typecheck"))) {
            return al_cons("cli", "--strict-types cannot be combined with --no-typecheck");
          } else if (al_truthy(source_output_err)) {
            return al_cons("cli", source_output_err);
          } else if (al_truthy(ir_err)) {
            return ir_err;
          } else if (!al_is_null(xac_check_only_conflict_err(opts0))) {
            return al_cons("cli", xac_check_only_conflict_err(opts0));
          } else if (al_truthy(al_get(opts0, "native")) &&
            al_is_null(al_get(opts0, "verify")) &&
            al_is_null(al_get(opts0, "verify-native"))) {
            return al_cons("cli", "--native is only valid with --verify (use --verify --native or --verify-native)");
          } else if (al_truthy(al_get(opts0, "verify-native")) ||
            (al_truthy(al_get(opts0, "verify")) && al_truthy(al_get(opts0, "native")))) {
            const auto ce = xac_verify_native_conflict_err(opts0);
            if (al_is_null(ce)) {
              return nullptr;
            } else {
              return al_cons("verify-native", ce);
            }
          } else if (!al_is_null(xac_strict_types_conflict_err(opts0))) {
            return xac_strict_types_conflict_err(opts0);
          } else if (!al_is_null(xac_acr_conflict_err(opts0))) {
            return xac_acr_conflict_err(opts0);
          } else if (!al_is_null(xac_debug_info_mode_err(opts0))) {
            return xac_debug_info_mode_err(opts0);
          } else if (!al_is_null(xac_o0_mode_err(opts0))) {
            return xac_o0_mode_err(opts0);
          } else if (!al_is_null(xac_daemon_flags_conflict_err(opts0))) {
            return xac_daemon_flags_conflict_err(opts0);
          } else if (!al_is_null(xac_no_typecheck_conflict_err(opts0))) {
            return xac_no_typecheck_conflict_err(opts0);
          } else if (!al_is_null(xac_fmt_only_opt_err(opts0))) {
            return al_cons("cli", xac_fmt_only_opt_err(opts0));
          } else if (!al_is_null(xac_mode_only_opt_err(opts0))) {
            return al_cons("cli", xac_mode_only_opt_err(opts0));
          } else if (al_truthy(al_get(opts0, "fmt"))) {
            const auto ce = xac_fmt_conflict_err(opts0);
            if (al_is_null(ce)) {
              return nullptr;
            } else {
              return al_cons("fmt", ce);
            }
          } else if (al_truthy(al_get(opts0, "expand-macros"))) {
            const auto ce = xac_expand_macros_conflict_err(opts0);
            if (al_is_null(ce)) {
              return nullptr;
            } else {
              return al_cons("expand-macros", ce);
            }
          } else if (al_truthy(al_get(opts0, "emit-air")) || al_truthy(al_get(opts0, "emit-air-l"))) {
            const auto ce = xac_emit_air_conflict_err(opts0);
            if (al_is_null(ce)) {
              return nullptr;
            } else {
              return al_cons((al_truthy(al_get(opts0, "emit-air-l")) ? "emit-air-l" : "emit-air"), ce);
            }
          } else if (!al_is_null(xac_mt_conflict_err(opts0))) {
            return xac_mt_conflict_err(opts0);
          } else {
            return nullptr;
          }
        }();
        if (!al_is_null(pre_err)) {
          return xac_err_opts(opts0, al_head(pre_err), al_tail(pre_err), int64_t{1}, t0);
        } else {
          const auto opts1 = xac_apply_lse_env(opts0);
          const auto mres = xac_mat_keys(
            al_if(al_truthy(al_get(opts1, "fmt-in-place")), [&]() { return al_list("file-arg", "aln-file-arg", "jit-aln"); }, [&]() { return al_list("file", "file-arg", "aln-file-arg", "jit-aln"); }),
            opts1,
            nullptr
          );
          if (al_is_null(al_head(mres))) {
            const auto rc = xac_err_opts(opts1, "cli", al_head(al_tail(mres)), int64_t{1}, t0);
            (void)(xac_rm_temp_dir(al_tail(al_tail(mres))));
            return rc;
          } else {
            const auto mp = al_tail(mres);
            const auto rc = xac_dispatch_st(al_at_c<0>(mp), self_dir, t0, al_at_c<2>(mp));
            (void)(xac_rm_temp_dir(al_at_c<1>(mp)));
            return rc;
          }
        }
      }()
    );
  }
}

