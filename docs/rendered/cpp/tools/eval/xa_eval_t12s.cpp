// [Alien pure view (cpp) | 127 fns, 0 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

[[nodiscard]] AlVal xae_t12s_ety_app(auto et, auto hd, auto smap, auto tpset);
[[nodiscard]] AlVal xae_t12s_resolve(auto te, auto smap, auto tpset, int64_t depth);
[[nodiscard]] AlVal xae_t12s_resolve_all(auto xs, auto smap, auto tpset, auto acc);
[[nodiscard]] bool xae_t12s_pure_eff_p(auto x);
[[nodiscard]] std::string xae_t12s_syms_join(auto ms, std::string acc);
[[nodiscard]] bool xae_t12s_ret_contract_p(auto rt);
[[nodiscard]] AlVal xae_t12s_count_variants(auto vs, auto acc);
[[nodiscard]] AlVal xae_t12s_cond_sty(auto cls, auto env, auto cx, auto acc);
[[nodiscard]] AlVal xae_t12s_sty(auto e, auto env, auto cx);
[[nodiscard]] AlVal xae_t12s_narrow(auto c, bool pol, auto env, auto cx);
[[nodiscard]] AlVal xae_t12s_bind_def_loop(auto ps, auto env, auto cx);
[[nodiscard]] AlVal xae_t12s_bind_params(auto ps, auto env, auto cx);
[[nodiscard]] AlVal xae_t12s_let_env(auto hn, auto bnds, auto env, auto cx);
[[nodiscard]] AlVal xae_t12s_let_env_loop(bool seq, auto bnds, auto env0, auto env, auto cx);
[[nodiscard]] AlVal xae_t12s_chk_cond_tails(auto cls, auto env, auto cx, auto r);
[[nodiscard]] AlVal xae_t12s_chk_ret_one(auto e, auto env, auto cx, auto r);
[[nodiscard]] bool xae_t12s_len_arg_p(auto x);
[[nodiscard]] AlVal xae_t12s_par_env(auto bnds, auto env, auto cx);
[[nodiscard]] AlVal xae_t12s_walk_sc_env(auto args, bool pol, auto env, auto cx, bool need_env);
[[nodiscard]] AlVal xae_t12s_walk_arms(auto cls, auto env, auto cx, bool pats);
[[nodiscard]] AlVal xae_t12s_walk(auto e, auto env, auto cx);

/// Lowercase name of a non-nil symbol, or nil for every other value.
[[nodiscard]] AlVal xae_t12s_nm(auto x) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    return al_string_downcase(al_str(x));
  } else {
    return nullptr;
  }
}

/// Lowercase head name of a form whose head is a non-nil symbol, else nil.
[[nodiscard]] AlVal xae_t12s_hd(auto e) {
  if (al_is_pair(e)) {
    return xae_t12s_nm(al_head(e));
  } else {
    return nullptr;
  }
}

/// Tag of a static type record (`sym`, `syms`, `vn`, `bare`, `pid`, `lst`), or nil for an unknown type.
[[nodiscard]] AlVal xae_t12s_tag(auto s) {
  if (al_is_vec(s)) {
    return al_at_c<0>(s);
  } else {
    return nullptr;
  }
}

/// Wraps a known inner type in a `pid` / `lst` record; an unknown inner type leaves the whole type unknown.
[[nodiscard]] AlVal xae_t12s_wrap(auto tag, auto inner) {
  if (al_is_null(inner)) {
    return nullptr;
  } else {
    return std::vector<AlVal>{tag, inner};
  }
}

/// Seed a string membership map from a list of lowercase member names for O(N) set queries.
// local
[[nodiscard]] AlVal xae_t12s_str_set(auto xs, auto m) {
  if (!al_is_pair(xs)) {
    return m;
  } else {
    return xae_t12s_str_set(al_tail(xs), al_put(m, al_head(xs), true));
  }
}

/// Map-backed O(N) helper for `xae-t12s-uniq`.
// local
[[nodiscard]] AlVal xae_t12s_uniq_seen(auto ms, auto seen, auto acc) {
  if (!al_is_pair(ms)) {
    return al_reverse(acc);
  } else if (al_has(seen, al_head(ms))) {
    return xae_t12s_uniq_seen(al_tail(ms), seen, acc);
  } else {
    return xae_t12s_uniq_seen(
      al_tail(ms),
      al_put(seen, al_head(ms), true),
      al_cons(al_head(ms), acc)
    );
  }
}

/// Drops repeated member names from a singleton member list, keeping first occurrences in order.
[[nodiscard]] AlVal xae_t12s_uniq(auto ms, auto acc) {
  return xae_t12s_uniq_seen(ms, xae_t12s_str_set(acc, AlMap{}), acc);
}

/// Map-backed O(N) subset loop for `xae-t12s-subset-p`.
// local
[[nodiscard]] bool xae_t12s_subset_map_p(auto a, auto bset) {
  if (!al_is_pair(a)) {
    return true;
  } else if (al_has(bset, al_head(a))) {
    return xae_t12s_subset_map_p(al_tail(a), bset);
  } else {
    return false;
  }
}

/// True when every member of `a` is also a member of `b`.
[[nodiscard]] bool xae_t12s_subset_p(auto a, auto b) {
  if (!al_is_pair(a)) {
    return true;
  } else {
    return xae_t12s_subset_map_p(a, xae_t12s_str_set(b, AlMap{}));
  }
}

/// Length slot of a declared length-indexed type: an integer literal stays a count, a header parameter becomes its
/// lowercase name (a rigid length inside its own definition, a flexible one at a call site), anything else nil.
[[nodiscard]] AlVal xae_t12s_len_slot(auto x, auto tpset) {
  if (al_is_int(x) && (!al_is_f64(x)) && (x >= int64_t{0}) && (x <= int64_t{1048576})) {
    return x;
  } else if (al_truthy(xae_t12_len_sym_p(x)) && al_has(tpset, al_string_downcase(al_str(x)))) {
    return al_string_downcase(al_str(x));
  } else {
    return nullptr;
  }
}

/// Length-indexed vector record #(vn kind elem-display len elem-type) for a declared `(vec T L)` / `(f64-vec L)`,
/// or nil when the length is unusable.
[[nodiscard]] AlVal xae_t12s_vn_sty(std::string kind, auto edisp, auto lx, auto tpset, auto esty) {
  const auto l = xae_t12s_len_slot(lx, tpset);
  if (al_is_null(l)) {
    return nullptr;
  } else {
    return std::vector<AlVal>{al_sym("vn"), kind, edisp, l, esty};
  }
}

/// Static type of an annotation: `sym`, a closed singleton set, a length-indexed or unindexed vector, a typed
/// actor handle or a typed list, after resolving its outer alias layers; every other annotation is unknown (nil).
[[nodiscard]] AlVal xae_t12s_ety_sty(auto te, auto smap, auto tpset) {
  const auto et = xae_t12s_resolve(te, smap, tpset, int64_t{32});
  const auto nm = xae_t12s_nm(et);
  if (!al_is_null(nm)) {
    if (al_equal(nm, "sym") || al_equal(nm, "symbol")) {
      return std::vector<AlVal>{al_sym("sym")};
    } else if (al_equal(nm, "vec")) {
      return std::vector<AlVal>{al_sym("bare"), "vec", "vec"};
    } else if (al_truthy(xae_typed_vec_head_p(nm))) {
      return std::vector<AlVal>{al_sym("bare"), nm, nm};
    } else {
      return nullptr;
    }
  } else if (al_truthy(xae_t12_quote_type_p(et))) {
    const auto s = xae_t12_singleton_name(et);
    if (al_is_null(s)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{al_sym("syms"), al_list(s)};
    }
  } else if (!(al_is_pair(et) && al_truthy(xae_case_proper_p(et)))) {
    return nullptr;
  } else {
    return xae_t12s_ety_app(et, xae_t12s_hd(et), smap, tpset);
  }
}

/// Static type of a type constructor application (the parameterized half of `xae-t12s-ety-sty`).
[[nodiscard]] AlVal xae_t12s_ety_app(auto et, auto hd, auto smap, auto tpset) {
  const auto args = al_tail(et);
  const auto n = xae_proper_list_len_loop(al_tail(et), int64_t{0});
  if (al_is_null(hd)) {
    return nullptr;
  } else if (al_equal(hd, "or")) {
    const auto ms = xae_t12_singleton_members(xae_t12s_resolve_all(args, smap, tpset, nullptr), nullptr);
    if (al_is_null(ms)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{al_sym("syms"), xae_t12s_uniq(ms, nullptr)};
    }
  } else if (al_equal(hd, "vec") && (n == int64_t{2})) {
    return xae_t12s_vn_sty(
      "vec",
      al_cons(al_sym("raw"), al_head(args)),
      al_head(al_tail(args)),
      tpset,
      xae_t12s_ety_sty(al_head(args), smap, tpset)
    );
  } else if (al_equal(hd, "vec") && (n == int64_t{1})) {
    return std::vector<AlVal>{
      al_sym("bare"),
      al_cons(al_sym("vec"), al_head(args)),
      "vec",
      xae_t12s_ety_sty(al_head(args), smap, tpset),
    };
  } else if (al_truthy(xae_typed_vec_head_p(hd)) && (n == int64_t{1})) {
    return xae_t12s_vn_sty(al_narrow<std::string>(hd), nullptr, al_head(args), tpset, nullptr);
  } else if (al_equal(hd, "pid") && (n == int64_t{1})) {
    return xae_t12s_wrap(al_sym("pid"), xae_t12s_ety_sty(al_head(args), smap, tpset));
  } else if (al_equal(hd, "list") && (n == int64_t{1})) {
    return xae_t12s_wrap(al_sym("lst"), xae_t12s_ety_sty(al_head(args), smap, tpset));
  } else {
    return xae_t12e_app_sty(et, hd, smap, tpset);
  }
}

/// Substitutes alias type parameters (lowercase name -> argument) throughout an alias body, leaving quoted
/// singletons untouched.
[[nodiscard]] AlVal xae_t12s_subst(auto e, auto sub) {
  if (al_is_sym(e)) {
    const auto k = xae_t12s_nm(e);
    if ((!al_is_null(k)) && al_has(sub, k)) {
      return al_get(sub, k);
    } else {
      return e;
    }
  } else if (al_truthy(xae_t12_quote_type_p(e))) {
    return e;
  } else if (al_is_pair(e)) {
    return al_cons(xae_t12s_subst(al_head(e), sub), xae_t12s_subst(al_tail(e), sub));
  } else {
    return e;
  }
}

/// Pairs alias type parameter names with the arguments of one alias application.
[[nodiscard]] AlVal xae_t12s_sub_map(auto tps, auto args, auto acc) {
  if ((!al_is_pair(tps)) || (!al_is_pair(args))) {
    return acc;
  } else {
    return xae_t12s_sub_map(al_tail(tps), al_tail(args), al_put(acc, al_head(tps), al_head(args)));
  }
}

/// Resolves the outer alias layers of an annotation WITHOUT ever raising: an alias applied to the wrong number of
/// arguments, or a chain deeper than `depth` (a cycle), yields nil so the annotation stays unknown and the
/// evaluator's own validation reports it in its usual order. Non-alias heads are returned unchanged.
[[nodiscard]] AlVal xae_t12s_resolve(auto te, auto smap, auto tpset, int64_t depth) {
  if (depth <= int64_t{0}) {
    return nullptr;
  } else if (al_is_sym(te)) {
    const auto s = xae_t12s_nm(te);
    if (al_is_null(s) || al_has(tpset, s) || al_truthy(xae_sym_bang_p(te))) {
      return te;
    } else {
      const auto arec = xae_lookup_alias(s, smap);
      if (al_is_null(arec)) {
        return te;
      } else if (!al_is_null(al_at_c<0>(arec))) {
        return nullptr;
      } else {
        return xae_t12s_resolve(al_at_c<1>(arec), smap, tpset, al_fx_sub(depth, int64_t{1}));
      }
    }
  } else if (al_is_pair(te) &&
    al_truthy(xae_t12s_nm(al_head(te))) &&
    al_truthy(xae_case_proper_p(te)) &&
    (!al_truthy(xae_sym_bang_p(al_head(te))))) {
    const auto s = xae_t12s_nm(al_head(te));
    const auto arec = al_if(al_has(tpset, s), [&]() { return nullptr; }, [&]() { return xae_lookup_alias(s, smap); });
    if (al_is_null(arec)) {
      return te;
    } else if (!(xae_proper_list_len_loop(al_at_c<0>(arec), int64_t{0}) == xae_proper_list_len_loop(al_tail(te), int64_t{0}))) {
      return nullptr;
    } else {
      return xae_t12s_resolve(
        xae_t12s_subst(
          al_at_c<1>(arec),
          xae_t12s_sub_map(al_at_c<0>(arec), al_tail(te), AlMap{})
        ),
        smap,
        tpset,
        al_fx_sub(depth, int64_t{1})
      );
    }
  } else {
    return te;
  }
}

/// Resolves every member of a type list (an unresolvable member stays nil, so the list is not all singletons).
[[nodiscard]] AlVal xae_t12s_resolve_all(auto xs, auto smap, auto tpset, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    return xae_t12s_resolve_all(
      al_tail(xs),
      smap,
      tpset,
      al_cons(xae_t12s_resolve(al_head(xs), smap, tpset, int64_t{32}), acc)
    );
  }
}

/// Static type of a surface annotation in a declaration scope (`tpset` holds the header's type parameters).
[[nodiscard]] AlVal xae_t12s_decl_sty(auto texpr, auto smap, auto tpset) {
  return xae_t12s_ety_sty(texpr, smap, tpset);
}

/// Tail-recursively push reversed elements of XS onto STK with space separators for O(N) O(1)-stack formatting.
// local
[[nodiscard]] AlVal xae_t12s_fmt_push_rev(auto rxs, auto stk) {
  if (!al_is_pair(rxs)) {
    return stk;
  } else {
    const auto s1 = al_cons(al_cons(int64_t{1}, al_head(rxs)), stk);
    const auto s2 = al_if(al_is_pair(al_tail(rxs)), [&]() { return al_cons(al_cons(int64_t{0}, " "), s1); }, [&]() { return s1; });
    return xae_t12s_fmt_push_rev(al_tail(rxs), s2);
  }
}

/// Iterative O(N) chunk builder for `xae-t12s-fmt`: work items are `(0 . literal-str)` or `(1 . type-expr)`.
// local
[[nodiscard]] std::string xae_t12s_fmt_work(auto stk, auto acc) {
  if (!al_is_pair(stk)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto item = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_head(item) == int64_t{0}) {
      return xae_t12s_fmt_work(rem, al_cons(al_tail(item), acc));
    } else {
      const auto t0 = al_tail(item);
      if (al_truthy(xae_t12_quote_type_p(t0))) {
        return xae_t12s_fmt_work(
          rem,
          al_cons(al_string_downcase(xae_format_sexp(al_head(al_tail(t0)))), al_cons("'", acc))
        );
      } else if (al_is_sym(t0)) {
        const auto s = [&]() -> AlVal {
          if (al_is_null(t0)) {
            return "nil";
          } else {
            const auto d = al_string_downcase(al_str(t0));
            if (al_equal(d, "!pure")) {
              return "()";
            } else {
              return d;
            }
          }
        }();
        return xae_t12s_fmt_work(rem, al_cons(s, acc));
      } else if (!(al_is_pair(t0) && al_truthy(xae_case_proper_p(t0)))) {
        return xae_t12s_fmt_work(rem, al_cons(al_string_downcase(xae_format_sexp(t0)), acc));
      } else if (al_equal(xae_t12s_hd(t0), "fn") &&
        (xae_proper_list_len_loop(t0, int64_t{0}) == int64_t{4}) &&
        xae_t12s_pure_eff_p(al_nth(int64_t{3}, t0))) {
        return xae_t12s_fmt_work(
          xae_t12s_fmt_push_rev(
            al_list(al_nth(int64_t{2}, t0), al_head(al_tail(t0)), al_head(t0)),
            al_cons(al_cons(int64_t{0}, ")"), rem)
          ),
          al_cons("(", acc)
        );
      } else {
        return xae_t12s_fmt_work(
          xae_t12s_fmt_push_rev(al_reverse(t0), al_cons(al_cons(int64_t{0}, ")"), rem)),
          al_cons("(", acc)
        );
      }
    }
  }
}

/// Space-separated display of a list of type expressions.
[[nodiscard]] std::string xae_t12s_fmt_list(auto xs, std::string acc) {
  const auto joined = xae_t12s_fmt_work(xae_t12s_fmt_push_rev(al_reverse(xs), nullptr), nullptr);
  if (al_equal(acc, "")) {
    return joined;
  } else if (al_equal(joined, "")) {
    return acc;
  } else {
    return al_cat(acc, " ", joined);
  }
}

/// True for an effect clause that constrains nothing (`!pure` or `()`), which the compiler's display omits.
[[nodiscard]] bool xae_t12s_pure_eff_p(auto x) {
  return (al_is_null(x) || al_equal(xae_t12s_nm(x), "!pure"));
}

/// Compiler-style display of a type expression: lowercase names, `'s` singletons, `()` for a `!pure` effect
/// argument and no effect clause on a pure `fn` type, so diagnostics read like the compiler's.
[[nodiscard]] std::string xae_t12s_fmt(auto t0) {
  return xae_t12s_fmt_work(al_list(al_cons(int64_t{1}, t0)), nullptr);
}

/// Lazily format a `'bare` display slot (string or deferred `(vec . elem-ast)`).
// local
[[nodiscard]] std::string xae_t12s_bare_disp(auto d) {
  if (al_is_str(d)) {
    return al_narrow<std::string>(d);
  } else {
    return al_cat("(vec ", xae_t12s_fmt(al_tail(d)), ")");
  }
}

/// Lazily format a `'vn` element display slot (nil, string, or deferred `(raw . elem-ast)`).
// local
[[nodiscard]] AlVal xae_t12s_vn_edisp(auto d) {
  if (al_is_null(d)) {
    return nullptr;
  } else if (al_is_str(d)) {
    return d;
  } else {
    return xae_t12s_fmt(al_tail(d));
  }
}

/// Display of one length slot: a count, a rigid parameter name, or `_` for an unbound flexible one.
[[nodiscard]] std::string xae_t12s_len_disp(auto l) {
  if (al_is_null(l)) {
    return "_";
  } else if (al_is_str(l)) {
    return al_narrow<std::string>(l);
  } else {
    return al_str(l);
  }
}

/// Display of a length-indexed vector type with an explicit length slot.
[[nodiscard]] std::string xae_t12s_vn_disp(auto s, auto l) {
  const auto ed = xae_t12s_vn_edisp(al_at_c<2>(s));
  if (al_is_null(ed)) {
    return al_cat("(", al_at_c<1>(s), " ", xae_t12s_len_disp(l), ")");
  } else {
    return al_cat("(", al_at_c<1>(s), " ", ed, " ", xae_t12s_len_disp(l), ")");
  }
}

/// Display of a closed singleton member list: `'get` for one member, `(or 'get 'post)` for several.
[[nodiscard]] std::string xae_t12s_syms_disp(auto ms) {
  if (al_is_null(al_tail(ms))) {
    return al_cat("'", al_head(ms));
  } else {
    return al_cat("(or", xae_t12s_syms_join(ms, ""), ")");
  }
}

/// Collect ` 'member` chunks in O(N) time for `xae-t12s-syms-join`.
// local
[[nodiscard]] AlVal xae_t12s_syms_parts(auto ms, auto acc) {
  if (!al_is_pair(ms)) {
    return al_reverse(acc);
  } else {
    return xae_t12s_syms_parts(al_tail(ms), al_cons(al_head(ms), al_cons(" '", acc)));
  }
}

/// Appends ` 'member` for every singleton member.
[[nodiscard]] std::string xae_t12s_syms_join(auto ms, std::string acc) {
  if (!al_is_pair(ms)) {
    return acc;
  } else {
    return al_cat(acc, al_bytes_concat(xae_t12s_syms_parts(ms, nullptr)));
  }
}

/// Compiler-style display of a static type record.
[[nodiscard]] std::string xae_t12s_disp(auto s) {
  const auto tg = xae_t12s_tag(s);
  if (al_eq(tg, al_sym("sym"))) {
    return "sym";
  } else if (al_eq(tg, al_sym("syms"))) {
    return xae_t12s_syms_disp(al_at_c<1>(s));
  } else if (al_eq(tg, al_sym("vn"))) {
    return xae_t12s_vn_disp(s, al_at_c<3>(s));
  } else if (al_eq(tg, al_sym("bare"))) {
    return xae_t12s_bare_disp(al_at_c<1>(s));
  } else if (al_eq(tg, al_sym("pid"))) {
    return al_cat("(pid ", xae_t12s_disp(al_at_c<1>(s)), ")");
  } else if (al_eq(tg, al_sym("lst"))) {
    return al_cat("(list ", xae_t12s_disp(al_at_c<1>(s)), ")");
  } else {
    return "any";
  }
}

/// Display of the source type when it cannot flow into closed singleton members `tms`, or nil when it flows (or
/// is unknown): a plain `sym` never narrows to a singleton, and a set with an extra member is refused whole.
[[nodiscard]] AlVal xae_t12s_sym_bad(auto tms, auto s) {
  const auto tg = xae_t12s_tag(s);
  if (al_eq(tg, al_sym("sym"))) {
    return "sym";
  } else if (al_eq(tg, al_sym("syms")) && (!(xae_t12s_subset_p(al_at_c<1>(s), tms)))) {
    return xae_t12s_disp(s);
  } else {
    return nullptr;
  }
}

/// Join of two branch types: equal types stay, two singleton sets form their union, a singleton set and `sym`
/// widen to `sym`, and two nominal effect types of one struct (or two function references) union their effect lower
/// bounds, as the compiler's covariant effect join does; every other pairing is unknown.
[[nodiscard]] AlVal xae_t12s_join(auto a, auto b) {
  const auto ta = xae_t12s_tag(a);
  const auto tb = xae_t12s_tag(b);
  if (al_is_null(ta) || al_is_null(tb)) {
    return nullptr;
  } else if (al_equal(a, b)) {
    return a;
  } else if (al_eq(ta, al_sym("bare")) &&
    al_eq(tb, al_sym("bare")) &&
    al_equal(al_at_c<2>(a), al_at_c<2>(b)) &&
    al_equal(xae_t12s_bare_disp(al_at_c<1>(a)), xae_t12s_bare_disp(al_at_c<1>(b)))) {
    return a;
  } else if (al_eq(ta, al_sym("syms")) && al_eq(tb, al_sym("syms"))) {
    return std::vector<AlVal>{
      al_sym("syms"),
      xae_t12s_uniq(al_append(al_at_c<1>(a), al_at_c<1>(b)), nullptr),
    };
  } else if (al_eq(ta, al_sym("syms")) && al_eq(tb, al_sym("sym"))) {
    return b;
  } else if (al_eq(ta, al_sym("sym")) && al_eq(tb, al_sym("syms"))) {
    return a;
  } else if (al_eq(ta, al_sym("nom")) &&
    al_eq(tb, al_sym("nom")) &&
    al_equal(al_at_c<1>(a), al_at_c<1>(b))) {
    return std::vector<AlVal>{
      al_sym("nom"),
      al_at_c<1>(a),
      xae_t12e_union(al_at_c<2>(a), al_at_c<2>(b)),
    };
  } else if (al_eq(ta, al_sym("fnref")) && al_eq(tb, al_sym("fnref"))) {
    return std::vector<AlVal>{al_sym("fnref"), xae_t12e_union(al_at_c<1>(a), al_at_c<1>(b))};
  } else {
    return nullptr;
  }
}

/// True when a type mentions a header length parameter by name (as opposed to a literal count) anywhere.
[[nodiscard]] bool xae_t12s_has_var_p(auto s) {
  const auto tg = xae_t12s_tag(s);
  if (al_eq(tg, al_sym("vn"))) {
    return al_is_str(al_at_c<3>(s));
  } else if (al_eq(tg, al_sym("pid")) || al_eq(tg, al_sym("lst"))) {
    return xae_t12s_has_var_p(al_at_c<1>(s));
  } else {
    return false;
  }
}

/// Length-mismatch clause the compiler appends to an argument error (`length mismatch: n vs 2` when a rigid
/// parameter is involved, `vector length mismatch: expected 2, got 3` for two counts).
[[nodiscard]] std::string xae_t12s_len_msg(auto want, auto got) {
  if (al_is_str(want) || al_is_str(got)) {
    return al_cat("length mismatch: ", xae_t12s_len_disp(want), " vs ", xae_t12s_len_disp(got));
  } else {
    return al_cat("vector length mismatch: expected ", xae_t12s_len_disp(want), ", got ", xae_t12s_len_disp(got));
  }
}

/// Flow of one argument type `s` into length-indexed parameter `p` under the call's flexible length bindings.
/// Returns (values error-text-or-nil bindings): an unindexed vector of the same kind is refused, and a length
/// that disagrees with the parameter's literal or already-bound flexible length is a mismatch.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12s_vn_arg(auto p, auto s, auto binds) {
  const auto tg = xae_t12s_tag(s);
  const auto pl = al_at_c<3>(p);
  if (al_eq(tg, al_sym("bare")) && al_equal(al_at_c<2>(s), al_at_c<1>(p))) {
    return std::make_tuple(al_cat("expected ", xae_t12s_vn_disp(
      p,
      al_if(al_is_str(pl), [&]() { return al_get(binds, pl); }, [&]() { return pl; })
    ), ", got ", xae_t12s_bare_disp(al_at_c<1>(s))), binds);
  } else if (al_eq(tg, al_sym("vn")) && al_equal(al_at_c<1>(s), al_at_c<1>(p))) {
    const auto cur = al_if(al_is_str(pl), [&]() { return al_get(binds, pl); }, [&]() { return pl; });
    const auto sl = al_at_c<3>(s);
    if (al_is_null(cur)) {
      return std::make_tuple(nullptr, al_put(binds, pl, sl));
    } else if (al_equal(cur, sl)) {
      return std::make_tuple(nullptr, binds);
    } else {
      return std::make_tuple(al_cat("expected ", xae_t12s_vn_disp(p, cur), ", got ", xae_t12s_disp(s), "; ", xae_t12s_len_msg(cur, sl)), binds);
    }
  } else {
    return std::make_tuple(nullptr, binds);
  }
}

/// Error text when a returned type `s` cannot flow into declared return type `r`, else nil. Inside its own
/// definition a length parameter is rigid, so only the identical length (or count) is accepted.
[[nodiscard]] AlVal xae_t12s_ret_bad(auto r, auto s) {
  const auto tr = xae_t12s_tag(r);
  const auto ts = xae_t12s_tag(s);
  if (al_eq(tr, al_sym("syms"))) {
    const auto bad = xae_t12s_sym_bad(al_at_c<1>(r), s);
    if (al_is_null(bad)) {
      return nullptr;
    } else {
      return al_cat("expected ", xae_t12s_disp(r), ", got ", bad);
    }
  } else if (!(al_eq(tr, al_sym("vn")))) {
    return nullptr;
  } else if (al_eq(ts, al_sym("bare")) && al_equal(al_at_c<2>(s), al_at_c<1>(r))) {
    return al_cat("expected ", xae_t12s_disp(r), ", got ", xae_t12s_bare_disp(al_at_c<1>(s)));
  } else if (al_eq(ts, al_sym("vn")) &&
    al_equal(al_at_c<1>(s), al_at_c<1>(r)) &&
    (!(al_equal(al_at_c<3>(s), al_at_c<3>(r))))) {
    return al_cat("expected ", xae_t12s_disp(r), ", got ", xae_t12s_disp(s));
  } else {
    return nullptr;
  }
}

/// True when a parameter list is not a fixed positional list (an `&rest`-style marker or a dotted tail), so
/// positional argument checks are skipped for it.
[[nodiscard]] bool xae_t12s_variadic_p(auto ps) {
  if (al_is_null(ps)) {
    return false;
  } else if (!al_is_pair(ps)) {
    return true;
  } else if (al_is_sym(al_head(ps)) &&
    (!al_is_null(al_head(ps))) &&
    (al_len(al_str(al_head(ps))) > int64_t{0}) &&
    (al_at_c<0>(al_str(al_head(ps))) == int64_t{38})) {
    return true;
  } else {
    return xae_t12s_variadic_p(al_tail(ps));
  }
}

/// Static types of a parameter list's annotations in positional order (nil for an untyped parameter).
[[nodiscard]] AlVal xae_t12s_param_stys(auto ps, auto smap, auto tpset, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    return xae_t12s_param_stys(
      al_tail(ps),
      smap,
      tpset,
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return xae_t12s_decl_sty(al_head(al_tail(p)), smap, tpset); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Declared return annotation following `->` at the head of a definition tail, or nil.
[[nodiscard]] AlVal xae_t12s_ret_texpr(auto rest) {
  if (al_is_pair(rest) &&
    al_equal(xae_t12s_nm(al_head(rest)), "->") &&
    al_is_pair(al_tail(rest))) {
    return al_head(al_tail(rest));
  } else {
    return nullptr;
  }
}

/// Static type of a declared return annotation. The evaluator reads a 2-element `(T pred)` whose second element
/// is a predicate (it mentions `result` or has a predicate head) as a return contract, not a type application,
/// so such an annotation is left unknown here; nil when absent.
[[nodiscard]] AlVal xae_t12s_ret_sty(auto rt, auto smap, auto tpset) {
  if (al_is_null(rt) || xae_t12s_ret_contract_p(rt)) {
    return nullptr;
  } else {
    return xae_t12s_decl_sty(rt, smap, tpset);
  }
}

/// True for a 2-element return annotation the evaluator reads as a `(T pred)` return contract.
[[nodiscard]] bool xae_t12s_ret_contract_p(auto rt) {
  return (al_is_pair(rt) &&
    (xae_proper_list_len_loop(rt, int64_t{0}) == int64_t{2}) &&
    (al_equal(xae_t12s_nm(al_head(al_tail(rt))), "result") ||
      (al_is_pair(al_head(al_tail(rt))) &&
        (al_truthy(xae_ret_mentions_result_p(al_head(al_tail(rt)))) ||
          al_truthy(xae_ret_pred_head_p(al_head(al_tail(rt))))))));
}

/// Signature record #(tpset param-types return-type arity raw-param-annotations) of one top-level definition, or
/// `dup` for a definition whose parameter list is not positional.
[[nodiscard]] AlVal xae_t12s_sig(auto f, auto smap) {
  const auto hinfo = xae_parse_fn_hdr(al_head(al_tail(f)));
  const auto tpset = al_at_c<2>(hinfo);
  const auto ps = al_nth(int64_t{2}, f);
  const auto rt = xae_t12s_ret_texpr(al_tail(al_tail(al_tail(f))));
  if (xae_t12s_variadic_p(ps)) {
    return al_sym("dup");
  } else {
    return std::vector<AlVal>{
      tpset,
      xae_t12s_param_stys(ps, smap, tpset, nullptr),
      xae_t12s_ret_sty(rt, smap, tpset),
      xae_proper_list_len_loop(ps, int64_t{0}),
      xae_t12_raw_param_tys(ps, nullptr),
    };
  }
}

/// True for the four function definition heads.
[[nodiscard]] bool xae_t12s_def_head_p(auto hn) {
  return (al_equal(hn, "def") ||
    al_equal(hn, "def-") ||
    al_equal(hn, "defun") ||
    al_equal(hn, "defun-local"));
}

/// Name a definition form binds, or nil when its header is malformed.
[[nodiscard]] AlVal xae_t12s_def_name(auto f) {
  if (al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
    const auto h = al_head(al_tail(f));
    if (al_truthy(xae_t12s_nm(h))) {
      return xae_t12s_nm(h);
    } else if (al_is_pair(h)) {
      return xae_t12s_nm(al_head(h));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Counts every definition name anywhere in the program (nested bodies, `impl` blocks and data included), so a
/// name bound more than once is never checked against one of its signatures.
[[nodiscard]] AlVal xae_t12s_count_defs(auto stk, auto acc) {
  if (!al_is_pair(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(x)) {
      return xae_t12s_count_defs(rem, acc);
    } else if (xae_t12s_def_head_p(xae_t12s_hd(x)) && (!al_is_null(xae_t12s_def_name(x)))) {
      const auto nm = xae_t12s_def_name(x);
      return xae_t12s_count_defs(
        al_cons(al_tail(x), rem),
        al_put(acc, nm, al_fx_add(int64_t{1}, al_map_get_or(acc, nm, int64_t{0})))
      );
    } else if (al_equal(xae_t12s_hd(x), "data") && al_is_pair(al_tail(x))) {
      return xae_t12s_count_defs(rem, xae_t12s_count_variants(al_tail(al_tail(x)), acc));
    } else {
      return xae_t12s_count_defs(al_cons(al_head(x), al_cons(al_tail(x), rem)), acc);
    }
  }
}

/// Counts the constructor name of every variant of a `data` form like a definition, so a struct constructor
/// signature never stands in for a same-named ADT constructor.
[[nodiscard]] AlVal xae_t12s_count_variants(auto vs, auto acc) {
  if (!al_is_pair(vs)) {
    return acc;
  } else {
    const auto nm = al_if(al_is_pair(al_head(vs)), [&]() { return xae_t12s_nm(al_head(al_head(vs))); }, [&]() { return xae_t12s_nm(al_head(vs)); });
    return xae_t12s_count_variants(
      al_tail(vs),
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_put(acc, nm, al_fx_add(int64_t{1}, al_map_get_or(acc, nm, int64_t{0}))); })
    );
  }
}

/// Collects the signature of every top-level definition (inside `progn`, `module` and `__xa_mod_top` wrappers).
[[nodiscard]] AlVal xae_t12s_collect(auto forms, auto smap, auto counts, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto hn = xae_t12s_hd(f);
    if ((al_equal(hn, "progn") || al_equal(hn, "module")) && al_truthy(xae_case_proper_p(f))) {
      return xae_t12s_collect(
        al_tail(forms),
        smap,
        counts,
        xae_t12s_collect(al_tail(f), smap, counts, acc)
      );
    } else if (al_equal(hn, "__xa_mod_top") && (xae_proper_list_len_loop(f, int64_t{0}) >= int64_t{3})) {
      return xae_t12s_collect(
        al_tail(forms),
        smap,
        counts,
        xae_t12s_collect(al_list(al_nth(int64_t{2}, f)), smap, counts, acc)
      );
    } else if (xae_t12s_def_head_p(hn) && (!al_is_null(xae_t12s_def_name(f)))) {
      const auto nm = xae_t12s_def_name(f);
      return xae_t12s_collect(
        al_tail(forms),
        smap,
        counts,
        al_put(acc, nm, al_if((al_map_get_or(counts, nm, int64_t{0}) > int64_t{1}), [&]() { return al_sym("dup"); }, [&]() { return xae_t12s_sig(f, smap); }))
      );
    } else {
      return xae_t12s_collect(al_tail(forms), smap, counts, acc);
    }
  }
}

/// Context record: #(enclosing-function-name-or-nil tpset fsigs smap def-counts effmap). A nil name (top-level code) disables checks.
[[nodiscard]] AlVal xae_t12s_cx_fn(auto cx) {
  return al_at_c<0>(cx);
}

/// Header type parameters in scope.
[[nodiscard]] AlVal xae_t12s_cx_tps(auto cx) {
  return al_at_c<1>(cx);
}

/// Collected top-level signatures.
[[nodiscard]] AlVal xae_t12s_cx_sigs(auto cx) {
  return al_at_c<2>(cx);
}

/// Declaration map for alias expansion.
[[nodiscard]] AlVal xae_t12s_cx_smap(auto cx) {
  return al_at_c<3>(cx);
}

/// Definition name -> number of definitions of that name anywhere in the program.
[[nodiscard]] AlVal xae_t12s_cx_counts(auto cx) {
  return al_at_c<4>(cx);
}

/// Top-level function name -> lower bound on the effects its body performs (`xa_eval_t12e.aln`).
[[nodiscard]] AlVal xae_t12s_cx_effmap(auto cx) {
  return al_at_c<5>(cx);
}

/// Usable signature of an unshadowed call head with `argc` arguments, or nil.
[[nodiscard]] AlVal xae_t12s_call_sig(auto hn, auto args, auto env, auto cx) {
  if (al_has(env, hn)) {
    return nullptr;
  } else {
    const auto sig = al_get(xae_t12s_cx_sigs(cx), hn);
    if (al_is_vec(sig) && (al_at_c<3>(sig) == xae_proper_list_len_loop(args, int64_t{0}))) {
      return sig;
    } else {
      return nullptr;
    }
  }
}

/// True when an unshadowed builtin head is in effect: no local binding and no user definition of that name.
[[nodiscard]] bool xae_t12s_bi_p(auto hn, auto env, auto cx) {
  return ((!(al_has(env, hn))) && (!(al_has(xae_t12s_cx_sigs(cx), hn))));
}

/// Element count of a literal list argument (`nil`, `'(...)`, an unshadowed `(list ...)`), mirroring the
/// compiler's `xa-gtyp-lit-list-len`, or nil.
[[nodiscard]] AlVal xae_t12s_lit_list_len(auto x, auto env, auto cx) {
  if (al_is_null(x)) {
    return int64_t{0};
  } else if (!al_is_pair(x)) {
    return nullptr;
  } else if (al_truthy(xae_t12_quote_type_p(x))) {
    const auto q = al_head(al_tail(x));
    if (al_is_null(q)) {
      return int64_t{0};
    } else if (al_is_pair(q) && al_truthy(xae_case_proper_p(q))) {
      return xae_proper_list_len_loop(q, int64_t{0});
    } else {
      return nullptr;
    }
  } else if (al_equal(xae_t12s_hd(x), "list") &&
    al_truthy(xae_case_proper_p(x)) &&
    xae_t12s_bi_p("list", env, cx)) {
    return xae_proper_list_len_loop(al_tail(x), int64_t{0});
  } else {
    return nullptr;
  }
}

/// Packed kind constructed by a 1-argument `<kind>-from-list`, or nil.
[[nodiscard]] AlVal xae_t12s_fromlist_kind(std::string hn) {
  const auto n = al_len(hn);
  if ((n > int64_t{10}) &&
    al_equal(al_sub(hn, al_fx_sub(n, int64_t{10}), n), "-from-list") &&
    al_truthy(xae_typed_vec_head_p(al_sub(hn, int64_t{0}, al_fx_sub(n, int64_t{10}))))) {
    return al_sub(hn, int64_t{0}, al_fx_sub(n, int64_t{10}));
  } else {
    return nullptr;
  }
}

/// Packed kind constructed by a 2-argument `<kind>-make`, or nil.
[[nodiscard]] AlVal xae_t12s_make_kind(std::string hn) {
  const auto n = al_len(hn);
  if ((n > int64_t{5}) &&
    al_equal(al_sub(hn, al_fx_sub(n, int64_t{5}), n), "-make") &&
    al_truthy(xae_typed_vec_head_p(al_sub(hn, int64_t{0}, al_fx_sub(n, int64_t{5}))))) {
    return al_sub(hn, int64_t{0}, al_fx_sub(n, int64_t{5}));
  } else {
    return nullptr;
  }
}

/// Packed kind of a length-preserving elementwise builtin, whose result has its first argument's length.
[[nodiscard]] AlVal xae_t12s_keeplen_kind(std::string hn) {
  if (al_equal(hn, "f64-vec-add") ||
    al_equal(hn, "f64-vec-mul") ||
    al_equal(hn, "f64-vec-scale")) {
    return "f64-vec";
  } else if (al_equal(hn, "f32-vec-add") || al_equal(hn, "f32-vec-scale")) {
    return "f32-vec";
  } else if (al_equal(hn, "i32-vec-add")) {
    return "i32-vec";
  } else {
    return nullptr;
  }
}

/// Type of a packed-vector builtin result: a literal length infers `(kind N)`, a non-literal one the unindexed
/// kind, and an elementwise op keeps its first argument's length; nil for every other call.
[[nodiscard]] AlVal xae_t12s_packed_sty(auto hn, auto args, auto env, auto cx) {
  const auto n = xae_proper_list_len_loop(args, int64_t{0});
  const auto fk = xae_t12s_fromlist_kind(al_narrow<std::string>(hn));
  const auto mk = xae_t12s_make_kind(al_narrow<std::string>(hn));
  const auto kk = xae_t12s_keeplen_kind(al_narrow<std::string>(hn));
  if ((!al_is_null(fk)) && (n == int64_t{1})) {
    const auto l = xae_t12s_lit_list_len(al_head(args), env, cx);
    if ((!al_is_null(l)) && (l <= int64_t{1048576})) {
      return std::vector<AlVal>{al_sym("vn"), fk, nullptr, l};
    } else {
      return std::vector<AlVal>{al_sym("bare"), fk, fk};
    }
  } else if ((!al_is_null(mk)) && (n == int64_t{2})) {
    const auto l = al_head(args);
    if (al_is_int(l) && (!al_is_f64(l)) && (l >= int64_t{0}) && (l <= int64_t{1048576})) {
      return std::vector<AlVal>{al_sym("vn"), mk, nullptr, l};
    } else if (al_truthy(xae_t21_maybe_len_expr_p(l))) {
      return nullptr;
    } else {
      return std::vector<AlVal>{al_sym("bare"), mk, mk};
    }
  } else if ((!al_is_null(kk)) && (n == int64_t{2})) {
    const auto s0 = xae_t12s_sty(al_head(args), env, cx);
    if (al_eq(xae_t12s_tag(s0), al_sym("vn")) && al_equal(al_at_c<1>(s0), kk)) {
      return std::vector<AlVal>{al_sym("vn"), kk, nullptr, al_at_c<3>(s0)};
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Flexible length bindings a call establishes, ignoring mismatches (the walker reports those).
[[nodiscard]] AlVal xae_t12s_call_binds(auto pstys, auto args, auto env, auto cx, auto binds) {
  if ((!al_is_pair(pstys)) || (!al_is_pair(args))) {
    return binds;
  } else {
    const auto p = al_head(pstys);
    if (al_eq(xae_t12s_tag(p), al_sym("vn"))) {
      const auto [_err, b2] = xae_t12s_vn_arg(p, xae_t12s_sty(al_head(args), env, cx), binds);
      return xae_t12s_call_binds(al_tail(pstys), al_tail(args), env, cx, b2);
    } else {
      return xae_t12s_call_binds(al_tail(pstys), al_tail(args), env, cx, binds);
    }
  }
}

/// Result type of a call to a user definition: its declared return type, with a returned length parameter
/// resolved through the call's bindings; a type that still mentions a parameter is unknown, and so is a declared
/// `any` result (the compiler types such a call from the definition's body, not as gradual `any`).
[[nodiscard]] AlVal xae_t12s_call_ret(auto sig, auto args, auto env, auto cx) {
  const auto r = al_at_c<2>(sig);
  if (al_eq(xae_t12s_tag(r), al_sym("any"))) {
    return nullptr;
  } else if (!xae_t12s_has_var_p(r)) {
    return r;
  } else if (al_eq(xae_t12s_tag(r), al_sym("vn")) && al_is_str(al_at_c<3>(r))) {
    const auto l = al_get(xae_t12s_call_binds(al_at_c<1>(sig), args, env, cx, AlMap{}), al_at_c<3>(r));
    if (al_is_null(l)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{al_sym("vn"), al_at_c<1>(r), al_at_c<2>(r), l};
    }
  } else {
    return nullptr;
  }
}

/// Common element type of a homogeneous `(list ...)` literal, or nil when any element differs or is unknown: the
/// compiler keeps a heterogeneous literal's element types positionally, so `car` of one is its FIRST element's
/// type, never a join of all of them.
[[nodiscard]] AlVal xae_t12s_join_all(auto xs, auto env, auto cx, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_equal(acc, xae_t12s_sty(al_head(xs), env, cx))) {
    return xae_t12s_join_all(al_tail(xs), env, cx, acc);
  } else {
    return nullptr;
  }
}

/// Last element of a non-empty proper list.
[[nodiscard]] AlVal xae_t12s_last(auto xs) {
  if (al_is_pair(al_tail(xs))) {
    return xae_t12s_last(al_tail(xs));
  } else {
    return al_head(xs);
  }
}

/// Static type of a compound expression with an unshadowed symbol head.
[[nodiscard]] AlVal xae_t12s_sty_form(std::string hn, auto args, auto env, auto cx) {
  const auto sig = xae_t12s_call_sig(hn, args, env, cx);
  if (!al_is_null(sig)) {
    return xae_t12s_call_ret(sig, args, env, cx);
  } else if (al_has(xae_t12s_cx_sigs(cx), hn)) {
    return nullptr;
  } else if (al_equal(hn, "if")) {
    if (al_is_pair(args) && al_is_pair(al_tail(args)) && al_is_pair(al_tail(al_tail(args)))) {
      return xae_t12s_join(
        xae_t12s_sty(al_head(al_tail(args)), xae_t12s_narrow(al_head(args), true, env, cx), cx),
        xae_t12s_sty(
          al_nth(int64_t{2}, args),
          xae_t12s_narrow(al_head(args), false, env, cx),
          cx
        )
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "progn")) {
    if (al_is_pair(args)) {
      return xae_t12s_sty(xae_t12s_last(args), env, cx);
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "cond")) {
    return xae_t12s_cond_sty(args, env, cx, nullptr);
  } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
    if (al_is_pair(args) && al_is_pair(al_tail(args))) {
      return xae_t12s_sty(
        xae_t12s_last(al_tail(args)),
        xae_t12s_let_env(hn, al_head(args), env, cx),
        cx
      );
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "list") && al_is_pair(args)) {
    const auto l = xae_t12s_wrap(
      al_sym("lst"),
      xae_t12s_join_all(al_tail(args), env, cx, xae_t12s_sty(al_head(args), env, cx))
    );
    if (al_is_null(l)) {
      return xae_t12e_lit_sty(hn, args, env, cx);
    } else {
      return l;
    }
  } else if (al_equal(hn, "car") && al_is_pair(args) && al_is_null(al_tail(args))) {
    const auto s = xae_t12s_sty(al_head(args), env, cx);
    if (al_eq(xae_t12s_tag(s), al_sym("lst"))) {
      return al_at_c<1>(s);
    } else {
      return nullptr;
    }
  } else if (al_equal(hn, "lambda")) {
    return xae_t12e_lambda_sty(args, env, cx);
  } else if (al_equal(hn, "vec")) {
    return xae_t12e_lit_sty(hn, args, env, cx);
  } else {
    const auto c = xae_t12e_ctor_sty(hn, args, env, cx);
    if (al_is_null(c)) {
      return xae_t12s_packed_sty(hn, args, env, cx);
    } else {
      return c;
    }
  }
}

/// True for a `cond` test that always holds: an unshadowed `t` or `else`, or a number or string literal.
[[nodiscard]] bool xae_t12s_uncond_p(auto c, auto env) {
  return (al_is_int(c) ||
    al_is_str(c) ||
    ((al_eq(c, true) || al_equal(xae_t12s_nm(c), "t") || al_equal(xae_t12s_nm(c), "else")) &&
      (!(al_has(env, xae_t12s_nm(c))))));
}

/// Join of the returned arms of a `cond` up to its first unconditional clause, narrowing each arm by its test and
/// later arms by the negation of earlier ones; unknown when no unconditional clause ends it (the value may be nil).
[[nodiscard]] AlVal xae_t12s_cond_sty(auto cls, auto env, auto cx, auto acc) {
  if (!al_is_pair(cls)) {
    return nullptr;
  } else if (!(al_is_pair(al_head(cls)) && al_is_pair(al_tail(al_head(cls))))) {
    return nullptr;
  } else {
    const auto cl = al_head(cls);
    const auto s = xae_t12s_sty(
      xae_t12s_last(al_tail(cl)),
      xae_t12s_narrow(al_head(cl), true, env, cx),
      cx
    );
    const auto j = al_if(al_is_null(acc), [&]() { return s; }, [&]() { return xae_t12s_join(acc, s); });
    if (al_is_null(j)) {
      return nullptr;
    } else if (xae_t12s_uncond_p(al_head(cl), env)) {
      return j;
    } else {
      return xae_t12s_cond_sty(al_tail(cls), xae_t12s_narrow(al_head(cl), false, env, cx), cx, j);
    }
  }
}

/// Static type of an expression under scope `env` (lowercase name -> type or nil), or nil when unknown.
[[nodiscard]] AlVal xae_t12s_sty(auto e, auto env, auto cx) {
  if (al_is_sym(e)) {
    if (al_is_null(e)) {
      return nullptr;
    } else if (al_has(env, al_string_downcase(al_str(e)))) {
      return al_get(env, al_string_downcase(al_str(e)));
    } else {
      return xae_t12e_sym_sty(al_string_downcase(al_str(e)), cx);
    }
  } else if (!al_is_pair(e)) {
    return nullptr;
  } else if (al_truthy(xae_t12_quote_type_p(e)) && (!(al_has(env, "quote")))) {
    const auto s = xae_t12_singleton_name(e);
    if (al_is_null(s)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{al_sym("syms"), al_list(s)};
    }
  } else {
    const auto hn = xae_t12s_hd(e);
    if (al_is_null(hn) || al_has(env, hn)) {
      return nullptr;
    } else {
      return xae_t12s_sty_form(hn, al_tail(e), env, cx);
    }
  }
}

/// Forgets the static type of every scoped name an expression mentions (names it never binds are left alone),
/// the conservative fallback for a test this audit does not model: the compiler may narrow those names there.
[[nodiscard]] AlVal xae_t12s_drop_mentioned(auto stk, auto env) {
  if ((!al_is_pair(stk)) || (al_len(env) == int64_t{0})) {
    return env;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      const auto k = xae_t12s_nm(x);
      return xae_t12s_drop_mentioned(
        rem,
        al_if(((!al_is_null(k)) && (!(al_is_null(al_get(env, k))))), [&]() { return al_put(env, k, nullptr); }, [&]() { return env; })
      );
    } else if (al_is_pair(x)) {
      return xae_t12s_drop_mentioned(al_cons(al_head(x), al_cons(al_tail(x), rem)), env);
    } else if (al_is_vec(x)) {
      return xae_t12s_drop_mentioned(
        al_append(xae_vec_to_list(x, int64_t{0}, al_len(x), nullptr), rem),
        env
      );
    } else {
      return xae_t12s_drop_mentioned(rem, env);
    }
  }
}

/// Marks a scope as possibly unreachable: the compiler may prove a branch dead (its narrowed local becomes the
/// bottom type) and then accepts anything there, so every check under a marked scope is skipped. The key is a
/// string no source symbol can spell.
[[nodiscard]] AlVal xae_t12s_dead(auto env) {
  return al_put(env, " dead", true);
}

/// True when a scope is marked possibly unreachable.
[[nodiscard]] bool xae_t12s_dead_p(auto env) {
  return al_has(env, " dead");
}

/// True when an expression mentions any name bound in the local scope (a parameter or binder of any type).
[[nodiscard]] bool xae_t12s_mentions_local_p(auto stk, auto env) {
  if ((!al_is_pair(stk)) || (al_len(env) == int64_t{0})) {
    return false;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      if ((!al_is_null(x)) && al_has(env, al_string_downcase(al_str(x)))) {
        return true;
      } else {
        return xae_t12s_mentions_local_p(rem, env);
      }
    } else if (al_is_pair(x)) {
      return xae_t12s_mentions_local_p(al_cons(al_head(x), al_cons(al_tail(x), rem)), env);
    } else if (al_is_vec(x)) {
      return xae_t12s_mentions_local_p(
        al_append(xae_vec_to_list(x, int64_t{0}, al_len(x), nullptr), rem),
        env
      );
    } else {
      return xae_t12s_mentions_local_p(rem, env);
    }
  }
}

/// Narrowing of a local through `(eq x 's)` / `(equal x 's)`, mirroring the compiler's `xa-sym-narrow-eq`: the
/// true branch keeps only `'s`, the false branch drops it from a closed set, and a plain `sym` becomes `'s` on the
/// true branch only. A branch the test proves unreachable is marked dead, as is either branch of a test on a local
/// whose type this audit does not track (a nullable or otherwise unmodeled closed set may make it dead).
[[nodiscard]] AlVal xae_t12s_narrow_eq(auto c, bool pol, auto env) {
  const auto pr = xae_t12_eq_pair(al_tail(c));
  if (al_is_null(pr)) {
    if (xae_t12s_mentions_local_p(al_list(c), env)) {
      return xae_t12s_dead(env);
    } else {
      return env;
    }
  } else if (!(al_has(env, al_head(pr)))) {
    return env;
  } else {
    const auto k = al_head(pr);
    const auto nm = al_tail(pr);
    const auto ty = al_get(env, k);
    const auto tg = xae_t12s_tag(ty);
    if (al_is_null(ty)) {
      return xae_t12s_dead(env);
    } else if (al_eq(tg, al_sym("sym"))) {
      if (pol) {
        return al_put(env, k, std::vector<AlVal>{al_sym("syms"), al_list(nm)});
      } else {
        return env;
      }
    } else if (al_eq(tg, al_sym("syms")) && pol) {
      if (al_truthy(xae_t12_mem_p(nm, al_at_c<1>(ty)))) {
        return al_put(env, k, std::vector<AlVal>{al_sym("syms"), al_list(nm)});
      } else {
        return xae_t12s_dead(env);
      }
    } else if (al_eq(tg, al_sym("syms"))) {
      const auto rest = xae_t12_drop_mem(nm, al_at_c<1>(ty), nullptr);
      if (al_is_null(rest)) {
        return xae_t12s_dead(env);
      } else {
        return al_put(env, k, std::vector<AlVal>{al_sym("syms"), rest});
      }
    } else {
      return al_put(env, k, nullptr);
    }
  }
}

/// Comparison builtins: their result says nothing about any argument's type, so the compiler never narrows on them.
[[nodiscard]] bool xae_t12s_cmp_head_p(std::string hn) {
  return (al_equal(hn, "<") ||
    al_equal(hn, ">") ||
    al_equal(hn, "<=") ||
    al_equal(hn, ">=") ||
    al_equal(hn, "=") ||
    al_equal(hn, "fx<") ||
    al_equal(hn, "fx>") ||
    al_equal(hn, "fx<=") ||
    al_equal(hn, "fx>=") ||
    al_equal(hn, "fx=") ||
    al_equal(hn, "f64<") ||
    al_equal(hn, "f64>") ||
    al_equal(hn, "f64<=") ||
    al_equal(hn, "f64>=") ||
    al_equal(hn, "f64="));
}

/// True for a test the compiler cannot narrow on: a comparison, or a call to a local or user-defined function
/// (only builtin type predicates, `null`, equality and generated struct/ADT predicates narrow).
[[nodiscard]] bool xae_t12s_inert_test_p(std::string hn, auto env, auto cx) {
  return (al_has(env, hn) || al_has(xae_t12s_cx_sigs(cx), hn) || xae_t12s_cmp_head_p(hn));
}

/// Collect the proper prefix of `cs` in reverse order into `acc` without crashing on improper lists.
// local
[[nodiscard]] AlVal xae_t12s_rev_prefix(auto cs, auto acc) {
  if (!al_is_pair(cs)) {
    return acc;
  } else {
    return xae_t12s_rev_prefix(al_tail(cs), al_cons(al_head(cs), acc));
  }
}

/// Push reversed operand list `rcs` onto `stk` tagged with polarity `pol`.
// local
[[nodiscard]] AlVal xae_t12s_push_pol(auto rcs, bool pol, auto stk) {
  if (al_is_null(rcs)) {
    return stk;
  } else {
    return xae_t12s_push_pol(al_tail(rcs), pol, al_cons(al_cons(al_head(rcs), pol), stk));
  }
}

/// Explicit-stack worker narrowing a branch scope across `eq`/`equal`, `not`, `and`, `or`, and inert/constant tests.
// local
[[nodiscard]] AlVal xae_t12s_narrow_work(auto stk, auto env, auto cx) {
  if (al_is_null(stk) || xae_t12s_dead_p(env)) {
    return env;
  } else {
    const auto c = al_head(al_head(stk));
    const auto pol = al_tail(al_head(stk));
    const auto rest = al_tail(stk);
    const auto hn = xae_t12s_hd(c);
    if (al_is_null(c)) {
      return xae_t12s_narrow_work(
        rest,
        al_if(al_truthy(pol), [&]() { return xae_t12s_dead(env); }, [&]() { return env; }),
        cx
      );
    } else if (al_is_sym(c)) {
      return xae_t12s_narrow_work(
        rest,
        [&]() -> AlVal {
          if (al_has(env, al_string_downcase(al_str(c)))) {
            return xae_t12s_drop_mentioned(al_list(c), env);
          } else if (al_truthy(pol)) {
            return env;
          } else {
            return xae_t12s_dead(env);
          }
        }(),
        cx
      );
    } else if (!al_is_pair(c)) {
      return xae_t12s_narrow_work(
        rest,
        al_if(al_truthy(pol), [&]() { return env; }, [&]() { return xae_t12s_dead(env); }),
        cx
      );
    } else if (al_is_null(hn)) {
      return xae_t12s_narrow_work(rest, xae_t12s_dead(env), cx);
    } else if (xae_t12s_inert_test_p(hn, env, cx)) {
      return xae_t12s_narrow_work(rest, xae_t12s_drop_mentioned(al_list(c), env), cx);
    } else if (al_equal(hn, "eq") || al_equal(hn, "equal")) {
      return xae_t12s_narrow_work(rest, xae_t12s_narrow_eq(c, al_truthy(pol), env), cx);
    } else if (al_equal(hn, "not") && al_is_pair(al_tail(c)) && al_is_null(al_tail(al_tail(c)))) {
      return xae_t12s_narrow_work(
        al_cons(al_cons(al_head(al_tail(c)), (!al_truthy(pol))), rest),
        env,
        cx
      );
    } else if (al_equal(hn, "and") && al_truthy(pol)) {
      return xae_t12s_narrow_work(
        xae_t12s_push_pol(xae_t12s_rev_prefix(al_tail(c), nullptr), true, rest),
        env,
        cx
      );
    } else if (al_equal(hn, "or") && (!al_truthy(pol))) {
      return xae_t12s_narrow_work(
        xae_t12s_push_pol(xae_t12s_rev_prefix(al_tail(c), nullptr), false, rest),
        env,
        cx
      );
    } else if (xae_t12s_mentions_local_p(al_list(c), env)) {
      return xae_t12s_narrow_work(rest, xae_t12s_dead(env), cx);
    } else {
      return xae_t12s_narrow_work(rest, env, cx);
    }
  }
}

/// Scope of one branch of a test. `eq`/`equal` against a quoted symbol, `not`, a conjunction on its true branch
/// and a disjunction on its false branch are modeled; an inert test forgets the names it mentions; any other test
/// (a type predicate, `null`, a struct predicate, ...) that mentions a local may prove the branch dead, so the
/// branch is marked dead. A constant test marks its never-taken branch dead.
[[nodiscard]] AlVal xae_t12s_narrow(auto c, bool pol, auto env, auto cx) {
  if (xae_t12s_dead_p(env)) {
    return env;
  } else {
    return xae_t12s_narrow_work(al_list(al_cons(c, pol)), env, cx);
  }
}

/// Binds one parameter or typed binder: a bare name is unknown, `(x T ...)` takes its declared type.
[[nodiscard]] AlVal xae_t12s_bind_param(auto p, auto env, auto cx) {
  if (al_truthy(xae_t12s_nm(p))) {
    return al_put(env, xae_t12s_nm(p), nullptr);
  } else if (al_is_pair(p) && al_truthy(xae_t12s_nm(al_head(p))) && al_is_pair(al_tail(p))) {
    return al_put(env, xae_t12s_nm(al_head(p)), xae_t12s_decl_sty(al_head(al_tail(p)), xae_t12s_cx_smap(cx), xae_t12s_cx_tps(cx)));
  } else {
    return env;
  }
}

/// Scope of a definition's parameters: as `xae-t12s-bind-params`, except that a parameter of a positional parameter
/// list that is untyped or declared `any` is gradual `any` (the compiler types it so; a `let` binder or a return
/// annotated `any` keeps its initializer's type instead), which the effect-claim checks rely on.
[[nodiscard]] AlVal xae_t12s_bind_def_params(auto ps, auto env, auto cx) {
  if (xae_t12s_variadic_p(ps)) {
    return xae_t12s_bind_params(ps, env, cx);
  } else {
    return xae_t12s_bind_def_loop(ps, env, cx);
  }
}

/// Worker of `xae-t12s-bind-def-params`.
[[nodiscard]] AlVal xae_t12s_bind_def_loop(auto ps, auto env, auto cx) {
  if (!al_is_pair(ps)) {
    return env;
  } else if (al_truthy(xae_t12s_nm(al_head(ps)))) {
    return xae_t12s_bind_def_loop(
      al_tail(ps),
      al_put(env, xae_t12s_nm(al_head(ps)), std::vector<AlVal>{al_sym("any")}),
      cx
    );
  } else if (al_is_pair(al_head(ps)) &&
    al_truthy(xae_t12s_nm(al_head(al_head(ps)))) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_equal(xae_t12s_nm(
      xae_t12s_resolve(
        al_head(al_tail(al_head(ps))),
        xae_t12s_cx_smap(cx),
        xae_t12s_cx_tps(cx),
        int64_t{32}
      )
    ), "any")) {
    return xae_t12s_bind_def_loop(
      al_tail(ps),
      al_put(env, xae_t12s_nm(al_head(al_head(ps))), std::vector<AlVal>{al_sym("any")}),
      cx
    );
  } else {
    return xae_t12s_bind_def_loop(al_tail(ps), xae_t12s_bind_param(al_head(ps), env, cx), cx);
  }
}

/// Extends a scope with every entry of a parameter or binder list.
[[nodiscard]] AlVal xae_t12s_bind_params(auto ps, auto env, auto cx) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    return xae_t12s_bind_params(al_tail(ps), xae_t12s_bind_param(al_head(ps), env, cx), cx);
  }
}

/// Type one `let` / `let*` binding gives its name: the declared type when annotated, else the initializer's
/// inferred type (the compiler infers an unannotated `let` binder from its initializer).
[[nodiscard]] AlVal xae_t12s_bnd_ty(auto b, auto ienv, auto cx) {
  const auto lhs = al_head(b);
  if (al_is_pair(lhs)) {
    if (al_is_pair(al_tail(lhs))) {
      return xae_t12s_decl_sty(al_head(al_tail(lhs)), xae_t12s_cx_smap(cx), xae_t12s_cx_tps(cx));
    } else {
      return nullptr;
    }
  } else if (al_is_pair(al_tail(b))) {
    return xae_t12s_sty(al_head(al_tail(b)), ienv, cx);
  } else {
    return nullptr;
  }
}

/// Name a `let` binding introduces, or nil.
[[nodiscard]] AlVal xae_t12s_bnd_name(auto b) {
  if (!al_is_pair(b)) {
    return xae_t12s_nm(b);
  } else if (al_is_pair(al_head(b))) {
    return xae_t12s_nm(al_head(al_head(b)));
  } else {
    return xae_t12s_nm(al_head(b));
  }
}

/// Scope after a `let` (parallel: initializers see `env0`) or `let*` (sequential) binding list.
[[nodiscard]] AlVal xae_t12s_let_env(auto hn, auto bnds, auto env, auto cx) {
  return xae_t12s_let_env_loop(al_equal(hn, "let*"), bnds, env, env, cx);
}

/// Accumulates `let` / `let*` bindings into `env`, typing each initializer in `env0` or the growing scope.
[[nodiscard]] AlVal xae_t12s_let_env_loop(bool seq, auto bnds, auto env0, auto env, auto cx) {
  if (!al_is_pair(bnds)) {
    return env;
  } else {
    const auto b = al_head(bnds);
    const auto nm = xae_t12s_bnd_name(b);
    return xae_t12s_let_env_loop(
      seq,
      al_tail(bnds),
      env0,
      al_if(al_is_null(nm), [&]() { return env; }, [&]() { return al_put(env, nm, al_if(al_is_pair(b), [&]() { return xae_t12s_bnd_ty(b, al_if(seq, [&]() { return env; }, [&]() { return env0; }), cx); }, [&]() { return nullptr; })); }),
      cx
    );
  }
}

/// Binds every symbol of a `match` pattern as an unknown local, so a pattern variable never resolves to an outer
/// binding or a top-level definition of the same name.
[[nodiscard]] AlVal xae_t12s_bind_all_syms(auto stk, auto env) {
  if (!al_is_pair(stk)) {
    return env;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      return xae_t12s_bind_all_syms(
        rem,
        al_if(al_is_null(x), [&]() { return env; }, [&]() { return al_put(env, al_string_downcase(al_str(x)), nullptr); })
      );
    } else if (al_is_pair(x)) {
      return xae_t12s_bind_all_syms(al_cons(al_head(x), al_cons(al_tail(x), rem)), env);
    } else if (al_is_vec(x)) {
      return xae_t12s_bind_all_syms(
        al_append(xae_vec_to_list(x, int64_t{0}, al_len(x), nullptr), rem),
        env
      );
    } else {
      return xae_t12s_bind_all_syms(rem, env);
    }
  }
}

/// Raises the compiler's `Type error in <fn>: <what>` diagnostic.
[[nodiscard]] AlVal xae_t12s_fail(auto cx, std::string what) {
  return xae_raise(al_cat("Type error in ", xae_t12s_cx_fn(cx), ": ", what));
}

/// Checks each argument of a call to a user definition against its parameter's singleton or length-indexed
/// type, threading the call's flexible length bindings left to right, and against its effect claims.
[[nodiscard]] AlVal xae_t12s_chk_args(auto callee, auto pstys, auto ptes, auto tps, auto args, auto env, auto cx, auto binds) {
  if ((!al_is_pair(pstys)) || (!al_is_pair(args))) {
    return true;
  } else {
    const auto p = al_head(pstys);
    const auto tg = xae_t12s_tag(p);
    const auto s = xae_t12s_sty(al_head(args), env, cx);
    if (al_eq(tg, al_sym("syms"))) {
      const auto bad = xae_t12s_sym_bad(al_at_c<1>(p), s);
      if (al_is_null(bad)) {
        (void)(xae_t12e_chk_arg(
          callee,
          al_if(al_is_pair(ptes), [&]() { return al_head(ptes); }, [&]() { return nullptr; }),
          tps,
          s,
          cx
        ));
        return xae_t12s_chk_args(
          callee,
          al_tail(pstys),
          al_if(al_is_pair(ptes), [&]() { return al_tail(ptes); }, [&]() { return nullptr; }),
          tps,
          al_tail(args),
          env,
          cx,
          binds
        );
      } else {
        return xae_t12s_fail(
          cx,
          al_cat("argument to ", callee, " expected ", xae_t12s_disp(p), ", got ", bad)
        );
      }
    } else if (al_eq(tg, al_sym("vn"))) {
      const auto [err, b2] = xae_t12s_vn_arg(p, s, binds);
      if (al_is_null(err)) {
        (void)(xae_t12e_chk_arg(
          callee,
          al_if(al_is_pair(ptes), [&]() { return al_head(ptes); }, [&]() { return nullptr; }),
          tps,
          s,
          cx
        ));
        return xae_t12s_chk_args(
          callee,
          al_tail(pstys),
          al_if(al_is_pair(ptes), [&]() { return al_tail(ptes); }, [&]() { return nullptr; }),
          tps,
          al_tail(args),
          env,
          cx,
          b2
        );
      } else {
        return xae_t12s_fail(cx, al_cat("argument to ", callee, " ", err));
      }
    } else {
      (void)(xae_t12e_chk_arg(
        callee,
        al_if(al_is_pair(ptes), [&]() { return al_head(ptes); }, [&]() { return nullptr; }),
        tps,
        s,
        cx
      ));
      return xae_t12s_chk_args(
        callee,
        al_tail(pstys),
        al_if(al_is_pair(ptes), [&]() { return al_tail(ptes); }, [&]() { return nullptr; }),
        tps,
        al_tail(args),
        env,
        cx,
        binds
      );
    }
  }
}

/// Checks `(send p msg)` on a typed actor handle: the protocol of `(pid T)` is invariant, so a message outside
/// a singleton protocol is refused wherever the handle came from.
[[nodiscard]] AlVal xae_t12s_chk_send(auto args, auto env, auto cx) {
  const auto ps = xae_t12s_sty(al_head(args), env, cx);
  if (al_eq(xae_t12s_tag(ps), al_sym("pid")) &&
    al_eq(xae_t12s_tag(al_at_c<1>(ps)), al_sym("syms"))) {
    const auto bad = xae_t12s_sym_bad(
      al_at_c<1>(al_at_c<1>(ps)),
      xae_t12s_sty(al_head(al_tail(args)), env, cx)
    );
    if (al_is_null(bad)) {
      return true;
    } else {
      return xae_t12s_fail(
        cx,
        al_cat("argument to send expected ", xae_t12s_disp(al_at_c<1>(ps)), ", got ", bad)
      );
    }
  } else {
    return true;
  }
}

/// Checks one call inside a definition body (top-level code is left to evaluation).
[[nodiscard]] AlVal xae_t12s_chk_call(std::string hn, auto args, auto env, auto cx) {
  if (al_is_null(xae_t12s_cx_fn(cx)) || xae_t12s_dead_p(env)) {
    return true;
  } else {
    const auto sig = xae_t12s_call_sig(hn, args, env, cx);
    if (!al_is_null(sig)) {
      return xae_t12s_chk_args(
        hn,
        al_at_c<1>(sig),
        al_at_c<4>(sig),
        al_at_c<0>(sig),
        args,
        env,
        cx,
        AlMap{}
      );
    } else if (al_equal(hn, "send") &&
      xae_t12s_bi_p(hn, env, cx) &&
      (xae_proper_list_len_loop(args, int64_t{0}) == int64_t{2})) {
      return xae_t12s_chk_send(args, env, cx);
    } else if (al_equal(hn, "funcall") && xae_t12s_bi_p(hn, env, cx) && al_is_pair(args)) {
      return xae_t12e_chk_funcall("funcall", al_head(args), al_tail(args), env, cx);
    } else if (al_equal(hn, "apply") &&
      xae_t12s_bi_p(hn, env, cx) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      return xae_t12e_chk_apply(al_head(args), al_tail(args), env, cx);
    } else {
      return true;
    }
  }
}

/// Checks a typed `let` / `let*` binder against its initializer: a closed singleton set, and the effect claims.
[[nodiscard]] AlVal xae_t12s_chk_bnd(auto b, auto ienv, auto cx) {
  if ((!al_is_null(xae_t12s_cx_fn(cx))) &&
    (!xae_t12s_dead_p(ienv)) &&
    al_is_pair(b) &&
    al_is_pair(al_head(b)) &&
    al_is_pair(al_tail(al_head(b))) &&
    al_is_pair(al_tail(b))) {
    const auto d = xae_t12s_decl_sty(
      al_head(al_tail(al_head(b))),
      xae_t12s_cx_smap(cx),
      xae_t12s_cx_tps(cx)
    );
    const auto s = xae_t12s_sty(al_head(al_tail(b)), ienv, cx);
    const auto bad = al_if(al_eq(xae_t12s_tag(d), al_sym("syms")), [&]() { return xae_t12s_sym_bad(al_at_c<1>(d), s); }, [&]() { return nullptr; });
    const auto ebad = al_if(al_is_null(bad), [&]() { return xae_t12e_flow_bad(al_head(al_tail(al_head(b))), xae_t12s_cx_tps(cx), s, cx, nullptr); }, [&]() { return nullptr; });
    if (!al_is_null(bad)) {
      return xae_t12s_fail(cx, al_cat("let binding expected ", xae_t12s_disp(d), ", got ", bad));
    } else if (!al_is_null(ebad)) {
      return xae_t12s_fail(cx, al_cat("let binding ", ebad));
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/// Checks every returned arm of a definition body against its declared return type, descending through `if`,
/// `cond`, `progn`, `let` and `let*` tails with the same narrowing the walker applies.
[[nodiscard]] AlVal xae_t12s_chk_tail(auto e, auto env, auto cx, auto r) {
  const auto hn = xae_t12s_hd(e);
  if (al_is_null(hn) || al_has(env, hn)) {
    return xae_t12s_chk_ret_one(e, env, cx, r);
  } else if (al_equal(hn, "if")) {
    if (al_is_pair(al_tail(e)) && al_is_pair(al_tail(al_tail(e)))) {
      (void)(xae_t12s_chk_tail(
        al_nth(int64_t{2}, e),
        xae_t12s_narrow(al_head(al_tail(e)), true, env, cx),
        cx,
        r
      ));
      if (al_is_pair(al_tail(al_tail(al_tail(e))))) {
        return xae_t12s_chk_tail(
          al_nth(int64_t{3}, e),
          xae_t12s_narrow(al_head(al_tail(e)), false, env, cx),
          cx,
          r
        );
      } else {
        return true;
      }
    } else {
      return true;
    }
  } else if (al_equal(hn, "progn")) {
    if (al_is_pair(al_tail(e))) {
      return xae_t12s_chk_tail(xae_t12s_last(al_tail(e)), env, cx, r);
    } else {
      return true;
    }
  } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
    if (al_is_pair(al_tail(e)) && al_is_pair(al_tail(al_tail(e)))) {
      return xae_t12s_chk_tail(
        xae_t12s_last(al_tail(al_tail(e))),
        xae_t12s_let_env(hn, al_head(al_tail(e)), env, cx),
        cx,
        r
      );
    } else {
      return true;
    }
  } else if (al_equal(hn, "cond")) {
    return xae_t12s_chk_cond_tails(al_tail(e), env, cx, r);
  } else {
    return xae_t12s_chk_ret_one(e, env, cx, r);
  }
}

/// Checks the returned arm of each `cond` clause, narrowing later clauses by the negation of earlier tests.
[[nodiscard]] AlVal xae_t12s_chk_cond_tails(auto cls, auto env, auto cx, auto r) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl) && al_is_pair(al_tail(cl))) {
      (void)(xae_t12s_chk_tail(
        xae_t12s_last(al_tail(cl)),
        xae_t12s_narrow(al_head(cl), true, env, cx),
        cx,
        r
      ));
      return xae_t12s_chk_cond_tails(
        al_tail(cls),
        xae_t12s_narrow(al_head(cl), false, env, cx),
        cx,
        r
      );
    } else {
      return xae_t12s_chk_cond_tails(
        al_tail(cls),
        al_if(al_is_pair(cl), [&]() { return xae_t12s_narrow(al_head(cl), false, env, cx); }, [&]() { return env; }),
        cx,
        r
      );
    }
  }
}

/// Checks one returned expression against the declared return record #(type annotation).
[[nodiscard]] AlVal xae_t12s_chk_ret_one(auto e, auto env, auto cx, auto r) {
  if (xae_t12s_dead_p(env)) {
    return true;
  } else {
    const auto s = xae_t12s_sty(e, env, cx);
    const auto bad = al_if(al_is_null(al_at_c<0>(r)), [&]() { return nullptr; }, [&]() { return xae_t12s_ret_bad(al_at_c<0>(r), s); });
    const auto ebad = al_if(al_is_null(bad), [&]() { return xae_t12e_flow_bad(al_at_c<1>(r), xae_t12s_cx_tps(cx), s, cx, nullptr); }, [&]() { return nullptr; });
    if (!al_is_null(bad)) {
      return xae_t12s_fail(cx, al_cat("return ", bad));
    } else if (!al_is_null(ebad)) {
      return xae_t12s_fail(cx, al_cat("return ", ebad));
    } else {
      return true;
    }
  }
}

/// Parses a length-indexed vector type `(vec T L)` / `(!vec T L)` / `(f64-vec L)` into #(kind elem len), mirroring
/// the compiler's `xa-vecn-parse` (the length still unvalidated), or nil.
[[nodiscard]] AlVal xae_t12s_vecn_parse(auto typ) {
  if (!(al_is_pair(typ) &&
    al_truthy(xae_t12s_nm(al_head(typ))) &&
    al_truthy(xae_case_proper_p(typ)))) {
    return nullptr;
  } else {
    const auto raw = xae_t12s_nm(al_head(typ));
    const auto kind = al_if(((al_len(raw) > int64_t{1}) && (al_at_c<0>(raw) == int64_t{33})), [&]() { return al_sub(raw, int64_t{1}, al_len(raw)); }, [&]() { return raw; });
    const auto args = al_tail(typ);
    const auto n = xae_proper_list_len_loop(args, int64_t{0});
    if (al_equal(kind, "vec") && (n == int64_t{2}) && xae_t12s_len_arg_p(al_head(al_tail(args)))) {
      return std::vector<AlVal>{kind, al_head(args), al_head(al_tail(args))};
    } else if (al_truthy(xae_typed_vec_head_p(kind)) &&
      (n == int64_t{1}) &&
      xae_t12s_len_arg_p(al_head(args))) {
      return std::vector<AlVal>{kind, nullptr, al_head(args)};
    } else {
      return nullptr;
    }
  }
}

/// True for an integer literal, a plausible length parameter name, or a compound length form.
[[nodiscard]] bool xae_t12s_len_arg_p(auto x) {
  return (al_is_pair(x) || (al_is_int(x) && (!al_is_f64(x))) || al_truthy(xae_t12_len_sym_p(x)));
}

/// Pushes a list of type arguments onto the role-scan worklist, all in value-type position.
[[nodiscard]] AlVal xae_t12s_roles_push_args(auto xs, auto rem) {
  if (!al_is_pair(xs)) {
    return rem;
  } else {
    return xae_t12s_roles_push_args(al_tail(xs), al_cons(al_cons(al_head(xs), nullptr), rem));
  }
}

/// Pushes the value type of each `(key T)` field of a record type (an `&open` row variable plays neither role).
[[nodiscard]] AlVal xae_t12s_rec_roles_push(auto items, auto rem) {
  if (!al_is_pair(items)) {
    return rem;
  } else if (al_equal(xae_t12s_nm(al_head(items)), "&open")) {
    return rem;
  } else if (al_is_pair(al_head(items)) &&
    al_truthy(xae_case_proper_p(al_head(items))) &&
    al_is_pair(al_tail(al_head(items)))) {
    return xae_t12s_rec_roles_push(
      al_tail(items),
      al_cons(al_cons(xae_t12s_last(al_head(items)), nullptr), rem)
    );
  } else {
    return xae_t12s_rec_roles_push(al_tail(items), rem);
  }
}

/// Pushes the type arguments of one type expression, tagging a vector length slot, mirroring the compiler's
/// `xa-vecn-roles-push`: a `(fn ...)` parameter list is a list of types, not a constructor application.
[[nodiscard]] AlVal xae_t12s_roles_push(auto typ, auto rem) {
  const auto pr = xae_t12s_vecn_parse(typ);
  const auto hn = xae_t12s_hd(typ);
  if (!al_is_null(pr)) {
    const auto l = al_at_c<2>(pr);
    const auto rem1 = al_if(al_is_pair(l), [&]() { return xae_t21_roles_push_len(l, rem); }, [&]() { return al_cons(al_cons(l, true), rem); });
    if (al_is_null(al_at_c<1>(pr))) {
      return rem1;
    } else {
      return al_cons(al_cons(al_at_c<1>(pr), nullptr), rem1);
    }
  } else if (!(al_is_pair(typ) && al_truthy(xae_case_proper_p(typ)))) {
    return rem;
  } else if (al_equal(hn, "record") || al_equal(hn, "!record")) {
    return xae_t12s_rec_roles_push(al_tail(typ), rem);
  } else if (al_equal(hn, "fn") && al_is_pair(al_tail(typ))) {
    return xae_t12s_roles_push_args(
      al_head(al_tail(typ)),
      xae_t12s_roles_push_args(al_tail(al_tail(typ)), rem)
    );
  } else if (al_is_sym(al_head(typ))) {
    return xae_t12s_roles_push_args(al_tail(typ), rem);
  } else {
    return xae_t12s_roles_push_args(typ, rem);
  }
}

/// Worklist walk collecting the header parameters used as vector lengths (in discovery order) and as value
/// types; returns (values lens vals).
[[nodiscard]] std::tuple<AlVal, AlVal> xae_t12s_roles_loop(auto stk, auto tpset, auto lens, auto vals) {
  if (!al_is_pair(stk)) {
    return std::make_tuple(al_reverse(lens), vals);
  } else {
    const auto it = al_head(stk);
    const auto typ = al_head(it);
    const auto rem = al_tail(stk);
    if (al_truthy(al_tail(it)) && al_is_sym(typ)) {
      if (al_truthy(xae_t12_len_sym_p(typ)) && al_has(tpset, al_string_downcase(al_str(typ)))) {
        return xae_t12s_roles_loop(rem, tpset, al_cons(al_string_downcase(al_str(typ)), lens), vals);
      } else {
        return xae_t12s_roles_loop(rem, tpset, lens, vals);
      }
    } else if (al_is_sym(typ)) {
      const auto s = xae_t12s_nm(typ);
      if ((!al_is_null(s)) && al_has(tpset, s)) {
        return xae_t12s_roles_loop(rem, tpset, lens, al_put(vals, s, true));
      } else {
        return xae_t12s_roles_loop(rem, tpset, lens, vals);
      }
    } else if (al_is_pair(typ) && al_truthy(xae_case_proper_p(typ))) {
      return xae_t12s_roles_loop(xae_t12s_roles_push(typ, rem), tpset, lens, vals);
    } else {
      return xae_t12s_roles_loop(rem, tpset, lens, vals);
    }
  }
}

/// Signature type annotations in role-scan form: every typed parameter, then every `-> T` in the definition tail.
[[nodiscard]] AlVal xae_t12s_sig_types(auto ps, auto rest, auto acc) {
  if (al_is_pair(ps)) {
    return xae_t12s_sig_types(
      al_tail(ps),
      rest,
      [&]() -> AlVal {
        if (al_is_pair(al_head(ps)) &&
          al_truthy(xae_case_proper_p(al_head(ps))) &&
          al_is_pair(al_tail(al_head(ps)))) {
          return al_cons(al_cons(al_head(al_tail(al_head(ps))), nullptr), acc);
        } else {
          return acc;
        }
      }()
    );
  } else if (!al_is_pair(rest)) {
    return acc;
  } else if (al_equal(xae_t12s_nm(al_head(rest)), "->") && al_is_pair(al_tail(rest))) {
    return xae_t12s_sig_types(
      nullptr,
      al_tail(al_tail(rest)),
      al_cons(al_cons(al_head(al_tail(rest)), nullptr), acc)
    );
  } else {
    return xae_t12s_sig_types(nullptr, al_tail(rest), acc);
  }
}

/// Rejects a generic header that uses one parameter as BOTH a vector length and a value type, mirroring the
/// compiler's `xa-vecn-chk-sig-roles`: no instantiation could satisfy both roles.
[[nodiscard]] AlVal xae_t12s_chk_roles(std::string fname, auto tpset, auto ps, auto rest) {
  if (al_len(tpset) == int64_t{0}) {
    return true;
  } else {
    const auto [lens, vals] = xae_t12s_roles_loop(xae_t12s_sig_types(ps, rest, nullptr), tpset, nullptr, AlMap{});
    const auto bad = xae_t12_hy_first_hit(lens, vals);
    if (al_is_null(bad)) {
      return true;
    } else {
      return xae_raise(al_cat("Type error in ", fname, ": parameter ", bad, " is used both as a vector length and as a value type; use two separate parameters"));
    }
  }
}

/// Walks a list of expressions.
[[nodiscard]] AlVal xae_t12s_walk_list(auto xs, auto env, auto cx) {
  if (!al_is_pair(xs)) {
    return true;
  } else {
    (void)(xae_t12s_walk(al_head(xs), env, cx));
    return xae_t12s_walk_list(al_tail(xs), env, cx);
  }
}

/// Body of a definition or `lambda` tail without its leading `-> RetType` annotation.
[[nodiscard]] AlVal xae_t12s_body(auto rest) {
  if (al_is_pair(rest) &&
    al_equal(xae_t12s_nm(al_head(rest)), "->") &&
    al_is_pair(al_tail(rest))) {
    return al_tail(al_tail(rest));
  } else {
    return rest;
  }
}

/// Audits one definition: the header role check, every body form under the typed-parameter scope, and the
/// returned arms against the declared return type. A name defined more than once is audited under a dead scope,
/// since only one of its bodies is the program's (the compiler checks the definition that survives).
[[nodiscard]] AlVal xae_t12s_walk_def(auto args, auto env, auto cx) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
    return true;
  } else {
    const auto hinfo = xae_parse_fn_hdr(al_head(args));
    const auto fname = al_str(al_at_c<0>(hinfo));
    const auto tpset = al_at_c<2>(hinfo);
    [[maybe_unused]] const auto _rc = al_if((al_is_pair(al_head(args)) && al_is_pair(al_tail(al_tail(args)))), [&]() { return xae_t12s_chk_roles(fname, tpset, al_head(al_tail(args)), al_tail(al_tail(args))); }, [&]() { return true; });
    [[maybe_unused]] const auto _dc = xae_t12c_chk_def(
      fname,
      al_head(al_tail(args)),
      al_tail(al_tail(args)),
      al_at_c<4>(hinfo),
      al_or(
        (!al_is_null(xae_t12s_ret_texpr(al_tail(al_tail(args))))),
        [&]() -> AlVal {
          return xae_caps_typed_params_p(al_head(al_tail(args)));
        }
      ),
      cx
    );
    const auto cx2 = std::vector<AlVal>{
      fname,
      tpset,
      xae_t12s_cx_sigs(cx),
      xae_t12s_cx_smap(cx),
      xae_t12s_cx_counts(cx),
      xae_t12s_cx_effmap(cx),
    };
    const auto env1 = xae_t12s_bind_def_params(al_head(al_tail(args)), env, cx2);
    const auto env2 = al_if((al_map_get_or(xae_t12s_cx_counts(cx), al_string_downcase(fname), int64_t{0}) > int64_t{1}), [&]() { return xae_t12s_dead(env1); }, [&]() { return env1; });
    const auto rt = xae_t12s_ret_texpr(al_tail(al_tail(args)));
    const auto body = xae_t12s_body(al_tail(al_tail(args)));
    (void)(xae_t12s_walk_list(body, env2, cx2));
    if ((!al_is_null(rt)) && al_is_pair(body) && (!xae_t12s_ret_contract_p(rt))) {
      return xae_t12s_chk_tail(
        xae_t12s_last(body),
        env2,
        cx2,
        std::vector<AlVal>{xae_t12s_ret_sty(rt, xae_t12s_cx_smap(cx2), tpset), rt}
      );
    } else {
      return true;
    }
  }
}

/// Audits a `lambda` body under its binders (the enclosing definition's type parameters stay in scope).
[[nodiscard]] AlVal xae_t12s_walk_lambda(auto args, auto env, auto cx) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    return xae_t12s_walk_list(
      xae_t12s_body(al_tail(args)),
      xae_t12s_bind_params(al_head(args), env, cx),
      cx
    );
  }
}

/// Walks each binding's initializer, checking typed singleton binders, in parallel or sequential scope.
[[nodiscard]] AlVal xae_t12s_walk_bnds(auto bnds, bool seq, auto env0, auto env, auto cx) {
  if (!al_is_pair(bnds)) {
    return true;
  } else {
    const auto b = al_head(bnds);
    const auto ienv = al_if(seq, [&]() { return env; }, [&]() { return env0; });
    if (al_is_pair(b)) {
      (void)(xae_t12s_walk_list(al_tail(b), ienv, cx));
    } else {
      (void)(true);
    }
    (void)(xae_t12s_chk_bnd(b, ienv, cx));
    return xae_t12s_walk_bnds(
      al_tail(bnds),
      seq,
      env0,
      al_if(seq, [&]() { return xae_t12s_let_env_loop(true, al_list(b), env0, env, cx); }, [&]() { return env; }),
      cx
    );
  }
}

/// Audits `let` / `let*`: initializers, then the body under the binders' declared or inferred types.
[[nodiscard]] AlVal xae_t12s_walk_let(std::string hn, auto args, auto env, auto cx) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    (void)(xae_t12s_walk_bnds(al_head(args), al_equal(hn, "let*"), env, env, cx));
    return xae_t12s_walk_list(al_tail(args), xae_t12s_let_env(hn, al_head(args), env, cx), cx);
  }
}

/// Audits `par-let`: initializers in the outer scope, the body with only the binders' declared types.
[[nodiscard]] AlVal xae_t12s_walk_par_let(auto args, auto env, auto cx) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    (void)(xae_t12s_walk_bnds(al_head(args), false, env, env, cx));
    return xae_t12s_walk_list(al_tail(args), xae_t12s_par_env(al_head(args), env, cx), cx);
  }
}

/// Scope after a `par-let` binding list: annotated binders keep their declared type, the rest are unknown.
[[nodiscard]] AlVal xae_t12s_par_env(auto bnds, auto env, auto cx) {
  if (!al_is_pair(bnds)) {
    return env;
  } else {
    return xae_t12s_par_env(
      al_tail(bnds),
      al_if(al_is_pair(al_head(bnds)), [&]() { return xae_t12s_bind_param(al_head(al_head(bnds)), env, cx); }, [&]() { return env; }),
      cx
    );
  }
}

/// Audits `bind` / `mv-let`: the producer in the outer scope, the body under the binders.
[[nodiscard]] AlVal xae_t12s_walk_bind(auto args, auto env, auto cx) {
  if (!(al_is_pair(args) && al_is_pair(al_tail(args)))) {
    return true;
  } else {
    (void)(xae_t12s_walk(al_head(al_tail(args)), env, cx));
    return xae_t12s_walk_list(
      al_tail(al_tail(args)),
      xae_t12s_bind_params(al_head(args), env, cx),
      cx
    );
  }
}

/// True when `e` is an unshadowed, non-inert `and` (for `pol = t`) or `or` (for `pol = nil`) short-circuit form.
// local
[[nodiscard]] bool xae_t12s_sc_match_p(auto e, bool pol, auto env, auto cx) {
  const auto hn = xae_t12s_hd(e);
  return ((!al_is_null(hn)) &&
    al_equal(hn, (pol ? "and" : "or")) &&
    (!(xae_t12s_inert_test_p(hn, env, cx))));
}

/// Audits `e` and returns its `pol`-narrowed scope in one O(N) pass without re-traversing nested `and`/`or`.
// local
[[nodiscard]] AlVal xae_t12s_walk_narrow(auto e, bool pol, auto env, auto cx) {
  if (xae_t12s_sc_match_p(e, pol, env, cx)) {
    return xae_t12s_walk_sc_env(al_tail(e), pol, env, cx, true);
  } else {
    (void)(xae_t12s_walk(e, env, cx));
    return xae_t12s_narrow(e, pol, env, cx);
  }
}

/// Walks short-circuit `and`/`or` operands once, computing the final narrowed scope only when `need-env` is true.
// local
[[nodiscard]] AlVal xae_t12s_walk_sc_env(auto args, bool pol, auto env, auto cx, bool need_env) {
  if (!al_is_pair(args)) {
    return env;
  } else if (!al_is_pair(al_tail(args))) {
    if (need_env) {
      return xae_t12s_walk_narrow(al_head(args), pol, env, cx);
    } else {
      (void)(xae_t12s_walk(al_head(args), env, cx));
      return env;
    }
  } else {
    return xae_t12s_walk_sc_env(
      al_tail(args),
      pol,
      xae_t12s_walk_narrow(al_head(args), pol, env, cx),
      cx,
      need_env
    );
  }
}

/// Audits `if` with narrowing on both branches without re-traversing nested `and`/`or` tests.
[[nodiscard]] AlVal xae_t12s_walk_if(auto args, auto env, auto cx) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    const auto c = al_head(args);
    const auto has_t = al_is_pair(al_tail(args));
    const auto has_f = al_is_pair(al_tail(al_tail(args)));
    const auto m_t = al_and(has_t, [&]() -> AlVal { return xae_t12s_sc_match_p(c, true, env, cx); });
    const auto m_f = al_and(
      (!al_truthy(m_t)),
      [&]() -> AlVal {
        return al_and(has_f, [&]() -> AlVal { return xae_t12s_sc_match_p(c, false, env, cx); });
      }
    );
    if (al_truthy(m_t)) {
      const auto et = xae_t12s_walk_narrow(c, true, env, cx);
      (void)(xae_t12s_walk(al_head(al_tail(args)), et, cx));
      if (al_truthy(has_f)) {
        return xae_t12s_walk_list(al_tail(al_tail(args)), xae_t12s_narrow(c, false, env, cx), cx);
      } else {
        return true;
      }
    } else if (al_truthy(m_f)) {
      const auto ef = xae_t12s_walk_narrow(c, false, env, cx);
      if (al_truthy(has_t)) {
        (void)(xae_t12s_walk(al_head(al_tail(args)), xae_t12s_narrow(c, true, env, cx), cx));
      } else {
        (void)(true);
      }
      return xae_t12s_walk_list(al_tail(al_tail(args)), ef, cx);
    } else {
      (void)(xae_t12s_walk(c, env, cx));
      if (al_truthy(has_t)) {
        (void)(xae_t12s_walk(al_head(al_tail(args)), xae_t12s_narrow(c, true, env, cx), cx));
      } else {
        (void)(true);
      }
      if (al_truthy(has_f)) {
        return xae_t12s_walk_list(al_tail(al_tail(args)), xae_t12s_narrow(c, false, env, cx), cx);
      } else {
        return true;
      }
    }
  }
}

/// Audits `cond` clauses, narrowing each body by its test and later clauses by earlier tests' negation in O(N).
[[nodiscard]] AlVal xae_t12s_walk_cond(auto cls, auto env, auto cx) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    const auto cl = al_head(cls);
    const auto more = al_is_pair(al_tail(cls));
    if (!al_is_pair(cl)) {
      return xae_t12s_walk_cond(al_tail(cls), env, cx);
    } else {
      const auto test = al_head(cl);
      const auto has_b = al_is_pair(al_tail(cl));
      const auto m_t = al_and(has_b, [&]() -> AlVal { return xae_t12s_sc_match_p(test, true, env, cx); });
      const auto m_f = al_and(
        (!al_truthy(m_t)),
        [&]() -> AlVal {
          return al_and(more, [&]() -> AlVal { return xae_t12s_sc_match_p(test, false, env, cx); });
        }
      );
      if (al_truthy(m_t)) {
        const auto et = xae_t12s_walk_narrow(test, true, env, cx);
        (void)(xae_t12s_walk_list(al_tail(cl), et, cx));
        if (al_truthy(more)) {
          return xae_t12s_walk_cond(al_tail(cls), xae_t12s_narrow(test, false, env, cx), cx);
        } else {
          return true;
        }
      } else if (al_truthy(m_f)) {
        const auto ef = xae_t12s_walk_narrow(test, false, env, cx);
        if (al_truthy(has_b)) {
          (void)(xae_t12s_walk_list(al_tail(cl), xae_t12s_narrow(test, true, env, cx), cx));
        } else {
          (void)(true);
        }
        return xae_t12s_walk_cond(al_tail(cls), ef, cx);
      } else {
        (void)(xae_t12s_walk(test, env, cx));
        if (al_truthy(has_b)) {
          (void)(xae_t12s_walk_list(al_tail(cl), xae_t12s_narrow(test, true, env, cx), cx));
        } else {
          (void)(true);
        }
        if (al_truthy(more)) {
          return xae_t12s_walk_cond(al_tail(cls), xae_t12s_narrow(test, false, env, cx), cx);
        } else {
          return true;
        }
      }
    }
  }
}

/// Audits short-circuit `and` / `or` operands, narrowing each by the operands before it.
[[nodiscard]] AlVal xae_t12s_walk_sc(auto args, bool pol, auto env, auto cx) {
  (void)(xae_t12s_walk_sc_env(args, pol, env, cx, false));
  return true;
}

/// Audits `case`: arm bodies forget the scrutinee's names (the compiler may narrow them per arm).
[[nodiscard]] AlVal xae_t12s_walk_case(auto args, auto env, auto cx) {
  if (!al_is_pair(args)) {
    return true;
  } else {
    (void)(xae_t12s_walk(al_head(args), env, cx));
    return xae_t12s_walk_arms(
      al_tail(args),
      xae_t12s_drop_mentioned(al_list(al_head(args)), env),
      cx,
      false
    );
  }
}

/// Walks the bodies of `case` / `match` clauses; with `pats`, each clause's pattern symbols are bound unknown.
[[nodiscard]] AlVal xae_t12s_walk_arms(auto cls, auto env, auto cx, bool pats) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    if (al_is_pair(al_head(cls))) {
      (void)(xae_t12s_walk_list(
        al_tail(al_head(cls)),
        al_if(pats, [&]() { return xae_t12s_bind_all_syms(al_list(al_head(al_head(cls))), env); }, [&]() { return env; }),
        cx
      ));
    } else {
      (void)(true);
    }
    return xae_t12s_walk_arms(al_tail(cls), env, cx, pats);
  }
}

/// Audits `match` / `recv-match`: the scrutinee, then each arm under its pattern binders. Patterns, ADT tags and
/// `:when` guards narrow (and may prove an arm dead, or narrow a later arm by a failed guard) in ways this audit
/// does not model, so the arms are walked under a scope marked dead: nested definitions keep their role check.
[[nodiscard]] AlVal xae_t12s_walk_match(std::string hn, auto args, auto env, auto cx) {
  if (al_equal(hn, "recv-match")) {
    return xae_t12s_walk_arms(args, xae_t12s_dead(env), cx, true);
  } else if (!al_is_pair(args)) {
    return true;
  } else {
    (void)(xae_t12s_walk(al_head(args), env, cx));
    return xae_t12s_walk_arms(al_tail(args), xae_t12s_dead(env), cx, true);
  }
}

/// Forms whose operands are data, declarations or constructs this audit does not model; they are not walked.
[[nodiscard]] bool xae_t12s_opaque_p(std::string hn) {
  return (al_equal(hn, "quote") ||
    al_equal(hn, "quasiquote") ||
    al_equal(hn, "__xa_vec_lit") ||
    al_equal(hn, "->>") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "defstruct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "type") ||
    al_equal(hn, "trait") ||
    al_equal(hn, "impl") ||
    al_equal(hn, "export") ||
    al_equal(hn, "import") ||
    al_equal(hn, "defmacro") ||
    al_equal(hn, "extern-c") ||
    al_equal(hn, "export-c"));
}

/// Dispatches one compound form with a symbol head.
[[nodiscard]] AlVal xae_t12s_walk_form(std::string hn, auto args, auto env, auto cx) {
  if (al_equal(hn, "impl")) {
    return xae_t12c_chk_impl(args, cx);
  } else if (xae_t12s_opaque_p(hn)) {
    return true;
  } else if (xae_t12s_def_head_p(hn)) {
    return xae_t12s_walk_def(args, env, cx);
  } else if (al_equal(hn, "lambda")) {
    return xae_t12s_walk_lambda(args, env, cx);
  } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
    return xae_t12s_walk_let(hn, args, env, cx);
  } else if (al_equal(hn, "par-let")) {
    return xae_t12s_walk_par_let(args, env, cx);
  } else if (al_equal(hn, "bind") || al_equal(hn, "mv-let")) {
    return xae_t12s_walk_bind(args, env, cx);
  } else if (al_equal(hn, "if")) {
    return xae_t12s_walk_if(args, env, cx);
  } else if (al_equal(hn, "cond")) {
    return xae_t12s_walk_cond(args, env, cx);
  } else if (al_equal(hn, "and") && (!(al_has(env, "and")))) {
    return xae_t12s_walk_sc(args, true, env, cx);
  } else if (al_equal(hn, "or") && (!(al_has(env, "or")))) {
    return xae_t12s_walk_sc(args, false, env, cx);
  } else if (al_equal(hn, "case")) {
    return xae_t12s_walk_case(args, env, cx);
  } else if (al_equal(hn, "match") || al_equal(hn, "recv-match")) {
    return xae_t12s_walk_match(hn, args, env, cx);
  } else {
    (void)(xae_t12s_walk_list(args, env, cx));
    return xae_t12s_chk_call(hn, args, env, cx);
  }
}

/// Walks one expression for the static singleton and length checks.
[[nodiscard]] AlVal xae_t12s_walk(auto e, auto env, auto cx) {
  if (!al_is_pair(e)) {
    return true;
  } else if (al_is_null(xae_t12s_hd(e))) {
    return xae_t12s_walk_list(e, env, cx);
  } else {
    return xae_t12s_walk_form(xae_t12s_hd(e), al_tail(e), env, cx);
  }
}

/// Runs the static singleton-symbol and length-variable checks over a whole expanded program.
[[nodiscard]] AlVal xae_t12s_program(auto forms, auto smap0) {
  const auto counts = xae_t12s_count_defs(al_list(forms), AlMap{});
  const auto structs = xae_t12e_collect_structs(forms, AlMap{});
  const auto smap = al_put(smap0, xae_t12e_skey(), structs);
  const auto sigs0 = xae_t12s_collect(forms, smap, counts, AlMap{});
  const auto sigs = xae_t12e_ctor_sigs(al_map_keys(structs), smap, counts, sigs0);
  const auto cx0 = std::vector<AlVal>{nullptr, AlMap{}, sigs, smap, counts, AlMap{}};
  const auto effmap = xae_t12e_effmap(xae_t12e_top_defs(forms, nullptr), cx0, AlMap{}, int64_t{16});
  return xae_t12s_walk_list(
    forms,
    AlMap{},
    std::vector<AlVal>{nullptr, AlMap{}, sigs, smap, counts, effmap}
  );
}

