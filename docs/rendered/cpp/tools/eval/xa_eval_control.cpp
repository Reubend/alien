// [Alien pure view (cpp) | 113 fns, 0 structs | 30 effectful]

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
template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }
[[noreturn]] inline AlVal al_return_val(AlVal v) { throw v; }
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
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

[[nodiscard]] AlVal xae_case_proper_p(auto ds);
[[nodiscard]] AlVal xae_walk_apply_tail_unbounded(auto cur, int64_t cnt);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_apply_clo_d(auto desc, auto arg_vals, auto genv, int64_t d);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_apply_desc_other_d(auto kind, auto desc, auto arg_vals, auto genv, int64_t d);
[[nodiscard]] AlVal xae_apply_tail_d(auto fn, auto arg_vals, auto genv, int64_t d);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_call_typed_body_d(auto body, auto frame, auto genv, int64_t flags, auto rt, auto cname, int64_t d);
[[nodiscard]] AlVal xae_apply_tail(auto fn, auto arg_vals, auto genv);
[[nodiscard]] AlVal xae_match_pat(auto pat, auto val, auto lenv, auto genv);
[[nodiscard]] AlVal xae_pat_check_dups(auto pat, auto genv, auto seen);
[[nodiscard]] AlVal xae_pat_or_vars_list(auto pats, auto genv, auto acc);
[[nodiscard]] AlVal xae_pat_check_ors_list(auto pats, auto genv);
[[nodiscard]] AlVal xae_validate_type_expr_bangs_in(auto texpr, auto allow_bang, auto allow_val);
[[nodiscard]] AlVal xae_validate_type_expr_bangs(auto texpr);
[[nodiscard]] bool xae_typed_vec_head_p(std::string s);
[[nodiscard]] bool xae_vec_len_form_p(auto args, int64_t n, std::string disp);
[[nodiscard]] bool xae_typed_vec_len_form_p(auto args, int64_t n, std::string disp);
[[nodiscard]] AlVal xae_validate_targ_list_shape(auto xs);

/// Skip the actor-state lookup below both non-tail stack limits.
[[nodiscard]] bool xae_depth_limit_p(int64_t d, std::vector<AlVal> genv) {
  return ((d >= int64_t{2500}) && ((d >= int64_t{12000}) || al_truthy(al_at_c<4>(genv))));
}

/// Syncs unboxed depth `d` into genv slot 8 only when crossing from the fast `-d` evaluator into a cold helper.
[[nodiscard]] std::vector<AlVal> xae_sync_depth(std::vector<AlVal> genv, int64_t d) {
  if (d == xae_genv_depth(genv)) {
    return genv;
  } else {
    return xae_genv_with_depth(genv, d);
  }
}

/// Restores original genv slot 8 after a cold helper returns `(values v ng)` from a depth-synced call.
[[nodiscard]] std::vector<AlVal> xae_unsync_depth(std::vector<AlVal> genv, std::vector<AlVal> g_sync, std::vector<AlVal> ng) {
  if (al_eq(ng, g_sync)) {
    return genv;
  } else {
    const auto d0 = xae_genv_depth(genv);
    if (d0 == xae_genv_depth(ng)) {
      return ng;
    } else {
      return xae_genv_with_depth(ng, d0);
    }
  }
}

/// Fast non-tail evaluation threading unboxed depth `d` without allocating a genv copy per subexpression.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_nt_raw_d(auto expr, auto lenv, auto genv, int64_t d) {
  if (al_is_pair(expr)) {
    if (al_truthy(xae_depth_limit_m(d, genv))) {
      return xae_raise("Maximum recursion depth exceeded");
    } else {
      return xae_eval_raw_d(expr, lenv, genv, al_fx_add(d, int64_t{1}));
    }
  } else {
    return xae_eval_raw_d(expr, lenv, genv, d);
  }
}

/// Non-tail evaluation: bounds native recursion depth (clean LispError instead of
/// SIGSEGV) and isolates pending typed-return checks of the enclosing tail chain.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_nt_raw(auto expr, auto lenv, auto genv) {
  return xae_eval_nt_raw_d(expr, lenv, genv, xae_genv_depth(genv));
}

/// Fast single-value non-tail evaluation threading unboxed depth `d`, with inline 2-frame lexical hit fast path.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_nt_d(auto expr, auto lenv, auto genv, int64_t d) {
  if (al_is_sym(expr)) {
    if (al_is_pair(lenv) && al_eq(al_head(al_head(lenv)), expr)) {
      return std::make_tuple(al_tail(al_head(lenv)), genv);
    } else if (al_is_pair(lenv) &&
      al_is_pair(al_tail(lenv)) &&
      al_eq(al_head(al_head(al_tail(lenv))), expr)) {
      return std::make_tuple(al_tail(al_head(al_tail(lenv))), genv);
    } else {
      const auto v = xae_env_lookup(expr, lenv, genv);
      return std::make_tuple(al_if(al_truthy(functionp(v)), [&]() { return xae_chk_not_trait_value(expr, v); }, [&]() { return v; }), genv);
    }
  } else if (al_is_pair(expr)) {
    if (al_truthy(xae_depth_limit_m(d, genv))) {
      return xae_raise("Maximum recursion depth exceeded");
    } else {
      const auto [v, ng] = xae_eval_raw_d(expr, lenv, genv, al_fx_add(d, int64_t{1}));
      return std::make_tuple(xae_single_m(v), ng);
    }
  } else {
    return std::make_tuple(expr, genv);
  }
}

/// Evaluates atoms directly and truncates any multi-value expression result to its first value.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_nt(auto expr, auto lenv, auto genv) {
  return xae_eval_nt_d(expr, lenv, genv, xae_genv_depth(genv));
}

/// Non-tail closure application from a builtin (pmap, xa-try, ...).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_apply_nt(auto fn, auto args, auto genv) {
  const auto d = xae_genv_depth(genv);
  if (xae_depth_limit_p(d, al_narrow<std::vector<AlVal>>(genv))) {
    return xae_raise("Maximum recursion depth exceeded");
  } else {
    const auto [v, ng] = xae_apply_tail_d(fn, args, genv, al_fx_add(d, int64_t{1}));
    return std::make_tuple(xae_single(v), ng);
  }
}

/// Task boundary (pmap, pmap-vec, pfold, force, par-let): like the compiled runtime's task barrier a (return-val ...) inside a task body
/// cannot unwind into the caller's catch-return; it raises "return-val outside catch-return" (a plain error) instead. This is a flag in
/// the evaluator state (not a native catch-return record, so deep pmap recursion does not use up the catch-return table): set while a
/// task body runs, cleared inside a catch-return of that body, checked by return-val. Like a compiled task, the body also starts with
/// a fresh with-arena budget (the 64-level limit is per task, not inherited from the caller's open scopes).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_apply_task(auto fn, auto args, auto genv) {
  const auto b0 = xae_genv_barrier(genv);
  const auto a0 = xae_genv_arena_depth(genv);
  const auto c0 = xae_genv_caps(genv);
  const auto [v, ng] = xae_apply_tail(
    fn,
    args,
    xae_genv_with_caps(
      xae_genv_with_arena_depth(xae_genv_with_barrier(genv, true), int64_t{0}),
      int64_t{0}
    )
  );
  return std::make_tuple(v, xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(ng, b0), a0), c0));
}

/// Applies a parallel-task body in non-tail position under both the recursion-depth cap and task barrier.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_apply_task_nt(auto fn, auto args, auto genv) {
  const auto d = xae_genv_depth(genv);
  if (xae_depth_limit_p(d, al_narrow<std::vector<AlVal>>(genv))) {
    return xae_raise("Maximum recursion depth exceeded");
  } else {
    const auto [v, ng] = xae_apply_task(fn, args, xae_genv_with_depth(genv, al_fx_add(d, int64_t{1})));
    return std::make_tuple(xae_single(v), xae_genv_with_depth(ng, d));
  }
}

/// Evaluates an implicit progn body sequentially with explicit unboxed depth `d`, preserving tail position on the last form.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_seq_d(auto forms, auto lenv, auto genv, int64_t d) {
  if (al_is_null(forms)) {
    return std::make_tuple(nullptr, genv);
  } else if (al_is_null(al_tail(forms))) {
    return xae_eval_raw_d(al_head(forms), lenv, genv, d);
  } else {
    const auto [_v, ng] = xae_eval_nt_raw_d(al_head(forms), lenv, genv, d);
    return xae_eval_seq_d(al_tail(forms), lenv, ng, d);
  }
}

/// Evaluates call arguments left-to-right in single-value non-tail context with unboxed depth `d`.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_args_loop_d(auto exprs, auto lenv, auto genv, int64_t d, auto acc) {
  if (al_is_null(exprs)) {
    return std::make_tuple(al_reverse(acc), genv);
  } else if (al_is_pair(exprs)) {
    const auto [v, ng] = xae_eval_nt_d(al_head(exprs), lenv, genv, d);
    return xae_eval_args_loop_d(al_tail(exprs), lenv, ng, d, al_cons(v, acc));
  } else {
    return xae_raise("Malformed argument list");
  }
}

/// Builds short (0..3) call argument lists directly with unboxed depth `d`, preserving left-to-right effects and errors.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_args_d(auto exprs, auto lenv, auto genv, int64_t d) {
  if (al_is_null(exprs)) {
    return std::make_tuple(nullptr, genv);
  } else if (al_is_pair(exprs)) {
    const auto [a, ng1] = xae_eval_nt_d(al_head(exprs), lenv, genv, d);
    const auto r1 = al_tail(exprs);
    if (al_is_null(r1)) {
      return std::make_tuple(al_list(a), ng1);
    } else if (al_is_pair(r1)) {
      const auto [b, ng2] = xae_eval_nt_d(al_head(r1), lenv, ng1, d);
      const auto r2 = al_tail(r1);
      if (al_is_null(r2)) {
        return std::make_tuple(al_list(a, b), ng2);
      } else if (al_is_pair(r2)) {
        const auto [c, ng3] = xae_eval_nt_d(al_head(r2), lenv, ng2, d);
        const auto r3 = al_tail(r2);
        if (al_is_null(r3)) {
          return std::make_tuple(al_list(a, b, c), ng3);
        } else {
          return xae_eval_args_loop_d(r3, lenv, ng3, d, al_list(c, b, a));
        }
      } else {
        return xae_raise("Malformed argument list");
      }
    } else {
      return xae_raise("Malformed argument list");
    }
  } else {
    return xae_raise("Malformed argument list");
  }
}

/// Parses a let/let* binding LHS (bare symbol or typed pair), validating any ! uniqueness annotation.
[[nodiscard]] AlVal xae_extract_bind_lhs(auto lhs) {
  if (al_is_sym(lhs)) {
    return lhs;
  } else if (al_is_pair(lhs) &&
    al_is_sym(al_head(lhs)) &&
    al_is_pair(al_tail(lhs)) &&
    al_is_null(al_tail(al_tail(lhs)))) {
    [[maybe_unused]] const auto _chk = xae_validate_type_expr_bangs(al_head(al_tail(lhs)));
    return al_head(lhs);
  } else {
    return nullptr;
  }
}

/// Bind parallel let initializers against the original lexical scope, while building
/// the body scope directly in reverse binding order. Duplicate names are case-insensitive.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_let_bnds_d(auto bnds, auto lenv, auto genv, int64_t d, XaeLenv body_env, auto seen, auto who) {
  if (al_is_null(bnds)) {
    return std::make_tuple(body_env, genv);
  } else if (al_is_pair(bnds)) {
    const auto b = al_head(bnds);
    const auto rest = al_tail(bnds);
    if (al_is_null(seen) &&
      al_is_null(rest) &&
      al_is_pair(b) &&
      al_is_sym(al_head(b)) &&
      (!al_is_null(al_head(b))) &&
      al_is_pair(al_tail(b)) &&
      al_is_null(al_tail(al_tail(b)))) {
      const auto vsym = al_head(b);
      const auto [v, ng0] = xae_eval_nt_d(al_head(al_tail(b)), lenv, genv, d);
      return std::make_tuple(al_cons(al_cons(vsym, v), body_env), xae_genv_mark_hot_if(vsym, ng0));
    } else {
      const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return nullptr; });
      const auto vsym = [&]() -> AlVal {
        if (al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))) {
          if (al_is_sym(lhs)) {
            return lhs;
          } else {
            return xae_t21a_extract_bind_lhs(lhs, xae_genv_structs(genv));
          }
        } else {
          return nullptr;
        }
      }();
      if (!al_is_null(vsym)) {
        const auto key = al_string_downcase(al_str(vsym));
        if (al_truthy(seen) && al_has(seen, key)) {
          return xae_raise(al_cat("Duplicate binding ", al_str(vsym), " in ", who));
        } else {
          const auto [v, ng0] = xae_eval_nt_d(al_head(al_tail(b)), lenv, genv, d);
          const auto ng1 = xae_genv_mark_hot_if(vsym, ng0);
          const auto next_env = al_cons(al_cons(vsym, v), body_env);
          if (al_is_sym(lhs)) {
            if (al_is_null(rest)) {
              return std::make_tuple(next_env, ng1);
            } else {
              return xae_eval_let_bnds_d(
                rest,
                lenv,
                ng1,
                d,
                next_env,
                al_put(al_or(seen, [&]() -> AlVal { return AlMap{}; }), key, true),
                who
              );
            }
          } else {
            const auto [_ok, ng] = xae_t12_check_typed_binder(lhs, al_cons(al_cons(vsym, v), lenv), ng1, who);
            if (al_is_null(rest)) {
              return std::make_tuple(next_env, ng);
            } else {
              return xae_eval_let_bnds_d(
                rest,
                lenv,
                ng,
                d,
                next_env,
                al_put(al_or(seen, [&]() -> AlVal { return AlMap{}; }), key, true),
                who
              );
            }
          }
        }
      } else {
        return xae_raise(al_cat("Invalid ", who, " binding: ", xae_format_sexp(b)));
      }
    }
  } else {
    return xae_raise(al_cat("Malformed ", who, " bindings list"));
  }
}

/// Evaluates sequential let* bindings left-to-right, fast-pathing plain untyped symbol binders.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_letstar_bnds_d(auto bnds, auto lenv, auto genv, int64_t d) {
  if (al_is_null(bnds)) {
    return std::make_tuple(lenv, genv);
  } else if (al_is_pair(bnds)) {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))) {
      const auto lhs = al_head(b);
      const auto vsym = al_if(al_is_sym(lhs), [&]() { return lhs; }, [&]() { return xae_t21a_extract_bind_lhs(lhs, xae_genv_structs(genv)); });
      if (!al_is_null(vsym)) {
        const auto [v, ng0] = xae_eval_nt_d(al_head(al_tail(b)), lenv, genv, d);
        const auto nlenv = al_cons(al_cons(vsym, v), lenv);
        const auto ng1 = xae_genv_mark_hot_if(vsym, ng0);
        if (al_is_sym(lhs)) {
          return xae_eval_letstar_bnds_d(al_tail(bnds), nlenv, ng1, d);
        } else {
          const auto [_ok, ng2] = xae_t12_check_typed_binder(lhs, nlenv, ng1, "let*");
          return xae_eval_letstar_bnds_d(al_tail(bnds), nlenv, ng2, d);
        }
      } else {
        return xae_raise(al_cat("Invalid let* binding: ", xae_format_sexp(b)));
      }
    } else {
      return xae_raise(al_cat("Invalid let* binding: ", xae_format_sexp(b)));
    }
  } else {
    return xae_raise("Malformed let* bindings list");
  }
}

/// Binds mv-let/bind target variables to positional multi-values, padding missing values with nil.
[[nodiscard]] XaeLenv xae_bind_mv_vars(XaeSymList vars, std::vector<AlVal> mvals, XaeLenv lenv) {
  if (al_is_null(vars)) {
    return lenv;
  } else {
    const auto v = al_list_head_or(mvals, nullptr);
    const auto rm = al_if(al_is_pair(mvals), [&]() { return al_tail(mvals); }, [&]() { return nullptr; });
    return xae_bind_mv_vars(al_tail(vars), rm, al_cons(al_cons(al_head(vars), v), lenv));
  }
}

/// Checks whether a case key equals any datum in a clause's datum list.
[[nodiscard]] AlVal xae_case_match_list(auto key, auto datums) {
  if (al_is_null(datums)) {
    return nullptr;
  } else if (al_is_pair(datums)) {
    if (al_truthy(xae_equal(key, al_head(datums)))) {
      return true;
    } else {
      return xae_case_match_list(key, al_tail(datums));
    }
  } else {
    return xae_raise("Malformed case datum list");
  }
}

/// Validates that a case clause datum list is a proper list before matching.
[[nodiscard]] AlVal xae_case_check_datums(auto ds) {
  if (al_truthy(xae_case_proper_p(ds))) {
    return ds;
  } else {
    return xae_raise("Malformed case datum list");
  }
}

/// Proper-list predicate specialized for validating case clause datum lists.
[[nodiscard]] AlVal xae_case_proper_p(auto ds) {
  if (al_is_null(ds)) {
    return true;
  } else if (al_is_pair(ds)) {
    return xae_case_proper_p(al_tail(ds));
  } else {
    return nullptr;
  }
}

/// Detects disallowed f64 literals in a case clause head or datum list for AOT compiler parity.
[[nodiscard]] AlVal xae_case_float_key_p(auto chd) {
  if (al_is_f64(chd)) {
    return true;
  } else if (al_is_pair(chd)) {
    if (al_is_f64(al_head(chd))) {
      return true;
    } else {
      return xae_case_float_key_p(al_tail(chd));
    }
  } else {
    return nullptr;
  }
}

/// Recognizes unshadowed t, else, or otherwise cond tests so shadowed variables still evaluate normally.
[[nodiscard]] AlVal xae_cond_default_p(auto tst, auto lenv, auto genv) {
  if (al_eq(tst, true)) {
    return al_is_null(xae_lenv_find(true, lenv));
  } else if (al_eq(tst, al_sym("else")) || al_eq(tst, al_sym("otherwise"))) {
    return (al_is_null(xae_lenv_find(tst, lenv)) && (!(al_has(xae_genv_bindings(genv), tst))));
  } else {
    return nullptr;
  }
}

/// Preserve the task barrier for par-let and use the same parallel lexical binding rules as let; each binding runs as a
/// task with a fresh with-arena budget.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_par_let_bnds_d(auto bnds, auto lenv, auto genv, int64_t d) {
  const auto b0 = xae_genv_barrier(genv);
  const auto a0 = xae_genv_arena_depth(genv);
  const auto c0 = xae_genv_caps(genv);
  const auto [body_env, ng] = xae_eval_let_bnds_d(
    bnds,
    lenv,
    xae_genv_with_caps(
      xae_genv_with_arena_depth(xae_genv_with_barrier(genv, true), int64_t{0}),
      int64_t{0}
    ),
    d,
    al_narrow<XaeLenv>(lenv),
    nullptr,
    "par-let"
  );
  return std::make_tuple(body_env, xae_genv_with_caps(xae_genv_with_arena_depth(xae_genv_with_barrier(ng, b0), a0), c0));
}

/// Evaluates a catch-return block, clearing the task barrier inside and restoring depth/type-check/barrier/arena state on exit.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_catch(auto body, auto lenv, auto genv) {
  const auto d0 = xae_genv_depth(genv);
  const auto c0 = xae_genv_chk(genv);
  const auto b0 = xae_genv_barrier(genv);
  const auto a0 = xae_genv_arena_depth(genv);
  const auto caught = al_catch_return([&]() -> AlVal {
    const auto [v, ng] = xae_eval_nt_raw(
      al_cons(al_sym("progn"), body),
      lenv,
      xae_genv_with_barrier(genv, nullptr)
    );
    return std::vector<AlVal>{xae_ok_sentinel, v, ng};
  });
  if (al_is_vec(caught) &&
    (al_len(caught) == int64_t{3}) &&
    (al_eq(al_at_c<0>(caught), xae_ok_sentinel) || al_eq(al_at_c<0>(caught), xae_ret_sentinel))) {
    return std::make_tuple(al_at_c<1>(caught), xae_genv_with_arena_depth(
      xae_genv_with_barrier(
        xae_genv_with_chk(xae_genv_with_depth(al_at_c<2>(caught), d0), c0),
        b0
      ),
      a0
    ));
  } else {
    al_return_val(caught);
  }
}

/// Evaluates a with-arena body non-tail with explicit depth `d`, enforcing the 64-level nesting limit and restoring depth on exit.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_with_arena_d(auto args, auto lenv, auto genv, int64_t d) {
  const auto ad = xae_genv_arena_depth(genv);
  if (ad >= int64_t{64}) {
    return xae_raise_nonl("with-arena nesting depth exceeded");
  } else {
    const auto deeper = xae_genv_with_arena_depth(genv, al_fx_add(ad, int64_t{1}));
    const auto [v, ng] = xae_eval_seq_d(args, lenv, deeper, d);
    return std::make_tuple(v, al_if(al_eq(ng, deeper), [&]() { return genv; }, [&]() { return xae_genv_with_arena_depth(ng, ad); }));
  }
}

/// Binds positional call arguments to parameter names while enforcing exact arity.
[[nodiscard]] XaeLenv xae_bind_params_loop(XaeSymList params, std::vector<AlVal> args, XaeLenv lenv, auto fn_name, int64_t n_done) {
  if (al_is_null(params)) {
    if (al_list_empty(args)) {
      return lenv;
    } else {
      return xae_raise_arity(
        fn_name,
        n_done,
        al_fx_add(n_done, xae_proper_list_len_loop(args, int64_t{0}))
      );
    }
  } else if (al_list_empty(args)) {
    return xae_raise_arity(
      fn_name,
      al_fx_add(n_done, xae_proper_list_len_loop(params, int64_t{0})),
      n_done
    );
  } else {
    return xae_bind_params_loop(
      al_tail(params),
      al_tail(args),
      al_cons(al_cons(al_head(params), al_head(args)), lenv),
      fn_name,
      al_fx_add(n_done, int64_t{1})
    );
  }
}

/// Splits call arguments at fixed-param count k, packing any trailing arguments into one final list
/// and raising a minimum-arity error when fewer than k arguments are supplied.
[[nodiscard]] std::vector<AlVal> xae_pack_rest_args_loop(std::vector<AlVal> args, int64_t k, int64_t i, std::vector<AlVal> acc, auto fn_name) {
  if (i >= k) {
    return xae_rev_append(acc, al_list(args));
  } else if (al_list_empty(args)) {
    return xae_raise_arity_min(fn_name, k, i);
  } else {
    return xae_pack_rest_args_loop(
      al_tail(args),
      k,
      al_fx_add(i, int64_t{1}),
      al_cons(al_head(args), acc),
      fn_name
    );
  }
}

/// Packs trailing arguments of a variadic &rest call into the final positional slot after k fixed args.
[[nodiscard]] std::vector<AlVal> xae_pack_rest_args(std::vector<AlVal> args, int64_t k, auto fn_name) {
  if (k == int64_t{0}) {
    return std::vector<AlVal>{args};
  } else {
    return xae_pack_rest_args_loop(args, k, int64_t{0}, {}, fn_name);
  }
}

/// Identifies apply targets exempt from the 1030-argument cap: the variadic builtins (+, *, list, vec,
/// append, string-append, cat) and any &rest callee, whose arguments collapse into the single packed rest
/// slot before the call, exactly as the compiled front end packs them.
[[nodiscard]] bool xae_large_apply_builtin_p(auto fn) {
  if ((!al_truthy(functionp(fn))) || al_truthy(xae_futurep(fn))) {
    return false;
  } else {
    const auto desc = fn();
    if (al_eq(al_at_c<0>(desc), al_sym("xae-builtin"))) {
      const auto bn = al_at_c<1>(desc);
      return (al_eq(bn, al_sym("+")) ||
        al_eq(bn, al_sym("*")) ||
        al_eq(bn, al_sym("list")) ||
        al_eq(bn, al_sym("vec")) ||
        al_eq(bn, al_sym("append")) ||
        al_eq(bn, al_sym("string-append")) ||
        al_eq(bn, al_sym("cat")));
    } else if (al_eq(al_at_c<0>(desc), al_sym("xae-clo"))) {
      return (al_vec_get_or(desc, int64_t{12}, int64_t{-1}) >= int64_t{0});
    } else {
      return false;
    }
  }
}

/// Extracts the display name of an apply target for argument-limit mismatch diagnostics.
[[nodiscard]] std::string xae_callee_apply_name(XaeCallable fn) {
  const auto desc = fn();
  if (al_eq(al_at_c<0>(desc), al_sym("xae-clo"))) {
    return xae_arity_display_name(al_at_c<5>(desc));
  } else if (al_eq(al_at_c<0>(desc), al_sym("xae-raw-ctor"))) {
    return xae_arity_display_name(al_at_c<6>(desc));
  } else {
    return "function";
  }
}

/// Raises the compiled-runtime-parity error when apply exceeds 1030 arguments on a non-exempt callable.
[[nodiscard]] AlVal xae_raise_apply_limit(auto fn) {
  if ((!al_truthy(functionp(fn))) || al_truthy(xae_futurep(fn))) {
    return xae_raise("Not callable");
  } else {
    return xae_raise(al_cat("Arity mismatch: apply of ", xae_callee_apply_name(al_narrow<XaeCallable>(fn)), " with more than 1030 arguments exceeds the apply argument limit of 1030 (only +, *, list, vec, append and string-append accept longer lists)"));
  }
}

/// Validates the final apply list argument is proper, checking the 1030-arg cap lazily only if length reaches 1031.
[[nodiscard]] AlVal xae_walk_apply_tail(auto cur, int64_t cnt, auto fn) {
  if (al_is_null(cur)) {
    return cnt;
  } else if (al_is_pair(cur)) {
    const auto ncnt = al_fx_add(cnt, int64_t{1});
    if (ncnt == int64_t{1031}) {
      if (xae_large_apply_builtin_p(fn)) {
        return xae_walk_apply_tail_unbounded(al_tail(cur), ncnt);
      } else {
        return xae_raise_apply_limit(fn);
      }
    } else {
      return xae_walk_apply_tail(al_tail(cur), ncnt, fn);
    }
  } else {
    return xae_raise(al_cat("apply expects a proper list as its last argument, got ", xae_type_name(cur)));
  }
}

/// Validates properness of an apply tail list beyond 1030 args for exempt variadic builtins.
[[nodiscard]] AlVal xae_walk_apply_tail_unbounded(auto cur, int64_t cnt) {
  if (al_is_null(cur)) {
    return cnt;
  } else if (al_is_pair(cur)) {
    return xae_walk_apply_tail_unbounded(al_tail(cur), al_fx_add(cnt, int64_t{1}));
  } else {
    return xae_raise(al_cat("apply expects a proper list as its last argument, got ", xae_type_name(cur)));
  }
}

/// Flattens apply's prefix arguments with its validated final list, fast-pathing 0 and 1 prefix args.
[[nodiscard]] AlVal xae_flatten_apply_args(auto fn, auto xs, auto acc, int64_t npfx) {
  if (al_is_null(al_tail(xs))) {
    const auto last_l = al_head(xs);
    [[maybe_unused]] const auto _chk0 = al_if(((npfx > int64_t{1030}) && (!xae_large_apply_builtin_p(fn))), [&]() { return xae_raise_apply_limit(fn); }, [&]() { return nullptr; });
    [[maybe_unused]] const auto _tot = al_if((npfx > int64_t{1030}), [&]() { return xae_walk_apply_tail_unbounded(last_l, npfx); }, [&]() { return xae_walk_apply_tail(last_l, npfx, fn); });
    if (al_is_null(acc)) {
      return last_l;
    } else if (al_is_null(al_tail(acc))) {
      return al_cons(al_head(acc), last_l);
    } else {
      return xae_rev_append(acc, last_l);
    }
  } else {
    return xae_flatten_apply_args(
      fn,
      al_tail(xs),
      al_cons(al_head(xs), acc),
      al_fx_add(npfx, int64_t{1})
    );
  }
}

/// Evaluates requires or ensures contract predicates under --check-contracts, raising on any falsy clause.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_check_contract_list(auto exprs, auto lenv, auto genv, auto kind, auto cname) {
  if (al_is_null(exprs)) {
    return std::make_tuple(true, genv);
  } else {
    const auto e = al_head(exprs);
    const auto [v, ng] = xae_eval_nt(e, lenv, genv);
    if (al_truthy(v)) {
      return xae_check_contract_list(al_tail(exprs), lenv, ng, kind, cname);
    } else {
      return xae_raise(al_cat("Contract violation (", kind, ") in ", cname, ": ", xae_format_sexp(e)));
    }
  }
}

/// Evaluates decreases termination measures under --check-contracts, requiring non-negative integer values.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_check_decreases_list(auto exprs, auto lenv, auto genv, auto cname) {
  if (al_is_null(exprs)) {
    return std::make_tuple(true, genv);
  } else {
    const auto e = al_head(exprs);
    const auto [v, ng] = xae_eval_nt(e, lenv, genv);
    if (al_is_int(v) && (v >= int64_t{0})) {
      return xae_check_decreases_list(al_tail(exprs), lenv, ng, cname);
    } else {
      return xae_raise(al_cat("Contract violation (decreases) in ", cname, ": ", xae_format_sexp(e)));
    }
  }
}

/// Fast-path parameter binder for 0, 1, 2, and 3 positional args before falling back to xae-bind-params-loop.
[[nodiscard]] XaeLenv xae_bind_params_fast(XaeSymList params, std::vector<AlVal> args, XaeLenv lenv, auto fn_name) {
  if (al_is_null(params)) {
    if (al_list_empty(args)) {
      return lenv;
    } else {
      return xae_bind_params_loop(params, args, lenv, fn_name, int64_t{0});
    }
  } else if (al_list_empty(args)) {
    return xae_bind_params_loop(params, args, lenv, fn_name, int64_t{0});
  } else if (al_is_null(al_tail(params))) {
    if (al_list_empty(al_tail(args))) {
      return al_cons(al_cons(al_head(params), al_head(args)), lenv);
    } else {
      return xae_bind_params_loop(params, args, lenv, fn_name, int64_t{0});
    }
  } else if (al_list_empty(al_tail(args))) {
    return xae_bind_params_loop(params, args, lenv, fn_name, int64_t{0});
  } else if (al_is_null(al_tail(al_tail(params)))) {
    if (al_list_empty(al_tail(al_tail(args)))) {
      return al_cons(al_cons(al_head(al_tail(params)), al_head(al_tail(args))), al_cons(al_cons(al_head(params), al_head(args)), lenv));
    } else {
      return xae_bind_params_loop(params, args, lenv, fn_name, int64_t{0});
    }
  } else if (al_list_empty(al_tail(al_tail(args)))) {
    return xae_bind_params_loop(params, args, lenv, fn_name, int64_t{0});
  } else if (al_is_null(al_tail(al_tail(al_tail(params))))) {
    if (al_list_empty(al_tail(al_tail(al_tail(args))))) {
      return al_cons(al_cons(al_head(al_tail(al_tail(params))), al_head(al_tail(al_tail(args)))), al_cons(al_cons(al_head(al_tail(params)), al_head(al_tail(args))), al_cons(al_cons(al_head(params), al_head(args)), lenv)));
    } else {
      return xae_bind_params_loop(params, args, lenv, fn_name, int64_t{0});
    }
  } else {
    return xae_bind_params_loop(params, args, lenv, fn_name, int64_t{0});
  }
}

/// Dispatches the hottest pure builtins directly without syncing depth into genv, falling back to xae-dispatch-builtin.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_dispatch_builtin_d(AlSym bname, auto arg_vals, auto genv, int64_t d) {
  const auto xar_case_k = bname;
  if (al_equal(xar_case_k, al_sym("="))) {
    return std::make_tuple(xae_b_num_eq(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("-"))) {
    return std::make_tuple(xae_b_sub(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("+"))) {
    return std::make_tuple(xae_b_add(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("*"))) {
    return std::make_tuple(xae_b_mul(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("cons"))) {
    return std::make_tuple(xae_b_cons(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("car"))) {
    return std::make_tuple(xae_b_car(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("cdr"))) {
    return std::make_tuple(xae_b_cdr(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("list"))) {
    return std::make_tuple(xae_b_list(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("null"))) {
    return std::make_tuple(xae_b_null(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("not"))) {
    return std::make_tuple(xae_b_not(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("eq"))) {
    return std::make_tuple(xae_b_eq(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("<"))) {
    return std::make_tuple(xae_b_lt(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym(">"))) {
    return std::make_tuple(xae_b_gt(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("<="))) {
    return std::make_tuple(xae_b_le(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym(">="))) {
    return std::make_tuple(xae_b_ge(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("fx+"))) {
    return std::make_tuple(xae_b_fx_add(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("fx-"))) {
    return std::make_tuple(xae_b_fx_sub(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("fx*"))) {
    return std::make_tuple(xae_b_fx_mul(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("fx="))) {
    return std::make_tuple(xae_b_fx_eq(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("fx<"))) {
    return std::make_tuple(xae_b_fx_lt(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("fx>"))) {
    return std::make_tuple(xae_b_fx_gt(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("fx<="))) {
    return std::make_tuple(xae_b_fx_le(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("fx>="))) {
    return std::make_tuple(xae_b_fx_ge(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("pairp"))) {
    return std::make_tuple(xae_b_pairp(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("equal"))) {
    return std::make_tuple(xae_b_equal(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("cadr"))) {
    return std::make_tuple(xae_b_cadr(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("cddr"))) {
    return std::make_tuple(xae_b_cddr(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("mod"))) {
    return std::make_tuple(xae_b_mod(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("get")) || al_equal(xar_case_k, al_sym("map-get"))) {
    return std::make_tuple(xae_b_map_get(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("put"))) {
    return std::make_tuple(xae_b_put(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("map-put"))) {
    return std::make_tuple(xae_b_map_put(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("numberp")) || al_equal(xar_case_k, al_sym("integerp"))) {
    return std::make_tuple(xae_b_numberp(arg_vals, genv), genv);
  } else if (al_equal(xar_case_k, al_sym("symbolp"))) {
    return std::make_tuple(xae_b_symbolp(arg_vals, genv), genv);
  } else {
    const auto g_sync = xae_sync_depth(al_narrow<std::vector<AlVal>>(genv), d);
    const auto [v, ng] = xae_dispatch_builtin(bname, arg_vals, g_sync);
    return std::make_tuple(v, xae_unsync_depth(al_narrow<std::vector<AlVal>>(genv), g_sync, ng));
  }
}

/// Applies an interpreted closure under its narrowed capability context: when the closure's declared capabilities
/// narrow the running context, the call runs in the narrowed context and the caller's is restored on return (a
/// non-tail frame, at most one per distinct narrowing along a call chain since contexts only shrink); otherwise it
/// stays a tail call.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_apply_clo_caps_d(auto desc, auto arg_vals, auto genv, int64_t d) {
  const auto dc = al_if((al_len(desc) > int64_t{13}), [&]() { return al_at_c<13>(desc); }, [&]() { return int64_t{-1}; });
  if (al_truthy(fixnump(dc)) && (dc < int64_t{0})) {
    return xae_apply_clo_d(desc, arg_vals, genv, d);
  } else {
    const auto ctx = al_if((al_len(genv) > int64_t{18}), [&]() { return al_at_c<18>(genv); }, [&]() { return int64_t{767}; });
    const auto nctx = xae_caps_narrow(
      ctx,
      al_if(al_truthy(fixnump(dc)), [&]() { return dc; }, [&]() { return xae_caps_resolve(dc, arg_vals, genv); })
    );
    if (nctx == ctx) {
      return xae_apply_clo_d(desc, arg_vals, genv, d);
    } else {
      const auto [res, ng] = xae_apply_clo_d(desc, arg_vals, al_put(genv, int64_t{18}, nctx), d);
      return std::make_tuple(res, al_put(ng, int64_t{18}, ctx));
    }
  }
}

/// Tail-applies a decoded callable descriptor `desc` with explicit unboxed depth `d`.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_apply_desc_d(auto desc, auto arg_vals, auto genv, int64_t d) {
  const auto kind = al_at_c<0>(desc);
  if (al_eq(kind, al_sym("xae-clo"))) {
    return xae_apply_clo_caps_d(desc, arg_vals, genv, d);
  } else {
    return xae_apply_desc_other_d(kind, desc, arg_vals, genv, d);
  }
}

/// Applies an interpreted closure: fast-paths untyped and plain-typed same-env defs before general guards/contracts.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_apply_clo_d(auto desc, auto arg_vals, auto genv, int64_t d) {
  const auto params = al_at_c<1>(desc);
  const auto body = al_at_c<2>(desc);
  const auto clenv = al_at_c<3>(desc);
  const auto cgenv = al_at_c<4>(desc);
  const auto cname = al_at_c<5>(desc);
  const auto flags = al_at_c<11>(desc);
  const auto same_env = al_eq(al_at_c<7>(cgenv), al_at_c<7>(genv));
  if ((flags == int64_t{0}) && al_truthy(same_env)) {
    const auto call_lenv = xae_bind_params_fast(params, al_narrow<std::vector<AlVal>>(arg_vals), clenv, cname);
    if (al_is_pair(body) && al_is_null(al_tail(body))) {
      return xae_eval_raw_d(al_head(body), call_lenv, genv, d);
    } else {
      return xae_eval_seq_d(body, call_lenv, genv, d);
    }
  } else if (al_truthy(same_env) && ((flags & int64_t{-135}) == int64_t{0})) {
    const auto call_lenv = xae_bind_params_fast(params, al_narrow<std::vector<AlVal>>(arg_vals), clenv, cname);
    if (!((flags & int64_t{2}) == int64_t{0})) {
      (void)(xae_check_ptypes(al_at_c<9>(desc), arg_vals, al_at_c<5>(genv), cname));
    }
    return xae_call_typed_body_d(body, call_lenv, genv, flags, al_at_c<10>(desc), cname, d);
  } else {
    const auto reqs = al_at_c<6>(desc);
    const auto ens = al_at_c<7>(desc);
    const auto decs = al_at_c<8>(desc);
    const auto ptypes = al_at_c<9>(desc);
    const auto raw_rt = al_at_c<10>(desc);
    const auto use_genv0 = [&]() -> AlVal {
      if (al_truthy(same_env)) {
        return genv;
      } else {
        return xae_genv_with_caps(
          xae_genv_with_arena_depth(
            xae_genv_with_nest_try(
              xae_genv_with_try_depth(
                xae_genv_with_barrier(xae_genv_with_depth(cgenv, d), xae_genv_barrier(genv)),
                xae_genv_try_depth(genv)
              ),
              xae_genv_nest_try(genv)
            ),
            xae_genv_arena_depth(genv)
          ),
          xae_genv_caps(genv)
        );
      }
    }();
    const auto use_genv = al_if(((!((flags & int64_t{32}) == int64_t{0})) && (al_at_c<16>(use_genv0) == int64_t{0})), [&]() { return al_put(use_genv0, int64_t{16}, int64_t{1}); }, [&]() { return use_genv0; });
    const auto chk_ctr = xae_genv_ctr(use_genv);
    const auto has_rt = (!((flags & int64_t{4}) == int64_t{0}));
    const auto has_lg = (!((flags & int64_t{64}) == int64_t{0}));
    const auto eff_args = al_if(((flags & int64_t{16}) == int64_t{0}), [&]() { return arg_vals; }, [&]() { return xae_pack_rest_args(al_narrow<std::vector<AlVal>>(arg_vals), al_at_c<12>(desc), cname); });
    const auto call_lenv = xae_bind_params_fast(params, eff_args, clenv, cname);
    [[maybe_unused]] const auto _ptchk = [&]() -> AlVal {
      if (!((flags & int64_t{2}) == int64_t{0})) {
        if ((flags & int64_t{8}) == int64_t{0}) {
          (void)(xae_check_ptypes(ptypes, eff_args, al_at_c<5>(use_genv), cname));
          if (al_truthy(has_lg)) {
            return xae_t21_check_entry_guards(ptypes, raw_rt, eff_args, cname);
          } else {
            return true;
          }
        } else {
          return xae_check_lam_ptypes(params, ptypes, eff_args, al_at_c<5>(use_genv));
        }
      } else {
        return nullptr;
      }
    }();
    const auto rt = al_if((al_truthy(has_rt) && al_truthy(has_lg) && ((flags & int64_t{8}) == int64_t{0})), [&]() { return xae_t21_rt_lenvar(raw_rt, ptypes, eff_args); }, [&]() { return raw_rt; });
    if ((al_is_null(chk_ctr) || ((flags & int64_t{1}) == int64_t{0})) && al_truthy(same_env)) {
      if (al_truthy(has_rt)) {
        return xae_eval_seq_rt_d(body, call_lenv, use_genv, rt, cname, d);
      } else {
        return xae_eval_seq_d(body, call_lenv, use_genv, d);
      }
    } else {
      const auto g_sync = xae_sync_depth(use_genv, d);
      const auto [_rq, ng1] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_is_null(reqs) || al_is_null(chk_ctr)) {
          return std::make_tuple(true, g_sync);
        } else {
          return xae_check_contract_list(reqs, call_lenv, g_sync, "requires", cname);
        }
      }();
      const auto [_dc, ng2] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_is_null(decs) || al_is_null(chk_ctr)) {
          return std::make_tuple(true, ng1);
        } else {
          return xae_check_decreases_list(decs, call_lenv, ng1, cname);
        }
      }();
      if (al_is_null(ens) || al_is_null(chk_ctr)) {
        if (al_truthy(same_env)) {
          const auto ng2u = xae_unsync_depth(use_genv, g_sync, ng2);
          if (al_truthy(has_rt)) {
            return xae_eval_seq_rt_d(body, call_lenv, ng2u, rt, cname, d);
          } else {
            return xae_eval_seq_d(body, call_lenv, ng2u, d);
          }
        } else {
          const auto [res, _ng3] = [&]() -> std::tuple<AlVal, AlVal> {
            if (al_truthy(has_rt)) {
              return xae_eval_seq_rt_d(body, call_lenv, ng2, rt, cname, d);
            } else {
              return xae_eval_seq_d(body, call_lenv, ng2, d);
            }
          }();
          return std::make_tuple(res, genv);
        }
      } else {
        const auto [res, ng3] = [&]() -> std::tuple<AlVal, AlVal> {
          if (al_truthy(has_rt)) {
            return xae_eval_seq_rt_d(body, call_lenv, ng2, rt, cname, d);
          } else {
            return xae_eval_seq_d(body, call_lenv, ng2, d);
          }
        }();
        const auto ens_lenv = xae_t12_bind_ens_results(res, call_lenv);
        const auto [_en, ng4] = xae_check_contract_list(ens, ens_lenv, ng3, "ensures", cname);
        return std::make_tuple(res, al_if(al_truthy(same_env), [&]() { return xae_unsync_depth(use_genv, g_sync, ng4); }, [&]() { return genv; }));
      }
    }
  }
}

/// Tail-applies a builtin, raw constructor or trait dispatcher descriptor.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_apply_desc_other_d(auto kind, auto desc, auto arg_vals, auto genv, int64_t d) {
  if (al_eq(kind, al_sym("xae-builtin"))) {
    const auto bname = al_at_c<1>(desc);
    if (al_eq(bname, al_sym("funcall"))) {
      if (al_is_null(arg_vals)) {
        return xae_raise_arity_min("funcall", int64_t{1}, int64_t{0});
      } else {
        return xae_apply_tail_d(al_head(arg_vals), al_tail(arg_vals), genv, d);
      }
    } else if (al_eq(bname, al_sym("apply"))) {
      if (al_is_null(arg_vals) || al_is_null(al_tail(arg_vals))) {
        return xae_raise_arity_min("apply", int64_t{2}, xae_proper_list_len_loop(arg_vals, int64_t{0}));
      } else {
        return xae_apply_tail_d(
          al_head(arg_vals),
          xae_flatten_apply_args(al_head(arg_vals), al_tail(arg_vals), nullptr, int64_t{0}),
          genv,
          d
        );
      }
    } else {
      return xae_dispatch_builtin_d(bname, arg_vals, genv, d);
    }
  } else if (al_eq(kind, al_sym("xae-raw-ctor"))) {
    const auto params = al_at_c<1>(desc);
    const auto tag = al_at_c<2>(desc);
    const auto rkind = al_at_c<3>(desc);
    const auto ptypes = al_at_c<4>(desc);
    const auto cgenv = al_at_c<5>(desc);
    const auto cname = al_at_c<6>(desc);
    const auto reqs = al_at_c<7>(desc);
    const auto same_env = al_eq(xae_genv_id(cgenv), xae_genv_id(genv));
    const auto smap = xae_genv_structs(al_if(al_truthy(same_env), [&]() { return genv; }, [&]() { return cgenv; }));
    const auto clenv = xae_bind_params_fast(params, al_narrow<std::vector<AlVal>>(arg_vals), nullptr, cname);
    if (!al_is_null(ptypes)) {
      (void)(xae_check_ptypes(ptypes, arg_vals, smap, cname));
    }
    const auto [_rq, ng] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_is_null(reqs) || al_is_null(xae_genv_ctr(genv))) {
        return std::make_tuple(true, genv);
      } else {
        return xae_check_contract_list(reqs, clenv, genv, "requires", cname);
      }
    }();
    return std::make_tuple(xae_make_raw_struct(rkind, al_vec_from_list(al_cons(tag, arg_vals))), ng);
  } else if (al_eq(kind, al_sym("xae-trait-disp"))) {
    const auto tr = al_at_c<1>(desc);
    const auto m = al_at_c<2>(desc);
    const auto self = al_at_c<3>(desc);
    const auto ar = al_at_c<4>(desc);
    const auto n = xae_proper_list_len_loop(arg_vals, int64_t{0});
    if (!(n == ar)) {
      return xae_raise(al_cat("Type error: trait method ", m, " expects ", al_str(ar), " arguments"));
    } else {
      const auto smap = al_at_c<5>(genv);
      const auto trec = al_get(smap, al_if((al_len(desc) > int64_t{5}), [&]() { return al_at_c<5>(desc); }, [&]() { return xae_trait_key(tr); }));
      if ((self == int64_t{0}) &&
        al_is_pair(arg_vals) &&
        al_truthy(xae_t18b_dyn_val_p(al_head(arg_vals)))) {
        return xae_t18b_disp_dyn(al_head(arg_vals), tr, m, arg_vals, smap, genv, d);
      } else if ((!al_is_null(trec)) && al_truthy(xae_t15_mp_trait_p(trec))) {
        return xae_t15_disp_mp(trec, tr, m, arg_vals, smap, genv, d);
      } else {
        const auto sv = al_nth(self, arg_vals);
        const auto rty = xae_trait_disp_key_trec(trec, tr, m, self, arg_vals, smap);
        const auto ty = al_if(al_is_null(rty), [&]() { return xae_trait_val_tyname(sv, smap); }, [&]() { return rty; });
        const auto impl = al_if(al_is_null(rty), [&]() { return nullptr; }, [&]() { return xae_lookup_impl(tr, ty, smap); });
        if (al_is_null(impl)) {
          return xae_raise(al_cat("Type error: type ", ty, " does not implement trait ", tr, " (calling trait method ", m, ")"));
        } else {
          const auto msym = al_if((al_len(desc) > int64_t{6}), [&]() { return al_at_c<6>(desc); }, [&]() { return al_sym(m); });
          const auto fn = al_if(al_is_null(al_get(impl, msym)), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<0>(genv), xae_impl_fn_sym(tr, ty, m)); });
          if (!al_truthy(functionp(fn))) {
            return xae_raise(al_cat("Type error: impl of trait ", tr, " for type ", ty, " defines no method ", m));
          } else {
            [[maybe_unused]] const auto _at = xae_trait_chk_arg_tys_trec(trec, tr, m, ty, arg_vals, smap);
            return xae_apply_tail_d(fn, arg_vals, genv, d);
          }
        }
      }
    }
  } else {
    return xae_raise("Not callable");
  }
}

/// Tail-applies builtins or interpreted closures with explicit unboxed depth `d` and single descriptor lookup.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_apply_tail_d(auto fn, auto arg_vals, auto genv, int64_t d) {
  if (!al_truthy(functionp(fn))) {
    return xae_raise("Not callable");
  } else {
    return xae_apply_desc_d(fn(), arg_vals, genv, d);
  }
}

/// Inlines the tail entry for a plain closure body, constructing its frame only once.
// macro
[[nodiscard]] AlVal xae_call_plain_body(auto body, auto frame, auto genv, auto depth) {
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("body#"), al_unquote(body)), sexp(al_sym("frame#"), al_unquote(frame))),
    sexp(
      al_sym("if"),
      sexp(
        al_sym("and"),
        sexp(al_sym("pairp"), al_sym("body#")),
        sexp(al_sym("null"), sexp(al_sym("cdr"), al_sym("body#")))
      ),
      sexp(
        al_sym("xae-eval-raw-d"),
        sexp(al_sym("car"), al_sym("body#")),
        al_sym("frame#"),
        al_unquote(genv),
        al_unquote(depth)
      ),
      sexp(
        al_sym("xae-eval-seq-d"),
        al_sym("body#"),
        al_sym("frame#"),
        al_unquote(genv),
        al_unquote(depth)
      )
    )
  ));
}

/// Evaluates argument expressions before applying a descriptor through the general call path.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_eval_call_args_d(auto desc, auto args, auto lenv, auto genv, int64_t d) {
  const auto [arg_vals, ng] = xae_eval_args_d(args, lenv, genv, d);
  return xae_apply_desc_d(desc, arg_vals, ng, d);
}

/// Walks the paired formal/actual spines up to four slots before any operand is evaluated.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_call_plain_d(auto desc, auto args, auto lenv, auto genv, int64_t d) {
  const auto params = al_at_c<1>(desc);
  const auto body = al_at_c<2>(desc);
  const auto clenv = al_at_c<3>(desc);
  if (al_is_null(params) && al_is_null(args)) {
    return xae_call_plain_body(body, clenv, genv, d);
  } else if (!(al_is_pair(params) && al_is_pair(args))) {
    return xae_eval_call_args_d(desc, args, lenv, genv, d);
  } else {
    const auto p1 = al_tail(params);
    const auto a1 = al_tail(args);
    if (al_is_null(p1) && al_is_null(a1)) {
      const auto [v0, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
      return xae_call_plain_body(body, al_cons(al_cons(al_head(params), v0), clenv), ng1, d);
    } else if (!(al_is_pair(p1) && al_is_pair(a1))) {
      return xae_eval_call_args_d(desc, args, lenv, genv, d);
    } else {
      const auto p2 = al_tail(p1);
      const auto a2 = al_tail(a1);
      if (al_is_null(p2) && al_is_null(a2)) {
        const auto [v0, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
        const auto [v1, ng2] = xae_eval_nt_d(al_head(a1), lenv, ng1, d);
        return xae_call_plain_body(
          body,
          al_cons(al_cons(al_head(p1), v1), al_cons(al_cons(al_head(params), v0), clenv)),
          ng2,
          d
        );
      } else if (!(al_is_pair(p2) && al_is_pair(a2))) {
        return xae_eval_call_args_d(desc, args, lenv, genv, d);
      } else {
        const auto p3 = al_tail(p2);
        const auto a3 = al_tail(a2);
        if (al_is_null(p3) && al_is_null(a3)) {
          const auto [v0, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
          const auto [v1, ng2] = xae_eval_nt_d(al_head(a1), lenv, ng1, d);
          const auto [v2, ng3] = xae_eval_nt_d(al_head(a2), lenv, ng2, d);
          return xae_call_plain_body(
            body,
            al_cons(al_cons(al_head(p2), v2), al_cons(al_cons(al_head(p1), v1), al_cons(al_cons(al_head(params), v0), clenv))),
            ng3,
            d
          );
        } else if (al_is_pair(p3) && al_is_null(al_tail(p3)) && al_is_pair(a3) && al_is_null(al_tail(a3))) {
          const auto [v0, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
          const auto [v1, ng2] = xae_eval_nt_d(al_head(a1), lenv, ng1, d);
          const auto [v2, ng3] = xae_eval_nt_d(al_head(a2), lenv, ng2, d);
          const auto [v3, ng4] = xae_eval_nt_d(al_head(a3), lenv, ng3, d);
          return xae_call_plain_body(
            body,
            al_cons(al_cons(al_head(p3), v3), al_cons(al_cons(al_head(p2), v2), al_cons(al_cons(al_head(p1), v1), al_cons(al_cons(al_head(params), v0), clenv)))),
            ng4,
            d
          );
        } else {
          return xae_eval_call_args_d(desc, args, lenv, genv, d);
        }
      }
    }
  }
}

/// Fast typed body entry for `xae-call-typed-d` avoiding genv slot-10 copies when bit 7 (`no-tc`) is set,
/// hot builtins are unshadowed, and no enclosing tail-return check frame matches the current depth.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_call_typed_body_d(auto body, auto frame, auto genv, int64_t flags, auto rt, auto cname, int64_t d) {
  if ((flags & int64_t{4}) == int64_t{0}) {
    return xae_call_plain_body(body, frame, genv, d);
  } else if ((!((flags & int64_t{128}) == int64_t{0})) &&
    (al_at_c<16>(genv) == int64_t{0}) &&
    al_truthy([&]() -> AlVal {
      const auto cur = al_at_c<10>(genv);
      return (al_is_null(cur) || (!(al_head(cur) == d)));
    }())) {
    if (al_truthy(xae_depth_limit_m(d, genv))) {
      return xae_raise("Maximum recursion depth exceeded");
    } else {
      const auto [res, ng] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_is_pair(body) && al_is_null(al_tail(body))) {
          return xae_eval_raw_d(al_head(body), frame, genv, al_fx_add(d, int64_t{1}));
        } else {
          return xae_eval_seq_d(body, frame, genv, al_fx_add(d, int64_t{1}));
        }
      }();
      return std::make_tuple(al_if((al_eq(rt, int64_t{1}) && al_truthy(fixnump(res))), [&]() { return res; }, [&]() { return xae_check_rets(al_list(rt), res, al_at_c<5>(ng), cname); }), ng);
    }
  } else {
    return xae_eval_seq_rt_d(body, frame, genv, rt, cname, d);
  }
}

/// Inline scalar parameter type check (0=any, 1=i64 fixnum) falling back to `xae-check-ptypes` for compound types or errors.
// macro
[[nodiscard]] AlVal xae_pt_ok_fast(auto pt, auto v) {
  return al_quasiquote(sexp(
    al_sym("or"),
    sexp(al_sym("eq"), al_unquote(pt), int64_t{0}),
    sexp(
      al_sym("and"),
      sexp(al_sym("eq"), al_unquote(pt), int64_t{1}),
      sexp(al_sym("fixnump"), al_unquote(v))
    )
  ));
}

/// Directly evaluates 1..3 arguments for a plain-typed same-environment closure (flags in {2,4,6,130,132,134})
/// without allocating an argument list or calling `xae-apply-clo-d`.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_call_typed_d(auto desc, auto args, auto lenv, auto genv, int64_t d) {
  const auto params = al_at_c<1>(desc);
  const auto body = al_at_c<2>(desc);
  const auto clenv = al_at_c<3>(desc);
  const auto cname = al_at_c<5>(desc);
  const auto pts = al_at_c<9>(desc);
  const auto rt = al_at_c<10>(desc);
  const auto flags = al_at_c<11>(desc);
  if (al_is_null(params) && al_is_null(args)) {
    return xae_call_typed_body_d(body, clenv, genv, flags, rt, cname, d);
  } else if (!(al_is_pair(params) && al_is_pair(args))) {
    return xae_eval_call_args_d(desc, args, lenv, genv, d);
  } else {
    const auto p1 = al_tail(params);
    const auto a1 = al_tail(args);
    if (al_is_null(p1) && al_is_null(a1)) {
      const auto [v0, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
      if ((!((flags & int64_t{2}) == int64_t{0})) &&
        al_is_pair(pts) &&
        (!(al_truthy(xae_pt_ok_fast(al_head(pts), v0))))) {
        (void)(xae_check_ptypes(pts, al_list(v0), al_at_c<5>(ng1), cname));
      }
      return xae_call_typed_body_d(
        body,
        al_cons(al_cons(al_head(params), v0), clenv),
        ng1,
        flags,
        rt,
        cname,
        d
      );
    } else if (!(al_is_pair(p1) && al_is_pair(a1))) {
      return xae_eval_call_args_d(desc, args, lenv, genv, d);
    } else {
      const auto p2 = al_tail(p1);
      const auto a2 = al_tail(a1);
      if (al_is_null(p2) && al_is_null(a2)) {
        const auto [v0, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
        const auto [v1, ng2] = xae_eval_nt_d(al_head(a1), lenv, ng1, d);
        if ((!((flags & int64_t{2}) == int64_t{0})) &&
          al_is_pair(pts) &&
          ((!(al_truthy(xae_pt_ok_fast(al_head(pts), v0)))) ||
            (al_is_pair(al_tail(pts)) && (!(al_truthy(xae_pt_ok_fast(al_head(al_tail(pts)), v1))))))) {
          (void)(xae_check_ptypes(pts, al_list(v0, v1), al_at_c<5>(ng2), cname));
        }
        return xae_call_typed_body_d(
          body,
          al_cons(al_cons(al_head(p1), v1), al_cons(al_cons(al_head(params), v0), clenv)),
          ng2,
          flags,
          rt,
          cname,
          d
        );
      } else if (al_is_pair(p2) && al_is_null(al_tail(p2)) && al_is_pair(a2) && al_is_null(al_tail(a2))) {
        const auto [v0, ng1] = xae_eval_nt_d(al_head(args), lenv, genv, d);
        const auto [v1, ng2] = xae_eval_nt_d(al_head(a1), lenv, ng1, d);
        const auto [v2, ng3] = xae_eval_nt_d(al_head(a2), lenv, ng2, d);
        if (!((flags & int64_t{2}) == int64_t{0})) {
          (void)(xae_check_ptypes(pts, al_list(v0, v1, v2), al_at_c<5>(ng3), cname));
        }
        return xae_call_typed_body_d(
          body,
          al_cons(al_cons(al_head(p2), v2), al_cons(al_cons(al_head(p1), v1), al_cons(al_cons(al_head(params), v0), clenv))),
          ng3,
          flags,
          rt,
          cname,
          d
        );
      } else {
        return xae_eval_call_args_d(desc, args, lenv, genv, d);
      }
    }
  }
}

/// Directly evaluates up to four arguments for a plain or simple-typed same-environment closure.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_call_fn_direct_d(auto fn, auto args, auto lenv, auto genv, int64_t d) {
  if (!al_truthy(functionp(fn))) {
    const auto [_arg_vals, _ng] = xae_eval_args_d(args, lenv, genv, d);
    return xae_raise("Not callable");
  } else {
    const auto desc = fn();
    if (al_eq(al_at_c<0>(desc), al_sym("xae-clo")) &&
      al_eq(al_at_c<7>(al_at_c<4>(desc)), al_at_c<7>(genv)) &&
      al_truthy([&]() -> AlVal {
        const auto dc = al_if((al_len(desc) > int64_t{13}), [&]() { return al_at_c<13>(desc); }, [&]() { return int64_t{-1}; });
        return al_or(
          al_and(fixnump(dc), [&]() -> AlVal { return (dc < int64_t{0}); }),
          [&]() -> AlVal {
            return xae_caps_keeps_p(
              al_if((al_len(genv) > int64_t{18}), [&]() { return al_at_c<18>(genv); }, [&]() { return int64_t{767}; }),
              dc
            );
          }
        );
      }())) {
      const auto fl = al_at_c<11>(desc);
      if (fl == int64_t{0}) {
        return xae_call_plain_d(desc, args, lenv, genv, d);
      } else if ((fl & int64_t{-135}) == int64_t{0}) {
        return xae_call_typed_d(desc, args, lenv, genv, d);
      } else {
        return xae_eval_call_args_d(desc, args, lenv, genv, d);
      }
    } else {
      return xae_eval_call_args_d(desc, args, lenv, genv, d);
    }
  }
}

/// Tail-applies builtins or interpreted closures, enforcing arity, runtime type guards, contracts, and typed TCO.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_apply_tail(auto fn, auto arg_vals, auto genv) {
  return xae_apply_tail_d(fn, arg_vals, genv, xae_genv_depth(genv));
}

/// Matches a fixed-length (list ...) pattern element-by-element against a runtime list value.
[[nodiscard]] AlVal xae_match_list_elems(auto pats, auto val, auto lenv, auto genv) {
  if (al_is_null(pats)) {
    if (al_is_null(val)) {
      return al_cons(true, lenv);
    } else {
      return nullptr;
    }
  } else if (!al_is_pair(val)) {
    return nullptr;
  } else {
    const auto r1 = xae_match_pat(al_head(pats), al_head(val), lenv, genv);
    if (al_is_null(r1)) {
      return nullptr;
    } else {
      return xae_match_list_elems(al_tail(pats), al_tail(val), al_tail(r1), genv);
    }
  }
}

/// Matches positional sub-patterns against vector or struct/ADT payload slots starting at a given index.
[[nodiscard]] AlVal xae_match_vec_elems(auto pats, auto val, auto idx, auto n, auto lenv, auto genv) {
  if (idx >= n) {
    return al_cons(true, lenv);
  } else {
    const auto r1 = xae_match_pat(al_head(pats), al_at(val, idx), lenv, genv);
    if (al_is_null(r1)) {
      return nullptr;
    } else {
      return xae_match_vec_elems(
        al_tail(pats),
        val,
        al_fx_add(idx, int64_t{1}),
        n,
        al_tail(r1),
        genv
      );
    }
  }
}

/// Evaluates an (or ...) pattern left-to-right, returning bindings from the first matching alternative.
[[nodiscard]] AlVal xae_match_or_pats(auto pats, auto val, auto lenv, auto genv) {
  if (al_is_null(pats)) {
    return nullptr;
  } else {
    const auto r1 = xae_match_pat(al_head(pats), val, lenv, genv);
    if (al_truthy(r1)) {
      return r1;
    } else {
      return xae_match_or_pats(al_tail(pats), val, lenv, genv);
    }
  }
}

/// Looks up a struct descriptor in the registry with case-insensitive symbol fallback.
[[nodiscard]] AlVal xae_struct_lookup(auto s, XaeSymMap smap) {
  return al_or(
    al_get(smap, s),
    [&]() -> AlVal {
      return al_if(al_is_sym(s), [&]() { return al_get(smap, al_sym(al_string_downcase(al_str(s)))); }, [&]() { return nullptr; });
    }
  );
}

/// Looks up an ADT variant descriptor (vtag . arity) in the registry under its dedicated __dvar: namespace.
[[nodiscard]] AlVal xae_dvar_lookup(auto s, XaeSymMap smap) {
  if (al_is_sym(s)) {
    return al_get(smap, al_sym(al_cat("__dvar:", al_string_downcase(al_str(s)))));
  } else {
    return nullptr;
  }
}

/// Tests whether a symbol names a registered ADT variant (stored under __dvar: so structs and variants never collide).
[[nodiscard]] bool xae_is_adt_variant_sym_p(auto s, XaeSymMap smap) {
  return (!(al_is_null(xae_dvar_lookup(s, smap))));
}

/// Determines whether a match form targets an ADT so exhaustiveness, wildcard, and t/else rules match AOT.
[[nodiscard]] bool xae_is_adt_match_p(auto cls, XaeSymMap smap) {
  if (al_is_null(cls) || (!al_is_pair(cls))) {
    return false;
  } else {
    const auto cl = al_head(cls);
    if (!al_is_pair(cl)) {
      return xae_is_adt_match_p(al_tail(cls), smap);
    } else {
      const auto pat = al_head(cl);
      if (al_is_pair(pat) && al_is_sym(al_head(pat))) {
        if (xae_is_adt_variant_sym_p(al_head(pat), smap)) {
          return true;
        } else {
          return xae_is_adt_match_p(al_tail(cls), smap);
        }
      } else if (al_is_sym(pat)) {
        const auto sn = al_string_downcase(al_str(pat));
        if (al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t") || al_equal(sn, "nil")) {
          return xae_is_adt_match_p(al_tail(cls), smap);
        } else if (xae_is_adt_variant_sym_p(pat, smap)) {
          return true;
        } else {
          return xae_is_adt_match_p(al_tail(cls), smap);
        }
      } else {
        return xae_is_adt_match_p(al_tail(cls), smap);
      }
    }
  }
}

/// Normalizes a bare top-level else clause head to the non-binding wildcard _ in every match and recv-match
/// (top-level t only in ADT matches), like the compiler; an else nested in a pattern is an ordinary variable.
[[nodiscard]] AlVal xae_norm_top_pat(auto pat, auto is_adt) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_equal(al_string_downcase(al_str(pat)), "else")) {
    return al_sym("_");
  } else if (al_truthy(is_adt) && al_eq(pat, true)) {
    return al_sym("_");
  } else {
    return pat;
  }
}

/// Finds the payload matching a constructor tag, keeping raw kinds distinct from plain vectors.
// local
[[nodiscard]] AlVal xae_pattern_payload(auto val, auto tag, int64_t n, XaeSymMap smap) {
  if (!al_truthy(xae_vecp(val))) {
    return nullptr;
  } else if (al_is_sym(tag)) {
    const auto rk = al_map_get_or(smap, al_sym(al_cat("__raw_tag:", al_str(tag))), nullptr);
    const auto raw = xae_raw_struct_p(val);
    const auto payload = [&]() -> AlVal {
      if (al_is_null(rk)) {
        if (al_truthy(raw)) {
          return nullptr;
        } else {
          return val;
        }
      } else if (al_truthy(raw) && al_eq(xae_raw_struct_rkind(val), rk)) {
        return xae_raw_struct_inner(val);
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(payload) && (al_len(payload) == n) && al_eq(al_at_c<0>(payload), tag)) {
      return payload;
    } else {
      return nullptr;
    }
  } else if ((!al_truthy(xae_raw_struct_p(val))) &&
    (al_len(val) == n) &&
    al_equal(al_at_c<0>(val), tag)) {
    return val;
  } else {
    return nullptr;
  }
}

/// Resolves an ADT or struct pattern and checks its arity before inspecting the scrutinee.
// local
[[nodiscard]] AlVal xae_match_constructor(auto hd, auto pargs, auto val, auto lenv, auto genv) {
  const auto smap = xae_genv_structs(genv);
  const auto st = al_or(xae_dvar_lookup(hd, smap), [&]() -> AlVal { return xae_struct_lookup(hd, smap); });
  if (al_is_null(st)) {
    return xae_raise(al_cat("match: unknown pattern head: ", al_str(hd)));
  } else if (!(xae_proper_list_len_loop(pargs, int64_t{0}) == al_tail(st))) {
    return xae_raise(al_cat("match: wrong arity for struct ", al_str(hd)));
  } else {
    const auto n = al_fx_add(al_tail(st), int64_t{1});
    const auto payload = xae_pattern_payload(val, al_head(st), n, smap);
    if (al_truthy(payload)) {
      return xae_match_vec_elems(pargs, payload, int64_t{1}, n, lenv, genv);
    } else {
      return nullptr;
    }
  }
}

/// Matches a single pattern (literal, variable, wildcard, list, cons, vec, or, struct, ADT variant) against a value.
[[nodiscard]] AlVal xae_match_pat(auto pat, auto val, auto lenv, auto genv) {
  if (al_is_null(pat)) {
    if (al_is_null(val)) {
      return al_cons(true, lenv);
    } else {
      return nullptr;
    }
  } else if (al_eq(pat, true)) {
    if (al_eq(val, true)) {
      return al_cons(true, lenv);
    } else {
      return nullptr;
    }
  } else if (al_is_int(pat) || al_is_str(pat)) {
    if (al_equal(val, pat)) {
      return al_cons(true, lenv);
    } else {
      return nullptr;
    }
  } else if (al_is_sym(pat)) {
    if (al_eq(pat, al_sym("_"))) {
      return al_cons(true, lenv);
    } else if (al_eq(pat, nullptr)) {
      if (al_is_null(val)) {
        return al_cons(true, lenv);
      } else {
        return nullptr;
      }
    } else if (al_eq(pat, true)) {
      if (al_eq(val, true)) {
        return al_cons(true, lenv);
      } else {
        return nullptr;
      }
    } else {
      const auto st = xae_dvar_lookup(pat, xae_genv_structs(genv));
      if (!al_is_null(st)) {
        const auto vtag = al_head(st);
        const auto nf = al_tail(st);
        if (!(nf == int64_t{0})) {
          return xae_raise(al_cat("match: wrong arity for variant ", al_str(pat)));
        } else if (al_truthy(xae_plain_vec_p(val)) &&
          (al_len(val) == int64_t{1}) &&
          al_eq(al_at_c<0>(val), vtag)) {
          return al_cons(true, lenv);
        } else {
          return nullptr;
        }
      } else {
        return al_cons(true, al_cons(al_cons(pat, val), lenv));
      }
    }
  } else if (!al_is_pair(pat)) {
    if (al_truthy(xae_equal(val, pat))) {
      return al_cons(true, lenv);
    } else {
      return nullptr;
    }
  } else {
    const auto hd = al_head(pat);
    const auto pargs = al_tail(pat);
    if (!al_is_sym(hd)) {
      return xae_raise("match: invalid pattern");
    } else if (al_eq(hd, al_sym("quote"))) {
      if (al_is_pair(pargs) && al_truthy(xae_equal(val, al_head(pargs)))) {
        return al_cons(true, lenv);
      } else {
        return nullptr;
      }
    } else if (al_eq(hd, al_sym("__xa_vec_lit"))) {
      if (al_truthy(xae_equal(val, al_vec_from_list(pargs)))) {
        return al_cons(true, lenv);
      } else {
        return nullptr;
      }
    } else if (al_eq(hd, al_sym("list"))) {
      return xae_match_list_elems(pargs, val, lenv, genv);
    } else if (al_eq(hd, al_sym("cons"))) {
      if (!(al_is_pair(pargs) && al_is_pair(al_tail(pargs)) && al_is_null(al_tail(al_tail(pargs))))) {
        return xae_raise("match: cons pattern expects 2 args");
      } else if (!al_is_pair(val)) {
        return nullptr;
      } else {
        const auto r1 = xae_match_pat(al_head(pargs), al_head(val), lenv, genv);
        if (al_is_null(r1)) {
          return nullptr;
        } else {
          return xae_match_pat(al_head(al_tail(pargs)), al_tail(val), al_tail(r1), genv);
        }
      }
    } else if (al_eq(hd, al_sym("vec"))) {
      const auto k = xae_proper_list_len_loop(pargs, int64_t{0});
      if (al_truthy(xae_vecp(val))) {
        const auto iv = xae_vec_unwrap(val);
        if (al_len(iv) == k) {
          return xae_match_vec_elems(pargs, iv, int64_t{0}, k, lenv, genv);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else if (al_eq(hd, al_sym("or"))) {
      return xae_match_or_pats(pargs, val, lenv, genv);
    } else if (al_truthy(xae_t18_rec_pat_p(pat))) {
      return xae_t18_match_record(pat, val, lenv, genv);
    } else if (al_truthy(xae_t18_ty_pat_p(pat))) {
      return xae_t18_match_type(pat, val, lenv, genv);
    } else {
      return xae_match_constructor(hd, pargs, val, lenv, genv);
    }
  }
}

/// Checks a sequence of sub-patterns for duplicate bound variable names.
[[nodiscard]] AlVal xae_pat_check_dups_list(auto pats, auto genv, auto seen) {
  if (al_is_null(pats)) {
    return seen;
  } else if (!al_is_pair(pats)) {
    return xae_raise("match: invalid pattern list");
  } else {
    return xae_pat_check_dups_list(
      al_tail(pats),
      genv,
      xae_pat_check_dups(al_head(pats), genv, seen)
    );
  }
}

/// Checks duplicate variables within each (or ...) alternative against the shared outer seen set.
[[nodiscard]] AlVal xae_pat_check_dups_or(auto pats, auto genv, auto base_seen, auto merged_seen) {
  if (al_is_null(pats)) {
    return merged_seen;
  } else if (!al_is_pair(pats)) {
    return xae_raise("match: invalid or pattern");
  } else {
    const auto bseen = xae_pat_check_dups(al_head(pats), genv, base_seen);
    return xae_pat_check_dups_or(al_tail(pats), genv, base_seen, map_merge(merged_seen, bseen));
  }
}

/// Rejects duplicate pattern variable bindings within a match arm for compiler parity.
[[nodiscard]] AlVal xae_pat_check_dups(auto pat, auto genv, auto seen) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return seen;
  } else if (al_is_sym(pat)) {
    if (al_eq(pat, al_sym("_")) || al_eq(pat, nullptr) || al_eq(pat, true)) {
      return seen;
    } else {
      const auto st = xae_dvar_lookup(pat, xae_genv_structs(genv));
      if (!al_is_null(st)) {
        return seen;
      } else if (al_has(seen, pat)) {
        return xae_raise(al_cat("Match error: duplicate pattern variable ", al_str(pat)));
      } else {
        return al_put(seen, pat, true);
      }
    }
  } else if (!al_is_pair(pat)) {
    return seen;
  } else {
    const auto hd = al_head(pat);
    const auto pargs = al_tail(pat);
    if (!al_is_sym(hd)) {
      return xae_raise("match: invalid pattern");
    } else if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("__xa_vec_lit"))) {
      if (al_truthy(xae_case_proper_p(pargs))) {
        return seen;
      } else {
        return xae_raise("match: invalid pattern list");
      }
    } else if (al_eq(hd, al_sym("or"))) {
      return xae_pat_check_dups_or(pargs, genv, seen, seen);
    } else if (al_truthy(xae_t18_rec_pat_p(pat))) {
      return xae_t18_pat_dups_rec(pat, genv, seen);
    } else if (al_truthy(xae_t18_ty_pat_p(pat))) {
      return xae_pat_check_dups(al_head(xae_t18_parse_ty_pat(pat)), genv, seen);
    } else {
      return xae_pat_check_dups_list(pargs, genv, seen);
    }
  }
}

/// Collects the variables one or-pattern alternative binds (a nested or-pattern contributes its first
/// alternative), mirroring the compiler's binder-consistency rule.
[[nodiscard]] AlVal xae_pat_or_vars(auto pat, auto genv, auto acc) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return acc;
  } else if (al_is_sym(pat)) {
    if (al_eq(pat, al_sym("_")) || al_eq(pat, nullptr) || al_eq(pat, true)) {
      return acc;
    } else {
      const auto st = xae_dvar_lookup(pat, xae_genv_structs(genv));
      if (!al_is_null(st)) {
        return acc;
      } else {
        return al_put(acc, pat, true);
      }
    }
  } else if ((!al_is_pair(pat)) || (!al_is_sym(al_head(pat)))) {
    return acc;
  } else if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return acc;
  } else if (al_truthy(xae_t18_rec_pat_p(pat))) {
    return xae_t18_pat_or_vars_rec(pat, genv, acc);
  } else if (al_truthy(xae_t18_ty_pat_p(pat))) {
    if (al_is_pair(al_tail(pat))) {
      return xae_pat_or_vars(al_head(al_tail(pat)), genv, acc);
    } else {
      return acc;
    }
  } else if (al_eq(al_head(pat), al_sym("or"))) {
    if (al_is_pair(al_tail(pat))) {
      return xae_pat_or_vars(al_head(al_tail(pat)), genv, acc);
    } else {
      return acc;
    }
  } else {
    return xae_pat_or_vars_list(al_tail(pat), genv, acc);
  }
}

/// Folds xae-pat-or-vars over the sub-patterns of a compound pattern.
[[nodiscard]] AlVal xae_pat_or_vars_list(auto pats, auto genv, auto acc) {
  if (al_is_pair(pats)) {
    return xae_pat_or_vars_list(al_tail(pats), genv, xae_pat_or_vars(al_head(pats), genv, acc));
  } else {
    return acc;
  }
}

/// Tests whether every key of a variable list is present in a variable map.
[[nodiscard]] AlVal xae_var_keys_in_p(auto ks, auto m) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_has(m, al_head(ks))) {
    return xae_var_keys_in_p(al_tail(ks), m);
  } else {
    return nullptr;
  }
}

/// Rejects an or-pattern alternative whose bound variables differ from the first alternative's.
[[nodiscard]] AlVal xae_pat_check_or_alts(auto alts, auto genv, auto ref) {
  if (al_is_null(alts)) {
    return true;
  } else {
    const auto vs = xae_pat_or_vars(al_head(alts), genv, AlMap{});
    if ((al_len(vs) == al_len(ref)) && al_truthy(xae_var_keys_in_p(al_map_keys(vs), ref))) {
      return xae_pat_check_or_alts(al_tail(alts), genv, ref);
    } else {
      return xae_raise("Match error: or-pattern alternatives must bind identical variables");
    }
  }
}

/// Validates every or-pattern nested anywhere in a match pattern (non-empty proper list, identical binders),
/// raising the compiler's diagnostics.
[[nodiscard]] AlVal xae_pat_check_ors(auto pat, auto genv) {
  if ((!al_is_pair(pat)) || (!al_is_sym(al_head(pat)))) {
    return true;
  } else if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return true;
  } else if (al_truthy(xae_t18_ty_pat_p(pat))) {
    if (al_is_pair(al_tail(pat))) {
      return xae_pat_check_ors(al_head(al_tail(pat)), genv);
    } else {
      return true;
    }
  } else if (al_truthy(xae_t18_rec_pat_p(pat))) {
    return xae_pat_check_ors_list(
      al_tail(xae_t18_rec_extract_items(al_tail(pat), nullptr, nullptr)),
      genv
    );
  } else {
    if (al_eq(al_head(pat), al_sym("or"))) {
      if (al_is_null(al_tail(pat)) ||
        (xae_proper_list_len_loop(al_tail(pat), int64_t{0}) < int64_t{0})) {
        (void)(xae_raise("Match error: invalid or-pattern"));
      } else {
        (void)(xae_pat_check_or_alts(
          al_tail(al_tail(pat)),
          genv,
          xae_pat_or_vars(al_head(al_tail(pat)), genv, AlMap{})
        ));
      }
    } else {
      (void)(true);
    }
    return xae_pat_check_ors_list(al_tail(pat), genv);
  }
}

/// Applies xae-pat-check-ors to each sub-pattern of a compound pattern.
[[nodiscard]] AlVal xae_pat_check_ors_list(auto pats, auto genv) {
  if (al_is_pair(pats)) {
    (void)(xae_pat_check_ors(al_head(pats), genv));
    return xae_pat_check_ors_list(al_tail(pats), genv);
  } else {
    return true;
  }
}

/// Parses a match clause into #(pat has-guard guard-expr body-forms), validating optional :when guards.
[[nodiscard]] AlVal xae_split_match_clause(auto cl) {
  if ((!al_is_pair(cl)) || (xae_proper_list_len_loop(cl, int64_t{0}) < int64_t{0})) {
    return xae_raise("Match error: invalid match clause");
  } else {
    const auto pat = al_head(cl);
    const auto crest = al_tail(cl);
    if (al_is_pair(crest) &&
      al_is_sym(al_head(crest)) &&
      al_equal(al_string_downcase(al_str(al_head(crest))), ":when")) {
      if (!al_is_pair(al_tail(crest))) {
        return xae_raise("Match error: :when expects guard expression");
      } else if (!al_is_pair(al_tail(al_tail(crest)))) {
        return xae_raise("Match error: missing body after :when guard");
      } else {
        return std::vector<AlVal>{pat, true, al_head(al_tail(crest)), al_tail(al_tail(crest))};
      }
    } else {
      return std::vector<AlVal>{pat, nullptr, true, crest};
    }
  }
}

/// Validates all match arms up front for syntax, duplicate binders, T18 patterns, and unreachable arms after ADT wildcards.
[[nodiscard]] AlVal xae_validate_match_clauses(auto cls, auto genv, auto is_adt, auto tpset) {
  if (al_is_null(cls)) {
    return true;
  } else if (!al_is_pair(cls)) {
    return xae_raise("Malformed match clauses");
  } else {
    const auto sc = xae_split_match_clause(al_head(cls));
    const auto pat = al_at_c<0>(sc);
    const auto npat = xae_norm_top_pat(pat, al_eq(is_adt, true));
    (void)(xae_pat_check_dups(npat, genv, AlMap{}));
    (void)(xae_pat_check_ors(npat, genv));
    (void)(xae_t18_validate_pat_rt(npat, xae_genv_structs(genv), tpset, nullptr));
    if (al_eq(is_adt, true) &&
      (!al_truthy(al_at_c<1>(sc))) &&
      al_eq(npat, al_sym("_")) &&
      al_is_pair(al_tail(cls))) {
      return xae_raise("Match error: unreachable arm after wildcard");
    } else {
      return xae_validate_match_clauses(al_tail(cls), genv, is_adt, tpset);
    }
  }
}

/// Evaluates match arms in order with explicit unboxed depth `d`, preserving tail-call optimization for arm bodies.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_match_clauses_d(auto scrut, auto cls, auto lenv, auto genv, auto is_adt, int64_t d) {
  if (al_is_null(cls)) {
    if (al_truthy(is_adt)) {
      return xae_raise_nonl("Match failure");
    } else {
      return std::make_tuple(nullptr, genv);
    }
  } else if (!al_is_pair(cls)) {
    return xae_raise("Malformed match clauses");
  } else {
    const auto sc = xae_split_match_clause(al_head(cls));
    const auto pat = al_at_c<0>(sc);
    const auto hasg = al_at_c<1>(sc);
    const auto guard = al_at_c<2>(sc);
    const auto body = al_at_c<3>(sc);
    const auto res = xae_match_pat(xae_norm_top_pat(pat, al_eq(is_adt, true)), scrut, lenv, genv);
    if (al_is_null(res)) {
      return xae_eval_match_clauses_d(scrut, al_tail(cls), lenv, genv, is_adt, d);
    } else {
      const auto [alenv, ng0] = xae_t18_finish_arm_d(al_tail(res), lenv, genv, d);
      const auto mg = al_if(((xae_genv_hot_redef(ng0) == int64_t{0}) && al_truthy(xae_lenv_has_hot_bi_p(alenv, lenv))), [&]() { return al_put(ng0, int64_t{16}, int64_t{1}); }, [&]() { return ng0; });
      if (!al_truthy(hasg)) {
        if (al_is_null(body)) {
          return std::make_tuple(nullptr, mg);
        } else {
          return xae_eval_seq_d(body, alenv, mg, d);
        }
      } else {
        const auto [gv, ng] = xae_eval_nt_d(guard, alenv, mg, d);
        if (al_truthy(gv)) {
          if (al_is_null(body)) {
            return std::make_tuple(nullptr, ng);
          } else {
            return xae_eval_seq_d(body, alenv, ng, d);
          }
        } else {
          return xae_eval_match_clauses_d(scrut, al_tail(cls), lenv, ng, is_adt, d);
        }
      }
    }
  }
}

/// Recognizes built-in Alien type names and reserved keywords that cannot be used as generic type parameters.
[[nodiscard]] AlVal xae_known_type_sym_p(auto sym) {
  if (!al_is_sym(sym)) {
    return nullptr;
  } else {
    const auto s = al_string_downcase(al_str(sym));
    return (al_equal(s, "i64") ||
      al_equal(s, "int") ||
      al_equal(s, "fixnum") ||
      al_equal(s, "num") ||
      al_equal(s, "number") ||
      al_equal(s, "f64") ||
      al_equal(s, "float") ||
      al_equal(s, "bool") ||
      al_equal(s, "boolean") ||
      al_equal(s, "str") ||
      al_equal(s, "string") ||
      al_equal(s, "sym") ||
      al_equal(s, "symbol") ||
      al_equal(s, "slice") ||
      al_equal(s, "strbuf") ||
      al_equal(s, "f64-vec") ||
      al_equal(s, "i64-vec") ||
      al_equal(s, "f32-vec") ||
      al_equal(s, "i32-vec") ||
      al_equal(s, "u8-vec") ||
      al_equal(s, "vec") ||
      al_equal(s, "vector") ||
      al_equal(s, "pvec") ||
      al_equal(s, "map") ||
      al_equal(s, "record") ||
      al_equal(s, "pid") ||
      al_equal(s, "any") ||
      al_equal(s, "t") ||
      al_equal(s, "nil") ||
      al_equal(s, "_") ||
      al_equal(s, "list") ||
      al_equal(s, "pair") ||
      al_equal(s, "fn") ||
      al_equal(s, "function") ||
      al_equal(s, "values") ||
      al_equal(s, "future") ||
      al_equal(s, "tuple") ||
      al_equal(s, "?") ||
      al_equal(s, "struct") ||
      al_equal(s, "dyn") ||
      al_equal(s, "data") ||
      al_equal(s, "type") ||
      al_equal(s, "module") ||
      al_equal(s, "import"));
  }
}

/// Recognizes built-in atomic type names valid bare in type positions (excluding declaration keywords and non-atomic ctors).
[[nodiscard]] AlVal xae_atomic_type_sym_p(auto sym) {
  if (!al_is_sym(sym)) {
    return nullptr;
  } else {
    const auto s = al_string_downcase(al_str(sym));
    return (al_equal(s, "i64") ||
      al_equal(s, "int") ||
      al_equal(s, "fixnum") ||
      al_equal(s, "num") ||
      al_equal(s, "number") ||
      al_equal(s, "f64") ||
      al_equal(s, "float") ||
      al_equal(s, "bool") ||
      al_equal(s, "boolean") ||
      al_equal(s, "str") ||
      al_equal(s, "string") ||
      al_equal(s, "sym") ||
      al_equal(s, "symbol") ||
      al_equal(s, "slice") ||
      al_equal(s, "f64-vec") ||
      al_equal(s, "i64-vec") ||
      al_equal(s, "f32-vec") ||
      al_equal(s, "i32-vec") ||
      al_equal(s, "u8-vec") ||
      al_equal(s, "vec") ||
      al_equal(s, "vector") ||
      al_equal(s, "pvec") ||
      al_equal(s, "map") ||
      al_equal(s, "pid") ||
      al_equal(s, "any") ||
      al_equal(s, "t") ||
      al_equal(s, "nil") ||
      al_equal(s, "_") ||
      al_equal(s, "list") ||
      al_equal(s, "pair") ||
      al_equal(s, "fn") ||
      al_equal(s, "function") ||
      al_equal(s, "future") ||
      al_equal(s, "strbuf"));
  }
}

/// Built-in type names a user declaration (a trait, a trait constraint or a `(type ...)` alias) may not take.
/// `num` / `number` became builtin types in Wave-T11, but the compiler deliberately keeps them out of its reserved
/// list (`xa-numeric-type-name-p`), so any declaration may shadow them and a pre-existing `(trait (Num a) ...)` or
/// `(type num i64)` keeps working in `alien-eval` exactly as it does natively.
[[nodiscard]] bool xae_user_type_name_clash_p(auto sym) {
  return (al_truthy(xae_known_type_sym_p(sym)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(sym));
      return (!(al_equal(s, "num") || al_equal(s, "number")));
    }()));
}

/// Lists the container base types eligible for ! uniqueness/FBIP annotations.
[[nodiscard]] AlVal xae_type_fbip_base_p(auto s) {
  return (al_equal(s, "vec") ||
    al_equal(s, "map") ||
    al_equal(s, "record") ||
    al_equal(s, "strbuf") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec"));
}

/// Tests whether a symbol starts with '!' (used for capability and uniqueness type annotations).
[[nodiscard]] AlVal xae_sym_bang_p(auto x) {
  return al_and(
    al_is_sym(x),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto s = al_str(x);
        return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{33}));
      }();
    }
  );
}

/// Checks whether a surface type expression carries a top-level !-prefixed uniqueness annotation.
[[nodiscard]] bool xae_type_has_top_bang_p(auto texpr) {
  return (al_truthy(xae_sym_bang_p(texpr)) ||
    (al_is_pair(texpr) && al_truthy(xae_sym_bang_p(al_head(texpr)))));
}

/// Checks whether a symbol has the syntactic shape of a single !cap/!e/!pure effect atom (length >= 2).
[[nodiscard]] bool xae_fn_eff_sym_shape_p(auto x) {
  return (al_is_sym(x) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_str(x);
      return ((al_len(s) >= int64_t{2}) && (al_at_c<0>(s) == int64_t{33}));
    }()));
}

/// Checks whether a non-empty list is a proper list of !-prefixed effect symbols.
[[nodiscard]] bool xae_fn_eff_list_shape_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && xae_fn_eff_sym_shape_p(al_head(xs))) {
    return xae_fn_eff_list_shape_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Checks whether an optional third argument to (fn (A ...) R eff) has valid effect clause syntax.
[[nodiscard]] bool xae_fn_eff_shape_p(auto eff) {
  if (al_is_null(eff)) {
    return true;
  } else if (xae_fn_eff_sym_shape_p(eff)) {
    return true;
  } else if (al_is_pair(eff)) {
    return xae_fn_eff_list_shape_p(eff);
  } else {
    return false;
  }
}

/// Raises a Type error when a (fn (A ...) R eff) effect clause fails basic syntactic shape validation.
[[nodiscard]] AlVal xae_validate_fn_eff_shape(auto eff) {
  if (xae_fn_eff_shape_p(eff)) {
    return true;
  } else {
    return xae_raise(al_cat("Type error: invalid fn effect specifier ", xae_format_sexp(eff)));
  }
}

/// Validates every effect symbol inside a (fn (A ...) R (!cap1 !e ...)) effect list against builtin caps and effset.
[[nodiscard]] AlVal xae_validate_fn_eff_list(auto xs, auto effset) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return xae_raise("Type error: invalid fn effect list");
  } else {
    const auto c = al_head(xs);
    if (!xae_fn_eff_sym_shape_p(c)) {
      return xae_raise(al_cat("Type error: invalid fn effect specifier ", xae_format_sexp(c)));
    } else {
      const auto low = al_string_downcase(al_str(c));
      const auto base = al_sub(low, int64_t{1}, al_len(low));
      if (al_truthy(xae_cap_name_valid_p(base)) || al_has(effset, low)) {
        return xae_validate_fn_eff_list(al_tail(xs), effset);
      } else {
        return xae_raise(al_cat("Type error: unknown effect ", low));
      }
    }
  }
}

/// Validates a (fn (A ...) R eff) effect clause: (), !pure, a single !cap/declared !e, or a proper list of !cap/declared !e.
[[nodiscard]] AlVal xae_validate_fn_eff(auto eff, auto effset) {
  if (al_is_null(eff)) {
    return true;
  } else if (al_is_sym(eff)) {
    if (!xae_fn_eff_sym_shape_p(eff)) {
      return xae_raise(al_cat("Type error: invalid fn effect specifier ", xae_format_sexp(eff)));
    } else {
      const auto low = al_string_downcase(al_str(eff));
      const auto base = al_sub(low, int64_t{1}, al_len(low));
      if (al_equal(base, "pure") || al_truthy(xae_cap_name_valid_p(base)) || al_has(effset, low)) {
        return true;
      } else {
        return xae_raise(al_cat("Type error: unknown effect ", low));
      }
    }
  } else if (al_is_pair(eff)) {
    return xae_validate_fn_eff_list(eff, effset);
  } else {
    return xae_raise(al_cat("Type error: invalid fn effect specifier ", xae_format_sexp(eff)));
  }
}

/// Validates a !-prefixed uniqueness type annotation and returns its lowercase base container name.
[[nodiscard]] AlVal xae_check_bang_type(auto typ) {
  const auto s = al_if(al_is_str(typ), [&]() { return typ; }, [&]() { return al_str(typ); });
  const auto base = al_if((al_len(s) > int64_t{1}), [&]() { return al_string_downcase(al_sub(s, int64_t{1}, al_len(s))); }, [&]() { return ""; });
  if (al_truthy(xae_type_fbip_base_p(base))) {
    return base;
  } else {
    return xae_raise("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec");
  }
}

/// Validates every type expression element in a proper type argument list with the given allow-bang policy (disallowing (values ...)).
[[nodiscard]] AlVal xae_validate_type_expr_list(auto xs, auto allow_bang) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    (void)(xae_validate_type_expr_bangs_in(al_head(xs), allow_bang, nullptr));
    return xae_validate_type_expr_list(al_tail(xs), allow_bang);
  } else {
    return xae_raise("Type error: malformed type argument list");
  }
}

/// Validates !-uniqueness annotations (disallowing nested !), return-only (values ...), container arities, and non-type/reserved/wildcard args.
[[nodiscard]] AlVal xae_validate_type_expr_bangs_in(auto texpr, auto allow_bang, auto allow_val) {
  if (al_is_null(texpr)) {
    if (al_eq(allow_bang, true)) {
      return true;
    } else {
      return xae_raise("Type error: invalid type argument nil");
    }
  } else if (al_is_sym(texpr)) {
    const auto s = al_string_downcase(al_str(texpr));
    if (al_truthy(xae_sym_bang_p(texpr))) {
      if (al_eq(allow_bang, true)) {
        (void)(xae_check_bang_type(texpr));
        return true;
      } else {
        return xae_raise("Type error: uniqueness annotation ! is only allowed at top level");
      }
    } else if (al_equal(s, "?") || al_equal(s, "tuple") || al_equal(s, "dyn")) {
      return xae_raise(al_cat("Type error: invalid type expression ", s));
    } else if (!(al_eq(allow_bang, true))) {
      if (al_equal(s, "values") ||
        al_equal(s, "struct") ||
        al_equal(s, "data") ||
        al_equal(s, "type") ||
        al_equal(s, "module") ||
        al_equal(s, "import") ||
        al_equal(s, "_") ||
        al_equal(s, "nil") ||
        al_equal(s, "t")) {
        return xae_raise(al_cat("Type error: invalid type argument ", s));
      } else {
        return true;
      }
    } else {
      return true;
    }
  } else if (al_is_pair(texpr)) {
    if (al_is_sym(al_head(texpr)) &&
      (!al_is_null(al_head(texpr))) &&
      (xae_proper_list_len_loop(texpr, int64_t{0}) >= int64_t{0})) {
      const auto hd = al_head(texpr);
      const auto args = al_tail(texpr);
      const auto isb = xae_sym_bang_p(hd);
      const auto s = al_if(al_truthy(isb), [&]() { return xae_check_bang_type(hd); }, [&]() { return al_string_downcase(al_str(hd)); });
      const auto n = xae_proper_list_len_loop(args, int64_t{0});
      if (al_truthy(xae_t12_quote_type_p(texpr))) {
        (void)(xae_t12_chk_singleton(texpr));
        return true;
      } else if (al_truthy(xae_t12_refine_shape_p(texpr))) {
        return xae_validate_type_expr_bangs_in(al_head(texpr), nullptr, nullptr);
      } else if (al_truthy(isb) && (!(al_eq(allow_bang, true)))) {
        return xae_raise("Type error: uniqueness annotation ! is only allowed at top level");
      } else if (al_truthy(isb) && al_equal(s, "vec")) {
        if (n == int64_t{1}) {
          return xae_validate_type_expr_list(args, nullptr);
        } else if (xae_vec_len_form_p(args, n, "!vec")) {
          return xae_validate_type_expr_bangs_in(al_head(args), nullptr, nullptr);
        } else {
          return xae_raise("Type error: !vec expects 1 type argument");
        }
      } else if (al_truthy(isb) && al_equal(s, "map")) {
        if (!(n == int64_t{2})) {
          return xae_raise("Type error: !map expects 2 type arguments");
        } else {
          return xae_validate_type_expr_list(args, nullptr);
        }
      } else if (al_truthy(isb) && xae_typed_vec_head_p(s)) {
        if (xae_typed_vec_len_form_p(args, n, al_cat("!", s))) {
          return true;
        } else {
          return xae_raise(al_cat("Type error: uniqueness annotation !", s, " cannot be parameterized"));
        }
      } else if (al_truthy(isb)) {
        return xae_raise(al_cat("Type error: uniqueness annotation !", s, " cannot be parameterized"));
      } else if (al_equal(s, "vec")) {
        if (n == int64_t{1}) {
          return xae_validate_type_expr_list(args, nullptr);
        } else if (xae_vec_len_form_p(args, n, "vec")) {
          return xae_validate_type_expr_bangs_in(al_head(args), nullptr, nullptr);
        } else {
          return xae_raise("Type error: vec expects 1 type argument");
        }
      } else if (xae_typed_vec_head_p(s)) {
        if (xae_typed_vec_len_form_p(args, n, s)) {
          return true;
        } else {
          return xae_raise(al_cat("Type error: type ", s, " expects 0 type arguments, got ", al_str(n)));
        }
      } else if (al_equal(s, "list") || al_equal(s, "pvec") || al_equal(s, "?") || al_equal(s, "future")) {
        if (!(n == int64_t{1})) {
          return xae_raise(al_cat("Type error: ", s, " expects 1 type argument"));
        } else {
          return xae_validate_type_expr_list(args, nullptr);
        }
      } else if (al_equal(s, "map") || al_equal(s, "pair")) {
        if (!(n == int64_t{2})) {
          return xae_raise(al_cat("Type error: ", s, " expects 2 type arguments"));
        } else {
          return xae_validate_type_expr_list(args, nullptr);
        }
      } else if (al_equal(s, "pid")) {
        if (!(n == int64_t{1})) {
          return xae_raise("Type error: pid expects 1 type argument");
        } else {
          return xae_validate_type_expr_list(args, nullptr);
        }
      } else if (al_equal(s, "or")) {
        if (n < int64_t{2}) {
          return xae_raise("Type error: or expects at least 2 type arguments");
        } else if (!al_truthy(xae_union_has_nonnil_p(args))) {
          return xae_raise("Type error: union type or cannot contain only nil");
        } else {
          return xae_validate_union_members_shape(args);
        }
      } else if (al_equal(s, "values")) {
        if (!al_truthy(allow_val)) {
          return xae_raise(al_cat("Type error: (values ...) is only allowed as a return type, got ", xae_format_sexp(texpr)));
        } else if (n < int64_t{1}) {
          return xae_raise("Type error: values expects at least 1 type argument");
        } else {
          return xae_validate_type_expr_list(args, nullptr);
        }
      } else if (al_equal(s, "tuple")) {
        if (n < int64_t{1}) {
          return xae_raise("Type error: tuple expects at least 1 type argument");
        } else {
          return xae_validate_type_expr_list(args, nullptr);
        }
      } else if (al_equal(s, "struct")) {
        if ((!(n == int64_t{1})) || (!al_is_sym(al_head(args))) || al_is_null(al_head(args))) {
          return xae_raise("Type error: invalid struct type specifier");
        } else {
          return true;
        }
      } else if (al_equal(s, "dyn")) {
        return xae_t18b_validate_dyn_bangs(texpr, args);
      } else if (al_equal(s, "fn") || al_equal(s, "function")) {
        if (((!(n == int64_t{2})) && (!(n == int64_t{3}))) ||
          (xae_proper_list_len_loop(al_head(args), int64_t{0}) < int64_t{0})) {
          return xae_raise(al_cat("Type error: invalid ", s, " type specifier"));
        } else {
          (void)(xae_validate_type_expr_list(al_head(args), nullptr));
          (void)(xae_validate_type_expr_bangs_in(al_head(al_tail(args)), nullptr, true));
          if (n == int64_t{3}) {
            return xae_validate_fn_eff_shape(al_nth(int64_t{2}, args));
          } else {
            return true;
          }
        }
      } else {
        return xae_validate_targ_list_shape(args);
      }
    } else {
      return xae_raise(al_cat("Type error: invalid type expression ", xae_format_sexp(texpr)));
    }
  } else {
    if (al_eq(allow_bang, true)) {
      return xae_raise(al_cat("Type error: invalid type expression ", xae_format_sexp(texpr)));
    } else {
      return xae_raise(al_cat("Type error: invalid type argument ", xae_format_sexp(texpr)));
    }
  }
}

/// Top-level entry validating !-uniqueness annotations, non-return (values ...) bans, and container type arguments.
[[nodiscard]] AlVal xae_validate_type_expr_bangs(auto texpr) {
  return xae_validate_type_expr_bangs_in(texpr, true, nullptr);
}

/// Recognizes built-in parameterized type constructors (vec, pvec, list, map, pair, values, fn, function, struct, ?, tuple, future, pid, or).
[[nodiscard]] AlVal xae_builtin_type_ctor_p(auto s) {
  return (al_equal(s, "vec") ||
    al_equal(s, "pvec") ||
    al_equal(s, "list") ||
    al_equal(s, "map") ||
    al_equal(s, "pair") ||
    al_equal(s, "values") ||
    al_equal(s, "fn") ||
    al_equal(s, "function") ||
    al_equal(s, "struct") ||
    al_equal(s, "dyn") ||
    al_equal(s, "?") ||
    al_equal(s, "tuple") ||
    al_equal(s, "future") ||
    al_equal(s, "pid") ||
    al_equal(s, "or"));
}

/// Largest element count a length-indexed vector type may declare, matching the compiler's static bound.
[[nodiscard]] int64_t xae_vec_len_max() {
  return int64_t{1048576};
}

/// Classifies a length-index argument of (vec T N) / (f64-vec N): t for a usable index (an in-range integer or a
/// Wave-T12 length variable), nil when the argument is not an index at all (so the caller reports its own arity
/// error), and a range error for an out-of-bounds integer.
[[nodiscard]] bool xae_vec_len_index_p(auto x, std::string disp) {
  if (al_truthy(xae_t21_f64_lit_p(x))) {
    return false;
  } else if (al_is_pair(x)) {
    (void)(xae_t21_parse_data(x, nullptr));
    return true;
  } else if (al_truthy(xae_t12_len_sym_p(x))) {
    return true;
  } else if ((!al_is_int(x)) || al_is_f64(x)) {
    return false;
  } else if ((x >= int64_t{0}) && (x <= xae_vec_len_max())) {
    return true;
  } else {
    return al_truthy(xae_raise(al_cat("Type error: ", disp, " length index ", al_str(x), " is out of range 0..", al_str(xae_vec_len_max()))));
  }
}

/// Non-raising length-index predicate used by the shape-only type recognizers that must never abort a disambiguation.
[[nodiscard]] bool xae_vec_len_ok_p(auto x) {
  return (al_truthy(xae_t12_len_sym_p(x)) ||
    al_truthy(xae_t21_len_shape_p(x)) ||
    (al_is_int(x) && (!al_is_f64(x)) && (x >= int64_t{0}) && (x <= xae_vec_len_max())));
}

/// Recognizes the five unboxed typed-array heads that accept a length index, e.g. (f64-vec 4).
[[nodiscard]] bool xae_typed_vec_head_p(std::string s) {
  return (al_equal(s, "f64-vec") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec"));
}

/// Runtime descriptor prefix of a length-indexed typed array, keyed by its unbanged head name.
[[nodiscard]] std::string xae_typed_vec_pfx(std::string s) {
  if (al_equal(s, "f64-vec")) {
    return "f64vn:";
  } else if (al_equal(s, "i64-vec")) {
    return "i64vn:";
  } else if (al_equal(s, "f32-vec")) {
    return "f32vn:";
  } else if (al_equal(s, "i32-vec")) {
    return "i32vn:";
  } else {
    return "u8vn:";
  }
}

/// True for a (vec T N) / (!vec T N) argument list, raising on an out-of-range integer index.
[[nodiscard]] bool xae_vec_len_form_p(auto args, int64_t n, std::string disp) {
  return ((n == int64_t{2}) && xae_vec_len_index_p(al_head(al_tail(args)), disp));
}

/// True for a (f64-vec N) .. (u8-vec N) argument list, raising on an out-of-range integer index.
[[nodiscard]] bool xae_typed_vec_len_form_p(auto args, int64_t n, std::string disp) {
  return ((n == int64_t{1}) && xae_vec_len_index_p(al_head(args), disp));
}

/// Recognizes a single !-prefixed symbol that names an effect rather than a uniqueness annotation, so it can be told
/// apart from `!vec`/`!map` container sigils wherever an effect argument is legal.
[[nodiscard]] bool xae_eff_sym_shape_p(auto x) {
  return (al_truthy(xae_sym_bang_p(x)) &&
    al_truthy([&]() -> AlVal {
      const auto base = xae_unbang_type_str(x);
      return ((al_len(base) > int64_t{0}) && (!al_truthy(xae_type_fbip_base_p(base))));
    }()));
}

/// True when every element of a proper list `xs` is a non-`!pure` effect symbol (shape of `(!io !actors)`).
[[nodiscard]] bool xae_eff_list_elems_shape_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    const auto h = al_head(xs);
    return (xae_eff_sym_shape_p(h) &&
      (!(al_equal(xae_unbang_type_str(h), "pure"))) &&
      xae_eff_list_elems_shape_p(al_tail(xs)));
  } else {
    return false;
  }
}

/// Recognizes an effect type argument shape: a single `!`-effect symbol or a non-empty list `(!io !actors)`.
[[nodiscard]] bool xae_eff_arg_shape_p(auto x) {
  return (xae_eff_sym_shape_p(x) || (al_is_pair(x) && xae_eff_list_elems_shape_p(x)));
}

/// Validates every element of an effect-list type argument against concrete capabilities and enclosing effect params.
[[nodiscard]] bool xae_eff_list_type_arg_p(auto xs, auto effset) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    const auto low = al_string_downcase(al_str(al_head(xs)));
    const auto base = al_sub(low, int64_t{1}, al_len(low));
    return ((al_truthy(xae_cap_name_valid_p(base)) || al_has(effset, low)) &&
      xae_eff_list_type_arg_p(al_tail(xs), effset));
  } else {
    return false;
  }
}

/// True for a non-empty proper list of effect symbols such as `(!io !fs)` or `(!io !e)` (shape only).
[[nodiscard]] bool xae_eff_list_shape_p(auto x) {
  return (al_is_pair(x) && xae_eff_list_elems_shape_p(x));
}

/// True when a lowercased parameter string from a declaration header is an `!e` effect parameter.
[[nodiscard]] bool xae_tparam_is_eff_p(std::string s) {
  return ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33}));
}

/// Accepts an effect type argument (`(Router !io)`, `(Router !pure)`, `(Router !e)`, or `(Router (!io !fs))`):
/// a concrete capability, `!pure`, a declared effect parameter, or a non-empty list of capabilities/effect vars.
[[nodiscard]] bool xae_eff_type_arg_p(auto x, auto effset) {
  if (xae_eff_sym_shape_p(x)) {
    const auto low = al_string_downcase(al_str(x));
    const auto base = al_sub(low, int64_t{1}, al_len(low));
    return (al_equal(base, "pure") || al_truthy(xae_cap_name_valid_p(base)) || al_has(effset, low));
  } else if (al_is_pair(x) && xae_eff_list_elems_shape_p(x)) {
    return xae_eff_list_type_arg_p(x, effset);
  } else {
    return false;
  }
}

/// Validates one positional argument of a user-declared parameterized type against its formal parameter kind.
/// Effect slots of a type alias are checked lazily, as the compiler's alias expander does: an argument is validated
/// only where the expanded body uses it (an unused `(Phantom i64)` is accepted, while `(Handler i64)` fails once the
/// expansion substitutes `i64` into its `fn` effect clause). Effect slots of a nominal struct/data accept one effect
/// symbol or a non-empty effect list, and value slots reject every effect argument.
[[nodiscard]] AlVal xae_validate_targ_pos(auto x, auto fp, auto is_alias, std::string tname, auto smap, auto tpset, auto effset) {
  if (al_is_null(fp)) {
    if (xae_eff_arg_shape_p(x)) {
      if (xae_eff_type_arg_p(x, effset)) {
        return true;
      } else {
        return xae_raise(al_cat("Type error: unknown effect ", al_string_downcase(al_str(x))));
      }
    } else {
      return xae_validate_type_expr(x, smap, tpset, effset, true, nullptr);
    }
  } else if (xae_tparam_is_eff_p(al_narrow<std::string>(fp))) {
    if (al_truthy(is_alias)) {
      return true;
    } else if (al_is_null(x)) {
      return xae_raise("Type error: invalid type argument nil");
    } else if (xae_eff_arg_shape_p(x)) {
      if (xae_eff_type_arg_p(x, effset)) {
        return true;
      } else {
        return xae_raise(al_cat("Type error: unknown effect ", al_string_downcase(al_str(x))));
      }
    } else {
      return xae_raise(al_cat("Type error: type ", tname, " expects an effect argument for ", fp, ", got ", xae_format_sexp(x)));
    }
  } else {
    return xae_validate_type_expr(x, smap, tpset, effset, true, nullptr);
  }
}

/// Validates every positional argument of a user-declared parameterized type against its formal parameters.
[[nodiscard]] AlVal xae_validate_targ_list_pos(auto xs, auto dparams, auto is_alias, std::string tname, auto smap, auto tpset, auto effset) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    (void)(xae_validate_targ_pos(
      al_head(xs),
      al_if(al_is_pair(dparams), [&]() { return al_head(dparams); }, [&]() { return nullptr; }),
      is_alias,
      tname,
      smap,
      tpset,
      effset
    ));
    return xae_validate_targ_list_pos(
      al_tail(xs),
      al_if(al_is_pair(dparams), [&]() { return al_tail(dparams); }, [&]() { return nullptr; }),
      is_alias,
      tname,
      smap,
      tpset,
      effset
    );
  } else {
    return xae_raise("Type error: malformed type argument list");
  }
}

/// Shape-only mirror of xae-validate-targ-list-pos for the !-annotation pass, where no declaration table is known yet.
[[nodiscard]] AlVal xae_validate_targ_list_shape(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    if (al_is_null(al_head(xs)) ||
      xae_eff_arg_shape_p(al_head(xs)) ||
      xae_eff_list_shape_p(al_head(xs))) {
      (void)(true);
    } else {
      (void)(xae_validate_type_expr_bangs_in(al_head(xs), nullptr, nullptr));
    }
    return xae_validate_targ_list_shape(al_tail(xs));
  } else {
    return xae_raise("Type error: malformed type argument list");
  }
}

/// Validates and lowercases generic type parameters and !-prefixed effect parameters for struct/data/type headers,
/// rejecting reserved names, slashes, concrete capability binders, and duplicates.
[[nodiscard]] AlVal xae_parse_tparams_loop(auto ps, auto nstr, auto seen, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    if (!al_is_sym(p)) {
      return xae_raise(al_cat("Type error: invalid type parameter ", al_str(p), " in ", nstr));
    } else {
      const auto raw = al_str(p);
      const auto low = al_string_downcase(raw);
      if (al_truthy(xae_t15_kw_sym_p(low))) {
        return xae_raise(al_cat("Type error: keyword ", low, " is not a type parameter"));
      } else if ((al_len(raw) == int64_t{0}) || (al_string_find(raw, "/", int64_t{0}) >= int64_t{0})) {
        return xae_raise(al_cat("Type error: invalid type parameter ", raw, " in ", nstr));
      } else if (al_at_c<0>(raw) == int64_t{33}) {
        const auto base = al_if((al_len(low) > int64_t{1}), [&]() { return al_sub(low, int64_t{1}, al_len(low)); }, [&]() { return ""; });
        if ((al_len(base) == int64_t{0}) ||
          al_equal(base, "pure") ||
          al_equal(base, "unique") ||
          al_truthy(xae_cap_name_valid_p(base)) ||
          al_truthy(xae_type_fbip_base_p(base))) {
          return xae_raise(al_cat("Type error: invalid effect parameter ", raw, " in ", nstr));
        } else if (al_has(seen, low)) {
          return xae_raise(al_cat("Type error: duplicate effect parameter ", low, " in ", nstr));
        } else {
          return xae_parse_tparams_loop(al_tail(ps), nstr, al_put(seen, low, true), al_cons(low, acc));
        }
      } else if (al_truthy(xae_known_type_sym_p(p))) {
        return xae_raise(al_cat("Type error: invalid type parameter ", raw, " in ", nstr));
      } else if (al_has(seen, low)) {
        return xae_raise(al_cat("Type error: duplicate type parameter ", low, " in ", nstr));
      } else {
        return xae_parse_tparams_loop(al_tail(ps), nstr, al_put(seen, low, true), al_cons(low, acc));
      }
    }
  }
}

/// Validates the trait names of one `(tp Trait ...)` constrained type parameter, rejecting non-symbols,
/// reserved type names, and repeats.
[[nodiscard]] AlVal xae_parse_tcon_traits(auto ts, std::string nstr, std::string low, auto seen, auto acc) {
  if (al_is_null(ts)) {
    return al_reverse(acc);
  } else {
    const auto tr = al_head(ts);
    if ((!al_is_sym(tr)) ||
      al_is_null(tr) ||
      al_eq(tr, true) ||
      al_truthy(xae_sym_bang_p(tr)) ||
      xae_user_type_name_clash_p(tr)) {
      return xae_raise(al_cat("Type error: invalid trait constraint on type parameter ", low, " in ", nstr));
    } else {
      const auto tlow = al_string_downcase(al_str(tr));
      if (al_has(seen, tlow)) {
        return xae_raise(al_cat("Type error: duplicate trait constraint ", tlow, " on type parameter ", low, " in ", nstr));
      } else {
        return xae_parse_tcon_traits(
          al_tail(ts),
          nstr,
          low,
          al_put(seen, tlow, true),
          al_cons(tlow, acc)
        );
      }
    }
  }
}

/// Parses one `(tp Trait ...)` constrained generic type-parameter entry of a def header into (values tp traits).
[[nodiscard]] std::tuple<AlVal, AlVal> xae_parse_tcon_entry(auto p, std::string nstr, auto seen) {
  if ((xae_proper_list_len_loop(p, int64_t{0}) < int64_t{2}) ||
    (!al_is_sym(al_head(p))) ||
    al_is_null(al_head(p))) {
    return xae_raise(al_cat("Type error: malformed trait constraint in ", nstr));
  } else {
    const auto raw = al_str(al_head(p));
    const auto low = al_string_downcase(raw);
    if ((al_len(raw) == int64_t{0}) ||
      (al_string_find(raw, "/", int64_t{0}) >= int64_t{0}) ||
      (al_at_c<0>(raw) == int64_t{33}) ||
      al_truthy(xae_known_type_sym_p(al_head(p)))) {
      return xae_raise(al_cat("Type error: invalid type parameter ", raw, " in ", nstr));
    } else if (al_has(seen, low)) {
      return xae_raise(al_cat("Type error: duplicate type parameter ", low, " in ", nstr));
    } else {
      return std::make_tuple(low, xae_parse_tcon_traits(al_tail(p), nstr, low, AlMap{}, nullptr));
    }
  }
}

/// Validates generic type parameters, `(a Trait ...)` trait constraints, `:where` constraints, and `!`-prefixed effect
/// parameters in a def/defun header, returning (values tparams eparams constraints where-constraints).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xae_parse_fn_tparams_loop(auto ps, auto nstr, auto seen, auto tpacc, auto epacc, auto cacc) {
  if (al_is_null(ps)) {
    return std::make_tuple(al_reverse(tpacc), al_reverse(epacc), al_reverse(cacc), nullptr);
  } else {
    const auto p = al_head(ps);
    if (al_is_pair(p)) {
      const auto [clow, ctraits] = xae_parse_tcon_entry(p, al_narrow<std::string>(nstr), seen);
      return xae_parse_fn_tparams_loop(
        al_tail(ps),
        nstr,
        al_put(seen, clow, true),
        al_cons(clow, tpacc),
        epacc,
        al_cons(al_cons(clow, ctraits), cacc)
      );
    } else if (!al_is_sym(p)) {
      return xae_raise(al_cat("Type error: invalid type parameter ", al_str(p), " in ", nstr));
    } else {
      const auto raw = al_str(p);
      const auto low = al_string_downcase(raw);
      if (al_equal(low, ":where")) {
        const auto wc = xae_t15_parse_where_tail(al_tail(ps), nstr, seen);
        return std::make_tuple(al_reverse(tpacc), al_reverse(epacc), al_reverse(cacc), wc);
      } else if (al_truthy(xae_t15_kw_sym_p(low))) {
        return xae_raise(al_cat("Type error: keyword ", low, " is not a type parameter"));
      } else if ((al_len(raw) == int64_t{0}) || (al_string_find(raw, "/", int64_t{0}) >= int64_t{0})) {
        return xae_raise(al_cat("Type error: invalid type parameter ", raw, " in ", nstr));
      } else if (al_at_c<0>(raw) == int64_t{33}) {
        const auto base = al_if((al_len(low) > int64_t{1}), [&]() { return al_sub(low, int64_t{1}, al_len(low)); }, [&]() { return ""; });
        if ((al_len(base) == int64_t{0}) ||
          al_equal(base, "pure") ||
          al_equal(base, "unique") ||
          al_truthy(xae_cap_name_valid_p(base)) ||
          al_truthy(xae_type_fbip_base_p(base))) {
          return xae_raise(al_cat("Type error: invalid effect parameter ", raw, " in ", nstr));
        } else if (al_has(seen, low)) {
          return xae_raise(al_cat("Type error: duplicate effect parameter ", low, " in ", nstr));
        } else {
          return xae_parse_fn_tparams_loop(
            al_tail(ps),
            nstr,
            al_put(seen, low, true),
            tpacc,
            al_cons(low, epacc),
            cacc
          );
        }
      } else if (al_truthy(xae_known_type_sym_p(p))) {
        return xae_raise(al_cat("Type error: invalid type parameter ", raw, " in ", nstr));
      } else if (al_has(seen, low)) {
        return xae_raise(al_cat("Type error: duplicate type parameter ", low, " in ", nstr));
      } else {
        return xae_parse_fn_tparams_loop(
          al_tail(ps),
          nstr,
          al_put(seen, low, true),
          al_cons(low, tpacc),
          epacc,
          cacc
        );
      }
    }
  }
}

/// Parses a struct or data type header (bare name or generic (Name T ...)) into #(name arity tparams).
[[nodiscard]] AlVal xae_parse_type_hdr(auto hdr, auto errpfx) {
  if (al_is_sym(hdr) && (!al_is_null(hdr))) {
    const auto raw = al_str(hdr);
    [[maybe_unused]] const auto _chk = xae_t15_chk_decl_type_name(raw, errpfx);
    return std::vector<AlVal>{al_string_downcase(raw), int64_t{0}, nullptr};
  } else if (al_is_pair(hdr) &&
    (xae_proper_list_len_loop(hdr, int64_t{0}) >= int64_t{0}) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr)))) {
    const auto raw = al_str(al_head(hdr));
    [[maybe_unused]] const auto _chk = xae_t15_chk_decl_type_name(raw, errpfx);
    const auto nstr = al_string_downcase(raw);
    if (!al_is_pair(al_tail(hdr))) {
      return xae_raise(al_cat("Type error: generic ", nstr, " expects at least 1 type parameter"));
    } else {
      const auto tps = xae_parse_tparams_loop(al_tail(hdr), nstr, AlMap{}, nullptr);
      return std::vector<AlVal>{nstr, xae_proper_list_len_loop(tps, int64_t{0}), tps};
    }
  } else {
    return xae_raise(al_cat(errpfx, ": expected type name"));
  }
}

/// Extracts the function or type name symbol from a plain symbol or generic (Name T ...) header, or nil if invalid.
[[nodiscard]] AlVal xae_def_hdr_name(auto hdr) {
  if (al_is_sym(hdr) && (!al_is_null(hdr))) {
    return hdr;
  } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
    return al_head(hdr);
  } else {
    return nullptr;
  }
}

/// Parses a def/def-/defun/defun-local header (name or (name tp1 (tp2 Trait ...) ... !e ... [:where ...])) into
/// #(name-sym tparams tpset eparams effset constraints where-constraints).
[[nodiscard]] AlVal xae_parse_fn_hdr(auto hdr) {
  if (al_is_sym(hdr) && (!al_is_null(hdr))) {
    return std::vector<AlVal>{hdr, nullptr, AlMap{}, nullptr, AlMap{}, nullptr, nullptr};
  } else if (al_is_pair(hdr)) {
    if (xae_proper_list_len_loop(hdr, int64_t{0}) < int64_t{0}) {
      return xae_raise("Type error: malformed generic function header");
    } else if ((!al_is_sym(al_head(hdr))) || al_is_null(al_head(hdr))) {
      return xae_raise("Type error: invalid generic function header");
    } else if (!al_is_pair(al_tail(hdr))) {
      return xae_raise(al_cat("Type error: generic ", al_string_downcase(al_str(al_head(hdr))), " expects at least 1 type parameter"));
    } else {
      const auto nstr = al_string_downcase(al_str(al_head(hdr)));
      const auto [tps, eps, cns, wcons] = xae_parse_fn_tparams_loop(al_tail(hdr), nstr, AlMap{}, nullptr, nullptr, nullptr);
      const auto tpset = xae_tparam_set(tps, AlMap{});
      const auto cns2 = xae_t15_merge_unary_wcons(wcons, tpset, cns);
      return std::vector<AlVal>{
        al_head(hdr),
        tps,
        tpset,
        eps,
        xae_tparam_set(eps, AlMap{}),
        cns2,
        wcons,
      };
    }
  } else {
    return xae_raise("defun requires name, params, and body");
  }
}

