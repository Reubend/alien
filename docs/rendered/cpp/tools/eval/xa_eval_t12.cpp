// [Alien pure view (cpp) | 273 fns, 0 structs | 2 effectful]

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
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
}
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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xae_t12_raise_tapp(auto texpr, auto smap);
[[nodiscard]] AlVal xae_t12_push_elems(auto xs, auto stk);
[[nodiscard]] AlVal xae_t12_base_lvls(auto ps, auto bb, auto lacc, auto pacc);
[[nodiscard]] AlVal xae_t12_lvl_preds(auto ps, std::string b, auto to, auto acc);
[[nodiscard]] AlVal xae_t12_conj(auto ps);
[[nodiscard]] XaeLenv xae_t12_bind_ens_slots(auto vals, int64_t idx, XaeLenv env);
[[nodiscard]] AlVal xae_t12_unrefine(auto ty, auto smap);
[[nodiscard]] AlVal xae_t12_unrefine_list(auto xs, auto smap, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12_trait_params(auto ps, auto smap, auto tpset, auto pacc, auto racc);
[[nodiscard]] AlVal xae_t12_reqs_onto(auto ps, auto acc);
[[nodiscard]] AlVal xae_t12_trait_ret(auto ret, auto smap, auto tpset);
[[nodiscard]] bool xae_t12_ret_pred_form_p(auto p0, auto smap, auto tpset);
[[nodiscard]] AlVal xae_t12_union_nom(auto ms, auto noms);
[[nodiscard]] AlVal xae_t12_raw_param_tys(auto ps, auto acc);
[[nodiscard]] AlVal xae_t12_walk_letstar_bnds(auto bnds, auto body, auto env, auto noms, auto smap, auto fsigs);
[[nodiscard]] AlVal xae_t12_walk_bnd_inits(auto bnds, auto env, auto noms, auto smap, auto fsigs);
[[nodiscard]] AlVal xae_t12_bind_bnds(auto bnds, auto env, auto noms, auto smap);
[[nodiscard]] bool xae_t12_sc_match_p(auto e, bool pol, auto env);
[[nodiscard]] AlVal xae_t12_walk_narrow(auto e, bool pol, auto env, auto noms, auto smap, auto fsigs);
[[nodiscard]] AlVal xae_t12_walk_sc_env(auto args, bool pol, auto env, auto noms, auto smap, auto fsigs, bool need_env);
[[nodiscard]] AlVal xae_t12_walk(auto e, auto env, auto noms, auto smap, auto fsigs);
[[nodiscard]] AlVal xae_t12_add_nom(auto hdr, auto acc);
[[nodiscard]] AlVal xae_t12_qq_holes(auto stk, auto acc);
[[nodiscard]] AlVal xae_t12_qq_push_vec(auto v, int64_t i, int64_t d, auto stk);
[[nodiscard]] AlVal xae_t12_qq_push_elems(auto xs, int64_t d, auto stk);
[[nodiscard]] AlVal xae_t12_put_vars(auto vs, auto smap);
[[nodiscard]] AlVal xae_t12_ctr_elems(auto u, auto smap);
[[nodiscard]] bool xae_t12_len_idx_p(auto x);
[[nodiscard]] AlVal xae_t12_fv_push_leaves(auto ts, auto sc, auto smap, auto stk);
[[nodiscard]] AlVal xae_t12_rec_leaves(auto stk, auto acc);
[[nodiscard]] AlVal xae_t12_rec_types(auto items, auto stk);
[[nodiscard]] AlVal xae_t12_unwrap_opt(auto texpr);
[[nodiscard]] AlVal xae_t12_fv_push_param_refs(auto ps, auto sc, auto smap, auto stk);
[[nodiscard]] AlVal xae_t12_fv_lam_body(auto e);
[[nodiscard]] AlVal xae_t12_rec_self_hit(auto ts, auto rset, auto smap, auto tpset);
[[nodiscard]] AlVal xae_t12_type_forms(auto forms, auto acc);
[[nodiscard]] AlVal xae_t12_rec_alias_seed(auto tfs, auto acc);
[[nodiscard]] AlVal xae_t12_rec_alias_fix(auto tfs, auto set, int64_t n);
[[nodiscard]] AlVal xae_t12_rec_alias_step(auto tfs, auto set);
[[nodiscard]] bool xae_t12_ctr_reaches_p(auto stk, auto smap, auto seen, int64_t n);
[[nodiscard]] AlVal xae_t12_fv_chk_rec(auto ts, std::string ctx, auto smap, auto tpset);
[[nodiscard]] AlVal xae_t12_names_alias(auto e, auto rtab, std::string bnd);
[[nodiscard]] AlVal xae_t12_names_alias_loop(auto stk, auto rtab, std::string bnd);
[[nodiscard]] AlVal xae_t12_rec_alias_part(auto rawt, auto smap, auto tpset, auto to);
[[nodiscard]] AlVal xae_t12_ctr_alias_part(auto rawt, auto smap, auto tpset, auto to);
[[nodiscard]] AlVal xae_t12_ctr_alias_rhs(std::string nm, auto smap, int64_t n);
[[nodiscard]] AlVal xae_t12_ctr_full_parts(auto todo, auto smap, auto tpset, auto to, auto acc, auto seen, int64_t n);
[[nodiscard]] AlVal xae_t12_alias_parts(auto ts, auto smap, auto tpset, auto to, auto acc);
[[nodiscard]] bool xae_t12_opt_type_p(auto texpr);
[[nodiscard]] AlVal xae_t12_slot_specs(auto slots, int64_t idx, auto acc);
[[nodiscard]] AlVal xae_t12_hy_chk(auto ps, auto locals, auto smap, std::string ctx);
[[nodiscard]] AlVal xae_t12_hy_chk_binders(auto ps, auto locals, auto smap, auto tpset, std::string ctx);
[[nodiscard]] AlVal xae_t12_hdr_tps(auto ps, auto tps);
[[nodiscard]] AlVal xae_t12_tp_chk_loop(auto stk, auto smap, auto tps);
[[nodiscard]] bool xae_t12_fn_type_p(auto x);
[[nodiscard]] AlVal xae_t12_tp_push_elems(auto es, auto stk);
[[nodiscard]] AlVal xae_t12_rec_push(auto items, auto stk);
[[nodiscard]] AlVal xae_t12_tail(int64_t k, auto x);
[[nodiscard]] AlVal xae_t12_nth_or(int64_t k, auto x);
[[nodiscard]] AlVal xae_t12_sc_decl(auto f, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_chk_decl(auto f, std::string hs, auto env, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_decl(auto f, std::string hs, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_raw_leaves(auto ts, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push(auto x, std::string hs, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_inits(auto bs, auto env, auto stk);
[[nodiscard]] AlVal xae_t12_sc_push_seq(auto bs, auto env, auto body, auto stk);
[[nodiscard]] AlVal xae_t12_sc_push_bnd_specs(auto bs, auto env, bool seq, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_var_specs(auto vs, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_def(auto ps, auto rest, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_lam(auto ps, auto rest, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_skip_cap(auto xs, bool more);
[[nodiscard]] AlVal xae_t12_sc_push_ret(auto rawret, auto env, bool lam, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_slots(auto slots, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_spec(auto texpr, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_recal(auto todo, auto seen, auto env, auto stk, auto smap, int64_t n);
[[nodiscard]] AlVal xae_t12_sc_push_leaves(auto ts, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_specs(auto ps, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_fields(auto fs, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_vars(auto vs, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_body(auto body, auto env, auto stk);
[[nodiscard]] AlVal xae_t12_sc_push_cls(auto cls, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_trait(auto ms, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_push_sig(auto m, auto env, auto stk, auto smap);
[[nodiscard]] AlVal xae_t12_sc_chk_node(auto x, std::string hs, auto env, auto smap);
[[nodiscard]] AlVal xae_t12_sc_chk_sig(auto ps, auto rest, auto smap, auto tps, int64_t rmode);
[[nodiscard]] AlVal xae_t12_sc_chk_fields(auto fs, auto smap, auto tps);
[[nodiscard]] AlVal xae_t12_sc_chk_variants(auto vs, auto smap, auto tps);
[[nodiscard]] AlVal xae_t12_sc_chk_trait(auto ms, auto smap, auto tps);
[[nodiscard]] bool xae_t12_typed_var_p(auto v);
[[nodiscard]] AlVal xae_t12_sc_chk_let(auto bs, std::string hs, auto locals, auto smap, auto tps);
[[nodiscard]] AlVal xae_t12_sc_chk_seq(auto bs, auto locals, auto smap, auto tps);
[[nodiscard]] AlVal xae_t12_sc_chk_vars(auto vs, std::string hs, auto locals, auto smap, auto tps);
[[nodiscard]] AlVal xae_t12_vec_onto(auto v, int64_t i, auto stk);
[[nodiscard]] AlVal xae_t12_rec_reach(auto todo, auto seen, auto smap, auto tpset, auto acc, int64_t n);
[[nodiscard]] std::string xae_t12_recal_name(auto u, auto smap, auto tpset);
[[nodiscard]] AlVal xae_t12_recal_rhs(std::string nm, auto smap, int64_t n);
[[nodiscard]] std::string xae_t12_ctral_name(auto u, auto smap, auto tpset);
[[nodiscard]] AlVal xae_t12_ctral_rhs(std::string nm, auto smap, int64_t n);
[[nodiscard]] bool xae_t12_mod_ctr_p(auto texpr, auto tpset, auto env);
[[nodiscard]] bool xae_t12_mod_spec_leaf_p(auto stk, auto tpset, auto env, int64_t n);
[[nodiscard]] bool xae_t12_any_refine_p(auto us, auto smap, auto tpset);
[[nodiscard]] bool xae_t12_wrap_type_p(auto texpr);
[[nodiscard]] AlVal xae_mod_rw_wrap_types(auto ts, auto tpset, auto env, auto lex, auto acc);
[[nodiscard]] AlVal xae_mtp_rw_hole_items(auto items, auto mlex, auto env, auto sc, auto acc);
[[nodiscard]] AlVal xae_mtp_rw_rec_items(auto items, auto mlex, auto env, auto sc, auto acc);
[[nodiscard]] AlVal xae_mtp_rw_wrap_types(auto ts, auto mlex, auto env, auto sc, auto acc);
[[nodiscard]] bool xae_t12_mtp_no_hole_tail_p(auto xs);

/// Recognizes the reader's spelling of a singleton symbol literal type: `'ok` arrives as `(quote ok)`.
[[nodiscard]] bool xae_t12_quote_type_p(auto texpr) {
  return (al_is_pair(texpr) &&
    al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr))) &&
    al_equal(al_string_downcase(al_str(al_head(texpr))), "quote") &&
    al_is_pair(al_tail(texpr)) &&
    al_is_null(al_tail(al_tail(texpr))));
}

/// Lowercase payload name of a singleton type, or nil when the quoted payload cannot inhabit one
/// (a list, string, number, or the reserved nil/t/_ spellings).
[[nodiscard]] AlVal xae_t12_singleton_name(auto texpr) {
  const auto p = al_head(al_tail(texpr));
  if (al_is_sym(p) && (!al_is_null(p))) {
    const auto low = al_string_downcase(al_str(p));
    if (al_equal(low, "nil") || al_equal(low, "t") || al_equal(low, "_")) {
      return nullptr;
    } else {
      return low;
    }
  } else {
    return nullptr;
  }
}

/// Validates a singleton symbol literal type, returning its lowercase name and rejecting every other payload.
[[nodiscard]] AlVal xae_t12_chk_singleton(auto texpr) {
  const auto low = xae_t12_singleton_name(texpr);
  if (al_is_null(low)) {
    return xae_raise(al_cat("Type error: invalid singleton symbol literal type ", xae_format_sexp(texpr), " (only a plain symbol inhabits a singleton)"));
  } else {
    return low;
  }
}

/// Runtime descriptor of a validated singleton symbol literal type.
[[nodiscard]] std::string xae_t12_singleton_pt(auto texpr) {
  return al_cat("sym:", xae_t12_chk_singleton(texpr));
}

/// Guard for a `sym:<name>` descriptor: only that one symbol inhabits it (symbols are case-insensitive).
[[nodiscard]] bool xae_t12_singleton_ok_p(std::string pt, auto v) {
  return (al_is_sym(v) &&
    (!al_is_null(v)) &&
    al_equal(al_string_downcase(al_str(v)), al_sub(pt, int64_t{4}, al_len(pt))));
}

/// Recognizes a length-variable vector descriptor `xlen:<head>:<var>`, built for `(f64-vec N)` with a symbolic N.
[[nodiscard]] bool xae_t12_lenvar_pt_p(auto pt) {
  return (al_is_str(pt) && al_truthy(xae_str_pfx_p(pt, "xlen:")));
}

/// Container head name of a length-variable descriptor (`vec`, `f64-vec`, `u8-vec`, ...).
[[nodiscard]] std::string xae_t12_lenvar_head(std::string pt) {
  return al_sub(pt, int64_t{5}, al_string_find(pt, ":", int64_t{5}));
}

/// Length-variable name carried by a length-variable descriptor.
[[nodiscard]] std::string xae_t12_lenvar_var(std::string pt) {
  return al_sub(pt, al_fx_add(al_string_find(pt, ":", int64_t{5}), int64_t{1}), al_len(pt));
}

/// Readable spelling of a length-indexed vector type for guard diagnostics.
[[nodiscard]] std::string xae_t12_lenvar_name(std::string pt) {
  return al_cat("(", xae_t12_lenvar_head(pt), " ", xae_t12_lenvar_var(pt), ")");
}

/// Descriptor prefix a resolved concrete length uses, per length-indexed family.
[[nodiscard]] std::string xae_t12_len_pfx(std::string hd) {
  if (al_equal(hd, "vec")) {
    return "vecn:";
  } else {
    return xae_typed_vec_pfx(hd);
  }
}

/// Builds the erased length-variable descriptor for one length-indexed container head.
[[nodiscard]] std::string xae_t12_lenvar_pt(std::string hd, auto x) {
  return al_cat("xlen:", hd, ":", al_string_downcase(al_str(x)));
}

/// True for a length index spelled as a header type variable rather than an integer literal: a plain symbol that
/// is not a builtin type name, so `(vec i64 str)` keeps reporting its own arity error.
[[nodiscard]] bool xae_t12_len_sym_p(auto x) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    (!(al_eq(x, true))) &&
    (!al_truthy(xae_sym_bang_p(x))) &&
    (!al_truthy(xae_known_type_sym_p(x))));
}

/// Rejects a symbolic length index that no enclosing generic header declares, so a typo never erases silently.
[[nodiscard]] AlVal xae_t12_chk_lenvar_scope(auto x, auto tpset, auto texpr) {
  if (xae_t12_len_sym_p(x) && (!(al_truthy(xae_lr_tp_p(tpset, al_string_downcase(al_str(x))))))) {
    return xae_raise(al_cat("Type error: undeclared length variable ", al_string_downcase(al_str(x)), " in ", xae_format_sexp(texpr)));
  } else {
    return true;
  }
}

/// Element count of any length-indexed container value, or -1 when the value carries no length.
[[nodiscard]] int64_t xae_t12_val_len(auto v) {
  if (al_is_vec(v)) {
    return al_len(v);
  } else if (al_is_vec(v)) {
    return al_len(v);
  } else if (al_is_vec(v)) {
    return al_len(v);
  } else if (al_is_vec(v)) {
    return al_len(v);
  } else if (al_is_vec(v)) {
    return al_len(v);
  } else if (al_truthy(xae_plain_vec_p(v))) {
    return al_len(v);
  } else {
    return int64_t{-1};
  }
}

/// True when any parameter descriptor carries a length variable; the only case the entry equality check runs.
[[nodiscard]] bool xae_t12_any_lenvar_p(auto pts) {
  return (al_is_pair(pts) &&
    (xae_t12_lenvar_pt_p(al_head(pts)) || xae_t12_any_lenvar_p(al_tail(pts))));
}

/// Length bound to a length variable by the first parameter annotated with it, or -1 when none supplies one.
[[nodiscard]] int64_t xae_t12_lookup_lenvar(std::string var, auto pts, auto vals) {
  if (al_is_null(pts) || al_is_null(vals)) {
    return int64_t{-1};
  } else if (xae_t12_lenvar_pt_p(al_head(pts)) && al_equal(xae_t12_lenvar_var(al_head(pts)), var)) {
    return xae_t12_val_len(al_head(vals));
  } else {
    return xae_t12_lookup_lenvar(var, al_tail(pts), al_tail(vals));
  }
}

/// Walks the parameter descriptors once, trapping as soon as two parameters sharing a length variable disagree.
[[nodiscard]] AlVal xae_t12_lenvar_loop(auto pts, auto vals, auto seen, std::string cname) {
  if (al_is_null(pts) || al_is_null(vals)) {
    return true;
  } else if (!xae_t12_lenvar_pt_p(al_head(pts))) {
    return xae_t12_lenvar_loop(al_tail(pts), al_tail(vals), seen, cname);
  } else {
    const auto var = xae_t12_lenvar_var(al_head(pts));
    const auto l = xae_t12_val_len(al_head(vals));
    const auto prev = al_get(seen, var);
    if (l < int64_t{0}) {
      return xae_t12_lenvar_loop(al_tail(pts), al_tail(vals), seen, cname);
    } else if (al_is_null(prev)) {
      return xae_t12_lenvar_loop(al_tail(pts), al_tail(vals), al_put(seen, var, l), cname);
    } else if (al_equal(prev, l)) {
      return xae_t12_lenvar_loop(al_tail(pts), al_tail(vals), seen, cname);
    } else {
      return xae_raise(al_cat("Type error: length variable ", var, " in ", cname, ": expected ", al_str(prev), ", got ", al_str(l)));
    }
  }
}

/// Entry guard enforcing that every parameter annotated with one length variable has the same length.
[[nodiscard]] AlVal xae_t12_check_lenvars(auto pts, auto vals, std::string cname) {
  if (xae_t12_any_lenvar_p(pts)) {
    return xae_t12_lenvar_loop(pts, vals, AlMap{}, cname);
  } else {
    return true;
  }
}

/// Resolves a `-> (f64-vec N)` return descriptor against the call's actual argument lengths so the exit guard
/// checks exactly the length the entry guard bound; every other return descriptor passes through untouched.
[[nodiscard]] AlVal xae_t12_rt_lenvar(auto rt, auto pts, auto vals) {
  if (!xae_t12_lenvar_pt_p(rt)) {
    return rt;
  } else {
    const auto hd = xae_t12_lenvar_head(al_narrow<std::string>(rt));
    const auto l = xae_t12_lookup_lenvar(xae_t12_lenvar_var(al_narrow<std::string>(rt)), pts, vals);
    if (l < int64_t{0}) {
      return hd;
    } else {
      return al_cat(xae_t12_len_pfx(hd), al_str(l));
    }
  }
}

/// Heads that already spell a parameterized constructor or a quoted singleton, so they never base a refinement.
[[nodiscard]] bool xae_t12_refine_bad_head_p(std::string s) {
  return (al_truthy(xae_builtin_type_ctor_p(s)) ||
    al_truthy(xae_typed_vec_head_p(s)) ||
    al_equal(s, "quote") ||
    al_equal(s, "record") ||
    al_equal(s, "!record"));
}

/// True when every element of a proper list is a pair, the shape each refinement predicate must have.
[[nodiscard]] bool xae_t12_all_pairs_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else if (!al_is_pair(al_head(xs))) {
    return false;
  } else {
    return xae_t12_all_pairs_p(al_tail(xs));
  }
}

/// True for a usable refinement binder: a non-nil symbol that is not the reserved nil/t/_ spelling.
[[nodiscard]] bool xae_t12_binder_p(auto b) {
  return (al_is_sym(b) &&
    (!al_is_null(b)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(b));
      return ((!(al_equal(s, "t"))) && (!(al_equal(s, "_"))) && (!(al_equal(s, "nil"))));
    }()));
}

/// Shape-only refinement test for the `!`-annotation pre-pass, which has no declaration scope to consult.
[[nodiscard]] bool xae_t12_refine_shape_p(auto texpr) {
  return (al_is_pair(texpr) &&
    (xae_proper_list_len_loop(texpr, int64_t{0}) >= int64_t{3}) &&
    al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr))) &&
    (!al_truthy(xae_sym_bang_p(al_head(texpr)))) &&
    (!xae_t12_refine_bad_head_p(al_string_downcase(al_str(al_head(texpr))))) &&
    xae_t12_binder_p(al_head(al_tail(texpr))) &&
    xae_t12_all_pairs_p(al_tail(al_tail(texpr))));
}

/// True when a refinement head names a non-parameterized type: an atomic builtin, a 0-arity user type, or
/// another refinement alias.  This is what tells `(i64 p (>= p 0))` apart from `(Map2 k (list v))`.
[[nodiscard]] bool xae_t12_refine_base_p(auto hd, auto smap, auto tpset) {
  const auto s = al_string_downcase(al_str(hd));
  return ((!(al_has(tpset, s))) &&
    (al_truthy(xae_atomic_type_sym_p(hd)) ||
      al_truthy([&]() -> AlVal {
        const auto ar = xae_lookup_tdecl_arity(s, smap);
        return ((!al_is_null(ar)) && (ar == int64_t{0}));
      }())));
}

/// Recognizes a Wave-T12 refinement type expression `(Base b p1 ...)` in a declaration scope.
[[nodiscard]] bool xae_t12_refine_p(auto texpr, auto smap, auto tpset) {
  return (xae_t12_refine_shape_p(texpr) && xae_t12_refine_base_p(al_head(texpr), smap, tpset));
}

/// True when a refinement as WRITTEN in a scope binds a name of the scope's generic type parameters `tpset`. The guide
/// requires a binder that names no type or type parameter, and the compiler's `xa-ref-spec-kind` reads such a spec as
/// the type application it spells, so `(i64 a (even-p a))` under `(def (f a) ...)` is no refinement of `i64`. Only the
/// written annotation is tested: an alias body expanded into the scope keeps its own binder (`p` of
/// `(type Even (i64 p ...))` beside `(def (g p) ...)`).
[[nodiscard]] bool xae_t12_binder_tp_p(auto texpr, auto smap, auto tpset) {
  return (xae_t12_refine_p(texpr, smap, tpset) &&
    al_has(tpset, al_string_downcase(al_str(al_head(al_tail(texpr))))));
}

/// Rejects a written annotation whose refinement binder is a type parameter of its scope with the compiler's own
/// diagnostic for the type application it spells.
[[nodiscard]] AlVal xae_t12_chk_binder_tp(auto texpr, auto smap, auto tpset) {
  if (xae_t12_binder_tp_p(texpr, smap, tpset)) {
    return xae_t12_raise_tapp(texpr, smap);
  } else {
    return true;
  }
}

/// Raises the compiler's arity diagnostic for a refinement-shaped `(Base b pred ...)` read as the type application of
/// its 0-arity base, which names a type alias (`Type alias pos ...`) or any other type (`Type i64 ...`).
[[nodiscard]] AlVal xae_t12_raise_tapp(auto texpr, auto smap) {
  const auto b = al_string_downcase(al_str(al_head(texpr)));
  return xae_raise(al_cat("Type error: Type ", (al_is_null(xae_lookup_alias(b, smap)) ? "" : "alias "), b, " expects 0 type arguments, got ", al_str(xae_proper_list_len_loop(al_tail(texpr), int64_t{0}))));
}

/// `xae-t12-chk-binder-tp` for an annotation validated under `tpset`, which for a non-generic definition is the implicit
/// scope of every generic struct and ADT parameter (`__all_tparams`): such a name is no type parameter of the
/// definition, so the compiler reads `(i64 E (> E 0))` there as a refinement. The exact per-declaration scopes are
/// checked over the whole program by `xae-t12-sc-walk`.
[[nodiscard]] AlVal xae_t12_chk_binder_tp_own(auto texpr, auto smap, auto tpset) {
  if (xae_t12_binder_tp_p(texpr, smap, tpset) &&
    (!(al_has(al_map_get_or(smap, al_sym("__all_tparams"), AlMap{}), al_string_downcase(al_str(al_head(al_tail(texpr)))))))) {
    return xae_t12_chk_binder_tp(texpr, smap, tpset);
  } else {
    return true;
  }
}

/// Substitutes a refinement binder throughout a predicate expression, leaving quoted and vector-literal data untouched.
[[nodiscard]] AlVal xae_t12_subst_sym(auto e, std::string from, auto to) {
  if (al_is_sym(e) && (!al_is_null(e)) && al_equal(al_string_downcase(al_str(e)), from)) {
    return to;
  } else if (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e))) &&
    al_truthy([&]() -> AlVal {
      const auto hs = al_string_downcase(al_str(al_head(e)));
      return (al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit"));
    }())) {
    return e;
  } else if (al_is_pair(e)) {
    return al_cons(xae_t12_subst_sym(al_head(e), from, to), xae_t12_subst_sym(al_tail(e), from, to));
  } else {
    return e;
  }
}

/// True when a predicate holds a binding, clause, template or definition form outside quoted data: such a form has
/// datum, pattern, binder or type positions where a plain rename of the binder rewrites what is not a reference.
[[nodiscard]] bool xae_t12_structured_p(auto stk) {
  if (!al_is_pair(stk)) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto hs = al_if((al_is_pair(x) && al_is_sym(al_head(x)) && (!al_is_null(al_head(x)))), [&]() { return al_string_downcase(al_str(al_head(x))); }, [&]() { return ""; });
    if (!al_is_pair(x)) {
      return xae_t12_structured_p(al_tail(stk));
    } else if (al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit")) {
      return xae_t12_structured_p(al_tail(stk));
    } else if (al_equal(hs, "let") ||
      al_equal(hs, "let*") ||
      al_equal(hs, "par-let") ||
      al_equal(hs, "lambda") ||
      al_equal(hs, "bind") ||
      al_equal(hs, "mv-let") ||
      al_equal(hs, "case") ||
      al_equal(hs, "cond") ||
      al_equal(hs, "match") ||
      al_equal(hs, "recv-match") ||
      al_equal(hs, "quasiquote") ||
      al_equal(hs, "def") ||
      al_equal(hs, "def-") ||
      al_equal(hs, "defun") ||
      al_equal(hs, "defun-local") ||
      al_equal(hs, "defmacro")) {
      return true;
    } else {
      return xae_t12_structured_p(xae_t12_push_elems(x, al_tail(stk)));
    }
  }
}

/// Pushes every element of a (possibly dotted) list onto a worklist, a dotted tail as one more element.
[[nodiscard]] AlVal xae_t12_push_elems(auto xs, auto stk) {
  if (al_is_pair(xs)) {
    return xae_t12_push_elems(al_tail(xs), al_cons(al_head(xs), stk));
  } else if (al_is_null(xs)) {
    return stk;
  } else {
    return al_cons(xs, stk);
  }
}

/// True when a symbol named `nm` occurs anywhere in `e` (quoted data included, which only makes the test stricter).
[[nodiscard]] bool xae_t12_mentions_p(auto e, std::string nm) {
  if (al_is_sym(e) && (!al_is_null(e))) {
    return al_equal(al_string_downcase(al_str(e)), nm);
  } else if (al_is_pair(e)) {
    return (xae_t12_mentions_p(al_head(e), nm) || xae_t12_mentions_p(al_tail(e), nm));
  } else {
    return false;
  }
}

/// Rewrites one predicate onto `to`. Renaming the binder keeps a plain call or operator predicate exactly as written
/// (and so its contract message), but two shapes bind the binder with a `let` instead, the capture-avoiding form the
/// compiler always emits: a predicate that already mentions `to` would capture the renamed binder (`(let ((x 1)) (= p
/// x))` on a parameter `x` became the tautology `(= x x)`), and a structured one would have a `case` key, a `match`
/// constructor or a type annotation renamed (`(case p ((p) t) ...)` keyed on `x` inverted the contract).
[[nodiscard]] AlVal xae_t12_rebind_pred(auto e, std::string from, auto to) {
  if ((al_is_sym(to) &&
      (!al_is_null(to)) &&
      (!(al_equal(from, al_string_downcase(al_str(to))))) &&
      xae_t12_mentions_p(e, al_string_downcase(al_str(to)))) ||
    xae_t12_structured_p(al_list(e))) {
    return al_list(al_sym("let"), al_list(al_list(al_sym(from), to)), e);
  } else {
    return xae_t12_subst_sym(e, from, to);
  }
}

/// Rewrites every predicate of a refinement's predicate list onto `to`.
[[nodiscard]] AlVal xae_t12_subst_preds(auto ps, std::string from, auto to, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    return xae_t12_subst_preds(
      al_tail(ps),
      from,
      to,
      al_cons(xae_t12_rebind_pred(al_head(ps), from, to), acc)
    );
  }
}

/// Head of a chain level kept inside an expanded refinement: `(__xa_t12_lvl b p ...)` holds an inner alias's
/// predicates under that alias's OWN binder `b`, as the compiler's per-level `(binder . predicates)` lists do.
[[nodiscard]] bool xae_t12_lvl_p(auto e) {
  return (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e))) &&
    al_equal(al_string_downcase(al_str(al_head(e))), "__xa_t12_lvl") &&
    al_is_pair(al_tail(e)) &&
    al_is_sym(al_head(al_tail(e))) &&
    (!al_is_null(al_head(al_tail(e)))));
}

/// Merges an expanded base into one refinement: a refined base contributes its chain levels first, each under its own
/// binder, so a chained alias reads as the conjunction of the whole chain with the outermost clause last. Renaming a
/// base's predicates onto this binder put them in its scope: `(type StartsA (NonEmpty len ...))` made `NonEmpty`'s
/// `(len s)` call the checked string, trapping "Not callable" on valid data and hiding the call from the R2 check.
[[nodiscard]] AlVal xae_t12_refine_merge(auto eb, auto b, auto preds, auto smap, auto tpset) {
  if (xae_t12_refine_p(eb, smap, tpset)) {
    return al_cons(al_head(eb), al_cons(b, al_append(xae_t12_base_lvls(al_tail(al_tail(eb)), al_head(al_tail(eb)), nullptr, nullptr), preds)));
  } else {
    return al_cons(eb, al_cons(b, preds));
  }
}

/// Chain levels of an expanded refined base: its own levels as they are, then its outermost predicates gathered into
/// one level under its binder `bb`.
[[nodiscard]] AlVal xae_t12_base_lvls(auto ps, auto bb, auto lacc, auto pacc) {
  if (!al_is_pair(ps)) {
    return al_reverse(al_if(al_is_null(pacc), [&]() { return lacc; }, [&]() { return al_cons(al_cons(al_sym("__xa_t12_lvl"), al_cons(bb, al_reverse(pacc))), lacc); }));
  } else if (xae_t12_lvl_p(al_head(ps))) {
    return xae_t12_base_lvls(al_tail(ps), bb, al_cons(al_head(ps), lacc), pacc);
  } else {
    return xae_t12_base_lvls(al_tail(ps), bb, lacc, al_cons(al_head(ps), pacc));
  }
}

/// Validates a refinement in a type position: its base must be a legal non-parameterized type, and at least one
/// predicate must be present (the shape test already requires each to be a pair).
[[nodiscard]] AlVal xae_t12_validate_refine(auto texpr, auto smap, auto tpset, auto effset) {
  (void)(xae_validate_type_expr(al_head(texpr), smap, tpset, effset, nullptr, nullptr));
  if (al_is_pair(al_tail(al_tail(texpr)))) {
    return true;
  } else {
    return xae_raise(al_cat("Type error: refinement ", xae_format_sexp(texpr), " needs at least one predicate"));
  }
}

/// Module-pass check that a refinement head names a non-parameterized type, given the module rewriter's own
/// arity maps.  It is what keeps `(Pair2 k (list v))` on a two-parameter type from reading as a refinement.
[[nodiscard]] bool xae_t12_mod_refine_base_arity_p(auto hd, auto typs, auto aliases, auto modmap, auto tpset) {
  const auto s = al_string_downcase(al_str(hd));
  return ((!(al_has(tpset, s))) &&
    (al_truthy(xae_atomic_type_sym_p(hd)) ||
      al_truthy([&]() -> AlVal {
        const auto ar = xae_mod_lookup_type_arity(s, typs, aliases, modmap);
        return ((!al_is_null(ar)) && (ar == int64_t{0}));
      }())));
}

/// Same check against a module rewrite env, for the type and macro-template rewriters, the top-level types (slot 12)
/// included so a top-level refined base or two-parameter type is classified as the compiler does. The caller gates
/// this behind the cheap shape test, so the arity maps are only built for refinement-shaped nodes.
[[nodiscard]] bool xae_t12_mod_refine_base_p(auto hd, auto tpset, auto env) {
  return xae_t12_mod_refine_base_arity_p(
    hd,
    map_merge(al_vec_get_or(env, int64_t{12}, AlMap{}), xae_mod_all_types_map(env)),
    al_at_c<5>(env),
    al_at_c<6>(env),
    tpset
  );
}

/// Cheap pre-test before any alias expansion: only a refinement expression itself, or a symbol naming a
/// non-generic alias, can expand into a refinement.  Every other annotation is left alone so a malformed one
/// keeps reporting its own diagnostic, in its own order.
[[nodiscard]] bool xae_t12_maybe_refined_p(auto texpr, auto smap, auto tpset) {
  return (xae_t12_refine_p(texpr, smap, tpset) ||
    (al_is_sym(texpr) &&
      (!al_is_null(texpr)) &&
      (!al_truthy(xae_sym_bang_p(texpr))) &&
      (!(al_has(tpset, al_string_downcase(al_str(texpr))))) &&
      al_truthy([&]() -> AlVal {
        const auto arec = xae_lookup_alias(al_string_downcase(al_str(texpr)), smap);
        return ((!al_is_null(arec)) && al_is_null(al_at_c<0>(arec)));
      }())));
}

/// Expands a surface type and, when it refines a base type, reports (binder-name . predicates); nil otherwise.
[[nodiscard]] AlVal xae_t12_refine_of(auto texpr, auto smap, auto tpset) {
  if (!(xae_t12_maybe_refined_p(texpr, smap, tpset))) {
    return nullptr;
  } else {
    const auto et = xae_expand_type(texpr, smap, tpset, AlMap{}, AlMap{});
    if (xae_t12_refine_p(et, smap, tpset)) {
      return al_cons(al_string_downcase(al_str(al_head(al_tail(et)))), al_tail(al_tail(et)));
    } else {
      return nullptr;
    }
  }
}

/// Refinement predicates of a type annotation rewritten onto a concrete name: a parameter, a field, `result`,
/// or a nullable `(? T)` wrapper (enforced whenever the value is non-nil).
[[nodiscard]] AlVal xae_t12_preds_for(auto texpr, auto smap, auto tpset, auto to) {
  if (al_is_pair(texpr) &&
    al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr))) &&
    al_equal(al_string_downcase(al_str(al_head(texpr))), "?") &&
    al_is_pair(al_tail(texpr)) &&
    al_is_null(al_tail(al_tail(texpr)))) {
    const auto inner = xae_t12_preds_for(al_head(al_tail(texpr)), smap, tpset, to);
    if (al_is_null(inner)) {
      return nullptr;
    } else {
      return al_list(al_list(al_sym("if"), al_list(al_sym("null"), to), true, xae_t12_conj(inner)));
    }
  } else {
    const auto r = xae_t12_refine_of(texpr, smap, tpset);
    if (al_is_null(r)) {
      const auto rp = xae_t15_rec_refine_preds(texpr, smap, tpset, to);
      if (al_is_null(rp)) {
        return xae_t12e_ctr_preds_for(texpr, smap, tpset, to, AlMap{});
      } else {
        return rp;
      }
    } else {
      return xae_t12_lvl_preds(al_tail(r), al_head(r), to, nullptr);
    }
  }
}

/// Rewrites a refinement's predicates onto `to`: a chain level's from that level's own binder, the outermost ones
/// from `b`, so no level is ever rebound under another level's binder.
[[nodiscard]] AlVal xae_t12_lvl_preds(auto ps, std::string b, auto to, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else if (xae_t12_lvl_p(al_head(ps))) {
    return xae_t12_lvl_preds(
      al_tail(ps),
      b,
      to,
      xae_rev_append(
        xae_t12_subst_preds(
          al_tail(al_tail(al_head(ps))),
          al_string_downcase(al_str(al_head(al_tail(al_head(ps))))),
          to,
          nullptr
        ),
        acc
      )
    );
  } else {
    return xae_t12_lvl_preds(
      al_tail(ps),
      b,
      to,
      al_cons(xae_t12_rebind_pred(al_head(ps), b, to), acc)
    );
  }
}

/// One `(let ((b to)) p ...)` form per chain level of a refinement's predicate list, the outermost level last: the
/// capture-free shape the use-site hygiene scan reads, each level under its own binder exactly as the compiler's.
[[nodiscard]] AlVal xae_t12_lvl_lets(auto ps, std::string b, auto to, auto acc, auto outer) {
  if (!al_is_pair(ps)) {
    return al_reverse(al_if(al_is_null(outer), [&]() { return acc; }, [&]() { return al_cons(al_cons(al_sym("let"), al_cons(al_list(al_list(al_sym(b), to)), al_reverse(outer))), acc); }));
  } else if (xae_t12_lvl_p(al_head(ps))) {
    return xae_t12_lvl_lets(
      al_tail(ps),
      b,
      to,
      al_cons(al_cons(al_sym("let"), al_cons(al_list(al_list(al_head(al_tail(al_head(ps))), to)), al_tail(al_tail(al_head(ps))))), acc),
      outer
    );
  } else {
    return xae_t12_lvl_lets(al_tail(ps), b, to, acc, al_cons(al_head(ps), outer));
  }
}

/// Conjoins a refinement's predicates into one expression (implicit conjunction), or nil when there are none.
[[nodiscard]] AlVal xae_t12_conj(auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_is_null(al_tail(ps))) {
    return al_head(ps);
  } else {
    return al_cons(al_sym("and"), ps);
  }
}

/// Collects refinement predicates for every slot of a multi-value `(values T0 T1 ...)` return annotation.
[[nodiscard]] AlVal xae_t12_values_ret_preds(auto slots, int64_t idx, auto smap, auto tpset, auto acc) {
  if (!al_is_pair(slots)) {
    return al_reverse(acc);
  } else {
    const auto rsym = al_if((idx == int64_t{0}), [&]() { return al_sym("result"); }, [&]() { return al_sym(al_cat("__xa_cr", al_str(idx))); });
    const auto ps = xae_t12_preds_for(al_head(slots), smap, tpset, rsym);
    return xae_t12_values_ret_preds(
      al_tail(slots),
      al_fx_add(idx, int64_t{1}),
      smap,
      tpset,
      xae_rev_append(ps, acc)
    );
  }
}

/// Splits a refinement return annotation (`-> Port`, `-> (? Port)`, `-> (values Port ...)`, or inline) into its
/// base type and the conjunction of its predicates over `result` / `__xa_cr<k>`; nil when unrefined.
[[nodiscard]] AlVal xae_t12_ret_refine(auto rawret, auto smap, auto tpset) {
  if (al_is_pair(rawret) &&
    al_is_sym(al_head(rawret)) &&
    (!al_is_null(al_head(rawret))) &&
    al_equal(al_string_downcase(al_str(al_head(rawret))), "values") &&
    al_is_pair(al_tail(rawret))) {
    const auto vps = xae_t12_values_ret_preds(al_tail(rawret), int64_t{0}, smap, tpset, nullptr);
    if (al_is_null(vps)) {
      return nullptr;
    } else {
      return al_cons(rawret, xae_t12_conj(vps));
    }
  } else {
    const auto ps = xae_t12_preds_for(rawret, smap, tpset, al_sym("result"));
    if (al_is_null(ps)) {
      return nullptr;
    } else {
      return al_cons(al_if(xae_t12_refine_p(rawret, smap, tpset), [&]() { return al_head(rawret); }, [&]() { return rawret; }), xae_t12_conj(ps));
    }
  }
}

/// Enforces a typed `let` / `let*` / `bind` binder's refinement predicate under `--check-contracts`.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12_check_typed_binder(auto lhs, XaeLenv lenv, auto genv, std::string who) {
  if (al_truthy(xae_genv_ctr(genv)) &&
    al_is_pair(lhs) &&
    al_is_sym(al_head(lhs)) &&
    (!al_is_null(al_head(lhs))) &&
    al_is_pair(al_tail(lhs)) &&
    al_is_null(al_tail(al_tail(lhs)))) {
    const auto smap = xae_genv_structs(genv);
    const auto tsent = xae_lenv_find(al_sym("__xa_tscope"), lenv);
    const auto tpset = al_if(al_is_null(tsent), [&]() { return AlMap{}; }, [&]() { return al_head(al_tail(tsent)); });
    const auto ps = xae_t12_preds_for(al_head(al_tail(lhs)), smap, tpset, al_head(lhs));
    if (al_is_null(ps)) {
      return std::make_tuple(true, genv);
    } else {
      return xae_check_contract_list(ps, lenv, genv, who, who);
    }
  } else {
    return std::make_tuple(true, genv);
  }
}

/// Enforces every refined typed binder of a `bind` / `mv-let` binder list under `--check-contracts`.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12_check_bind_list(auto raw_vars, XaeLenv lenv, auto genv, std::string who) {
  if ((!al_truthy(xae_genv_ctr(genv))) || (!al_is_pair(raw_vars))) {
    return std::make_tuple(true, genv);
  } else {
    const auto [_ok, ng] = xae_t12_check_typed_binder(al_head(raw_vars), lenv, genv, who);
    return xae_t12_check_bind_list(al_tail(raw_vars), lenv, ng, who);
  }
}

/// Binds single or multi-value return slots (`result`, `__xa_cr1`, ...) into `call-lenv` for `ensures` checking.
[[nodiscard]] XaeLenv xae_t12_bind_ens_results(auto res, XaeLenv call_lenv) {
  if (al_truthy(xae_mvp(res))) {
    return xae_t12_bind_ens_slots(al_tail(res), int64_t{0}, call_lenv);
  } else {
    return al_cons(al_cons(al_sym("result"), xae_single(res)), call_lenv);
  }
}

/// Helper binding positional multi-value slots into `env` for `ensures` evaluation.
[[nodiscard]] XaeLenv xae_t12_bind_ens_slots(auto vals, int64_t idx, XaeLenv env) {
  if (!al_is_pair(vals)) {
    return env;
  } else {
    const auto rsym = al_if((idx == int64_t{0}), [&]() { return al_sym("result"); }, [&]() { return al_sym(al_cat("__xa_cr", al_str(idx))); });
    return xae_t12_bind_ens_slots(
      al_tail(vals),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cons(rsym, al_head(vals)), env)
    );
  }
}

/// Conjoins the predicates of a refined type heading a two-element `-> (T pred)` return ahead of its inline predicate,
/// given the `(base . pred)` split of that return, and strips the refinement off the base: `-> (Port (< result 100))`
/// checks `Port` as well, as the compiler's `xa-ref-rw-ret` does, where only the inline bound was checked and `(f 0)`
/// passed `--check-contracts`. The head may be any refined type, an inline spec `(i64 q (> q 0))` or a nullable
/// `(? Even)` / `(? (i64 q ...))` included: those were left out, so their predicates were silently dropped.
[[nodiscard]] AlVal xae_t12_ret_alias2(auto rp, auto smap, auto tpset) {
  if (al_is_null(al_tail(rp))) {
    return rp;
  } else {
    const auto ps = xae_t12_preds_for(al_head(rp), smap, tpset, al_sym("result"));
    if (al_is_null(ps)) {
      return rp;
    } else {
      return al_cons(xae_t12_unrefine(al_head(rp), smap), xae_t12_conj(al_append(ps, al_list(al_tail(rp)))));
    }
  }
}

/// A type expression with every refinement replaced by its base type, at any depth: the type a trait or impl
/// signature check compares, since the compiler desugars `(x Port)` and `(x (i64 r (> r 0)))` to an `i64` parameter
/// plus a contract before it compares an impl against its trait. A `fn` parameter list is a list of types, never
/// itself a refinement (`(i64 str (list i64))` only looks like one).
[[nodiscard]] AlVal xae_t12_unrefine(auto ty, auto smap) {
  if (!al_is_pair(ty)) {
    return ty;
  } else if (xae_t12_refine_p(ty, smap, AlMap{})) {
    return xae_t12_unrefine(al_head(ty), smap);
  } else if (al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_is_pair(al_tail(ty)) &&
    al_is_pair(al_head(al_tail(ty))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(ty)));
      return (al_equal(h, "fn") || al_equal(h, "function"));
    }())) {
    return al_cons(al_head(ty), al_cons(xae_t12_unrefine_list(al_head(al_tail(ty)), smap, nullptr), xae_t12_unrefine_list(al_tail(al_tail(ty)), smap, nullptr)));
  } else {
    return xae_t12_unrefine_list(ty, smap, nullptr);
  }
}

/// Spine walk of `xae-t12-unrefine` over the elements of one type expression (a dotted tail is kept as it is).
[[nodiscard]] AlVal xae_t12_unrefine_list(auto xs, auto smap, auto acc) {
  if (al_is_pair(xs)) {
    return xae_t12_unrefine_list(
      al_tail(xs),
      smap,
      al_cons(xae_t12_unrefine(al_head(xs), smap), acc)
    );
  } else {
    return xae_rev_onto(acc, xs);
  }
}

/// Constructor `requires` clauses for a declaration's fields: each refined field's predicates rewritten onto that
/// field's own constructor parameter, in field order.
[[nodiscard]] AlVal xae_t12_field_reqs(auto raw_fields, auto fields, auto smap, auto tpset) {
  if ((!al_is_pair(raw_fields)) || (!al_is_pair(fields))) {
    return nullptr;
  } else {
    return al_append(al_if((al_is_pair(al_head(raw_fields)) && al_is_pair(al_tail(al_head(raw_fields)))), [&]() { return xae_t12_preds_for(al_head(al_tail(al_head(raw_fields))), smap, tpset, al_head(fields)); }, [&]() { return nullptr; }), xae_t12_field_reqs(al_tail(raw_fields), al_tail(fields), smap, tpset));
  }
}

/// Per-field `requires` clauses for the generated functional updaters, rewritten onto the updater's reserved
/// `__xa_snv` parameter (the compiler's name): a user-visible `nv` was captured by a field predicate calling `nv`.
[[nodiscard]] AlVal xae_t12_field_upd_reqs(auto raw_fields, auto smap, auto tpset) {
  if (!al_is_pair(raw_fields)) {
    return nullptr;
  } else {
    return al_cons([&]() -> AlVal {
      if (al_is_pair(al_head(raw_fields)) && al_is_pair(al_tail(al_head(raw_fields)))) {
        return xae_t12_preds_for(
          al_head(al_tail(al_head(raw_fields))),
          smap,
          tpset,
          al_sym("__xa_snv")
        );
      } else {
        return nullptr;
      }
    }(), xae_t12_field_upd_reqs(al_tail(raw_fields), smap, tpset));
  }
}

/// Lexical environment a generated struct or ADT helper closes over: the declaration's type parameters as the
/// `__xa_tscope` a generic definition's closure carries, so a field invariant's `(lambda ((y E)) ...)` validates `E` as
/// the parameter under `--check-contracts` instead of failing "unknown type e"; nil for a non-generic declaration.
[[nodiscard]] AlVal xae_t12_tscope(auto tpset) {
  if (al_len(tpset) == int64_t{0}) {
    return nullptr;
  } else {
    return al_list(al_cons(al_sym("__xa_tscope"), al_cons(tpset, AlMap{})));
  }
}

/// Base type of a refined annotation: its alias-expanded form with every refinement stripped, a `(struct X)` read as `X`.
[[nodiscard]] AlVal xae_t12_base_type(auto texpr, auto smap, auto tpset) {
  return xae_type_unstruct(xae_t12_unrefine(xae_expand_type(texpr, smap, tpset, AlMap{}, AlMap{}), smap));
}

/// Desugars one trait method signature's refinements into the contract clauses the trait carries onto every impl of the
/// method, overriding or inheriting, as the compiler's `xa-ref-rw-trait` does: a refined `(x T)` parameter keeps its base
/// type plus a `(requires pred)` clause, a refined return (`-> Even`, `-> (i64 r (> r 0))`, a two-element `-> (Even pred)`)
/// its base type plus an `(ensures pred)` clause, ahead of the method's own contracts. Returns `#(params ret contracts)`.
/// Comparing the impl with the refined types left the predicates out: `(y (i64 p (> p 0)))` and `-> Even` were accepted
/// and silently dropped under `--check-contracts` while every compiled build rejected the impl.
[[nodiscard]] AlVal xae_t12_trait_sig(auto params, auto ret, auto ctrs, auto smap, auto tpset) {
  const auto [ps, reqs] = xae_t12_trait_params(params, smap, tpset, nullptr, nullptr);
  const auto rr = xae_t12_trait_ret(ret, smap, tpset);
  return std::vector<AlVal>{
    ps,
    al_if(al_is_null(rr), [&]() { return ret; }, [&]() { return al_head(rr); }),
    al_append(reqs, al_append(al_if(al_is_null(rr), [&]() { return nullptr; }, [&]() { return al_list(al_list(al_sym("ensures"), al_tail(rr))); }), ctrs)),
  };
}

/// Parameters of a trait method with each refined `(x T)` entry at its base type, and a `(requires p)` clause for every
/// predicate of each refined entry, in order. Any other entry stays verbatim for the parameter checks.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12_trait_params(auto ps, auto smap, auto tpset, auto pacc, auto racc) {
  if (!al_is_pair(ps)) {
    return std::make_tuple(al_reverse(pacc), al_reverse(racc));
  } else {
    const auto p = al_head(ps);
    const auto preds = [&]() -> AlVal {
      if (al_is_pair(p) &&
        al_is_sym(al_head(p)) &&
        (!al_is_null(al_head(p))) &&
        al_is_pair(al_tail(p)) &&
        al_is_null(al_tail(al_tail(p)))) {
        return xae_t12_preds_for(al_head(al_tail(p)), smap, tpset, al_head(p));
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(preds)) {
      return xae_t12_trait_params(al_tail(ps), smap, tpset, al_cons(p, pacc), racc);
    } else {
      return xae_t12_trait_params(
        al_tail(ps),
        smap,
        tpset,
        al_cons(al_list(al_head(p), xae_t12_base_type(al_head(al_tail(p)), smap, tpset)), pacc),
        xae_t12_reqs_onto(preds, racc)
      );
    }
  }
}

/// Pushes one `(requires p)` clause per predicate onto a reversed clause list.
[[nodiscard]] AlVal xae_t12_reqs_onto(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    return xae_t12_reqs_onto(al_tail(ps), al_cons(al_list(al_sym("requires"), al_head(ps)), acc));
  }
}

/// Base type and `result` predicate of a refined trait method return, the split the compiler's `xa-ref-trait-ret` makes: a
/// refined alias or inline spec, or a two-element `(T pred)` over a refined type `T` (an alias, an inline spec or a
/// nullable `(? ...)` of either) whose `pred` is a call form or `result` (`xae-split-ret-refinement-tp`); nil for any
/// other return, a plain two-element `(T pred)` and an ill-formed `(Even b)` included, which stay in the signature as
/// written.
[[nodiscard]] AlVal xae_t12_trait_ret(auto ret, auto smap, auto tpset) {
  const auto rr = xae_t12_ret_refine(ret, smap, tpset);
  if (!al_is_null(rr)) {
    return al_cons(xae_t12_base_type(ret, smap, tpset), al_tail(rr));
  } else if (al_is_pair(ret) &&
    (xae_proper_list_len_loop(ret, int64_t{0}) == int64_t{2}) &&
    (!al_is_null(al_head(ret))) &&
    xae_t12_ret_pred_form_p(al_head(al_tail(ret)), smap, tpset)) {
    const auto aps = xae_t12_preds_for(al_head(ret), smap, tpset, al_sym("result"));
    if (al_is_null(aps)) {
      return nullptr;
    } else {
      return al_cons(xae_t12_base_type(al_head(ret), smap, tpset), xae_t12_conj(al_append(aps, al_list(al_head(al_tail(ret))))));
    }
  } else {
    return nullptr;
  }
}

/// True when the second element `p0` of a two-element `(T p0)` return can be its predicate, as
/// `xae-split-ret-refinement-tp` splits one: a call form, never a quoted datum `'foo` (a singleton type), or the bare
/// `result` unless a type parameter or a 0-arity type of that name hides it.
[[nodiscard]] bool xae_t12_ret_pred_form_p(auto p0, auto smap, auto tpset) {
  return ((al_is_pair(p0) && (!xae_t12_quote_type_p(p0))) ||
    (al_eq(p0, al_sym("result")) &&
      (!(al_has(tpset, "result"))) &&
      al_truthy([&]() -> AlVal {
        const auto ar = xae_lookup_tdecl_arity("result", smap);
        return (al_is_null(ar) || (!(ar == int64_t{0})));
      }())));
}

/// True when a lowercase name is one of a closed union's singleton members.
[[nodiscard]] bool xae_t12_mem_p(std::string s, auto mems) {
  return (al_is_pair(mems) && (al_equal(al_head(mems), s) || xae_t12_mem_p(s, al_tail(mems))));
}

/// Seed a string membership map from `keys` for O(N) missing-member scanning.
// local
[[nodiscard]] AlVal xae_t12_key_set(auto ks, auto m) {
  if (!al_is_pair(ks)) {
    return m;
  } else {
    return xae_t12_key_set(al_tail(ks), al_put(m, al_head(ks), true));
  }
}

/// Map-backed O(N) loop collecting uncovered singleton union members in declaration order.
// local
[[nodiscard]] AlVal xae_t12_missing_set(auto mems, auto kset, auto acc) {
  if (!al_is_pair(mems)) {
    return al_reverse(acc);
  } else if (al_has(kset, al_head(mems))) {
    return xae_t12_missing_set(al_tail(mems), kset, acc);
  } else {
    return xae_t12_missing_set(al_tail(mems), kset, al_cons(al_head(mems), acc));
  }
}

/// Members of a closed union that no `case` arm key covers, in declaration order.
[[nodiscard]] AlVal xae_t12_missing(auto mems, auto keys, auto acc) {
  return xae_t12_missing_set(mems, xae_t12_key_set(keys, AlMap{}), acc);
}

/// Collect `'member` chunks in O(N) time for singleton union formatting.
// local
[[nodiscard]] AlVal xae_t12_mems_chunks(auto mems, auto acc) {
  if (!al_is_pair(mems)) {
    return al_reverse(acc);
  } else {
    return xae_t12_mems_chunks(al_tail(mems), al_cons(al_cat("'", al_head(mems)), acc));
  }
}

/// Renders a singleton member list as the `'get | 'post` spelling used in every T12 case diagnostic.
[[nodiscard]] std::string xae_t12_mems_name(auto mems, std::string acc) {
  const auto joined = al_string_join(xae_t12_mems_chunks(mems, nullptr), " | ");
  if (al_equal(acc, "")) {
    return joined;
  } else if (al_equal(joined, "")) {
    return acc;
  } else {
    return al_cat(acc, " | ", joined);
  }
}

/// Collects the singleton member names of a closed union, or nil when any member is not a singleton (a mixed
/// union such as `(or 'ok str)` is deliberately not exhaustiveness-checked).
[[nodiscard]] AlVal xae_t12_singleton_members(auto ms, auto acc) {
  if (!al_is_pair(ms)) {
    return al_reverse(acc);
  } else if (!xae_t12_quote_type_p(al_head(ms))) {
    return nullptr;
  } else {
    const auto nm = xae_t12_singleton_name(al_head(ms));
    if (al_is_null(nm)) {
      return nullptr;
    } else {
      return xae_t12_singleton_members(al_tail(ms), al_cons(nm, acc));
    }
  }
}

/// Static type of an already-expanded annotation for the T12 audits in O(N) without re-expanding nested containers.
// local
[[nodiscard]] AlVal xae_t12_static_ty_exp(auto et, auto noms) {
  if (xae_t12_quote_type_p(et)) {
    const auto nm = xae_t12_singleton_name(et);
    if (al_is_null(nm)) {
      return nullptr;
    } else {
      return al_cons(al_sym("syms"), al_list(nm));
    }
  } else if (al_is_pair(et) && al_is_sym(al_head(et)) && (!al_is_null(al_head(et)))) {
    const auto hd = al_string_downcase(al_str(al_head(et)));
    if (al_equal(hd, "or")) {
      const auto ms = xae_t12_singleton_members(al_tail(et), nullptr);
      if (al_is_null(ms)) {
        const auto nm = xae_t12_union_nom(al_tail(et), noms);
        if (al_is_null(nm)) {
          return nullptr;
        } else {
          return al_cons(al_sym("nom"), nm);
        }
      } else {
        return al_cons(al_sym("syms"), ms);
      }
    } else if (al_equal(hd, "?") && al_is_pair(al_tail(et)) && al_is_null(al_tail(al_tail(et)))) {
      const auto in = xae_t12_static_ty_exp(al_head(al_tail(et)), noms);
      if (al_is_null(in)) {
        return nullptr;
      } else {
        return al_cons(al_sym("opt"), in);
      }
    } else if ((al_equal(hd, "list") || al_equal(hd, "vec") || al_equal(hd, "pvec")) &&
      al_is_pair(al_tail(et))) {
      const auto el = xae_t12_static_ty_exp(al_head(al_tail(et)), noms);
      if (al_is_null(el)) {
        return nullptr;
      } else {
        return al_cons(al_sym("cont"), el);
      }
    } else if (al_equal(hd, "pair") &&
      al_is_pair(al_tail(et)) &&
      al_is_pair(al_tail(al_tail(et))) &&
      al_is_null(al_tail(al_tail(al_tail(et))))) {
      const auto a = xae_t12_static_ty_exp(al_head(al_tail(et)), noms);
      const auto b = xae_t12_static_ty_exp(al_nth(int64_t{2}, et), noms);
      if (al_is_null(a) && al_is_null(b)) {
        return nullptr;
      } else {
        return al_cons(al_sym("pair"), al_cons(a, b));
      }
    } else {
      return nullptr;
    }
  } else if (al_is_sym(et) && (!al_is_null(et)) && al_has(noms, al_string_downcase(al_str(et)))) {
    return al_cons(al_sym("nom"), al_string_downcase(al_str(et)));
  } else {
    return nullptr;
  }
}

/// Static type of one annotation for the T12 audits, expanding aliases once at entry.
[[nodiscard]] AlVal xae_t12_static_ty(auto texpr, auto smap, auto tpset, auto noms) {
  return xae_t12_static_ty_exp(xae_expand_type(texpr, smap, tpset, AlMap{}, AlMap{}), noms);
}

/// First declared struct or ADT member of a closed union, so narrowing a union away is not a back door into a
/// struct value: the store seal fires on `(or Pt1 Pt2)` exactly as it does on `Pt1`.
[[nodiscard]] AlVal xae_t12_union_nom(auto ms, auto noms) {
  if (!al_is_pair(ms)) {
    return nullptr;
  } else if (al_is_sym(al_head(ms)) &&
    (!al_is_null(al_head(ms))) &&
    al_has(noms, al_string_downcase(al_str(al_head(ms))))) {
    return al_string_downcase(al_str(al_head(ms)));
  } else {
    return xae_t12_union_nom(al_tail(ms), noms);
  }
}

[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12_case_keys(auto cls, auto acc, auto dflt) {
  if (!al_is_pair(cls)) {
    return std::make_tuple(al_reverse(acc), dflt);
  } else {
    const auto cl = al_head(cls);
    if (!al_is_pair(cl)) {
      return xae_t12_case_keys(al_tail(cls), acc, dflt);
    } else {
      const auto chd = al_head(cl);
      if (al_is_sym(chd) &&
        (!al_is_null(chd)) &&
        al_truthy([&]() -> AlVal {
          const auto s = al_string_downcase(al_str(chd));
          return (al_equal(s, "else") || al_equal(s, "t"));
        }())) {
        return xae_t12_case_keys(al_tail(cls), acc, true);
      } else if (al_is_pair(chd) && al_truthy(xae_case_proper_p(chd))) {
        return xae_t12_case_keys(al_tail(cls), xae_rev_append(chd, acc), dflt);
      } else if (al_is_null(chd)) {
        return xae_t12_case_keys(al_tail(cls), acc, dflt);
      } else {
        return xae_t12_case_keys(al_tail(cls), al_cons(chd, acc), dflt);
      }
    }
  }
}

/// Rejects the `(quote s)` key spelling: `case` datums are unevaluated, so it compares against a two-element
/// list and can never match the symbol the scrutinee holds.
[[nodiscard]] AlVal xae_t12_reject_quoted_key(auto k) {
  const auto nm = xae_t12_singleton_name(k);
  return xae_raise(al_cat("Type error: case key ", xae_format_sexp(k), " never matches a symbol (case keys are unevaluated datums); write the bare key (", al_if(al_is_null(nm), [&]() { return "sym"; }, [&]() { return nm; }), ")"));
}

/// Checks each `case` key of a closed singleton-union scrutinee: non-members are unreachable and repeats are
/// duplicates, whether they repeat across arms or inside one arm's key list. `open` (a catch-all over a lone
/// singleton, matching the compiler's open dispatch) skips the reachability test but still rejects quoted
/// and repeated keys.
[[nodiscard]] AlVal xae_t12_chk_case_keys(auto keys, auto mems, auto seen, auto open) {
  if (!al_is_pair(keys)) {
    return true;
  } else {
    const auto k = al_head(keys);
    if (xae_t12_quote_type_p(k)) {
      return xae_t12_reject_quoted_key(k);
    } else if (al_truthy(open) && (!(al_is_sym(k) && (!al_is_null(k))))) {
      return xae_t12_chk_case_keys(al_tail(keys), mems, seen, open);
    } else if (!(al_is_sym(k) && (!al_is_null(k)))) {
      return xae_raise(al_cat("Type error: unreachable case arm key ", xae_format_sexp(k), ": not a member of ", xae_t12_mems_name(mems, "")));
    } else if (al_has(seen, al_string_downcase(al_str(k)))) {
      return xae_raise(al_cat("Type error: duplicate case arm key '", al_string_downcase(al_str(k))));
    } else if ((!al_truthy(open)) && (!(xae_t12_mem_p(al_string_downcase(al_str(k)), mems)))) {
      return xae_raise(al_cat("Type error: unreachable case arm key '", al_string_downcase(al_str(k)), ": not a member of ", xae_t12_mems_name(mems, "")));
    } else {
      return xae_t12_chk_case_keys(
        al_tail(keys),
        mems,
        al_put(seen, al_string_downcase(al_str(k)), true),
        open
      );
    }
  }
}

/// Lowercase names of the collected `case` keys, for the coverage comparison against the union's members.
[[nodiscard]] AlVal xae_t12_key_names(auto keys, auto acc) {
  if (!al_is_pair(keys)) {
    return al_reverse(acc);
  } else {
    return xae_t12_key_names(
      al_tail(keys),
      al_cons(al_string_downcase(al_str(al_head(keys))), acc)
    );
  }
}

/// Full static audit of one `case` over a closed singleton union: key legality, then coverage when no default arm
/// absorbs the remaining members. Declared 2+ member unions (`inf` = nil) keep reachability under a catch-all,
/// while narrowed/inferred unions (`inf` = t) and lone singletons get the open scan.
[[nodiscard]] AlVal xae_t12_chk_case_arms(auto mems, auto cls, bool inf) {
  const auto [keys, dflt] = xae_t12_case_keys(cls, nullptr, nullptr);
  (void)(xae_t12_chk_case_keys(
    keys,
    mems,
    AlMap{},
    al_and(
      dflt,
      [&]() -> AlVal {
        return al_or(inf, [&]() -> AlVal { return (!al_is_pair(al_tail(mems))); });
      }
    )
  ));
  if (al_truthy(dflt)) {
    return true;
  } else {
    const auto miss = xae_t12_missing(mems, xae_t12_key_names(keys, nullptr), nullptr);
    if (al_is_null(miss)) {
      return true;
    } else {
      return xae_raise(al_cat("Type error: non-exhaustive case over ", xae_t12_mems_name(mems, ""), ": missing ", xae_t12_mems_name(miss, "")));
    }
  }
}

/// Looks up the audited static type a name carries in the current scope, or nil for anything untracked.
[[nodiscard]] AlVal xae_t12_env_ty(auto x, auto env) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    return al_get(env, al_string_downcase(al_str(x)));
  } else {
    return nullptr;
  }
}

/// Drops one member name from a closed singleton member list.
[[nodiscard]] AlVal xae_t12_drop_mem(std::string nm, auto mems, auto acc) {
  if (!al_is_pair(mems)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(mems), nm)) {
    return xae_t12_drop_mem(nm, al_tail(mems), acc);
  } else {
    return xae_t12_drop_mem(nm, al_tail(mems), al_cons(al_head(mems), acc));
  }
}

/// Extracts `(var-key . sym-name)` from an `(eq x 's)` / `(equal 's x)` test, else nil.
[[nodiscard]] AlVal xae_t12_eq_pair(auto args) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args))))) {
    return nullptr;
  } else {
    const auto a = al_head(args);
    const auto b = al_head(al_tail(args));
    const auto an = al_if(xae_t12_quote_type_p(a), [&]() { return xae_t12_singleton_name(a); }, [&]() { return nullptr; });
    const auto bn = al_if(xae_t12_quote_type_p(b), [&]() { return xae_t12_singleton_name(b); }, [&]() { return nullptr; });
    if (al_is_null(an) && (!al_is_null(bn)) && al_is_sym(a) && (!al_is_null(a))) {
      return al_cons(al_string_downcase(al_str(a)), bn);
    } else if (al_is_null(bn) && (!al_is_null(an)) && al_is_sym(b) && (!al_is_null(b))) {
      return al_cons(al_string_downcase(al_str(b)), an);
    } else {
      return nullptr;
    }
  }
}

/// Narrows a closed singleton union (or optional wrapper around one) under an equality test and branch polarity.
[[nodiscard]] AlVal xae_t12_narrow_sym_ty(auto ty, std::string nm, bool pol) {
  if (!al_is_pair(ty)) {
    return ty;
  } else if (al_eq(al_head(ty), al_sym("opt"))) {
    const auto in = xae_t12_narrow_sym_ty(al_tail(ty), nm, pol);
    if (pol) {
      return in;
    } else if (al_is_null(in)) {
      return nullptr;
    } else {
      return al_cons(al_sym("opt"), in);
    }
  } else if (al_eq(al_head(ty), al_sym("syms")) || al_eq(al_head(ty), al_sym("syms-inf"))) {
    const auto ms = al_tail(ty);
    if (pol) {
      if (xae_t12_mem_p(nm, ms)) {
        return al_cons(al_sym("syms-inf"), al_list(nm));
      } else {
        return ty;
      }
    } else {
      const auto rest = xae_t12_drop_mem(nm, ms, nullptr);
      if (al_is_null(rest)) {
        return ty;
      } else {
        return al_cons(al_sym("syms-inf"), rest);
      }
    }
  } else {
    return ty;
  }
}

/// Collect the proper prefix of `cs` in reverse order into `acc` without crashing on improper lists.
// local
[[nodiscard]] AlVal xae_t12_rev_prefix(auto cs, auto acc) {
  if (!al_is_pair(cs)) {
    return acc;
  } else {
    return xae_t12_rev_prefix(al_tail(cs), al_cons(al_head(cs), acc));
  }
}

/// Push reversed operand list `rcs` onto `stk` tagged with polarity `pol`.
// local
[[nodiscard]] AlVal xae_t12_push_pol(auto rcs, bool pol, auto stk) {
  if (al_is_null(rcs)) {
    return stk;
  } else {
    return xae_t12_push_pol(al_tail(rcs), pol, al_cons(al_cons(al_head(rcs), pol), stk));
  }
}

/// Explicit-stack worker applying flow-sensitive narrowing for `if`/`cond`/`and`/`or`/`not`/`null`/`eq`/`equal`.
// local
[[nodiscard]] AlVal xae_t12_narrow_work(auto stk, auto env) {
  if (al_is_null(stk) || (al_len(env) == int64_t{0})) {
    return env;
  } else {
    const auto cond_e = al_head(al_head(stk));
    const auto pol = al_tail(al_head(stk));
    const auto rest = al_tail(stk);
    if (al_is_sym(cond_e) && (!al_is_null(cond_e))) {
      const auto k = al_string_downcase(al_str(cond_e));
      const auto ty = al_get(env, k);
      return xae_t12_narrow_work(
        rest,
        al_if((al_truthy(pol) && al_is_pair(ty) && al_eq(al_head(ty), al_sym("opt"))), [&]() { return al_put(env, k, al_tail(ty)); }, [&]() { return env; })
      );
    } else if (!(al_is_pair(cond_e) && al_is_sym(al_head(cond_e)) && (!al_is_null(al_head(cond_e))))) {
      return xae_t12_narrow_work(rest, env);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(cond_e)));
      const auto args = al_tail(cond_e);
      if (al_has(env, hn)) {
        return xae_t12_narrow_work(rest, env);
      } else if (al_equal(hn, "not") && al_is_pair(args) && al_is_null(al_tail(al_tail(cond_e)))) {
        return xae_t12_narrow_work(al_cons(al_cons(al_head(args), (!al_truthy(pol))), rest), env);
      } else if (al_equal(hn, "and") && al_truthy(pol)) {
        return xae_t12_narrow_work(
          xae_t12_push_pol(xae_t12_rev_prefix(args, nullptr), true, rest),
          env
        );
      } else if (al_equal(hn, "or") && (!al_truthy(pol))) {
        return xae_t12_narrow_work(
          xae_t12_push_pol(xae_t12_rev_prefix(args, nullptr), false, rest),
          env
        );
      } else if (al_equal(hn, "null") &&
        al_is_pair(args) &&
        al_is_null(al_tail(args)) &&
        al_is_sym(al_head(args)) &&
        (!al_is_null(al_head(args)))) {
        const auto k = al_string_downcase(al_str(al_head(args)));
        const auto ty = al_get(env, k);
        return xae_t12_narrow_work(
          rest,
          al_if(((!al_truthy(pol)) && al_is_pair(ty) && al_eq(al_head(ty), al_sym("opt"))), [&]() { return al_put(env, k, al_tail(ty)); }, [&]() { return env; })
        );
      } else if (al_equal(hn, "eq") || al_equal(hn, "equal")) {
        const auto pr = xae_t12_eq_pair(args);
        if (al_is_null(pr)) {
          return xae_t12_narrow_work(rest, env);
        } else {
          const auto ty = al_get(env, al_head(pr));
          return xae_t12_narrow_work(
            rest,
            al_if(al_is_null(ty), [&]() { return env; }, [&]() { return al_put(env, al_head(pr), xae_t12_narrow_sym_ty(ty, al_tail(pr), al_truthy(pol))); })
          );
        }
      } else {
        return xae_t12_narrow_work(rest, env);
      }
    }
  }
}

/// Applies flow-sensitive narrowing for unshadowed `if` / `cond` / `and` / `or` / `not` / `null` / `eq` / `equal` to `env`.
[[nodiscard]] AlVal xae_t12_narrow_env(auto cond_e, bool pol, auto env) {
  if (al_len(env) == int64_t{0}) {
    return env;
  } else {
    return xae_t12_narrow_work(al_list(al_cons(cond_e, pol)), env);
  }
}

/// Finds the parameter index whose raw type equals generic type parameter `tp`, or -1.
[[nodiscard]] int64_t xae_t12_find_tparam_idx(auto ptys, std::string tp, int64_t idx) {
  if (!al_is_pair(ptys)) {
    return int64_t{-1};
  } else if (al_is_sym(al_head(ptys)) &&
    (!al_is_null(al_head(ptys))) &&
    al_equal(al_string_downcase(al_str(al_head(ptys))), tp)) {
    return idx;
  } else {
    return xae_t12_find_tparam_idx(al_tail(ptys), tp, al_fx_add(idx, int64_t{1}));
  }
}

/// Resolves the audited static type of a scrutinee expression: a local variable, unshadowed container read,
/// or unshadowed annotated/generic call.
[[nodiscard]] AlVal xae_t12_expr_ty(auto e, auto env, auto fsigs, auto smap, auto noms) {
  if (al_is_sym(e) && (!al_is_null(e))) {
    return al_get(env, al_string_downcase(al_str(e)));
  } else if (!(al_is_pair(e) && al_is_sym(al_head(e)) && (!al_is_null(al_head(e))))) {
    return nullptr;
  } else {
    const auto hn = al_string_downcase(al_str(al_head(e)));
    const auto args = al_tail(e);
    if (al_has(env, hn)) {
      return nullptr;
    } else if (al_equal(hn, "car") && al_is_pair(args) && al_is_null(al_tail(args))) {
      const auto ct = xae_t12_expr_ty(al_head(args), env, fsigs, smap, noms);
      if (al_is_pair(ct) && al_eq(al_head(ct), al_sym("cont"))) {
        return al_tail(ct);
      } else if (al_is_pair(ct) && al_eq(al_head(ct), al_sym("pair"))) {
        return al_head(al_tail(ct));
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "cdr") && al_is_pair(args) && al_is_null(al_tail(args))) {
      const auto ct = xae_t12_expr_ty(al_head(args), env, fsigs, smap, noms);
      if (al_is_pair(ct) && al_eq(al_head(ct), al_sym("pair"))) {
        return al_tail(al_tail(ct));
      } else {
        return nullptr;
      }
    } else if ((al_equal(hn, "vec-ref") || al_equal(hn, "pvec-ref") || al_equal(hn, "at")) &&
      al_is_pair(args)) {
      const auto ct = xae_t12_expr_ty(al_head(args), env, fsigs, smap, noms);
      if (al_is_pair(ct) && al_eq(al_head(ct), al_sym("cont"))) {
        return al_tail(ct);
      } else {
        return nullptr;
      }
    } else if (al_equal(hn, "nth") && al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto ct = xae_t12_expr_ty(al_head(al_tail(args)), env, fsigs, smap, noms);
      if (al_is_pair(ct) && al_eq(al_head(ct), al_sym("cont"))) {
        return al_tail(ct);
      } else {
        return nullptr;
      }
    } else if (al_has(fsigs, hn)) {
      const auto sig = al_get(fsigs, hn);
      const auto tpset = al_at_c<0>(sig);
      const auto ptys = al_at_c<1>(sig);
      const auto rty = al_at_c<2>(sig);
      if (al_is_null(rty)) {
        return nullptr;
      } else if (al_is_sym(rty) && al_has(tpset, al_string_downcase(al_str(rty)))) {
        const auto ix = xae_t12_find_tparam_idx(ptys, al_string_downcase(al_str(rty)), int64_t{0});
        if ((ix >= int64_t{0}) && (ix < xae_proper_list_len_loop(args, int64_t{0}))) {
          return xae_t12_expr_ty(al_nth(ix, args), env, fsigs, smap, noms);
        } else {
          return nullptr;
        }
      } else {
        return xae_t12_static_ty(rty, smap, tpset, noms);
      }
    } else {
      return nullptr;
    }
  }
}

/// Collects raw parameter/return types of top-level function definitions for call-return auditing.
[[nodiscard]] AlVal xae_t12_collect_fsigs(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f))))) {
      return xae_t12_collect_fsigs(al_tail(forms), acc);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if ((al_equal(hn, "progn") || al_equal(hn, "module")) && al_truthy(xae_case_proper_p(f))) {
        return xae_t12_collect_fsigs(al_tail(forms), xae_t12_collect_fsigs(al_tail(f), acc));
      } else if (al_equal(hn, "__xa_mod_top") && (xae_proper_list_len_loop(f, int64_t{0}) >= int64_t{3})) {
        return xae_t12_collect_fsigs(
          al_tail(forms),
          xae_t12_collect_fsigs(al_list(al_nth(int64_t{2}, f)), acc)
        );
      } else if ((al_equal(hn, "def") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "defun-local")) &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f)))) {
        const auto hinfo = xae_parse_fn_hdr(al_head(al_tail(f)));
        const auto fnm = al_string_downcase(al_str(al_at_c<0>(hinfo)));
        const auto tpset = al_at_c<2>(hinfo);
        const auto ptys = xae_t12_raw_param_tys(al_nth(int64_t{2}, f), nullptr);
        const auto rest = al_tail(al_tail(al_tail(f)));
        const auto rty = [&]() -> AlVal {
          if (al_is_pair(rest) &&
            al_is_sym(al_head(rest)) &&
            al_equal(al_string_downcase(al_str(al_head(rest))), "->") &&
            al_is_pair(al_tail(rest))) {
            return al_head(al_tail(rest));
          } else {
            return nullptr;
          }
        }();
        return xae_t12_collect_fsigs(
          al_tail(forms),
          al_put(acc, fnm, std::vector<AlVal>{tpset, ptys, rty})
        );
      } else {
        return xae_t12_collect_fsigs(al_tail(forms), acc);
      }
    }
  }
}

/// Extracts raw parameter type expressions (nil for untyped params) in positional order.
[[nodiscard]] AlVal xae_t12_raw_param_tys(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xae_t12_raw_param_tys(
      al_tail(ps),
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_head(al_tail(p)); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Walks a list of expressions for the T12 static audits.
[[nodiscard]] AlVal xae_t12_walk_list(auto xs, auto env, auto noms, auto smap, auto fsigs) {
  if (al_is_pair(xs)) {
    (void)(xae_t12_walk(al_head(xs), env, noms, smap, fsigs));
    return xae_t12_walk_list(al_tail(xs), env, noms, smap, fsigs);
  } else {
    return true;
  }
}

/// Records one typed binder's audited static type, forgetting any outer name it shadows.
[[nodiscard]] AlVal xae_t12_bind_one(auto p, auto env, auto noms, auto smap, auto tpset) {
  if (al_is_sym(p) && (!al_is_null(p))) {
    return al_put(env, al_string_downcase(al_str(p)), nullptr);
  } else if (al_is_pair(p) &&
    al_is_sym(al_head(p)) &&
    (!al_is_null(al_head(p))) &&
    al_is_pair(al_tail(p))) {
    return al_put(env, al_string_downcase(al_str(al_head(p))), xae_t12_static_ty(al_head(al_tail(p)), smap, tpset, noms));
  } else {
    return env;
  }
}

/// Extends a scope with every binder of a parameter or binder list, typed entries included.
[[nodiscard]] AlVal xae_t12_bind_params(auto ps, auto env, auto noms, auto smap, auto tpset) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    return xae_t12_bind_params(
      al_tail(ps),
      xae_t12_bind_one(al_head(ps), env, noms, smap, tpset),
      noms,
      smap,
      tpset
    );
  }
}

/// Audits a `def`/`def-`/`defun`/`defun-local` body under a scope built from its typed parameters.
[[nodiscard]] AlVal xae_t12_walk_def(auto args, auto env, auto noms, auto smap, auto fsigs) {
  if ((!al_is_pair(args)) || (!al_is_pair(al_tail(args)))) {
    return true;
  } else {
    const auto hinfo = xae_parse_fn_hdr(al_head(args));
    const auto tpset = al_at_c<2>(hinfo);
    return xae_t12_walk_list(
      al_tail(al_tail(args)),
      xae_t12_bind_params(al_head(al_tail(args)), env, noms, smap, tpset),
      noms,
      smap,
      fsigs
    );
  }
}

/// Audits a `lambda` body under a scope extended with its own binders.
[[nodiscard]] AlVal xae_t12_walk_lambda(auto args, auto env, auto noms, auto smap, auto fsigs) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    return xae_t12_walk_list(
      al_tail(args),
      xae_t12_bind_params(al_head(args), env, noms, smap, AlMap{}),
      noms,
      smap,
      fsigs
    );
  }
}

/// Audits `let` / `let*` / `par-let`: sequential scope for `let*`, parallel scope for `let`/`par-let`.
[[nodiscard]] AlVal xae_t12_walk_let(auto hn, auto args, auto env, auto noms, auto smap, auto fsigs) {
  if (!al_is_pair(args)) {
    return true;
  } else if (al_equal(hn, "let*")) {
    return xae_t12_walk_letstar_bnds(al_head(args), al_tail(args), env, noms, smap, fsigs);
  } else {
    (void)(xae_t12_walk_bnd_inits(al_head(args), env, noms, smap, fsigs));
    return xae_t12_walk_list(
      al_tail(args),
      xae_t12_bind_bnds(al_head(args), env, noms, smap),
      noms,
      smap,
      fsigs
    );
  }
}

/// Walks `let*` bindings sequentially so each binding's static type is visible to later initializers.
[[nodiscard]] AlVal xae_t12_walk_letstar_bnds(auto bnds, auto body, auto env, auto noms, auto smap, auto fsigs) {
  if (!al_is_pair(bnds)) {
    return xae_t12_walk_list(body, env, noms, smap, fsigs);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b)) {
      (void)(xae_t12_walk_list(al_tail(b), env, noms, smap, fsigs));
    } else {
      (void)(true);
    }
    return xae_t12_walk_letstar_bnds(
      al_tail(bnds),
      body,
      al_if(al_is_pair(b), [&]() { return xae_t12_bind_one(al_head(b), env, noms, smap, AlMap{}); }, [&]() { return env; }),
      noms,
      smap,
      fsigs
    );
  }
}

/// Walks the initializer expressions of a binding list.
[[nodiscard]] AlVal xae_t12_walk_bnd_inits(auto bnds, auto env, auto noms, auto smap, auto fsigs) {
  if (!al_is_pair(bnds)) {
    return true;
  } else {
    if (al_is_pair(al_head(bnds))) {
      (void)(xae_t12_walk_list(al_tail(al_head(bnds)), env, noms, smap, fsigs));
    } else {
      (void)(true);
    }
    return xae_t12_walk_bnd_inits(al_tail(bnds), env, noms, smap, fsigs);
  }
}

/// Extends a scope with every binding-list left-hand side, typed `(x T)` forms included.
[[nodiscard]] AlVal xae_t12_bind_bnds(auto bnds, auto env, auto noms, auto smap) {
  if (!al_is_pair(bnds)) {
    return env;
  } else {
    return xae_t12_bind_bnds(
      al_tail(bnds),
      al_if(al_is_pair(al_head(bnds)), [&]() { return xae_t12_bind_one(al_head(al_head(bnds)), env, noms, smap, AlMap{}); }, [&]() { return env; }),
      noms,
      smap
    );
  }
}

/// Audits `bind` / `mv-let`: the producer in the outer scope, the body under the extended one.
[[nodiscard]] AlVal xae_t12_walk_bind(auto args, auto env, auto noms, auto smap, auto fsigs) {
  if ((!al_is_pair(args)) || (!al_is_pair(al_tail(args)))) {
    return true;
  } else {
    (void)(xae_t12_walk(al_head(al_tail(args)), env, noms, smap, fsigs));
    return xae_t12_walk_list(
      al_tail(al_tail(args)),
      xae_t12_bind_params(al_head(args), env, noms, smap, AlMap{}),
      noms,
      smap,
      fsigs
    );
  }
}

/// Walks only the bodies of clause lists whose binders this audit does not model, with a cleared scope so a
/// pattern variable can never be mistaken for an outer binding.
[[nodiscard]] AlVal xae_t12_walk_cl_bodies(auto cls, auto env, auto noms, auto smap, auto fsigs, bool clear) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    if (al_is_pair(al_head(cls))) {
      (void)(xae_t12_walk_list(
        al_tail(al_head(cls)),
        al_if(clear, [&]() { return AlMap{}; }, [&]() { return env; }),
        noms,
        smap,
        fsigs
      ));
    } else {
      (void)(true);
    }
    return xae_t12_walk_cl_bodies(al_tail(cls), env, noms, smap, fsigs, clear);
  }
}

/// Audits `if` with flow-sensitive narrowing on both branches without re-traversing nested `and`/`or` tests.
[[nodiscard]] AlVal xae_t12_walk_if(auto args, auto env, auto noms, auto smap, auto fsigs) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    const auto c = al_head(args);
    const auto has_t = al_is_pair(al_tail(args));
    const auto has_f = al_is_pair(al_tail(al_tail(args)));
    const auto m_t = al_and(has_t, [&]() -> AlVal { return xae_t12_sc_match_p(c, true, env); });
    const auto m_f = al_and(
      (!al_truthy(m_t)),
      [&]() -> AlVal {
        return al_and(has_f, [&]() -> AlVal { return xae_t12_sc_match_p(c, false, env); });
      }
    );
    if (al_truthy(m_t)) {
      const auto et = xae_t12_walk_narrow(c, true, env, noms, smap, fsigs);
      (void)(xae_t12_walk(al_head(al_tail(args)), et, noms, smap, fsigs));
      if (al_truthy(has_f)) {
        return xae_t12_walk(
          al_nth(int64_t{2}, args),
          xae_t12_narrow_env(c, false, env),
          noms,
          smap,
          fsigs
        );
      } else {
        return true;
      }
    } else if (al_truthy(m_f)) {
      const auto ef = xae_t12_walk_narrow(c, false, env, noms, smap, fsigs);
      if (al_truthy(has_t)) {
        (void)(xae_t12_walk(
          al_head(al_tail(args)),
          xae_t12_narrow_env(c, true, env),
          noms,
          smap,
          fsigs
        ));
      } else {
        (void)(true);
      }
      return xae_t12_walk(al_nth(int64_t{2}, args), ef, noms, smap, fsigs);
    } else {
      (void)(xae_t12_walk(c, env, noms, smap, fsigs));
      if (al_truthy(has_t)) {
        (void)(xae_t12_walk(
          al_head(al_tail(args)),
          xae_t12_narrow_env(c, true, env),
          noms,
          smap,
          fsigs
        ));
      } else {
        (void)(true);
      }
      if (al_truthy(has_f)) {
        return xae_t12_walk(
          al_nth(int64_t{2}, args),
          xae_t12_narrow_env(c, false, env),
          noms,
          smap,
          fsigs
        );
      } else {
        return true;
      }
    }
  }
}

/// Audits `cond` clauses sequentially, propagating negated test narrowings in O(N) without re-traversing `and`/`or`.
[[nodiscard]] AlVal xae_t12_walk_cond(auto cls, auto env, auto noms, auto smap, auto fsigs) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    const auto more = al_is_pair(al_tail(cls));
    if (!al_is_pair(cl)) {
      return xae_t12_walk_cond(al_tail(cls), env, noms, smap, fsigs);
    } else {
      const auto test = al_head(cl);
      const auto has_b = al_is_pair(al_tail(cl));
      const auto m_t = al_and(has_b, [&]() -> AlVal { return xae_t12_sc_match_p(test, true, env); });
      const auto m_f = al_and(
        (!al_truthy(m_t)),
        [&]() -> AlVal {
          return al_and(more, [&]() -> AlVal { return xae_t12_sc_match_p(test, false, env); });
        }
      );
      if (al_truthy(m_t)) {
        const auto et = xae_t12_walk_narrow(test, true, env, noms, smap, fsigs);
        (void)(xae_t12_walk_list(al_tail(cl), et, noms, smap, fsigs));
        if (al_truthy(more)) {
          return xae_t12_walk_cond(al_tail(cls), xae_t12_narrow_env(test, false, env), noms, smap, fsigs);
        } else {
          return true;
        }
      } else if (al_truthy(m_f)) {
        const auto ef = xae_t12_walk_narrow(test, false, env, noms, smap, fsigs);
        if (al_truthy(has_b)) {
          (void)(xae_t12_walk_list(al_tail(cl), xae_t12_narrow_env(test, true, env), noms, smap, fsigs));
        } else {
          (void)(true);
        }
        return xae_t12_walk_cond(al_tail(cls), ef, noms, smap, fsigs);
      } else {
        (void)(xae_t12_walk(test, env, noms, smap, fsigs));
        if (al_truthy(has_b)) {
          (void)(xae_t12_walk_list(al_tail(cl), xae_t12_narrow_env(test, true, env), noms, smap, fsigs));
        } else {
          (void)(true);
        }
        if (al_truthy(more)) {
          return xae_t12_walk_cond(al_tail(cls), xae_t12_narrow_env(test, false, env), noms, smap, fsigs);
        } else {
          return true;
        }
      }
    }
  }
}

/// Audits one `case`: its scrutinee, the arm keys when the scrutinee has a closed singleton-union type, and
/// every arm body.
[[nodiscard]] AlVal xae_t12_walk_case(auto args, auto env, auto noms, auto smap, auto fsigs) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    const auto ty = xae_t12_expr_ty(al_head(args), env, fsigs, smap, noms);
    (void)(xae_t12_walk(al_head(args), env, noms, smap, fsigs));
    if (al_is_pair(ty) && al_eq(al_head(ty), al_sym("syms"))) {
      (void)(xae_t12_chk_case_arms(al_tail(ty), al_tail(args), false));
    } else if (al_is_pair(ty) && al_eq(al_head(ty), al_sym("syms-inf"))) {
      (void)(xae_t12_chk_case_arms(al_tail(ty), al_tail(args), true));
    } else {
      (void)(true);
    }
    return xae_t12_walk_cl_bodies(al_tail(args), env, noms, smap, fsigs, false);
  }
}

/// Statically rejects `(vec-set s i v)` / `(put s i v)` on a value whose static type is a declared struct or
/// ADT (a closed union with such a member included): structs are vectors at run time, so the write would reach
/// a field slot past its declared type and its invariant.  The seal is unconditional, matching the compiler,
/// `alien-verify` and `alien-lean`.
[[nodiscard]] AlVal xae_t12_walk_store(auto op, auto args, auto env, auto noms, auto smap, auto fsigs) {
  const auto ty = al_if(al_is_pair(args), [&]() { return xae_t12_env_ty(al_head(args), env); }, [&]() { return nullptr; });
  if (al_is_pair(ty) && al_eq(al_head(ty), al_sym("nom"))) {
    (void)(xae_raise(al_cat("Type error: ", al_cat(op, al_cat(" on a value of struct or ADT type ", al_cat(al_tail(ty), " is not allowed (it would bypass that type's declared field invariants)"))))));
  } else {
    (void)(true);
  }
  return xae_t12_walk_list(args, env, noms, smap, fsigs);
}

/// True when `e` is an unshadowed `and` (for `pol = t`) or `or` (for `pol = nil`) short-circuit form.
// local
[[nodiscard]] bool xae_t12_sc_match_p(auto e, bool pol, auto env) {
  return (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e))) &&
    al_truthy([&]() -> AlVal {
      const auto hn = al_string_downcase(al_str(al_head(e)));
      return (al_equal(hn, (pol ? "and" : "or")) && (!(al_has(env, hn))));
    }()));
}

/// Audits `e` and computes its `pol`-narrowed scope in one O(N) pass without re-traversing nested `and`/`or`.
// local
[[nodiscard]] AlVal xae_t12_walk_narrow(auto e, bool pol, auto env, auto noms, auto smap, auto fsigs) {
  if (xae_t12_sc_match_p(e, pol, env)) {
    return xae_t12_walk_sc_env(al_tail(e), pol, env, noms, smap, fsigs, true);
  } else {
    (void)(xae_t12_walk(e, env, noms, smap, fsigs));
    return xae_t12_narrow_env(e, pol, env);
  }
}

/// Walks short-circuit `and`/`or` operands once, computing the final narrowed scope only when `need-env` is true.
// local
[[nodiscard]] AlVal xae_t12_walk_sc_env(auto args, bool pol, auto env, auto noms, auto smap, auto fsigs, bool need_env) {
  if (!al_is_pair(args)) {
    return env;
  } else if (!al_is_pair(al_tail(args))) {
    if (need_env) {
      return xae_t12_walk_narrow(al_head(args), pol, env, noms, smap, fsigs);
    } else {
      (void)(xae_t12_walk(al_head(args), env, noms, smap, fsigs));
      return env;
    }
  } else {
    return xae_t12_walk_sc_env(
      al_tail(args),
      pol,
      xae_t12_walk_narrow(al_head(args), pol, env, noms, smap, fsigs),
      noms,
      smap,
      fsigs,
      need_env
    );
  }
}

/// Audits short-circuit `and` / `or` operands sequentially, propagating truthy or falsy narrowings forward.
[[nodiscard]] AlVal xae_t12_walk_sc(auto args, bool pol, auto env, auto noms, auto smap, auto fsigs) {
  (void)(xae_t12_walk_sc_env(args, pol, env, noms, smap, fsigs, false));
  return true;
}

/// Walks one expression for the Wave-T12 static audits, threading the scope of names whose static type is a
/// closed singleton union or a declared struct/ADT.
[[nodiscard]] AlVal xae_t12_walk(auto e, auto env, auto noms, auto smap, auto fsigs) {
  if (!al_is_pair(e)) {
    return true;
  } else if (!(al_is_sym(al_head(e)) && (!al_is_null(al_head(e))))) {
    return xae_t12_walk_list(e, env, noms, smap, fsigs);
  } else {
    const auto hn = al_string_downcase(al_str(al_head(e)));
    const auto args = al_tail(e);
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, "quasiquote")) {
      return true;
    } else if (al_equal(hn, "pack-dyn")) {
      if (al_is_pair(args) && al_is_pair(al_tail(args))) {
        return xae_t12_walk(al_head(al_tail(args)), env, noms, smap, fsigs);
      } else {
        return true;
      }
    } else if (al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local")) {
      return xae_t12_walk_def(args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "lambda")) {
      return xae_t12_walk_lambda(args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
      return xae_t12_walk_let(hn, args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
      return xae_t12_walk_bind(args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "if")) {
      return xae_t12_walk_if(args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "cond")) {
      return xae_t12_walk_cond(args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "and") && (!(al_has(env, "and")))) {
      return xae_t12_walk_sc(args, true, env, noms, smap, fsigs);
    } else if (al_equal(hn, "or") && (!(al_has(env, "or")))) {
      return xae_t12_walk_sc(args, false, env, noms, smap, fsigs);
    } else if (al_equal(hn, "case")) {
      return xae_t12_walk_case(args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "vec-set")) {
      return xae_t12_walk_store("vec-set", args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "put")) {
      return xae_t12_walk_store("put", args, env, noms, smap, fsigs);
    } else if (al_equal(hn, "match")) {
      if (al_is_pair(args)) {
        (void)(xae_t12_walk(al_head(args), env, noms, smap, fsigs));
      } else {
        (void)(true);
      }
      return xae_t12_walk_cl_bodies(al_tail(args), env, noms, smap, fsigs, true);
    } else if (al_equal(hn, "recv-match")) {
      return xae_t12_walk_cl_bodies(args, env, noms, smap, fsigs, true);
    } else if (al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type") ||
      al_equal(hn, "trait") ||
      al_equal(hn, "export") ||
      al_equal(hn, "import") ||
      al_equal(hn, "defmacro")) {
      return true;
    } else {
      return xae_t12_walk_list(args, env, noms, smap, fsigs);
    }
  }
}

/// Collects the lowercase names of every declared struct and ADT: the Wave-T12 struct-write seal is
/// unconditional, so a `vec-set` into any value whose static type is a declared `struct` or `data` type is
/// rejected here exactly as the compiler, `alien-verify` and `alien-lean` reject it, whether or not the
/// declaration carries a refinement field invariant.
[[nodiscard]] AlVal xae_t12_collect_noms(auto forms, auto acc, auto smap) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f))))) {
      return xae_t12_collect_noms(al_tail(forms), acc, smap);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if ((al_equal(hn, "progn") || al_equal(hn, "module")) && al_truthy(xae_case_proper_p(f))) {
        return xae_t12_collect_noms(al_tail(forms), xae_t12_collect_noms(al_tail(f), acc, smap), smap);
      } else if (al_equal(hn, "__xa_mod_top") && (xae_proper_list_len_loop(f, int64_t{0}) >= int64_t{3})) {
        return xae_t12_collect_noms(
          al_tail(forms),
          xae_t12_collect_noms(al_list(al_nth(int64_t{2}, f)), acc, smap),
          smap
        );
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct") || al_equal(hn, "data")) &&
        al_is_pair(al_tail(f))) {
        return xae_t12_collect_noms(al_tail(forms), xae_t12_add_nom(al_head(al_tail(f)), acc), smap);
      } else {
        return xae_t12_collect_noms(al_tail(forms), acc, smap);
      }
    }
  }
}

/// Records one declaration header's lowercase type name, accepting both plain and generic `(Name T ...)` headers.
[[nodiscard]] AlVal xae_t12_add_nom(auto hdr, auto acc) {
  if (al_is_sym(hdr) && (!al_is_null(hdr))) {
    return al_put(acc, al_string_downcase(al_str(hdr)), true);
  } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
    return al_put(acc, al_string_downcase(al_str(al_head(hdr))), true);
  } else {
    return acc;
  }
}

/// Node budget of the free-variable scan of an alias predicate; a predicate past the budget is accepted, so
/// the check never turns a pathological but legal predicate into an evaluation error.  Mirrors
/// `xa-ref-fv-lim` in `src/xa_comp_refine.aln`.
[[nodiscard]] AlVal xae_t12_fv_lim() {
  return int64_t{2048};
}

/// Binding and clause special forms the free-variable scan models exactly: their binders extend the scope and only
/// their expression positions are scanned (a `case` key and a `match` pattern are data). Mirrors the compiler's
/// `xa-ref-fv-binder-head-p` in `src/xa_comp_refine.aln`.
[[nodiscard]] bool xae_t12_fv_binder_head_p(std::string s) {
  return (al_equal(s, "let") ||
    al_equal(s, "let*") ||
    al_equal(s, "lambda") ||
    al_equal(s, "par-let") ||
    al_equal(s, "bind") ||
    al_equal(s, "mv-let") ||
    al_equal(s, "if-some") ||
    al_equal(s, "when-some") ||
    al_equal(s, "if-match") ||
    al_equal(s, "when-match") ||
    al_equal(s, "case") ||
    al_equal(s, "match") ||
    al_equal(s, "recv-match") ||
    al_equal(s, "cond"));
}

/// Heads whose sub-expression the scan skips: `quote` and a vector literal, whose data are not expressions (a `quasiquote`
/// template is data too, but its holes are code: `xae-t12-qq-code`). Every other form has all of its arguments scanned,
/// so an unmodelled binder fails closed instead of waving the whole predicate through (a `case` or `match` anywhere in
/// it used to let `(case p ((0) t) (t (= p y)))` read the use site's `y`).
[[nodiscard]] bool xae_t12_fv_opaque_head_p(std::string s) {
  return (al_equal(s, "quote") || al_equal(s, "__xa_vec_lit"));
}

/// True for a well-formed `(quasiquote T)` form. Mirrors the compiler's `xa-ref-qq-form-p`.
[[nodiscard]] bool xae_t12_qq_form_p(auto e) {
  return (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e))) &&
    al_equal(al_string_downcase(al_str(al_head(e))), "quasiquote") &&
    al_is_pair(al_tail(e)) &&
    al_is_null(al_tail(al_tail(e))));
}

/// The code of a `(quasiquote T)` form: the operands of its depth-0 `,` / `,@` holes, or nil for a malformed form. Every
/// other part of `T` is data, never a reference, a call or a `lambda`. Mirrors the compiler's `xa-ref-qq-code`.
[[nodiscard]] AlVal xae_t12_qq_code(auto e) {
  if (xae_t12_qq_form_p(e)) {
    return xae_t12_qq_holes(al_list(al_cons(al_head(al_tail(e)), int64_t{0})), nullptr);
  } else {
    return nullptr;
  }
}

/// Collects the operands of the depth-0 holes of the templates on a `(template . depth)` worklist with the nesting depth
/// `xae-eval-qq` tracks: a nested backquote deepens a template, a hole at a positive depth only shallows it, and each
/// element of a vector literal is a template of its own, whether the reader gave it as a vector (`` `#(a ,y) ``, how
/// alien-eval reads `#(...)`) or as an `__xa_vec_lit` list. Mirrors the compiler's `xa-chk-push-qq-unq-raw`: dropping a
/// vector's holes let a free `y`, a captured `even-p` and a self-naming alias through every static check.
[[nodiscard]] AlVal xae_t12_qq_holes(auto stk, auto acc) {
  if (!al_is_pair(stk)) {
    return acc;
  } else {
    const auto e = al_head(al_head(stk));
    const auto d = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    const auto hs = al_if((al_is_pair(e) && al_is_sym(al_head(e)) && (!al_is_null(al_head(e)))), [&]() { return al_string_downcase(al_str(al_head(e))); }, [&]() { return ""; });
    const auto one = (al_is_pair(e) && al_is_pair(al_tail(e)) && al_is_null(al_tail(al_tail(e))));
    if (al_is_vec(e)) {
      return xae_t12_qq_holes(xae_t12_qq_push_vec(e, al_fx_sub(al_len(e), int64_t{1}), d, rem), acc);
    } else if (!al_is_pair(e)) {
      return xae_t12_qq_holes(rem, acc);
    } else if (al_equal(hs, "__xa_vec_lit")) {
      return xae_t12_qq_holes(xae_t12_qq_push_elems(al_tail(e), d, rem), acc);
    } else if (al_truthy(one) && (al_equal(hs, "unquote") || al_equal(hs, "unquote-splicing"))) {
      if (d == int64_t{0}) {
        return xae_t12_qq_holes(rem, al_cons(al_head(al_tail(e)), acc));
      } else {
        return xae_t12_qq_holes(
          al_cons(al_cons(al_head(al_tail(e)), al_fx_sub(d, int64_t{1})), rem),
          acc
        );
      }
    } else if (al_truthy(one) && al_equal(hs, "quasiquote")) {
      return xae_t12_qq_holes(
        al_cons(al_cons(al_head(al_tail(e)), al_fx_add(d, int64_t{1})), rem),
        acc
      );
    } else {
      return xae_t12_qq_holes(
        al_cons(al_cons(al_head(e), d), al_cons(al_cons(al_tail(e), d), rem)),
        acc
      );
    }
  }
}

/// Pushes every element of a vector template, from index `i` down, onto a `(template . depth)` worklist.
[[nodiscard]] AlVal xae_t12_qq_push_vec(auto v, int64_t i, int64_t d, auto stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xae_t12_qq_push_vec(
      v,
      al_fx_sub(i, int64_t{1}),
      d,
      al_cons(al_cons(al_at(v, i), d), stk)
    );
  }
}

/// Pushes every element of a vector literal's element list onto a `(template . depth)` worklist, a dotted tail as one
/// more element.
[[nodiscard]] AlVal xae_t12_qq_push_elems(auto xs, int64_t d, auto stk) {
  if (al_is_pair(xs)) {
    return xae_t12_qq_push_elems(al_tail(xs), d, al_cons(al_cons(al_head(xs), d), stk));
  } else if (al_is_null(xs)) {
    return stk;
  } else {
    return al_cons(al_cons(xs, d), stk);
  }
}

/// Core special forms, which no local binding shadows: `(let ((or f)) (or a b))` still means the special form. Mirrors
/// the compiler's `xa-chk-shape-special-p`.
[[nodiscard]] bool xae_t12_special_p(std::string s) {
  return (al_equal(s, "if") ||
    al_equal(s, "let") ||
    al_equal(s, "par-let") ||
    al_equal(s, "let*") ||
    al_equal(s, "quote") ||
    al_equal(s, "setq") ||
    al_equal(s, "while") ||
    al_equal(s, "lambda") ||
    al_equal(s, "bind") ||
    al_equal(s, "mv-let") ||
    al_equal(s, "case") ||
    al_equal(s, "cond") ||
    al_equal(s, "defvar") ||
    al_equal(s, "match") ||
    al_equal(s, "recv-match") ||
    al_equal(s, "def") ||
    al_equal(s, "defun") ||
    al_equal(s, "def-") ||
    al_equal(s, "defun-local") ||
    al_equal(s, "return-val") ||
    al_equal(s, "progn") ||
    al_equal(s, "and") ||
    al_equal(s, "or") ||
    al_equal(s, "with-arena") ||
    al_equal(s, "catch-return") ||
    al_equal(s, "values") ||
    al_equal(s, "future") ||
    al_equal(s, "->>") ||
    al_equal(s, "quasiquote") ||
    al_equal(s, "unquote") ||
    al_equal(s, "unquote-splicing"));
}

/// Names that are values in their own right rather than references: `t`, `nil`, `_`, a keyword, an effect token.
[[nodiscard]] bool xae_t12_fv_literal_sym_p(auto x) {
  return (al_is_null(x) ||
    al_eq(x, true) ||
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(x));
      return (al_equal(s, "t") ||
        al_equal(s, "nil") ||
        al_equal(s, "_") ||
        ((al_len(s) > int64_t{0}) &&
          ((al_at_c<0>(s) == int64_t{58}) || (al_at_c<0>(s) == int64_t{33}))));
    }()));
}

/// Name bound by one `let` binding or `lambda` parameter entry (`x`, `(x e)`, `((x T) e)`, `(x T pred)`).
[[nodiscard]] AlVal xae_t12_fv_bnd_name(auto b) {
  if (al_is_sym(b)) {
    return b;
  } else if (!al_is_pair(b)) {
    return nullptr;
  } else if (al_is_sym(al_head(b))) {
    return al_head(b);
  } else if (al_is_pair(al_head(b)) && al_is_sym(al_head(al_head(b)))) {
    return al_head(al_head(b));
  } else {
    return nullptr;
  }
}

/// Adds every name a binding or parameter list introduces to the scope map.
[[nodiscard]] AlVal xae_t12_fv_add_names(auto bs, auto sc) {
  if (!al_is_pair(bs)) {
    return sc;
  } else {
    const auto nm = xae_t12_fv_bnd_name(al_head(bs));
    return xae_t12_fv_add_names(
      al_tail(bs),
      al_if((al_is_sym(nm) && (!al_is_null(nm))), [&]() { return al_put(sc, al_string_downcase(al_str(nm)), true); }, [&]() { return sc; })
    );
  }
}

/// Pushes every initializer expression of a `let` binding list onto the scan worklist under scope `sc`.
[[nodiscard]] AlVal xae_t12_fv_push_inits(auto bs, auto sc, auto stk) {
  if (!al_is_pair(bs)) {
    return stk;
  } else {
    const auto b = al_head(bs);
    return xae_t12_fv_push_inits(
      al_tail(bs),
      sc,
      al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, b), sc), stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes every form of a body list onto the scan worklist under scope `sc`.
[[nodiscard]] AlVal xae_t12_fv_push_body(auto es, auto sc, auto stk) {
  if (!al_is_pair(es)) {
    return stk;
  } else {
    return xae_t12_fv_push_body(al_tail(es), sc, al_cons(al_cons(al_head(es), sc), stk));
  }
}

/// Pushes every initializer of a `let*` binding list under the scope in effect AT that binding: the names earlier
/// bindings introduce and no later one, so `(let* ((a y) (y 1)) (= p a))` cannot back-shadow the free `y`.
[[nodiscard]] AlVal xae_t12_fv_push_inits_seq(auto bs, auto sc, auto stk) {
  if (!al_is_pair(bs)) {
    return stk;
  } else {
    const auto b = al_head(bs);
    const auto nm = xae_t12_fv_bnd_name(b);
    const auto nstk = al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_nth(int64_t{1}, b), sc), stk); }, [&]() { return stk; });
    return xae_t12_fv_push_inits_seq(
      al_tail(bs),
      al_if((al_is_sym(nm) && (!al_is_null(nm))), [&]() { return al_put(sc, al_string_downcase(al_str(nm)), true); }, [&]() { return sc; }),
      nstk
    );
  }
}

/// True when a bare pattern symbol binds a variable: not `_`, `t` or `nil`, no qualified constructor name and no ADT
/// variant (registered, or declared in the program under `__t12var:`). Mirrors the compiler's `xa-ref-pat-var-p`.
[[nodiscard]] bool xae_t12_fv_pat_var_p(auto x, auto smap) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    (!(al_eq(x, true))) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(x));
      return ((!(al_equal(s, "_"))) &&
        (!(al_equal(s, "t"))) &&
        (!(al_equal(s, "nil"))) &&
        ((al_len(s) == int64_t{0}) || (!(al_at_c<0>(s) == int64_t{58}))) &&
        (al_string_find(s, "/", int64_t{0}) < int64_t{0}) &&
        al_is_null(xae_dvar_lookup(x, smap)) &&
        al_is_null(al_get(smap, al_sym(al_cat("__t12var:", s)))));
    }()));
}

/// Marks every ADT variant a program's `data` declarations introduce under `__t12var:<name>`, so the static scans
/// tell a nullary constructor pattern from a pattern variable before any `data` form is evaluated.
[[nodiscard]] AlVal xae_t12_collect_vars(auto forms, auto smap) {
  if (!al_is_pair(forms)) {
    return smap;
  } else {
    const auto f = al_head(forms);
    return xae_t12_collect_vars(
      al_tail(forms),
      [&]() -> AlVal {
        if (al_is_pair(f) &&
          al_is_sym(al_head(f)) &&
          (!al_is_null(al_head(f))) &&
          al_truthy(xae_case_proper_p(f))) {
          const auto hn = al_string_downcase(al_str(al_head(f)));
          if (al_equal(hn, "progn") || al_equal(hn, "module")) {
            return xae_t12_collect_vars(al_tail(f), smap);
          } else if (al_equal(hn, "__xa_mod_top") && (xae_proper_list_len_loop(f, int64_t{0}) >= int64_t{3})) {
            return xae_t12_collect_vars(al_list(al_nth(int64_t{2}, f)), smap);
          } else if (al_equal(hn, "data") && al_is_pair(al_tail(f))) {
            return xae_t12_put_vars(al_tail(al_tail(f)), smap);
          } else {
            return smap;
          }
        } else {
          return smap;
        }
      }()
    );
  }
}

/// Records each variant name of one `data` declaration, bare (`Non`) or with fields (`(Som v)`).
[[nodiscard]] AlVal xae_t12_put_vars(auto vs, auto smap) {
  if (!al_is_pair(vs)) {
    return smap;
  } else if (al_is_sym(al_head(vs)) && (!al_is_null(al_head(vs)))) {
    return xae_t12_put_vars(
      al_tail(vs),
      al_put(smap, al_sym(al_cat("__t12var:", al_string_downcase(al_str(al_head(vs))))), true)
    );
  } else if (al_is_pair(al_head(vs)) &&
    al_is_sym(al_head(al_head(vs))) &&
    (!al_is_null(al_head(al_head(vs))))) {
    return xae_t12_put_vars(
      al_tail(vs),
      al_put(smap, al_sym(al_cat("__t12var:", al_string_downcase(al_str(al_head(al_head(vs)))))), true)
    );
  } else {
    return xae_t12_put_vars(al_tail(vs), smap);
  }
}

/// Adds the variables a `match` pattern binds to the scope map, handling `record` puns/sub-patterns and `(: pat T)`
/// type patterns without treating keys, default expressions, or types as binders.
[[nodiscard]] AlVal xae_t12_fv_pat_names(auto stk, auto smap, auto sc) {
  if (!al_is_pair(stk)) {
    return sc;
  } else if (al_is_pair(al_head(stk))) {
    const auto p = al_head(stk);
    const auto hs = al_if((al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))), [&]() { return al_string_downcase(al_str(al_head(p))); }, [&]() { return ""; });
    if (al_equal(hs, "") || al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit")) {
      return xae_t12_fv_pat_names(al_tail(stk), smap, sc);
    } else if (al_equal(hs, "record")) {
      return xae_t12_fv_pat_names(xae_t12e_pat_rec_items(al_tail(p), al_tail(stk)), smap, sc);
    } else if (al_equal(hs, ":") &&
      al_truthy(xae_case_proper_p(p)) &&
      (xae_proper_list_len_loop(p, int64_t{0}) == int64_t{3})) {
      return xae_t12_fv_pat_names(al_cons(al_nth(int64_t{1}, p), al_tail(stk)), smap, sc);
    } else {
      return xae_t12_fv_pat_names(xae_t12_push_elems(al_tail(p), al_tail(stk)), smap, sc);
    }
  } else if (xae_t12_fv_pat_var_p(al_head(stk), smap)) {
    return xae_t12_fv_pat_names(
      al_tail(stk),
      smap,
      al_put(sc, al_string_downcase(al_str(al_head(stk))), true)
    );
  } else {
    return xae_t12_fv_pat_names(al_tail(stk), smap, sc);
  }
}

/// True for a `cond` / `case` catch-all clause head (`t` or `else`).
[[nodiscard]] bool xae_t12_fv_def_head_p(auto hd) {
  return (al_is_sym(hd) &&
    (!al_is_null(hd)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(hd));
      return (al_equal(s, "t") || al_equal(s, "else"));
    }()));
}

/// True for the `(:after ms)` head of a `recv-match` timeout clause, which binds nothing.
[[nodiscard]] bool xae_t12_recv_after_p(auto c0) {
  return (al_is_pair(c0) &&
    al_is_sym(al_head(c0)) &&
    (!al_is_null(al_head(c0))) &&
    al_equal(al_string_downcase(al_str(al_head(c0))), ":after"));
}

/// Scope a `match` / `recv-match` clause guard and body see: the clause pattern's variables, none for a bare `else`.
[[nodiscard]] AlVal xae_t12_clause_binds(auto pat, auto smap, auto sc) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_equal(al_string_downcase(al_str(pat)), "else")) {
    return sc;
  } else {
    return xae_t12_fv_pat_names(al_list(pat), smap, sc);
  }
}

/// Pushes the expression positions of `cond` (mode 0: test and body), `case` (1: body only, the keys are datums) and
/// `match` / `recv-match` (2: guard and body under the clause pattern's variables, an `(:after ms)` clause unscoped).
[[nodiscard]] AlVal xae_t12_fv_push_clauses(auto cls, auto sc, int64_t mode, auto smap, auto stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else if (!al_is_pair(al_head(cls))) {
    return xae_t12_fv_push_clauses(
      al_tail(cls),
      sc,
      mode,
      smap,
      al_cons(al_cons(al_head(cls), sc), stk)
    );
  } else if (mode == int64_t{0}) {
    return xae_t12_fv_push_clauses(
      al_tail(cls),
      sc,
      mode,
      smap,
      xae_t12_fv_push_body(
        al_if(xae_t12_fv_def_head_p(al_head(al_head(cls))), [&]() { return al_tail(al_head(cls)); }, [&]() { return al_head(cls); }),
        sc,
        stk
      )
    );
  } else if (mode == int64_t{1}) {
    return xae_t12_fv_push_clauses(
      al_tail(cls),
      sc,
      mode,
      smap,
      xae_t12_fv_push_body(al_tail(al_head(cls)), sc, stk)
    );
  } else if (xae_t12_recv_after_p(al_head(al_head(cls)))) {
    return xae_t12_fv_push_clauses(
      al_tail(cls),
      sc,
      mode,
      smap,
      xae_t12_fv_push_body(
        al_tail(al_head(al_head(cls))),
        sc,
        xae_t12_fv_push_body(al_tail(al_head(cls)), sc, stk)
      )
    );
  } else {
    return xae_t12_fv_push_clauses(
      al_tail(cls),
      sc,
      mode,
      smap,
      xae_t12e_fv_push_pat_code(
        al_head(al_head(cls)),
        sc,
        smap,
        xae_t12_fv_push_body(
          al_tail(al_head(cls)),
          xae_t12_clause_binds(al_head(al_head(cls)), smap, sc),
          stk
        )
      )
    );
  }
}

/// Pushes the predicates of a refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper as the
/// checks read it (`xae-t12-preds-for`), under the scope extended with its binder, and those of every field spec of an
/// inline record (`xae-t12-rec-leaves`) or element and key spec of a container (`xae-t12-ctr-elems`) under the same
/// scope, where the record or element check runs. Mirrors `xa-ref-fv-push-spec`.
[[nodiscard]] AlVal xae_t12_fv_push_spec(auto texpr, auto sc, auto smap, auto stk) {
  const auto u = xae_t12_unwrap_opt(texpr);
  if (xae_t12_refine_p(u, smap, AlMap{})) {
    return xae_t12_fv_push_body(
      al_tail(al_tail(u)),
      al_put(sc, al_string_downcase(al_str(al_head(al_tail(u)))), true),
      stk
    );
  } else if (al_truthy(xae_t15_record_form_p(u))) {
    return xae_t12_fv_push_leaves(xae_t12_rec_leaves(al_list(u), nullptr), sc, smap, stk);
  } else if (al_is_pair(xae_t12_ctr_elems(u, smap))) {
    return xae_t12_fv_push_leaves(xae_t12_ctr_elems(u, smap), sc, smap, stk);
  } else {
    return stk;
  }
}

/// The key and element types of a container annotation whose elements a Wave-T18D refinement may check: `(list E)`,
/// `(vec E)`, `(vec E N)`, `(pvec E)`, `(map K V)` and the unique `(!vec E)`, `(!vec E N)`, `(!map K V)`, unless the
/// unit declares a type of that head; nil for any other type. Mirrors the compiler's `xa-ref-ctr-elems`.
[[nodiscard]] AlVal xae_t12_ctr_elems(auto u, auto smap) {
  if (!(al_is_pair(u) &&
    al_truthy(xae_case_proper_p(u)) &&
    al_is_sym(al_head(u)) &&
    (!al_is_null(al_head(u))))) {
    return nullptr;
  } else {
    const auto h = al_string_downcase(al_str(al_head(u)));
    const auto n = xae_proper_list_len_loop(u, int64_t{0});
    if (!(al_is_null(xae_lookup_tdecl_arity(h, smap)))) {
      return nullptr;
    } else if ((n == int64_t{2}) &&
      (al_equal(h, "list") ||
        al_equal(h, "vec") ||
        al_equal(h, "vector") ||
        al_equal(h, "pvec") ||
        al_equal(h, "!vec"))) {
      return al_list(al_head(al_tail(u)));
    } else if ((n == int64_t{3}) &&
      (al_equal(h, "vec") || al_equal(h, "vector") || al_equal(h, "!vec")) &&
      xae_t12_len_idx_p(al_nth(int64_t{2}, u))) {
      return al_list(al_head(al_tail(u)));
    } else if ((n == int64_t{3}) && (al_equal(h, "map") || al_equal(h, "!map"))) {
      return al_list(al_head(al_tail(u)), al_nth(int64_t{2}, u));
    } else {
      return nullptr;
    }
  }
}

/// `xae-t12-ctr-elems` of a non-unique container, whose element and key types the compiler refines (Wave-T18D); a
/// unique `(!vec E)` / `(!map K V)` carries no element refinement.
[[nodiscard]] AlVal xae_t12_ctr_ref_elems(auto u, auto smap) {
  if (al_is_pair(u) &&
    al_is_sym(al_head(u)) &&
    (!al_is_null(al_head(u))) &&
    al_string_eq_at(al_str(al_head(u)), int64_t{0}, "!")) {
    return nullptr;
  } else {
    return xae_t12_ctr_elems(u, smap);
  }
}

/// True for the length index of a length-indexed `(vec E N)`: an integer literal or a symbol (a header length
/// variable), as the compiler's `xa-ref-len-idx-p` reads it.
[[nodiscard]] bool xae_t12_len_idx_p(auto x) {
  return (al_truthy(integerp(x)) ||
    (al_is_sym(x) && (!al_is_null(x))) ||
    (al_is_pair(x) &&
      al_truthy(xae_case_proper_p(x)) &&
      al_is_sym(al_head(x)) &&
      (!al_is_null(al_head(x))) &&
      (al_equal(al_str(al_head(x)), "+") ||
        al_equal(al_str(al_head(x)), "-") ||
        al_equal(al_str(al_head(x)), "*"))));
}

/// `xae-t12-fv-push-spec` over the field types of a record (`xae-t12-rec-leaves`), none of them a record.
[[nodiscard]] AlVal xae_t12_fv_push_leaves(auto ts, auto sc, auto smap, auto stk) {
  if (!al_is_pair(ts)) {
    return stk;
  } else {
    return xae_t12_fv_push_leaves(
      al_tail(ts),
      sc,
      smap,
      xae_t12_fv_push_spec(al_head(ts), sc, smap, stk)
    );
  }
}

/// Field types of the inline records on a worklist, each read through its nullable `(? ...)` wrappers: every `(:k T)` /
/// `(:k :opt T)` field type that is no record itself, a nested record contributing its own fields instead; an `&open`
/// row holds no type. Mirrors the compiler's `xa-ref-rec-leaves`.
[[nodiscard]] AlVal xae_t12_rec_leaves(auto stk, auto acc) {
  if (!al_is_pair(stk)) {
    return acc;
  } else {
    const auto u = xae_t12_unwrap_opt(al_head(stk));
    if (al_truthy(xae_t15_record_form_p(u))) {
      return xae_t12_rec_leaves(xae_t12_rec_types(al_tail(u), al_tail(stk)), acc);
    } else {
      return xae_t12_rec_leaves(al_tail(stk), al_cons(u, acc));
    }
  }
}

/// Pushes the type of every `(:k T)` / `(:k :opt T)` item of a record's items onto `stk`.
[[nodiscard]] AlVal xae_t12_rec_types(auto items, auto stk) {
  if (!al_is_pair(items)) {
    return stk;
  } else if (al_is_pair(al_head(items)) &&
    al_truthy(xae_case_proper_p(al_head(items))) &&
    (xae_proper_list_len_loop(al_head(items), int64_t{0}) >= int64_t{2})) {
    return xae_t12_rec_types(al_tail(items), al_cons(al_head(al_reverse(al_head(items))), stk));
  } else {
    return xae_t12_rec_types(al_tail(items), stk);
  }
}

/// The type inside every nullable `(? ...)` wrapper of a type annotation.
[[nodiscard]] AlVal xae_t12_unwrap_opt(auto texpr) {
  if (xae_t12_opt_type_p(texpr)) {
    return xae_t12_unwrap_opt(al_head(al_tail(texpr)));
  } else {
    return texpr;
  }
}

/// The types directly inside a type the refinement checks read through, its `(? ...)` wrappers already peeled: the
/// field types of an inline record (`xae-t12-rec-leaves`) or the key and element types of a container
/// (`xae-t12-ctr-elems`); nil for any other type. Mirrors the compiler's `xa-ref-type-kids`.
[[nodiscard]] AlVal xae_t12_type_kids(auto u, auto smap) {
  if (al_truthy(xae_t15_record_form_p(u))) {
    return xae_t12_rec_leaves(al_list(u), nullptr);
  } else {
    return xae_t12_ctr_elems(u, smap);
  }
}

/// The leaf types of a worklist of types read through `(? ...)` wrappers, inline record field types and container key
/// and element types (`xae-t12-type-kids`): the positions whose refinement specs a record or element check runs.
/// Mirrors the compiler's `xa-ref-spec-leaves`.
[[nodiscard]] AlVal xae_t12_spec_leaves(auto stk, auto smap, auto acc) {
  if (!al_is_pair(stk)) {
    return acc;
  } else {
    const auto u = xae_t12_unwrap_opt(al_head(stk));
    const auto ks = xae_t12_type_kids(u, smap);
    if (al_is_pair(ks)) {
      return xae_t12_spec_leaves(al_append(ks, al_tail(stk)), smap, acc);
    } else {
      return xae_t12_spec_leaves(al_tail(stk), smap, al_cons(u, acc));
    }
  }
}

/// True for an alias target the compiler's container alias table holds besides a plain name: a container form
/// (`xae-t12-ctr-elems`) or a nullable `(? T)` (`xa-ref-talias-target-p`).
[[nodiscard]] bool xae_t12_ctr_form_p(auto tg, auto smap) {
  return (al_is_pair(xae_t12_ctr_elems(tg, smap)) || xae_t12_opt_type_p(tg));
}

/// True for a typed `let` binding `((name T) init)`.
[[nodiscard]] bool xae_t12_typed_bnd_p(auto b) {
  return (al_is_pair(b) &&
    al_is_pair(al_tail(b)) &&
    al_is_null(al_tail(al_tail(b))) &&
    xae_t12_typed_var_p(al_head(b)));
}

/// Pushes the inline spec predicates of each typed binding of a `let` / `par-let` (`seq` nil) or `let*` (`seq` t)
/// binding list under the scope its check sees (`xae-eval-let-bnds-d`, `xae-eval-letstar-bnds-d`): the outer scope and
/// the binder itself, plus every earlier binder of a `let*`. Mirrors `xa-ref-fv-push-bnd-specs`.
[[nodiscard]] AlVal xae_t12_fv_push_bnd_specs(auto bs, auto sc, bool seq, auto smap, auto stk) {
  if (!al_is_pair(bs)) {
    return stk;
  } else {
    const auto bsc = xae_t12_fv_add_names(al_list(al_head(bs)), sc);
    return xae_t12_fv_push_bnd_specs(
      al_tail(bs),
      al_if(seq, [&]() { return bsc; }, [&]() { return sc; }),
      seq,
      smap,
      al_if(xae_t12_typed_bnd_p(al_head(bs)), [&]() { return xae_t12_fv_push_spec(al_head(al_tail(al_head(al_head(bs)))), bsc, smap, stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `sc`, which binds
/// every variable. Mirrors `xa-ref-fv-push-var-specs`.
[[nodiscard]] AlVal xae_t12_fv_push_var_specs(auto vs, auto sc, auto smap, auto stk) {
  if (!al_is_pair(vs)) {
    return stk;
  } else if (xae_t12_typed_var_p(al_head(vs))) {
    return xae_t12_fv_push_var_specs(
      al_tail(vs),
      sc,
      smap,
      xae_t12_fv_push_spec(al_head(al_tail(al_head(vs))), sc, smap, stk)
    );
  } else {
    return xae_t12_fv_push_var_specs(al_tail(vs), sc, smap, stk);
  }
}

/// Pushes the inline refinements of a `lambda`'s parameters (the `(x T pred)` slot and an inline spec's predicates)
/// and of its `->` return under its parameter scope: an inline spec's predicates, and the predicate of a two-element
/// `(Alias pred)` return over a 0-arity declared type under the scope plus `result`, which the compiled always-on guard
/// binds. Mirrors the compiler's `xa-ref-fv-push-lam-refs` and `xa-ref-fv-push-lam-ret`.
[[nodiscard]] AlVal xae_t12_fv_push_lam_refs(auto ps, auto rest, auto sc, auto smap, auto stk) {
  const auto rr = [&]() -> AlVal {
    if (al_is_pair(rest) &&
      al_is_sym(al_head(rest)) &&
      (!al_is_null(al_head(rest))) &&
      al_equal(al_string_downcase(al_str(al_head(rest))), "->") &&
      al_is_pair(al_tail(rest))) {
      return al_head(al_tail(rest));
    } else {
      return nullptr;
    }
  }();
  const auto s1 = [&]() -> AlVal {
    if (al_is_null(rr)) {
      return stk;
    } else if (al_is_pair(rr) &&
      al_truthy(xae_case_proper_p(rr)) &&
      (xae_proper_list_len_loop(rr, int64_t{0}) == int64_t{2}) &&
      (al_is_pair(al_head(rr)) ||
        (al_is_sym(al_head(rr)) &&
          (!al_is_null(al_head(rr))) &&
          al_truthy([&]() -> AlVal {
            const auto ar = xae_lookup_tdecl_arity(al_string_downcase(al_str(al_head(rr))), smap);
            return ((!al_is_null(ar)) && (ar == int64_t{0}));
          }()))) &&
      xae_t12_ret_pred_form_p(al_head(al_tail(rr)), smap, AlMap{})) {
      return xae_t12_fv_push_spec(
        al_head(rr),
        sc,
        smap,
        al_cons(al_cons(al_head(al_tail(rr)), al_put(sc, "result", true)), stk)
      );
    } else {
      return xae_t12_fv_push_spec(rr, sc, smap, stk);
    }
  }();
  return xae_t12_fv_push_param_refs(ps, sc, smap, s1);
}

/// Pushes the inline refinements of every `lambda` parameter entry.
[[nodiscard]] AlVal xae_t12_fv_push_param_refs(auto ps, auto sc, auto smap, auto stk) {
  if (!al_is_pair(ps)) {
    return stk;
  } else if (al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))) {
    const auto p = al_head(ps);
    const auto s1 = xae_t12_fv_push_spec(al_head(al_tail(p)), sc, smap, stk);
    return xae_t12_fv_push_param_refs(
      al_tail(ps),
      sc,
      smap,
      al_if(al_is_pair(al_tail(al_tail(p))), [&]() { return al_cons(al_cons(al_nth(int64_t{2}, p), sc), s1); }, [&]() { return s1; })
    );
  } else {
    return xae_t12_fv_push_param_refs(al_tail(ps), sc, smap, stk);
  }
}

/// Pushes the expression positions of one modelled binding or clause form under the scopes its binders open, the
/// inline spec of a typed `let` / `let*` / `par-let` binder or `bind` / `mv-let` variable included: alien-eval checks
/// each where its binder is bound, so a free `y` in `(let (((a (i64 q (= q y))) p)) a)` read the use site's `y`.
[[nodiscard]] AlVal xae_t12_fv_push_binder(auto e, auto sc, auto smap, auto rem) {
  const auto hs = al_string_downcase(al_str(al_head(e)));
  const auto bs = al_if(al_is_pair(al_tail(e)), [&]() { return al_head(al_tail(e)); }, [&]() { return nullptr; });
  const auto nsc = xae_t12_fv_add_names(bs, sc);
  if (al_equal(hs, "lambda")) {
    return xae_t12_fv_push_lam_refs(
      bs,
      al_tail(al_tail(e)),
      nsc,
      smap,
      xae_t12_fv_push_body(xae_t12_fv_lam_body(e), nsc, rem)
    );
  } else if (al_equal(hs, "let") || al_equal(hs, "par-let")) {
    return xae_t12_fv_push_bnd_specs(
      bs,
      sc,
      false,
      smap,
      xae_t12_fv_push_inits(bs, sc, xae_t12_fv_push_body(al_tail(al_tail(e)), nsc, rem))
    );
  } else if (al_equal(hs, "let*")) {
    return xae_t12_fv_push_bnd_specs(
      bs,
      sc,
      true,
      smap,
      xae_t12_fv_push_inits_seq(bs, sc, xae_t12_fv_push_body(al_tail(al_tail(e)), nsc, rem))
    );
  } else if (al_equal(hs, "if-some") || al_equal(hs, "when-some")) {
    const auto sbs = al_if((al_is_pair(bs) && al_is_sym(al_head(bs))), [&]() { return al_list(bs); }, [&]() { return bs; });
    const auto snsc = xae_t12_fv_add_names(sbs, sc);
    const auto rest = al_tail(al_tail(e));
    const auto then_es = [&]() -> AlVal {
      if (al_equal(hs, "if-some")) {
        if (al_is_pair(rest)) {
          return al_list(al_head(rest));
        } else {
          return nullptr;
        }
      } else {
        return rest;
      }
    }();
    const auto else_es = al_if((al_equal(hs, "if-some") && al_is_pair(rest)), [&]() { return al_tail(rest); }, [&]() { return nullptr; });
    return xae_t12_fv_push_bnd_specs(
      sbs,
      sc,
      true,
      smap,
      xae_t12_fv_push_inits_seq(
        sbs,
        sc,
        xae_t12_fv_push_body(then_es, snsc, xae_t12_fv_push_body(else_es, sc, rem))
      )
    );
  } else if (al_equal(hs, "if-match") || al_equal(hs, "when-match")) {
    const auto pat = xae_t12_nth_or(int64_t{1}, e);
    const auto scrut = xae_t12_nth_or(int64_t{2}, e);
    const auto rest = xae_t12_tail(int64_t{3}, e);
    const auto psc = xae_t12_clause_binds(pat, smap, sc);
    const auto then_es = [&]() -> AlVal {
      if (al_equal(hs, "if-match")) {
        if (al_is_pair(rest)) {
          return al_list(al_head(rest));
        } else {
          return nullptr;
        }
      } else {
        return rest;
      }
    }();
    const auto else_es = al_if((al_equal(hs, "if-match") && al_is_pair(rest)), [&]() { return al_tail(rest); }, [&]() { return nullptr; });
    return xae_t12e_fv_push_pat_code(
      pat,
      sc,
      smap,
      al_cons(al_cons(scrut, sc), xae_t12_fv_push_body(then_es, psc, xae_t12_fv_push_body(else_es, sc, rem)))
    );
  } else if (al_equal(hs, "bind") || al_equal(hs, "mv-let")) {
    return xae_t12_fv_push_var_specs(
      bs,
      nsc,
      smap,
      al_cons(al_cons(al_if(al_is_pair(al_tail(al_tail(e))), [&]() { return al_head(al_tail(al_tail(e))); }, [&]() { return nullptr; }), sc), xae_t12_fv_push_body(
        al_if(al_is_pair(al_tail(al_tail(e))), [&]() { return al_tail(al_tail(al_tail(e))); }, [&]() { return nullptr; }),
        nsc,
        rem
      ))
    );
  } else if (al_equal(hs, "cond")) {
    return xae_t12_fv_push_clauses(al_tail(e), sc, int64_t{0}, smap, rem);
  } else if (al_equal(hs, "case")) {
    return al_cons(al_cons(bs, sc), xae_t12_fv_push_clauses(al_tail(al_tail(e)), sc, int64_t{1}, smap, rem));
  } else if (al_equal(hs, "recv-match")) {
    return xae_t12_fv_push_clauses(al_tail(e), sc, int64_t{2}, smap, rem);
  } else {
    return al_cons(al_cons(bs, sc), xae_t12_fv_push_clauses(al_tail(al_tail(e)), sc, int64_t{2}, smap, rem));
  }
}

/// Body forms of a `lambda`, skipping the parameter list and an optional `-> RetType` annotation, whose two
/// tokens are types rather than expressions.
[[nodiscard]] AlVal xae_t12_fv_lam_body(auto e) {
  const auto rest = al_tail(al_tail(e));
  if (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    (!al_is_null(al_head(rest))) &&
    al_equal(al_string_downcase(al_str(al_head(rest))), "->")) {
    return al_tail(al_tail(rest));
  } else {
    return rest;
  }
}

/// Records call head `h` unless it names the binder, a name bound inside the predicate or a core special form.
[[nodiscard]] AlVal xae_t12_fv_add_head(auto h, auto bsym, auto sc, auto hs) {
  const auto s = al_string_downcase(al_str(h));
  if (al_equal(s, al_string_downcase(al_str(bsym))) || al_has(sc, s) || xae_t12_special_p(s)) {
    return hs;
  } else {
    return al_put(hs, s, true);
  }
}

/// Worklist scan of an alias predicate rejecting any free value name: only the alias binder, a name bound
/// inside the predicate and a call head (a function name) may appear.  A refined alias is expanded at every
/// use site, so a free name would silently capture whatever the use site happens to bind under that name
/// (`(type EqY (i64 p (= p y)))` used on `(def f ((x EqY) (y i64)) ...)` would read the caller's `y`). Returns the
/// map `hs` extended with every free call head; a nil `ctx` only collects heads, and a `t` `ctx` every free value name
/// too (`xae-t12-free-refs`). Mirrors `xa-ref-fv-scan`.
[[nodiscard]] AlVal xae_t12_fv_scan(auto stk, auto bsym, auto ctx, auto hs, auto smap, int64_t n) {
  if (!al_is_pair(stk)) {
    return hs;
  } else if (n > xae_t12_fv_lim()) {
    return hs;
  } else {
    const auto it = al_head(stk);
    const auto e = al_head(it);
    const auto sc = al_tail(it);
    const auto rem = al_tail(stk);
    if (xae_t12_fv_literal_sym_p(e)) {
      return xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_fx_add(n, int64_t{1}));
    } else if (al_is_sym(e) &&
      (al_is_null(ctx) ||
        al_equal(al_string_downcase(al_str(e)), al_string_downcase(al_str(bsym))) ||
        al_has(sc, al_string_downcase(al_str(e))))) {
      return xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_fx_add(n, int64_t{1}));
    } else if (al_is_sym(e) && al_eq(ctx, true)) {
      return xae_t12_fv_scan(
        rem,
        bsym,
        ctx,
        al_put(hs, al_string_downcase(al_str(e)), true),
        smap,
        al_fx_add(n, int64_t{1})
      );
    } else if (al_is_sym(e)) {
      return xae_raise(al_cat("Type error: refinement predicate in ", al_cat(ctx, al_cat(" references free variable ", al_cat(al_str(e), al_cat("; only the binder ", al_cat(al_str(bsym), " and function names may appear")))))));
    } else if (!al_is_pair(e)) {
      return xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_fx_add(n, int64_t{1}));
    } else if (!al_truthy(xae_case_proper_p(e))) {
      return xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_fx_add(n, int64_t{1}));
    } else if (!al_is_sym(al_head(e))) {
      return xae_t12_fv_scan(
        xae_t12_fv_push_body(e, sc, rem),
        bsym,
        ctx,
        hs,
        smap,
        al_fx_add(n, int64_t{1})
      );
    } else if (xae_t12_fv_opaque_head_p(al_string_downcase(al_str(al_head(e))))) {
      return xae_t12_fv_scan(rem, bsym, ctx, hs, smap, al_fx_add(n, int64_t{1}));
    } else if (al_equal(al_string_downcase(al_str(al_head(e))), "quasiquote")) {
      return xae_t12_fv_scan(
        xae_t12_fv_push_body(xae_t12_qq_code(e), sc, rem),
        bsym,
        ctx,
        hs,
        smap,
        al_fx_add(n, int64_t{1})
      );
    } else if (xae_t12_fv_binder_head_p(al_string_downcase(al_str(al_head(e))))) {
      return xae_t12_fv_scan(
        xae_t12_fv_push_binder(e, sc, smap, rem),
        bsym,
        ctx,
        hs,
        smap,
        al_fx_add(n, int64_t{1})
      );
    } else {
      return xae_t12_fv_scan(
        xae_t12_fv_push_body(al_tail(e), sc, rem),
        bsym,
        ctx,
        xae_t12_fv_add_head(al_head(e), bsym, sc, hs),
        smap,
        al_fx_add(n, int64_t{1})
      );
    }
  }
}

/// Runs the free-variable check over every predicate of one refined alias.
[[nodiscard]] AlVal xae_t12_fv_chk_preds(auto ps, auto bsym, std::string ctx, auto smap) {
  if (!al_is_pair(ps)) {
    return true;
  } else {
    [[maybe_unused]] const auto _r = xae_t12_fv_scan(
      al_list(al_cons(al_head(ps), AlMap{})),
      bsym,
      ctx,
      AlMap{},
      smap,
      int64_t{0}
    );
    return xae_t12_fv_chk_preds(al_tail(ps), bsym, ctx, smap);
  }
}

/// Checks one `(type Name Target)` form in one of two passes, as the compiler orders them (`xa-ref-collect-refs` and
/// `xa-ref-fv-chk-type-forms`, then `xa-ref-chk-no-self`, `xa-ref-chk-rec-self` and `xa-ref-chk-ctr-self`): `mode` 0 runs
/// the free-variable check, so a refined target may only constrain its own binder, and the specs a record, container or
/// nullable target holds (`xae-t12-spec-leaves`: record fields, container elements and keys, at any depth) theirs;
/// `mode` 1 refuses a refined target's predicate naming a refined, record, container or plain alias (`bans` slot 0), a
/// record target's spec naming a record or plain alias or a container alias reaching a record alias (slot 1), and a
/// container alias's element spec naming a container, plain or record alias (slot 2), each its own included, rather than
/// re-entering an alias being expanded: `(type L (record (:k (i64 p (let (((r L) (map ':k p))) t)))))` overflowed the
/// stack under `--check-contracts`. Reading record fields only, `(type BadCtr (vec (i64 p (= p y))))` and a record
/// field `(:v (vec (i64 p (= p y))))` read the caller's `y` here while every compiled build rejected them.
[[nodiscard]] AlVal xae_t12_chk_alias_fv(auto f, auto smap, auto bans, int64_t mode) {
  if (!(al_is_pair(f) &&
    (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3}) &&
    (xae_t12_refine_shape_p(al_nth(int64_t{2}, f)) ||
      al_truthy(xae_t15_record_form_p(al_nth(int64_t{2}, f))) ||
      xae_t12_ctr_form_p(al_nth(int64_t{2}, f), smap)))) {
    return true;
  } else {
    const auto tgt = al_nth(int64_t{2}, f);
    const auto hdr = al_nth(int64_t{1}, f);
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(hdr) && (!al_is_null(hdr))) {
        return al_string_downcase(al_str(hdr));
      } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
        return al_string_downcase(al_str(al_head(hdr)));
      } else {
        return "";
      }
    }();
    const auto tpset = al_if((al_is_pair(hdr) && al_truthy(xae_case_proper_p(hdr))), [&]() { return xae_tparam_set(al_tail(hdr), AlMap{}); }, [&]() { return AlMap{}; });
    const auto rec = xae_t15_record_form_p(tgt);
    const auto ctr = ((!al_truthy(rec)) && xae_t12_ctr_form_p(tgt, smap));
    const auto hit = [&]() -> AlVal {
      if (mode == int64_t{0}) {
        return nullptr;
      } else if (al_truthy(rec)) {
        return xae_t12_rec_self_hit(
          xae_t12_spec_leaves(al_list(tgt), smap, nullptr),
          al_at_c<1>(bans),
          smap,
          tpset
        );
      } else if (al_truthy(ctr) && al_is_sym(hdr)) {
        return xae_t12_rec_self_hit(
          xae_t12_spec_leaves(al_list(tgt), smap, nullptr),
          al_at_c<2>(bans),
          smap,
          tpset
        );
      } else if (al_truthy(ctr)) {
        return nullptr;
      } else if (xae_t12_refine_base_p(al_head(tgt), smap, tpset)) {
        return xae_t12_names_alias(
          al_tail(al_tail(tgt)),
          al_at_c<0>(bans),
          al_string_downcase(al_str(al_head(al_tail(tgt))))
        );
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(hit)) {
      return xae_raise(al_cat("Type error: refinement predicate of ", al_cat(nm, al_cat(" may not name the refined type alias ", hit))));
    } else if (mode == int64_t{1}) {
      return true;
    } else if (al_truthy(rec) || al_truthy(ctr)) {
      return xae_t12_fv_chk_rec(
        xae_t12_spec_leaves(al_list(tgt), smap, nullptr),
        al_cat("type ", nm),
        smap,
        tpset
      );
    } else if (!(xae_t12_refine_base_p(al_head(tgt), smap, tpset))) {
      return true;
    } else {
      return xae_t12_fv_chk_preds(
        al_tail(al_tail(tgt)),
        al_head(al_tail(tgt)),
        al_cat("type ", nm),
        smap
      );
    }
  }
}

/// First name of `rset` that the predicates of a refinement spec among the field types `ts` mention, each spec's own
/// binder exempted, or nil. Mirrors the compiler's `xa-ref-rec-self-hit`.
[[nodiscard]] AlVal xae_t12_rec_self_hit(auto ts, auto rset, auto smap, auto tpset) {
  if ((!al_is_pair(ts)) || (al_len(rset) == int64_t{0})) {
    return nullptr;
  } else if (xae_t12_refine_p(al_head(ts), smap, tpset)) {
    const auto hit = xae_t12_names_alias(
      al_tail(al_tail(al_head(ts))),
      rset,
      al_string_downcase(al_str(al_head(al_tail(al_head(ts)))))
    );
    if (al_is_null(hit)) {
      return xae_t12_rec_self_hit(al_tail(ts), rset, smap, tpset);
    } else {
      return hit;
    }
  } else {
    return xae_t12_rec_self_hit(al_tail(ts), rset, smap, tpset);
  }
}

/// The lowercase names of a program's record aliases, `(type Name (record ...))` generic or not, and to a fixed point
/// those of every alias whose target names one of them (`(type Cfg2 Cfg)`): the names whose use expands a record's field
/// contracts. Mirrors the compiler's `xa-ref-rec-alias-set`.
[[nodiscard]] AlVal xae_t12_rec_alias_set(auto forms) {
  const auto tfs = xae_t12_type_forms(forms, nullptr);
  return xae_t12_rec_alias_fix(tfs, xae_t12_rec_alias_seed(tfs, AlMap{}), int64_t{0});
}

/// Every three-element `(type Hdr Target)` form of a program, inside `progn`, `module` and `__xa_mod_top` wrappers too.
[[nodiscard]] AlVal xae_t12_type_forms(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (!al_is_null(al_head(f))) &&
      al_truthy(xae_case_proper_p(f)))) {
      return xae_t12_type_forms(al_tail(forms), acc);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "progn") || al_equal(hn, "module")) {
        return xae_t12_type_forms(al_tail(forms), xae_t12_type_forms(al_tail(f), acc));
      } else if (al_equal(hn, "__xa_mod_top") && (xae_proper_list_len_loop(f, int64_t{0}) >= int64_t{3})) {
        return xae_t12_type_forms(
          al_tail(forms),
          xae_t12_type_forms(al_list(al_nth(int64_t{2}, f)), acc)
        );
      } else if (al_equal(hn, "type") && (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3})) {
        return xae_t12_type_forms(al_tail(forms), al_cons(f, acc));
      } else {
        return xae_t12_type_forms(al_tail(forms), acc);
      }
    }
  }
}

/// The names of the record alias declarations among the `type` forms `tfs` added to `acc`.
[[nodiscard]] AlVal xae_t12_rec_alias_seed(auto tfs, auto acc) {
  if (!al_is_pair(tfs)) {
    return acc;
  } else if (al_truthy(xae_t15_record_form_p(al_nth(int64_t{2}, al_head(tfs))))) {
    return xae_t12_rec_alias_seed(
      al_tail(tfs),
      xae_t12_add_nom(al_head(al_tail(al_head(tfs))), acc)
    );
  } else {
    return xae_t12_rec_alias_seed(al_tail(tfs), acc);
  }
}

/// Adds every alias whose symbol target is in `set` until a pass adds none (at most 64 passes).
[[nodiscard]] AlVal xae_t12_rec_alias_fix(auto tfs, auto set, int64_t n) {
  const auto ns = xae_t12_rec_alias_step(tfs, set);
  if ((al_len(ns) == al_len(set)) || (n > int64_t{64})) {
    return ns;
  } else {
    return xae_t12_rec_alias_fix(tfs, ns, al_fx_add(n, int64_t{1}));
  }
}

/// One pass of `xae-t12-rec-alias-fix`.
[[nodiscard]] AlVal xae_t12_rec_alias_step(auto tfs, auto set) {
  if (!al_is_pair(tfs)) {
    return set;
  } else {
    const auto tg = al_nth(int64_t{2}, al_head(tfs));
    return xae_t12_rec_alias_step(
      al_tail(tfs),
      al_if((al_is_sym(tg) && (!al_is_null(tg)) && al_has(set, al_string_downcase(al_str(tg)))), [&]() { return xae_t12_add_nom(al_head(al_tail(al_head(tfs))), set); }, [&]() { return set; })
    );
  }
}

/// The lowercase names of the non-generic aliases the compiler's container alias table holds (`xa-ref-collect-ctr-aliases`):
/// every `(type Name T)` whose target is a container, a nullable `(? T)` or a plain name. A refined alias's predicate may
/// name none of them (`xa-ref-chk-no-self`), and a container alias's element spec no container one.
[[nodiscard]] AlVal xae_t12_ctr_alias_set(auto tfs, auto smap, auto acc) {
  if (!al_is_pair(tfs)) {
    return acc;
  } else {
    const auto hdr = al_head(al_tail(al_head(tfs)));
    const auto tg = al_nth(int64_t{2}, al_head(tfs));
    return xae_t12_ctr_alias_set(
      al_tail(tfs),
      smap,
      [&]() -> AlVal {
        if (al_is_sym(hdr) &&
          (!al_is_null(hdr)) &&
          (xae_t12_ctr_form_p(tg, smap) ||
            (al_is_sym(tg) && (!al_is_null(tg)) && (!(al_eq(tg, true)))))) {
          return al_put(acc, al_string_downcase(al_str(hdr)), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// `rset` with every plain alias and every container or nullable alias reaching a record alias (`xae-t12-ctr-reaches-p`)
/// added: the names a record alias's field spec may not mention, as the compiler's record alias table and
/// `xa-ref-ctr-rec-set` give them, or `(type Rs (vec Rec))` let `Rec` re-enter itself.
[[nodiscard]] AlVal xae_t12_ctr_rec_set(auto tfs, auto smap, auto acc) {
  if (!al_is_pair(tfs)) {
    return acc;
  } else {
    const auto hdr = al_head(al_tail(al_head(tfs)));
    const auto tg = al_nth(int64_t{2}, al_head(tfs));
    const auto take = al_and(
      al_is_sym(hdr),
      [&]() -> AlVal {
        return al_and(
          (!al_is_null(hdr)),
          [&]() -> AlVal {
            return al_or(
              (al_is_sym(tg) && (!al_is_null(tg)) && (!(al_eq(tg, true)))),
              [&]() -> AlVal {
                return (xae_t12_ctr_form_p(tg, smap) &&
                  xae_t12_ctr_reaches_p(al_list(tg), smap, AlMap{}, int64_t{0}));
              }
            );
          }
        );
      }
    );
    return xae_t12_ctr_rec_set(
      al_tail(tfs),
      smap,
      al_if(al_truthy(take), [&]() { return al_put(acc, al_string_downcase(al_str(hdr)), true); }, [&]() { return acc; })
    );
  }
}

/// True when a type on the worklist names a record alias (`xae-t12-recal-name`), directly or through `(? ...)`, container
/// key and element types, inline record fields and container aliases (`xae-t12-ctral-rhs`), each alias followed once (at
/// most 4096 steps). Mirrors the compiler's `xa-ref-ctr-reaches-p`.
[[nodiscard]] bool xae_t12_ctr_reaches_p(auto stk, auto smap, auto seen, int64_t n) {
  if ((!al_is_pair(stk)) || (n > int64_t{4096})) {
    return false;
  } else {
    const auto u = xae_t12_unwrap_opt(al_head(stk));
    const auto cn = xae_t12_ctral_name(u, smap, AlMap{});
    if (!(al_equal(xae_t12_recal_name(u, smap, AlMap{}), ""))) {
      return true;
    } else if ((!(al_equal(cn, ""))) && (!(al_has(seen, cn)))) {
      return xae_t12_ctr_reaches_p(
        al_cons(xae_t12_ctral_rhs(cn, smap, int64_t{0}), al_tail(stk)),
        smap,
        al_put(seen, cn, true),
        al_fx_add(n, int64_t{1})
      );
    } else {
      return xae_t12_ctr_reaches_p(
        al_append(xae_t12_type_kids(u, smap), al_tail(stk)),
        smap,
        seen,
        al_fx_add(n, int64_t{1})
      );
    }
  }
}

/// Runs the free-variable check over every refinement spec among the field types `ts` of a record alias
/// (`xae-t12-rec-leaves`), each spec's predicates against its own binder: a record alias is expanded at every use site
/// like a refined one, so `(type E (record (:k (i64 q (= q y)))))` read the caller's `y`. Mirrors `xa-ref-fv-chk-rec`.
[[nodiscard]] AlVal xae_t12_fv_chk_rec(auto ts, std::string ctx, auto smap, auto tpset) {
  if (!al_is_pair(ts)) {
    return true;
  } else if (xae_t12_refine_p(al_head(ts), smap, tpset)) {
    (void)(xae_t12_fv_chk_preds(
      al_tail(al_tail(al_head(ts))),
      al_head(al_tail(al_head(ts))),
      ctx,
      smap
    ));
    return xae_t12_fv_chk_rec(al_tail(ts), ctx, smap, tpset);
  } else {
    return xae_t12_fv_chk_rec(al_tail(ts), ctx, smap, tpset);
  }
}

/// First refined-alias name mentioned anywhere inside a predicate, in a value or a type position alike; such a
/// predicate would re-enter the alias being expanded, so it fails closed instead of growing without bound.
/// The refinement's own binder is exempt: it is a local binding that may legally share an alias's spelling. Quoted data,
/// vector literals and the template part of a `quasiquote` are skipped, as the compiler's `xa-ref-names-alias-loop`
/// skips them: `'(Even b)` is data, and reading it as a mention rejected an alias the compiler accepts.
[[nodiscard]] AlVal xae_t12_names_alias(auto e, auto rtab, std::string bnd) {
  return xae_t12_names_alias_loop(al_list(e), rtab, bnd);
}

/// Worklist half of `xae-t12-names-alias` over element forms only, as the compiler's scan: every element of a node is
/// pushed on its own and a list tail never is, so `(list quasiquote (lambda ((z Even)) z))` cannot pass for a template.
[[nodiscard]] AlVal xae_t12_names_alias_loop(auto stk, auto rtab, std::string bnd) {
  if (!al_is_pair(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto hs = al_if((al_is_pair(e) && al_is_sym(al_head(e)) && (!al_is_null(al_head(e)))), [&]() { return al_string_downcase(al_str(al_head(e))); }, [&]() { return ""; });
    if (al_is_sym(e) &&
      (!al_is_null(e)) &&
      (!(al_equal(al_string_downcase(al_str(e)), bnd))) &&
      al_has(rtab, al_string_downcase(al_str(e)))) {
      return al_string_downcase(al_str(e));
    } else if (!al_is_pair(e)) {
      return xae_t12_names_alias_loop(al_tail(stk), rtab, bnd);
    } else if (al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit")) {
      return xae_t12_names_alias_loop(al_tail(stk), rtab, bnd);
    } else if (al_equal(hs, "quasiquote")) {
      return xae_t12_names_alias_loop(al_append(xae_t12_qq_code(e), al_tail(stk)), rtab, bnd);
    } else {
      return xae_t12_names_alias_loop(xae_t12_push_elems(e, al_tail(stk)), rtab, bnd);
    }
  }
}

/// Collects the lowercase name of every refined `(type Name (Base b pred ...))` alias in a program, so the
/// self-reference check knows which names re-enter a refinement.
[[nodiscard]] AlVal xae_t12_collect_ref_aliases(auto forms, auto smap, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f))))) {
      return xae_t12_collect_ref_aliases(al_tail(forms), smap, acc);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if ((al_equal(hn, "progn") || al_equal(hn, "module")) && al_truthy(xae_case_proper_p(f))) {
        return xae_t12_collect_ref_aliases(
          al_tail(forms),
          smap,
          xae_t12_collect_ref_aliases(al_tail(f), smap, acc)
        );
      } else if (al_equal(hn, "__xa_mod_top") && (xae_proper_list_len_loop(f, int64_t{0}) >= int64_t{3})) {
        return xae_t12_collect_ref_aliases(
          al_tail(forms),
          smap,
          xae_t12_collect_ref_aliases(al_list(al_nth(int64_t{2}, f)), smap, acc)
        );
      } else if (al_equal(hn, "type") &&
        (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3}) &&
        xae_t12_refine_shape_p(al_nth(int64_t{2}, f))) {
        return xae_t12_collect_ref_aliases(
          al_tail(forms),
          smap,
          xae_t12_add_nom(al_nth(int64_t{1}, f), acc)
        );
      } else {
        return xae_t12_collect_ref_aliases(al_tail(forms), smap, acc);
      }
    }
  }
}

/// Walks a whole expanded program applying the alias capture checks of pass `mode` (`xae-t12-chk-alias-fv`, under the
/// ban sets `bans`) to every `(type ...)` declaration, inside `progn`, `module` and rewritten `__xa_mod_top` wrappers alike.
[[nodiscard]] AlVal xae_t12_chk_aliases(auto forms, auto smap, auto bans, int64_t mode) {
  if (!al_is_pair(forms)) {
    return true;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if ((al_equal(hn, "progn") || al_equal(hn, "module")) && al_truthy(xae_case_proper_p(f))) {
        (void)(xae_t12_chk_aliases(al_tail(f), smap, bans, mode));
      } else if (al_equal(hn, "__xa_mod_top") && (xae_proper_list_len_loop(f, int64_t{0}) >= int64_t{3})) {
        (void)(xae_t12_chk_aliases(al_list(al_nth(int64_t{2}, f)), smap, bans, mode));
      } else if (al_equal(hn, "type")) {
        (void)(xae_t12_chk_alias_fv(f, smap, bans, mode));
      } else {
        (void)(true);
      }
    } else {
      (void)(true);
    }
    return xae_t12_chk_aliases(al_tail(forms), smap, bans, mode);
  }
}

/// Free call heads of a predicate list: the function names its calls reach from the declaration site.
[[nodiscard]] AlVal xae_t12_hy_heads(auto ps, auto smap, auto hs) {
  if (!al_is_pair(ps)) {
    return hs;
  } else {
    return xae_t12_hy_heads(
      al_tail(ps),
      smap,
      xae_t12_fv_scan(
        al_list(al_cons(al_head(ps), AlMap{})),
        nullptr,
        nullptr,
        hs,
        smap,
        int64_t{0}
      )
    );
  }
}

/// Free names of a predicate list: every function it calls and every value name it reads without binding it itself, a
/// function passed by value (`(funcall even-p y)`) included. Mirrors the compiler's `xa-ref-free-refs`.
[[nodiscard]] AlVal xae_t12_free_refs(auto ps, auto smap, auto hs) {
  if (!al_is_pair(ps)) {
    return hs;
  } else {
    return xae_t12_free_refs(
      al_tail(ps),
      smap,
      xae_t12_fv_scan(
        al_list(al_cons(al_head(ps), AlMap{})),
        nullptr,
        true,
        hs,
        smap,
        int64_t{0}
      )
    );
  }
}

/// Alias-contributed predicates of a binder or return annotation over `to`, one `(let ((b to)) p ...)` per chain level
/// (`xae-t12-lvl-lets`): those of a refined alias name, of the refined alias base of an inline spec, of the inner type of
/// a nullable `(? T)`, of every field type of an inline record (`xae-t12-rec-leaves`), of every element and key type of a
/// container annotation (`xae-t12-ctr-elems`), every element predicate of a container alias (`xae-t12-ctr-alias-part`),
/// or (`ret`) of the type heading a two-element `(T pred)` return with a predicate-shaped `pred`
/// (`xae-t12-ret-pred-form-p`). A type parameter of `tpset` and any other annotation contribute nothing, and an inline
/// predicate belongs to its own use site. Scanning each level under its own binder, never the renamed predicates, keeps
/// `(p 1)` from reading as a call of `to`. Mirrors `xa-ref-alias-part`.
[[nodiscard]] AlVal xae_t12_alias_part(auto rawt, auto smap, auto tpset, auto to, bool ret) {
  if (xae_t12_opt_type_p(rawt)) {
    return xae_t12_alias_part(al_head(al_tail(rawt)), smap, tpset, to, false);
  } else if (al_truthy(xae_t15_record_form_p(rawt))) {
    return xae_t12_alias_parts(
      xae_t12_rec_leaves(al_list(rawt), nullptr),
      smap,
      tpset,
      to,
      nullptr
    );
  } else if (al_is_pair(xae_t12_ctr_elems(rawt, smap))) {
    return xae_t12_alias_parts(xae_t12_ctr_elems(rawt, smap), smap, tpset, to, nullptr);
  } else if (ret &&
    al_is_pair(rawt) &&
    (xae_proper_list_len_loop(rawt, int64_t{0}) == int64_t{2}) &&
    xae_t12_ret_pred_form_p(al_head(al_tail(rawt)), smap, tpset)) {
    return xae_t12_alias_part(al_head(rawt), smap, tpset, to, false);
  } else {
    const auto r = [&]() -> AlVal {
      if (al_is_sym(rawt) && (!al_is_null(rawt))) {
        return xae_t12_refine_of(rawt, smap, tpset);
      } else if (al_is_pair(rawt) && xae_t12_refine_p(rawt, smap, tpset)) {
        return xae_t12_refine_of(al_head(rawt), smap, tpset);
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(r)) {
      return xae_t12_lvl_lets(al_tail(r), al_head(r), to, nullptr, nullptr);
    } else if (!(al_equal(xae_t12_recal_name(rawt, smap, tpset), ""))) {
      return xae_t12_rec_alias_part(rawt, smap, tpset, to);
    } else if (al_is_sym(rawt) && (!al_is_null(rawt))) {
      return xae_t12_ctr_alias_part(rawt, smap, tpset, to);
    } else {
      return nullptr;
    }
  }
}

/// Every field predicate of the record a record alias names (`(type E (record (:port Pos)))` or
/// `(type E (record (:port (i64 p (pos-p p)))))`, chained or generic), inline field specs included, plus any
/// alias-contributed predicates of a generic record alias's type arguments. Mirrors `xae-t12-ctr-alias-part`.
[[nodiscard]] AlVal xae_t12_rec_alias_part(auto rawt, auto smap, auto tpset, auto to) {
  const auto nm = xae_t12_recal_name(rawt, smap, tpset);
  const auto rhs = al_if(al_equal(nm, ""), [&]() { return nullptr; }, [&]() { return xae_t12_recal_rhs(nm, smap, int64_t{0}); });
  const auto arec = al_if(al_equal(nm, ""), [&]() { return nullptr; }, [&]() { return xae_lookup_alias(nm, smap); });
  const auto rtps = al_if(((!al_is_null(arec)) && al_is_pair(al_at_c<0>(arec))), [&]() { return xae_tparam_set(al_at_c<0>(arec), tpset); }, [&]() { return tpset; });
  const auto own = [&]() -> AlVal {
    if (al_is_null(rhs)) {
      return nullptr;
    } else {
      return xae_t12_ctr_full_parts(
        al_list(rhs),
        smap,
        rtps,
        to,
        nullptr,
        al_put(AlMap{}, nm, true),
        int64_t{0}
      );
    }
  }();
  if (al_is_pair(rawt)) {
    return al_append(own, xae_t12_alias_parts(al_tail(rawt), smap, tpset, to, nullptr));
  } else {
    return own;
  }
}

/// Every element and key predicate of the container a container alias name declares (`(type Evens (list Even))`,
/// chained or nullable), inline element specs included: the declaration is expanded at the use site. nil for a type
/// parameter of `tpset` or any other name. Mirrors the compiler's `xa-ref-ctr-alias-part`.
[[nodiscard]] AlVal xae_t12_ctr_alias_part(auto rawt, auto smap, auto tpset, auto to) {
  const auto nm = al_string_downcase(al_str(rawt));
  if (al_has(tpset, nm)) {
    return nullptr;
  } else {
    const auto rhs = xae_t12_ctr_alias_rhs(nm, smap, int64_t{0});
    if (al_is_null(rhs)) {
      return nullptr;
    } else {
      return xae_t12_ctr_full_parts(
        al_list(rhs),
        smap,
        tpset,
        to,
        nullptr,
        al_put(AlMap{}, nm, true),
        int64_t{0}
      );
    }
  }
}

/// The target the non-generic alias `nm` declares, followed through plain and nullable alias chains (16 hops), when it
/// is a container or a nullable container whose elements may be refined; nil otherwise.
[[nodiscard]] AlVal xae_t12_ctr_alias_rhs(std::string nm, auto smap, int64_t n) {
  const auto arec = al_if((n > int64_t{16}), [&]() { return nullptr; }, [&]() { return xae_lookup_alias(nm, smap); });
  if (al_is_null(arec) || (!al_is_null(al_at_c<0>(arec)))) {
    return nullptr;
  } else {
    const auto u = xae_t12_unwrap_opt(al_at_c<1>(arec));
    if (al_is_pair(xae_t12_ctr_ref_elems(u, smap))) {
      return al_at_c<1>(arec);
    } else if (al_is_sym(u) && (!al_is_null(u))) {
      return xae_t12_ctr_alias_rhs(al_string_downcase(al_str(u)), smap, al_fx_add(n, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Worker of `xae-t12-ctr-alias-part` over a worklist of types as written: the predicate levels of every refined alias
/// and inline refinement spec found through `(? ...)` wrappers, container elements, record fields and container aliases
/// (each followed once, `seen`), one `(let ((b to)) p ...)` each, at most 512 steps.
[[nodiscard]] AlVal xae_t12_ctr_full_parts(auto todo, auto smap, auto tpset, auto to, auto acc, auto seen, int64_t n) {
  if ((!al_is_pair(todo)) || (n > int64_t{512})) {
    return acc;
  } else {
    const auto u = xae_t12_unwrap_opt(al_head(todo));
    const auto rest = al_tail(todo);
    if (al_is_sym(u) && (!al_is_null(u))) {
      const auto nm = al_string_downcase(al_str(u));
      const auto r = xae_t12_refine_of(u, smap, tpset);
      const auto rnm = al_if(((!al_is_null(r)) || al_has(seen, nm)), [&]() { return ""; }, [&]() { return xae_t12_recal_name(u, smap, tpset); });
      const auto crhs = al_if(((!al_is_null(r)) || (!(al_equal(rnm, ""))) || al_has(seen, nm) || al_has(tpset, nm)), [&]() { return nullptr; }, [&]() { return xae_t12_ctr_alias_rhs(nm, smap, int64_t{0}); });
      if (!al_is_null(r)) {
        return xae_t12_ctr_full_parts(
          rest,
          smap,
          tpset,
          to,
          al_append(acc, xae_t12_lvl_lets(al_tail(r), al_head(r), to, nullptr, nullptr)),
          seen,
          al_fx_add(n, int64_t{1})
        );
      } else if (!(al_equal(rnm, ""))) {
        const auto arec = xae_lookup_alias(rnm, smap);
        const auto rtps = al_if(((!al_is_null(arec)) && al_is_pair(al_at_c<0>(arec))), [&]() { return xae_tparam_set(al_at_c<0>(arec), tpset); }, [&]() { return tpset; });
        const auto acc1 = xae_t12_ctr_full_parts(
          al_list(xae_t12_recal_rhs(rnm, smap, int64_t{0})),
          smap,
          rtps,
          to,
          acc,
          al_put(seen, rnm, true),
          al_fx_add(n, int64_t{1})
        );
        return xae_t12_ctr_full_parts(
          rest,
          smap,
          tpset,
          to,
          acc1,
          al_put(seen, rnm, true),
          al_fx_add(n, int64_t{1})
        );
      } else if (!al_is_null(crhs)) {
        return xae_t12_ctr_full_parts(
          al_cons(crhs, rest),
          smap,
          tpset,
          to,
          acc,
          al_put(seen, nm, true),
          al_fx_add(n, int64_t{1})
        );
      } else {
        return xae_t12_ctr_full_parts(rest, smap, tpset, to, acc, seen, al_fx_add(n, int64_t{1}));
      }
    } else if (!(al_equal(xae_t12_recal_name(u, smap, tpset), ""))) {
      const auto rnm = xae_t12_recal_name(u, smap, tpset);
      const auto acc1 = [&]() -> AlVal {
        if (al_has(seen, rnm)) {
          return acc;
        } else {
          const auto arec = xae_lookup_alias(rnm, smap);
          const auto rtps = al_if(((!al_is_null(arec)) && al_is_pair(al_at_c<0>(arec))), [&]() { return xae_tparam_set(al_at_c<0>(arec), tpset); }, [&]() { return tpset; });
          return xae_t12_ctr_full_parts(
            al_list(xae_t12_recal_rhs(rnm, smap, int64_t{0})),
            smap,
            rtps,
            to,
            acc,
            al_put(seen, rnm, true),
            al_fx_add(n, int64_t{1})
          );
        }
      }();
      const auto acc2 = al_if(al_is_pair(u), [&]() { return al_append(acc1, xae_t12_alias_parts(al_tail(u), smap, tpset, to, nullptr)); }, [&]() { return acc1; });
      return xae_t12_ctr_full_parts(
        rest,
        smap,
        tpset,
        to,
        acc2,
        al_put(seen, rnm, true),
        al_fx_add(n, int64_t{1})
      );
    } else if (xae_t12_refine_p(u, smap, tpset)) {
      return xae_t12_ctr_full_parts(
        al_cons(al_head(u), rest),
        smap,
        tpset,
        to,
        al_append(acc, xae_t12_lvl_lets(
          al_tail(al_tail(u)),
          al_string_downcase(al_str(al_head(al_tail(u)))),
          to,
          nullptr,
          nullptr
        )),
        seen,
        al_fx_add(n, int64_t{1})
      );
    } else if (al_is_pair(xae_t12_ctr_ref_elems(u, smap))) {
      return xae_t12_ctr_full_parts(
        al_append(xae_t12_ctr_ref_elems(u, smap), rest),
        smap,
        tpset,
        to,
        acc,
        seen,
        al_fx_add(n, int64_t{1})
      );
    } else if (al_truthy(xae_t15_record_form_p(u))) {
      return xae_t12_ctr_full_parts(
        al_append(xae_t12_rec_leaves(al_list(u), nullptr), rest),
        smap,
        tpset,
        to,
        acc,
        seen,
        al_fx_add(n, int64_t{1})
      );
    } else {
      return xae_t12_ctr_full_parts(rest, smap, tpset, to, acc, seen, al_fx_add(n, int64_t{1}));
    }
  }
}

/// `xae-t12-alias-part` of every field type of an inline record (`xae-t12-rec-leaves`), appended in turn.
[[nodiscard]] AlVal xae_t12_alias_parts(auto ts, auto smap, auto tpset, auto to, auto acc) {
  if (!al_is_pair(ts)) {
    return acc;
  } else {
    return xae_t12_alias_parts(
      al_tail(ts),
      smap,
      tpset,
      to,
      al_append(acc, xae_t12_alias_part(al_head(ts), smap, tpset, to, false))
    );
  }
}

/// True for a nullable `(? T)` type annotation.
[[nodiscard]] bool xae_t12_opt_type_p(auto texpr) {
  return (al_is_pair(texpr) &&
    al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr))) &&
    al_equal(al_string_downcase(al_str(al_head(texpr))), "?") &&
    al_is_pair(al_tail(texpr)) &&
    al_is_null(al_tail(al_tail(texpr))));
}

/// True for a multi-value `(values T0 T1 ...)` return annotation.
[[nodiscard]] bool xae_t12_values_type_p(auto texpr) {
  return (al_is_pair(texpr) &&
    al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr))) &&
    al_equal(al_string_downcase(al_str(al_head(texpr))), "values") &&
    al_is_pair(al_tail(texpr)));
}

/// Hygiene of a `->` return refinement under `locals`, the names its `ensures` sees: one return type, or every slot of a
/// multi-value `(values T0 T1 ...)` return, slot `k` checked over `result` / `__xa_cr<k>` (`xae-t12-values-ret-preds`).
[[nodiscard]] AlVal xae_t12_hy_chk_ret(auto rawret, auto locals, auto smap, auto tpset, std::string ctx) {
  if (xae_t12_values_type_p(rawret)) {
    return xae_t12_hy_chk_binders(
      xae_t12_slot_specs(al_tail(rawret), int64_t{0}, nullptr),
      locals,
      smap,
      tpset,
      ctx
    );
  } else {
    return xae_t12_hy_chk(
      xae_t12_alias_part(rawret, smap, tpset, al_sym("result"), true),
      locals,
      smap,
      ctx
    );
  }
}

/// The slots of a `(values T0 T1 ...)` return as `(name T)` specs over the names their `ensures` binds.
[[nodiscard]] AlVal xae_t12_slot_specs(auto slots, int64_t idx, auto acc) {
  if (!al_is_pair(slots)) {
    return al_reverse(acc);
  } else {
    return xae_t12_slot_specs(
      al_tail(slots),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_list(
        al_if((idx == int64_t{0}), [&]() { return al_sym("result"); }, [&]() { return al_sym(al_cat("__xa_cr", al_str(idx))); }),
        al_head(slots)
      ), acc)
    );
  }
}

/// First key of `ks` that the local set binds, or nil.
[[nodiscard]] AlVal xae_t12_hy_first_hit(auto ks, auto locals) {
  if (!al_is_pair(ks)) {
    return nullptr;
  } else if (al_has(locals, al_head(ks))) {
    return al_head(ks);
  } else {
    return xae_t12_hy_first_hit(al_tail(ks), locals);
  }
}

/// Rejects a contract whose alias predicates call a name a local binding of the expansion site shadows, with the
/// compiler's exact diagnostic: the synthesized `requires` / `ensures` would call that local instead.
[[nodiscard]] AlVal xae_t12_hy_chk(auto ps, auto locals, auto smap, std::string ctx) {
  if (al_is_null(ps) || (al_len(locals) == int64_t{0})) {
    return true;
  } else {
    const auto hit = xae_t12_hy_first_hit(al_map_keys(xae_t12_hy_heads(ps, smap, AlMap{})), locals);
    if (al_is_null(hit)) {
      return true;
    } else {
      return xae_raise(al_cat("Type error: refinement predicate expanded in ", ctx, " calls ", hit, ", which a local binding of the same name shadows there; rename that local"));
    }
  }
}

/// Hygiene of every refined-alias binder of a parameter or field list against the local set.
[[nodiscard]] AlVal xae_t12_hy_chk_binders(auto ps, auto locals, auto smap, auto tpset, std::string ctx) {
  if (!al_is_pair(ps)) {
    return true;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_is_sym(al_head(al_head(ps))) &&
    (!al_is_null(al_head(al_head(ps))))) {
    (void)(xae_t12_hy_chk(
      xae_t12_alias_part(
        al_head(al_tail(al_head(ps))),
        smap,
        tpset,
        al_head(al_head(ps)),
        false
      ),
      locals,
      smap,
      ctx
    ));
    return xae_t12_hy_chk_binders(al_tail(ps), locals, smap, tpset, ctx);
  } else {
    return xae_t12_hy_chk_binders(al_tail(ps), locals, smap, tpset, ctx);
  }
}

/// Hygiene of one `def` / `defun` / `impl` or trait method: parameter predicates against the parameter names its
/// `requires` sees, the return predicate against those plus `result`. `(def f ((x Even) (even-p (fn (i64) bool))) ...)`
/// accepted an odd `Even` through the caller's `even-p` under `--check-contracts`. Its generic type parameters, and
/// `ctps` of an enclosing trait or parameterized impl, name no alias (`(def (id E) ((x E) (even-p i64)) ...)`).
[[nodiscard]] AlVal xae_t12_hy_chk_def(auto f, auto smap, auto ctps) {
  if (!(al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f))))) {
    return true;
  } else {
    const auto ps = al_nth(int64_t{2}, f);
    const auto hdr = al_head(al_tail(f));
    const auto tpset = al_if(al_is_pair(hdr), [&]() { return map_merge(ctps, xae_t12_hdr_tps(al_tail(hdr), AlMap{})); }, [&]() { return ctps; });
    const auto locals = xae_t12_fv_add_names(ps, AlMap{});
    const auto ctx = al_cat(al_string_downcase(al_str(al_head(f))), " ", al_str(al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; })));
    const auto after = al_tail(al_tail(al_tail(f)));
    (void)(xae_t12_hy_chk_binders(ps, locals, smap, tpset, ctx));
    if (al_is_pair(after) &&
      al_is_sym(al_head(after)) &&
      (!al_is_null(al_head(after))) &&
      al_equal(al_string_downcase(al_str(al_head(after))), "->") &&
      al_is_pair(al_tail(after))) {
      return xae_t12_hy_chk_ret(
        al_head(al_tail(after)),
        al_put(locals, "result", true),
        smap,
        tpset,
        ctx
      );
    } else {
      return true;
    }
  }
}

/// Adds the lowercase name of each bare `a` or constrained `(a Ord ...)` entry of a header parameter list to `tps`,
/// without raising on a malformed entry (declaration validation reports those). Mirrors `xa-ref-tp-names`.
[[nodiscard]] AlVal xae_t12_hdr_tps(auto ps, auto tps) {
  if (!al_is_pair(ps)) {
    return tps;
  } else if (al_is_sym(al_head(ps)) && (!al_is_null(al_head(ps)))) {
    return xae_t12_hdr_tps(al_tail(ps), al_put(tps, al_string_downcase(al_str(al_head(ps))), true));
  } else if (al_is_pair(al_head(ps)) &&
    al_is_sym(al_head(al_head(ps))) &&
    (!al_is_null(al_head(al_head(ps))))) {
    return xae_t12_hdr_tps(
      al_tail(ps),
      al_put(tps, al_string_downcase(al_str(al_head(al_head(ps)))), true)
    );
  } else {
    return xae_t12_hdr_tps(al_tail(ps), tps);
  }
}

/// Type parameters a `trait` or parameterized `impl` form gives its members: `(trait (C a) ...)` and `(impl ((a Ord))
/// (Ord (list a)) ...)` bind `a` in every method signature and body. Mirrors the compiler's `xa-ref-scope-tps`.
[[nodiscard]] AlVal xae_t12_ctr_tps(auto f, std::string hn) {
  if (al_equal(hn, "trait") && al_is_pair(al_tail(f)) && al_is_pair(al_head(al_tail(f)))) {
    return xae_t12_hdr_tps(al_tail(al_head(al_tail(f))), AlMap{});
  } else if (al_equal(hn, "impl") &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_is_pair(al_head(al_tail(f))) &&
    al_is_pair(al_nth(int64_t{2}, f)) &&
    al_is_sym(al_head(al_nth(int64_t{2}, f))) &&
    (!(al_is_null(al_head(al_nth(int64_t{2}, f))))) &&
    (!(al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(al_nth(int64_t{2}, f))));
      return (al_equal(h, "def") || al_equal(h, "defun"));
    }())))) {
    return xae_t12_hdr_tps(al_head(al_tail(f)), AlMap{});
  } else {
    return AlMap{};
  }
}

/// Hygiene of a `struct` or ADT variant's refined-alias fields: the generated constructor's `requires` sees every field
/// name, and the compiler's generated accessor `ensures` binds `result`.
[[nodiscard]] AlVal xae_t12_hy_chk_fields(auto fs, auto smap, auto tpset, std::string ctx) {
  return xae_t12_hy_chk_binders(
    fs,
    al_put(xae_t12_fv_add_names(fs, AlMap{}), "result", true),
    smap,
    tpset,
    ctx
  );
}

/// Hygiene of one `struct` / `defstruct`, its grouped field-list syntax unwrapped exactly as the evaluator does; its own
/// type parameters name no alias.
[[nodiscard]] AlVal xae_t12_hy_chk_struct(auto f, auto smap) {
  if (!al_is_pair(al_tail(f))) {
    return true;
  } else {
    const auto hinfo = xae_parse_type_hdr(al_head(al_tail(f)), "Struct error");
    const auto tpset = xae_tparam_set(al_at_c<2>(hinfo), AlMap{});
    return xae_t12_hy_chk_fields(
      xae_defstruct_raw_fields(al_tail(al_tail(f)), tpset, smap),
      smap,
      tpset,
      al_cat("struct ", al_string_downcase(al_at_c<0>(hinfo)))
    );
  }
}

/// Hygiene of every variant of one `data` declaration under its type parameters `tpset`.
[[nodiscard]] AlVal xae_t12_hy_chk_vars(auto vs, auto smap, auto tpset, std::string ctx) {
  if (!al_is_pair(vs)) {
    return true;
  } else if (al_is_pair(al_head(vs))) {
    (void)(xae_t12_hy_chk_fields(
      xae_rewrite_fields_type_promote(al_tail(al_head(vs)), smap, tpset, nullptr),
      smap,
      tpset,
      ctx
    ));
    return xae_t12_hy_chk_vars(al_tail(vs), smap, tpset, ctx);
  } else {
    return xae_t12_hy_chk_vars(al_tail(vs), smap, tpset, ctx);
  }
}

/// Hygiene of one `data` declaration.
[[nodiscard]] AlVal xae_t12_hy_chk_data(auto f, auto smap) {
  const auto hinfo = xae_parse_type_hdr(al_head(al_tail(f)), "Data error");
  return xae_t12_hy_chk_vars(
    al_tail(al_tail(f)),
    smap,
    xae_tparam_set(al_at_c<2>(hinfo), AlMap{}),
    al_cat("data ", al_string_downcase(al_at_c<0>(hinfo)))
  );
}

/// True for a required (bodyless) trait method `(m ((x T) ...) -> R ...)`: a symbol head that is no definition keyword,
/// a parameter list and the return arrow. Mirrors the compiler's `xa-ref-req-method-p`.
[[nodiscard]] bool xae_t12_req_method_p(auto m) {
  return (al_is_pair(m) &&
    al_is_sym(al_head(m)) &&
    (!al_is_null(al_head(m))) &&
    (!al_truthy(xae_impl_def_head_p(al_head(m)))) &&
    al_is_pair(al_tail(m)) &&
    (al_is_null(al_head(al_tail(m))) || al_is_pair(al_head(al_tail(m)))) &&
    al_is_pair(al_tail(al_tail(m))) &&
    al_is_sym(al_nth(int64_t{2}, m)) &&
    (!(al_is_null(al_nth(int64_t{2}, m)))) &&
    al_equal(al_str(al_nth(int64_t{2}, m)), "->") &&
    al_is_pair(al_tail(al_tail(al_tail(m)))));
}

/// Hygiene of every member of one trait body under its type parameters `ctps`, skipping a `:super <spec>` clause: a
/// default method as a definition, and a required method's refined parameters against its parameter names and its
/// refined return against those plus `result`, the scopes its carried contracts see in each impl. Mirrors the
/// compiler's `xa-ref-rw-trait-sig` check.
[[nodiscard]] AlVal xae_t12_hy_trait(auto ms, auto smap, auto ctps) {
  if (!al_is_pair(ms)) {
    return true;
  } else if (al_is_sym(al_head(ms)) &&
    (!al_is_null(al_head(ms))) &&
    al_equal(al_string_downcase(al_str(al_head(ms))), ":super")) {
    return xae_t12_hy_trait(
      al_if(al_is_pair(al_tail(ms)), [&]() { return al_tail(al_tail(ms)); }, [&]() { return nullptr; }),
      smap,
      ctps
    );
  } else if (al_is_pair(al_head(ms)) && al_truthy(xae_impl_def_head_p(al_head(al_head(ms))))) {
    (void)(xae_t12_hy_chk_def(al_head(ms), smap, ctps));
    return xae_t12_hy_trait(al_tail(ms), smap, ctps);
  } else if (xae_t12_req_method_p(al_head(ms))) {
    const auto m = al_head(ms);
    const auto locals = xae_t12_fv_add_names(al_head(al_tail(m)), AlMap{});
    const auto ctx = al_cat("method ", al_string_downcase(al_str(al_head(m))));
    (void)(xae_t12_hy_chk_binders(al_head(al_tail(m)), locals, smap, ctps, ctx));
    (void)(xae_t12_hy_chk_ret(
      al_nth(int64_t{3}, m),
      al_put(locals, "result", true),
      smap,
      ctps,
      ctx
    ));
    return xae_t12_hy_trait(al_tail(ms), smap, ctps);
  } else {
    return xae_t12_hy_trait(al_tail(ms), smap, ctps);
  }
}

/// Applies the contract hygiene checks to every definition, `impl` / trait method, `struct` and `data` declaration
/// of an expanded program, inside `progn` and `__xa_mod_top` wrappers alike; `ctps` are the type parameters of an
/// enclosing trait or parameterized impl.
[[nodiscard]] AlVal xae_t12_hy_program(auto forms, auto smap, auto ctps) {
  if (!al_is_pair(forms)) {
    return true;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (!al_is_null(al_head(f))) &&
      al_truthy(xae_case_proper_p(f))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "progn") || al_equal(hn, "module")) {
        (void)(xae_t12_hy_program(al_tail(f), smap, ctps));
      } else if (al_equal(hn, "impl")) {
        (void)(xae_t12_hy_program(al_tail(f), smap, map_merge(ctps, xae_t12_ctr_tps(f, hn))));
      } else if (al_equal(hn, "trait")) {
        (void)(xae_t12_hy_trait(al_tail(al_tail(f)), smap, map_merge(ctps, xae_t12_ctr_tps(f, hn))));
      } else if (al_equal(hn, "__xa_mod_top") && (xae_proper_list_len_loop(f, int64_t{0}) >= int64_t{3})) {
        (void)(xae_t12_hy_program(al_list(al_nth(int64_t{2}, f)), smap, ctps));
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        (void)(xae_t12_hy_chk_def(f, smap, ctps));
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        (void)(xae_t12_hy_chk_struct(f, smap));
      } else if (al_equal(hn, "data") && al_is_pair(al_tail(f))) {
        (void)(xae_t12_hy_chk_data(f, smap));
      } else {
        (void)(true);
      }
    } else {
      (void)(true);
    }
    return xae_t12_hy_program(al_tail(forms), smap, ctps);
  }
}

/// Rejects a written type annotation the compiler reads as an ill-formed type application of a refinement's 0-arity base
/// (`xa-ref-spec-kind`), with its arity diagnostic: a refinement spec `(Base b pred ...)` whose binder `b` is a type
/// parameter of its scope `tps`, and a spec written anywhere but where the desugaring reads one, so inside a `fn` /
/// `or` / generic-struct argument, a unique container, a `lambda` return's `values` slot or an alias body's `(? T)`,
/// where alien-eval accepted it and dropped the predicate. The element and key types of a `list` / `vec` / `pvec` /
/// `map` in a refinement position are refinement positions themselves (Wave-T18D container-element refinements).
/// `mode` names where the annotation sits (`xae-t12-tp-chk-loop`). A refinement's own predicates are code, not types.
[[nodiscard]] AlVal xae_t12_tp_chk_type(auto texpr, auto smap, auto tps, int64_t mode) {
  return xae_t12_tp_chk_loop(al_list(al_cons(texpr, mode)), smap, tps);
}

/// Worklist half of `xae-t12-tp-chk-type` over `(node . mode)` items. Mode 0 is a nested type position, which holds no
/// refinement; 1 is a parameter, field or typed binder, a refinement through any `(? T)`; 2 is a definition's return,
/// which adds each `(values ...)` slot and the head of a two-element `(T pred)` return (split as `xae-split-ret-refinement-tp`
/// splits it; a two-element type such as `(list T)` stays a type); 3 is a `lambda` return, which adds only that head; 4
/// is an alias body, a refinement only as it stands. A `(fn (P ...) R)` parameter list is a list of types, each a nested
/// type position, never itself a type node: `(i64 str (list i64))` only looks like a refinement, and reading it as one
/// rejected every valid `(fn (i64 str (list i64)) i64)` (`xae-t12-unrefine` reads it the same way). A Wave-T15 record in
/// any of the modes 1 to 4 makes each field type a mode-1 position (`xae-t12-rec-push`), as the compiler's record
/// desugaring reads it; read as nested type positions, every refined record field failed "Type i64 expects 0 type arguments".
[[nodiscard]] AlVal xae_t12_tp_chk_loop(auto stk, auto smap, auto tps) {
  if (!al_is_pair(stk)) {
    return true;
  } else {
    const auto x = al_head(al_head(stk));
    const auto m = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    if (!al_is_pair(x)) {
      return xae_t12_tp_chk_loop(rem, smap, tps);
    } else if ((m >= int64_t{1}) && (m <= int64_t{3}) && xae_t12_opt_type_p(x)) {
      return xae_t12_tp_chk_loop(al_cons(al_cons(al_head(al_tail(x)), int64_t{1}), rem), smap, tps);
    } else if ((m >= int64_t{1}) && al_truthy(xae_t15_record_form_p(x))) {
      return xae_t12_tp_chk_loop(xae_t12_rec_push(al_tail(x), rem), smap, tps);
    } else if ((m == int64_t{2}) && xae_t12_values_type_p(x)) {
      return xae_t12_tp_chk_loop(xae_t12_qq_push_elems(al_tail(x), int64_t{1}, rem), smap, tps);
    } else if (((m == int64_t{2}) || (m == int64_t{3})) &&
      (xae_proper_list_len_loop(x, int64_t{0}) == int64_t{2}) &&
      al_truthy(xae_case_proper_p(x)) &&
      (!(al_is_null(al_tail(xae_split_ret_refinement_tp(x, smap, tps)))))) {
      return xae_t12_tp_chk_loop(al_cons(al_cons(al_head(x), int64_t{1}), rem), smap, tps);
    } else if (xae_t12_fn_type_p(x)) {
      return xae_t12_tp_chk_loop(
        xae_t12_qq_push_elems(
          al_head(al_tail(x)),
          int64_t{0},
          xae_t12_qq_push_elems(al_tail(al_tail(x)), int64_t{0}, rem)
        ),
        smap,
        tps
      );
    } else if ((m >= int64_t{1}) && al_is_pair(xae_t12_ctr_ref_elems(x, smap))) {
      return xae_t12_tp_chk_loop(
        xae_t12_tp_push_elems(xae_t12_ctr_ref_elems(x, smap), rem),
        smap,
        tps
      );
    } else if ((m == int64_t{0}) && xae_t12_refine_p(x, smap, tps)) {
      return xae_t12_raise_tapp(x, smap);
    } else if (xae_t12_binder_tp_p(x, smap, tps)) {
      return xae_t12_raise_tapp(x, smap);
    } else if (xae_t12_refine_p(x, smap, tps) ||
      (al_is_sym(al_head(x)) &&
        (!al_is_null(al_head(x))) &&
        al_equal(al_string_downcase(al_str(al_head(x))), "quote"))) {
      return xae_t12_tp_chk_loop(rem, smap, tps);
    } else {
      return xae_t12_tp_chk_loop(xae_t12_qq_push_elems(x, int64_t{0}, rem), smap, tps);
    }
  }
}

/// True for a `(fn (P ...) R [eff])` / `(function ...)` type with a parameter list.
[[nodiscard]] bool xae_t12_fn_type_p(auto x) {
  return (al_is_pair(x) &&
    al_is_sym(al_head(x)) &&
    (!al_is_null(al_head(x))) &&
    al_is_pair(al_tail(x)) &&
    al_is_pair(al_head(al_tail(x))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(x)));
      return (al_equal(h, "fn") || al_equal(h, "function"));
    }()));
}

/// Pushes the element and key types of a container in a refinement position onto the `(node . mode)` worklist: each a
/// refinement position (mode 1), except an inline record, read through any `(? ...)`, whose refined fields the
/// compiler's element checks do not read, so it stays a nested type position (mode 0) as it was before Wave-T18D.
[[nodiscard]] AlVal xae_t12_tp_push_elems(auto es, auto stk) {
  if (!al_is_pair(es)) {
    return stk;
  } else if (al_truthy(xae_t15_record_form_p(xae_t12_unwrap_opt(al_head(es))))) {
    return xae_t12_tp_push_elems(al_tail(es), al_cons(al_cons(al_head(es), int64_t{0}), stk));
  } else {
    return xae_t12_tp_push_elems(al_tail(es), al_cons(al_cons(al_head(es), int64_t{1}), stk));
  }
}

/// Pushes the type of every `(:k T)` / `(:k :opt T)` field of a record's items onto the `(node . mode)` worklist as a
/// mode-1 position; an `&open` row and any malformed item push nothing (the record validator reports those).
[[nodiscard]] AlVal xae_t12_rec_push(auto items, auto stk) {
  if (!al_is_pair(items)) {
    return stk;
  } else if (al_is_pair(al_head(items)) &&
    al_truthy(xae_case_proper_p(al_head(items))) &&
    (xae_proper_list_len_loop(al_head(items), int64_t{0}) == int64_t{2})) {
    return xae_t12_rec_push(
      al_tail(items),
      al_cons(al_cons(al_head(al_tail(al_head(items))), int64_t{1}), stk)
    );
  } else if (al_is_pair(al_head(items)) &&
    al_truthy(xae_case_proper_p(al_head(items))) &&
    (xae_proper_list_len_loop(al_head(items), int64_t{0}) == int64_t{3})) {
    return xae_t12_rec_push(
      al_tail(items),
      al_cons(al_cons(al_nth(int64_t{2}, al_head(items)), int64_t{1}), stk)
    );
  } else {
    return xae_t12_rec_push(al_tail(items), stk);
  }
}

/// The list after the first `k` elements of `x`, or nil when `x` is shorter or dotted before that point.
[[nodiscard]] AlVal xae_t12_tail(int64_t k, auto x) {
  if (k == int64_t{0}) {
    return x;
  } else if (al_is_pair(x)) {
    return xae_t12_tail(al_fx_sub(k, int64_t{1}), al_tail(x));
  } else {
    return nullptr;
  }
}

/// Element `k` of `x`, or nil past its end.
[[nodiscard]] AlVal xae_t12_nth_or(int64_t k, auto x) {
  const auto tl = xae_t12_tail(k, x);
  if (al_is_pair(tl)) {
    return al_head(tl);
  } else {
    return nullptr;
  }
}

/// True for a `def` / `def-` / `defun` / `defun-local` head name.
[[nodiscard]] bool xae_t12_def_hs_p(std::string hs) {
  return (al_equal(hs, "def") ||
    al_equal(hs, "def-") ||
    al_equal(hs, "defun") ||
    al_equal(hs, "defun-local"));
}

/// True when a definition or `lambda` tail starts with a `-> RetType` annotation.
[[nodiscard]] bool xae_t12_arrow_p(auto rest) {
  return (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    (!al_is_null(al_head(rest))) &&
    al_equal(al_string_downcase(al_str(al_head(rest))), "->") &&
    al_is_pair(al_tail(rest)));
}

/// Type parameters a declaration opens for everything inside it, added to `tps`: a generic definition, `trait`, generic
/// `struct` / `defstruct` / `data` or `type` header, and a parameterized `impl`. Only a form in declaration position is
/// a declaration (`xae-t12-sc-decl`). Mirrors `xa-ref-scope-tps`.
[[nodiscard]] AlVal xae_t12_sc_tps(auto x, std::string hs, auto tps) {
  if ((xae_t12_def_hs_p(hs) ||
      al_equal(hs, "trait") ||
      al_equal(hs, "struct") ||
      al_equal(hs, "defstruct") ||
      al_equal(hs, "data") ||
      al_equal(hs, "type")) &&
    al_is_pair(al_tail(x)) &&
    al_is_pair(al_head(al_tail(x)))) {
    return xae_t12_hdr_tps(al_tail(al_head(al_tail(x))), tps);
  } else if (al_equal(hs, "impl")) {
    return map_merge(tps, xae_t12_ctr_tps(x, hs));
  } else {
    return tps;
  }
}

/// The walker scope `env` with the names a binder or parameter list introduces added to its value binders.
[[nodiscard]] AlVal xae_t12_sc_env_add(auto bs, auto env) {
  return al_cons(xae_t12_fv_add_names(bs, al_head(env)), al_tail(env));
}

/// The walker scope `env` with the one lowercase name `s` added to its value binders.
[[nodiscard]] AlVal xae_t12_sc_env_put(std::string s, auto env) {
  return al_cons(al_put(al_head(env), s, true), al_tail(env));
}

/// Pushes every element of a (possibly dotted) form list under one scope; an atom tail holds no form.
[[nodiscard]] AlVal xae_t12_sc_push_list(auto xs, auto env, auto stk) {
  if (al_is_pair(xs)) {
    return xae_t12_sc_push_list(al_tail(xs), env, al_cons(al_cons(al_head(xs), env), stk));
  } else {
    return stk;
  }
}

/// Pushes every element of a (possibly dotted) form list as a form in declaration position, a `#(form env)` item.
[[nodiscard]] AlVal xae_t12_sc_push_decls(auto xs, auto env, auto stk) {
  if (al_is_pair(xs)) {
    return xae_t12_sc_push_decls(
      al_tail(xs),
      env,
      al_cons(std::vector<AlVal>{al_head(xs), env}, stk)
    );
  } else {
    return stk;
  }
}

/// Explicit-stack walk of an expanded program over `(node . (locals . tps))` expression items and `#(form env)` items of
/// forms in declaration position (`xae-t12-sc-decl`), `locals` the value binders and `tps` the generic type parameters
/// in scope: every written type annotation is checked for a refinement binder naming a type parameter of its scope
/// (`xae-t12-tp-chk-type`), and every refined typed `let` / `let*` / `par-let` / `bind` / `mv-let` binder for the
/// use-site hygiene of the check `xae-t12-check-typed-binder` runs, inside inline refinement predicates too, which are
/// code. Quoted data and vector literals hold no code, and a `quasiquote` only its holes. Mirrors the compiler's
/// `xa-ref-hy-walk`.
[[nodiscard]] AlVal xae_t12_sc_walk(auto stk, auto smap) {
  if (!al_is_pair(stk)) {
    return true;
  } else if (al_is_vec(al_head(stk))) {
    return xae_t12_sc_walk(
      xae_t12_sc_decl(al_at_c<0>(al_head(stk)), al_at_c<1>(al_head(stk)), al_tail(stk), smap),
      smap
    );
  } else if (!al_is_pair(al_head(al_head(stk)))) {
    return xae_t12_sc_walk(al_tail(stk), smap);
  } else {
    const auto x = al_head(al_head(stk));
    const auto hs = al_if((al_is_sym(al_head(x)) && (!al_is_null(al_head(x)))), [&]() { return al_string_downcase(al_str(al_head(x))); }, [&]() { return ""; });
    const auto env = al_tail(al_head(stk));
    if (al_equal(hs, "quote") || al_equal(hs, "__xa_vec_lit")) {
      return xae_t12_sc_walk(al_tail(stk), smap);
    } else if (al_equal(hs, "quasiquote")) {
      return xae_t12_sc_walk(xae_t12_sc_push_list(xae_t12_qq_code(x), env, al_tail(stk)), smap);
    } else {
      (void)(xae_t12_sc_chk_node(x, hs, env, smap));
      return xae_t12_sc_walk(xae_t12_sc_push(x, hs, env, al_tail(stk), smap), smap);
    }
  }
}

/// True for a head that declares something in declaration position: a definition, `trait`, `impl`, macro, `struct`,
/// `data` or `type`.
[[nodiscard]] bool xae_t12_decl_hs_p(std::string hs) {
  return (xae_t12_def_hs_p(hs) ||
    al_equal(hs, "trait") ||
    al_equal(hs, "impl") ||
    al_equal(hs, "defmacro") ||
    al_equal(hs, "struct") ||
    al_equal(hs, "defstruct") ||
    al_equal(hs, "data") ||
    al_equal(hs, "type"));
}

/// Checks and pushes one form in declaration position: a top-level form, an element of a `progn` / `module` or the form
/// of a `__xa_mod_top` wrapper there, or a member of an `impl` / `trait` body there. Only there does a definition,
/// `struct`, `data`, `type`, `trait` or `impl` head declare anything, opening its header's type parameters
/// (`xae-t12-sc-tps`); in an expression it calls a local of that name, whose arguments are code: `(type (+ 0 p) ...)`
/// read `p` as a type parameter and falsely rejected a spec binder `p`, and `(type (let (((a Even) y)) a))` dropped the
/// `let` from every check. Mirrors the compiler's `xa-ref-hy-push-decl`.
[[nodiscard]] AlVal xae_t12_sc_decl(auto f, auto env, auto stk, auto smap) {
  const auto hs = al_if((al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))), [&]() { return al_string_downcase(al_str(al_head(f))); }, [&]() { return ""; });
  if (al_equal(hs, "progn") || al_equal(hs, "module")) {
    return xae_t12_sc_push_decls(al_tail(f), env, stk);
  } else if (al_equal(hs, "__xa_mod_top") && al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
    return al_cons(std::vector<AlVal>{al_nth(int64_t{2}, f), env}, stk);
  } else if (!xae_t12_decl_hs_p(hs)) {
    return al_cons(al_cons(f, env), stk);
  } else {
    const auto denv = al_cons(al_head(env), xae_t12_sc_tps(f, hs, al_tail(env)));
    (void)(xae_t12_sc_chk_decl(f, hs, denv, smap));
    return xae_t12_sc_push_decl(f, hs, denv, stk, smap);
  }
}

/// The declaration-scope checks one declaration owes: the types of a definition's parameters and return, of the fields
/// of a `struct` or of every `data` variant, of an alias body and of a `trait`'s required-method signatures
/// (`xae-t12-tp-chk-type`).
[[nodiscard]] AlVal xae_t12_sc_chk_decl(auto f, std::string hs, auto env, auto smap) {
  const auto tps = al_tail(env);
  if (xae_t12_def_hs_p(hs)) {
    return xae_t12_sc_chk_sig(
      xae_t12_nth_or(int64_t{2}, f),
      xae_t12_tail(int64_t{3}, f),
      smap,
      tps,
      int64_t{2}
    );
  } else if (al_equal(hs, "struct") || al_equal(hs, "defstruct")) {
    return xae_t12_sc_chk_fields(
      xae_defstruct_raw_fields(xae_t12_tail(int64_t{2}, f), tps, smap),
      smap,
      tps
    );
  } else if (al_equal(hs, "data")) {
    return xae_t12_sc_chk_variants(xae_t12_tail(int64_t{2}, f), smap, tps);
  } else if (al_equal(hs, "type") && (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3})) {
    return xae_t12_tp_chk_type(al_nth(int64_t{2}, f), smap, tps, int64_t{4});
  } else if (al_equal(hs, "trait")) {
    return xae_t12_sc_chk_trait(xae_t12_tail(int64_t{2}, f), smap, tps);
  } else {
    return true;
  }
}

/// Pushes the code of one declaration under the scopes its checks see: a definition's parts (`xae-t12-sc-push-def`), an
/// `impl`'s members as declarations in turn, a `trait`'s members (`xae-t12-sc-push-trait`), a macro body under its
/// parameters, the field specs of a `struct` or of every `data` variant under the field names and `result`, the
/// predicates of a refined alias `(type Name (Base b pred ...))` under its binder, and those of each field spec of a
/// record alias `(type Name (record ...))`, generic or not, under the spec's binder and the alias's type parameters
/// (`xae-t12-sc-push-raw-leaves`): every use expands them, so `(type (R a) (record (:k (i64 p (let (((b (i64 a (> a 0)))
/// p)) t)))))` ran here while the compiler rejected `(R (list i64))`. A generic refined alias's predicates are read by
/// neither tool, and so not walked. Mirrors the compiler's `xa-ref-chk-rec-decls`.
[[nodiscard]] AlVal xae_t12_sc_push_decl(auto f, std::string hs, auto env, auto stk, auto smap) {
  if (xae_t12_def_hs_p(hs)) {
    return xae_t12_sc_push_def(
      xae_t12_nth_or(int64_t{2}, f),
      xae_t12_tail(int64_t{3}, f),
      env,
      stk,
      smap
    );
  } else if (al_equal(hs, "impl")) {
    return xae_t12_sc_push_decls(al_tail(f), env, stk);
  } else if (al_equal(hs, "trait")) {
    return xae_t12_sc_push_trait(xae_t12_tail(int64_t{2}, f), env, stk, smap);
  } else if (al_equal(hs, "defmacro")) {
    return xae_t12_sc_push_list(
      al_tail(f),
      xae_t12_sc_env_add(xae_t12_nth_or(int64_t{2}, f), env),
      stk
    );
  } else if (al_equal(hs, "struct") || al_equal(hs, "defstruct")) {
    return xae_t12_sc_push_fields(
      xae_defstruct_raw_fields(xae_t12_tail(int64_t{2}, f), al_tail(env), smap),
      env,
      stk,
      smap
    );
  } else if (al_equal(hs, "data")) {
    return xae_t12_sc_push_vars(xae_t12_tail(int64_t{2}, f), env, stk, smap);
  } else if (!(xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3})) {
    return stk;
  } else if (al_truthy(xae_t15_record_form_p(al_nth(int64_t{2}, f)))) {
    return xae_t12_sc_push_raw_leaves(
      xae_t12_rec_leaves(al_list(al_nth(int64_t{2}, f)), nullptr),
      env,
      stk,
      smap
    );
  } else if (al_is_sym(al_head(al_tail(f))) &&
    (!al_is_null(al_head(al_tail(f)))) &&
    xae_t12_refine_p(al_nth(int64_t{2}, f), smap, al_tail(env))) {
    return xae_t12_sc_push_spec(al_nth(int64_t{2}, f), env, stk, smap);
  } else {
    return stk;
  }
}

/// Pushes the predicates of each refinement spec among a record's field types `ts` under `env` plus the spec's binder;
/// a field naming a record alias is left to that alias's own declaration walk.
[[nodiscard]] AlVal xae_t12_sc_push_raw_leaves(auto ts, auto env, auto stk, auto smap) {
  if (!al_is_pair(ts)) {
    return stk;
  } else if (xae_t12_refine_p(al_head(ts), smap, al_tail(env))) {
    return xae_t12_sc_push_raw_leaves(
      al_tail(ts),
      env,
      xae_t12_sc_push_list(
        al_tail(al_tail(al_head(ts))),
        xae_t12_sc_env_put(al_string_downcase(al_str(al_head(al_tail(al_head(ts))))), env),
        stk
      ),
      smap
    );
  } else {
    return xae_t12_sc_push_raw_leaves(al_tail(ts), env, stk, smap);
  }
}

/// Pushes the sub-forms of one expression node with the scope each sees, as the compiler's `xa-ref-hy-push` does: `let`
/// initializers outside and bodies inside the binders, `let*` initializers under the binders before them, each typed
/// binder's inline spec under the binders its check sees (`xae-t12-sc-push-bnd-specs`), `lambda` parts under its
/// parameters (`xae-t12-sc-push-lam`), `bind` / `mv-let` bodies and variable specs under their variables, `match` /
/// `recv-match` bodies under their binders, `case` bodies (never their keys), and every other sub-form under the node's
/// own scope. A definition, `struct`, `data`, `type` or `trait` head here is a call, whose arguments are code.
[[nodiscard]] AlVal xae_t12_sc_push(auto x, std::string hs, auto env, auto stk, auto smap) {
  if (al_equal(hs, "let") || al_equal(hs, "par-let")) {
    return xae_t12_sc_push_bnd_specs(
      xae_t12_nth_or(int64_t{1}, x),
      env,
      false,
      xae_t12_sc_push_inits(
        xae_t12_nth_or(int64_t{1}, x),
        env,
        xae_t12_sc_push_list(
          xae_t12_tail(int64_t{2}, x),
          xae_t12_sc_env_add(xae_t12_nth_or(int64_t{1}, x), env),
          stk
        )
      ),
      smap
    );
  } else if (al_equal(hs, "let*")) {
    return xae_t12_sc_push_bnd_specs(
      xae_t12_nth_or(int64_t{1}, x),
      env,
      true,
      xae_t12_sc_push_seq(
        xae_t12_nth_or(int64_t{1}, x),
        env,
        xae_t12_tail(int64_t{2}, x),
        stk
      ),
      smap
    );
  } else if (al_equal(hs, "if-some") || al_equal(hs, "when-some")) {
    const auto bs0 = xae_t12_nth_or(int64_t{1}, x);
    const auto sbs = al_if((al_is_pair(bs0) && al_is_sym(al_head(bs0))), [&]() { return al_list(bs0); }, [&]() { return bs0; });
    const auto rest = xae_t12_tail(int64_t{2}, x);
    const auto then_es = [&]() -> AlVal {
      if (al_equal(hs, "if-some")) {
        if (al_is_pair(rest)) {
          return al_list(al_head(rest));
        } else {
          return nullptr;
        }
      } else {
        return rest;
      }
    }();
    const auto else_es = al_if((al_equal(hs, "if-some") && al_is_pair(rest)), [&]() { return al_tail(rest); }, [&]() { return nullptr; });
    return xae_t12_sc_push_bnd_specs(
      sbs,
      env,
      true,
      xae_t12_sc_push_seq(sbs, env, then_es, xae_t12_sc_push_list(else_es, env, stk)),
      smap
    );
  } else if (al_equal(hs, "lambda")) {
    return xae_t12_sc_push_lam(
      xae_t12_nth_or(int64_t{1}, x),
      xae_t12_tail(int64_t{2}, x),
      env,
      stk,
      smap
    );
  } else if (al_equal(hs, "bind") || al_equal(hs, "mv-let")) {
    const auto benv = xae_t12_sc_env_add(xae_t12_nth_or(int64_t{1}, x), env);
    return xae_t12_sc_push_var_specs(
      xae_t12_nth_or(int64_t{1}, x),
      benv,
      al_cons(al_cons(xae_t12_nth_or(int64_t{2}, x), env), xae_t12_sc_push_list(xae_t12_tail(int64_t{3}, x), benv, stk)),
      smap
    );
  } else if (al_equal(hs, "if-match") || al_equal(hs, "when-match")) {
    const auto pat = xae_t12_nth_or(int64_t{1}, x);
    const auto scrut = xae_t12_nth_or(int64_t{2}, x);
    const auto rest = xae_t12_tail(int64_t{3}, x);
    const auto penv = al_cons(xae_t12_clause_binds(pat, smap, al_head(env)), al_tail(env));
    const auto then_es = [&]() -> AlVal {
      if (al_equal(hs, "if-match")) {
        if (al_is_pair(rest)) {
          return al_list(al_head(rest));
        } else {
          return nullptr;
        }
      } else {
        return rest;
      }
    }();
    const auto else_es = al_if((al_equal(hs, "if-match") && al_is_pair(rest)), [&]() { return al_tail(rest); }, [&]() { return nullptr; });
    return xae_t12e_sc_push_pat_code(
      pat,
      env,
      smap,
      al_cons(al_cons(scrut, env), xae_t12_sc_push_list(then_es, penv, xae_t12_sc_push_list(else_es, env, stk)))
    );
  } else if (al_equal(hs, "match")) {
    return al_cons(al_cons(xae_t12_nth_or(int64_t{1}, x), env), xae_t12_sc_push_cls(xae_t12_tail(int64_t{2}, x), env, stk, smap));
  } else if (al_equal(hs, "recv-match")) {
    return xae_t12_sc_push_cls(al_tail(x), env, stk, smap);
  } else if (al_equal(hs, "case")) {
    return al_cons(al_cons(xae_t12_nth_or(int64_t{1}, x), env), xae_t12_sc_push_inits(xae_t12_tail(int64_t{2}, x), env, stk));
  } else {
    return xae_t12_sc_push_list(x, env, stk);
  }
}

/// Pushes the initializers of a `let` / `par-let` binding list under the outer scope.
[[nodiscard]] AlVal xae_t12_sc_push_inits(auto bs, auto env, auto stk) {
  if (!al_is_pair(bs)) {
    return stk;
  } else if (al_is_pair(al_head(bs))) {
    return xae_t12_sc_push_inits(
      al_tail(bs),
      env,
      xae_t12_sc_push_list(al_tail(al_head(bs)), env, stk)
    );
  } else {
    return xae_t12_sc_push_inits(al_tail(bs), env, stk);
  }
}

/// Pushes each `let*` initializer under the binders before it, then the body under all of them.
[[nodiscard]] AlVal xae_t12_sc_push_seq(auto bs, auto env, auto body, auto stk) {
  if (!al_is_pair(bs)) {
    return xae_t12_sc_push_list(body, env, stk);
  } else {
    return xae_t12_sc_push_seq(
      al_tail(bs),
      xae_t12_sc_env_add(al_list(al_head(bs)), env),
      body,
      al_if(al_is_pair(al_head(bs)), [&]() { return xae_t12_sc_push_list(al_tail(al_head(bs)), env, stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes the inline spec predicates of each typed binding of a `let` / `par-let` (`seq` nil) or `let*` (`seq` t)
/// binding list under the scope its check sees: the outer scope and the binder itself, plus every earlier binder of a
/// `let*`. Left out, a `(let (((w Even) q)) w)` nested in such a spec escaped the hygiene and type-parameter checks.
[[nodiscard]] AlVal xae_t12_sc_push_bnd_specs(auto bs, auto env, bool seq, auto stk, auto smap) {
  if (!al_is_pair(bs)) {
    return stk;
  } else {
    const auto benv = xae_t12_sc_env_add(al_list(al_head(bs)), env);
    return xae_t12_sc_push_bnd_specs(
      al_tail(bs),
      al_if(seq, [&]() { return benv; }, [&]() { return env; }),
      seq,
      al_if(xae_t12_typed_bnd_p(al_head(bs)), [&]() { return xae_t12_sc_push_spec(al_head(al_tail(al_head(al_head(bs)))), benv, stk, smap); }, [&]() { return stk; }),
      smap
    );
  }
}

/// Pushes the inline spec predicates of each typed `(name T)` variable of a `bind` / `mv-let` under `env`, which binds
/// every variable.
[[nodiscard]] AlVal xae_t12_sc_push_var_specs(auto vs, auto env, auto stk, auto smap) {
  if (!al_is_pair(vs)) {
    return stk;
  } else if (xae_t12_typed_var_p(al_head(vs))) {
    return xae_t12_sc_push_var_specs(
      al_tail(vs),
      env,
      xae_t12_sc_push_spec(al_head(al_tail(al_head(vs))), env, stk, smap),
      smap
    );
  } else {
    return xae_t12_sc_push_var_specs(al_tail(vs), env, stk, smap);
  }
}

/// Pushes a definition's code under the scopes its contracts see: its parameters' inline refinements and its body
/// (each leading `ensures` clause under `result` too) under its parameters, and its `->` return refinement under those
/// plus `result` (`xae-t12-sc-push-ret`). `rest` is everything after the parameter list; a capability clause between the
/// return and the body is skipped as `xa-split-defun-sig` skips it, or the `ensures` behind `!io` lost `result`.
[[nodiscard]] AlVal xae_t12_sc_push_def(auto ps, auto rest, auto env, auto stk, auto smap) {
  const auto penv = xae_t12_sc_env_add(ps, env);
  const auto s1 = xae_t12_sc_push_specs(ps, penv, stk, smap);
  const auto s2 = al_if(xae_t12_arrow_p(rest), [&]() { return xae_t12_sc_push_ret(al_head(al_tail(rest)), penv, false, s1, smap); }, [&]() { return s1; });
  return xae_t12_sc_push_body(
    xae_t12_skip_cap(
      al_if(xae_t12_arrow_p(rest), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; }),
      true
    ),
    penv,
    s2
  );
}

/// Pushes a `lambda`'s code under the scopes the compiler's lowering gives it (`xa-ref-hy-push-lam`): its parameters'
/// inline refinements and its body under its parameters, its return refinement under those plus the guard's `__xa_lrr`.
/// A lambda carries no contract clauses, so a leading `(ensures ...)` in its body is a call, under no `result`.
[[nodiscard]] AlVal xae_t12_sc_push_lam(auto ps, auto rest, auto env, auto stk, auto smap) {
  const auto penv = xae_t12_sc_env_add(ps, env);
  const auto s1 = xae_t12_sc_push_specs(ps, penv, stk, smap);
  const auto s2 = [&]() -> AlVal {
    if (xae_t12_arrow_p(rest)) {
      return xae_t12_sc_push_ret(
        al_head(al_tail(rest)),
        xae_t12_sc_env_put("__xa_lrr", penv),
        true,
        s1,
        smap
      );
    } else {
      return s1;
    }
  }();
  return xae_t12_sc_push_list(
    xae_t12_skip_cap(
      al_if(xae_t12_arrow_p(rest), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; }),
      true
    ),
    penv,
    s2
  );
}

/// A definition, `lambda` or required-method tail after its `->` return with a leading capability clause (`!io`,
/// `(!io !fs)`) dropped. A definition or `lambda` (`more`) has one only when another form follows it, as
/// `xa-defun-split-cap` reads it; a required method has no body, so its clause may end the tail (`xa-ref-sig-parts`).
[[nodiscard]] AlVal xae_t12_skip_cap(auto xs, bool more) {
  if (al_is_pair(xs) &&
    al_truthy(xae_trait_cap_form_p(al_head(xs))) &&
    ((!more) || al_is_pair(al_tail(xs)))) {
    return al_tail(xs);
  } else {
    return xs;
  }
}

/// Pushes the code of a `->` return annotation as the compiler reads it after desugaring (`xa-ref-hy-push-ret`): each
/// slot spec of a definition's `(values ...)` return, an inline spec read through any `(? ...)` and an inline record's,
/// record alias's, container's or container alias's specs (`xae-t12-sc-push-spec`) under `env` plus `result` for a
/// definition, whose `ensures` binds it, or `env` alone for a `lambda`; and both halves of a two-element `(T pred)`
/// return, `pred` under `env` plus `result` and the spec of `T` under the scope its half of the check sees, which
/// `xa-ref-rw-ret` and `xa-ref-lam-ret-pred` conjoin (left out, a nested refined `let` there escaped the hygiene and
/// type-parameter checks). A one-field `(record (:k T))` is no `(T pred)`, and neither is a `(vec E)`: a `(map K V)`,
/// `(? (vec E))` or `(vec E N)` return was never walked, so a refined `let` in its element spec called a parameter
/// `even-p` here.
[[nodiscard]] AlVal xae_t12_sc_push_ret(auto rawret, auto env, bool lam, auto stk, auto smap) {
  const auto u = xae_t12_unwrap_opt(rawret);
  const auto renv = al_if(lam, [&]() { return env; }, [&]() { return xae_t12_sc_env_put("result", env); });
  if ((!lam) && xae_t12_values_type_p(rawret)) {
    return xae_t12_sc_push_slots(al_tail(rawret), renv, stk, smap);
  } else if (xae_t12_refine_p(u, smap, al_tail(env)) ||
    al_truthy(xae_t15_record_form_p(u)) ||
    (!(al_equal(xae_t12_recal_name(u, smap, al_tail(env)), ""))) ||
    (!(al_equal(xae_t12_ctral_name(u, smap, al_tail(env)), ""))) ||
    al_is_pair(xae_t12_ctr_elems(u, smap))) {
    return xae_t12_sc_push_spec(u, renv, stk, smap);
  } else if ((!xae_t12_opt_type_p(rawret)) &&
    al_is_pair(rawret) &&
    (xae_proper_list_len_loop(rawret, int64_t{0}) == int64_t{2})) {
    return al_cons(al_cons(al_head(al_tail(rawret)), xae_t12_sc_env_put("result", env)), xae_t12_sc_push_spec(al_head(rawret), renv, stk, smap));
  } else {
    return stk;
  }
}

/// Pushes the spec predicates of every slot of a `(values T0 T1 ...)` return under `env`.
[[nodiscard]] AlVal xae_t12_sc_push_slots(auto slots, auto env, auto stk, auto smap) {
  if (!al_is_pair(slots)) {
    return stk;
  } else {
    return xae_t12_sc_push_slots(
      al_tail(slots),
      env,
      xae_t12_sc_push_spec(al_head(slots), env, stk, smap),
      smap
    );
  }
}

/// Pushes the predicates of an inline refinement spec `(Base b pred ...)`, read through any nullable `(? ...)` wrapper,
/// under `env` plus its binder, and those of every field spec of an inline record (`xae-t12-rec-leaves`), of the record
/// a record alias or the container a container alias names (`xae-t12-sc-push-recal`) or of every element and key spec
/// of a container (`xae-t12-ctr-elems`) under `env`; any other annotation holds no code. Mirrors
/// `xa-ref-hy-push-spec`: stopping at a record let a nested `(let (((a Even) p)) ...)` in a `(record (:port (i64 p ...)))`
/// field call a local `even-p`, or name a type parameter, and stopping at a container alias did the same for its
/// element specs.
[[nodiscard]] AlVal xae_t12_sc_push_spec(auto texpr, auto env, auto stk, auto smap) {
  const auto u = xae_t12_unwrap_opt(texpr);
  if (xae_t12_refine_p(u, smap, al_tail(env))) {
    return xae_t12_sc_push_list(
      al_tail(al_tail(u)),
      xae_t12_sc_env_put(al_string_downcase(al_str(al_head(al_tail(u)))), env),
      stk
    );
  } else if (al_truthy(xae_t15_record_form_p(u))) {
    return xae_t12_sc_push_leaves(xae_t12_rec_leaves(al_list(u), nullptr), env, stk, smap);
  } else if ((!(al_equal(xae_t12_recal_name(u, smap, al_tail(env)), ""))) ||
    (!(al_equal(xae_t12_ctral_name(u, smap, al_tail(env)), "")))) {
    return xae_t12_sc_push_recal(al_list(u), AlMap{}, env, stk, smap, int64_t{0});
  } else if (al_is_pair(xae_t12_ctr_elems(u, smap))) {
    return xae_t12_sc_push_leaves(xae_t12_ctr_elems(u, smap), env, stk, smap);
  } else {
    return stk;
  }
}

/// Pushes the spec code of the record a record alias names or the container a container alias names, as written
/// (`xae-t12-recal-rhs`, `xae-t12-ctral-rhs`): a binder typed with the alias has those specs checked at its own site, so a
/// refined `let`, `bind` or `lambda` nested in them takes the hygiene and type-parameter checks there; `(let (((a Even)
/// p)) ...)` in such a spec called a parameter `even-p` of the definition whose binder the alias typed. Nested inline
/// records and container key and element types are read in turn (`xae-t12-type-kids`), so a spec inside `(:v (vec (i64 p
/// ...)))` is walked too, and a record or container alias found there is expanded, each once (at most 512 steps).
/// Mirrors the compiler's `xa-ref-hy-push-recal`.
[[nodiscard]] AlVal xae_t12_sc_push_recal(auto todo, auto seen, auto env, auto stk, auto smap, int64_t n) {
  if ((!al_is_pair(todo)) || (n > int64_t{512})) {
    return stk;
  } else {
    const auto u = xae_t12_unwrap_opt(al_head(todo));
    const auto nm = xae_t12_recal_name(u, smap, al_tail(env));
    const auto cn = al_if(al_equal(nm, ""), [&]() { return xae_t12_ctral_name(u, smap, al_tail(env)); }, [&]() { return ""; });
    const auto al = al_if(al_equal(nm, ""), [&]() { return cn; }, [&]() { return nm; });
    if ((!(al_equal(nm, ""))) && (!(al_has(seen, nm)))) {
      return xae_t12_sc_push_recal(
        al_append(xae_t12_rec_leaves(al_list(xae_t12_recal_rhs(nm, smap, int64_t{0})), nullptr), al_tail(todo)),
        al_put(seen, nm, true),
        env,
        stk,
        smap,
        al_fx_add(n, int64_t{1})
      );
    } else if ((!(al_equal(cn, ""))) && (!(al_has(seen, cn)))) {
      return xae_t12_sc_push_recal(
        al_cons(xae_t12_ctral_rhs(cn, smap, int64_t{0}), al_tail(todo)),
        al_put(seen, cn, true),
        env,
        stk,
        smap,
        al_fx_add(n, int64_t{1})
      );
    } else if (!(al_equal(al, ""))) {
      return xae_t12_sc_push_recal(al_tail(todo), seen, env, stk, smap, al_fx_add(n, int64_t{1}));
    } else if (xae_t12_refine_p(u, smap, al_tail(env))) {
      return xae_t12_sc_push_recal(
        al_tail(todo),
        seen,
        env,
        xae_t12_sc_push_list(
          al_tail(al_tail(u)),
          xae_t12_sc_env_put(al_string_downcase(al_str(al_head(al_tail(u)))), env),
          stk
        ),
        smap,
        al_fx_add(n, int64_t{1})
      );
    } else {
      return xae_t12_sc_push_recal(
        al_append(xae_t12_type_kids(u, smap), al_tail(todo)),
        seen,
        env,
        stk,
        smap,
        al_fx_add(n, int64_t{1})
      );
    }
  }
}

/// `xae-t12-sc-push-spec` over the field types of a record (`xae-t12-rec-leaves`), none of them a record.
[[nodiscard]] AlVal xae_t12_sc_push_leaves(auto ts, auto env, auto stk, auto smap) {
  if (!al_is_pair(ts)) {
    return stk;
  } else {
    return xae_t12_sc_push_leaves(
      al_tail(ts),
      env,
      xae_t12_sc_push_spec(al_head(ts), env, stk, smap),
      smap
    );
  }
}

/// Pushes the inline refinements of a parameter or field spec list under `env`: each type annotation's spec predicates
/// and each `(x T pred)` predicate slot. Mirrors `xa-ref-hy-push-specs`.
[[nodiscard]] AlVal xae_t12_sc_push_specs(auto ps, auto env, auto stk, auto smap) {
  if (!al_is_pair(ps)) {
    return stk;
  } else if (al_is_pair(al_head(ps)) && al_is_pair(al_tail(al_head(ps)))) {
    return xae_t12_sc_push_specs(
      al_tail(ps),
      env,
      xae_t12_sc_push_list(
        al_tail(al_tail(al_head(ps))),
        env,
        xae_t12_sc_push_spec(al_head(al_tail(al_head(ps))), env, stk, smap)
      ),
      smap
    );
  } else {
    return xae_t12_sc_push_specs(al_tail(ps), env, stk, smap);
  }
}

/// Pushes a `struct` or ADT variant's field specs under the scope its generated helpers check them in: every field name
/// and `result`, on top of `env`.
[[nodiscard]] AlVal xae_t12_sc_push_fields(auto fs, auto env, auto stk, auto smap) {
  return xae_t12_sc_push_specs(
    fs,
    xae_t12_sc_env_put("result", xae_t12_sc_env_add(fs, env)),
    stk,
    smap
  );
}

/// Pushes the field specs of every `data` variant, each under its own field names (`xae-t12-sc-push-fields`).
[[nodiscard]] AlVal xae_t12_sc_push_vars(auto vs, auto env, auto stk, auto smap) {
  if (!al_is_pair(vs)) {
    return stk;
  } else if (al_is_pair(al_head(vs))) {
    return xae_t12_sc_push_vars(
      al_tail(vs),
      env,
      xae_t12_sc_push_fields(
        xae_rewrite_fields_type_promote(al_tail(al_head(vs)), smap, al_tail(env), nullptr),
        env,
        stk,
        smap
      ),
      smap
    );
  } else {
    return xae_t12_sc_push_vars(al_tail(vs), env, stk, smap);
  }
}

/// Pushes a body: each leading `requires` / `ensures` / `decreases` clause (never the last form) under `env`, an
/// `ensures` one under `env` plus `result`, then the remaining forms under `env`.
[[nodiscard]] AlVal xae_t12_sc_push_body(auto body, auto env, auto stk) {
  if (al_is_pair(body) &&
    al_is_pair(al_tail(body)) &&
    al_is_pair(al_head(body)) &&
    al_is_sym(al_head(al_head(body))) &&
    (!al_is_null(al_head(al_head(body)))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(al_head(body))));
      return (al_equal(h, "requires") || al_equal(h, "ensures") || al_equal(h, "decreases"));
    }())) {
    return xae_t12_sc_push_body(
      al_tail(body),
      env,
      xae_t12_sc_push_list(
        al_tail(al_head(body)),
        al_if(al_equal(al_string_downcase(al_str(al_head(al_head(body)))), "ensures"), [&]() { return al_cons(al_put(al_head(env), "result", true), al_tail(env)); }, [&]() { return env; }),
        stk
      )
    );
  } else {
    return xae_t12_sc_push_list(body, env, stk);
  }
}

/// Pushes `match` / `recv-match` clauses: a guard and body under the variables the pattern binds, an `(:after ms)`
/// timeout clause under the outer scope. The pattern itself is data.
[[nodiscard]] AlVal xae_t12_sc_push_cls(auto cls, auto env, auto stk, auto smap) {
  if (!al_is_pair(cls)) {
    return stk;
  } else if (!al_is_pair(al_head(cls))) {
    return xae_t12_sc_push_cls(al_tail(cls), env, stk, smap);
  } else if (xae_t12_recv_after_p(al_head(al_head(cls)))) {
    return xae_t12_sc_push_cls(
      al_tail(cls),
      env,
      xae_t12_sc_push_list(al_head(cls), env, stk),
      smap
    );
  } else {
    return xae_t12_sc_push_cls(
      al_tail(cls),
      env,
      xae_t12e_sc_push_pat_code(
        al_head(al_head(cls)),
        env,
        smap,
        xae_t12_sc_push_list(
          al_tail(al_head(cls)),
          al_cons(xae_t12_clause_binds(al_head(al_head(cls)), smap, al_head(env)), al_tail(env)),
          stk
        )
      ),
      smap
    );
  }
}

/// Pushes a trait's members: a default `(def m ...)` as a declaration of its own and a required method's code
/// (`xae-t12-sc-push-sig`), skipping a `:super <spec>` clause.
[[nodiscard]] AlVal xae_t12_sc_push_trait(auto ms, auto env, auto stk, auto smap) {
  if (!al_is_pair(ms)) {
    return stk;
  } else if (al_is_sym(al_head(ms)) &&
    (!al_is_null(al_head(ms))) &&
    al_equal(al_string_downcase(al_str(al_head(ms))), ":super")) {
    return xae_t12_sc_push_trait(xae_t12_tail(int64_t{2}, ms), env, stk, smap);
  } else if (xae_t12_req_method_p(al_head(ms))) {
    return xae_t12_sc_push_trait(
      al_tail(ms),
      env,
      xae_t12_sc_push_sig(al_head(ms), env, stk, smap),
      smap
    );
  } else {
    return xae_t12_sc_push_trait(
      al_tail(ms),
      env,
      al_cons(std::vector<AlVal>{al_head(ms), env}, stk),
      smap
    );
  }
}

/// Pushes a required trait method's code under the scopes of the impls it is carried onto: its parameters' inline
/// refinements and its contract clauses under its parameters (`ensures` under `result` too), and its return refinement
/// under those plus `result`. Mirrors the compiler's `xa-ref-hy-push-sig`, which skips a capability clause before the
/// contracts (`xa-ref-sig-parts`): read as a body form, `!io` ended the clause walk and left `result` out of `ensures`.
[[nodiscard]] AlVal xae_t12_sc_push_sig(auto m, auto env, auto stk, auto smap) {
  const auto penv = xae_t12_sc_env_add(al_head(al_tail(m)), env);
  const auto s1 = xae_t12_sc_push_specs(al_head(al_tail(m)), penv, stk, smap);
  const auto s2 = xae_t12_sc_push_ret(al_nth(int64_t{3}, m), penv, false, s1, smap);
  return xae_t12_sc_push_body(
    al_append(xae_t12_skip_cap(xae_t12_tail(int64_t{4}, m), false), al_list(true)),
    penv,
    s2
  );
}

/// The declaration-scope checks one walked expression node owes: the parameter and return types of a `lambda` and the
/// type and hygiene of every refined typed binder (`xae-t12-tp-chk-type`, `xae-t12-sc-chk-bnd`).
[[nodiscard]] AlVal xae_t12_sc_chk_node(auto x, std::string hs, auto env, auto smap) {
  const auto tps = al_tail(env);
  if (al_equal(hs, "lambda")) {
    const auto ps = xae_t12_nth_or(int64_t{1}, x);
    const auto rest = xae_t12_tail(int64_t{2}, x);
    const auto locals = xae_t12_fv_add_names(ps, al_head(env));
    (void)(xae_t12_sc_chk_sig(ps, rest, smap, tps, int64_t{3}));
    (void)(xae_t12_hy_chk_binders(ps, locals, smap, tps, "lambda"));
    if (xae_t12_arrow_p(rest)) {
      return xae_t12_hy_chk_ret(
        al_head(al_tail(rest)),
        al_put(locals, "__xa_lrr", true),
        smap,
        tps,
        "lambda"
      );
    } else {
      return true;
    }
  } else if (al_equal(hs, "let") || al_equal(hs, "par-let")) {
    return xae_t12_sc_chk_let(xae_t12_nth_or(int64_t{1}, x), hs, al_head(env), smap, tps);
  } else if (al_equal(hs, "let*")) {
    return xae_t12_sc_chk_seq(xae_t12_nth_or(int64_t{1}, x), al_head(env), smap, tps);
  } else if (al_equal(hs, "if-some") || al_equal(hs, "when-some")) {
    const auto bs = xae_t12_nth_or(int64_t{1}, x);
    if (al_is_pair(bs) && al_is_pair(al_head(bs))) {
      return xae_t12_sc_chk_seq(bs, al_head(env), smap, tps);
    } else {
      return true;
    }
  } else if (al_equal(hs, "bind") || al_equal(hs, "mv-let")) {
    return xae_t12_sc_chk_vars(
      xae_t12_nth_or(int64_t{1}, x),
      hs,
      xae_t12_fv_add_names(xae_t12_nth_or(int64_t{1}, x), al_head(env)),
      smap,
      tps
    );
  } else {
    return true;
  }
}

/// Checks the parameter types and the `->` return type of one `lambda` (`rmode` 3) or definition (`rmode` 2) signature.
[[nodiscard]] AlVal xae_t12_sc_chk_sig(auto ps, auto rest, auto smap, auto tps, int64_t rmode) {
  (void)(xae_t12_sc_chk_fields(ps, smap, tps));
  if (xae_t12_arrow_p(rest)) {
    return xae_t12_tp_chk_type(al_head(al_tail(rest)), smap, tps, rmode);
  } else {
    return true;
  }
}

/// Checks the type of every `(name T ...)` parameter or field spec of a list.
[[nodiscard]] AlVal xae_t12_sc_chk_fields(auto fs, auto smap, auto tps) {
  if (!al_is_pair(fs)) {
    return true;
  } else if (al_is_pair(al_head(fs)) && al_is_pair(al_tail(al_head(fs)))) {
    (void)(xae_t12_tp_chk_type(al_head(al_tail(al_head(fs))), smap, tps, int64_t{1}));
    return xae_t12_sc_chk_fields(al_tail(fs), smap, tps);
  } else {
    return xae_t12_sc_chk_fields(al_tail(fs), smap, tps);
  }
}

/// Checks the field types of every variant of a `data` declaration.
[[nodiscard]] AlVal xae_t12_sc_chk_variants(auto vs, auto smap, auto tps) {
  if (!al_is_pair(vs)) {
    return true;
  } else if (al_is_pair(al_head(vs))) {
    (void)(xae_t12_sc_chk_fields(
      xae_rewrite_fields_type_promote(al_tail(al_head(vs)), smap, tps, nullptr),
      smap,
      tps
    ));
    return xae_t12_sc_chk_variants(al_tail(vs), smap, tps);
  } else {
    return xae_t12_sc_chk_variants(al_tail(vs), smap, tps);
  }
}

/// Checks the parameter and return types of every required method of a trait body.
[[nodiscard]] AlVal xae_t12_sc_chk_trait(auto ms, auto smap, auto tps) {
  if (!al_is_pair(ms)) {
    return true;
  } else if (xae_t12_req_method_p(al_head(ms))) {
    (void)(xae_t12_sc_chk_fields(al_head(al_tail(al_head(ms))), smap, tps));
    (void)(xae_t12_tp_chk_type(al_nth(int64_t{3}, al_head(ms)), smap, tps, int64_t{2}));
    return xae_t12_sc_chk_trait(al_tail(ms), smap, tps);
  } else {
    return xae_t12_sc_chk_trait(al_tail(ms), smap, tps);
  }
}

/// True for a typed binder `(name T)` of a `let` binding or a `bind` / `mv-let` variable list.
[[nodiscard]] bool xae_t12_typed_var_p(auto v) {
  return (al_is_pair(v) &&
    al_is_sym(al_head(v)) &&
    (!al_is_null(al_head(v))) &&
    al_is_pair(al_tail(v)) &&
    al_is_null(al_tail(al_tail(v))));
}

/// Checks one typed binder `(name T)` of form `hs`: its type's scope, and its alias-contributed predicates against
/// `locals`, the binders in scope where its contract check runs.
[[nodiscard]] AlVal xae_t12_sc_chk_bnd(auto v, std::string hs, auto locals, auto smap, auto tps) {
  (void)(xae_t12_tp_chk_type(al_head(al_tail(v)), smap, tps, int64_t{1}));
  return xae_t12_hy_chk(
    xae_t12_alias_part(al_head(al_tail(v)), smap, tps, al_head(v), false),
    locals,
    smap,
    al_cat(hs, " binder ", al_string_downcase(al_str(al_head(v))))
  );
}

/// Checks a parallel `let` / `par-let`: each typed binding under the outer scope `locals` and the binder itself, the
/// scope its check sees, never a sibling's.
[[nodiscard]] AlVal xae_t12_sc_chk_let(auto bs, std::string hs, auto locals, auto smap, auto tps) {
  if (!al_is_pair(bs)) {
    return true;
  } else if (al_is_pair(al_head(bs)) && xae_t12_typed_var_p(al_head(al_head(bs)))) {
    (void)(xae_t12_sc_chk_bnd(
      al_head(al_head(bs)),
      hs,
      al_put(locals, al_string_downcase(al_str(al_head(al_head(al_head(bs))))), true),
      smap,
      tps
    ));
    return xae_t12_sc_chk_let(al_tail(bs), hs, locals, smap, tps);
  } else {
    return xae_t12_sc_chk_let(al_tail(bs), hs, locals, smap, tps);
  }
}

/// Checks a `let*`: each typed binding under the outer scope, every earlier binder and itself.
[[nodiscard]] AlVal xae_t12_sc_chk_seq(auto bs, auto locals, auto smap, auto tps) {
  if (!al_is_pair(bs)) {
    return true;
  } else {
    const auto nl = xae_t12_fv_add_names(al_list(al_head(bs)), locals);
    if (al_is_pair(al_head(bs)) && xae_t12_typed_var_p(al_head(al_head(bs)))) {
      (void)(xae_t12_sc_chk_bnd(al_head(al_head(bs)), "let*", nl, smap, tps));
    } else {
      (void)(true);
    }
    return xae_t12_sc_chk_seq(al_tail(bs), nl, smap, tps);
  }
}

/// Checks a `bind` / `mv-let` variable list: every typed variable under `locals`, which binds all of them.
[[nodiscard]] AlVal xae_t12_sc_chk_vars(auto vs, std::string hs, auto locals, auto smap, auto tps) {
  if (!al_is_pair(vs)) {
    return true;
  } else if (xae_t12_typed_var_p(al_head(vs))) {
    (void)(xae_t12_sc_chk_bnd(al_head(vs), hs, locals, smap, tps));
    return xae_t12_sc_chk_vars(al_tail(vs), hs, locals, smap, tps);
  } else {
    return xae_t12_sc_chk_vars(al_tail(vs), hs, locals, smap, tps);
  }
}

/// First symbol of a tree that the module privacy map marks private, as its `(name . module)` hit, or nil. A vector, the
/// reader's `#(...)` (a quasiquote's vector template holes included), is searched element by element.
[[nodiscard]] AlVal xae_t12_priv_hit(auto stk, auto privmap) {
  if (!al_is_pair(stk)) {
    return nullptr;
  } else {
    const auto x = al_head(stk);
    if (al_is_pair(x)) {
      return xae_t12_priv_hit(al_cons(al_head(x), al_cons(al_tail(x), al_tail(stk))), privmap);
    } else if (al_is_vec(x)) {
      return xae_t12_priv_hit(
        xae_t12_vec_onto(x, al_fx_sub(al_len(x), int64_t{1}), al_tail(stk)),
        privmap
      );
    } else if (al_is_sym(x) &&
      (!al_is_null(x)) &&
      (!(al_is_null(xae_mod_priv_hit(al_string_downcase(al_str(x)), privmap))))) {
      return xae_mod_priv_hit(al_string_downcase(al_str(x)), privmap);
    } else {
      return xae_t12_priv_hit(al_tail(stk), privmap);
    }
  }
}

/// Pushes the elements of vector `v`, from index `i` down, onto a worklist.
[[nodiscard]] AlVal xae_t12_vec_onto(auto v, int64_t i, auto stk) {
  if (i < int64_t{0}) {
    return stk;
  } else {
    return xae_t12_vec_onto(v, al_fx_sub(i, int64_t{1}), al_cons(al_at(v, i), stk));
  }
}

/// Rejects an exported refined alias whose expanded predicate reaches a name its module keeps private: the predicate
/// is expanded at every use site, and code outside the module may not name a non-exported symbol, so exporting `Even`
/// over a `def-` helper `even-p` left `geo/Even` unusable everywhere outside `geo`. An exported record alias, generic or
/// not, takes the same check over the field specs its uses expand (`xae-t12-rec-reach`): over a private `pos-p`, `(type
/// Cfg (record (:port (i64 p (pos-p p)))))` ran here while every single-unit compiled build failed at the use; an exported
/// container alias takes it over its element specs, as a record's container fields do. Mirrors the compiler's
/// `xa-ref-chk-exported`.
[[nodiscard]] AlVal xae_t12_chk_exported(auto forms, auto smap, auto privmap) {
  if (!al_is_pair(forms)) {
    return true;
  } else {
    const auto f = al_head(forms);
    const auto ty = (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (!al_is_null(al_head(f))) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "type") &&
      (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3}));
    const auto rec = al_and(ty, [&]() -> AlVal { return xae_t15_record_form_p(al_nth(int64_t{2}, f)); });
    const auto hdr = al_if(al_truthy(ty), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
    const auto ctr = al_and(
      ty,
      [&]() -> AlVal {
        return ((!al_truthy(rec)) && (!(al_equal(xae_t12_ctral_name(hdr, smap, AlMap{}), ""))));
      }
    );
    const auto nm = [&]() -> AlVal {
      if (al_truthy(ty) && al_is_sym(hdr) && (!al_is_null(hdr))) {
        return al_string_downcase(al_str(hdr));
      } else if (al_truthy(rec) &&
        al_is_pair(hdr) &&
        al_is_sym(al_head(hdr)) &&
        (!al_is_null(al_head(hdr)))) {
        return al_string_downcase(al_str(al_head(hdr)));
      } else {
        return "";
      }
    }();
    const auto pub = ((al_string_find(nm, "/", int64_t{0}) >= int64_t{0}) &&
      al_is_null(xae_mod_priv_hit(nm, privmap)));
    const auto r = al_if((al_truthy(pub) && (!al_truthy(rec))), [&]() { return xae_t12_refine_of(hdr, smap, AlMap{}); }, [&]() { return nullptr; });
    const auto hit = [&]() -> AlVal {
      if (!al_truthy(pub)) {
        return nullptr;
      } else if (al_truthy(rec) || al_truthy(ctr)) {
        return xae_t12_priv_hit(
          xae_t12_rec_reach(
            al_list(al_nth(int64_t{2}, f)),
            AlMap{},
            smap,
            al_if(al_is_pair(hdr), [&]() { return xae_tparam_set(al_tail(hdr), AlMap{}); }, [&]() { return AlMap{}; }),
            nullptr,
            int64_t{0}
          ),
          privmap
        );
      } else if (al_is_null(r)) {
        return nullptr;
      } else {
        return xae_t12_priv_hit(al_list(al_tail(r)), privmap);
      }
    }();
    if (al_is_null(hit)) {
      return xae_t12_chk_exported(al_tail(forms), smap, privmap);
    } else {
      const auto pn = al_head(hit);
      const auto sl = xae_mod_last_slash(pn, int64_t{0}, int64_t{-1});
      const auto mem = al_if((sl < int64_t{0}), [&]() { return pn; }, [&]() { return al_sub(pn, al_fx_add(sl, int64_t{1}), al_len(pn)); });
      return xae_raise(al_cat("Module error: exported refined type alias ", nm, " calls private symbol ", mem, " of module ", al_tail(hit), "; export ", mem, " or keep the alias private"));
    }
  }
}

/// The code a record or container type's check expands, as a list of predicate lists: each refinement spec's and refined
/// alias field or element type's predicates (`xae-t12-refine-of`, its alias chain included) and those of every record
/// alias (`xae-t12-recal-rhs`) and container alias (`xae-t12-ctral-rhs`) a field or element names, each alias expanded
/// once (at most 512 steps); a container's key and element types are read in turn. Mirrors the compiler's
/// `xa-ref-rec-reach`.
[[nodiscard]] AlVal xae_t12_rec_reach(auto todo, auto seen, auto smap, auto tpset, auto acc, int64_t n) {
  if ((!al_is_pair(todo)) || (n > int64_t{512})) {
    return acc;
  } else {
    const auto u = xae_t12_unwrap_opt(al_head(todo));
    const auto nm = xae_t12_recal_name(u, smap, tpset);
    const auto cn = al_if(al_equal(nm, ""), [&]() { return xae_t12_ctral_name(u, smap, tpset); }, [&]() { return ""; });
    const auto al = al_if(al_equal(nm, ""), [&]() { return cn; }, [&]() { return nm; });
    if (al_truthy(xae_t15_record_form_p(u)) || al_is_pair(xae_t12_ctr_elems(u, smap))) {
      return xae_t12_rec_reach(
        al_append(xae_t12_type_kids(u, smap), al_tail(todo)),
        seen,
        smap,
        tpset,
        acc,
        al_fx_add(n, int64_t{1})
      );
    } else if ((!(al_equal(al, ""))) && al_has(seen, al)) {
      return xae_t12_rec_reach(al_tail(todo), seen, smap, tpset, acc, al_fx_add(n, int64_t{1}));
    } else if (!(al_equal(nm, ""))) {
      return xae_t12_rec_reach(
        al_append(xae_t12_rec_leaves(al_list(xae_t12_recal_rhs(nm, smap, int64_t{0})), nullptr), al_tail(todo)),
        al_put(seen, nm, true),
        smap,
        tpset,
        acc,
        al_fx_add(n, int64_t{1})
      );
    } else if (!(al_equal(cn, ""))) {
      return xae_t12_rec_reach(
        al_cons(xae_t12_ctral_rhs(cn, smap, int64_t{0}), al_tail(todo)),
        al_put(seen, cn, true),
        smap,
        tpset,
        acc,
        al_fx_add(n, int64_t{1})
      );
    } else {
      const auto r = xae_t12_refine_of(u, smap, tpset);
      return xae_t12_rec_reach(
        al_tail(todo),
        seen,
        smap,
        tpset,
        al_if(al_is_null(r), [&]() { return acc; }, [&]() { return al_cons(al_tail(r), acc); }),
        al_fx_add(n, int64_t{1})
      );
    }
  }
}

/// Lowercase name of the record alias `u` names, plain `Cfg` or applied `(Cfg i64)` (`xae-t12-recal-rhs`), or ""; a type
/// parameter of `tpset` names no alias. Mirrors the compiler's `xa-ref-recal-name`.
[[nodiscard]] std::string xae_t12_recal_name(auto u, auto smap, auto tpset) {
  const auto h = [&]() -> AlVal {
    if (al_is_sym(u) && (!al_is_null(u))) {
      return u;
    } else if (al_is_pair(u) &&
      al_truthy(xae_case_proper_p(u)) &&
      al_is_sym(al_head(u)) &&
      (!al_is_null(al_head(u))) &&
      (!al_truthy(xae_t15_record_form_p(u)))) {
      return al_head(u);
    } else {
      return nullptr;
    }
  }();
  const auto s = al_if(al_is_null(h), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(h)); });
  if (al_equal(s, "") || al_has(tpset, s) || al_is_null(xae_t12_recal_rhs(s, smap, int64_t{0}))) {
    return "";
  } else {
    return s;
  }
}

/// The record form alias `nm` declares, followed through plain and (for 0-arity aliases) nullable alias chains (16 hops)
/// and as written, or nil.
[[nodiscard]] AlVal xae_t12_recal_rhs(std::string nm, auto smap, int64_t n) {
  const auto arec = al_if((n > int64_t{16}), [&]() { return nullptr; }, [&]() { return xae_lookup_alias(nm, smap); });
  if (al_is_null(arec)) {
    return nullptr;
  } else {
    const auto rhs = al_at_c<1>(arec);
    const auto u = al_if(al_is_null(al_at_c<0>(arec)), [&]() { return xae_t12_unwrap_opt(rhs); }, [&]() { return rhs; });
    if (al_truthy(xae_t15_record_form_p(u))) {
      return u;
    } else if (al_is_sym(u) && (!al_is_null(u))) {
      return xae_t12_recal_rhs(al_string_downcase(al_str(u)), smap, al_fx_add(n, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Lowercase name of the container alias `u` names (`xae-t12-ctral-rhs`), or ""; a type parameter of `tpset` names no
/// alias. Mirrors the compiler's `xa-ref-ctral-name`.
[[nodiscard]] std::string xae_t12_ctral_name(auto u, auto smap, auto tpset) {
  const auto s = al_if((al_is_sym(u) && (!al_is_null(u))), [&]() { return al_string_downcase(al_str(u)); }, [&]() { return ""; });
  if (al_equal(s, "") || al_has(tpset, s) || al_is_null(xae_t12_ctral_rhs(s, smap, int64_t{0}))) {
    return "";
  } else {
    return s;
  }
}

/// The container or nullable `(? T)` form the non-generic alias `nm` declares (`xae-t12-ctr-form-p`), followed through
/// plain and nullable alias chains (16 hops) and as written, or nil: the targets of the compiler's container alias table.
[[nodiscard]] AlVal xae_t12_ctral_rhs(std::string nm, auto smap, int64_t n) {
  const auto arec = al_if((n > int64_t{16}), [&]() { return nullptr; }, [&]() { return xae_lookup_alias(nm, smap); });
  if (al_is_null(arec) || (!al_is_null(al_at_c<0>(arec)))) {
    return nullptr;
  } else {
    const auto u = xae_t12_unwrap_opt(al_at_c<1>(arec));
    if (xae_t12_ctr_form_p(al_at_c<1>(arec), smap)) {
      return al_at_c<1>(arec);
    } else if (al_is_sym(u) && (!al_is_null(u))) {
      return xae_t12_ctral_rhs(al_string_downcase(al_str(u)), smap, al_fx_add(n, int64_t{1}));
    } else {
      return nullptr;
    }
  }
}

/// Qualifies a refinement spec annotation written inside lexical scope `lex`: the base as a type, and every predicate
/// as an expression with `lex` and the binder in scope, so a predicate calling a module helper names it qualified
/// while a parameter or local of the same name stays the local.
[[nodiscard]] AlVal xae_t12_mod_rw_rtype(auto texpr, auto tpset, auto env, auto lex) {
  return al_cons(xae_mod_rw_type(al_head(texpr), tpset, env), al_cons(al_head(al_tail(texpr)), xae_mod_rw_exprs(
    al_tail(al_tail(texpr)),
    al_put(lex, al_string_downcase(al_str(al_head(al_tail(texpr)))), true),
    env
  )));
}

/// `xae-mod-rw-type` for an annotation inside lexical scope `lex` (parameters, enclosing locals). A refinement spec is
/// read through the `(? T)` and `(values T ...)` wrappers the checks read it through, through the field types of a
/// `(record ...)` (`xae-t15-mod-rw-record`) and through a container's key and element types (`xae-t12-mod-ctr-p`), keeping
/// `lex`: `xae-mod-rw-type` rewrote a spec there with an empty scope, so a parameter `lim` read by `(? (i64 p (funcall lim
/// p)))` became the module helper `m/lim`, and `(vec (i64 p (pos-p p)))` called a top-level `pos-p` instead of the
/// module's own. Mirrors the compiler's `xa-mod-rw-type-lex`.
[[nodiscard]] AlVal xae_mod_rw_type_lex(auto texpr, auto tpset, auto env, auto lex) {
  if (al_truthy(xae_t21a_ntbase_p(texpr))) {
    return al_list(
      xae_t21a_ntbase_tag,
      xae_mod_rw_type_lex(al_head(al_tail(texpr)), tpset, env, lex)
    );
  } else if (xae_t12_wrap_type_p(texpr)) {
    return al_cons(al_head(texpr), xae_mod_rw_wrap_types(al_tail(texpr), tpset, env, lex, nullptr));
  } else if (al_truthy(xae_t15_record_form_p(texpr))) {
    return xae_t15_mod_rw_record(texpr, tpset, env, lex);
  } else if (xae_t12_mod_ctr_p(texpr, tpset, env)) {
    return al_cons(xae_mod_rw_type(al_head(texpr), tpset, env), xae_mod_rw_wrap_types(al_tail(texpr), tpset, env, lex, nullptr));
  } else if (xae_t12_refine_shape_p(texpr) && xae_t12_mod_refine_base_p(al_head(texpr), tpset, env)) {
    return xae_t12_mod_rw_rtype(texpr, tpset, env, lex);
  } else {
    return xae_mod_rw_type(texpr, tpset, env);
  }
}

/// True for a container annotation whose key and element types may carry refinement specs: a `list`, `vec`, `vector`,
/// `pvec` or `map` form, unique or length-indexed (`xae-t12-ctr-elems`), whose head names neither a type parameter nor a
/// type the module rewrite env sees. Mirrors the compiler's `xa-mod-ctr-type-p`.
[[nodiscard]] bool xae_t12_mod_ctr_p(auto texpr, auto tpset, auto env) {
  return (al_is_pair(texpr) &&
    al_truthy(xae_case_proper_p(texpr)) &&
    al_is_sym(al_head(texpr)) &&
    (!al_is_null(al_head(texpr))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(texpr)));
      const auto n = xae_proper_list_len_loop(texpr, int64_t{0});
      return al_and(
        al_or(
          ((n == int64_t{2}) &&
            (al_equal(h, "list") ||
              al_equal(h, "vec") ||
              al_equal(h, "vector") ||
              al_equal(h, "pvec") ||
              al_equal(h, "!vec"))),
          [&]() -> AlVal {
            return al_or(
              ((n == int64_t{3}) &&
                (al_equal(h, "vec") || al_equal(h, "vector") || al_equal(h, "!vec")) &&
                xae_t12_len_idx_p(al_nth(int64_t{2}, texpr))),
              [&]() -> AlVal {
                return ((n == int64_t{3}) && (al_equal(h, "map") || al_equal(h, "!map")));
              }
            );
          }
        ),
        [&]() -> AlVal {
          return ((!(al_has(tpset, h))) &&
            al_is_null(xae_mod_lookup_type_arity(
              h,
              map_merge(al_vec_get_or(env, int64_t{12}, AlMap{}), xae_mod_all_types_map(env)),
              al_at_c<5>(env),
              al_at_c<6>(env)
            )));
        }
      );
    }()));
}

/// True for a container annotation the module rewriter reads (`xae-t12-mod-ctr-p`) whose key or element types reach an
/// inline refinement spec through `(? T)` wrappers, inline record fields and nested containers: `-> (vec (i64 p (> p (len
/// result))))` is that container type, its spec reading `result`, while `-> (vec (non-empty result))` stays a `(T pred)`
/// return. Mirrors the compiler's `xa-mod-ctr-spec-p`.
[[nodiscard]] bool xae_t12_mod_ctr_spec_p(auto texpr, auto tpset, auto env) {
  return (xae_t12_mod_ctr_p(texpr, tpset, env) &&
    xae_t12_mod_spec_leaf_p(al_tail(texpr), tpset, env, int64_t{0}));
}

/// Worklist worker of `xae-t12-mod-ctr-spec-p` over the types on `stk`, bounded by a node budget (false past it).
[[nodiscard]] bool xae_t12_mod_spec_leaf_p(auto stk, auto tpset, auto env, int64_t n) {
  if ((!al_is_pair(stk)) || (n > int64_t{4096})) {
    return false;
  } else {
    const auto u = xae_t12_unwrap_opt(al_head(stk));
    if (xae_t12_refine_shape_p(u) && xae_t12_mod_refine_base_p(al_head(u), tpset, env)) {
      return true;
    } else if (al_truthy(xae_t15_record_form_p(u))) {
      return xae_t12_mod_spec_leaf_p(
        xae_t12_rec_leaves(al_list(u), al_tail(stk)),
        tpset,
        env,
        al_fx_add(n, int64_t{1})
      );
    } else if (xae_t12_mod_ctr_p(u, tpset, env)) {
      return xae_t12_mod_spec_leaf_p(
        al_append(al_tail(u), al_tail(stk)),
        tpset,
        env,
        al_fx_add(n, int64_t{1})
      );
    } else {
      return xae_t12_mod_spec_leaf_p(al_tail(stk), tpset, env, al_fx_add(n, int64_t{1}));
    }
  }
}

/// True for a container annotation (`xae-t12-ctr-elems`) whose key or element types reach an inline refinement spec
/// (`xae-t12-spec-leaves`), so the two-element return `-> (vec (i64 p (> p (len result))))` is the container type the
/// compiler's desugaring reads, not a `(T pred)` whose predicate `(i64 p ...)` failed `--check-contracts` with
/// `Unbound symbol: i64`.
[[nodiscard]] bool xae_t12_ctr_spec_p(auto texpr, auto smap, auto tpset) {
  const auto ks = xae_t12_ctr_elems(texpr, smap);
  return (al_is_pair(ks) &&
    xae_t12_any_refine_p(xae_t12_spec_leaves(ks, smap, nullptr), smap, tpset));
}

/// True when some type of `us` is a refinement spec in scope `smap` / `tpset` (`xae-t12-refine-p`).
[[nodiscard]] bool xae_t12_any_refine_p(auto us, auto smap, auto tpset) {
  if (!al_is_pair(us)) {
    return false;
  } else if (xae_t12_refine_p(al_head(us), smap, tpset)) {
    return true;
  } else {
    return xae_t12_any_refine_p(al_tail(us), smap, tpset);
  }
}

/// True for the nullable `(? T)` and multi-value `(values T ...)` type wrappers, as proper lists.
[[nodiscard]] bool xae_t12_wrap_type_p(auto texpr) {
  return (al_is_pair(texpr) &&
    al_truthy(xae_case_proper_p(texpr)) &&
    al_is_pair(al_tail(texpr)) &&
    (xae_t12_opt_type_p(texpr) || xae_t12_values_type_p(texpr)));
}

/// `xae-mod-rw-type-lex` over the elements of a type wrapper under the same lexical scope.
[[nodiscard]] AlVal xae_mod_rw_wrap_types(auto ts, auto tpset, auto env, auto lex, auto acc) {
  if (!al_is_pair(ts)) {
    return al_reverse(acc);
  } else {
    return xae_mod_rw_wrap_types(
      al_tail(ts),
      tpset,
      env,
      lex,
      al_cons(xae_mod_rw_type_lex(al_head(ts), tpset, env, lex), acc)
    );
  }
}

/// Lexical scope a field type's refinement predicates see: the field's own name, bound by every generated contract.
[[nodiscard]] AlVal xae_t12_field_lex(auto sp) {
  if (al_is_sym(al_head(sp)) && (!al_is_null(al_head(sp)))) {
    return al_put(AlMap{}, al_string_downcase(al_str(al_head(sp))), true);
  } else {
    return AlMap{};
  }
}

/// Qualifies the inline invariant of a `(field T pred)` spec as an expression with the field name in scope; every
/// other spec tail stays verbatim for the field validator.
[[nodiscard]] AlVal xae_t12_mod_rw_field_tail(auto sp, auto env) {
  const auto tl = al_tail(al_tail(sp));
  if (al_is_pair(tl) &&
    al_is_null(al_tail(tl)) &&
    al_is_pair(al_head(tl)) &&
    al_is_sym(al_head(sp)) &&
    (!al_is_null(al_head(sp)))) {
    return al_list(xae_mod_rw_expr(al_head(tl), xae_t12_field_lex(sp), env));
  } else {
    return tl;
  }
}

/// `xae-mtp-rw-type` for a macro-template annotation inside template scope `sc`: a refinement spec keeps its binder
/// and has every predicate rewritten as template code with `sc` and the binder in scope, read through the `(? T)` and
/// `(values T ...)` wrappers, the field types of a `(record ...)` (`xae-mtp-rw-rec-items`) and a container's key and
/// element types (`xae-t12-mod-ctr-p`) too, unless a hole stands for part of the element list, and through each item
/// after a hole head `(,ty T ...)`, which the hole may make any of those wrappers (`xae-mtp-rw-hole-items`). Mirrors the
/// compiler's `xa-mtp-rtype`.
[[nodiscard]] AlVal xae_mtp_rw_rtype(auto texpr, auto mlex, auto env, auto sc) {
  if (al_is_pair(texpr) &&
    al_truthy(xae_case_proper_p(texpr)) &&
    al_truthy(xae_mtp_hole_p(al_head(texpr))) &&
    xae_t12_mtp_no_hole_tail_p(al_tail(texpr))) {
    return al_cons(xae_mtp_hole(al_head(texpr), mlex, env), xae_mtp_rw_hole_items(al_tail(texpr), mlex, env, sc, nullptr));
  } else if (xae_t12_wrap_type_p(texpr) && xae_t12_mtp_no_hole_tail_p(al_tail(texpr))) {
    return al_cons(al_head(texpr), xae_mtp_rw_wrap_types(al_tail(texpr), mlex, env, sc, nullptr));
  } else if (al_truthy(xae_t15_record_form_p(texpr)) &&
    al_truthy(xae_case_proper_p(texpr)) &&
    xae_t12_mtp_no_hole_tail_p(al_tail(texpr))) {
    return al_cons(al_head(texpr), xae_mtp_rw_rec_items(al_tail(texpr), mlex, env, sc, nullptr));
  } else if (xae_t12_mod_ctr_p(texpr, xae_mod_env_tpset(env), env) &&
    xae_t12_mtp_no_hole_tail_p(al_tail(texpr))) {
    return al_cons(xae_mtp_rw_type(al_head(texpr), mlex, env), xae_mtp_rw_wrap_types(al_tail(texpr), mlex, env, sc, nullptr));
  } else if (xae_t12_refine_shape_p(texpr) &&
    xae_t12_mod_refine_base_p(al_head(texpr), xae_mod_env_tpset(env), env)) {
    return al_cons(xae_mtp_rw_type(al_head(texpr), mlex, env), al_cons(al_head(al_tail(texpr)), xae_mtp_list(
      al_tail(al_tail(texpr)),
      xae_mtp_bind(al_head(al_tail(texpr)), sc),
      mlex,
      env
    )));
  } else {
    return xae_mtp_rw_type(texpr, mlex, env);
  }
}

/// Rewrites the items after a hole head `(,ty X ...)`: a keyword-headed `(:k T)` / `(:k :opt T)` record field item as
/// `xae-mtp-rw-rec-items` rewrites one (`,ty` may be `record`), any other item through `xae-mtp-rw-rtype` under template
/// scope `sc`. Mirrors the compiler's `xa-mtp-hole-items`.
[[nodiscard]] AlVal xae_mtp_rw_hole_items(auto items, auto mlex, auto env, auto sc, auto acc) {
  if (!al_is_pair(items)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(items);
    return xae_mtp_rw_hole_items(
      al_tail(items),
      mlex,
      env,
      sc,
      al_cons([&]() -> AlVal {
        if (al_is_pair(a) &&
          al_truthy(xae_case_proper_p(a)) &&
          al_is_sym(al_head(a)) &&
          (!al_is_null(al_head(a))) &&
          al_truthy(xae_t15_kw_sym_p(al_str(al_head(a))))) {
          return al_head(xae_mtp_rw_rec_items(al_list(a), mlex, env, sc, nullptr));
        } else {
          return xae_mtp_rw_rtype(a, mlex, env, sc);
        }
      }(), acc)
    );
  }
}

/// Rewrites the items of a template record type: a `(:k T)` / `(:k :opt T)` field's type through `xae-mtp-rw-rtype`
/// under template scope `sc`, every other part (a key, the `:opt` marker, a hole item, `&open` and its row) as a plain
/// template type. Mirrors the compiler's `xa-mtp-rec-items`.
[[nodiscard]] AlVal xae_mtp_rw_rec_items(auto items, auto mlex, auto env, auto sc, auto acc) {
  if (!al_is_pair(items)) {
    return al_reverse(acc);
  } else {
    const auto a = al_head(items);
    const auto n = al_if((al_is_pair(a) && (!al_truthy(xae_mtp_hole_p(a))) && al_truthy(xae_case_proper_p(a))), [&]() { return xae_proper_list_len_loop(a, int64_t{0}); }, [&]() { return int64_t{0}; });
    return xae_mtp_rw_rec_items(
      al_tail(items),
      mlex,
      env,
      sc,
      al_cons([&]() -> AlVal {
        if (n == int64_t{2}) {
          return al_list(
            xae_mtp_rw_type(al_head(a), mlex, env),
            xae_mtp_rw_rtype(al_head(al_tail(a)), mlex, env, sc)
          );
        } else if (n == int64_t{3}) {
          return al_list(
            xae_mtp_rw_type(al_head(a), mlex, env),
            xae_mtp_rw_type(al_head(al_tail(a)), mlex, env),
            xae_mtp_rw_rtype(al_nth(int64_t{2}, a), mlex, env, sc)
          );
        } else {
          return xae_mtp_rw_type(a, mlex, env);
        }
      }(), acc)
    );
  }
}

/// `xae-mtp-rw-rtype` over the elements of a template type wrapper under the same template scope.
[[nodiscard]] AlVal xae_mtp_rw_wrap_types(auto ts, auto mlex, auto env, auto sc, auto acc) {
  if (!al_is_pair(ts)) {
    return al_reverse(acc);
  } else {
    return xae_mtp_rw_wrap_types(
      al_tail(ts),
      mlex,
      env,
      sc,
      al_cons(xae_mtp_rw_rtype(al_head(ts), mlex, env, sc), acc)
    );
  }
}

/// True when no tail of a template element list is an unquote hole, the dotted `(values . ,rest)` shape the template
/// rewriter reads as one hole.
[[nodiscard]] bool xae_t12_mtp_no_hole_tail_p(auto xs) {
  if (!al_is_pair(xs)) {
    return true;
  } else if (al_truthy(xae_mtp_hole_p(xs))) {
    return false;
  } else {
    return xae_t12_mtp_no_hole_tail_p(al_tail(xs));
  }
}

/// Runs the Wave-T12 static audits over a whole expanded program, after type declarations are prescanned and
/// every annotation has already been validated: the alias capture checks in the compiler's order (every free-variable
/// check, then the alias-mention checks), the exported-alias, hygiene and declaration-scope audits, then the walk. The
/// singleton-symbol and length-variable flow checks (`xae-t12s-program`, tools/eval/xa_eval_t12s.aln) run last.
[[nodiscard]] AlVal xae_t12_static_program(auto forms, auto smap, auto privmap) {
  const auto vmap = xae_t12_collect_vars(forms, smap);
  const auto tfs = xae_t12_type_forms(forms, nullptr);
  const auto rset = xae_t12_rec_alias_set(forms);
  const auto cset = xae_t12_ctr_alias_set(tfs, vmap, AlMap{});
  const auto rtab = map_merge(map_merge(xae_t12_collect_ref_aliases(forms, smap, AlMap{}), rset), cset);
  const auto bans = std::vector<AlVal>{rtab, xae_t12_ctr_rec_set(tfs, vmap, rset), map_merge(cset, rset)};
  (void)(xae_t12_chk_aliases(forms, vmap, bans, int64_t{0}));
  (void)(xae_t12_chk_aliases(forms, vmap, bans, int64_t{1}));
  if (al_len(privmap) == int64_t{0}) {
    (void)(true);
  } else {
    (void)(xae_t12_chk_exported(forms, smap, privmap));
  }
  (void)(xae_t12_hy_program(forms, vmap, AlMap{}));
  (void)(xae_t12_sc_walk(xae_t12_sc_push_decls(forms, al_cons(AlMap{}, AlMap{}), nullptr), vmap));
  (void)(xae_t12_walk_list(
    forms,
    AlMap{},
    xae_t12_collect_noms(forms, AlMap{}, smap),
    smap,
    xae_t12_collect_fsigs(forms, AlMap{})
  ));
  return xae_t12s_program(forms, smap);
}

