// [Alien pure view (cpp) | 143 fns, 0 structs | 0 effectful]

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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
}
[[noreturn]] inline AlVal al_error(const AlVal& msg) { throw std::runtime_error(al_str(msg)); }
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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <template <typename...> class V, typename T> struct al_is_spec_of : std::false_type {};
template <template <typename...> class V, typename... Args> struct al_is_spec_of<V, V<Args...>> : std::true_type {};
template <template <typename...> class V, typename... Alts> struct al_find_spec { using type = void; };
template <template <typename...> class V, typename Head, typename... Tail>
struct al_find_spec<V, Head, Tail...> {
  using type = std::conditional_t<al_is_spec_of<V, Head>::value, Head, typename al_find_spec<V, Tail...>::type>;
};
template <typename T, typename U> inline const T* al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (std::is_same_v<D, T>) return &x;
  else if constexpr (requires { std::get_if<T>(&x); }) return std::get_if<T>(&x);
  else if constexpr (requires { x.ptr; std::get_if<T>(x.ptr.get()); }) return x.ptr ? std::get_if<T>(x.ptr.get()) : nullptr;
  else if constexpr (requires { x.ptr; requires std::is_same_v<decltype(x.ptr), std::shared_ptr<T>>; }) return x.ptr.get();
  else if constexpr (requires { x.template try_as<T>(); }) return x.template try_as<T>();
  else { (void)x; return nullptr; }
}
template <template <typename...> class V, typename... Alts>
inline auto al_get_if(const std::variant<Alts...>& x) {
  using Match = typename al_find_spec<V, Alts...>::type;
  if constexpr (std::is_void_v<Match>) return static_cast<const V<>*>(nullptr);
  else return std::get_if<Match>(&x);
}
template <template <typename...> class V, typename U>
inline auto al_get_if(const U& x) {
  using D = std::decay_t<U>;
  if constexpr (al_is_spec_of<V, D>::value) return &x;
  else if constexpr (requires { x.ptr; al_get_if<V>(*x.ptr); }) {
    return x.ptr ? al_get_if<V>(*x.ptr) : static_cast<decltype(al_get_if<V>(*x.ptr))>(nullptr);
  } else if constexpr (requires { x.template try_as<V<>>(); }) return x.template try_as<V<>>();
  else { (void)x; return static_cast<const V<>*>(nullptr); }
}
template <typename T, typename U> inline bool al_is(const U& x) { return al_get_if<T>(x) != nullptr; }
template <template <typename...> class V, typename U> inline bool al_is(const U& x) { return al_get_if<V>(x) != nullptr; }

[[nodiscard]] bool xar_t18_pattern_list_p(auto ps);
[[nodiscard]] bool xar_t18_str_disjoint_p(auto raw_ty, AlMap aliases, int64_t fuel);
[[nodiscard]] AlVal xar_t18_type_test(auto ty, auto v, AlMap aliases, AlMap seen, std::string lang);
[[nodiscard]] AlVal xar_t18_or_plan(auto ps, auto v, auto aliases, std::string lang, auto ts);
[[nodiscard]] AlVal xar_t18_base_type(auto ty, AlMap index, int64_t fuel);
[[nodiscard]] AlVal xar_t18_field_type_loop(auto fs, auto key);
[[nodiscard]] AlVal xar_t18_field_type_union(auto ts, auto key, AlMap index, auto hit);
[[nodiscard]] AlVal xar_t18_value_type(auto v, AlMap index);
[[nodiscard]] AlVal xar_t18_record_plan(auto fs, auto v, auto aliases, std::string lang, auto seen, auto tests, auto counts, auto bs);
[[nodiscard]] bool xar_t18_uses_p(auto x, auto e);
[[nodiscard]] bool xar_t18_known_nominal_p(auto h, AlMap index);
[[nodiscard]] std::vector<AlVal> xar_t18_probe_nominal(auto ps, auto name, auto v, int64_t i, auto aliases, std::string lang, std::vector<AlVal> state);
[[nodiscard]] std::vector<AlVal> xar_t18_probe_fields(auto fs, auto v, auto aliases, std::string lang, std::vector<AlVal> state, AlMap seen, auto counts);
[[nodiscard]] AlVal xar_t18_owner(auto pat, AlMap index);
[[nodiscard]] AlVal xar_t18_nonnil_type(auto ty, AlMap index);
[[nodiscard]] AlVal xar_t18_arith_type(auto es, AlMap index, auto seen);
[[nodiscard]] AlMap xar_t18_clear_pat_binders(auto pat, AlMap index);
[[nodiscard]] AlVal xar_t18_walk(auto e, AlMap index, AlMap used, std::string lang);
[[nodiscard]] AlVal xar_t18_exact_parts(auto xs, auto env, auto stbl, std::string lang, auto acc);
[[nodiscard]] bool xar_t18_marker_tree_p(auto e);
[[nodiscard]] std::string xar_t18_expr(auto e, auto env, auto stbl, std::string lang);
[[nodiscard]] std::string xar_t18_st_ty_name(auto ty);
[[nodiscard]] std::string xar_t18_st_go_map_kind(AlVal lt, std::string v);
[[nodiscard]] AlVal xar_t18_st_rs_infer_op(auto op_expr, auto env, auto stbl);
[[nodiscard]] std::vector<AlVal> xar_t18_st_rs_classify(auto raw_ty, auto env, auto stbl);
[[nodiscard]] std::string xar_t18_static_expr(auto expr, auto env, auto stbl, std::string lang);

/// Report a representational gap instead of printing a call or pattern that cannot work.
[[nodiscard]] AlVal xar_t18_unsupported(std::string construct, std::string lang) {
  throw std::runtime_error(al_str(al_cat("render: ", construct, " is not supported in ", lang)));
}

/// Recognize the new binding special forms in syntax and thread-step validation.
[[nodiscard]] bool xar_t18_binding_p(auto h) {
  return (al_eq(h, al_sym("if-some")) ||
    al_eq(h, al_sym("when-some")) ||
    al_eq(h, al_sym("if-match")) ||
    al_eq(h, al_sym("when-match")));
}

/// Distinguish new pattern heads from ordinary calls and literals.
// local
[[nodiscard]] bool xar_t18_head_p(auto p) {
  return (al_is_pair(p) && (al_eq(al_head(p), al_sym("record")) || al_eq(al_head(p), al_sym(":"))));
}

/// Detect a new pattern even under an existing pattern constructor, excluding quoted data.
// local
[[nodiscard]] bool xar_t18_pattern_p(auto p) {
  return (al_is_pair(p) &&
    (!(al_eq(al_head(p), al_sym("quote")))) &&
    (xar_t18_head_p(p) || xar_t18_pattern_list_p(al_tail(p))));
}

/// Scan the children of a legacy compound pattern, never scanning quoted literals.
// local
[[nodiscard]] bool xar_t18_pattern_list_p(auto ps) {
  return (al_is_pair(ps) && (xar_t18_pattern_p(al_head(ps)) || xar_t18_pattern_list_p(al_tail(ps))));
}

/// Select the new lowering only for matches that use the new syntax.
// local
[[nodiscard]] bool xar_t18_clauses_p(auto cs) {
  return (al_is_pair(cs) &&
    ((al_is_pair(al_head(cs)) && xar_t18_pattern_p(al_head(al_head(cs)))) ||
      xar_t18_clauses_p(al_tail(cs))));
}

/// Check pattern heads, not arbitrary expression subtrees inside a clause.
// local
[[nodiscard]] bool xar_t18_top_p(auto cs) {
  return (al_is_pair(cs) &&
    ((al_is_pair(al_head(cs)) && xar_t18_head_p(al_head(al_head(cs)))) ||
      xar_t18_top_p(al_tail(cs))));
}

/// Index variant owners as well as nominal members so typed matches can mix declarations.
// local
[[nodiscard]] AlMap xar_t18_variants(auto vs, auto owner, AlMap index, auto acc) {
  if (!al_is_pair(vs)) {
    return al_put(index, al_cat("data:", al_str(owner)), al_reverse(acc));
  } else {
    const auto name = al_if(al_is_pair(al_head(vs)), [&]() { return al_head(al_head(vs)); }, [&]() { return al_head(vs); });
    return xar_t18_variants(
      al_tail(vs),
      owner,
      al_put(index, al_cat("variant:", al_str(name)), owner),
      al_cons(name, acc)
    );
  }
}

/// Drop prior declaration keys for a type name when an inner module or generic header shadows it.
// local
[[nodiscard]] AlMap xar_t18_clear_type_keys(AlMap acc, AlSym name) {
  const auto ns = al_str(name);
  return al_del(al_del(al_del(al_del(acc, name), al_cat("newtype:", ns)), al_cat("struct:", ns)), al_cat("data:", ns));
}

/// Keep raw aliases, newtypes, and nominal declarations available before target erasure; parameterized `data`
/// and `struct` headers index under their constructor name, while parameterized `type` and `newtype` clear keys.
// local
[[nodiscard]] AlMap xar_t18_aliases(auto forms, AlMap acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto h = al_if(al_is_pair(f), [&]() { return al_head(f); }, [&]() { return nullptr; });
    const auto raw = al_if((al_is_pair(f) && al_is_pair(al_tail(f))), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
    const auto name = [&]() -> AlVal {
      if (al_is_pair(raw) &&
        (!(al_eq(h, al_sym("type")))) &&
        (!(al_eq(h, al_sym("newtype")))) &&
        al_is_sym(al_head(raw))) {
        return al_head(raw);
      } else {
        return raw;
      }
    }();
    return xar_t18_aliases(
      al_tail(forms),
      [&]() -> AlVal {
        if (al_eq(h, al_sym("type")) && al_is_sym(name) && al_is_pair(al_tail(al_tail(f)))) {
          return al_put(xar_t18_clear_type_keys(acc, name), name, al_nth(int64_t{2}, f));
        } else if (al_eq(h, al_sym("type")) && al_is_pair(raw) && al_is_sym(al_head(raw))) {
          return xar_t18_clear_type_keys(acc, al_head(raw));
        } else if (al_eq(h, al_sym("newtype")) && al_is_sym(name) && al_is_pair(al_tail(al_tail(f)))) {
          return al_put(xar_t18_clear_type_keys(acc, name), al_cat("newtype:", al_str(name)), al_nth(int64_t{2}, f));
        } else if (al_eq(h, al_sym("newtype")) && al_is_pair(raw) && al_is_sym(al_head(raw))) {
          return xar_t18_clear_type_keys(acc, al_head(raw));
        } else if ((al_eq(h, al_sym("data")) || al_eq(h, al_sym("deftype"))) && al_is_sym(name)) {
          return xar_t18_variants(al_tail(al_tail(f)), name, xar_t18_clear_type_keys(acc, name), nullptr);
        } else if ((al_eq(h, al_sym("struct")) || al_eq(h, al_sym("defstruct"))) && al_is_sym(name)) {
          return al_put(xar_t18_clear_type_keys(acc, name), al_cat("struct:", al_str(name)), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Detect typed fallthrough even when there is no new explicit pattern head.
// local
[[nodiscard]] bool xar_t18_mixed_p(auto cs, AlMap index, auto owner, auto has_nil) {
  if (!al_is_pair(cs)) {
    return (al_truthy(owner) && al_truthy(has_nil));
  } else {
    const auto pat = al_if(al_is_pair(al_head(cs)), [&]() { return al_head(al_head(cs)); }, [&]() { return al_sym("_"); });
    const auto name = al_if(al_is_pair(pat), [&]() { return al_head(pat); }, [&]() { return pat; });
    const auto hit = al_if(al_is_sym(name), [&]() { return al_get(index, al_cat("variant:", al_str(name))); }, [&]() { return nullptr; });
    return ((al_truthy(owner) && al_truthy(hit) && (!(al_eq(owner, hit)))) ||
      xar_t18_mixed_p(
        al_tail(cs),
        index,
        al_or(owner, [&]() -> AlVal { return hit; }),
        al_or(has_nil, [&]() -> AlVal { return al_is_null(pat); })
      ));
  }
}

/// Decide the fallthrough independently of whether nested syntax needs a new emitter.
// local
[[nodiscard]] bool xar_t18_typed_p(auto cs, AlMap index) {
  return (xar_t18_top_p(cs) || xar_t18_mixed_p(cs, index, nullptr, nullptr));
}

/// Trigger lowering for new nested patterns and mixed ADT dispatch.
// local
[[nodiscard]] bool xar_t18_match_p(auto e, AlMap index) {
  return (al_eq(al_head(e), al_sym("match")) &&
    (xar_t18_clauses_p(al_tail(al_tail(e))) ||
      xar_t18_mixed_p(al_tail(al_tail(e)), index, nullptr, nullptr)));
}

/// Reserve source spellings when allocating generated bindings.
// local
[[nodiscard]] AlSym xar_t18_fresh(AlMap used) {
  return al_sym(xar_t15_sk_fresh_num("__xar_t18_tmp", al_len(used), used));
}

/// Assemble an Alien conditional, eliding only compile-time-constant tests.
// local
[[nodiscard]] AlVal xar_t18_if(auto test, auto yes, auto no) {
  if (al_eq(test, true)) {
    return yes;
  } else if (al_is_null(test)) {
    return no;
  } else {
    return al_list(al_sym("if"), test, yes, no);
  }
}

/// Preserve lexical scope with the existing let emitters, without empty host blocks.
// local
[[nodiscard]] AlVal xar_t18_let(auto bs, auto body) {
  if (al_is_null(bs)) {
    return body;
  } else {
    return al_list(al_sym("let"), bs, body);
  }
}

/// Preserve multi-expression bodies and their final value.
// local
[[nodiscard]] AlVal xar_t18_body(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return al_cons(al_sym("progn"), xs);
  }
}

/// Seal internal forms with a raw map, which the source reader never inserts as an AST argument.
// local
[[nodiscard]] AlVal xar_t18_seal(auto head, auto operands) {
  return al_cons(head, xar_append_fast(operands, al_list(AlMap{})));
}

/// Keep marker operands in the same positions as the target dispatcher expects.
// local
[[nodiscard]] AlVal xar_t18_op(auto head, const std::vector<AlVal>& operands) {
  return xar_t18_seal(head, operands);
}

/// A source spelling alone is never sufficient to identify an internal renderer operation.
// local
[[nodiscard]] bool xar_t18_sealed_p(auto args) {
  return (al_is_pair(args) &&
    al_truthy((al_is_null(al_tail(args)) ? al_is_map(al_head(args)) : xar_t18_sealed_p(al_tail(args)))));
}

/// Keep kind checks separate from ordinary user calls and host truthiness.
// local
[[nodiscard]] AlVal xar_t18_kind(auto ty, auto v) {
  return xar_t18_op(al_sym("__xar_t18_kind"), {ty, v});
}

/// Build an ordered nominal union from the target-visible declared variant headers.
// local
[[nodiscard]] AlVal xar_t18_nominal_any(auto names, auto v, auto acc) {
  if (al_is_null(names)) {
    if (al_is_null(acc)) {
      return nullptr;
    } else if (al_is_null(al_tail(acc))) {
      return al_head(acc);
    } else {
      return al_cons(al_sym("or"), al_reverse(acc));
    }
  } else {
    return xar_t18_nominal_any(
      al_tail(names),
      v,
      al_cons(xar_t18_op(al_sym("__xar_t18_nominal"), {al_head(names), v}), acc)
    );
  }
}

/// Drop a constant true from a structural conjunction without reordering its real tests.
// local
[[nodiscard]] AlVal xar_t18_real_tests(auto tests, auto acc) {
  if (al_is_null(tests)) {
    return al_reverse(acc);
  } else if (al_eq(al_head(tests), true)) {
    return xar_t18_real_tests(al_tail(tests), acc);
  } else {
    return xar_t18_real_tests(al_tail(tests), al_cons(al_head(tests), acc));
  }
}

/// Combine short-circuit structural tests without emitting unary or redundant logical operators.
// local
[[nodiscard]] AlVal xar_t18_all(auto tests) {
  const auto xs = xar_t18_real_tests(tests, nullptr);
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return al_cons(al_sym("and"), xs);
  }
}

/// Match a sequence of alternative type predicates, preserving their short-circuit order.
// local
[[nodiscard]] AlVal xar_t18_type_any(auto ts, auto v, auto aliases, auto seen, std::string lang, auto acc) {
  if (al_is_null(ts)) {
    if (al_is_null(acc)) {
      return nullptr;
    } else if (al_is_null(al_tail(acc))) {
      return al_head(acc);
    } else {
      return al_cons(al_sym("or"), al_reverse(acc));
    }
  } else {
    return xar_t18_type_any(
      al_tail(ts),
      v,
      aliases,
      seen,
      lang,
      al_cons(xar_t18_type_test(
        al_head(ts),
        v,
        al_narrow<AlMap>(aliases),
        al_narrow<AlMap>(seen),
        lang
      ), acc)
    );
  }
}

/// Emit a closed-record size check using presence rather than the truth value of fields.
// local
[[nodiscard]] AlVal xar_t18_size_test(auto v, auto ps) {
  return xar_t18_seal(al_sym("__xar_t18_exact"), al_cons(v, ps));
}

/// Structural equality must not call a user definition named equal.
// local
[[nodiscard]] AlVal xar_t18_equal(auto a, auto b) {
  return xar_t18_op(al_sym("__xar_t18_equal"), {a, b});
}

/// Validate/translate a record type's fields, only testing present optional fields.
// local
[[nodiscard]] AlVal xar_t18_record_type(auto fs, auto v, auto aliases, auto seen, std::string lang, auto checks, auto counts) {
  if (!al_is_pair(fs)) {
    return xar_t18_all(al_reverse(al_cons(xar_t18_size_test(v, counts), checks)));
  } else if (al_eq(al_head(fs), al_sym("&open"))) {
    return xar_t18_all(al_reverse(checks));
  } else if (!(al_is_pair(al_head(fs)) && al_is_pair(al_tail(al_head(fs))))) {
    return xar_t18_record_type(al_tail(fs), v, aliases, seen, lang, checks, counts);
  } else {
    const auto f = al_head(fs);
    const auto key = al_list(al_sym("quote"), al_head(f));
    const auto opt = (al_eq(al_head(al_tail(f)), al_sym(":opt")) && al_is_pair(al_tail(al_tail(f))));
    const auto has = xar_t18_op(al_sym("__xar_t18_map_has"), {v, key});
    const auto ty = al_if(al_truthy(opt), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return al_head(al_tail(f)); });
    const auto test = xar_t18_type_test(
      ty,
      xar_t18_op(al_sym("__xar_t18_map_get"), {v, key}),
      al_narrow<AlMap>(aliases),
      al_narrow<AlMap>(seen),
      lang
    );
    return xar_t18_record_type(
      al_tail(fs),
      v,
      aliases,
      seen,
      lang,
      al_cons(al_if(al_truthy(opt), [&]() { return al_list(al_sym("or"), al_list(al_sym("not"), has), test); }, [&]() { return al_list(al_sym("and"), has, test); }), checks),
      al_cons(al_if(al_truthy(opt), [&]() { return al_list(al_sym("if"), has, int64_t{1}, int64_t{0}); }, [&]() { return int64_t{1}; }), counts)
    );
  }
}

/// True when a normalized primitive type name is provably disjoint from `str`/`string`/`slice` and `bool`/`boolean`.
// local
[[nodiscard]] bool xar_t18_str_disjoint_prim_p(std::string nm) {
  return (al_equal(nm, "nil") ||
    al_equal(nm, "i64") ||
    al_equal(nm, "fixnum") ||
    al_equal(nm, "int") ||
    al_equal(nm, "f64") ||
    al_equal(nm, "float") ||
    al_equal(nm, "f32") ||
    al_equal(nm, "num") ||
    al_equal(nm, "number") ||
    al_equal(nm, "sym") ||
    al_equal(nm, "symbol") ||
    al_equal(nm, "i64-vec") ||
    al_equal(nm, "f64-vec") ||
    al_equal(nm, "f32-vec") ||
    al_equal(nm, "i32-vec") ||
    al_equal(nm, "u8-vec") ||
    al_equal(nm, "map") ||
    al_equal(nm, "vec") ||
    al_equal(nm, "vector") ||
    al_equal(nm, "pvec") ||
    al_equal(nm, "list") ||
    al_equal(nm, "pair") ||
    al_equal(nm, "tuple") ||
    al_equal(nm, "fn") ||
    al_equal(nm, "pid") ||
    al_equal(nm, "future"));
}

/// True when a compound type head always builds a non-string runtime representation.
// local
[[nodiscard]] bool xar_t18_str_disjoint_head_p(std::string hn) {
  return (al_equal(hn, "record") ||
    al_equal(hn, "map") ||
    al_equal(hn, "vec") ||
    al_equal(hn, "vector") ||
    al_equal(hn, "pvec") ||
    al_equal(hn, "list") ||
    al_equal(hn, "pair") ||
    al_equal(hn, "tuple") ||
    al_equal(hn, "fn") ||
    al_equal(hn, "pid") ||
    al_equal(hn, "future"));
}

/// Verify every alternative in a union type is provably disjoint from `str`.
// local
[[nodiscard]] bool xar_t18_str_disjoint_all_p(auto ts, AlMap aliases, int64_t fuel) {
  if (al_is_null(ts)) {
    return true;
  } else if (!al_is_pair(ts)) {
    return false;
  } else if (xar_t18_str_disjoint_p(al_head(ts), aliases, fuel)) {
    return xar_t18_str_disjoint_all_p(al_tail(ts), aliases, fuel);
  } else {
    return false;
  }
}

/// Return `t` only when every runtime value in `raw-ty` provably cannot be a `str`/`string`/`slice`;
/// fails closed (`nil`) on `str`, `any`, unknown type variables, fuel exhaustion, or unrecognized forms.
// local
[[nodiscard]] bool xar_t18_str_disjoint_p(auto raw_ty, AlMap aliases, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return false;
  } else if (al_is_null(raw_ty)) {
    return true;
  } else if (al_is_sym(raw_ty)) {
    const auto ns = al_str(raw_ty);
    if (al_has(aliases, raw_ty)) {
      return xar_t18_str_disjoint_p(al_get(aliases, raw_ty), aliases, al_fx_sub(fuel, int64_t{1}));
    } else if (al_has(aliases, al_cat("newtype:", ns))) {
      return xar_t18_str_disjoint_p(
        al_get(aliases, al_cat("newtype:", ns)),
        aliases,
        al_fx_sub(fuel, int64_t{1})
      );
    } else if (al_has(aliases, al_cat("struct:", ns)) || al_has(aliases, al_cat("data:", ns))) {
      return true;
    } else {
      return xar_t18_str_disjoint_prim_p(xar_t18_st_ty_name(raw_ty));
    }
  } else if (al_is_pair(raw_ty)) {
    const auto hd = al_head(raw_ty);
    if (al_eq(hd, al_sym("quote"))) {
      return (al_is_pair(al_tail(raw_ty)) &&
        al_is_null(al_tail(al_tail(raw_ty))) &&
        (!al_is_str(al_head(al_tail(raw_ty)))));
    } else if (al_eq(hd, al_sym("?"))) {
      return (al_is_pair(al_tail(raw_ty)) &&
        al_is_null(al_tail(al_tail(raw_ty))) &&
        xar_t18_str_disjoint_p(al_head(al_tail(raw_ty)), aliases, al_fx_sub(fuel, int64_t{1})));
    } else if (al_eq(hd, al_sym("or"))) {
      return (al_is_pair(al_tail(raw_ty)) &&
        xar_t18_str_disjoint_all_p(al_tail(raw_ty), aliases, al_fx_sub(fuel, int64_t{1})));
    } else if (al_is_sym(hd) &&
      (al_has(aliases, al_cat("struct:", al_str(hd))) ||
        al_has(aliases, al_cat("data:", al_str(hd))))) {
      return true;
    } else if (al_is_sym(hd) && xar_t18_str_disjoint_head_p(xar_t18_st_ty_name(hd))) {
      return true;
    } else {
      return false;
    }
  } else {
    return false;
  }
}

/// True when expression `v` has a known static type in `aliases` that is provably disjoint from `str`.
// local
[[nodiscard]] bool xar_t18_value_str_disjoint_p(auto v, AlMap aliases) {
  const auto raw_ty = xar_t18_value_type(v, aliases);
  return ((!al_is_null(raw_ty)) && xar_t18_str_disjoint_p(raw_ty, aliases, int64_t{24}));
}

/// True when Swift or Kotlin tests `sym`/`symbol` on a value whose static type excludes `str`.
// local
[[nodiscard]] bool xar_t18_sk_sym_disjoint_p(auto ty, auto v, AlMap aliases, std::string lang) {
  return ((al_equal(lang, "swift") || al_equal(lang, "kotlin")) &&
    al_truthy(xar_str_eq2(xar_t18_st_ty_name(ty), "sym", "symbol")) &&
    xar_t18_value_str_disjoint_p(v, aliases));
}

/// Expand aliases and composite predicates before sending runtime kinds to target emitters.
// local
[[nodiscard]] AlVal xar_t18_type_test(auto ty, auto v, AlMap aliases, AlMap seen, std::string lang) {
  if (al_eq(ty, al_sym("any"))) {
    return true;
  } else if (al_is_sym(ty) && al_has(aliases, ty)) {
    if (al_has(seen, ty)) {
      return xar_t18_unsupported("recursive record type pattern", lang);
    } else {
      return xar_t18_type_test(al_get(aliases, ty), v, aliases, al_put(seen, ty, true), lang);
    }
  } else if (al_is_sym(ty) && al_has(aliases, al_cat("data:", al_str(ty)))) {
    return xar_t18_nominal_any(al_get(aliases, al_cat("data:", al_str(ty))), v, nullptr);
  } else if (al_is_sym(ty) && al_has(aliases, al_cat("struct:", al_str(ty)))) {
    return xar_t18_op(al_sym("__xar_t18_nominal"), {ty, v});
  } else if (!al_is_pair(ty)) {
    if (xar_t18_sk_sym_disjoint_p(ty, v, aliases, lang)) {
      return xar_t18_op(al_sym("__xar_t18_sym_kind"), {v});
    } else {
      return xar_t18_kind(ty, v);
    }
  } else if (al_eq(al_head(ty), al_sym("quote"))) {
    return xar_t18_equal(v, ty);
  } else if (al_is_sym(al_head(ty)) && al_has(aliases, al_cat("data:", al_str(al_head(ty))))) {
    return xar_t18_nominal_any(al_get(aliases, al_cat("data:", al_str(al_head(ty)))), v, nullptr);
  } else if (al_is_sym(al_head(ty)) && al_has(aliases, al_cat("struct:", al_str(al_head(ty))))) {
    return xar_t18_op(al_sym("__xar_t18_nominal"), {al_head(ty), v});
  } else if (al_eq(al_head(ty), al_sym("?"))) {
    return al_list(
      al_sym("or"),
      xar_t18_kind(nullptr, v),
      xar_t18_type_test(al_head(al_tail(ty)), v, aliases, seen, lang)
    );
  } else if (al_eq(al_head(ty), al_sym("or"))) {
    return xar_t18_type_any(al_tail(ty), v, aliases, seen, lang, nullptr);
  } else if (al_eq(al_head(ty), al_sym("record"))) {
    return xar_t18_record_type(
      al_tail(ty),
      v,
      aliases,
      seen,
      lang,
      al_list(xar_t18_kind(al_sym("map"), v)),
      nullptr
    );
  } else if (al_eq(al_head(ty), al_sym("tuple"))) {
    return xar_t18_kind(al_sym("vec"), v);
  } else if (al_eq(al_head(ty), al_sym("map")) ||
    al_eq(al_head(ty), al_sym("vec")) ||
    al_eq(al_head(ty), al_sym("list")) ||
    al_eq(al_head(ty), al_sym("fn")) ||
    al_eq(al_head(ty), al_sym("pid")) ||
    al_eq(al_head(ty), al_sym("future"))) {
    return xar_t18_kind(al_head(ty), v);
  } else {
    return xar_t18_unsupported(al_cat("type pattern ", al_format_sexp(ty)), lang);
  }
}

/// Narrow a plain binder to a host representation only after the successful predicate.
// local
[[nodiscard]] AlVal xar_t18_narrow(auto ty, auto v) {
  if (al_eq(ty, al_sym("i64")) ||
    al_eq(ty, al_sym("fixnum")) ||
    al_eq(ty, al_sym("int")) ||
    al_eq(ty, al_sym("f64")) ||
    al_eq(ty, al_sym("str"))) {
    return xar_t18_op(al_sym("__xar_t18_as"), {ty, v});
  } else {
    return v;
  }
}

/// Narrow a typed-pattern binder, emitting the str-disjoint symbol narrow for Swift and Kotlin only on plain binders.
// local
[[nodiscard]] AlVal xar_t18_narrow_for(auto pat, auto ty, auto v, AlMap aliases, std::string lang) {
  const auto base = xar_t18_base_type(ty, aliases, int64_t{24});
  if (al_is_sym(pat) &&
    (!al_is_null(pat)) &&
    (!(al_eq(pat, true))) &&
    (!(al_eq(pat, al_sym("_")))) &&
    xar_t18_sk_sym_disjoint_p(base, v, aliases, lang)) {
    return xar_t18_op(al_sym("__xar_t18_sym_as"), {v});
  } else {
    return xar_t18_narrow(ty, v);
  }
}

/// Match records and types recursively; each plan carries a pure test and ordered bindings.
// local
[[nodiscard]] AlVal xar_t18_plan(auto p, auto v, auto aliases, std::string lang) {
  if (al_eq(p, al_sym("_"))) {
    return std::vector<AlVal>{true, nullptr};
  } else if (al_is_null(p)) {
    return std::vector<AlVal>{xar_t18_kind(nullptr, v), nullptr};
  } else if (al_eq(p, true)) {
    return std::vector<AlVal>{xar_t18_equal(v, true), nullptr};
  } else if (al_is_sym(p)) {
    return std::vector<AlVal>{true, al_list(al_list(p, v))};
  } else if (!al_is_pair(p)) {
    return std::vector<AlVal>{xar_t18_equal(v, p), nullptr};
  } else if (al_eq(al_head(p), al_sym("quote"))) {
    return std::vector<AlVal>{xar_t18_equal(v, p), nullptr};
  } else if (al_eq(al_head(p), al_sym(":"))) {
    if (!(xar_proper_list_len(p) == int64_t{3})) {
      throw std::runtime_error(al_str(al_cat("Match error: type pattern expects (: pattern type), got ", al_format_sexp(p))));
    } else {
      const auto ty = al_nth(int64_t{2}, p);
      const auto sub = xar_t18_plan(
        al_head(al_tail(p)),
        xar_t18_narrow_for(al_head(al_tail(p)), ty, v, al_narrow<AlMap>(aliases), lang),
        aliases,
        lang
      );
      return std::vector<AlVal>{
        xar_t18_all(al_list(xar_t18_type_test(ty, v, al_narrow<AlMap>(aliases), {}, lang), al_at_c<0>(sub))),
        al_at_c<1>(sub),
      };
    }
  } else if (al_eq(al_head(p), al_sym("record"))) {
    return xar_t18_record_plan(
      al_tail(p),
      v,
      aliases,
      lang,
      AlMap{},
      al_list(xar_t18_kind(al_sym("map"), v)),
      nullptr,
      nullptr
    );
  } else if (al_eq(al_head(p), al_sym("or"))) {
    return xar_t18_or_plan(al_tail(p), v, aliases, lang, nullptr);
  } else {
    return xar_t18_unsupported(al_cat("nested pattern ", al_format_sexp(p)), lang);
  }
}

/// A default belongs to the whole arm and has no defined order inside an alternative.
// local
[[nodiscard]] bool xar_t18_default_binds_p(auto bs) {
  return (al_is_pair(bs) &&
    (al_truthy(al_nth(int64_t{2}, al_head(bs))) || xar_t18_default_binds_p(al_tail(bs))));
}

/// Match refutable alternatives that bind nothing; binding alternatives need a selection slot.
// local
[[nodiscard]] AlVal xar_t18_or_plan(auto ps, auto v, auto aliases, std::string lang, auto ts) {
  if (al_is_null(ps)) {
    if (al_is_null(ts)) {
      throw std::runtime_error(al_str("Match error: invalid or-pattern"));
    } else {
      return std::vector<AlVal>{al_cons(al_sym("or"), al_reverse(ts)), nullptr};
    }
  } else if (!al_is_pair(ps)) {
    throw std::runtime_error(al_str("Match error: invalid or-pattern"));
  } else {
    const auto p = xar_t18_plan(al_head(ps), v, aliases, lang);
    const auto bs = al_at_c<1>(p);
    if (xar_t18_default_binds_p(bs)) {
      throw std::runtime_error(al_str("Match error: record pattern defaults are not allowed inside an or pattern"));
    } else if (!al_is_null(bs)) {
      return xar_t18_unsupported("binding or pattern within a typed arm", lang);
    } else {
      return xar_t18_or_plan(al_tail(ps), v, aliases, lang, al_cons(al_at_c<0>(p), ts));
    }
  }
}

/// Decode a field without treating keys, type expressions, or defaults as pattern binders.
// local
[[nodiscard]] AlVal xar_t18_field(auto f) {
  const auto n = xar_proper_list_len(f);
  const auto k = al_if(al_is_pair(f), [&]() { return al_head(f); }, [&]() { return nullptr; });
  const auto ks = al_if(al_is_sym(k), [&]() { return al_str(k); }, [&]() { return ""; });
  const auto opt = (al_is_pair(f) && al_is_pair(al_tail(f)) && al_eq(al_head(al_tail(f)), al_sym(":opt")));
  if ((!al_is_pair(f)) ||
    (n < int64_t{1}) ||
    (n > int64_t{4}) ||
    (al_truthy(opt) && (n < int64_t{3})) ||
    ((!al_truthy(opt)) && (n > int64_t{2}))) {
    throw std::runtime_error(al_str(al_cat("Match error: malformed record field pattern ", al_format_sexp(f), ", expected (:k), (:k p), (:k :opt p) or (:k :opt binder default)")));
  } else if (!((al_len(ks) > int64_t{1}) && al_string_eq_at(ks, int64_t{0}, ":"))) {
    throw std::runtime_error(al_str(al_cat("Match error: record pattern key must be a keyword symbol, got ", al_format_sexp(k))));
  } else {
    const auto dflt = (n == int64_t{4});
    const auto pat = [&]() -> AlVal {
      if (n == int64_t{1}) {
        return al_sym(al_sub(ks, int64_t{1}, al_len(ks)));
      } else if (al_truthy(opt)) {
        return al_nth(int64_t{2}, f);
      } else {
        return al_head(al_tail(f));
      }
    }();
    if (al_truthy(dflt) && (!(al_is_null(pat) || al_is_sym(pat)))) {
      throw std::runtime_error(al_str(al_cat("Match error: record pattern default for ", ks, " needs a binder or _ (a refutable pattern cannot follow a default)")));
    } else if ((al_truthy(dflt) || (n == int64_t{1})) &&
      (al_eq(pat, true) || al_is_null(pat) || (al_is_sym(pat) && al_equal(al_str(pat), "nil")))) {
      throw std::runtime_error(al_str(al_cat("Match error: record pattern pun ", al_format_sexp(f), " cannot bind ", al_if(al_is_null(pat), [&]() { return "nil"; }, [&]() { return al_str(pat); }), "; write (", ks, " name)")));
    } else {
      return std::vector<AlVal>{
        k,
        pat,
        opt,
        dflt,
        al_if(al_truthy(dflt), [&]() { return al_nth(int64_t{3}, f); }, [&]() { return nullptr; }),
      };
    }
  }
}

/// Retain local parameter annotations for native fields that would otherwise erase to host `any`.
// local
[[nodiscard]] AlMap xar_t18_parameters(auto ps, AlMap index) {
  if (!al_is_pair(ps)) {
    return index;
  } else {
    const auto p = al_head(ps);
    return xar_t18_parameters(
      al_tail(ps),
      [&]() -> AlVal {
        if (al_is_pair(p) && al_is_sym(al_head(p))) {
          return al_put(index, al_cat("value:", al_str(al_head(p))), al_head(al_tail(p)));
        } else if (al_is_sym(p)) {
          return al_put(index, al_cat("value:", al_str(p)), nullptr);
        } else {
          return index;
        }
      }()
    );
  }
}

/// Chase raw aliases independently of the types rendered into host signatures.
// local
[[nodiscard]] AlVal xar_t18_base_type(auto ty, AlMap index, int64_t fuel) {
  if ((fuel > int64_t{0}) && al_is_sym(ty) && al_has(index, ty)) {
    return xar_t18_base_type(al_get(index, ty), index, al_fx_sub(fuel, int64_t{1}));
  } else {
    return ty;
  }
}

/// Find a declared field type; `any` means that the declaration cannot narrow this key.
// local
[[nodiscard]] AlVal xar_t18_field_type(auto raw, auto key, AlMap index) {
  const auto ty = xar_t18_base_type(raw, index, int64_t{24});
  if (al_is_pair(ty) && al_eq(al_head(ty), al_sym("record"))) {
    return xar_t18_field_type_loop(al_tail(ty), key);
  } else if (al_is_pair(ty) && al_eq(al_head(ty), al_sym("map"))) {
    return al_nth(int64_t{2}, ty);
  } else if (al_is_pair(ty) && al_eq(al_head(ty), al_sym("?"))) {
    return xar_t18_field_type(al_head(al_tail(ty)), key, index);
  } else if (al_is_pair(ty) && al_eq(al_head(ty), al_sym("or"))) {
    return xar_t18_field_type_union(al_tail(ty), key, index, nullptr);
  } else {
    return al_sym("any");
  }
}

/// Search record fields, distinguishing impossible keys in closed records from unknown open rows.
// local
[[nodiscard]] AlVal xar_t18_field_type_loop(auto fs, auto key) {
  if (!al_is_pair(fs)) {
    return nullptr;
  } else if (al_eq(al_head(fs), al_sym("&open"))) {
    return al_sym("any");
  } else if (!(al_is_pair(al_head(fs)) && al_is_pair(al_tail(al_head(fs))))) {
    return al_sym("any");
  } else if (al_eq(al_head(al_head(fs)), key)) {
    if (al_eq(al_head(al_tail(al_head(fs))), al_sym(":opt")) &&
      al_is_pair(al_tail(al_tail(al_head(fs))))) {
      return al_nth(int64_t{2}, al_head(fs));
    } else {
      return al_head(al_tail(al_head(fs)));
    }
  } else {
    return xar_t18_field_type_loop(al_tail(fs), key);
  }
}

/// Keep a native field type only when all possible union projections agree on it.
// local
[[nodiscard]] AlVal xar_t18_field_type_union(auto ts, auto key, AlMap index, auto hit) {
  if (!al_is_pair(ts)) {
    return hit;
  } else {
    const auto ty = xar_t18_field_type(al_head(ts), key, index);
    if (al_is_null(ty)) {
      return xar_t18_field_type_union(al_tail(ts), key, index, hit);
    } else if (al_is_null(hit) || al_equal(ty, hit)) {
      return xar_t18_field_type_union(al_tail(ts), key, index, ty);
    } else {
      return al_sym("any");
    }
  }
}

/// Recover the raw type of the scrutinee, a narrowed/nonnil wrapper, or a nested record projection.
// local
[[nodiscard]] AlVal xar_t18_value_type(auto v, AlMap index) {
  if (al_is_sym(v)) {
    return al_get(index, al_cat("value:", al_str(v)));
  } else if (al_is_pair(v) && al_eq(al_head(v), al_sym("__xar_t18_map_get"))) {
    return xar_t18_field_type(
      xar_t18_value_type(al_head(al_tail(v)), index),
      al_head(al_tail(al_nth(int64_t{2}, v))),
      index
    );
  } else if (al_is_pair(v) && al_eq(al_head(v), al_sym("__xar_t18_nonnil"))) {
    const auto inner = xar_t18_value_type(al_head(al_tail(v)), index);
    if (al_is_null(inner)) {
      return nullptr;
    } else {
      return xar_t18_nonnil_type(inner, index);
    }
  } else if (al_is_pair(v) && al_eq(al_head(v), al_sym("__xar_t18_as"))) {
    return al_head(al_tail(v));
  } else if (al_is_pair(v) && al_eq(al_head(v), al_sym("__xar_t18_sym_as"))) {
    return al_sym("sym");
  } else {
    return nullptr;
  }
}

/// Use projected scalar types only in hosts that require an explicit narrowing conversion.
// local
[[nodiscard]] AlVal xar_t18_native_field(std::string lang, auto key, auto v, auto rhs, AlMap index) {
  if (al_equal(lang, "go") ||
    al_equal(lang, "cpp") ||
    al_equal(lang, "swift") ||
    al_equal(lang, "kotlin")) {
    return xar_t18_narrow(
      xar_t18_base_type(
        xar_t18_field_type(xar_t18_value_type(v, index), key, index),
        index,
        int64_t{24}
      ),
      rhs
    );
  } else {
    return rhs;
  }
}

/// Append a field's test and delayed binding, checking closed-map size after all field tests.
// local
[[nodiscard]] AlVal xar_t18_record_plan(auto fs, auto v, auto aliases, std::string lang, auto seen, auto tests, auto counts, auto bs) {
  if (al_is_null(fs)) {
    return std::vector<AlVal>{
      xar_t18_all(al_reverse(al_cons(xar_t18_size_test(v, counts), tests))),
      al_reverse(bs),
    };
  } else if (!al_is_pair(fs)) {
    throw std::runtime_error(al_str("Match error: malformed record pattern"));
  } else if (al_eq(al_head(fs), al_sym("&open"))) {
    if (al_is_null(al_tail(fs))) {
      return std::vector<AlVal>{xar_t18_all(al_reverse(tests)), al_reverse(bs)};
    } else {
      throw std::runtime_error(al_str("Match error: &open must end a record pattern"));
    }
  } else {
    const auto f = xar_t18_field(al_head(fs));
    const auto k = al_at_c<0>(f);
    const auto pat = al_at_c<1>(f);
    const auto opt = al_at_c<2>(f);
    const auto dflt = al_at_c<3>(f);
    const auto key = al_list(al_sym("quote"), k);
    const auto has_key = xar_t18_op(al_sym("__xar_t18_map_has"), {v, key});
    const auto read = xar_t18_op(
      ((al_equal(lang, "rust") && (al_truthy(dflt) || (!al_truthy(opt)))) ? al_sym("__xar_t18_map_get_req") : al_sym("__xar_t18_map_get")),
      {v, key}
    );
    const auto can_narrow = al_or(
      dflt,
      [&]() -> AlVal {
        return ((!al_truthy(opt)) &&
          al_is_sym(pat) &&
          (!al_is_null(pat)) &&
          (!(al_eq(pat, true))) &&
          (!(al_eq(pat, al_sym("_")))));
      }
    );
    const auto sub = [&]() -> AlVal {
      if (al_truthy(dflt)) {
        return std::vector<AlVal>{
          true,
          al_list(
            al_list(
              pat,
              xar_t18_native_field(
                lang,
                k,
                v,
                al_list(al_sym("if"), has_key, read, al_at_c<4>(f)),
                al_narrow<AlMap>(aliases)
              ),
              true
            )
          ),
        };
      } else if (al_truthy(can_narrow)) {
        return xar_t18_plan(
          pat,
          xar_t18_native_field(lang, k, v, read, al_narrow<AlMap>(aliases)),
          aliases,
          lang
        );
      } else {
        return xar_t18_plan(pat, read, aliases, lang);
      }
    }();
    if (al_has(seen, k)) {
      throw std::runtime_error(al_str(al_cat("Match error: duplicate record pattern key ", al_format_sexp(k))));
    } else {
      return xar_t18_record_plan(
        al_tail(fs),
        v,
        aliases,
        lang,
        al_put(seen, k, true),
        al_cons(al_if(al_truthy(opt), [&]() { return al_at_c<0>(sub); }, [&]() { return xar_t18_all(al_list(has_key, al_at_c<0>(sub))); }), tests),
        al_cons(al_if(al_truthy(opt), [&]() { return al_list(al_sym("if"), has_key, int64_t{1}, int64_t{0}); }, [&]() { return int64_t{1}; }), counts),
        xar_rev_append(al_at_c<1>(sub), bs)
      );
    }
  }
}

/// Allocate temporaries for defaults before introducing user binders in guard/body scope.
// local
[[nodiscard]] AlVal xar_t18_binds(auto bs, AlMap used, auto gate, auto observe, auto outer, auto local) {
  if (al_is_null(bs)) {
    return std::vector<AlVal>{al_reverse(outer), al_reverse(local), used};
  } else {
    const auto b = al_head(bs);
    const auto name = al_head(b);
    const auto rhs = al_head(al_tail(b));
    if (al_truthy(al_nth(int64_t{2}, b))) {
      const auto live = ((!(al_eq(name, al_sym("_")))) && xar_t18_uses_p(name, observe));
      const auto tmp = al_if(al_truthy(live), [&]() { return xar_t18_fresh(used); }, [&]() { return al_sym("_"); });
      return xar_t18_binds(
        al_tail(bs),
        al_if(al_truthy(live), [&]() { return al_put(used, al_str(tmp), true); }, [&]() { return used; }),
        gate,
        observe,
        al_cons(al_list(tmp, xar_t18_if(gate, rhs, nullptr)), outer),
        al_if(al_truthy(live), [&]() { return al_cons(al_list(name, tmp), local); }, [&]() { return local; })
      );
    } else {
      return xar_t18_binds(al_tail(bs), used, gate, observe, outer, al_cons(b, local));
    }
  }
}

/// Find a generated source binder use when deciding whether its target needs a declaration.
// local
[[nodiscard]] bool xar_t18_uses_p(auto x, auto e) {
  if (al_eq(x, e)) {
    return true;
  } else if (!al_is_pair(e)) {
    return false;
  } else if (al_eq(al_head(e), al_sym("quote"))) {
    return false;
  } else {
    return (xar_t18_uses_p(x, al_head(e)) || xar_t18_uses_p(x, al_tail(e)));
  }
}

/// Preserve order and omit dead pattern locals (defaults still evaluate in their own phase).
// local
[[nodiscard]] AlVal xar_t18_live_binds(auto bs, auto e) {
  if (al_is_null(bs)) {
    return nullptr;
  } else if (xar_t18_uses_p(al_head(al_head(bs)), e)) {
    return al_cons(al_head(bs), xar_t18_live_binds(al_tail(bs), e));
  } else {
    return xar_t18_live_binds(al_tail(bs), e);
  }
}

/// Emit one typed arm, with guards running after defaults and fallback outside every user binder.
// local
[[nodiscard]] AlVal xar_t18_arm(auto p, auto tst, auto body, auto guard, auto next, AlMap used) {
  if (al_is_null(guard)) {
    const auto bs = xar_t18_binds(p, used, true, body, nullptr, nullptr);
    return xar_t18_if(
      tst,
      xar_t18_let(al_at_c<0>(bs), xar_t18_let(xar_t18_live_binds(al_at_c<1>(bs), body), body)),
      next
    );
  } else {
    const auto ok = xar_t18_fresh(used);
    const auto bs = xar_t18_binds(
      p,
      al_put(used, al_str(ok), true),
      ok,
      al_list(al_head(guard), body),
      nullptr,
      nullptr
    );
    return xar_t18_let(
      al_list(al_list(ok, tst)),
      xar_t18_let(
        al_at_c<0>(bs),
        xar_t18_if(
          al_list(
            al_sym("and"),
            ok,
            xar_t18_let(xar_t18_live_binds(al_at_c<1>(bs), al_head(guard)), al_head(guard))
          ),
          xar_t18_let(xar_t18_live_binds(al_at_c<1>(bs), body), body),
          next
        )
      )
    );
  }
}

/// Track the structural prefix, its private temporaries, and the delayed user bindings.
// local
[[nodiscard]] std::vector<AlVal> xar_t18_probe_state(auto gate, auto steps, auto bs, AlMap used) {
  return std::vector<AlVal>{gate, steps, bs, used};
}

/// Schedule a structural test behind the previous successful prefix, keeping later probes lazy.
// local
[[nodiscard]] std::vector<AlVal> xar_t18_probe_test(auto test, std::vector<AlVal> state) {
  const auto gate = al_at_c<0>(state);
  return xar_t18_probe_state(
    [&]() -> AlVal {
      if (al_eq(test, true)) {
        return gate;
      } else if (al_eq(gate, true)) {
        return test;
      } else {
        return al_list(al_sym("and"), gate, test);
      }
    }(),
    al_at_c<1>(state),
    al_at_c<2>(state),
    al_at_c<3>(state)
  );
}

/// Materialize one temporary in the phase that owns it without introducing a pattern binder.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18_probe_slot(auto rhs, std::vector<AlVal> state) {
  const auto used = al_at_c<3>(state);
  const auto tmp = xar_t18_fresh(used);
  return std::make_tuple(tmp, xar_t18_probe_state(
    al_at_c<0>(state),
    al_cons(al_list(tmp, rhs), al_at_c<1>(state)),
    al_at_c<2>(state),
    al_put(used, al_str(tmp), true)
  ));
}

/// Cache a gate before its expression is shared by several subsequent structural operations.
// local
[[nodiscard]] std::vector<AlVal> xar_t18_probe_gate(std::vector<AlVal> state) {
  const auto gate = al_at_c<0>(state);
  if (!al_is_pair(gate)) {
    return state;
  } else {
    const auto [g, s] = xar_t18_probe_slot(gate, state);
    return xar_t18_probe_state(g, al_at_c<1>(s), al_at_c<2>(s), al_at_c<3>(s));
  }
}

/// Save the existing non-record plan's bindings after checking its predicate.
// local
[[nodiscard]] std::vector<AlVal> xar_t18_probe_plan(std::vector<AlVal> plan, std::vector<AlVal> state) {
  const auto s = xar_t18_probe_test(al_at_c<0>(plan), state);
  return xar_t18_probe_state(
    al_at_c<0>(s),
    al_at_c<1>(s),
    xar_rev_append(al_at_c<1>(plan), al_at_c<2>(s)),
    al_at_c<3>(s)
  );
}

/// Descend through a type predicate before projecting any structural children of its pattern.
// local
[[nodiscard]] std::vector<AlVal> xar_t18_probe_pattern(auto p, auto v, auto aliases, std::string lang, std::vector<AlVal> state) {
  if (al_is_pair(p) && al_eq(al_head(p), al_sym("record"))) {
    return xar_t18_probe_fields(
      al_tail(p),
      v,
      aliases,
      lang,
      xar_t18_probe_test(xar_t18_kind(al_sym("map"), v), state),
      {},
      nullptr
    );
  } else if (al_is_pair(p) && al_eq(al_head(p), al_sym(":")) && (xar_proper_list_len(p) == int64_t{3})) {
    const auto ty = al_nth(int64_t{2}, p);
    return xar_t18_probe_pattern(
      al_head(al_tail(p)),
      xar_t18_narrow(ty, v),
      aliases,
      lang,
      xar_t18_probe_test(xar_t18_type_test(ty, v, al_narrow<AlMap>(aliases), {}, lang), state)
    );
  } else if (al_is_pair(p) && xar_t18_known_nominal_p(al_head(p), al_narrow<AlMap>(aliases))) {
    return xar_t18_probe_nominal(
      al_tail(p),
      al_head(p),
      v,
      int64_t{0},
      aliases,
      lang,
      xar_t18_probe_test(xar_t18_op(al_sym("__xar_t18_nominal"), {al_head(p), v}), state)
    );
  } else if (al_is_sym(p) && al_truthy(xar_t18_owner(p, al_narrow<AlMap>(aliases)))) {
    return xar_t18_probe_test(xar_t18_op(al_sym("__xar_t18_nominal"), {p, v}), state);
  } else {
    return xar_t18_probe_plan(xar_t18_plan(p, v, aliases, lang), state);
  }
}

/// Only declared structs and variants have a stable target projection.
// local
[[nodiscard]] bool xar_t18_known_nominal_p(auto h, AlMap index) {
  return (al_is_sym(h) &&
    (al_has(index, al_cat("struct:", al_str(h))) || al_truthy(xar_t18_owner(h, index))));
}

/// Descend through nominal fields in source order without executing an outer binder early.
// local
[[nodiscard]] std::vector<AlVal> xar_t18_probe_nominal(auto ps, auto name, auto v, int64_t i, auto aliases, std::string lang, std::vector<AlVal> state) {
  if (!al_is_pair(ps)) {
    return state;
  } else {
    return xar_t18_probe_nominal(
      al_tail(ps),
      name,
      v,
      al_fx_add(i, int64_t{1}),
      aliases,
      lang,
      xar_t18_probe_pattern(
        al_head(ps),
        xar_t18_op(al_sym("__xar_t18_field"), {name, v, i}),
        aliases,
        lang,
        state
      )
    );
  }
}

/// Read each field once. Presence is looked up separately only for a nil read.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18_probe_field(auto f, auto v, auto aliases, std::string lang, std::vector<AlVal> state) {
  const auto s = xar_t18_probe_gate(state);
  const auto gate = al_at_c<0>(s);
  const auto key = al_list(al_sym("quote"), al_at_c<0>(f));
  const auto pat = al_at_c<1>(f);
  const auto [read, rs] = xar_t18_probe_slot(
    xar_t18_if(gate, xar_t18_op(al_sym("__xar_t18_map_get"), {v, key}), nullptr),
    s
  );
  const auto [present, ps] = xar_t18_probe_slot(
    xar_t18_if(
      gate,
      al_list(
        al_sym("if"),
        xar_t18_kind(nullptr, read),
        xar_t18_op(al_sym("__xar_t18_map_has"), {v, key}),
        true
      ),
      nullptr
    ),
    rs
  );
  return std::make_tuple(present, [&]() -> AlVal {
    if (al_truthy(al_at_c<3>(f))) {
      return xar_t18_probe_state(
        gate,
        al_at_c<1>(ps),
        al_cons(al_list(pat, al_list(al_sym("if"), present, read, al_at_c<4>(f)), true), al_at_c<2>(ps)),
        al_at_c<3>(ps)
      );
    } else {
      return xar_t18_probe_pattern(
        pat,
        read,
        aliases,
        lang,
        al_if(al_truthy(al_at_c<2>(f)), [&]() { return ps; }, [&]() { return xar_t18_probe_test(present, ps); })
      );
    }
  }());
}

/// Preserve written, depth-first structural order, with exactness checked last for closed records.
// local
[[nodiscard]] std::vector<AlVal> xar_t18_probe_fields(auto fs, auto v, auto aliases, std::string lang, std::vector<AlVal> state, AlMap seen, auto counts) {
  if (al_is_null(fs)) {
    return xar_t18_probe_test(xar_t18_size_test(v, counts), state);
  } else if (!al_is_pair(fs)) {
    throw std::runtime_error(al_str("Match error: malformed record pattern"));
  } else if (al_eq(al_head(fs), al_sym("&open"))) {
    if (al_is_null(al_tail(fs))) {
      return state;
    } else {
      throw std::runtime_error(al_str("Match error: &open must end a record pattern"));
    }
  } else {
    const auto f = xar_t18_field(al_head(fs));
    const auto k = al_at_c<0>(f);
    if (al_has(seen, k)) {
      throw std::runtime_error(al_str(al_cat("Match error: duplicate record pattern key ", al_format_sexp(k))));
    } else {
      const auto [present, next] = xar_t18_probe_field(f, v, aliases, lang, state);
      return xar_t18_probe_fields(
        al_tail(fs),
        v,
        aliases,
        lang,
        next,
        al_put(seen, k, true),
        al_cons(al_if(al_truthy(al_at_c<2>(f)), [&]() { return al_list(al_sym("if"), present, int64_t{1}, int64_t{0}); }, [&]() { return int64_t{1}; }), counts)
      );
    }
  }
}

/// Scope each structural slot over the next one in its source evaluation order.
// local
[[nodiscard]] AlVal xar_t18_probe_wrap(auto steps, auto body) {
  if (al_is_null(steps)) {
    return body;
  } else {
    return xar_t18_probe_wrap(al_tail(steps), xar_t18_let(al_list(al_head(steps)), body));
  }
}

/// The universal dynamic views can represent cached values and their nil sentinel directly.
// local
[[nodiscard]] bool xar_t18_cached_p(std::string lang) {
  return (al_equal(lang, "py") ||
    al_equal(lang, "js") ||
    al_equal(lang, "ts") ||
    al_equal(lang, "erl"));
}

/// Share the arm implementation across cached and native structural projections.
// local
[[nodiscard]] AlVal xar_t18_arm_plan(auto pat, auto v, auto body, auto guard, auto next, auto aliases, AlMap used, std::string lang) {
  if (xar_t18_cached_p(lang)) {
    const auto state = xar_t18_probe_pattern(
      pat,
      v,
      aliases,
      lang,
      xar_t18_probe_state(true, nullptr, nullptr, used)
    );
    const auto result = xar_t18_arm(
      al_reverse(al_at_c<2>(state)),
      al_at_c<0>(state),
      body,
      guard,
      next,
      al_at_c<3>(state)
    );
    return xar_t18_probe_wrap(al_at_c<1>(state), result);
  } else {
    const auto plan = xar_t18_plan(pat, v, aliases, lang);
    return xar_t18_arm(al_at_c<1>(plan), al_at_c<0>(plan), body, guard, next, used);
  }
}

/// Look up the variant owner for either a nullary or an applied pattern.
// local
[[nodiscard]] AlVal xar_t18_owner(auto pat, AlMap index) {
  const auto name = al_if(al_is_pair(pat), [&]() { return al_head(pat); }, [&]() { return pat; });
  if (al_is_sym(name)) {
    return al_get(index, al_cat("variant:", al_str(name)));
  } else {
    return nullptr;
  }
}

/// Lower the ordered arms into one decision chain on the already bound scrutinee.
// local
[[nodiscard]] AlVal xar_t18_arms(auto cs, auto v, auto end, auto aliases, AlMap used, std::string lang) {
  if (al_is_null(cs)) {
    return end;
  } else {
    const auto [pat, has_guard, guard, body] = xar_split_match_clause(al_head(cs));
    const auto next = xar_t18_arms(al_tail(cs), v, end, aliases, used, lang);
    if ((!xar_t18_pattern_p(pat)) &&
      (al_truthy(xar_t18_owner(pat, al_narrow<AlMap>(aliases))) ||
        (al_is_pair(pat) && (!(al_eq(al_head(pat), al_sym("quote"))))))) {
      if (al_truthy(xar_t18_owner(pat, al_narrow<AlMap>(aliases))) && al_equal(lang, "rust")) {
        return xar_t18_unsupported("mixed nominal match", lang);
      } else {
        return al_list(al_sym("match"), v, al_head(cs), al_list(al_sym("_"), next));
      }
    } else {
      return xar_t18_arm_plan(
        al_if(al_eq(pat, al_sym("else")), [&]() { return al_sym("_"); }, [&]() { return pat; }),
        v,
        xar_t18_body(body),
        al_if(al_truthy(has_guard), [&]() { return al_list(guard); }, [&]() { return nullptr; }),
        next,
        aliases,
        used,
        lang
      );
    }
  }
}

/// Bind the scrutinee once and distinguish typed fallthrough from an ordinary anonymous match.
// local
[[nodiscard]] AlVal xar_t18_match(auto e, auto aliases, AlMap used, std::string lang) {
  const auto v = xar_t18_fresh(used);
  const auto cs = al_tail(al_tail(e));
  const auto end = [&]() -> AlVal {
    if (xar_t18_typed_p(cs, al_narrow<AlMap>(aliases))) {
      if (al_equal(lang, "py") || al_equal(lang, "erl")) {
        return xar_t18_op(al_sym("__xar_t18_failure"), {});
      } else {
        return al_list(al_sym("error"), "Match failure");
      }
    } else {
      return nullptr;
    }
  }();
  const auto scrut = al_head(al_tail(e));
  const auto index = al_put(aliases, al_cat("value:", al_str(v)), xar_t18_value_type(scrut, al_narrow<AlMap>(aliases)));
  return xar_t18_let(
    al_list(al_list(v, scrut)),
    xar_t18_arms(cs, v, end, index, al_put(used, al_str(v), true), lang)
  );
}

/// Recover the symbol of an optional binder without imposing its static annotation at runtime.
// local
[[nodiscard]] AlVal xar_t18_some_name(auto b) {
  const auto x = al_head(b);
  if (al_is_pair(x)) {
    return al_head(x);
  } else {
    return x;
  }
}

/// Check binding-list shape before constructing conditional let scopes.
// local
[[nodiscard]] bool xar_t18_some_bindings_p(auto bs) {
  if (al_is_null(bs)) {
    return true;
  } else {
    return (al_is_pair(bs) &&
      al_is_pair(al_head(bs)) &&
      (xar_proper_list_len(al_head(bs)) == int64_t{2}) &&
      al_truthy([&]() -> AlVal {
        const auto x = xar_t18_some_name(al_head(bs));
        return (al_is_sym(x) && (!al_is_null(x)) && (!(al_eq(x, true))));
      }()) &&
      ((!al_is_pair(al_head(al_head(bs)))) ||
        (xar_proper_list_len(al_head(al_head(bs))) == int64_t{2})) &&
      xar_t18_some_bindings_p(al_tail(bs)));
  }
}

/// Keep the latest optional binding when a later entry shadows the same source name.
// local
[[nodiscard]] AlVal xar_t18_some_shadow(auto name, auto bs) {
  if (al_is_null(bs)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(bs)), name)) {
    return xar_t18_some_shadow(name, al_tail(bs));
  } else {
    return al_cons(al_head(bs), xar_t18_some_shadow(name, al_tail(bs)));
  }
}

/// Optional binders expose the base type after the nil check, whether or not the binder spells it.
// local
[[nodiscard]] AlVal xar_t18_nonnil_type(auto ty, AlMap index) {
  const auto base = xar_t18_base_type(ty, index, int64_t{24});
  if (al_is_pair(base) && al_eq(al_head(base), al_sym("?"))) {
    return al_head(al_tail(base));
  } else {
    return base;
  }
}

/// Infer only the simple numeric initializer shapes that direct native arithmetic can represent.
// local
[[nodiscard]] AlVal xar_t18_init_type(auto e, AlMap index) {
  if (al_truthy(fixnump(e))) {
    return al_sym("i64");
  } else if (al_is_f64(e)) {
    return al_sym("f64");
  } else if (al_is_str(e)) {
    return al_sym("str");
  } else if (al_is_pair(e) &&
    (al_eq(al_head(e), al_sym("+")) ||
      al_eq(al_head(e), al_sym("-")) ||
      al_eq(al_head(e), al_sym("*")))) {
    return xar_t18_arith_type(al_tail(e), index, nullptr);
  } else {
    return xar_t18_value_type(e, index);
  }
}

/// Native arithmetic needs one concrete representation; do not guess across erased operands.
// local
[[nodiscard]] AlVal xar_t18_arith_type(auto es, AlMap index, auto seen) {
  if (al_is_null(es)) {
    return al_or(seen, [&]() -> AlVal { return al_sym("i64"); });
  } else {
    const auto ty = xar_t18_nonnil_type(xar_t18_init_type(al_head(es), index), index);
    if ((al_eq(ty, al_sym("i64")) || al_eq(ty, al_sym("f64"))) &&
      (al_is_null(seen) || al_eq(ty, seen))) {
      return xar_t18_arith_type(al_tail(es), index, ty);
    } else {
      return nullptr;
    }
  }
}

/// Each initializer sees exactly the previously successful names; the one else has outer scope.
// local
[[nodiscard]] AlVal xar_t18_some_loop(auto bs, auto yes, auto no, auto last, auto names, AlMap used, AlMap index, std::string lang) {
  if (al_is_null(bs)) {
    return xar_t18_if(
      xar_t18_kind(nullptr, last),
      no,
      xar_t18_let(xar_t18_live_binds(names, yes), yes)
    );
  } else {
    const auto b = al_head(bs);
    const auto g = xar_t18_fresh(used);
    const auto init = al_head(al_tail(b));
    const auto raw = xar_t18_init_type(init, index);
    const auto rhs0 = xar_t18_let(xar_t18_live_binds(names, init), init);
    const auto raw_base = xar_t18_base_type(raw, index, int64_t{24});
    const auto rust_opt = al_and(last, [&]() -> AlVal { return (al_equal(lang, "rust") && (!al_is_null(raw_base))); });
    const auto rhs = al_if((al_truthy(rust_opt) && (!al_truthy(xar_ty_opt_p(xar_canon_or_nil_ty(raw_base))))), [&]() { return xar_t18_op(al_sym("__xar_t18_rs_some"), {rhs0}); }, [&]() { return rhs0; });
    const auto val = al_if(al_is_null(last), [&]() { return rhs; }, [&]() { return xar_t18_if(xar_t18_kind(nullptr, last), nullptr, rhs); });
    const auto name = xar_t18_some_name(b);
    const auto ty = al_if(al_is_pair(al_head(b)), [&]() { return al_head(al_tail(al_head(b))); }, [&]() { return xar_t18_nonnil_type(raw, index); });
    const auto nn = xar_t18_op(al_sym("__xar_t18_nonnil"), {g});
    const auto bound = al_if((al_is_pair(al_head(b)) || (al_truthy(last) && al_equal(lang, "go"))), [&]() { return xar_t18_narrow(ty, nn); }, [&]() { return nn; });
    if ((al_equal(lang, "go") || al_equal(lang, "swift") || al_equal(lang, "kotlin")) &&
      al_is_pair(init) &&
      (al_eq(al_head(init), al_sym("+")) ||
        al_eq(al_head(init), al_sym("-")) ||
        al_eq(al_head(init), al_sym("*"))) &&
      al_is_null(raw)) {
      return xar_t18_unsupported("optional binding with erased numeric operands", lang);
    } else {
      const auto lhs = [&]() -> AlVal {
        if (al_truthy(rust_opt)) {
          return al_list(
            g,
            al_if(al_truthy(xar_ty_opt_p(xar_canon_or_nil_ty(raw_base))), [&]() { return raw_base; }, [&]() { return al_list(al_sym("?"), raw_base); })
          );
        } else if (al_is_null(val) && al_equal(lang, "go")) {
          return al_list(g, al_sym("any"));
        } else {
          return g;
        }
      }();
      return xar_t18_let(
        al_list(al_list(lhs, val)),
        xar_t18_some_loop(
          al_tail(bs),
          yes,
          no,
          g,
          al_cons(al_list(name, bound), xar_t18_some_shadow(name, names)),
          al_put(used, al_str(g), true),
          al_put(index, al_cat("value:", al_str(name)), ty),
          lang
        )
      );
    }
  }
}

/// Translate optional binding and match binding before ordinary renderer analysis.
// local
[[nodiscard]] AlVal xar_t18_binding(auto e, auto aliases, AlMap used, std::string lang) {
  const auto h = al_head(e);
  const auto n = xar_proper_list_len(e);
  const auto if_p = (al_eq(h, al_sym("if-match")) || al_eq(h, al_sym("if-some")));
  if (al_eq(h, al_sym("if-match")) || al_eq(h, al_sym("when-match"))) {
    if ((n < int64_t{4}) || (al_truthy(if_p) && (n > int64_t{5}))) {
      throw std::runtime_error(al_str((al_truthy(if_p) ? "if-match: expected (if-match pattern expr then [else])" : "when-match: expected (when-match pattern expr body ...)")));
    } else {
      const auto yes = al_if(al_truthy(if_p), [&]() { return al_nth(int64_t{3}, e); }, [&]() { return xar_t18_body(al_tail(al_tail(al_tail(e)))); });
      const auto no = al_if((al_truthy(if_p) && (n == int64_t{5})), [&]() { return al_nth(int64_t{4}, e); }, [&]() { return nullptr; });
      const auto m = al_list(
        al_sym("match"),
        al_nth(int64_t{2}, e),
        al_list(al_head(al_tail(e)), yes),
        al_list(al_sym("_"), no)
      );
      if (xar_t18_clauses_p(al_tail(al_tail(m)))) {
        return xar_t18_match(m, aliases, used, lang);
      } else {
        return m;
      }
    }
  } else {
    const auto arg = al_head(al_tail(e));
    const auto bs = al_if((al_is_pair(arg) && al_is_pair(al_head(arg))), [&]() { return arg; }, [&]() { return al_list(arg); });
    if ((n < int64_t{3}) || (!xar_t18_some_bindings_p(bs))) {
      throw std::runtime_error(al_str(al_cat(al_str(h), ": expected (var expr) or ((var expr) ...) with valid variable symbols")));
    } else if (al_truthy(if_p) && (n > int64_t{4})) {
      throw std::runtime_error(al_str("if-some: expected at most 1 else expression"));
    } else {
      return xar_t18_some_loop(
        bs,
        al_if(al_truthy(if_p), [&]() { return al_nth(int64_t{2}, e); }, [&]() { return xar_t18_body(al_tail(al_tail(e))); }),
        al_if((al_truthy(if_p) && (n == int64_t{4})), [&]() { return al_nth(int64_t{3}, e); }, [&]() { return nullptr; }),
        nullptr,
        nullptr,
        used,
        al_narrow<AlMap>(aliases),
        lang
      );
    }
  }
}

/// Detect a rewrite opportunity without allocating new list spines for existing programs.
// local
[[nodiscard]] bool xar_t18_present_p(auto e, AlMap index) {
  return (al_is_pair(e) &&
    (!(al_eq(al_head(e), al_sym("quote")) || al_eq(al_head(e), al_sym("quasiquote")))) &&
    (xar_t18_binding_p(al_head(e)) ||
      xar_t18_match_p(e, index) ||
      (al_eq(al_head(e), al_sym("recv-match")) && xar_t18_clauses_p(al_tail(e))) ||
      xar_t18_present_p(al_head(e), index) ||
      xar_t18_present_p(al_tail(e), index)));
}

/// Recognize source shadowing before a native record field is assigned a host type.
// local
[[nodiscard]] AlMap xar_t18_let_types(auto bs, AlMap outer, AlMap index, auto sequential) {
  if (!al_is_pair(bs)) {
    return index;
  } else {
    const auto b = al_head(bs);
    const auto lhs = al_if(al_is_pair(b), [&]() { return al_head(b); }, [&]() { return b; });
    const auto name = al_if(al_is_pair(lhs), [&]() { return al_head(lhs); }, [&]() { return lhs; });
    const auto rhs = al_if(al_is_pair(b), [&]() { return al_head(al_tail(b)); }, [&]() { return nullptr; });
    const auto ty = al_if(al_is_pair(lhs), [&]() { return al_head(al_tail(lhs)); }, [&]() { return xar_t18_value_type(rhs, outer); });
    const auto next = al_if(al_is_sym(name), [&]() { return al_put(index, al_cat("value:", al_str(name)), ty); }, [&]() { return index; });
    return xar_t18_let_types(
      al_tail(bs),
      al_if(al_truthy(sequential), [&]() { return next; }, [&]() { return outer; }),
      next,
      sequential
    );
  }
}

/// Walk an argument or form sequence without interpreting its spine as a call.
// local
[[nodiscard]] AlVal xar_t18_walk_list(auto xs, AlMap index, AlMap used, std::string lang) {
  if (!al_is_pair(xs)) {
    return xs;
  } else {
    const auto hd = xar_t18_walk(al_head(xs), index, used, lang);
    const auto tl = xar_t18_walk_list(al_tail(xs), index, used, lang);
    if (al_eq(hd, al_head(xs)) && al_eq(tl, al_tail(xs))) {
      return xs;
    } else {
      return al_cons(hd, tl);
    }
  }
}

/// Only the expression side of a let binder may contain a Wave-T18 call; thread sequential types for let*.
// local
[[nodiscard]] AlVal xar_t18_walk_bindings(auto bs, AlMap index, AlMap used, std::string lang, auto sequential) {
  if (!al_is_pair(bs)) {
    return bs;
  } else {
    const auto b = al_head(bs);
    const auto wb = al_if(al_is_pair(b), [&]() { return al_cons(al_head(b), xar_t18_walk_list(al_tail(b), index, used, lang)); }, [&]() { return b; });
    const auto next = al_if(al_truthy(sequential), [&]() { return xar_t18_let_types(al_list(b), index, index, true); }, [&]() { return index; });
    return al_cons(wb, xar_t18_walk_bindings(al_tail(bs), next, used, lang, sequential));
  }
}

/// Clear outer type declarations shadowed by a generic function, trait, or parameterized impl's type parameters.
// local
[[nodiscard]] AlMap xar_t18_clear_tparams(auto tps, AlMap index) {
  if ((!al_is_pair(tps)) || al_eq(al_head(tps), al_sym(":where"))) {
    return index;
  } else {
    const auto tp = al_head(tps);
    const auto tn = al_if(al_is_pair(tp), [&]() { return al_head(tp); }, [&]() { return tp; });
    return xar_t18_clear_tparams(
      al_tail(tps),
      al_if((al_is_sym(tn) && (!al_is_null(tn)) && (!(al_string_eq_at(al_str(tn), int64_t{0}, "!")))), [&]() { return xar_t18_clear_type_keys(index, tn); }, [&]() { return index; })
    );
  }
}

/// Clear outer value-type bindings shadowed by a list of match sub-patterns, including dotted tails.
// local
[[nodiscard]] AlMap xar_t18_clear_pat_list(auto ps, AlMap index) {
  if (al_is_null(ps)) {
    return index;
  } else if (al_is_pair(ps)) {
    return xar_t18_clear_pat_list(al_tail(ps), xar_t18_clear_pat_binders(al_head(ps), index));
  } else {
    return xar_t18_clear_pat_binders(ps, index);
  }
}

/// Clear outer value-type bindings shadowed by `(record ...)` pattern fields (puns, required, and optional).
// local
[[nodiscard]] AlMap xar_t18_clear_rec_binders(auto fs, AlMap index) {
  if (!al_is_pair(fs)) {
    return index;
  } else {
    const auto f = al_head(fs);
    return xar_t18_clear_rec_binders(
      al_tail(fs),
      [&]() -> AlVal {
        if (al_eq(f, al_sym("&open"))) {
          return index;
        } else if (al_is_sym(f) &&
          (al_len(al_str(f)) > int64_t{1}) &&
          al_string_eq_at(al_str(f), int64_t{0}, ":")) {
          return xar_t18_clear_pat_binders(
            al_sym(al_sub(al_str(f), int64_t{1}, al_len(al_str(f)))),
            index
          );
        } else if (al_is_pair(f)) {
          const auto n = xar_proper_list_len(f);
          const auto k = al_head(f);
          const auto ks = al_if(al_is_sym(k), [&]() { return al_str(k); }, [&]() { return ""; });
          const auto opt = (al_is_pair(al_tail(f)) && al_eq(al_head(al_tail(f)), al_sym(":opt")));
          if ((n == int64_t{1}) && (al_len(ks) > int64_t{1}) && al_string_eq_at(ks, int64_t{0}, ":")) {
            return xar_t18_clear_pat_binders(al_sym(al_sub(ks, int64_t{1}, al_len(ks))), index);
          } else if (al_truthy(opt) && al_is_pair(al_tail(al_tail(f)))) {
            return xar_t18_clear_pat_binders(al_nth(int64_t{2}, f), index);
          } else if ((!al_truthy(opt)) && al_is_pair(al_tail(f))) {
            return xar_t18_clear_pat_binders(al_head(al_tail(f)), index);
          } else {
            return index;
          }
        } else {
          return index;
        }
      }()
    );
  }
}

/// Clear outer value-type bindings shadowed by any variable binder introduced in match pattern `pat`.
// local
[[nodiscard]] AlMap xar_t18_clear_pat_binders(auto pat, AlMap index) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_f64(pat) || al_is_str(pat)) {
    return index;
  } else if (al_is_sym(pat)) {
    const auto s = al_str(pat);
    if (al_equal(s, "_") ||
      al_equal(s, "else") ||
      al_equal(s, "nil") ||
      al_equal(s, "t") ||
      al_equal(s, "&rest") ||
      al_equal(s, "&open") ||
      al_string_eq_at(s, int64_t{0}, ":")) {
      return index;
    } else {
      return al_put(index, al_cat("value:", s), nullptr);
    }
  } else if (!al_is_pair(pat)) {
    return index;
  } else if (al_is_sym(al_head(pat))) {
    const auto h = al_head(pat);
    if (al_eq(h, al_sym("quote")) || al_eq(h, al_sym("quasiquote"))) {
      return index;
    } else if (al_eq(h, al_sym(":"))) {
      if (al_is_pair(al_tail(pat))) {
        return xar_t18_clear_pat_binders(al_head(al_tail(pat)), index);
      } else {
        return index;
      }
    } else if (al_eq(h, al_sym("record"))) {
      return xar_t18_clear_rec_binders(al_tail(pat), index);
    } else {
      return xar_t18_clear_pat_list(al_tail(pat), index);
    }
  } else {
    return xar_t18_clear_pat_list(pat, index);
  }
}

/// Walk match/case/recv-match clauses; clear pattern binders before guard/body except for datum `case`.
// local
[[nodiscard]] AlVal xar_t18_walk_clauses(auto cs, AlMap index, AlMap used, std::string lang, bool bind_p) {
  if (!al_is_pair(cs)) {
    return cs;
  } else {
    const auto c = al_head(cs);
    return al_cons([&]() -> AlVal {
      if (al_is_pair(c)) {
        const auto inner = al_if(bind_p, [&]() { return xar_t18_clear_pat_binders(al_head(c), index); }, [&]() { return index; });
        return al_cons(al_head(c), xar_t18_walk_list(al_tail(c), inner, used, lang));
      } else {
        return c;
      }
    }(), xar_t18_walk_clauses(al_tail(cs), index, used, lang, bind_p));
  }
}

/// Reattach two fixed syntax fields in front of an already-walked tail.
// local
[[nodiscard]] AlVal xar_t18_list2(auto a, auto b, auto tail) {
  return al_cons(a, al_cons(b, tail));
}

/// Reattach a function's head, name and parameter list without interpreting declarations as calls.
// local
[[nodiscard]] AlVal xar_t18_list3(auto a, auto b, auto c, auto tail) {
  return al_cons(a, al_cons(b, al_cons(c, tail)));
}

/// Validate original thread steps before lowering a reserved binding head to an ordinary let.
// local
[[nodiscard]] AlVal xar_t18_check_thread(auto steps) {
  if (!al_is_pair(steps)) {
    return true;
  } else {
    const auto s = al_head(steps);
    const auto head = al_if(al_is_pair(s), [&]() { return al_head(s); }, [&]() { return s; });
    if (xar_t18_binding_p(head)) {
      throw std::runtime_error(al_str(al_cat("Invalid ->> step: ", al_format_sexp(s))));
    } else {
      return xar_t18_check_thread(al_tail(steps));
    }
  }
}

/// Rewrite actual expression positions and preserve untouched quoting, signatures and patterns.
// local
[[nodiscard]] AlVal xar_t18_walk(auto e, AlMap index, AlMap used, std::string lang) {
  if (!(xar_t18_present_p(e, index))) {
    return e;
  } else {
    const auto h = al_head(e);
    if (xar_t18_binding_p(h)) {
      return xar_t18_walk(xar_t18_binding(e, index, used, lang), index, used, lang);
    } else if (xar_t18_match_p(e, index)) {
      return xar_t18_walk(xar_t18_match(e, index, used, lang), index, used, lang);
    } else if (al_eq(h, al_sym("recv-match")) && xar_t18_clauses_p(al_tail(e))) {
      return xar_t18_unsupported("Wave-T18 recv-match pattern", lang);
    } else if (al_eq(h, al_sym("->>"))) {
      (void)(xar_t18_check_thread(al_tail(al_tail(e))));
      return xar_t18_walk_list(e, index, used, lang);
    } else if (al_eq(h, al_sym("recv-match"))) {
      return al_cons(h, xar_t18_walk_clauses(al_tail(e), index, used, lang, true));
    } else if (al_eq(h, al_sym("match"))) {
      return xar_t18_list2(
        h,
        xar_t18_walk(al_head(al_tail(e)), index, used, lang),
        xar_t18_walk_clauses(al_tail(al_tail(e)), index, used, lang, true)
      );
    } else if (al_eq(h, al_sym("case"))) {
      return xar_t18_list2(
        h,
        xar_t18_walk(al_head(al_tail(e)), index, used, lang),
        xar_t18_walk_clauses(al_tail(al_tail(e)), index, used, lang, false)
      );
    } else if (al_eq(h, al_sym("module"))) {
      const auto inside = xar_t18_aliases(al_tail(al_tail(e)), index);
      return xar_t18_list2(
        h,
        al_head(al_tail(e)),
        xar_t18_walk_list(al_tail(al_tail(e)), inside, used, lang)
      );
    } else if (al_eq(h, al_sym("impl"))) {
      if (al_truthy(xar_t15_param_impl_p(e))) {
        const auto scoped = xar_t18_clear_tparams(xar_impl_cons(e), index);
        return xar_t18_list3(
          h,
          al_head(al_tail(e)),
          al_nth(int64_t{2}, e),
          xar_t18_walk_list(al_tail(al_tail(al_tail(e))), scoped, used, lang)
        );
      } else {
        return xar_t18_list2(
          h,
          al_head(al_tail(e)),
          xar_t18_walk_list(al_tail(al_tail(e)), index, used, lang)
        );
      }
    } else if (al_eq(h, al_sym("trait"))) {
      const auto hdr = al_head(al_tail(e));
      const auto scoped = al_if(al_is_pair(hdr), [&]() { return xar_t18_clear_tparams(al_tail(hdr), index); }, [&]() { return index; });
      return xar_t18_list2(h, hdr, xar_t18_walk_list(al_tail(al_tail(e)), scoped, used, lang));
    } else if (al_eq(h, al_sym("type")) ||
      al_eq(h, al_sym("struct")) ||
      al_eq(h, al_sym("defstruct")) ||
      al_eq(h, al_sym("data")) ||
      al_eq(h, al_sym("newtype")) ||
      al_eq(h, al_sym("import")) ||
      al_eq(h, al_sym("export"))) {
      return e;
    } else if (al_eq(h, al_sym("def")) ||
      al_eq(h, al_sym("def-")) ||
      al_eq(h, al_sym("defun")) ||
      al_eq(h, al_sym("defun-local")) ||
      al_eq(h, al_sym("defmacro"))) {
      const auto hdr = al_head(al_tail(e));
      const auto params = al_nth(int64_t{2}, e);
      const auto scoped = al_if(al_is_pair(hdr), [&]() { return xar_t18_clear_tparams(al_tail(hdr), index); }, [&]() { return index; });
      return xar_t18_list3(
        h,
        hdr,
        params,
        xar_t18_walk_list(
          al_tail(al_tail(al_tail(e))),
          xar_t18_parameters(params, scoped),
          used,
          lang
        )
      );
    } else if (al_eq(h, al_sym("lambda"))) {
      return xar_t18_list2(
        h,
        al_head(al_tail(e)),
        xar_t18_walk_list(
          al_tail(al_tail(e)),
          xar_t18_parameters(al_head(al_tail(e)), index),
          used,
          lang
        )
      );
    } else if (al_eq(h, al_sym("let")) || al_eq(h, al_sym("let*")) || al_eq(h, al_sym("par-let"))) {
      const auto bs = al_head(al_tail(e));
      const auto star = al_eq(h, al_sym("let*"));
      const auto inner = xar_t18_let_types(bs, index, index, star);
      return xar_t18_list2(
        h,
        xar_t18_walk_bindings(bs, index, used, lang, star),
        xar_t18_walk_list(al_tail(al_tail(e)), inner, used, lang)
      );
    } else if (al_eq(h, al_sym("mv-let")) || al_eq(h, al_sym("bind"))) {
      return xar_t18_list3(
        h,
        al_head(al_tail(e)),
        xar_t18_walk(al_nth(int64_t{2}, e), index, used, lang),
        xar_t18_walk_list(
          al_tail(al_tail(al_tail(e))),
          xar_t18_parameters(al_head(al_tail(e)), index),
          used,
          lang
        )
      );
    } else {
      return xar_t18_walk_list(e, index, used, lang);
    }
  }
}

/// Lower Wave-T18 forms before the established match and target-specific analyses.
[[nodiscard]] AlVal xar_t18_forms(auto forms, std::string lang) {
  if (al_equal(lang, "compact")) {
    return forms;
  } else {
    const auto index = xar_t18_aliases(forms, {});
    if (!(xar_t18_present_p(forms, index))) {
      return forms;
    } else {
      return xar_t18_walk_list(forms, index, xar_thread_used_loop(al_list(forms), AlMap{}), lang);
    }
  }
}

/// Identify internal-only target operations emitted by match lowering.
[[nodiscard]] bool xar_t18_marker_p(auto e) {
  return (al_is_pair(e) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_head(e);
      return ((al_eq(h, al_sym("__xar_t18_kind")) ||
          al_eq(h, al_sym("__xar_t18_as")) ||
          al_eq(h, al_sym("__xar_t18_sym_kind")) ||
          al_eq(h, al_sym("__xar_t18_sym_as")) ||
          al_eq(h, al_sym("__xar_t18_map_has")) ||
          al_eq(h, al_sym("__xar_t18_map_get")) ||
          al_eq(h, al_sym("__xar_t18_map_get_req")) ||
          al_eq(h, al_sym("__xar_t18_map_size")) ||
          al_eq(h, al_sym("__xar_t18_failure")) ||
          al_eq(h, al_sym("__xar_t18_nominal")) ||
          al_eq(h, al_sym("__xar_t18_field")) ||
          al_eq(h, al_sym("__xar_t18_equal")) ||
          al_eq(h, al_sym("__xar_t18_exact")) ||
          al_eq(h, al_sym("__xar_t18_nonnil")) ||
          al_eq(h, al_sym("__xar_t18_rs_some"))) &&
        xar_t18_sealed_p(al_tail(e)));
    }()));
}

/// Let host condition emitters consume raw predicates without Alien truth conversion.
[[nodiscard]] bool xar_t18_predicate_p(auto e) {
  return (xar_t18_marker_p(e) &&
    (al_eq(al_head(e), al_sym("__xar_t18_kind")) ||
      al_eq(al_head(e), al_sym("__xar_t18_sym_kind")) ||
      al_eq(al_head(e), al_sym("__xar_t18_map_has")) ||
      al_eq(al_head(e), al_sym("__xar_t18_nominal")) ||
      al_eq(al_head(e), al_sym("__xar_t18_equal")) ||
      al_eq(al_head(e), al_sym("__xar_t18_exact"))));
}

/// Dispatch subexpressions through the target's existing lexical and type environment.
[[nodiscard]] std::string xar_t18_render_operand(auto expr, auto env, auto stbl, std::string lang) {
  if (al_equal(lang, "go")) {
    return xar_go_render_expr(expr, env, stbl);
  } else if (al_equal(lang, "cpp")) {
    return xar_cpp_render_expr(expr, env, stbl);
  } else if (al_equal(lang, "swift")) {
    return xar_sw_render_expr(expr, env, stbl);
  } else if (al_equal(lang, "kotlin")) {
    return xar_kt_render_expr(expr, env, stbl);
  } else if (al_equal(lang, "erl")) {
    const auto [s, _used] = xar_erl_expr(expr, env, stbl, nullptr, int64_t{0});
    return s;
  } else {
    return xar_render_expr(expr, env, stbl, lang);
  }
}

/// Emit Python kind tests, never confusing the host bool subclass with Alien integers.
// local
[[nodiscard]] std::string xar_t18_py_kind(auto ty, std::string v) {
  if (al_is_null(ty)) {
    return al_cat("(", v, " is None)");
  } else if (al_eq(ty, al_sym("i64")) || al_eq(ty, al_sym("fixnum"))) {
    return al_cat("(type(", v, ") is int and -(1 << 60) <= ", v, " < (1 << 60))");
  } else if (al_eq(ty, al_sym("int"))) {
    return al_cat("(type(", v, ") is int)");
  } else if (al_eq(ty, al_sym("f64"))) {
    return al_cat("(type(", v, ") is float)");
  } else if (al_eq(ty, al_sym("num"))) {
    return al_cat("(type(", v, ") in (int, float))");
  } else if (al_eq(ty, al_sym("str"))) {
    return al_cat("(isinstance(", v, ", str))");
  } else if (al_eq(ty, al_sym("bool"))) {
    return al_cat("(", v, " is True or ", v, " is None)");
  } else if (al_eq(ty, al_sym("sym"))) {
    return al_cat("(", v, " is True or type(", v, ") is type(sym(\"t\")))");
  } else if (al_eq(ty, al_sym("map"))) {
    return al_cat("(isinstance(", v, ", dict))");
  } else if (al_eq(ty, al_sym("fn"))) {
    return al_cat("callable(", v, ")");
  } else {
    return xar_t18_unsupported(al_cat("type pattern ", al_format_sexp(ty)), "py");
  }
}

/// Emit JS and TS kind tests using their exact BigInt representation.
// local
[[nodiscard]] std::string xar_t18_js_kind(auto ty, std::string v, std::string lang) {
  if (al_is_null(ty)) {
    return al_cat("(", v, " === null)");
  } else if (al_eq(ty, al_sym("i64")) || al_eq(ty, al_sym("fixnum"))) {
    return al_cat("(typeof ", v, " === \"bigint\" && ", v, " >= -(1n << 60n) && ", v, " < (1n << 60n))");
  } else if (al_eq(ty, al_sym("int"))) {
    return al_cat("(typeof ", v, " === \"bigint\")");
  } else if (al_eq(ty, al_sym("f64"))) {
    return al_cat("(typeof ", v, " === \"number\")");
  } else if (al_eq(ty, al_sym("num"))) {
    return al_cat("(typeof ", v, " === \"bigint\" || typeof ", v, " === \"number\")");
  } else if (al_eq(ty, al_sym("str"))) {
    return al_cat("(typeof ", v, " === \"string\")");
  } else if (al_eq(ty, al_sym("sym"))) {
    return al_cat("(", v, " === true || typeof ", v, " === \"symbol\")");
  } else if (al_eq(ty, al_sym("bool"))) {
    return al_cat("(", v, " === true || ", v, " === null)");
  } else if (al_eq(ty, al_sym("map"))) {
    return al_cat("(", v, " instanceof Map)");
  } else if (al_eq(ty, al_sym("fn"))) {
    return al_cat("(typeof ", v, " === \"function\")");
  } else {
    return xar_t18_unsupported(al_cat("type pattern ", al_format_sexp(ty)), lang);
  }
}

/// Keep ordinary Alien symbols named true/false disjoint from BEAM's boolean atoms.
[[nodiscard]] std::string xar_t18_erl_symbol_spelling(std::string raw) {
  const auto prefix = "$alien:sym:";
  if (al_equal(raw, "true") ||
    al_equal(raw, "false") ||
    al_string_eq_at(raw, int64_t{0}, prefix)) {
    return al_cat(prefix, raw);
  } else {
    return raw;
  }
}

/// Emit BEAM predicates, keeping nil separate from strict symbols and integers.
// local
[[nodiscard]] std::string xar_t18_erl_kind(auto ty, std::string v) {
  if (al_is_null(ty)) {
    return al_cat("(", v, " =:= nil orelse ", v, " =:= false)");
  } else if (al_eq(ty, al_sym("i64")) || al_eq(ty, al_sym("fixnum"))) {
    return al_cat("(is_integer(", v, ") andalso ", v, " >= -(1 bsl 60) andalso ", v, " < (1 bsl 60))");
  } else if (al_eq(ty, al_sym("int"))) {
    return al_cat("is_integer(", v, ")");
  } else if (al_eq(ty, al_sym("f64"))) {
    return al_cat("is_float(", v, ")");
  } else if (al_eq(ty, al_sym("num"))) {
    return al_cat("is_number(", v, ")");
  } else if (al_eq(ty, al_sym("sym"))) {
    return al_cat("(is_atom(", v, ") andalso ", v, " =/= nil andalso ", v, " =/= false)");
  } else if (al_eq(ty, al_sym("bool"))) {
    return al_cat("(", v, " =:= nil orelse ", v, " =:= false orelse ", v, " =:= true)");
  } else if (al_eq(ty, al_sym("map"))) {
    return al_cat("is_map(", v, ")");
  } else if (al_eq(ty, al_sym("fn"))) {
    return al_cat("is_function(", v, ")");
  } else if (al_eq(ty, al_sym("pid"))) {
    return al_cat("is_pid(", v, ")");
  } else {
    return xar_t18_unsupported(al_cat("type pattern ", al_format_sexp(ty)), "erl");
  }
}

/// Render primitive operations on a dynamic host value, using membership independently of nil.
// local
[[nodiscard]] std::string xar_t18_dynamic_expr(auto e, auto env, auto stbl, std::string lang) {
  const auto h = al_head(e);
  const auto py = al_equal(lang, "py");
  const auto erl = al_equal(lang, "erl");
  const auto kind = (al_eq(h, al_sym("__xar_t18_kind")) || al_eq(h, al_sym("__xar_t18_as")));
  const auto v = xar_t18_render_operand(
    al_if(al_truthy(kind), [&]() { return al_nth(int64_t{2}, e); }, [&]() { return al_head(al_tail(e)); }),
    env,
    stbl,
    lang
  );
  if (al_eq(h, al_sym("__xar_t18_failure"))) {
    if (al_truthy(py)) {
      return "raise_err(\"Match failure\")";
    } else if (al_truthy(erl)) {
      return "erlang:error(match_failure)";
    } else {
      return "(() => { throw new Error(\"Match failure\"); })()";
    }
  } else if (al_eq(h, al_sym("__xar_t18_as"))) {
    if (al_equal(lang, "ts")) {
      const auto ty = al_head(al_tail(e));
      return al_cat("(", v, " as ", [&]() -> AlVal {
        if (al_eq(ty, al_sym("str"))) {
          return "string";
        } else if (al_eq(ty, al_sym("f64"))) {
          return "number";
        } else {
          return "bigint";
        }
      }(), ")");
    } else {
      return v;
    }
  } else if (al_eq(h, al_sym("__xar_t18_kind"))) {
    if (al_truthy(py)) {
      return xar_t18_py_kind(al_head(al_tail(e)), v);
    } else if (al_truthy(erl)) {
      return xar_t18_erl_kind(al_head(al_tail(e)), v);
    } else {
      return xar_t18_js_kind(al_head(al_tail(e)), v, lang);
    }
  } else if (al_eq(h, al_sym("__xar_t18_map_size"))) {
    if (al_truthy(py)) {
      return al_cat("len(", v, ")");
    } else if (al_truthy(erl)) {
      return al_cat("map_size(", v, ")");
    } else {
      return al_cat("BigInt((", v, ").size)");
    }
  } else {
    const auto k = xar_t18_render_operand(al_nth(int64_t{2}, e), env, stbl, lang);
    if (al_eq(h, al_sym("__xar_t18_map_has"))) {
      if (al_truthy(py)) {
        return al_cat("(", k, " in ", v, ")");
      } else if (al_truthy(erl)) {
        return al_cat("is_map_key(", k, ", ", v, ")");
      } else {
        return al_cat("(", v, ").has(", k, ")");
      }
    } else if (al_truthy(py)) {
      return al_cat("(", v, ").get(", k, ")");
    } else if (al_truthy(erl)) {
      return al_cat("maps:get(", k, ", ", v, ", nil)");
    } else {
      return al_cat("((", v, ").get(", k, ") ?\? null)");
    }
  }
}

/// Check a nominal constructor using the same tag/header representation as the existing match emitter.
// local
[[nodiscard]] std::string xar_t18_nominal_expr(auto e, auto env, auto stbl, std::string lang) {
  const auto name = al_str(al_head(al_tail(e)));
  const auto v = xar_t18_render_operand(al_nth(int64_t{2}, e), env, stbl, lang);
  if (al_equal(lang, "erl")) {
    const auto [ak, _bk, member, _mod] = xar_resolve_adt_var(name, env, stbl);
    if (al_truthy(ak)) {
      return al_cat("(is_tuple(", v, ") andalso tuple_size(", v, ") > 0 andalso element(1, ", v, ") =:= ", xar_erl_adt_tag(member, xar_erl_env_kw(env)), ")");
    } else {
      return al_cat("is_record(", v, ", ", xar_erl_struct_rec_name(name, env, stbl), ", ", al_str(al_fx_add(int64_t{1}, xar_proper_list_len(xar_stbl_get_fields_in(name, env, stbl)))), ")");
    }
  } else if (al_equal(lang, "py") || al_equal(lang, "js") || al_equal(lang, "ts")) {
    return xar_pjtr_m_pat_struct_in(name, nullptr, nullptr, v, env, stbl, lang);
  } else {
    return xar_t18_unsupported(al_cat("nominal type pattern ", name), lang);
  }
}

/// Select a known nominal field only after the enclosing header predicate has succeeded.
// local
[[nodiscard]] std::string xar_t18_field_expr(auto e, auto env, auto stbl, std::string lang) {
  const auto name = al_str(al_head(al_tail(e)));
  const auto v = xar_t18_render_operand(al_nth(int64_t{2}, e), env, stbl, lang);
  const auto i = al_nth(int64_t{3}, e);
  const auto fs = xar_stbl_get_fields_in(name, env, stbl);
  if ((!al_truthy(fixnump(i))) || (i < int64_t{0}) || (i >= xar_proper_list_len(fs))) {
    return xar_t18_unsupported(al_cat("nominal pattern field of ", name), lang);
  } else if (al_equal(lang, "erl")) {
    return al_cat("element(", al_str(al_fx_add(i, int64_t{2})), ", ", v, ")");
  } else if (al_equal(lang, "py") || al_equal(lang, "js") || al_equal(lang, "ts")) {
    const auto f = xar_sanitize_ident(al_str(al_nth(i, fs)), lang, xar_stbl_kw(stbl, lang));
    return al_cat("(", al_if(al_equal(lang, "ts"), [&]() { return al_cat("(", v, " as any)"); }, [&]() { return v; }), ").", f);
  } else {
    return xar_t18_unsupported(al_cat("nested nominal pattern ", name), lang);
  }
}

/// Render structural equality directly, avoiding lexical shadowing by source names.
// local
[[nodiscard]] std::string xar_t18_equal_expr(auto e, auto env, auto stbl, std::string lang) {
  const auto a = xar_t18_render_operand(al_head(al_tail(e)), env, stbl, lang);
  const auto b = xar_t18_render_operand(al_nth(int64_t{2}, e), env, stbl, lang);
  if (al_equal(lang, "py")) {
    return al_cat("(al_equal(", a, ", ", b, ") is True)");
  } else if (al_equal(lang, "js") || al_equal(lang, "ts")) {
    return al_cat("(al_equal(", a, ", ", b, ") === true)");
  } else if (al_equal(lang, "erl")) {
    return al_cat("(", a, " =:= ", b, ")");
  } else if (al_equal(lang, "go")) {
    if (al_truthy(fixnump(al_nth(int64_t{2}, e)))) {
      return al_cat("func(v any) bool { switch n := v.(type) { case int64: return n == int64(", b, "); ", "case int: return int64(n) == int64(", b, "); case *int64: return n != nil && *n == int64(", b, "); ", "default: return false } }(", a, ")");
    } else {
      return al_cat("alEqual(", a, ", ", b, ")");
    }
  } else if (al_equal(lang, "cpp")) {
    return al_cat("al_equal(", a, ", ", b, ")");
  } else if (al_equal(lang, "kotlin")) {
    return al_cat("((", a, " as Any?) == (", b, " as Any?))");
  } else if (al_equal(lang, "swift")) {
    return al_cat("({ (x: Any?, y: Any?) -> Bool in ", "guard let x = x, let y = y else { return x == nil && y == nil }; ", "func integer(_ v: Any) -> Int64? { if type(of: v) == Int64.self { return v as? Int64 }; ", "if type(of: v) == Int.self, let i = v as? Int { return Int64(i) }; return nil }; ", "if let a = integer(x), let b = integer(y) { return a == b }; ", "guard type(of: x) == type(of: y), let a = x as? AnyHashable, let b = y as? AnyHashable ", "else { return false }; return a == b })(", a, ", ", b, ")");
  } else if (al_equal(lang, "rust")) {
    const auto cls = xar_t18_st_rs_classify(
      xar_t18_st_rs_infer_op(al_head(al_tail(e)), env, stbl),
      env,
      stbl
    );
    if (al_eq(al_at_c<0>(cls), al_sym("opt"))) {
      return al_cat("(", a, ").as_ref().map_or(false, |v| *v == ", b, ")");
    } else {
      return al_cat("(", a, " == ", b, ")");
    }
  } else {
    return al_cat("(", a, " == ", b, ")");
  }
}

/// Compute closedness using native size and host integer counts, not source operators.
// local
[[nodiscard]] std::string xar_t18_exact_expr(auto e, auto env, auto stbl, std::string lang) {
  const auto size = xar_t18_expr(
    xar_t18_op(al_sym("__xar_t18_map_size"), {al_head(al_tail(e))}),
    env,
    stbl,
    lang
  );
  const auto parts = xar_t18_exact_parts(al_tail(al_tail(e)), env, stbl, lang, nullptr);
  const auto zero = [&]() -> AlVal {
    if (al_equal(lang, "js") || al_equal(lang, "ts")) {
      return "0n";
    } else if (al_equal(lang, "kotlin")) {
      return "0L";
    } else {
      return "0";
    }
  }();
  return al_cat("(", size, [&]() -> AlVal {
    if (al_equal(lang, "erl")) {
      return " =:= ";
    } else if (al_equal(lang, "js") || al_equal(lang, "ts")) {
      return " === ";
    } else {
      return " == ";
    }
  }(), al_if(al_is_null(parts), [&]() { return zero; }, [&]() { return al_cat("(", al_string_join(parts, " + "), ")"); }), ")");
}

/// Render one count contribution in the same host integer type as the map size.
// local
[[nodiscard]] std::string xar_t18_exact_part(auto x, auto env, auto stbl, std::string lang) {
  if (al_equal(lang, "go") && al_is_pair(x) && al_eq(al_head(x), al_sym("if"))) {
    return al_cat("func() int { if ", xar_go_render_cond(al_head(al_tail(x)), env, stbl), " { return 1 }; return 0 }()");
  } else if (al_equal(lang, "erl")) {
    return al_cat("(", xar_t18_render_operand(x, env, stbl, lang), ")");
  } else {
    return al_cat("(", xar_t18_render_operand(x, env, stbl, lang), ")");
  }
}

/// Render the count contributions (each exactly zero or one) in the host numeral convention.
// local
[[nodiscard]] AlVal xar_t18_exact_parts(auto xs, auto env, auto stbl, std::string lang, auto acc) {
  if (al_is_null(xs) || al_is_map(al_head(xs))) {
    return al_reverse(acc);
  } else {
    return xar_t18_exact_parts(
      al_tail(xs),
      env,
      stbl,
      lang,
      al_cons(xar_t18_exact_part(al_head(xs), env, stbl, lang), acc)
    );
  }
}

/// Remember source types inherited by generated Go lets so pointer-backed optionals can be unwrapped.
[[nodiscard]] AlVal xar_t18_go_let_type(auto name, auto rhs, auto env, auto stbl) {
  if (al_is_sym(name) &&
    al_string_eq_at(al_str(name), int64_t{0}, "__xar_t18_tmp") &&
    al_is_sym(rhs) &&
    (!al_is_null(stbl))) {
    return al_get(stbl, al_cat("__go_ltype_", xar_go_env_lookup(al_str(rhs), env, stbl)));
  } else {
    return nullptr;
  }
}

/// Emit Swift's typed optional projection only for generated bodies that use it.
[[nodiscard]] std::string xar_t18_swift_prelude(std::string body) {
  if (al_truthy(xar_str_contains_p(body, "__alienT18Unwrap("))) {
    return "private func __alienT18Unwrap<T>(_ value: T?) -> T { value! }\n\n";
  } else {
    return "";
  }
}

/// Seed Rust host types for T18 projections, leaving unchanged functions on their existing path.
[[nodiscard]] AlVal xar_t18_rust_fn_types(std::string lang, auto body, auto bounds, auto stbl, auto params) {
  if (al_equal(lang, "rust")) {
    if (xar_t18_marker_tree_p(body)) {
      return xar_stbl_with_param_tys(al_put(stbl, "__xar_t18_rust_scope", true), params);
    } else if (al_truthy(bounds)) {
      return xar_stbl_with_param_tys(stbl, params);
    } else {
      return stbl;
    }
  } else {
    return stbl;
  }
}

/// Scope type tracking only to functions containing the lowered syntax.
// local
[[nodiscard]] bool xar_t18_marker_tree_p(auto e) {
  return (al_is_pair(e) &&
    (!(al_eq(al_head(e), al_sym("quote")))) &&
    (xar_t18_marker_p(e) ||
      xar_t18_marker_tree_p(al_head(e)) ||
      xar_t18_marker_tree_p(al_tail(e))));
}

/// Remove the host nullable wrapper, not the Alien value, once its nonnil test has succeeded.
// local
[[nodiscard]] std::string xar_t18_nonnil_expr(auto e, auto env, auto stbl, std::string lang) {
  const auto arg = al_head(al_tail(e));
  const auto v = xar_t18_render_operand(arg, env, stbl, lang);
  if (al_equal(lang, "go") && al_is_sym(arg) && (!al_is_null(stbl))) {
    const auto tgt = al_get(stbl, al_cat("__go_ltype_", v));
    if (al_is_str(tgt) && al_string_eq_at(tgt, int64_t{0}, "*")) {
      return al_cat("(*", v, ")");
    } else {
      return v;
    }
  } else if (al_equal(lang, "cpp")) {
    return al_cat("([]<typename T>(const T& x) { if constexpr (requires { x.has_value(); *x; }) return *x; else return x; })(", v, ")");
  } else if (al_equal(lang, "swift")) {
    return al_cat("__alienT18Unwrap(", v, ")");
  } else if (al_equal(lang, "kotlin")) {
    return al_cat("(", v, "!!)");
  } else if (al_equal(lang, "rust")) {
    const auto c = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(arg, env, stbl), env, stbl);
    if (al_eq(al_at_c<0>(c), al_sym("opt"))) {
      return al_cat("(", v, ").as_ref().expect(\"non-nil binding\").clone()");
    } else {
      return v;
    }
  } else {
    return v;
  }
}

/// Central marker dispatch keeps target expression emitters limited to a single thin arm.
[[nodiscard]] std::string xar_t18_expr(auto e, auto env, auto stbl, std::string lang) {
  if (al_eq(al_head(e), al_sym("__xar_t18_rs_some"))) {
    return al_cat("Some(", xar_t18_render_operand(al_head(al_tail(e)), env, stbl, lang), ")");
  } else if (al_eq(al_head(e), al_sym("__xar_t18_nonnil"))) {
    return xar_t18_nonnil_expr(e, env, stbl, lang);
  } else if (al_eq(al_head(e), al_sym("__xar_t18_equal"))) {
    return xar_t18_equal_expr(e, env, stbl, lang);
  } else if (al_eq(al_head(e), al_sym("__xar_t18_exact"))) {
    return xar_t18_exact_expr(e, env, stbl, lang);
  } else if (al_eq(al_head(e), al_sym("__xar_t18_nominal"))) {
    return xar_t18_nominal_expr(e, env, stbl, lang);
  } else if (al_eq(al_head(e), al_sym("__xar_t18_field"))) {
    return xar_t18_field_expr(e, env, stbl, lang);
  } else if (al_equal(lang, "py") ||
    al_equal(lang, "js") ||
    al_equal(lang, "ts") ||
    al_equal(lang, "erl")) {
    return xar_t18_dynamic_expr(e, env, stbl, lang);
  } else {
    return xar_t18_static_expr(e, env, stbl, lang);
  }
}

/// Normalize a type symbol to lowercase with any leading uniqueness sigil stripped, or "nil"/"".
// local
[[nodiscard]] std::string xar_t18_st_ty_name(auto ty) {
  if (al_is_null(ty)) {
    return "nil";
  } else if (al_is_sym(ty)) {
    const auto [_b, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
    return nm;
  } else {
    return "";
  }
}

/// Expand bare non-refinement type aliases before classifying a kind or narrow target.
// local
[[nodiscard]] AlVal xar_t18_st_resolve_ty(auto ty, auto env, auto stbl) {
  if (al_is_sym(ty) && (!al_is_null(ty)) && (!al_is_null(stbl))) {
    return xar_expand_ty_alias(ty, env, stbl, int64_t{8});
  } else {
    return ty;
  }
}

/// Return the canonical stbl key when `ty` names a monomorphic user struct or ADT, else nil.
// local
[[nodiscard]] AlVal xar_t18_st_mono_nominal_key(auto ty, auto env, auto stbl) {
  if (al_is_null(stbl) || (!al_is_sym(ty)) || al_is_null(ty)) {
    return nullptr;
  } else {
    const auto raw = al_str(ty);
    const auto [tmod, mem] = xar_resolve_mod_sym(raw, true, env, stbl);
    const auto key = al_if((!al_is_null(tmod)), [&]() { return al_cat(tmod, "/", al_string_downcase(mem)); }, [&]() { return al_string_downcase(raw); });
    if ((al_has(stbl, al_cat("__is_struct_", key)) || al_has(stbl, al_cat("__adt_dtag_", key))) &&
      (!(al_has(stbl, al_cat("__type_tparams_", key))))) {
      return key;
    } else {
      return nullptr;
    }
  }
}

/// Map a packed vector Alien type name to its concrete target spelling, or nil if not packed.
// local
[[nodiscard]] AlVal xar_t18_st_packed_vec_type(std::string nm, std::string lang) {
  if (al_equal(lang, "go")) {
    if (al_equal(nm, "i64-vec")) {
      return "[]int64";
    } else if (al_equal(nm, "f64-vec")) {
      return "[]float64";
    } else if (al_equal(nm, "f32-vec")) {
      return "[]float32";
    } else if (al_equal(nm, "i32-vec")) {
      return "[]int32";
    } else if (al_equal(nm, "u8-vec")) {
      return "[]uint8";
    } else {
      return nullptr;
    }
  } else if (al_equal(lang, "cpp")) {
    if (al_equal(nm, "i64-vec")) {
      return "std::vector<int64_t>";
    } else if (al_equal(nm, "f64-vec")) {
      return "std::vector<double>";
    } else if (al_equal(nm, "f32-vec")) {
      return "std::vector<float>";
    } else if (al_equal(nm, "i32-vec")) {
      return "std::vector<int32_t>";
    } else if (al_equal(nm, "u8-vec")) {
      return "std::vector<uint8_t>";
    } else {
      return nullptr;
    }
  } else if (al_equal(lang, "swift")) {
    if (al_equal(nm, "i64-vec")) {
      return "[Int64]";
    } else if (al_equal(nm, "f64-vec")) {
      return "[Double]";
    } else if (al_equal(nm, "f32-vec")) {
      return "[Float]";
    } else if (al_equal(nm, "i32-vec")) {
      return "[Int32]";
    } else if (al_equal(nm, "u8-vec")) {
      return "[UInt8]";
    } else {
      return nullptr;
    }
  } else if (al_equal(lang, "kotlin")) {
    if (al_equal(nm, "i64-vec")) {
      return "LongArray";
    } else if (al_equal(nm, "f64-vec")) {
      return "DoubleArray";
    } else if (al_equal(nm, "f32-vec")) {
      return "FloatArray";
    } else if (al_equal(nm, "i32-vec")) {
      return "IntArray";
    } else if (al_equal(nm, "u8-vec")) {
      return "ByteArray";
    } else {
      return nullptr;
    }
  } else if (al_equal(lang, "rust")) {
    if (al_equal(nm, "i64-vec")) {
      return "Vec<i64>";
    } else if (al_equal(nm, "f64-vec")) {
      return "Vec<f64>";
    } else if (al_equal(nm, "f32-vec")) {
      return "Vec<f32>";
    } else if (al_equal(nm, "i32-vec")) {
      return "Vec<i32>";
    } else if (al_equal(nm, "u8-vec")) {
      return "Vec<u8>";
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Look up the static Go local type recorded in `stbl` when `op-expr` is a tracked variable.
// local
[[nodiscard]] AlVal xar_t18_st_go_ltype(auto op_expr, auto env, auto stbl) {
  if (al_is_sym(op_expr) && (!al_is_null(stbl))) {
    const auto lt = al_get(stbl, al_cat("__go_ltype_", xar_go_env_lookup(al_str(op_expr), env, stbl)));
    if (al_is_str(lt)) {
      return xar_strip_blk_cmts(lt);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Emit a Go `nil` test handling both untyped `any` values and typed pointer optionals `*T`.
// local
[[nodiscard]] std::string xar_t18_st_go_nil_kind(auto op_expr, std::string v, auto env, auto stbl) {
  const auto lt = xar_t18_st_go_ltype(op_expr, env, stbl);
  if (al_is_str(lt) && (al_len(lt) > int64_t{1}) && (al_at_c<0>(lt) == int64_t{42})) {
    if (al_equal(lt, "*bool")) {
      return al_cat("(", v, " == nil || !*", v, ")");
    } else {
      return al_cat("(", v, " == nil)");
    }
  } else {
    return al_cat("func(x any) bool { switch p := x.(type) { ", "case nil: return true; case bool: return !p; ", "case *int64: return p == nil; case *int: return p == nil; ", "case *float64: return p == nil; case *string: return p == nil; ", "case *bool: return p == nil || !*p; case *AlSym: return p == nil; ", "case *map[any]any: return p == nil; default: return false } }(", v, ")");
  }
}

/// Emit a Go host-bool kind guard enforcing strict bool, fix61 range, and distinct `AlSym`.
// local
[[nodiscard]] std::string xar_t18_st_go_kind(auto ty0, auto op_expr, std::string v, auto env, auto stbl) {
  const auto ty = xar_t18_st_resolve_ty(ty0, env, stbl);
  const auto nm = xar_t18_st_ty_name(ty);
  const auto lt = xar_t18_st_go_ltype(op_expr, env, stbl);
  const auto pv = xar_t18_st_packed_vec_type(nm, "go");
  const auto nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
  if (al_equal(nm, "nil")) {
    return xar_t18_st_go_nil_kind(op_expr, v, env, stbl);
  } else if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
    return al_cat("func(x any) bool { switch n := x.(type) { ", "case int64: return n >= -(int64(1)<<60) && n < (int64(1)<<60); ", "case int: m := int64(n); return m >= -(int64(1)<<60) && m < (int64(1)<<60); ", "case *int64: return n != nil && *n >= -(int64(1)<<60) && *n < (int64(1)<<60); ", "default: return false } }(", v, ")");
  } else if (al_equal(nm, "int")) {
    return al_cat("func(x any) bool { switch n := x.(type) { ", "case int64, int: return true; case *int64: return n != nil; default: return false } }(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
    return al_cat("func(x any) bool { switch n := x.(type) { ", "case float64: return true; case *float64: return n != nil; default: return false } }(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "num", "number"))) {
    return al_cat("func(x any) bool { switch n := x.(type) { ", "case int64, int, float64: return true; case *int64: return n != nil; ", "case *float64: return n != nil; default: return false } }(", v, ")");
  } else if (al_equal(nm, "str") || al_equal(nm, "string")) {
    return al_cat("func(x any) bool { switch s := x.(type) { ", "case string: return true; case *string: return s != nil; default: return false } }(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
    return al_cat("func(x any) bool { switch s := x.(type) { ", "case AlSym: return true; case *AlSym: return s != nil; ", "case bool: return s; case *bool: return s != nil && *s; default: return false } }(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
    return al_cat("func(x any) bool { switch p := x.(type) { ", "case nil, bool, *bool: return true; ", "case *int64: return p == nil; case *int: return p == nil; ", "case *float64: return p == nil; case *string: return p == nil; ", "case *AlSym: return p == nil; case *map[any]any: return p == nil; ", "default: return false } }(", v, ")");
  } else if (al_equal(nm, "map")) {
    return xar_t18_st_go_map_kind(lt, v);
  } else if (al_equal(nm, "pair")) {
    return al_cat("func(x any) bool { switch p := x.(type) { ", "case AlPair: return true; case *AlPair: return p != nil; default: return false } }(", v, ")");
  } else if (!al_is_null(pv)) {
    return al_cat("func(x any) bool { _, ok := x.(", pv, "); return ok }(", v, ")");
  } else if (!al_is_null(nom)) {
    const auto tn = xar_go_lookup_pascal(al_str(ty), env, stbl, xar_go_stbl_kw(stbl));
    return al_cat("func(x any) bool { switch p := x.(type) { case ", tn, ": return true; case *", tn, ": return p != nil; default: return false } }(", v, ")");
  } else {
    return xar_t18_unsupported(al_cat("type pattern ", al_format_sexp(ty0)), "go");
  }
}

/// Emit a Go narrowing conversion after a successful type guard, unwrapping pointer optionals.
// local
[[nodiscard]] std::string xar_t18_st_go_as(auto ty0, std::string v, auto env, auto stbl) {
  const auto ty = xar_t18_st_resolve_ty(ty0, env, stbl);
  const auto nm = xar_t18_st_ty_name(ty);
  const auto pv = xar_t18_st_packed_vec_type(nm, "go");
  const auto nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
  if (al_equal(nm, "i64") || al_equal(nm, "fixnum") || al_equal(nm, "int")) {
    return al_cat("alNarrow[int64](", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
    return al_cat("func(x any) float64 { if p, ok := x.(*float64); ok && p != nil { return *p }; return x.(float64) }(", v, ")");
  } else if (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice")) {
    return al_cat("func(x any) string { if p, ok := x.(*string); ok && p != nil { return *p }; return x.(string) }(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
    return al_cat("func(x any) bool { switch b := x.(type) { case bool: return b; case *bool: return b != nil && *b; default: return false } }(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
    return al_cat("func(x any) AlSym { switch s := x.(type) { case AlSym: return s; case *AlSym: if s != nil { return *s }; case bool: if s { return alSym(\"t\") } }; return x.(AlSym) }(", v, ")");
  } else if (al_equal(nm, "map") || al_truthy(xar_t15_record_p(ty))) {
    return al_cat("func(x any) map[any]any { if p, ok := x.(*map[any]any); ok && p != nil { return *p }; return x.(map[any]any) }(", v, ")");
  } else if (al_equal(nm, "num") ||
    al_equal(nm, "number") ||
    al_equal(nm, "any") ||
    al_equal(nm, "val")) {
    return al_cat("any(", v, ")");
  } else if (al_equal(nm, "nil")) {
    return "nil";
  } else if (al_equal(nm, "pair")) {
    return al_cat("func(x any) AlPair { if p, ok := x.(*AlPair); ok && p != nil { return *p }; return x.(AlPair) }(", v, ")");
  } else if (!al_is_null(pv)) {
    return al_cat("func(x any) ", pv, " { return x.(", pv, ") }(", v, ")");
  } else if (!al_is_null(nom)) {
    const auto tn = xar_go_lookup_pascal(al_str(ty), env, stbl, xar_go_stbl_kw(stbl));
    return al_cat("func(x any) ", tn, " { if p, ok := x.(*", tn, "); ok && p != nil { return *p }; return x.(", tn, ") }(", v, ")");
  } else {
    return xar_t18_unsupported(al_cat("type narrow ", al_format_sexp(ty0)), "go");
  }
}

/// Emit a Go map-kind guard handling `map[any]any`, `map[AlSym]any`, pointer optionals, and typed maps.
// local
[[nodiscard]] std::string xar_t18_st_go_map_kind(AlVal lt, std::string v) {
  if (al_is_str(lt) && al_string_eq_at(lt, int64_t{0}, "map[")) {
    return al_cat("(", v, " != nil)");
  } else {
    return al_cat("func(x any) bool { switch m := x.(type) { ", "case map[any]any: return m != nil; ", "case *map[any]any: return m != nil && *m != nil; ", "case map[AlSym]any: return m != nil; ", "case *map[AlSym]any: return m != nil && *m != nil; ", "default: return false } }(", v, ")");
  }
}

/// True when a Go local type string is a typed map whose key type accepts `AlSym` (`map[AlSym]...`).
// local
[[nodiscard]] bool xar_t18_st_go_alsym_map_p(auto lt) {
  return (al_is_str(lt) && al_string_eq_at(lt, int64_t{0}, "map[AlSym]"));
}

/// True when a Go local type string is a typed map with a non-`any`, non-`AlSym` key type.
// local
[[nodiscard]] bool xar_t18_st_go_other_map_p(auto lt) {
  return (al_is_str(lt) &&
    al_string_eq_at(lt, int64_t{0}, "map[") &&
    (!(al_string_eq_at(lt, int64_t{0}, "map[any]"))) &&
    (!(al_string_eq_at(lt, int64_t{0}, "map[AlSym]"))));
}

/// Dispatch all Wave-T18 internal markers for Go.
// local
[[nodiscard]] std::string xar_t18_st_go_expr(auto expr, auto env, auto stbl) {
  const auto h = al_head(expr);
  if (al_eq(h, al_sym("__xar_t18_failure"))) {
    return "func() any { panic(\"Match failure\") }()";
  } else if (al_eq(h, al_sym("__xar_t18_kind"))) {
    return xar_t18_st_go_kind(
      al_head(al_tail(expr)),
      al_nth(int64_t{2}, expr),
      xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "go"),
      env,
      stbl
    );
  } else if (al_eq(h, al_sym("__xar_t18_as"))) {
    return xar_t18_st_go_as(
      al_head(al_tail(expr)),
      xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "go"),
      env,
      stbl
    );
  } else if (al_eq(h, al_sym("__xar_t18_map_has"))) {
    const auto mop = al_head(al_tail(expr));
    const auto lt = xar_t18_st_go_ltype(mop, env, stbl);
    const auto m = xar_t18_render_operand(mop, env, stbl, "go");
    const auto k = xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "go");
    if (xar_t18_st_go_alsym_map_p(lt)) {
      return al_cat("func() bool { if ", m, " == nil { return false }; _, ok := ", m, "[", k, "]; return ok }()");
    } else if (xar_t18_st_go_other_map_p(lt)) {
      return "false";
    } else {
      return al_cat("func(m any, k any) bool { switch mp := m.(type) { ", "case map[any]any: _, ok := mp[k]; return ok; ", "case *map[any]any: if mp == nil || *mp == nil { return false }; _, ok := (*mp)[k]; return ok; ", "case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return false }; _, ok = mp[ks]; return ok; ", "case *map[AlSym]any: if mp == nil || *mp == nil { return false }; ks, ok := k.(AlSym); if !ok { return false }; _, ok = (*mp)[ks]; return ok; ", "default: return false } }(", m, ", ", k, ")");
    }
  } else if (al_eq(h, al_sym("__xar_t18_map_get"))) {
    const auto mop = al_head(al_tail(expr));
    const auto lt = xar_t18_st_go_ltype(mop, env, stbl);
    const auto m = xar_t18_render_operand(mop, env, stbl, "go");
    const auto k = xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "go");
    if (xar_t18_st_go_alsym_map_p(lt)) {
      return al_cat("func() any { if ", m, " == nil { return nil }; v, ok := ", m, "[", k, "]; if !ok { return nil }; return v }()");
    } else if (xar_t18_st_go_other_map_p(lt)) {
      return "nil";
    } else {
      return al_cat("func(m any, k any) any { switch mp := m.(type) { ", "case map[any]any: return mp[k]; ", "case *map[any]any: if mp == nil || *mp == nil { return nil }; return (*mp)[k]; ", "case map[AlSym]any: ks, ok := k.(AlSym); if !ok { return nil }; return mp[ks]; ", "case *map[AlSym]any: if mp == nil || *mp == nil { return nil }; ks, ok := k.(AlSym); if !ok { return nil }; return (*mp)[ks]; ", "default: return nil } }(", m, ", ", k, ")");
    }
  } else if (al_eq(h, al_sym("__xar_t18_map_size"))) {
    const auto mop = al_head(al_tail(expr));
    const auto lt = xar_t18_st_go_ltype(mop, env, stbl);
    const auto m = xar_t18_render_operand(mop, env, stbl, "go");
    if (al_is_str(lt) && al_string_eq_at(lt, int64_t{0}, "map[")) {
      return al_cat("func() int { if ", m, " == nil { return -1 }; return len(", m, ") }()");
    } else {
      return al_cat("func(m any) int { switch mp := m.(type) { ", "case map[any]any: return len(mp); ", "case *map[any]any: if mp == nil || *mp == nil { return -1 }; return len(*mp); ", "case map[AlSym]any: return len(mp); ", "case *map[AlSym]any: if mp == nil || *mp == nil { return -1 }; return len(*mp); ", "default: return -1 } }(", m, ")");
    }
  } else {
    return xar_t18_unsupported(al_cat("marker ", al_format_sexp(h)), "go");
  }
}

/// Emit a C++20 host-bool kind guard handling `AlVal`, `std::optional`, and concrete types cleanly.
// local
[[nodiscard]] std::string xar_t18_st_cpp_kind(auto ty0, std::string v, auto env, auto stbl) {
  const auto ty = xar_t18_st_resolve_ty(ty0, env, stbl);
  const auto nm = xar_t18_st_ty_name(ty);
  const auto pv = xar_t18_st_packed_vec_type(nm, "cpp");
  const auto nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
  if (al_equal(nm, "nil")) {
    return al_cat("al_is_null(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
    return al_cat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_integral_v<_D> && !std::is_same_v<_D, bool>) { ", "const int64_t _n = static_cast<int64_t>(_x); return _n >= -(int64_t{1} << 60) && _n < (int64_t{1} << 60); } ", "else if constexpr (std::is_same_v<_D, AlVal>) { ", "return _x.is_int() && _x.iv >= -(int64_t{1} << 60) && _x.iv < (int64_t{1} << 60); } ", "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; ", "const AlVal _v(*_x); return _v.is_int() && _v.iv >= -(int64_t{1} << 60) && _v.iv < (int64_t{1} << 60); } ", "else { (void)_x; return false; } }(", v, "))");
  } else if (al_equal(nm, "int")) {
    return al_cat("al_is_int(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
    return al_cat("al_is_f64(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "num", "number"))) {
    return al_cat("([&](const auto& _x) -> bool { return al_is_int(_x) || al_is_f64(_x); }(", v, "))");
  } else if (al_equal(nm, "str") || al_equal(nm, "string")) {
    return al_cat("al_is_str(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
    return al_cat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_same_v<_D, bool>) return _x; ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.is_sym() || _x.kind == AlVal::Kind::Bool; ", "else if constexpr (requires { _x.name; requires std::is_same_v<std::decay_t<decltype(_x.name)>, std::string>; }) { (void)_x; return true; } ", "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; ", "const AlVal _v(*_x); return _v.is_sym() || _v.kind == AlVal::Kind::Bool; } ", "else { (void)_x; return false; } }(", v, "))");
  } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
    return al_cat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_same_v<_D, bool> || std::is_same_v<_D, std::nullptr_t>) { (void)_x; return true; } ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.kind == AlVal::Kind::Nil || _x.kind == AlVal::Kind::Bool; ", "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return true; ", "const AlVal _v(*_x); return _v.kind == AlVal::Kind::Nil || _v.kind == AlVal::Kind::Bool; } ", "else { (void)_x; return false; } }(", v, "))");
  } else if (al_equal(nm, "map")) {
    return al_cat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (requires { typename _D::mapped_type; }) { (void)_x; return true; } ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlMap>() != nullptr; ", "else if constexpr (requires { _x.has_value(); *_x; }) { if (!_x.has_value()) return false; ", "using _E = std::decay_t<decltype(*_x)>; ", "if constexpr (requires { typename _E::mapped_type; }) return true; ", "else if constexpr (std::is_same_v<_E, AlVal>) return _x->template try_as<AlMap>() != nullptr; ", "else return false; } ", "else { (void)_x; return false; } }(", v, "))");
  } else if (al_equal(nm, "pair")) {
    return al_cat("([&](const auto& _x) -> bool { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_same_v<_D, AlPair> || requires { _x.first; _x.second; }) { (void)_x; return true; } ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.template try_as<AlPair>() != nullptr; ", "else if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is_pair(*_x); ", "else { (void)_x; return false; } }(", v, "))");
  } else if (!al_is_null(pv)) {
    return al_cat("([&](const auto& _x) -> bool { if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is<", pv, ">(*_x); else return al_is<", pv, ">(_x); }(", v, "))");
  } else if (!al_is_null(nom)) {
    const auto tn = xar_cpp_lookup_pascal(al_str(ty), env, stbl, xar_cpp_stbl_kw(stbl));
    return al_cat("([&](const auto& _x) -> bool { if constexpr (requires { _x.has_value(); *_x; }) return _x.has_value() && al_is<", tn, ">(*_x); else return al_is<", tn, ">(_x); }(", v, "))");
  } else {
    return xar_t18_unsupported(al_cat("type pattern ", al_format_sexp(ty0)), "cpp");
  }
}

/// Emit a C++20 narrowing conversion through `al_narrow<T>`, keeping `AlSym` handling for `true`.
// local
[[nodiscard]] std::string xar_t18_st_cpp_as(auto ty0, std::string v, auto env, auto stbl) {
  const auto ty = xar_t18_st_resolve_ty(ty0, env, stbl);
  const auto nm = xar_t18_st_ty_name(ty);
  const auto pv = xar_t18_st_packed_vec_type(nm, "cpp");
  const auto nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
  if (al_equal(nm, "i64") || al_equal(nm, "fixnum") || al_equal(nm, "int")) {
    return al_cat("al_narrow<int64_t>(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
    return al_cat("al_narrow<double>(", v, ")");
  } else if (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice")) {
    return al_cat("al_narrow<std::string>(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
    return al_cat("al_narrow<bool>(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
    return al_cat("([&](const auto& _x) -> AlSym { using _D = std::decay_t<decltype(_x)>; ", "if constexpr (std::is_same_v<_D, bool>) return al_sym(_x ? \"t\" : \"nil\"); ", "else if constexpr (std::is_same_v<_D, AlVal>) return _x.kind == AlVal::Kind::Bool ? al_sym(\"t\") : AlSym{_x.sv}; ", "else return al_narrow<AlSym>(_x); }(", v, "))");
  } else if (al_equal(nm, "map") || al_truthy(xar_t15_record_p(ty))) {
    return al_cat("al_narrow<AlMap>(", v, ")");
  } else if (al_equal(nm, "num") ||
    al_equal(nm, "number") ||
    al_equal(nm, "any") ||
    al_equal(nm, "val")) {
    return al_cat("AlVal(", v, ")");
  } else if (al_equal(nm, "nil")) {
    return "nullptr";
  } else if (al_equal(nm, "pair")) {
    return al_cat("al_narrow<AlPair>(", v, ")");
  } else if (!al_is_null(pv)) {
    return al_cat("al_narrow<", pv, ">(", v, ")");
  } else if (!al_is_null(nom)) {
    return al_cat("al_narrow<", xar_cpp_lookup_pascal(al_str(ty), env, stbl, xar_cpp_stbl_kw(stbl)), ">(", v, ")");
  } else {
    return xar_t18_unsupported(al_cat("type narrow ", al_format_sexp(ty0)), "cpp");
  }
}

/// Dispatch all Wave-T18 internal markers for C++20.
// local
[[nodiscard]] std::string xar_t18_st_cpp_expr(auto expr, auto env, auto stbl) {
  const auto h = al_head(expr);
  if (al_eq(h, al_sym("__xar_t18_failure"))) {
    return "al_error(\"Match failure\")";
  } else if (al_eq(h, al_sym("__xar_t18_kind"))) {
    return xar_t18_st_cpp_kind(
      al_head(al_tail(expr)),
      xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "cpp"),
      env,
      stbl
    );
  } else if (al_eq(h, al_sym("__xar_t18_as"))) {
    return xar_t18_st_cpp_as(
      al_head(al_tail(expr)),
      xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "cpp"),
      env,
      stbl
    );
  } else if (al_eq(h, al_sym("__xar_t18_map_has"))) {
    const auto m = xar_t18_render_operand(al_head(al_tail(expr)), env, stbl, "cpp");
    const auto k = xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "cpp");
    return al_cat("([&](const auto& _m, const auto& _k) -> bool { ", "if constexpr (requires { _m.has_value(); *_m; }) return _m.has_value() && al_has(*_m, _k); ", "else return al_has(_m, _k); }(", m, ", ", k, "))");
  } else if (al_eq(h, al_sym("__xar_t18_map_get"))) {
    const auto m = xar_t18_render_operand(al_head(al_tail(expr)), env, stbl, "cpp");
    const auto k = xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "cpp");
    return al_cat("([&](const auto& _m, const auto& _k) -> AlVal { ", "if constexpr (requires { _m.has_value(); *_m; }) return (_m.has_value() && al_has(*_m, _k)) ? AlVal(al_get(*_m, _k)) : AlVal{}; ", "else return al_has(_m, _k) ? AlVal(al_get(_m, _k)) : AlVal{}; }(", m, ", ", k, "))");
  } else if (al_eq(h, al_sym("__xar_t18_map_size"))) {
    const auto m = xar_t18_render_operand(al_head(al_tail(expr)), env, stbl, "cpp");
    return al_cat("([&](const auto& _m) -> int64_t { using _D = std::decay_t<decltype(_m)>; ", "if constexpr (requires { typename _D::mapped_type; _m.size(); }) return static_cast<int64_t>(_m.size()); ", "else if constexpr (std::is_same_v<_D, AlVal>) { if (const auto* _mp = _m.template try_as<AlMap>()) return static_cast<int64_t>(_mp->size()); return -1; } ", "else if constexpr (requires { _m.has_value(); *_m; }) { if (!_m.has_value()) return -1; ", "using _E = std::decay_t<decltype(*_m)>; ", "if constexpr (requires { typename _E::mapped_type; _m->size(); }) return static_cast<int64_t>(_m->size()); ", "else if constexpr (std::is_same_v<_E, AlVal>) { if (const auto* _mp = _m->template try_as<AlMap>()) return static_cast<int64_t>(_mp->size()); return -1; } ", "else return -1; } else { (void)_m; return -1; } }(", m, "))");
  } else {
    return xar_t18_unsupported(al_cat("marker ", al_format_sexp(h)), "cpp");
  }
}

/// Emit a Swift host-Bool kind guard; fails closed on `sym` since Swift erases symbols to `String`.
// local
[[nodiscard]] std::string xar_t18_st_sw_kind(auto ty0, std::string v, auto env, auto stbl) {
  const auto ty = xar_t18_st_resolve_ty(ty0, env, stbl);
  const auto nm = xar_t18_st_ty_name(ty);
  const auto pv = xar_t18_st_packed_vec_type(nm, "swift");
  const auto nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
  if (al_equal(nm, "nil")) {
    return al_cat("({ (_ x: Any?) -> Bool in guard let v = x else { return true }; ", "if let b = v as? Bool { return !b }; ", "if case Optional<Any>.none = v { return true }; return false }(", v, "))");
  } else if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
    return al_cat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; ", "if let n = v as? Int64 { return n >= -(Int64(1) << 60) && n < (Int64(1) << 60) }; ", "if let n = v as? Int { let m = Int64(n); return m >= -(Int64(1) << 60) && m < (Int64(1) << 60) }; ", "return false }(", v, "))");
  } else if (al_equal(nm, "int")) {
    return al_cat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return (v is Int64) || (v is Int) }(", v, "))");
  } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
    return al_cat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is Double }(", v, "))");
  } else if (al_truthy(xar_str_eq2(nm, "num", "number"))) {
    return al_cat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return (v is Int64) || (v is Int) || (v is Double) }(", v, "))");
  } else if (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice")) {
    return al_cat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is String }(", v, "))");
  } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
    return al_cat("({ (_ x: Any?) -> Bool in guard let v = x else { return true }; ", "if v is Bool { return true }; if case Optional<Any>.none = v { return true }; return false }(", v, "))");
  } else if (al_equal(nm, "map")) {
    return al_cat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is [AnyHashable: Any] }(", v, "))");
  } else if (!al_is_null(pv)) {
    return al_cat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is ", pv, " }(", v, "))");
  } else if (!al_is_null(nom)) {
    const auto tn = xar_sw_lookup_pascal(al_str(ty), env, stbl, xar_sw_stbl_kw(stbl));
    return al_cat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; return v is ", tn, " }(", v, "))");
  } else {
    return xar_t18_unsupported(al_cat("type pattern ", al_format_sexp(ty0)), "swift");
  }
}

/// Emit a Swift narrowing conversion that accepts both `Any`/`T` and `Any?`/`T?` without cast warnings.
// local
[[nodiscard]] std::string xar_t18_st_sw_as(auto ty0, std::string v, auto env, auto stbl) {
  const auto ty = xar_t18_st_resolve_ty(ty0, env, stbl);
  const auto nm = xar_t18_st_ty_name(ty);
  const auto pv = xar_t18_st_packed_vec_type(nm, "swift");
  const auto nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
  if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
    return al_cat("({ (_ x: Any?) -> Int64 in if let n = x as? Int64 { return n }; ", "if let n = x as? Int { return Int64(n) }; fatalError(\"Match narrow failed\") }(", v, "))");
  } else if (al_equal(nm, "int")) {
    return al_cat("({ (_ x: Any?) -> Int in if let n = x as? Int { return n }; ", "if let n = x as? Int64 { return Int(n) }; fatalError(\"Match narrow failed\") }(", v, "))");
  } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
    return al_cat("({ (_ x: Any?) -> Double in x as! Double }(", v, "))");
  } else if (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice")) {
    return al_cat("({ (_ x: Any?) -> String in x as! String }(", v, "))");
  } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
    return al_cat("({ (_ x: Any?) -> Bool in (x as? Bool) ?\? false }(", v, "))");
  } else if (al_equal(nm, "map") || al_truthy(xar_t15_record_p(ty))) {
    return al_cat("({ (_ x: Any?) -> [AnyHashable: Any] in x as! [AnyHashable: Any] }(", v, "))");
  } else if (al_equal(nm, "num") ||
    al_equal(nm, "number") ||
    al_equal(nm, "any") ||
    al_equal(nm, "val")) {
    return al_cat("(", v, ")");
  } else if (al_equal(nm, "nil")) {
    return "nil";
  } else if (!al_is_null(pv)) {
    return al_cat("({ (_ x: Any?) -> ", pv, " in x as! ", pv, " }(", v, "))");
  } else if (!al_is_null(nom)) {
    const auto tn = xar_sw_lookup_pascal(al_str(ty), env, stbl, xar_sw_stbl_kw(stbl));
    return al_cat("({ (_ x: Any?) -> ", tn, " in x as! ", tn, " }(", v, "))");
  } else {
    return xar_t18_unsupported(al_cat("type narrow ", al_format_sexp(ty0)), "swift");
  }
}

/// Dispatch all Wave-T18 internal markers for Swift, unwrapping boxed `Optional<Any>.none` on reads.
// local
[[nodiscard]] std::string xar_t18_st_sw_expr(auto expr, auto env, auto stbl) {
  const auto h = al_head(expr);
  if (al_eq(h, al_sym("__xar_t18_failure"))) {
    return "fatalError(\"Match failure\")";
  } else if (al_eq(h, al_sym("__xar_t18_kind"))) {
    return xar_t18_st_sw_kind(
      al_head(al_tail(expr)),
      xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "swift"),
      env,
      stbl
    );
  } else if (al_eq(h, al_sym("__xar_t18_as"))) {
    return xar_t18_st_sw_as(
      al_head(al_tail(expr)),
      xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "swift"),
      env,
      stbl
    );
  } else if (al_eq(h, al_sym("__xar_t18_sym_kind"))) {
    const auto v = xar_t18_render_operand(al_head(al_tail(expr)), env, stbl, "swift");
    return al_cat("({ (_ x: Any?) -> Bool in guard let v = x else { return false }; ", "if v is String { return true }; if let b = v as? Bool { return b }; return false }(", v, "))");
  } else if (al_eq(h, al_sym("__xar_t18_sym_as"))) {
    const auto v = xar_t18_render_operand(al_head(al_tail(expr)), env, stbl, "swift");
    return al_cat("({ (_ x: Any?) -> String in if let s = x as? String { return s }; ", "if let b = x as? Bool, b { return \"t\" }; fatalError(\"Match narrow failed\") }(", v, "))");
  } else if (al_eq(h, al_sym("__xar_t18_map_has"))) {
    const auto m = xar_t18_render_operand(al_head(al_tail(expr)), env, stbl, "swift");
    const auto k = xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "swift");
    return al_cat("({ (_ m: Any?, _ k: AnyHashable) -> Bool in ", "guard let d = m as? [AnyHashable: Any] else { return false }; ", "return d.index(forKey: k) != nil }(", m, ", ", k, "))");
  } else if (al_eq(h, al_sym("__xar_t18_map_get"))) {
    const auto m = xar_t18_render_operand(al_head(al_tail(expr)), env, stbl, "swift");
    const auto k = xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "swift");
    return al_cat("({ (_ m: Any?, _ k: AnyHashable) -> Any? in ", "guard let d = m as? [AnyHashable: Any], let v = d[k] else { return nil }; ", "if case Optional<Any>.none = v { return nil }; return v }(", m, ", ", k, "))");
  } else if (al_eq(h, al_sym("__xar_t18_map_size"))) {
    const auto m = xar_t18_render_operand(al_head(al_tail(expr)), env, stbl, "swift");
    return al_cat("({ (_ m: Any?) -> Int64 in ", "guard let d = m as? [AnyHashable: Any] else { return -1 }; ", "return Int64(d.count) }(", m, "))");
  } else {
    return xar_t18_unsupported(al_cat("marker ", al_format_sexp(h)), "swift");
  }
}

/// Emit a Kotlin host-Boolean kind guard; fails closed on `sym` since Kotlin erases symbols to `String`.
// local
[[nodiscard]] std::string xar_t18_st_kt_kind(auto ty0, std::string v, auto env, auto stbl) {
  const auto ty = xar_t18_st_resolve_ty(ty0, env, stbl);
  const auto nm = xar_t18_st_ty_name(ty);
  const auto pv = xar_t18_st_packed_vec_type(nm, "kotlin");
  const auto nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
  if (al_equal(nm, "nil")) {
    return al_cat("((", v, " as Any?).let { _x -> _x == null || _x == false })");
  } else if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
    return al_cat("((", v, " as Any?).let { _x -> when (_x) { ", "is Long -> _x >= -(1L shl 60) && _x < (1L shl 60); ", "is Int -> true; else -> false } })");
  } else if (al_equal(nm, "int")) {
    return al_cat("((", v, " as Any?).let { _x -> _x is Long || _x is Int || _x is java.math.BigInteger })");
  } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
    return al_cat("((", v, " as Any?) is Double)");
  } else if (al_truthy(xar_str_eq2(nm, "num", "number"))) {
    return al_cat("((", v, " as Any?).let { _x -> _x is Long || _x is Int || _x is java.math.BigInteger || _x is Double })");
  } else if (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice")) {
    return al_cat("((", v, " as Any?) is String)");
  } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
    return al_cat("((", v, " as Any?).let { _x -> _x == null || _x is Boolean })");
  } else if (al_equal(nm, "map")) {
    return al_cat("((", v, " as Any?) is Map<*, *>)");
  } else if (al_equal(nm, "pair")) {
    return al_cat("((", v, " as Any?) is Pair<*, *>)");
  } else if (al_equal(nm, "fn")) {
    return al_cat("((", v, " as Any?) is Function<*>)");
  } else if (!al_is_null(pv)) {
    return al_cat("((", v, " as Any?) is ", pv, ")");
  } else if (!al_is_null(nom)) {
    return al_cat("((", v, " as Any?) is ", xar_kt_lookup_pascal(al_str(ty), env, stbl, xar_kt_stbl_kw(stbl)), ")");
  } else {
    return xar_t18_unsupported(al_cat("type pattern ", al_format_sexp(ty0)), "kotlin");
  }
}

/// Emit a Kotlin narrowing cast after a successful type guard, widening `Int` to `Long` when needed.
// local
[[nodiscard]] std::string xar_t18_st_kt_as(auto ty0, std::string v, auto env, auto stbl) {
  const auto ty = xar_t18_st_resolve_ty(ty0, env, stbl);
  const auto nm = xar_t18_st_ty_name(ty);
  const auto pv = xar_t18_st_packed_vec_type(nm, "kotlin");
  const auto nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
  if (al_equal(nm, "i64") || al_equal(nm, "fixnum") || al_equal(nm, "int")) {
    return al_cat("((", v, " as Any?).let { _x -> when (_x) { is Long -> _x; is Int -> _x.toLong(); else -> _x as Long } })");
  } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
    return al_cat("((", v, " as Any?) as Double)");
  } else if (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice")) {
    return al_cat("((", v, " as Any?) as String)");
  } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
    return al_cat("((", v, " as Any?).let { _x -> (_x as? Boolean) ?: false })");
  } else if (al_equal(nm, "map") || al_truthy(xar_t15_record_p(ty))) {
    return al_cat("((", v, " as Any?) as Map<Any?, Any?>)");
  } else if (al_equal(nm, "num") ||
    al_equal(nm, "number") ||
    al_equal(nm, "any") ||
    al_equal(nm, "val")) {
    return al_cat("(", v, " as Any?)");
  } else if (al_equal(nm, "nil")) {
    return "null";
  } else if (al_equal(nm, "pair")) {
    return al_cat("((", v, " as Any?) as Pair<Any?, Any?>)");
  } else if (!al_is_null(pv)) {
    return al_cat("((", v, " as Any?) as ", pv, ")");
  } else if (!al_is_null(nom)) {
    return al_cat("((", v, " as Any?) as ", xar_kt_lookup_pascal(al_str(ty), env, stbl, xar_kt_stbl_kw(stbl)), ")");
  } else {
    return xar_t18_unsupported(al_cat("type narrow ", al_format_sexp(ty0)), "kotlin");
  }
}

/// Dispatch all Wave-T18 internal markers for Kotlin.
// local
[[nodiscard]] std::string xar_t18_st_kt_expr(auto expr, auto env, auto stbl) {
  const auto h = al_head(expr);
  if (al_eq(h, al_sym("__xar_t18_failure"))) {
    return "error(\"Match failure\")";
  } else if (al_eq(h, al_sym("__xar_t18_kind"))) {
    return xar_t18_st_kt_kind(
      al_head(al_tail(expr)),
      xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "kotlin"),
      env,
      stbl
    );
  } else if (al_eq(h, al_sym("__xar_t18_as"))) {
    return xar_t18_st_kt_as(
      al_head(al_tail(expr)),
      xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "kotlin"),
      env,
      stbl
    );
  } else if (al_eq(h, al_sym("__xar_t18_sym_kind"))) {
    const auto v = xar_t18_render_operand(al_head(al_tail(expr)), env, stbl, "kotlin");
    return al_cat("((", v, " as Any?).let { _x -> _x is String || _x == true })");
  } else if (al_eq(h, al_sym("__xar_t18_sym_as"))) {
    const auto v = xar_t18_render_operand(al_head(al_tail(expr)), env, stbl, "kotlin");
    return al_cat("((", v, " as Any?).let { _x -> when (_x) { is String -> _x; true -> \"t\"; else -> _x as String } })");
  } else if (al_eq(h, al_sym("__xar_t18_map_has"))) {
    const auto m = xar_t18_render_operand(al_head(al_tail(expr)), env, stbl, "kotlin");
    const auto k = xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "kotlin");
    return al_cat("((", m, " as Any?).let { _m -> _m is Map<*, *> && _m.containsKey(", k, ") })");
  } else if (al_eq(h, al_sym("__xar_t18_map_get"))) {
    const auto m = xar_t18_render_operand(al_head(al_tail(expr)), env, stbl, "kotlin");
    const auto k = xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "kotlin");
    return al_cat("((", m, " as Any?).let { _m -> if (_m is Map<*, *>) _m[", k, "] else null })");
  } else if (al_eq(h, al_sym("__xar_t18_map_size"))) {
    const auto m = xar_t18_render_operand(al_head(al_tail(expr)), env, stbl, "kotlin");
    return al_cat("((", m, " as Any?).let { _m -> if (_m is Map<*, *>) _m.size.toLong() else -1L })");
  } else {
    return xar_t18_unsupported(al_cat("marker ", al_format_sexp(h)), "kotlin");
  }
}

/// True when every alternative of a flattened `(or ...)` union resolves to a structural record.
// local
[[nodiscard]] bool xar_t18_st_rs_all_records_p(auto ms, auto env, auto stbl) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_truthy(xar_t15_record_p(xar_t18_st_resolve_ty(al_head(ms), env, stbl)))) {
    return xar_t18_st_rs_all_records_p(al_tail(ms), env, stbl);
  } else {
    return false;
  }
}

/// Infer the raw Alien type of an operand expression in Rust, looking through T18 internal wrappers.
// local
[[nodiscard]] AlVal xar_t18_st_rs_infer_op(auto op_expr, auto env, auto stbl) {
  if (al_is_pair(op_expr) && al_eq(al_head(op_expr), al_sym("__xar_t18_nonnil"))) {
    const auto raw = xar_t18_st_rs_infer_op(al_head(al_tail(op_expr)), env, stbl);
    const auto cls = xar_t18_st_rs_classify(raw, env, stbl);
    if (al_eq(al_at_c<0>(cls), al_sym("opt"))) {
      return al_at_c<1>(cls);
    } else {
      return raw;
    }
  } else if (al_is_pair(op_expr) && al_eq(al_head(op_expr), al_sym("__xar_t18_as"))) {
    return al_head(al_tail(op_expr));
  } else if (al_is_pair(op_expr) &&
    (al_eq(al_head(op_expr), al_sym("__xar_t18_map_get")) ||
      al_eq(al_head(op_expr), al_sym("__xar_t18_map_get_req")))) {
    const auto mc0 = xar_t18_st_rs_classify(
      xar_t18_st_rs_infer_op(al_head(al_tail(op_expr)), env, stbl),
      env,
      stbl
    );
    const auto mc = al_if(al_eq(al_at_c<0>(mc0), al_sym("opt")), [&]() { return xar_t18_st_rs_classify(al_at_c<1>(mc0), env, stbl); }, [&]() { return mc0; });
    const auto vty = al_at_c<1>(mc);
    if (!(al_eq(al_at_c<0>(mc), al_sym("hmap")))) {
      return al_sym("any");
    } else if (al_eq(al_head(op_expr), al_sym("__xar_t18_map_get_req")) ||
      al_truthy(xar_ty_opt_p(xar_canon_or_nil_ty(vty)))) {
      return vty;
    } else {
      return al_list(al_sym("?"), vty);
    }
  } else {
    return xar_infer_arg_ty(op_expr, stbl);
  }
}

/// Classify a resolved Alien type into `(vec tag detail)` describing its concrete Rust representation.
// local
[[nodiscard]] std::vector<AlVal> xar_t18_st_rs_classify(auto raw_ty, auto env, auto stbl) {
  const auto ty = xar_canon_or_nil_ty(xar_t18_st_resolve_ty(raw_ty, env, stbl));
  if (al_is_null(ty)) {
    return std::vector<AlVal>{al_sym("dyn"), nullptr};
  } else if (al_truthy(xar_t15_record_p(ty))) {
    return std::vector<AlVal>{al_sym("umap"), nullptr};
  } else if (al_is_sym(ty)) {
    const auto nm = xar_t18_st_ty_name(ty);
    const auto nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
    if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
      return std::vector<AlVal>{al_sym("i64"), nullptr};
    } else if (al_equal(nm, "int")) {
      return std::vector<AlVal>{al_sym("int"), nullptr};
    } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
      return std::vector<AlVal>{al_sym("f64"), nullptr};
    } else if (al_truthy(xar_str_eq2(nm, "num", "number"))) {
      return std::vector<AlVal>{al_sym("num"), nullptr};
    } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
      return std::vector<AlVal>{al_sym("bool"), nullptr};
    } else if (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice")) {
      return std::vector<AlVal>{al_sym("str"), nullptr};
    } else if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
      return std::vector<AlVal>{al_sym("sym"), nullptr};
    } else if (al_equal(nm, "map")) {
      return std::vector<AlVal>{al_sym("umap"), nullptr};
    } else if (!(al_is_null(xar_t18_st_packed_vec_type(nm, "rust")))) {
      return std::vector<AlVal>{al_sym("pvec"), nm};
    } else if (!al_is_null(nom)) {
      return std::vector<AlVal>{al_sym("nom"), nom};
    } else {
      return std::vector<AlVal>{al_sym("dyn"), nullptr};
    }
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto [_b, hn] = xar_strip_bang(al_string_downcase(al_str(al_head(ty))));
    if (al_equal(hn, "?") && al_is_pair(al_tail(ty))) {
      return std::vector<AlVal>{al_sym("opt"), al_head(al_tail(ty))};
    } else if (al_equal(hn, "map")) {
      const auto vt = al_if((al_is_pair(al_tail(ty)) && al_is_pair(al_tail(al_tail(ty)))), [&]() { return al_nth(int64_t{2}, ty); }, [&]() { return al_sym("any"); });
      const auto vc = xar_t18_st_rs_classify(vt, env, stbl);
      if (al_eq(al_at_c<0>(vc), al_sym("dyn"))) {
        return std::vector<AlVal>{al_sym("umap"), nullptr};
      } else {
        return std::vector<AlVal>{al_sym("hmap"), vt};
      }
    } else if (al_equal(hn, "or") &&
      al_is_pair(al_tail(ty)) &&
      xar_t18_st_rs_all_records_p(xar_flatten_or_args(al_tail(ty)), env, stbl)) {
      return std::vector<AlVal>{al_sym("umap"), nullptr};
    } else {
      return std::vector<AlVal>{al_sym("dyn"), nullptr};
    }
  } else {
    return std::vector<AlVal>{al_sym("dyn"), nullptr};
  }
}

/// True when `ty` names a concrete Rust-decidable kind (used to return `false` on disjoint concrete values).
// local
[[nodiscard]] bool xar_t18_st_rs_known_kind_p(std::string nm, auto ty, auto env, auto stbl) {
  return (al_equal(nm, "nil") ||
    al_truthy(xar_str_eq2(nm, "i64", "fixnum")) ||
    al_equal(nm, "int") ||
    al_truthy(xar_str_eq2(nm, "f64", "float")) ||
    al_truthy(xar_str_eq2(nm, "num", "number")) ||
    al_truthy(xar_str_eq2(nm, "bool", "boolean")) ||
    al_equal(nm, "str") ||
    al_equal(nm, "string") ||
    al_equal(nm, "slice") ||
    al_truthy(xar_str_eq2(nm, "sym", "symbol")) ||
    al_equal(nm, "map") ||
    (!(al_is_null(xar_t18_st_packed_vec_type(nm, "rust")))) ||
    (!(al_is_null(xar_t18_st_mono_nominal_key(ty, env, stbl)))));
}

/// Emit a Rust kind test on a known non-`Option` concrete type, failing closed on unknown kinds.
// local
[[nodiscard]] std::string xar_t18_st_rs_kind_concrete(std::vector<AlVal> cls, auto ty0, auto ty, std::string nm, std::string v, auto env, auto stbl) {
  const auto tag = al_at_c<0>(cls);
  const auto det = al_at_c<1>(cls);
  const auto nname = xar_t11_num_name(stbl);
  const auto nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
  if (!(xar_t18_st_rs_known_kind_p(nm, ty, env, stbl))) {
    return xar_t18_unsupported(al_cat("type pattern ", al_format_sexp(ty0)), "rust");
  } else if (al_eq(tag, al_sym("i64"))) {
    if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
      return al_cat("((", v, ") >= -(1_i64 << 60) && (", v, ") < (1_i64 << 60))");
    } else if (al_equal(nm, "int") || al_truthy(xar_str_eq2(nm, "num", "number"))) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, al_sym("int"))) {
    if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
      return al_cat("((", v, ") >= -(1_i128 << 60) && (", v, ") < (1_i128 << 60))");
    } else if (al_equal(nm, "int") || al_truthy(xar_str_eq2(nm, "num", "number"))) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, al_sym("num"))) {
    if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
      return al_cat("matches!(", v, ", ", nname, "::Int(__n) if __n >= -(1_i128 << 60) && __n < (1_i128 << 60))");
    } else if (al_equal(nm, "int")) {
      return al_cat("matches!(", v, ", ", nname, "::Int(_))");
    } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
      return al_cat("matches!(", v, ", ", nname, "::F64(_))");
    } else if (al_truthy(xar_str_eq2(nm, "num", "number"))) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, al_sym("f64"))) {
    if (al_truthy(xar_str_eq2(nm, "f64", "float")) || al_truthy(xar_str_eq2(nm, "num", "number"))) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, al_sym("bool"))) {
    if (al_equal(nm, "nil")) {
      return al_cat("(!(", v, "))");
    } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
      return "true";
    } else if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
      return al_cat("(", v, ")");
    } else {
      return "false";
    }
  } else if (al_eq(tag, al_sym("str"))) {
    if (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice")) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, al_sym("sym"))) {
    if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, al_sym("hmap")) || al_eq(tag, al_sym("umap"))) {
    if (al_equal(nm, "map")) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, al_sym("pvec"))) {
    if (al_equal(det, nm)) {
      return "true";
    } else {
      return "false";
    }
  } else if (al_eq(tag, al_sym("nom"))) {
    if ((!al_is_null(nom)) && al_equal(det, nom)) {
      return "true";
    } else {
      return "false";
    }
  } else {
    return xar_t18_unsupported(al_cat("type pattern ", al_format_sexp(ty0)), "rust");
  }
}

/// Emit a Rust view-mode kind predicate on a universal value (matching `xa_render_py_js_ts_rust_expr` predicates).
// local
[[nodiscard]] std::string xar_t18_st_rs_kind_dyn(std::string nm, std::string v) {
  if (al_equal(nm, "nil")) {
    return al_cat("(", v, ").is_none()");
  } else if (al_equal(nm, "map")) {
    return al_cat("mapp(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
    return al_cat("fixnump(", v, ")");
  } else if (al_equal(nm, "int")) {
    return al_cat("intp(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
    return al_cat("f64p(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "num", "number"))) {
    return al_cat("numberp(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
    return al_cat("boolp(", v, ")");
  } else if (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice")) {
    return al_cat("stringp(", v, ")");
  } else if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
    return al_cat("symbolp(", v, ")");
  } else if (al_equal(nm, "vec")) {
    return al_cat("vecp(", v, ")");
  } else if (al_equal(nm, "list")) {
    return al_cat("listp(", v, ")");
  } else {
    return al_cat("al_is_", xar_sanitize_ident(nm, "rust", AlMap{}), "(", v, ")");
  }
}

/// Emit a Rust kind test on `Option<Inner>`, preserving fix61, strict bool, and `Some(false)` nil.
// local
[[nodiscard]] std::string xar_t18_st_rs_kind_opt(auto inner_ty, auto ty0, auto ty, std::string nm, std::string v, auto env, auto stbl) {
  const auto ic = xar_t18_st_rs_classify(inner_ty, env, stbl);
  const auto itag = al_at_c<0>(ic);
  const auto idet = al_at_c<1>(ic);
  const auto nname = xar_t11_num_name(stbl);
  const auto nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
  if (al_eq(itag, al_sym("dyn"))) {
    if (al_equal(nm, "nil")) {
      return al_cat("(", v, ").is_none()");
    } else {
      return al_cat("(", v, ").as_ref().map_or(false, |__v| ", xar_t18_st_rs_kind_dyn(nm, "__v"), ")");
    }
  } else if (!(xar_t18_st_rs_known_kind_p(nm, ty, env, stbl))) {
    return xar_t18_unsupported(al_cat("type pattern ", al_format_sexp(ty0)), "rust");
  } else if (al_equal(nm, "nil")) {
    if (al_eq(itag, al_sym("bool"))) {
      return al_cat("(", v, ").map_or(true, |__b| !__b)");
    } else {
      return al_cat("(", v, ").is_none()");
    }
  } else if (al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
    if (al_eq(itag, al_sym("bool"))) {
      return "true";
    } else {
      return al_cat("(", v, ").is_none()");
    }
  } else if (al_eq(itag, al_sym("i64"))) {
    if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
      return al_cat("(", v, ").map_or(false, |__n| __n >= -(1_i64 << 60) && __n < (1_i64 << 60))");
    } else if (al_equal(nm, "int") || al_truthy(xar_str_eq2(nm, "num", "number"))) {
      return al_cat("(", v, ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, al_sym("int"))) {
    if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
      return al_cat("(", v, ").map_or(false, |__n| __n >= -(1_i128 << 60) && __n < (1_i128 << 60))");
    } else if (al_equal(nm, "int") || al_truthy(xar_str_eq2(nm, "num", "number"))) {
      return al_cat("(", v, ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, al_sym("num"))) {
    if (al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
      return al_cat("(", v, ").as_ref().map_or(false, |__v| matches!(__v, ", nname, "::Int(__n) if *__n >= -(1_i128 << 60) && *__n < (1_i128 << 60)))");
    } else if (al_equal(nm, "int")) {
      return al_cat("(", v, ").as_ref().map_or(false, |__v| matches!(__v, ", nname, "::Int(_)))");
    } else if (al_truthy(xar_str_eq2(nm, "f64", "float"))) {
      return al_cat("(", v, ").as_ref().map_or(false, |__v| matches!(__v, ", nname, "::F64(_)))");
    } else if (al_truthy(xar_str_eq2(nm, "num", "number"))) {
      return al_cat("(", v, ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, al_sym("bool"))) {
    if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
      return al_cat("(", v, ").unwrap_or(false)");
    } else {
      return "false";
    }
  } else if (al_eq(itag, al_sym("f64"))) {
    if (al_truthy(xar_str_eq2(nm, "f64", "float")) || al_truthy(xar_str_eq2(nm, "num", "number"))) {
      return al_cat("(", v, ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, al_sym("str"))) {
    if (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice")) {
      return al_cat("(", v, ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, al_sym("sym"))) {
    if (al_truthy(xar_str_eq2(nm, "sym", "symbol"))) {
      return al_cat("(", v, ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, al_sym("hmap")) || al_eq(itag, al_sym("umap"))) {
    if (al_equal(nm, "map")) {
      return al_cat("(", v, ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, al_sym("pvec"))) {
    if (al_equal(idet, nm)) {
      return al_cat("(", v, ").is_some()");
    } else {
      return "false";
    }
  } else if (al_eq(itag, al_sym("nom"))) {
    if ((!al_is_null(nom)) && al_equal(idet, nom)) {
      return al_cat("(", v, ").is_some()");
    } else {
      return "false";
    }
  } else {
    return xar_t18_unsupported(al_cat("type pattern ", al_format_sexp(ty0)), "rust");
  }
}

/// Emit a Rust narrowing expression for `Option<Inner>` without moving out of a reused scrutinee.
// local
[[nodiscard]] std::string xar_t18_st_rs_as_opt(auto inner_ty, auto ty0, auto ty, std::string nm, std::string v, auto env, auto stbl) {
  const auto ic = xar_t18_st_rs_classify(inner_ty, env, stbl);
  const auto itag = al_at_c<0>(ic);
  const auto idet = al_at_c<1>(ic);
  const auto nname = xar_t11_num_name(stbl);
  const auto nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
  if (al_eq(itag, al_sym("i64")) && al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
    return al_cat("((", v, ").as_ref().unwrap().clone())");
  } else if (al_eq(itag, al_sym("i64")) && al_equal(nm, "int")) {
    return al_cat("(*((", v, ").as_ref().unwrap()) as i128)");
  } else if (al_eq(itag, al_sym("int")) && al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
    return al_cat("(*((", v, ").as_ref().unwrap()) as i64)");
  } else if (al_eq(itag, al_sym("int")) && al_equal(nm, "int")) {
    return al_cat("((", v, ").as_ref().unwrap().clone())");
  } else if (al_eq(itag, al_sym("num")) && al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
    return al_cat("(match (", v, ").as_ref().unwrap() { ", nname, "::Int(__n) => *__n as i64, _ => panic!(\"Match narrow failed\") })");
  } else if (al_eq(itag, al_sym("num")) && al_equal(nm, "int")) {
    return al_cat("(match (", v, ").as_ref().unwrap() { ", nname, "::Int(__n) => *__n, _ => panic!(\"Match narrow failed\") })");
  } else if (al_eq(itag, al_sym("num")) && al_truthy(xar_str_eq2(nm, "f64", "float"))) {
    return al_cat("(match (", v, ").as_ref().unwrap() { ", nname, "::F64(__f) => *__f, _ => panic!(\"Match narrow failed\") })");
  } else if (al_eq(itag, al_sym("bool")) && al_truthy(xar_str_eq2(nm, "bool", "boolean"))) {
    return al_cat("((", v, ").unwrap_or(false))");
  } else if ((al_eq(itag, al_sym("f64")) && al_truthy(xar_str_eq2(nm, "f64", "float"))) ||
    (al_eq(itag, al_sym("str")) &&
      (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) ||
    (al_eq(itag, al_sym("sym")) && al_truthy(xar_str_eq2(nm, "sym", "symbol"))) ||
    ((al_eq(itag, al_sym("hmap")) || al_eq(itag, al_sym("umap"))) &&
      (al_equal(nm, "map") || al_truthy(xar_t15_record_p(ty)))) ||
    (al_eq(itag, al_sym("pvec")) && al_equal(idet, nm)) ||
    (al_eq(itag, al_sym("nom")) && (!al_is_null(nom)) && al_equal(idet, nom))) {
    return al_cat("((", v, ").as_ref().unwrap().clone())");
  } else {
    return xar_t18_unsupported(al_cat("type narrow ", al_format_sexp(ty0), " on optional"), "rust");
  }
}

/// Emit a Rust narrowing expression on a statically known concrete value, failing closed on `Val`.
// local
[[nodiscard]] std::string xar_t18_st_rs_as(auto ty0, auto op_expr, std::string v, auto env, auto stbl) {
  const auto ty = xar_t18_st_resolve_ty(ty0, env, stbl);
  const auto nm = xar_t18_st_ty_name(ty);
  const auto cls = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(op_expr, env, stbl), env, stbl);
  const auto tag = al_at_c<0>(cls);
  const auto det = al_at_c<1>(cls);
  const auto nname = xar_t11_num_name(stbl);
  const auto nom = xar_t18_st_mono_nominal_key(ty, env, stbl);
  if (al_eq(tag, al_sym("opt"))) {
    return xar_t18_st_rs_as_opt(det, ty0, ty, nm, v, env, stbl);
  } else if (al_eq(tag, al_sym("dyn"))) {
    return al_cat("((", v, ").clone())");
  } else if (al_eq(tag, al_sym("i64")) && al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
    return v;
  } else if (al_eq(tag, al_sym("i64")) && al_equal(nm, "int")) {
    return al_cat("((", v, ") as i128)");
  } else if (al_eq(tag, al_sym("int")) && al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
    return al_cat("((", v, ") as i64)");
  } else if (al_eq(tag, al_sym("int")) && al_equal(nm, "int")) {
    return v;
  } else if (al_eq(tag, al_sym("num")) && al_truthy(xar_str_eq2(nm, "i64", "fixnum"))) {
    return al_cat("(match (", v, ") { ", nname, "::Int(__n) => __n as i64, _ => panic!(\"Match narrow failed\") })");
  } else if (al_eq(tag, al_sym("num")) && al_equal(nm, "int")) {
    return al_cat("(match (", v, ") { ", nname, "::Int(__n) => __n, _ => panic!(\"Match narrow failed\") })");
  } else if (al_eq(tag, al_sym("num")) && al_truthy(xar_str_eq2(nm, "f64", "float"))) {
    return al_cat("(match (", v, ") { ", nname, "::F64(__f) => __f, _ => panic!(\"Match narrow failed\") })");
  } else if (al_eq(tag, al_sym("num")) && al_truthy(xar_str_eq2(nm, "num", "number"))) {
    return v;
  } else if ((al_eq(tag, al_sym("f64")) && al_truthy(xar_str_eq2(nm, "f64", "float"))) ||
    (al_eq(tag, al_sym("bool")) && al_truthy(xar_str_eq2(nm, "bool", "boolean")))) {
    return v;
  } else if ((al_eq(tag, al_sym("str")) &&
      (al_equal(nm, "str") || al_equal(nm, "string") || al_equal(nm, "slice"))) ||
    (al_eq(tag, al_sym("sym")) && al_truthy(xar_str_eq2(nm, "sym", "symbol"))) ||
    ((al_eq(tag, al_sym("hmap")) || al_eq(tag, al_sym("umap"))) &&
      (al_equal(nm, "map") || al_truthy(xar_t15_record_p(ty)))) ||
    (al_eq(tag, al_sym("pvec")) && al_equal(det, nm)) ||
    (al_eq(tag, al_sym("nom")) && (!al_is_null(nom)) && al_equal(det, nom))) {
    return al_cat("((", v, ").clone())");
  } else {
    return xar_t18_unsupported(al_cat("type narrow ", al_format_sexp(ty0)), "rust");
  }
}

/// Dispatch all Wave-T18 internal markers for Rust, failing closed on ambient `Val`/`AlienVal`.
// local
[[nodiscard]] std::string xar_t18_st_rs_expr(auto expr, auto env, auto stbl) {
  const auto h = al_head(expr);
  if (al_eq(h, al_sym("__xar_t18_failure"))) {
    return "panic!(\"Match failure\")";
  } else if (al_eq(h, al_sym("__xar_t18_kind"))) {
    const auto ty0 = al_head(al_tail(expr));
    const auto ty = xar_t18_st_resolve_ty(ty0, env, stbl);
    const auto nm = xar_t18_st_ty_name(ty);
    const auto op = al_nth(int64_t{2}, expr);
    const auto v = xar_t18_render_operand(op, env, stbl, "rust");
    const auto cls = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(op, env, stbl), env, stbl);
    if (al_eq(al_at_c<0>(cls), al_sym("opt"))) {
      return xar_t18_st_rs_kind_opt(al_at_c<1>(cls), ty0, ty, nm, v, env, stbl);
    } else if (al_eq(al_at_c<0>(cls), al_sym("dyn"))) {
      return xar_t18_st_rs_kind_dyn(nm, v);
    } else {
      return xar_t18_st_rs_kind_concrete(cls, ty0, ty, nm, v, env, stbl);
    }
  } else if (al_eq(h, al_sym("__xar_t18_as"))) {
    return xar_t18_st_rs_as(
      al_head(al_tail(expr)),
      al_nth(int64_t{2}, expr),
      xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "rust"),
      env,
      stbl
    );
  } else if (al_eq(h, al_sym("__xar_t18_map_has")) ||
    al_eq(h, al_sym("__xar_t18_map_get")) ||
    al_eq(h, al_sym("__xar_t18_map_get_req")) ||
    al_eq(h, al_sym("__xar_t18_map_size"))) {
    const auto m_op = al_head(al_tail(expr));
    const auto ms = xar_t18_render_operand(m_op, env, stbl, "rust");
    const auto mc = xar_t18_st_rs_classify(xar_t18_st_rs_infer_op(m_op, env, stbl), env, stbl);
    const auto tag = al_at_c<0>(mc);
    const auto inner = al_if(al_eq(tag, al_sym("opt")), [&]() { return xar_t18_st_rs_classify(al_at_c<1>(mc), env, stbl); }, [&]() { return mc; });
    const auto opt_hmap = (al_eq(tag, al_sym("opt")) &&
      (al_eq(al_at_c<0>(inner), al_sym("hmap")) ||
        al_eq(al_at_c<0>(inner), al_sym("umap")) ||
        al_eq(al_at_c<0>(inner), al_sym("dyn"))));
    const auto val_opt = al_and(
      al_eq(al_at_c<0>(inner), al_sym("hmap")),
      [&]() -> AlVal {
        return xar_ty_opt_p(xar_canon_or_nil_ty(al_at_c<1>(inner)));
      }
    );
    if (!(al_eq(tag, al_sym("hmap")) ||
      al_eq(tag, al_sym("umap")) ||
      al_eq(tag, al_sym("dyn")) ||
      al_truthy(opt_hmap))) {
      return xar_t18_unsupported("record pattern on universal map", "rust");
    } else if (al_eq(h, al_sym("__xar_t18_map_size"))) {
      if (al_truthy(opt_hmap)) {
        return al_cat("(", ms, ").as_ref().map_or(-1_i64, |__m| __m.len() as i64)");
      } else {
        return al_cat("(((", ms, ").len()) as i64)");
      }
    } else {
      const auto ks = xar_t18_render_operand(al_nth(int64_t{2}, expr), env, stbl, "rust");
      if (al_eq(h, al_sym("__xar_t18_map_has"))) {
        if (al_truthy(opt_hmap)) {
          return al_cat("(", ms, ").as_ref().map_or(false, |__m| __m.contains_key(&(", ks, ")))");
        } else {
          return al_cat("((", ms, ").contains_key(&(", ks, ")))");
        }
      } else {
        const auto lookup = al_if(al_truthy(opt_hmap), [&]() { return al_cat("(", ms, ").as_ref().and_then(|__m| __m.get(&(", ks, ")).cloned())"); }, [&]() { return al_cat("((", ms, ").get(&(", ks, ")).cloned())"); });
        if (al_eq(h, al_sym("__xar_t18_map_get_req"))) {
          return al_cat(lookup, ".expect(\"record key present\")");
        } else if (al_truthy(val_opt)) {
          return al_cat(lookup, ".flatten()");
        } else {
          return lookup;
        }
      }
    }
  } else {
    return xar_t18_unsupported(al_cat("marker ", al_format_sexp(h)), "rust");
  }
}

/// Render a Wave-T18 internal marker expression for Rust, Go, C++20, Swift, or Kotlin.
[[nodiscard]] std::string xar_t18_static_expr(auto expr, auto env, auto stbl, std::string lang) {
  if (al_equal(lang, "go")) {
    return xar_t18_st_go_expr(expr, env, stbl);
  } else if (al_equal(lang, "cpp")) {
    return xar_t18_st_cpp_expr(expr, env, stbl);
  } else if (al_equal(lang, "swift")) {
    return xar_t18_st_sw_expr(expr, env, stbl);
  } else if (al_equal(lang, "kotlin")) {
    return xar_t18_st_kt_expr(expr, env, stbl);
  } else if (al_equal(lang, "rust")) {
    return xar_t18_st_rs_expr(expr, env, stbl);
  } else {
    return xar_t18_unsupported(al_cat("marker ", al_format_sexp(al_head(expr))), lang);
  }
}

