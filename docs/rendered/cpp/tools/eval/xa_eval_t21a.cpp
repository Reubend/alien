// [Alien pure view (cpp) | 213 fns, 0 structs | 1 effectful]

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
inline AlVal al_parse_lisp(const std::string&) { return {}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }

[[nodiscard]] bool xae_t21a_chk_no_len_list(auto xs, auto tpset);
[[nodiscard]] AlVal xae_t21a_find_as_alias(auto opts);
[[nodiscard]] bool xae_t21a_chk_nested_list(auto xs, auto maliases);
[[nodiscard]] AlVal xae_t21a_strip_macros_imports(auto forms, auto acc);
[[nodiscard]] AlVal xae_t21a_unwrap_nt(auto ty, auto tpset, auto smap);
[[nodiscard]] AlVal xae_t21a_ta_exp(auto ty, auto tpset, auto sub, bool inbody, auto smap, int64_t depth);
[[nodiscard]] AlVal xae_t21a_ta_exp_list(auto ts, auto tpset, auto sub, bool inbody, auto smap, int64_t depth, auto acc);
[[nodiscard]] bool xae_t21a_check_cycles_all(auto nms, auto smap);
[[nodiscard]] AlVal xae_t21a_erase_all(auto nms, auto smap);
[[nodiscard]] bool xae_t21a_qual_nt_ok_p(bool is_amp, std::string s, auto smap);
[[nodiscard]] AlVal xae_t21a_vfield_names(std::string v, auto fields, auto acc);
[[nodiscard]] bool xae_t21a_chk_externs(auto forms, auto hm, auto smap);
[[nodiscard]] AlVal xae_t21a_top_names(auto forms, auto smap, auto acc, bool defs_p);
[[nodiscard]] AlVal xae_t21a_put_names(auto names, auto m);
[[nodiscard]] bool xae_t21a_chk_extern_hits(auto exts, auto defs);
[[nodiscard]] bool xae_t21a_std_fn_p(std::string low);
[[nodiscard]] bool xae_t21a_helper_of_p(std::string h, auto nms, auto smap);
[[nodiscard]] bool xae_t21a_str_in_p(std::string s, auto xs);
[[nodiscard]] AlVal xae_t21n_unalias_list(auto xs, auto smap, int64_t d, auto acc);
[[nodiscard]] AlVal xae_t21n_with_ty(std::string h, int64_t i, auto args, auto env, auto ctx);
[[nodiscard]] bool xae_t21n_need_p(auto forms);
[[nodiscard]] bool xae_t21n_opt_impls_p(auto forms);
[[nodiscard]] AlVal xae_t21n_name_set(auto xs, auto acc);
[[nodiscard]] AlVal xae_t21n_map_vals(auto m, auto ks, auto acc);
[[nodiscard]] AlVal xae_t21n_gens(auto fsigs, auto ks, auto acc);
[[nodiscard]] AlVal xae_t21n_bimpls(auto forms, auto acc);
[[nodiscard]] AlVal xae_t21n_top_forms(auto forms, auto cx, auto acc);
[[nodiscard]] AlVal xae_t21n_top(auto f, auto cx);
[[nodiscard]] AlVal xae_t21n_items(auto items, auto cx, auto acc);
[[nodiscard]] AlVal xae_t21n_def(auto f, auto cx0);
[[nodiscard]] AlVal xae_t21n_def_abs(auto hdr, auto cx);
[[nodiscard]] AlVal xae_t21n_impl_cx(auto f, auto cx);
[[nodiscard]] AlVal xae_t21n_abs_ctx(std::string name, auto xs, auto cx);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21n_abs_tps(auto xs, auto bs);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t21n_abs_where(auto ws, auto bs, auto fs, auto eqs);
[[nodiscard]] std::string xae_t21n_tr_name(auto x);
[[nodiscard]] AlVal xae_t21n_tr_names(auto trs, auto acc);
[[nodiscard]] AlVal xae_t21n_abs_close(auto ks, auto bs, auto cx, auto acc);
[[nodiscard]] AlVal xae_t21n_tr_closure(auto trs, auto cx, auto acc);
[[nodiscard]] AlVal xae_t21n_fact_close(auto fs, auto cx, auto acc);
[[nodiscard]] AlVal xae_t21n_fact_keys(auto trs, auto ty, auto acc);
[[nodiscard]] std::string xae_t21n_fact_key(std::string tn, auto ty);
[[nodiscard]] AlVal xae_t21n_open_tvs(auto xs, auto acc);
[[nodiscard]] AlVal xae_t21n_param_env(auto ps, auto env, auto cx);
[[nodiscard]] AlVal xae_t21n_ex(auto e, auto env, auto cx);
[[nodiscard]] AlVal xae_t21n_exs(auto es, auto env, auto cx, auto acc);
[[nodiscard]] AlVal xae_t21n_form(std::string h, auto e, auto args, auto env, auto cx);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21n_let_bnds(auto bnds, auto outer, auto cur, bool is_star, auto cx, auto acc);
[[nodiscard]] AlVal xae_t21n_pat_env(auto pat, auto scr_ty, auto env, auto cx);
[[nodiscard]] AlVal xae_t21n_cls(auto cls, auto env, auto cx, AlSym mode, auto scr_ty, auto acc);
[[nodiscard]] AlVal xae_t21n_some(auto e, auto args, auto env, auto cx);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21n_some_bnds(auto bs, auto env, auto cx, auto acc);
[[nodiscard]] bool xae_t21n_sp_method_p(std::string h, auto cx);
[[nodiscard]] AlVal xae_t21n_tcall(auto e, auto args, auto env, auto cx);
[[nodiscard]] AlVal xae_t21n_disp(std::string tnm, std::string m, auto d, auto cx);
[[nodiscard]] bool xae_t21n_chk_p(auto d, std::string tn, auto cx);
[[nodiscard]] bool xae_t21n_known_ty_p(auto ty, std::string tn, auto cx);
[[nodiscard]] bool xae_t21n_builtin_ty_p(std::string h);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21n_tg_bind(auto bi, auto ty, auto cx);
[[nodiscard]] bool xae_t21n_dist_tps_p(auto xs, auto tpset, auto seen);
[[nodiscard]] bool xae_t21n_cs_ok_p(auto cs, auto bm, auto cx, int64_t d, bool raise_p);
[[nodiscard]] bool xae_t21n_cs_walk(auto cs, auto bm, auto chk);
[[nodiscard]] bool xae_t21n_wcs_walk(auto ws, auto bm, auto chk);
[[nodiscard]] bool xae_t21n_trs_ok_p(auto trs, auto bt, auto cx, int64_t d, bool raise_p);
[[nodiscard]] bool xae_t21n_no_impl(auto ty, std::string tn);
[[nodiscard]] AlVal xae_t21n_disp_ty(auto ty);
[[nodiscard]] bool xae_t21n_chk_call(std::string tn, auto d, auto cx);
[[nodiscard]] bool xae_t21n_sups_ok_p(auto ss, auto d, std::string tn, auto cx);
[[nodiscard]] AlVal xae_t21n_all_sups(std::string tn, auto cx);
[[nodiscard]] AlVal xae_t21n_sup_list(std::string tn, auto cx);
[[nodiscard]] AlVal xae_t21n_sups_walk(auto wl, auto cx, auto vis, auto acc);
[[nodiscard]] bool xae_t21n_chk_calls(auto trs, auto d, auto cx);
[[nodiscard]] bool xae_t21n_abs_ment_p(auto d, auto cx);
[[nodiscard]] bool xae_t21n_chk_entail(std::string tn, auto d0, auto cx);
[[nodiscard]] bool xae_t21n_ent_trs(auto trs, auto bt, auto cx);
[[nodiscard]] bool xae_t21n_entailed_p(std::string tn, auto ty, auto cx, int64_t d);
[[nodiscard]] bool xae_t21n_ent_all_p(auto trs, auto bt, auto cx, int64_t d);
[[nodiscard]] bool xae_t21n_free_impls_p(auto trs, std::string hn, auto cx);
[[nodiscard]] bool xae_t21n_cs_free_p(auto cs);
[[nodiscard]] bool xae_t21n_open_p(auto ty, auto tvs);
[[nodiscard]] AlVal xae_t21n_binds_list(auto tps, auto b, auto acc);
[[nodiscard]] AlVal xae_t21n_bdef(auto bi, std::string tnm, std::string m, auto cx);
[[nodiscard]] AlVal xae_t21n_item_def(auto items, std::string m);
[[nodiscard]] AlVal xae_t21n_gcall(std::string h, auto e, auto args, auto env, auto cx);
[[nodiscard]] AlVal xae_t21n_gspec(std::string h, auto atys, auto cx);
[[nodiscard]] AlVal xae_t21n_fill_unbound(auto tps, auto b);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21n_gmatch(auto ps, auto as, auto tpset, auto smap, bool ok, auto b);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21n_gmatch_1(auto p, auto a, auto tpset, auto smap, auto b);
[[nodiscard]] bool xae_t21n_anyb_p(auto ty, auto b);
[[nodiscard]] AlVal xae_t21n_anysub(auto ty, auto b);
[[nodiscard]] bool xae_t21n_gcons_p(auto bt, auto a, auto smap);
[[nodiscard]] AlVal xae_t21n_unopt(auto ty);
[[nodiscard]] AlVal xae_t21n_unopt_list(auto xs, auto acc);
[[nodiscard]] bool xae_t21n_any_p(auto ty);
[[nodiscard]] bool xae_t21n_gen_cs_chk(auto cns, auto wcons, auto b, auto cx);
[[nodiscard]] bool xae_t21n_gcs_walk(auto cns, auto wcons, auto b, auto chk);
[[nodiscard]] AlVal xae_t21n_pack(auto e, auto args, auto env, auto cx);
[[nodiscard]] std::string xae_t21n_pack_key(std::string tnm, auto d, auto cx);
[[nodiscard]] AlVal xae_t21n_pack_specs(std::string tnm, auto d, auto cx);
[[nodiscard]] AlVal xae_t21n_pack_tr_specs(auto trs, auto d, auto cx, auto vis, auto acc);
[[nodiscard]] AlVal xae_t21n_bare_tps(auto tps, auto bl, auto cx, auto acc);
[[nodiscard]] AlVal xae_t21n_trs_only(auto names, auto trss, auto ps, auto acc);
[[nodiscard]] bool xae_t21n_str_mem_p(std::string s, auto xs);
[[nodiscard]] bool xae_t21n_par_chk_at(std::string kind, auto v, auto names, auto trss, std::string tr, std::string key, auto smap);
[[nodiscard]] bool xae_t21n_pack_cs_ok_p(auto cs, auto bm, auto cx);
[[nodiscard]] AlVal xae_t21n_sup_names(auto es, auto acc);
[[nodiscard]] AlVal xae_t21n_pack_m_specs(auto ms, auto bi, std::string tn, std::string hn, auto bl, auto cx, auto acc);
[[nodiscard]] AlVal xae_t21n_steps(auto steps, auto ct, auto env, auto cx, auto acc);
[[nodiscard]] AlVal xae_t21n_step_ty(auto s, auto ct, auto env, auto cx);
[[nodiscard]] AlVal xae_t21n_step_call(std::string h, auto sargs0, auto ct, auto env, auto cx);
[[nodiscard]] std::string xae_t21n_spec_name(std::string kind, std::string id, auto bl);
[[nodiscard]] AlVal xae_t21n_spec_parse(std::string s);
[[nodiscard]] AlVal xae_t21n_scan(auto stk, auto acc);
[[nodiscard]] AlVal xae_t21n_specs(auto todo, int64_t d, auto cx, auto done, auto acc);
[[nodiscard]] AlVal xae_t21n_gen_all(auto ks, auto cx, auto acc);
[[nodiscard]] AlVal xae_t21n_zip(auto tps, auto bl, auto acc);
[[nodiscard]] AlVal xae_t21n_gen(std::string name, auto cx);
[[nodiscard]] AlVal xae_t21n_uncap(auto ty, auto ks);
[[nodiscard]] AlVal xae_t21n_low_set(auto xs, auto acc);
[[nodiscard]] AlVal xae_t21n_syms(auto xs, auto acc);
[[nodiscard]] AlVal xae_t21n_spec_def(auto nm, auto tps, auto f, auto cx);
[[nodiscard]] AlVal xae_t21n_dflts(auto forms, auto cx, auto acc);
[[nodiscard]] AlVal xae_t21n_dflt_ms(auto ds, std::string tnm, std::string tp, auto tg, auto items, auto cx, auto acc);
[[nodiscard]] bool xae_t21n_key_sym_p(auto x);
[[nodiscard]] bool xae_t21n_spec_syms_p(auto xs);

/// Unforgeable marker function tagging the base type of a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`.
[[nodiscard]] AlVal xae_t21a_ntbase_tag() {
  return nullptr;
}

/// True when `x` is a carrier base wrapper `(<xae-t21a-ntbase-tag> Base)`.
[[nodiscard]] bool xae_t21a_ntbase_p(auto x) {
  return (al_is_pair(x) &&
    al_eq(al_head(x), xae_t21a_ntbase_tag) &&
    al_is_pair(al_tail(x)) &&
    al_is_null(al_tail(al_tail(x))));
}

/// True when a struct field-spec list `r2` is a single newtype carrier field `((field (<tag> Base)))`.
[[nodiscard]] bool xae_t21a_carrier_r2_p(auto r2) {
  return (al_is_pair(r2) &&
    al_is_null(al_tail(r2)) &&
    al_truthy([&]() -> AlVal {
      const auto f0 = al_head(r2);
      return (al_is_pair(f0) &&
        al_is_sym(al_head(f0)) &&
        (!al_is_null(al_head(f0))) &&
        al_is_pair(al_tail(f0)) &&
        al_is_null(al_tail(al_tail(f0))) &&
        xae_t21a_ntbase_p(al_head(al_tail(f0))));
    }()));
}

/// True when `args` of a `(struct ...)` form is a desugared newtype carrier `(Hdr (field (<tag> Base)))`.
[[nodiscard]] bool xae_t21a_carrier_args_p(auto args) {
  return (al_is_pair(args) && xae_t21a_carrier_r2_p(al_tail(args)));
}

/// True when top-level form `f` is a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`.
[[nodiscard]] bool xae_t21a_carrier_p(auto f) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    (!al_is_null(al_head(f))) &&
    al_equal(al_string_downcase(al_str(al_head(f))), "struct") &&
    xae_t21a_carrier_args_p(al_tail(f)));
}

/// Unwrap a carrier field list `((field (<tag> Base)))` to `((field Base))` for generic struct field readers.
[[nodiscard]] AlVal xae_t21a_unwrap_carrier_r2(auto r2) {
  const auto f0 = al_head(r2);
  return al_list(al_list(al_head(f0), al_head(al_tail(al_head(al_tail(f0))))));
}

/// Record newtype base metadata into `smap` during type prescanning when `f` is a desugared newtype carrier.
[[nodiscard]] AlVal xae_t21a_prescan_carrier(auto f, std::string nm, auto tps, auto smap) {
  if (!xae_t21a_carrier_p(f)) {
    return smap;
  } else {
    const auto f0 = al_nth(int64_t{2}, f);
    const auto field = al_head(f0);
    const auto base = al_head(al_tail(al_head(al_tail(f0))));
    const auto prev = al_map_get_or(smap, al_sym("__nt_names"), nullptr);
    return al_put(al_put(smap, al_sym(al_cat("__nt_base:", nm)), std::vector<AlVal>{tps, base, field}), al_sym("__nt_names"), al_cons(nm, prev));
  }
}

/// Rejects non-symbols, booleans, keywords, `!`-prefixed names, reader forms, and internal prefixes.
// local
[[nodiscard]] bool xae_t21a_valid_sym_p(auto s) {
  if (al_is_null(al_is_sym(s)) || al_is_null(s) || al_eq(s, true)) {
    return false;
  } else {
    const auto low = al_string_downcase(al_str(s));
    const auto n = al_len(low);
    if (n == int64_t{0}) {
      return false;
    } else if (al_equal(low, "nil") || al_equal(low, "t")) {
      return false;
    } else if ((al_at_c<0>(low) == int64_t{58}) || (al_at_c<0>(low) == int64_t{33})) {
      return false;
    } else if (al_equal(low, "&rest") ||
      al_equal(low, "quote") ||
      al_equal(low, "quasiquote") ||
      al_equal(low, "unquote") ||
      al_equal(low, "unquote-splicing")) {
      return false;
    } else if (al_truthy(xae_str_pfx_p(low, "__xa_")) ||
      al_truthy(xae_str_pfx_p(low, "__xam_")) ||
      al_truthy(xae_str_pfx_p(low, "xa-std-"))) {
      return false;
    } else {
      return true;
    }
  }
}

/// Restricts `xae-t21a-valid-sym-p` to unqualified local binder names (no `/`).
// local
[[nodiscard]] bool xae_t21a_valid_binder_p(auto s) {
  return (xae_t21a_valid_sym_p(s) && (al_string_find(al_str(s), "/", int64_t{0}) < int64_t{0}));
}

/// Legal user type or type-parameter identifier: excludes builtins, `_`, and declaration keywords.
// local
[[nodiscard]] bool xae_t21a_valid_type_ident_p(auto s) {
  return (xae_t21a_valid_binder_p(s) &&
    al_truthy([&]() -> AlVal {
      const auto low = al_string_downcase(al_str(s));
      return ((al_string_find(low, "|", int64_t{0}) >= int64_t{0}) ||
        (al_string_find("|any|t|nil|_|?|or|tuple|future|i64|int|num|number|fixnum|f64|float|bool|boolean|str|string|sym|symbol|slice|strbuf|f64-vec|i64-vec|f32-vec|i32-vec|u8-vec|vec|vector|pvec|map|pid|pair|list|fn|function|values|struct|defstruct|data|type|newtype|trait|impl|record|dyn|pack-dyn|module|import|export|", al_cat("|", low, "|"), int64_t{0}) < int64_t{0}));
    }()));
}

/// Legal `!e` effect parameter in a newtype header (excludes capabilities, `!pure`, `!unique`, and FBIP bases).
// local
[[nodiscard]] bool xae_t21a_valid_eff_param_p(auto s) {
  return (al_is_sym(s) &&
    (!al_is_null(s)) &&
    (!(al_eq(s, true))) &&
    al_truthy([&]() -> AlVal {
      const auto low = al_string_downcase(al_str(s));
      const auto n = al_len(low);
      return al_and(
        (n > int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (al_at_c<0>(low) == int64_t{33}),
            [&]() -> AlVal {
              return al_and(
                (al_string_find(low, "/", int64_t{0}) < int64_t{0}),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto tail = al_sub(low, int64_t{1}, n);
                    return ((!(al_equal(tail, "pure"))) &&
                      (!(al_equal(tail, "unique"))) &&
                      (!al_truthy(xae_cap_name_valid_p(tail))) &&
                      (!al_truthy(xae_type_fbip_base_p(tail))) &&
                      (!(al_equal(tail, "record"))) &&
                      (!(al_equal(tail, "strbuf"))) &&
                      xae_t21a_valid_binder_p(al_sym(tail)));
                  }();
                }
              );
            }
          );
        }
      );
    }()));
}

/// Legal base-type symbol: plain or qualified non-reserved symbols, or `!`-prefixed valid symbols (rejecting `!nil`, `!123`).
// local
[[nodiscard]] bool xae_t21a_valid_type_sym_p(auto s) {
  return (al_is_sym(s) &&
    (!al_is_null(s)) &&
    (!(al_eq(s, true))) &&
    al_truthy([&]() -> AlVal {
      const auto low = al_string_downcase(al_str(s));
      const auto n = al_len(low);
      return al_and(
        (n > int64_t{0}),
        [&]() -> AlVal {
          return al_and(
            (!(al_equal(low, "_"))),
            [&]() -> AlVal {
              return al_and(
                (!(al_at_c<0>(low) == int64_t{47})),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_at(low, al_fx_sub(n, int64_t{1})) == int64_t{47})),
                    [&]() -> AlVal {
                      return [&]() -> AlVal {
                        if (al_at_c<0>(low) == int64_t{33}) {
                          return al_and(
                            (n > int64_t{1}),
                            [&]() -> AlVal {
                              return [&]() -> AlVal {
                                const auto base = al_sub(low, int64_t{1}, n);
                                const auto p = al_try_parse_lisp(base);
                                return ((!(al_equal(base, "_"))) &&
                                  (!(al_at_c<0>(base) == int64_t{47})) &&
                                  al_eq(al_at_c<0>(p), al_sym("ok")) &&
                                  al_equal(al_at_c<1>(p), al_list(al_sym(base))) &&
                                  xae_t21a_valid_sym_p(al_sym(base)));
                              }();
                            }
                          );
                        } else {
                          return xae_t21a_valid_sym_p(s);
                        }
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

/// Validates newtype header parameters and rejects duplicates (case-insensitively, including the type name).
// local
[[nodiscard]] AlVal xae_t21a_check_tparams(auto ps, auto seen, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto tp = al_head(ps);
    const auto ok = (xae_t21a_valid_type_ident_p(tp) || xae_t21a_valid_eff_param_p(tp));
    const auto low = al_if(al_truthy(ok), [&]() { return al_string_downcase(al_str(tp)); }, [&]() { return xae_raise(al_cat("newtype: invalid type parameter ", xae_format_sexp(tp))); });
    if (al_has(seen, low)) {
      return xae_raise(al_cat("newtype: duplicate type parameter ", xae_format_sexp(tp)));
    } else {
      return xae_t21a_check_tparams(al_tail(ps), al_put(seen, low, true), al_cons(low, acc));
    }
  }
}

/// Validates a newtype header (`Name` or `(Name tp1 ...)`), returning the list of lowercased parameter names.
// local
[[nodiscard]] AlVal xae_t21a_check_hdr(auto hdr) {
  if (al_is_sym(hdr) && (!al_is_null(hdr))) {
    if (xae_t21a_valid_type_ident_p(hdr)) {
      return nullptr;
    } else {
      return xae_raise(al_cat("newtype: invalid type name ", xae_format_sexp(hdr)));
    }
  } else if (al_is_pair(hdr) &&
    al_truthy(xae_proper_list_p(hdr)) &&
    xae_t21a_valid_type_ident_p(al_head(hdr))) {
    if (al_is_pair(al_tail(hdr))) {
      return xae_t21a_check_tparams(
        al_tail(hdr),
        al_put(AlMap{}, al_string_downcase(al_str(al_head(hdr))), true),
        nullptr
      );
    } else {
      return xae_raise(al_cat("newtype: generic type header expects at least 1 type parameter ", xae_format_sexp(hdr)));
    }
  } else {
    return xae_raise(al_cat("newtype: invalid type header ", xae_format_sexp(hdr)));
  }
}

/// Raises message 17 if any symbol inside a vector length expression names a header type parameter in `tpset`.
// local
[[nodiscard]] bool xae_t21a_chk_len_expr(auto e, auto tpset) {
  if (al_is_sym(e) && (!al_is_null(e))) {
    const auto low = al_string_downcase(al_str(e));
    if (al_has(tpset, low)) {
      return al_truthy(xae_raise(al_cat("newtype: length parameter ", low, " is not supported in a newtype header")));
    } else {
      return true;
    }
  } else if (al_is_pair(e)) {
    (void)(xae_t21a_chk_len_expr(al_head(e), tpset));
    return xae_t21a_chk_len_expr(al_tail(e), tpset);
  } else {
    return true;
  }
}

/// Recursively scans a newtype base type for any header type parameter used as a vector length index (message 17).
// local
[[nodiscard]] bool xae_t21a_chk_no_len_param(auto ty, auto tpset) {
  if (!(al_is_pair(ty) &&
    al_truthy(xae_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))))) {
    return true;
  } else {
    const auto hs = xae_unbang_type_str(al_head(ty));
    const auto args = al_tail(ty);
    const auto n = xae_proper_list_len_loop(args, int64_t{0});
    if ((al_equal(hs, "vec") || al_equal(hs, "vector")) && (n == int64_t{2})) {
      (void)(xae_t21a_chk_no_len_param(al_head(args), tpset));
      return xae_t21a_chk_len_expr(al_head(al_tail(args)), tpset);
    } else if (al_truthy(xae_typed_vec_head_p(hs)) && (n == int64_t{1})) {
      return xae_t21a_chk_len_expr(al_head(args), tpset);
    } else {
      return xae_t21a_chk_no_len_list(args, tpset);
    }
  }
}

/// Helper walking child type expressions for `xae-t21a-chk-no-len-param`.
// local
[[nodiscard]] bool xae_t21a_chk_no_len_list(auto xs, auto tpset) {
  if (!al_is_pair(xs)) {
    return true;
  } else {
    (void)(xae_t21a_chk_no_len_param(al_head(xs), tpset));
    return xae_t21a_chk_no_len_list(al_tail(xs), tpset);
  }
}

/// Validates a `(newtype Hdr Base [field])` form (messages 1-8 and 17) and emits `(struct Hdr (field (<tag> Base)))`.
// local
[[nodiscard]] AlVal xae_t21a_desugar_one(auto f) {
  if ((!al_truthy(xae_proper_list_p(f))) ||
    (!al_is_pair(al_tail(f))) ||
    (!al_is_pair(al_tail(al_tail(f))))) {
    return xae_raise("newtype: expected (newtype Name BaseType [field-name])");
  } else {
    const auto hdr = al_head(al_tail(f));
    const auto base = al_nth(int64_t{2}, f);
    const auto rest = al_tail(al_tail(al_tail(f)));
    const auto tps = xae_t21a_check_hdr(hdr);
    [[maybe_unused]] const auto _bt = [&]() -> AlVal {
      if (xae_t21a_valid_type_sym_p(base) ||
        (al_is_pair(base) &&
          al_truthy(xae_proper_list_p(base)) &&
          xae_t21a_valid_type_sym_p(al_head(base)) &&
          al_is_pair(al_tail(base)))) {
        return true;
      } else {
        return xae_raise(al_cat("newtype: invalid base type ", xae_format_sexp(base)));
      }
    }();
    const auto field = [&]() -> AlVal {
      if (al_is_null(rest)) {
        return al_sym("val");
      } else if (al_is_pair(rest) && al_is_null(al_tail(rest))) {
        const auto fn = al_head(rest);
        if (xae_t21a_valid_binder_p(fn) &&
          (!(al_equal(al_str(fn), "_"))) &&
          (!(al_equal(al_string_downcase(al_str(fn)), "p")))) {
          return fn;
        } else {
          return xae_raise(al_cat("newtype: invalid field name ", xae_format_sexp(fn)));
        }
      } else {
        return xae_raise("newtype: expected (newtype Name BaseType [field-name])");
      }
    }();
    [[maybe_unused]] const auto _nl = (al_is_null(tps) ? true : xae_t21a_chk_no_len_param(base, xae_tparam_set(tps, AlMap{})));
    return al_list(al_sym("struct"), hdr, al_list(field, al_list(xae_t21a_ntbase_tag, base)));
  }
}

/// True when `hd` names `newtype`, `macros/newtype`, or `<alias>/newtype` for an active `macros` alias in `maliases`.
// local
[[nodiscard]] bool xae_t21a_newtype_head_p(auto hd, auto maliases) {
  return (al_is_sym(hd) &&
    (!al_is_null(hd)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(hd));
      return (al_equal(s, "newtype") ||
        ((al_len(s) > int64_t{8}) &&
          al_equal(al_sub(s, al_fx_sub(al_len(s), int64_t{8}), al_len(s)), "/newtype") &&
          al_has(maliases, al_sub(s, int64_t{0}, al_fx_sub(al_len(s), int64_t{8})))));
    }()));
}

/// True when `forms` defines an explicit `(module macros ...)` declaration.
// local
[[nodiscard]] bool xae_t21a_has_macros_mod_p(auto forms) {
  if (!al_is_pair(forms)) {
    return false;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (!al_is_null(al_head(f))) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "module") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f))) &&
      (!al_is_null(al_head(al_tail(f)))) &&
      al_equal(al_string_downcase(al_str(al_head(al_tail(f)))), "macros")) {
      return true;
    } else {
      return xae_t21a_has_macros_mod_p(al_tail(forms));
    }
  }
}

/// Extract the `:as` alias from an `(import macros ...)` form, returning `(is-macros-import . alias-or-nil)`.
// local
[[nodiscard]] AlVal xae_t21a_parse_macros_import(auto f) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    (!al_is_null(al_head(f))) &&
    al_equal(al_string_downcase(al_str(al_head(f))), "import") &&
    al_is_pair(al_tail(f)) &&
    al_is_sym(al_head(al_tail(f))) &&
    (!al_is_null(al_head(al_tail(f)))) &&
    al_equal(al_string_downcase(al_str(al_head(al_tail(f)))), "macros") &&
    al_truthy(xae_proper_list_p(f))) {
    return al_cons(true, xae_t21a_find_as_alias(al_tail(al_tail(f))));
  } else {
    return al_cons(nullptr, nullptr);
  }
}

/// Scan import option list for `:as <sym>` and return the lowercased alias string or nil.
// local
[[nodiscard]] AlVal xae_t21a_find_as_alias(auto opts) {
  if (!al_is_pair(opts)) {
    return nullptr;
  } else if (al_is_sym(al_head(opts)) &&
    (!al_is_null(al_head(opts))) &&
    al_equal(al_string_downcase(al_str(al_head(opts))), ":as") &&
    al_is_pair(al_tail(opts)) &&
    al_is_sym(al_head(al_tail(opts))) &&
    (!al_is_null(al_head(al_tail(opts))))) {
    return al_string_downcase(al_str(al_head(al_tail(opts))));
  } else {
    return xae_t21a_find_as_alias(al_tail(opts));
  }
}

/// Walk `let`/`let*`/`par-let` binding initializers (skipping binding pair heads like `(newtype 5)`) for `xae-t21a-chk-nested`.
// local
[[nodiscard]] bool xae_t21a_chk_nested_bnds(auto bnds, auto maliases) {
  if (!al_is_pair(bnds)) {
    return true;
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b))) {
      (void)(xae_t21a_chk_nested_list(al_tail(b), maliases));
    } else {
      (void)(true);
    }
    return xae_t21a_chk_nested_bnds(al_tail(bnds), maliases);
  }
}

/// Reject any nested `(newtype Name Base ...)` declaration (2+ args) in expression position (message 9),
/// while allowing binders, parameters, and 1-arg forms named `newtype`.
// local
[[nodiscard]] bool xae_t21a_chk_nested(auto e, auto maliases) {
  if (!al_is_pair(e)) {
    return true;
  } else {
    const auto hd = al_head(e);
    if (al_is_sym(hd) && (!al_is_null(hd))) {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote") ||
        al_equal(hn, "quasiquote") ||
        al_equal(hn, "__xa_vec_lit") ||
        al_equal(hn, "defmacro") ||
        al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type")) {
        return true;
      } else if ((al_equal(hn, "def") ||
          al_equal(hn, "def-") ||
          al_equal(hn, "defun") ||
          al_equal(hn, "defun-local")) &&
        al_is_pair(al_tail(e)) &&
        al_is_pair(al_tail(al_tail(e)))) {
        return xae_t21a_chk_nested_list(al_tail(al_tail(al_tail(e))), maliases);
      } else if (al_equal(hn, "lambda") && al_is_pair(al_tail(e))) {
        return xae_t21a_chk_nested_list(al_tail(al_tail(e)), maliases);
      } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
        al_is_pair(al_tail(e))) {
        (void)(xae_t21a_chk_nested_bnds(al_head(al_tail(e)), maliases));
        return xae_t21a_chk_nested_list(al_tail(al_tail(e)), maliases);
      } else if (xae_t21a_newtype_head_p(hd, maliases) &&
        al_is_pair(al_tail(e)) &&
        al_is_pair(al_tail(al_tail(e)))) {
        return al_truthy(xae_raise("newtype: a newtype declaration is only allowed at top level or directly inside a module"));
      } else {
        return xae_t21a_chk_nested_list(al_tail(e), maliases);
      }
    } else {
      (void)(xae_t21a_chk_nested(hd, maliases));
      return xae_t21a_chk_nested_list(al_tail(e), maliases);
    }
  }
}

/// Walk a list of sub-expressions for `xae-t21a-chk-nested`.
// local
[[nodiscard]] bool xae_t21a_chk_nested_list(auto xs, auto maliases) {
  if (!al_is_pair(xs)) {
    return true;
  } else {
    (void)(xae_t21a_chk_nested(al_head(xs), maliases));
    return xae_t21a_chk_nested_list(al_tail(xs), maliases);
  }
}

/// Desugar one scope's forms (top level or module body), returning `(values out-forms found-newtype-p)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21a_desugar_scope(auto forms, auto maliases, bool has_mm, bool in_mod, auto acc, bool found) {
  if (!al_is_pair(forms)) {
    return std::make_tuple(al_reverse(acc), found);
  } else {
    const auto f = al_head(forms);
    if (!al_is_pair(f)) {
      return xae_t21a_desugar_scope(al_tail(forms), maliases, has_mm, in_mod, al_cons(f, acc), found);
    } else if (xae_t21a_newtype_head_p(al_head(f), maliases)) {
      return xae_t21a_desugar_scope(
        al_tail(forms),
        maliases,
        has_mm,
        in_mod,
        al_cons(xae_t21a_desugar_one(f), acc),
        true
      );
    } else if ((!in_mod) &&
      al_is_sym(al_head(f)) &&
      (!al_is_null(al_head(f))) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "module") &&
      al_is_pair(al_tail(f)) &&
      al_truthy(xae_proper_list_p(f))) {
      const auto [mbody, mfound] = xae_t21a_desugar_scope(
        al_tail(al_tail(f)),
        al_put(AlMap{}, "macros", true),
        has_mm,
        true,
        nullptr,
        false
      );
      const auto mbody2 = al_if((al_truthy(mfound) && (!has_mm)), [&]() { return xae_t21a_strip_macros_imports(mbody, nullptr); }, [&]() { return mbody; });
      return xae_t21a_desugar_scope(
        al_tail(forms),
        maliases,
        has_mm,
        in_mod,
        al_cons(al_cons(al_head(f), al_cons(al_head(al_tail(f)), mbody2)), acc),
        (found || al_truthy(mfound))
      );
    } else {
      const auto mi = xae_t21a_parse_macros_import(f);
      if (al_truthy(al_head(mi))) {
        const auto ma2 = al_if(al_is_null(al_tail(mi)), [&]() { return maliases; }, [&]() { return al_put(maliases, al_tail(mi), true); });
        return xae_t21a_desugar_scope(al_tail(forms), ma2, has_mm, in_mod, al_cons(f, acc), found);
      } else {
        (void)(xae_t21a_chk_nested(f, maliases));
        return xae_t21a_desugar_scope(al_tail(forms), maliases, has_mm, in_mod, al_cons(f, acc), found);
      }
    }
  }
}

/// Drop synthetic `(import macros ...)` directives when no `(module macros ...)` is defined and newtype was used.
// local
[[nodiscard]] AlVal xae_t21a_strip_macros_imports(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return al_reverse(acc);
  } else {
    const auto mi = xae_t21a_parse_macros_import(al_head(forms));
    return xae_t21a_strip_macros_imports(
      al_tail(forms),
      al_if(al_truthy(al_head(mi)), [&]() { return acc; }, [&]() { return al_cons(al_head(forms), acc); })
    );
  }
}

/// Entry point called by `xae-eval-program` to desugar compiler-native `newtype` declarations across top level and modules.
[[nodiscard]] AlVal xae_t21a_desugar_forms(auto forms) {
  const auto has_mm = xae_t21a_has_macros_mod_p(forms);
  const auto [out, found] = xae_t21a_desugar_scope(
    forms,
    al_put(AlMap{}, "macros", true),
    al_truthy(has_mm),
    false,
    nullptr,
    false
  );
  if (al_truthy(found) && (!al_truthy(has_mm))) {
    return xae_t21a_strip_macros_imports(out, nullptr);
  } else {
    return out;
  }
}

/// Extract the base target newtype name of `ty` (unwrapping refinements, `!`, and type aliases), or nil if non-newtype.
// local
[[nodiscard]] AlVal xae_t21a_base_target(auto ty, auto tpset, auto smap, int64_t depth) {
  if (depth > int64_t{32}) {
    return nullptr;
  } else if (al_is_sym(ty) && (!al_is_null(ty))) {
    const auto s = xae_unbang_type_str(ty);
    if (al_has(tpset, s)) {
      return nullptr;
    } else if (al_has(smap, al_sym(al_cat("__nt_base:", s)))) {
      return s;
    } else if (!(al_is_null(xae_lookup_alias(s, smap)))) {
      const auto ar = xae_lookup_alias(s, smap);
      if (al_is_null(al_at_c<0>(ar))) {
        return xae_t21a_base_target(al_at_c<1>(ar), AlMap{}, smap, al_fx_add(depth, int64_t{1}));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty)))) {
    const auto hs = xae_unbang_type_str(al_head(ty));
    if (al_has(smap, al_sym(al_cat("__nt_base:", hs)))) {
      return hs;
    } else if (al_truthy(xae_t12_refine_p(ty, smap, tpset))) {
      return xae_t21a_base_target(al_head(ty), tpset, smap, al_fx_add(depth, int64_t{1}));
    } else if (!(al_is_null(xae_lookup_alias(hs, smap)))) {
      const auto ar = xae_lookup_alias(hs, smap);
      return xae_t21a_base_target(
        al_at_c<1>(ar),
        xae_tparam_set(al_at_c<0>(ar), AlMap{}),
        smap,
        al_fx_add(depth, int64_t{1})
      );
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Slice an ordered cycle path starting at `target`, returning `("a" "b" ... "a")`.
// local
[[nodiscard]] XaeStrList xae_t21a_cycle_slice(XaeStrList path, std::string target) {
  if (!al_is_pair(path)) {
    return al_list(target);
  } else if (al_equal(al_head(path), target)) {
    return al_append(path, al_list(target));
  } else {
    return xae_t21a_cycle_slice(al_tail(path), target);
  }
}

/// True when `target` already appears in `path`.
// local
[[nodiscard]] bool xae_t21a_in_path_p(XaeStrList path, std::string target) {
  return (al_is_pair(path) &&
    (al_equal(al_head(path), target) || xae_t21a_in_path_p(al_tail(path), target)));
}

/// Follow newtype base links from `nm`, raising message 16 on any cycle.
// local
[[nodiscard]] bool xae_t21a_check_one_cycle(std::string nm, XaeStrList path, auto smap) {
  const auto rec = al_get(smap, al_sym(al_cat("__nt_base:", nm)));
  if (al_is_null(rec)) {
    return true;
  } else {
    const auto tpset = xae_tparam_set(al_at_c<0>(rec), AlMap{});
    const auto nxt = xae_t21a_base_target(al_at_c<1>(rec), tpset, smap, int64_t{0});
    if (al_is_null(nxt)) {
      return true;
    } else if (xae_t21a_in_path_p(path, nxt)) {
      return al_truthy(xae_raise(al_cat("newtype: cyclic newtype definition ", al_string_join(xae_t21a_cycle_slice(path, nxt), " -> "))));
    } else {
      return xae_t21a_check_one_cycle(nxt, al_append(path, al_list(nxt)), smap);
    }
  }
}

/// True when a newtype's raw base (or chain target) is `!`-prefixed (affine newtype), following newtype chains with the
/// type aliases of each base expanded as the compiler expands them before it collects newtype bases.
// local
[[nodiscard]] bool xae_t21a_base_affine_p(auto ty, auto tpset, auto smap, int64_t depth) {
  if (depth > int64_t{32}) {
    return false;
  } else {
    const auto ex = xae_t21a_unwrap_nt(
      xae_t21a_ta_exp(ty, tpset, AlMap{}, false, smap, int64_t{0}),
      tpset,
      smap
    );
    const auto hd = [&]() -> AlVal {
      if (al_is_sym(ex) && (!al_is_null(ex))) {
        return ex;
      } else if (al_is_pair(ex) && al_is_sym(al_head(ex)) && (!al_is_null(al_head(ex)))) {
        return al_head(ex);
      } else {
        return nullptr;
      }
    }();
    const auto s = al_if(al_is_null(hd), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(hd)); });
    if (al_is_null(hd)) {
      return false;
    } else if (al_truthy(xae_sym_bang_p(hd))) {
      return true;
    } else if (al_is_sym(ex) && al_has(tpset, s)) {
      return false;
    } else if (al_has(smap, al_sym(al_cat("__nt_base:", s)))) {
      const auto rec = al_get(smap, al_sym(al_cat("__nt_base:", s)));
      return xae_t21a_base_affine_p(
        al_at_c<1>(rec),
        xae_tparam_set(al_at_c<0>(rec), AlMap{}),
        smap,
        al_fx_add(depth, int64_t{1})
      );
    } else {
      return false;
    }
  }
}

/// The nominal `N` for a `(struct N)` the alias expansion wrote for newtype `N`, unless the header parameters `tpset`
/// shadow `N`, as the compiler's `xa-ta-unwrap-nt` gives it back at every use site; any other type is unchanged.
// local
[[nodiscard]] AlVal xae_t21a_unwrap_nt(auto ty, auto tpset, auto smap) {
  if (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "struct") &&
    al_is_pair(al_tail(ty)) &&
    al_is_null(al_tail(al_tail(ty))) &&
    al_is_sym(al_head(al_tail(ty))) &&
    (!al_is_null(al_head(al_tail(ty))))) {
    const auto s = al_string_downcase(al_str(al_head(al_tail(ty))));
    if (al_has(smap, al_sym(al_cat("__nt_base:", s))) && (!(al_has(tpset, s)))) {
      return al_head(al_tail(ty));
    } else {
      return ty;
    }
  } else {
    return ty;
  }
}

/// Type `ty` with its aliases expanded like the compiler's `xa-ta-exp-eval`: an alias becomes its target with the
/// (already expanded) arguments substituted (`sub`), the header parameters `tpset` shadow aliases, and inside an alias
/// body (`inbody`) a bare name of a 0-arity struct, ADT or newtype becomes the capture-free `(struct Name)`, which
/// `xae-t21a-unwrap-nt` turns back into a newtype, so an alias that names a newtype stands for that newtype.
// local
[[nodiscard]] AlVal xae_t21a_ta_exp(auto ty, auto tpset, auto sub, bool inbody, auto smap, int64_t depth) {
  if (depth > int64_t{32}) {
    return ty;
  } else if (al_is_sym(ty) && (!al_is_null(ty))) {
    const auto s = al_string_downcase(al_str(ty));
    const auto ar = al_if((al_has(sub, s) || al_has(tpset, s)), [&]() { return nullptr; }, [&]() { return xae_lookup_alias(s, smap); });
    if (al_has(sub, s)) {
      return al_get(sub, s);
    } else if (al_has(tpset, s)) {
      return ty;
    } else if ((!al_is_null(ar)) && al_is_null(al_at_c<0>(ar))) {
      return xae_t21a_ta_exp(
        al_at_c<1>(ar),
        AlMap{},
        AlMap{},
        true,
        smap,
        al_fx_add(depth, int64_t{1})
      );
    } else if (inbody && al_is_null(ar) && al_equal(xae_lookup_tdecl_arity(s, smap), int64_t{0})) {
      return al_list(al_sym("struct"), ty);
    } else {
      return ty;
    }
  } else if (al_is_pair(ty) &&
    al_truthy(xae_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty)))) {
    const auto hs = al_string_downcase(al_str(al_head(ty)));
    if (al_equal(hs, "struct") || al_equal(hs, "quote")) {
      return ty;
    } else {
      const auto ar = xae_lookup_alias(hs, smap);
      const auto args = xae_t21a_ta_exp_list(al_tail(ty), tpset, sub, inbody, smap, depth, nullptr);
      if ((!al_is_null(ar)) &&
        (xae_proper_list_len_loop(al_at_c<0>(ar), int64_t{0}) == xae_proper_list_len_loop(args, int64_t{0}))) {
        return xae_t21a_ta_exp(
          al_at_c<1>(ar),
          AlMap{},
          xae_t15r_zip_map(al_at_c<0>(ar), args, AlMap{}),
          true,
          smap,
          al_fx_add(depth, int64_t{1})
        );
      } else {
        return al_cons(al_head(ty), args);
      }
    }
  } else {
    return ty;
  }
}

/// Each element of type list `ts` expanded by `xae-t21a-ta-exp`, in order.
// local
[[nodiscard]] AlVal xae_t21a_ta_exp_list(auto ts, auto tpset, auto sub, bool inbody, auto smap, int64_t depth, auto acc) {
  if (!al_is_pair(ts)) {
    return al_reverse(acc);
  } else {
    return xae_t21a_ta_exp_list(
      al_tail(ts),
      tpset,
      sub,
      inbody,
      smap,
      depth,
      al_cons(xae_t21a_ta_exp(al_head(ts), tpset, sub, inbody, smap, al_fx_add(depth, int64_t{1})), acc)
    );
  }
}

/// Compute and memoize the erased runtime descriptor `__nt_erased:<nm>` for one newtype (after cycle checks).
// local
[[nodiscard]] AlVal xae_t21a_erase_one(std::string nm, auto smap) {
  const auto ek = al_sym(al_cat("__nt_erased:", nm));
  if (al_has(smap, ek)) {
    return smap;
  } else {
    const auto rec = al_get(smap, al_sym(al_cat("__nt_base:", nm)));
    if (al_is_null(rec)) {
      return smap;
    } else {
      const auto tpset = xae_tparam_set(al_at_c<0>(rec), AlMap{});
      const auto base = al_at_c<1>(rec);
      const auto nxt = xae_t21a_base_target(base, tpset, smap, int64_t{0});
      const auto sm1 = al_if(al_is_null(nxt), [&]() { return smap; }, [&]() { return xae_t21a_erase_one(nxt, smap); });
      const auto pt = xae_norm_type(base, tpset, sm1);
      const auto aff = xae_t21a_base_affine_p(base, tpset, sm1, int64_t{0});
      return al_put(al_put(sm1, ek, pt), al_sym(al_cat("__nt_affine:", nm)), aff);
    }
  }
}

/// Check all prescanned newtypes for cycles (message 16) and populate `__nt_erased:<n>` and `__nt_affine:<n>`.
[[nodiscard]] AlVal xae_t21a_finalize_prescan(auto nt_names, auto smap) {
  if (al_is_null(nt_names)) {
    return smap;
  } else {
    [[maybe_unused]] const auto _chk = xae_t21a_check_cycles_all(nt_names, smap);
    return xae_t21a_erase_all(nt_names, smap);
  }
}

/// Helper running cycle detection over all prescanned newtype names.
// local
[[nodiscard]] bool xae_t21a_check_cycles_all(auto nms, auto smap) {
  if (!al_is_pair(nms)) {
    return true;
  } else {
    (void)(xae_t21a_check_one_cycle(al_head(nms), al_list(al_head(nms)), smap));
    return xae_t21a_check_cycles_all(al_tail(nms), smap);
  }
}

/// Helper computing erased runtime descriptors for all prescanned newtype names.
// local
[[nodiscard]] AlVal xae_t21a_erase_all(auto nms, auto smap) {
  if (!al_is_pair(nms)) {
    return smap;
  } else {
    return xae_t21a_erase_all(al_tail(nms), xae_t21a_erase_one(al_head(nms), smap));
  }
}

/// True when `x` is a `&`-prefixed borrow type symbol (`&Buf`, `&Ids`), excluding `&rest` and `&open`.
[[nodiscard]] bool xae_t21a_sym_amp_p(auto x) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(x));
      return ((al_len(s) > int64_t{1}) &&
        (al_at_c<0>(s) == int64_t{38}) &&
        (!(al_equal(s, "&rest"))) &&
        (!(al_equal(s, "&open"))));
    }()));
}

/// True when `hd` is a `!`- or `&`-prefixed symbol whose tail names a declared newtype in `smap`.
[[nodiscard]] bool xae_t21a_qual_nt_head_p(auto hd, auto smap) {
  return ((al_truthy(xae_sym_bang_p(hd)) || xae_t21a_sym_amp_p(hd)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(hd));
      return ((al_len(s) > int64_t{1}) &&
        al_has(smap, al_sym(al_cat("__nt_erased:", al_sub(s, int64_t{1}, al_len(s))))));
    }()));
}

/// Human-readable erased base name of declared newtype `nm` in `smap` for diagnostics 14 and 15.
[[nodiscard]] std::string xae_t21a_erased_name(std::string nm, auto smap) {
  const auto pt = al_get(smap, al_sym(al_cat("__nt_erased:", nm)));
  if (al_equal(pt, int64_t{1})) {
    return "i64";
  } else if (al_equal(pt, int64_t{0})) {
    return "any";
  } else if (al_is_pair(pt)) {
    if (al_truthy(xae_or_pt_p(pt))) {
      return "or";
    } else if (al_truthy(xae_opt_pt_p(pt))) {
      return "?";
    } else {
      return al_str(al_head(pt));
    }
  } else if (al_is_str(pt)) {
    if (al_truthy(xae_str_pfx_p(pt, "opt:"))) {
      return al_cat("(? ", al_sub(pt, int64_t{4}, al_len(pt)), ")");
    } else if (al_truthy(xae_str_pfx_p(pt, "tup:"))) {
      return "tuple";
    } else if (al_truthy(xae_str_pfx_p(pt, "sym:"))) {
      return al_cat("'", al_sub(pt, int64_t{4}, al_len(pt)));
    } else {
      return pt;
    }
  } else {
    return "any";
  }
}

/// Raise diagnostic 14 (`!N`) or 15 (`&N`) when newtype `tail` does not erase to an FBIP container base.
// local
[[nodiscard]] AlVal xae_t21a_raise_bad_qual(bool is_amp, std::string tail, auto smap) {
  const auto bn = xae_t21a_erased_name(tail, smap);
  if (is_amp) {
    return xae_raise(al_cat("Type error: &", tail, " is not a borrow type: newtype ", tail, " erases to ", bn, ", which has no borrowed form"));
  } else {
    return xae_raise(al_cat("Type error: !", tail, " is not a unique type: newtype ", tail, " erases to ", bn, ", which has no unique form"));
  }
}

/// Validate a bare `!N` or `&N` newtype annotation, enforcing FBIP base eligibility, top-level placement, and 0-arity.
[[nodiscard]] bool xae_t21a_validate_qual_sym(bool is_amp, std::string tail, auto smap, auto intarg) {
  if ((!is_amp) && al_truthy(intarg)) {
    return al_truthy(xae_raise("Type error: uniqueness annotation ! is only allowed at top level"));
  } else if (is_amp && al_truthy(intarg)) {
    return al_truthy(xae_raise(al_cat("Type error: unknown type &", tail)));
  } else if (!(xae_t21a_qual_nt_ok_p(is_amp, tail, smap))) {
    return al_truthy(xae_t21a_raise_bad_qual(is_amp, tail, smap));
  } else {
    const auto ar = xae_lookup_tdecl_arity(tail, smap);
    if ((!al_is_null(ar)) && (ar == int64_t{0})) {
      return true;
    } else {
      return al_truthy(xae_raise(al_cat("Type error: type ", tail, " expects ", al_str(ar), ((ar == int64_t{1}) ? " type argument, got 0" : " type arguments, got 0"))));
    }
  }
}

/// Validate a parameterized `(!N a ...)` or `(&N a ...)` newtype annotation, enforcing FBIP base, arity, and args.
[[nodiscard]] bool xae_t21a_validate_qual_app(bool is_amp, std::string tail, auto args, auto smap, auto tpset, auto effset, auto intarg) {
  if ((!is_amp) && al_truthy(intarg)) {
    return al_truthy(xae_raise("Type error: uniqueness annotation ! is only allowed at top level"));
  } else if (is_amp && al_truthy(intarg)) {
    return al_truthy(xae_raise(al_cat("Type error: unknown parameterized type &", tail)));
  } else if (!(xae_t21a_qual_nt_ok_p(is_amp, tail, smap))) {
    return al_truthy(xae_t21a_raise_bad_qual(is_amp, tail, smap));
  } else {
    const auto ar = xae_lookup_tdecl_arity(tail, smap);
    const auto n = xae_proper_list_len_loop(args, int64_t{0});
    if (al_is_null(ar) || (!(n == ar))) {
      return al_truthy(xae_raise(al_cat("Type error: type ", tail, " expects ", al_str(ar), ((ar == int64_t{1}) ? " type argument, got " : " type arguments, got "), al_str(n))));
    } else {
      return al_truthy(xae_validate_targ_list_pos(
        args,
        xae_lookup_tdecl_params(tail, smap),
        nullptr,
        tail,
        smap,
        tpset,
        effset
      ));
    }
  }
}

/// Rewrite a `!`- or `&`-prefixed type symbol inside a module, qualifying non-builtin user newtype names.
[[nodiscard]] AlVal xae_t21a_mod_rw_qual_sym(auto texpr, auto tpset, auto env) {
  const auto s = al_str(texpr);
  const auto low = al_string_downcase(s);
  const auto n = al_len(s);
  if ((n <= int64_t{1}) || al_has(tpset, low)) {
    return texpr;
  } else {
    const auto pfx = al_sub(s, int64_t{0}, int64_t{1});
    const auto tail = al_sub(s, int64_t{1}, n);
    const auto tlow = al_sub(low, int64_t{1}, n);
    if (al_truthy(xae_type_fbip_base_p(tlow)) ||
      al_equal(tlow, "record") ||
      al_equal(tlow, "strbuf") ||
      al_equal(tlow, "rest") ||
      al_equal(tlow, "open") ||
      al_equal(tlow, "pure") ||
      al_truthy(xae_cap_name_valid_p(tlow))) {
      return texpr;
    } else {
      const auto rw = xae_mod_rw_sym(al_sym(tail), tpset, true, env);
      if (al_equal(al_string_downcase(al_str(rw)), tlow)) {
        return texpr;
      } else {
        return al_sym(al_cat(pfx, al_str(rw)));
      }
    }
  }
}

/// Extract a let/let* typed binding variable while permitting `!N` / `(!N ...)` newtypes validated by `smap`.
[[nodiscard]] AlVal xae_t21a_extract_bind_lhs(auto lhs, auto smap) {
  if (al_is_sym(lhs)) {
    return lhs;
  } else if (al_is_pair(lhs) &&
    al_is_sym(al_head(lhs)) &&
    al_is_pair(al_tail(lhs)) &&
    al_is_null(al_tail(al_tail(lhs)))) {
    const auto ty = al_head(al_tail(lhs));
    if ((al_is_sym(ty) && xae_t21a_qual_nt_head_p(ty, smap)) ||
      (al_is_pair(ty) && al_is_sym(al_head(ty)) && xae_t21a_qual_nt_head_p(al_head(ty), smap))) {
      return al_head(lhs);
    } else {
      return xae_extract_bind_lhs(lhs);
    }
  } else {
    return nullptr;
  }
}

/// True when `s` (without leading `!`) names a declared newtype whose erased base is an FBIP container type.
[[nodiscard]] bool xae_t21a_bang_nt_ok_p(std::string s, auto smap) {
  if (!(al_has(smap, al_sym(al_cat("__nt_erased:", s))))) {
    return false;
  } else {
    const auto pt = al_get(smap, al_sym(al_cat("__nt_erased:", s)));
    return (al_is_str(pt) &&
      (al_truthy(xae_type_fbip_base_p(pt)) ||
        al_equal(pt, "strbuf") ||
        al_truthy(xae_str_pfx_p(pt, "rec:")) ||
        al_truthy(xae_str_pfx_p(pt, "vecn:")) ||
        al_truthy(xae_str_pfx_p(pt, "i64vn:")) ||
        al_truthy(xae_str_pfx_p(pt, "f64vn:")) ||
        al_truthy(xae_str_pfx_p(pt, "f32vn:")) ||
        al_truthy(xae_str_pfx_p(pt, "i32vn:")) ||
        al_truthy(xae_str_pfx_p(pt, "u8vn:"))));
  }
}

/// True when `!N` (an affine container base) or `&N` (any container base with a borrowed form, affine or plain)
/// is admissible for newtype `s`, matching the compiler's messages 14 and 15.
[[nodiscard]] bool xae_t21a_qual_nt_ok_p(bool is_amp, std::string s, auto smap) {
  return (xae_t21a_bang_nt_ok_p(s, smap) &&
    (is_amp || (!(al_is_null(al_map_get_or(smap, al_sym(al_cat("__nt_affine:", s)), nullptr))))));
}

/// True when lowercase name `low` is a declared newtype in `smap`.
[[nodiscard]] bool xae_t21a_is_newtype_p(std::string low, auto smap) {
  return al_has(smap, al_sym(al_cat("__nt_erased:", low)));
}

/// Evaluates a type-pattern runtime test `(: p N)` for declared newtype `low` using its erased base representation
/// (strict `bool` matching `xae-t18-leaf-test`, `t` when base erases to `any`, else `xae-type-ok-p`).
[[nodiscard]] bool xae_t21a_type_pat_test(std::string low, auto val, auto smap) {
  const auto pt = al_get(smap, al_sym(al_cat("__nt_erased:", low)));
  if (al_equal(pt, "bool") || al_equal(pt, "opt:bool")) {
    return (al_eq(val, true) || al_is_null(val));
  } else {
    return al_truthy(xae_type_ok_p(pt, val, smap));
  }
}

/// Internal evaluator form `(__xae_b_nt_ok_p base-pt expr)` implementing `<n>-p` as the base representation test.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21a_eval_nt_ok_p(auto args, auto lenv, auto genv, int64_t d) {
  const auto [v, ng1] = xae_eval_nt_d(al_head(al_tail(args)), lenv, genv, d);
  return std::make_tuple(xae_type_ok_p(al_head(args), v, xae_genv_structs(ng1)), ng1);
}

/// Evaluates a desugared newtype carrier `(struct Hdr (field (<tag> Base)))`, binding erased guarded identity helpers.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21a_eval_newtype(auto args, auto genv) {
  const auto hinfo = xae_parse_type_hdr(al_head(args), "Struct error");
  const auto nstr = al_at_c<0>(hinfo);
  [[maybe_unused]] const auto _dchk = xae_chk_struct_redecl(nstr, xae_genv_structs(genv));
  const auto ntparams = al_at_c<1>(hinfo);
  const auto tparams = al_at_c<2>(hinfo);
  const auto tpset = xae_tparam_set(tparams, AlMap{});
  const auto sname = al_sym(nstr);
  const auto f0 = al_head(al_tail(args));
  const auto field_sym = al_head(f0);
  const auto fstr = al_string_downcase(al_str(field_sym));
  const auto base = al_head(al_tail(al_head(al_tail(f0))));
  const auto smap = xae_genv_structs(genv);
  const auto smap0 = xae_smap_add_all_tparams(
    al_put(al_put(al_put(smap, al_sym(al_cat("__typ_decl:", nstr)), ntparams), al_sym(al_cat("__typ_params:", nstr)), tparams), al_sym(al_cat("__stype:", nstr)), true),
    tparams
  );
  const auto raw_fields = al_list(al_list(field_sym, base));
  [[maybe_unused]] const auto _vbase = xae_strip_param_types(raw_fields, "newtype", smap0, tpset);
  const auto base_pt = al_if(al_has(smap0, al_sym(al_cat("__nt_erased:", nstr))), [&]() { return al_get(smap0, al_sym(al_cat("__nt_erased:", nstr))); }, [&]() { return xae_norm_type(base, tpset, smap0); });
  const auto is_aff = al_map_get_or(smap0, al_sym(al_cat("__nt_affine:", nstr)), xae_t21a_base_affine_p(base, tpset, smap0, int64_t{0}));
  const auto freqs = xae_t12_field_reqs(raw_fields, al_list(field_sym), smap0, tpset);
  const auto fupds = xae_t12_field_upd_reqs(raw_fields, smap0, tpset);
  const auto fens = xae_t12_preds_for(base, smap0, tpset, al_sym("result"));
  const auto tsc = xae_t12_tscope(tpset);
  const auto mp = xae_split_mod_prefix(nstr);
  const auto mksym = al_sym(al_cat(al_head(mp), "make-", al_tail(mp)));
  const auto accsym = al_sym(al_cat(nstr, "-", fstr));
  const auto updsym = al_sym(al_cat(nstr, "-with-", fstr));
  const auto predsym = al_sym(al_cat(nstr, "-p"));
  [[maybe_unused]] const auto _rm = xae_chk_reserved_name(mksym);
  [[maybe_unused]] const auto _ra = xae_chk_reserved_name(accsym);
  [[maybe_unused]] const auto _ru = xae_chk_reserved_name(updsym);
  [[maybe_unused]] const auto _rp = xae_chk_reserved_name(predsym);
  const auto g1 = xae_genv_with_structs(genv, smap0);
  const auto g2 = xae_env_define_global(
    mksym,
    xae_make_clo_t(
      al_list(field_sym),
      al_list(field_sym),
      tsc,
      g1,
      al_str(mksym),
      freqs,
      nullptr,
      nullptr,
      xae_opt_pts(al_list(base_pt)),
      nullptr
    ),
    g1
  );
  const auto g3 = xae_env_define_global(
    accsym,
    xae_make_clo_t(
      sexp(al_sym("__xa_sv")),
      sexp(al_sym("__xa_sv")),
      tsc,
      g2,
      al_str(accsym),
      nullptr,
      fens,
      nullptr,
      xae_opt_pts(al_list(base_pt)),
      nullptr
    ),
    g2
  );
  const auto g4 = xae_env_define_global(
    updsym,
    xae_make_clo_t(
      sexp(al_sym("__xa_sv"), al_sym("__xa_snv")),
      sexp(al_sym("__xa_snv")),
      tsc,
      g3,
      al_str(updsym),
      al_if(al_is_pair(fupds), [&]() { return al_head(fupds); }, [&]() { return nullptr; }),
      nullptr,
      nullptr,
      xae_opt_pts(al_list(base_pt, base_pt)),
      nullptr
    ),
    g3
  );
  const auto g5 = [&]() -> AlVal {
    if (al_truthy(is_aff)) {
      return g4;
    } else {
      return xae_env_define_global(
        predsym,
        xae_make_clo(
          sexp(al_sym("v")),
          al_list(al_list(al_sym("__xae_b_nt_ok_p"), base_pt, al_sym("v"))),
          nullptr,
          g4,
          al_str(predsym)
        ),
        g4
      );
    }
  }();
  return std::make_tuple(sname, g5);
}

/// Generated helper names of newtype `nm` in the finalized prescan `smap`: `make-<n>`, `<n>-p` (not for an affine
/// newtype), `<n>-<field>` and `<n>-with-<field>`, exactly the globals `xae-t21a-eval-newtype` binds.
// local
[[nodiscard]] AlVal xae_t21a_helper_names(std::string nm, auto smap) {
  const auto rec = al_get(smap, al_sym(al_cat("__nt_base:", nm)));
  if (al_is_null(rec)) {
    return nullptr;
  } else {
    const auto fstr = al_string_downcase(al_str(al_at_c<2>(rec)));
    const auto mp = xae_split_mod_prefix(nm);
    const auto tl = al_list(al_cat(nm, "-", fstr), al_cat(nm, "-with-", fstr));
    return al_cons(al_cat(al_head(mp), "make-", al_tail(mp)), al_if(al_truthy(al_get(smap, al_sym(al_cat("__nt_affine:", nm)))), [&]() { return tl; }, [&]() { return al_cons(al_cat(nm, "-p"), tl); }));
  }
}

/// Raises the helper collision diagnostic the compiler raises for generated name `h` of newtype `nm`.
// local
[[nodiscard]] AlVal xae_t21a_helper_clash(std::string h, std::string nm) {
  return xae_raise(al_cat("newtype: helper ", h, " of newtype ", nm, " collides with another definition of ", h, " in this unit"));
}

/// Adds helper names `hs` of newtype `nm` to map `hm` (`helper -> newtype`); a name another newtype or an earlier helper
/// of `nm` itself generates raises (`(newtype Make i64 make)` names its constructor and accessor `make-make`).
// local
[[nodiscard]] AlVal xae_t21a_helper_put(auto hs, std::string nm, auto hm) {
  if (!al_is_pair(hs)) {
    return hm;
  } else if (al_has(hm, al_head(hs))) {
    return xae_t21a_helper_clash(al_head(hs), nm);
  } else {
    return xae_t21a_helper_put(al_tail(hs), nm, al_put(hm, al_head(hs), nm));
  }
}

/// Helper map of the newtype names `nms` in declaration order; a repeated name (`seen`) is skipped, so a redeclared
/// newtype is the duplicate type evaluation reports.
// local
[[nodiscard]] AlVal xae_t21a_helper_map(auto nms, auto smap, auto hm, auto seen) {
  if (!al_is_pair(nms)) {
    return hm;
  } else if (al_has(seen, al_head(nms))) {
    return xae_t21a_helper_map(al_tail(nms), smap, hm, seen);
  } else {
    return xae_t21a_helper_map(
      al_tail(nms),
      smap,
      xae_t21a_helper_put(xae_t21a_helper_names(al_head(nms), smap), al_head(nms), hm),
      al_put(seen, al_head(nms), true)
    );
  }
}

/// Lowercase name of a field or variant spec (a symbol, or the head of a list spec), or "" when it has none.
// local
[[nodiscard]] std::string xae_t21a_spec_name(auto spec) {
  const auto x = al_if(al_is_pair(spec), [&]() { return al_head(spec); }, [&]() { return spec; });
  if (al_is_sym(x) && (!al_is_null(x))) {
    return al_string_downcase(al_str(x));
  } else {
    return "";
  }
}

/// Accessor `<s>-<f>` and updater `<s>-with-<f>` names of struct fields `fields`, newest first onto `acc`.
// local
[[nodiscard]] AlVal xae_t21a_field_names(std::string s, auto fields, auto acc) {
  if (!al_is_pair(fields)) {
    return acc;
  } else {
    const auto fnm = xae_t21a_spec_name(al_head(fields));
    return xae_t21a_field_names(
      s,
      al_tail(fields),
      al_if(al_equal(fnm, ""), [&]() { return acc; }, [&]() { return al_cons(al_cat(s, "-with-", fnm), al_cons(al_cat(s, "-", fnm), acc)); })
    );
  }
}

/// Constructor `<v>`, predicate `<v>-p` and accessor `<v>-<field>` names of ADT variants `vars`, newest first onto `acc`.
// local
[[nodiscard]] AlVal xae_t21a_variant_names(auto vars, auto acc) {
  if (!al_is_pair(vars)) {
    return acc;
  } else {
    const auto v = al_head(vars);
    const auto vn = xae_t21a_spec_name(v);
    return xae_t21a_variant_names(
      al_tail(vars),
      [&]() -> AlVal {
        if (al_equal(vn, "")) {
          return acc;
        } else {
          return xae_t21a_vfield_names(
            vn,
            al_if(al_is_pair(v), [&]() { return al_tail(v); }, [&]() { return nullptr; }),
            al_cons(al_cat(vn, "-p"), al_cons(vn, acc))
          );
        }
      }()
    );
  }
}

/// Accessor names `<v>-<field>` of one variant's fields, newest first onto `acc`.
// local
[[nodiscard]] AlVal xae_t21a_vfield_names(std::string v, auto fields, auto acc) {
  if (!al_is_pair(fields)) {
    return acc;
  } else {
    const auto fnm = xae_t21a_spec_name(al_head(fields));
    return xae_t21a_vfield_names(
      v,
      al_tail(fields),
      al_if(al_equal(fnm, ""), [&]() { return acc; }, [&]() { return al_cons(al_cat(v, "-", fnm), acc); })
    );
  }
}

/// Helper names a struct or data declaration `f` (head `hn`) binds, in the compiler's emission order (struct: `make-<s>`,
/// `<s>-p`, then each field's accessor and updater; data: `<t>-p`, then each variant's constructor, predicate and
/// accessors), its fields read as `xae-eval-defstruct` reads them (`xae-defstruct-raw-fields` under the header's type
/// parameters); nil for a malformed header or a type named like a newtype, whose redeclaration evaluation reports.
// local
[[nodiscard]] AlVal xae_t21a_decl_names(std::string hn, auto f, auto smap) {
  const auto hdr = al_head(al_tail(f));
  const auto h = xae_def_hdr_name(hdr);
  const auto nm = al_if(al_is_null(h), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(h)); });
  if (al_equal(nm, "") || (!(al_is_null(al_get(smap, al_sym(al_cat("__nt_base:", nm))))))) {
    return nullptr;
  } else if (al_equal(hn, "data")) {
    return al_reverse(xae_t21a_variant_names(al_tail(al_tail(f)), al_list(al_cat(nm, "-p"))));
  } else {
    const auto mp = xae_split_mod_prefix(nm);
    const auto tps = al_if(al_is_pair(hdr), [&]() { return xae_collect_sym_strs(al_tail(hdr), nullptr); }, [&]() { return nullptr; });
    return al_reverse(xae_t21a_field_names(
      nm,
      xae_defstruct_raw_fields(al_tail(al_tail(f)), xae_tparam_set(tps, AlMap{}), smap),
      al_list(al_cat(nm, "-p"), al_cat(al_head(mp), "make-", al_tail(mp)))
    ));
  }
}

/// Global names top-level form `f` (head `hn`) binds other than newtype helpers: a `def` family name, or the helpers
/// of a struct or ADT declaration.
// local
[[nodiscard]] AlVal xae_t21a_form_names(std::string hn, auto f, auto smap) {
  if (al_equal(hn, "def") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "defun-local")) {
    const auto nm = xae_def_hdr_name(al_head(al_tail(f)));
    if (al_is_null(nm)) {
      return nullptr;
    } else {
      return al_list(al_string_downcase(al_str(nm)));
    }
  } else if (xae_t21a_carrier_p(f)) {
    return nullptr;
  } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct") || al_equal(hn, "data")) {
    return xae_t21a_decl_names(hn, f, smap);
  } else {
    return nullptr;
  }
}

/// Raises when one of `names` is a generated helper of map `hm`.
// local
[[nodiscard]] bool xae_t21a_chk_names(auto names, auto hm) {
  if (!al_is_pair(names)) {
    return true;
  } else if (al_has(hm, al_head(names))) {
    return al_truthy(xae_t21a_helper_clash(
      al_head(names),
      al_narrow<std::string>(al_get(hm, al_head(names)))
    ));
  } else {
    return xae_t21a_chk_names(al_tail(names), hm);
  }
}

/// Checks every top-level form of `forms` (module wrappers removed, `progn` bodies spliced) against helper map `hm`.
// local
[[nodiscard]] bool xae_t21a_chk_defs(auto forms, auto hm, auto smap) {
  if (!al_is_pair(forms)) {
    return true;
  } else {
    const auto f = al_head(forms);
    const auto hn = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        (!al_is_null(al_head(f))) &&
        al_is_pair(al_tail(f))) {
        return al_string_downcase(al_str(al_head(f)));
      } else {
        return "";
      }
    }();
    if (al_equal(hn, "__xa_mod_top") && al_is_pair(al_tail(al_tail(f)))) {
      return xae_t21a_chk_defs(al_cons(al_nth(int64_t{2}, f), al_tail(forms)), hm, smap);
    } else if (al_equal(hn, "progn") && al_truthy(xae_proper_list_p(f))) {
      return xae_t21a_chk_defs(al_append(al_tail(f), al_tail(forms)), hm, smap);
    } else {
      [[maybe_unused]] const auto _c = xae_t21a_chk_names(xae_t21a_form_names(hn, f, smap), hm);
      return xae_t21a_chk_defs(al_tail(forms), hm, smap);
    }
  }
}

/// Rejects a program in which a generated newtype helper shares its name with another top-level definition (a `def`,
/// a struct or ADT helper, or another newtype's helper), like the compiler: compiled code erases every call of such a
/// name to the helper while its checker would type the call with the other definition. Every extern-c binding is then
/// checked against all defined functions (`xae-t21a-chk-externs`). `smap` is the finalized prescan.
[[nodiscard]] bool xae_t21a_chk_helper_redefs(auto forms, auto smap) {
  const auto nms = al_map_get_or(smap, al_sym("__nt_names"), nullptr);
  const auto hm = al_if(al_is_null(nms), [&]() { return AlMap{}; }, [&]() { return xae_t21a_helper_map(al_reverse(nms), smap, AlMap{}, AlMap{}); });
  [[maybe_unused]] const auto _h = (al_is_null(nms) ? true : xae_t21a_chk_defs(forms, hm, smap));
  return xae_t21a_chk_externs(forms, hm, smap);
}

/// Raises the compiler's `--out-obj` diagnostic for the first extern-c binding (source order) whose name a top-level
/// definition also takes, as FFI validation finds it among the defined functions: a `def`, a struct, ADT or newtype
/// helper (`hm`), or a public function of the embedded stdlib.
// local
[[nodiscard]] bool xae_t21a_chk_externs(auto forms, auto hm, auto smap) {
  const auto ext = al_at_c<0>(xae_t21a_top_names(forms, smap, std::vector<AlVal>{nullptr, hm}, false));
  if (al_is_null(ext)) {
    return true;
  } else {
    return xae_t21a_chk_extern_hits(
      al_reverse(ext),
      al_at_c<1>(xae_t21a_top_names(forms, smap, std::vector<AlVal>{nullptr, hm}, true))
    );
  }
}

/// Folds top-level `forms` (module wrappers removed, `progn` bodies spliced) into `#(externs defined)`: the extern-c
/// binding names, newest first, and (only when `defs-p`) the set of every other defined function name.
// local
[[nodiscard]] AlVal xae_t21a_top_names(auto forms, auto smap, auto acc, bool defs_p) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto hn = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        (!al_is_null(al_head(f))) &&
        al_is_pair(al_tail(f))) {
        return al_string_downcase(al_str(al_head(f)));
      } else {
        return "";
      }
    }();
    if (al_equal(hn, "__xa_mod_top") && al_is_pair(al_tail(al_tail(f)))) {
      return xae_t21a_top_names(al_cons(al_nth(int64_t{2}, f), al_tail(forms)), smap, acc, defs_p);
    } else if (al_equal(hn, "progn") && al_truthy(xae_proper_list_p(f))) {
      return xae_t21a_top_names(al_append(al_tail(f), al_tail(forms)), smap, acc, defs_p);
    } else if (al_equal(hn, "extern-c") &&
      al_is_sym(al_head(al_tail(f))) &&
      (!al_is_null(al_head(al_tail(f))))) {
      return xae_t21a_top_names(
        al_tail(forms),
        smap,
        std::vector<AlVal>{al_cons(al_head(al_tail(f)), al_at_c<0>(acc)), al_at_c<1>(acc)},
        defs_p
      );
    } else if (!defs_p) {
      return xae_t21a_top_names(al_tail(forms), smap, acc, defs_p);
    } else {
      return xae_t21a_top_names(
        al_tail(forms),
        smap,
        std::vector<AlVal>{
          al_at_c<0>(acc),
          xae_t21a_put_names(xae_t21a_form_names(hn, f, smap), al_at_c<1>(acc)),
        },
        defs_p
      );
    }
  }
}

/// Adds each name of `names` to set `m`.
// local
[[nodiscard]] AlVal xae_t21a_put_names(auto names, auto m) {
  if (!al_is_pair(names)) {
    return m;
  } else {
    return xae_t21a_put_names(al_tail(names), al_put(m, al_head(names), true));
  }
}

/// Raises for the first extern-c binding of `exts` named like a member of `defs` or a public stdlib function.
// local
[[nodiscard]] bool xae_t21a_chk_extern_hits(auto exts, auto defs) {
  if (!al_is_pair(exts)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto low = al_string_downcase(al_str(al_head(exts)));
    return (al_has(defs, low) || xae_t21a_std_fn_p(low));
  }())) {
    return al_truthy(xae_raise(al_cat("FFI error: extern-c binding ", al_str(al_head(exts)), " collides with a defined function")));
  } else {
    return xae_t21a_chk_extern_hits(al_tail(exts), defs);
  }
}

/// True for a public function the compiler's embedded stdlib defines in every unit (the `src/xa_stdlib_embed.aln`
/// defuns without an `xa-` prefix), which FFI validation counts among the defined functions.
// local
[[nodiscard]] bool xae_t21a_std_fn_p(std::string low) {
  return xae_t21a_str_in_p(
    low,
    al_list(
      "pvec-empty",
      "pvecp",
      "pvec-len",
      "pvec-ref",
      "pvec-set",
      "pvec-push",
      "map-get-or",
      "get-or",
      "vec-get-or",
      "pvec-get-or",
      "list-head-or",
      "try-parse-lisp"
    )
  );
}

/// Raises the compiler's `--out-obj` diagnostic when extern-c binding `aname` takes the name of a generated newtype
/// helper of the program (FFI validation finds every helper among the defined functions); returns t otherwise.
[[nodiscard]] bool xae_t21a_chk_extern_name(auto aname, auto smap) {
  if (xae_t21a_helper_of_p(
    al_string_downcase(al_str(aname)),
    al_map_get_or(smap, al_sym("__nt_names"), nullptr),
    smap
  )) {
    return al_truthy(xae_raise(al_cat("FFI error: extern-c binding ", al_str(aname), " collides with a defined function")));
  } else {
    return true;
  }
}

/// True when lowercase name `h` is a generated helper of one of the newtype names `nms`.
// local
[[nodiscard]] bool xae_t21a_helper_of_p(std::string h, auto nms, auto smap) {
  return (al_is_pair(nms) &&
    (xae_t21a_str_in_p(h, xae_t21a_helper_names(al_head(nms), smap)) ||
      xae_t21a_helper_of_p(h, al_tail(nms), smap)));
}

/// True when string `s` is an element of list `xs`.
// local
[[nodiscard]] bool xae_t21a_str_in_p(std::string s, auto xs) {
  return (al_is_pair(xs) && (al_equal(al_head(xs), s) || xae_t21a_str_in_p(s, al_tail(xs))));
}

/// Prefix of the unforgeable specialization names this pass generates (`__xae_b_` is rejected in user source).
[[nodiscard]] std::string xae_t21n_spec_pfx() {
  return "__xae_b_nts:";
}

/// Prefix of the unforgeable `pack-dyn` impl-key marker symbol appended as a third `pack-dyn` operand.
[[nodiscard]] std::string xae_t21n_key_pfx() {
  return "__xae_b_ntkey:";
}

/// Lowercases every symbol of a raw surface type so newtype names compare by their declared lowercase spelling.
[[nodiscard]] AlVal xae_t21n_norm(auto ty) {
  if (al_is_sym(ty) && (!al_is_null(ty))) {
    return al_sym(al_string_downcase(al_str(ty)));
  } else if (al_is_pair(ty)) {
    return al_cons(xae_t21n_norm(al_head(ty)), xae_t21n_norm(al_tail(ty)));
  } else {
    return ty;
  }
}

/// True when normalized type `ty` mentions a declared newtype anywhere.
[[nodiscard]] bool xae_t21n_ment_p(auto ty, auto nts) {
  if (al_is_sym(ty) && (!al_is_null(ty))) {
    return al_has(nts, al_str(ty));
  } else if (al_is_pair(ty)) {
    return (xae_t21n_ment_p(al_head(ty), nts) || xae_t21n_ment_p(al_tail(ty), nts));
  } else {
    return false;
  }
}

/// Expands type aliases (plain and parameterized, at most 16 levels) inside raw type `ty`, so an alias of a newtype
/// is recognized as that newtype.
[[nodiscard]] AlVal xae_t21n_unalias(auto ty, auto smap, int64_t d) {
  if (d > int64_t{16}) {
    return ty;
  } else if (al_is_sym(ty) && (!al_is_null(ty))) {
    const auto a = xae_lookup_alias(al_string_downcase(al_str(ty)), smap);
    if (al_is_vec(a) && (!al_is_pair(al_at_c<0>(a)))) {
      return xae_t21n_unalias(al_at_c<1>(a), smap, al_fx_add(d, int64_t{1}));
    } else {
      return ty;
    }
  } else if (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_truthy(xae_proper_list_p(ty))) {
    const auto a = xae_lookup_alias(al_string_downcase(al_str(al_head(ty))), smap);
    if (al_is_vec(a) &&
      al_is_pair(al_at_c<0>(a)) &&
      (xae_proper_list_len_loop(al_at_c<0>(a), int64_t{0}) == xae_proper_list_len_loop(al_tail(ty), int64_t{0}))) {
      return xae_t21n_unalias(
        xae_t15_subst_many(al_at_c<1>(a), xae_t21n_zip(al_at_c<0>(a), al_tail(ty), AlMap{})),
        smap,
        al_fx_add(d, int64_t{1})
      );
    } else {
      return al_cons(al_head(ty), xae_t21n_unalias_list(al_tail(ty), smap, d, nullptr));
    }
  } else {
    return ty;
  }
}

/// Maps `xae-t21n-unalias` over a list of types.
[[nodiscard]] AlVal xae_t21n_unalias_list(auto xs, auto smap, int64_t d, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t21n_unalias_list(
      al_tail(xs),
      smap,
      d,
      al_cons(xae_t21n_unalias(al_head(xs), smap, d), acc)
    );
  }
}

/// Static type of expression `e` under `env` (normalized, aliases expanded, specialization substitution applied), or nil.
[[nodiscard]] AlVal xae_t21n_ty(auto e, auto env, auto cx) {
  const auto ty = xae_t15_infer_raw_ty(e, env, al_at_c<0>(cx));
  if (al_is_null(ty)) {
    return nullptr;
  } else {
    return xae_t21n_norm(
      xae_t21n_unalias(
        xae_t15_subst_many(ty, al_at_c<4>(cx)),
        al_at_c<0>(al_at_c<0>(cx)),
        int64_t{0}
      )
    );
  }
}

/// Static types of a list of expressions.
[[nodiscard]] AlVal xae_t21n_tys(auto es, auto env, auto cx, auto acc) {
  if (!al_is_pair(es)) {
    return al_reverse(acc);
  } else {
    return xae_t21n_tys(al_tail(es), env, cx, al_cons(xae_t21n_ty(al_head(es), env, cx), acc));
  }
}

/// Declared parameter or binder type `texpr` as an environment entry (normalized, aliases expanded, substitution applied).
[[nodiscard]] AlVal xae_t21n_decl_ty(auto texpr, auto cx) {
  return xae_t21n_norm(
    xae_t21n_unalias(
      xae_t15_subst_many(texpr, al_at_c<4>(cx)),
      al_at_c<0>(al_at_c<0>(cx)),
      int64_t{0}
    )
  );
}

/// Newtype result of a `[mod/]make-<n>` or `<n>-with-<field>` helper call (`(<n> ...)` of its first operand for a
/// generic newtype), or nil when `h` is no such helper.
[[nodiscard]] AlVal xae_t21n_helper_ty(std::string h, auto args, auto env, auto ctx) {
  const auto smap = al_at_c<0>(ctx);
  const auto mp = xae_split_mod_prefix(h);
  const auto mk = al_if(al_truthy(xae_str_pfx_p(al_tail(mp), "make-")), [&]() { return al_cat(al_head(mp), al_sub(al_tail(mp), int64_t{5}, al_len(al_tail(mp)))); }, [&]() { return ""; });
  if ((!(al_equal(mk, ""))) && al_has(smap, al_sym(al_cat("__nt_base:", mk)))) {
    if (al_is_pair(al_at_c<0>(al_get(smap, al_sym(al_cat("__nt_base:", mk)))))) {
      return nullptr;
    } else {
      return al_sym(mk);
    }
  } else {
    return xae_t21n_with_ty(h, al_string_find(h, "-with-", int64_t{0}), args, env, ctx);
  }
}

/// Tries each `-with-` split point of `h` from index `i` for a newtype updater `<n>-with-<field>`.
[[nodiscard]] AlVal xae_t21n_with_ty(std::string h, int64_t i, auto args, auto env, auto ctx) {
  if (i < int64_t{0}) {
    return nullptr;
  } else {
    const auto smap = al_at_c<0>(ctx);
    const auto n = al_sub(h, int64_t{0}, i);
    const auto nb = al_get(smap, al_sym(al_cat("__nt_base:", n)));
    if ((!al_is_null(nb)) &&
      al_equal(al_sub(h, al_fx_add(i, int64_t{6}), al_len(h)), al_string_downcase(al_str(al_at_c<2>(nb))))) {
      if (al_is_pair(al_at_c<0>(nb))) {
        if (al_is_pair(args)) {
          return xae_t15_infer_raw_ty(al_head(args), env, ctx);
        } else {
          return nullptr;
        }
      } else {
        return al_sym(n);
      }
    } else {
      return xae_t21n_with_ty(
        h,
        al_string_find(h, "-with-", al_fx_add(i, int64_t{1})),
        args,
        env,
        ctx
      );
    }
  }
}

/// Entry point from `xae-eval-program`: returns `#(forms default-bodies)`, the rewritten program (generated
/// specializations first) and the map of pre-stamped inherited default method bodies (nil when nothing applies).
[[nodiscard]] AlVal xae_t21n_rewrite(auto forms, auto smap) {
  const auto nl = al_map_get_or(smap, al_sym("__nt_names"), nullptr);
  if (!(al_truthy(xae_has_trait_p(forms)) && (al_is_pair(nl) || xae_t21n_need_p(forms)))) {
    return std::vector<AlVal>{forms, nullptr};
  } else {
    const auto t15 = xae_t15_collect_prog_ctx(forms, smap);
    const auto heads = xae_t21n_name_set(
      nl,
      al_if(xae_t21n_opt_impls_p(forms), [&]() { return al_put(AlMap{}, "?", true); }, [&]() { return AlMap{}; })
    );
    const auto cx = std::vector<AlVal>{
      t15,
      heads,
      xae_t21n_gens(al_at_c<4>(t15), al_map_keys(al_at_c<4>(t15)), AlMap{}),
      xae_t21n_bimpls(forms, AlMap{}),
      AlMap{},
      AlMap{},
      nullptr,
    };
    const auto out = xae_t21n_top_forms(forms, cx, nullptr);
    const auto dfl = xae_t21n_dflts(forms, cx, AlMap{});
    const auto roots = xae_t21n_scan(al_list(out, xae_t21n_map_vals(dfl, al_map_keys(dfl), nullptr)), AlMap{});
    const auto specs = xae_t21n_specs(roots, int64_t{1}, cx, AlMap{}, nullptr);
    return std::vector<AlVal>{
      al_append(specs, out),
      al_if((al_len(dfl) == int64_t{0}), [&]() { return nullptr; }, [&]() { return dfl; }),
    };
  }
}

/// True when a top-level form needs this pass even without newtypes: a parameterized impl (its methods are templates
/// the compiler checks abstractly) or a definition with a generic header.
[[nodiscard]] bool xae_t21n_need_p(auto forms) {
  if (!al_is_pair(forms)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto f = xae_unwrap_mod_top(al_head(forms));
    return al_and(
      al_is_pair(f),
      [&]() -> AlVal {
        return al_or(
          al_and(
            al_equal(xae_top_head(f), "impl"),
            [&]() -> AlVal {
              return xae_t15_impl_par_form_p(al_tail(f));
            }
          ),
          [&]() -> AlVal {
            return al_and(
              xae_impl_def_head_p(al_head(f)),
              [&]() -> AlVal {
                return (al_is_pair(al_tail(f)) &&
                  al_is_pair(al_head(al_tail(f))) &&
                  al_is_pair(al_tail(al_head(al_tail(f)))));
              }
            );
          }
        );
      }
    );
  }())) {
    return true;
  } else {
    return xae_t21n_need_p(al_tail(forms));
  }
}

/// True when a top-level parameterized impl targets the option constructor, `(impl (...) (Trait (? a)) ...)`: run-time
/// dispatch keys on the value, which never shows its option type, so calls at `(? T)` must resolve statically.
[[nodiscard]] bool xae_t21n_opt_impls_p(auto forms) {
  if (!al_is_pair(forms)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto f = xae_unwrap_mod_top(al_head(forms));
    const auto args = al_if(al_is_pair(f), [&]() { return al_tail(f); }, [&]() { return nullptr; });
    const auto hdr = al_if((al_equal(xae_top_head(f), "impl") && al_truthy(xae_t15_impl_par_form_p(args))), [&]() { return al_head(al_tail(args)); }, [&]() { return nullptr; });
    const auto tg = al_if((al_is_pair(hdr) && al_is_pair(al_tail(hdr)) && al_is_null(al_tail(al_tail(hdr)))), [&]() { return al_head(al_tail(hdr)); }, [&]() { return nullptr; });
    return (al_is_pair(tg) &&
      al_is_sym(al_head(tg)) &&
      (!al_is_null(al_head(tg))) &&
      al_equal(al_str(al_head(tg)), "?"));
  }())) {
    return true;
  } else {
    return xae_t21n_opt_impls_p(al_tail(forms));
  }
}

/// Set of declared newtype names.
[[nodiscard]] AlVal xae_t21n_name_set(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    return xae_t21n_name_set(al_tail(xs), al_put(acc, al_head(xs), true));
  }
}

/// Values of map `m` for keys `ks`.
[[nodiscard]] AlVal xae_t21n_map_vals(auto m, auto ks, auto acc) {
  if (!al_is_pair(ks)) {
    return acc;
  } else {
    return xae_t21n_map_vals(m, al_tail(ks), al_cons(al_get(m, al_head(ks)), acc));
  }
}

/// Constrained generics (a constraint or `:where` clause) of the T15 signature map, by lowercase name.
[[nodiscard]] AlVal xae_t21n_gens(auto fsigs, auto ks, auto acc) {
  if (!al_is_pair(ks)) {
    return acc;
  } else {
    const auto sig = al_get(fsigs, al_head(ks));
    return xae_t21n_gens(
      fsigs,
      al_tail(ks),
      [&]() -> AlVal {
        if (al_is_pair(al_at_c<1>(sig)) &&
          (al_is_pair(al_at_c<6>(sig)) || al_is_pair(al_at_c<4>(sig)))) {
          return al_put(acc, al_head(ks), sig);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Ordered type-parameter names of a parameterized impl's `(a (b Ord) ...)` list.
[[nodiscard]] AlVal xae_t21n_cs_tps(auto cs, auto acc) {
  if (!al_is_pair(cs)) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(cs)) &&
    (!al_is_null(al_head(cs))) &&
    al_equal(al_string_downcase(al_str(al_head(cs))), ":where")) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(cs)) && (!al_is_null(al_head(cs)))) {
    return xae_t21n_cs_tps(al_tail(cs), al_cons(al_string_downcase(al_str(al_head(cs))), acc));
  } else if (al_is_pair(al_head(cs)) &&
    al_is_sym(al_head(al_head(cs))) &&
    (!al_is_null(al_head(al_head(cs))))) {
    return xae_t21n_cs_tps(
      al_tail(cs),
      al_cons(al_string_downcase(al_str(al_head(al_head(cs)))), acc)
    );
  } else {
    return xae_t21n_cs_tps(al_tail(cs), acc);
  }
}

/// Indexes every top-level parameterized impl over one constructor target as `trait|ctor` ->
/// `#(type-params targets items type-param-set constraints)`, `constraints` the raw `(a (b Ord) ...)` list.
[[nodiscard]] AlVal xae_t21n_bimpls(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = xae_unwrap_mod_top(al_head(forms));
    const auto args = al_if(al_is_pair(f), [&]() { return al_tail(f); }, [&]() { return nullptr; });
    const auto hdr = al_if((al_equal(xae_top_head(f), "impl") && al_truthy(xae_t15_impl_par_form_p(args))), [&]() { return al_head(al_tail(args)); }, [&]() { return nullptr; });
    const auto tg = al_if((al_is_pair(hdr) && al_is_pair(al_tail(hdr)) && al_is_null(al_tail(al_tail(hdr)))), [&]() { return al_head(al_tail(hdr)); }, [&]() { return nullptr; });
    return xae_t21n_bimpls(
      al_tail(forms),
      [&]() -> AlVal {
        if (al_is_pair(hdr) &&
          al_is_sym(al_head(hdr)) &&
          (!al_is_null(al_head(hdr))) &&
          al_is_pair(tg) &&
          al_is_sym(al_head(tg)) &&
          (!al_is_null(al_head(tg)))) {
          return al_put(acc, al_cat(al_string_downcase(al_str(al_head(hdr))), "|", al_string_downcase(al_str(al_head(tg)))), std::vector<AlVal>{
            xae_t21n_cs_tps(al_head(args), nullptr),
            al_list(tg),
            al_tail(al_tail(args)),
            xae_mod_cs_tp_set(al_head(args), AlMap{}),
            al_head(args),
          });
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Rewrites every top-level form: definitions and impl methods under their typed parameters, expressions as is.
[[nodiscard]] AlVal xae_t21n_top_forms(auto forms, auto cx, auto acc) {
  if (!al_is_pair(forms)) {
    return al_reverse(acc);
  } else {
    return xae_t21n_top_forms(al_tail(forms), cx, al_cons(xae_t21n_top(al_head(forms), cx), acc));
  }
}

/// Rewrites one top-level form; declarations other than definitions and impls are kept verbatim. A parameterized impl's
/// methods are rewritten under the impl's abstract context (xae-t21n-impl-cx).
[[nodiscard]] AlVal xae_t21n_top(auto f, auto cx) {
  const auto h = xae_top_head(f);
  if (al_truthy(xae_impl_def_head_p(al_if(al_is_pair(f), [&]() { return al_head(f); }, [&]() { return nullptr; })))) {
    return xae_t21n_def(f, cx);
  } else if (al_equal(h, "impl") && al_truthy(xae_proper_list_p(f)) && al_is_pair(al_tail(f))) {
    if (al_truthy(xae_t15_impl_par_form_p(al_tail(f)))) {
      return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(al_nth(int64_t{2}, f), xae_t21n_items(al_tail(al_tail(al_tail(f))), xae_t21n_impl_cx(f, cx), nullptr))));
    } else {
      return al_cons(al_head(f), al_cons(al_head(al_tail(f)), xae_t21n_items(al_tail(al_tail(f)), cx, nullptr)));
    }
  } else if (al_equal(h, "__xa_mod_top") &&
    al_truthy(xae_proper_list_p(f)) &&
    (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3})) {
    return al_list(al_head(f), al_head(al_tail(f)), xae_t21n_top(al_nth(int64_t{2}, f), cx));
  } else if (al_equal(h, "struct") ||
    al_equal(h, "defstruct") ||
    al_equal(h, "data") ||
    al_equal(h, "type") ||
    al_equal(h, "trait") ||
    al_equal(h, "export") ||
    al_equal(h, "extern-c") ||
    al_equal(h, "export-c") ||
    al_equal(h, "law") ||
    al_equal(h, "bidi-law") ||
    al_equal(h, "verify-theorem") ||
    al_truthy(xae_str_pfx_p(h, "__xa_"))) {
    return f;
  } else {
    return xae_t21n_ex(f, AlMap{}, cx);
  }
}

/// Rewrites the method definitions among an impl's items (associated-type bindings are kept).
[[nodiscard]] AlVal xae_t21n_items(auto items, auto cx, auto acc) {
  if (!al_is_pair(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    return xae_t21n_items(
      al_tail(items),
      cx,
      al_cons(al_if((al_is_pair(it) && al_truthy(xae_impl_def_head_p(al_head(it)))), [&]() { return xae_t21n_def(it, cx); }, [&]() { return it; }), acc)
    );
  }
}

/// Rewrites one `(def name params [-> ret] ...)`: the body, effect clause and contracts are walked under the typed
/// parameters (and, for an unconstrained generic, its open type variables, xae-t21n-open-tvs, or for a template its
/// abstract context, xae-t21n-def-abs), while the header, parameter list and return type stay verbatim.
[[nodiscard]] AlVal xae_t21n_def(auto f, auto cx0) {
  if (!(al_truthy(xae_proper_list_p(f)) && (xae_proper_list_len_loop(f, int64_t{0}) >= int64_t{3}))) {
    return f;
  } else {
    const auto cx = std::vector<AlVal>{
      al_at_c<0>(cx0),
      al_at_c<1>(cx0),
      al_at_c<2>(cx0),
      al_at_c<3>(cx0),
      al_at_c<4>(cx0),
      al_if(al_is_pair(al_head(al_tail(f))), [&]() { return xae_t21n_open_tvs(al_tail(al_head(al_tail(f))), AlMap{}); }, [&]() { return AlMap{}; }),
      xae_t21n_def_abs(al_head(al_tail(f)), cx0),
    };
    const auto ps = al_nth(int64_t{2}, f);
    const auto env = xae_t21n_param_env(ps, AlMap{}, cx);
    const auto after = al_tail(al_tail(al_tail(f)));
    return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(ps, al_if((al_truthy(xae_return_arrow_p(after)) && al_is_pair(al_tail(after))), [&]() { return al_cons(al_head(after), al_cons(al_head(al_tail(after)), xae_t21n_exs(al_tail(al_tail(after)), env, cx, nullptr))); }, [&]() { return xae_t21n_exs(after, env, cx, nullptr); }))));
  }
}

/// Abstract context (context slot 6) of a definition with header `hdr`: none inside a specialization (its types are
/// concrete), a constrained generic's own (xae-t21n-abs-ctx), else, for a method of a parameterized impl, the impl's
/// context renamed after the method's template `__xat_bimpl_<trait>_<ctor>_<method>` (xae-t21n-impl-cx).
[[nodiscard]] AlVal xae_t21n_def_abs(auto hdr, auto cx) {
  const auto a = al_at_c<6>(cx);
  if (al_len(al_at_c<4>(cx)) > int64_t{0}) {
    return nullptr;
  } else if (al_is_pair(hdr)) {
    if (al_is_sym(al_head(hdr)) &&
      (!al_is_null(al_head(hdr))) &&
      (al_len(xae_t21n_open_tvs(al_tail(hdr), AlMap{})) == int64_t{0})) {
      return xae_t21n_abs_ctx(al_string_downcase(al_str(al_head(hdr))), al_tail(hdr), cx);
    } else {
      return nullptr;
    }
  } else if ((!al_is_null(a)) && al_is_sym(hdr) && (!al_is_null(hdr))) {
    return std::vector<AlVal>{
      al_cat(al_at_c<0>(a), xae_xat_sanitize(xae_base_name(al_string_downcase(al_str(hdr))))),
      al_at_c<1>(a),
      al_at_c<2>(a),
      al_at_c<3>(a),
    };
  } else {
    return nullptr;
  }
}

/// Context under which the methods of parameterized impl `f` are rewritten: every type variable of the impl is
/// abstract, bounded by the impl's own constraints, and the context name is the template prefix of its methods.
[[nodiscard]] AlVal xae_t21n_impl_cx(auto f, auto cx) {
  const auto hdr = al_nth(int64_t{2}, f);
  const auto tg = al_if((al_is_pair(hdr) && al_is_pair(al_tail(hdr)) && al_is_null(al_tail(al_tail(hdr)))), [&]() { return al_head(al_tail(hdr)); }, [&]() { return nullptr; });
  const auto pfx = [&]() -> AlVal {
    if (al_is_pair(hdr) &&
      al_is_sym(al_head(hdr)) &&
      (!al_is_null(al_head(hdr))) &&
      al_is_pair(tg) &&
      al_is_sym(al_head(tg)) &&
      (!al_is_null(al_head(tg)))) {
      return al_cat("__xat_bimpl_", xae_xat_sanitize(al_string_downcase(al_str(al_head(hdr)))), "_", xae_xat_sanitize(al_string_downcase(al_str(al_head(tg)))), "_");
    } else {
      return nullptr;
    }
  }();
  return std::vector<AlVal>{
    al_at_c<0>(cx),
    al_at_c<1>(cx),
    al_at_c<2>(cx),
    al_at_c<3>(cx),
    al_at_c<4>(cx),
    al_at_c<5>(cx),
    al_if(al_is_null(pfx), [&]() { return nullptr; }, [&]() { return xae_t21n_abs_ctx(pfx, al_head(al_tail(f)), cx); }),
  };
}

/// Abstract context `#(name bounds facts eqs)` of the template `name` over type-parameter list `xs`: `bounds` maps each
/// type variable (effect parameters skipped) to the supertrait closure of its inline and unary `:where` traits,
/// `facts` keys each other unary `:where` constraint `(Trait T)` (closed the same way) as `trait|t`, and `eqs` maps
/// each `:where` equality `(= Proj Ty)` from normalized projection key to normalized target type.
[[nodiscard]] AlVal xae_t21n_abs_ctx(std::string name, auto xs, auto cx) {
  const auto [bs, ws] = xae_t21n_abs_tps(xs, AlMap{});
  const auto [bs2, fs, eqs] = xae_t21n_abs_where(ws, bs, nullptr, AlMap{});
  return std::vector<AlVal>{
    name,
    xae_t21n_abs_close(al_map_keys(bs2), bs2, cx, AlMap{}),
    xae_t21n_fact_close(fs, cx, nullptr),
    eqs,
  };
}

/// Raw bounds of the type parameters before `:where` in `xs`: `(values bounds where-tail)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21n_abs_tps(auto xs, auto bs) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(bs, nullptr);
  } else if (al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    al_equal(al_string_downcase(al_str(al_head(xs))), ":where")) {
    return std::make_tuple(bs, al_tail(xs));
  } else if (al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    (!al_truthy(xae_sym_bang_p(al_head(xs))))) {
    const auto v = al_string_downcase(al_str(al_head(xs)));
    return xae_t21n_abs_tps(al_tail(xs), al_put(bs, v, al_map_get_or(bs, v, nullptr)));
  } else if (al_is_pair(al_head(xs)) &&
    al_is_sym(al_head(al_head(xs))) &&
    (!al_is_null(al_head(al_head(xs))))) {
    const auto v = al_string_downcase(al_str(al_head(al_head(xs))));
    return xae_t21n_abs_tps(
      al_tail(xs),
      al_put(bs, v, al_append(xae_t21n_tr_names(al_tail(al_head(xs)), nullptr), al_map_get_or(bs, v, nullptr)))
    );
  } else {
    return xae_t21n_abs_tps(al_tail(xs), bs);
  }
}

/// Adds the unary trait constraints `(Trait T)` and equality constraints `(= Proj Ty)` of `:where` tail `ws`:
/// unary bounds onto a type variable `T` or `(trait . T)` facts, and equalities into `eqs`. Returns `(values bs fs eqs)`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xae_t21n_abs_where(auto ws, auto bs, auto fs, auto eqs) {
  if (!al_is_pair(ws)) {
    return std::make_tuple(bs, fs, eqs);
  } else {
    const auto w = al_head(ws);
    const auto is_eq = al_and(
      al_is_pair(w),
      [&]() -> AlVal {
        return al_and(
          xae_proper_list_p(w),
          [&]() -> AlVal {
            return ((xae_proper_list_len_loop(w, int64_t{0}) == int64_t{3}) &&
              al_is_sym(al_head(w)) &&
              (!al_is_null(al_head(w))) &&
              al_equal(al_str(al_head(w)), "="));
          }
        );
      }
    );
    const auto ta = [&]() -> AlVal {
      if ((!al_truthy(is_eq)) &&
        al_is_pair(w) &&
        al_truthy(xae_proper_list_p(w)) &&
        al_is_sym(al_head(w)) &&
        (!al_is_null(al_head(w)))) {
        return xae_t18b_strip_eff_args(al_tail(w));
      } else {
        return nullptr;
      }
    }();
    const auto tn = al_if((al_is_pair(ta) && al_is_null(al_tail(ta))), [&]() { return xae_t21n_tr_name(al_head(w)); }, [&]() { return ""; });
    const auto ty = al_if(al_equal(tn, ""), [&]() { return nullptr; }, [&]() { return xae_t21n_norm(al_head(ta)); });
    if (al_truthy(is_eq)) {
      const auto lhs = xae_t21n_norm(al_head(al_tail(w)));
      const auto rhs = xae_t21n_norm(al_nth(int64_t{2}, w));
      return xae_t21n_abs_where(
        al_tail(ws),
        bs,
        fs,
        al_put(eqs, al_string_downcase(xae_format_sexp(lhs)), rhs)
      );
    } else if (al_equal(tn, "")) {
      return xae_t21n_abs_where(al_tail(ws), bs, fs, eqs);
    } else if (al_is_sym(ty) && (!al_is_null(ty)) && al_has(bs, al_str(ty))) {
      return xae_t21n_abs_where(
        al_tail(ws),
        al_put(bs, al_str(ty), al_cons(tn, al_get(bs, al_str(ty)))),
        fs,
        eqs
      );
    } else {
      return xae_t21n_abs_where(al_tail(ws), bs, al_cons(al_cons(tn, ty), fs), eqs);
    }
  }
}

/// Lowercase name of one trait entry of a constraint (a symbol or lowercase string), or "" for an effect or a malformed
/// entry.
[[nodiscard]] std::string xae_t21n_tr_name(auto x) {
  if (al_is_str(x)) {
    if (al_truthy(xae_str_pfx_p(x, "!"))) {
      return "";
    } else {
      return al_narrow<std::string>(x);
    }
  } else if (al_is_sym(x) && (!al_is_null(x)) && (!al_truthy(xae_sym_bang_p(x)))) {
    return al_string_downcase(al_str(x));
  } else {
    return "";
  }
}

/// Trait names of the entries `trs` (effects and malformed entries dropped), onto `acc`.
[[nodiscard]] AlVal xae_t21n_tr_names(auto trs, auto acc) {
  if (!al_is_pair(trs)) {
    return acc;
  } else if (al_equal(xae_t21n_tr_name(al_head(trs)), "")) {
    return xae_t21n_tr_names(al_tail(trs), acc);
  } else {
    return xae_t21n_tr_names(al_tail(trs), al_cons(xae_t21n_tr_name(al_head(trs)), acc));
  }
}

/// Bounds map with each trait list of the keys `ks` replaced by its supertrait closure (xae-t21n-tr-closure).
[[nodiscard]] AlVal xae_t21n_abs_close(auto ks, auto bs, auto cx, auto acc) {
  if (!al_is_pair(ks)) {
    return acc;
  } else {
    return xae_t21n_abs_close(
      al_tail(ks),
      bs,
      cx,
      al_put(acc, al_head(ks), xae_t21n_tr_closure(al_get(bs, al_head(ks)), cx, nullptr))
    );
  }
}

/// Every trait of `trs` and every supertrait of each, onto `acc`.
[[nodiscard]] AlVal xae_t21n_tr_closure(auto trs, auto cx, auto acc) {
  if (!al_is_pair(trs)) {
    return acc;
  } else {
    return xae_t21n_tr_closure(
      al_tail(trs),
      cx,
      al_cons(al_head(trs), al_append(xae_t21n_all_sups(al_head(trs), cx), acc))
    );
  }
}

/// `trait|type` keys of the `(trait . type)` facts `fs` under the supertrait closure of each trait.
[[nodiscard]] AlVal xae_t21n_fact_close(auto fs, auto cx, auto acc) {
  if (!al_is_pair(fs)) {
    return acc;
  } else {
    return xae_t21n_fact_close(
      al_tail(fs),
      cx,
      xae_t21n_fact_keys(
        xae_t21n_tr_closure(al_list(al_head(al_head(fs))), cx, nullptr),
        al_tail(al_head(fs)),
        acc
      )
    );
  }
}

/// `trait|type` key of each trait of `trs` at type `ty`, onto `acc`.
[[nodiscard]] AlVal xae_t21n_fact_keys(auto trs, auto ty, auto acc) {
  if (!al_is_pair(trs)) {
    return acc;
  } else {
    return xae_t21n_fact_keys(al_tail(trs), ty, al_cons(xae_t21n_fact_key(al_head(trs), ty), acc));
  }
}

/// Key of constraint `(tn ty)` among an abstract context's facts.
[[nodiscard]] std::string xae_t21n_fact_key(std::string tn, auto ty) {
  return al_cat(tn, "|", al_string_downcase(xae_format_sexp(ty)));
}

/// Type variables of an unconstrained generic header's parameter list `(tp ...)` (effect parameters skipped) as a set
/// of lowercase names; an empty map when any parameter carries a constraint or a `:where` clause follows (a constrained
/// generic, whose variables its declared bounds cover). The compiler gives such a variable no trait bounds, so the
/// static checks judge it as a type that implements nothing (xae-t21n-known-ty-p) and never specialize at it.
[[nodiscard]] AlVal xae_t21n_open_tvs(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (!(al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs))))) {
    return AlMap{};
  } else if (al_equal(al_string_downcase(al_str(al_head(xs))), ":where")) {
    return AlMap{};
  } else if (al_truthy(xae_sym_bang_p(al_head(xs)))) {
    return xae_t21n_open_tvs(al_tail(xs), acc);
  } else {
    return xae_t21n_open_tvs(
      al_tail(xs),
      al_put(acc, al_string_downcase(al_str(al_head(xs))), true)
    );
  }
}

/// Extends `env` with a parameter list: `(x T)` binds the declared type, a bare name or `&rest` binder binds nil.
[[nodiscard]] AlVal xae_t21n_param_env(auto ps, auto env, auto cx) {
  if (al_is_sym(ps) && (!al_is_null(ps))) {
    return al_put(env, al_string_downcase(al_str(ps)), nullptr);
  } else if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    return xae_t21n_param_env(
      al_tail(ps),
      [&]() -> AlVal {
        if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
          return al_put(env, al_string_downcase(al_str(al_head(p))), al_if(al_is_pair(al_tail(p)), [&]() { return xae_t21n_decl_ty(al_head(al_tail(p)), cx); }, [&]() { return nullptr; }));
        } else if (al_is_sym(p) && (!al_is_null(p)) && (!al_truthy(xae_rest_marker_p(p)))) {
          return al_put(env, al_string_downcase(al_str(p)), nullptr);
        } else {
          return env;
        }
      }(),
      cx
    );
  }
}

/// Positional types from a normalized `bind`/`mv-let` producer type (`(values T1 ...)` -> `(T1 ...)`, else `(T)`).
[[nodiscard]] AlVal xae_t21n_values_tys(auto pty) {
  if (al_is_null(pty)) {
    return nullptr;
  } else if (al_is_pair(pty) &&
    al_truthy(xae_proper_list_p(pty)) &&
    al_is_sym(al_head(pty)) &&
    al_equal(al_string_downcase(al_str(al_head(pty))), "values")) {
    return al_tail(pty);
  } else {
    return al_list(pty);
  }
}

/// Extends `env` with `bind`/`mv-let` parameters, filling bare binders from positional producer types `ptys`.
[[nodiscard]] AlVal xae_t21n_bind_env(auto ps, auto ptys, auto env, auto cx) {
  if (al_is_sym(ps) && (!al_is_null(ps))) {
    return al_put(env, al_string_downcase(al_str(ps)), al_if(al_is_pair(ptys), [&]() { return al_head(ptys); }, [&]() { return nullptr; }));
  } else if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    const auto pty = al_if(al_is_pair(ptys), [&]() { return al_head(ptys); }, [&]() { return nullptr; });
    return xae_t21n_bind_env(
      al_tail(ps),
      al_if(al_is_pair(ptys), [&]() { return al_tail(ptys); }, [&]() { return nullptr; }),
      [&]() -> AlVal {
        if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
          return al_put(env, al_string_downcase(al_str(al_head(p))), al_if(al_is_pair(al_tail(p)), [&]() { return xae_t21n_decl_ty(al_head(al_tail(p)), cx); }, [&]() { return pty; }));
        } else if (al_is_sym(p) && (!al_is_null(p)) && (!al_truthy(xae_rest_marker_p(p)))) {
          return al_put(env, al_string_downcase(al_str(p)), pty);
        } else {
          return env;
        }
      }(),
      cx
    );
  }
}

/// Rewrites one expression (see T21A.6).
[[nodiscard]] AlVal xae_t21n_ex(auto e, auto env, auto cx) {
  if (!(al_is_pair(e) && al_truthy(xae_proper_list_p(e)))) {
    return e;
  } else if (al_is_sym(al_head(e)) && (!al_is_null(al_head(e)))) {
    return xae_t21n_form(al_string_downcase(al_str(al_head(e))), e, al_tail(e), env, cx);
  } else {
    return xae_t21n_exs(e, env, cx, nullptr);
  }
}

/// Rewrites every expression of a list in order.
[[nodiscard]] AlVal xae_t21n_exs(auto es, auto env, auto cx, auto acc) {
  if (!al_is_pair(es)) {
    return al_reverse(acc);
  } else {
    return xae_t21n_exs(al_tail(es), env, cx, al_cons(xae_t21n_ex(al_head(es), env, cx), acc));
  }
}

/// Dispatches one symbol-headed form: binders extend or shadow the environment, a single-parameter trait call or a
/// constrained generic call may be resolved, and every other form has its operands rewritten.
[[nodiscard]] AlVal xae_t21n_form(std::string h, auto e, auto args, auto env, auto cx) {
  if (al_equal(h, "quote") || al_equal(h, "quasiquote") || al_equal(h, "__xa_vec_lit")) {
    return e;
  } else if (al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let")) {
    if (al_is_pair(args)) {
      const auto [nb, env2] = xae_t21n_let_bnds(al_head(args), env, env, al_equal(h, "let*"), cx, nullptr);
      return al_cons(al_head(e), al_cons(nb, xae_t21n_exs(al_tail(args), env2, cx, nullptr)));
    } else {
      return e;
    }
  } else if (al_equal(h, "bind") || al_equal(h, "mv-let")) {
    if (al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto ptys = xae_t21n_values_tys(xae_t21n_ty(al_head(al_tail(args)), env, cx));
      const auto env2 = xae_t21n_bind_env(al_head(args), ptys, env, cx);
      return al_cons(al_head(e), al_cons(al_head(args), al_cons(xae_t21n_ex(al_head(al_tail(args)), env, cx), xae_t21n_exs(al_tail(al_tail(args)), env2, cx, nullptr))));
    } else {
      return e;
    }
  } else if (al_equal(h, "lambda")) {
    if (al_is_pair(args)) {
      const auto env2 = xae_t21n_param_env(al_head(args), env, cx);
      const auto after = al_tail(args);
      return al_cons(al_head(e), al_cons(al_head(args), al_if((al_truthy(xae_return_arrow_p(after)) && al_is_pair(al_tail(after))), [&]() { return al_cons(al_head(after), al_cons(al_head(al_tail(after)), xae_t21n_exs(al_tail(al_tail(after)), env2, cx, nullptr))); }, [&]() { return xae_t21n_exs(after, env2, cx, nullptr); })));
    } else {
      return e;
    }
  } else if (al_equal(h, "match")) {
    if (al_is_pair(args)) {
      return al_cons(al_head(e), al_cons(xae_t21n_ex(al_head(args), env, cx), xae_t21n_cls(
        al_tail(args),
        env,
        cx,
        al_sym("pat"),
        xae_t21n_ty(al_head(args), env, cx),
        nullptr
      )));
    } else {
      return e;
    }
  } else if (al_equal(h, "recv-match")) {
    return al_cons(al_head(e), xae_t21n_cls(args, env, cx, al_sym("pat"), nullptr, nullptr));
  } else if (al_equal(h, "case")) {
    if (al_is_pair(args)) {
      return al_cons(al_head(e), al_cons(xae_t21n_ex(al_head(args), env, cx), xae_t21n_cls(al_tail(args), env, cx, al_sym("key"), nullptr, nullptr)));
    } else {
      return e;
    }
  } else if (al_equal(h, "cond")) {
    return al_cons(al_head(e), xae_t21n_cls(args, env, cx, al_sym("cond"), nullptr, nullptr));
  } else if (al_equal(h, "if-some") || al_equal(h, "when-some")) {
    return xae_t21n_some(e, args, env, cx);
  } else if (al_equal(h, "if-match") || al_equal(h, "when-match")) {
    if (al_is_pair(args) && al_is_pair(al_tail(args))) {
      const auto env2 = xae_t21n_pat_env(al_head(args), xae_t21n_ty(al_head(al_tail(args)), env, cx), env, cx);
      return al_cons(al_head(e), al_cons(al_head(args), al_cons(xae_t21n_ex(al_head(al_tail(args)), env, cx), al_if((al_equal(h, "if-match") && al_is_pair(al_tail(al_tail(args)))), [&]() { return al_cons(xae_t21n_ex(al_nth(int64_t{2}, args), env2, cx), xae_t21n_exs(al_tail(al_tail(al_tail(args))), env, cx, nullptr)); }, [&]() { return xae_t21n_exs(al_tail(al_tail(args)), env2, cx, nullptr); }))));
    } else {
      return e;
    }
  } else if (al_equal(h, "->>")) {
    if (al_is_pair(args)) {
      return al_cons(al_head(e), al_cons(xae_t21n_ex(al_head(args), env, cx), xae_t21n_steps(al_tail(args), xae_t21n_ty(al_head(args), env, cx), env, cx, nullptr)));
    } else {
      return e;
    }
  } else if (al_equal(h, "pack-dyn")) {
    return xae_t21n_pack(e, args, env, cx);
  } else if (al_has(env, h)) {
    return al_cons(al_head(e), xae_t21n_exs(args, env, cx, nullptr));
  } else if (xae_t21n_sp_method_p(h, cx)) {
    return xae_t21n_tcall(e, args, env, cx);
  } else if (al_has(al_at_c<2>(cx), h)) {
    return xae_t21n_gcall(h, e, args, env, cx);
  } else {
    return al_cons(al_head(e), xae_t21n_exs(args, env, cx, nullptr));
  }
}

/// Rewrites `let`/`let*`/`par-let` bindings, returning `(values bindings body-env)`; a typed binder takes its declared
/// type and an untyped one the static type of its (unrewritten) initializer.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21n_let_bnds(auto bnds, auto outer, auto cur, bool is_star, auto cx, auto acc) {
  if (!al_is_pair(bnds)) {
    return std::make_tuple(al_reverse(acc), cur);
  } else {
    const auto b = al_head(bnds);
    const auto renv = al_if(is_star, [&]() { return cur; }, [&]() { return outer; });
    if (al_is_pair(b) &&
      al_is_pair(al_tail(b)) &&
      al_is_pair(al_head(b)) &&
      al_is_sym(al_head(al_head(b))) &&
      (!al_is_null(al_head(al_head(b))))) {
      return xae_t21n_let_bnds(
        al_tail(bnds),
        outer,
        al_put(cur, al_string_downcase(al_str(al_head(al_head(b)))), al_if(al_is_pair(al_tail(al_head(b))), [&]() { return xae_t21n_decl_ty(al_head(al_tail(al_head(b))), cx); }, [&]() { return nullptr; })),
        is_star,
        cx,
        al_cons(al_cons(al_head(b), xae_t21n_exs(al_tail(b), renv, cx, nullptr)), acc)
      );
    } else if (al_is_pair(b) &&
      al_is_pair(al_tail(b)) &&
      al_is_sym(al_head(b)) &&
      (!al_is_null(al_head(b)))) {
      return xae_t21n_let_bnds(
        al_tail(bnds),
        outer,
        al_put(cur, al_string_downcase(al_str(al_head(b))), xae_t21n_ty(al_head(al_tail(b)), renv, cx)),
        is_star,
        cx,
        al_cons(al_cons(al_head(b), xae_t21n_exs(al_tail(b), renv, cx, nullptr)), acc)
      );
    } else if (al_is_pair(b) && al_is_sym(al_head(b)) && (!al_is_null(al_head(b)))) {
      return xae_t21n_let_bnds(
        al_tail(bnds),
        outer,
        al_put(cur, al_string_downcase(al_str(al_head(b))), nullptr),
        is_star,
        cx,
        al_cons(b, acc)
      );
    } else if (al_is_sym(b) && (!al_is_null(b))) {
      return xae_t21n_let_bnds(
        al_tail(bnds),
        outer,
        al_put(cur, al_string_downcase(al_str(b)), nullptr),
        is_star,
        cx,
        al_cons(b, acc)
      );
    } else {
      return xae_t21n_let_bnds(al_tail(bnds), outer, cur, is_star, cx, al_cons(b, acc));
    }
  }
}

/// Normalizes newly bound raw surface types in `env1` (differing from `env0`) under `cx`.
// local
[[nodiscard]] AlVal xae_t21n_norm_env(auto ks, auto env0, auto env1, auto cx, auto acc) {
  if (!al_is_pair(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto v = al_get(env1, k);
    return xae_t21n_norm_env(
      al_tail(ks),
      env0,
      env1,
      cx,
      al_if(((!al_is_null(v)) && (!(al_has(env0, k) && al_equal(al_get(env0, k), v)))), [&]() { return al_put(acc, k, xae_t21n_decl_ty(v, cx)); }, [&]() { return acc; })
    );
  }
}

/// Binds pattern variables of `pat` against normalized scrutinee type `scr-ty` under `cx`.
// local
[[nodiscard]] AlVal xae_t21n_pat_env(auto pat, auto scr_ty, auto env, auto cx) {
  const auto env1 = xae_t15_bind_pat_env(pat, scr_ty, env, al_at_c<0>(cx));
  return xae_t21n_norm_env(al_map_keys(env1), env, env1, cx, env1);
}

/// Rewrites `match`/`recv-match` (`'pat`: pattern variables bind from `scr-ty`), `case` (`'key`: datum keys kept) or `cond`
/// (`'cond`: every element rewritten) clauses.
[[nodiscard]] AlVal xae_t21n_cls(auto cls, auto env, auto cx, AlSym mode, auto scr_ty, auto acc) {
  if (!al_is_pair(cls)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(cls);
    return xae_t21n_cls(
      al_tail(cls),
      env,
      cx,
      mode,
      scr_ty,
      al_cons([&]() -> AlVal {
        if (!al_is_pair(cl)) {
          return cl;
        } else if (al_eq(mode, al_sym("cond"))) {
          return xae_t21n_exs(cl, env, cx, nullptr);
        } else if (al_eq(mode, al_sym("key"))) {
          return al_cons(al_head(cl), xae_t21n_exs(al_tail(cl), env, cx, nullptr));
        } else {
          return al_cons(al_head(cl), xae_t21n_exs(al_tail(cl), xae_t21n_pat_env(al_head(cl), scr_ty, env, cx), cx, nullptr));
        }
      }(), acc)
    );
  }
}

/// Rewrites `(if-some (x e) then [else])` / `(when-some ((x e) ...) body ...)`: binders unwrap `(? T) -> T` sequentially.
[[nodiscard]] AlVal xae_t21n_some(auto e, auto args, auto env, auto cx) {
  if (!(al_is_pair(args) && al_is_pair(al_head(args)))) {
    return al_cons(al_head(e), xae_t21n_exs(args, env, cx, nullptr));
  } else {
    const auto spec = al_head(args);
    const auto single = ((al_is_sym(al_head(spec)) && (!al_is_null(al_head(spec)))) ||
      (al_is_pair(al_head(spec)) &&
        al_is_sym(al_head(al_head(spec))) &&
        al_is_pair(al_tail(al_head(spec))) &&
        al_is_null(al_tail(al_tail(al_head(spec)))) &&
        al_is_pair(al_tail(spec)) &&
        al_is_null(al_tail(al_tail(spec)))));
    const auto bs = al_if(al_truthy(single), [&]() { return al_list(spec); }, [&]() { return spec; });
    const auto [nbs, env2] = xae_t21n_some_bnds(bs, env, cx, nullptr);
    const auto nspec = al_if(al_truthy(single), [&]() { return al_head(nbs); }, [&]() { return nbs; });
    if (al_equal(al_string_downcase(al_str(al_head(e))), "if-some") && al_is_pair(al_tail(args))) {
      return al_cons(al_head(e), al_cons(nspec, al_cons(xae_t21n_ex(al_head(al_tail(args)), env2, cx), xae_t21n_exs(al_tail(al_tail(args)), env, cx, nullptr))));
    } else {
      return al_cons(al_head(e), al_cons(nspec, xae_t21n_exs(al_tail(args), env2, cx, nullptr)));
    }
  }
}

/// Rewrites `if-some`/`when-some` bindings sequentially while extending `env` with declared or unwrapped `(? T)` types.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21n_some_bnds(auto bs, auto env, auto cx, auto acc) {
  if (!al_is_pair(bs)) {
    return std::make_tuple(al_reverse(acc), env);
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)))) {
      return xae_t21n_some_bnds(al_tail(bs), env, cx, al_cons(b, acc));
    } else {
      const auto lhs = al_head(b);
      const auto rhs = al_head(al_tail(b));
      const auto nrhs = xae_t21n_exs(al_tail(b), env, cx, nullptr);
      const auto env2 = [&]() -> AlVal {
        if (al_is_pair(lhs) &&
          al_is_sym(al_head(lhs)) &&
          (!al_is_null(al_head(lhs))) &&
          al_is_pair(al_tail(lhs))) {
          return al_put(env, al_string_downcase(al_str(al_head(lhs))), xae_t21n_decl_ty(al_head(al_tail(lhs)), cx));
        } else if (al_is_sym(lhs) && (!al_is_null(lhs))) {
          const auto rty = xae_t21n_ty(rhs, env, cx);
          const auto uty = xae_t15_unwrap_opt_ty(rty, al_at_c<0>(al_at_c<0>(cx)), int64_t{0});
          return al_put(env, al_string_downcase(al_str(lhs)), al_if(al_is_null(uty), [&]() { return nullptr; }, [&]() { return xae_t21n_decl_ty(uty, cx); }));
        } else {
          return env;
        }
      }();
      return xae_t21n_some_bnds(al_tail(bs), env2, cx, al_cons(al_cons(lhs, nrhs), acc));
    }
  }
}

/// True when `h` names a method of a declared single-parameter trait.
[[nodiscard]] bool xae_t21n_sp_method_p(std::string h, auto cx) {
  const auto t15 = al_at_c<0>(cx);
  const auto msig = al_get(al_at_c<3>(t15), h);
  const auto tr = al_if(al_is_null(msig), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<1>(t15), al_at_c<0>(msig)); });
  return ((!al_is_null(tr)) && al_is_pair(al_at_c<1>(tr)) && al_is_null(al_tail(al_at_c<1>(tr))));
}

/// Index of the first parameter declared with the trait's own type variable `tp` (the dispatch receiver), or -1.
[[nodiscard]] int64_t xae_t21n_self_idx(auto ptys, std::string tp, int64_t i) {
  if (!al_is_pair(ptys)) {
    return int64_t{-1};
  } else if (al_is_sym(al_head(ptys)) &&
    (!al_is_null(al_head(ptys))) &&
    al_equal(al_string_downcase(al_str(al_head(ptys))), tp)) {
    return i;
  } else {
    return xae_t21n_self_idx(al_tail(ptys), tp, al_fx_add(i, int64_t{1}));
  }
}

/// Rewrites a single-parameter trait call `(m arg ...)`: the receiver's static type picks the impl closure (or a
/// parameterized-impl specialization) the compiler would call; an unresolved receiver keeps run-time dispatch.
[[nodiscard]] AlVal xae_t21n_tcall(auto e, auto args, auto env, auto cx) {
  const auto t15 = al_at_c<0>(cx);
  const auto msig = al_get(al_at_c<3>(t15), al_string_downcase(al_str(al_head(e))));
  const auto tnm = al_at_c<0>(msig);
  const auto tp = al_string_downcase(al_str(al_head(al_at_c<1>(al_get(al_at_c<1>(t15), tnm)))));
  const auto ptys = al_at_c<2>(msig);
  const auto sargs = xae_t21n_exs(args, env, cx, nullptr);
  const auto si = xae_t21n_self_idx(ptys, tp, int64_t{0});
  if ((si < int64_t{0}) ||
    (!(xae_proper_list_len_loop(args, int64_t{0}) == xae_proper_list_len_loop(ptys, int64_t{0})))) {
    return al_cons(al_head(e), sargs);
  } else {
    const auto hit = xae_t21n_disp(tnm, al_at_c<1>(msig), xae_t21n_ty(al_nth(si, args), env, cx), cx);
    return al_cons(al_if(al_is_null(hit), [&]() { return al_head(e); }, [&]() { return hit; }), sargs);
  }
}

/// True when trait `tnm` has a concrete (non-parameterized) impl registered under key `k`.
[[nodiscard]] bool xae_t21n_conc_impl_p(std::string tnm, std::string k, auto entries) {
  if (!al_is_pair(entries)) {
    return false;
  } else if (al_equal(al_at_c<0>(al_head(entries)), k) && (!al_truthy(al_at_c<2>(al_head(entries))))) {
    return true;
  } else {
    return xae_t21n_conc_impl_p(tnm, k, al_tail(entries));
  }
}

/// Callee symbol of trait method `m` of `tnm` at static receiver type `d`: the newtype's impl closure (a missing impl
/// is the compiler's type error), a specialization of a parameterized impl whose binding mentions an erased head or
/// whose constructor is one (a generic newtype or `?`, so even an inherited default method body resolves at the
/// receiver's type), that impl's closure when the method has no template, or nil to keep run-time dispatch. A
/// structured `d` that mentions an erased head is first checked as the compiler checks the call (xae-t21n-chk-call),
/// since the erased value can no longer show its elements, and one inside a template as the compiler's check copy
/// does (xae-t21n-chk-entail).
[[nodiscard]] AlVal xae_t21n_disp(std::string tnm, std::string m, auto d, auto cx) {
  [[maybe_unused]] const auto _ab = (xae_t21n_abs_ment_p(d, cx) ? xae_t21n_chk_entail(tnm, d, cx) : true);
  if (al_is_sym(d) && (!al_is_null(d)) && al_has(al_at_c<1>(cx), al_str(d))) {
    if (xae_t21n_conc_impl_p(
      tnm,
      al_str(d),
      al_map_get_or(al_at_c<2>(al_at_c<0>(cx)), tnm, nullptr)
    )) {
      return xae_impl_fn_sym(tnm, al_str(d), m);
    } else {
      return xae_raise(al_cat("Type error: type ", al_str(d), " does not implement trait ", tnm, " (calling trait method ", m, ")"));
    }
  } else if (al_is_pair(d) && al_is_sym(al_head(d)) && (!al_is_null(al_head(d)))) {
    const auto hn = al_str(al_head(d));
    const auto bi = al_get(al_at_c<3>(cx), al_cat(tnm, "|", hn));
    [[maybe_unused]] const auto _ck = (xae_t21n_chk_p(d, tnm, cx) ? xae_t21n_chk_call(tnm, d, cx) : true);
    if (al_is_null(bi)) {
      return nullptr;
    } else {
      const auto [ok, b] = xae_t21n_tg_bind(bi, d, cx);
      const auto bl = xae_t21n_binds_list(al_at_c<0>(bi), b, nullptr);
      if ((!al_truthy(ok)) || al_is_null(bl)) {
        return nullptr;
      } else if ((xae_t21n_ment_p(bl, al_at_c<1>(cx)) || al_has(al_at_c<1>(cx), hn)) &&
        (!(al_is_null(xae_t21n_bdef(bi, tnm, m, cx))))) {
        return al_sym(xae_t21n_spec_name("b", al_cat(tnm, " ", hn, " ", m), bl));
      } else if (al_has(al_at_c<1>(cx), hn)) {
        return xae_impl_fn_sym(tnm, hn, m);
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// True when static type `d` is one whose constraints for trait `tn` the static pass checks: it mentions an erased head
/// (a run-time element check cannot see it) or a type variable of the enclosing unconstrained generic (which implements
/// nothing, as in the compiler), has a shape the checks judge (xae-t21n-known-ty-p) and is no `dyn` type (a call on one
/// dispatches through its vtable).
[[nodiscard]] bool xae_t21n_chk_p(auto d, std::string tn, auto cx) {
  return ((!al_is_null(d)) &&
    (xae_t21n_ment_p(d, al_at_c<1>(cx)) || xae_t21n_open_p(d, al_at_c<5>(cx))) &&
    xae_t21n_known_ty_p(d, tn, cx) &&
    (!(al_is_pair(d) && al_eq(al_head(d), al_sym("dyn")))));
}

/// True when normalized type `ty` is one the static checks for trait `tn` judge as the compiler does: every constructor
/// application `(ctor arg ...)` (Alien has no higher-kinded type variables, so `fn`, option, tuple, record, `dyn` and
/// `future` types are concrete too), a declared newtype, primitive, struct or data name, a type with an impl of `tn` at
/// its key, a built-in type name (xae-t21n-builtin-ty-p), or a type variable of the enclosing unconstrained generic.
/// Only nil (unknown) and the type variables of a constrained generic or impl (covered by their declared bounds) are
/// left to run-time dispatch.
[[nodiscard]] bool xae_t21n_known_ty_p(auto ty, std::string tn, auto cx) {
  if (al_is_pair(ty)) {
    return (al_is_sym(al_head(ty)) && (!al_is_null(al_head(ty))) && al_truthy(xae_proper_list_p(ty)));
  } else if (al_is_sym(ty) && (!al_is_null(ty))) {
    const auto h = al_str(ty);
    return (al_has(al_at_c<1>(cx), h) ||
      al_truthy(xae_impl_target_ok_p(h, al_at_c<0>(al_at_c<0>(cx)))) ||
      xae_t21n_conc_impl_p(tn, h, al_map_get_or(al_at_c<2>(al_at_c<0>(cx)), tn, nullptr)) ||
      xae_t21n_builtin_ty_p(h) ||
      al_has(al_at_c<5>(cx), h));
  } else {
    return false;
  }
}

/// True for a bare built-in type name, including the compiler's `| dyn:<trait>|` nominal. None is an impl target (an
/// impl targets a primitive, struct or data name), so such a type implements no trait, as in the compiler.
[[nodiscard]] bool xae_t21n_builtin_ty_p(std::string h) {
  return (al_truthy(xae_str_pfx_p(h, " dyn:")) ||
    al_truthy(xae_str_pfx_p(h, "__struct_ dyn:")) ||
    (!(al_is_null(al_member(h, sexp(
      "any",
      "list",
      "vec",
      "pvec",
      "map",
      "pair",
      "fn",
      "function",
      "tuple",
      "record",
      "future",
      "chan",
      "ref",
      "pid",
      "slice",
      "strbuf",
      "bytes",
      "i64-vec",
      "f64-vec",
      "i32-vec",
      "f32-vec",
      "u8-vec"
    ))))));
}

/// True when normalized type `ty` has an impl of trait `tn` as the compiler's `xa-tr-has-impl-p` resolves one: a
/// concrete impl at its key, or the parameterized impl of its constructor whose every constraint holds at the types its
/// target binds (xae-t21n-cs-ok-p, one level deeper); past the compiler's depth cap (16) it has none, and neither has a
/// type variable of the enclosing unconstrained generic. A type the static pass cannot judge (xae-t21n-known-ty-p)
/// passes and is left to run-time dispatch.
[[nodiscard]] bool xae_t21n_impl_ok_p(std::string tn, auto ty, auto cx, int64_t d) {
  const auto ents = al_map_get_or(al_at_c<2>(al_at_c<0>(cx)), tn, nullptr);
  if (d > int64_t{16}) {
    return false;
  } else if (!(xae_t21n_known_ty_p(ty, tn, cx))) {
    return true;
  } else if (al_is_sym(ty)) {
    return ((!(al_has(al_at_c<5>(cx), al_str(ty)))) && xae_t21n_conc_impl_p(tn, al_str(ty), ents));
  } else if (xae_t21n_conc_impl_p(tn, al_str(al_head(ty)), ents)) {
    return true;
  } else {
    const auto bi = al_get(al_at_c<3>(cx), al_cat(tn, "|", al_str(al_head(ty))));
    return ((!al_is_null(bi)) &&
      al_truthy([&]() -> AlVal {
        const auto [ok, bm] = xae_t21n_tg_bind(bi, ty, cx);
        return al_and(
          ok,
          [&]() -> AlVal {
            return xae_t21n_cs_ok_p(al_at_c<4>(bi), bm, cx, al_fx_add(d, int64_t{1}), false);
          }
        );
      }()));
  }
}

/// Binding of the type parameters of parameterized impl `bi` at normalized type `ty`, as the compiler's
/// `xa-tr-has-pimpl-p` zips a target `(ctor p ...)` of distinct parameters with the type's arguments, so a parameter at
/// an `any` argument binds `any` (the pattern matcher leaves it unbound, which would skip its constraints). Any other
/// target shape goes through the pattern matcher. Returns `(values ok binding)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21n_tg_bind(auto bi, auto ty, auto cx) {
  const auto tg = al_head(al_at_c<1>(bi));
  if (al_is_pair(tg) &&
    al_truthy(xae_proper_list_p(ty)) &&
    xae_t21n_dist_tps_p(al_tail(tg), al_at_c<3>(bi), AlMap{}) &&
    (xae_proper_list_len_loop(al_tail(tg), int64_t{0}) == xae_proper_list_len_loop(al_tail(ty), int64_t{0}))) {
    return std::make_tuple(true, xae_t21n_zip(al_tail(tg), al_tail(ty), AlMap{}));
  } else {
    return xae_t15_match_ty_list(
      al_at_c<1>(bi),
      al_list(ty),
      al_at_c<3>(bi),
      al_at_c<0>(al_at_c<0>(cx)),
      AlMap{}
    );
  }
}

/// True when `xs` is a proper list of distinct type parameters of `tpset` (`seen` those already met).
[[nodiscard]] bool xae_t21n_dist_tps_p(auto xs, auto tpset, auto seen) {
  if (al_is_null(xs)) {
    return true;
  } else if (!(al_is_pair(xs) && al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs))))) {
    return false;
  } else {
    const auto s = al_string_downcase(al_str(al_head(xs)));
    return (al_has(tpset, s) &&
      (!(al_has(seen, s))) &&
      xae_t21n_dist_tps_p(al_tail(xs), tpset, al_put(seen, s, true)));
  }
}

/// True when every constraint of a parameterized impl's raw constraint list `cs` holds at binding `bm` (type-parameter
/// name to normalized type) at depth `d` (xae-t21n-impl-ok-p, through xae-t21n-cs-walk). With `raise-p` a failing trait
/// raises the compiler's element diagnostic (xae-t21n-no-impl) instead.
[[nodiscard]] bool xae_t21n_cs_ok_p(auto cs, auto bm, auto cx, int64_t d, bool raise_p) {
  return xae_t21n_cs_walk(
    cs,
    bm,
    [=](auto trs, auto bt) -> AlVal {
      return xae_t21n_trs_ok_p(trs, bt, cx, d, raise_p);
    }
  );
}

/// Walks a parameterized impl's raw constraint list `cs` at binding `bm` (type-parameter name to normalized type),
/// calling `chk` with each trait list and the type it constrains: each inline `(tp Trait ...)` and, after `:where`,
/// each constraint `(Trait T)` on one type `T` with the impl's parameters substituted (multi-parameter and equality
/// constraints are left to the impl's own checks). True when every call is.
[[nodiscard]] bool xae_t21n_cs_walk(auto cs, auto bm, auto chk) {
  if (!al_is_pair(cs)) {
    return true;
  } else if (al_is_sym(al_head(cs)) &&
    (!al_is_null(al_head(cs))) &&
    al_equal(al_string_downcase(al_str(al_head(cs))), ":where")) {
    return xae_t21n_wcs_walk(al_tail(cs), bm, chk);
  } else if (al_is_pair(al_head(cs)) &&
    al_is_sym(al_head(al_head(cs))) &&
    (!al_is_null(al_head(al_head(cs))))) {
    return (al_truthy(chk(al_tail(al_head(cs)), al_map_get_or(bm, al_string_downcase(al_str(al_head(al_head(cs)))), nullptr))) &&
      xae_t21n_cs_walk(al_tail(cs), bm, chk));
  } else {
    return xae_t21n_cs_walk(al_tail(cs), bm, chk);
  }
}

/// xae-t21n-cs-walk over the constraints `ws` of a `:where` tail.
[[nodiscard]] bool xae_t21n_wcs_walk(auto ws, auto bm, auto chk) {
  if (!al_is_pair(ws)) {
    return true;
  } else {
    const auto w = al_head(ws);
    const auto ta = [&]() -> AlVal {
      if (al_is_pair(w) &&
        al_truthy(xae_proper_list_p(w)) &&
        al_is_sym(al_head(w)) &&
        (!al_is_null(al_head(w))) &&
        (!(al_equal(al_str(al_head(w)), "=")))) {
        return xae_t18b_strip_eff_args(al_tail(w));
      } else {
        return nullptr;
      }
    }();
    return (((!(al_is_pair(ta) && al_is_null(al_tail(ta)))) ||
        al_truthy(chk(al_list(al_head(w)), xae_t21n_norm(xae_t15_subst_many(al_head(ta), bm))))) &&
      xae_t21n_wcs_walk(al_tail(ws), bm, chk));
  }
}

/// True when every trait named in `trs` (symbols or lowercase strings; effect names skipped, xae-t21n-tr-name) has an
/// impl at bound type `bt` (xae-t21n-impl-ok-p at depth `d`); with `raise-p` a missing one raises the compiler's element
/// diagnostic.
[[nodiscard]] bool xae_t21n_trs_ok_p(auto trs, auto bt, auto cx, int64_t d, bool raise_p) {
  if (!al_is_pair(trs)) {
    return true;
  } else {
    const auto tn = xae_t21n_tr_name(al_head(trs));
    if (al_equal(tn, "") || xae_t21n_impl_ok_p(tn, bt, cx, d)) {
      return xae_t21n_trs_ok_p(al_tail(trs), bt, cx, d, raise_p);
    } else if (raise_p) {
      return xae_t21n_no_impl(bt, tn);
    } else {
      return false;
    }
  }
}

/// Raises the compiler's diagnostic for type `ty` lacking an impl of trait `tn`, spelled as the compiler shows it: a
/// type name as itself, any other type as its s-expression, each plain `(dyn T)` as the nominal `| dyn:t|`.
[[nodiscard]] bool xae_t21n_no_impl(auto ty, std::string tn) {
  const auto dt = xae_t21n_disp_ty(ty);
  return al_truthy(xae_raise(al_cat("Type error: type ", al_string_downcase(al_if(al_is_sym(dt), [&]() { return al_str(dt); }, [&]() { return xae_format_sexp(dt); })), " does not implement trait ", tn)));
}

/// Normalized type `ty` with each `(dyn T)` of a plain trait name `T` replaced by the compiler's nominal `| dyn:t|`.
[[nodiscard]] AlVal xae_t21n_disp_ty(auto ty) {
  if (al_is_pair(ty) &&
    al_eq(al_head(ty), al_sym("dyn")) &&
    al_is_pair(al_tail(ty)) &&
    al_is_null(al_tail(al_tail(ty))) &&
    al_is_sym(al_head(al_tail(ty))) &&
    (!al_is_null(al_head(al_tail(ty))))) {
    return al_sym(al_cat(" dyn:", xae_t18b_dyn_nom(al_str(al_head(al_tail(ty))))));
  } else if (al_is_pair(ty)) {
    return al_cons(xae_t21n_disp_ty(al_head(ty)), xae_t21n_disp_ty(al_tail(ty)));
  } else {
    return ty;
  }
}

/// Checks a call of a method of trait `tn` at static receiver type `d` = `(ctor arg ...)` as the compiler's
/// `xa-tr-rw-bmethod` does: a concrete impl over the constructor needs nothing more; else the constructor's
/// parameterized impl must match `d`, every constraint must hold at the types its target binds (the diagnostic names the
/// element type), and every supertrait of `tn` must have an impl at `d` (`xa-tr-chk-conc-supers`). Raises the
/// compiler's type error.
[[nodiscard]] bool xae_t21n_chk_call(std::string tn, auto d, auto cx) {
  const auto hn = al_str(al_head(d));
  if (xae_t21n_conc_impl_p(tn, hn, al_map_get_or(al_at_c<2>(al_at_c<0>(cx)), tn, nullptr))) {
    return true;
  } else {
    const auto bi = al_get(al_at_c<3>(cx), al_cat(tn, "|", hn));
    if (al_is_null(bi)) {
      return xae_t21n_no_impl(d, tn);
    } else {
      const auto [ok, bm] = xae_t21n_tg_bind(bi, d, cx);
      if (!al_truthy(ok)) {
        return xae_t21n_no_impl(d, tn);
      } else {
        return (xae_t21n_cs_ok_p(al_at_c<4>(bi), bm, cx, int64_t{0}, true) &&
          xae_t21n_sups_ok_p(xae_t21n_all_sups(tn, cx), d, tn, cx));
      }
    }
  }
}

/// Requires an impl at `d` of every supertrait in `ss` of trait `tn`, raising the compiler's supertrait diagnostic.
[[nodiscard]] bool xae_t21n_sups_ok_p(auto ss, auto d, std::string tn, auto cx) {
  if (!al_is_pair(ss)) {
    return true;
  } else if (xae_t21n_impl_ok_p(al_head(ss), d, cx, int64_t{0})) {
    return xae_t21n_sups_ok_p(al_tail(ss), d, tn, cx);
  } else {
    return al_truthy(xae_raise(al_cat("Type error: type ", al_string_downcase(xae_format_sexp(d)), " must implement supertrait ", al_head(ss), " required by ", tn)));
  }
}

/// Every supertrait of trait `tn`, transitively and once each (`tn` excluded), by lowercase name.
[[nodiscard]] AlVal xae_t21n_all_sups(std::string tn, auto cx) {
  return xae_t21n_sups_walk(xae_t21n_sup_list(tn, cx), cx, al_put(AlMap{}, tn, true), nullptr);
}

/// Lowercase names of the direct supertraits of trait `tn` (nil for an unknown trait).
[[nodiscard]] AlVal xae_t21n_sup_list(std::string tn, auto cx) {
  const auto tr = al_get(al_at_c<1>(al_at_c<0>(cx)), tn);
  if (al_is_null(tr)) {
    return nullptr;
  } else {
    return xae_t21n_sup_names(al_at_c<3>(tr), nullptr);
  }
}

/// Breadth-first walk of supertrait work list `wl` (`vis` the traits seen), accumulating each new trait in `acc`.
[[nodiscard]] AlVal xae_t21n_sups_walk(auto wl, auto cx, auto vis, auto acc) {
  if (!al_is_pair(wl)) {
    return al_reverse(acc);
  } else if (al_has(vis, al_head(wl))) {
    return xae_t21n_sups_walk(al_tail(wl), cx, vis, acc);
  } else {
    return xae_t21n_sups_walk(
      al_append(al_tail(wl), xae_t21n_sup_list(al_head(wl), cx)),
      cx,
      al_put(vis, al_head(wl), true),
      al_cons(al_head(wl), acc)
    );
  }
}

/// Checks a `pack-dyn` for trait `tn` at static type `d` as compiled code does: `d` must have an impl of `tn`
/// (xae-t21n-impl-ok-p, the compiler's `xa-trmp-has-impl-p`), and a structured `d` must pass the call check of `tn` and
/// of every supertrait (xae-t21n-chk-call), whose methods its vtable slots instantiate at `d`.
[[nodiscard]] bool xae_t21n_chk_pack(std::string tn, auto d, auto cx) {
  if (!(xae_t21n_impl_ok_p(tn, d, cx, int64_t{0}))) {
    return xae_t21n_no_impl(d, tn);
  } else if (al_is_pair(d)) {
    return xae_t21n_chk_calls(al_cons(tn, xae_t21n_all_sups(tn, cx)), d, cx);
  } else {
    return true;
  }
}

/// xae-t21n-chk-call of each trait of `trs` at `d`.
[[nodiscard]] bool xae_t21n_chk_calls(auto trs, auto d, auto cx) {
  if (!al_is_pair(trs)) {
    return true;
  } else {
    return (xae_t21n_chk_call(al_head(trs), d, cx) && xae_t21n_chk_calls(al_tail(trs), d, cx));
  }
}

/// True when static type `d` mentions a type variable of the template being rewritten (context slot 6).
[[nodiscard]] bool xae_t21n_abs_ment_p(auto d, auto cx) {
  return ((!al_is_null(al_at_c<6>(cx))) && xae_t21n_open_p(d, al_at_c<1>(al_at_c<6>(cx))));
}

/// Checks a call of a method of trait `tn` at receiver `d` over the template's own type variables as the compiler's
/// check copy does: first resolves `:where` projection equalities `(= (Assoc a) Ty)`, accepts `(dyn ...)` vtable
/// receivers, and otherwise verifies type-variable bounds or parameterized-impl entailment. Raises the compiler's error.
[[nodiscard]] bool xae_t21n_chk_entail(std::string tn, auto d0, auto cx) {
  const auto eqs = al_if(((!al_is_null(al_at_c<6>(cx))) && (al_len(al_at_c<6>(cx)) > int64_t{3})), [&]() { return al_at_c<3>(al_at_c<6>(cx)); }, [&]() { return AlMap{}; });
  const auto dk = al_if(al_is_pair(d0), [&]() { return al_string_downcase(xae_format_sexp(d0)); }, [&]() { return ""; });
  const auto d = al_if(((!(al_equal(dk, ""))) && al_has(eqs, dk)), [&]() { return al_get(eqs, dk); }, [&]() { return d0; });
  if (al_is_pair(d) && al_eq(al_head(d), al_sym("dyn"))) {
    return true;
  } else if (al_is_sym(d)) {
    return xae_t21n_ent_trs(al_list(tn), d, cx);
  } else if (!(al_is_sym(al_head(d)) && (!al_is_null(al_head(d))) && al_truthy(xae_proper_list_p(d)))) {
    return true;
  } else if (xae_t21n_conc_impl_p(
    tn,
    al_str(al_head(d)),
    al_map_get_or(al_at_c<2>(al_at_c<0>(cx)), tn, nullptr)
  )) {
    return true;
  } else {
    const auto bi = al_get(al_at_c<3>(cx), al_cat(tn, "|", al_str(al_head(d))));
    if (al_is_null(bi)) {
      return xae_t21n_no_impl(d, tn);
    } else {
      const auto [ok, bm] = xae_t21n_tg_bind(bi, d, cx);
      if (al_truthy(ok)) {
        return xae_t21n_cs_walk(
          al_at_c<4>(bi),
          bm,
          [=](auto trs, auto bt) -> AlVal {
            return xae_t21n_ent_trs(trs, bt, cx);
          }
        );
      } else {
        return xae_t21n_no_impl(d, tn);
      }
    }
  }
}

/// Entailment of the traits `trs` at type `bt` inside a template, as the compiler's `xa-tr-chk-entail` judges an element
/// binding there: a type variable of the template must carry each trait among its bounds, a named type must implement
/// it (xae-t21n-impl-ok-p) and a constructor type needs a parameterized impl of it over its constructor (whose own
/// element constraints are checked where an instance is built). Raises the compiler's error for the first that fails.
[[nodiscard]] bool xae_t21n_ent_trs(auto trs, auto bt, auto cx) {
  if (!al_is_pair(trs)) {
    return true;
  } else {
    const auto tn = xae_t21n_tr_name(al_head(trs));
    const auto bs = al_at_c<1>(al_at_c<6>(cx));
    return (al_truthy([&]() -> AlVal {
        if (al_equal(tn, "")) {
          return true;
        } else if (al_is_sym(bt) && (!al_is_null(bt)) && al_has(bs, al_str(bt))) {
          return al_or(
            xae_eff_member_p(tn, al_get(bs, al_str(bt))),
            [&]() -> AlVal {
              return xae_raise(al_cat("Type error: type parameter ", al_str(bt), " lacks required trait constraint ", tn));
            }
          );
        } else if (al_is_sym(bt) && (!al_is_null(bt))) {
          return (xae_t21n_impl_ok_p(tn, bt, cx, int64_t{0}) || xae_t21n_no_impl(bt, tn));
        } else if (al_is_pair(bt) && al_is_sym(al_head(bt)) && (!al_is_null(al_head(bt)))) {
          return (al_has(al_at_c<3>(cx), al_cat(tn, "|", al_str(al_head(bt)))) || xae_t21n_no_impl(bt, tn));
        } else {
          return true;
        }
      }()) &&
      xae_t21n_ent_trs(al_tail(trs), bt, cx));
  }
}

/// xae-t21n-ent-trs at a constrained generic's binding `bt` when it mentions a type variable of the template; a closed
/// binding is checked when the call runs.
[[nodiscard]] bool xae_t21n_ent_open(auto trs, auto bt, auto cx) {
  return ((!(xae_t21n_open_p(bt, al_at_c<1>(al_at_c<6>(cx))))) || xae_t21n_ent_trs(trs, bt, cx));
}

/// Checks a `pack-dyn` for trait `tn` at receiver `d` over the template's own type variables, as the compiler's
/// `xa-trmp-chk-entailed` does: the constraint `(tn d)` must be entailed (xae-t21n-entailed-p).
[[nodiscard]] bool xae_t21n_chk_entailed(std::string tn, auto d, auto cx) {
  return (xae_t21n_entailed_p(tn, d, cx, int64_t{0}) ||
    al_truthy(xae_raise(al_cat("Type error: constraint (", tn, " ", al_string_downcase(xae_format_sexp(xae_t21n_disp_ty(d))), ") is not entailed in ", al_at_c<0>(al_at_c<6>(cx))))));
}

/// Entailment of constraint `(tn ty)` inside the template being rewritten, as the compiler's `xa-trmp-entailed-p`
/// decides it: an in-scope `:where` fact or a type variable's bounds, a closed type through its impls
/// (xae-t21n-impl-ok-p), or an open constructor type through the parameterized impl of its constructor whose element
/// constraints are entailed in turn (at most 16 levels deep, the compiler's depth cap).
[[nodiscard]] bool xae_t21n_entailed_p(std::string tn, auto ty, auto cx, int64_t d) {
  const auto bs = al_at_c<1>(al_at_c<6>(cx));
  if (d > int64_t{16}) {
    return false;
  } else if (al_truthy(xae_eff_member_p(xae_t21n_fact_key(tn, ty), al_at_c<2>(al_at_c<6>(cx))))) {
    return true;
  } else if (al_is_sym(ty) && (!al_is_null(ty)) && al_has(bs, al_str(ty))) {
    return al_truthy(xae_eff_member_p(tn, al_get(bs, al_str(ty))));
  } else if (!(xae_t21n_open_p(ty, bs))) {
    return xae_t21n_impl_ok_p(tn, ty, cx, int64_t{0});
  } else if (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    al_truthy(xae_proper_list_p(ty))) {
    const auto bi = al_get(al_at_c<3>(cx), al_cat(tn, "|", al_str(al_head(ty))));
    return ((!al_is_null(bi)) &&
      al_truthy([&]() -> AlVal {
        const auto [ok, bm] = xae_t21n_tg_bind(bi, ty, cx);
        return al_and(
          ok,
          [&]() -> AlVal {
            return xae_t21n_cs_walk(
              al_at_c<4>(bi),
              bm,
              [=](auto trs, auto bt) -> AlVal {
                return xae_t21n_ent_all_p(trs, bt, cx, al_fx_add(d, int64_t{1}));
              }
            );
          }
        );
      }()));
  } else {
    return false;
  }
}

/// xae-t21n-entailed-p of every trait of `trs` at type `bt` (effects skipped).
[[nodiscard]] bool xae_t21n_ent_all_p(auto trs, auto bt, auto cx, int64_t d) {
  return ((!al_is_pair(trs)) ||
    al_truthy([&]() -> AlVal {
      const auto tn = xae_t21n_tr_name(al_head(trs));
      return al_and(
        (al_equal(tn, "") || xae_t21n_entailed_p(tn, bt, cx, d)),
        [&]() -> AlVal {
          return xae_t21n_ent_all_p(al_tail(trs), bt, cx, d);
        }
      );
    }()));
}

/// Rejects a `pack-dyn` (dyn spec `sp`) whose receiver `d` mentions a type variable of the enclosing unconstrained
/// generic with the compiler's diagnostic (`xa-trdyn-bad-recv-p`), unless it may pack through the one generic instance
/// of blanket impls (`xa-trdyn-erasable-p`): a constructor application whose constructor has, for the trait and every
/// supertrait, a parameterized impl that constrains no element, and a spec with no associated-type binding.
[[nodiscard]] bool xae_t21n_chk_open_pack(auto sp, auto d, auto cx) {
  if ((!(xae_t21n_open_p(d, al_at_c<5>(cx)))) ||
    (al_is_null(al_at_c<2>(sp)) &&
      al_is_pair(d) &&
      xae_t21n_free_impls_p(
        al_cons(al_at_c<0>(sp), xae_t21n_all_sups(al_at_c<0>(sp), cx)),
        al_str(al_head(d)),
        cx
      ))) {
    return true;
  } else {
    return al_truthy(xae_raise(al_cat("Type error: pack-dyn needs a statically known receiver type for trait ", al_at_c<0>(sp), "; annotate the operand")));
  }
}

/// True when each trait of `trs` has a parameterized impl over constructor `hn` that constrains no element.
[[nodiscard]] bool xae_t21n_free_impls_p(auto trs, std::string hn, auto cx) {
  return ((!al_is_pair(trs)) ||
    al_truthy([&]() -> AlVal {
      const auto bi = al_get(al_at_c<3>(cx), al_cat(al_head(trs), "|", hn));
      return ((!al_is_null(bi)) &&
        xae_t21n_cs_free_p(al_at_c<4>(bi)) &&
        xae_t21n_free_impls_p(al_tail(trs), hn, cx));
    }()));
}

/// True when a parameterized impl's raw constraint list `cs` names no trait or effect: bare type parameters (or `(tp)`)
/// and no `:where` constraint.
[[nodiscard]] bool xae_t21n_cs_free_p(auto cs) {
  if (!al_is_pair(cs)) {
    return true;
  } else if (al_is_sym(al_head(cs)) &&
    (!al_is_null(al_head(cs))) &&
    al_equal(al_string_downcase(al_str(al_head(cs))), ":where")) {
    return (!al_is_pair(al_tail(cs)));
  } else if (al_is_sym(al_head(cs)) || (al_is_pair(al_head(cs)) && al_is_null(al_tail(al_head(cs))))) {
    return xae_t21n_cs_free_p(al_tail(cs));
  } else {
    return false;
  }
}

/// True when normalized type `ty` mentions a name of set `tvs` (a type variable of the enclosing unconstrained generic).
[[nodiscard]] bool xae_t21n_open_p(auto ty, auto tvs) {
  if (al_is_sym(ty) && (!al_is_null(ty))) {
    return al_has(tvs, al_str(ty));
  } else if (al_is_pair(ty)) {
    return (xae_t21n_open_p(al_head(ty), tvs) || xae_t21n_open_p(al_tail(ty), tvs));
  } else {
    return false;
  }
}

/// Bound types of type parameters `tps` (in order) from binding map `b`, or nil when one is unbound.
[[nodiscard]] AlVal xae_t21n_binds_list(auto tps, auto b, auto acc) {
  if (!al_is_pair(tps)) {
    return al_reverse(acc);
  } else if (al_has(b, al_head(tps))) {
    return xae_t21n_binds_list(
      al_tail(tps),
      b,
      al_cons(xae_t21n_norm(al_get(b, al_head(tps))), acc)
    );
  } else {
    return nullptr;
  }
}

/// Template of method `m` of parameterized impl `bi` of trait `tnm`: the impl's own clause, else the trait's default
/// with the trait's type variable bound to the impl target (the clause the impl inherits), or nil.
[[nodiscard]] AlVal xae_t21n_bdef(auto bi, std::string tnm, std::string m, auto cx) {
  const auto own = xae_t21n_item_def(al_at_c<2>(bi), m);
  if (!al_is_null(own)) {
    return own;
  } else {
    const auto tr = al_get(al_at_c<1>(al_at_c<0>(cx)), tnm);
    const auto d = al_if(al_is_null(tr), [&]() { return nullptr; }, [&]() { return xae_t21n_item_def(al_at_c<4>(tr), m); });
    if (al_is_null(d) || (!al_is_pair(al_tail(al_tail(d))))) {
      return nullptr;
    } else {
      const auto tp = al_string_downcase(al_str(al_head(al_at_c<1>(tr))));
      const auto tg = al_head(al_at_c<1>(bi));
      const auto after = al_tail(al_tail(al_tail(d)));
      return al_cons(al_head(d), al_cons(al_head(al_tail(d)), al_cons(xae_subst_param_types(al_nth(int64_t{2}, d), tp, tg, nullptr), al_if((al_truthy(xae_return_arrow_p(after)) && al_is_pair(al_tail(after))), [&]() { return al_cons(al_head(after), al_cons(xae_subst_tparam(al_head(al_tail(after)), tp, tg), al_tail(al_tail(after)))); }, [&]() { return after; }))));
    }
  }
}

/// The `(def m ...)` method item of an impl named `m` (by base name), or nil.
[[nodiscard]] AlVal xae_t21n_item_def(auto items, std::string m) {
  if (!al_is_pair(items)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto it = al_head(items);
    return al_and(
      al_is_pair(it),
      [&]() -> AlVal {
        return al_and(
          xae_impl_def_head_p(al_head(it)),
          [&]() -> AlVal {
            return (al_is_pair(al_tail(it)) &&
              al_is_sym(al_head(al_tail(it))) &&
              (!al_is_null(al_head(al_tail(it)))) &&
              al_equal(xae_base_name(al_string_downcase(al_str(al_head(al_tail(it))))), xae_base_name(m)));
          }
        );
      }
    );
  }())) {
    return al_head(items);
  } else {
    return xae_t21n_item_def(al_tail(items), m);
  }
}

/// Rewrites a call of constrained generic `h`: a type-parameter binding that mentions a newtype selects a
/// specialization whose body resolves trait calls at those types, as the compiler's monomorphizer does.
[[nodiscard]] AlVal xae_t21n_gcall(std::string h, auto e, auto args, auto env, auto cx) {
  const auto sargs = xae_t21n_exs(args, env, cx, nullptr);
  const auto g = xae_t21n_gspec(h, xae_t21n_tys(args, env, cx, nullptr), cx);
  return al_cons(al_if(al_is_null(g), [&]() { return al_head(e); }, [&]() { return g; }), sargs);
}

/// Specialization callee of constrained generic `h` at argument types `atys`, when the type-parameter binding they
/// give mentions an erased head (nil otherwise, or when the argument count differs from the signature). The binding is
/// matched argument by argument (xae-t21n-gmatch: an unknown or mismatched argument binds nothing but leaves the others,
/// and an `any` argument binds `any`, as the compiler infers it). When it, or the argument types alone, mention an
/// erased head (`(? str)` or `(Id str)` at a parameter `(? b)` or `(Id b)`, which cannot show the `str` it binds at run
/// time), every bound parameter is checked against the generic's constraints (xae-t21n-gen-cs-chk), as the compiler
/// checks the instantiation; inside a template, a binding over the template's own type variables must be entailed by
/// their bounds (xae-t21n-ent-open), as in the compiler's check copy. Only a complete binding that mentions an erased
/// head specializes (its header keeps the constraints of the parameters still dispatched at run time,
/// xae-t21n-ghdr-tps); otherwise the template's run-time dispatch sees the elements.
[[nodiscard]] AlVal xae_t21n_gspec(std::string h, auto atys, auto cx) {
  const auto sig = al_get(al_at_c<2>(cx), h);
  const auto tps = al_at_c<1>(sig);
  const auto ptys = al_at_c<2>(sig);
  if (!(xae_proper_list_len_loop(atys, int64_t{0}) == xae_proper_list_len_loop(ptys, int64_t{0}))) {
    return nullptr;
  } else {
    const auto [ok, b] = xae_t21n_gmatch(
      ptys,
      atys,
      xae_tparam_set(tps, AlMap{}),
      al_at_c<0>(al_at_c<0>(cx)),
      true,
      AlMap{}
    );
    const auto bl = al_if(al_truthy(ok), [&]() { return xae_t21n_binds_list(tps, b, nullptr); }, [&]() { return nullptr; });
    const auto bc = xae_t21n_fill_unbound(tps, b);
    [[maybe_unused]] const auto _ab = [&]() -> AlVal {
      if (!al_is_null(al_at_c<6>(cx))) {
        return xae_t21n_gcs_walk(
          al_at_c<6>(sig),
          al_at_c<4>(sig),
          bc,
          [=](auto trs, auto bt) -> AlVal {
            return xae_t21n_ent_open(trs, bt, cx);
          }
        );
      } else {
        return true;
      }
    }();
    if (xae_t21n_ment_p(bl, al_at_c<1>(cx)) || xae_t21n_ment_p(atys, al_at_c<1>(cx))) {
      (void)(xae_t21n_gen_cs_chk(al_at_c<6>(sig), al_at_c<4>(sig), bc, cx));
      if (xae_t21n_ment_p(bl, al_at_c<1>(cx))) {
        return al_sym(xae_t21n_spec_name("g", h, bl));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Binding `b` with each type parameter of `tps` it leaves unbound mapped to the unknown type `__xae_b_unbound`, which
/// every check skips: a `:where` constraint substituted with it keeps no bare parameter name, which could otherwise
/// read as a type variable of the caller.
[[nodiscard]] AlVal xae_t21n_fill_unbound(auto tps, auto b) {
  if (!al_is_pair(tps)) {
    return b;
  } else if (al_has(b, al_head(tps))) {
    return xae_t21n_fill_unbound(al_tail(tps), b);
  } else {
    return xae_t21n_fill_unbound(al_tail(tps), al_put(b, al_head(tps), al_sym("__xae_b_unbound")));
  }
}

/// Binding of a constrained generic's type parameters `tpset` from its parameter types `ps` and argument types `as`,
/// matched pair by pair (xae-t21n-gmatch-1) so one unknown (nil) or mismatched argument binds nothing and drops no other
/// argument's binding. Returns `(values ok binding)`, `ok` when every pair matched.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21n_gmatch(auto ps, auto as, auto tpset, auto smap, bool ok, auto b) {
  if (!al_is_pair(ps)) {
    return std::make_tuple(ok, b);
  } else {
    const auto [ok1, b1] = xae_t21n_gmatch_1(al_head(ps), al_head(as), tpset, smap, b);
    return xae_t21n_gmatch(
      al_tail(ps),
      al_tail(as),
      tpset,
      smap,
      (ok && al_truthy(ok1)),
      al_if(al_truthy(ok1), [&]() { return b1; }, [&]() { return b; })
    );
  }
}

/// xae-t15-match-ty of parameter type `p` at argument type `a`, except where `any` meets a type parameter, which
/// binds as the compiler's inference does (the first argument type reaching it wins): an unbound one met at a type
/// mentioning `any` (`any`, `(? any)`, or `any` inside `(Id any)` or `(pair (Id i64) any)`) binds that type, and a bound
/// one keeps its binding at a later type consistent with it when either mentions `any` (xae-t21n-gcons-p; the pattern
/// matcher would compare them as plain types, or leave `any` unbound and skip its constraints). Any other parameter type
/// is matched with such bindings substituted and `(? any)` read as `any`, so `(? c)` at `c := any` accepts an `i64`.
/// A failed pair keeps `b`.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t21n_gmatch_1(auto p, auto a, auto tpset, auto smap, auto b) {
  const auto pn = xae_t21n_norm(xae_t21n_unalias(p, smap, int64_t{0}));
  if (!(xae_t21n_any_p(a) || xae_t21n_anyb_p(pn, b))) {
    return xae_t15_match_ty(p, a, tpset, smap, b);
  } else if (al_is_sym(pn) && (!al_is_null(pn)) && al_has(tpset, al_str(pn))) {
    if (al_has(b, al_str(pn))) {
      return std::make_tuple(xae_t21n_gcons_p(al_get(b, al_str(pn)), a, smap), b);
    } else {
      return std::make_tuple(true, al_put(b, al_str(pn), a));
    }
  } else if (al_is_pair(pn) &&
    al_is_pair(a) &&
    al_truthy(xae_proper_list_p(pn)) &&
    al_truthy(xae_proper_list_p(a)) &&
    al_is_sym(al_head(pn)) &&
    (!al_is_null(al_head(pn))) &&
    al_eq(al_head(pn), al_head(a)) &&
    (al_len(pn) == al_len(a)) &&
    (!(al_has(tpset, al_str(al_head(pn))))) &&
    al_is_null(xae_t15_lookup_assoc(al_str(al_head(pn)), smap)) &&
    (!al_truthy(xae_t15_record_form_p(pn)))) {
    const auto [ok1, b1] = xae_t21n_gmatch(al_tail(pn), al_tail(a), tpset, smap, true, b);
    return std::make_tuple(ok1, al_if(al_truthy(ok1), [&]() { return b1; }, [&]() { return b; }));
  } else {
    const auto ps = xae_t21n_unopt(xae_t21n_anysub(pn, b));
    return xae_t15_match_ty(
      al_if(al_equal(ps, pn), [&]() { return p; }, [&]() { return ps; }),
      a,
      tpset,
      smap,
      b
    );
  }
}

/// True when normalized type `ty` mentions a type parameter that binding `b` binds to a type mentioning `any`.
[[nodiscard]] bool xae_t21n_anyb_p(auto ty, auto b) {
  if (al_is_sym(ty) && (!al_is_null(ty))) {
    return xae_t21n_any_p(al_map_get_or(b, al_str(ty), nullptr));
  } else if (al_is_pair(ty)) {
    return (xae_t21n_anyb_p(al_head(ty), b) || xae_t21n_anyb_p(al_tail(ty), b));
  } else {
    return false;
  }
}

/// Normalized type `ty` with each type parameter that binding `b` binds to a type mentioning `any` replaced by it.
[[nodiscard]] AlVal xae_t21n_anysub(auto ty, auto b) {
  if (al_is_sym(ty) &&
    (!al_is_null(ty)) &&
    xae_t21n_any_p(al_map_get_or(b, al_str(ty), nullptr))) {
    return al_get(b, al_str(ty));
  } else if (al_is_pair(ty)) {
    return al_cons(xae_t21n_anysub(al_head(ty), b), xae_t21n_anysub(al_tail(ty), b));
  } else {
    return ty;
  }
}

/// Gradual consistency of argument type `a` with binding `bt`, as compiled code's argument check reads them: `any` and
/// `(? any)` (a nullable `any`) match any type at any depth, so `(f u (? any) 2)` and `(f u 2 (? any))` both run.
[[nodiscard]] bool xae_t21n_gcons_p(auto bt, auto a, auto smap) {
  const auto [ok, _b] = xae_t15_match_ty(xae_t21n_unopt(bt), xae_t21n_unopt(a), AlMap{}, smap, AlMap{});
  return al_truthy(ok);
}

/// Normalized type `ty` with every `(? any)` inside it read as `any`.
[[nodiscard]] AlVal xae_t21n_unopt(auto ty) {
  if (!(al_is_pair(ty) && al_truthy(xae_proper_list_p(ty)))) {
    return ty;
  } else if (al_is_sym(al_head(ty)) &&
    al_equal(al_str(al_head(ty)), "?") &&
    (al_len(ty) == int64_t{2}) &&
    al_eq(xae_t21n_unopt(al_head(al_tail(ty))), al_sym("any"))) {
    return al_sym("any");
  } else {
    return xae_t21n_unopt_list(ty, nullptr);
  }
}

/// Maps `xae-t21n-unopt` over a list of types.
[[nodiscard]] AlVal xae_t21n_unopt_list(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t21n_unopt_list(al_tail(xs), al_cons(xae_t21n_unopt(al_head(xs)), acc));
  }
}

/// True when normalized type `ty` mentions the type `any`.
[[nodiscard]] bool xae_t21n_any_p(auto ty) {
  if (al_is_sym(ty) && (!al_is_null(ty))) {
    return al_eq(ty, al_sym("any"));
  } else if (al_is_pair(ty)) {
    return (xae_t21n_any_p(al_head(ty)) || xae_t21n_any_p(al_tail(ty)));
  } else {
    return false;
  }
}

/// Checks a constrained generic's constraints at binding `b` as the compiler's `xa-tr-chk-impls` does, raising the
/// compiler's diagnostic for the first type without an impl (xae-t21n-impl-ok-p, through xae-t21n-gcs-walk).
[[nodiscard]] bool xae_t21n_gen_cs_chk(auto cns, auto wcons, auto b, auto cx) {
  return xae_t21n_gcs_walk(
    cns,
    wcons,
    b,
    [=](auto trs, auto bt) -> AlVal {
      return xae_t21n_trs_ok_p(trs, bt, cx, int64_t{0}, true);
    }
  );
}

/// Walks a constrained generic's constraints at binding `b` (type-parameter name to normalized type), calling `chk` with
/// each trait list and the type it constrains: each `(tp trait ...)` entry of `cns` (inline and unary `:where`
/// constraints, lowercase), then each `:where` trait constraint on one type in `wcons` with the binding substituted.
/// True when every call is.
[[nodiscard]] bool xae_t21n_gcs_walk(auto cns, auto wcons, auto b, auto chk) {
  if (al_is_pair(cns)) {
    return (((!al_is_pair(al_head(cns))) ||
        al_truthy(chk(al_tail(al_head(cns)), al_map_get_or(b, al_str(al_head(al_head(cns))), nullptr)))) &&
      xae_t21n_gcs_walk(al_tail(cns), wcons, b, chk));
  } else if (!al_is_pair(wcons)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto w = al_head(wcons);
    return (al_is_vec(w) &&
      al_eq(al_at_c<0>(w), al_sym("trait")) &&
      al_is_pair(xae_t18b_strip_eff_args(al_at_c<2>(w))) &&
      al_is_null(al_tail(xae_t18b_strip_eff_args(al_at_c<2>(w)))));
  }())) {
    return (al_truthy(chk(al_list(al_at_c<1>(al_head(wcons))), xae_t21n_norm(xae_t15_subst_many(al_head(xae_t18b_strip_eff_args(al_at_c<2>(al_head(wcons)))), b)))) &&
      xae_t21n_gcs_walk(nullptr, al_tail(wcons), b, chk));
  } else {
    return xae_t21n_gcs_walk(nullptr, al_tail(wcons), b, chk);
  }
}

/// Rewrites `(pack-dyn spec expr)`: an operand whose parameterized impl binds an erased head (`(Box UserId)`,
/// `(list UserId)`) or has one as its constructor (`(Id i64)`, `(? i64)`) gets the marker list `(key-marker spec ...)` of
/// the specializations its vtable methods call (xae-t21n-pack-specs), as the compiler's monomorphized vtable does;
/// any other newtype or erased-constructor operand with its own impl gets the unforgeable impl-key marker, so its vtable
/// is built from that impl instead of the base type's. An operand type that mentions an erased head is checked first as
/// the compiler checks the pack (xae-t21n-chk-open-pack, then xae-t21n-chk-pack), so a marker always names a statically
/// verified instantiation, and one inside a template must be entailed there (xae-t21n-chk-entailed).
[[nodiscard]] AlVal xae_t21n_pack(auto e, auto args, auto env, auto cx) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_null(al_tail(al_tail(args))))) {
    return al_cons(al_head(e), xae_t21n_exs(args, env, cx, nullptr));
  } else {
    const auto sx = xae_t21n_ex(al_head(al_tail(args)), env, cx);
    const auto sp = xae_t18b_try_parse_dyn_spec(al_head(args));
    const auto d = al_if(al_is_null(sp), [&]() { return nullptr; }, [&]() { return xae_t21n_ty(al_head(al_tail(args)), env, cx); });
    [[maybe_unused]] const auto _ab = (((!al_is_null(sp)) && xae_t21n_abs_ment_p(d, cx)) ? xae_t21n_chk_entailed(al_at_c<0>(sp), d, cx) : true);
    [[maybe_unused]] const auto _ck = al_if(((!al_is_null(sp)) && xae_t21n_chk_p(d, al_at_c<0>(sp), cx)), [&]() { return (xae_t21n_chk_open_pack(sp, d, cx) && xae_t21n_chk_pack(al_at_c<0>(sp), d, cx)); }, [&]() { return true; });
    const auto k = al_if(al_is_null(sp), [&]() { return ""; }, [&]() { return xae_t21n_pack_key(al_at_c<0>(sp), d, cx); });
    const auto ss = al_if(((!al_is_null(sp)) && al_is_pair(d)), [&]() { return xae_t21n_pack_specs(al_at_c<0>(sp), d, cx); }, [&]() { return nullptr; });
    if (al_is_pair(ss)) {
      return al_list(
        al_head(e),
        al_head(args),
        sx,
        al_cons(al_sym(al_cat(xae_t21n_key_pfx(), al_str(al_head(d)))), ss)
      );
    } else if (!(al_equal(k, ""))) {
      return al_list(al_head(e), al_head(args), sx, al_sym(al_cat(xae_t21n_key_pfx(), k)));
    } else {
      return al_list(al_head(e), al_head(args), sx);
    }
  }
}

/// Impl key a `pack-dyn` of static type `d` must use for trait `tnm`, or "" to keep run-time resolution.
[[nodiscard]] std::string xae_t21n_pack_key(std::string tnm, auto d, auto cx) {
  if (al_is_sym(d) &&
    (!al_is_null(d)) &&
    al_has(al_at_c<1>(cx), al_str(d)) &&
    xae_t21n_conc_impl_p(
      tnm,
      al_str(d),
      al_map_get_or(al_at_c<2>(al_at_c<0>(cx)), tnm, nullptr)
    )) {
    return al_str(d);
  } else if (al_is_pair(d) &&
    al_is_sym(al_head(d)) &&
    (!al_is_null(al_head(d))) &&
    al_has(al_at_c<1>(cx), al_str(al_head(d))) &&
    al_has(al_at_c<3>(cx), al_cat(tnm, "|", al_str(al_head(d)))) &&
    (!(xae_t21n_ment_p(al_tail(d), al_at_c<1>(cx))))) {
    return al_str(al_head(d));
  } else {
    return "";
  }
}

/// Specializations the vtable of a `pack-dyn` at static type `d` = `(ctor arg ...)` calls: for trait `tnm` and each of
/// its supertraits with a parameterized impl `trait|ctor` whose type binding at `d` mentions an erased head (or whose
/// constructor is one), one per method with a template (xae-t21n-bdef). Nil when there is none, so the operand keeps
/// its impl-key marker or run-time resolution.
[[nodiscard]] AlVal xae_t21n_pack_specs(std::string tnm, auto d, auto cx) {
  if (!(al_is_sym(al_head(d)) && (!al_is_null(al_head(d))))) {
    return nullptr;
  } else {
    return xae_t21n_pack_tr_specs(al_list(tnm), d, cx, AlMap{}, nullptr);
  }
}

/// Walks the trait names `trs` (supertraits appended, `vis` the traits seen) collecting method specializations at `d`.
/// A trait's binding `bl` (xae-t21n-tg-bind, so a parameter at an `any` argument binds `any` as for a direct call)
/// emits them only when closed, mentioning no type variable of the enclosing unconstrained generic (slot 5) and none of
/// the enclosing template (slot 6) outside an erased head, or when its impl constrains no element:
/// `xae-t18b-build-thunks` skips the run-time element check of a specialized slot, so every one must name a statically
/// verified instantiation (xae-t21n-pack-cs-ok-p). A template's `(pack-dyn W x)` for an `x` of type `(? b)` therefore
/// keeps the impl-key marker, whose run-time check sees the element `b` stands for; an erased `(? (Id b))` element
/// cannot be seen and is resolved statically (entailed by the template's bounds, xae-t21n-chk-entailed). A binding that
/// mixes both, `((Id a) b)` for an `x` of type `(pair (Id a) b)`, specializes (the erased element must dispatch at
/// `(Id a)`) and adds a check marker naming the impl parameters bound to such bare template variables
/// (xae-t21n-bare-tps), whose elements the specialized slots still check at run time (xae-t21n-pack-slot-chk).
[[nodiscard]] AlVal xae_t21n_pack_tr_specs(auto trs, auto d, auto cx, auto vis, auto acc) {
  if (!al_is_pair(trs)) {
    return al_reverse(acc);
  } else if (al_has(vis, al_head(trs))) {
    return xae_t21n_pack_tr_specs(al_tail(trs), d, cx, vis, acc);
  } else {
    const auto tn = al_head(trs);
    const auto tr = al_get(al_at_c<1>(al_at_c<0>(cx)), tn);
    const auto hn = al_str(al_head(d));
    const auto bi = al_get(al_at_c<3>(cx), al_cat(tn, "|", hn));
    const auto bl = [&]() -> AlVal {
      if (al_is_null(bi)) {
        return nullptr;
      } else {
        const auto [ok, b] = xae_t21n_tg_bind(bi, d, cx);
        if (al_truthy(ok)) {
          return xae_t21n_binds_list(al_at_c<0>(bi), b, nullptr);
        } else {
          return nullptr;
        }
      }
    }();
    return xae_t21n_pack_tr_specs(
      al_append(al_if(al_is_null(tr), [&]() { return nullptr; }, [&]() { return xae_t21n_sup_names(al_at_c<3>(tr), nullptr); }), al_tail(trs)),
      d,
      cx,
      al_put(vis, tn, true),
      [&]() -> AlVal {
        if ((!al_is_null(tr)) &&
          (!al_is_null(bl)) &&
          (xae_t21n_ment_p(bl, al_at_c<1>(cx)) || al_has(al_at_c<1>(cx), hn)) &&
          ((!(xae_t21n_open_p(bl, al_at_c<5>(cx)) ||
              (xae_t21n_abs_ment_p(bl, cx) && (!(xae_t21n_ment_p(bl, al_at_c<1>(cx))))))) ||
            xae_t21n_cs_free_p(al_at_c<4>(bi))) &&
          xae_t21n_pack_cs_ok_p(al_at_c<4>(bi), xae_t21n_zip(al_at_c<0>(bi), bl, AlMap{}), cx)) {
          const auto ms = xae_t21n_pack_m_specs(al_at_c<2>(tr), bi, tn, hn, bl, cx, acc);
          const auto cps = al_if(xae_t21n_cs_free_p(al_at_c<4>(bi)), [&]() { return nullptr; }, [&]() { return xae_t21n_bare_tps(al_at_c<0>(bi), bl, cx, nullptr); });
          if (al_eq(ms, acc) || (!al_is_pair(cps))) {
            return ms;
          } else {
            return al_cons(al_sym(xae_t21n_spec_name("c", al_cat(tn, " ", hn), cps)), ms);
          }
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Names of the impl parameters `tps` whose binding in `bl` mentions a type variable of the enclosing template (slot 6)
/// and no erased head, so a run-time element check sees exactly the value it stands for.
[[nodiscard]] AlVal xae_t21n_bare_tps(auto tps, auto bl, auto cx, auto acc) {
  if (!(al_is_pair(tps) && al_is_pair(bl))) {
    return al_reverse(acc);
  } else {
    return xae_t21n_bare_tps(
      al_tail(tps),
      al_tail(bl),
      cx,
      al_if((xae_t21n_abs_ment_p(al_head(bl), cx) && (!(xae_t21n_ment_p(al_head(bl), al_at_c<1>(cx))))), [&]() { return al_cons(al_string_downcase(al_str(al_head(tps))), acc); }, [&]() { return acc; })
    );
  }
}

/// Prefix of the check markers among a `pack-dyn` operand's specializations (kind "c", never generated as a definition).
[[nodiscard]] std::string xae_t21n_chk_pfx() {
  return al_cat(xae_t21n_spec_pfx(), "c:");
}

/// Run-time element check of a specialized `pack-dyn` vtable slot (called by `xae-t18b-build-thunks`): when `specs`
/// holds the check marker of trait `otr`'s parameterized impl under key `key` (xae-t21n-pack-tr-specs), the impl's
/// element constraints at the parameters it names are checked at value `v` as xae-trait-par-chk checks them, every other
/// position (an erased element, verified statically) being skipped. True when there is no such marker.
[[nodiscard]] bool xae_t21n_pack_slot_chk(auto specs, std::string otr, std::string key, auto v, auto smap) {
  if (!al_is_pair(specs)) {
    return true;
  } else if (!(al_truthy(xae_str_pfx_p(al_str(al_head(specs)), xae_t21n_chk_pfx())))) {
    return xae_t21n_pack_slot_chk(al_tail(specs), otr, key, v, smap);
  } else {
    const auto pr = xae_t21n_spec_parse(al_str(al_head(specs)));
    const auto par = al_get(smap, xae_impl_par_key(otr, key));
    if (!(al_equal(al_at_c<1>(pr), al_cat(otr, " ", key)))) {
      return xae_t21n_pack_slot_chk(al_tail(specs), otr, key, v, smap);
    } else if (al_is_null(par)) {
      return true;
    } else {
      return xae_t21n_par_chk_at(
        al_at_c<0>(par),
        v,
        al_at_c<1>(par),
        xae_t21n_trs_only(al_at_c<1>(par), al_at_c<2>(par), al_at_c<2>(pr), nullptr),
        otr,
        key,
        smap
      );
    }
  }
}

/// The per-position trait lists `trss` of a parameterized impl's element constraints with every position not named in
/// `ps` emptied (no check there).
[[nodiscard]] AlVal xae_t21n_trs_only(auto names, auto trss, auto ps, auto acc) {
  if (!(al_is_pair(names) && al_is_pair(trss))) {
    return al_reverse(acc);
  } else {
    return xae_t21n_trs_only(
      al_tail(names),
      al_tail(trss),
      ps,
      al_cons(al_if(xae_t21n_str_mem_p(al_head(names), ps), [&]() { return al_head(trss); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// True when string `s` is an element of the list of strings `xs`.
[[nodiscard]] bool xae_t21n_str_mem_p(std::string s, auto xs) {
  return (al_is_pair(xs) && (al_equal(s, al_head(xs)) || xae_t21n_str_mem_p(s, al_tail(xs))));
}

/// xae-trait-par-chk's descriptor walk of value `v` for an impl of constructor kind `kind` at positions `names` with
/// trait lists `trss`, without its supertrait pass (each supertrait's slot is checked on its own).
[[nodiscard]] bool xae_t21n_par_chk_at(std::string kind, auto v, auto names, auto trss, std::string tr, std::string key, auto smap) {
  if (al_equal(kind, "list")) {
    return al_truthy(xae_trait_desc_chk(v, al_cons(al_sym("list"), int64_t{0}), names, trss, tr, key, smap));
  } else if (al_equal(kind, "vec") || al_equal(kind, "pvec")) {
    return al_truthy(xae_trait_desc_chk(v, al_cons(al_sym("vec"), int64_t{0}), names, trss, tr, key, smap));
  } else if (al_equal(kind, "?")) {
    return al_truthy(xae_trait_desc_chk(v, al_cons(al_sym("opt"), int64_t{0}), names, trss, tr, key, smap));
  } else if (al_equal(kind, "pair")) {
    return al_truthy(xae_trait_desc_chk(
      v,
      al_cons(al_sym("pair"), al_cons(int64_t{0}, int64_t{1})),
      names,
      trss,
      tr,
      key,
      smap
    ));
  } else {
    return al_truthy(xae_trait_user_par_chk(v, key, names, trss, tr, smap));
  }
}

/// True when every constraint of a parameterized impl's raw constraint list `cs` holds at binding `bm`: the inline
/// `(tp Trait ...)` entries and the `:where` constraints, each bound type checked to any depth (newtype or not,
/// structured ones through their own parameterized impls, xae-t21n-cs-ok-p); a failing one raises the compiler's
/// diagnostic (as the compiler rejects the instantiation).
[[nodiscard]] bool xae_t21n_pack_cs_ok_p(auto cs, auto bm, auto cx) {
  return xae_t21n_cs_ok_p(cs, bm, cx, int64_t{0}, true);
}

/// Lowercase trait names of raw `(Super a)` supertrait entries.
[[nodiscard]] AlVal xae_t21n_sup_names(auto es, auto acc) {
  if (!al_is_pair(es)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(es)) &&
    al_is_sym(al_head(al_head(es))) &&
    (!al_is_null(al_head(al_head(es))))) {
    return xae_t21n_sup_names(
      al_tail(es),
      al_cons(al_string_downcase(al_str(al_head(al_head(es)))), acc)
    );
  } else {
    return xae_t21n_sup_names(al_tail(es), acc);
  }
}

/// Specialization symbols, at binding `bl`, of the methods `ms` (T15 `#(name ptys ret)` descriptors) of trait `tn`
/// that parameterized impl `bi` over constructor `hn` defines or inherits.
[[nodiscard]] AlVal xae_t21n_pack_m_specs(auto ms, auto bi, std::string tn, std::string hn, auto bl, auto cx, auto acc) {
  if (!al_is_pair(ms)) {
    return acc;
  } else {
    return xae_t21n_pack_m_specs(
      al_tail(ms),
      bi,
      tn,
      hn,
      bl,
      cx,
      al_if(al_is_null(xae_t21n_bdef(bi, tn, al_at_c<0>(al_head(ms)), cx)), [&]() { return acc; }, [&]() { return al_cons(al_sym(xae_t21n_spec_name("b", al_cat(tn, " ", hn, " ", al_at_c<0>(al_head(ms))), bl)), acc); })
    );
  }
}

/// Unforgeable local `xae-t21n-step-ty` binds the value a `->>` pipeline threads into a step.
[[nodiscard]] std::string xae_t21n_thr_name() {
  return "__xae_b_t21n_thr";
}

/// Rewrites the steps of a `->>` pipeline whose prior value has static type `ct`: a trait-method step receiving it
/// resolves like a direct call, a constrained-generic step instantiated at a newtype becomes its specialization
/// (xae-t21n-gspec), and the step's result type (a trait method's declared result, else xae-t21n-step-ty) feeds the
/// next step.
[[nodiscard]] AlVal xae_t21n_steps(auto steps, auto ct, auto env, auto cx, auto acc) {
  if (!al_is_pair(steps)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(steps);
    const auto hd = [&]() -> AlVal {
      if (al_is_sym(s) && (!al_is_null(s))) {
        return s;
      } else if (al_is_pair(s) &&
        al_truthy(xae_proper_list_p(s)) &&
        al_is_sym(al_head(s)) &&
        (!al_is_null(al_head(s)))) {
        return al_head(s);
      } else {
        return nullptr;
      }
    }();
    const auto h = al_if(al_is_null(hd), [&]() { return ""; }, [&]() { return al_string_downcase(al_str(hd)); });
    const auto sargs0 = al_if(al_is_pair(s), [&]() { return al_tail(s); }, [&]() { return nullptr; });
    const auto sargs = al_if(al_is_pair(s), [&]() { return xae_t21n_exs(sargs0, env, cx, nullptr); }, [&]() { return nullptr; });
    const auto glob = ((!(al_equal(h, ""))) && (!(al_has(env, h))));
    const auto tc = al_if((al_truthy(glob) && xae_t21n_sp_method_p(h, cx)), [&]() { return xae_t21n_step_call(h, sargs0, ct, env, cx); }, [&]() { return nullptr; });
    const auto gs = al_if((al_truthy(glob) && al_is_null(tc) && al_has(al_at_c<2>(cx), h)), [&]() { return xae_t21n_gspec(h, al_append(xae_t21n_tys(sargs0, env, cx, nullptr), al_list(ct)), cx); }, [&]() { return nullptr; });
    const auto callee = al_if(al_is_null(tc), [&]() { return gs; }, [&]() { return al_head(tc); });
    return xae_t21n_steps(
      al_tail(steps),
      al_if(al_is_null(tc), [&]() { return xae_t21n_step_ty(s, ct, env, cx); }, [&]() { return al_tail(tc); }),
      env,
      cx,
      al_cons([&]() -> AlVal {
        if (!al_is_null(callee)) {
          if (al_is_pair(s)) {
            return al_cons(callee, sargs);
          } else {
            return callee;
          }
        } else if (al_is_pair(s)) {
          if (al_is_null(hd)) {
            return xae_t21n_exs(s, env, cx, nullptr);
          } else {
            return al_cons(hd, sargs);
          }
        } else {
          return s;
        }
      }(), acc)
    );
  }
}

/// Static type of the `->>` step `s` (a function symbol or a call form) applied to a threaded value of type `ct`: the
/// step call with that value appended as its last operand, typed with the value bound to an unforgeable local.
[[nodiscard]] AlVal xae_t21n_step_ty(auto s, auto ct, auto env, auto cx) {
  const auto v = al_sym(xae_t21n_thr_name());
  const auto env2 = al_put(env, xae_t21n_thr_name(), ct);
  if (al_is_sym(s) && (!al_is_null(s))) {
    return xae_t21n_ty(al_list(s, v), env2, cx);
  } else if (al_is_pair(s) &&
    al_truthy(xae_proper_list_p(s)) &&
    al_is_sym(al_head(s)) &&
    (!al_is_null(al_head(s)))) {
    return xae_t21n_ty(al_append(s, al_list(v)), env2, cx);
  } else {
    return nullptr;
  }
}

/// Resolution of one trait-method `->>` step `(m a ...)` threaded with a value of type `ct`: `(callee-or-nil . result-type)`.
[[nodiscard]] AlVal xae_t21n_step_call(std::string h, auto sargs0, auto ct, auto env, auto cx) {
  const auto t15 = al_at_c<0>(cx);
  const auto msig = al_get(al_at_c<3>(t15), h);
  const auto tnm = al_at_c<0>(msig);
  const auto tp = al_string_downcase(al_str(al_head(al_at_c<1>(al_get(al_at_c<1>(t15), tnm)))));
  const auto ptys = al_at_c<2>(msig);
  const auto k = xae_proper_list_len_loop(sargs0, int64_t{0});
  const auto si = xae_t21n_self_idx(ptys, tp, int64_t{0});
  if ((si < int64_t{0}) ||
    (!(al_fx_add(k, int64_t{1}) == xae_proper_list_len_loop(ptys, int64_t{0})))) {
    return al_cons(nullptr, nullptr);
  } else {
    const auto d = al_if((si == k), [&]() { return ct; }, [&]() { return xae_t21n_ty(al_nth(si, sargs0), env, cx); });
    return al_cons(xae_t21n_disp(tnm, al_at_c<1>(msig), d, cx), al_if((al_is_null(d) || al_is_null(al_at_c<3>(msig))), [&]() { return nullptr; }, [&]() { return xae_t21n_norm(xae_t15_subst_many(al_at_c<3>(msig), al_put(AlMap{}, tp, d))); }));
  }
}

/// Unforgeable name of the specialization of template `id` at type binding `bl` (kind "g": constrained generic `id`;
/// kind "b": the method `"<trait> <ctor> <method>"` of a parameterized impl). The template name is length-prefixed
/// and the binding printed last, so `xae-t21n-spec-parse` recovers all three.
[[nodiscard]] std::string xae_t21n_spec_name(std::string kind, std::string id, auto bl) {
  return al_cat(xae_t21n_spec_pfx(), kind, ":", al_str(al_len(id)), ":", id, ":", xae_format_sexp(bl));
}

/// Parses a specialization name into `#(kind id binding)`.
[[nodiscard]] AlVal xae_t21n_spec_parse(std::string s) {
  const auto p = al_len(xae_t21n_spec_pfx());
  const auto c = al_string_find(s, ":", al_fx_add(p, int64_t{2}));
  const auto n = al_int(al_sub(s, al_fx_add(p, int64_t{2}), c));
  const auto b = al_fx_add(al_fx_add(c, int64_t{1}), n);
  return std::vector<AlVal>{
    al_sub(s, p, al_fx_add(p, int64_t{1})),
    al_sub(s, al_fx_add(c, int64_t{1}), b),
    al_head(al_parse_lisp(al_sub(s, al_fx_add(b, int64_t{1}), al_len(s)))),
  };
}

/// Collects into set `acc` every specialization name referenced in the work list `stk` of form trees (check markers,
/// xae-t21n-chk-pfx, name no definition).
[[nodiscard]] AlVal xae_t21n_scan(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(x)) {
      return xae_t21n_scan(al_cons(al_head(x), al_cons(al_tail(x), rem)), acc);
    } else if (al_is_sym(x) &&
      (!al_is_null(x)) &&
      al_truthy(xae_str_pfx_p(al_str(x), xae_t21n_spec_pfx())) &&
      (!(al_truthy(xae_str_pfx_p(al_str(x), xae_t21n_chk_pfx()))))) {
      return xae_t21n_scan(rem, al_put(acc, al_str(x), true));
    } else {
      return xae_t21n_scan(rem, acc);
    }
  }
}

/// Names of `ks` not yet in `done`.
[[nodiscard]] AlVal xae_t21n_new_keys(auto ks, auto done, auto acc) {
  if (!al_is_pair(ks)) {
    return al_reverse(acc);
  } else if (al_has(done, al_head(ks))) {
    return xae_t21n_new_keys(al_tail(ks), done, acc);
  } else {
    return xae_t21n_new_keys(al_tail(ks), done, al_cons(al_head(ks), acc));
  }
}

/// Generates, round by round, every specialization reachable from the names in set `todo`; a chain deeper than the
/// compiler's monomorphization cap (16) fails with its diagnostic.
[[nodiscard]] AlVal xae_t21n_specs(auto todo, int64_t d, auto cx, auto done, auto acc) {
  const auto ks = xae_t21n_new_keys(al_map_keys(todo), done, nullptr);
  if (!al_is_pair(ks)) {
    return al_reverse(acc);
  } else if (d > int64_t{16}) {
    return xae_raise(al_cat("Type error: trait specialization depth exceeded while instantiating ", al_at_c<1>(xae_t21n_spec_parse(al_head(ks)))));
  } else {
    const auto defs = xae_t21n_gen_all(ks, cx, nullptr);
    return xae_t21n_specs(
      xae_t21n_scan(defs, AlMap{}),
      al_fx_add(d, int64_t{1}),
      cx,
      xae_t21n_name_set(ks, done),
      al_append(al_reverse(defs), acc)
    );
  }
}

/// Generates the specialization definitions named by `ks`.
[[nodiscard]] AlVal xae_t21n_gen_all(auto ks, auto cx, auto acc) {
  if (!al_is_pair(ks)) {
    return al_reverse(acc);
  } else {
    return xae_t21n_gen_all(al_tail(ks), cx, al_cons(xae_t21n_gen(al_head(ks), cx), acc));
  }
}

/// Binding map of type-parameter names `tps` to the types of `bl`.
[[nodiscard]] AlVal xae_t21n_zip(auto tps, auto bl, auto acc) {
  if ((!al_is_pair(tps)) || (!al_is_pair(bl))) {
    return acc;
  } else {
    return xae_t21n_zip(
      al_tail(tps),
      al_tail(bl),
      al_put(acc, al_string_downcase(al_str(al_head(tps))), al_head(bl))
    );
  }
}

/// Header parameters of a `"g"` specialization at binding `bm`: the generic's type and effect parameters `xs`, each
/// inline constraint `(tp Trait ...)` kept for a parameter bound to a type that mentions no erased head (its calls
/// still dispatch at run time, so the entry check and the definition audit need it) and dropped for one bound at an
/// erased head (the specialization resolves its trait calls statically); `:where` and what follows are dropped.
[[nodiscard]] AlVal xae_t21n_ghdr_tps(auto xs, auto bm, auto cx, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    al_equal(al_string_downcase(al_str(al_head(xs))), ":where")) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))) {
    return xae_t21n_ghdr_tps(al_tail(xs), bm, cx, al_cons(al_head(xs), acc));
  } else if (al_is_pair(al_head(xs)) &&
    al_is_sym(al_head(al_head(xs))) &&
    (!al_is_null(al_head(al_head(xs))))) {
    return xae_t21n_ghdr_tps(
      al_tail(xs),
      bm,
      cx,
      al_cons([&]() -> AlVal {
        if (xae_t21n_ment_p(
          al_map_get_or(bm, al_string_downcase(al_str(al_head(al_head(xs)))), nullptr),
          al_at_c<1>(cx)
        )) {
          return al_head(al_head(xs));
        } else {
          return al_head(xs);
        }
      }(), acc)
    );
  } else {
    return xae_t21n_ghdr_tps(al_tail(xs), bm, cx, acc);
  }
}

/// Splits `"<trait> <ctor> <method>"` at its spaces.
[[nodiscard]] AlVal xae_t21n_split3(std::string s) {
  const auto i = al_string_find(s, " ", int64_t{0});
  const auto j = al_string_find(s, " ", al_fx_add(i, int64_t{1}));
  return al_list(
    al_sub(s, int64_t{0}, i),
    al_sub(s, al_fx_add(i, int64_t{1}), j),
    al_sub(s, al_fx_add(j, int64_t{1}), al_len(s))
  );
}

/// Builds one specialization `(def (name tp ...) params ... body)` whose body is rewritten at its type binding (renamed
/// apart from the template's own type parameters, xae-t21n-uncap).
[[nodiscard]] AlVal xae_t21n_gen(std::string name, auto cx) {
  const auto pr = xae_t21n_spec_parse(name);
  const auto bl = al_at_c<2>(pr);
  if (al_equal(al_at_c<0>(pr), "g")) {
    const auto sig = al_get(al_at_c<2>(cx), al_at_c<1>(pr));
    const auto f = al_at_c<5>(sig);
    return xae_t21n_spec_def(
      al_sym(name),
      xae_t21n_ghdr_tps(
        al_tail(al_head(al_tail(f))),
        xae_t21n_zip(al_at_c<1>(sig), bl, AlMap{}),
        cx,
        nullptr
      ),
      f,
      std::vector<AlVal>{
        al_at_c<0>(cx),
        al_at_c<1>(cx),
        al_at_c<2>(cx),
        al_at_c<3>(cx),
        xae_t21n_zip(
          al_at_c<1>(sig),
          xae_t21n_uncap(bl, xae_t21n_low_set(al_at_c<1>(sig), AlMap{})),
          AlMap{}
        ),
        AlMap{},
        nullptr,
      }
    );
  } else {
    const auto ps = xae_t21n_split3(al_at_c<1>(pr));
    const auto bi = al_get(al_at_c<3>(cx), al_cat(al_head(ps), "|", al_head(al_tail(ps))));
    return xae_t21n_spec_def(
      al_sym(name),
      xae_t21n_syms(al_at_c<0>(bi), nullptr),
      xae_t21n_bdef(bi, al_head(ps), al_nth(int64_t{2}, ps), cx),
      std::vector<AlVal>{
        al_at_c<0>(cx),
        al_at_c<1>(cx),
        al_at_c<2>(cx),
        al_at_c<3>(cx),
        xae_t21n_zip(
          al_at_c<0>(bi),
          xae_t21n_uncap(bl, xae_t21n_low_set(al_at_c<0>(bi), AlMap{})),
          AlMap{}
        ),
        AlMap{},
        nullptr,
      }
    );
  }
}

/// Type binding `ty` with every symbol in set `ks` (the specialized template's own type parameters) renamed apart as
/// `__xae_b_tv:<name>`. Such a symbol is a type variable of the template whose body asked for the specialization (the
/// binding is open over it), and the body's environment holds its types already substituted (xae-t21n-decl-ty) while
/// xae-t21n-ty substitutes again: `a` bound to `(? a)` would grow `(? (? a))` without end. The renamed variable stays
/// an unknown type, left to run-time dispatch as before.
[[nodiscard]] AlVal xae_t21n_uncap(auto ty, auto ks) {
  if (al_is_sym(ty) && (!al_is_null(ty)) && al_has(ks, al_string_downcase(al_str(ty)))) {
    return al_sym(al_cat("__xae_b_tv:", al_string_downcase(al_str(ty))));
  } else if (al_is_pair(ty)) {
    return al_cons(xae_t21n_uncap(al_head(ty), ks), xae_t21n_uncap(al_tail(ty), ks));
  } else {
    return ty;
  }
}

/// Set of the lowercase names of `xs` (symbols or strings).
[[nodiscard]] AlVal xae_t21n_low_set(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else {
    return xae_t21n_low_set(
      al_tail(xs),
      al_put(acc, al_string_downcase(al_str(al_head(xs))), true)
    );
  }
}

/// Symbols of a list of names.
[[nodiscard]] AlVal xae_t21n_syms(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t21n_syms(al_tail(xs), al_cons(al_sym(al_head(xs)), acc));
  }
}

/// Renames template definition `f` to `nm` (generic over `tps`) after rewriting its body under `cx`.
[[nodiscard]] AlVal xae_t21n_spec_def(auto nm, auto tps, auto f, auto cx) {
  const auto g = xae_t21n_def(f, cx);
  return al_cons(al_sym("def"), al_cons(al_if(al_is_pair(tps), [&]() { return al_cons(nm, tps); }, [&]() { return nm; }), al_tail(al_tail(g))));
}

/// Pre-stamps, for each top-level concrete impl of a single-parameter trait at a newtype, the body of every default
/// method the impl inherits, keyed `trait|type|method` (the runtime builds that default with this body).
[[nodiscard]] AlVal xae_t21n_dflts(auto forms, auto cx, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = xae_unwrap_mod_top(al_head(forms));
    const auto args = al_if(al_is_pair(f), [&]() { return al_tail(f); }, [&]() { return nullptr; });
    const auto hdr = [&]() -> AlVal {
      if (al_equal(xae_top_head(f), "impl") &&
        al_is_pair(args) &&
        (!al_truthy(xae_t15_impl_par_form_p(args)))) {
        return al_head(args);
      } else {
        return nullptr;
      }
    }();
    const auto tnm = al_if((al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))), [&]() { return al_string_downcase(al_str(al_head(hdr))); }, [&]() { return ""; });
    const auto tg = al_if((al_is_pair(hdr) && al_is_pair(al_tail(hdr)) && al_is_null(al_tail(al_tail(hdr)))), [&]() { return al_head(al_tail(hdr)); }, [&]() { return nullptr; });
    const auto tr = al_if(al_equal(tnm, ""), [&]() { return nullptr; }, [&]() { return al_get(al_at_c<1>(al_at_c<0>(cx)), tnm); });
    return xae_t21n_dflts(
      al_tail(forms),
      cx,
      [&]() -> AlVal {
        if ((!al_is_null(tr)) &&
          al_is_sym(tg) &&
          (!al_is_null(tg)) &&
          al_has(al_at_c<1>(cx), al_string_downcase(al_str(tg))) &&
          al_is_pair(al_at_c<1>(tr)) &&
          al_is_null(al_tail(al_at_c<1>(tr)))) {
          return xae_t21n_dflt_ms(
            al_at_c<4>(tr),
            tnm,
            al_string_downcase(al_str(al_head(al_at_c<1>(tr)))),
            xae_t21n_norm(tg),
            al_tail(args),
            cx,
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Pre-stamps the inherited defaults among `ds` (raw trait default forms) of one newtype impl with items `items`.
[[nodiscard]] AlVal xae_t21n_dflt_ms(auto ds, std::string tnm, std::string tp, auto tg, auto items, auto cx, auto acc) {
  if (!al_is_pair(ds)) {
    return acc;
  } else {
    const auto d = al_head(ds);
    const auto m = [&]() -> AlVal {
      if (al_is_pair(al_tail(d)) &&
        al_is_sym(al_head(al_tail(d))) &&
        (!al_is_null(al_head(al_tail(d))))) {
        return al_string_downcase(al_str(al_head(al_tail(d))));
      } else {
        return "";
      }
    }();
    return xae_t21n_dflt_ms(
      al_tail(ds),
      tnm,
      tp,
      tg,
      items,
      cx,
      [&]() -> AlVal {
        if (al_equal(m, "") ||
          (!(al_is_null(xae_t21n_item_def(items, m)))) ||
          (!al_is_pair(al_tail(al_tail(d))))) {
          return acc;
        } else {
          const auto cx2 = std::vector<AlVal>{
            al_at_c<0>(cx),
            al_at_c<1>(cx),
            al_at_c<2>(cx),
            al_at_c<3>(cx),
            al_put(AlMap{}, tp, tg),
            AlMap{},
            nullptr,
          };
          const auto after = al_tail(al_tail(al_tail(d)));
          const auto tail = al_if((al_is_pair(after) && al_is_pair(al_tail(after))), [&]() { return al_tail(al_tail(after)); }, [&]() { return nullptr; });
          const auto rest = al_if((al_is_pair(tail) && al_truthy(xae_trait_cap_form_p(al_head(tail)))), [&]() { return al_tail(tail); }, [&]() { return tail; });
          const auto [_ctrs, body] = xae_trait_split_ctrs(rest, nullptr);
          return al_put(acc, al_cat(tnm, "|", al_str(tg), "|", m), xae_t21n_exs(
            body,
            xae_t21n_param_env(al_nth(int64_t{2}, d), AlMap{}, cx2),
            cx2,
            nullptr
          ));
        }
      }()
    );
  }
}

/// Default method clause an impl inherits: `xae-trait-default-form`, with the body pre-stamped by T21A.6 when the impl
/// target is a newtype, so trait calls inside the inherited body resolve at the newtype as compiled code does.
[[nodiscard]] AlVal xae_t21n_default_form(auto rec, std::string tp, auto tysym, std::string tname, std::string ty, auto smap) {
  const auto sb = al_map_get_or(al_map_get_or(smap, al_sym("__t21n_dflt"), AlMap{}), al_cat(tname, "|", ty, "|", al_at_c<0>(rec)), nullptr);
  if (al_is_null(sb)) {
    return xae_trait_default_form(rec, tp, tysym);
  } else {
    return al_append(al_list(
      al_sym("def"),
      al_sym(al_at_c<0>(rec)),
      xae_subst_param_types(al_at_c<1>(rec), tp, tysym, nullptr),
      al_sym("->"),
      xae_subst_tparam(al_at_c<2>(rec), tp, tysym)
    ), al_append(al_at_c<0>(al_at_c<7>(rec)), sb));
  }
}

/// Impl key carried by a `pack-dyn` operand list's unforgeable third marker (a key-marker symbol, or the marker list
/// `(key-marker spec ...)` of xae-t21n-pack), or "" when it has none.
[[nodiscard]] std::string xae_t21n_pack_okey(auto args) {
  if (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_is_null(al_tail(al_tail(al_tail(args))))) {
    const auto m = al_head(al_tail(al_tail(args)));
    if (xae_t21n_key_sym_p(m)) {
      const auto s = al_str(m);
      return al_sub(s, al_len(xae_t21n_key_pfx()), al_len(s));
    } else if (al_is_pair(m) && xae_t21n_key_sym_p(al_head(m)) && xae_t21n_spec_syms_p(al_tail(m))) {
      const auto s = al_str(al_head(m));
      return al_sub(s, al_len(xae_t21n_key_pfx()), al_len(s));
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/// True for an unforgeable `pack-dyn` impl-key marker symbol.
[[nodiscard]] bool xae_t21n_key_sym_p(auto x) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    al_truthy(xae_str_pfx_p(al_str(x), xae_t21n_key_pfx())));
}

/// True when `xs` is a non-empty proper list of unforgeable specialization symbols.
[[nodiscard]] bool xae_t21n_spec_syms_p(auto xs) {
  if (al_is_null(xs)) {
    return false;
  } else if (!al_is_pair(xs)) {
    return false;
  } else if (!(al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    al_truthy(xae_str_pfx_p(al_str(al_head(xs)), xae_t21n_spec_pfx())))) {
    return false;
  } else if (al_is_null(al_tail(xs))) {
    return true;
  } else {
    return xae_t21n_spec_syms_p(al_tail(xs));
  }
}

/// Specialization symbols of a `pack-dyn` operand list's marker list (xae-t21n-pack), or nil for any other operand list.
[[nodiscard]] AlVal xae_t21n_pack_ospecs(auto args) {
  if (al_equal(xae_t21n_pack_okey(args), "")) {
    return nullptr;
  } else {
    const auto m = al_head(al_tail(al_tail(args)));
    if (al_is_pair(m)) {
      return al_tail(m);
    } else {
      return nullptr;
    }
  }
}

/// The specialization among `specs` of method `mnm` of trait `otr`'s parameterized impl under impl key `key` (the
/// method a vtable slot calls), or nil.
[[nodiscard]] AlVal xae_t21n_pack_slot_fn(auto specs, std::string otr, std::string key, std::string mnm) {
  if (!al_is_pair(specs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto pr = xae_t21n_spec_parse(al_str(al_head(specs)));
    return (al_equal(al_at_c<0>(pr), "b") && al_equal(al_at_c<1>(pr), al_cat(otr, " ", key, " ", mnm)));
  }())) {
    return al_head(specs);
  } else {
    return xae_t21n_pack_slot_fn(al_tail(specs), otr, key, mnm);
  }
}

