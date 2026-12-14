// [Alien pure view (cpp) | 145 fns, 0 structs | 0 effectful]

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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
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
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

[[nodiscard]] bool xar_ty_mentions_sym_nested_p(auto ty, std::string tyvar, bool top);
[[nodiscard]] std::string xar_rust_default_body(auto tf, auto dd, auto env, auto stbl);
[[nodiscard]] std::string xar_trait_defaults_companion(auto f, std::string tname, auto env, auto stbl, std::string lang, auto kw);
[[nodiscard]] AlVal xar_ts_super_getters_loop(auto raws, std::string lab, auto tpset, auto env, auto stbl, auto kw, auto acc);
[[nodiscard]] AlVal xar_impl_tpset_loop(auto cs, auto tvars, auto m);
[[nodiscard]] std::string xar_impl_obj_entries(auto tbl, XarStrlist acc);
[[nodiscard]] std::string xar_impl_type_test_ex(std::string tlab, int64_t vlen, std::string elem, std::string vn, std::string lang, std::string tystr, auto env, auto stbl);
[[nodiscard]] std::string xar_ts_any_params(XarStrlist pns, XarStrlist acc);
[[nodiscard]] AlVal xar_trait_method_lows(auto tf, auto impls);
[[nodiscard]] std::string xar_rust_generic_forwarder(std::string mlow, auto decl, auto tf, std::string tkey, auto env, auto stbl, auto kw);
[[nodiscard]] std::string xar_rust_concrete_forwarder(std::string mlow, std::string tkey, auto rec, auto env, auto stbl, auto kw);
[[nodiscard]] std::string xar_rust_trait_forwarders(std::string tkey, auto env, auto stbl);
[[nodiscard]] std::string xar_trim_trailing_blank(std::string s);
[[nodiscard]] XarStrlist xar_export_names(auto args, XarStrlist acc);
[[nodiscard]] AlVal xar_indent_block(auto s, auto pad);
[[nodiscard]] bool xar_ffi_cfn_ty_p(auto ty);
[[nodiscard]] std::string xar_ffi_cfn_text(auto ty, std::string lang, auto kw);
[[nodiscard]] AlVal xar_ffi_cb_norm_qq(auto e, int64_t depth);
[[nodiscard]] AlVal xar_ffi_cb_norm_items(auto xs, auto acc);
[[nodiscard]] AlVal xar_ffi_cb_norm_clauses(auto xs, auto acc);
[[nodiscard]] AlVal xar_ffi_cb_norm_list(auto xs, auto acc);
[[nodiscard]] AlVal xar_ffi_cb_rev_onto(auto racc, auto tl);
[[nodiscard]] AlVal xar_render_top_loop_env(auto forms, auto stbl, auto lang, auto annotate, auto env, auto docmap, auto doc_pfx, auto idx, auto acc);

/// Parameter type each target falls back to when a trait method header leaves a parameter untyped.
[[nodiscard]] std::string xar_trait_dflt_ty(std::string lang) {
  if (al_equal(lang, "py")) {
    return "object";
  } else if (al_equal(lang, "rust")) {
    return "Val";
  } else if (al_equal(lang, "ts")) {
    return "unknown";
  } else {
    return "any";
  }
}

/// Render one trait method header into `(values name params-str ret-str)` under the trait's scoped
/// type variable, so every target formats the same resolved signature.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_trait_method_sig(auto d, auto env, auto stbl_tp, auto lang, auto kw) {
  const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(d);
  const auto [pn, pt] = xar_prep_struct_fields_in(params, env, stbl_tp, lang, kw, nullptr, nullptr);
  return std::make_tuple(xar_sanitize_ident(mraw, lang, kw), xar_pjtr_m_fmt_fields(
    pn,
    pt,
    xar_trait_dflt_ty(al_narrow<std::string>(lang)),
    "",
    "",
    ", ",
    nullptr
  ), al_if(al_truthy(has_ret), [&]() { return xar_render_type_in(ret, lang, kw, env, stbl_tp); }, [&]() { return nullptr; }));
}

/// Check whether any expression in a proper list mentions `tyvar` inside a compound type.
[[nodiscard]] bool xar_ty_list_mentions_sym_p(auto xs, std::string tyvar) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xar_ty_mentions_sym_nested_p(al_head(xs), tyvar, false)) {
    return true;
  } else {
    return xar_ty_list_mentions_sym_p(al_tail(xs), tyvar);
  }
}

/// Check whether a raw type expression mentions `tyvar` inside a compound type (not bare at top
/// level), the case where Rust requires `where Self: Sized` on a trait method item.
[[nodiscard]] bool xar_ty_mentions_sym_nested_p(auto ty, std::string tyvar, bool top) {
  if (al_equal(tyvar, "")) {
    return false;
  } else if (al_is_sym(ty)) {
    if (top) {
      return false;
    } else {
      const auto [_isb, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
      return al_equal(nm, tyvar);
    }
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    if (al_truthy(xar_str_eq2(hn, "fn", "function"))) {
      const auto args = al_tail(ty);
      return ((al_is_pair(args) && xar_ty_list_mentions_sym_p(al_head(args), tyvar)) ||
        (al_is_pair(args) &&
          al_is_pair(al_tail(args)) &&
          xar_ty_mentions_sym_nested_p(al_head(al_tail(args)), tyvar, false)));
    } else {
      return xar_ty_list_mentions_sym_p(al_tail(ty), tyvar);
    }
  } else if (al_is_pair(ty)) {
    return xar_ty_list_mentions_sym_p(ty, tyvar);
  } else {
    return false;
  }
}

/// Check whether any parameter of a trait method header mentions `tyvar` inside a compound type.
[[nodiscard]] bool xar_params_mention_sym_nested_p(auto params, std::string tyvar) {
  if (!al_is_pair(params)) {
    return false;
  } else {
    const auto [_ps, has_ty, ty] = xar_split_typed_item(al_head(params));
    if (al_truthy(has_ty) && xar_ty_mentions_sym_nested_p(ty, tyvar, true)) {
      return true;
    } else {
      return xar_params_mention_sym_nested_p(al_tail(params), tyvar);
    }
  }
}

/// True when a Rust trait method needs `where Self: Sized` because `Self` appears inside a compound
/// type such as `[Self; N]` or `impl Fn(Self, ...) -> R`.
[[nodiscard]] bool xar_trait_method_needs_sized_p(auto d, std::string tyvar) {
  if (al_equal(tyvar, "")) {
    return false;
  } else {
    const auto [_m, params, has_ret, ret] = xar_trait_method_parts(d);
    return (xar_params_mention_sym_nested_p(params, tyvar) ||
      (al_truthy(has_ret) && xar_ty_mentions_sym_nested_p(ret, tyvar, true)));
  }
}

/// One-line note repeated on every rendered trait so a reviewer sees that dispatch is resolved at
/// compile time and costs nothing at run time.
[[nodiscard]] std::string xar_trait_note(std::string tname) {
  return al_cat("Alien trait ", tname, ": statically monomorphized, zero runtime dispatch.");
}

/// Join one parameter's Wave-T9C constraints with a target separator, rendering each trait name in `env`
/// the way that target spells the trait itself.
[[nodiscard]] std::string xar_bounds_join(auto cs, auto env, auto stbl, auto kw, std::string lang, std::string sep, XarStrlist acc) {
  if (al_is_null(cs)) {
    return al_string_join(al_reverse(acc), sep);
  } else {
    return xar_bounds_join(
      al_tail(cs),
      env,
      stbl,
      kw,
      lang,
      sep,
      al_cons(xar_trait_pascal_in(al_head(cs), env, stbl, kw, lang), acc)
    );
  }
}

/// Render a Python PEP 695 type-parameter list, carrying a single constraint as the parameter's bound
/// (Python has no intersection bound, so several constraints stay in the `requires` comment).
[[nodiscard]] std::string xar_py_tgen(auto tvars, auto bounds, auto env, auto stbl, auto kw, XarStrlist acc) {
  if (al_is_null(tvars)) {
    if (al_is_null(acc)) {
      return "";
    } else {
      return al_cat("[", al_string_join(al_reverse(acc), ", "), "]");
    }
  } else {
    const auto cs = al_if(al_is_null(bounds), [&]() { return nullptr; }, [&]() { return al_head(bounds); });
    return xar_py_tgen(
      al_tail(tvars),
      al_if(al_is_null(bounds), [&]() { return nullptr; }, [&]() { return al_tail(bounds); }),
      env,
      stbl,
      kw,
      al_cons(al_if(((!al_is_null(cs)) && al_is_null(al_tail(cs))), [&]() { return al_cat(al_head(tvars), ": ", xar_trait_pascal_in(al_head(cs), env, stbl, kw, "py")); }, [&]() { return al_head(tvars); }), acc)
    );
  }
}

/// Render a TypeScript (`A extends Ord & Eq`) or Rust (`A: Ord + Eq`) angle-bracket type-parameter
/// list from the declaration's constraints.
[[nodiscard]] std::string xar_br_tgen(auto tvars, auto bounds, auto env, auto stbl, auto kw, std::string lang, XarStrlist acc) {
  if (al_is_null(tvars)) {
    if (al_is_null(acc)) {
      return "";
    } else {
      return al_cat("<", al_string_join(al_reverse(acc), ", "), ">");
    }
  } else {
    const auto cs = al_if(al_is_null(bounds), [&]() { return nullptr; }, [&]() { return al_head(bounds); });
    const auto is_ts = al_equal(lang, "ts");
    const auto txt = [&]() -> AlVal {
      if (al_is_null(cs)) {
        return al_head(tvars);
      } else {
        return al_cat(al_head(tvars), (al_truthy(is_ts) ? " extends " : ": "), xar_bounds_join(
          cs,
          env,
          stbl,
          kw,
          lang,
          (al_truthy(is_ts) ? al_str(" & ") : al_str(" + ")),
          nullptr
        ), (al_truthy(is_ts) ? "" : " + Clone"));
      }
    }();
    return xar_br_tgen(
      al_tail(tvars),
      al_if(al_is_null(bounds), [&]() { return nullptr; }, [&]() { return al_tail(bounds); }),
      env,
      stbl,
      kw,
      lang,
      al_cons(txt, acc)
    );
  }
}

/// Spell a declaration's constraints as `A: Ord, B: Show` in `env` for comment and JSDoc tags.
[[nodiscard]] std::string xar_bounds_note_in(auto tvars, auto bounds, auto env, auto stbl, auto kw, std::string lang, XarStrlist acc) {
  if (al_is_null(tvars)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto cs = al_if(al_is_null(bounds), [&]() { return nullptr; }, [&]() { return al_head(bounds); });
    return xar_bounds_note_in(
      al_tail(tvars),
      al_if(al_is_null(bounds), [&]() { return nullptr; }, [&]() { return al_tail(bounds); }),
      env,
      stbl,
      kw,
      lang,
      al_if(al_is_null(cs), [&]() { return acc; }, [&]() { return al_cons(al_cat(al_head(tvars), ": ", xar_bounds_join(cs, env, stbl, kw, lang, " + ", nullptr)), acc); })
    );
  }
}

/// Spell a declaration's constraints as `A: Ord, B: Show` without module scope.
[[nodiscard]] std::string xar_bounds_note(auto tvars, auto bounds, auto stbl, auto kw, XarStrlist acc) {
  return xar_bounds_note_in(tvars, bounds, nullptr, stbl, kw, "py", acc);
}

/// True when some parameter carries more than one constraint, the case Python and TypeScript explain
/// in a comment instead of a single bound.
[[nodiscard]] bool xar_multi_bound_p(auto bounds) {
  if (al_is_null(bounds)) {
    return false;
  } else if ((!al_is_null(al_head(bounds))) && (!al_is_null(al_tail(al_head(bounds))))) {
    return true;
  } else {
    return xar_multi_bound_p(al_tail(bounds));
  }
}

/// Emit `export let <m>: any;` stubs inside a TS trait's namespace when its forwarder will be
/// assigned from another module's namespace (`(a as any).show = ...`), ensuring the namespace is
/// instantiated at runtime and `<m>` is a declared member.
[[nodiscard]] std::string xar_ts_ext_fwd_decls(auto mlows, std::string tkey, auto stbl, auto kw, XarStrlist acc) {
  if (al_is_null(mlows)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto mlow = al_head(mlows);
    return xar_ts_ext_fwd_decls(
      al_tail(mlows),
      tkey,
      stbl,
      kw,
      al_if(al_truthy(xar_trait_owns_method_p(tkey, mlow, stbl)), [&]() { return al_cons(al_cat("export let ", xar_sanitize_ident(mlow, "ts", kw), ": any;\n"), acc); }, [&]() { return acc; })
    );
  }
}

/// Render a Wave-T9C `(trait (Ord a) ...)` declaration as a Python `Protocol`, a JSDoc typedef, a
/// TypeScript interface or a Rust trait, carrying Wave-T11 `:super` supertraits and default methods.
[[nodiscard]] AlVal xar_render_trait_env(auto f, auto env, auto stbl, auto lang) {
  if (al_equal(lang, "rust") && al_truthy(xar_t18b_trait_is_dyn_p(f))) {
    return xar_t18b_rust_dyn_trait(f, env, stbl);
  } else if (al_truthy(xar_t15_trait_p(f))) {
    return al_cat(xar_t18b_trait_eff_comment(f, (al_equal(lang, "py") ? "# " : "// ")), xar_t15_pjtr_trait(f, env, stbl, lang), al_if(al_equal(lang, "ts"), [&]() { return xar_t18b_ts_dyn_iface(f, env, stbl); }, [&]() { return ""; }));
  } else {
    const auto [traw, tyvar] = xar_trait_hdr(f);
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
    const auto tname = xar_trait_pascal_in(traw, env, stbl, kw, lang);
    const auto ms = xar_trait_methods(f);
    const auto note = xar_sanitize_comment(xar_trait_note(tname), true);
    const auto sups = xar_map_list(
      xar_trait_super_raws(f),
      [=](auto r) -> AlVal {
        return xar_trait_pascal_in(r, env, stbl, kw, lang);
      }
    );
    const auto [stbl_tp0, tv] = xar_trait_tp_stbl(tyvar, lang, kw, stbl);
    const auto stbl_tp = al_put(al_if(al_is_null(stbl_tp0), [&]() { return AlMap{}; }, [&]() { return stbl_tp0; }), "__cur_trait_form", f);
    const auto body = xar_pjtr_m_trait_methods(ms, tyvar, env, stbl_tp, lang, kw, nullptr);
    const auto sup_app = [=](auto s) -> AlVal {
      if (al_equal(tv, "")) {
        return s;
      } else {
        return al_cat(s, (al_equal(lang, "py") ? "[" : "<"), tv, (al_equal(lang, "py") ? "]" : ">"));
      }
    };
    const auto dcomp = xar_trait_defaults_companion(f, tname, env, stbl, al_narrow<std::string>(lang), kw);
    if (al_equal(lang, "py")) {
      return al_cat("# ", note, "\n", xar_t18b_trait_eff_comment(f, "# "), "class ", tname, al_if(al_equal(tv, ""), [&]() { return ""; }, [&]() { return al_cat("[", tv, "]"); }), "(", al_if(al_is_null(sups), [&]() { return ""; }, [&]() { return al_cat(al_string_join(xar_map_list(sups, sup_app), ", "), ", "); }), "Protocol):\n", al_if((al_len(body) == int64_t{0}), [&]() { return "    pass\n"; }, [&]() { return body; }), "\n");
    } else if (al_equal(lang, "js")) {
      return al_cat("/**\n * ", note, "\n", xar_t18b_trait_eff_comment(f, " * "), al_if(al_equal(tv, ""), [&]() { return ""; }, [&]() { return al_cat(" * @template ", tv, "\n"); }), " * @typedef {Object} ", tname, "\n", al_bytes_concat(xar_map_list(
        sups,
        [=](auto s) -> AlVal {
          return al_cat(" * @see ", s, " supertrait: every ", tname, " impl also implements ", sup_app(s), "\n");
        }
      )), body, " */\n\n", dcomp);
    } else if (al_equal(lang, "ts")) {
      const auto recs = xar_trait_impl_recs(tkey, stbl);
      const auto lmod = al_if(al_is_null(recs), [&]() { return nullptr; }, [&]() { return xar_impl_rec_mod(xar_list_last(recs)); });
      const auto ext_decls = [&]() -> AlVal {
        if ((!al_is_null(cm)) && (!al_is_null(lmod)) && (!(al_equal(lmod, cm)))) {
          return xar_ts_ext_fwd_decls(
            xar_trait_method_lows(f, xar_trait_impls(tkey, stbl)),
            tkey,
            stbl,
            kw,
            nullptr
          );
        } else {
          return "";
        }
      }();
      return al_cat("/** ", note, " */\n", xar_t18b_trait_eff_comment(f, "// "), "export interface ", tname, al_if(al_equal(tv, ""), [&]() { return ""; }, [&]() { return al_cat("<", tv, " = unknown>"); }), al_if(al_is_null(sups), [&]() { return ""; }, [&]() { return al_cat(" extends ", al_string_join(xar_map_list(sups, sup_app), ", ")); }), " {\n", body, "}\n\n", xar_t18b_ts_dyn_iface(f, env, stbl), dcomp, al_if((al_len(ext_decls) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(ext_decls, "\n"); }));
    } else {
      const auto recs = xar_trait_impl_recs(tkey, stbl);
      const auto fwd = al_if(((!al_is_null(recs)) && (!(al_truthy(xar_trait_has_impl_in_mod_p(cm, recs))))), [&]() { return xar_rust_trait_forwarders(tkey, env, stbl); }, [&]() { return ""; });
      return al_cat("// ", note, "\n", xar_t18b_trait_eff_comment(f, "// "), "pub trait ", tname, al_if(al_is_null(sups), [&]() { return ""; }, [&]() { return al_cat(": ", al_string_join(sups, " + ")); }), " {\n", body, "}\n\n", fwd);
    }
  }
}

/// Identifier-safe label of an impl's concrete type resolved in `env`/`stbl` (`i64`, `m_pt`, `n_pt`),
/// keeping impl-record labels distinct across modules that implement one trait for same-named types.
[[nodiscard]] std::string xar_impl_ty_label_in(auto ty, auto env, auto stbl) {
  return xar_label_ident(xar_ty_expr_label_in(ty, env, stbl));
}

/// Default method definition of trait method header `d` in the trait being rendered, or `nil`.
[[nodiscard]] AlVal xar_trait_dflt_of(auto d, auto stbl) {
  const auto tf = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, "__cur_trait_form"); });
  if (al_is_null(tf)) {
    return nullptr;
  } else {
    const auto mlow = al_string_downcase(al_str(al_head(d)));
    return al_head(xar_filter(
      xar_trait_defaults(tf),
      [=](auto x) -> AlVal {
        return al_equal(al_string_downcase(al_str(al_head(al_tail(x)))), mlow);
      }
    ));
  }
}

/// Render a default method inside its trait: a Rust default trait method carrying the real body, or a
/// concrete Python `Protocol` method delegating to the shared default function.
[[nodiscard]] std::string xar_trait_default_method_code(auto d, auto dd, std::string nm, std::string ps, auto rt, auto env, auto stbl, std::string lang, auto kw) {
  const auto tf = al_get(stbl, "__cur_trait_form");
  const auto params = al_head(al_tail(d));
  const auto args = al_string_join(xar_map_list(
    xar_param_syms(xar_strip_rest_marker(params, nullptr), nullptr),
    [=](auto p) -> AlVal {
      return xar_sanitize_ident(al_str(p), lang, kw);
    }
  ), ", ");
  const auto [traw, _tv] = xar_trait_hdr(tf);
  if (al_equal(lang, "py")) {
    return al_cat("    def ", nm, "(self", al_if((al_len(ps) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(", ", ps); }), ")", al_if(al_is_null(rt), [&]() { return ""; }, [&]() { return al_cat(" -> ", rt); }), ":\n", "        return ", xar_render_expr(
      xar_trait_default_ref(tf, al_string_downcase(al_str(al_head(al_tail(dd))))),
      env,
      stbl,
      lang
    ), "(", args, ")\n");
  } else {
    return al_cat("    fn ", nm, "(", ps, ") -> ", al_if(al_is_null(rt), [&]() { return "Val"; }, [&]() { return rt; }), " where Self: Sized + Clone {\n", xar_rust_default_body(tf, dd, env, stbl), "    }\n");
  }
}

/// Real body of a Rust default trait method: render the default itself with the trait's type
/// variable scoped as `Self`, bounded by the trait and its transitive supertraits, so every trait call
/// resolves through `Self::`; only the generated header line is dropped, the body is kept verbatim.
[[nodiscard]] std::string xar_rust_default_body(auto tf, auto dd, auto env, auto stbl) {
  const auto [_traw, tyvar] = xar_trait_hdr(tf);
  const auto lookup = [=](auto tl) -> AlVal {
    return xar_trait_form_of(tl, stbl);
  };
  const auto st0 = al_del(al_del(stbl, "__cur_trait_form"), "__cur_tpset");
  const auto st1 = al_if(al_equal(tyvar, ""), [&]() { return al_put(st0, "__in_trait_impl", true); }, [&]() { return al_put(al_put(al_put(st0, "__outer_tparams", al_list(xar_trait_self_bound(tf, al_head(al_tail(al_head(al_tail(tf)))), lookup))), "__outer_tp_names", al_put(AlMap{}, tyvar, "Self")), "__in_trait_impl", true); });
  const auto code = xar_render_defun_env(al_cons(al_sym("def"), al_tail(dd)), nullptr, env, st1, "rust");
  const auto open = al_string_find(code, " {\n", int64_t{0});
  const auto inner = al_if((open < int64_t{0}), [&]() { return ""; }, [&]() { return xar_trim_trailing_blank(al_sub(code, al_fx_add(open, int64_t{3}), al_len(code))); });
  const auto n = al_len(inner);
  const auto inner2 = al_if(((n >= int64_t{2}) && al_equal(al_sub(inner, al_fx_sub(n, int64_t{2}), n), "}\n")), [&]() { return al_sub(inner, int64_t{0}, al_fx_sub(n, int64_t{2})); }, [&]() { return inner; });
  return xar_indent_block(inner2, "    ");
}

/// Companion object listing a trait's default methods in JavaScript and TypeScript, the base an impl
/// that omits a method reaches through its stub (TypeScript lists only defaults homed in the trait's own
/// namespace, since a module-private function in another namespace is not visible there).
[[nodiscard]] std::string xar_trait_defaults_companion(auto f, std::string tname, auto env, auto stbl, std::string lang, auto kw) {
  const auto ds = xar_filter(
    xar_trait_defaults(f),
    [=](auto d) -> AlVal {
      return (!(al_equal(lang, "ts") &&
        (al_string_find(al_str(xar_trait_default_ref(f, al_string_downcase(al_str(al_head(al_tail(d)))))), "/", int64_t{0}) >= int64_t{0})));
    }
  );
  if (al_is_null(ds)) {
    return "";
  } else {
    const auto [traw, _tv] = xar_trait_hdr(f);
    const auto tlow = al_string_downcase(traw);
    const auto ents = al_string_join(xar_map_list(
      ds,
      [=](auto d) -> AlVal {
        const auto ml = al_string_downcase(al_str(al_head(al_tail(d))));
        return al_cat(xar_sanitize_ident(ml, lang, kw), ": ", xar_render_expr(xar_trait_default_ref(f, ml), env, stbl, lang));
      }
    ), ", ");
    if (al_equal(lang, "ts")) {
      return al_cat("/** Default methods of ", tname, ": an impl omitting one forwards here. */\n", "export const ", xar_t11_fresh(al_cat(tname, "Defaults"), stbl), " = { ", ents, " } as const;\n\n");
    } else {
      return al_cat("/** Default methods of ", tname, ": an impl omitting one forwards here. */\n", "const ", xar_t11_fresh(al_cat(tname, "Defaults"), stbl), " = Object.freeze({ ", ents, " });\n\n");
    }
  }
}

/// Identifier-safe label of an impl's concrete type (`i64`, `point`, `list_i64`), the stem that keeps
/// several impls of one trait distinct in every target namespace.
[[nodiscard]] std::string xar_impl_ty_label(auto ty) {
  return xar_label_ident(xar_ty_expr_label(ty));
}

/// Name of the object, class or dictionary one impl renders to (`Ord_i64`, `M__Ord_i64`, `A__Show_m_pt`).
[[nodiscard]] std::string xar_impl_label_in(std::string tkey, std::string tname, auto ty, auto env, auto stbl, auto kw, std::string lang) {
  const auto tmod = xar_trait_key_mod(tkey, stbl);
  const auto tbase = xar_trait_key_base(tkey, stbl);
  const auto stem = [&]() -> AlVal {
    if (al_equal(lang, "ts") && (!al_is_null(tmod)) && (!(al_equal(xar_env_curmod(env), tmod)))) {
      const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__trait_pascal_", tkey)); });
      const auto pbase = xar_fix_ident_head(
        al_if(al_is_null(hit), [&]() { return xar_pascal_loop(tbase, int64_t{0}, al_len(tbase), true, nullptr); }, [&]() { return hit; }),
        kw
      );
      return xar_fix_ident_head(al_cat(xar_mod_pascal_pfx(tmod, kw), "__", pbase), kw);
    } else {
      return tname;
    }
  }();
  return xar_t11_fresh(al_cat(stem, "_", xar_impl_ty_label_in(ty, env, stbl)), stbl);
}

/// TypeScript getters exposing the supertrait methods an impl object owes its declared `extends`
/// interface: each reads the same type's supertrait impl object (or factory call) lazily, so the object
/// type-checks against `Sub<T>` regardless of declaration order.
[[nodiscard]] XarStrlist xar_ts_super_getters([[maybe_unused]] auto f, auto tf, auto ty, auto tpset, auto env, auto stbl, auto kw) {
  const auto lab = xar_ty_expr_label(ty);
  const auto lookup = [=](auto tl) -> AlVal {
    return xar_trait_form_of(tl, stbl);
  };
  return xar_ts_super_getters_loop(
    xar_trait_super_closure(tf, lookup),
    lab,
    tpset,
    env,
    stbl,
    kw,
    nullptr
  );
}

/// Accumulate getters per supertrait of `xar-ts-super-getters`, resolving each supertrait and its
/// impl through `env` so a module-scoped supertrait is found under its canonical key.
// local
[[nodiscard]] AlVal xar_ts_super_getters_loop(auto raws, std::string lab, auto tpset, auto env, auto stbl, auto kw, auto acc) {
  if (al_is_null(raws)) {
    return al_reverse(acc);
  } else {
    const auto r = al_head(raws);
    const auto skey = xar_resolve_trait_key_env(r, env, stbl);
    const auto sf = xar_trait_form_of(skey, stbl);
    const auto hit = al_head(xar_filter(
      xar_trait_impls(skey, stbl),
      [=](auto i) -> AlVal {
        const auto [_t, ity] = xar_impl_hdr(i);
        return al_equal(xar_ty_expr_label(ity), lab);
      }
    ));
    if (al_is_null(sf) || al_is_null(hit)) {
      return xar_ts_super_getters_loop(al_tail(raws), lab, tpset, env, stbl, kw, acc);
    } else {
      const auto [_t, ity] = xar_impl_hdr(hit);
      const auto cs = xar_impl_cons(hit);
      const auto obj0 = xar_impl_label_in(
        skey,
        xar_trait_pascal_in(r, env, stbl, kw, "ts"),
        ity,
        env,
        stbl,
        kw,
        "ts"
      );
      const auto obj = [&]() -> AlVal {
        if (al_is_null(cs)) {
          return obj0;
        } else {
          return al_cat(obj0, "<", al_string_join(xar_map_list(
            cs,
            [=](auto c) -> AlVal {
              const auto v = al_string_downcase(al_str(al_head(c)));
              return al_map_get_or(tpset, v, xar_pascal_ident(v, kw));
            }
          ), ", "), ">()");
        }
      }();
      const auto gets = xar_map_list(
        xar_trait_methods(sf),
        [=](auto d) -> AlVal {
          const auto m = xar_sanitize_ident(al_string_downcase(al_str(al_head(d))), "ts", kw);
          return al_cat("get ", m, "() { return ", obj, ".", m, "; }");
        }
      );
      return xar_ts_super_getters_loop(
        al_tail(raws),
        lab,
        tpset,
        env,
        stbl,
        kw,
        xar_rev_append(gets, acc)
      );
    }
  }
}

/// Render the member definitions of an impl as ordinary top-level functions under their per-impl
/// names, which every target without overloading calls through.
[[nodiscard]] std::string xar_render_impl_bodies(auto ds, auto env, auto stbl, auto lang, XarStrlist acc) {
  if (al_is_null(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_render_impl_bodies(
      al_tail(ds),
      env,
      stbl,
      lang,
      al_cons(xar_render_defun_env(al_head(ds), nullptr, env, stbl, lang), acc)
    );
  }
}

/// Render the Rust `impl Trait for Type` items by emitting each member inside the block with its
/// source name, so calls through the trait bound resolve to these associated functions.
[[nodiscard]] std::string xar_render_impl_rust_items(auto ds, auto env, auto stbl, XarStrlist acc) {
  if (al_is_null(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto code = xar_render_defun_env(
      al_head(ds),
      nullptr,
      env,
      al_put(stbl, "__in_trait_impl", true),
      "rust"
    );
    return xar_render_impl_rust_items(
      al_tail(ds),
      env,
      stbl,
      al_cons(xar_indent_block(code, "    "), acc)
    );
  }
}

/// Rendered name of one per-impl function defined in `imod`, as referenced from `emit-mod`.
[[nodiscard]] std::string xar_impl_fn_name_for(std::string raw, auto imod, auto emit_mod, std::string lang, auto kw) {
  const auto base = xar_sanitize_ident(raw, lang, kw);
  if (al_truthy(xar_str_eq2(lang, "py", "js")) && (!al_is_null(imod))) {
    return xar_fix_ident_head(al_cat(xar_mod_flat_pfx(imod, lang, kw), "__", base), kw);
  } else if (al_equal(lang, "ts") && (!al_is_null(imod)) && (!(al_equal(imod, emit_mod)))) {
    return al_cat(xar_fmt_mod_path(imod, "ts", kw), ".", base);
  } else {
    return base;
  }
}

/// Rust items of one impl: user members only (an inherited default is reached through the trait's
/// own default method); a parameterized impl's type parameters are scoped and bounded around each
/// member without being redeclared on it, since the `impl<...>` line declares them.
[[nodiscard]] std::string xar_render_impl_rust_items_of(auto f, auto env, auto stbl) {
  const auto cs = xar_impl_cons(f);
  const auto ds = xar_filter(
    xar_impl_members(f),
    [=](auto d) -> AlVal {
      return (!(al_truthy(xar_impl_member_stub_p(f, d))));
    }
  );
  const auto st = al_if(al_is_null(cs), [&]() { return stbl; }, [&]() { return al_put(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__outer_tparams", cs); });
  return xar_render_impl_rust_items(ds, env, st, nullptr);
}

/// Entries of a TypeScript impl object: lazy supertrait getters, then the impl's own members.
[[nodiscard]] std::string xar_ts_impl_entries(auto f, auto ty, auto tbl, auto tpset, auto env, auto stbl, auto kw) {
  const auto [traw, _ty] = xar_impl_hdr(f);
  const auto tf = xar_trait_form_of(xar_resolve_trait_key_env(traw, env, stbl), stbl);
  const auto gets = al_if(al_is_null(tf), [&]() { return nullptr; }, [&]() { return xar_ts_super_getters(f, tf, ty, tpset, env, stbl, kw); });
  const auto own = al_if(al_is_null(tbl), [&]() { return nullptr; }, [&]() { return al_list(xar_impl_obj_entries(tbl, nullptr)); });
  return al_string_join(xar_append_fast(gets, own), ", ");
}

/// Lowercased type-parameter names of a parameterized impl mapped to their rendered names.
[[nodiscard]] AlVal xar_impl_tpset_of(auto tvars, auto f) {
  return xar_impl_tpset_loop(xar_impl_cons(f), tvars, AlMap{});
}

/// Rendered type-parameter names and constraint lists of a parameterized impl, plus the symbol table
/// that resolves those parameters while its type and members render.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_impl_tparams(auto f, auto stbl, [[maybe_unused]] std::string lang, auto kw) {
  const auto cs = xar_impl_cons(f);
  const auto tvars = xar_map_list(
    cs,
    [=](auto c) -> AlVal {
      return xar_pascal_ident(al_string_downcase(al_str(al_head(c))), kw);
    }
  );
  const auto bounds = xar_map_list(
    cs,
    [=](auto c) -> AlVal {
      return xar_map_list(
        al_tail(c),
        [=](auto b) -> AlVal {
          return al_string_downcase(al_str(b));
        }
      );
    }
  );
  const auto tpset = xar_impl_tpset_loop(cs, tvars, AlMap{});
  return std::make_tuple(tvars, bounds, al_if(al_is_null(cs), [&]() { return stbl; }, [&]() { return xar_stbl_with_tpset(stbl, tpset); }));
}

/// Map each lowercased impl type parameter to its rendered name.
// local
[[nodiscard]] AlVal xar_impl_tpset_loop(auto cs, auto tvars, auto m) {
  if (al_is_null(cs) || al_is_null(tvars)) {
    return m;
  } else {
    return xar_impl_tpset_loop(
      al_tail(cs),
      al_tail(tvars),
      al_put(m, al_string_downcase(al_str(al_head(al_head(cs)))), al_head(tvars))
    );
  }
}

/// Rendered name of one per-impl function in a target, resolved through the active scope so a trait
/// inside an inline module gets the same flattened module prefix its definitions carry.
[[nodiscard]] std::string xar_impl_fn_name(std::string raw, auto env, [[maybe_unused]] auto stbl, auto lang, auto kw) {
  const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
  return xar_impl_fn_name_for(raw, cm, cm, al_narrow<std::string>(lang), kw);
}

/// Pair every impl member with its canonical per-impl function name in `env` for the impl dictionary.
[[nodiscard]] XarStrlist xar_impl_member_names_in(auto f, std::string tkey, auto env, auto lang, auto kw) {
  const auto [_traw, ty] = xar_impl_hdr(f);
  const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
  const auto base = xar_impl_base_raw_in(tkey, cm, ty);
  return xar_map_list(
    xar_impl_members(f),
    [=](auto d) -> AlVal {
      return xar_impl_fn_name_for(
        al_cat(base, "-", al_string_downcase(xar_impl_member_name(d))),
        cm,
        cm,
        al_narrow<std::string>(lang),
        kw
      );
    }
  );
}

/// Format the `cmp: ord_i64_cmp` style member table one impl exposes, the shared body of the Python
/// class, the frozen JavaScript object and the TypeScript dictionary.
[[nodiscard]] AlVal xar_impl_member_table(auto ds, auto nms, auto lang, auto kw, auto acc) {
  if (al_is_null(ds)) {
    return al_reverse(acc);
  } else {
    const auto mn = xar_sanitize_ident(al_string_downcase(xar_impl_member_name(al_head(ds))), lang, kw);
    return xar_impl_member_table(
      al_tail(ds),
      al_tail(nms),
      lang,
      kw,
      al_cons(al_cons(mn, al_head(nms)), acc)
    );
  }
}

/// Emit Python `name = staticmethod(fn)` bindings for one impl.
[[nodiscard]] std::string xar_impl_py_binds(auto tbl, XarStrlist acc) {
  if (al_is_null(tbl)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_impl_py_binds(
      al_tail(tbl),
      al_cons(al_cat("    ", al_head(al_head(tbl)), " = staticmethod(", al_tail(al_head(tbl)), ")\n"), acc)
    );
  }
}

/// Emit `name: fn` object entries for one impl (JavaScript and TypeScript).
[[nodiscard]] std::string xar_impl_obj_entries(auto tbl, XarStrlist acc) {
  if (al_is_null(tbl)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    return xar_impl_obj_entries(
      al_tail(tbl),
      al_cons(al_cat(al_head(al_head(tbl)), ": ", al_tail(al_head(tbl))), acc)
    );
  }
}

/// True when `f` is the last registered impl of its trait, the point at which the monomorphic
/// forwarders covering every impl can be emitted.
[[nodiscard]] bool xar_impl_is_last_p(auto f, auto impls) {
  if (al_is_null(impls)) {
    return true;
  } else if (al_is_null(al_tail(impls))) {
    return al_equal(f, al_head(impls));
  } else {
    return xar_impl_is_last_p(f, al_tail(impls));
  }
}

/// True when every byte of a rendered type name is identifier-safe, the condition for using it in a
/// generated `isinstance` or `instanceof` test.
[[nodiscard]] bool xar_ident_like_p(std::string s) {
  return ((al_len(s) > int64_t{0}) &&
    al_equal(s, xar_label_ident(s)) &&
    (!((al_at_c<0>(s) >= int64_t{48}) && (al_at_c<0>(s) <= int64_t{57}))));
}

/// Clone the identifier arguments of a Rust call that goes through a trait bound: an Alien value
/// stays usable after it is passed, while Rust would move it out of the caller.
[[nodiscard]] XarStrlist xar_rust_clone_bound_args(auto vals, XarStrlist acc) {
  if (al_is_null(vals)) {
    return al_reverse(acc);
  } else {
    return xar_rust_clone_bound_args(
      al_tail(vals),
      al_cons(al_if(xar_ident_like_p(al_head(vals)), [&]() { return al_cat(al_head(vals), ".clone()"); }, [&]() { return al_head(vals); }), acc)
    );
  }
}

/// Head label of a concrete impl type (`i64`, `list`, `point`), the part a runtime test keys on.
[[nodiscard]] std::string xar_ty_head_label(auto ty) {
  if (al_is_sym(ty)) {
    return al_string_downcase(al_str(ty));
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    return al_string_downcase(al_str(al_head(ty)));
  } else {
    return "";
  }
}

/// Extract the lowercased element type head of a parameterized container (`(vec i64 3)` -> `"i64"`),
/// or `""` when untyped or not a sequence container.
[[nodiscard]] std::string xar_ty_elem_head(auto ty) {
  if (al_is_pair(ty) && al_is_sym(al_head(ty)) && al_is_pair(al_tail(ty))) {
    const auto [_isb, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    if (al_equal(hn, "vec") || al_equal(hn, "pvec") || al_equal(hn, "list")) {
      return xar_ty_head_label(al_head(al_tail(ty)));
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/// Append a Python first-element type check for typed sequence containers so `(vec i64 4)` and
/// `(f64-vec 4)` stay disjoint regardless of impl declaration order.
[[nodiscard]] std::string xar_py_elem_guard(std::string base, std::string vn, std::string elem) {
  if (al_equal(elem, "f64")) {
    return al_cat(base, " and (len(", vn, ") == 0 or isinstance(", vn, "[0], float))");
  } else if (al_equal(elem, "i64")) {
    return al_cat(base, " and (len(", vn, ") == 0 or (isinstance(", vn, "[0], int) and not isinstance(", vn, "[0], bool)))");
  } else if (al_equal(elem, "str")) {
    return al_cat(base, " and (len(", vn, ") == 0 or isinstance(", vn, "[0], str))");
  } else if (al_equal(elem, "bool")) {
    return al_cat(base, " and (len(", vn, ") == 0 or ", vn, "[0] is None or isinstance(", vn, "[0], bool))");
  } else if (al_equal(elem, "sym")) {
    return al_cat(base, " and (len(", vn, ") == 0 or isinstance(", vn, "[0], _AlSym))");
  } else {
    return base;
  }
}

/// Append an optional length guard for sized vector types in Python, JS, and TS dispatchers.
[[nodiscard]] std::string xar_impl_len_guard(std::string base, std::string vn, int64_t vlen, std::string lang) {
  if (vlen < int64_t{0}) {
    return base;
  } else if (al_equal(lang, "py")) {
    return al_cat(base, " and len(", vn, ") == ", al_str(vlen));
  } else {
    return al_cat(base, " && ", vn, ".length === ", al_str(vlen));
  }
}

/// Resolve a concrete impl type head label (`point`, `color`, `m/color`) to its canonical struct or
/// ADT key in `stbl` (handling current module, import aliases, and unqualified imports), or `nil`.
[[nodiscard]] AlVal xar_impl_resolve_tkey(std::string tlab, auto env, auto stbl) {
  if (al_is_null(stbl) || (al_len(tlab) == int64_t{0})) {
    return nullptr;
  } else {
    const auto n = al_len(tlab);
    const auto sl = xar_last_slash_loop(tlab, int64_t{0}, n, int64_t{-1});
    if ((sl > int64_t{0}) && (al_fx_add(sl, int64_t{1}) < n)) {
      const auto pfx = al_string_downcase(al_sub(tlab, int64_t{0}, sl));
      const auto meml = al_string_downcase(al_sub(tlab, al_fx_add(sl, int64_t{1}), n));
      const auto al = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_aliases(env); });
      const auto tm = al_if(al_is_null(al), [&]() { return pfx; }, [&]() { return al_map_get_or(al, pfx, pfx); });
      const auto qk = al_cat(tm, "/", meml);
      if (al_has(stbl, al_cat("__is_struct_", qk)) || al_has(stbl, al_cat("__adt_vraws_", qk))) {
        return qk;
      } else {
        return nullptr;
      }
    } else {
      const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
      const auto uq = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_unqual(env); });
      const auto tm = al_if(al_is_null(uq), [&]() { return nullptr; }, [&]() { return al_get(uq, tlab); });
      const auto ck = al_if(al_is_null(cm), [&]() { return nullptr; }, [&]() { return al_cat(cm, "/", tlab); });
      const auto uk = al_if(al_is_null(tm), [&]() { return nullptr; }, [&]() { return al_cat(tm, "/", tlab); });
      if ((!al_is_null(ck)) &&
        (al_has(stbl, al_cat("__is_struct_", ck)) || al_has(stbl, al_cat("__adt_vraws_", ck)))) {
        return ck;
      } else if ((!al_is_null(uk)) &&
        (al_has(stbl, al_cat("__is_struct_", uk)) || al_has(stbl, al_cat("__adt_vraws_", uk)))) {
        return uk;
      } else if (al_has(stbl, al_cat("__is_struct_", tlab)) || al_has(stbl, al_cat("__adt_vraws_", tlab))) {
        return tlab;
      } else {
        return nullptr;
      }
    }
  }
}

/// Recognize primitive JS/TS type keywords that are never valid right-hand operands of `instanceof`.
[[nodiscard]] bool xar_js_prim_tyname_p(std::string s) {
  return (al_equal(s, "string") ||
    al_equal(s, "number") ||
    al_equal(s, "boolean") ||
    al_equal(s, "bigint") ||
    al_equal(s, "symbol") ||
    al_equal(s, "object") ||
    al_equal(s, "unknown") ||
    al_equal(s, "any") ||
    al_equal(s, "void") ||
    al_equal(s, "never") ||
    al_equal(s, "null") ||
    al_equal(s, "undefined"));
}

/// Extract the declaring module prefix of a resolved struct/ADT key (`geo/color` -> `"geo"`),
/// returning `nil` for top-level types (including bar-escaped slash names like `|V/a|`).
[[nodiscard]] AlVal xar_tkey_mod(std::string tkey, auto stbl) {
  const auto sl = xar_last_slash_loop(tkey, int64_t{0}, al_len(tkey), int64_t{-1});
  if ((sl > int64_t{0}) &&
    (al_fx_add(sl, int64_t{1}) < al_len(tkey)) &&
    al_truthy(xar_mod_has_type_p(
      al_sub(tkey, int64_t{0}, sl),
      al_sub(tkey, al_fx_add(sl, int64_t{1}), al_len(tkey)),
      stbl
    ))) {
    return al_sub(tkey, int64_t{0}, sl);
  } else {
    return nullptr;
  }
}

/// Render the Python class names of one ADT's variants for an `isinstance(x, (...))` guard.
[[nodiscard]] AlVal xar_py_adt_variant_names(auto vraws, auto tmod, auto env, auto stbl, auto kw, auto acc) {
  if (!al_is_pair(vraws)) {
    return al_reverse(acc);
  } else {
    const auto vraw = al_head(vraws);
    const auto qname = al_if(al_is_null(tmod), [&]() { return vraw; }, [&]() { return al_cat(tmod, "/", vraw); });
    const auto nm = xar_lookup_pascal_in(qname, env, stbl, kw, "py");
    return xar_py_adt_variant_names(al_tail(vraws), tmod, env, stbl, kw, al_cons(nm, acc));
  }
}

/// Build a JS/TS tag-discriminant test checking `vn.<dtag> === "<Variant>"` across every variant
/// of a declared ADT, honoring flattened module tags in JS and namespace-local tags in TS.
[[nodiscard]] AlVal xar_js_adt_tag_checks(auto vraws, auto tmod, std::string vn, std::string dtag, std::string lang, auto env, auto stbl, auto kw, auto acc) {
  if (!al_is_pair(vraws)) {
    return al_reverse(acc);
  } else {
    const auto vraw = al_head(vraws);
    const auto cname = [&]() -> AlVal {
      if (al_equal(lang, "ts")) {
        const auto qlow = al_if(al_is_null(tmod), [&]() { return al_string_downcase(vraw); }, [&]() { return al_cat(tmod, "/", al_string_downcase(vraw)); });
        const auto hit = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__pascal_", qlow)); });
        const auto base = al_if(al_is_null(hit), [&]() { return xar_pascal_loop(vraw, int64_t{0}, al_len(vraw), true, nullptr); }, [&]() { return hit; });
        return xar_fix_ident_head(base, kw);
      } else {
        return xar_lookup_pascal_in(
          al_if(al_is_null(tmod), [&]() { return vraw; }, [&]() { return al_cat(tmod, "/", vraw); }),
          env,
          stbl,
          kw,
          lang
        );
      }
    }();
    return xar_js_adt_tag_checks(
      al_tail(vraws),
      tmod,
      vn,
      dtag,
      lang,
      env,
      stbl,
      kw,
      al_cons(al_cat(vn, ".", dtag, " === \"", cname, "\""), acc)
    );
  }
}

/// Lexicographical byte-order less-than comparison on strings, used to canonicalize TS struct field sets.
[[nodiscard]] bool xar_str_lt_loop(std::string a, std::string b, int64_t i) {
  if (i >= al_len(b)) {
    return false;
  } else if (i >= al_len(a)) {
    return true;
  } else if (al_at(a, i) < al_at(b, i)) {
    return true;
  } else if (al_at(a, i) > al_at(b, i)) {
    return false;
  } else {
    return xar_str_lt_loop(a, b, al_fx_add(i, int64_t{1}));
  }
}

/// Insert a string into an ascending-sorted list without duplicates.
[[nodiscard]] AlVal xar_str_insert_sorted(std::string s, auto xs) {
  if (al_is_null(xs)) {
    return al_list(s);
  } else if (al_equal(s, al_head(xs))) {
    return xs;
  } else if (xar_str_lt_loop(s, al_head(xs), int64_t{0})) {
    return al_cons(s, xs);
  } else {
    return al_cons(al_head(xs), xar_str_insert_sorted(s, al_tail(xs)));
  }
}

/// Sort and deduplicate the sanitized TypeScript field names of a declared struct.
[[nodiscard]] AlVal xar_ts_sort_field_names(auto fnames, auto kw, auto acc) {
  if (!al_is_pair(fnames)) {
    return acc;
  } else {
    const auto raw = al_if(al_is_sym(al_head(fnames)), [&]() { return al_str(al_head(fnames)); }, [&]() { return al_head(fnames); });
    const auto fnm = xar_sanitize_ident(raw, "ts", kw);
    return xar_ts_sort_field_names(al_tail(fnames), kw, xar_str_insert_sorted(fnm, acc));
  }
}

/// Canonical sorted field-name set signature for a TypeScript struct entry (or `nil` for non-structs),
/// used to detect indistinguishable structural interfaces across multi-impl trait dispatchers.
[[nodiscard]] AlVal xar_ts_entry_struct_sig(auto e, auto env, auto stbl) {
  const auto eenv = al_vec_get_or(e, int64_t{5}, env);
  const auto tlab = al_at_c<1>(e);
  const auto tkey = xar_impl_resolve_tkey(tlab, eenv, stbl);
  if ((!al_is_null(tkey)) && al_has(stbl, al_cat("__is_struct_", tkey))) {
    const auto kw = al_if(al_is_null(eenv), [&]() { return nullptr; }, [&]() { return xar_env_kw(eenv); });
    const auto fnames = al_get(stbl, tkey);
    const auto sorted = xar_ts_sort_field_names(fnames, kw, nullptr);
    return al_cat("S:", al_string_join(sorted, ","));
  } else {
    return nullptr;
  }
}

/// Map each TypeScript struct field-set signature across `entries` to the list of struct type names
/// sharing that exact structural shape.
[[nodiscard]] AlVal xar_ts_collect_struct_sigs(auto entries, auto env, auto stbl, auto acc) {
  if (!al_is_pair(entries)) {
    return acc;
  } else {
    const auto e = al_head(entries);
    const auto sig = xar_ts_entry_struct_sig(e, env, stbl);
    return xar_ts_collect_struct_sigs(
      al_tail(entries),
      env,
      stbl,
      al_if(al_is_null(sig), [&]() { return acc; }, [&]() { return al_put(acc, sig, al_cons(al_at_c<2>(e), al_map_get_or(acc, sig, nullptr))); })
    );
  }
}

/// Partition TypeScript forwarder entries into unambiguous entries and deduplicated ambiguous struct
/// field-set groups `(vec representative-entry type-names)` so colliding structs never dispatch silently.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_ts_split_ambig_structs(auto entries, auto sigmap, auto env, auto stbl, auto seen, auto acc_ok, auto acc_amb) {
  if (!al_is_pair(entries)) {
    return std::make_tuple(al_reverse(acc_ok), al_reverse(acc_amb));
  } else {
    const auto e = al_head(entries);
    const auto sig = xar_ts_entry_struct_sig(e, env, stbl);
    const auto hit = al_if(al_is_null(sig), [&]() { return nullptr; }, [&]() { return al_get(sigmap, sig); });
    const auto is_amb = (al_is_pair(hit) && al_is_pair(al_tail(hit)));
    if (!al_truthy(is_amb)) {
      return xar_ts_split_ambig_structs(
        al_tail(entries),
        sigmap,
        env,
        stbl,
        seen,
        al_cons(e, acc_ok),
        acc_amb
      );
    } else if (al_has(seen, sig)) {
      return xar_ts_split_ambig_structs(al_tail(entries), sigmap, env, stbl, seen, acc_ok, acc_amb);
    } else {
      return xar_ts_split_ambig_structs(
        al_tail(entries),
        sigmap,
        env,
        stbl,
        al_put(seen, sig, true),
        acc_ok,
        al_cons(std::vector<AlVal>{e, al_reverse(hit)}, acc_amb)
      );
    }
  }
}

/// Emit fail-closed TypeScript guards for struct impls sharing identical erased field-name sets.
[[nodiscard]] std::string xar_ts_ambig_clauses(std::string nm, auto ambigs, std::string vn, auto env, auto stbl, XarStrlist acc) {
  if (!al_is_pair(ambigs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto g = al_head(ambigs);
    const auto e = al_at_c<0>(g);
    const auto eenv = al_vec_get_or(e, int64_t{5}, env);
    const auto names = al_string_join(al_at_c<1>(g), ", ");
    const auto test = xar_impl_type_test_ex(
      al_at_c<1>(e),
      al_at_c<3>(e),
      al_at_c<4>(e),
      vn,
      "ts",
      al_at_c<2>(e),
      eenv,
      stbl
    );
    const auto msg = xar_escape_str(al_cat("ambiguous TypeScript struct dispatch for ", nm, ": ", names, " share identical fields (Alien resolves this statically)"));
    return xar_ts_ambig_clauses(
      nm,
      al_tail(ambigs),
      vn,
      env,
      stbl,
      al_cons(al_cat("  if (", test, ") {\n    throw new Error(", msg, ");\n  }\n"), acc)
    );
  }
}

/// Build TypeScript `"field" in x` property checks for every field of a declared struct interface.
[[nodiscard]] AlVal xar_ts_struct_in_checks(auto fnames, std::string vn, auto kw, auto acc) {
  if (!al_is_pair(fnames)) {
    return al_reverse(acc);
  } else {
    const auto raw = al_if(al_is_sym(al_head(fnames)), [&]() { return al_str(al_head(fnames)); }, [&]() { return al_head(fnames); });
    const auto fnm = xar_sanitize_ident(raw, "ts", kw);
    return xar_ts_struct_in_checks(
      al_tail(fnames),
      vn,
      kw,
      al_cons(al_cat("\"", fnm, "\" in ", vn), acc)
    );
  }
}

/// Runtime test a dispatching forwarder uses for one impl's concrete type (including primitives,
/// symbols, nil-inclusive booleans, structs, ADTs, primitive vectors, maps, and length-indexed
/// vectors), or `""` when the type has no cheap test and becomes the fallback clause.
[[nodiscard]] std::string xar_impl_type_test_ex(std::string tlab, int64_t vlen, std::string elem, std::string vn, std::string lang, std::string tystr, auto env, auto stbl) {
  const auto kw = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_kw(env); });
  const auto tkey = xar_impl_resolve_tkey(tlab, env, stbl);
  const auto vraws = al_if(al_is_null(tkey), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__adt_vraws_", tkey)); });
  const auto is_struct = ((!al_is_null(tkey)) && al_has(stbl, al_cat("__is_struct_", tkey)));
  if (al_equal(lang, "py")) {
    if (al_truthy(xar_pjtr_m_str_in(tlab, "int", "num", "number"))) {
      if (al_truthy(xar_str_eq2(tlab, "num", "number"))) {
        return al_cat("isinstance(", vn, ", (int, float)) and not isinstance(", vn, ", bool)");
      } else {
        return al_cat("isinstance(", vn, ", int) and not isinstance(", vn, ", bool)");
      }
    } else if (al_truthy(xar_pjtr_m_str_in(tlab, "bool", "i64", "f64", "str", "sym", "map"))) {
      return xar_pjtr_m_str_case(
        tlab,
        "bool"(al_cat("(", vn, " is None or isinstance(", vn, ", bool))")),
        "i64"(al_cat("isinstance(", vn, ", int) and not isinstance(", vn, ", bool)")),
        "f64"(al_cat("isinstance(", vn, ", float)")),
        "str"(al_cat("isinstance(", vn, ", str)")),
        "sym"(al_cat("isinstance(", vn, ", _AlSym)")),
        else_(al_cat("isinstance(", vn, ", dict)"))
      );
    } else if (al_truthy(xar_pjtr_m_str_in(tlab, "f64-vec", "f32-vec"))) {
      return xar_py_elem_guard(
        xar_impl_len_guard(al_cat("isinstance(", vn, ", list)"), vn, vlen, "py"),
        vn,
        "f64"
      );
    } else if (al_truthy(xar_pjtr_m_str_in(tlab, "i64-vec", "i32-vec", "u8-vec"))) {
      return xar_py_elem_guard(
        xar_impl_len_guard(al_cat("isinstance(", vn, ", list)"), vn, vlen, "py"),
        vn,
        "i64"
      );
    } else if (al_truthy(xar_pjtr_m_str_in(tlab, "list", "vec", "pvec"))) {
      return xar_py_elem_guard(
        xar_impl_len_guard(al_cat("isinstance(", vn, ", list)"), vn, vlen, "py"),
        vn,
        elem
      );
    } else if (!al_is_null(vraws)) {
      const auto tmod = xar_tkey_mod(tkey, stbl);
      const auto cls = xar_py_adt_variant_names(vraws, tmod, env, stbl, kw, nullptr);
      if (al_is_null(cls)) {
        return "";
      } else if (al_is_null(al_tail(cls))) {
        return al_cat("isinstance(", vn, ", ", al_head(cls), ")");
      } else {
        return al_cat("isinstance(", vn, ", (", al_string_join(cls, ", "), "))");
      }
    } else if (xar_ident_like_p(tystr)) {
      return al_cat("isinstance(", vn, ", ", tystr, ")");
    } else {
      return "";
    }
  } else if (al_truthy(xar_pjtr_m_str_in(tlab, "int", "num", "number"))) {
    if (al_truthy(xar_str_eq2(tlab, "num", "number"))) {
      return al_cat("(typeof ", vn, " === \"bigint\" || typeof ", vn, " === \"number\")");
    } else {
      return al_cat("typeof ", vn, " === \"bigint\"");
    }
  } else if (al_truthy(xar_pjtr_m_str_in(tlab, "bool", "i64", "f64", "str", "sym", "map"))) {
    return xar_pjtr_m_str_case(
      tlab,
      "bool"(al_cat("(", vn, " === null || typeof ", vn, " === \"boolean\")")),
      "i64"(al_cat("typeof ", vn, " === \"bigint\"")),
      "f64"(al_cat("typeof ", vn, " === \"number\"")),
      "str"(al_cat("typeof ", vn, " === \"string\"")),
      "sym"(al_cat("typeof ", vn, " === \"symbol\"")),
      else_(al_cat(vn, " instanceof Map"))
    );
  } else if (al_truthy(xar_pjtr_m_str_in(tlab, "f64-vec", "f32-vec", "i32-vec", "u8-vec"))) {
    const auto ct = xar_pjtr_m_str_case(
      tlab,
      "f64-vec"("Float64Array"),
      "f32-vec"("Float32Array"),
      "i32-vec"("Int32Array"),
      else_("Uint8Array")
    );
    return xar_impl_len_guard(al_cat(vn, " instanceof ", ct), vn, vlen, lang);
  } else if (al_truthy(xar_pjtr_m_str_in(tlab, "i64-vec", "list", "vec", "pvec"))) {
    return xar_impl_len_guard(al_cat("Array.isArray(", vn, ")"), vn, vlen, lang);
  } else if (!al_is_null(vraws)) {
    const auto tmod = xar_tkey_mod(tkey, stbl);
    const auto dtag = al_map_get_or(stbl, al_cat("__adt_dtag_", tkey), "tag");
    const auto chks = xar_js_adt_tag_checks(vraws, tmod, vn, dtag, lang, env, stbl, kw, nullptr);
    if (al_is_null(chks)) {
      return "";
    } else if (al_is_null(al_tail(chks))) {
      return al_cat("(", vn, " !== null && typeof ", vn, " === \"object\" && ", al_head(chks), ")");
    } else {
      return al_cat("(", vn, " !== null && typeof ", vn, " === \"object\" && (", al_string_join(chks, " || "), "))");
    }
  } else if (al_equal(lang, "ts") && al_truthy(is_struct)) {
    const auto fnames = al_get(stbl, tkey);
    const auto inchks = xar_ts_struct_in_checks(fnames, vn, kw, nullptr);
    const auto nf = xar_proper_list_len(fnames);
    if (al_is_null(inchks)) {
      return al_cat("(", vn, " !== null && typeof ", vn, " === \"object\" && !Array.isArray(", vn, ") && !(", vn, " instanceof Map) && Object.keys(", vn, ").length === 0)");
    } else {
      return al_cat("(", vn, " !== null && typeof ", vn, " === \"object\" && !Array.isArray(", vn, ") && ", al_string_join(inchks, " && "), " && Object.keys(", vn, ").length === ", al_str(nf), ")");
    }
  } else if (al_equal(lang, "js") && xar_ident_like_p(tystr) && (!xar_js_prim_tyname_p(tystr))) {
    return al_cat(vn, " instanceof ", tystr);
  } else {
    return "";
  }
}

/// Split dispatcher entries into those carrying a cheap runtime test and those without one.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_split_testable(auto entries, std::string lang, std::string vn, auto env, auto stbl, auto acc_t, auto acc_u) {
  if (al_is_null(entries)) {
    return std::make_tuple(al_reverse(acc_t), al_reverse(acc_u));
  } else {
    const auto e = al_head(entries);
    const auto eenv = al_vec_get_or(e, int64_t{5}, env);
    const auto tst = xar_impl_type_test_ex(
      al_at_c<1>(e),
      al_at_c<3>(e),
      al_at_c<4>(e),
      vn,
      lang,
      al_at_c<2>(e),
      eenv,
      stbl
    );
    if (al_len(tst) == int64_t{0}) {
      return xar_split_testable(al_tail(entries), lang, vn, env, stbl, acc_t, al_cons(e, acc_u));
    } else {
      return xar_split_testable(al_tail(entries), lang, vn, env, stbl, al_cons(e, acc_t), acc_u);
    }
  }
}

/// Order dispatcher entries so every testable impl is checked before the single untestable impl that
/// becomes the catch-all clause (a catch-all must never shadow a guarded one), with a `num` impl tested
/// after the `int`/`i64`/`f64` impls whose values it also accepts.
[[nodiscard]] AlVal xar_order_entries(auto entries, std::string lang, std::string vn, auto env, auto stbl) {
  const auto [tst0, unt] = xar_split_testable(entries, lang, vn, env, stbl, nullptr, nullptr);
  const auto tst = xar_num_impls_last(
    tst0,
    [=](auto e) -> AlVal {
      return al_at_c<1>(e);
    }
  );
  if (al_is_null(unt)) {
    return tst;
  } else {
    return xar_append_fast(tst, al_list(al_head(unt)));
  }
}

/// Check whether an impl defines a given trait method.
[[nodiscard]] bool xar_impl_has_member_p(auto f, std::string mlow) {
  return (!(al_is_null(xar_filter(
    xar_impl_members(f),
    [=](auto d) -> AlVal {
      return al_equal(al_string_downcase(xar_impl_member_name(d)), mlow);
    }
  ))));
}

/// Collect `(function-name head-label rendered-type sized-len elem-head impl-env)` for every impl record
/// defining one trait method, using each impl's own module scope for function names and type guards.
[[nodiscard]] AlVal xar_impl_entries_for(std::string mlow, std::string tkey, auto recs, auto lang, auto kw, auto env, auto emit_mod, auto stbl, auto acc) {
  if (al_is_null(recs)) {
    return al_reverse(acc);
  } else {
    const auto rec = al_head(recs);
    const auto f = xar_impl_rec_form(rec);
    const auto imod = xar_impl_rec_mod(rec);
    const auto ienv = xar_impl_rec_env(rec, env);
    const auto [_traw, ty] = xar_impl_hdr(f);
    return xar_impl_entries_for(
      mlow,
      tkey,
      al_tail(recs),
      lang,
      kw,
      env,
      emit_mod,
      stbl,
      [&]() -> AlVal {
        if (xar_impl_has_member_p(f, mlow)) {
          return al_cons(std::vector<AlVal>{
            xar_impl_fn_name_for(
              al_cat(xar_impl_base_raw_in(tkey, imod, ty), "-", mlow),
              imod,
              emit_mod,
              al_narrow<std::string>(lang),
              kw
            ),
            xar_ty_head_label(ty),
            xar_render_type_in(ty, lang, kw, ienv, xar_stbl_rust_dyn(stbl, lang)),
            xar_ty_sized_len(ty),
            xar_ty_elem_head(ty),
            ienv,
          }, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Index of the parameter a trait method dispatches on: the first one declared with the trait's own
/// type variable, or -1 when the header names none (such a method cannot be dispatched on).
[[nodiscard]] int64_t xar_trait_dispatch_idx_loop(auto params, std::string tyvar, int64_t i) {
  if (!al_is_pair(params)) {
    return int64_t{-1};
  } else {
    const auto [_ps, has_ty, ty] = xar_split_typed_item(al_head(params));
    if (al_truthy(has_ty) && al_is_sym(ty) && al_equal(al_string_downcase(al_str(ty)), tyvar)) {
      return i;
    } else {
      return xar_trait_dispatch_idx_loop(al_tail(params), tyvar, al_fx_add(i, int64_t{1}));
    }
  }
}

/// Dispatch parameter index of one trait method, read from the trait declaration when it is in scope.
[[nodiscard]] int64_t xar_trait_dispatch_idx(std::string mlow, auto tf) {
  if (al_is_null(tf)) {
    return int64_t{0};
  } else {
    const auto [_tr, tyvar] = xar_trait_hdr(tf);
    const auto decls = xar_filter(
      xar_trait_methods(tf),
      [=](auto d) -> AlVal {
        return al_equal(al_string_downcase(al_str(al_head(d))), mlow);
      }
    );
    if (al_is_null(decls) || al_equal(tyvar, "")) {
      return int64_t{-1};
    } else {
      return xar_trait_dispatch_idx_loop(al_head(al_tail(al_head(decls))), tyvar, int64_t{0});
    }
  }
}

/// Parameter names a forwarder declares, read from the trait method header when it is in scope and
/// from the defining impl member otherwise.
[[nodiscard]] AlVal xar_forwarder_params(std::string mlow, auto tf, auto impls, auto env, auto stbl, auto lang, auto kw) {
  const auto decls = [&]() -> AlVal {
    if (al_is_null(tf)) {
      return nullptr;
    } else {
      return xar_filter(
        xar_trait_methods(tf),
        [=](auto d) -> AlVal {
          return al_equal(al_string_downcase(al_str(al_head(d))), mlow);
        }
      );
    }
  }();
  const auto params = [&]() -> AlVal {
    if (!al_is_null(decls)) {
      return al_head(al_tail(al_head(decls)));
    } else {
      const auto ds = [&]() -> AlVal {
        if (al_is_null(impls)) {
          return nullptr;
        } else {
          return xar_filter(
            xar_impl_members(al_head(impls)),
            [=](auto d) -> AlVal {
              return al_equal(al_string_downcase(xar_impl_member_name(d)), mlow);
            }
          );
        }
      }();
      if (al_is_null(ds)) {
        return nullptr;
      } else {
        return al_head(al_tail(al_tail(al_head(ds))));
      }
    }
  }();
  const auto [pn, _pt] = xar_prep_struct_fields_in(params, env, stbl, lang, kw, nullptr, nullptr);
  return pn;
}

/// Emit the dispatch clauses of a multi-impl forwarder; unless `force-guard` is set, the last entry
/// stays unguarded so the forwarder always resolves to some impl.
[[nodiscard]] std::string xar_forwarder_clauses(auto entries, std::string pstr, std::string vn, std::string lang, bool force_guard, auto env, auto stbl, XarStrlist acc) {
  if (al_is_null(entries)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto e = al_head(entries);
    const auto eenv = al_vec_get_or(e, int64_t{5}, env);
    const auto last = ((!force_guard) && al_is_null(al_tail(entries)));
    const auto test = [&]() -> AlVal {
      if (al_truthy(last)) {
        return "";
      } else {
        return xar_impl_type_test_ex(
          al_at_c<1>(e),
          al_at_c<3>(e),
          al_at_c<4>(e),
          vn,
          lang,
          al_at_c<2>(e),
          eenv,
          stbl
        );
      }
    }();
    const auto call = al_cat(al_at_c<0>(e), "(", pstr, ")");
    return xar_forwarder_clauses(
      al_tail(entries),
      pstr,
      vn,
      lang,
      force_guard,
      env,
      stbl,
      al_cons([&]() -> AlVal {
        if (al_equal(lang, "py")) {
          if (al_len(test) == int64_t{0}) {
            return al_cat("    return ", call, "\n");
          } else {
            return al_cat("    if ", test, ":\n        return ", call, "\n");
          }
        } else {
          if (al_len(test) == int64_t{0}) {
            return al_cat("  return ", call, ";\n");
          } else {
            return al_cat("  if (", test, ") {\n    return ", call, ";\n  }\n");
          }
        }
      }(), acc)
    );
  }
}

/// Render the monomorphic forwarder for one trait method: a direct alias when a single impl provides
/// it, a first-argument type dispatch when several do, and fail-closed errors in TypeScript whenever
/// multiple struct impls share identical erased field-name sets; `ts-lhs` when non-empty emits an
/// assignment `(mod as any).nm = ...` for cross-namespace TypeScript impls.
[[nodiscard]] std::string xar_render_forwarder_ex(std::string nm, auto entries0, XarStrlist pns, std::string lang, int64_t didx, std::string ts_lhs, auto env, auto stbl) {
  const auto note = "Alien resolves this trait method statically; this view forwards to the impls.";
  const auto vn = al_if(((didx < int64_t{0}) || (didx >= xar_proper_list_len(pns))), [&]() { return ""; }, [&]() { return al_nth(didx, pns); });
  const auto use_assign = (al_equal(lang, "ts") && (al_len(ts_lhs) > int64_t{0}));
  if (al_equal(lang, "ts") && (!(al_equal(vn, ""))) && al_is_pair(al_tail(entries0))) {
    const auto sigmap = xar_ts_collect_struct_sigs(entries0, env, stbl, AlMap{});
    const auto [ok_entries, ambigs] = xar_ts_split_ambig_structs(entries0, sigmap, env, stbl, AlMap{}, nullptr, nullptr);
    if (!al_is_null(ambigs)) {
      const auto [tst, unt] = xar_split_testable(ok_entries, "ts", vn, env, stbl, nullptr, nullptr);
      const auto pstr = al_string_join(pns, ", ");
      const auto ok_code = xar_forwarder_clauses(tst, pstr, vn, "ts", true, env, stbl, nullptr);
      const auto amb_code = xar_ts_ambig_clauses(nm, ambigs, vn, env, stbl, nullptr);
      const auto tail_code = al_if(al_is_null(unt), [&]() { return al_cat("  throw new Error(", xar_escape_str(al_cat("no matching impl for ", nm)), ");\n"); }, [&]() { return al_cat("  return ", al_at_c<0>(al_head(unt)), "(", pstr, ");\n"); });
      if (al_truthy(use_assign)) {
        return al_cat("// ", note, "\n", ts_lhs, " = function(", xar_ts_any_params(pns, nullptr), "): any {\n", ok_code, amb_code, tail_code, "};\n\n");
      } else {
        return al_cat("// ", note, "\nexport function ", nm, "(", xar_ts_any_params(pns, nullptr), "): any {\n", ok_code, amb_code, tail_code, "}\n\n");
      }
    } else {
      const auto entries = xar_order_entries(entries0, lang, vn, env, stbl);
      if (al_is_null(al_tail(entries))) {
        if (al_truthy(use_assign)) {
          return al_cat("// ", note, "\n", ts_lhs, " = ", al_at_c<0>(al_head(entries)), ";\n\n");
        } else {
          return al_cat("// ", note, "\nexport const ", nm, " = ", al_at_c<0>(al_head(entries)), ";\n\n");
        }
      } else {
        const auto pstr = al_string_join(pns, ", ");
        const auto body = xar_forwarder_clauses(entries, pstr, vn, lang, false, env, stbl, nullptr);
        if (al_truthy(use_assign)) {
          return al_cat("// ", note, "\n", ts_lhs, " = function(", xar_ts_any_params(pns, nullptr), "): any {\n", body, "};\n\n");
        } else {
          return al_cat("// ", note, "\nexport function ", nm, "(", xar_ts_any_params(pns, nullptr), "): any {\n", body, "}\n\n");
        }
      }
    }
  } else {
    const auto entries = al_if(al_equal(vn, ""), [&]() { return al_list(al_head(entries0)); }, [&]() { return xar_order_entries(entries0, lang, vn, env, stbl); });
    if (al_is_null(al_tail(entries))) {
      if (al_equal(lang, "py")) {
        return al_cat("# ", note, "\n", nm, " = ", al_at_c<0>(al_head(entries)), "\n\n");
      } else if (al_truthy(use_assign)) {
        return al_cat("// ", note, "\n", ts_lhs, " = ", al_at_c<0>(al_head(entries)), ";\n\n");
      } else if (al_equal(lang, "ts")) {
        return al_cat("// ", note, "\nexport const ", nm, " = ", al_at_c<0>(al_head(entries)), ";\n\n");
      } else {
        return al_cat("// ", note, "\nconst ", nm, " = ", al_at_c<0>(al_head(entries)), ";\n\n");
      }
    } else {
      const auto pstr = al_string_join(pns, ", ");
      const auto body = xar_forwarder_clauses(entries, pstr, vn, lang, false, env, stbl, nullptr);
      if (al_equal(lang, "py")) {
        return al_cat("# ", note, "\ndef ", nm, "(", pstr, "):\n", body, "\n");
      } else if (al_truthy(use_assign)) {
        return al_cat("// ", note, "\n", ts_lhs, " = function(", xar_ts_any_params(pns, nullptr), "): any {\n", body, "};\n\n");
      } else if (al_equal(lang, "ts")) {
        return al_cat("// ", note, "\nexport function ", nm, "(", xar_ts_any_params(pns, nullptr), "): any {\n", body, "}\n\n");
      } else {
        return al_cat("// ", note, "\nfunction ", nm, "(", pstr, ") {\n", body, "}\n\n");
      }
    }
  }
}

/// Type every forwarder parameter `any` in TypeScript, since one forwarder spans several impls.
[[nodiscard]] std::string xar_ts_any_params(XarStrlist pns, XarStrlist acc) {
  if (al_is_null(pns)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    return xar_ts_any_params(al_tail(pns), al_cons(al_cat(al_head(pns), ": any"), acc));
  }
}

/// Method names a trait exposes, read from the declaration when it is in scope and from the first
/// impl otherwise.
[[nodiscard]] AlVal xar_trait_method_lows(auto tf, auto impls) {
  if (al_is_null(tf)) {
    if (al_is_null(impls)) {
      return nullptr;
    } else {
      return xar_map_list(
        xar_impl_members(al_head(impls)),
        [=](auto d) -> AlVal {
          return al_string_downcase(xar_impl_member_name(d));
        }
      );
    }
  } else {
    return xar_map_list(
      xar_trait_methods(tf),
      [=](auto d) -> AlVal {
        return al_string_downcase(al_str(al_head(d)));
      }
    );
  }
}

/// Qualified forwarder identifier for a trait method in Py/JS (`m__cmp` when declared in module `m`),
/// or bare identifier in TS/Rust where the enclosing namespace qualifies it.
[[nodiscard]] std::string xar_trait_fwd_ident(std::string mlow, auto tmod, std::string lang, auto kw) {
  const auto base = xar_sanitize_ident(mlow, lang, kw);
  if ((!al_is_null(tmod)) && al_truthy(xar_str_eq2(lang, "py", "js"))) {
    return xar_fix_ident_head(al_cat(xar_mod_flat_pfx(tmod, lang, kw), "__", base), kw);
  } else {
    return base;
  }
}

/// Emit every monomorphic forwarder of a trait once all its impls are known, skipping any method
/// name the trait's module already defines as an ordinary function.
[[nodiscard]] std::string xar_render_trait_forwarders_loop(auto mlows, std::string tkey, auto tf, auto recs, auto impls, auto env, auto emit_mod, bool ts_assign, auto stbl, auto lang, auto kw, XarStrlist acc) {
  if (al_is_null(mlows)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto mlow = al_head(mlows);
    const auto tmod = xar_trait_key_mod(tkey, stbl);
    const auto entries = xar_impl_entries_for(mlow, tkey, recs, lang, kw, env, emit_mod, stbl, nullptr);
    const auto skip = (al_is_null(entries) || (!(al_truthy(xar_trait_owns_method_p(tkey, mlow, stbl)))));
    const auto nm = xar_trait_fwd_ident(mlow, tmod, al_narrow<std::string>(lang), kw);
    const auto ts_lhs = al_if((ts_assign && (!al_is_null(tmod))), [&]() { return al_cat("(", xar_fmt_mod_path(tmod, "ts", kw), " as any).", nm); }, [&]() { return ""; });
    const auto code = [&]() -> AlVal {
      if (al_truthy(skip)) {
        return "";
      } else {
        return xar_render_forwarder_ex(
          nm,
          entries,
          xar_forwarder_params(mlow, tf, impls, env, stbl, lang, kw),
          al_narrow<std::string>(lang),
          xar_trait_dispatch_idx(mlow, tf),
          ts_lhs,
          env,
          stbl
        );
      }
    }();
    return xar_render_trait_forwarders_loop(
      al_tail(mlows),
      tkey,
      tf,
      recs,
      impls,
      env,
      emit_mod,
      ts_assign,
      stbl,
      lang,
      kw,
      al_if((al_len(code) == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(code, acc); })
    );
  }
}

/// Monomorphic forwarders for one trait, emitted beside its last impl so bare and qualified
/// trait-method calls resolve in Py/JS/TS across both same-module and cross-module impls.
[[nodiscard]] std::string xar_render_trait_forwarders(std::string tkey, auto env, auto stbl, auto lang) {
  const auto tf = xar_trait_form_of(tkey, stbl);
  const auto recs = xar_trait_impl_recs(tkey, stbl);
  const auto impls = xar_trait_impls(tkey, stbl);
  const auto kw = xar_env_kw(env);
  const auto tmod = xar_trait_key_mod(tkey, stbl);
  const auto cm = xar_env_curmod(env);
  const auto ts_wrap_ns = (al_equal(lang, "ts") && al_is_null(cm) && (!al_is_null(tmod)));
  const auto ts_assign = (al_equal(lang, "ts") &&
    (!al_is_null(cm)) &&
    (!al_is_null(tmod)) &&
    (!(al_equal(cm, tmod))));
  const auto emit_mod = cm;
  const auto body = xar_render_trait_forwarders_loop(
    xar_trait_method_lows(tf, impls),
    tkey,
    tf,
    recs,
    impls,
    env,
    emit_mod,
    al_truthy(ts_assign),
    stbl,
    lang,
    kw,
    nullptr
  );
  if (al_truthy(ts_wrap_ns) && (al_len(body) > int64_t{0})) {
    return al_cat("export namespace ", xar_fmt_mod_path(tmod, "ts", kw), " {\n", xar_indent_block(body, "  "), "}\n\n");
  } else {
    return body;
  }
}

/// Render the Rust forwarders of a trait: a generic free function per declared method, bounded by the
/// trait so a bare trait-method call resolves for every impl, and a concrete forwarder when only an
/// impl is in scope or a single impl provides a method no argument dispatches on (nothing could infer
/// the generic's type parameter at a call).
[[nodiscard]] std::string xar_rust_trait_fwd_loop(auto mlows, std::string tkey, auto tf, auto recs, auto env, auto stbl, auto kw, XarStrlist acc) {
  if (al_is_null(mlows)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto mlow = al_head(mlows);
    const auto defs = xar_filter(
      recs,
      [=](auto r) -> AlVal {
        return xar_impl_has_member_p(xar_impl_rec_form(r), mlow);
      }
    );
    const auto decls = [&]() -> AlVal {
      if (al_is_null(tf)) {
        return nullptr;
      } else {
        return xar_filter(
          xar_trait_methods(tf),
          [=](auto d) -> AlVal {
            return al_equal(al_string_downcase(al_str(al_head(d))), mlow);
          }
        );
      }
    }();
    return xar_rust_trait_fwd_loop(
      al_tail(mlows),
      tkey,
      tf,
      recs,
      env,
      stbl,
      kw,
      [&]() -> AlVal {
        if (al_is_null(defs) || (!(al_truthy(xar_trait_owns_method_p(tkey, mlow, stbl))))) {
          return acc;
        } else if ((!al_is_null(decls)) &&
          al_is_null(al_tail(defs)) &&
          al_is_null(xar_trait_dispatch_idxs(mlow, tf))) {
          return al_cons(xar_rust_concrete_forwarder(mlow, tkey, al_head(defs), env, stbl, kw), acc);
        } else if (!al_is_null(decls)) {
          return al_cons(xar_rust_generic_forwarder(mlow, al_head(decls), tf, tkey, env, stbl, kw), acc);
        } else if (!al_is_null(al_tail(defs))) {
          return acc;
        } else {
          return al_cons(xar_rust_concrete_forwarder(mlow, tkey, al_head(defs), env, stbl, kw), acc);
        }
      }()
    );
  }
}

/// Emit the generic Rust forwarder of one declared trait method, taking its implementing arguments as
/// a bounded type parameter and calling the method through that bound.
[[nodiscard]] std::string xar_rust_generic_forwarder(std::string mlow, auto decl, auto tf, std::string tkey, auto env, auto stbl, auto kw) {
  const auto [_tr, tyvar] = xar_trait_hdr(tf);
  const auto tv = al_if(al_equal(tyvar, ""), [&]() { return "A"; }, [&]() { return xar_pascal_ident(tyvar, kw); });
  const auto tvlow = al_if(al_equal(tyvar, ""), [&]() { return "a"; }, [&]() { return tyvar; });
  const auto stbl_tp = xar_stbl_with_tpset(stbl, al_put(AlMap{}, tvlow, tv));
  const auto tname = xar_trait_pascal_in(tkey, env, stbl, kw, "rust");
  const auto nm = xar_sanitize_ident(mlow, "rust", kw);
  const auto [_m, params, has_ret, ret] = xar_trait_method_parts(decl);
  const auto [pn, pt] = xar_prep_struct_fields_in(params, env, stbl_tp, "rust", kw, nullptr, nullptr);
  return al_cat("// ", xar_sanitize_comment(
    al_cat("Alien resolves trait method ", mlow, " statically; this view forwards through the trait bound."),
    true
  ), "\n", "pub fn ", nm, "<", tv, ": ", tname, (al_truthy(xar_str_in_list_p(mlow, xar_trait_default_lows(tf))) ? " + Clone" : ""), ">(", xar_pjtr_m_fmt_fields(pn, pt, "Val", "", "", ", ", nullptr), ") -> ", al_if(al_truthy(has_ret), [&]() { return xar_render_type_in(ret, "rust", kw, env, stbl_tp); }, [&]() { return "Val"; }), " {\n    ", xar_t18b_rust_fwd_call(tf, tv, nm, pn), "\n}\n\n");
}

/// Emit a concrete Rust forwarder for a method whose trait declaration is not in scope: call the
/// per-impl free function when the trait was never declared, or `<T as Trait>::m` when it was.
[[nodiscard]] std::string xar_rust_concrete_forwarder(std::string mlow, std::string tkey, auto rec, auto env, auto stbl, auto kw) {
  const auto impl = xar_impl_rec_form(rec);
  const auto imod = xar_impl_rec_mod(rec);
  const auto [_traw, ty] = xar_impl_hdr(impl);
  const auto has_trait = (!(al_is_null(xar_trait_form_of(tkey, stbl))));
  const auto d = al_head(xar_filter(
    xar_impl_members(impl),
    [=](auto m) -> AlVal {
      return al_equal(al_string_downcase(xar_impl_member_name(m)), mlow);
    }
  ));
  const auto tystr = xar_render_type_in(ty, "rust", kw, env, xar_stbl_rust_dyn(stbl, "rust"));
  const auto tname = xar_trait_pascal_in(tkey, env, stbl, kw, "rust");
  const auto nm = xar_sanitize_ident(mlow, "rust", kw);
  const auto target = [&]() -> AlVal {
    if (al_truthy(has_trait)) {
      return al_cat("<", tystr, " as ", tname, ">::", nm);
    } else {
      return xar_impl_fn_name_for(
        al_cat(xar_impl_base_raw_in(tkey, imod, ty), "-", mlow),
        imod,
        imod,
        "rust",
        kw
      );
    }
  }();
  const auto [params, has_ret, ret] = xar_def_sig_parts(d);
  const auto [pn, pt] = xar_prep_struct_fields_in(params, env, stbl, "rust", kw, nullptr, nullptr);
  return al_cat("// ", xar_sanitize_comment(
    al_cat("Alien resolves trait method ", mlow, " statically; this view forwards to the single impl."),
    true
  ), "\n", "pub fn ", nm, "(", xar_pjtr_m_fmt_fields(pn, pt, "Val", "", "", ", ", nullptr), ") -> ", al_if(al_truthy(has_ret), [&]() { return xar_render_type_in(ret, "rust", kw, env, stbl); }, [&]() { return "Val"; }), " {\n    ", target, "(", al_string_join(pn, ", "), ")\n}\n\n");
}

/// Monomorphic Rust forwarders for one trait, emitted in the trait's declaring module.
[[nodiscard]] std::string xar_rust_trait_forwarders(std::string tkey, auto env, auto stbl) {
  const auto tf = xar_trait_form_of(tkey, stbl);
  const auto recs = xar_trait_impl_recs(tkey, stbl);
  const auto impls = xar_trait_impls(tkey, stbl);
  return xar_rust_trait_fwd_loop(
    xar_trait_method_lows(tf, impls),
    tkey,
    tf,
    recs,
    env,
    stbl,
    xar_env_kw(env),
    nullptr
  );
}

/// Drop the trailing blank lines a nested rendered block carries, so an enclosing `impl` or class
/// closes right after its last item.
[[nodiscard]] std::string xar_trim_trailing_blank(std::string s) {
  const auto n = al_len(s);
  if ((n >= int64_t{2}) &&
    (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{10}) &&
    (al_at(s, al_fx_sub(n, int64_t{2})) == int64_t{10})) {
    return xar_trim_trailing_blank(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return s;
  }
}

/// Render a Wave-T9C `(impl (Ord i64) ...)` declaration: the member bodies plus the idiomatic impl
/// bundle each target uses (Python class, frozen JS object, typed TS dictionary, Rust impl block).
/// When a trait was never declared in this unit, Rust emits plain functions instead of inventing an
/// `impl` block and TypeScript omits the undeclared interface annotation. Parameterized impls become
/// constrained generic classes, factories or `impl<...>` blocks.
[[nodiscard]] AlVal xar_render_impl_env(auto f, auto env, auto stbl, auto lang) {
  if (al_equal(lang, "rust") &&
    al_truthy(xar_t18b_tkey_is_dyn_p(
      xar_resolve_trait_key_env(al_str(xar_t15_impl_trait(f)), env, stbl),
      stbl
    ))) {
    return xar_t18b_rust_dyn_impl(f, env, stbl);
  } else if (al_truthy(xar_t15_impl_p(f, env, stbl))) {
    return xar_t15_pjtr_impl(f, env, stbl, lang);
  } else {
    const auto [traw, ty] = xar_impl_hdr(f);
    const auto kw = xar_env_kw(env);
    const auto cm = xar_env_curmod(env);
    const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
    const auto tmod = xar_trait_key_mod(tkey, stbl);
    const auto has_trait = (!(al_is_null(xar_trait_form_of(tkey, stbl))));
    const auto tname = xar_trait_pascal_in(traw, env, stbl, kw, lang);
    const auto label = xar_impl_label_in(tkey, tname, ty, env, stbl, kw, al_narrow<std::string>(lang));
    const auto ds = xar_impl_members(f);
    const auto renamed = xar_impl_renamed_members_in(f, tkey, cm);
    const auto nms = xar_impl_member_names_in(f, tkey, env, lang, kw);
    const auto tbl = xar_impl_member_table(ds, nms, lang, kw, nullptr);
    const auto note = xar_sanitize_comment(
      al_cat("Alien impl (", tname, " ", xar_ty_expr_label(ty), ")"),
      true
    );
    const auto recs = xar_trait_impl_recs(tkey, stbl);
    const auto is_last = xar_impl_is_last_rec_p(f, cm, recs);
    const auto rs_emit_fwd = [&]() -> AlVal {
      if (al_truthy(has_trait)) {
        return al_and(
          al_equal(cm, tmod),
          [&]() -> AlVal {
            return xar_impl_is_last_in_mod_p(f, cm, tmod, recs);
          }
        );
      } else {
        return is_last;
      }
    }();
    const auto fwd = [&]() -> AlVal {
      if (al_equal(lang, "rust")) {
        if (al_truthy(rs_emit_fwd)) {
          return xar_rust_trait_forwarders(tkey, env, stbl);
        } else {
          return "";
        }
      } else if (!al_truthy(is_last)) {
        return "";
      } else {
        return xar_render_trait_forwarders(tkey, env, stbl, lang);
      }
    }();
    const auto [tvars, bounds, stbl_ip] = xar_impl_tparams(f, stbl, al_narrow<std::string>(lang), kw);
    const auto tystr = xar_render_type_in(ty, lang, kw, env, xar_stbl_rust_dyn(stbl_ip, lang));
    const auto cnote = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat(" requires ", xar_bounds_note_in(tvars, bounds, env, stbl, kw, al_narrow<std::string>(lang), nullptr)); });
    if (al_equal(lang, "py")) {
      const auto bodies = xar_render_impl_bodies(renamed, env, stbl, lang, nullptr);
      return al_cat(bodies, "# ", note, cnote, "\nclass ", label, xar_py_tgen(tvars, bounds, env, stbl, kw, nullptr), ":\n", al_if(al_is_null(tbl), [&]() { return "    pass\n"; }, [&]() { return xar_impl_py_binds(tbl, nullptr); }), "\n", fwd);
    } else if (al_equal(lang, "js")) {
      const auto bodies = xar_render_impl_bodies(renamed, env, stbl, lang, nullptr);
      return al_cat(bodies, "/** ", note, xar_sanitize_comment(cnote, true), al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat(" @template ", al_string_join(tvars, ", ")); }), " @type {", tname, "<", xar_sanitize_comment(tystr, true), ">} */\n", "const ", label, " = Object.freeze({", al_if(al_is_null(tbl), [&]() { return ""; }, [&]() { return al_cat(" ", xar_impl_obj_entries(tbl, nullptr), " "); }), "});\n\n", fwd);
    } else if (al_equal(lang, "ts") && (!al_is_null(tvars))) {
      const auto bodies = xar_render_impl_bodies(renamed, env, stbl, lang, nullptr);
      const auto ents = xar_ts_impl_entries(f, ty, tbl, xar_impl_tpset_of(tvars, f), env, stbl, kw);
      return al_cat(bodies, "/** ", note, " */\n", "const ", label, " = ", xar_br_tgen(tvars, bounds, env, stbl, kw, "ts", nullptr), "()", al_if(al_truthy(has_trait), [&]() { return al_cat(": ", tname, "<", tystr, ">"); }, [&]() { return ""; }), " => ({", al_if((al_len(ents) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" ", ents, " "); }), "});\n\n", fwd);
    } else if (al_equal(lang, "ts")) {
      const auto bodies = xar_render_impl_bodies(renamed, env, stbl, lang, nullptr);
      const auto tann = al_if(al_truthy(has_trait), [&]() { return al_cat(": ", tname, "<", tystr, ">"); }, [&]() { return ""; });
      const auto ents = xar_ts_impl_entries(f, ty, tbl, AlMap{}, env, stbl, kw);
      return al_cat(bodies, "/** ", note, " */\n", "const ", label, tann, " = {", al_if((al_len(ents) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" ", ents, " "); }), "};\n\n", fwd);
    } else if (al_truthy(has_trait)) {
      return al_cat("// ", note, "\nimpl", xar_br_tgen(tvars, bounds, env, stbl, kw, "rust", nullptr), " ", tname, " for ", tystr, " {\n", xar_trim_trailing_blank(xar_render_impl_rust_items_of(f, env, stbl)), "}\n\n", fwd);
    } else {
      return al_cat("// ", note, " (trait ", tname, " not declared in this unit)\n", xar_render_impl_bodies(renamed, env, stbl, "rust", nullptr), fwd);
    }
  }
}

/// Emit `this.field = field;` constructor assignments for a frozen JS struct class.
[[nodiscard]] AlVal xar_js_struct_assigns(auto fs, auto acc) {
  if (al_is_null(fs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xar_js_struct_assigns(
      al_tail(fs),
      al_cons(al_cat("    this.", al_head(fs), " = ", al_head(fs), ";\n"), acc)
    );
  }
}

/// Render an `(export ...)` form as a sanitized target-language comment listing exported symbols.
[[nodiscard]] AlVal xar_render_export(auto args, auto lang) {
  const auto cmt = (al_equal(lang, "py") ? "# export: " : "// export: ");
  const auto names = xar_export_names(args, nullptr);
  return al_cat(cmt, xar_sanitize_comment(al_string_join(names, ", "), nullptr), "\n\n");
}

/// Stringify the symbol list of an `(export ...)` declaration for comment rendering, tolerating malformed dotted tails.
[[nodiscard]] XarStrlist xar_export_names(auto args, XarStrlist acc) {
  if (al_is_pair(args)) {
    const auto a = al_head(args);
    const auto s = al_if(al_is_sym(a), [&]() { return al_str(a); }, [&]() { return al_format_sexp(a); });
    return xar_export_names(al_tail(args), al_cons(s, acc));
  } else if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto s = al_if(al_is_sym(args), [&]() { return al_str(args); }, [&]() { return al_format_sexp(args); });
    return al_reverse(al_cons(s, acc));
  }
}

/// Prepare ADT variant fields for target emission, wrapping self-referential Rust field types in
/// `Box<...>`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_prep_data_fields_in(auto fields, auto env, auto stbl, auto lang, auto kw, auto tlow, auto acc_n, auto acc_t, auto acc_rt) {
  if (!al_is_pair(fields)) {
    return std::make_tuple(al_reverse(acc_n), al_reverse(acc_t), al_reverse(acc_rt));
  } else {
    const auto [fsym, has_ty, ty] = xar_split_typed_item(al_head(fields));
    const auto fnm = xar_sanitize_ident(al_str(fsym), lang, kw);
    const auto fty = al_if(al_truthy(has_ty), [&]() { return xar_render_type_in(ty, lang, kw, env, stbl); }, [&]() { return nullptr; });
    const auto is_self = al_and(
      has_ty,
      [&]() -> AlVal {
        return ((al_is_sym(ty) && al_equal(al_string_downcase(al_str(ty)), tlow)) ||
          (al_is_pair(ty) &&
            al_is_sym(al_head(ty)) &&
            al_equal(al_string_downcase(al_str(al_head(ty))), tlow)));
      }
    );
    const auto base_r = al_if(al_is_null(fty), [&]() { return "Val"; }, [&]() { return fty; });
    const auto rty = al_if(al_truthy(is_self), [&]() { return al_cat("Box<", base_r, ">"); }, [&]() { return base_r; });
    return xar_prep_data_fields_in(
      al_tail(fields),
      env,
      stbl,
      lang,
      kw,
      tlow,
      al_cons(fnm, acc_n),
      al_cons(fty, acc_t),
      al_cons(rty, acc_rt)
    );
  }
}

/// Emit a JSDoc `/** ... */` signature comment for a JS ADT variant constructor function.
[[nodiscard]] AlVal xar_js_data_jsdoc(auto fs, auto ts, auto ret_ty, auto tvars, auto acc) {
  if (al_is_null(fs)) {
    const auto acc1 = al_if(al_is_null(tvars), [&]() { return acc; }, [&]() { return al_cons(al_cat("@template ", al_string_join(tvars, ", ")), acc); });
    const auto acc2 = al_cons(al_cat("@returns {", ret_ty, "}"), acc1);
    return al_cat("/** ", xar_sanitize_comment(al_string_join(al_reverse(acc2), " "), true), " */\n");
  } else {
    const auto ty = al_if(al_is_null(al_head(ts)), [&]() { return "*"; }, [&]() { return al_head(ts); });
    return xar_js_data_jsdoc(
      al_tail(fs),
      al_tail(ts),
      ret_ty,
      tvars,
      al_cons(al_cat("@param {", ty, "} ", al_head(fs)), acc)
    );
  }
}

/// Check whether any variant alias entry in a Python ADT shares the ADT's own class name `tname`.
[[nodiscard]] AlVal xar_py_data_has_self_p(auto nms, auto tname, auto alias_gen) {
  if (al_is_null(nms)) {
    return nullptr;
  } else if (al_equal(al_head(nms), tname) || al_equal(al_head(nms), al_cat(tname, alias_gen))) {
    return true;
  } else {
    return xar_py_data_has_self_p(al_tail(nms), tname, alias_gen);
  }
}

/// Render an ADT as frozen Python dataclasses for each variant followed by a union type alias,
/// avoiding runtime clobbering of `class T` whenever any variant shares the ADT's exact class name.
[[nodiscard]] AlVal xar_render_data_py_in(auto variants, auto env, auto tname, auto tlow, auto tvars, auto stbl, auto kw, auto acc_cls, auto acc_nm) {
  const auto cls_gen = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("(Generic[", al_string_join(tvars, ", "), "])"); });
  const auto alias_gen = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("[", al_string_join(tvars, ", "), "]"); });
  if (al_is_null(variants)) {
    const auto has_self = xar_py_data_has_self_p(acc_nm, tname, alias_gen);
    const auto alias = [&]() -> AlVal {
      if (al_is_null(acc_nm)) {
        return al_cat(tname, " = object\n\n");
      } else if (al_is_null(al_tail(acc_nm)) && al_truthy(has_self)) {
        return "";
      } else if (al_truthy(has_self)) {
        return al_cat("# union ", tname, " = ", al_string_join(al_reverse(acc_nm), " | "), "\n\n");
      } else {
        return al_cat(tname, " = ", al_string_join(al_reverse(acc_nm), " | "), "\n\n");
      }
    }();
    return al_cat(al_bytes_concat(al_reverse(acc_cls)), alias);
  } else {
    const auto v = al_head(variants);
    const auto vraw = al_if(al_is_pair(v), [&]() { return al_str(al_head(v)); }, [&]() { return al_str(v); });
    const auto cname = xar_lookup_pascal_in(vraw, env, stbl, kw, "py");
    const auto fields = al_if(al_is_pair(v), [&]() { return al_tail(v); }, [&]() { return nullptr; });
    const auto [fnames, ftypes, _rtypes] = xar_prep_data_fields_in(fields, env, stbl, "py", kw, tlow, nullptr, nullptr, nullptr);
    const auto flines = al_if(al_is_null(fnames), [&]() { return "    pass\n"; }, [&]() { return xar_pjtr_m_fmt_fields(fnames, ftypes, "object", "    ", "\n", "", nullptr); });
    const auto cls = al_cat("@dataclass(frozen=True)\nclass ", cname, cls_gen, ":\n", flines, "\n");
    return xar_render_data_py_in(
      al_tail(variants),
      env,
      tname,
      tlow,
      tvars,
      stbl,
      kw,
      al_cons(cls, acc_cls),
      al_cons(al_cat(cname, alias_gen), acc_nm)
    );
  }
}

/// Render an ADT as a `#[derive(Debug, Clone, PartialEq)] pub enum` with `Box<T>` on recursive fields.
[[nodiscard]] AlVal xar_render_data_rust_in(auto variants, auto env, auto tname, auto tlow, auto tvars, auto stbl, auto kw, auto acc) {
  const auto tgen = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(tvars, ", "), ">"); });
  if (al_is_null(variants)) {
    return al_cat("#[derive(Debug, Clone, PartialEq)]\npub enum ", tname, tgen, " {\n", al_bytes_concat(al_reverse(acc)), "}\n\n");
  } else {
    const auto v = al_head(variants);
    const auto vraw = al_if(al_is_pair(v), [&]() { return al_str(al_head(v)); }, [&]() { return al_str(v); });
    const auto cname = xar_lookup_pascal_in(vraw, env, stbl, kw, "rust");
    const auto fields = al_if(al_is_pair(v), [&]() { return al_tail(v); }, [&]() { return nullptr; });
    const auto [_fn, _ft, rtypes] = xar_prep_data_fields_in(fields, env, stbl, "rust", kw, tlow, nullptr, nullptr, nullptr);
    const auto line = al_if(al_is_null(rtypes), [&]() { return al_cat("    ", cname, ",\n"); }, [&]() { return al_cat("    ", cname, "(", al_string_join(rtypes, ", "), "),\n"); });
    return xar_render_data_rust_in(
      al_tail(variants),
      env,
      tname,
      tlow,
      tvars,
      stbl,
      kw,
      al_cons(line, acc)
    );
  }
}

/// Render an ADT as a discriminated TypeScript union type plus exported constructor functions using
/// the collision-free tag.
[[nodiscard]] AlVal xar_render_data_ts_in(auto variants, auto env, auto tname, auto tlow, auto tvars, auto stbl, auto kw, auto dtag, auto acc_ty, auto acc_fn) {
  const auto tgen = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(tvars, ", "), ">"); });
  if (al_is_null(variants)) {
    const auto tline = al_cat("export type ", tname, tgen, " = ", al_if(al_is_null(acc_ty), [&]() { return "never"; }, [&]() { return al_string_join(al_reverse(acc_ty), " | "); }), ";\n");
    return al_cat(tline, al_bytes_concat(al_reverse(acc_fn)), "\n");
  } else {
    const auto v = al_head(variants);
    const auto vraw = al_if(al_is_pair(v), [&]() { return al_str(al_head(v)); }, [&]() { return al_str(v); });
    const auto cname = xar_lookup_pascal_in(vraw, env, stbl, kw, "ts");
    const auto fields = al_if(al_is_pair(v), [&]() { return al_tail(v); }, [&]() { return nullptr; });
    const auto [fnames, ftypes, _rt] = xar_prep_data_fields_in(fields, env, stbl, "ts", kw, tlow, nullptr, nullptr, nullptr);
    const auto vty = al_if(al_is_null(fnames), [&]() { return al_cat("{ ", dtag, ": \"", cname, "\" }"); }, [&]() { return al_cat("{ ", dtag, ": \"", cname, "\"; ", xar_pjtr_m_fmt_fields(fnames, ftypes, "unknown", "", "", "; ", nullptr), " }"); });
    const auto fparams = xar_fmt_ts_params(fnames, ftypes, nullptr);
    const auto ret_obj = al_if(al_is_null(fnames), [&]() { return al_cat("{ ", dtag, ": \"", cname, "\" }"); }, [&]() { return al_cat("{ ", dtag, ": \"", cname, "\", ", al_string_join(fnames, ", "), " }"); });
    const auto fn = al_cat("export function ", cname, tgen, "(", fparams, "): ", tname, tgen, " { return ", ret_obj, "; }\n");
    return xar_render_data_ts_in(
      al_tail(variants),
      env,
      tname,
      tlow,
      tvars,
      stbl,
      kw,
      dtag,
      al_cons(vty, acc_ty),
      al_cons(fn, acc_fn)
    );
  }
}

/// Render an ADT as a JSDoc `@typedef` tagged union plus constructor functions using the
/// collision-free discriminant tag.
[[nodiscard]] AlVal xar_render_data_js_in(auto variants, auto env, auto tname, auto tlow, auto tvars, auto stbl, auto kw, auto dtag, auto acc_ty, auto acc_fn) {
  const auto tmpl = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("@template ", al_string_join(tvars, ", "), " "); });
  const auto ret_t = al_if(al_is_null(tvars), [&]() { return tname; }, [&]() { return al_cat(tname, "<", al_string_join(tvars, ", "), ">"); });
  if (al_is_null(variants)) {
    const auto tdef = al_cat("/** ", tmpl, "@typedef {", xar_sanitize_comment(
      al_if(al_is_null(acc_ty), [&]() { return "Object"; }, [&]() { return al_string_join(al_reverse(acc_ty), " | "); }),
      true
    ), "} ", xar_sanitize_comment(tname, true), " */\n");
    return al_cat(tdef, al_bytes_concat(al_reverse(acc_fn)), "\n");
  } else {
    const auto v = al_head(variants);
    const auto vraw = al_if(al_is_pair(v), [&]() { return al_str(al_head(v)); }, [&]() { return al_str(v); });
    const auto cname = xar_lookup_pascal_in(vraw, env, stbl, kw, "js");
    const auto fields = al_if(al_is_pair(v), [&]() { return al_tail(v); }, [&]() { return nullptr; });
    const auto [fnames, ftypes, _rt] = xar_prep_data_fields_in(fields, env, stbl, "js", kw, tlow, nullptr, nullptr, nullptr);
    const auto vty = al_if(al_is_null(fnames), [&]() { return al_cat("{ ", dtag, ": \"", cname, "\" }"); }, [&]() { return al_cat("{ ", dtag, ": \"", cname, "\", ", xar_pjtr_m_fmt_fields(fnames, ftypes, "*", "", "", ", ", nullptr), " }"); });
    const auto jsdoc = xar_js_data_jsdoc(fnames, ftypes, ret_t, tvars, nullptr);
    const auto fparams = al_string_join(fnames, ", ");
    const auto ret_obj = al_if(al_is_null(fnames), [&]() { return al_cat("{ ", dtag, ": \"", cname, "\" }"); }, [&]() { return al_cat("{ ", dtag, ": \"", cname, "\", ", al_string_join(fnames, ", "), " }"); });
    const auto fn = al_cat(jsdoc, "function ", cname, "(", fparams, ") { return ", ret_obj, "; }\n");
    return xar_render_data_js_in(
      al_tail(variants),
      env,
      tname,
      tlow,
      tvars,
      stbl,
      kw,
      dtag,
      al_cons(vty, acc_ty),
      al_cons(fn, acc_fn)
    );
  }
}

/// Dispatch a `(data ...)` ADT declaration to Python, JS, TS, or Rust using its precomputed
/// discriminant tag and type params.
[[nodiscard]] AlVal xar_render_data_env(auto form, auto env, auto stbl, auto lang) {
  const auto [_tsym, tname_raw, tparams] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto tlow = al_string_downcase(tname_raw);
  const auto kw = xar_env_kw(env);
  const auto tname = xar_lookup_pascal_in(tname_raw, env, stbl, kw, lang);
  const auto [tvars, tpset] = xar_disambig_tparams(tparams, kw, nullptr);
  const auto stbl_tp = xar_stbl_rust_dyn(xar_stbl_with_hdr_params(stbl, tpset, tparams), lang);
  const auto variants = al_tail(al_tail(form));
  const auto cm = xar_env_curmod(env);
  const auto dkey = al_if(al_is_null(cm), [&]() { return tlow; }, [&]() { return al_cat(cm, "/", tlow); });
  const auto dt = al_if(al_is_null(stbl), [&]() { return nullptr; }, [&]() { return al_get(stbl, al_cat("__adt_dtag_", dkey)); });
  const auto dtag = al_if(al_is_null(dt), [&]() { return "tag"; }, [&]() { return dt; });
  if (al_equal(lang, "py")) {
    return xar_render_data_py_in(variants, env, tname, tlow, tvars, stbl_tp, kw, nullptr, nullptr);
  } else if (al_equal(lang, "js")) {
    return xar_render_data_js_in(
      variants,
      env,
      tname,
      tlow,
      tvars,
      stbl_tp,
      kw,
      dtag,
      nullptr,
      nullptr
    );
  } else if (al_equal(lang, "ts")) {
    return xar_render_data_ts_in(
      variants,
      env,
      tname,
      tlow,
      tvars,
      stbl_tp,
      kw,
      dtag,
      nullptr,
      nullptr
    );
  } else {
    return xar_render_data_rust_in(variants, env, tname, tlow, tvars, stbl_tp, kw, nullptr);
  }
}

/// Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` alias declaration across
/// Python (PEP 695), JS (JSDoc `@typedef`), TypeScript (`export type`), and Rust (`pub type`).
[[nodiscard]] AlVal xar_render_type_alias_env(auto form, auto env, auto stbl, auto lang) {
  const auto [_tsym, tname_raw, tparams] = xar_split_type_hdr(al_head(al_tail(form)));
  const auto target_ty = al_head(al_tail(al_tail(form)));
  const auto kw = xar_env_kw(env);
  const auto cname = xar_lookup_pascal_in(tname_raw, env, stbl, kw, lang);
  const auto [tvars, tpset] = xar_disambig_tparams(tparams, kw, nullptr);
  const auto stbl_tp = xar_stbl_rust_dyn(xar_stbl_with_hdr_params(stbl, tpset, tparams), lang);
  const auto rhs = xar_render_type_in(target_ty, lang, kw, env, stbl_tp);
  if (al_equal(lang, "py")) {
    const auto tgen = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("[", al_string_join(tvars, ", "), "]"); });
    return al_cat("type ", cname, tgen, " = ", rhs, "\n\n");
  } else if (al_equal(lang, "js")) {
    const auto tmpl = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("@template ", al_string_join(tvars, ", "), " "); });
    return al_cat("/** ", tmpl, "@typedef {", xar_sanitize_comment(rhs, true), "} ", xar_sanitize_comment(cname, true), " */\n\n");
  } else if (al_equal(lang, "ts")) {
    const auto tgen = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(tvars, ", "), ">"); });
    return al_cat("export type ", cname, tgen, " = ", rhs, ";\n\n");
  } else {
    const auto tgen = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(tvars, ", "), ">"); });
    return al_cat("pub type ", cname, tgen, " = ", rhs, ";\n\n");
  }
}

/// Tail-recursively prepend an indentation prefix to every non-empty line in a rendered multi-line
/// block.
[[nodiscard]] AlVal xar_indent_lines_loop(auto s, auto i, auto n, auto pad, auto start, auto acc) {
  if (i >= n) {
    if (start < n) {
      return al_bytes_concat(al_reverse(al_cons(al_sub(s, start, n), al_cons(pad, acc))));
    } else {
      return al_bytes_concat(al_reverse(acc));
    }
  } else if (al_at(s, i) == int64_t{10}) {
    const auto line = al_sub(s, start, al_fx_add(i, int64_t{1}));
    if (i == start) {
      return xar_indent_lines_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        pad,
        al_fx_add(i, int64_t{1}),
        al_cons("\n", acc)
      );
    } else {
      return xar_indent_lines_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        pad,
        al_fx_add(i, int64_t{1}),
        al_cons(line, al_cons(pad, acc))
      );
    }
  } else {
    return xar_indent_lines_loop(s, al_fx_add(i, int64_t{1}), n, pad, start, acc);
  }
}

/// Indent every non-blank line of a rendered code block (used when nesting TS namespaces and Rust `pub
/// mod` blocks).
[[nodiscard]] AlVal xar_indent_block(auto s, auto pad) {
  return xar_indent_lines_loop(s, int64_t{0}, al_len(s), pad, int64_t{0}, nullptr);
}

/// Parse optional `:as <alias>` and `:only (<syms>)` modifiers from an `(import ...)` form.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_parse_import_opts(auto opts, auto has_al, auto alias, auto has_on, auto onlys) {
  if (!al_is_pair(opts)) {
    return std::make_tuple(has_al, alias, has_on, onlys);
  } else {
    const auto kw = al_head(opts);
    if (al_is_sym(kw) && al_is_pair(al_tail(opts))) {
      const auto ks = al_string_downcase(al_str(kw));
      if (al_equal(ks, ":as")) {
        return xar_parse_import_opts(
          al_tail(al_tail(opts)),
          true,
          al_head(al_tail(opts)),
          has_on,
          onlys
        );
      } else if (al_equal(ks, ":only")) {
        return xar_parse_import_opts(
          al_tail(al_tail(opts)),
          has_al,
          alias,
          true,
          al_head(al_tail(opts))
        );
      } else {
        return std::make_tuple(has_al, alias, has_on, onlys);
      }
    } else {
      return std::make_tuple(has_al, alias, has_on, onlys);
    }
  }
}

/// Sanitize a list of imported symbol names into target-language identifiers.
[[nodiscard]] AlVal xar_san_sym_list(auto xs, auto lang, auto kw, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs)) {
    return xar_san_sym_list(
      al_tail(xs),
      lang,
      kw,
      al_cons(xar_sanitize_ident(al_str(al_head(xs)), lang, kw), acc)
    );
  } else {
    return al_reverse(acc);
  }
}

/// Format TypeScript `:only` ES import specifiers while filtering out `(module, chosen-id)` pairs
/// already emitted in `seen`, adding `as <alias>` when prescan disambiguated a colliding name.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_ts_fmt_only_specs_seen(auto only_l, auto mlow, auto stbl, auto seen, auto acc) {
  if (al_is_null(only_l)) {
    return std::make_tuple(al_reverse(acc), seen);
  } else {
    const auto sym_id = al_head(only_l);
    const auto chosen = al_if(al_is_null(stbl), [&]() { return sym_id; }, [&]() { return al_map_get_or(stbl, al_cat("__ts_ext_only_", mlow, ":", sym_id), sym_id); });
    const auto skey = al_cat("only:", mlow, ":", chosen);
    if (al_has(seen, skey)) {
      return xar_ts_fmt_only_specs_seen(al_tail(only_l), mlow, stbl, seen, acc);
    } else {
      const auto spec = al_if(al_equal(chosen, sym_id), [&]() { return sym_id; }, [&]() { return al_cat(sym_id, " as ", chosen); });
      return xar_ts_fmt_only_specs_seen(
        al_tail(only_l),
        mlow,
        stbl,
        al_put(seen, skey, true),
        al_cons(spec, acc)
      );
    }
  }
}

/// Format TypeScript `:only` ES import specifiers without prior-emission filtering.
[[nodiscard]] AlVal xar_ts_fmt_only_specs(auto only_l, auto mlow, auto stbl, auto acc) {
  const auto [specs, _seen] = xar_ts_fmt_only_specs_seen(only_l, mlow, stbl, AlMap{}, acc);
  return al_string_join(specs, ", ");
}

/// Render an external TypeScript ES `import` while deduplicating individual `:only` bindings and
/// namespace aliases against `seen` so overlapping hoisted/top-level imports never redeclare bindings.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_ts_render_ext_import_seen(auto args, auto stbl, auto seen) {
  if (al_is_null(args) || (!al_is_sym(al_head(args)))) {
    return std::make_tuple("", seen);
  } else {
    const auto mraw = al_str(al_head(args));
    const auto mlow = al_string_downcase(mraw);
    const auto kw = xar_stbl_kw(stbl, "ts");
    const auto mpath = al_cat("./", al_string_join(xar_split_dot_loop(mraw, int64_t{0}, al_len(mraw), int64_t{0}, nullptr), "/"));
    const auto msan = xar_sanitize_ident(mraw, "ts", kw);
    const auto [has_al, alias, has_on, onlys] = xar_parse_import_opts(al_tail(args), nullptr, nullptr, nullptr, nullptr);
    const auto only_l = al_if((al_truthy(has_on) && al_truthy(xar_proper_list_p(onlys))), [&]() { return xar_san_sym_list(onlys, "ts", kw, nullptr); }, [&]() { return nullptr; });
    if (!al_is_null(only_l)) {
      const auto [specs, seen2] = xar_ts_fmt_only_specs_seen(only_l, mlow, stbl, seen, nullptr);
      if (al_is_null(specs)) {
        return std::make_tuple("", seen2);
      } else {
        const auto acmt = al_if(al_truthy(has_al), [&]() { return al_cat(" // as ", xar_sanitize_comment(al_str(alias), nullptr)); }, [&]() { return ""; });
        return std::make_tuple(al_cat("import { ", al_string_join(specs, ", "), " } from ", xar_escape_str(mpath), ";", acmt, "\n\n"), seen2);
      }
    } else {
      const auto want_id = al_if(al_truthy(has_al), [&]() { return xar_sanitize_ident(al_str(alias), "ts", kw); }, [&]() { return msan; });
      const auto chosen = al_if(al_is_null(stbl), [&]() { return want_id; }, [&]() { return al_map_get_or(stbl, al_cat("__ts_ext_id_", mlow, ":", want_id), want_id); });
      const auto skey = al_cat("mod:", mlow, ":", chosen);
      if (al_has(seen, skey)) {
        return std::make_tuple("", seen);
      } else {
        return std::make_tuple(al_cat("import * as ", chosen, " from ", xar_escape_str(mpath), ";\n\n"), al_put(seen, skey, true));
      }
    }
  }
}

/// Format `:only` import symbols for Rust, preserving PascalCase for traits declared in inline module `mlow`.
[[nodiscard]] AlVal xar_rust_only_syms(auto xs, std::string mlow, auto stbl, auto kw, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else {
    const auto raw = al_str(al_head(xs));
    const auto low = al_string_downcase(raw);
    const auto tkey = al_cat(mlow, "/", low);
    const auto nm = [&]() -> AlVal {
      if ((!al_is_null(stbl)) && al_has(stbl, al_cat("__trait_", tkey))) {
        const auto hit = al_get(stbl, al_cat("__trait_pascal_", tkey));
        return xar_fix_ident_head(
          al_if(al_is_null(hit), [&]() { return xar_pascal_loop(raw, int64_t{0}, al_len(raw), true, nullptr); }, [&]() { return hit; }),
          kw
        );
      } else {
        return xar_sanitize_ident(raw, "rust", kw);
      }
    }();
    return xar_rust_only_syms(al_tail(xs), mlow, stbl, kw, al_cons(nm, acc));
  }
}

/// Render an `(import ...)` form per target (eliding flattened inline-module imports in Py/JS,
/// emitting `use crate::...` in Rust, and honoring disambiguated TS external import aliases).
[[nodiscard]] AlVal xar_render_import_in(auto args, auto lang, auto stbl) {
  if (al_is_null(args) || (!al_is_sym(al_head(args)))) {
    return "";
  } else {
    const auto mraw = al_str(al_head(args));
    const auto mlow = al_string_downcase(mraw);
    if (al_truthy(xar_str_eq2(lang, "py", "js")) && al_truthy(xar_inline_mod_p(mlow, stbl))) {
      return "";
    } else {
      const auto kw = xar_stbl_kw(stbl, lang);
      const auto [has_al, alias, has_on, onlys] = xar_parse_import_opts(al_tail(args), nullptr, nullptr, nullptr, nullptr);
      const auto only_l = al_if((al_truthy(has_on) && al_truthy(xar_proper_list_p(onlys))), [&]() { return xar_san_sym_list(onlys, lang, kw, nullptr); }, [&]() { return nullptr; });
      if (al_equal(lang, "py")) {
        const auto mp = xar_fmt_mod_path(mraw, "py", kw);
        if (!al_is_null(only_l)) {
          const auto acmt = al_if(al_truthy(has_al), [&]() { return al_cat("  # as ", xar_sanitize_comment(al_str(alias), nullptr)); }, [&]() { return ""; });
          return al_cat("from ", mp, " import ", al_string_join(only_l, ", "), acmt, "\n\n");
        } else if (al_truthy(has_al)) {
          return al_cat("import ", mp, " as ", xar_sanitize_ident(al_str(alias), "py", kw), "\n\n");
        } else {
          return al_cat("import ", mp, "\n\n");
        }
      } else if (al_equal(lang, "js")) {
        const auto ap = al_if(al_truthy(has_al), [&]() { return al_cat(" as ", al_str(alias)); }, [&]() { return ""; });
        const auto op = al_if((!al_is_null(only_l)), [&]() { return al_cat(" (", al_string_join(only_l, ", "), ")"); }, [&]() { return ""; });
        return al_cat("// import ", xar_sanitize_comment(al_cat(mraw, ap, op), nullptr), "\n\n");
      } else if (al_equal(lang, "ts")) {
        if (al_truthy(xar_inline_mod_p(mlow, stbl))) {
          const auto mp = xar_fmt_mod_path(mraw, "ts", kw);
          if (!al_is_null(only_l)) {
            const auto acmt = al_if(al_truthy(has_al), [&]() { return al_cat(" // as ", xar_sanitize_comment(al_str(alias), nullptr)); }, [&]() { return ""; });
            return al_cat("const { ", al_string_join(only_l, ", "), " } = ", mp, ";", acmt, "\n\n");
          } else if (al_truthy(has_al)) {
            const auto al_low = al_string_downcase(al_str(alias));
            const auto al_id = xar_sanitize_ident(al_str(alias), "ts", kw);
            if (al_truthy(xar_inline_mod_root_p(al_low, stbl))) {
              return al_cat("// local namespace alias ", xar_sanitize_comment(al_str(alias), nullptr), " -> ", mp, "\n\n");
            } else {
              return al_cat("import ", al_id, " = ", mp, ";\n\n");
            }
          } else {
            return al_cat("// local namespace ", mp, "\n\n");
          }
        } else {
          const auto mpath = al_cat("./", al_string_join(xar_split_dot_loop(mraw, int64_t{0}, al_len(mraw), int64_t{0}, nullptr), "/"));
          const auto msan = xar_sanitize_ident(mraw, "ts", kw);
          if (!al_is_null(only_l)) {
            const auto acmt = al_if(al_truthy(has_al), [&]() { return al_cat(" // as ", xar_sanitize_comment(al_str(alias), nullptr)); }, [&]() { return ""; });
            return al_cat("import { ", xar_ts_fmt_only_specs(only_l, mlow, stbl, nullptr), " } from ", xar_escape_str(mpath), ";", acmt, "\n\n");
          } else if (al_truthy(has_al)) {
            const auto want_id = xar_sanitize_ident(al_str(alias), "ts", kw);
            const auto chosen = al_if(al_is_null(stbl), [&]() { return want_id; }, [&]() { return al_map_get_or(stbl, al_cat("__ts_ext_id_", mlow, ":", want_id), want_id); });
            return al_cat("import * as ", chosen, " from ", xar_escape_str(mpath), ";\n\n");
          } else {
            const auto chosen = al_if(al_is_null(stbl), [&]() { return msan; }, [&]() { return al_map_get_or(stbl, al_cat("__ts_ext_id_", mlow, ":", msan), msan); });
            return al_cat("import * as ", chosen, " from ", xar_escape_str(mpath), ";\n\n");
          }
        }
      } else {
        const auto mp0 = xar_fmt_mod_path(mraw, "rust", kw);
        const auto mp = al_if(al_truthy(xar_inline_mod_p(mlow, stbl)), [&]() { return al_cat("crate::", mp0); }, [&]() { return mp0; });
        if (!al_is_null(only_l)) {
          const auto acmt = al_if(al_truthy(has_al), [&]() { return al_cat(" // as ", xar_sanitize_comment(al_str(alias), nullptr)); }, [&]() { return ""; });
          const auto rs_only = [&]() -> AlVal {
            if (al_truthy(xar_inline_mod_p(mlow, stbl)) &&
              (!al_is_null(stbl)) &&
              al_has(stbl, "__has_traits")) {
              return xar_rust_only_syms(onlys, mlow, stbl, kw, nullptr);
            } else {
              return only_l;
            }
          }();
          return al_cat("use ", mp, "::{", al_string_join(rs_only, ", "), "};", acmt, "\n\n");
        } else if (al_truthy(has_al)) {
          return al_cat("use ", mp, " as ", xar_sanitize_ident(al_str(alias), "rust", kw), ";\n\n");
        } else {
          return al_cat("use ", mp, "::*;\n\n");
        }
      }
    }
  }
}

/// Wrap a rendered module body in nested `pub mod seg { ... }` blocks for dotted module paths in Rust.
[[nodiscard]] AlVal xar_wrap_rust_mods(auto segs, auto body, auto kw) {
  if (al_is_null(segs)) {
    return body;
  } else {
    const auto inner = xar_wrap_rust_mods(al_tail(segs), body, kw);
    const auto nm = xar_sanitize_ident(al_head(segs), "rust", kw);
    return al_cat("pub mod ", nm, " {\n", xar_indent_block(inner, "    "), "}\n");
  }
}

/// Pre-register flattened `mod__fn` names of an inline module's definitions in the `used` set for
/// Py/JS.
[[nodiscard]] AlVal xar_collect_mod_flat_defs(auto forms, auto lang, auto kw, auto mlow, auto used) {
  if (al_is_null(forms)) {
    return used;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (xar_proper_list_len(f) >= int64_t{3}) &&
      (((al_equal(al_str(al_head(f)), "defun") ||
            al_equal(al_str(al_head(f)), "defun-local") ||
            al_equal(al_str(al_head(f)), "def") ||
            al_equal(al_str(al_head(f)), "def-")) &&
          al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
        (al_equal(al_str(al_head(f)), "defmacro") && al_is_sym(al_head(al_tail(f)))))) {
      const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
      const auto base_fn = xar_sanitize_ident(fraw, lang, kw);
      const auto flat_fn = xar_fix_ident_head(al_cat(xar_mod_flat_pfx(mlow, lang, kw), "__", base_fn), kw);
      return xar_collect_mod_flat_defs(rem, lang, kw, mlow, al_put(used, flat_fn, true));
    } else {
      return xar_collect_mod_flat_defs(rem, lang, kw, mlow, used);
    }
  }
}

/// Seed the `used` set with all top-level and flattened inline-module function names to prevent local
/// binder shadowing.
[[nodiscard]] AlVal xar_collect_top_defs_loop(auto forms, auto lang, auto kw, auto curmod, auto used) {
  if (al_is_null(forms)) {
    return used;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_collect_top_defs_loop(rem, lang, kw, curmod, used);
    } else {
      const auto hn = al_str(al_head(f));
      const auto flen = xar_proper_list_len(f);
      if ((flen >= int64_t{3}) &&
        (((al_equal(hn, "defun") ||
              al_equal(hn, "defun-local") ||
              al_equal(hn, "def") ||
              al_equal(hn, "def-")) &&
            al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
          (al_equal(hn, "defmacro") && al_is_sym(al_head(al_tail(f)))))) {
        const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
        const auto base_fn = xar_sanitize_ident(fraw, lang, kw);
        const auto u1 = al_put(used, base_fn, true);
        const auto u2 = al_if(((!al_is_null(curmod)) && al_truthy(xar_str_eq2(lang, "py", "js"))), [&]() { return al_put(u1, xar_fix_ident_head(al_cat(xar_mod_flat_pfx(curmod, lang, kw), "__", base_fn), kw), true); }, [&]() { return u1; });
        return xar_collect_top_defs_loop(rem, lang, kw, curmod, u2);
      } else if (al_equal(hn, "module") &&
        (flen >= int64_t{2}) &&
        al_is_sym(al_head(al_tail(f))) &&
        al_truthy(xar_str_eq2(lang, "py", "js"))) {
        const auto mlow = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto u1 = xar_collect_mod_flat_defs(al_tail(al_tail(f)), lang, kw, mlow, used);
        return xar_collect_top_defs_loop(rem, lang, kw, curmod, u1);
      } else {
        return xar_collect_top_defs_loop(rem, lang, kw, curmod, used);
      }
    }
  }
}

/// Top-level (and module-level) defs shadow same-named builtins, as in the compiler: record every def's raw name in the
/// environment's rename map so heads/values with that name render as ordinary user calls, never as builtin helpers.
[[nodiscard]] AlVal xar_seed_def_names_loop(auto forms, auto rmap, auto lang, auto kw, auto curmod) {
  if (al_is_null(forms)) {
    return rmap;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (xar_proper_list_len(f) >= int64_t{3}) &&
      (((al_eq(al_head(f), al_sym("def")) ||
            al_eq(al_head(f), al_sym("defun")) ||
            al_eq(al_head(f), al_sym("def-")) ||
            al_eq(al_head(f), al_sym("defun-local"))) &&
          al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
        (al_eq(al_head(f), al_sym("defmacro")) && al_is_sym(al_head(al_tail(f)))))) {
      const auto [_fsym, raw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
      const auto base = xar_sanitize_ident(raw, lang, kw);
      const auto nm = al_if(((!al_is_null(curmod)) && (al_equal(lang, "py") || al_equal(lang, "js"))), [&]() { return xar_fix_ident_head(al_cat(xar_mod_flat_pfx(curmod, lang, kw), "__", base), kw); }, [&]() { return base; });
      return xar_seed_def_names_loop(al_tail(forms), al_put(rmap, raw, nm), lang, kw, curmod);
    } else {
      return xar_seed_def_names_loop(al_tail(forms), rmap, lang, kw, curmod);
    }
  }
}

/// Populate a scope environment's `used` set and builtin-shadowing `rmap` from all definitions in a
/// form list, using canonical module-aware impl member names when `stbl` is supplied.
[[nodiscard]] AlVal xar_env_seed_top_defs_in(auto forms0, auto env, auto stbl, auto lang) {
  const auto forms = xar_expand_impl_forms_in(forms0, env, stbl, nullptr);
  const auto kw = xar_env_kw(env);
  const auto u1 = xar_collect_top_defs_loop(forms, lang, kw, xar_env_curmod(env), xar_env_used(env));
  const auto rm = xar_seed_def_names_loop(forms, xar_env_rmap(env), lang, kw, xar_env_curmod(env));
  return std::vector<AlVal>{
    rm,
    u1,
    kw,
    xar_env_curmod(env),
    xar_env_aliases(env),
    xar_env_unqual(env),
  };
}

/// Populate a scope environment's `used` set and builtin-shadowing `rmap` without a symbol table.
[[nodiscard]] AlVal xar_env_seed_top_defs(auto forms0, auto env, auto lang) {
  return xar_env_seed_top_defs_in(forms0, env, nullptr, lang);
}

/// Decide whether a parsed declaration form accepts an attached docblock (`def*`, `struct`, `defstruct`, `data`, `type`, `module`, `defmacro`).
[[nodiscard]] AlVal xar_docblock_form_p(auto f) {
  if (al_is_pair(f) && al_is_sym(al_head(f))) {
    const auto hn = al_str(al_head(f));
    return (al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local") ||
      al_equal(hn, "struct") ||
      al_equal(hn, "defstruct") ||
      al_equal(hn, "data") ||
      al_equal(hn, "type") ||
      al_equal(hn, "module") ||
      al_equal(hn, "defmacro") ||
      al_equal(hn, "extern-c") ||
      al_equal(hn, "export-c") ||
      al_equal(hn, "trait") ||
      al_equal(hn, "impl"));
  } else {
    return nullptr;
  }
}

/// Format sanitized docblock lines with a line-comment prefix (`# ` or `/// `), emitting bare prefixes on blank interior lines.
[[nodiscard]] AlVal xar_render_doc_prefix_loop(auto lines, auto pfx, auto empty_line, auto acc) {
  if (al_is_null(lines)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto clean = xar_sanitize_comment(al_head(lines), nullptr);
    const auto ln = al_if(al_truthy(xar_doc_blank_line_p(clean)), [&]() { return empty_line; }, [&]() { return al_cat(pfx, clean, "\n"); });
    return xar_render_doc_prefix_loop(al_tail(lines), pfx, empty_line, al_cons(ln, acc));
  }
}

/// Format interior lines of a multi-line JSDoc comment with ` * ` prefixes while escaping embedded `*/` sequences.
[[nodiscard]] AlVal xar_render_doc_jsdoc_body(auto lines, auto acc) {
  if (al_is_null(lines)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto clean = xar_sanitize_comment(al_head(lines), true);
    const auto ln = al_if(al_truthy(xar_doc_blank_line_p(clean)), [&]() { return " *\n"; }, [&]() { return al_cat(" * ", clean, "\n"); });
    return xar_render_doc_jsdoc_body(al_tail(lines), al_cons(ln, acc));
  }
}

/// Render extracted docblock lines into native comment syntax for Python (`#`), JS/TS (`/** ... */`), Rust/C++20 (`///`), Go (`//`), or Erlang (`%%`).
[[nodiscard]] AlVal xar_render_docblock_lines(auto lines, auto lang) {
  if (al_is_null(lines)) {
    return "";
  } else if (al_equal(lang, "py")) {
    return xar_render_doc_prefix_loop(lines, "# ", "#\n", nullptr);
  } else if (al_equal(lang, "js") || al_equal(lang, "ts")) {
    if (al_is_null(al_tail(lines))) {
      return al_cat("/** ", xar_sanitize_comment(al_head(lines), true), " */\n");
    } else {
      return al_cat("/**\n", xar_render_doc_jsdoc_body(lines, nullptr), " */\n");
    }
  } else if (al_equal(lang, "rust") || al_equal(lang, "cpp") || al_equal(lang, "swift")) {
    return xar_render_doc_prefix_loop(lines, "/// ", "///\n", nullptr);
  } else if (al_truthy(xar_str_eq2(lang, "go", "kotlin"))) {
    return xar_render_doc_prefix_loop(lines, "// ", "//\n", nullptr);
  } else if (al_equal(lang, "erl")) {
    return xar_render_doc_prefix_loop(lines, "%% ", "%%\n", nullptr);
  } else {
    return "";
  }
}

/// Look up and render the scanned docblock for an indexed top-level or module-level declaration when present.
[[nodiscard]] AlVal xar_render_docblock_for(auto f, auto docmap, auto doc_pfx, auto idx, auto lang) {
  if (al_is_null(docmap) ||
    (al_len(doc_pfx) == int64_t{0}) ||
    (!al_truthy(xar_docblock_form_p(f)))) {
    return "";
  } else {
    const auto lines = al_get(docmap, al_cat(doc_pfx, al_str(idx)));
    if (al_is_null(lines)) {
      return "";
    } else {
      return xar_render_docblock_lines(lines, lang);
    }
  }
}

/// Return true when a form is an external TypeScript `(import ...)` targeting a module not defined
/// inline in the current file (and therefore emitted as a top-level ES `import ... from "..."`).
[[nodiscard]] AlVal xar_ts_ext_import_p(auto f, auto stbl) {
  return (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(al_str(al_head(f)), "import") &&
    al_is_pair(al_tail(f)) &&
    al_is_sym(al_head(al_tail(f))) &&
    (!(al_truthy(xar_inline_mod_p(al_string_downcase(al_str(al_head(al_tail(f)))), stbl)))));
}

/// Recursively hoist external ES `import` declarations out of a TypeScript `(module ...)` (including
/// nested modules), deduplicating individual `:only` bindings and aliases against `seen`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_ts_hoist_mod_imports(auto forms, auto stbl, auto annotate, auto seen, auto acc) {
  if (al_is_null(forms)) {
    return std::make_tuple(al_bytes_concat(al_reverse(acc)), seen);
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_truthy(xar_ts_ext_import_p(f, stbl))) {
      const auto [code, seen2] = xar_ts_render_ext_import_seen(al_tail(f), stbl, seen);
      if (al_len(code) == int64_t{0}) {
        return xar_ts_hoist_mod_imports(rem, stbl, annotate, seen2, acc);
      } else {
        const auto ann = al_if(al_truthy(annotate), [&]() { return xar_annotate_line(f, "ts"); }, [&]() { return ""; });
        return xar_ts_hoist_mod_imports(rem, stbl, annotate, seen2, al_cons(code, al_cons(ann, acc)));
      }
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_str(al_head(f)), "module") &&
      (xar_proper_list_len(f) >= int64_t{2}) &&
      al_is_sym(al_head(al_tail(f)))) {
      const auto [nested, seen2] = xar_ts_hoist_mod_imports(al_tail(al_tail(f)), stbl, annotate, seen, nullptr);
      return xar_ts_hoist_mod_imports(
        rem,
        stbl,
        annotate,
        seen2,
        al_if((al_len(nested) == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(nested, acc); })
      );
    } else {
      return xar_ts_hoist_mod_imports(rem, stbl, annotate, seen, acc);
    }
  }
}

/// Render a `(module ...)` block: comment-delimited flattened defs in Py/JS, `export namespace` in TS,
/// nested `pub mod` in Rust.
[[nodiscard]] AlVal xar_render_module_env(auto form, auto env, auto stbl, auto lang, auto annotate, auto docmap, auto doc_pfx) {
  const auto mname = al_str(al_head(al_tail(form)));
  const auto mlow = al_string_downcase(mname);
  const auto body = al_tail(al_tail(form));
  const auto menv0 = xar_env_with_mod(
    xar_env_with_used(xar_env_empty_s(lang, stbl), xar_env_used(env)),
    mlow,
    AlMap{},
    AlMap{}
  );
  const auto menv = xar_env_seed_top_defs_in(body, menv0, stbl, lang);
  const auto bstr = xar_render_top_loop_env(
    body,
    stbl,
    lang,
    annotate,
    menv,
    docmap,
    doc_pfx,
    int64_t{0},
    nullptr
  );
  if (al_equal(lang, "py")) {
    return al_cat("# module ", xar_sanitize_comment(mname, nullptr), "\n\n", bstr);
  } else if (al_equal(lang, "js")) {
    return al_cat("// module ", xar_sanitize_comment(mname, nullptr), "\n\n", bstr);
  } else if (al_equal(lang, "ts")) {
    return al_cat("export namespace ", xar_fmt_mod_path(mname, "ts", xar_stbl_kw(stbl, "ts")), " {\n", xar_indent_block(bstr, "  "), "}\n\n");
  } else {
    return al_cat(xar_wrap_rust_mods(
      xar_split_dot_loop(mname, int64_t{0}, al_len(mname), int64_t{0}, nullptr),
      bstr,
      xar_stbl_kw(stbl, "rust")
    ), "\n");
  }
}

/// Pick the lowest unused `<base>_<k>` identifier for a disambiguated TypeScript external ES import.
[[nodiscard]] AlVal xar_ts_fresh_imp_id(auto base, auto k, auto taken) {
  const auto cand = al_cat(base, "_", al_str(k));
  if (al_has(taken, cand)) {
    return xar_ts_fresh_imp_id(base, al_fx_add(k, int64_t{1}), taken);
  } else {
    return cand;
  }
}

/// Seed a list of already-sanitized identifier strings into the TypeScript `taken` set.
[[nodiscard]] AlVal xar_ts_seed_id_list(auto ids, auto taken) {
  if (al_is_null(ids)) {
    return taken;
  } else {
    return xar_ts_seed_id_list(al_tail(ids), al_put(taken, al_head(ids), true));
  }
}

/// Seed all variant constructor names of a top-level `(data ...)` declaration into TypeScript `taken`.
[[nodiscard]] AlVal xar_ts_seed_data_variants(auto vs, auto kw, auto stbl, auto taken) {
  if (!al_is_pair(vs)) {
    return taken;
  } else {
    const auto v = al_head(vs);
    const auto vraw = [&]() -> AlVal {
      if (al_is_sym(v) && (!al_is_null(v))) {
        return al_str(v);
      } else if (al_is_pair(v) && al_is_sym(al_head(v)) && (!al_is_null(al_head(v)))) {
        return al_str(al_head(v));
      } else {
        return nullptr;
      }
    }();
    const auto t2 = al_if(al_is_null(vraw), [&]() { return taken; }, [&]() { return al_put(taken, xar_lookup_pascal(vraw, stbl, kw), true); });
    return xar_ts_seed_data_variants(al_tail(vs), kw, stbl, t2);
  }
}

/// Seed file-level TypeScript names already claimed by inline module roots, top-level declarations,
/// `data` variant constructors, and inline `(import ...)` aliases/bindings so external ES imports
/// never redeclare an existing file-scope binding.
[[nodiscard]] AlVal xar_ts_seed_top_taken(auto forms, auto kw, auto stbl, auto taken) {
  if (al_is_null(forms)) {
    return taken;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
      return xar_ts_seed_top_taken(rem, kw, stbl, taken);
    } else {
      const auto hn = al_str(al_head(f));
      const auto flen = xar_proper_list_len(f);
      if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
        const auto mraw = al_str(al_head(al_tail(f)));
        const auto r0 = al_head(xar_split_dot_loop(mraw, int64_t{0}, al_len(mraw), int64_t{0}, nullptr));
        const auto rid = xar_sanitize_ident(r0, "ts", kw);
        return xar_ts_seed_top_taken(rem, kw, stbl, al_put(taken, rid, true));
      } else if (al_equal(hn, "import") &&
        (flen >= int64_t{2}) &&
        al_is_sym(al_head(al_tail(f))) &&
        al_truthy(xar_inline_mod_p(al_string_downcase(al_str(al_head(al_tail(f)))), stbl))) {
        const auto [has_al, alias, has_on, onlys] = xar_parse_import_opts(al_tail(al_tail(f)), nullptr, nullptr, nullptr, nullptr);
        const auto t2 = [&]() -> AlVal {
          if (al_truthy(has_on) && al_truthy(xar_proper_list_p(onlys))) {
            return xar_ts_seed_id_list(xar_san_sym_list(onlys, "ts", kw, nullptr), taken);
          } else if (al_truthy(has_al)) {
            return al_put(taken, xar_sanitize_ident(al_str(alias), "ts", kw), true);
          } else {
            return taken;
          }
        }();
        return xar_ts_seed_top_taken(rem, kw, stbl, t2);
      } else if ((flen >= int64_t{3}) &&
        (((al_equal(hn, "defun") ||
              al_equal(hn, "defun-local") ||
              al_equal(hn, "def") ||
              al_equal(hn, "def-")) &&
            al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) ||
          (al_equal(hn, "defmacro") && al_is_sym(al_head(al_tail(f)))))) {
        const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
        return xar_ts_seed_top_taken(
          rem,
          kw,
          stbl,
          al_put(taken, xar_sanitize_ident(fraw, "ts", kw), true)
        );
      } else if (al_truthy(xar_str_eq2(hn, "defstruct", "struct")) &&
        (flen >= int64_t{2}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto [_ssym, sraw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
        return xar_ts_seed_top_taken(
          rem,
          kw,
          stbl,
          al_put(taken, xar_lookup_pascal(sraw, stbl, kw), true)
        );
      } else if (al_equal(hn, "data") &&
        (flen >= int64_t{2}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto [_dsym, draw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
        const auto t1 = al_put(taken, xar_lookup_pascal(draw, stbl, kw), true);
        return xar_ts_seed_top_taken(
          rem,
          kw,
          stbl,
          xar_ts_seed_data_variants(al_tail(al_tail(f)), kw, stbl, t1)
        );
      } else if (al_equal(hn, "type") &&
        (flen >= int64_t{3}) &&
        (al_is_sym(al_head(al_tail(f))) ||
          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
        const auto [_tsym, traw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
        return xar_ts_seed_top_taken(
          rem,
          kw,
          stbl,
          al_put(taken, xar_lookup_pascal(traw, stbl, kw), true)
        );
      } else {
        return xar_ts_seed_top_taken(rem, kw, stbl, taken);
      }
    }
  }
}

/// Assign unique file-level TypeScript names for each `:only` symbol of an external import, reusing
/// the same name for identical `(module, symbol)` pairs.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_ts_prescan_only_ids(auto only_l, auto mlow, auto stbl, auto taken) {
  if (al_is_null(only_l)) {
    return std::make_tuple(stbl, taken);
  } else {
    const auto sym_id = al_head(only_l);
    const auto okey = al_cat("__ts_ext_only_", mlow, ":", sym_id);
    if (al_has(stbl, okey)) {
      return xar_ts_prescan_only_ids(al_tail(only_l), mlow, stbl, taken);
    } else {
      const auto chosen = al_if(al_has(taken, sym_id), [&]() { return xar_ts_fresh_imp_id(sym_id, int64_t{2}, taken); }, [&]() { return sym_id; });
      return xar_ts_prescan_only_ids(
        al_tail(only_l),
        mlow,
        al_put(stbl, okey, chosen),
        al_put(taken, chosen, true)
      );
    }
  }
}

/// Walk all top-level and nested module forms to pre-assign collision-free file-scope identifiers for
/// external TypeScript ES imports, preserving deduplication for identical imports.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_ts_prescan_imports_loop(auto forms, auto kw, auto stbl, auto taken) {
  if (al_is_null(forms)) {
    return std::make_tuple(stbl, taken);
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_truthy(xar_ts_ext_import_p(f, stbl))) {
      const auto mraw = al_str(al_head(al_tail(f)));
      const auto mlow = al_string_downcase(mraw);
      const auto [has_al, alias, has_on, onlys] = xar_parse_import_opts(al_tail(al_tail(f)), nullptr, nullptr, nullptr, nullptr);
      const auto only_l = al_if((al_truthy(has_on) && al_truthy(xar_proper_list_p(onlys))), [&]() { return xar_san_sym_list(onlys, "ts", kw, nullptr); }, [&]() { return nullptr; });
      if (!al_is_null(only_l)) {
        const auto [s1, t1] = xar_ts_prescan_only_ids(only_l, mlow, stbl, taken);
        return xar_ts_prescan_imports_loop(rem, kw, s1, t1);
      } else {
        const auto want_id = al_if(al_truthy(has_al), [&]() { return xar_sanitize_ident(al_str(alias), "ts", kw); }, [&]() { return xar_sanitize_ident(mraw, "ts", kw); });
        const auto ikey = al_cat("__ts_ext_id_", mlow, ":", want_id);
        if (al_has(stbl, ikey)) {
          return xar_ts_prescan_imports_loop(rem, kw, stbl, taken);
        } else {
          const auto chosen = al_if(al_has(taken, want_id), [&]() { return xar_ts_fresh_imp_id(want_id, int64_t{2}, taken); }, [&]() { return want_id; });
          return xar_ts_prescan_imports_loop(
            rem,
            kw,
            al_put(stbl, ikey, chosen),
            al_put(taken, chosen, true)
          );
        }
      }
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_str(al_head(f)), "module") &&
      (xar_proper_list_len(f) >= int64_t{2}) &&
      al_is_sym(al_head(al_tail(f)))) {
      const auto [s1, t1] = xar_ts_prescan_imports_loop(al_tail(al_tail(f)), kw, stbl, taken);
      return xar_ts_prescan_imports_loop(rem, kw, s1, t1);
    } else {
      return xar_ts_prescan_imports_loop(rem, kw, stbl, taken);
    }
  }
}

/// Precompute file-level disambiguated identifiers for all external TypeScript ES imports into `stbl`.
[[nodiscard]] AlVal xar_ts_prescan_imports(auto forms, auto stbl) {
  const auto kw = xar_stbl_kw(stbl, "ts");
  const auto taken0 = xar_ts_seed_top_taken(forms, kw, stbl, AlMap{});
  const auto [stbl2, _t] = xar_ts_prescan_imports_loop(forms, kw, stbl, taken0);
  return stbl2;
}

/// Top-level wrapper rendering a `(module ...)` form with an empty scope environment (hoisting
/// external TypeScript ES imports above `export namespace`).
[[nodiscard]] AlVal xar_render_module(auto form, auto stbl, auto lang, auto annotate) {
  const auto stbl1 = al_if(al_equal(lang, "ts"), [&]() { return xar_ts_prescan_imports(al_list(form), stbl); }, [&]() { return stbl; });
  const auto body = xar_render_module_env(
    form,
    xar_env_empty_s(lang, stbl1),
    stbl1,
    lang,
    annotate,
    AlMap{},
    ""
  );
  if (al_equal(lang, "ts")) {
    const auto [hoisted, _seen] = xar_ts_hoist_mod_imports(al_tail(al_tail(form)), stbl1, annotate, AlMap{}, nullptr);
    return al_cat(hoisted, body);
  } else {
    return body;
  }
}

/// Map an Alien FFI boundary type name to its sanitized Rust C-ABI type string.
[[nodiscard]] std::string xar_ffi_rust_ty(std::string tname, auto kw) {
  if (al_equal(tname, "i64") || al_equal(tname, "int")) {
    return "i64";
  } else if (al_equal(tname, "u64")) {
    return "u64";
  } else if (al_equal(tname, "i32")) {
    return "i32";
  } else if (al_equal(tname, "u32")) {
    return "u32";
  } else if (al_equal(tname, "i16")) {
    return "i16";
  } else if (al_equal(tname, "u16")) {
    return "u16";
  } else if (al_equal(tname, "i8")) {
    return "i8";
  } else if (al_equal(tname, "u8")) {
    return "u8";
  } else if (al_equal(tname, "isize")) {
    return "isize";
  } else if (al_equal(tname, "usize")) {
    return "usize";
  } else if (al_equal(tname, "f64")) {
    return "f64";
  } else if (al_equal(tname, "f32")) {
    return "f32";
  } else if (al_equal(tname, "bool")) {
    return "bool";
  } else if (al_equal(tname, "c-ptr")) {
    return "*mut core::ffi::c_void";
  } else if (al_equal(tname, "c-str")) {
    return "*const core::ffi::c_char";
  } else if (al_equal(tname, "void")) {
    return "()";
  } else {
    return xar_pascal_ident(tname, kw);
  }
}

/// Format typed FFI parameter list `((p1 t1) ...)` for Rust signatures or comment declarations.
[[nodiscard]] AlVal xar_ffi_fmt_params_loop(auto ps, auto lang, auto kw, auto acc) {
  if (!al_is_pair(ps)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto p = al_head(ps);
    const auto pn = al_if((al_is_pair(p) && al_is_sym(al_head(p))), [&]() { return xar_sanitize_ident(al_str(al_head(p)), lang, kw); }, [&]() { return xar_sanitize_ident(al_str(p), lang, kw); });
    const auto pty = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_head(al_tail(p)); }, [&]() { return nullptr; });
    const auto ts = [&]() -> AlVal {
      if (xar_ffi_cfn_ty_p(pty)) {
        return xar_ffi_cfn_text(pty, al_narrow<std::string>(lang), kw);
      } else if (al_is_null(pty)) {
        return "i64";
      } else if (al_equal(lang, "rust")) {
        return xar_ffi_rust_ty(al_string_downcase(al_str(pty)), kw);
      } else {
        return al_string_downcase(al_str(pty));
      }
    }();
    return xar_ffi_fmt_params_loop(al_tail(ps), lang, kw, al_cons(al_cat(pn, ": ", ts), acc));
  }
}

/// Recognize a structured FFI v2 callback type `(c-fn ((p t) ...) -> ret)` in an extern-c parameter position.
[[nodiscard]] bool xar_ffi_cfn_ty_p(auto ty) {
  return (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "c-fn") &&
    al_is_pair(al_tail(ty)) &&
    al_is_pair(al_tail(al_tail(ty))) &&
    al_is_pair(al_tail(al_tail(al_tail(ty)))));
}

/// Collect the member type spellings of a `c-fn` parameter list (Rust C-ABI types for `rust`, Alien names otherwise).
[[nodiscard]] AlVal xar_ffi_cfn_member_tys(auto ps, auto lang, auto kw, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    const auto t0 = al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_string_downcase(al_str(al_head(al_tail(p)))); }, [&]() { return "i64"; });
    return xar_ffi_cfn_member_tys(
      al_tail(ps),
      lang,
      kw,
      al_cons(al_if(al_equal(lang, "rust"), [&]() { return xar_ffi_rust_ty(t0, kw); }, [&]() { return t0; }), acc)
    );
  }
}

/// Render a `c-fn` callback type: a Rust `extern "C" fn(..) -> R` pointer type, or `c-fn(..) -> R` text in comments.
[[nodiscard]] std::string xar_ffi_cfn_text(auto ty, std::string lang, auto kw) {
  const auto ps = al_head(al_tail(ty));
  const auto rty = al_string_downcase(al_str(al_nth(int64_t{3}, ty)));
  const auto mts = al_string_join(xar_ffi_cfn_member_tys(ps, lang, kw, nullptr), ", ");
  if (al_equal(lang, "rust")) {
    return al_cat("extern \"C\" fn(", mts, ")", al_if(al_equal(rty, "void"), [&]() { return ""; }, [&]() { return al_cat(" -> ", xar_ffi_rust_ty(rty, kw)); }));
  } else {
    return al_cat("c-fn(", mts, ") -> ", rty);
  }
}

/// Render-side canonical callback signature text `t1,t2->ret` for an `ffi-callback` parameter list and return type.
[[nodiscard]] std::string xar_ffi_cb_sig_text(auto ps, auto rty) {
  return al_cat(al_string_join(xar_ffi_cfn_member_tys(ps, "alien", AlMap{}, nullptr), ","), "->", al_string_downcase(al_str(rty)));
}

/// Rewrite executable callbacks for target-language emitters, keeping syntax and data positions intact.
[[nodiscard]] AlVal xar_ffi_cb_norm_expr(auto e) {
  if (!al_is_pair(e)) {
    return e;
  } else {
    const auto hd = al_head(e);
    const auto args = al_tail(e);
    const auto hn = al_if(al_is_sym(hd), [&]() { return al_string_downcase(al_str(hd)); }, [&]() { return ""; });
    if (al_equal(hn, "quote") ||
      al_equal(hn, "__xa_vec_lit") ||
      al_equal(hn, "extern-c") ||
      al_equal(hn, "export-c")) {
      return e;
    } else if (al_equal(hn, "quasiquote") && al_is_pair(args) && al_is_null(al_tail(args))) {
      return al_list(hd, xar_ffi_cb_norm_qq(al_head(args), int64_t{1}));
    } else if (al_equal(hn, "ffi-callback") &&
      (xar_proper_list_len(e) == int64_t{5}) &&
      al_is_sym(al_head(al_tail(e))) &&
      al_is_sym(al_nth(int64_t{3}, e)) &&
      al_equal(al_str(al_nth(int64_t{3}, e)), "->")) {
      return al_list(
        hd,
        al_head(al_tail(e)),
        xar_ffi_cb_sig_text(al_nth(int64_t{2}, e), al_nth(int64_t{4}, e))
      );
    } else if ((al_equal(hn, "case") || al_equal(hn, "match")) && al_is_pair(args)) {
      return al_cons(hd, al_cons(xar_ffi_cb_norm_expr(al_head(args)), xar_ffi_cb_norm_items(al_tail(args), nullptr)));
    } else if (al_equal(hn, "recv-match")) {
      return al_cons(hd, xar_ffi_cb_norm_items(args, nullptr));
    } else if (al_equal(hn, "cond")) {
      return al_cons(hd, xar_ffi_cb_norm_clauses(args, nullptr));
    } else if ((al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) &&
      al_is_pair(args)) {
      return al_cons(hd, al_cons(xar_ffi_cb_norm_items(al_head(args), nullptr), xar_ffi_cb_norm_list(al_tail(args), nullptr)));
    } else if ((al_equal(hn, "lambda") || al_equal(hn, "bind") || al_equal(hn, "mv-let")) &&
      al_is_pair(args)) {
      return al_cons(hd, al_cons(al_head(args), xar_ffi_cb_norm_list(al_tail(args), nullptr)));
    } else if ((al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "defmacro")) &&
      al_is_pair(args) &&
      al_is_pair(al_tail(args))) {
      return al_cons(hd, al_cons(al_head(args), al_cons(al_head(al_tail(args)), xar_ffi_cb_norm_list(al_tail(al_tail(args)), nullptr))));
    } else {
      return xar_ffi_cb_norm_list(e, nullptr);
    }
  }
}

/// Walk quasiquoted data without rewriting it; only depth-one unquotes return to executable code.
// local
[[nodiscard]] AlVal xar_ffi_cb_norm_qq(auto e, int64_t depth) {
  if (!al_is_pair(e)) {
    return e;
  } else {
    const auto hd = al_head(e);
    const auto args = al_tail(e);
    const auto hn = al_if((al_is_sym(hd) && al_is_pair(args) && al_is_null(al_tail(args))), [&]() { return al_string_downcase(al_str(hd)); }, [&]() { return ""; });
    if (al_equal(hn, "quasiquote")) {
      return al_list(hd, xar_ffi_cb_norm_qq(al_head(args), al_fx_add(depth, int64_t{1})));
    } else if (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) {
      return al_list(
        hd,
        al_if((depth == int64_t{1}), [&]() { return xar_ffi_cb_norm_expr(al_head(args)); }, [&]() { return xar_ffi_cb_norm_qq(al_head(args), al_fx_sub(depth, int64_t{1})); })
      );
    } else {
      return al_cons(xar_ffi_cb_norm_qq(hd, depth), xar_ffi_cb_norm_qq(args, depth));
    }
  }
}

/// Keep case keys, match patterns, and let binders opaque while normalizing each executable tail.
// local
[[nodiscard]] AlVal xar_ffi_cb_norm_items(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return xar_ffi_cb_rev_onto(acc, xs);
  } else {
    const auto it = al_head(xs);
    const auto item = al_if(al_is_pair(it), [&]() { return al_cons(al_head(it), xar_ffi_cb_norm_list(al_tail(it), nullptr)); }, [&]() { return it; });
    return xar_ffi_cb_norm_items(al_tail(xs), al_cons(item, acc));
  }
}

/// Normalize each executable test and body in a cond clause, not the clause spine itself.
// local
[[nodiscard]] AlVal xar_ffi_cb_norm_clauses(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return xar_ffi_cb_rev_onto(acc, xs);
  } else {
    return xar_ffi_cb_norm_clauses(
      al_tail(xs),
      al_cons(xar_ffi_cb_norm_list(al_head(xs), nullptr), acc)
    );
  }
}

/// Rewrite each element of (possibly improper) list `xs` with `xar-ffi-cb-norm-expr`, preserving any dotted tail.
[[nodiscard]] AlVal xar_ffi_cb_norm_list(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs)) {
    return xar_ffi_cb_norm_list(al_tail(xs), al_cons(xar_ffi_cb_norm_expr(al_head(xs)), acc));
  } else {
    return xar_ffi_cb_rev_onto(acc, xar_ffi_cb_norm_expr(xs));
  }
}

/// Cons reversed accumulator `racc` back onto tail `tl`, rebuilding a dotted list in original order.
[[nodiscard]] AlVal xar_ffi_cb_rev_onto(auto racc, auto tl) {
  if (al_is_null(racc)) {
    return tl;
  } else {
    return xar_ffi_cb_rev_onto(al_tail(racc), al_cons(al_head(racc), tl));
  }
}

/// Test whether any `ffi-callback` head occurs in `stk` (iterative), so callback-free programs skip normalization.
[[nodiscard]] bool xar_ffi_cb_any_p(auto stk) {
  if (al_is_null(stk)) {
    return false;
  } else {
    const auto e = al_head(stk);
    if (!al_is_pair(e)) {
      return xar_ffi_cb_any_p(al_tail(stk));
    } else if (al_is_sym(al_head(e)) && al_equal(al_string_downcase(al_str(al_head(e))), "ffi-callback")) {
      return true;
    } else {
      return xar_ffi_cb_any_p(al_cons(al_head(e), al_cons(al_tail(e), al_tail(stk))));
    }
  }
}

/// Normalize `ffi-callback` forms in a whole program before rendering (identity when the program has none).
[[nodiscard]] AlVal xar_ffi_cb_norm_forms(auto forms) {
  if (xar_ffi_cb_any_p(al_list(forms))) {
    return xar_ffi_cb_norm_list(forms, nullptr);
  } else {
    return forms;
  }
}

/// Extract sanitized argument names from an FFI parameter list for Rust `export-c` forwarding calls.
[[nodiscard]] AlVal xar_ffi_arg_names_loop(auto ps, auto lang, auto kw, auto acc) {
  if (!al_is_pair(ps)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto p = al_head(ps);
    const auto pn = al_if((al_is_pair(p) && al_is_sym(al_head(p))), [&]() { return xar_sanitize_ident(al_str(al_head(p)), lang, kw); }, [&]() { return xar_sanitize_ident(al_str(p), lang, kw); });
    return xar_ffi_arg_names_loop(al_tail(ps), lang, kw, al_cons(pn, acc));
  }
}

/// Extract the lowercased return type name following optional `->` in an FFI declaration tail.
[[nodiscard]] std::string xar_ffi_ret_name(auto tail) {
  if (al_is_pair(tail) &&
    al_is_sym(al_head(tail)) &&
    al_equal(al_str(al_head(tail)), "->") &&
    al_is_pair(al_tail(tail))) {
    return al_string_downcase(al_str(al_head(al_tail(tail))));
  } else if (al_is_pair(tail)) {
    return al_string_downcase(al_str(al_head(tail)));
  } else {
    return "void";
  }
}

/// Sanitize one single-line FFI comment payload using C++20 rules (trailing `\` splice + trigraphs + bidi) when `lang` is `"cpp"`.
// local
[[nodiscard]] std::string xar_ffi_san_line(std::string s, std::string lang) {
  if (al_equal(lang, "cpp")) {
    return xar_cpp_sanitize_comment(s, nullptr);
  } else {
    return xar_sanitize_comment(s, nullptr);
  }
}

/// Render `(extern-c alien-name "c_sym" ((p t) ...) -> ret)` across Py, JS, TS, Rust, Go, C++20, Swift, Kotlin, and Erlang.
[[nodiscard]] std::string xar_render_extern_c(auto f, auto env, auto lang) {
  const auto kw = xar_env_kw(env);
  const auto aname = al_if(al_is_pair(al_tail(f)), [&]() { return al_str(al_head(al_tail(f))); }, [&]() { return "extern_fn"; });
  const auto csym = al_if((al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))), [&]() { return al_str(al_nth(int64_t{2}, f)); }, [&]() { return aname; });
  const auto ps = al_if((xar_proper_list_len(f) >= int64_t{4}), [&]() { return al_nth(int64_t{3}, f); }, [&]() { return nullptr; });
  const auto rtail = al_if((xar_proper_list_len(f) >= int64_t{5}), [&]() { return al_tail(al_tail(al_tail(al_tail(f)))); }, [&]() { return nullptr; });
  const auto rname = xar_ffi_ret_name(rtail);
  const auto san = xar_sanitize_ident(aname, lang, kw);
  const auto pstr = xar_ffi_fmt_params_loop(ps, lang, kw, nullptr);
  if (al_equal(lang, "rust")) {
    const auto ret_s = al_if(al_equal(rname, "void"), [&]() { return ""; }, [&]() { return al_cat(" -> ", xar_ffi_rust_ty(rname, kw)); });
    const auto lnk = al_if(al_equal(san, csym), [&]() { return ""; }, [&]() { return al_cat("    #[link_name = ", xar_escape_str(csym), "]\n"); });
    return al_cat("// !caps: !ffi\nextern \"C\" {\n", lnk, "    pub fn ", san, "(", pstr, ")", ret_s, ";\n}\n\n");
  } else {
    const auto body = xar_ffi_san_line(
      al_cat(aname, " -> \"", csym, "\"(", pstr, ") -> ", rname),
      al_narrow<std::string>(lang)
    );
    if (al_equal(lang, "py")) {
      return al_cat("# !caps: !ffi\n# extern-c: ", body, "\n\n");
    } else if (al_equal(lang, "erl")) {
      return al_cat("% !caps: !ffi\n% extern-c: ", body, "\n\n");
    } else {
      return al_cat("// !caps: !ffi\n// extern-c: ", body, "\n\n");
    }
  }
}

/// Render `(export-c "c_sym" alien-fn ((p t) ...) -> ret)` across Py, JS, TS, Rust, Go, C++20, Swift, Kotlin, and Erlang.
[[nodiscard]] std::string xar_render_export_c(auto f, auto env, auto lang) {
  const auto kw = xar_env_kw(env);
  const auto csym = al_if(al_is_pair(al_tail(f)), [&]() { return al_str(al_head(al_tail(f))); }, [&]() { return "export_fn"; });
  const auto afn = al_if((al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))), [&]() { return al_str(al_nth(int64_t{2}, f)); }, [&]() { return csym; });
  const auto ps = al_if((xar_proper_list_len(f) >= int64_t{4}), [&]() { return al_nth(int64_t{3}, f); }, [&]() { return nullptr; });
  const auto rtail = al_if((xar_proper_list_len(f) >= int64_t{5}), [&]() { return al_tail(al_tail(al_tail(al_tail(f)))); }, [&]() { return nullptr; });
  const auto rname = xar_ffi_ret_name(rtail);
  const auto pstr = xar_ffi_fmt_params_loop(ps, lang, kw, nullptr);
  if (al_equal(lang, "rust")) {
    const auto c_san = xar_sanitize_ident(csym, "rust", kw);
    const auto attr = al_if(al_equal(c_san, csym), [&]() { return "#[no_mangle]\n"; }, [&]() { return al_cat("#[export_name = ", xar_escape_str(csym), "]\n"); });
    const auto fn_san = xar_sanitize_ident(afn, "rust", kw);
    const auto args_s = xar_ffi_arg_names_loop(ps, "rust", kw, nullptr);
    const auto is_void = al_equal(rname, "void");
    const auto ret_s = al_if(al_truthy(is_void), [&]() { return ""; }, [&]() { return al_cat(" -> ", xar_ffi_rust_ty(rname, kw)); });
    const auto call_s = al_cat(fn_san, "(", args_s, ")", (al_truthy(is_void) ? ";" : ""));
    return al_cat(attr, "pub extern \"C\" fn ", c_san, "(", pstr, ")", ret_s, " {\n    ", call_s, "\n}\n\n");
  } else {
    const auto body = xar_ffi_san_line(
      al_cat("\"", csym, "\" -> ", afn, "(", pstr, ") -> ", rname),
      al_narrow<std::string>(lang)
    );
    if (al_equal(lang, "py")) {
      return al_cat("# export-c: ", body, "\n\n");
    } else if (al_equal(lang, "erl")) {
      return al_cat("% export-c: ", body, "\n\n");
    } else {
      return al_cat("// export-c: ", body, "\n\n");
    }
  }
}

/// Return true when a top-level or module form renders as a declaration item rather than a bare statement.
[[nodiscard]] AlVal xar_top_decl_form_p(auto f) {
  if (al_is_pair(f) && al_is_sym(al_head(f))) {
    const auto hn = al_str(al_head(f));
    const auto flen = xar_proper_list_len(f);
    return al_or(
      al_and(
        (al_equal(hn, "defun") ||
          al_equal(hn, "defun-local") ||
          al_equal(hn, "def") ||
          al_equal(hn, "def-")),
        [&]() -> AlVal {
          return al_and((flen >= int64_t{3}), [&]() -> AlVal { return xar_fn_hdr_p(al_head(al_tail(f))); });
        }
      ),
      [&]() -> AlVal {
        return al_or(
          (al_equal(hn, "defmacro") && (flen >= int64_t{3}) && al_is_sym(al_head(al_tail(f)))),
          [&]() -> AlVal {
            return al_or(
              al_and(
                xar_str_eq2(hn, "defstruct", "struct"),
                [&]() -> AlVal {
                  return ((flen >= int64_t{2}) &&
                    (al_is_sym(al_head(al_tail(f))) ||
                      (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f)))))));
                }
              ),
              [&]() -> AlVal {
                return al_or(
                  (al_equal(hn, "data") &&
                    (flen >= int64_t{2}) &&
                    (al_is_sym(al_head(al_tail(f))) ||
                      (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))),
                  [&]() -> AlVal {
                    return al_or(
                      (al_equal(hn, "type") &&
                        (flen >= int64_t{3}) &&
                        (al_is_sym(al_head(al_tail(f))) ||
                          (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))),
                      [&]() -> AlVal {
                        return al_or(
                          xar_t21a_newtype_form_p(f),
                          [&]() -> AlVal {
                            return al_or(
                              al_equal(hn, "export"),
                              [&]() -> AlVal {
                                return al_or(
                                  al_equal(hn, "import"),
                                  [&]() -> AlVal {
                                    return al_or(
                                      al_equal(hn, "extern-c"),
                                      [&]() -> AlVal {
                                        return al_or(
                                          al_equal(hn, "export-c"),
                                          [&]() -> AlVal {
                                            return al_or(
                                              (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))),
                                              [&]() -> AlVal {
                                                return al_or(xar_trait_form_p(f), [&]() -> AlVal { return xar_impl_form_p(f); });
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
  } else {
    return nullptr;
  }
}

/// Dispatch a single top-level or module-level form
/// (`def`/`defmacro`/`struct`/`data`/`export`/`import`/`module`/statement) to its renderer.
[[nodiscard]] AlVal xar_render_top_form_env(auto f, auto env, auto stbl, auto lang, auto annotate, auto docmap, auto doc_pfx, auto idx) {
  if (al_is_pair(f) && al_is_sym(al_head(f))) {
    const auto hn = al_str(al_head(f));
    const auto flen = xar_proper_list_len(f);
    if ((al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-")) &&
      (flen >= int64_t{3}) &&
      al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
      return xar_render_defun_env(f, xar_str_eq2(hn, "defun-local", "def-"), env, stbl, lang);
    } else if (al_equal(hn, "defmacro") && (flen >= int64_t{3}) && al_is_sym(al_head(al_tail(f)))) {
      return xar_render_defun_env_ex(f, nullptr, true, env, stbl, lang);
    } else if (al_truthy(xar_str_eq2(hn, "defstruct", "struct")) &&
      (flen >= int64_t{2}) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      return xar_render_defstruct_env(f, env, stbl, lang);
    } else if (al_equal(hn, "data") &&
      (flen >= int64_t{2}) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      return xar_render_data_env(f, env, stbl, lang);
    } else if (al_equal(hn, "type") &&
      (flen >= int64_t{3}) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      return xar_render_type_alias_env(f, env, stbl, lang);
    } else if (al_truthy(xar_t21a_newtype_form_p(f))) {
      return xar_t21a_render_pjtr_decl(f, env, stbl, lang);
    } else if (al_equal(hn, "export")) {
      return xar_render_export(al_tail(f), lang);
    } else if (al_equal(hn, "extern-c")) {
      return xar_render_extern_c(f, env, lang);
    } else if (al_equal(hn, "export-c")) {
      return xar_render_export_c(f, env, lang);
    } else if (al_equal(hn, "import")) {
      if (al_equal(lang, "ts") &&
        (!al_is_null(xar_env_curmod(env))) &&
        al_truthy(xar_ts_ext_import_p(f, stbl))) {
        return "";
      } else {
        return xar_render_import_in(al_tail(f), lang, stbl);
      }
    } else if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
      const auto cpfx = al_if(al_equal(doc_pfx, "t:"), [&]() { return al_cat("m:", al_str(idx), ":"); }, [&]() { return ""; });
      return xar_render_module_env(f, env, stbl, lang, annotate, docmap, cpfx);
    } else if (al_truthy(xar_trait_form_p(f))) {
      return xar_render_trait_env(f, env, stbl, lang);
    } else if (al_truthy(xar_impl_form_p(f))) {
      return xar_render_impl_env(f, env, stbl, lang);
    } else if (al_equal(lang, "rust")) {
      return al_cat("pub fn al_toplevel() {\n", xar_render_stmts(al_list(f), "void", int64_t{1}, env, stbl, "rust", nullptr), "}\n\n");
    } else if (al_truthy(xar_str_eq2(lang, "js", "ts")) && al_truthy(xar_stmt_needs_block_p(f, nullptr))) {
      return al_cat("{\n", xar_render_stmts(al_list(f), "void", int64_t{1}, env, stbl, lang, nullptr), "}\n\n");
    } else {
      return al_cat(xar_render_stmts(al_list(f), "void", int64_t{0}, env, stbl, lang, nullptr), "\n");
    }
  } else if (al_equal(lang, "rust")) {
    return al_cat("pub fn al_toplevel() {\n", xar_render_stmts(al_list(f), "void", int64_t{1}, env, stbl, "rust", nullptr), "}\n\n");
  } else {
    return al_cat(xar_render_stmts(al_list(f), "void", int64_t{0}, env, stbl, lang, nullptr), "\n");
  }
}

/// Render a sequence of top-level or module forms while threading `(import ...)` scope updates,
/// TypeScript ES import hoisting/deduplication, Rust top-level statement wrapping, and `--annotate`.
[[nodiscard]] AlVal xar_render_top_loop_env_full(auto forms, auto stbl, auto lang, auto annotate, auto env, auto docmap, auto doc_pfx, auto idx, auto seen, auto rust_tops, auto acc) {
  if (al_is_null(forms)) {
    if (al_is_null(rust_tops)) {
      return al_bytes_concat(al_reverse(acc));
    } else {
      const auto [tl_nm, _e] = xar_env_alloc(al_sym("al_toplevel"), env, "rust", true);
      const auto tl_fn = al_cat("pub fn ", tl_nm, "() {\n", al_bytes_concat(al_reverse(rust_tops)), "}\n\n");
      return al_bytes_concat(al_reverse(al_cons(tl_fn, acc)));
    }
  } else {
    const auto f = al_head(forms);
    const auto is_imp = (al_is_pair(f) && al_is_sym(al_head(f)) && al_equal(al_str(al_head(f)), "import"));
    const auto is_top_ts = (al_equal(lang, "ts") && al_is_null(xar_env_curmod(env)));
    const auto is_top_ts_mod = al_and(
      is_top_ts,
      [&]() -> AlVal {
        return (al_is_pair(f) &&
          al_is_sym(al_head(f)) &&
          al_equal(al_str(al_head(f)), "module") &&
          (xar_proper_list_len(f) >= int64_t{2}) &&
          al_is_sym(al_head(al_tail(f))));
      }
    );
    const auto env2 = al_if(al_truthy(is_imp), [&]() { return xar_env_apply_import(env, f, stbl, lang); }, [&]() { return env; });
    if (al_equal(lang, "rust") && (!al_truthy(xar_top_decl_form_p(f)))) {
      const auto ann = al_if(al_truthy(annotate), [&]() { return al_cat("    ", xar_annotate_line(f, "rust")); }, [&]() { return ""; });
      const auto st0 = al_if(al_truthy(xar_stmt_needs_block_p(f, nullptr)), [&]() { return al_cat("    {\n", xar_render_stmts(al_list(f), "void", int64_t{2}, env, stbl, "rust", nullptr), "    }\n"); }, [&]() { return xar_render_stmts(al_list(f), "void", int64_t{1}, env, stbl, "rust", nullptr); });
      return xar_render_top_loop_env_full(
        al_tail(forms),
        stbl,
        lang,
        annotate,
        env2,
        docmap,
        doc_pfx,
        al_fx_add(idx, int64_t{1}),
        seen,
        al_cons(al_cat(ann, st0), rust_tops),
        acc
      );
    } else if (al_truthy(is_top_ts) && al_truthy(is_imp) && al_truthy(xar_ts_ext_import_p(f, stbl))) {
      const auto [code, seen2] = xar_ts_render_ext_import_seen(al_tail(f), stbl, seen);
      if (al_len(code) == int64_t{0}) {
        return xar_render_top_loop_env_full(
          al_tail(forms),
          stbl,
          lang,
          annotate,
          env2,
          docmap,
          doc_pfx,
          al_fx_add(idx, int64_t{1}),
          seen2,
          rust_tops,
          acc
        );
      } else {
        const auto ann = al_if(al_truthy(annotate), [&]() { return xar_annotate_line(f, lang); }, [&]() { return ""; });
        const auto doc = xar_render_docblock_for(f, docmap, doc_pfx, idx, lang);
        return xar_render_top_loop_env_full(
          al_tail(forms),
          stbl,
          lang,
          annotate,
          env2,
          docmap,
          doc_pfx,
          al_fx_add(idx, int64_t{1}),
          seen2,
          rust_tops,
          al_cons(code, al_cons(doc, al_cons(ann, acc)))
        );
      }
    } else {
      const auto code = xar_render_top_form_env(f, env, stbl, lang, annotate, docmap, doc_pfx, idx);
      if (al_truthy(is_imp) && (al_len(code) == int64_t{0})) {
        return xar_render_top_loop_env_full(
          al_tail(forms),
          stbl,
          lang,
          annotate,
          env2,
          docmap,
          doc_pfx,
          al_fx_add(idx, int64_t{1}),
          seen,
          rust_tops,
          acc
        );
      } else if (al_truthy(is_top_ts_mod)) {
        const auto [hoisted, seen2] = xar_ts_hoist_mod_imports(al_tail(al_tail(f)), stbl, annotate, seen, nullptr);
        const auto ann = al_if(al_truthy(annotate), [&]() { return xar_annotate_line(f, lang); }, [&]() { return ""; });
        const auto doc = xar_render_docblock_for(f, docmap, doc_pfx, idx, lang);
        return xar_render_top_loop_env_full(
          al_tail(forms),
          stbl,
          lang,
          annotate,
          env2,
          docmap,
          doc_pfx,
          al_fx_add(idx, int64_t{1}),
          seen2,
          rust_tops,
          al_cons(code, al_cons(doc, al_cons(ann, al_if((al_len(hoisted) == int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(hoisted, acc); }))))
        );
      } else {
        const auto ann = al_if(al_truthy(annotate), [&]() { return xar_annotate_line(f, lang); }, [&]() { return ""; });
        const auto doc = xar_render_docblock_for(f, docmap, doc_pfx, idx, lang);
        return xar_render_top_loop_env_full(
          al_tail(forms),
          stbl,
          lang,
          annotate,
          env2,
          docmap,
          doc_pfx,
          al_fx_add(idx, int64_t{1}),
          seen,
          rust_tops,
          al_cons(code, al_cons(doc, al_cons(ann, acc)))
        );
      }
    }
  }
}

/// Render a sequence of top-level or module forms while threading `(import ...)` scope updates,
/// TypeScript ES import hoisting/deduplication, and optional `--annotate` comments.
[[nodiscard]] AlVal xar_render_top_loop_env_seen(auto forms, auto stbl, auto lang, auto annotate, auto env, auto docmap, auto doc_pfx, auto idx, auto seen, auto acc) {
  return xar_render_top_loop_env_full(
    forms,
    stbl,
    lang,
    annotate,
    env,
    docmap,
    doc_pfx,
    idx,
    seen,
    nullptr,
    acc
  );
}

/// Render a sequence of top-level forms while threading `(import ...)` scope updates and optional
/// `--annotate` comments.
[[nodiscard]] AlVal xar_render_top_loop_env(auto forms, auto stbl, auto lang, auto annotate, auto env, auto docmap, auto doc_pfx, auto idx, auto acc) {
  if (al_equal(lang, "ts") && al_is_null(xar_env_curmod(env))) {
    const auto stbl2 = xar_t15_pjtr_seed_ts_stbl(forms, stbl);
    const auto body = xar_render_top_loop_env_seen(
      forms,
      stbl2,
      lang,
      annotate,
      env,
      docmap,
      doc_pfx,
      idx,
      AlMap{},
      acc
    );
    const auto accs = xar_t15_pjtr_ts_accessors(forms, env, stbl2);
    return al_cat(body, accs);
  } else if (al_equal(lang, "rust") && al_is_null(xar_env_curmod(env))) {
    return xar_render_top_loop_env_seen(
      forms,
      xar_t15_pjtr_seed_rust_stbl(forms, stbl),
      lang,
      annotate,
      env,
      docmap,
      doc_pfx,
      idx,
      AlMap{},
      acc
    );
  } else {
    return xar_render_top_loop_env_seen(
      forms,
      stbl,
      lang,
      annotate,
      env,
      docmap,
      doc_pfx,
      idx,
      AlMap{},
      acc
    );
  }
}

