// [Alien pure view (cpp) | 47 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_sym(const T& x) {
  if constexpr (requires { x.is_sym(); }) return x.is_sym();
  else if constexpr (requires { x.name; requires std::is_same_v<std::decay_t<decltype(x.name)>, std::string>; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_sym(*x);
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

[[nodiscard]] AlVal xan_t21a_erase_nt_types(auto xs, auto ntmap, auto acc);
[[nodiscard]] XanRespair xan_t21a_desugar_scope(auto forms, auto aliases);
[[nodiscard]] bool xan_t21a_bool_base_p(auto rb);
[[nodiscard]] std::unordered_map<std::string, bool> xan_t21a_nominal_loop(auto forms, auto aliases, std::string pfx, auto acc);
[[nodiscard]] bool xan_t21a_scalar_base_p(auto b);

/// True when `f` is a raw `(newtype ...)` or `(macros/newtype ...)` declaration (or `<alias>/newtype`).
// local
[[nodiscard]] bool xan_t21a_raw_head_p(auto f, auto aliases) {
  return (al_is_pair(f) &&
    al_truthy(xan_proper_list_p(f)) &&
    al_is_sym(al_head(f)) &&
    (!al_is_null(al_head(f))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(f)));
      return (al_equal(h, "newtype") ||
        al_equal(h, "macros/newtype") ||
        ((!al_is_null(aliases)) && al_has(aliases, h)));
    }()));
}

/// True when `f` is a compiler `--macroexpand` carrier `(struct hdr (field (__xa_ntbase base)))`
/// or post-refinement-desugar carrier `(struct hdr (field (__xa_ntbase base) pred ...))`.
// local
[[nodiscard]] bool xan_t21a_carrier_p(auto f) {
  return (al_is_pair(f) &&
    al_truthy(xan_proper_list_p(f)) &&
    (xan_proper_list_len(f) == int64_t{3}) &&
    al_is_sym(al_head(f)) &&
    (al_eq(al_head(f), al_sym("struct")) || al_eq(al_head(f), al_sym("defstruct"))) &&
    al_truthy([&]() -> AlVal {
      const auto fld = al_nth(int64_t{2}, f);
      return al_and(
        al_is_pair(fld),
        [&]() -> AlVal {
          return al_and(
            xan_proper_list_p(fld),
            [&]() -> AlVal {
              return al_and(
                (xan_proper_list_len(fld) >= int64_t{2}),
                [&]() -> AlVal {
                  return al_and(
                    al_is_sym(al_head(fld)),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_is_null(al_head(fld))),
                        [&]() -> AlVal {
                          return [&]() -> AlVal {
                            const auto bt = al_head(al_tail(fld));
                            return al_and(
                              al_is_pair(bt),
                              [&]() -> AlVal {
                                return al_and(
                                  xan_proper_list_p(bt),
                                  [&]() -> AlVal {
                                    return ((xan_proper_list_len(bt) == int64_t{2}) &&
                                      al_is_sym(al_head(bt)) &&
                                      al_equal(al_string_downcase(al_str(al_head(bt))), "__xa_ntbase"));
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
              );
            }
          );
        }
      );
    }()));
}

/// Collects `"<alias>/newtype"` keys from `(import macros :as <alias>)` forms in the current scope.
// local
[[nodiscard]] AlVal xan_t21a_macro_aliases(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    return xan_t21a_macro_aliases(
      al_tail(forms),
      [&]() -> AlVal {
        if (al_is_pair(f) &&
          al_truthy(xan_proper_list_p(f)) &&
          (xan_proper_list_len(f) >= int64_t{4}) &&
          al_is_sym(al_head(f)) &&
          al_equal(al_string_downcase(al_str(al_head(f))), "import") &&
          al_is_sym(al_nth(int64_t{1}, f)) &&
          al_equal(al_string_downcase(al_str(al_nth(int64_t{1}, f))), "macros") &&
          al_is_sym(al_nth(int64_t{2}, f)) &&
          al_equal(al_string_downcase(al_str(al_nth(int64_t{2}, f))), ":as") &&
          al_is_sym(al_nth(int64_t{3}, f)) &&
          (!(al_is_null(al_nth(int64_t{3}, f))))) {
          return al_put(acc, al_cat(al_string_downcase(al_str(al_nth(int64_t{3}, f))), "/newtype"), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Fast-path check: true when `forms` (top-level or directly inside any `(module ...)`) contains a newtype or carrier.
[[nodiscard]] bool xan_t21a_present_p(auto forms, auto aliases) {
  if (!al_is_pair(forms)) {
    return false;
  } else if (xan_t21a_raw_head_p(al_head(forms), aliases) || xan_t21a_carrier_p(al_head(forms))) {
    return true;
  } else if (al_is_pair(al_head(forms)) &&
    al_truthy(xan_proper_list_p(al_head(forms))) &&
    al_eq(al_head(al_head(forms)), al_sym("module")) &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_truthy([&]() -> AlVal {
      const auto mb = al_tail(al_tail(al_head(forms)));
      return xan_t21a_present_p(mb, xan_t21a_macro_aliases(mb, aliases));
    }())) {
    return true;
  } else {
    return xan_t21a_present_p(al_tail(forms), aliases);
  }
}

/// Reserved type names that a newtype declaration cannot shadow (matching Section 2.2 / lib/macros.aln).
// local
[[nodiscard]] bool xan_t21a_reserved_type_p(std::string s) {
  return (al_truthy(xan_builtin_type_name_p(s)) ||
    al_equal(s, "or") ||
    al_equal(s, "?") ||
    al_equal(s, "tuple") ||
    al_equal(s, "fn") ||
    al_equal(s, "function") ||
    al_equal(s, "record") ||
    al_equal(s, "!record") ||
    al_equal(s, "values") ||
    al_equal(s, "dyn") ||
    al_equal(s, "t") ||
    al_equal(s, "nil") ||
    al_equal(s, "_") ||
    al_equal(s, "newtype"));
}

/// True for a valid newtype name symbol (plain identifier, not reserved, not keyword or `!`/`&`-prefixed).
// local
[[nodiscard]] bool xan_t21a_valid_type_name_p(auto s) {
  return (al_is_sym(s) &&
    (!al_is_null(s)) &&
    (!(al_eq(s, true))) &&
    al_truthy([&]() -> AlVal {
      const auto low = al_string_downcase(al_str(s));
      return ((al_len(low) > int64_t{0}) &&
        (!(al_at_c<0>(low) == int64_t{58})) &&
        (!(al_at_c<0>(low) == int64_t{33})) &&
        (!(al_at_c<0>(low) == int64_t{38})) &&
        (!xan_t21a_reserved_type_p(low)));
    }()));
}

/// True for a valid newtype parameter: plain type variable `a` or effect variable `!e` (not a capability or FBIP base).
// local
[[nodiscard]] bool xan_t21a_valid_tparam_p(auto p) {
  return (al_is_sym(p) &&
    (!al_is_null(p)) &&
    (!(al_eq(p, true))) &&
    al_truthy([&]() -> AlVal {
      const auto low = al_string_downcase(al_str(p));
      if (al_len(low) == int64_t{0}) {
        return nullptr;
      } else if (al_at_c<0>(low) == int64_t{33}) {
        const auto rest = al_sub(low, int64_t{1}, al_len(low));
        return ((al_len(rest) > int64_t{0}) &&
          (!(al_equal(rest, "pure"))) &&
          (!(al_equal(rest, "unique"))) &&
          (!al_truthy(xan_bang_base_p(rest))) &&
          (!(al_equal(rest, "strbuf"))) &&
          (!(al_truthy(al_member(rest, sexp("io", "fs", "fs-ro", "fs-rw", "net", "exec", "actors", "jit", "try", "dyn", "ffi"))))));
      } else {
        return ((!(al_at_c<0>(low) == int64_t{58})) &&
          (!(al_at_c<0>(low) == int64_t{38})) &&
          (!xan_t21a_reserved_type_p(low)));
      }
    }()));
}

/// Validates a non-empty list of newtype type parameters with no duplicates.
// local
[[nodiscard]] XanRespair xan_t21a_chk_tparams(auto tps, auto seen) {
  if (al_is_null(tps)) {
    return al_cons(true, true);
  } else if (!al_is_pair(tps)) {
    return al_cons(nullptr, "newtype: invalid type header");
  } else if (!xan_t21a_valid_tparam_p(al_head(tps))) {
    return al_cons(nullptr, al_cat("newtype: invalid type parameter ", al_str(al_head(tps))));
  } else if (al_has(seen, al_string_downcase(al_str(al_head(tps))))) {
    return al_cons(nullptr, al_cat("newtype: duplicate type parameter ", al_str(al_head(tps))));
  } else {
    return xan_t21a_chk_tparams(
      al_tail(tps),
      al_put(seen, al_string_downcase(al_str(al_head(tps))), true)
    );
  }
}

/// Validates a newtype header `Name` or `(Name tparam ...)`, returning `(cons t (cons name tparams))`.
// local
[[nodiscard]] XanRespair xan_t21a_chk_hdr(auto hdr) {
  if (al_is_sym(hdr)) {
    if (xan_t21a_valid_type_name_p(hdr)) {
      return al_cons(true, al_cons(hdr, nullptr));
    } else {
      return al_cons(nullptr, al_cat("newtype: invalid type name ", al_str(hdr)));
    }
  } else if (al_is_pair(hdr) && al_truthy(xan_proper_list_p(hdr))) {
    if (!xan_t21a_valid_type_name_p(al_head(hdr))) {
      return al_cons(nullptr, al_cat("newtype: invalid type name ", al_str(al_head(hdr))));
    } else if (al_is_null(al_tail(hdr))) {
      return al_cons(nullptr, al_cat("newtype: generic type header expects at least 1 type parameter ", al_str(hdr)));
    } else {
      return xan_let_ok(
        (_ok(xan_t21a_chk_tparams(al_tail(hdr), AlMap{})))(),
        al_cons(true, al_cons(al_head(hdr), al_tail(hdr)))
      );
    }
  } else {
    return al_cons(nullptr, al_cat("newtype: invalid type header ", al_str(hdr)));
  }
}

/// True for a valid `!`-prefixed atomic base type (e.g. `!vec`, `!map`, `!strbuf`, `!i64-vec`).
// local
[[nodiscard]] bool xan_t21a_valid_bang_sym_p(std::string low) {
  return ((al_len(low) > int64_t{1}) &&
    (al_at_c<0>(low) == int64_t{33}) &&
    al_truthy([&]() -> AlVal {
      const auto rest = al_sub(low, int64_t{1}, al_len(low));
      return al_or(
        xan_bang_base_p(rest),
        [&]() -> AlVal {
          return (al_equal(rest, "strbuf") || al_equal(rest, "record"));
        }
      );
    }()));
}

/// Validates the surface base type expression of a newtype declaration.
// local
[[nodiscard]] XanRespair xan_t21a_chk_base(auto base) {
  if (al_is_sym(base) && (!al_is_null(base)) && (!(al_eq(base, true)))) {
    const auto low = al_string_downcase(al_str(base));
    if ((al_at_c<0>(low) == int64_t{33}) && (!xan_t21a_valid_bang_sym_p(low))) {
      return al_cons(nullptr, al_cat("newtype: invalid base type ", al_str(base)));
    } else {
      return al_cons(true, base);
    }
  } else if (al_is_pair(base) && al_truthy(xan_proper_list_p(base)) && (!al_is_null(al_head(base)))) {
    return al_cons(true, base);
  } else {
    return al_cons(nullptr, al_cat("newtype: invalid base type ", al_str(base)));
  }
}

/// Validates the optional field name of a newtype declaration (rejecting `p`, `_`, keywords, booleans).
// local
[[nodiscard]] XanRespair xan_t21a_chk_field(auto fld) {
  if (al_is_sym(fld) &&
    (!al_is_null(fld)) &&
    (!(al_eq(fld, true))) &&
    al_truthy([&]() -> AlVal {
      const auto low = al_string_downcase(al_str(fld));
      return ((al_len(low) > int64_t{0}) &&
        (!(al_equal(low, "p"))) &&
        (!(al_equal(low, "_"))) &&
        (!(al_at_c<0>(low) == int64_t{58})) &&
        (!(al_at_c<0>(low) == int64_t{33})) &&
        (!(al_at_c<0>(low) == int64_t{38})));
    }())) {
    return al_cons(true, fld);
  } else {
    return al_cons(nullptr, al_cat("newtype: invalid field name ", al_str(fld)));
  }
}

/// Rejects any newtype header type parameter used as a vector length index in `base` (Section 2.1, message 17).
// local
[[nodiscard]] XanRespair xan_t21a_chk_no_len_param(auto stk, auto tp_set) {
  if (al_is_null(stk)) {
    return al_cons(true, true);
  } else if (al_is_pair(al_head(stk))) {
    const auto e = al_head(stk);
    if (al_truthy(xan_proper_list_p(e)) && al_is_sym(al_head(e)) && (!al_is_null(al_head(e)))) {
      const auto h = xan_unbang_type_str(al_head(e));
      const auto ln = xan_proper_list_len(e);
      if ((al_equal(h, "vec") || al_equal(h, "vector")) &&
        (ln == int64_t{3}) &&
        al_is_sym(al_nth(int64_t{2}, e)) &&
        al_has(tp_set, al_string_downcase(al_str(al_nth(int64_t{2}, e))))) {
        return al_cons(nullptr, al_cat("newtype: length parameter ", al_str(al_nth(int64_t{2}, e)), " is not supported in a newtype header"));
      } else if (al_truthy(xan_packed_vec_base_p(h)) &&
        (ln == int64_t{2}) &&
        al_is_sym(al_nth(int64_t{1}, e)) &&
        al_has(tp_set, al_string_downcase(al_str(al_nth(int64_t{1}, e))))) {
        return al_cons(nullptr, al_cat("newtype: length parameter ", al_str(al_nth(int64_t{1}, e)), " is not supported in a newtype header"));
      } else {
        return xan_t21a_chk_no_len_param(xan_append_fast(al_tail(e), al_tail(stk)), tp_set);
      }
    } else {
      return xan_t21a_chk_no_len_param(
        al_cons(al_head(e), al_cons(al_tail(e), al_tail(stk))),
        tp_set
      );
    }
  } else {
    return xan_t21a_chk_no_len_param(al_tail(stk), tp_set);
  }
}

/// Builds a lowercase string set from a list of parameter symbols.
// local
[[nodiscard]] AlVal xan_t21a_sym_set(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xan_t21a_sym_set(
      al_tail(xs),
      al_put(acc, al_string_downcase(al_str(al_head(xs))), true)
    );
  }
}

/// Parses either a raw `(newtype hdr base [field])` or carrier `(struct hdr (field (__xa_ntbase base)))`
/// into `(cons t (vec name tparams hdr base field))`, or `(cons nil err)`.
// local
[[nodiscard]] XanRespair xan_t21a_parse_decl(auto f) {
  const auto is_car = xan_t21a_carrier_p(f);
  const auto ln = xan_proper_list_len(f);
  if ((!al_truthy(is_car)) && (!((ln == int64_t{3}) || (ln == int64_t{4})))) {
    return al_cons(nullptr, "newtype: expected (newtype Name BaseType [field-name])");
  } else {
    const auto hdr = al_nth(int64_t{1}, f);
    const auto cfld = al_if(al_truthy(is_car), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return nullptr; });
    const auto base = [&]() -> AlVal {
      if (al_truthy(is_car)) {
        const auto inner = al_head(al_tail(al_head(al_tail(cfld))));
        if (xan_proper_list_len(cfld) == int64_t{2}) {
          return inner;
        } else {
          const auto rr = xan_t12_refine_facts(
            std::vector<AlVal>{al_head(cfld), al_tail(al_tail(cfld))},
            al_sym("nt-b"),
            al_cat("newtype ", al_str(hdr)),
            nullptr
          );
          return al_cons(inner, al_cons(al_sym("nt-b"), al_if(al_truthy(al_head(rr)), [&]() { return al_tail(rr); }, [&]() { return xan_t12_subst_pred_list(al_tail(al_tail(cfld)), al_head(cfld), al_sym("nt-b"), nullptr); })));
        }
      } else {
        return al_nth(int64_t{2}, f);
      }
    }();
    const auto fld = [&]() -> AlVal {
      if (al_truthy(is_car)) {
        return al_head(cfld);
      } else if (ln == int64_t{4}) {
        return al_nth(int64_t{3}, f);
      } else {
        return al_sym("val");
      }
    }();
    return xan_let_ok(
      hp(xan_t21a_chk_hdr(hdr))(_b(xan_t21a_chk_base(base)), _f(xan_t21a_chk_field(fld)), _l(xan_t21a_chk_no_len_param(al_list(base), xan_t21a_sym_set(al_tail(hp), AlMap{})))),
      al_cons(true, std::vector<AlVal>{al_head(hp), al_tail(hp), hdr, base, fld})
    );
  }
}

/// Extracts the unrefined base type head from `base` (stripping `(Base binder pred ...)` if refined).
// local
[[nodiscard]] AlVal xan_t21a_unrefine(auto base) {
  if (al_truthy(xan_t12_refine_shape_p(base, nullptr))) {
    return al_head(base);
  } else {
    return base;
  }
}

/// True when `base` is an affine `!` container type (`!vec`, `(!vec T)`, `!map`, `!strbuf`, packed `!*-vec`).
// local
[[nodiscard]] bool xan_t21a_direct_affine_p(auto base) {
  const auto u = xan_t21a_unrefine(base);
  if (al_is_sym(u) && (!al_is_null(u))) {
    const auto s = al_string_downcase(al_str(u));
    return ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33}));
  } else if (al_is_pair(u) && al_is_sym(al_head(u)) && (!al_is_null(al_head(u)))) {
    const auto s = al_string_downcase(al_str(al_head(u)));
    return ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33}));
  } else {
    return false;
  }
}

/// Follows a chain of local newtype declarations to find the underlying base type, failing on any cycle.
// local
[[nodiscard]] XanRespair xan_t21a_resolve_base(std::string nm, std::unordered_map<std::string, AlVal> ntmap, std::vector<std::string> vis) {
  if (al_truthy(al_member(nm, vis))) {
    return al_cons(nullptr, al_cat("newtype: cyclic newtype definition ", al_string_join(al_reverse(al_cons(nm, vis)), " -> ")));
  } else {
    const auto d = al_get(ntmap, nm);
    const auto base = xan_t21a_unrefine(al_at_c<3>(d));
    const auto bhead = [&]() -> AlVal {
      if (al_is_sym(base) && (!al_is_null(base))) {
        return al_string_downcase(al_str(base));
      } else if (al_is_pair(base) && al_is_sym(al_head(base)) && (!al_is_null(al_head(base)))) {
        return al_string_downcase(al_str(al_head(base)));
      } else {
        return "";
      }
    }();
    if ((al_len(bhead) > int64_t{0}) && al_has(ntmap, bhead)) {
      return xan_t21a_resolve_base(bhead, ntmap, al_cons(nm, vis));
    } else {
      return al_cons(true, base);
    }
  }
}

/// Validates that no declared newtype in `names` forms a cycle and builds `nm -> resolved-base`.
// local
[[nodiscard]] XanRespair xan_t21a_check_cycles(auto names, auto ntmap, auto acc) {
  if (al_is_null(names)) {
    return al_cons(true, acc);
  } else {
    return xan_let_ok(
      (rb(
        xan_t21a_resolve_base(
          al_head(names),
          al_narrow<std::unordered_map<std::string, AlVal>>(ntmap),
          {}
        )
      ))(),
      xan_t21a_check_cycles(al_tail(names), ntmap, al_put(acc, al_head(names), rb))
    );
  }
}

/// Builds the representation-test expression for `<n>-p` over parameter `vsym` from the erased base type `rb`.
/// Returns `(cons t expr)` or fails closed with `(cons nil err)` for unmodelled bases (never falling back to `t`
/// except when `rb` is literally `any`/`val` or a type parameter in `tp-set`).
// local
[[nodiscard]] XanRespair xan_t21a_pred_expr(auto rb, auto vsym, auto tp_set, auto sdmap, auto amap, int64_t depth) {
  if (depth <= int64_t{0}) {
    return al_cons(nullptr, al_cat("Unmodelled newtype predicate: base type alias chain too deep for ", al_str(rb)));
  } else if (al_truthy(xan_t12_symlit_p(rb))) {
    return al_cons(true, al_list(
      al_sym("and"),
      al_list(al_sym("symbolp"), vsym),
      al_list(al_sym("eq"), vsym, rb)
    ));
  } else if (al_is_sym(rb) && (!al_is_null(rb))) {
    const auto s = al_string_downcase(al_str(rb));
    if (al_has(tp_set, s) || al_equal(s, "any") || al_equal(s, "val")) {
      return al_cons(true, true);
    } else if (al_equal(s, "i64") || al_equal(s, "fixnum")) {
      return al_cons(true, al_list(al_sym("fixnump"), vsym));
    } else if (al_equal(s, "int") || al_equal(s, "integer")) {
      return al_cons(true, al_list(al_sym("numberp"), vsym));
    } else if (al_equal(s, "f64") || al_equal(s, "float")) {
      return al_cons(true, al_list(al_sym("f64p"), vsym));
    } else if (al_equal(s, "num") || al_equal(s, "number")) {
      return al_cons(true, al_list(al_sym("or"), al_list(al_sym("numberp"), vsym), al_list(al_sym("f64p"), vsym)));
    } else if (al_equal(s, "str") || al_equal(s, "string")) {
      return al_cons(true, al_list(al_sym("stringp"), vsym));
    } else if (al_equal(s, "sym") || al_equal(s, "symbol")) {
      return al_cons(true, al_list(al_sym("symbolp"), vsym));
    } else if (al_equal(s, "bool") ||
      al_equal(s, "boolean") ||
      al_equal(s, "null") ||
      al_equal(s, "nil") ||
      al_equal(s, "pvec")) {
      return al_cons(true, true);
    } else if (al_equal(s, "pair")) {
      return al_cons(true, al_list(al_sym("pairp"), vsym));
    } else if (al_equal(s, "list")) {
      return al_cons(true, al_list(al_sym("or"), al_list(al_sym("null"), vsym), al_list(al_sym("pairp"), vsym)));
    } else if (al_equal(s, "vec") || al_equal(s, "vector")) {
      return al_cons(true, al_list(al_sym("vecp"), vsym));
    } else if (al_equal(s, "map")) {
      return al_cons(true, al_list(al_sym("mapp"), vsym));
    } else if (al_equal(s, "fn") || al_equal(s, "function")) {
      return al_cons(true, al_list(al_sym("functionp"), vsym));
    } else if (al_equal(s, "pid")) {
      return al_cons(true, al_list(al_sym("pidp"), vsym));
    } else if (al_equal(s, "slice")) {
      return al_cons(true, al_list(al_sym("slicep"), vsym));
    } else if (al_equal(s, "i64-vec")) {
      return al_cons(true, al_list(al_sym("i64-vecp"), vsym));
    } else if (al_equal(s, "i32-vec")) {
      return al_cons(true, al_list(al_sym("i32-vecp"), vsym));
    } else if (al_equal(s, "u8-vec")) {
      return al_cons(true, al_list(al_sym("u8-vecp"), vsym));
    } else if (al_equal(s, "f32-vec")) {
      return al_cons(true, al_list(al_sym("f32-vecp"), vsym));
    } else if (al_equal(s, "f64-vec")) {
      return al_cons(true, al_list(al_sym("f64-vecp"), vsym));
    } else if (al_has(sdmap, s)) {
      return al_cons(true, al_list(al_sym(al_cat(al_str(al_get(sdmap, s)), "-p")), vsym));
    } else if (al_has(amap, s)) {
      return xan_t21a_pred_expr(
        xan_t21a_unrefine(al_get(amap, s)),
        vsym,
        tp_set,
        sdmap,
        amap,
        al_fx_sub(depth, int64_t{1})
      );
    } else {
      return al_cons(nullptr, al_cat("Unmodelled newtype predicate for base type ", al_str(rb)));
    }
  } else if (al_is_pair(rb) &&
    al_truthy(xan_proper_list_p(rb)) &&
    al_is_sym(al_head(rb)) &&
    (!al_is_null(al_head(rb)))) {
    const auto h = al_string_downcase(al_str(al_head(rb)));
    const auto n = xan_proper_list_len(rb);
    if (al_equal(h, "?") ||
      al_equal(h, "or") ||
      al_equal(h, "record") ||
      al_equal(h, "tuple") ||
      al_equal(h, "pvec")) {
      return al_cons(true, true);
    } else if (al_equal(h, "vec") || al_equal(h, "vector")) {
      if (n == int64_t{3}) {
        return al_cons(true, true);
      } else {
        return al_cons(true, al_list(al_sym("vecp"), vsym));
      }
    } else if (al_equal(h, "list")) {
      return al_cons(true, al_list(al_sym("or"), al_list(al_sym("null"), vsym), al_list(al_sym("pairp"), vsym)));
    } else if (al_equal(h, "pair")) {
      return al_cons(true, al_list(al_sym("pairp"), vsym));
    } else if (al_equal(h, "map")) {
      return al_cons(true, al_list(al_sym("mapp"), vsym));
    } else if (al_equal(h, "fn") || al_equal(h, "function")) {
      return al_cons(true, al_list(al_sym("functionp"), vsym));
    } else if (al_equal(h, "pid")) {
      return al_cons(true, al_list(al_sym("pidp"), vsym));
    } else if (al_equal(h, "i64-vec") ||
      al_equal(h, "i32-vec") ||
      al_equal(h, "u8-vec") ||
      al_equal(h, "f32-vec") ||
      al_equal(h, "f64-vec")) {
      if (n == int64_t{2}) {
        return al_cons(true, true);
      } else {
        return al_cons(true, al_list(al_sym(al_cat(h, "p")), vsym));
      }
    } else if (al_has(sdmap, h)) {
      return al_cons(true, al_list(al_sym(al_cat(al_str(al_get(sdmap, h)), "-p")), vsym));
    } else if (al_has(amap, h)) {
      return xan_t21a_pred_expr(
        xan_t21a_unrefine(al_get(amap, h)),
        vsym,
        tp_set,
        sdmap,
        amap,
        al_fx_sub(depth, int64_t{1})
      );
    } else {
      return al_cons(nullptr, al_cat("Unmodelled newtype predicate for base type ", al_str(rb)));
    }
  } else {
    return al_cons(nullptr, al_cat("Unmodelled newtype predicate for base type ", al_str(rb)));
  }
}

/// Recognizes a declared struct predicate `<S>-p` or ADT predicate `<D>-p`, returning `(cons 'struct S)` / `(cons 'data D)` or nil.
[[nodiscard]] AlVal xan_t21a_nom_pred_target(auto hd, auto smap, auto dmap) {
  if (!(al_is_sym(hd) && (!al_is_null(hd)))) {
    return nullptr;
  } else {
    const auto s = al_string_downcase(al_str(hd));
    const auto n = al_len(s);
    if ((n > int64_t{2}) && al_equal(al_sub(s, al_fx_sub(n, int64_t{2}), n), "-p")) {
      const auto base = al_sym(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{2})));
      if ((!al_is_null(smap)) && al_has(smap, base)) {
        return al_cons(al_sym("struct"), base);
      } else if ((!al_is_null(dmap)) && al_has(dmap, base)) {
        return al_cons(al_sym("data"), base);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Classifies whether one atomic kind `m` matches nominal predicate target `(cons kind-tag name)`: `'yes`, `'no`, or `'maybe`.
// local
[[nodiscard]] AlVal xan_t21a_nom_kind_match(auto target, auto m) {
  const auto tk = al_head(target);
  const auto tn = al_tail(target);
  if (al_eq(m, al_sym("any")) || (al_is_pair(m) && al_eq(al_head(m), al_sym("tparam")))) {
    return al_sym("maybe");
  } else if (al_is_pair(m) && al_eq(al_head(m), tk) && al_eq(al_head(al_tail(m)), tn)) {
    return al_sym("yes");
  } else if (al_truthy(xan_vec_kind_p(m)) ||
    al_truthy(xan_tuple_kind_p(m)) ||
    al_eq(m, al_sym("pvec")) ||
    (al_is_pair(m) && al_eq(al_head(m), al_sym("pvec")))) {
    return al_sym("maybe");
  } else {
    return al_sym("no");
  }
}

/// Filters atomic member kinds `ms` under nominal predicate `target` with branch `polarity` (`t` keeps `'yes`/`'maybe`, `nil` keeps `'no`/`'maybe`).
// local
[[nodiscard]] AlVal xan_t21a_filter_nom_members(auto target, auto polarity, auto ms, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(ms);
    const auto r = xan_t21a_nom_kind_match(target, m);
    const auto keep = (al_truthy(polarity) ? (!(al_eq(r, al_sym("no")))) : (!(al_eq(r, al_sym("yes")))));
    return xan_t21a_filter_nom_members(
      target,
      polarity,
      al_tail(ms),
      al_if(al_truthy(keep), [&]() { return al_cons(m, acc); }, [&]() { return acc; })
    );
  }
}

/// Evaluates a 1-arg nominal predicate `(<S>-p x)` / `(<D>-p x)` on one evaluated argument branch `(vec vid k st)`.
// local
[[nodiscard]] AlVal xan_t21a_eval_nom_one(auto target, auto hd, auto br, auto acc) {
  const auto vid = al_at_c<0>(br);
  const auto k = al_at_c<1>(br);
  const auto st = al_at_c<2>(br);
  const auto root_vid = xan_vc_narrow_root_vid(vid, al_at_c<1>(st));
  const auto ar = xan_st_app(
    st,
    al_cat("pred:", al_str(hd)),
    al_cons(al_sym("pred"), hd),
    al_list(root_vid),
    al_sym("bool")
  );
  const auto pid = al_head(ar);
  const auto s1 = al_tail(ar);
  const auto t_base = xan_st_add_tne(
    xan_st_assert_val_tag_eq(
      xan_st_add_tne(s1, pid, xan_st_false_id()),
      root_vid,
      int64_t{16}
    ),
    root_vid,
    xan_st_false_id()
  );
  const auto f_base = xan_st_add_teq(s1, pid, xan_st_false_id());
  if (al_truthy(xan_utd_p(k))) {
    return al_cons(std::vector<AlVal>{xan_st_false_id(), al_sym("bool"), f_base}, al_cons(std::vector<AlVal>{xan_st_true_id(), al_sym("bool"), t_base}, acc));
  } else {
    const auto ms = xan_kind_atomic_members(k);
    const auto pos_ms = xan_t21a_filter_nom_members(target, true, ms, nullptr);
    const auto neg_ms = xan_t21a_filter_nom_members(target, nullptr, ms, nullptr);
    const auto neg_k = al_if(al_is_null(neg_ms), [&]() { return nullptr; }, [&]() { return xan_make_union_kind(neg_ms); });
    const auto ntag = al_if(al_is_null(neg_k), [&]() { return nullptr; }, [&]() { return xan_kind_disjoint_tag(neg_k); });
    const auto f_st0 = al_if((al_is_null(neg_k) || al_is_null(ntag)), [&]() { return f_base; }, [&]() { return xan_st_assert_val_tag_eq(f_base, root_vid, ntag); });
    const auto f_st = al_if(al_eq(neg_k, al_sym("null")), [&]() { return xan_st_add_teq(f_st0, root_vid, xan_st_false_id()); }, [&]() { return f_st0; });
    const auto a1 = al_if(al_is_null(pos_ms), [&]() { return acc; }, [&]() { return al_cons(std::vector<AlVal>{xan_st_true_id(), al_sym("bool"), t_base}, acc); });
    if (al_is_null(neg_ms)) {
      return a1;
    } else {
      return al_cons(std::vector<AlVal>{xan_st_false_id(), al_sym("bool"), f_st}, a1);
    }
  }
}

/// Evaluates a 1-arg nominal struct/ADT predicate call across all argument evaluation branches.
// local
[[nodiscard]] AlVal xan_t21a_eval_nom_loop(auto target, auto hd, auto brs, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_t21a_eval_nom_loop(
      target,
      hd,
      al_tail(brs),
      xan_t21a_eval_nom_one(target, hd, al_head(brs), acc)
    );
  }
}

/// Symbolic evaluator entry for `<Struct>-p` and `<Data>-p` calls reached from `xan-vc-eval-app-b`.
[[nodiscard]] XanRespair xan_t21a_eval_nom_pred(auto target, auto hd, auto args, auto env, auto st, auto genv) {
  return xan_let_ok(
    (brs(xan_vc_eval(al_head(args), env, st, genv, nullptr)))(),
    xan_t21a_eval_nom_loop(target, hd, brs, nullptr)
  );
}

/// True when symbol `s` (case-insensitively) occurs anywhere in type expression `ty`.
// local
[[nodiscard]] bool xan_t21a_mentions_sym_p(auto stk, std::string target) {
  if (al_is_null(stk)) {
    return false;
  } else if (al_is_sym(al_head(stk)) &&
    (!al_is_null(al_head(stk))) &&
    al_equal(al_string_downcase(al_str(al_head(stk))), target)) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    return xan_t21a_mentions_sym_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      target
    );
  } else {
    return xan_t21a_mentions_sym_p(al_tail(stk), target);
  }
}

/// Filters `tparams` to those actually mentioned in `base` (dropping phantom parameters for helper headers).
// local
[[nodiscard]] AlVal xan_t21a_used_tparams(auto tps, auto base, auto acc) {
  if (al_is_null(tps)) {
    return al_reverse(acc);
  } else {
    return xan_t21a_used_tparams(
      al_tail(tps),
      base,
      al_if(xan_t21a_mentions_sym_p(al_list(base), al_string_downcase(al_str(al_head(tps)))), [&]() { return al_cons(al_head(tps), acc); }, [&]() { return acc; })
    );
  }
}

/// Allocates a clean non-`__xa_` parameter name avoiding any symbol in `avoid`.
// local
[[nodiscard]] AlVal xan_t21a_fresh_sym(std::string pfx, int64_t k, auto avoid) {
  const auto cand = al_if((k == int64_t{0}), [&]() { return pfx; }, [&]() { return al_cat(pfx, al_str(k)); });
  if (al_has(avoid, cand)) {
    return xan_t21a_fresh_sym(pfx, al_fx_add(k, int64_t{1}), avoid);
  } else {
    return al_sym(cand);
  }
}

/// Wraps each substituted refinement predicate in `(requires p)`.
// local
[[nodiscard]] AlVal xan_t21a_req_clauses(auto preds, auto acc) {
  if (al_is_null(preds)) {
    return al_reverse(acc);
  } else {
    return xan_t21a_req_clauses(
      al_tail(preds),
      al_cons(al_list(al_sym("requires"), al_head(preds)), acc)
    );
  }
}

/// Builds a `def` header: bare `fn-sym` when `tps` is empty, or `(fn-sym ,@tps)` when generic.
// local
[[nodiscard]] AlVal xan_t21a_def_hdr(auto fn_sym, auto tps) {
  if (al_is_null(tps)) {
    return fn_sym;
  } else {
    return al_cons(fn_sym, tps);
  }
}

/// Synthesizes `(type ...)`, `make-<n>`, `<n>-<field>`, `<n>-with-<field>`, and (unless affine) `<n>-p`
/// for one validated newtype declaration `d = (vec name tparams hdr base field)` with resolved base `rb`.
// local
[[nodiscard]] XanRespair xan_t21a_synth_one(auto d, auto rb, auto sdmap, auto amap) {
  const auto name = al_at_c<0>(d);
  const auto tparams = al_at_c<1>(d);
  const auto hdr = al_at_c<2>(d);
  const auto base = al_at_c<3>(d);
  const auto fld = al_at_c<4>(d);
  const auto nlow = al_string_downcase(al_str(name));
  const auto flow = al_string_downcase(al_str(fld));
  const auto is_ref = xan_t12_refine_shape_p(base, nullptr);
  const auto base_unr = al_if(al_truthy(is_ref), [&]() { return al_head(base); }, [&]() { return base; });
  const auto ref_b = al_if(al_truthy(is_ref), [&]() { return al_head(al_tail(base)); }, [&]() { return nullptr; });
  const auto ref_ps = al_if(al_truthy(is_ref), [&]() { return al_tail(al_tail(base)); }, [&]() { return nullptr; });
  const auto used_tps = xan_t21a_used_tparams(tparams, base_unr, nullptr);
  const auto all_used = (xan_proper_list_len(used_tps) == xan_proper_list_len(tparams));
  const auto nt_ty = [&]() -> AlVal {
    if (al_is_null(tparams)) {
      return name;
    } else if (al_truthy(all_used)) {
      return hdr;
    } else {
      return base_unr;
    }
  }();
  const auto avoid0 = xan_t21a_sym_set(tparams, al_put(al_put(AlMap{}, nlow, true), flow, true));
  const auto self_s = xan_t21a_fresh_sym("nt-self", int64_t{0}, avoid0);
  const auto new_s = xan_t21a_fresh_sym("nt-new", int64_t{0}, al_put(avoid0, al_str(self_s), true));
  const auto val_s = xan_t21a_fresh_sym("nt-v", int64_t{0}, avoid0);
  const auto tp_set = xan_t21a_sym_set(tparams, AlMap{});
  const auto is_bool_b = xan_t21a_bool_base_p(rb);
  const auto mk_body = al_if(al_truthy(is_bool_b), [&]() { return al_list(al_sym("__xan_nt_bool_id"), fld); }, [&]() { return fld; });
  const auto acc_body = al_if(al_truthy(is_bool_b), [&]() { return al_list(al_sym("__xan_nt_bool_id"), self_s); }, [&]() { return self_s; });
  const auto with_body = al_if(al_truthy(is_bool_b), [&]() { return al_list(al_sym("__xan_nt_bool_id"), new_s); }, [&]() { return new_s; });
  const auto type_form = al_list(al_sym("type"), hdr, base);
  const auto is_aff = xan_t21a_direct_affine_p(rb);
  const auto p_tvar = xan_t21a_fresh_sym("nt-t", int64_t{0}, al_put(avoid0, al_str(val_s), true));
  return xan_let_ok(
    (mk_ps(
      [&]() -> AlVal {
        if (al_truthy(is_ref)) {
          return xan_t12_refine_facts(
            std::vector<AlVal>{ref_b, ref_ps},
            fld,
            al_cat("newtype ", nlow),
            nullptr
          );
        } else {
          return al_cons(true, nullptr);
        }
      }()
    ))(wi_ps(
      [&]() -> AlVal {
        if (al_truthy(is_ref)) {
          return xan_t12_refine_facts(
            std::vector<AlVal>{ref_b, ref_ps},
            new_s,
            al_cat("newtype ", nlow),
            nullptr
          );
        } else {
          return al_cons(true, nullptr);
        }
      }()
    )),
    [&]() -> AlVal {
      const auto mk_reqs = al_if(al_truthy(is_ref), [&]() { return xan_t21a_req_clauses(mk_ps, nullptr); }, [&]() { return nullptr; });
      const auto wi_reqs = al_if(al_truthy(is_ref), [&]() { return xan_t21a_req_clauses(wi_ps, nullptr); }, [&]() { return nullptr; });
      const auto mk_form = al_cons(al_sym("def"), al_cons(xan_t21a_def_hdr(al_sym(al_cat("make-", nlow)), used_tps), al_cons(al_list(al_list(fld, base_unr)), al_cons(al_sym("->"), al_cons(nt_ty, xan_append_fast(mk_reqs, al_list(mk_body)))))));
      const auto acc_form = al_list(
        al_sym("def"),
        xan_t21a_def_hdr(al_sym(al_cat(nlow, "-", flow)), used_tps),
        al_list(al_list(self_s, nt_ty)),
        al_sym("->"),
        base_unr,
        acc_body
      );
      const auto with_form = al_cons(al_sym("def"), al_cons(xan_t21a_def_hdr(al_sym(al_cat(nlow, "-with-", flow)), used_tps), al_cons(al_list(al_list(self_s, nt_ty), al_list(new_s, base_unr)), al_cons(al_sym("->"), al_cons(nt_ty, xan_append_fast(wi_reqs, al_list(with_body)))))));
      if (al_truthy(is_aff)) {
        return al_cons(true, al_list(type_form, mk_form, acc_form, with_form));
      } else {
        return xan_let_ok(
          (pexpr(xan_t21a_pred_expr(rb, val_s, tp_set, sdmap, amap, int64_t{32})))(),
          [&]() -> AlVal {
            const auto pred_form = al_list(
              al_sym("def"),
              al_list(al_sym(al_cat(nlow, "-p")), p_tvar),
              al_list(al_list(val_s, p_tvar)),
              al_sym("->"),
              al_sym("bool"),
              pexpr
            );
            return al_cons(true, al_list(type_form, mk_form, acc_form, with_form, pred_form));
          }()
        );
      }
    }()
  );
}

/// Strips leading `&` or `!` from a symbol naming a declared newtype in `ntmap` (or application `(&N ...)` / `(!N ...)`).
// local
[[nodiscard]] AlVal xan_t21a_erase_nt_type(auto ty, auto ntmap) {
  if (al_is_sym(ty) && (!al_is_null(ty))) {
    const auto s = al_string_downcase(al_str(ty));
    if ((al_len(s) > int64_t{1}) &&
      ((al_at_c<0>(s) == int64_t{38}) || (al_at_c<0>(s) == int64_t{33})) &&
      al_has(ntmap, al_sub(s, int64_t{1}, al_len(s)))) {
      return al_sym(al_sub(al_str(ty), int64_t{1}, al_len(al_str(ty))));
    } else {
      return ty;
    }
  } else if (al_is_pair(ty) && al_truthy(xan_proper_list_p(ty))) {
    const auto hd = al_head(ty);
    if (al_is_sym(hd) && (!al_is_null(hd))) {
      const auto s = al_string_downcase(al_str(hd));
      if ((al_len(s) > int64_t{1}) &&
        ((al_at_c<0>(s) == int64_t{38}) || (al_at_c<0>(s) == int64_t{33})) &&
        al_has(ntmap, al_sub(s, int64_t{1}, al_len(s)))) {
        return al_cons(al_sym(al_sub(al_str(hd), int64_t{1}, al_len(al_str(hd)))), xan_t21a_erase_nt_types(al_tail(ty), ntmap, nullptr));
      } else {
        return al_cons(hd, xan_t21a_erase_nt_types(al_tail(ty), ntmap, nullptr));
      }
    } else {
      return ty;
    }
  } else {
    return ty;
  }
}

/// Maps `xan-t21a-erase-nt-type` over a list of type expressions.
// local
[[nodiscard]] AlVal xan_t21a_erase_nt_types(auto xs, auto ntmap, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xan_t21a_erase_nt_types(
      al_tail(xs),
      ntmap,
      al_cons(xan_t21a_erase_nt_type(al_head(xs), ntmap), acc)
    );
  }
}

/// Erases `&N`/`!N` on parameter type annotations of a `def`/`def-` parameter list.
// local
[[nodiscard]] AlVal xan_t21a_erase_params(auto ps, auto ntmap, auto acc) {
  if (!al_is_pair(ps)) {
    return xan_t18c_rev_tail(acc, ps);
  } else {
    const auto p = al_head(ps);
    return xan_t21a_erase_params(
      al_tail(ps),
      ntmap,
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_cons(al_head(p), al_cons(xan_t21a_erase_nt_type(al_head(al_tail(p)), ntmap), al_tail(al_tail(p)))); }, [&]() { return p; }), acc)
    );
  }
}

/// Erases `&N`/`!N` in a `def`/`def-` return type annotation (if `-> RetType` is present).
// local
[[nodiscard]] AlVal xan_t21a_erase_ret(auto rest, auto ntmap) {
  if (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_equal(al_string_downcase(al_str(al_head(rest))), "->") &&
    al_is_pair(al_tail(rest))) {
    return al_cons(al_head(rest), al_cons(xan_t21a_erase_nt_type(al_head(al_tail(rest)), ntmap), al_tail(al_tail(rest))));
  } else {
    return rest;
  }
}

/// Applies `&N`/`!N` erasure to a single non-newtype form when declared newtypes exist in scope.
// local
[[nodiscard]] AlVal xan_t21a_erase_form(auto f, auto ntmap) {
  if (al_len(ntmap) == int64_t{0}) {
    return f;
  } else if (!(al_is_pair(f) &&
    al_truthy(xan_proper_list_p(f)) &&
    al_is_sym(al_head(f)) &&
    (!al_is_null(al_head(f))) &&
    al_is_pair(al_tail(f)))) {
    return f;
  } else {
    const auto h = al_string_downcase(al_str(al_head(f)));
    if ((al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local")) &&
      al_is_pair(al_tail(al_tail(f)))) {
      return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(xan_t21a_erase_params(al_nth(int64_t{2}, f), ntmap, nullptr), xan_t21a_erase_ret(al_tail(al_tail(al_tail(f))), ntmap))));
    } else {
      return f;
    }
  }
}

/// Collects declared `struct`/`defstruct`/`data` names into `sdmap` (`low -> sym`) and 0-arity `type` aliases into `amap` (`low -> target`) for one scope.
// local
[[nodiscard]] AlVal xan_t21a_collect_type_env(auto forms, auto aliases, auto sdmap, auto amap) {
  if (!al_is_pair(forms)) {
    return al_cons(sdmap, amap);
  } else {
    const auto f = al_head(forms);
    if (xan_t21a_raw_head_p(f, aliases) || xan_t21a_carrier_p(f)) {
      return xan_t21a_collect_type_env(al_tail(forms), aliases, sdmap, amap);
    } else if (al_is_pair(f) &&
      al_truthy(xan_proper_list_p(f)) &&
      al_is_sym(al_head(f)) &&
      al_is_pair(al_tail(f))) {
      const auto h = al_string_downcase(al_str(al_head(f)));
      const auto hdr = al_head(al_tail(f));
      if (al_equal(h, "struct") || al_equal(h, "defstruct") || al_equal(h, "data")) {
        const auto nm = al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; });
        return xan_t21a_collect_type_env(
          al_tail(forms),
          aliases,
          al_if((al_is_sym(nm) && (!al_is_null(nm))), [&]() { return al_put(sdmap, al_string_downcase(al_str(nm)), nm); }, [&]() { return sdmap; }),
          amap
        );
      } else if (al_equal(h, "type") &&
        (xan_proper_list_len(f) == int64_t{3}) &&
        al_is_sym(hdr) &&
        (!al_is_null(hdr))) {
        return xan_t21a_collect_type_env(
          al_tail(forms),
          aliases,
          sdmap,
          al_put(amap, al_string_downcase(al_str(hdr)), al_nth(int64_t{2}, f))
        );
      } else {
        return xan_t21a_collect_type_env(al_tail(forms), aliases, sdmap, amap);
      }
    } else {
      return xan_t21a_collect_type_env(al_tail(forms), aliases, sdmap, amap);
    }
  }
}

/// First pass over one scope (top-level or module body): parses and validates every newtype/carrier, returning
/// `(cons t (vec ntmap order parsed-by-pos))` where `ntmap` maps lowercase name -> parsed decl vec.
// local
[[nodiscard]] XanRespair xan_t21a_collect_scope(auto forms, auto aliases, auto ntmap, auto order) {
  if (!al_is_pair(forms)) {
    return al_cons(true, std::vector<AlVal>{ntmap, al_reverse(order)});
  } else {
    const auto f = al_head(forms);
    if (xan_t21a_raw_head_p(f, aliases) || xan_t21a_carrier_p(f)) {
      return xan_let_ok(
        d(xan_t21a_parse_decl(f))(),
        [&]() -> AlVal {
          const auto nlow = al_string_downcase(al_str(al_at_c<0>(d)));
          return xan_t21a_collect_scope(
            al_tail(forms),
            aliases,
            al_put(ntmap, nlow, d),
            al_cons(nlow, order)
          );
        }()
      );
    } else {
      return xan_t21a_collect_scope(al_tail(forms), aliases, ntmap, order);
    }
  }
}

/// Second pass over one scope: replaces each newtype/carrier with its synthesized `(type ...)` + helper forms,
/// erases `&N`/`!N` on sibling defs, and recursively desugars `(module ...)` bodies.
// local
[[nodiscard]] XanRespair xan_t21a_rewrite_scope(auto forms, auto aliases, auto ntmap, auto rbmap, auto sdmap, auto amap, auto acc) {
  if (!al_is_pair(forms)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto f = al_head(forms);
    if (xan_t21a_raw_head_p(f, aliases) || xan_t21a_carrier_p(f)) {
      return xan_let_ok(
        d(xan_t21a_parse_decl(f))(),
        [&]() -> AlVal {
          const auto nlow = al_string_downcase(al_str(al_at_c<0>(d)));
          const auto rb = al_get(rbmap, nlow);
          return xan_let_ok(
            (emitted(xan_t21a_synth_one(d, rb, sdmap, amap)))(),
            xan_t21a_rewrite_scope(
              al_tail(forms),
              aliases,
              ntmap,
              rbmap,
              sdmap,
              amap,
              xan_rev_append(emitted, acc)
            )
          );
        }()
      );
    } else if (al_is_pair(f) &&
      al_truthy(xan_proper_list_p(f)) &&
      al_eq(al_head(f), al_sym("module")) &&
      al_is_pair(al_tail(f))) {
      return xan_let_ok(
        (mb2(
          xan_t21a_desugar_scope(
            al_tail(al_tail(f)),
            xan_t21a_macro_aliases(al_tail(al_tail(f)), aliases)
          )
        ))(),
        xan_t21a_rewrite_scope(
          al_tail(forms),
          aliases,
          ntmap,
          rbmap,
          sdmap,
          amap,
          al_cons(al_cons(al_sym("module"), al_cons(al_head(al_tail(f)), mb2)), acc)
        )
      );
    } else if (al_is_pair(f) &&
      al_truthy(xan_proper_list_p(f)) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "__xa_newtype_meta")) {
      return xan_t21a_rewrite_scope(al_tail(forms), aliases, ntmap, rbmap, sdmap, amap, acc);
    } else {
      return xan_t21a_rewrite_scope(
        al_tail(forms),
        aliases,
        ntmap,
        rbmap,
        sdmap,
        amap,
        al_cons(xan_t21a_erase_form(f, ntmap), acc)
      );
    }
  }
}

/// Desugars all newtype declarations and carriers in one scope (top-level or module body).
// local
[[nodiscard]] XanRespair xan_t21a_desugar_scope(auto forms, auto aliases) {
  const auto tenv = xan_t21a_collect_type_env(forms, aliases, AlMap{}, AlMap{});
  return xan_let_ok(
    (col(xan_t21a_collect_scope(forms, aliases, AlMap{}, nullptr)))(rbmap(xan_t21a_check_cycles(al_at_c<1>(col), al_at_c<0>(col), AlMap{}))),
    xan_t21a_rewrite_scope(
      forms,
      aliases,
      al_at_c<0>(col),
      rbmap,
      al_head(tenv),
      al_tail(tenv),
      nullptr
    )
  );
}

/// True when a resolved newtype base is `bool` or `(? bool)`, whose erased helpers perform no runtime validation.
// local
[[nodiscard]] bool xan_t21a_bool_base_p(auto rb) {
  if (al_is_sym(rb) && (!al_is_null(rb))) {
    const auto s = al_string_downcase(al_str(rb));
    return (al_equal(s, "bool") || al_equal(s, "boolean"));
  } else if (al_is_pair(rb) &&
    al_truthy(xan_proper_list_p(rb)) &&
    (xan_proper_list_len(rb) == int64_t{2}) &&
    al_is_sym(al_head(rb)) &&
    al_equal(al_string_downcase(al_str(al_head(rb))), "?") &&
    al_is_sym(al_head(al_tail(rb))) &&
    (!al_is_null(al_head(al_tail(rb))))) {
    const auto s = al_string_downcase(al_str(al_head(al_tail(rb))));
    return (al_equal(s, "bool") || al_equal(s, "boolean"));
  } else {
    return false;
  }
}

/// True if any form in `stk` mentions the internal `__xan_nt_bool_id` marker (forbidden in user source).
// local
[[nodiscard]] bool xan_t21a_uses_bool_id_p(auto stk) {
  if (al_is_null(stk)) {
    return false;
  } else if (al_eq(al_head(stk), al_sym("__xan_nt_bool_id"))) {
    return true;
  } else if (al_is_pair(al_head(stk))) {
    return xan_t21a_uses_bool_id_p(al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))));
  } else {
    return xan_t21a_uses_bool_id_p(al_tail(stk));
  }
}

/// Top-level Wave-T21 Pillar A desugar pass for alien-verify: fast-paths when no newtype or carrier is present.
[[nodiscard]] XanRespair xan_t21a_desugar(auto forms) {
  if (xan_t21a_uses_bool_id_p(forms)) {
    return al_cons(nullptr, "Reserved internal form __xan_nt_bool_id is not allowed in user code");
  } else {
    const auto aliases = xan_t21a_macro_aliases(forms, AlMap{});
    if (!(xan_t21a_present_p(forms, aliases))) {
      return al_cons(true, forms);
    } else {
      return xan_t21a_desugar_scope(forms, aliases);
    }
  }
}

/// Lowercase names (module-qualified `mod/name` inside a module body) of the non-generic newtypes over a scalar the
/// trait desugar models exactly (`i64`, `int`, `bool`, `str`, refined or not). Wave-T9C admits these as impl types:
/// each keeps its own nominal receiver key, while every value stays the erased base in the verification conditions.
[[nodiscard]] std::unordered_map<std::string, bool> xan_t21a_nominal_scalars(auto forms) {
  return xan_t21a_nominal_loop(forms, xan_t21a_macro_aliases(forms, AlMap{}), "", AlMap{});
}

/// Scope walk of `xan-t21a-nominal-scalars`: `pfx` is `""` at top level and `"mod/"` inside a module body.
// local
[[nodiscard]] std::unordered_map<std::string, bool> xan_t21a_nominal_loop(auto forms, auto aliases, std::string pfx, auto acc) {
  if (!al_is_pair(forms)) {
    return al_narrow<std::unordered_map<std::string, bool>>(acc);
  } else {
    const auto f = al_head(forms);
    return xan_t21a_nominal_loop(
      al_tail(forms),
      aliases,
      pfx,
      [&]() -> AlVal {
        if (xan_t21a_raw_head_p(f, aliases) || xan_t21a_carrier_p(f)) {
          const auto r = xan_t21a_parse_decl(f);
          if (al_truthy(al_head(r)) &&
            al_is_null(al_at_c<1>(al_tail(r))) &&
            xan_t21a_scalar_base_p(xan_t21a_unrefine(al_at_c<3>(al_tail(r))))) {
            return al_put(acc, al_cat(pfx, al_string_downcase(al_str(al_at_c<0>(al_tail(r))))), true);
          } else {
            return acc;
          }
        } else if (al_is_pair(f) &&
          al_truthy(xan_proper_list_p(f)) &&
          al_eq(al_head(f), al_sym("module")) &&
          al_is_pair(al_tail(f)) &&
          al_is_sym(al_head(al_tail(f))) &&
          (!al_is_null(al_head(al_tail(f))))) {
          return xan_t21a_nominal_loop(
            al_tail(al_tail(f)),
            xan_t21a_macro_aliases(al_tail(al_tail(f)), aliases),
            al_cat(al_string_downcase(al_str(al_head(al_tail(f)))), "/"),
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// True for an unrefined base the trait desugar models exactly as a scalar.
// local
[[nodiscard]] bool xan_t21a_scalar_base_p(auto b) {
  return (al_is_sym(b) &&
    (!al_is_null(b)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(b));
      return (al_equal(s, "i64") ||
        al_equal(s, "int") ||
        al_equal(s, "fixnum") ||
        al_equal(s, "bool") ||
        al_equal(s, "boolean") ||
        al_equal(s, "str") ||
        al_equal(s, "string"));
    }()));
}

