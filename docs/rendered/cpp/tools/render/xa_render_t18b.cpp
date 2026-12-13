// [Alien pure view (cpp) | 158 fns, 0 structs | 0 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

[[nodiscard]] bool xar_t18b_impl_cons_tail_p(auto xs);
[[nodiscard]] AlVal xar_t18b_impl_params_loop(auto xs, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_dyn_methods_dfs(std::string tkey, auto stbl, auto seen, auto acc);
[[nodiscard]] AlVal xar_t18b_add_owner_methods(std::string tkey, auto ms, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_dyn_methods_supers(auto skeys, auto stbl, auto seen, auto acc);
[[nodiscard]] std::string xar_t18b_resolve_key_in_mod(std::string raw, auto tmod, auto stbl);
[[nodiscard]] bool xar_t18b_trait_has_eff_p(auto f);
[[nodiscard]] bool xar_t18b_any_p(auto xs, auto pred);
[[nodiscard]] bool xar_t18b_impl_has_eff_p(auto f);
[[nodiscard]] bool xar_t18b_hdr_has_where_eff_p(auto hdr);
[[nodiscard]] std::string xar_t18b_chk_supers_safe(auto raws, std::string scope, auto tmap, auto seen);
[[nodiscard]] AlVal xar_t18b_trait_all_assocs(std::string tkey, auto tmap, auto seen, auto acc);
[[nodiscard]] AlVal xar_t18b_trait_all_assocs_supers(auto raws, std::string scope, auto tmap, auto seen, auto acc);
[[nodiscard]] AlVal xar_t18b_mark_dyn_supers(auto raws, std::string scope, auto tmap, auto dset);
[[nodiscard]] AlVal xar_t18b_dyn_idx_trait(auto f, std::string scope, auto idx);
[[nodiscard]] AlVal xar_t18b_dyn_idx_struct(auto hdr, auto fields, std::string scope, auto idx);
[[nodiscard]] AlVal xar_t18b_dyn_idx_sfields(std::string snm, auto fields, std::string scope, auto idx);
[[nodiscard]] AlVal xar_t18b_dyn_idx_data(auto hdr, auto vs, std::string scope, auto idx);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_find_dyn_method_supers(auto raws, std::string scope, std::string mlow, auto idx, auto seen);
[[nodiscard]] AlVal xar_t18b_infer_call_ty(std::string hn, auto ts, auto idx, std::string scope);
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_dyn_walk_expr(auto x, auto vmap, auto idx, std::string scope, std::string lang);
[[nodiscard]] AlVal xar_t18b_render_assoc_vals(auto anames, auto bmap, std::string lang, auto kw, auto env, auto stbl, auto tpset);
[[nodiscard]] AlVal xar_t18b_render_rust_assoc_eqs(auto anames, auto bmap, auto kw, auto env, auto stbl, auto tpset);
[[nodiscard]] AlVal xar_t18b_assoc_tpset(auto anames, auto avars, auto acc);
[[nodiscard]] std::string xar_t18b_ts_dyn_methods(auto oms, auto env, auto stbl_tp, auto kw, auto acc);
[[nodiscard]] std::string xar_t18b_fmt_typed_params(auto fs, auto ts, std::string dflt, std::string sep, std::string jsep, auto acc);
[[nodiscard]] AlVal xar_t18b_rust_assoc_stbl(auto stbl, std::string tyvar, auto anames, auto kw);
[[nodiscard]] AlVal xar_t18b_add_self_assocs(auto anames, auto kw, auto m);
[[nodiscard]] std::string xar_t18b_rust_dyn_trait_methods(auto ms, auto tf, auto env, auto stbl_tp, auto kw, auto acc);
[[nodiscard]] std::string xar_t18b_rust_dyn_method_body(auto tf, auto dd, std::string p0, bool do_clone, auto env, auto stbl);
[[nodiscard]] std::string xar_t18b_rust_dyn_impl_items(auto ds, auto tf, auto env, auto stbl, auto kw, auto acc);
[[nodiscard]] bool xar_t18b_stbl_has_dyn_p(auto stbl);
[[nodiscard]] AlVal xar_t18b_find_impl_for_ty(auto recs, std::string want, std::string want_head);
[[nodiscard]] std::string xar_t18b_go_dyn_iface_methods(auto ms, auto env, auto stbl, auto kw, auto tpset, auto acc);
[[nodiscard]] std::string xar_t18b_go_direct_methods(auto ds, std::string tystr, std::string base, auto env, auto stbl, auto kw, auto acc);
[[nodiscard]] std::string xar_t18b_go_wrap_methods(auto oms, std::string wn, auto ty, auto bmap, auto env, auto stbl, auto kw, auto acc);
[[nodiscard]] std::string xar_t18b_go_pstruct_methods_loop(auto ds, std::string tkey, std::string base, std::string recv_ty, std::string targs, auto env, auto stbl, auto kw, auto acc);
[[nodiscard]] AlVal xar_t18b_pack_ret_ty(auto e);
[[nodiscard]] std::string xar_t18b_erl_dyn_disp_loop(auto oms, std::string tkey, auto recs, auto env, auto stbl, auto kw, auto acc);
[[nodiscard]] std::string xar_t18b_erl_dyn_clauses(std::string dname, std::string tkey, std::string owner, std::string mlow, bool is_t15, auto recs, auto pvars, auto kw, auto stbl, auto acc);
[[nodiscard]] std::string xar_t18b_cpp_dyn_vdecls(auto oms, auto abmap, auto env, auto stbl, auto kw, auto tpset, auto acc);
[[nodiscard]] std::string xar_t18b_cpp_dyn_overrides(auto oms, std::string cname, std::string tyvar, bool is_t15, auto anames, auto env, auto stbl, auto kw, auto tpset, auto acc);
[[nodiscard]] AlVal xar_t18b_cpp_model_tpset(auto anames, std::string cname, auto acc);
[[nodiscard]] std::string xar_t18b_cpp_dyn_params(auto ps, auto abmap, auto env, auto stbl, auto kw, auto tpset, auto acc);
[[nodiscard]] std::string xar_t18b_sw_dyn_methods(auto ms, int64_t lvl, auto env, auto stbl, auto kw, auto tpset, auto acc);
[[nodiscard]] std::string xar_t18b_kt_dyn_methods(auto ms, int64_t lvl, auto env, auto stbl, auto kw, auto tpset, auto acc);

/// Return true when a lowercased name (without leading `!`) is an FBIP unique container base type.
[[nodiscard]] bool xar_t18b_fbip_base_p(std::string nm) {
  return (al_truthy(xar_str_eq2(nm, "vec", "map")) ||
    al_truthy(xar_str_eq2(nm, "record", "strbuf")) ||
    al_truthy(xar_str_eq2(nm, "i64-vec", "f64-vec")) ||
    al_truthy(xar_str_eq2(nm, "f32-vec", "i32-vec")) ||
    al_truthy(xar_str_eq2(nm, "u8-vec", "pvec")));
}

/// Return true when `x` is an effect symbol (`!pure`, `!cap`, or `!e`), excluding `!`-prefixed FBIP types.
[[nodiscard]] bool xar_t18b_eff_sym_p(auto x) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(x));
      return ((al_len(s) > int64_t{1}) &&
        (al_at_c<0>(s) == int64_t{33}) &&
        (!(xar_t18b_fbip_base_p(al_sub(s, int64_t{1}, al_len(s))))));
    }()));
}

/// Return true when `x` is a trait/impl/constraint effect argument: `!e`, `!pure`, `!cap`, or `(!cap ...)`.
[[nodiscard]] bool xar_t18b_eff_arg_p(auto x) {
  return (xar_t18b_eff_sym_p(x) ||
    (al_is_pair(x) &&
      al_truthy(xar_proper_list_p(x)) &&
      al_truthy(xar_all_p(x, xar_t18b_eff_sym_p))));
}

/// Remove all effect arguments from a trait target, supertrait, or constraint argument list.
[[nodiscard]] AlVal xar_t18b_strip_eff_args(auto xs) {
  return xar_filter(
    xs,
    [=](auto x) -> AlVal {
      return (!xar_t18b_eff_arg_p(x));
    }
  );
}

/// Recognize a parameterized impl parameter list, including T18B `!e` effect vars and `:where` tails.
[[nodiscard]] bool xar_t18b_impl_cons_shape_p(auto x) {
  return (al_is_pair(x) && al_truthy(xar_proper_list_p(x)) && xar_t18b_impl_cons_tail_p(x));
}

/// Walk a parameterized impl header list, validating bare params, shorthand groups, and an optional `:where` tail.
// local
[[nodiscard]] bool xar_t18b_impl_cons_tail_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else if (al_eq(al_head(xs), al_sym(":where"))) {
    return (al_is_pair(al_tail(xs)) &&
      al_truthy(xar_all_p(
        al_tail(xs),
        [=](auto c) -> AlVal {
          return al_and(
            al_is_pair(c),
            [&]() -> AlVal {
              return al_and(
                xar_proper_list_p(c),
                [&]() -> AlVal {
                  return (al_is_sym(al_head(c)) && al_is_pair(al_tail(c)));
                }
              );
            }
          );
        }
      )));
  } else if (al_is_sym(al_head(xs)) && (!al_truthy(xar_t15_keyword_p(al_head(xs))))) {
    return xar_t18b_impl_cons_tail_p(al_tail(xs));
  } else if (al_is_pair(al_head(xs)) &&
    al_truthy(xar_proper_list_p(al_head(xs))) &&
    al_is_sym(al_head(al_head(xs))) &&
    al_truthy(xar_all_syms_p(al_tail(al_head(xs))))) {
    return xar_t18b_impl_cons_tail_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Extract normalized non-effect type parameters from a parameterized impl header, stopping at `:where`.
[[nodiscard]] AlVal xar_t18b_impl_params(auto f) {
  if (!al_truthy(xar_t15_param_impl_p(f))) {
    return nullptr;
  } else {
    return xar_t18b_impl_params_loop(al_head(al_tail(f)), nullptr);
  }
}

/// Collect normalized `(var Trait...)` impl type-parameter entries while skipping `!e` and stopping at `:where`.
// local
[[nodiscard]] AlVal xar_t18b_impl_params_loop(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (al_eq(al_head(xs), al_sym(":where"))) {
    return al_reverse(acc);
  } else if (xar_t18b_eff_sym_p(al_head(xs))) {
    return xar_t18b_impl_params_loop(al_tail(xs), acc);
  } else {
    return xar_t18b_impl_params_loop(
      al_tail(xs),
      al_cons(al_if(al_is_pair(al_head(xs)), [&]() { return al_head(xs); }, [&]() { return al_list(al_head(xs)); }), acc)
    );
  }
}

/// Recognize a `(dyn <spec>)` existential type expression.
[[nodiscard]] bool xar_t18b_dyn_type_p(auto ty) {
  return (al_is_pair(ty) &&
    al_truthy(xar_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    al_equal(al_string_downcase(al_str(al_head(ty))), "dyn") &&
    al_is_pair(al_tail(ty)) &&
    al_is_null(al_tail(al_tail(ty))));
}

/// Recognize a `(pack-dyn <spec> <expr>)` existential coercion form.
[[nodiscard]] bool xar_t18b_pack_dyn_p(auto e) {
  return (al_is_pair(e) &&
    al_truthy(xar_proper_list_p(e)) &&
    al_is_sym(al_head(e)) &&
    al_equal(al_string_downcase(al_str(al_head(e))), "pack-dyn") &&
    al_is_pair(al_tail(e)) &&
    al_is_pair(al_tail(al_tail(e))) &&
    al_is_null(al_tail(al_tail(al_tail(e)))));
}

/// Recognize renderer-internal T18B `dyn` pack and call markers.
[[nodiscard]] bool xar_t18b_dyn_form_p(std::string h) {
  return al_truthy(xar_str_eq2(h, "__xar_t18b_dyn_pack", "__xar_t18b_dyn_call"));
}

/// Return the inferred Alien type carried by a `__xar_t18b_dyn_pack` or `__xar_t18b_dyn_call` marker.
[[nodiscard]] AlVal xar_t18b_marker_ty(auto e) {
  if (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    al_is_pair(al_tail(e)) &&
    al_is_pair(al_head(al_tail(e)))) {
    const auto hn = al_str(al_head(e));
    const auto meta = al_head(al_tail(e));
    if (al_equal(hn, "__xar_t18b_dyn_pack")) {
      return al_nth(int64_t{3}, meta);
    } else if (al_equal(hn, "__xar_t18b_dyn_call")) {
      return al_nth(int64_t{4}, meta);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Walk child expressions of a `__xar_t18b_dyn_pack` or `__xar_t18b_dyn_call` inside `xar-t15-expr`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_walk_t15_dyn(auto x, auto walk_fn) {
  return std::make_tuple(al_cons(al_head(x), al_cons(al_head(al_tail(x)), xar_map_list(al_tail(al_tail(x)), walk_fn))), xar_t18b_marker_ty(x));
}

/// Recognize an associated-type binding `(= (Assoc) T)` inside a `dyn` spec.
// local
[[nodiscard]] bool xar_t18b_dyn_assoc_p(auto x) {
  return (al_is_pair(x) &&
    al_truthy(xar_proper_list_p(x)) &&
    al_eq(al_head(x), al_sym("=")) &&
    (xar_proper_list_len(x) == int64_t{3}) &&
    al_is_pair(al_head(al_tail(x))) &&
    al_truthy(xar_proper_list_p(al_head(al_tail(x)))) &&
    al_is_sym(al_head(al_head(al_tail(x)))) &&
    al_is_null(al_tail(al_head(al_tail(x)))));
}

/// Check whether an effect argument list contains the forbidden `!dyn` capability.
// local
[[nodiscard]] bool xar_t18b_has_bang_dyn_p(auto e) {
  if (al_is_sym(e)) {
    return al_equal(al_string_downcase(al_str(e)), "!dyn");
  } else if (al_is_pair(e)) {
    return (xar_t18b_has_bang_dyn_p(al_head(e)) || xar_t18b_has_bang_dyn_p(al_tail(e)));
  } else {
    return false;
  }
}

/// Partition trailing items of `(Trait E ... (= (Assoc) T) ...)` into effect args and assoc bindings.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xar_t18b_parse_dyn_items(auto xs, auto effs, auto assocs) {
  if (al_is_null(xs)) {
    return std::make_tuple(true, al_reverse(effs), al_reverse(assocs), "");
  } else if (xar_t18b_dyn_assoc_p(al_head(xs))) {
    const auto a = al_head(xs);
    return xar_t18b_parse_dyn_items(
      al_tail(xs),
      effs,
      al_cons(al_cons(al_head(al_head(al_tail(a))), al_nth(int64_t{2}, a)), assocs)
    );
  } else if (xar_t18b_eff_arg_p(al_head(xs))) {
    if (xar_t18b_has_bang_dyn_p(al_head(xs))) {
      return std::make_tuple(nullptr, nullptr, nullptr, "!dyn is not a valid effect argument");
    } else {
      return xar_t18b_parse_dyn_items(al_tail(xs), al_cons(al_head(xs), effs), assocs);
    }
  } else {
    return std::make_tuple(nullptr, nullptr, nullptr, al_cat("invalid dyn argument ", al_format_sexp(al_head(xs))));
  }
}

/// Parse a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`) into `(values ok trait-sym effs assocs err)`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_t18b_parse_dyn_spec(auto spec) {
  if (al_is_sym(spec) && (!al_is_null(spec)) && (!(al_eq(spec, true)))) {
    return std::make_tuple(true, spec, nullptr, nullptr, "");
  } else if (al_is_pair(spec) &&
    al_truthy(xar_proper_list_p(spec)) &&
    al_is_sym(al_head(spec)) &&
    (!al_is_null(al_head(spec)))) {
    const auto [ok, effs, assocs, err] = xar_t18b_parse_dyn_items(al_tail(spec), nullptr, nullptr);
    return std::make_tuple(ok, al_head(spec), effs, assocs, err);
  } else {
    return std::make_tuple(nullptr, nullptr, nullptr, nullptr, al_cat("malformed dyn spec ", al_format_sexp(spec)));
  }
}

/// Build a lowercased `assoc-name -> type` lookup map from parsed `dyn` associated-type bindings.
[[nodiscard]] AlVal xar_t18b_assoc_bind_map(auto assocs, auto acc) {
  if (!al_is_pair(assocs)) {
    return acc;
  } else {
    return xar_t18b_assoc_bind_map(
      al_tail(assocs),
      al_put(acc, al_string_downcase(al_str(al_head(al_head(assocs)))), al_tail(al_head(assocs)))
    );
  }
}

/// Return the list of erased effect-parameter symbols recorded on a trait form, or `nil`.
[[nodiscard]] AlVal xar_t18b_trait_effs(auto f) {
  if (!(al_is_pair(f) && al_is_pair(al_tail(al_tail(f))))) {
    return nullptr;
  } else {
    const auto hit = al_head(xar_filter(
      al_tail(al_tail(f)),
      [=](auto x) -> AlVal {
        return (al_is_pair(x) &&
          al_is_sym(al_head(x)) &&
          al_equal(al_str(al_head(x)), ":alien-eff-params"));
      }
    ));
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      return al_tail(hit);
    }
  }
}

/// Format a sanitized single-line effect-parameter comment for a trait declaration, or `""` when none were erased.
[[nodiscard]] std::string xar_t18b_trait_eff_comment(auto f, std::string pfx) {
  const auto es = xar_t18b_trait_effs(f);
  if (al_is_null(es)) {
    return "";
  } else {
    const auto raw = al_string_join(xar_map_list(
      es,
      [=](auto e) -> AlVal {
        return al_str(e);
      }
    ), " ");
    const auto is_blk = al_equal(pfx, " * ");
    return al_cat(pfx, "Effects: ", xar_cpp_sanitize_comment(raw, is_blk), "\n");
  }
}

/// Return true when a trait form was marked `(:alien-t18b-dyn)` by the T18B pre-pass.
[[nodiscard]] bool xar_t18b_trait_is_dyn_p(auto f) {
  return (al_is_pair(f) &&
    al_is_pair(al_tail(al_tail(f))) &&
    (!(al_is_null(al_head(xar_filter(
      al_tail(al_tail(f)),
      [=](auto x) -> AlVal {
        return (al_is_pair(x) && al_is_sym(al_head(x)) && al_equal(al_str(al_head(x)), ":alien-t18b-dyn"));
      }
    ))))));
}

/// Return true when a trait form resolved via `tkey` in `stbl` is marked `(:alien-t18b-dyn)`.
[[nodiscard]] bool xar_t18b_tkey_is_dyn_p(std::string tkey, auto stbl) {
  const auto tf = xar_trait_form_of(tkey, stbl);
  return ((!al_is_null(tf)) && xar_t18b_trait_is_dyn_p(tf));
}

/// Return true when a raw method name in `env`/`stbl` belongs to a dyn-used trait.
[[nodiscard]] bool xar_t18b_method_is_dyn_p(std::string raw, auto env, auto stbl) {
  if (al_is_null(stbl)) {
    return false;
  } else {
    const auto [tl, _mlow] = xar_method_trait_in(raw, env, stbl);
    return ((!al_is_null(tl)) && xar_t18b_tkey_is_dyn_p(tl, stbl));
  }
}

/// Collect all methods of trait `tkey` and its transitive supertraits in canonical DFS pre-order
/// (first-visit deduplication per Design Section 4.3), returning `((owner-tkey . method-decl) ...)`.
[[nodiscard]] AlVal xar_t18b_dyn_all_methods(std::string tkey, auto stbl) {
  const auto [ms, _seen] = xar_t18b_dyn_methods_dfs(tkey, stbl, AlMap{}, nullptr);
  return al_reverse(ms);
}

/// Recursive DFS pre-order collector over a trait and its `:super` headers using `stbl`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_dyn_methods_dfs(std::string tkey, auto stbl, auto seen, auto acc) {
  if (al_is_null(tkey) || al_has(seen, tkey)) {
    return std::make_tuple(acc, seen);
  } else {
    const auto tf = xar_trait_form_of(tkey, stbl);
    if (al_is_null(tf)) {
      return std::make_tuple(acc, al_put(seen, tkey, true));
    } else {
      const auto seen1 = al_put(seen, tkey, true);
      const auto acc1 = xar_t18b_add_owner_methods(tkey, xar_trait_methods(tf), acc);
      const auto skeys = xar_map_list(
        xar_trait_super_raws(tf),
        [=](auto r) -> AlVal {
          return xar_t18b_resolve_key_in_mod(al_narrow<std::string>(r), xar_key_mod(tkey), stbl);
        }
      );
      return xar_t18b_dyn_methods_supers(skeys, stbl, seen1, acc1);
    }
  }
}

/// Prepend `(owner-tkey . method-decl)` pairs onto `acc` in declaration order.
// local
[[nodiscard]] AlVal xar_t18b_add_owner_methods(std::string tkey, auto ms, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xar_t18b_add_owner_methods(tkey, al_tail(ms), al_cons(al_cons(tkey, al_head(ms)), acc));
  }
}

/// Visit supertrait keys left-to-right for `xar-t18b-dyn-methods-dfs`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_dyn_methods_supers(auto skeys, auto stbl, auto seen, auto acc) {
  if (al_is_null(skeys)) {
    return std::make_tuple(acc, seen);
  } else {
    const auto [acc1, seen1] = xar_t18b_dyn_methods_dfs(al_head(skeys), stbl, seen, acc);
    return xar_t18b_dyn_methods_supers(al_tail(skeys), stbl, seen1, acc1);
  }
}

/// Resolve a supertrait name relative to `tmod` in `stbl`.
// local
[[nodiscard]] std::string xar_t18b_resolve_key_in_mod(std::string raw, auto tmod, auto stbl) {
  const auto low = al_string_downcase(raw);
  if (al_bytes_find_byte(low, int64_t{0}, int64_t{47}) >= int64_t{0}) {
    return low;
  } else if ((!al_is_null(tmod)) && (!(al_is_null(xar_trait_form_of(al_cat(tmod, "/", low), stbl))))) {
    return al_cat(tmod, "/", low);
  } else {
    return low;
  }
}

/// Fast AST scan returning true when `forms` contains any T18B trait effect, impl effect, `:where` effect,
/// `(dyn ...)`, or `(pack-dyn ...)` construct.
[[nodiscard]] bool xar_t18b_active_p(auto todo) {
  if (!al_is_pair(todo)) {
    return false;
  } else {
    const auto x = al_head(todo);
    const auto rest = al_tail(todo);
    if (!al_is_pair(x)) {
      return xar_t18b_active_p(rest);
    } else if (al_is_sym(al_head(x)) && al_truthy(xar_str_eq2(al_str(al_head(x)), "quote", "quasiquote"))) {
      return xar_t18b_active_p(rest);
    } else if (xar_t18b_dyn_type_p(x) || xar_t18b_pack_dyn_p(x)) {
      return true;
    } else if (al_truthy(xar_trait_form_p(x)) && xar_t18b_trait_has_eff_p(x)) {
      return true;
    } else if (al_truthy(xar_impl_form_p(x)) && xar_t18b_impl_has_eff_p(x)) {
      return true;
    } else if (al_is_sym(al_head(x)) &&
      al_truthy(xar_t15_def_head_p(al_head(x))) &&
      al_is_pair(al_tail(x)) &&
      xar_t18b_hdr_has_where_eff_p(al_head(al_tail(x)))) {
      return true;
    } else {
      return xar_t18b_active_p(xar_push_list_rev(x, rest));
    }
  }
}

/// Check whether a trait header or `:super` spec carries any effect parameter or effect argument.
// local
[[nodiscard]] bool xar_t18b_trait_has_eff_p(auto f) {
  return ((al_is_pair(al_head(al_tail(f))) &&
      xar_t18b_any_p(al_tail(al_head(al_tail(f))), xar_t18b_eff_sym_p)) ||
    xar_t18b_any_p(
      xar_trait_supers(f),
      [=](auto s) -> AlVal {
        return (al_is_pair(s) && xar_t18b_any_p(al_tail(s), xar_t18b_eff_arg_p));
      }
    ));
}

/// Check whether any list element satisfies predicate `pred`.
// local
[[nodiscard]] bool xar_t18b_any_p(auto xs, auto pred) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (al_truthy(pred(al_head(xs)))) {
    return true;
  } else {
    return xar_t18b_any_p(al_tail(xs), pred);
  }
}

/// Check whether an impl form carries effect parameters, `:where`, or target effect arguments.
// local
[[nodiscard]] bool xar_t18b_impl_has_eff_p(auto f) {
  return (xar_t18b_any_p(xar_t15_impl_types(f), xar_t18b_eff_arg_p) ||
    (al_truthy(xar_t15_param_impl_p(f)) &&
      xar_t18b_any_p(
        al_head(al_tail(f)),
        [=](auto p) -> AlVal {
          return (al_eq(p, al_sym(":where")) || xar_t18b_eff_sym_p(p));
        }
      )));
}

/// Check whether a `def` header's `:where` tail carries any effect argument.
// local
[[nodiscard]] bool xar_t18b_hdr_has_where_eff_p(auto hdr) {
  const auto cs = xar_t15_where(hdr);
  return ((!al_is_null(cs)) &&
    xar_t18b_any_p(
      cs,
      [=](auto c) -> AlVal {
        return (al_is_pair(c) &&
          (!(al_eq(al_head(c), al_sym("=")))) &&
          xar_t18b_any_p(al_tail(c), xar_t18b_eff_arg_p));
      }
    ));
}

/// Attach lexical module scope to a raw declaration name unless already slash-qualified.
// local
[[nodiscard]] std::string xar_t18b_scope_key(std::string scope, std::string raw) {
  const auto low = al_string_downcase(raw);
  if (al_equal(scope, "") || (al_bytes_find_byte(low, int64_t{0}, int64_t{47}) >= int64_t{0})) {
    return low;
  } else {
    return al_cat(scope, "/", low);
  }
}

/// Resolve a trait name within `scope` against an indexed trait map `tmap`.
// local
[[nodiscard]] std::string xar_t18b_resolve_tkey(std::string raw, std::string scope, auto tmap) {
  const auto low = al_string_downcase(raw);
  const auto loc = al_if(al_equal(scope, ""), [&]() { return low; }, [&]() { return al_cat(scope, "/", low); });
  if (al_bytes_find_byte(low, int64_t{0}, int64_t{47}) >= int64_t{0}) {
    return low;
  } else if (al_has(tmap, loc)) {
    return loc;
  } else {
    return low;
  }
}

/// Index every `trait` form in `forms` (including inside inline modules) by canonical scope key.
// local
[[nodiscard]] AlVal xar_t18b_index_traits(auto forms, std::string scope, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_equal(al_str(al_head(f)), "module") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f)))) {
      return xar_t18b_index_traits(
        al_tail(forms),
        scope,
        xar_t18b_index_traits(
          al_tail(al_tail(f)),
          xar_t18b_scope_key(scope, al_str(al_head(al_tail(f)))),
          acc
        )
      );
    } else if (al_truthy(xar_trait_form_p(f))) {
      const auto [traw, _tv] = xar_trait_hdr(f);
      return xar_t18b_index_traits(
        al_tail(forms),
        scope,
        al_put(acc, xar_t18b_scope_key(scope, traw), f)
      );
    } else {
      return xar_t18b_index_traits(al_tail(forms), scope, acc);
    }
  }
}

/// Value type parameters of a trait header (with effect parameters removed).
// local
[[nodiscard]] AlVal xar_t18b_trait_vparams(auto tf) {
  if (al_is_pair(al_head(al_tail(tf)))) {
    return xar_filter(
      al_tail(al_head(al_tail(tf))),
      [=](auto p) -> AlVal {
        return (!xar_t18b_eff_sym_p(p));
      }
    );
  } else {
    return nullptr;
  }
}

/// Effect parameter symbols of a trait header.
// local
[[nodiscard]] AlVal xar_t18b_trait_eparams(auto tf) {
  if (al_is_pair(al_head(al_tail(tf)))) {
    return xar_filter(al_tail(al_head(al_tail(tf))), xar_t18b_eff_sym_p);
  } else {
    return nullptr;
  }
}

/// True when trait `tf` stays a Wave-T15 trait after effect erasure (>= 2 value params or >= 1 associated type).
// local
[[nodiscard]] bool xar_t18b_trait_is_t15_p(auto tf) {
  return ((!al_is_null(tf)) &&
    (al_is_pair(al_tail(xar_t18b_trait_vparams(tf))) || al_is_pair(xar_t15_assocs(tf))));
}

/// Check whether raw type expression `ty` mentions lowercased symbol `tv` outside associated-type projections in `aset`.
// local
[[nodiscard]] bool xar_t18b_ty_mentions_p(auto ty, std::string tv, auto aset) {
  if (al_is_sym(ty)) {
    const auto [_b, nm] = xar_strip_bang(al_string_downcase(al_str(ty)));
    return al_equal(nm, tv);
  } else if (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(aset)) &&
    al_has(aset, al_string_downcase(al_str(al_head(ty))))) {
    return false;
  } else if (al_is_pair(ty)) {
    return (xar_t18b_ty_mentions_p(al_head(ty), tv, aset) ||
      xar_t18b_ty_mentions_p(al_tail(ty), tv, aset));
  } else {
    return false;
  }
}

/// Check object safety rules O2 and O3 on each method of trait `tf` with Self variable `tv` and assoc set `aset`.
// local
[[nodiscard]] std::string xar_t18b_chk_methods_safe(auto ms, std::string tv, auto aset) {
  if (!al_is_pair(ms)) {
    return "";
  } else {
    const auto d = al_head(ms);
    const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(d);
    if (!al_is_pair(params)) {
      return al_cat("method ", mraw, " does not take Self as its first parameter");
    } else {
      const auto [_p0, ht0, ty0] = xar_split_typed_item(al_head(params));
      if (!(al_truthy(ht0) && al_is_sym(ty0) && al_equal(al_string_downcase(al_str(ty0)), tv))) {
        return al_cat("method ", mraw, " does not take Self as its first parameter");
      } else if (xar_t18b_any_p(
        al_tail(params),
        [=](auto p) -> AlVal {
          const auto [_pn, htp, typ] = xar_split_typed_item(p);
          return al_and(htp, [&]() -> AlVal { return xar_t18b_ty_mentions_p(typ, tv, aset); });
        }
      )) {
        return al_cat("method ", mraw, " mentions Self outside its receiver");
      } else if (al_truthy(has_ret) && xar_t18b_ty_mentions_p(ret, tv, aset)) {
        return al_cat("method ", mraw, " mentions Self outside its receiver");
      } else {
        return xar_t18b_chk_methods_safe(al_tail(ms), tv, aset);
      }
    }
  }
}

/// Validate object safety (O1-O4) for trait `tkey` and its transitive supertraits; returns `""` on ok or error reason.
// local
[[nodiscard]] std::string xar_t18b_chk_obj_safe(std::string tkey, auto tmap, auto seen) {
  if (al_has(seen, tkey)) {
    return "";
  } else {
    const auto tf = al_get(tmap, tkey);
    if (al_is_null(tf)) {
      return "";
    } else {
      const auto vps = xar_t18b_trait_vparams(tf);
      if (!(al_is_pair(vps) && al_is_null(al_tail(vps)))) {
        return al_cat("it has ", al_str(xar_proper_list_len(vps)), " type parameters (dyn needs exactly one)");
      } else {
        const auto tv = al_string_downcase(al_str(al_head(vps)));
        const auto as = xar_t18b_trait_all_assocs(tkey, tmap, AlMap{}, nullptr);
        const auto aset = xar_tparam_strs_to_set(
          xar_map_list(
            as,
            [=](auto a) -> AlVal {
              return al_string_downcase(al_str(a));
            }
          ),
          AlMap{}
        );
        const auto merr = xar_t18b_chk_methods_safe(xar_trait_methods(tf), tv, aset);
        if (al_len(merr) > int64_t{0}) {
          return merr;
        } else {
          return xar_t18b_chk_supers_safe(
            xar_trait_super_raws(tf),
            al_or(xar_key_mod(tkey), [&]() -> AlVal { return ""; }),
            tmap,
            al_put(seen, tkey, true)
          );
        }
      }
    }
  }
}

/// Validate object safety on every supertrait in `raws`.
// local
[[nodiscard]] std::string xar_t18b_chk_supers_safe(auto raws, std::string scope, auto tmap, auto seen) {
  if (!al_is_pair(raws)) {
    return "";
  } else {
    const auto sk = xar_t18b_resolve_tkey(al_head(raws), scope, tmap);
    const auto err = xar_t18b_chk_obj_safe(sk, tmap, seen);
    if (al_len(err) > int64_t{0}) {
      return al_cat("supertrait ", al_head(raws), " is not object safe (", err, ")");
    } else {
      return xar_t18b_chk_supers_safe(al_tail(raws), scope, tmap, seen);
    }
  }
}

/// Collect all associated-type names declared on `tkey` and its transitive supertraits.
// local
[[nodiscard]] AlVal xar_t18b_trait_all_assocs(std::string tkey, auto tmap, auto seen, auto acc) {
  if (al_has(seen, tkey)) {
    return acc;
  } else {
    const auto tf = al_get(tmap, tkey);
    if (al_is_null(tf)) {
      return acc;
    } else {
      const auto seen1 = al_put(seen, tkey, true);
      const auto acc1 = xar_rev_append(
        xar_map_list(
          xar_t15_assocs(tf),
          [=](auto a) -> AlVal {
            return al_head(al_tail(a));
          }
        ),
        acc
      );
      const auto scope = al_or(xar_key_mod(tkey), [&]() -> AlVal { return ""; });
      return xar_t18b_trait_all_assocs_supers(xar_trait_super_raws(tf), scope, tmap, seen1, acc1);
    }
  }
}

/// Accumulate associated types across supertrait names.
// local
[[nodiscard]] AlVal xar_t18b_trait_all_assocs_supers(auto raws, std::string scope, auto tmap, auto seen, auto acc) {
  if (!al_is_pair(raws)) {
    return acc;
  } else {
    const auto sk = xar_t18b_resolve_tkey(al_head(raws), scope, tmap);
    return xar_t18b_trait_all_assocs_supers(
      al_tail(raws),
      scope,
      tmap,
      seen,
      xar_t18b_trait_all_assocs(sk, tmap, seen, acc)
    );
  }
}

/// Mark `tkey` and all its transitive supertraits in `dset` as dyn-used.
// local
[[nodiscard]] AlVal xar_t18b_mark_dyn_closure(std::string tkey, auto tmap, auto dset) {
  if (al_has(dset, tkey)) {
    return dset;
  } else {
    const auto tf = al_get(tmap, tkey);
    const auto dset1 = al_put(dset, tkey, true);
    if (al_is_null(tf)) {
      return dset1;
    } else {
      return xar_t18b_mark_dyn_supers(
        xar_trait_super_raws(tf),
        al_or(xar_key_mod(tkey), [&]() -> AlVal { return ""; }),
        tmap,
        dset1
      );
    }
  }
}

/// Mark every supertrait in `raws` as dyn-used.
// local
[[nodiscard]] AlVal xar_t18b_mark_dyn_supers(auto raws, std::string scope, auto tmap, auto dset) {
  if (!al_is_pair(raws)) {
    return dset;
  } else {
    return xar_t18b_mark_dyn_supers(
      al_tail(raws),
      scope,
      tmap,
      xar_t18b_mark_dyn_closure(xar_t18b_resolve_tkey(al_head(raws), scope, tmap), tmap, dset)
    );
  }
}

/// Validate one `dyn-spec` and register its trait (and supertraits) in `dset`. As in the compiler, a `(dyn X)` list
/// whose `X` names no declared trait (a binding of a variable named `dyn`) is not a dyn type and is skipped.
// local
[[nodiscard]] AlVal xar_t18b_validate_dyn_spec(auto spec, std::string scope, std::string lang, auto tmap, auto dset) {
  const auto [ok, tsym, _effs, assocs, err] = xar_t18b_parse_dyn_spec(spec);
  if ((!al_truthy(ok)) || (!(al_has(tmap, xar_t18b_resolve_tkey(al_str(tsym), scope, tmap))))) {
    return dset;
  } else {
    const auto tkey = xar_t18b_resolve_tkey(al_str(tsym), scope, tmap);
    const auto oerr = xar_t18b_chk_obj_safe(tkey, tmap, AlMap{});
    if (al_len(oerr) > int64_t{0}) {
      throw std::runtime_error(al_str(al_cat("render: (dyn ", al_str(tsym), ") is not supported in ", lang, ": trait ", al_str(tsym), " is not object safe (", oerr, ")")));
    } else {
      const auto all_as = xar_t18b_trait_all_assocs(tkey, tmap, AlMap{}, nullptr);
      const auto bmap = xar_t18b_assoc_bind_map(assocs, AlMap{});
      const auto miss = xar_filter(
        all_as,
        [=](auto a) -> AlVal {
          return (!(al_has(bmap, al_string_downcase(al_str(a)))));
        }
      );
      if (al_is_pair(miss)) {
        throw std::runtime_error(al_str(al_cat("render: (dyn ", al_str(tsym), ") is not supported in ", lang, ": must bind associated type ", al_str(al_head(miss)))));
      } else {
        return xar_t18b_mark_dyn_closure(tkey, tmap, dset);
      }
    }
  }
}

/// Scan `forms` for all `(dyn ...)` and `(pack-dyn ...)` sites, validating object safety and building `dset`.
// local
[[nodiscard]] AlVal xar_t18b_collect_dyn_traits(auto forms, std::string scope, std::string lang, auto tmap, auto dset) {
  if (!al_is_pair(forms)) {
    return dset;
  } else {
    const auto x = al_head(forms);
    const auto rest = al_tail(forms);
    if (!al_is_pair(x)) {
      return xar_t18b_collect_dyn_traits(rest, scope, lang, tmap, dset);
    } else if (al_is_sym(al_head(x)) && al_truthy(xar_str_eq2(al_str(al_head(x)), "quote", "quasiquote"))) {
      return xar_t18b_collect_dyn_traits(rest, scope, lang, tmap, dset);
    } else if (al_is_sym(al_head(x)) &&
      al_equal(al_str(al_head(x)), "module") &&
      al_is_pair(al_tail(x)) &&
      al_is_sym(al_head(al_tail(x)))) {
      return xar_t18b_collect_dyn_traits(
        rest,
        scope,
        lang,
        tmap,
        xar_t18b_collect_dyn_traits(
          al_tail(al_tail(x)),
          xar_t18b_scope_key(scope, al_str(al_head(al_tail(x)))),
          lang,
          tmap,
          dset
        )
      );
    } else if (xar_t18b_dyn_type_p(x)) {
      return xar_t18b_collect_dyn_traits(
        rest,
        scope,
        lang,
        tmap,
        xar_t18b_validate_dyn_spec(al_head(al_tail(x)), scope, lang, tmap, dset)
      );
    } else if (xar_t18b_pack_dyn_p(x)) {
      const auto d1 = xar_t18b_validate_dyn_spec(al_head(al_tail(x)), scope, lang, tmap, dset);
      return xar_t18b_collect_dyn_traits(al_cons(al_nth(int64_t{2}, x), rest), scope, lang, tmap, d1);
    } else {
      return xar_t18b_collect_dyn_traits(xar_push_list_rev(x, rest), scope, lang, tmap, dset);
    }
  }
}

/// Remove erased effect variables in `evset` from a function's capability/effect clause, keeping concrete caps.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_strip_evset_from_cap(auto c0, auto evset) {
  if (al_is_sym(c0)) {
    if (al_has(evset, al_string_downcase(al_str(c0)))) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      return std::make_tuple(true, c0);
    }
  } else if (al_is_pair(c0) && al_truthy(xar_proper_list_p(c0))) {
    const auto kept = xar_filter(
      c0,
      [=](auto x) -> AlVal {
        return (!(al_is_sym(x) && al_has(evset, al_string_downcase(al_str(x)))));
      }
    );
    if (al_is_null(kept)) {
      return std::make_tuple(nullptr, nullptr);
    } else if (al_is_null(al_tail(kept))) {
      return std::make_tuple(true, al_head(kept));
    } else {
      return std::make_tuple(true, kept);
    }
  } else {
    return std::make_tuple(true, c0);
  }
}

/// Strip erased trait/impl effect variables `evset` from a `def` form's header capability clause.
// local
[[nodiscard]] AlVal xar_t18b_erase_def_effvars(auto d, auto evset) {
  if (al_is_null(evset) ||
    (!(al_is_pair(d) &&
      al_truthy(xar_t15_def_head_p(al_head(d))) &&
      al_is_pair(al_tail(al_tail(d)))))) {
    return d;
  } else {
    const auto rest = al_tail(al_tail(al_tail(d)));
    const auto has_ret = al_and(
      al_is_pair(rest),
      [&]() -> AlVal {
        return al_and(
          al_is_sym(al_head(rest)),
          [&]() -> AlVal {
            return al_and(
              xar_str_eq2(al_str(al_head(rest)), "->", "|->|"),
              [&]() -> AlVal {
                return al_is_pair(al_tail(rest));
              }
            );
          }
        );
      }
    );
    const auto after = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
    if (al_is_pair(after) && al_truthy(xar_cap_spec_valid_ev_p(al_head(after), evset))) {
      const auto [keep, nc] = xar_t18b_strip_evset_from_cap(al_head(after), evset);
      const auto tail = al_if(al_truthy(keep), [&]() { return al_cons(nc, al_tail(after)); }, [&]() { return al_tail(after); });
      const auto nrest = al_if(al_truthy(has_ret), [&]() { return al_cons(al_head(rest), al_cons(al_head(al_tail(rest)), tail)); }, [&]() { return tail; });
      return al_cons(al_head(d), al_cons(al_head(al_tail(d)), al_cons(al_nth(int64_t{2}, d), nrest)));
    } else {
      return d;
    }
  }
}

/// Erase effect arguments from one `:super` specification (single header or list of headers).
// local
[[nodiscard]] AlVal xar_t18b_erase_super_spec(auto sp) {
  if (al_is_pair(sp) && al_is_sym(al_head(sp))) {
    return al_cons(al_head(sp), xar_t18b_strip_eff_args(al_tail(sp)));
  } else if (al_is_pair(sp) && al_truthy(xar_proper_list_p(sp))) {
    return xar_map_list(
      sp,
      [=](auto h) -> AlVal {
        if (al_is_pair(h) && al_is_sym(al_head(h))) {
          return al_cons(al_head(h), xar_t18b_strip_eff_args(al_tail(h)));
        } else {
          return h;
        }
      }
    );
  } else {
    return sp;
  }
}

/// Rewrite trait body entries: strip effect args from `:super` and strip trait effect vars from method clauses.
// local
[[nodiscard]] AlVal xar_t18b_erase_trait_body(auto xs, auto evset, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (al_is_sym(al_head(xs)) &&
    al_equal(al_string_downcase(al_str(al_head(xs))), ":super") &&
    al_is_pair(al_tail(xs))) {
    return xar_t18b_erase_trait_body(
      al_tail(al_tail(xs)),
      evset,
      al_cons(xar_t18b_erase_super_spec(al_head(al_tail(xs))), al_cons(al_head(xs), acc))
    );
  } else if (al_is_pair(al_head(xs)) &&
    al_truthy(xar_t15_def_head_p(al_head(al_head(xs)))) &&
    al_is_pair(al_tail(al_tail(al_head(xs))))) {
    return xar_t18b_erase_trait_body(
      al_tail(xs),
      evset,
      al_cons(xar_t18b_erase_def_effvars(al_head(xs), evset), acc)
    );
  } else {
    return xar_t18b_erase_trait_body(al_tail(xs), evset, al_cons(al_head(xs), acc));
  }
}

/// Rewrite a trait declaration: erase header effect params, record `(:alien-eff-params ...)` and `(:alien-t18b-dyn)`.
// local
[[nodiscard]] AlVal xar_t18b_erase_trait(auto f, std::string scope, auto dset) {
  const auto [traw, _tv] = xar_trait_hdr(f);
  const auto tkey = xar_t18b_scope_key(scope, traw);
  const auto vps = xar_t18b_trait_vparams(f);
  const auto eps = xar_t18b_trait_eparams(f);
  const auto evset = [&]() -> AlVal {
    if (al_is_null(eps)) {
      return nullptr;
    } else {
      return xar_tparam_strs_to_set(
        xar_map_list(
          eps,
          [=](auto e) -> AlVal {
            return al_string_downcase(al_str(e));
          }
        ),
        AlMap{}
      );
    }
  }();
  const auto nhdr = al_if(al_is_pair(al_head(al_tail(f))), [&]() { return al_cons(al_head(al_head(al_tail(f))), vps); }, [&]() { return al_head(al_tail(f)); });
  const auto nbody0 = xar_t18b_erase_trait_body(al_tail(al_tail(f)), evset, nullptr);
  const auto nbody1 = al_if(al_is_null(eps), [&]() { return nbody0; }, [&]() { return xar_append_fast(nbody0, al_list(al_cons(al_sym(":alien-eff-params"), eps))); });
  const auto nbody = al_if(al_has(dset, tkey), [&]() { return xar_append_fast(nbody1, al_list(al_list(al_sym(":alien-t18b-dyn")))); }, [&]() { return nbody1; });
  return al_cons(al_head(f), al_cons(nhdr, nbody));
}

/// Split a list at `:where` into `(values before after-where)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_split_where(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(al_reverse(acc), nullptr);
  } else if (al_eq(al_head(xs), al_sym(":where"))) {
    return std::make_tuple(al_reverse(acc), al_tail(xs));
  } else {
    return xar_t18b_split_where(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Erase effect arguments from every non-equality constraint in a `:where` list.
// local
[[nodiscard]] AlVal xar_t18b_erase_where(auto cs) {
  return xar_map_list(
    cs,
    [=](auto c) -> AlVal {
      if (al_is_pair(c) && al_is_sym(al_head(c)) && (!(al_eq(al_head(c), al_sym("="))))) {
        return al_cons(al_head(c), xar_t18b_strip_eff_args(al_tail(c)));
      } else {
        return c;
      }
    }
  );
}

/// Check whether a single erased `:where` constraint `(Trait v)` can fold into shorthand on a declared param `v`.
// local
[[nodiscard]] bool xar_t18b_foldable_unary_c_p(auto c, auto pset, std::string scope, auto tmap, auto allow_t15) {
  return (al_is_pair(c) &&
    al_is_sym(al_head(c)) &&
    (!(al_eq(al_head(c), al_sym("=")))) &&
    al_is_pair(al_tail(c)) &&
    al_is_null(al_tail(al_tail(c))) &&
    al_is_sym(al_head(al_tail(c))) &&
    al_has(pset, al_string_downcase(al_str(al_head(al_tail(c))))) &&
    (al_truthy(allow_t15) ||
      al_truthy([&]() -> AlVal {
        const auto tf = al_get(tmap, xar_t18b_resolve_tkey(al_str(al_head(c)), scope, tmap));
        return (!xar_t18b_trait_is_t15_p(tf));
      }())));
}

/// Add trait `tr` to parameter `v`'s shorthand constraint list in `ps`.
// local
[[nodiscard]] AlVal xar_t18b_add_shorthand_c(auto ps, std::string vlow, auto tr) {
  return xar_map_list(
    ps,
    [=](auto p) -> AlVal {
      const auto pn = xar_tparam_elt_name(p);
      const auto cur = al_if(al_is_pair(p), [&]() { return p; }, [&]() { return al_list(p); });
      if (al_equal(pn, vlow)) {
        return xar_append_fast(cur, al_list(tr));
      } else {
        return p;
      }
    }
  );
}

/// Fold every unary `:where` constraint in `cs` onto the matching parameter in `ps`.
// local
[[nodiscard]] AlVal xar_t18b_fold_where_into_params(auto ps, auto cs) {
  if (!al_is_pair(cs)) {
    return ps;
  } else {
    const auto c = al_head(cs);
    return xar_t18b_fold_where_into_params(
      xar_t18b_add_shorthand_c(
        ps,
        al_string_downcase(al_str(al_head(al_tail(c)))),
        al_head(c)
      ),
      al_tail(cs)
    );
  }
}

/// Rewrite a generic `def` header: erase effect arguments from `:where`, folding pure-unary non-T15 constraints into shorthand.
// local
[[nodiscard]] AlVal xar_t18b_erase_def_hdr(auto hdr, std::string scope, auto tmap) {
  if (!al_is_pair(hdr)) {
    return hdr;
  } else {
    const auto [ps0, cs0] = xar_t18b_split_where(al_tail(hdr), nullptr);
    if (al_is_null(cs0)) {
      return hdr;
    } else {
      const auto cs = xar_t18b_erase_where(cs0);
      const auto vsyms = xar_filter(
        ps0,
        [=](auto p) -> AlVal {
          return (!xar_t18b_eff_sym_p(p));
        }
      );
      const auto pset = xar_tparam_strs_to_set(xar_map_list(vsyms, xar_tparam_elt_name), AlMap{});
      const auto can_fold = xar_all_p(
        cs,
        [=](auto c) -> AlVal {
          return xar_t18b_foldable_unary_c_p(c, pset, scope, tmap, nullptr);
        }
      );
      if (al_truthy(can_fold)) {
        return al_cons(al_head(hdr), xar_t18b_fold_where_into_params(ps0, cs));
      } else {
        return al_cons(al_head(hdr), xar_append_fast(ps0, al_cons(al_sym(":where"), cs)));
      }
    }
  }
}

/// Rewrite an `impl` declaration: strip target effect args, fold parameterized impl `:where`, strip impl effect vars from members.
// local
[[nodiscard]] AlVal xar_t18b_erase_impl(auto f, std::string scope, std::string lang, auto tmap) {
  const auto is_param = xar_t15_param_impl_p(f);
  const auto hdr0 = al_if(al_truthy(is_param), [&]() { return al_nth(int64_t{2}, f); }, [&]() { return al_head(al_tail(f)); });
  const auto nhdr = al_cons(al_head(hdr0), xar_t18b_strip_eff_args(al_tail(hdr0)));
  const auto body0 = al_if(al_truthy(is_param), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); });
  if (!al_truthy(is_param)) {
    return al_cons(al_head(f), al_cons(nhdr, body0));
  } else {
    const auto [ps0, cs0] = xar_t18b_split_where(al_head(al_tail(f)), nullptr);
    const auto vps = xar_filter(
      ps0,
      [=](auto p) -> AlVal {
        return (!xar_t18b_eff_sym_p(p));
      }
    );
    const auto eps = xar_filter(ps0, xar_t18b_eff_sym_p);
    const auto evset = [&]() -> AlVal {
      if (al_is_null(eps)) {
        return nullptr;
      } else {
        return xar_tparam_strs_to_set(
          xar_map_list(
            eps,
            [=](auto e) -> AlVal {
              return al_string_downcase(al_str(e));
            }
          ),
          AlMap{}
        );
      }
    }();
    const auto cs = xar_t18b_erase_where(cs0);
    const auto pset = xar_tparam_strs_to_set(xar_map_list(vps, xar_tparam_elt_name), AlMap{});
    const auto bad = xar_filter(
      cs,
      [=](auto c) -> AlVal {
        return (!(xar_t18b_foldable_unary_c_p(c, pset, scope, tmap, true)));
      }
    );
    if (al_is_pair(bad)) {
      throw std::runtime_error(al_str(al_cat("render: non-unary :where constraint ", al_format_sexp(al_head(bad)), " in parameterized impl is not supported in ", lang)));
    } else {
      const auto folded = xar_t18b_fold_where_into_params(vps, cs);
      const auto nbody = xar_map_list(
        body0,
        [=](auto d) -> AlVal {
          return xar_t18b_erase_def_effvars(d, evset);
        }
      );
      if (al_is_null(folded)) {
        return al_cons(al_head(f), al_cons(nhdr, nbody));
      } else {
        return al_cons(al_head(f), al_cons(folded, al_cons(nhdr, nbody)));
      }
    }
  }
}

/// Rewrite top-level and inline-module forms in `xar-t18b-prepare-pre`.
// local
[[nodiscard]] AlVal xar_t18b_erase_forms(auto forms, std::string scope, std::string lang, auto tmap, auto dset, auto acc) {
  if (!al_is_pair(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    const auto nf = [&]() -> AlVal {
      if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
        return f;
      } else if (al_equal(al_str(al_head(f)), "module") &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_head(al_tail(f)))) {
        return al_cons(al_head(f), al_cons(al_head(al_tail(f)), xar_t18b_erase_forms(
          al_tail(al_tail(f)),
          xar_t18b_scope_key(scope, al_str(al_head(al_tail(f)))),
          lang,
          tmap,
          dset,
          nullptr
        )));
      } else if (al_truthy(xar_trait_form_p(f))) {
        return xar_t18b_erase_trait(f, scope, dset);
      } else if (al_truthy(xar_impl_form_p(f))) {
        return xar_t18b_erase_impl(f, scope, lang, tmap);
      } else if (al_truthy(xar_t15_def_head_p(al_head(f))) &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f)))) {
        return al_cons(al_head(f), al_cons(xar_t18b_erase_def_hdr(al_head(al_tail(f)), scope, tmap), al_tail(al_tail(f))));
      } else {
        return f;
      }
    }();
    return xar_t18b_erase_forms(al_tail(forms), scope, lang, tmap, dset, al_cons(nf, acc));
  }
}

/// Wave-T18B Phase 1 pre-pass (runs before `xar-t11-desugar`): erase effects from traits, impls, and `:where`
/// constraints, validate object safety for all `dyn` traits, and mark dyn-used traits.
[[nodiscard]] AlVal xar_t18b_prepare_pre(auto forms, std::string lang) {
  if (al_equal(lang, "compact") || (!xar_t18b_active_p(forms))) {
    return forms;
  } else {
    const auto tmap = xar_t18b_index_traits(forms, "", AlMap{});
    const auto dset = xar_t18b_collect_dyn_traits(forms, "", lang, tmap, AlMap{});
    return xar_t18b_erase_forms(forms, "", lang, tmap, dset, nullptr);
  }
}

/// Fast scan returning true when `forms` contains any `(dyn ...)` type or `(pack-dyn ...)` expression.
// local
[[nodiscard]] bool xar_t18b_has_dyn_p(auto todo) {
  if (!al_is_pair(todo)) {
    return false;
  } else {
    const auto x = al_head(todo);
    const auto rest = al_tail(todo);
    if (!al_is_pair(x)) {
      return xar_t18b_has_dyn_p(rest);
    } else if (al_is_sym(al_head(x)) && al_truthy(xar_str_eq2(al_str(al_head(x)), "quote", "quasiquote"))) {
      return xar_t18b_has_dyn_p(rest);
    } else if (xar_t18b_dyn_type_p(x) || xar_t18b_pack_dyn_p(x)) {
      return true;
    } else {
      return xar_t18b_has_dyn_p(xar_push_list_rev(x, rest));
    }
  }
}

/// Index traits, struct constructors/accessors, ADT constructors, aliases, and function return types for dyn lowering.
// local
[[nodiscard]] AlVal xar_t18b_dyn_index(auto forms, std::string scope, auto idx) {
  if (!al_is_pair(forms)) {
    return idx;
  } else {
    const auto f = al_head(forms);
    const auto hn = al_if((al_is_pair(f) && al_is_sym(al_head(f))), [&]() { return al_string_downcase(al_str(al_head(f))); }, [&]() { return ""; });
    const auto idx1 = [&]() -> AlVal {
      if (al_equal(hn, "module") && al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f)))) {
        return xar_t18b_dyn_index(
          al_tail(al_tail(f)),
          xar_t18b_scope_key(scope, al_str(al_head(al_tail(f)))),
          idx
        );
      } else if (al_truthy(xar_trait_form_p(f))) {
        return xar_t18b_dyn_idx_trait(f, scope, idx);
      } else if (al_truthy(xar_str_eq2(hn, "struct", "defstruct")) && al_is_pair(al_tail(f))) {
        return xar_t18b_dyn_idx_struct(al_head(al_tail(f)), al_tail(al_tail(f)), scope, idx);
      } else if (al_truthy(xar_str_eq2(hn, "data", "deftype")) && al_is_pair(al_tail(f))) {
        return xar_t18b_dyn_idx_data(al_head(al_tail(f)), al_tail(al_tail(f)), scope, idx);
      } else if (al_equal(hn, "type") &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_head(al_tail(f))) &&
        al_is_pair(al_tail(al_tail(f)))) {
        return al_put(idx, al_cat("alias/", xar_t18b_scope_key(scope, al_str(al_head(al_tail(f))))), al_nth(int64_t{2}, f));
      } else if (al_is_pair(f) &&
        al_truthy(xar_t15_def_head_p(al_head(f))) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        const auto hdr = al_head(al_tail(f));
        const auto nm = al_str(al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; }));
        const auto rt = xar_t15_return(al_tail(al_tail(al_tail(f))));
        if (al_is_null(rt)) {
          return idx;
        } else {
          return al_put(idx, al_cat("ret/", xar_t18b_scope_key(scope, nm)), rt);
        }
      } else {
        return idx;
      }
    }();
    return xar_t18b_dyn_index(al_tail(forms), scope, idx1);
  }
}

/// Index a trait form and its method declarations into `idx`.
// local
[[nodiscard]] AlVal xar_t18b_dyn_idx_trait(auto f, std::string scope, auto idx) {
  const auto [traw, _tv] = xar_trait_hdr(f);
  const auto tkey = xar_t18b_scope_key(scope, traw);
  return al_put(idx, al_cat("trait/", tkey), f);
}

/// Index struct constructors (`S`, `make-S`) and field accessors (`S-field`) into `idx`.
// local
[[nodiscard]] AlVal xar_t18b_dyn_idx_struct(auto hdr, auto fields, std::string scope, auto idx) {
  const auto nm = al_str(al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; }));
  const auto k1 = xar_t18b_scope_key(scope, nm);
  const auto k2 = xar_t18b_scope_key(scope, al_cat("make-", nm));
  const auto i1 = al_put(al_put(idx, al_cat("ret/", k1), hdr), al_cat("ret/", k2), hdr);
  return xar_t18b_dyn_idx_sfields(nm, fields, scope, i1);
}

/// Index each field accessor `S-field -> field-type` into `idx`.
// local
[[nodiscard]] AlVal xar_t18b_dyn_idx_sfields(std::string snm, auto fields, std::string scope, auto idx) {
  if (!al_is_pair(fields)) {
    return idx;
  } else {
    const auto [fsym, ht, fty] = xar_split_typed_item(al_head(fields));
    const auto idx1 = al_if(al_truthy(ht), [&]() { return al_put(idx, al_cat("ret/", xar_t18b_scope_key(scope, al_cat(snm, "-", al_str(fsym)))), fty); }, [&]() { return idx; });
    return xar_t18b_dyn_idx_sfields(snm, al_tail(fields), scope, idx1);
  }
}

/// Index ADT variant constructors into `idx`.
// local
[[nodiscard]] AlVal xar_t18b_dyn_idx_data(auto hdr, auto vs, std::string scope, auto idx) {
  if (!al_is_pair(vs)) {
    return idx;
  } else {
    const auto v = al_head(vs);
    const auto nm = al_str(al_if(al_is_pair(v), [&]() { return al_head(v); }, [&]() { return v; }));
    const auto k = xar_t18b_scope_key(scope, nm);
    return xar_t18b_dyn_idx_data(hdr, al_tail(vs), scope, al_put(idx, al_cat("ret/", k), hdr));
  }
}

/// Look up an entry under `ns` in `idx`, checking lexical `scope` first then top level.
// local
[[nodiscard]] AlVal xar_t18b_idx_get(auto idx, std::string ns, std::string raw, std::string scope) {
  const auto low = al_string_downcase(raw);
  const auto loc = al_if(al_equal(scope, ""), [&]() { return low; }, [&]() { return al_cat(scope, "/", low); });
  if (al_bytes_find_byte(low, int64_t{0}, int64_t{47}) >= int64_t{0}) {
    return al_get(idx, al_cat(ns, low));
  } else if (al_has(idx, al_cat(ns, loc))) {
    return al_get(idx, al_cat(ns, loc));
  } else {
    return al_get(idx, al_cat(ns, low));
  }
}

/// Expand top-level or scoped type aliases up to `lim` hops so `(type MyDyn (dyn Source))` resolves cleanly.
// local
[[nodiscard]] AlVal xar_t18b_expand_alias(auto ty, auto idx, std::string scope, int64_t lim) {
  if ((lim <= int64_t{0}) || (!al_is_sym(ty))) {
    return ty;
  } else {
    const auto hit = xar_t18b_idx_get(idx, "alias/", al_str(ty), scope);
    if (al_is_null(hit)) {
      return ty;
    } else {
      return xar_t18b_expand_alias(hit, idx, scope, al_fx_sub(lim, int64_t{1}));
    }
  }
}

/// Unwrap aliases and optional `(? T)` around a `(dyn ...)` type when resolving a method receiver.
// local
[[nodiscard]] AlVal xar_t18b_as_dyn_type(auto ty, auto idx, std::string scope) {
  const auto t1 = xar_t18b_expand_alias(ty, idx, scope, int64_t{8});
  if (xar_t18b_dyn_type_p(t1)) {
    return t1;
  } else if (al_is_pair(t1) &&
    al_is_sym(al_head(t1)) &&
    al_equal(al_str(al_head(t1)), "?") &&
    al_is_pair(al_tail(t1))) {
    const auto t2 = xar_t18b_expand_alias(al_head(al_tail(t1)), idx, scope, int64_t{8});
    if (xar_t18b_dyn_type_p(t2)) {
      return t2;
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Find method `mlow` on trait `tkey` or any transitive supertrait in `idx`, returning `(values owner-tkey method-decl)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_find_dyn_method(std::string tkey, std::string mlow, auto idx, auto seen) {
  if (al_has(seen, tkey)) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto tf = al_get(idx, al_cat("trait/", tkey));
    if (al_is_null(tf)) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      const auto hit = al_head(xar_filter(
        xar_trait_methods(tf),
        [=](auto d) -> AlVal {
          return al_equal(al_string_downcase(al_str(al_head(d))), mlow);
        }
      ));
      if (!al_is_null(hit)) {
        return std::make_tuple(tkey, hit);
      } else {
        return xar_t18b_find_dyn_method_supers(
          xar_trait_super_raws(tf),
          al_or(xar_key_mod(tkey), [&]() -> AlVal { return ""; }),
          mlow,
          idx,
          al_put(seen, tkey, true)
        );
      }
    }
  }
}

/// Search supertraits for method `mlow` in `xar-t18b-find-dyn-method`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_find_dyn_method_supers(auto raws, std::string scope, std::string mlow, auto idx, auto seen) {
  if (!al_is_pair(raws)) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto low = al_string_downcase(al_head(raws));
    const auto sk = [&]() -> AlVal {
      if (al_equal(scope, "") || (al_bytes_find_byte(low, int64_t{0}, int64_t{47}) >= int64_t{0})) {
        return low;
      } else if (al_has(idx, al_cat("trait/", scope, "/", low))) {
        return al_cat(scope, "/", low);
      } else {
        return low;
      }
    }();
    const auto [ok, d] = xar_t18b_find_dyn_method(sk, mlow, idx, seen);
    if (!al_is_null(ok)) {
      return std::make_tuple(ok, d);
    } else {
      return xar_t18b_find_dyn_method_supers(al_tail(raws), scope, mlow, idx, seen);
    }
  }
}

/// Substitute associated-type projections `(Elem s)` or bare `Elem` in `ty` using `dyn` spec bindings `bmap`.
[[nodiscard]] AlVal xar_t18b_subst_assocs(auto ty, auto bmap) {
  if (al_is_null(ty) || al_is_null(bmap)) {
    return ty;
  } else if (al_is_sym(ty)) {
    return al_map_get_or(bmap, al_string_downcase(al_str(ty)), ty);
  } else if (al_is_pair(ty) && al_is_sym(al_head(ty))) {
    const auto hit = al_get(bmap, al_string_downcase(al_str(al_head(ty))));
    if (!al_is_null(hit)) {
      return hit;
    } else {
      return al_cons(al_head(ty), xar_map_list(
        al_tail(ty),
        [=](auto x) -> AlVal {
          return xar_t18b_subst_assocs(x, bmap);
        }
      ));
    }
  } else if (al_is_pair(ty)) {
    return al_cons(xar_t18b_subst_assocs(al_head(ty), bmap), xar_t18b_subst_assocs(al_tail(ty), bmap));
  } else {
    return ty;
  }
}

/// Bind parameter types into `vmap` (`var-low -> raw-type-or-nil`) for `xar-t18b-dyn-walk-expr`.
// local
[[nodiscard]] AlVal xar_t18b_bind_params(auto ps, auto vmap) {
  if (!al_is_pair(ps)) {
    return vmap;
  } else if (al_is_sym(al_head(ps)) && al_equal(al_string_downcase(al_str(al_head(ps))), "&rest")) {
    return xar_t18b_bind_params(al_tail(ps), vmap);
  } else {
    const auto [psym, ht, ty] = xar_split_typed_item(al_head(ps));
    return xar_t18b_bind_params(
      al_tail(ps),
      al_put(vmap, al_string_downcase(al_str(psym)), al_if(al_truthy(ht), [&]() { return ty; }, [&]() { return nullptr; }))
    );
  }
}

/// Infer element type of a container type expression for `car`, `at`, `vec-ref`, `get`, etc.
// local
[[nodiscard]] AlVal xar_t18b_elem_type(std::string hn, auto cty0, auto idx, std::string scope) {
  const auto cty = xar_t18b_expand_alias(cty0, idx, scope, int64_t{8});
  if (al_is_pair(cty) && al_is_sym(al_head(cty)) && al_is_pair(al_tail(cty))) {
    const auto [_b, chn] = xar_strip_bang(al_string_downcase(al_str(al_head(cty))));
    if ((al_equal(hn, "car") || al_equal(hn, "list-head-or")) &&
      (al_equal(chn, "list") || al_equal(chn, "pair"))) {
      return al_head(al_tail(cty));
    } else if ((al_equal(hn, "at") ||
        al_equal(hn, "vec-ref") ||
        al_equal(hn, "pvec-ref") ||
        al_equal(hn, "vec-get-or") ||
        al_equal(hn, "pvec-get-or") ||
        al_equal(hn, "nth") ||
        al_equal(hn, "elt")) &&
      (al_equal(chn, "vec") || al_equal(chn, "pvec") || al_equal(chn, "list"))) {
      return al_head(al_tail(cty));
    } else if ((al_equal(hn, "get") ||
        al_equal(hn, "map-get") ||
        al_equal(hn, "get-or") ||
        al_equal(hn, "map-get-or")) &&
      al_equal(chn, "map") &&
      al_is_pair(al_tail(al_tail(cty)))) {
      return al_nth(int64_t{2}, cty);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Walk a list of expressions under `vmap`, returning `(values new-exprs inferred-types)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_walk_exprs(auto xs, auto vmap, auto idx, std::string scope, std::string lang, auto acc_e, auto acc_t) {
  if (!al_is_pair(xs)) {
    return std::make_tuple(al_reverse(acc_e), al_reverse(acc_t));
  } else {
    const auto [e, ty] = xar_t18b_dyn_walk_expr(al_head(xs), vmap, idx, scope, lang);
    return xar_t18b_walk_exprs(
      al_tail(xs),
      vmap,
      idx,
      scope,
      lang,
      al_cons(e, acc_e),
      al_cons(ty, acc_t)
    );
  }
}

/// Walk `let` / `let*` / `par-let` bindings, threading inferred local types into `inner`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_walk_let(auto bs, auto outer, auto inner, bool star, auto idx, std::string scope, std::string lang, auto acc) {
  if (!al_is_pair(bs)) {
    return std::make_tuple(al_reverse(acc), inner);
  } else {
    const auto b = al_head(bs);
    if (!(al_is_pair(b) && al_is_pair(al_tail(b)))) {
      return xar_t18b_walk_let(al_tail(bs), outer, inner, star, idx, scope, lang, al_cons(b, acc));
    } else {
      const auto [sym, ht, dty] = xar_split_let_lhs(al_head(b));
      const auto [e, ity] = xar_t18b_dyn_walk_expr(
        al_head(al_tail(b)),
        al_if(star, [&]() { return inner; }, [&]() { return outer; }),
        idx,
        scope,
        lang
      );
      const auto ty = al_if(al_truthy(ht), [&]() { return dty; }, [&]() { return ity; });
      return xar_t18b_walk_let(
        al_tail(bs),
        outer,
        al_put(inner, al_string_downcase(al_str(sym)), ty),
        star,
        idx,
        scope,
        lang,
        al_cons(al_cons(al_head(b), al_cons(e, al_tail(al_tail(b)))), acc)
      );
    }
  }
}

/// Walk `match` / `cond` / `case` clauses while clearing shadowed match binders.
// local
[[nodiscard]] AlVal xar_t18b_walk_clauses(auto cls, std::string mode, auto vmap, auto idx, std::string scope, std::string lang, auto acc) {
  if (!al_is_pair(cls)) {
    return al_reverse(acc);
  } else {
    const auto c = al_head(cls);
    if (!al_is_pair(c)) {
      return xar_t18b_walk_clauses(al_tail(cls), mode, vmap, idx, scope, lang, al_cons(c, acc));
    } else {
      const auto [hd, _ht] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_equal(mode, "cond")) {
          return xar_t18b_dyn_walk_expr(al_head(c), vmap, idx, scope, lang);
        } else {
          return std::make_tuple(al_head(c), nullptr);
        }
      }();
      const auto [bs, _ts] = xar_t18b_walk_exprs(al_tail(c), vmap, idx, scope, lang, nullptr, nullptr);
      return xar_t18b_walk_clauses(
        al_tail(cls),
        mode,
        vmap,
        idx,
        scope,
        lang,
        al_cons(al_cons(hd, bs), acc)
      );
    }
  }
}

/// Lower a `(pack-dyn spec expr)` expression into `(__xar_t18b_dyn_pack meta expr2)`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_lower_pack(auto x, auto vmap, auto idx, std::string scope, std::string lang) {
  const auto spec = al_head(al_tail(x));
  const auto [_ok, tsym, _effs, _assocs, _err] = xar_t18b_parse_dyn_spec(spec);
  const auto [e2, cty0] = xar_t18b_dyn_walk_expr(al_nth(int64_t{2}, x), vmap, idx, scope, lang);
  const auto low = al_string_downcase(al_str(tsym));
  const auto tkey = [&]() -> AlVal {
    if (al_equal(scope, "") || (al_bytes_find_byte(low, int64_t{0}, int64_t{47}) >= int64_t{0})) {
      return low;
    } else if (al_has(idx, al_cat("trait/", scope, "/", low))) {
      return al_cat(scope, "/", low);
    } else {
      return low;
    }
  }();
  const auto cty = al_if(al_is_null(cty0), [&]() { return nullptr; }, [&]() { return xar_t18b_expand_alias(cty0, idx, scope, int64_t{8}); });
  const auto ret_ty = al_list(al_sym("dyn"), spec);
  return std::make_tuple(al_list(al_sym("__xar_t18b_dyn_pack"), al_list(tkey, cty, spec, ret_ty), e2), ret_ty);
}

/// Lower a call expression, emitting `__xar_t18b_dyn_call` when arg 0 has a `(dyn ...)` type and callee is its method.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_lower_call(auto x, auto vmap, auto idx, std::string scope, std::string lang) {
  const auto hd = al_head(x);
  const auto hn = al_string_downcase(al_str(hd));
  const auto [es, ts] = xar_t18b_walk_exprs(al_tail(x), vmap, idx, scope, lang, nullptr, nullptr);
  const auto shadowed = al_has(vmap, hn);
  const auto dty = al_if(((!al_truthy(shadowed)) && al_is_pair(ts) && (!al_is_null(al_head(ts)))), [&]() { return xar_t18b_as_dyn_type(al_head(ts), idx, scope); }, [&]() { return nullptr; });
  if (!al_is_null(dty)) {
    const auto [_ok, tsym, _effs, assocs, _err] = xar_t18b_parse_dyn_spec(al_head(al_tail(dty)));
    const auto low = al_string_downcase(al_str(tsym));
    const auto tkey = [&]() -> AlVal {
      if (al_equal(scope, "") || (al_bytes_find_byte(low, int64_t{0}, int64_t{47}) >= int64_t{0})) {
        return low;
      } else if (al_has(idx, al_cat("trait/", scope, "/", low))) {
        return al_cat(scope, "/", low);
      } else {
        return low;
      }
    }();
    const auto mlow = xar_key_base(hn);
    const auto [owner, mdecl] = xar_t18b_find_dyn_method(tkey, mlow, idx, AlMap{});
    if (!al_is_null(owner)) {
      const auto [mraw, _ps, has_ret, rty0] = xar_trait_method_parts(mdecl);
      const auto rty = al_if(al_truthy(has_ret), [&]() { return xar_t18b_subst_assocs(rty0, xar_t18b_assoc_bind_map(assocs, AlMap{})); }, [&]() { return nullptr; });
      return std::make_tuple(al_cons(al_sym("__xar_t18b_dyn_call"), al_cons(al_list(tkey, owner, al_sym(mraw), al_head(al_tail(dty)), rty), es)), rty);
    } else {
      return std::make_tuple(al_cons(hd, es), xar_t18b_infer_call_ty(hn, ts, idx, scope));
    }
  } else {
    return std::make_tuple(al_cons(hd, es), xar_t18b_infer_call_ty(hn, ts, idx, scope));
  }
}

/// Infer the result type of a non-dyn call expression from builtins, container accessors, and indexed signatures.
// local
[[nodiscard]] AlVal xar_t18b_infer_call_ty(std::string hn, auto ts, auto idx, std::string scope) {
  if ((al_equal(hn, "car") ||
      al_equal(hn, "list-head-or") ||
      al_equal(hn, "at") ||
      al_equal(hn, "vec-ref") ||
      al_equal(hn, "pvec-ref") ||
      al_equal(hn, "vec-get-or") ||
      al_equal(hn, "pvec-get-or") ||
      al_equal(hn, "get") ||
      al_equal(hn, "map-get") ||
      al_equal(hn, "get-or") ||
      al_equal(hn, "map-get-or")) &&
    al_is_pair(ts) &&
    (!al_is_null(al_head(ts)))) {
    return xar_t18b_elem_type(hn, al_head(ts), idx, scope);
  } else if ((al_equal(hn, "nth") || al_equal(hn, "elt")) &&
    al_is_pair(ts) &&
    al_is_pair(al_tail(ts)) &&
    (!al_is_null(al_head(al_tail(ts))))) {
    return xar_t18b_elem_type(hn, al_head(al_tail(ts)), idx, scope);
  } else if (al_equal(hn, "cdr") && al_is_pair(ts)) {
    return al_head(ts);
  } else if ((al_equal(hn, "vec-append") ||
      al_equal(hn, "vec-push") ||
      al_equal(hn, "vec-sub") ||
      al_equal(hn, "vec-take") ||
      al_equal(hn, "vec-drop") ||
      al_equal(hn, "vec-tail")) &&
    al_is_pair(ts)) {
    return al_head(ts);
  } else if (al_equal(hn, "list") && al_is_pair(ts) && (!al_is_null(al_head(ts)))) {
    return al_list(al_sym("list"), al_head(ts));
  } else if (al_equal(hn, "vec") && al_is_pair(ts) && (!al_is_null(al_head(ts)))) {
    return al_list(al_sym("vec"), al_head(ts));
  } else if (al_equal(hn, "+") ||
    al_equal(hn, "-") ||
    al_equal(hn, "*") ||
    al_equal(hn, "fx+") ||
    al_equal(hn, "fx-") ||
    al_equal(hn, "len")) {
    return al_sym("i64");
  } else if (al_equal(hn, "cat") || al_equal(hn, "str") || al_equal(hn, "sub")) {
    return al_sym("str");
  } else if (al_equal(hn, "f64+") || al_equal(hn, "f64-")) {
    return al_sym("f64");
  } else if (al_equal(hn, "=") || al_equal(hn, "not") || al_equal(hn, "null")) {
    return al_sym("bool");
  } else {
    return xar_t18b_idx_get(idx, "ret/", hn, scope);
  }
}

/// Walk one expression in `xar-t18b-prepare-dyn`, lowering `pack-dyn` and `dyn` method calls.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_dyn_walk_expr(auto x, auto vmap, auto idx, std::string scope, std::string lang) {
  if (al_is_f64(x)) {
    return std::make_tuple(x, al_sym("f64"));
  } else if (al_is_int(x)) {
    return std::make_tuple(x, al_sym("i64"));
  } else if (al_is_str(x)) {
    return std::make_tuple(x, al_sym("str"));
  } else if (al_eq(x, true)) {
    return std::make_tuple(x, al_sym("bool"));
  } else if (al_is_sym(x) && (!al_is_null(x))) {
    return std::make_tuple(x, al_or(
      al_get(vmap, al_string_downcase(al_str(x))),
      [&]() -> AlVal {
        return xar_t18b_idx_get(idx, "ret/", al_str(x), scope);
      }
    ));
  } else if (!(al_is_pair(x) && al_truthy(xar_proper_list_p(x)))) {
    return std::make_tuple(x, nullptr);
  } else if (!al_is_sym(al_head(x))) {
    const auto [es, _ts] = xar_t18b_walk_exprs(x, vmap, idx, scope, lang, nullptr, nullptr);
    return std::make_tuple(es, nullptr);
  } else {
    const auto h = al_string_downcase(al_str(al_head(x)));
    if (al_truthy(xar_str_eq2(h, "quote", "quasiquote"))) {
      return std::make_tuple(x, nullptr);
    } else if (xar_t18b_pack_dyn_p(x)) {
      return xar_t18b_lower_pack(x, vmap, idx, scope, lang);
    } else if ((al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let")) &&
      al_is_pair(al_tail(x)) &&
      al_truthy(xar_proper_list_p(al_head(al_tail(x))))) {
      const auto [bs, inner] = xar_t18b_walk_let(
        al_head(al_tail(x)),
        vmap,
        vmap,
        al_equal(h, "let*"),
        idx,
        scope,
        lang,
        nullptr
      );
      const auto [es, ts] = xar_t18b_walk_exprs(al_tail(al_tail(x)), inner, idx, scope, lang, nullptr, nullptr);
      return std::make_tuple(al_cons(al_head(x), al_cons(bs, es)), al_if(al_is_null(ts), [&]() { return nullptr; }, [&]() { return xar_list_last(ts); }));
    } else if (al_truthy(xar_str_eq2(h, "bind", "mv-let")) &&
      al_is_pair(al_tail(x)) &&
      al_is_pair(al_tail(al_tail(x)))) {
      const auto [prod, _pt] = xar_t18b_dyn_walk_expr(al_nth(int64_t{2}, x), vmap, idx, scope, lang);
      const auto inner = xar_t18b_bind_params(al_head(al_tail(x)), vmap);
      const auto [es, ts] = xar_t18b_walk_exprs(
        al_tail(al_tail(al_tail(x))),
        inner,
        idx,
        scope,
        lang,
        nullptr,
        nullptr
      );
      return std::make_tuple(al_cons(al_head(x), al_cons(al_head(al_tail(x)), al_cons(prod, es))), al_if(al_is_null(ts), [&]() { return nullptr; }, [&]() { return xar_list_last(ts); }));
    } else if (al_equal(h, "lambda") && al_is_pair(al_tail(x))) {
      const auto inner = xar_t18b_bind_params(al_head(al_tail(x)), vmap);
      const auto [es, _ts] = xar_t18b_walk_exprs(al_tail(al_tail(x)), inner, idx, scope, lang, nullptr, nullptr);
      return std::make_tuple(al_cons(al_head(x), al_cons(al_head(al_tail(x)), es)), nullptr);
    } else if (al_equal(h, "if") && al_is_pair(al_tail(x))) {
      const auto [es, ts] = xar_t18b_walk_exprs(al_tail(x), vmap, idx, scope, lang, nullptr, nullptr);
      const auto ty = [&]() -> AlVal {
        if (al_is_pair(al_tail(ts)) && (!al_is_null(al_head(al_tail(ts))))) {
          return al_head(al_tail(ts));
        } else if (al_is_pair(al_tail(al_tail(ts)))) {
          return al_head(al_tail(al_tail(ts)));
        } else {
          return nullptr;
        }
      }();
      return std::make_tuple(al_cons(al_head(x), es), ty);
    } else if (al_equal(h, "progn")) {
      const auto [es, ts] = xar_t18b_walk_exprs(al_tail(x), vmap, idx, scope, lang, nullptr, nullptr);
      return std::make_tuple(al_cons(al_head(x), es), al_if(al_is_null(ts), [&]() { return nullptr; }, [&]() { return xar_list_last(ts); }));
    } else if (al_equal(h, "cond")) {
      return std::make_tuple(al_cons(al_head(x), xar_t18b_walk_clauses(al_tail(x), "cond", vmap, idx, scope, lang, nullptr)), nullptr);
    } else if (al_truthy(xar_str_eq2(h, "case", "match")) && al_is_pair(al_tail(x))) {
      const auto [sc, _st] = xar_t18b_dyn_walk_expr(al_head(al_tail(x)), vmap, idx, scope, lang);
      return std::make_tuple(al_cons(al_head(x), al_cons(sc, xar_t18b_walk_clauses(al_tail(al_tail(x)), h, vmap, idx, scope, lang, nullptr))), nullptr);
    } else {
      return xar_t18b_lower_call(x, vmap, idx, scope, lang);
    }
  }
}

/// Walk a `def` / `def-` / `defun` / `defun-local` form in `xar-t18b-prepare-dyn`.
// local
[[nodiscard]] AlVal xar_t18b_dyn_walk_def(auto f, auto idx, std::string scope, std::string lang) {
  const auto ps = al_nth(int64_t{2}, f);
  const auto rest = al_tail(al_tail(al_tail(f)));
  const auto has_ret = al_and(
    al_is_pair(rest),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(rest)),
        [&]() -> AlVal {
          return al_and(
            xar_str_eq2(al_str(al_head(rest)), "->", "|->|"),
            [&]() -> AlVal {
              return al_is_pair(al_tail(rest));
            }
          );
        }
      );
    }
  );
  const auto after_ret = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
  const auto vmap = xar_t18b_bind_params(ps, AlMap{});
  const auto tps0 = [&]() -> AlVal {
    if (al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
      const auto [_fs, _fr, ts] = xar_split_fn_hdr(al_head(al_tail(f)));
      return ts;
    } else {
      return nullptr;
    }
  }();
  const auto evars = [&]() -> AlVal {
    const auto [_vt, evs] = xar_partition_tparams(tps0);
    return evs;
  }();
  const auto evset = al_if(al_is_null(evars), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(evars, AlMap{}); });
  const auto [has_cap, cap_spec, body0] = xar_split_defun_cap_ev(after_ret, evset);
  const auto [body, _ts] = xar_t18b_walk_exprs(body0, vmap, idx, scope, lang, nullptr, nullptr);
  const auto t1 = al_if(al_truthy(has_cap), [&]() { return al_cons(cap_spec, body); }, [&]() { return body; });
  const auto t2 = al_if(al_truthy(has_ret), [&]() { return al_cons(al_head(rest), al_cons(al_head(al_tail(rest)), t1)); }, [&]() { return t1; });
  return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(ps, t2)));
}

/// Walk top-level and module forms in `xar-t18b-prepare-dyn`.
// local
[[nodiscard]] AlVal xar_t18b_dyn_walk_forms(auto forms, auto idx, std::string scope, std::string lang, auto acc) {
  if (!al_is_pair(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    const auto nf = [&]() -> AlVal {
      if (!(al_is_pair(f) && al_is_sym(al_head(f)))) {
        return f;
      } else if (al_equal(al_str(al_head(f)), "module") &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_head(al_tail(f)))) {
        return al_cons(al_head(f), al_cons(al_head(al_tail(f)), xar_t18b_dyn_walk_forms(
          al_tail(al_tail(f)),
          idx,
          xar_t18b_scope_key(scope, al_str(al_head(al_tail(f)))),
          lang,
          nullptr
        )));
      } else if (al_truthy(xar_t15_def_head_p(al_head(f))) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        return xar_t18b_dyn_walk_def(f, idx, scope, lang);
      } else if (al_truthy(xar_impl_form_p(f))) {
        const auto isp = xar_t15_param_impl_p(f);
        const auto body = al_if(al_truthy(isp), [&]() { return al_tail(al_tail(al_tail(f))); }, [&]() { return al_tail(al_tail(f)); });
        const auto nb = xar_map_list(
          body,
          [=](auto d) -> AlVal {
            if (al_is_pair(d) &&
              al_truthy(xar_t15_def_head_p(al_head(d))) &&
              al_is_pair(al_tail(al_tail(d)))) {
              return xar_t18b_dyn_walk_def(d, idx, scope, lang);
            } else {
              return d;
            }
          }
        );
        if (al_truthy(isp)) {
          return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(al_nth(int64_t{2}, f), nb)));
        } else {
          return al_cons(al_head(f), al_cons(al_head(al_tail(f)), nb));
        }
      } else if (al_truthy(xar_trait_form_p(f)) ||
        al_truthy(xar_str_eq2(al_str(al_head(f)), "struct", "defstruct")) ||
        al_truthy(xar_str_eq2(al_str(al_head(f)), "data", "type")) ||
        al_truthy(xar_str_eq2(al_str(al_head(f)), "export", "import")) ||
        al_equal(al_str(al_head(f)), "defmacro")) {
        return f;
      } else {
        const auto [e, _ty] = xar_t18b_dyn_walk_expr(f, AlMap{}, idx, scope, lang);
        return e;
      }
    }();
    return xar_t18b_dyn_walk_forms(al_tail(forms), idx, scope, lang, al_cons(nf, acc));
  }
}

/// Wave-T18B Phase 2 pass (runs after `xar-t11-desugar` and `xar-t11-num-pass`, before `xar-t15-prepare`):
/// lower `(pack-dyn ...)` and trait method calls on `(dyn ...)` receivers into target-consumed markers.
[[nodiscard]] AlVal xar_t18b_prepare_dyn(auto forms, std::string lang) {
  if (al_equal(lang, "compact") || (!xar_t18b_has_dyn_p(forms))) {
    return forms;
  } else {
    const auto idx = xar_t18b_dyn_index(forms, "", AlMap{});
    return xar_t18b_dyn_walk_forms(forms, idx, "", lang, nullptr);
  }
}

/// Render a `(dyn <spec>)` existential type in `lang` per Design Section 10.2.
[[nodiscard]] std::string xar_t18b_render_dyn_type(auto ty, std::string lang, auto kw, auto env, auto stbl, auto tpset) {
  const auto [ok, tsym, _effs, assocs, err] = xar_t18b_parse_dyn_spec(al_head(al_tail(ty)));
  if (!al_truthy(ok)) {
    throw std::runtime_error(al_str(al_cat("render: dyn type is not supported in ", lang, ": ", err)));
  } else {
    const auto traw = al_str(tsym);
    const auto tkey = al_if(al_is_null(stbl), [&]() { return al_string_downcase(traw); }, [&]() { return xar_resolve_trait_key_env(traw, env, stbl); });
    const auto tf = xar_trait_form_of(tkey, stbl);
    const auto anames = al_if(al_is_null(tf), [&]() { return xar_map_list(assocs, car); }, [&]() { return xar_t15_nat_trait_assoc_names(tf); });
    const auto bmap = xar_t18b_assoc_bind_map(assocs, AlMap{});
    if (al_equal(lang, "py")) {
      return xar_trait_pascal_in(traw, env, stbl, kw, "py");
    } else if (al_equal(lang, "js")) {
      return xar_trait_pascal_in(traw, env, stbl, kw, "js");
    } else if (al_equal(lang, "ts")) {
      const auto base = al_cat(xar_trait_pascal_in(traw, env, stbl, kw, "ts"), "Dyn");
      const auto aargs = xar_t18b_render_assoc_vals(anames, bmap, "ts", kw, env, stbl, tpset);
      if (al_is_null(aargs)) {
        return base;
      } else {
        return al_cat(base, "<", al_string_join(aargs, ", "), ">");
      }
    } else if (al_equal(lang, "rust")) {
      const auto tname = xar_trait_pascal_in(traw, env, stbl, kw, "rust");
      const auto eqs = xar_t18b_render_rust_assoc_eqs(anames, bmap, kw, env, stbl, tpset);
      return al_cat("Box<dyn ", tname, al_if(al_is_null(eqs), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(eqs, ", "), ">"); }), ">");
    } else if (al_equal(lang, "go")) {
      const auto tname = xar_go_trait_name_in(traw, env, stbl, kw);
      const auto aargs = xar_t18b_render_assoc_vals(anames, bmap, "go", kw, env, stbl, tpset);
      if (al_is_null(anames)) {
        return tname;
      } else {
        return al_cat(tname, "Dyn[", al_string_join(aargs, ", "), "]");
      }
    } else if (al_equal(lang, "erl")) {
      return "{dyn, atom(), any()}";
    } else if (al_equal(lang, "cpp")) {
      const auto base = al_cat(xar_cpp_trait_name_in(traw, env, stbl, kw), "Dyn");
      const auto aargs = xar_t18b_render_assoc_vals(anames, bmap, "cpp", kw, env, stbl, tpset);
      return al_cat("std::shared_ptr<", base, al_if(al_is_null(aargs), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(aargs, ", "), ">"); }), ">");
    } else if (al_equal(lang, "swift")) {
      const auto tname = xar_sw_lookup_pascal(traw, env, stbl, kw);
      const auto aargs = xar_t18b_render_assoc_vals(anames, bmap, "swift", kw, env, stbl, tpset);
      return al_cat("any ", tname, al_if(al_is_null(aargs), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(aargs, ", "), ">"); }));
    } else if (al_equal(lang, "kotlin")) {
      const auto tname = xar_kt_lookup_pascal(traw, env, stbl, kw);
      const auto aargs = xar_t18b_render_assoc_vals(anames, bmap, "kotlin", kw, env, stbl, tpset);
      return al_cat(tname, al_if(al_is_null(aargs), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(aargs, ", "), ">"); }));
    } else {
      return al_format_sexp(ty);
    }
  }
}

/// Render bound associated-type values in declaration order for generic `dyn` interfaces.
// local
[[nodiscard]] AlVal xar_t18b_render_assoc_vals(auto anames, auto bmap, std::string lang, auto kw, auto env, auto stbl, auto tpset) {
  return xar_map_list(
    anames,
    [=](auto a) -> AlVal {
      const auto at = al_get(bmap, al_string_downcase(al_str(a)));
      if (al_is_null(at)) {
        return xar_t15_type_in(al_sym("any"), lang, kw, env, stbl, tpset);
      } else {
        return xar_t15_type_in(at, lang, kw, env, stbl, tpset);
      }
    }
  );
}

/// Render Rust `Assoc = Type` bindings inside `Box<dyn Trait<Assoc = Type>>`.
// local
[[nodiscard]] AlVal xar_t18b_render_rust_assoc_eqs(auto anames, auto bmap, auto kw, auto env, auto stbl, auto tpset) {
  return xar_map_list(
    anames,
    [=](auto a) -> AlVal {
      const auto at = al_get(bmap, al_string_downcase(al_str(a)));
      const auto rt = xar_render_type_in(
        al_if(al_is_null(at), [&]() { return al_sym("any"); }, [&]() { return at; }),
        "rust",
        kw,
        env,
        xar_stbl_with_tpset(stbl, tpset)
      );
      return al_cat(xar_pascal_ident(al_str(a), kw), " = ", rt);
    }
  );
}

/// Render a TypeScript receiver-bound `export interface <Trait>Dyn` companion for a dyn-used trait.
[[nodiscard]] std::string xar_t18b_ts_dyn_iface(auto f, auto env, auto stbl) {
  if (!xar_t18b_trait_is_dyn_p(f)) {
    return "";
  } else {
    const auto [traw, tyvar] = xar_trait_hdr(f);
    const auto kw = xar_env_kw(env);
    const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
    const auto tname = xar_trait_pascal_in(traw, env, stbl, kw, "ts");
    const auto anames = xar_t15_nat_trait_assoc_names(f);
    const auto avars = xar_map_list(
      anames,
      [=](auto a) -> AlVal {
        return xar_pascal_ident(al_str(a), kw);
      }
    );
    const auto tpset = xar_t18b_assoc_tpset(anames, avars, AlMap{});
    const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    const auto all_ms = xar_t18b_dyn_all_methods(tkey, stbl);
    const auto lines = xar_t18b_ts_dyn_methods(all_ms, env, stbl_tp, kw, nullptr);
    return al_cat("export interface ", tname, "Dyn", [&]() -> AlVal {
      if (al_is_null(avars)) {
        return "";
      } else {
        return al_cat("<", al_string_join(xar_map_list(
          avars,
          [=](auto v) -> AlVal {
            return al_cat(v, " = unknown");
          }
        ), ", "), ">");
      }
    }(), " {\n", lines, "}\n\n");
  }
}

/// Build `assoc-low -> RenderedVar` map for dyn interface rendering.
// local
[[nodiscard]] AlVal xar_t18b_assoc_tpset(auto anames, auto avars, auto acc) {
  if (al_is_null(anames) || al_is_null(avars)) {
    return acc;
  } else {
    return xar_t18b_assoc_tpset(
      al_tail(anames),
      al_tail(avars),
      al_put(acc, al_string_downcase(al_str(al_head(anames))), al_head(avars))
    );
  }
}

/// Render receiver-less TypeScript method signatures for `<Trait>Dyn`.
// local
[[nodiscard]] std::string xar_t18b_ts_dyn_methods(auto oms, auto env, auto stbl_tp, auto kw, auto acc) {
  if (al_is_null(oms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(al_tail(al_head(oms)));
    const auto [pn, pt] = xar_prep_struct_fields_in(
      al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; }),
      env,
      stbl_tp,
      "ts",
      kw,
      nullptr,
      nullptr
    );
    const auto pstr = xar_t18b_fmt_typed_params(pn, pt, "unknown", ": ", ", ", nullptr);
    const auto rstr = al_if(al_truthy(has_ret), [&]() { return xar_render_type_in(ret, "ts", kw, env, stbl_tp); }, [&]() { return "unknown"; });
    return xar_t18b_ts_dyn_methods(
      al_tail(oms),
      env,
      stbl_tp,
      kw,
      al_cons(al_cat("  ", xar_sanitize_ident(mraw, "ts", kw), "(", pstr, "): ", rstr, ";\n"), acc)
    );
  }
}

/// Format `name<sep>type` parameter lists joined by `jsep`.
// local
[[nodiscard]] std::string xar_t18b_fmt_typed_params(auto fs, auto ts, std::string dflt, std::string sep, std::string jsep, auto acc) {
  if (al_is_null(fs)) {
    return al_string_join(al_reverse(acc), jsep);
  } else {
    const auto ty = al_if((al_is_null(ts) || al_is_null(al_head(ts))), [&]() { return dflt; }, [&]() { return al_head(ts); });
    return xar_t18b_fmt_typed_params(
      al_tail(fs),
      al_if(al_is_pair(ts), [&]() { return al_tail(ts); }, [&]() { return nullptr; }),
      dflt,
      sep,
      jsep,
      al_cons(al_cat(al_head(fs), sep, ty), acc)
    );
  }
}

/// Render a dyn-used Rust trait with `&self` receiver methods so `Box<dyn Trait>` is object safe.
[[nodiscard]] std::string xar_t18b_rust_dyn_trait(auto f, auto env, auto stbl) {
  const auto [traw, tyvar] = xar_trait_hdr(f);
  const auto kw = xar_env_kw(env);
  const auto cm = xar_env_curmod(env);
  const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
  const auto tname = xar_trait_pascal_in(traw, env, stbl, kw, "rust");
  const auto sups = xar_map_list(
    xar_trait_super_raws(f),
    [=](auto r) -> AlVal {
      return xar_trait_pascal_in(r, env, stbl, kw, "rust");
    }
  );
  const auto anames = xar_t15_nat_trait_assoc_names(f);
  const auto adcls = al_bytes_concat(xar_map_list(
    anames,
    [=](auto a) -> AlVal {
      return al_cat("    type ", xar_pascal_ident(al_str(a), kw), ";\n");
    }
  ));
  const auto stbl_tp = xar_t18b_rust_assoc_stbl(
    al_put(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__cur_trait_form", f),
    tyvar,
    anames,
    kw
  );
  const auto body = xar_t18b_rust_dyn_trait_methods(xar_trait_methods(f), f, env, stbl_tp, kw, nullptr);
  const auto recs = xar_trait_impl_recs(tkey, stbl);
  const auto fwd = [&]() -> AlVal {
    if ((!al_truthy(xar_t15_trait_p(f))) &&
      (!al_is_null(recs)) &&
      (!(al_truthy(xar_trait_has_impl_in_mod_p(cm, recs))))) {
      return xar_rust_trait_forwarders(tkey, env, stbl);
    } else {
      return "";
    }
  }();
  return al_cat("// ", xar_sanitize_comment(xar_trait_note(tname), true), "\n", xar_t18b_trait_eff_comment(f, "// "), "pub trait ", tname, al_if(al_is_null(sups), [&]() { return ""; }, [&]() { return al_cat(": ", al_string_join(sups, " + ")); }), " {\n", adcls, body, "}\n\n", fwd);
}

/// Bind `Self` and `Self::Assoc` into `stbl` for Rust dyn-trait method rendering.
// local
[[nodiscard]] AlVal xar_t18b_rust_assoc_stbl(auto stbl, std::string tyvar, auto anames, auto kw) {
  [[maybe_unused]] const auto _x_th_1 = al_if(al_equal(tyvar, ""), [&]() { return AlMap{}; }, [&]() { return al_put(AlMap{}, tyvar, "Self"); });
  [[maybe_unused]] const auto _x_th_2 = xar_t18b_add_self_assocs(anames, kw, _x_th_1);
  return xar_stbl_with_tpset(stbl, _x_th_2);
}

/// Map each associated type name to `Self::<Assoc>` in a Rust trait type-parameter set.
// local
[[nodiscard]] AlVal xar_t18b_add_self_assocs(auto anames, auto kw, auto m) {
  if (al_is_null(anames)) {
    return m;
  } else {
    const auto a = al_head(anames);
    return xar_t18b_add_self_assocs(
      al_tail(anames),
      kw,
      al_put(m, al_string_downcase(al_str(a)), al_cat("Self::", xar_pascal_ident(al_str(a), kw)))
    );
  }
}

/// Emit `&self` method items (required and default) inside a dyn-used Rust trait.
// local
[[nodiscard]] std::string xar_t18b_rust_dyn_trait_methods(auto ms, auto tf, auto env, auto stbl_tp, auto kw, auto acc) {
  if (al_is_null(ms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto d = al_head(ms);
    const auto dd = xar_trait_dflt_of(d, stbl_tp);
    const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(d);
    const auto nm = xar_sanitize_ident(mraw, "rust", kw);
    const auto p0 = [&]() -> AlVal {
      if (al_is_pair(params)) {
        const auto [ps, _ht, _t] = xar_split_typed_item(al_head(params));
        return xar_sanitize_ident(al_str(ps), "rust", kw);
      } else {
        return "self";
      }
    }();
    const auto rest_ps = al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; });
    const auto [pn, pt] = xar_prep_struct_fields_in(rest_ps, env, stbl_tp, "rust", kw, nullptr, nullptr);
    const auto pstr = xar_t18b_fmt_typed_params(pn, pt, "Val", ": ", ", ", nullptr);
    const auto sig_ps = al_if((al_len(pstr) == int64_t{0}), [&]() { return "&self"; }, [&]() { return al_cat("&self, ", pstr); });
    const auto rstr = al_if(al_truthy(has_ret), [&]() { return xar_render_type_in(ret, "rust", kw, env, stbl_tp); }, [&]() { return "Val"; });
    const auto line = [&]() -> AlVal {
      if (al_is_null(dd)) {
        return al_cat("    fn ", nm, "(", sig_ps, ") -> ", rstr, ";\n");
      } else {
        const auto bstr = xar_t18b_rust_dyn_method_body(tf, dd, p0, false, env, stbl_tp);
        return al_cat("    fn ", nm, "(", sig_ps, ") -> ", rstr, " {\n", bstr, "    }\n");
      }
    }();
    return xar_t18b_rust_dyn_trait_methods(al_tail(ms), tf, env, stbl_tp, kw, al_cons(line, acc));
  }
}

/// Render a Rust `&self` trait default or impl method body, binding the original receiver param `p0` to `self` or `self.clone()`.
// local
[[nodiscard]] std::string xar_t18b_rust_dyn_method_body(auto tf, auto dd, std::string p0, bool do_clone, auto env, auto stbl) {
  const auto st0 = al_del(al_del(stbl, "__cur_trait_form"), "__cur_tpset");
  const auto st1 = [&]() -> AlVal {
    if (do_clone || al_is_null(tf)) {
      return al_put(st0, "__in_trait_impl", true);
    } else {
      const auto [_tr, tyvar] = xar_trait_hdr(tf);
      if (al_equal(tyvar, "")) {
        return al_put(st0, "__in_trait_impl", true);
      } else {
        const auto lookup = [=](auto tl) -> AlVal {
          return xar_trait_form_of(tl, stbl);
        };
        return al_put(al_put(al_put(st0, "__outer_tparams", al_list(xar_trait_self_bound(tf, al_head(al_tail(al_head(al_tail(tf)))), lookup))), "__outer_tp_names", al_put(AlMap{}, tyvar, "Self")), "__in_trait_impl", true);
      }
    }
  }();
  const auto code = xar_render_defun_env(al_cons(al_sym("def"), al_tail(dd)), nullptr, env, st1, "rust");
  const auto open = al_string_find(code, " {\n", int64_t{0});
  const auto inner = al_if((open < int64_t{0}), [&]() { return ""; }, [&]() { return xar_trim_trailing_blank(al_sub(code, al_fx_add(open, int64_t{3}), al_len(code))); });
  const auto n = al_len(inner);
  const auto inner2 = al_if(((n >= int64_t{2}) && al_equal(al_sub(inner, al_fx_sub(n, int64_t{2}), n), "}\n")), [&]() { return al_sub(inner, int64_t{0}, al_fx_sub(n, int64_t{2})); }, [&]() { return inner; });
  const auto bind_line = al_cat("        let ", p0, " = ", (do_clone ? "self.clone()" : "self"), ";\n");
  return al_cat(bind_line, xar_indent_block(inner2, "    "));
}

/// Render a Rust `impl Trait for Type` block for a dyn-used trait, emitting `&self` methods and associated type bindings.
[[nodiscard]] std::string xar_t18b_rust_dyn_impl(auto f, auto env, auto stbl) {
  const auto [traw, ty] = xar_impl_hdr(f);
  const auto kw = xar_env_kw(env);
  const auto cm = xar_env_curmod(env);
  const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
  const auto tmod = xar_key_mod(tkey);
  const auto tf = xar_trait_form_of(tkey, stbl);
  const auto tname = xar_trait_pascal_in(traw, env, stbl, kw, "rust");
  const auto note = xar_sanitize_comment(
    al_cat("Alien impl (", tname, " ", xar_ty_expr_label(ty), ")"),
    true
  );
  const auto recs = xar_trait_impl_recs(tkey, stbl);
  const auto rs_emit_fwd = al_and(
    (!al_truthy(xar_t15_trait_p(tf))),
    [&]() -> AlVal {
      return al_and(
        al_equal(cm, tmod),
        [&]() -> AlVal {
          return xar_impl_is_last_in_mod_p(f, cm, tmod, recs);
        }
      );
    }
  );
  const auto fwd = al_if(al_truthy(rs_emit_fwd), [&]() { return xar_rust_trait_forwarders(tkey, env, stbl); }, [&]() { return ""; });
  const auto [tvars, bounds, stbl_ip] = xar_impl_tparams(f, stbl, "rust", kw);
  const auto tystr = xar_render_type_in(ty, "rust", kw, env, xar_stbl_rust_dyn(stbl_ip, "rust"));
  const auto as_lines = al_bytes_concat(xar_map_list(
    xar_t15_assocs(f),
    [=](auto a) -> AlVal {
      return al_cat("    type ", xar_pascal_ident(al_str(al_head(al_tail(a))), kw), " = ", xar_render_type_in(al_nth(int64_t{2}, a), "rust", kw, env, stbl_ip), ";\n");
    }
  ));
  const auto ds = xar_filter(
    xar_impl_members(f),
    [=](auto d) -> AlVal {
      return (!(al_truthy(xar_impl_member_stub_p(f, d))));
    }
  );
  const auto st_m = al_if(al_is_null(xar_impl_cons(f)), [&]() { return stbl; }, [&]() { return al_put(al_if(al_is_null(stbl), [&]() { return AlMap{}; }, [&]() { return stbl; }), "__outer_tparams", xar_impl_cons(f)); });
  const auto items = xar_t18b_rust_dyn_impl_items(ds, tf, env, st_m, kw, nullptr);
  return al_cat("// ", note, "\nimpl", xar_br_tgen(tvars, bounds, env, stbl, kw, "rust", nullptr), " ", tname, " for ", tystr, " {\n", as_lines, items, "}\n\n", fwd);
}

/// Render each `&self` method item inside a dyn-used Rust `impl` block.
// local
[[nodiscard]] std::string xar_t18b_rust_dyn_impl_items(auto ds, auto tf, auto env, auto stbl, auto kw, auto acc) {
  if (al_is_null(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto d = al_head(ds);
    const auto mraw = xar_impl_member_name(d);
    const auto nm = xar_sanitize_ident(mraw, "rust", kw);
    const auto [params, has_ret, ret] = xar_def_sig_parts(d);
    const auto p0 = [&]() -> AlVal {
      if (al_is_pair(params)) {
        const auto [ps, _ht, _t] = xar_split_typed_item(al_head(params));
        return xar_sanitize_ident(al_str(ps), "rust", kw);
      } else {
        return "_self";
      }
    }();
    const auto rest_ps = al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; });
    const auto [pn, pt] = xar_prep_struct_fields_in(rest_ps, env, stbl, "rust", kw, nullptr, nullptr);
    const auto pstr = xar_t18b_fmt_typed_params(pn, pt, "Val", ": ", ", ", nullptr);
    const auto sig_ps = al_if((al_len(pstr) == int64_t{0}), [&]() { return "&self"; }, [&]() { return al_cat("&self, ", pstr); });
    const auto rstr = al_if(al_truthy(has_ret), [&]() { return xar_render_type_in(ret, "rust", kw, env, stbl); }, [&]() { return "Val"; });
    const auto bstr = xar_t18b_rust_dyn_method_body(tf, d, p0, true, env, stbl);
    return xar_t18b_rust_dyn_impl_items(
      al_tail(ds),
      tf,
      env,
      stbl,
      kw,
      al_cons(al_cat("    fn ", nm, "(", sig_ps, ") -> ", rstr, " {\n", bstr, "    }\n"), acc)
    );
  }
}

/// Emit `#[derive(Clone)]\n` on a Rust struct when it has no `dyn` fields and a dyn trait exists in the program.
[[nodiscard]] std::string xar_t18b_rust_struct_derive(auto f, [[maybe_unused]] auto env, auto stbl) {
  if ((!al_is_null(stbl)) &&
    xar_t18b_stbl_has_dyn_p(stbl) &&
    (!xar_t18b_has_dyn_p(al_tail(al_tail(f))))) {
    return "#[derive(Clone)]\n";
  } else {
    return "";
  }
}

/// Return true when `stbl` records at least one dyn-used trait declaration.
// local
[[nodiscard]] bool xar_t18b_stbl_has_dyn_p(auto stbl) {
  return xar_t18b_any_p(
    al_map_keys(stbl),
    [=](auto k) -> AlVal {
      return (al_string_eq_at(k, int64_t{0}, "__trait_") &&
        (!(al_string_eq_at(k, int64_t{0}, "__trait_of_"))) &&
        (!(al_string_eq_at(k, int64_t{0}, "__trait_pascal_"))) &&
        (!(al_string_eq_at(k, int64_t{0}, "__trait_methods_"))) &&
        xar_t18b_trait_is_dyn_p(al_get(stbl, k)));
    }
  );
}

/// Adjust Rust bound-call arguments when calling a `&self` method on a dyn-used trait bound (`&recv` for arg 0).
[[nodiscard]] AlVal xar_t18b_rust_bound_args(std::string raw_hd, auto vals, auto env, auto stbl) {
  if (al_is_pair(vals) && xar_t18b_method_is_dyn_p(raw_hd, env, stbl)) {
    const auto a0 = al_head(vals);
    const auto n = al_len(a0);
    const auto base = al_if(((n > int64_t{8}) && al_equal(al_sub(a0, al_fx_sub(n, int64_t{8}), n), ".clone()")), [&]() { return al_sub(a0, int64_t{0}, al_fx_sub(n, int64_t{8})); }, [&]() { return a0; });
    return al_cons(al_cat("&", base), al_tail(vals));
  } else {
    return vals;
  }
}

/// Adjust Rust monomorphic forwarder call expression when `tf` is a dyn-used trait (`x.m(args...)`).
[[nodiscard]] std::string xar_t18b_rust_fwd_call(auto tf, std::string tv, std::string nm, auto pn) {
  if (xar_t18b_trait_is_dyn_p(tf) && al_is_pair(pn)) {
    return al_cat(al_head(pn), ".", nm, "(", al_string_join(al_tail(pn), ", "), ")");
  } else {
    return al_cat(tv, "::", nm, "(", al_string_join(pn, ", "), ")");
  }
}

/// Resolve the JS/TS impl dictionary expression for `(owner-tkey, concrete-ty)`, or `nil` when none matches.
// local
[[nodiscard]] AlVal xar_t18b_jsts_impl_obj(std::string owner_tkey, auto cty, auto env, auto stbl, auto kw, std::string lang) {
  if (al_is_null(cty)) {
    return nullptr;
  } else {
    const auto tf = xar_trait_form_of(owner_tkey, stbl);
    const auto recs = xar_trait_impl_recs(owner_tkey, stbl);
    const auto want = xar_ty_expr_label(cty);
    const auto want_head = xar_t15_nat_pattern_label(cty);
    const auto hit = xar_t18b_find_impl_for_ty(recs, want, want_head);
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      const auto imp = xar_impl_rec_form(hit);
      const auto is_t15 = xar_t15_trait_p(tf);
      const auto tname = xar_trait_pascal_in(owner_tkey, env, stbl, kw, lang);
      if (al_truthy(is_t15)) {
        const auto wn = xar_t15_pjtr_witness_name(
          al_str(xar_t15_impl_trait(imp)),
          xar_t15_impl_types(imp),
          env,
          stbl,
          kw,
          lang
        );
        const auto cs = xar_impl_cons(imp);
        if (al_equal(lang, "ts") && (!al_is_null(cs))) {
          return al_cat(wn, "()");
        } else {
          return wn;
        }
      } else {
        const auto [_tr, ity] = xar_impl_hdr(imp);
        const auto lbl = xar_impl_label_in(owner_tkey, tname, ity, env, stbl, kw, lang);
        const auto cs = xar_impl_cons(imp);
        if (al_equal(lang, "ts") && (!al_is_null(cs))) {
          const auto targs = [&]() -> AlVal {
            if (al_is_pair(cty) && al_is_pair(al_tail(cty))) {
              return xar_map_list(
                al_tail(cty),
                [=](auto t0) -> AlVal {
                  return xar_render_type_in(t0, "ts", kw, env, stbl);
                }
              );
            } else {
              return xar_map_list(
                cs,
                [=]([[maybe_unused]] auto _c) -> AlVal {
                  return "any";
                }
              );
            }
          }();
          return al_cat(lbl, "<", al_string_join(targs, ", "), ">()");
        } else {
          return lbl;
        }
      }
    }
  }
}

/// Locate the impl record in `recs` matching exact type label `want`, or parameterized head `want-head`.
// local
[[nodiscard]] AlVal xar_t18b_find_impl_for_ty(auto recs, std::string want, std::string want_head) {
  const auto exact = al_head(xar_filter(
    recs,
    [=](auto r) -> AlVal {
      const auto [_t, ity] = xar_impl_hdr(xar_impl_rec_form(r));
      return al_equal(xar_ty_expr_label(ity), want);
    }
  ));
  if (!al_is_null(exact)) {
    return exact;
  } else {
    return al_head(xar_filter(
      recs,
      [=](auto r) -> AlVal {
        const auto [_t, ity] = xar_impl_hdr(xar_impl_rec_form(r));
        return al_equal(xar_t15_nat_pattern_label(ity), want_head);
      }
    ));
  }
}

/// Render JS/TS method closure entries `{ m1: (a, b) => Impl.m1(__d, a, b), ... }` for `pack-dyn`.
// local
[[nodiscard]] std::string xar_t18b_jsts_pack_entries(auto oms, auto cty, auto env, auto stbl, auto kw, std::string lang, std::string traw, auto acc) {
  if (al_is_null(oms)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto owner = al_head(al_head(oms));
    const auto mdecl = al_tail(al_head(oms));
    const auto tf = xar_trait_form_of(owner, stbl);
    const auto obj = xar_t18b_jsts_impl_obj(owner, cty, env, stbl, kw, lang);
    const auto [mraw, params, _hr, _rt] = xar_trait_method_parts(mdecl);
    const auto mnm = xar_sanitize_ident(mraw, lang, kw);
    const auto rest_ps = al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; });
    const auto pnames = xar_map_list(
      rest_ps,
      [=](auto p) -> AlVal {
        const auto [ps, _ht, _t] = xar_split_typed_item(p);
        return xar_sanitize_ident(al_str(ps), lang, kw);
      }
    );
    const auto pstr = [&]() -> AlVal {
      if (al_equal(lang, "ts")) {
        const auto [pn, pt] = xar_prep_struct_fields_in(rest_ps, env, stbl, "ts", kw, nullptr, nullptr);
        return xar_t18b_fmt_typed_params(pn, pt, "unknown", ": ", ", ", nullptr);
      } else {
        return al_string_join(pnames, ", ");
      }
    }();
    const auto call_args = al_if(al_is_null(pnames), [&]() { return "__d"; }, [&]() { return al_cat("__d, ", al_string_join(pnames, ", ")); });
    if (!al_is_null(obj)) {
      return xar_t18b_jsts_pack_entries(
        al_tail(oms),
        cty,
        env,
        stbl,
        kw,
        lang,
        traw,
        al_cons(al_cat(mnm, ": (", pstr, ") => ", obj, ".", mnm, "(", call_args, ")"), acc)
      );
    } else if ((!al_is_null(tf)) &&
      (!al_truthy(xar_t15_trait_p(tf))) &&
      (!(al_is_null(xar_trait_impl_recs(owner, stbl))))) {
      return xar_t18b_jsts_pack_entries(
        al_tail(oms),
        cty,
        env,
        stbl,
        kw,
        lang,
        traw,
        al_cons(al_cat(mnm, ": (", pstr, ") => ", mnm, "(", call_args, ")"), acc)
      );
    } else {
      throw std::runtime_error(al_str(al_cat("render: (pack-dyn ", traw, ") requires a statically known receiver type in ", lang)));
    }
  }
}

/// Render `(__xar_t18b_dyn_pack meta expr)` in Python, JavaScript, TypeScript, or Rust.
[[nodiscard]] std::string xar_t18b_pjtr_dyn_pack(auto args, auto env, auto stbl, std::string lang) {
  const auto meta = al_head(args);
  const auto tkey = al_head(meta);
  const auto cty = al_head(al_tail(meta));
  const auto spec = al_nth(int64_t{2}, meta);
  const auto ret_ty = al_nth(int64_t{3}, meta);
  const auto e_str = xar_render_expr(al_head(al_tail(args)), env, stbl, lang);
  const auto kw = xar_env_kw(env);
  const auto tf = xar_trait_form_of(tkey, stbl);
  if (al_equal(lang, "rust")) {
    return al_cat("(Box::new(", e_str, ") as ", xar_t18b_render_dyn_type(ret_ty, "rust", kw, env, stbl, nullptr), ")");
  } else if (al_equal(lang, "py")) {
    if ((!al_is_null(tf)) && al_truthy(xar_t15_trait_p(tf))) {
      const auto hit = [&]() -> AlVal {
        if (al_is_null(cty)) {
          return nullptr;
        } else {
          return xar_t18b_find_impl_for_ty(
            xar_trait_impl_recs(tkey, stbl),
            xar_ty_expr_label(cty),
            xar_t15_nat_pattern_label(cty)
          );
        }
      }();
      if (al_is_null(hit)) {
        throw std::runtime_error(al_str(al_cat("render: (pack-dyn ", al_format_sexp(spec), ") requires a statically known receiver type in py")));
      } else {
        const auto wn = xar_t15_pjtr_witness_name(
          al_str(xar_t15_impl_trait(xar_impl_rec_form(hit))),
          xar_t15_impl_types(xar_impl_rec_form(hit)),
          env,
          stbl,
          kw,
          "py"
        );
        return al_cat("(", wn, ", ", e_str, ")");
      }
    } else {
      return e_str;
    }
  } else {
    if (al_is_null(tf)) {
      throw std::runtime_error(al_str(al_cat("render: (pack-dyn ", al_format_sexp(spec), ") for undeclared trait is not supported in ", lang)));
    } else {
      const auto oms = xar_t18b_dyn_all_methods(tkey, stbl);
      const auto ents = xar_t18b_jsts_pack_entries(oms, cty, env, stbl, kw, lang, al_format_sexp(spec), nullptr);
      const auto dty = al_if((al_equal(lang, "ts") && (!al_is_null(cty))), [&]() { return al_cat(": ", xar_render_type_in(cty, "ts", kw, env, stbl)); }, [&]() { return ""; });
      const auto tann = al_if(al_equal(lang, "ts"), [&]() { return al_cat(": ", xar_t18b_render_dyn_type(ret_ty, "ts", kw, env, stbl, nullptr)); }, [&]() { return ""; });
      return al_cat("((__d", dty, ")", tann, " => ({ ", ents, " }))(", e_str, ")");
    }
  }
}

/// Coerce string literals to `String` on Rust `dyn` method call arguments whose trait method param is `str`.
// local
[[nodiscard]] AlVal xar_t18b_rust_dyn_call_args(auto raw_args, auto vals, auto params, auto stbl, auto acc) {
  if (al_is_null(vals)) {
    return al_reverse(acc);
  } else {
    const auto v = al_head(vals);
    const auto r = al_if(al_is_pair(raw_args), [&]() { return al_head(raw_args); }, [&]() { return nullptr; });
    const auto p = al_if(al_is_pair(params), [&]() { return al_head(params); }, [&]() { return nullptr; });
    const auto is_str = al_and(
      (!al_is_null(p)),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto [_ps, ht, ty] = xar_split_typed_item(p);
          return al_and(
            ht,
            [&]() -> AlVal {
              return al_and(
                al_is_sym(ty),
                [&]() -> AlVal {
                  return xar_str_eq2(al_string_downcase(al_str(ty)), "str", "string");
                }
              );
            }
          );
        }();
      }
    );
    const auto out = [&]() -> AlVal {
      if (al_truthy(is_str) && (al_is_str(r) || al_eq(xar_infer_arg_ty(r, stbl), al_sym("str")))) {
        if (al_truthy(xar_str_contains_p(v, ".to_string()"))) {
          return v;
        } else {
          return al_cat(xar_wrap_recv(v), ".to_string()");
        }
      } else {
        return v;
      }
    }();
    return xar_t18b_rust_dyn_call_args(
      al_if(al_is_pair(raw_args), [&]() { return al_tail(raw_args); }, [&]() { return nullptr; }),
      al_tail(vals),
      al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; }),
      stbl,
      al_cons(out, acc)
    );
  }
}

/// Render `(__xar_t18b_dyn_call meta recv args...)` in Python, JavaScript, TypeScript, or Rust.
[[nodiscard]] std::string xar_t18b_pjtr_dyn_call(auto args, auto env, auto stbl, std::string lang) {
  const auto meta = al_head(args);
  const auto tkey = al_head(meta);
  const auto owner = al_head(al_tail(meta));
  const auto mraw = al_str(al_nth(int64_t{2}, meta));
  const auto recv_ast = al_head(al_tail(args));
  const auto call_asts = al_tail(al_tail(args));
  const auto kw = xar_env_kw(env);
  const auto tf = xar_trait_form_of(tkey, stbl);
  const auto otf = xar_trait_form_of(owner, stbl);
  const auto recv = xar_render_expr(recv_ast, env, stbl, lang);
  const auto vals0 = xar_render_expr_list(call_asts, env, stbl, lang, nullptr);
  const auto mnm = xar_sanitize_ident(mraw, lang, kw);
  if (al_equal(lang, "py")) {
    if ((!al_is_null(tf)) && al_truthy(xar_t15_trait_p(tf))) {
      const auto a = al_if(al_is_null(vals0), [&]() { return al_cat(xar_wrap_recv(recv), "[1]"); }, [&]() { return al_cat(xar_wrap_recv(recv), "[1], ", al_string_join(vals0, ", ")); });
      return al_cat(xar_wrap_recv(recv), "[0].", mnm, "(", a, ")");
    } else if (!(al_is_null(xar_trait_impl_recs(owner, stbl)))) {
      const auto fn = xar_env_lookup_in_opt(mraw, env, stbl, "py", nullptr);
      return al_cat(fn, "(", al_string_join(al_cons(recv, vals0), ", "), ")");
    } else {
      return al_cat(xar_wrap_recv(recv), ".", mnm, "(", al_string_join(vals0, ", "), ")");
    }
  } else if (al_equal(lang, "rust")) {
    const auto mdecl = [&]() -> AlVal {
      if (al_is_null(otf)) {
        return nullptr;
      } else {
        return al_head(xar_filter(
          xar_trait_methods(otf),
          [=](auto d) -> AlVal {
            return al_equal(al_string_downcase(al_str(al_head(d))), al_string_downcase(mraw));
          }
        ));
      }
    }();
    const auto ps = [&]() -> AlVal {
      if (al_is_null(mdecl)) {
        return nullptr;
      } else {
        const auto [_m, p0, _h, _r] = xar_trait_method_parts(mdecl);
        if (al_is_pair(p0)) {
          return al_tail(p0);
        } else {
          return nullptr;
        }
      }
    }();
    const auto vals = xar_t18b_rust_dyn_call_args(call_asts, vals0, ps, stbl, nullptr);
    return al_cat(xar_wrap_recv(recv), ".", mnm, "(", al_string_join(vals, ", "), ")");
  } else {
    return al_cat(xar_wrap_recv(recv), ".", mnm, "(", al_string_join(vals0, ", "), ")");
  }
}

/// Return true when `ty` is a non-generic local struct defined in this Go package (can hold Go receiver methods directly).
// local
[[nodiscard]] bool xar_t18b_go_local_struct_p(auto ty, auto env, auto stbl) {
  if (al_is_null(stbl) || (!al_is_sym(ty))) {
    return false;
  } else {
    const auto low = al_string_downcase(al_str(ty));
    const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
    const auto key = al_if(((!al_is_null(cm)) && al_has(stbl, al_cat("__is_struct_", cm, "/", low))), [&]() { return al_cat(cm, "/", low); }, [&]() { return low; });
    return (al_has(stbl, al_cat("__is_struct_", key)) &&
      al_is_null(al_get(stbl, al_cat("__type_tparams_", key))));
  }
}

/// Go wrapper struct name for a non-local or T15 impl packed into `dyn` (`sourceDynI64`).
// local
[[nodiscard]] std::string xar_t18b_go_wrap_name(std::string tname, auto ty, auto env, auto stbl, auto kw) {
  return xar_go_sanitize_ident(al_cat(tname, "-dyn-", xar_go_impl_ty_label(ty, env, stbl)), kw);
}

/// Render a Go non-generic `type Source interface { readKey(k string) *string }` for a unary dyn-used trait.
[[nodiscard]] std::string xar_t18b_go_dyn_trait(auto f, auto env, auto stbl) {
  const auto [traw, _tyvar] = xar_trait_hdr(f);
  const auto kw = xar_env_kw(env);
  const auto tname = xar_go_trait_name_in(traw, env, stbl, kw);
  const auto sups = xar_map_list(
    xar_trait_super_raws(f),
    [=](auto r) -> AlVal {
      return al_cat("\t", xar_go_trait_name_in(r, env, stbl, kw), "\n");
    }
  );
  const auto body = xar_t18b_go_dyn_iface_methods(xar_trait_methods(f), env, stbl, kw, nullptr, nullptr);
  return al_cat("// ", xar_sanitize_comment(xar_trait_note(tname), nullptr), "\n", xar_t18b_trait_eff_comment(f, "// "), "type ", tname, " interface {\n", al_bytes_concat(sups), body, "}\n\n");
}

/// Render a companion `type SeqDyn[Elem any] interface { seqHead() Elem }` after a T15 dyn-used Go trait.
[[nodiscard]] std::string xar_t18b_go_t15_dyn_iface(auto f, auto env, auto stbl) {
  if (!xar_t18b_trait_is_dyn_p(f)) {
    return "";
  } else {
    const auto [traw, _tyvar] = xar_trait_hdr(f);
    const auto kw = xar_env_kw(env);
    const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
    const auto tname = xar_go_trait_name_in(traw, env, stbl, kw);
    const auto anames = xar_t15_nat_trait_assoc_names(f);
    const auto avars = xar_map_list(
      anames,
      [=](auto a) -> AlVal {
        return xar_go_pascal_ident(al_str(a), kw);
      }
    );
    const auto tpset = xar_t18b_assoc_tpset(anames, avars, AlMap{});
    const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    const auto all_ms = xar_map_list(xar_t18b_dyn_all_methods(tkey, stbl), cdr);
    const auto body = xar_t18b_go_dyn_iface_methods(all_ms, env, stbl_tp, kw, tpset, nullptr);
    return al_cat("type ", tname, "Dyn", [&]() -> AlVal {
      if (al_is_null(avars)) {
        return "";
      } else {
        return al_cat("[", al_string_join(xar_map_list(
          avars,
          [=](auto v) -> AlVal {
            return al_cat(v, " any");
          }
        ), ", "), "]");
      }
    }(), " interface {\n", body, "}\n\n");
  }
}

/// Emit receiver-less Go interface method signatures for a `dyn` interface.
// local
[[nodiscard]] std::string xar_t18b_go_dyn_iface_methods(auto ms, auto env, auto stbl, auto kw, auto tpset, auto acc) {
  if (al_is_null(ms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(al_head(ms));
    const auto rest_ps = al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; });
    return xar_t18b_go_dyn_iface_methods(
      al_tail(ms),
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_cat("\t", xar_go_sanitize_ident(mraw, kw), "(", xar_go_sig_params(rest_ps, env, stbl, kw, tpset, nullptr), ") ", al_if(al_truthy(has_ret), [&]() { return xar_go_render_ret_type_tp(ret, kw, env, stbl, tpset); }, [&]() { return "any"; }), "\n"), acc)
    );
  }
}

/// Render Go receiver methods (on local structs) or a wrapper struct (for builtins/non-local/T15 types) for a dyn impl.
[[nodiscard]] std::string xar_t18b_go_dyn_impl_extra(auto f, auto env, auto stbl) {
  const auto [traw, ty] = xar_impl_hdr(f);
  const auto kw = xar_env_kw(env);
  const auto cm = xar_env_curmod(env);
  const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
  const auto tf = xar_trait_form_of(tkey, stbl);
  if (al_is_null(tf) || (!xar_t18b_trait_is_dyn_p(tf)) || (!al_is_null(xar_impl_cons(f)))) {
    return "";
  } else {
    const auto tname = xar_go_trait_name_in(traw, env, stbl, kw);
    const auto is_t15 = xar_t15_trait_p(tf);
    const auto tystr = xar_go_render_type(ty, kw, env, stbl);
    const auto direct = ((!al_truthy(is_t15)) && xar_t18b_go_local_struct_p(ty, env, stbl));
    const auto base = xar_impl_base_raw_in(tkey, cm, ty);
    if (al_truthy(direct)) {
      return al_cat(xar_t18b_go_direct_methods(xar_impl_members(f), tystr, base, env, stbl, kw, nullptr), "var _ ", tname, " = ", tystr, "{}\n\n");
    } else {
      const auto wn = xar_t18b_go_wrap_name(tname, ty, env, stbl, kw);
      const auto oms = xar_t18b_dyn_all_methods(tkey, stbl);
      const auto anames = xar_t15_nat_trait_assoc_names(tf);
      const auto bmap = xar_t18b_assoc_bind_map(
        xar_map_list(
          xar_t15_assocs(f),
          [=](auto a) -> AlVal {
            return al_cons(al_head(al_tail(a)), al_nth(int64_t{2}, a));
          }
        ),
        AlMap{}
      );
      const auto aargs = xar_t18b_render_assoc_vals(anames, bmap, "go", kw, env, stbl, nullptr);
      const auto iface = al_if((!al_truthy(is_t15)), [&]() { return tname; }, [&]() { return al_cat(tname, "Dyn[", al_string_join(aargs, ", "), "]"); });
      const auto ms_code = xar_t18b_go_wrap_methods(oms, wn, ty, bmap, env, stbl, kw, nullptr);
      return al_cat("type ", wn, " struct{ recv ", tystr, " }\n\n", ms_code, "var _ ", iface, " = ", wn, "{}\n\n");
    }
  }
}

/// Emit direct Go value-receiver methods on local struct `tystr` forwarding to per-impl functions.
// local
[[nodiscard]] std::string xar_t18b_go_direct_methods(auto ds, std::string tystr, std::string base, auto env, auto stbl, auto kw, auto acc) {
  if (al_is_null(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto d = al_head(ds);
    const auto mlow = al_string_downcase(xar_impl_member_name(d));
    const auto fn = xar_go_mod_fn_name(al_cat(base, "-", mlow), env, stbl, kw);
    const auto [params, has_ret, ret] = xar_def_sig_parts(d);
    const auto rest_ps = al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; });
    const auto rargs = xar_go_sig_args(rest_ps, kw, nullptr);
    const auto all_args = al_if((al_len(rargs) == int64_t{0}), [&]() { return "x"; }, [&]() { return al_cat("x, ", rargs); });
    return xar_t18b_go_direct_methods(
      al_tail(ds),
      tystr,
      base,
      env,
      stbl,
      kw,
      al_cons(al_cat("func (x ", tystr, ") ", xar_go_sanitize_ident(mlow, kw), "(", xar_go_sig_params(rest_ps, env, stbl, kw, nullptr, nullptr), ") ", al_if(al_truthy(has_ret), [&]() { return xar_go_render_ret_type(ret, kw, env, stbl); }, [&]() { return "any"; }), " {\n", "\treturn ", fn, "(", all_args, ")\n}\n\n"), acc)
    );
  }
}

/// Emit wrapper methods on Go struct `wn` for all trait + supertrait methods.
// local
[[nodiscard]] std::string xar_t18b_go_wrap_methods(auto oms, std::string wn, auto ty, auto bmap, auto env, auto stbl, auto kw, auto acc) {
  if (al_is_null(oms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto owner = al_head(al_head(oms));
    const auto mdecl = al_tail(al_head(oms));
    const auto otf = xar_trait_form_of(owner, stbl);
    const auto is_t15 = xar_t15_trait_p(otf);
    const auto cm = xar_env_curmod(env);
    const auto [mraw, params, has_ret, ret0] = xar_trait_method_parts(mdecl);
    const auto rest_ps = al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; });
    const auto rargs = xar_go_sig_args(rest_ps, kw, nullptr);
    const auto all_args = al_if((al_len(rargs) == int64_t{0}), [&]() { return "w.recv"; }, [&]() { return al_cat("w.recv, ", rargs); });
    const auto ret = xar_t18b_subst_assocs(ret0, bmap);
    const auto call = [&]() -> AlVal {
      if (al_truthy(is_t15)) {
        return al_cat(xar_t15_go_witness_name(al_sym(xar_key_base(owner)), al_list(ty), kw, stbl), "{}.", xar_t15_go_method_name(mraw, kw), "(", all_args, ")");
      } else {
        return al_cat(xar_go_mod_fn_name(
          al_cat(xar_impl_base_raw_in(owner, cm, ty), "-", al_string_downcase(mraw)),
          env,
          stbl,
          kw
        ), "(", all_args, ")");
      }
    }();
    return xar_t18b_go_wrap_methods(
      al_tail(oms),
      wn,
      ty,
      bmap,
      env,
      stbl,
      kw,
      al_cons(al_cat("func (w ", wn, ") ", xar_go_sanitize_ident(mraw, kw), "(", xar_go_sig_params(rest_ps, env, stbl, kw, nullptr, nullptr), ") ", al_if(al_truthy(has_ret), [&]() { return xar_go_render_ret_type(ret, kw, env, stbl); }, [&]() { return "any"; }), " {\n", "\treturn ", call, "\n}\n\n"), acc)
    );
  }
}

/// Render `(__xar_t18b_dyn_pack meta expr)` in Go as `Source(e)` (or `Source(sourceDynI64{recv: e})`).
[[nodiscard]] std::string xar_t18b_go_dyn_pack(auto args, auto env, auto stbl) {
  const auto meta = al_head(args);
  const auto tkey = al_head(meta);
  const auto cty = al_head(al_tail(meta));
  const auto spec = al_nth(int64_t{2}, meta);
  const auto ret_ty = al_nth(int64_t{3}, meta);
  const auto kw = xar_env_kw(env);
  const auto tf = xar_trait_form_of(tkey, stbl);
  const auto e_str = xar_go_render_expr(al_head(al_tail(args)), env, stbl);
  const auto iface = xar_t18b_render_dyn_type(ret_ty, "go", kw, env, stbl, nullptr);
  if (al_is_null(tf)) {
    throw std::runtime_error(al_str(al_cat("render: (pack-dyn ", al_format_sexp(spec), ") for undeclared trait is not supported in go")));
  } else if (al_is_null(cty)) {
    throw std::runtime_error(al_str(al_cat("render: (pack-dyn ", al_format_sexp(spec), ") requires a statically known receiver type in go")));
  } else if ((!al_truthy(xar_t15_trait_p(tf))) && xar_t18b_go_local_struct_p(cty, env, stbl)) {
    return al_cat(iface, "(", e_str, ")");
  } else {
    const auto wn = xar_t18b_go_wrap_name(xar_go_trait_name_in(tkey, env, stbl, kw), cty, env, stbl, kw);
    return al_cat(iface, "(", wn, "{recv: ", e_str, "})");
  }
}

/// Render `(__xar_t18b_dyn_call meta recv args...)` in Go as `d.readKey(k)` (direct slice index for `vec-ref`/`at`, narrowing `any` expressions when needed).
[[nodiscard]] std::string xar_t18b_go_dyn_call(auto args, auto env, auto stbl) {
  const auto meta = al_head(args);
  const auto mraw = al_str(al_nth(int64_t{2}, meta));
  const auto spec = al_nth(int64_t{3}, meta);
  const auto kw = xar_env_kw(env);
  const auto recv_ast = al_head(al_tail(args));
  const auto is_idx = al_and(
    al_is_pair(recv_ast),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(recv_ast)),
        [&]() -> AlVal {
          return al_and(
            xar_str_eq2(al_string_downcase(al_str(al_head(recv_ast))), "vec-ref", "at"),
            [&]() -> AlVal {
              return (al_is_pair(al_tail(recv_ast)) && al_is_pair(al_tail(al_tail(recv_ast))));
            }
          );
        }
      );
    }
  );
  const auto iface = xar_t18b_render_dyn_type(al_list(al_sym("dyn"), spec), "go", kw, env, stbl, nullptr);
  const auto recv = [&]() -> AlVal {
    if (al_truthy(is_idx)) {
      return al_cat(xar_go_wrap_recv(xar_go_render_expr(al_head(al_tail(recv_ast)), env, stbl)), "[", xar_go_render_expr(al_nth(int64_t{2}, recv_ast), env, stbl), "]");
    } else if (al_is_sym(recv_ast) ||
      (al_is_pair(recv_ast) && al_eq(al_head(recv_ast), al_sym("__xar_t18b_dyn_pack")))) {
      return xar_go_wrap_recv(xar_go_render_expr(recv_ast, env, stbl));
    } else {
      return al_cat("alNarrow[", iface, "](", xar_go_render_expr(recv_ast, env, stbl), ")");
    }
  }();
  const auto vals = xar_go_render_expr_list(al_tail(al_tail(args)), env, stbl, nullptr);
  return al_cat(recv, ".", xar_go_sanitize_ident(mraw, kw), "(", al_string_join(vals, ", "), ")");
}

/// Return the Go element type string when every element of a `list`/`vec` literal is a `__xar_t18b_dyn_pack` of the same dyn type.
[[nodiscard]] AlVal xar_t18b_go_dyn_list_elem(auto args, auto env, auto stbl) {
  if (!al_is_pair(args)) {
    return nullptr;
  } else {
    const auto t0 = xar_t18b_pack_ret_ty(al_head(args));
    if ((!al_is_null(t0)) &&
      al_truthy(xar_all_p(
        al_tail(args),
        [=](auto a) -> AlVal {
          return al_equal(xar_t18b_pack_ret_ty(a), t0);
        }
      ))) {
      return xar_t18b_render_dyn_type(t0, "go", xar_env_kw(env), env, stbl, nullptr);
    } else {
      return nullptr;
    }
  }
}

/// Return true when `f` is a parameterized impl targeting a local generic struct `(StructName t1 ...)`.
[[nodiscard]] bool xar_t18b_go_pstruct_impl_p(auto f, auto env, auto stbl) {
  const auto cs = xar_impl_cons(f);
  if (al_is_null(cs) || al_is_null(stbl)) {
    return false;
  } else {
    const auto [_tr, ty] = xar_impl_hdr(f);
    if (al_is_pair(ty) && al_is_sym(al_head(ty)) && al_is_pair(al_tail(ty))) {
      const auto low = al_string_downcase(al_str(al_head(ty)));
      const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
      const auto key = al_if(((!al_is_null(cm)) && al_has(stbl, al_cat("__is_struct_", cm, "/", low))), [&]() { return al_cat(cm, "/", low); }, [&]() { return low; });
      return (al_has(stbl, al_cat("__is_struct_", key)) &&
        (!(al_is_null(al_get(stbl, al_cat("__type_tparams_", key))))));
    } else {
      return false;
    }
  }
}

/// Return true when `ty` mentions any type parameter declared in `cs`.
// local
[[nodiscard]] bool xar_t18b_ty_mentions_any_p(auto ty, auto cs) {
  return xar_t18b_any_p(
    cs,
    [=](auto c) -> AlVal {
      return xar_t18b_ty_mentions_p(
        ty,
        al_string_downcase(al_str(al_if(al_is_pair(c), [&]() { return al_head(c); }, [&]() { return c; }))),
        nullptr
      );
    }
  );
}

/// Return true when impl method `d` can dispatch via a monomorphic Go interface method on receiver param 0.
// local
[[nodiscard]] bool xar_t18b_go_pstruct_method_ok_p(auto d, auto ty, auto cs) {
  const auto [params, has_ret, ret] = xar_def_sig_parts(d);
  return (al_is_pair(params) &&
    al_truthy([&]() -> AlVal {
      const auto [_p0, ht0, ty0] = xar_split_typed_item(al_head(params));
      return al_and(ht0, [&]() -> AlVal { return al_equal(ty0, ty); });
    }()) &&
    (!(xar_t18b_any_p(
      al_tail(params),
      [=](auto p) -> AlVal {
        const auto [_pn, ht, pt] = xar_split_typed_item(p);
        return al_and(ht, [&]() -> AlVal { return xar_t18b_ty_mentions_any_p(pt, cs); });
      }
    ))) &&
    ((!al_truthy(has_ret)) || (!(xar_t18b_ty_mentions_any_p(ret, cs)))));
}

/// Go interface-method name for a parameterized generic struct impl (`alDispStoreStoreGet`).
// local
[[nodiscard]] std::string xar_t18b_go_pstruct_mname(std::string tkey, std::string mlow, auto kw) {
  return xar_go_sanitize_ident(al_cat("al-disp-", xar_slash_to_dash(tkey), "-", mlow), kw);
}

/// Format bare Go parameter types (`int64, string`) for an inline interface assertion signature.
// local
[[nodiscard]] std::string xar_t18b_go_param_types(auto ps, auto env, auto stbl, auto kw, auto acc) {
  if (!al_is_pair(ps)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto [_ps, ht, ty] = xar_split_typed_item(al_head(ps));
    return xar_t18b_go_param_types(
      al_tail(ps),
      env,
      stbl,
      kw,
      al_cons(al_if(al_truthy(ht), [&]() { return xar_go_render_type(ty, kw, env, stbl); }, [&]() { return "any"; }), acc)
    );
  }
}

/// Go receiver declarations can name positional type variables, not partial or repeated type patterns.
// local
[[nodiscard]] bool xar_t18b_go_pstruct_bare_args_p(auto args, auto cs, auto seen) {
  if (al_is_null(args)) {
    return true;
  } else {
    const auto arg = al_head(args);
    const auto nm = al_if(al_is_sym(arg), [&]() { return al_string_downcase(al_str(arg)); }, [&]() { return ""; });
    return ((!(al_equal(nm, ""))) &&
      (!(al_has(seen, nm))) &&
      xar_t18b_any_p(
        cs,
        [=](auto c) -> AlVal {
          return al_equal(nm, al_string_downcase(al_str(al_if(al_is_pair(c), [&]() { return al_head(c); }, [&]() { return c; }))));
        }
      ) &&
      xar_t18b_go_pstruct_bare_args_p(al_tail(args), cs, al_put(seen, nm, true)));
  }
}

/// Emit Go receiver methods on a local generic struct for a parameterized impl so multi-impl forwarders
/// dispatch any instantiation (`Wrap[Adder]`, `Wrap[Fixed]`) safely, or fail closed if Go cannot express the pattern.
[[nodiscard]] std::string xar_t18b_go_pstruct_methods(auto f, std::string tkey, std::string base, auto tvars, auto stbl_ip, auto env, auto stbl, auto kw) {
  if (!(xar_t18b_go_pstruct_impl_p(f, env, stbl))) {
    return "";
  } else {
    const auto [traw, ty] = xar_impl_hdr(f);
    const auto cs = xar_impl_cons(f);
    const auto ds = xar_impl_members(f);
    const auto bad = xar_filter(
      ds,
      [=](auto d) -> AlVal {
        return (!(xar_t18b_go_pstruct_method_ok_p(d, ty, cs)));
      }
    );
    if (al_is_pair(bad) || (!(xar_t18b_go_pstruct_bare_args_p(al_tail(ty), cs, AlMap{})))) {
      throw std::runtime_error(al_str(al_cat("render: parameterized generic struct impl ", traw, " ", al_format_sexp(ty), " is not supported in go")));
    } else {
      const auto recv_ty = xar_go_render_type(ty, kw, env, stbl_ip);
      const auto targs = al_cat("[", al_string_join(tvars, ", "), "]");
      return xar_t18b_go_pstruct_methods_loop(ds, tkey, base, recv_ty, targs, env, stbl, kw, nullptr);
    }
  }
}

/// Emit one Go receiver method per member of a parameterized generic struct impl.
// local
[[nodiscard]] std::string xar_t18b_go_pstruct_methods_loop(auto ds, std::string tkey, std::string base, std::string recv_ty, std::string targs, auto env, auto stbl, auto kw, auto acc) {
  if (al_is_null(ds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto d = al_head(ds);
    const auto mlow = al_string_downcase(xar_impl_member_name(d));
    const auto dm = xar_t18b_go_pstruct_mname(tkey, mlow, kw);
    const auto fn = al_cat(xar_go_mod_fn_name(al_cat(base, "-", mlow), env, stbl, kw), targs);
    const auto [params, has_ret, ret] = xar_def_sig_parts(d);
    const auto rest_ps = al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; });
    const auto rargs = xar_go_sig_args(rest_ps, kw, nullptr);
    const auto all_args = al_if((al_len(rargs) == int64_t{0}), [&]() { return "x"; }, [&]() { return al_cat("x, ", rargs); });
    return xar_t18b_go_pstruct_methods_loop(
      al_tail(ds),
      tkey,
      base,
      recv_ty,
      targs,
      env,
      stbl,
      kw,
      al_cons(al_cat("func (x ", recv_ty, ") ", dm, "(", xar_go_sig_params(rest_ps, env, stbl, kw, nullptr, nullptr), ") ", al_if(al_truthy(has_ret), [&]() { return xar_go_render_ret_type(ret, kw, env, stbl); }, [&]() { return "any"; }), " {\n", "\treturn ", fn, "(", all_args, ")\n}\n\n"), acc)
    );
  }
}

/// Emit a Go forwarder clause dispatching a parameterized generic struct impl through its monomorphic interface method,
/// or `nil` when `f` is not a local generic struct impl.
[[nodiscard]] AlVal xar_t18b_go_pstruct_fwd_clause(auto f, auto d, std::string tkey, std::string mlow, auto fnames, std::string vn, bool last, auto ienv, auto stbl, auto kw) {
  if (!(xar_t18b_go_pstruct_impl_p(f, ienv, stbl))) {
    return nullptr;
  } else {
    const auto [traw, ty] = xar_impl_hdr(f);
    const auto cs = xar_impl_cons(f);
    if ((!(xar_t18b_go_pstruct_method_ok_p(d, ty, cs))) ||
      al_is_null(fnames) ||
      (!(al_equal(vn, al_head(fnames))))) {
      throw std::runtime_error(al_str(al_cat("render: parameterized generic struct impl ", traw, " ", al_format_sexp(ty), " is not supported in go")));
    } else {
      const auto [params, has_ret, ret] = xar_def_sig_parts(d);
      const auto dm = xar_t18b_go_pstruct_mname(tkey, mlow, kw);
      const auto rest_ps = al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; });
      const auto ptys = xar_t18b_go_param_types(rest_ps, ienv, stbl, kw, nullptr);
      const auto rty = al_if(al_truthy(has_ret), [&]() { return xar_go_render_ret_type(ret, kw, ienv, stbl); }, [&]() { return "any"; });
      const auto iface = al_cat("interface{ ", dm, "(", ptys, ") ", rty, " }");
      const auto aargs = xar_go_assert_args(al_tail(fnames), rest_ps, ienv, stbl, kw, nullptr);
      if (last) {
        return al_cat("\treturn ", vn, ".(", iface, ").", dm, "(", aargs, ")\n");
      } else {
        return al_cat("\tif __w, ok := ", vn, ".(", iface, "); ok {\n\t\treturn __w.", dm, "(", aargs, ")\n\t}\n");
      }
    }
  }
}

/// Return the `(dyn ...)` result type of `e` when `e` is a `__xar_t18b_dyn_pack`, else `nil`.
// local
[[nodiscard]] AlVal xar_t18b_pack_ret_ty(auto e) {
  if (al_is_pair(e) &&
    al_eq(al_head(e), al_sym("__xar_t18b_dyn_pack")) &&
    al_is_pair(al_tail(e))) {
    return al_nth(int64_t{3}, al_head(al_tail(e)));
  } else {
    return nullptr;
  }
}

/// Canonical Erlang atom tag identifying `(tkey, concrete-ty)` inside `{dyn, Tag, Recv}` (e.g. `source_mem`).
// local
[[nodiscard]] std::string xar_t18b_erl_dyn_tag(std::string tkey, auto ty, [[maybe_unused]] auto env, auto stbl, auto kw) {
  return xar_erl_flat_fn_name(
    al_cat(xar_key_base(tkey), "-", xar_ty_expr_label(ty)),
    nullptr,
    kw,
    stbl
  );
}

/// Canonical Erlang dispatcher function name `al_dyn_<trait>_<method>` for a dyn-used trait method.
// local
[[nodiscard]] std::string xar_t18b_erl_dyn_fn(std::string tkey, std::string mraw, auto kw, auto stbl) {
  return xar_erl_flat_fn_name(
    al_cat("al-dyn-", xar_key_base(tkey), "-", al_string_downcase(mraw)),
    nullptr,
    kw,
    stbl
  );
}

/// Emit `al_dyn_<trait>_<method>({dyn, Tag, Recv}, ...)` Erlang dispatchers for a dyn-used trait at its last impl.
[[nodiscard]] std::string xar_t18b_erl_dyn_dispatchers(std::string tkey, auto recs, auto env, auto stbl) {
  const auto tf = xar_trait_form_of(tkey, stbl);
  if (al_is_null(tf) || (!xar_t18b_trait_is_dyn_p(tf))) {
    return "";
  } else {
    const auto oms = xar_t18b_dyn_all_methods(tkey, stbl);
    const auto kw = xar_erl_env_kw(env);
    return xar_t18b_erl_dyn_disp_loop(oms, tkey, recs, env, stbl, kw, nullptr);
  }
}

/// Emit one `al_dyn_<trait>_<method>` function per method in `oms`.
// local
[[nodiscard]] std::string xar_t18b_erl_dyn_disp_loop(auto oms, std::string tkey, auto recs, auto env, auto stbl, auto kw, auto acc) {
  if (al_is_null(oms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto owner = al_head(al_head(oms));
    const auto mdecl = al_tail(al_head(oms));
    const auto otf = xar_trait_form_of(owner, stbl);
    const auto is_t15 = xar_t15_trait_p(otf);
    const auto [mraw, params, _hr, _rt] = xar_trait_method_parts(mdecl);
    const auto dname = xar_t18b_erl_dyn_fn(tkey, mraw, kw, stbl);
    const auto pvars = xar_erl_param_vars(
      al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; }),
      nullptr
    );
    const auto clauses = xar_t18b_erl_dyn_clauses(
      dname,
      tkey,
      owner,
      al_string_downcase(mraw),
      al_truthy(is_t15),
      recs,
      pvars,
      kw,
      stbl,
      nullptr
    );
    return xar_t18b_erl_dyn_disp_loop(
      al_tail(oms),
      tkey,
      recs,
      env,
      stbl,
      kw,
      al_cons(clauses, acc)
    );
  }
}

/// Build the clauses of one `al_dyn_<trait>_<method>` Erlang dispatcher over every impl record in `recs`.
// local
[[nodiscard]] std::string xar_t18b_erl_dyn_clauses(std::string dname, std::string tkey, std::string owner, std::string mlow, bool is_t15, auto recs, auto pvars, auto kw, auto stbl, auto acc) {
  if (al_is_null(recs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto rec = al_head(recs);
    const auto f = xar_impl_rec_form(rec);
    const auto imod = xar_impl_rec_mod(rec);
    const auto last = al_is_null(al_tail(recs));
    const auto [_tr, ty] = xar_impl_hdr(f);
    const auto tag = xar_t18b_erl_dyn_tag(tkey, ty, nullptr, stbl, kw);
    const auto call_fn = [&]() -> AlVal {
      if (is_t15) {
        return xar_t15_erl_impl_fn_raw(mlow, xar_t15_impl_types(f), kw, stbl);
      } else {
        return xar_erl_flat_fn_name(
          al_cat(xar_impl_base_raw_in(owner, imod, ty), "-", mlow),
          imod,
          kw,
          stbl
        );
      }
    }();
    const auto a_list = al_if(al_is_null(pvars), [&]() { return "Recv"; }, [&]() { return al_cat("Recv, ", al_string_join(pvars, ", ")); });
    const auto h_args = al_if(al_is_null(pvars), [&]() { return al_cat("{dyn, ", tag, ", Recv}"); }, [&]() { return al_cat("{dyn, ", tag, ", Recv}, ", al_string_join(pvars, ", ")); });
    const auto cl = al_cat(dname, "(", h_args, ") ->\n    ", call_fn, "(", a_list, ")", (al_truthy(last) ? ".\n\n" : ";\n"));
    return xar_t18b_erl_dyn_clauses(
      dname,
      tkey,
      owner,
      mlow,
      is_t15,
      al_tail(recs),
      pvars,
      kw,
      stbl,
      al_cons(cl, acc)
    );
  }
}

/// Render `(__xar_t18b_dyn_pack meta expr)` in Erlang as `{dyn, <tag>, <E>}` per Design Section 10.2.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_erl_dyn_pack(auto args, auto env, auto stbl) {
  const auto meta = al_head(args);
  const auto tkey = al_head(meta);
  const auto cty = al_head(al_tail(meta));
  const auto spec = al_nth(int64_t{2}, meta);
  const auto kw = xar_erl_env_kw(env);
  const auto tf = xar_trait_form_of(tkey, stbl);
  if (al_is_null(tf) || al_is_null(cty)) {
    throw std::runtime_error(al_str(al_cat("render: (pack-dyn ", al_format_sexp(spec), ") requires a statically known receiver type in erl")));
  } else {
    const auto hit = xar_t18b_find_impl_for_ty(
      xar_trait_impl_recs(tkey, stbl),
      xar_ty_expr_label(cty),
      xar_t15_nat_pattern_label(cty)
    );
    if (al_is_null(hit)) {
      throw std::runtime_error(al_str(al_cat("render: (pack-dyn ", al_format_sexp(spec), ") has no matching impl for ", al_format_sexp(cty), " in erl")));
    } else {
      const auto [_t, ity] = xar_impl_hdr(xar_impl_rec_form(hit));
      const auto [es, u1] = xar_erl_expr(al_head(al_tail(args)), env, stbl, nullptr, int64_t{0});
      return std::make_tuple(al_cat("{dyn, ", xar_t18b_erl_dyn_tag(tkey, ity, env, stbl, kw), ", ", es, "}"), u1);
    }
  }
}

/// Render `(__xar_t18b_dyn_call meta recv args...)` in Erlang as `al_dyn_<trait>_<method>(Recv, Args...)`.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_t18b_erl_dyn_call(auto args, auto env, auto stbl) {
  const auto meta = al_head(args);
  const auto tkey = al_head(meta);
  const auto mraw = al_str(al_nth(int64_t{2}, meta));
  const auto kw = xar_erl_env_kw(env);
  const auto dname = xar_t18b_erl_dyn_fn(tkey, mraw, kw, stbl);
  const auto [avals, u1] = xar_erl_expr_list(al_tail(args), env, stbl, nullptr);
  return std::make_tuple(al_cat(dname, "(", al_string_join(avals, ", "), ")"), u1);
}

/// Build the C++20 `make_<trait>_dyn` factory function name for trait `traw` in `env`/`stbl`.
// local
[[nodiscard]] std::string xar_t18b_cpp_make_dyn_name(std::string traw, auto env, auto stbl, auto kw) {
  const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
  const auto tmod = xar_key_mod(tkey);
  const auto cm = al_if(al_is_null(env), [&]() { return nullptr; }, [&]() { return xar_env_curmod(env); });
  const auto fn = xar_cpp_sanitize_ident(al_cat("make-", xar_key_base(tkey), "-dyn"), kw);
  if (al_is_null(tmod) || al_equal(tmod, cm)) {
    return fn;
  } else {
    return al_cat(xar_cpp_fmt_mod_path(tmod, kw), "::", fn);
  }
}

/// Emit C++20 `SourceDyn` base class, `SourceDynModel<T>` wrapper, and `make_source_dyn<T>` factory for a dyn-used trait.
[[nodiscard]] std::string xar_t18b_cpp_dyn_companion(auto f, auto env, auto stbl) {
  if (!xar_t18b_trait_is_dyn_p(f)) {
    return "";
  } else {
    const auto [traw, tyvar] = xar_trait_hdr(f);
    const auto kw = xar_env_kw(env);
    const auto tkey = xar_resolve_trait_key_env(traw, env, stbl);
    const auto cname = xar_cpp_trait_name_in(traw, env, stbl, kw);
    const auto dname = al_cat(cname, "Dyn");
    const auto mname = al_cat(cname, "DynModel");
    const auto mk = xar_cpp_sanitize_ident(al_cat("make-", xar_key_base(tkey), "-dyn"), kw);
    const auto is_t15 = xar_t15_trait_p(f);
    const auto anames = xar_t15_nat_trait_assoc_names(f);
    const auto avars = xar_map_list(
      anames,
      [=](auto a) -> AlVal {
        return xar_pascal_ident(al_str(a), kw);
      }
    );
    const auto tpset = xar_t18b_assoc_tpset(anames, avars, AlMap{});
    const auto abmap = xar_t18b_assoc_bind_map(
      xar_map_list(
        anames,
        [=](auto a) -> AlVal {
          return al_cons(a, a);
        }
      ),
      AlMap{}
    );
    const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
    const auto oms = xar_t18b_dyn_all_methods(tkey, stbl);
    const auto tpl_base = [&]() -> AlVal {
      if (al_is_null(avars)) {
        return "";
      } else {
        return al_cat("template <", al_string_join(xar_map_list(
          avars,
          [=](auto v) -> AlVal {
            return al_cat("typename ", v);
          }
        ), ", "), ">\n");
      }
    }();
    const auto base_targs = [&]() -> AlVal {
      if (al_is_null(anames)) {
        return "";
      } else {
        return al_cat("<", al_string_join(xar_map_list(
          anames,
          [=](auto a) -> AlVal {
            return al_cat("typename ", cname, "<T>::", xar_pascal_ident(al_str(a), kw));
          }
        ), ", "), ">");
      }
    }();
    const auto base_inst = al_cat(dname, base_targs);
    const auto vdecls = xar_t18b_cpp_dyn_vdecls(oms, abmap, env, stbl_tp, kw, tpset, nullptr);
    const auto overs = xar_t18b_cpp_dyn_overrides(
      oms,
      cname,
      tyvar,
      al_truthy(is_t15),
      anames,
      env,
      stbl_tp,
      kw,
      tpset,
      nullptr
    );
    return al_cat(tpl_base, "struct ", dname, " {\n", "  virtual ~", dname, "() = default;\n", vdecls, "};\n\n", "template <typename T>\n", "struct ", mname, " final : ", base_inst, " {\n", "  T recv;\n", "  explicit ", mname, "(T r) : recv(std::move(r)) {}\n", overs, "};\n\n", "template <typename T>\n", "[[nodiscard]] inline std::shared_ptr<", base_inst, "> ", mk, "(T x) {\n", "  return std::make_shared<", mname, "<std::decay_t<T>>>(std::move(x));\n", "}\n\n");
  }
}

/// Render pure-virtual method declarations inside C++20 `struct <Trait>Dyn`.
// local
[[nodiscard]] std::string xar_t18b_cpp_dyn_vdecls(auto oms, auto abmap, auto env, auto stbl, auto kw, auto tpset, auto acc) {
  if (al_is_null(oms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto [mraw, params, has_ret, ret0] = xar_trait_method_parts(al_tail(al_head(oms)));
    const auto rest_ps = al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; });
    const auto pstr = xar_t18b_cpp_dyn_params(rest_ps, abmap, env, stbl, kw, tpset, nullptr);
    const auto ret = al_if(al_truthy(has_ret), [&]() { return xar_t18b_subst_assocs(ret0, abmap); }, [&]() { return nullptr; });
    const auto rstr = al_if(al_truthy(has_ret), [&]() { return xar_cpp_render_type_tp(ret, kw, env, stbl, tpset); }, [&]() { return "AlVal"; });
    return xar_t18b_cpp_dyn_vdecls(
      al_tail(oms),
      abmap,
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_cat("  virtual ", rstr, " ", xar_cpp_sanitize_ident(mraw, kw), "(", pstr, ") const = 0;\n"), acc)
    );
  }
}

/// Render override method definitions inside C++20 `struct <Trait>DynModel<T>`.
// local
[[nodiscard]] std::string xar_t18b_cpp_dyn_overrides(auto oms, std::string cname, std::string tyvar, bool is_t15, auto anames, auto env, auto stbl, auto kw, auto tpset, auto acc) {
  if (al_is_null(oms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto owner = al_head(al_head(oms));
    const auto mdecl = al_tail(al_head(oms));
    const auto omod = xar_key_mod(owner);
    const auto q_pfx = al_if(al_is_null(omod), [&]() { return "::"; }, [&]() { return al_cat(xar_cpp_fmt_mod_path(omod, kw), "::"); });
    const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(mdecl);
    const auto rest_ps = al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; });
    const auto m_tpset = xar_t18b_cpp_model_tpset(
      anames,
      cname,
      al_if(al_equal(tyvar, ""), [&]() { return AlMap{}; }, [&]() { return al_put(AlMap{}, tyvar, "T"); })
    );
    const auto m_stbl = xar_stbl_with_tpset(stbl, m_tpset);
    const auto pstr = xar_t18b_cpp_dyn_params(rest_ps, nullptr, env, m_stbl, kw, m_tpset, nullptr);
    const auto mnm = xar_cpp_sanitize_ident(mraw, kw);
    const auto rstr = al_if(al_truthy(has_ret), [&]() { return xar_cpp_render_type_tp(ret, kw, env, m_stbl, m_tpset); }, [&]() { return "AlVal"; });
    const auto a_exprs = xar_map_list(
      rest_ps,
      [=](auto p) -> AlVal {
        const auto [ps, _h, _t] = xar_split_typed_item(p);
        return al_cat("std::move(", xar_cpp_sanitize_ident(al_str(ps), kw), ")");
      }
    );
    const auto call_args = al_if(al_is_null(a_exprs), [&]() { return "recv"; }, [&]() { return al_cat("recv, ", al_string_join(a_exprs, ", ")); });
    const auto callee = al_if(is_t15, [&]() { return al_cat(cname, "<T>::", mnm); }, [&]() { return al_cat(q_pfx, mnm); });
    return xar_t18b_cpp_dyn_overrides(
      al_tail(oms),
      cname,
      tyvar,
      is_t15,
      anames,
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_cat("  ", rstr, " ", mnm, "(", pstr, ") const override {\n", "    return ", callee, "(", call_args, ");\n  }\n"), acc)
    );
  }
}

/// Build `assoc-low -> typename Trait<T>::Assoc` substitution map for C++20 `DynModel<T>` overrides.
// local
[[nodiscard]] AlVal xar_t18b_cpp_model_tpset(auto anames, std::string cname, auto acc) {
  if (al_is_null(anames)) {
    return acc;
  } else {
    const auto a = al_head(anames);
    return xar_t18b_cpp_model_tpset(
      al_tail(anames),
      cname,
      al_put(acc, al_string_downcase(al_str(a)), al_cat("typename ", cname, "<T>::", xar_pascal_ident(al_str(a), AlMap{})))
    );
  }
}

/// Format parameter declarations for a C++20 virtual method signature.
// local
[[nodiscard]] std::string xar_t18b_cpp_dyn_params(auto ps, auto abmap, auto env, auto stbl, auto kw, auto tpset, auto acc) {
  if (!al_is_pair(ps)) {
    return al_string_join(al_reverse(acc), ", ");
  } else {
    const auto [psym, ht, ty0] = xar_split_typed_item(al_head(ps));
    const auto ty = al_if((al_truthy(ht) && (!al_is_null(abmap))), [&]() { return xar_t18b_subst_assocs(ty0, abmap); }, [&]() { return ty0; });
    const auto tstr = al_if(al_truthy(ht), [&]() { return xar_cpp_render_type_tp(ty, kw, env, stbl, tpset); }, [&]() { return "AlVal"; });
    return xar_t18b_cpp_dyn_params(
      al_tail(ps),
      abmap,
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_cat(tstr, " ", xar_cpp_sanitize_ident(al_str(psym), kw)), acc)
    );
  }
}

/// Render `(__xar_t18b_dyn_pack meta expr)` in C++20 as `make_<trait>_dyn(expr)` per Design Section 10.2.
[[nodiscard]] std::string xar_t18b_cpp_dyn_pack(auto args, auto env, auto stbl) {
  const auto meta = al_head(args);
  const auto tkey = al_head(meta);
  const auto kw = xar_env_kw(env);
  const auto mk = xar_t18b_cpp_make_dyn_name(tkey, env, stbl, kw);
  return al_cat(mk, "(", xar_cpp_render_expr(al_head(al_tail(args)), env, stbl), ")");
}

/// Render `(__xar_t18b_dyn_call meta recv args...)` in C++20 as `d->method(args...)`.
[[nodiscard]] std::string xar_t18b_cpp_dyn_call(auto args, auto env, auto stbl) {
  const auto meta = al_head(args);
  const auto mraw = al_str(al_nth(int64_t{2}, meta));
  const auto kw = xar_env_kw(env);
  const auto recv = xar_cpp_wrap_recv(xar_cpp_render_expr(al_head(al_tail(args)), env, stbl));
  const auto vals = xar_cpp_render_expr_list(al_tail(al_tail(args)), env, stbl, nullptr);
  return al_cat(recv, "->", xar_cpp_sanitize_ident(mraw, kw), "(", al_string_join(vals, ", "), ")");
}

/// Return the C++20 element type when every element of a `list`/`vec` literal is a `__xar_t18b_dyn_pack` of the same dyn type.
[[nodiscard]] AlVal xar_t18b_cpp_dyn_list_elem(auto args, auto env, auto stbl) {
  if (!al_is_pair(args)) {
    return nullptr;
  } else {
    const auto t0 = xar_t18b_pack_ret_ty(al_head(args));
    if ((!al_is_null(t0)) &&
      al_truthy(xar_all_p(
        al_tail(args),
        [=](auto a) -> AlVal {
          return al_equal(xar_t18b_pack_ret_ty(a), t0);
        }
      ))) {
      return xar_t18b_render_dyn_type(t0, "cpp", xar_env_kw(env), env, stbl, nullptr);
    } else {
      return nullptr;
    }
  }
}

/// Render a dyn-used Swift `protocol` with receiver-less methods (and primary associated types when present).
[[nodiscard]] std::string xar_t18b_sw_dyn_trait(auto f, int64_t lvl, auto env, auto stbl) {
  const auto [traw, _tyvar] = xar_trait_hdr(f);
  const auto kw = xar_env_kw(env);
  const auto pad = xar_sw_indent(lvl);
  const auto tname = xar_sw_lookup_pascal(traw, env, stbl, kw);
  const auto sups = xar_map_list(
    xar_trait_super_raws(f),
    [=](auto r) -> AlVal {
      return xar_sw_lookup_pascal(r, env, stbl, kw);
    }
  );
  const auto anames = xar_t15_nat_trait_assoc_names(f);
  const auto avars = xar_map_list(
    anames,
    [=](auto a) -> AlVal {
      return xar_pascal_ident(al_str(a), kw);
    }
  );
  const auto tpset = xar_t18b_assoc_tpset(anames, avars, AlMap{});
  const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
  const auto at_lines = al_bytes_concat(xar_map_list(
    avars,
    [=](auto v) -> AlVal {
      return al_cat(xar_sw_indent(al_fx_add(lvl, int64_t{1})), "associatedtype ", v, "\n");
    }
  ));
  const auto ms_code = xar_t18b_sw_dyn_methods(
    xar_trait_methods(f),
    al_fx_add(lvl, int64_t{1}),
    env,
    stbl_tp,
    kw,
    tpset,
    nullptr
  );
  return al_cat(xar_t18b_trait_eff_comment(f, al_cat(pad, "// ")), pad, "protocol ", tname, al_if(al_is_null(avars), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(avars, ", "), ">"); }), al_if(al_is_null(sups), [&]() { return ""; }, [&]() { return al_cat(": ", al_string_join(sups, ", ")); }), " {\n", at_lines, ms_code, pad, "}\n\n");
}

/// Render receiver-less Swift protocol method signatures for a dyn-used trait.
// local
[[nodiscard]] std::string xar_t18b_sw_dyn_methods(auto ms, int64_t lvl, auto env, auto stbl, auto kw, auto tpset, auto acc) {
  if (al_is_null(ms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(al_head(ms));
    const auto rest_ps = al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; });
    const auto [pn, pt, _hr, _pr, _uq, _e2] = xar_sw_bind_params(rest_ps, nullptr, env, stbl);
    const auto rty = al_if(al_truthy(has_ret), [&]() { return xar_sw_render_type_tp(ret, kw, env, stbl, tpset); }, [&]() { return "Any"; });
    return xar_t18b_sw_dyn_methods(
      al_tail(ms),
      lvl,
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_cat(xar_sw_indent(lvl), "func ", xar_sw_sanitize_ident(mraw, kw), "(", xar_sw_fmt_fn_params(pn, pt, nullptr, nullptr), ") -> ", rty, "\n"), acc)
    );
  }
}

/// Render `(__xar_t18b_dyn_pack meta expr)` in Swift as `(e as any Source)` per Design Section 10.2.
[[nodiscard]] std::string xar_t18b_sw_dyn_pack(auto args, auto env, auto stbl) {
  const auto meta = al_head(args);
  const auto ret_ty = al_nth(int64_t{3}, meta);
  const auto e_str = xar_sw_render_expr(al_head(al_tail(args)), env, stbl);
  const auto dty = xar_t18b_render_dyn_type(ret_ty, "swift", xar_env_kw(env), env, stbl, nullptr);
  return al_cat("(", e_str, " as ", dty, ")");
}

/// Render `(__xar_t18b_dyn_call meta recv args...)` in Swift as `d.method(args...)`.
[[nodiscard]] std::string xar_t18b_sw_dyn_call(auto args, auto env, auto stbl) {
  const auto meta = al_head(args);
  const auto mraw = al_str(al_nth(int64_t{2}, meta));
  const auto kw = xar_env_kw(env);
  const auto recv = xar_sw_render_expr(al_head(al_tail(args)), env, stbl);
  const auto vals = xar_sw_render_expr_list(al_tail(al_tail(args)), env, stbl, nullptr);
  return al_cat(recv, ".", xar_sw_sanitize_ident(mraw, kw), "(", al_string_join(vals, ", "), ")");
}

/// Render a dyn-used Kotlin `interface` with receiver-less methods (and associated type params when present).
[[nodiscard]] std::string xar_t18b_kt_dyn_trait(auto f, int64_t lvl, auto env, auto stbl) {
  const auto [traw, _tyvar] = xar_trait_hdr(f);
  const auto kw = xar_env_kw(env);
  const auto pad = xar_kt_indent(lvl);
  const auto tname = xar_kt_lookup_pascal(traw, env, stbl, kw);
  const auto sups = xar_map_list(
    xar_trait_super_raws(f),
    [=](auto r) -> AlVal {
      return xar_kt_lookup_pascal(r, env, stbl, kw);
    }
  );
  const auto anames = xar_t15_nat_trait_assoc_names(f);
  const auto avars = xar_map_list(
    anames,
    [=](auto a) -> AlVal {
      return xar_pascal_ident(al_str(a), kw);
    }
  );
  const auto tpset = xar_t18b_assoc_tpset(anames, avars, AlMap{});
  const auto stbl_tp = xar_stbl_with_tpset(stbl, tpset);
  const auto ms_code = xar_t18b_kt_dyn_methods(
    xar_trait_methods(f),
    al_fx_add(lvl, int64_t{1}),
    env,
    stbl_tp,
    kw,
    tpset,
    nullptr
  );
  return al_cat(xar_t18b_trait_eff_comment(f, al_cat(pad, "// ")), pad, "interface ", tname, al_if(al_is_null(avars), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(avars, ", "), ">"); }), al_if(al_is_null(sups), [&]() { return ""; }, [&]() { return al_cat(" : ", al_string_join(sups, ", ")); }), " {\n", ms_code, pad, "}\n\n");
}

/// Render receiver-less Kotlin interface method signatures for a dyn-used trait.
// local
[[nodiscard]] std::string xar_t18b_kt_dyn_methods(auto ms, int64_t lvl, auto env, auto stbl, auto kw, auto tpset, auto acc) {
  if (al_is_null(ms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto [mraw, params, has_ret, ret] = xar_trait_method_parts(al_head(ms));
    const auto rest_ps = al_if(al_is_pair(params), [&]() { return al_tail(params); }, [&]() { return nullptr; });
    const auto [pn, pt, _hr, _pr, _uq, _e2] = xar_kt_bind_params(rest_ps, nullptr, env, stbl);
    const auto rty = al_if(al_truthy(has_ret), [&]() { return xar_kt_render_type_tp(ret, kw, env, stbl, tpset); }, [&]() { return "Any?"; });
    return xar_t18b_kt_dyn_methods(
      al_tail(ms),
      lvl,
      env,
      stbl,
      kw,
      tpset,
      al_cons(al_cat(xar_kt_indent(lvl), "fun ", xar_kt_sanitize_ident(mraw, kw), "(", xar_kt_fmt_fn_params(pn, pt, nullptr, nullptr), "): ", rty, "\n"), acc)
    );
  }
}

/// Render `(__xar_t18b_dyn_pack meta expr)` in Kotlin as `(e as Source)` per Design Section 10.2.
[[nodiscard]] std::string xar_t18b_kt_dyn_pack(auto args, auto env, auto stbl) {
  const auto meta = al_head(args);
  const auto ret_ty = al_nth(int64_t{3}, meta);
  const auto e_str = xar_kt_render_expr(al_head(al_tail(args)), env, stbl);
  const auto dty = xar_t18b_render_dyn_type(ret_ty, "kotlin", xar_env_kw(env), env, stbl, nullptr);
  return al_cat("(", e_str, " as ", dty, ")");
}

/// Render `(__xar_t18b_dyn_call meta recv args...)` in Kotlin as `d.method(args...)`.
[[nodiscard]] std::string xar_t18b_kt_dyn_call(auto args, auto env, auto stbl) {
  const auto meta = al_head(args);
  const auto mraw = al_str(al_nth(int64_t{2}, meta));
  const auto kw = xar_env_kw(env);
  const auto recv = xar_kt_render_expr(al_head(al_tail(args)), env, stbl);
  const auto vals = xar_kt_render_expr_list(al_tail(al_tail(args)), env, stbl, nullptr);
  return al_cat(recv, ".", xar_kt_sanitize_ident(mraw, kw), "(", al_string_join(vals, ", "), ")");
}

/// Render each method of a Kotlin dyn-used T15 witness object/class without `override`.
// local
[[nodiscard]] std::string xar_t18b_kt_dyn_impl_methods(auto ds, int64_t lvl, auto env, auto stbl, auto acc) {
  if (!al_is_pair(ds)) {
    return xar_t15_sk_trim_trail_nl(al_bytes_concat(al_reverse(acc)));
  } else {
    return xar_t18b_kt_dyn_impl_methods(
      al_tail(ds),
      lvl,
      env,
      stbl,
      al_cons(xar_kt_render_defun_env(al_head(ds), "pub", lvl, env, stbl), acc)
    );
  }
}

/// Render a T15 `(impl ...)` for a dyn-used trait (such as `Seq` with `(:type Elem)`) as a plain Kotlin witness
/// `object`/`class` so it does not clash with the receiver-less `interface Seq<Elem>` dyn surface.
[[nodiscard]] std::string xar_t18b_kt_dyn_t15_impl(auto f, int64_t lvl, auto env, auto stbl) {
  const auto kw = xar_env_kw(env);
  const auto pad = xar_kt_indent(lvl);
  const auto trait_sym = xar_t15_impl_trait(f);
  const auto impl_tys = xar_t15_impl_types(f);
  const auto cons_list = xar_impl_cons(f);
  const auto is_param = al_is_pair(cons_list);
  const auto wname = xar_t15_kt_witness_name(trait_sym, impl_tys, true, nullptr, env, stbl);
  const auto raw_tps = al_if(al_truthy(is_param), [&]() { return xar_tparam_strs(xar_map_list(cons_list, xar_t15_sk_cons_sym), nullptr); }, [&]() { return nullptr; });
  const auto [tvars, impl_tp] = xar_disambig_tparams(raw_tps, kw, true);
  const auto stbl_im = xar_stbl_with_tpset(stbl, impl_tp);
  const auto tdecl = al_if(al_is_null(tvars), [&]() { return ""; }, [&]() { return al_cat("<", al_string_join(tvars, ", "), ">"); });
  const auto rcmt = [&]() -> AlVal {
    if (al_truthy(is_param)) {
      return xar_t15_sk_requires_cmt(
        cons_list,
        al_if(al_is_null(impl_tp), [&]() { return AlMap{}; }, [&]() { return impl_tp; }),
        pad
      );
    } else {
      return "";
    }
  }();
  const auto kw_decl = (al_truthy(is_param) ? "class " : "object ");
  return al_cat(rcmt, pad, kw_decl, wname, tdecl, " {\n", xar_t18b_kt_dyn_impl_methods(
    xar_impl_members(f),
    al_fx_add(lvl, int64_t{1}),
    env,
    stbl_im,
    nullptr
  ), pad, "}\n\n");
}

