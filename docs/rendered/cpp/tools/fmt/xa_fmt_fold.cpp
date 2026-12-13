// [Alien pure view (cpp) | 154 fns, 0 structs | 0 effectful]
// effects: pmap=2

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
template <typename T> inline bool al_is_int(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_integral_v<D> && !std::is_same_v<D, bool>) { (void)x; return true; }
  else if constexpr (requires { x.is_int(); }) return x.is_int();
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_int(*x);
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
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

[[nodiscard]] AlVal xaf_ast_node_count(auto nd);
[[nodiscard]] AlVal xaf_cst_node_cmts_acc(auto nd, auto acc);
[[nodiscard]] AlVal xaf_cst_has_cmts_p(auto nd);
[[nodiscard]] AlVal xaf_expr_pure_p(auto nd, auto bound, auto fctx);
[[nodiscard]] AlVal xaf_bind_pat_vars(auto pat_nd, auto bound);
[[nodiscard]] AlVal xaf_t2_quote_literal_ok_p(auto nd);
[[nodiscard]] AlVal xaf_t2_static_type_ok_p(auto nd, auto fctx);
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t2_validate_binder_node(auto nd, auto pset, auto gs_scope, auto used, auto fctx);
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t2_validate_items(auto items, auto pset, auto gs_scope, auto used, auto fctx);
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t2_validate_tmpl(auto nd, auto pset, auto gs_scope, auto used, auto fctx);
[[nodiscard]] AlVal xaf_collect_member_names(auto members, auto acc);
[[nodiscard]] AlVal xaf_trait_impl_head_p(auto name);
[[nodiscard]] AlVal xaf_match_tmpl_items(auto titems, auto nitems, auto menv, auto mst);
[[nodiscard]] AlVal xaf_match_tmpl(auto tnd, auto nd, auto menv, auto mst, auto is_head);
[[nodiscard]] AlVal xaf_inst_tmpl(auto tnd, auto pmap, auto gsmap);
[[nodiscard]] AlVal xaf_xform_items(std::vector<std::vector<AlVal>> items, AlMap bound, std::vector<AlVal> flags);
[[nodiscard]] AlVal xaf_defun_head_p(auto name);
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_type_node(auto nd, auto bound, auto flags);
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_skip_lambda_header(auto rest);
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_node(auto nd, auto bound, auto flags);
[[nodiscard]] AlVal xaf_param_spec_node_p(auto nd);
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_node_inner(auto nd, auto bound, auto flags);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_flatten_andor_items(auto items, auto op, auto acc, auto acc_trail, auto orig_trail, auto chg);

/// Exact match with lib/macros.aln valid-binder-p on lowercased symbol name.
[[nodiscard]] AlVal xaf_valid_macro_binder_p(auto low) {
  if (al_is_null(low)) {
    return nullptr;
  } else {
    const auto n = al_len(low);
    if (n == int64_t{0}) {
      return nullptr;
    } else if (al_equal(low, "nil")) {
      return nullptr;
    } else if (al_equal(low, "|nil")) {
      return nullptr;
    } else if (al_equal(low, "|")) {
      return nullptr;
    } else if (al_equal(low, "t")) {
      return nullptr;
    } else if (al_at_c<0>(low) == int64_t{58}) {
      return nullptr;
    } else if (al_at_c<0>(low) == int64_t{33}) {
      return nullptr;
    } else if (al_equal(low, "&rest")) {
      return nullptr;
    } else if (al_equal(low, "quote")) {
      return nullptr;
    } else if (al_equal(low, "quasiquote")) {
      return nullptr;
    } else if (al_equal(low, "unquote")) {
      return nullptr;
    } else if (al_equal(low, "unquote-splicing")) {
      return nullptr;
    } else if ((n >= int64_t{5}) && al_equal(al_sub(low, int64_t{0}, int64_t{5}), "__xa_")) {
      return nullptr;
    } else if ((n >= int64_t{6}) && al_equal(al_sub(low, int64_t{0}, int64_t{6}), "__xam_")) {
      return nullptr;
    } else if ((n >= int64_t{7}) && al_equal(al_sub(low, int64_t{0}, int64_t{7}), "xa-std-")) {
      return nullptr;
    } else if (al_bytes_find_byte(low, int64_t{0}, int64_t{47}) >= int64_t{0}) {
      return nullptr;
    } else {
      return true;
    }
  }
}

/// Check whether a lowercased symbol ends with `#` (auto-gensym suffix syntax).
[[nodiscard]] AlVal xaf_has_trailing_hash_p(auto low) {
  if (al_is_null(low)) {
    return nullptr;
  } else {
    const auto n = al_len(low);
    return ((n >= int64_t{2}) && (al_at(low, al_fx_sub(n, int64_t{1})) == int64_t{35}));
  }
}

/// Test whether a CST node is a symbol ending with `#`.
[[nodiscard]] AlVal xaf_has_trailing_hash_node_p(auto nd) {
  return al_and(
    xaf_is_sym_node(nd),
    [&]() -> AlVal {
      return xaf_has_trailing_hash_p(al_at_c<2>(nd));
    }
  );
}

/// Identify valid auto-gensym names (`foo#`, excluding keywords, caps, and qualified paths).
[[nodiscard]] AlVal xaf_is_gs_sym_p(auto low) {
  if (al_is_null(low)) {
    return nullptr;
  } else {
    const auto n = al_len(low);
    return ((n >= int64_t{2}) &&
      (al_at(low, al_fx_sub(n, int64_t{1})) == int64_t{35}) &&
      (!(al_at_c<0>(low) == int64_t{58})) &&
      (!(al_at_c<0>(low) == int64_t{33})) &&
      (al_bytes_find_byte(low, int64_t{0}, int64_t{47}) < int64_t{0}));
  }
}

/// Test whether a CST node is a valid auto-gensym symbol.
[[nodiscard]] AlVal xaf_is_gs_node_p(auto nd) {
  return al_and(xaf_is_sym_node(nd), [&]() -> AlVal { return xaf_is_gs_sym_p(al_at_c<2>(nd)); });
}

/// Extract the parameter name from either a plain symbol or a typed `(name Type)` parameter.
[[nodiscard]] AlVal xaf_param_lhs_sym(auto nd) {
  if (al_truthy(xaf_is_sym_node(nd))) {
    return al_at_c<2>(nd);
  } else if (al_eq(al_at_c<0>(nd), al_sym("list")) &&
    al_is_pair(al_at_c<1>(nd)) &&
    al_truthy(xaf_is_sym_node(xaf_item_node(al_head(al_at_c<1>(nd)))))) {
    return al_at_c<2>(xaf_item_node(al_head(al_at_c<1>(nd))));
  } else {
    return nullptr;
  }
}

/// Unwrap the template body of either `` `form `` or `(quasiquote form)`.
[[nodiscard]] AlVal xaf_qq_inner(auto nd) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("quote")) && al_equal(al_at_c<1>(nd), "`")) {
    return xaf_item_node(al_at_c<2>(nd));
  } else if (al_eq(k, al_sym("list")) &&
    (xaf_list_len(al_at_c<1>(nd)) == int64_t{2}) &&
    al_equal(xaf_list_head_low(nd), "quasiquote")) {
    return xaf_item_node(al_head(al_tail(al_at_c<1>(nd))));
  } else {
    return nullptr;
  }
}

/// Unwrap the expression inside either `,expr` or `(unquote expr)`.
[[nodiscard]] AlVal xaf_unq_inner(auto nd) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("quote")) && al_equal(al_at_c<1>(nd), ",")) {
    return xaf_item_node(al_at_c<2>(nd));
  } else if (al_eq(k, al_sym("list")) &&
    (xaf_list_len(al_at_c<1>(nd)) == int64_t{2}) &&
    al_equal(xaf_list_head_low(nd), "unquote")) {
    return xaf_item_node(al_head(al_tail(al_at_c<1>(nd))));
  } else {
    return nullptr;
  }
}

/// Detect unquote-splicing forms (`,@x` or `(unquote-splicing x)`), which Tier 2 templates forbid.
[[nodiscard]] AlVal xaf_is_unq_splice_p(auto nd) {
  const auto k = al_at_c<0>(nd);
  return ((al_eq(k, al_sym("quote")) && al_equal(al_at_c<1>(nd), ",@")) ||
    (al_eq(k, al_sym("list")) && al_equal(xaf_list_head_low(nd), "unquote-splicing")));
}

/// Detect nested quasiquote forms, which Tier 2 template validation rejects.
[[nodiscard]] AlVal xaf_is_any_qq_p(auto nd) {
  const auto k = al_at_c<0>(nd);
  return ((al_eq(k, al_sym("quote")) && al_equal(al_at_c<1>(nd), "`")) ||
    (al_eq(k, al_sym("list")) && al_equal(xaf_list_head_low(nd), "quasiquote")));
}

/// Sum AST node counts across a list of CST items for shrinkage gating.
[[nodiscard]] AlVal xaf_ast_node_count_items(auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    return xaf_ast_node_count_items(
      al_tail(items),
      al_fx_add(acc, xaf_ast_node_count(xaf_item_node(al_head(items))))
    );
  }
}

/// Count total CST nodes in a subtree to ensure macro folds strictly reduce AST size.
[[nodiscard]] AlVal xaf_ast_node_count(auto nd) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("atom"))) {
    return int64_t{1};
  } else if (al_eq(k, al_sym("quote"))) {
    return al_fx_add(int64_t{1}, xaf_ast_node_count(xaf_item_node(al_at_c<2>(nd))));
  } else if (al_eq(k, al_sym("list")) || al_eq(k, al_sym("vec"))) {
    return xaf_ast_node_count_items(al_at_c<1>(nd), int64_t{1});
  } else if (al_eq(k, al_sym("dot"))) {
    return al_fx_add(xaf_ast_node_count_items(al_at_c<1>(nd), int64_t{1}), xaf_ast_node_count(xaf_item_node(al_at_c<2>(nd))));
  } else {
    return int64_t{1};
  }
}

/// Accumulate comment strings from a trivia list in source order.
[[nodiscard]] AlVal xaf_cst_cmts_append_triv(auto triv, auto acc) {
  if (al_is_null(triv)) {
    return acc;
  } else {
    const auto t0 = al_head(triv);
    return xaf_cst_cmts_append_triv(
      al_tail(triv),
      al_if(al_eq(al_head(t0), al_sym("cmt")), [&]() { return al_cons(al_tail(t0), acc); }, [&]() { return acc; })
    );
  }
}

/// Collect all comments attached to a CST item (leading trivia, inner node, and EOL).
[[nodiscard]] AlVal xaf_cst_item_cmts(auto it, auto acc) {
  const auto a1 = xaf_cst_cmts_append_triv(xaf_item_triv(it), acc);
  const auto a2 = xaf_cst_node_cmts_acc(xaf_item_node(it), a1);
  const auto eol = xaf_item_eol(it);
  if (al_len(eol) > int64_t{0}) {
    return al_cons(eol, a2);
  } else {
    return a2;
  }
}

/// Collect all comments across a sequence of CST items in source order.
[[nodiscard]] AlVal xaf_cst_items_cmts(auto items, auto acc) {
  if (al_is_null(items)) {
    return acc;
  } else {
    return xaf_cst_items_cmts(al_tail(items), xaf_cst_item_cmts(al_head(items), acc));
  }
}

/// Recursively collect every comment inside a CST node to verify lossless preservation.
[[nodiscard]] AlVal xaf_cst_node_cmts_acc(auto nd, auto acc) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("atom"))) {
    return acc;
  } else if (al_eq(k, al_sym("quote"))) {
    return xaf_cst_item_cmts(al_at_c<2>(nd), acc);
  } else if (al_eq(k, al_sym("list")) || al_eq(k, al_sym("vec"))) {
    return xaf_cst_cmts_append_triv(al_at_c<2>(nd), xaf_cst_items_cmts(al_at_c<1>(nd), acc));
  } else if (al_eq(k, al_sym("dot"))) {
    return xaf_cst_cmts_append_triv(
      al_at_c<3>(nd),
      xaf_cst_item_cmts(al_at_c<2>(nd), xaf_cst_items_cmts(al_at_c<1>(nd), acc))
    );
  } else {
    return acc;
  }
}

/// Fast-path check for whether a trivia list holds any `'cmt` entry so macro folding can skip comment-diffing when none exist.
[[nodiscard]] AlVal xaf_triv_has_cmt_p(auto triv) {
  if (al_is_null(triv)) {
    return nullptr;
  } else if (al_eq(al_head(al_head(triv)), al_sym("cmt"))) {
    return true;
  } else {
    return xaf_triv_has_cmt_p(al_tail(triv));
  }
}

/// Check whether a CST item carries leading, end-of-line, or nested comments so lossless folding can short-circuit on comment-free nodes.
[[nodiscard]] AlVal xaf_cst_item_has_cmts_p(auto it) {
  return al_or(
    xaf_triv_has_cmt_p(xaf_item_triv(it)),
    [&]() -> AlVal {
      return al_or(
        (al_len(xaf_item_eol(it)) > int64_t{0}),
        [&]() -> AlVal {
          return xaf_cst_has_cmts_p(xaf_item_node(it));
        }
      );
    }
  );
}

/// Return true on the first CST item in a list that contains any comment.
[[nodiscard]] AlVal xaf_cst_items_has_cmts_p(auto items) {
  if (al_is_null(items)) {
    return nullptr;
  } else if (al_truthy(xaf_cst_item_has_cmts_p(al_head(items)))) {
    return true;
  } else {
    return xaf_cst_items_has_cmts_p(al_tail(items));
  }
}

/// Recursively detect whether any comment lives inside a CST node (quotes, lists, vectors, and dotted pairs).
[[nodiscard]] AlVal xaf_cst_has_cmts_p(auto nd) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("atom"))) {
    return nullptr;
  } else if (al_eq(k, al_sym("quote"))) {
    return xaf_cst_item_has_cmts_p(al_at_c<2>(nd));
  } else if (al_eq(k, al_sym("list")) || al_eq(k, al_sym("vec"))) {
    return al_or(
      xaf_triv_has_cmt_p(al_at_c<2>(nd)),
      [&]() -> AlVal {
        return xaf_cst_items_has_cmts_p(al_at_c<1>(nd));
      }
    );
  } else if (al_eq(k, al_sym("dot"))) {
    return al_or(
      xaf_triv_has_cmt_p(al_at_c<3>(nd)),
      [&]() -> AlVal {
        return al_or(
          xaf_cst_item_has_cmts_p(al_at_c<2>(nd)),
          [&]() -> AlVal {
            return xaf_cst_items_has_cmts_p(al_at_c<1>(nd));
          }
        );
      }
    );
  } else {
    return nullptr;
  }
}

/// Return the ordered list of all comment strings inside a CST node for equality checking.
[[nodiscard]] AlVal xaf_cst_node_cmts(auto nd) {
  return al_reverse(xaf_cst_node_cmts_acc(nd, nullptr));
}

/// Check whether a trait method declaration or an impl member definition in this file binds a name.
/// This set only ever blocks a fold (a call to such a name resolves to the method, not to a macro);
/// it is deliberately separate from `topdefs`, which `xaf-tmpl-sym-mod-unsafe-p` also reads to permit folds.
// local
[[nodiscard]] AlVal xaf_tim_shadowed_p(auto sym, auto bound) {
  if (al_is_null(sym) || al_is_null(bound)) {
    return nullptr;
  } else {
    const auto m = al_get(bound, "__xaf_tim_defs__");
    return ((!al_is_null(m)) && (!(al_is_null(al_get(m, sym)))));
  }
}

/// Verify a core operator or target macro name is not shadowed by locals, top-level defs, or macros.
[[nodiscard]] AlVal xaf_core_unshadowed_p(auto sym, auto bound, auto fctx) {
  const auto topdefs = al_at_c<2>(fctx);
  const auto mcnts = al_at_c<3>(fctx);
  return (al_is_null(al_get(bound, sym)) &&
    al_is_null(al_get(topdefs, sym)) &&
    al_is_null(al_get(mcnts, sym)) &&
    (!(al_truthy(xaf_tim_shadowed_p(sym, bound)))) &&
    (!(al_truthy(xaf_has_mac_p(sym, bound)))));
}

/// Whitelist side-effect-free pure operations safe to duplicate when collapsing repeated macro parameters.
[[nodiscard]] AlVal xaf_pure_op_p(auto hn) {
  return (al_equal(hn, "+") ||
    al_equal(hn, "-") ||
    al_equal(hn, "*") ||
    al_equal(hn, "fx+") ||
    al_equal(hn, "fx-") ||
    al_equal(hn, "fx*") ||
    al_equal(hn, "f64+") ||
    al_equal(hn, "f64-") ||
    al_equal(hn, "f64*") ||
    al_equal(hn, "bitand") ||
    al_equal(hn, "bitor") ||
    al_equal(hn, "bitxor") ||
    al_equal(hn, "shl") ||
    al_equal(hn, "shr") ||
    al_equal(hn, "fxand") ||
    al_equal(hn, "fxor") ||
    al_equal(hn, "fxxor") ||
    al_equal(hn, "fxshl") ||
    al_equal(hn, "fxshr") ||
    al_equal(hn, "=") ||
    al_equal(hn, "<") ||
    al_equal(hn, ">") ||
    al_equal(hn, "<=") ||
    al_equal(hn, ">=") ||
    al_equal(hn, "fx=") ||
    al_equal(hn, "fx<") ||
    al_equal(hn, "fx>") ||
    al_equal(hn, "fx<=") ||
    al_equal(hn, "fx>=") ||
    al_equal(hn, "f64=") ||
    al_equal(hn, "f64<") ||
    al_equal(hn, "f64>") ||
    al_equal(hn, "f64<=") ||
    al_equal(hn, "f64>=") ||
    al_equal(hn, "eq") ||
    al_equal(hn, "equal") ||
    al_equal(hn, "null") ||
    al_equal(hn, "not") ||
    al_equal(hn, "pairp") ||
    al_equal(hn, "symbolp") ||
    al_equal(hn, "stringp") ||
    al_equal(hn, "numberp") ||
    al_equal(hn, "vecp") ||
    al_equal(hn, "mapp") ||
    al_equal(hn, "cons") ||
    al_equal(hn, "list") ||
    al_equal(hn, "vec") ||
    al_equal(hn, "len") ||
    al_equal(hn, "cat") ||
    al_equal(hn, "str") ||
    al_equal(hn, "string-downcase") ||
    al_equal(hn, "string-upcase") ||
    al_equal(hn, "reverse") ||
    al_equal(hn, "append") ||
    al_equal(hn, "and") ||
    al_equal(hn, "or") ||
    al_equal(hn, "if"));
}

/// Identify built-in core symbols and keywords that remain safe even in scopes with opaque imports.
[[nodiscard]] AlVal xaf_is_core_sym_p(auto s) {
  return al_or(
    al_equal(s, "t"),
    [&]() -> AlVal {
      return al_or(
        al_equal(s, "nil"),
        [&]() -> AlVal {
          return al_or(
            al_equal(s, "else"),
            [&]() -> AlVal {
              return al_or(
                al_equal(s, "otherwise"),
                [&]() -> AlVal {
                  return al_or(
                    al_equal(s, "_"),
                    [&]() -> AlVal {
                      return al_or(
                        ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{58})),
                        [&]() -> AlVal {
                          return al_or(
                            xaf_thread_bad_head_p(s),
                            [&]() -> AlVal {
                              return al_or(
                                xaf_is_core_fn_p(s),
                                [&]() -> AlVal {
                                  return al_or(
                                    xaf_pure_op_p(s),
                                    [&]() -> AlVal {
                                      return al_or(
                                        al_equal(s, "f64/"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            al_equal(s, "bytes-concat"),
                                            [&]() -> AlVal {
                                              return al_or(
                                                al_equal(s, "bytes-find-byte"),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    al_equal(s, "string-find"),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        al_equal(s, "char-code-at"),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            al_equal(s, "read-file"),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                al_equal(s, "write-file"),
                                                                [&]() -> AlVal {
                                                                  return al_or(
                                                                    al_equal(s, "map-keys"),
                                                                    [&]() -> AlVal {
                                                                      return al_or(
                                                                        al_equal(s, "map-len"),
                                                                        [&]() -> AlVal {
                                                                          return al_or(
                                                                            al_equal(s, "map-get"),
                                                                            [&]() -> AlVal {
                                                                              return al_or(
                                                                                al_equal(s, "map-has"),
                                                                                [&]() -> AlVal {
                                                                                  return al_or(
                                                                                    al_equal(s, "map-put"),
                                                                                    [&]() -> AlVal {
                                                                                      return al_or(
                                                                                        al_equal(s, "map-del"),
                                                                                        [&]() -> AlVal {
                                                                                          return al_or(
                                                                                            al_equal(s, "make-map"),
                                                                                            [&]() -> AlVal {
                                                                                              return al_or(
                                                                                                al_equal(s, "vec-len"),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_or(
                                                                                                    al_equal(s, "vec-ref"),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_or(
                                                                                                        xaf_t21_vec_builtin_p(s),
                                                                                                        [&]() -> AlVal {
                                                                                                          return (al_equal(s, "pvecp") ||
                                                                                                            al_equal(s, "pvec-empty") ||
                                                                                                            al_equal(s, "pvec-len") ||
                                                                                                            al_equal(s, "pvec-ref") ||
                                                                                                            al_equal(s, "pvec-set") ||
                                                                                                            al_equal(s, "pvec-push") ||
                                                                                                            al_equal(s, "i64") ||
                                                                                                            al_equal(s, "f64") ||
                                                                                                            al_equal(s, "num") ||
                                                                                                            al_equal(s, "number") ||
                                                                                                            al_equal(s, "bool") ||
                                                                                                            al_equal(s, "any") ||
                                                                                                            al_equal(s, "pvec") ||
                                                                                                            al_equal(s, "f64-vec") ||
                                                                                                            al_equal(s, "i64-vec") ||
                                                                                                            al_equal(s, "f32-vec") ||
                                                                                                            al_equal(s, "i32-vec") ||
                                                                                                            al_equal(s, "u8-vec"));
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
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Reject template symbols that module qualification or opaque imports could rebind at expansion time.
[[nodiscard]] AlVal xaf_tmpl_sym_mod_unsafe_p(auto sym, auto fctx) {
  if (al_is_null(fctx) || al_is_null(sym)) {
    return nullptr;
  } else {
    const auto sl = xaf_find_last_slash(sym, al_fx_sub(al_len(sym), int64_t{1}));
    if ((sl > int64_t{0}) &&
      (!(al_equal(sym, "/"))) &&
      (!(al_equal(sym, "fx/"))) &&
      (!(al_equal(sym, "f64/")))) {
      return al_has(al_at_c<6>(fctx), al_sub(sym, int64_t{0}, sl));
    } else {
      const auto mod_locals = al_at_c<4>(fctx);
      const auto imp_syms = al_at_c<5>(fctx);
      const auto has_opaque = al_at_c<7>(fctx);
      const auto file_topdefs = al_at_c<8>(fctx);
      return al_or(
        ((!al_is_null(mod_locals)) && al_has(mod_locals, sym)),
        [&]() -> AlVal {
          return al_or(
            al_has(imp_syms, sym),
            [&]() -> AlVal {
              return al_and(
                has_opaque,
                [&]() -> AlVal {
                  return ((!al_truthy(xaf_is_core_sym_p(sym))) && (!(al_has(file_topdefs, sym))));
                }
              );
            }
          );
        }
      );
    }
  }
}

/// Reject literal binders in templates or `when-let` that would shadow module-local or imported symbols.
[[nodiscard]] AlVal xaf_binder_mod_unsafe_p(auto v, auto fctx) {
  if (al_is_null(fctx) || al_is_null(v)) {
    return nullptr;
  } else {
    const auto mod_locals = al_at_c<4>(fctx);
    const auto imp_syms = al_at_c<5>(fctx);
    const auto has_opaque = al_at_c<7>(fctx);
    return al_or(
      has_opaque,
      [&]() -> AlVal {
        return (((!al_is_null(mod_locals)) && al_has(mod_locals, v)) || al_has(imp_syms, v));
      }
    );
  }
}

/// Verify a `match` pattern binds no symbol (including Wave-T18 record puns and typed patterns)
/// that collides with module-local or imported names.
[[nodiscard]] AlVal xaf_pat_binders_mod_ok_p(auto pat_nd, auto fctx) {
  if (al_is_null(fctx)) {
    return true;
  } else {
    return xaf_all_p(
      al_map_keys(xaf_bind_pat_vars(pat_nd, AlMap{})),
      [=](auto v) -> AlVal {
        return (al_equal(v, "t") || (!(al_truthy(xaf_binder_mod_unsafe_p(v, fctx)))));
      }
    );
  }
}

/// Check that every argument item in a call is provably side-effect-free.
[[nodiscard]] AlVal xaf_expr_pure_items_p(auto items, auto bound, auto fctx) {
  if (al_is_null(items)) {
    return true;
  } else if (al_truthy(xaf_expr_pure_p(xaf_item_node(al_head(items)), bound, fctx))) {
    return xaf_expr_pure_items_p(al_tail(items), bound, fctx);
  } else {
    return nullptr;
  }
}

/// Determine if an expression is provably pure so duplicating it across repeated macro parameters preserves semantics.
[[nodiscard]] AlVal xaf_expr_pure_p(auto nd, auto bound, auto fctx) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("atom"))) {
    return true;
  } else if (al_eq(k, al_sym("quote"))) {
    return al_equal(al_at_c<1>(nd), "'");
  } else if (al_eq(k, al_sym("vec"))) {
    return true;
  } else if (al_eq(k, al_sym("list"))) {
    const auto items = al_at_c<1>(nd);
    if (al_is_null(items)) {
      return nullptr;
    } else {
      const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
      if (al_is_null(hn)) {
        return nullptr;
      } else if (al_equal(hn, "quote")) {
        return xaf_core_unshadowed_p("quote", bound, fctx);
      } else if (al_truthy(xaf_pure_op_p(hn)) &&
        al_truthy(xaf_core_unshadowed_p(hn, bound, fctx)) &&
        (!(al_truthy(xaf_is_user_mac_p(hn, bound))))) {
        return xaf_expr_pure_items_p(al_tail(items), bound, fctx);
      } else {
        return nullptr;
      }
    }
  } else {
    return nullptr;
  }
}

/// Add all pattern-bound variables across a list of sub-patterns to the lexical bound map.
[[nodiscard]] AlVal xaf_bind_pat_vars_items(auto items, auto bound) {
  if (al_is_null(items)) {
    return bound;
  } else {
    return xaf_bind_pat_vars_items(
      al_tail(items),
      xaf_bind_pat_vars(xaf_item_node(al_head(items)), bound)
    );
  }
}

/// Collect variables bound by a `match` pattern into the lexical scope map.
[[nodiscard]] AlVal xaf_bind_pat_vars(auto pat_nd, auto bound) {
  const auto k = al_at_c<0>(pat_nd);
  if (al_eq(k, al_sym("atom"))) {
    if (al_truthy(xaf_is_sym_node(pat_nd))) {
      const auto low = al_at_c<2>(pat_nd);
      if (al_equal(low, "_") ||
        al_equal(low, "nil") ||
        ((al_len(low) > int64_t{0}) && (al_at_c<0>(low) == int64_t{58}))) {
        return bound;
      } else {
        return al_put(bound, low, true);
      }
    } else {
      return bound;
    }
  } else if (al_eq(k, al_sym("quote"))) {
    return bound;
  } else if (al_eq(k, al_sym("vec"))) {
    return xaf_bind_pat_vars_items(al_at_c<1>(pat_nd), bound);
  } else if (al_eq(k, al_sym("dot"))) {
    return xaf_bind_pat_vars(
      xaf_item_node(al_at_c<2>(pat_nd)),
      xaf_bind_pat_vars_items(al_at_c<1>(pat_nd), bound)
    );
  } else if (al_eq(k, al_sym("list"))) {
    const auto items = al_at_c<1>(pat_nd);
    if (al_is_null(items)) {
      return bound;
    } else {
      const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
      if (al_equal(hn, "quote")) {
        return bound;
      } else if (al_equal(hn, ":") && al_is_pair(al_tail(items))) {
        return xaf_bind_pat_vars(xaf_item_node(al_head(al_tail(items))), bound);
      } else if (al_equal(hn, "record")) {
        return xaf_t18_bind_rec_pat_vars(al_tail(items), bound);
      } else {
        return xaf_bind_pat_vars_items(al_tail(items), bound);
      }
    }
  } else {
    return bound;
  }
}

/// Scope definition & macro harvesting for Tier 1 and Tier 2
/// Extract the type or field name from either a plain symbol or parameterized `(Name T...)` header.
[[nodiscard]] AlVal xaf_type_hdr_name(auto nd) {
  if (al_truthy(xaf_is_sym_node(nd))) {
    return al_at_c<2>(nd);
  } else if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
    return xaf_sym_low(xaf_item_node(al_head(al_at_c<1>(nd))));
  } else {
    return nullptr;
  }
}

/// Resolve one generic header element to its type variable: bare `a` or constrained `(a Ord Show)`.
/// Returns nil for `!`-prefixed effect variables and anything that is not a type variable.
// local
[[nodiscard]] AlVal xaf_tparam_name(auto pn) {
  const auto snd = [&]() -> AlVal {
    if (al_truthy(xaf_is_sym_node(pn))) {
      return pn;
    } else if (al_eq(al_at_c<0>(pn), al_sym("list")) && al_is_pair(al_at_c<1>(pn))) {
      const auto h = xaf_item_node(al_head(al_at_c<1>(pn)));
      if (al_truthy(xaf_is_sym_node(h))) {
        return h;
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(snd)) {
    return nullptr;
  } else {
    const auto s = al_at_c<2>(snd);
    if ((al_len(s) > int64_t{0}) && (!(al_at_c<0>(s) == int64_t{33}))) {
      return s;
    } else {
      return nullptr;
    }
  }
}

/// Collect value type parameter names from a header list, stopping at `:where` and skipping `!`-prefixed effect variables.
[[nodiscard]] AlVal xaf_bind_tparams_map(auto pitems, auto bmap) {
  if (al_is_null(pitems) || al_equal(xaf_sym_low(xaf_item_node(al_head(pitems))), ":where")) {
    return bmap;
  } else {
    const auto nm = xaf_tparam_name(xaf_item_node(al_head(pitems)));
    if (al_is_null(nm)) {
      return xaf_bind_tparams_map(al_tail(pitems), bmap);
    } else {
      return xaf_bind_tparams_map(al_tail(pitems), al_put(bmap, nm, true));
    }
  }
}

/// Collect generic value type parameter names from a parameterized `def`/`struct`/`data` header (excluding `!e` effect vars).
[[nodiscard]] AlVal xaf_type_hdr_tparams(auto nd) {
  if (al_eq(al_at_c<0>(nd), al_sym("list")) &&
    al_is_pair(al_at_c<1>(nd)) &&
    al_is_pair(al_tail(al_at_c<1>(nd)))) {
    return xaf_bind_tparams_map(al_tail(al_at_c<1>(nd)), AlMap{});
  } else {
    return AlMap{};
  }
}

/// Recognize built-in, `!Type`, singleton, compound, or type-parameter annotations in struct field specs.
[[nodiscard]] AlVal xaf_is_builtin_type_node_p(auto nd, auto tparams) {
  if (al_eq(al_at_c<0>(nd), al_sym("list"))) {
    return true;
  } else if (al_truthy(xaf_is_singleton_type_p(nd))) {
    return true;
  } else if (al_truthy(xaf_is_sym_node(nd))) {
    const auto s = al_at_c<2>(nd);
    return (al_has(tparams, s) ||
      ((al_len(s) > int64_t{1}) && (al_at_c<0>(s) == int64_t{33})) ||
      al_equal(s, "int") ||
      al_equal(s, "i64") ||
      al_equal(s, "f64") ||
      al_equal(s, "num") ||
      al_equal(s, "number") ||
      al_equal(s, "str") ||
      al_equal(s, "string") ||
      al_equal(s, "bool") ||
      al_equal(s, "any") ||
      al_equal(s, "list") ||
      al_equal(s, "vec") ||
      al_equal(s, "pvec") ||
      al_equal(s, "map") ||
      al_equal(s, "pair") ||
      al_equal(s, "tuple") ||
      al_equal(s, "future") ||
      al_equal(s, "f64-vec") ||
      al_equal(s, "i64-vec") ||
      al_equal(s, "f32-vec") ||
      al_equal(s, "i32-vec") ||
      al_equal(s, "u8-vec") ||
      al_equal(s, "bytes") ||
      al_equal(s, "chan") ||
      al_equal(s, "pid") ||
      al_equal(s, "symbol") ||
      al_equal(s, "sym") ||
      al_equal(s, "fn"));
  } else {
    return nullptr;
  }
}

/// Register generated `struct-field` accessor and `struct-with-field` updater names in topdefs.
[[nodiscard]] AlVal xaf_add_struct_field(auto sname, auto fn, auto topdefs) {
  if (al_is_null(fn)) {
    return topdefs;
  } else {
    return al_put(al_put(topdefs, al_cat(sname, "-", fn), true), al_cat(sname, "-with-", fn), true);
  }
}

/// Register field accessors/updaters for every field spec in a `struct` definition.
[[nodiscard]] AlVal xaf_add_struct_topdefs(auto sname, auto fields, auto topdefs) {
  if (al_is_null(fields)) {
    return topdefs;
  } else {
    const auto fnd = xaf_item_node(al_head(fields));
    const auto fn = xaf_type_hdr_name(fnd);
    return xaf_add_struct_topdefs(sname, al_tail(fields), xaf_add_struct_field(sname, fn, topdefs));
  }
}

/// Register constructor, predicate, and field helpers generated by a `struct`/`defstruct` form.
[[nodiscard]] AlVal xaf_add_struct_form_defs(auto sn, auto hdr_nd, auto r2, auto topdefs) {
  const auto t1 = al_put(al_put(al_put(topdefs, sn, true), al_cat("make-", sn), true), al_cat(sn, "-p"), true);
  if (al_is_null(r2)) {
    return t1;
  } else if (al_is_null(al_tail(r2)) && al_eq(al_at_c<0>(xaf_item_node(al_head(r2))), al_sym("list"))) {
    const auto f0its = al_at_c<1>(xaf_item_node(al_head(r2)));
    if (al_is_null(f0its)) {
      return t1;
    } else if (al_eq(al_at_c<0>(xaf_item_node(al_head(f0its))), al_sym("list"))) {
      return xaf_add_struct_topdefs(sn, f0its, t1);
    } else if (!(xaf_list_len(f0its) == int64_t{2})) {
      return xaf_add_struct_topdefs(sn, f0its, t1);
    } else {
      const auto tparams = xaf_type_hdr_tparams(hdr_nd);
      const auto a0 = xaf_sym_low(xaf_item_node(al_head(f0its)));
      const auto b_nd = xaf_item_node(al_head(al_tail(f0its)));
      const auto t2 = xaf_add_struct_field(sn, a0, t1);
      if (al_truthy(xaf_is_builtin_type_node_p(b_nd, tparams))) {
        return t2;
      } else {
        return xaf_add_struct_field(sn, xaf_sym_low(b_nd), t2);
      }
    }
  } else {
    return xaf_add_struct_topdefs(sn, r2, t1);
  }
}

/// Register field accessor names generated for an ADT variant's payload fields.
[[nodiscard]] AlVal xaf_add_data_var_fields(auto vname, auto fspecs, auto topdefs) {
  if (al_is_null(fspecs)) {
    return topdefs;
  } else {
    const auto fnd = xaf_item_node(al_head(fspecs));
    const auto fn = xaf_type_hdr_name(fnd);
    return xaf_add_data_var_fields(
      vname,
      al_tail(fspecs),
      al_if(al_is_null(fn), [&]() { return topdefs; }, [&]() { return al_put(topdefs, al_cat(vname, "-", fn), true); })
    );
  }
}

/// Register constructors, predicates, and field accessors for every variant of a `data` definition.
[[nodiscard]] AlVal xaf_add_data_topdefs(auto vars, auto topdefs) {
  if (al_is_null(vars)) {
    return topdefs;
  } else {
    const auto vnd = xaf_item_node(al_head(vars));
    const auto vn = xaf_type_hdr_name(vnd);
    if (al_is_null(vn)) {
      return xaf_add_data_topdefs(al_tail(vars), topdefs);
    } else {
      const auto t1 = al_put(al_put(topdefs, vn, true), al_cat(vn, "-p"), true);
      const auto t2 = al_if((al_eq(al_at_c<0>(vnd), al_sym("list")) && al_is_pair(al_tail(al_at_c<1>(vnd)))), [&]() { return xaf_add_data_var_fields(vn, al_tail(al_at_c<1>(vnd)), t1); }, [&]() { return t1; });
      return xaf_add_data_topdefs(al_tail(vars), t2);
    }
  }
}

/// Harvest all top-level/module value definitions and macro occurrence counts for shadowing checks.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_collect_scope_defs(auto items, auto topdefs, auto mcnts) {
  if (al_is_null(items)) {
    return std::make_tuple(topdefs, mcnts);
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
      const auto xs = al_at_c<1>(nd);
      const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
      if (al_equal(hn, "defmacro") && al_is_pair(al_tail(xs))) {
        const auto mn = xaf_sym_low(xaf_item_node(al_head(al_tail(xs))));
        if (al_is_null(mn)) {
          return xaf_collect_scope_defs(al_tail(items), topdefs, mcnts);
        } else {
          return xaf_collect_scope_defs(
            al_tail(items),
            topdefs,
            al_put(mcnts, mn, al_fx_add(al_map_get_or(mcnts, mn, int64_t{0}), int64_t{1}))
          );
        }
      } else if (al_truthy(xaf_defun_head_p(hn)) && al_is_pair(al_tail(xs))) {
        const auto fn = xaf_type_hdr_name(xaf_item_node(al_head(al_tail(xs))));
        return xaf_collect_scope_defs(
          al_tail(items),
          al_if(al_is_null(fn), [&]() { return topdefs; }, [&]() { return al_put(topdefs, fn, true); }),
          mcnts
        );
      } else if (al_equal(hn, "defvar") && al_is_pair(al_tail(xs))) {
        const auto fn = xaf_sym_low(xaf_item_node(al_head(al_tail(xs))));
        return xaf_collect_scope_defs(
          al_tail(items),
          al_if(al_is_null(fn), [&]() { return topdefs; }, [&]() { return al_put(topdefs, fn, true); }),
          mcnts
        );
      } else if ((al_equal(hn, "struct") || al_equal(hn, "defstruct")) && al_is_pair(al_tail(xs))) {
        const auto hdr_nd = xaf_item_node(al_head(al_tail(xs)));
        const auto sn = xaf_type_hdr_name(hdr_nd);
        const auto t2 = al_if(al_is_null(sn), [&]() { return topdefs; }, [&]() { return xaf_add_struct_form_defs(sn, hdr_nd, al_tail(al_tail(xs)), topdefs); });
        return xaf_collect_scope_defs(al_tail(items), t2, mcnts);
      } else if (al_equal(hn, "newtype") && al_is_pair(al_tail(xs))) {
        const auto sn = xaf_type_hdr_name(xaf_item_node(al_head(al_tail(xs))));
        const auto t2 = al_if(al_is_null(sn), [&]() { return topdefs; }, [&]() { return xaf_t21a_add_newtype_defs(sn, al_tail(al_tail(xs)), topdefs); });
        return xaf_collect_scope_defs(al_tail(items), t2, mcnts);
      } else if (al_equal(hn, "data") && al_is_pair(al_tail(xs))) {
        const auto dn = xaf_type_hdr_name(xaf_item_node(al_head(al_tail(xs))));
        const auto t1 = al_if(al_is_null(dn), [&]() { return topdefs; }, [&]() { return al_put(al_put(topdefs, dn, true), al_cat(dn, "-p"), true); });
        const auto t2 = xaf_add_data_topdefs(al_tail(al_tail(xs)), t1);
        return xaf_collect_scope_defs(al_tail(items), t2, mcnts);
      } else if (al_equal(hn, "type") && al_is_pair(al_tail(xs))) {
        const auto tn = xaf_type_hdr_name(xaf_item_node(al_head(al_tail(xs))));
        return xaf_collect_scope_defs(
          al_tail(items),
          al_if(al_is_null(tn), [&]() { return topdefs; }, [&]() { return al_put(topdefs, tn, true); }),
          mcnts
        );
      } else {
        return xaf_collect_scope_defs(al_tail(items), topdefs, mcnts);
      }
    } else {
      return xaf_collect_scope_defs(al_tail(items), topdefs, mcnts);
    }
  }
}

/// Insert a list of string keys into a HAMT map with value `t`.
[[nodiscard]] XafStrset xaf_put_str_list(XafStrlist ks, XafStrset m) {
  if (al_is_null(ks)) {
    return m;
  } else {
    return xaf_put_str_list(al_tail(ks), al_put(m, al_head(ks), true));
  }
}

/// Return the canonical list of macro names exported by standard `lib/macros.aln`.
[[nodiscard]] XafStrlist xaf_macros_exports_list() {
  return al_list(
    "when",
    "unless",
    "if-let",
    "when-let",
    "->",
    "doto",
    "let-ok",
    "cond-let",
    "some->",
    "as->",
    "cond->",
    "and-let*",
    "let-result",
    "let-some",
    "do-with"
  );
}

/// Validate a module alias or `:only` symbol name (non-keyword, non-cap, unqualified).
[[nodiscard]] AlVal xaf_valid_alias_sym_p(auto low) {
  return ((!al_is_null(low)) &&
    (al_len(low) > int64_t{0}) &&
    (!(al_at_c<0>(low) == int64_t{58})) &&
    (!(al_at_c<0>(low) == int64_t{33})) &&
    (al_bytes_find_byte(low, int64_t{0}, int64_t{47}) < int64_t{0}));
}

/// Parse the symbol list following `:only` in an `(import ...)` form.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_parse_only_syms(auto items, auto acc, auto ks) {
  if (al_is_null(items)) {
    return std::make_tuple(true, acc, al_reverse(ks));
  } else {
    const auto s = xaf_sym_low(xaf_item_node(al_head(items)));
    if ((!al_is_null(s)) && al_truthy(xaf_valid_alias_sym_p(s))) {
      return xaf_parse_only_syms(al_tail(items), al_put(acc, s, true), al_cons(s, ks));
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr);
    }
  }
}

/// Parse `:as` and `:only` options on an `(import ...)` form, failing closed on unknown options.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xaf_parse_macros_imp_opts(auto opts, auto alias, auto onlymap, auto onlykeys, auto has_only) {
  if (al_is_null(opts)) {
    return std::make_tuple(true, alias, onlymap, onlykeys, has_only);
  } else {
    const auto kw = xaf_sym_low(xaf_item_node(al_head(opts)));
    if (al_equal(kw, ":as")) {
      if ((!al_is_null(alias)) || al_is_null(al_tail(opts))) {
        return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr);
      } else {
        const auto al = xaf_sym_low(xaf_item_node(al_head(al_tail(opts))));
        if (!al_truthy(xaf_valid_alias_sym_p(al))) {
          return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr);
        } else {
          return xaf_parse_macros_imp_opts(al_tail(al_tail(opts)), al, onlymap, onlykeys, has_only);
        }
      }
    } else if (al_equal(kw, ":only")) {
      if (al_truthy(has_only) || al_is_null(al_tail(opts))) {
        return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr);
      } else {
        const auto ond = xaf_item_node(al_head(al_tail(opts)));
        if (!(al_eq(al_at_c<0>(ond), al_sym("list")))) {
          return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr);
        } else {
          const auto [ok, om, oks] = xaf_parse_only_syms(al_at_c<1>(ond), AlMap{}, nullptr);
          if (al_is_null(ok)) {
            return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr);
          } else {
            return xaf_parse_macros_imp_opts(al_tail(al_tail(opts)), alias, om, oks, true);
          }
        }
      }
    } else {
      return std::make_tuple(nullptr, nullptr, nullptr, nullptr, nullptr);
    }
  }
}

/// Extract the `:as` alias symbol from an import option list, if present.
[[nodiscard]] AlVal xaf_find_imp_alias(auto opts) {
  if (al_is_null(opts)) {
    return nullptr;
  } else {
    const auto kw = xaf_sym_low(xaf_item_node(al_head(opts)));
    if (al_equal(kw, ":as") && al_is_pair(al_tail(opts))) {
      return xaf_sym_low(xaf_item_node(al_head(al_tail(opts))));
    } else {
      return xaf_find_imp_alias(al_tail(opts));
    }
  }
}

/// Detect module alias collisions across imports so Tier 1 folding never emits an ambiguous prefix.
[[nodiscard]] AlVal xaf_collect_alias_conflicts(auto items, auto mmods, auto amap) {
  if (al_is_null(items)) {
    return amap;
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
      const auto xs = al_at_c<1>(nd);
      const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
      if (al_equal(hn, "import") && al_is_pair(al_tail(xs))) {
        const auto modn = xaf_sym_low(xaf_item_node(al_head(al_tail(xs))));
        if (al_is_null(modn)) {
          return xaf_collect_alias_conflicts(al_tail(items), mmods, amap);
        } else {
          const auto al0 = xaf_find_imp_alias(al_tail(al_tail(xs)));
          const auto al = al_if(al_is_null(al0), [&]() { return modn; }, [&]() { return al0; });
          const auto prev = al_get(amap, al);
          const auto val = [&]() -> AlVal {
            if (al_has(mmods, al) && (!(al_equal(al, modn)))) {
              return "__conflict__";
            } else if ((!al_is_null(prev)) && (!(al_equal(prev, modn)))) {
              return "__conflict__";
            } else {
              return modn;
            }
          }();
          return xaf_collect_alias_conflicts(al_tail(items), mmods, al_put(amap, al, val));
        }
      } else {
        return xaf_collect_alias_conflicts(al_tail(items), mmods, amap);
      }
    } else {
      return xaf_collect_alias_conflicts(al_tail(items), mmods, amap);
    }
  }
}

/// Activate a Tier 1 macro (`when`/`unless`/`when-let`/`if-let`) in the fold table unless shadowed or filtered.
[[nodiscard]] XafStrmap xaf_t1_put_if_allowed(XafStrmap t1_map, std::string cname, std::string pfx, auto onlymap, auto has_only, XafStrset imp_syms, auto alias) {
  if (al_has(t1_map, cname) ||
    (al_is_null(alias) && al_has(imp_syms, cname)) ||
    (al_truthy(has_only) && al_is_null(al_get(onlymap, cname)))) {
    return t1_map;
  } else {
    return al_put(t1_map, cname, al_cat(pfx, cname));
  }
}

/// Update the fold context in source order upon encountering an `(import ...)` form.
[[nodiscard]] AlVal xaf_apply_import_to_fctx(auto nd, auto fctx, auto mmods, auto mod_exports, auto aconf) {
  if (al_is_null(fctx) || (!(al_eq(al_at_c<0>(nd), al_sym("list"))))) {
    return fctx;
  } else {
    const auto xs = al_at_c<1>(nd);
    if (al_is_null(xs) ||
      al_is_null(al_tail(xs)) ||
      (!(al_equal(xaf_sym_low(xaf_item_node(al_head(xs))), "import")))) {
      return fctx;
    } else {
      const auto t1_map = al_at_c<0>(fctx);
      const auto t2_list = al_at_c<1>(fctx);
      const auto topdefs = al_at_c<2>(fctx);
      const auto mcnts = al_at_c<3>(fctx);
      const auto mod_locals = al_at_c<4>(fctx);
      const auto imp_syms = al_at_c<5>(fctx);
      const auto imp_aliases = al_at_c<6>(fctx);
      const auto has_opaque = al_at_c<7>(fctx);
      const auto file_topdefs = al_at_c<8>(fctx);
      const auto modn = xaf_sym_low(xaf_item_node(al_head(al_tail(xs))));
      if (al_is_null(modn)) {
        return std::vector<AlVal>{
          t1_map,
          t2_list,
          topdefs,
          mcnts,
          mod_locals,
          imp_syms,
          imp_aliases,
          true,
          file_topdefs,
        };
      } else {
        const auto [ok, alias, onlymap, onlykeys, has_only] = xaf_parse_macros_imp_opts(al_tail(al_tail(xs)), nullptr, nullptr, nullptr, nullptr);
        if (al_is_null(ok)) {
          const auto al0 = xaf_find_imp_alias(al_tail(al_tail(xs)));
          const auto aliases2 = al_if(al_is_null(al0), [&]() { return imp_aliases; }, [&]() { return al_put(imp_aliases, al0, true); });
          return std::vector<AlVal>{
            t1_map,
            t2_list,
            topdefs,
            mcnts,
            mod_locals,
            imp_syms,
            aliases2,
            true,
            file_topdefs,
          };
        } else {
          const auto aliases2 = al_if(al_is_null(alias), [&]() { return imp_aliases; }, [&]() { return al_put(imp_aliases, alias, true); });
          const auto is_local_mod = al_has(mod_exports, modn);
          const auto is_std_macros = (al_equal(modn, "macros") && (!(al_has(mmods, "macros"))) && (!al_truthy(is_local_mod)));
          const auto t1_new = [&]() -> AlVal {
            if (al_truthy(is_std_macros) &&
              (al_is_null(alias) || al_equal(al_get(aconf, alias), "macros"))) {
              const auto pfx = al_if(al_is_null(alias), [&]() { return ""; }, [&]() { return al_cat(alias, "/"); });
              const auto m1 = xaf_t1_put_if_allowed(t1_map, "when", pfx, onlymap, has_only, imp_syms, alias);
              const auto m2 = xaf_t1_put_if_allowed(m1, "unless", pfx, onlymap, has_only, imp_syms, alias);
              const auto m3 = xaf_t1_put_if_allowed(m2, "when-let", pfx, onlymap, has_only, imp_syms, alias);
              const auto m4 = xaf_t1_put_if_allowed(m3, "if-let", pfx, onlymap, has_only, imp_syms, alias);
              return m4;
            } else {
              return t1_map;
            }
          }();
          if (!al_is_null(alias)) {
            return std::vector<AlVal>{
              t1_new,
              t2_list,
              topdefs,
              mcnts,
              mod_locals,
              imp_syms,
              aliases2,
              has_opaque,
              file_topdefs,
            };
          } else if (al_truthy(has_only)) {
            return std::vector<AlVal>{
              t1_new,
              t2_list,
              topdefs,
              mcnts,
              mod_locals,
              xaf_put_str_list(onlykeys, imp_syms),
              aliases2,
              has_opaque,
              file_topdefs,
            };
          } else if (al_truthy(is_local_mod)) {
            return std::vector<AlVal>{
              t1_new,
              t2_list,
              topdefs,
              mcnts,
              mod_locals,
              xaf_put_str_list(al_narrow<XafStrlist>(al_get(mod_exports, modn)), imp_syms),
              aliases2,
              has_opaque,
              file_topdefs,
            };
          } else if (al_truthy(is_std_macros)) {
            return std::vector<AlVal>{
              t1_new,
              t2_list,
              topdefs,
              mcnts,
              mod_locals,
              xaf_put_str_list(xaf_macros_exports_list(), imp_syms),
              aliases2,
              has_opaque,
              file_topdefs,
            };
          } else {
            return std::vector<AlVal>{
              t1_new,
              t2_list,
              topdefs,
              mcnts,
              mod_locals,
              imp_syms,
              aliases2,
              true,
              file_topdefs,
            };
          }
        }
      }
    }
  }
}

/// Check whether a head symbol matches any currently active Tier 1 macro name (bare or aliased).
[[nodiscard]] bool xaf_t1_uses_name_p(XafStrmap t1_map, std::string nm) {
  return (al_equal(al_get(t1_map, "when"), nm) ||
    al_equal(al_get(t1_map, "unless"), nm) ||
    al_equal(al_get(t1_map, "when-let"), nm) ||
    al_equal(al_get(t1_map, "if-let"), nm));
}

/// Test whether a list head is an active Tier 1 macro in the current lexical scope.
[[nodiscard]] AlVal xaf_is_t1_active_head_p(auto hn, auto bound) {
  const auto fctx = al_get(bound, "__xaf_fold_ctx__");
  if (al_is_null(fctx) || al_is_null(hn)) {
    return nullptr;
  } else {
    return xaf_t1_uses_name_p(al_at_c<0>(fctx), al_narrow<std::string>(hn));
  }
}

/// Resolve the emitted name for a Tier 1 macro if imported and unshadowed in the current scope.
[[nodiscard]] AlVal xaf_t1_target(auto cname, auto bound, auto fctx) {
  const auto target = al_get(al_at_c<0>(fctx), cname);
  if (al_is_null(target)) {
    return nullptr;
  } else if (al_truthy(xaf_core_unshadowed_p(target, bound, fctx))) {
    return target;
  } else {
    return nullptr;
  }
}

/// Tier 2 harvesting: validate pure quasiquote template macros
/// Check string membership in a list (used for gensym scope tracking).
[[nodiscard]] bool xaf_list_mem_str(XafStrlist xs, std::string s) {
  return al_truthy(xaf_any_p(
    xs,
    [=](auto x) -> AlVal {
      return al_equal(x, s);
    }
  ));
}

/// Reject special forms, contracts, and proof directives as Tier 2 foldable macro names.
[[nodiscard]] AlVal xaf_t2_reserved_name_p(auto nm) {
  return al_or(
    xaf_thread_bad_head_p(nm),
    [&]() -> AlVal {
      return (al_equal(nm, "requires") ||
        al_equal(nm, "ensures") ||
        al_equal(nm, "decreases") ||
        al_equal(nm, "invariant") ||
        al_equal(nm, "law") ||
        al_equal(nm, "bidi-law") ||
        al_equal(nm, "verify-theorem") ||
        al_equal(nm, "nil") ||
        al_equal(nm, "t"));
    }
  );
}

/// Validate a Tier 2 macro's parameter list (unique plain binders, no `&rest` or `#` suffix).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_t2_parse_params(auto pitems, auto seen, auto acc) {
  if (al_is_null(pitems)) {
    if (al_is_null(acc)) {
      return std::make_tuple(nullptr, nullptr, nullptr);
    } else {
      return std::make_tuple(true, al_reverse(acc), seen);
    }
  } else {
    const auto pnd = xaf_item_node(al_head(pitems));
    if (!al_truthy(xaf_is_sym_node(pnd))) {
      return std::make_tuple(nullptr, nullptr, nullptr);
    } else {
      const auto low = al_at_c<2>(pnd);
      if ((!al_truthy(xaf_valid_macro_binder_p(low))) ||
        al_truthy(xaf_has_trailing_hash_p(low)) ||
        al_has(seen, low)) {
        return std::make_tuple(nullptr, nullptr, nullptr);
      } else {
        return xaf_t2_parse_params(al_tail(pitems), al_put(seen, low, true), al_cons(low, acc));
      }
    }
  }
}

/// Check that all items inside a quoted list literal in a template contain no unquotes or `#` symbols.
[[nodiscard]] bool xaf_t2_quote_literal_ok_items(std::vector<std::vector<AlVal>> items) {
  return al_truthy(xaf_all_p(
    items,
    [=](auto it) -> AlVal {
      return xaf_t2_quote_literal_ok_p(xaf_item_node(it));
    }
  ));
}

/// Verify a quoted datum inside a Tier 2 template is a pure constant without unquotes or gensym suffixes.
[[nodiscard]] AlVal xaf_t2_quote_literal_ok_p(auto nd) {
  const auto k = al_at_c<0>(nd);
  if (al_eq(k, al_sym("atom"))) {
    return (!al_truthy(xaf_has_trailing_hash_node_p(nd)));
  } else if (al_eq(k, al_sym("quote"))) {
    return al_and(
      al_equal(al_at_c<1>(nd), "'"),
      [&]() -> AlVal {
        return xaf_t2_quote_literal_ok_p(xaf_item_node(al_at_c<2>(nd)));
      }
    );
  } else if (al_eq(k, al_sym("list"))) {
    return ((!al_truthy(xaf_is_unq_splice_p(nd))) &&
      (!al_truthy(xaf_is_any_qq_p(nd))) &&
      al_is_null(xaf_unq_inner(nd)) &&
      xaf_t2_quote_literal_ok_items(al_at_c<1>(nd)));
  } else {
    return nullptr;
  }
}

/// Validate `let`/`let*` bindings in a Tier 2 template, tracking in-scope auto-gensyms and module safety.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_t2_validate_let_bnds(auto bitems, auto pset, auto gs_scope, auto seq_p, auto used, auto seen_lhs, auto new_gs, auto fctx) {
  if (al_is_null(bitems)) {
    return std::make_tuple(true, used, al_if(al_truthy(seq_p), [&]() { return gs_scope; }, [&]() { return xaf_append(new_gs, gs_scope); }));
  } else {
    const auto bnd = xaf_item_node(al_head(bitems));
    if ((!(al_eq(al_at_c<0>(bnd), al_sym("list")))) ||
      (!(xaf_list_len(al_at_c<1>(bnd)) == int64_t{2}))) {
      return std::make_tuple(nullptr, nullptr, nullptr);
    } else {
      const auto lhs = xaf_item_node(al_head(al_at_c<1>(bnd)));
      const auto rhs = xaf_item_node(al_head(al_tail(al_at_c<1>(bnd))));
      const auto [ok1, u1] = xaf_t2_validate_tmpl(rhs, pset, gs_scope, used, fctx);
      if (al_is_null(ok1)) {
        return std::make_tuple(nullptr, nullptr, nullptr);
      } else if (al_truthy(xaf_is_gs_node_p(lhs))) {
        const auto gs = al_at_c<2>(lhs);
        if (xaf_list_mem_str(al_narrow<XafStrlist>(gs_scope), gs) ||
          xaf_list_mem_str(al_narrow<XafStrlist>(seen_lhs), gs)) {
          return std::make_tuple(nullptr, nullptr, nullptr);
        } else {
          return xaf_t2_validate_let_bnds(
            al_tail(bitems),
            pset,
            al_if(al_truthy(seq_p), [&]() { return al_cons(gs, gs_scope); }, [&]() { return gs_scope; }),
            seq_p,
            u1,
            al_cons(gs, seen_lhs),
            al_cons(gs, new_gs),
            fctx
          );
        }
      } else {
        const auto [ok2, u2] = xaf_t2_validate_binder_node(lhs, pset, gs_scope, u1, fctx);
        if (al_is_null(ok2)) {
          return std::make_tuple(nullptr, nullptr, nullptr);
        } else {
          return xaf_t2_validate_let_bnds(
            al_tail(bitems),
            pset,
            gs_scope,
            seq_p,
            u2,
            seen_lhs,
            new_gs,
            fctx
          );
        }
      }
    }
  }
}

/// Verify that a list of CST items inside a Tier-2 static type position is static and module-safe.
[[nodiscard]] AlVal xaf_t2_static_type_items_ok_p(auto items, auto fctx) {
  if (al_is_null(items)) {
    return true;
  } else if (al_truthy(xaf_t2_static_type_ok_p(xaf_item_node(al_head(items)), fctx))) {
    return xaf_t2_static_type_items_ok_p(al_tail(items), fctx);
  } else {
    return nullptr;
  }
}

/// Verify that a Tier-2 template static type CST node (lambda return type or typed binder annotation)
/// is purely static (allowing singleton `'sym` types, rejecting `,`, `,@`, `` ` ``, or `x#`) and module-safe.
[[nodiscard]] AlVal xaf_t2_static_type_ok_p(auto nd, auto fctx) {
  if (!al_is_null(xaf_unq_inner(nd))) {
    return nullptr;
  } else if (al_truthy(xaf_is_unq_splice_p(nd))) {
    return nullptr;
  } else if (al_truthy(xaf_is_any_qq_p(nd))) {
    return nullptr;
  } else if (al_truthy(xaf_has_trailing_hash_node_p(nd))) {
    return nullptr;
  } else if (al_eq(al_at_c<0>(nd), al_sym("quote"))) {
    return al_and(
      al_equal(al_at_c<1>(nd), "'"),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto inner = xaf_item_node(al_at_c<2>(nd));
          return al_and(
            xaf_is_sym_node(inner),
            [&]() -> AlVal {
              return (!al_truthy(xaf_has_trailing_hash_node_p(inner)));
            }
          );
        }();
      }
    );
  } else if (al_eq(al_at_c<0>(nd), al_sym("atom"))) {
    if (al_truthy(xaf_is_sym_node(nd))) {
      return (!(al_truthy(xaf_tmpl_sym_mod_unsafe_p(al_at_c<2>(nd), fctx))));
    } else {
      return true;
    }
  } else if (al_eq(al_at_c<0>(nd), al_sym("list"))) {
    if (al_equal(xaf_list_head_low(nd), "quote")) {
      const auto xs = al_at_c<1>(nd);
      return al_and(
        al_is_pair(al_tail(xs)),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_tail(al_tail(xs))),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto inner = xaf_item_node(al_head(al_tail(xs)));
                return al_and(
                  xaf_is_sym_node(inner),
                  [&]() -> AlVal {
                    return (!al_truthy(xaf_has_trailing_hash_node_p(inner)));
                  }
                );
              }();
            }
          );
        }
      );
    } else {
      return xaf_t2_static_type_items_ok_p(al_at_c<1>(nd), fctx);
    }
  } else if (al_eq(al_at_c<0>(nd), al_sym("vec"))) {
    return xaf_t2_static_type_items_ok_p(al_at_c<1>(nd), fctx);
  } else if (al_eq(al_at_c<0>(nd), al_sym("dot"))) {
    return al_and(
      xaf_t2_static_type_items_ok_p(al_at_c<1>(nd), fctx),
      [&]() -> AlVal {
        return xaf_t2_static_type_ok_p(xaf_item_node(al_at_c<2>(nd)), fctx);
      }
    );
  } else {
    return nullptr;
  }
}

/// Validate a non-gensym, non-&rest Tier-2 binder (unquoted param, plain sym, or typed `(var Type)` with static type).
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t2_validate_binder_node(auto nd, auto pset, auto gs_scope, auto used, auto fctx) {
  if (!al_is_null(xaf_unq_inner(nd))) {
    return xaf_t2_validate_tmpl(nd, pset, gs_scope, used, fctx);
  } else if (al_truthy(xaf_is_sym_node(nd))) {
    const auto bnm = al_at_c<2>(nd);
    if (al_truthy(xaf_valid_macro_binder_p(bnm)) &&
      (!al_truthy(xaf_has_trailing_hash_p(bnm))) &&
      (!(al_truthy(xaf_binder_mod_unsafe_p(bnm, fctx)))) &&
      (!(al_truthy(xaf_tmpl_sym_mod_unsafe_p(bnm, fctx))))) {
      return std::make_tuple(true, used);
    } else {
      return std::make_tuple(nullptr, nullptr);
    }
  } else if (al_eq(al_at_c<0>(nd), al_sym("list")) &&
    al_is_pair(al_at_c<1>(nd)) &&
    al_is_pair(al_tail(al_at_c<1>(nd)))) {
    const auto v0 = xaf_item_node(al_head(al_at_c<1>(nd)));
    if (!al_truthy(xaf_is_sym_node(v0))) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      const auto bnm = al_at_c<2>(v0);
      if (al_truthy(xaf_valid_macro_binder_p(bnm)) &&
        (!al_truthy(xaf_has_trailing_hash_p(bnm))) &&
        (!(al_truthy(xaf_binder_mod_unsafe_p(bnm, fctx)))) &&
        (!(al_truthy(xaf_tmpl_sym_mod_unsafe_p(bnm, fctx)))) &&
        al_truthy(xaf_t2_static_type_items_ok_p(al_tail(al_at_c<1>(nd)), fctx))) {
        return std::make_tuple(true, used);
      } else {
        return std::make_tuple(nullptr, nullptr);
      }
    }
  } else {
    return std::make_tuple(nullptr, nullptr);
  }
}

/// Validate `lambda`/`bind` parameter lists in a Tier 2 template for unique gensyms, static typed binders, and trailing `&rest`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_t2_validate_sym_binders(auto vitems, auto pset, auto gs_scope, auto used, auto seen_lhs, auto new_gs, auto fctx, auto allow_rest) {
  if (al_is_null(vitems)) {
    return std::make_tuple(true, used, xaf_append(new_gs, gs_scope));
  } else {
    const auto vnd = xaf_item_node(al_head(vitems));
    if (al_truthy(xaf_is_sym_node(vnd)) && al_equal(al_at_c<2>(vnd), "&rest")) {
      if (al_truthy(allow_rest) &&
        al_is_pair(al_tail(vitems)) &&
        al_is_null(al_tail(al_tail(vitems)))) {
        return xaf_t2_validate_sym_binders(
          al_tail(vitems),
          pset,
          gs_scope,
          used,
          seen_lhs,
          new_gs,
          fctx,
          nullptr
        );
      } else {
        return std::make_tuple(nullptr, nullptr, nullptr);
      }
    } else if (al_truthy(xaf_is_gs_node_p(vnd))) {
      const auto gs = al_at_c<2>(vnd);
      if (xaf_list_mem_str(al_narrow<XafStrlist>(gs_scope), gs) ||
        xaf_list_mem_str(al_narrow<XafStrlist>(seen_lhs), gs)) {
        return std::make_tuple(nullptr, nullptr, nullptr);
      } else {
        return xaf_t2_validate_sym_binders(
          al_tail(vitems),
          pset,
          gs_scope,
          used,
          al_cons(gs, seen_lhs),
          al_cons(gs, new_gs),
          fctx,
          allow_rest
        );
      }
    } else {
      const auto [ok1, u1] = xaf_t2_validate_binder_node(vnd, pset, gs_scope, used, fctx);
      if (al_is_null(ok1)) {
        return std::make_tuple(nullptr, nullptr, nullptr);
      } else {
        return xaf_t2_validate_sym_binders(
          al_tail(vitems),
          pset,
          gs_scope,
          u1,
          seen_lhs,
          new_gs,
          fctx,
          allow_rest
        );
      }
    }
  }
}

/// Validate `case` clauses in a Tier 2 template, allowing constant tags or unquoted parameter tags.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t2_validate_case_cls(auto cls, auto pset, auto gs_scope, auto used, auto fctx) {
  if (al_is_null(cls)) {
    return std::make_tuple(true, used);
  } else {
    const auto cnd = xaf_item_node(al_head(cls));
    if ((!(al_eq(al_at_c<0>(cnd), al_sym("list")))) || al_is_null(al_at_c<1>(cnd))) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      const auto tag = xaf_item_node(al_head(al_at_c<1>(cnd)));
      const auto body = al_tail(al_at_c<1>(cnd));
      if (!al_is_null(xaf_unq_inner(tag))) {
        const auto [okt, ut] = xaf_t2_validate_tmpl(tag, pset, gs_scope, used, fctx);
        if (al_is_null(okt)) {
          return std::make_tuple(nullptr, nullptr);
        } else {
          const auto [okb, ub] = xaf_t2_validate_items(body, pset, gs_scope, ut, fctx);
          if (al_is_null(okb)) {
            return std::make_tuple(nullptr, nullptr);
          } else {
            return xaf_t2_validate_case_cls(al_tail(cls), pset, gs_scope, ub, fctx);
          }
        }
      } else if (!al_truthy(xaf_t2_quote_literal_ok_p(tag))) {
        return std::make_tuple(nullptr, nullptr);
      } else {
        const auto [okb, ub] = xaf_t2_validate_items(body, pset, gs_scope, used, fctx);
        if (al_is_null(okb)) {
          return std::make_tuple(nullptr, nullptr);
        } else {
          return xaf_t2_validate_case_cls(al_tail(cls), pset, gs_scope, ub, fctx);
        }
      }
    }
  }
}

/// Validate `match`/`recv-match` clauses in a Tier 2 template, checking pattern binder safety.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t2_validate_match_cls(auto cls, auto pset, auto gs_scope, auto used, auto fctx, auto is_recv) {
  if (al_is_null(cls)) {
    return std::make_tuple(true, used);
  } else {
    const auto cnd = xaf_item_node(al_head(cls));
    if ((!(al_eq(al_at_c<0>(cnd), al_sym("list")))) ||
      al_is_null(al_at_c<1>(cnd)) ||
      al_is_null(al_tail(al_at_c<1>(cnd)))) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      const auto pat = xaf_item_node(al_head(al_at_c<1>(cnd)));
      const auto rest = al_tail(al_at_c<1>(cnd));
      const auto is_after = al_and(
        is_recv,
        [&]() -> AlVal {
          return (al_eq(al_at_c<0>(pat), al_sym("list")) &&
            al_is_pair(al_at_c<1>(pat)) &&
            al_equal(xaf_sym_low(xaf_item_node(al_head(al_at_c<1>(pat)))), ":after"));
        }
      );
      if ((!al_truthy(is_after)) && (!(al_truthy(xaf_pat_binders_mod_ok_p(pat, fctx))))) {
        return std::make_tuple(nullptr, nullptr);
      } else {
        const auto [okp, up] = xaf_t2_validate_tmpl(pat, pset, gs_scope, used, fctx);
        if (al_is_null(okp)) {
          return std::make_tuple(nullptr, nullptr);
        } else {
          const auto [okb, ub] = xaf_t2_validate_items(rest, pset, gs_scope, up, fctx);
          if (al_is_null(okb)) {
            return std::make_tuple(nullptr, nullptr);
          } else {
            return xaf_t2_validate_match_cls(al_tail(cls), pset, gs_scope, ub, fctx, is_recv);
          }
        }
      }
    }
  }
}

/// Validate every item in a Tier 2 template list and accumulate which macro parameters are referenced.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t2_validate_items(auto items, auto pset, auto gs_scope, auto used, auto fctx) {
  if (al_is_null(items)) {
    return std::make_tuple(true, used);
  } else {
    const auto [ok1, u1] = xaf_t2_validate_tmpl(xaf_item_node(al_head(items)), pset, gs_scope, used, fctx);
    if (al_is_null(ok1)) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      return xaf_t2_validate_items(al_tail(items), pset, gs_scope, u1, fctx);
    }
  }
}

/// Certify that a quasiquoted `defmacro` body is a pure, hygienic Tier 2 template safe for anti-unification.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_t2_validate_tmpl(auto nd, auto pset, auto gs_scope, auto used, auto fctx) {
  if (al_truthy(xaf_is_unq_splice_p(nd)) || al_truthy(xaf_is_any_qq_p(nd))) {
    return std::make_tuple(nullptr, nullptr);
  } else if (!al_is_null(xaf_unq_inner(nd))) {
    const auto u = xaf_unq_inner(nd);
    if (al_truthy(xaf_is_sym_node(u)) && al_has(pset, al_at_c<2>(u))) {
      return std::make_tuple(true, al_put(used, al_at_c<2>(u), true));
    } else {
      return std::make_tuple(nullptr, nullptr);
    }
  } else {
    const auto k = al_at_c<0>(nd);
    if (al_eq(k, al_sym("atom"))) {
      if (al_truthy(xaf_is_gs_node_p(nd))) {
        if (xaf_list_mem_str(al_narrow<XafStrlist>(gs_scope), al_at_c<2>(nd))) {
          return std::make_tuple(true, used);
        } else {
          return std::make_tuple(nullptr, nullptr);
        }
      } else if (al_truthy(xaf_has_trailing_hash_node_p(nd))) {
        return std::make_tuple(nullptr, nullptr);
      } else if (al_truthy(xaf_is_sym_node(nd)) &&
        al_truthy(xaf_tmpl_sym_mod_unsafe_p(al_at_c<2>(nd), fctx))) {
        return std::make_tuple(nullptr, nullptr);
      } else {
        return std::make_tuple(true, used);
      }
    } else if (al_eq(k, al_sym("quote"))) {
      if (al_equal(al_at_c<1>(nd), "'") &&
        al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_at_c<2>(nd))))) {
        return std::make_tuple(true, used);
      } else {
        return std::make_tuple(nullptr, nullptr);
      }
    } else if (al_eq(k, al_sym("list"))) {
      const auto items = al_at_c<1>(nd);
      if (al_is_null(items)) {
        return std::make_tuple(true, used);
      } else {
        const auto hd = xaf_item_node(al_head(items));
        const auto hn = xaf_sym_low(hd);
        if (al_equal(hn, "quote")) {
          if ((xaf_list_len(items) == int64_t{2}) &&
            al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_head(al_tail(items)))))) {
            return std::make_tuple(true, used);
          } else {
            return std::make_tuple(nullptr, nullptr);
          }
        } else if ((al_equal(hn, "let") ||
            al_equal(hn, "let*") ||
            (al_equal(hn, "par-let") &&
              (xaf_list_len(items) >= int64_t{3}) &&
              al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list")) &&
              al_truthy(xaf_all_bnds_valid_p(al_at_c<1>(xaf_item_node(al_head(al_tail(items)))))))) &&
          (xaf_list_len(items) >= int64_t{3}) &&
          al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
          const auto [okb, ub, gs2] = xaf_t2_validate_let_bnds(
            al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
            pset,
            gs_scope,
            al_equal(hn, "let*"),
            used,
            nullptr,
            nullptr,
            fctx
          );
          if (al_is_null(okb)) {
            return std::make_tuple(nullptr, nullptr);
          } else {
            return xaf_t2_validate_items(al_tail(al_tail(items)), pset, gs2, ub, fctx);
          }
        } else if (al_equal(hn, "lambda") &&
          (xaf_list_len(items) >= int64_t{3}) &&
          al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
          const auto [okp, up, gs2] = xaf_t2_validate_sym_binders(
            al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
            pset,
            gs_scope,
            used,
            nullptr,
            nullptr,
            fctx,
            true
          );
          if (al_is_null(okp)) {
            return std::make_tuple(nullptr, nullptr);
          } else {
            const auto [lhdr, lbody] = xaf_skip_lambda_header(al_tail(al_tail(items)));
            if (!(al_truthy(xaf_t2_static_type_items_ok_p(lhdr, fctx)))) {
              return std::make_tuple(nullptr, nullptr);
            } else {
              return xaf_t2_validate_items(lbody, pset, gs2, up, fctx);
            }
          }
        } else if ((al_equal(hn, "mv-let") || al_equal(hn, "bind")) &&
          (xaf_list_len(items) >= int64_t{4}) &&
          al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
          const auto [okpr, upr] = xaf_t2_validate_tmpl(
            xaf_item_node(al_nth(int64_t{2}, items)),
            pset,
            gs_scope,
            used,
            fctx
          );
          if (al_is_null(okpr)) {
            return std::make_tuple(nullptr, nullptr);
          } else {
            const auto [okv, uv, gs2] = xaf_t2_validate_sym_binders(
              al_at_c<1>(xaf_item_node(al_head(al_tail(items)))),
              pset,
              gs_scope,
              upr,
              nullptr,
              nullptr,
              fctx,
              nullptr
            );
            if (al_is_null(okv)) {
              return std::make_tuple(nullptr, nullptr);
            } else {
              return xaf_t2_validate_items(al_tail(al_tail(al_tail(items))), pset, gs2, uv, fctx);
            }
          }
        } else if (al_equal(hn, "case") && (xaf_list_len(items) >= int64_t{2})) {
          const auto [okk, uk] = xaf_t2_validate_tmpl(xaf_item_node(al_head(al_tail(items))), pset, gs_scope, used, fctx);
          if (al_is_null(okk)) {
            return std::make_tuple(nullptr, nullptr);
          } else {
            return xaf_t2_validate_case_cls(al_tail(al_tail(items)), pset, gs_scope, uk, fctx);
          }
        } else if (al_equal(hn, "match") && (xaf_list_len(items) >= int64_t{2})) {
          const auto [oks, us] = xaf_t2_validate_tmpl(xaf_item_node(al_head(al_tail(items))), pset, gs_scope, used, fctx);
          if (al_is_null(oks)) {
            return std::make_tuple(nullptr, nullptr);
          } else {
            return xaf_t2_validate_match_cls(al_tail(al_tail(items)), pset, gs_scope, us, fctx, nullptr);
          }
        } else if (al_equal(hn, "recv-match")) {
          return xaf_t2_validate_match_cls(al_tail(items), pset, gs_scope, used, fctx, true);
        } else {
          return xaf_t2_validate_items(items, pset, gs_scope, used, fctx);
        }
      }
    } else {
      return std::make_tuple(nullptr, nullptr);
    }
  }
}

/// Ensure every declared Tier 2 macro parameter appears at least once in its template.
[[nodiscard]] AlVal xaf_t2_all_params_used_p(auto params, auto used) {
  if (al_is_null(params)) {
    return true;
  } else if (al_has(used, al_head(params))) {
    return xaf_t2_all_params_used_p(al_tail(params), used);
  } else {
    return nullptr;
  }
}

/// Recognize a bare type-variable symbol valid in a parameterized `impl` constraint list
/// (plain non-builtin, non-keyword, non-`!`, unqualified identifier).
// local
[[nodiscard]] bool xaf_impl_tyvar_sym_p(std::vector<AlVal> nd) {
  return (al_truthy(xaf_is_sym_node(nd)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_at_c<2>(nd);
      return ((al_len(s) > int64_t{0}) &&
        (!(al_at_c<0>(s) == int64_t{58})) &&
        (!(al_at_c<0>(s) == int64_t{33})) &&
        (al_bytes_find_byte(s, int64_t{0}, int64_t{47}) < int64_t{0}) &&
        (!al_truthy(xaf_is_builtin_type_name_p(s))));
    }()));
}

/// Recognize a trait name symbol inside a `(tyvar Trait ...)` constraint clause.
// local
[[nodiscard]] bool xaf_impl_trait_sym_p(std::vector<AlVal> nd) {
  return (al_truthy(xaf_is_sym_node(nd)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_at_c<2>(nd);
      return ((al_len(s) > int64_t{0}) &&
        (!(al_at_c<0>(s) == int64_t{58})) &&
        (!(al_at_c<0>(s) == int64_t{33})));
    }()));
}

/// Check whether one element of an `impl` constraint list is `(tyvar Trait ...)`, a bare tyvar, or an `!e` effect var.
// local
[[nodiscard]] bool xaf_impl_cons_elem_p(std::vector<AlVal> it) {
  const auto nd = xaf_item_node(it);
  if (al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))) {
    const auto xs = al_at_c<1>(nd);
    return (xaf_impl_tyvar_sym_p(xaf_item_node(al_head(xs))) &&
      al_truthy(xaf_all_p(
        al_tail(xs),
        [=](auto t_it) -> AlVal {
          return xaf_impl_trait_sym_p(xaf_item_node(t_it));
        }
      )));
  } else if (xaf_impl_tyvar_sym_p(nd)) {
    return true;
  } else if (al_truthy(xaf_is_sym_node(nd))) {
    const auto s = al_at_c<2>(nd);
    return ((al_len(s) > int64_t{1}) &&
      (al_at_c<0>(s) == int64_t{33}) &&
      (!al_truthy(xaf_cap_sym_p(s))));
  } else {
    return false;
  }
}

/// Recognize the leading constraint list `((a Ord) ...)` (or single bare tyvar `(a)`) of a parameterized `impl`,
/// distinguishing it from concrete `(Trait Type ...)` headers even when the first body form is a macro call.
// local
[[nodiscard]] bool xaf_impl_cons_shape_p(std::vector<AlVal> nd) {
  return (al_eq(al_at_c<0>(nd), al_sym("list")) &&
    al_is_pair(al_at_c<1>(nd)) &&
    al_truthy([&]() -> AlVal {
      const auto xs = al_at_c<1>(nd);
      const auto x0 = xaf_item_node(al_head(xs));
      return al_and(
        (al_eq(al_at_c<0>(x0), al_sym("list")) || al_is_null(al_tail(xs))),
        [&]() -> AlVal {
          return xaf_all_p(
            xs,
            [=](auto it) -> AlVal {
              return xaf_impl_cons_elem_p(al_narrow<std::vector<AlVal>>(it));
            }
          );
        }
      );
    }()));
}

/// Split the arguments after `trait` or `impl` into `(values hdr-items member-items)`, keeping
/// `:super <arg>` on `trait` and a leading `<constraints> <trait-app>` pair on parameterized `impl` as header.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_split_trait_impl_hdr(std::string hn, std::vector<std::vector<AlVal>> args) {
  if (al_list_empty(args)) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto a0 = al_head(args);
    const auto rest = al_tail(args);
    if (al_equal(hn, "trait") &&
      al_is_pair(rest) &&
      al_equal(xaf_sym_low(xaf_item_node(al_head(rest))), ":super") &&
      al_is_pair(al_tail(rest))) {
      return std::make_tuple(al_list(a0, al_head(rest), al_head(al_tail(rest))), al_tail(al_tail(rest)));
    } else if (al_equal(hn, "impl") &&
      al_is_pair(rest) &&
      al_truthy(xaf_t15_pimpl_hdr_p(xaf_item_node(a0), xaf_item_node(al_head(rest))))) {
      return std::make_tuple(al_list(a0, al_head(rest)), al_tail(rest));
    } else {
      return std::make_tuple(al_list(a0), rest);
    }
  }
}

/// Name bound by one `trait` or `impl` member: the head of a bodyless method declaration, an associated
/// type `(:type Name ...)`, or the defined name of a `def`/`def-`/`defun`/`defun-local` member.
// local
[[nodiscard]] AlVal xaf_trait_impl_member_name(auto nd) {
  if (!(al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd)))) {
    return nullptr;
  } else {
    const auto xs = al_at_c<1>(nd);
    const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
    if (al_is_null(hn)) {
      return nullptr;
    } else if (al_equal(hn, ":type")) {
      return xaf_t15_assoc_member_name(nd);
    } else if (al_truthy(xaf_defun_head_p(hn))) {
      if (al_is_pair(al_tail(xs))) {
        return xaf_type_hdr_name(xaf_item_node(al_head(al_tail(xs))));
      } else {
        return nullptr;
      }
    } else {
      return hn;
    }
  }
}

/// Collect the member names declared by every `trait` and defined by every `impl` in top-level and direct
/// `(module ...)` bodies (capped at one module level) so folding never emits a call those methods would capture.
// local
[[nodiscard]] AlVal xaf_collect_trait_impl_defs_in(auto items, auto acc, bool in_mod) {
  if (al_is_null(items)) {
    return acc;
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (!(al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd)))) {
      return xaf_collect_trait_impl_defs_in(al_tail(items), acc, in_mod);
    } else {
      const auto xs = al_at_c<1>(nd);
      const auto hn = xaf_sym_low(xaf_item_node(al_head(xs)));
      if ((!in_mod) && al_equal(hn, "module") && al_is_pair(al_tail(xs))) {
        return xaf_collect_trait_impl_defs_in(
          al_tail(items),
          xaf_collect_trait_impl_defs_in(al_tail(al_tail(xs)), acc, true),
          false
        );
      } else if (al_truthy(xaf_trait_impl_head_p(hn)) && al_is_pair(al_tail(xs))) {
        const auto [_hdr, members] = xaf_split_trait_impl_hdr(hn, al_tail(xs));
        return xaf_collect_trait_impl_defs_in(
          al_tail(items),
          xaf_collect_member_names(members, acc),
          in_mod
        );
      } else {
        return xaf_collect_trait_impl_defs_in(al_tail(items), acc, in_mod);
      }
    }
  }
}

/// Entry point collecting trait/impl member names for fold-shadowing checks.
// local
[[nodiscard]] AlVal xaf_collect_trait_impl_defs(auto items, auto acc) {
  return xaf_collect_trait_impl_defs_in(items, acc, false);
}

/// Fold one trait/impl body into the shadow set, skipping members that declare no name.
// local
[[nodiscard]] AlVal xaf_collect_member_names(auto members, auto acc) {
  if (al_is_null(members)) {
    return acc;
  } else {
    const auto nm = xaf_trait_impl_member_name(xaf_item_node(al_head(members)));
    return xaf_collect_member_names(
      al_tail(members),
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_put(acc, nm, true); })
    );
  }
}

/// Recognize the `trait` and `impl` declaration heads, whose headers and method declarations
/// are never expression sites for rewriting, folding, or discovery.
// local
[[nodiscard]] AlVal xaf_trait_impl_head_p(auto name) {
  return (al_equal(name, "trait") || al_equal(name, "impl"));
}

/// Reject top-level definition forms, quotes, and unquoted heads as Tier 2 template roots.
[[nodiscard]] AlVal xaf_t2_bad_tmpl_head_p(auto hd) {
  return al_or(
    (!al_is_null(xaf_unq_inner(hd))),
    [&]() -> AlVal {
      return al_or(
        xaf_is_unq_splice_p(hd),
        [&]() -> AlVal {
          return al_or(
            xaf_is_any_qq_p(hd),
            [&]() -> AlVal {
              return al_or(
                xaf_has_trailing_hash_node_p(hd),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto hn = xaf_sym_low(hd);
                    return al_or(
                      al_equal(hn, "def"),
                      [&]() -> AlVal {
                        return al_or(
                          al_equal(hn, "defun"),
                          [&]() -> AlVal {
                            return al_or(
                              al_equal(hn, "def-"),
                              [&]() -> AlVal {
                                return al_or(
                                  al_equal(hn, "defun-local"),
                                  [&]() -> AlVal {
                                    return al_or(
                                      al_equal(hn, "defmacro"),
                                      [&]() -> AlVal {
                                        return al_or(
                                          al_equal(hn, "defvar"),
                                          [&]() -> AlVal {
                                            return al_or(
                                              al_equal(hn, "struct"),
                                              [&]() -> AlVal {
                                                return al_or(
                                                  al_equal(hn, "defstruct"),
                                                  [&]() -> AlVal {
                                                    return al_or(
                                                      al_equal(hn, "data"),
                                                      [&]() -> AlVal {
                                                        return al_or(
                                                          al_equal(hn, "module"),
                                                          [&]() -> AlVal {
                                                            return al_or(
                                                              al_equal(hn, "import"),
                                                              [&]() -> AlVal {
                                                                return al_or(
                                                                  al_equal(hn, "export"),
                                                                  [&]() -> AlVal {
                                                                    return al_or(
                                                                      al_equal(hn, "extern-c"),
                                                                      [&]() -> AlVal {
                                                                        return al_or(
                                                                          al_equal(hn, "export-c"),
                                                                          [&]() -> AlVal {
                                                                            return al_or(
                                                                              xaf_trait_impl_head_p(hn),
                                                                              [&]() -> AlVal {
                                                                                return (al_equal(hn, "pack-dyn") ||
                                                                                  al_equal(hn, "quote") ||
                                                                                  al_equal(hn, "quasiquote") ||
                                                                                  al_equal(hn, "unquote") ||
                                                                                  al_equal(hn, "unquote-splicing"));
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
                                  }
                                );
                              }
                            );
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

/// Harvest unique, unshadowed pure quasiquote `defmacro` definitions in a scope as Tier 2 fold specs.
[[nodiscard]] AlVal xaf_collect_t2_macros(auto items, auto topdefs, auto mcnts, auto fctx0, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto nd = xaf_item_node(al_head(items));
    if (al_eq(al_at_c<0>(nd), al_sym("list")) &&
      (xaf_list_len(al_at_c<1>(nd)) == int64_t{4}) &&
      al_equal(xaf_list_head_low(nd), "defmacro")) {
      const auto xs = al_at_c<1>(nd);
      const auto mnd = xaf_item_node(al_head(al_tail(xs)));
      const auto pnd = xaf_item_node(al_nth(int64_t{2}, xs));
      const auto bnd = xaf_item_node(al_nth(int64_t{3}, xs));
      const auto mlow = xaf_sym_low(mnd);
      if ((!al_is_null(mlow)) &&
        al_truthy(xaf_valid_macro_binder_p(mlow)) &&
        (!al_truthy(xaf_t2_reserved_name_p(mlow))) &&
        (al_get(mcnts, mlow) == int64_t{1}) &&
        al_is_null(al_get(topdefs, mlow)) &&
        al_eq(al_at_c<0>(pnd), al_sym("list"))) {
        const auto [okp, params, pset] = xaf_t2_parse_params(al_at_c<1>(pnd), AlMap{}, nullptr);
        const auto tmpl = al_if(al_truthy(okp), [&]() { return xaf_qq_inner(bnd); }, [&]() { return nullptr; });
        if (al_truthy(okp) &&
          (!al_is_null(tmpl)) &&
          al_eq(al_at_c<0>(tmpl), al_sym("list")) &&
          al_is_pair(al_at_c<1>(tmpl)) &&
          (!al_truthy(xaf_t2_bad_tmpl_head_p(xaf_item_node(al_head(al_at_c<1>(tmpl))))))) {
          const auto [okt, used] = xaf_t2_validate_tmpl(tmpl, pset, nullptr, AlMap{}, fctx0);
          if (al_truthy(okt) && al_truthy(xaf_t2_all_params_used_p(params, used))) {
            return xaf_collect_t2_macros(
              al_tail(items),
              topdefs,
              mcnts,
              fctx0,
              al_cons(std::vector<AlVal>{
                al_at_c<1>(mnd),
                mlow,
                params,
                tmpl,
                xaf_disc_tmpl_free_syms(tmpl, AlMap{}, nullptr),
              }, acc)
            );
          } else {
            return xaf_collect_t2_macros(al_tail(items), topdefs, mcnts, fctx0, acc);
          }
        } else {
          return xaf_collect_t2_macros(al_tail(items), topdefs, mcnts, fctx0, acc);
        }
      } else {
        return xaf_collect_t2_macros(al_tail(items), topdefs, mcnts, fctx0, acc);
      }
    } else {
      return xaf_collect_t2_macros(al_tail(items), topdefs, mcnts, fctx0, acc);
    }
  }
}

/// Initialize a scope's fold context with harvested definitions, module-local tables, and Tier 2 macro specs.
[[nodiscard]] AlVal xaf_build_fold_ctx_init(auto items, auto is_mod, auto file_topdefs) {
  const auto [topdefs, mcnts] = xaf_collect_scope_defs(items, AlMap{}, AlMap{});
  const auto mod_locals = al_if(al_truthy(is_mod), [&]() { return xaf_put_str_list(al_map_keys(mcnts), topdefs); }, [&]() { return nullptr; });
  const auto ftd = al_if(al_is_null(file_topdefs), [&]() { return topdefs; }, [&]() { return file_topdefs; });
  const auto fctx0 = std::vector<AlVal>{
    AlMap{},
    nullptr,
    topdefs,
    mcnts,
    mod_locals,
    AlMap{},
    AlMap{},
    nullptr,
    ftd,
  };
  const auto t2_list = xaf_collect_t2_macros(items, topdefs, mcnts, fctx0, nullptr);
  return std::vector<AlVal>{
    AlMap{},
    t2_list,
    topdefs,
    mcnts,
    mod_locals,
    AlMap{},
    AlMap{},
    nullptr,
    ftd,
  };
}

/// Tier 1 Folding: when, unless, when-let, if-let
/// Check whether a `(progn ...)` branch can be spliced into `when`/`unless`/`when-let` without losing comments.
[[nodiscard]] AlVal xaf_progn_unwrap_ok_p(auto nd, auto it, auto nb, auto fctx) {
  return al_and(
    al_eq(al_at_c<0>(nd), al_sym("list")),
    [&]() -> AlVal {
      return al_and(
        al_equal(xaf_list_head_low(nd), "progn"),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(al_at_c<1>(nd))),
            [&]() -> AlVal {
              return al_and(
                xaf_core_unshadowed_p("progn", nb, fctx),
                [&]() -> AlVal {
                  return ((!al_truthy(xaf_item_has_cmts_p(al_head(al_at_c<1>(nd))))) &&
                    al_is_null(xaf_strip_blank_triv(al_at_c<2>(nd), nullptr)) &&
                    (al_len(xaf_item_eol(it)) == int64_t{0}));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Tier 1 fold: rewrite `(if c body nil)` to `when` and `(if c nil body)` to `unless` with shrinkage/comment checks.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_try_fold_if_t1(auto nd, auto bound) {
  const auto fctx = al_get(bound, "__xaf_fold_ctx__");
  if (al_is_null(fctx) ||
    (!(al_eq(al_at_c<0>(nd), al_sym("list")))) ||
    (!(xaf_list_len(al_at_c<1>(nd)) == int64_t{4}))) {
    return std::make_tuple(nullptr, nd);
  } else {
    const auto items = al_at_c<1>(nd);
    const auto hd_it = al_head(items);
    const auto c_it = al_head(al_tail(items));
    const auto thn_it = al_nth(int64_t{2}, items);
    const auto els_it = al_nth(int64_t{3}, items);
    const auto thn_nd = xaf_item_node(thn_it);
    const auto els_nd = xaf_item_node(els_it);
    const auto thn_nil = al_equal(xaf_sym_low(thn_nd), "nil");
    const auto els_nil = al_equal(xaf_sym_low(els_nd), "nil");
    if ((!(al_equal(xaf_sym_low(xaf_item_node(hd_it)), "if"))) ||
      al_truthy(xaf_item_has_cmts_p(hd_it)) ||
      (!(al_truthy(xaf_core_unshadowed_p("if", bound, fctx)))) ||
      (!(al_truthy(xaf_core_unshadowed_p("nil", bound, fctx))))) {
      return std::make_tuple(nullptr, nd);
    } else if (al_truthy(els_nil) && (!al_truthy(thn_nil))) {
      const auto tgt = xaf_t1_target("when", bound, fctx);
      if (al_is_null(tgt) || al_truthy(xaf_item_has_cmts_p(els_it))) {
        return std::make_tuple(nullptr, nd);
      } else {
        const auto body_its = [&]() -> AlVal {
          if (al_truthy(xaf_progn_unwrap_ok_p(thn_nd, thn_it, bound, fctx))) {
            const auto pargs = al_tail(al_at_c<1>(thn_nd));
            const auto plead = xaf_strip_blank_triv(xaf_item_triv(thn_it), nullptr);
            if (al_is_null(plead)) {
              return pargs;
            } else {
              return al_cons(xaf_prepend_triv_to_item(plead, al_head(pargs)), al_tail(pargs));
            }
          } else {
            return al_list(thn_it);
          }
        }();
        const auto res = xaf_mk_list_node(al_cons(xaf_mk_sym_item(tgt), al_cons(c_it, body_its)), al_at_c<2>(nd));
        if ((xaf_ast_node_count(res) < xaf_ast_node_count(nd)) &&
          al_equal(xaf_cst_node_cmts(nd), xaf_cst_node_cmts(res))) {
          return std::make_tuple(true, res);
        } else {
          return std::make_tuple(nullptr, nd);
        }
      }
    } else if (al_truthy(thn_nil) && (!al_truthy(els_nil))) {
      const auto tgt = xaf_t1_target("unless", bound, fctx);
      if (al_is_null(tgt) || al_truthy(xaf_item_has_cmts_p(thn_it))) {
        return std::make_tuple(nullptr, nd);
      } else {
        const auto body_its = [&]() -> AlVal {
          if (al_truthy(xaf_progn_unwrap_ok_p(els_nd, els_it, bound, fctx))) {
            const auto pargs = al_tail(al_at_c<1>(els_nd));
            const auto plead = xaf_strip_blank_triv(xaf_item_triv(els_it), nullptr);
            if (al_is_null(plead)) {
              return pargs;
            } else {
              return al_cons(xaf_prepend_triv_to_item(plead, al_head(pargs)), al_tail(pargs));
            }
          } else {
            return al_list(els_it);
          }
        }();
        const auto res = xaf_mk_list_node(al_cons(xaf_mk_sym_item(tgt), al_cons(c_it, body_its)), al_at_c<2>(nd));
        if ((xaf_ast_node_count(res) < xaf_ast_node_count(nd)) &&
          al_equal(xaf_cst_node_cmts(nd), xaf_cst_node_cmts(res))) {
          return std::make_tuple(true, res);
        } else {
          return std::make_tuple(nullptr, nd);
        }
      }
    } else {
      return std::make_tuple(nullptr, nd);
    }
  }
}

/// Tier 1 fold: rewrite `(let ((v expr)) (if v then else))` to `when-let` or `if-let` when hygiene and comments hold.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_try_fold_let_t1(auto nd, auto bound, auto flags) {
  const auto fctx = al_get(bound, "__xaf_fold_ctx__");
  if (al_is_null(fctx) ||
    (!(al_eq(al_at_c<0>(nd), al_sym("list")))) ||
    (!(xaf_list_len(al_at_c<1>(nd)) == int64_t{3}))) {
    return std::make_tuple(nullptr, nd);
  } else {
    const auto items = al_at_c<1>(nd);
    const auto hd_it = al_head(items);
    const auto bnds_it = al_head(al_tail(items));
    const auto body_it = al_nth(int64_t{2}, items);
    const auto bnds_nd = xaf_item_node(bnds_it);
    const auto body_nd = xaf_item_node(body_it);
    if ((!(al_equal(xaf_sym_low(xaf_item_node(hd_it)), "let"))) ||
      (!(al_eq(al_at_c<0>(bnds_nd), al_sym("list")))) ||
      (!(xaf_list_len(al_at_c<1>(bnds_nd)) == int64_t{1})) ||
      (!(al_eq(al_at_c<0>(body_nd), al_sym("list")))) ||
      (!(xaf_list_len(al_at_c<1>(body_nd)) == int64_t{4})) ||
      (!(al_equal(xaf_list_head_low(body_nd), "if"))) ||
      al_truthy(xaf_item_has_cmts_p(hd_it)) ||
      al_truthy(xaf_item_has_cmts_p(bnds_it)) ||
      (!(al_is_null(xaf_strip_blank_triv(al_at_c<2>(bnds_nd), nullptr)))) ||
      (al_len(xaf_item_eol(body_it)) > int64_t{0}) ||
      (!(al_is_null(xaf_strip_blank_triv(al_at_c<2>(body_nd), nullptr)))) ||
      (!(al_truthy(xaf_core_unshadowed_p("let", bound, fctx)))) ||
      (!(al_truthy(xaf_core_unshadowed_p("if", bound, fctx)))) ||
      (!(al_truthy(xaf_core_unshadowed_p("nil", bound, fctx))))) {
      return std::make_tuple(nullptr, nd);
    } else {
      const auto bi = al_head(al_at_c<1>(bnds_nd));
      const auto bnd_nd = xaf_item_node(bi);
      const auto v = xaf_bnd_plain_sym(bnd_nd);
      const auto if_its = al_at_c<1>(body_nd);
      const auto if_hd_it = al_head(if_its);
      const auto cond_it = al_head(al_tail(if_its));
      const auto thn_it = al_nth(int64_t{2}, if_its);
      const auto els_it = al_nth(int64_t{3}, if_its);
      const auto cond_sym = xaf_sym_low(xaf_item_node(cond_it));
      const auto thn_nd = xaf_item_node(thn_it);
      const auto els_nd = xaf_item_node(els_it);
      const auto thn_nil = al_equal(xaf_sym_low(thn_nd), "nil");
      const auto els_nil = al_equal(xaf_sym_low(els_nd), "nil");
      if (al_is_null(v) ||
        (!al_truthy(xaf_valid_macro_binder_p(v))) ||
        al_truthy(xaf_binder_mod_unsafe_p(v, fctx)) ||
        al_equal(v, "if") ||
        al_equal(v, "let") ||
        (!(al_equal(cond_sym, v))) ||
        al_truthy(xaf_item_has_cmts_p(if_hd_it)) ||
        al_truthy(xaf_item_has_cmts_p(cond_it))) {
        return std::make_tuple(nullptr, nd);
      } else {
        const auto nb = al_put(bound, v, true);
        const auto lhs_it = al_head(al_at_c<1>(bnd_nd));
        const auto rhs_it = al_head(al_tail(al_at_c<1>(bnd_nd)));
        const auto body_lead = xaf_strip_blank_triv(xaf_item_triv(body_it), nullptr);
        if (al_truthy(els_nil) && (!al_truthy(thn_nil))) {
          const auto tgt = xaf_t1_target("when-let", bound, fctx);
          if (al_is_null(tgt) || al_truthy(xaf_item_has_cmts_p(els_it))) {
            return std::make_tuple(nullptr, nd);
          } else {
            const auto [rchg, rhs2] = xaf_xform_node(xaf_item_node(rhs_it), bound, flags);
            const auto bi2 = [&]() -> AlVal {
              if (al_truthy(rchg)) {
                return xaf_item_with_node(
                  bi,
                  xaf_mk_list_node(al_list(lhs_it, xaf_item_with_node(rhs_it, rhs2)), al_at_c<2>(bnd_nd))
                );
              } else {
                return bi;
              }
            }();
            if (al_truthy(xaf_progn_unwrap_ok_p(thn_nd, thn_it, nb, fctx))) {
              const auto [pchg, pbody2] = xaf_xform_items(al_tail(al_at_c<1>(thn_nd)), nb, al_narrow<std::vector<AlVal>>(flags));
              const auto lead = xaf_append(body_lead, xaf_strip_blank_triv(xaf_item_triv(thn_it), nullptr));
              const auto b_its = al_if(al_is_null(lead), [&]() { return pbody2; }, [&]() { return al_cons(xaf_prepend_triv_to_item(lead, al_head(pbody2)), al_tail(pbody2)); });
              const auto res = xaf_mk_list_node(al_cons(xaf_mk_sym_item(tgt), al_cons(bi2, b_its)), al_at_c<2>(nd));
              const auto post_cnt = al_fx_add(int64_t{9}, al_fx_add(xaf_ast_node_count(xaf_item_node(bi2)), xaf_ast_node_count_items(pbody2, int64_t{0})));
              if ((xaf_ast_node_count(res) < post_cnt) &&
                al_equal(xaf_cst_node_cmts(nd), xaf_cst_node_cmts(res))) {
                return std::make_tuple(true, res);
              } else {
                return std::make_tuple(nullptr, nd);
              }
            } else {
              const auto [tchg, thn2] = xaf_xform_node(thn_nd, nb, flags);
              const auto thn_it2 = xaf_prepend_triv_to_item(
                body_lead,
                al_if(al_truthy(tchg), [&]() { return xaf_item_with_node(thn_it, thn2); }, [&]() { return thn_it; })
              );
              const auto res = xaf_mk_list_node(al_list(xaf_mk_sym_item(tgt), bi2, thn_it2), al_at_c<2>(nd));
              const auto post_cnt = al_fx_add(int64_t{7}, al_fx_add(xaf_ast_node_count(xaf_item_node(bi2)), xaf_ast_node_count(thn2)));
              if ((!(al_equal(xaf_sym_low(thn2), "nil"))) &&
                (xaf_ast_node_count(res) < post_cnt) &&
                al_equal(xaf_cst_node_cmts(nd), xaf_cst_node_cmts(res))) {
                return std::make_tuple(true, res);
              } else {
                return std::make_tuple(nullptr, nd);
              }
            }
          }
        } else if (!al_truthy(els_nil)) {
          const auto tgt = xaf_t1_target("if-let", bound, fctx);
          if (al_is_null(tgt) ||
            al_truthy(xaf_mentions_sym(els_nd, v)) ||
            al_truthy(xaf_has_user_mac_call_p(els_nd, bound))) {
            return std::make_tuple(nullptr, nd);
          } else {
            const auto [rchg, rhs2] = xaf_xform_node(xaf_item_node(rhs_it), bound, flags);
            const auto [tchg, thn2] = xaf_xform_node(thn_nd, nb, flags);
            const auto [echg, els2] = xaf_xform_node(els_nd, nb, flags);
            if (al_equal(xaf_sym_low(els2), "nil") || al_truthy(xaf_mentions_sym(els2, v))) {
              return std::make_tuple(nullptr, nd);
            } else {
              const auto bi2 = [&]() -> AlVal {
                if (al_truthy(rchg)) {
                  return xaf_item_with_node(
                    bi,
                    xaf_mk_list_node(al_list(lhs_it, xaf_item_with_node(rhs_it, rhs2)), al_at_c<2>(bnd_nd))
                  );
                } else {
                  return bi;
                }
              }();
              const auto thn_it2 = xaf_prepend_triv_to_item(
                body_lead,
                al_if(al_truthy(tchg), [&]() { return xaf_item_with_node(thn_it, thn2); }, [&]() { return thn_it; })
              );
              const auto els_it2 = al_if(al_truthy(echg), [&]() { return xaf_item_with_node(els_it, els2); }, [&]() { return els_it; });
              const auto res = xaf_mk_list_node(al_list(xaf_mk_sym_item(tgt), bi2, thn_it2, els_it2), al_at_c<2>(nd));
              const auto post_cnt = al_fx_add(int64_t{6}, al_fx_add(xaf_ast_node_count(xaf_item_node(bi2)), al_fx_add(xaf_ast_node_count(thn2), xaf_ast_node_count(els2))));
              if ((xaf_ast_node_count(res) < post_cnt) &&
                al_equal(xaf_cst_node_cmts(nd), xaf_cst_node_cmts(res))) {
                return std::make_tuple(true, res);
              } else {
                return std::make_tuple(nullptr, nd);
              }
            }
          }
        } else {
          return std::make_tuple(nullptr, nd);
        }
      }
    }
  }
}

/// Tier 2 Folding: Pure Template Macro Anti-Unification + Self-Certifying Round-Trip
/// menv = #(bound fctx gs-scope tloc)
/// mst  = #(pmap gsmap revgs)  (pmap maps param -> (cons nd bound))
/// Check whether a template literal symbol is shadowed by an in-scope auto-gensym binding.
[[nodiscard]] AlVal xaf_gs_scope_collides_sym_p(auto sym, auto gs_scope, auto gsmap) {
  if (al_is_null(gs_scope)) {
    return nullptr;
  } else if (al_equal(al_get(gsmap, al_head(gs_scope)), sym)) {
    return true;
  } else {
    return xaf_gs_scope_collides_sym_p(sym, al_tail(gs_scope), gsmap);
  }
}

/// Check whether a matched macro argument references a local variable bound by an enclosing template gensym.
[[nodiscard]] AlVal xaf_gs_scope_captured_by_arg_p(auto arg_nd, auto gs_scope, auto gsmap) {
  if (al_is_null(gs_scope)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto mapped = al_get(gsmap, al_head(gs_scope));
    return al_and((!al_is_null(mapped)), [&]() -> AlVal { return xaf_mentions_sym(arg_nd, mapped); });
  }())) {
    return true;
  } else {
    return xaf_gs_scope_captured_by_arg_p(arg_nd, al_tail(gs_scope), gsmap);
  }
}

/// Match a template auto-gensym binder against a source symbol, enforcing a 1-to-1 bijection across bindings.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xaf_match_gs_binder(auto gs, auto cand_nd, auto gsmap, auto revgs, auto new_gs) {
  if ((!al_truthy(xaf_is_sym_node(cand_nd))) ||
    xaf_list_mem_str(al_narrow<XafStrlist>(new_gs), al_narrow<std::string>(gs))) {
    return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
  } else {
    const auto sym = al_at_c<2>(cand_nd);
    if (!al_truthy(xaf_valid_macro_binder_p(sym))) {
      return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
    } else {
      const auto prev = al_get(gsmap, gs);
      if (!al_is_null(prev)) {
        if (al_equal(prev, sym)) {
          return std::make_tuple(true, gsmap, revgs, al_cons(gs, new_gs));
        } else {
          return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
        }
      } else if (al_has(revgs, sym)) {
        return std::make_tuple(nullptr, nullptr, nullptr, nullptr);
      } else {
        return std::make_tuple(true, al_put(gsmap, gs, sym), al_put(revgs, sym, gs), al_cons(gs, new_gs));
      }
    }
  }
}

/// Match a non-gensym template binder (plain, typed, or unquoted param) against a source binding LHS.
[[nodiscard]] AlVal xaf_match_literal_binder_node(auto tlhs, auto nlhs, auto eval_menv, auto mst) {
  if (!al_is_null(xaf_unq_inner(tlhs))) {
    const auto name = xaf_sym_low(nlhs);
    const auto fctx = al_at_c<1>(eval_menv);
    if ((al_truthy(xaf_valid_macro_binder_p(name)) && (!al_truthy(xaf_has_trailing_hash_p(name)))) ||
      (al_eq(al_at_c<0>(nlhs), al_sym("list")) &&
        al_is_pair(al_at_c<1>(nlhs)) &&
        al_is_pair(al_tail(al_at_c<1>(nlhs))) &&
        al_truthy([&]() -> AlVal {
          const auto pnm = xaf_param_lhs_sym(nlhs);
          return al_and(
            xaf_valid_macro_binder_p(pnm),
            [&]() -> AlVal {
              return (!al_truthy(xaf_has_trailing_hash_p(pnm)));
            }
          );
        }()) &&
        al_truthy(xaf_t2_static_type_items_ok_p(al_tail(al_at_c<1>(nlhs)), fctx)) &&
        al_is_null(al_at_c<4>(fctx)) &&
        al_is_null(al_at_c<7>(fctx)) &&
        al_list_empty(al_map_keys(al_at_c<5>(fctx))) &&
        al_list_empty(al_map_keys(al_at_c<6>(fctx))))) {
      return xaf_match_tmpl(tlhs, nlhs, eval_menv, mst, nullptr);
    } else {
      return nullptr;
    }
  } else if (al_eq(al_at_c<0>(tlhs), al_sym("list")) &&
    al_eq(al_at_c<0>(nlhs), al_sym("list")) &&
    al_is_pair(al_at_c<1>(tlhs)) &&
    al_is_pair(al_at_c<1>(nlhs)) &&
    (xaf_list_len(al_at_c<1>(tlhs)) == xaf_list_len(al_at_c<1>(nlhs)))) {
    const auto mst1 = xaf_match_tmpl(
      xaf_item_node(al_head(al_at_c<1>(tlhs))),
      xaf_item_node(al_head(al_at_c<1>(nlhs))),
      eval_menv,
      mst,
      nullptr
    );
    if ((!al_is_null(mst1)) &&
      al_truthy(xaf_node_struct_eq_list(al_tail(al_at_c<1>(tlhs)), al_tail(al_at_c<1>(nlhs))))) {
      return mst1;
    } else {
      return nullptr;
    }
  } else {
    return xaf_match_tmpl(tlhs, nlhs, eval_menv, mst, nullptr);
  }
}

/// Unify `let`/`let*`/`par-let` binding lists between a Tier 2 template and candidate AST while updating scope.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_match_let_bnds(auto titems, auto nitems, auto outer_menv, auto cur_menv, auto mst, auto seq_p, auto new_gs, auto seen_par) {
  if (al_is_null(titems) && al_is_null(nitems)) {
    const auto ogs = al_at_c<2>(outer_menv);
    const auto cbound = al_at_c<0>(cur_menv);
    const auto fctx = al_at_c<1>(cur_menv);
    const auto cgs = al_at_c<2>(cur_menv);
    const auto ctloc = al_at_c<3>(cur_menv);
    const auto fin_gs = al_if(al_truthy(seq_p), [&]() { return cgs; }, [&]() { return xaf_append(new_gs, ogs); });
    return std::make_tuple(mst, std::vector<AlVal>{cbound, fctx, fin_gs, ctloc});
  } else if (al_is_null(titems) || al_is_null(nitems)) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto tb = xaf_item_node(al_head(titems));
    const auto nb = xaf_item_node(al_head(nitems));
    if ((!(al_eq(al_at_c<0>(tb), al_sym("list")))) ||
      (!(al_eq(al_at_c<0>(nb), al_sym("list")))) ||
      (!(xaf_list_len(al_at_c<1>(tb)) == int64_t{2})) ||
      (!(xaf_list_len(al_at_c<1>(nb)) == int64_t{2}))) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      const auto tlhs = xaf_item_node(al_head(al_at_c<1>(tb)));
      const auto trhs = xaf_item_node(al_head(al_tail(al_at_c<1>(tb))));
      const auto nlhs = xaf_item_node(al_head(al_at_c<1>(nb)));
      const auto nrhs = xaf_item_node(al_head(al_tail(al_at_c<1>(nb))));
      const auto bnm = xaf_bnd_lhs_sym(nb);
      const auto fctx = al_at_c<1>(cur_menv);
      if ((!al_truthy(seq_p)) && (!al_is_null(bnm)) && al_has(seen_par, bnm)) {
        return std::make_tuple(nullptr, nullptr);
      } else {
        const auto seen_par2 = al_if((al_truthy(seq_p) || al_is_null(bnm)), [&]() { return seen_par; }, [&]() { return al_put(seen_par, bnm, true); });
        const auto eval_menv = al_if(al_truthy(seq_p), [&]() { return cur_menv; }, [&]() { return outer_menv; });
        const auto mst1 = xaf_match_tmpl(trhs, nrhs, eval_menv, mst, nullptr);
        if (al_is_null(mst1)) {
          return std::make_tuple(nullptr, nullptr);
        } else {
          const auto cbound = al_at_c<0>(cur_menv);
          const auto cgs = al_at_c<2>(cur_menv);
          const auto ctloc = al_at_c<3>(cur_menv);
          if (al_truthy(xaf_is_gs_node_p(tlhs))) {
            const auto [ok2, g2, r2, ng2] = xaf_match_gs_binder(al_at_c<2>(tlhs), nlhs, al_at_c<1>(mst1), al_at_c<2>(mst1), new_gs);
            if (al_is_null(ok2)) {
              return std::make_tuple(nullptr, nullptr);
            } else {
              const auto mst2 = std::vector<AlVal>{al_at_c<0>(mst1), g2, r2};
              const auto cbound2 = al_if(al_is_null(bnm), [&]() { return cbound; }, [&]() { return al_put(cbound, bnm, true); });
              const auto cgs2 = al_if(al_truthy(seq_p), [&]() { return al_cons(al_at_c<2>(tlhs), cgs); }, [&]() { return cgs; });
              const auto cur2 = std::vector<AlVal>{cbound2, fctx, cgs2, ctloc};
              return xaf_match_let_bnds(
                al_tail(titems),
                al_tail(nitems),
                outer_menv,
                cur2,
                mst2,
                seq_p,
                ng2,
                seen_par2
              );
            }
          } else {
            const auto tbnm = xaf_bnd_lhs_sym(tb);
            if ((al_is_null(xaf_unq_inner(tlhs)) &&
                (!al_is_null(tbnm)) &&
                al_truthy(xaf_binder_mod_unsafe_p(tbnm, fctx))) ||
              ((!al_is_null(xaf_unq_inner(tlhs))) &&
                (!al_is_null(bnm)) &&
                al_truthy(xaf_binder_mod_unsafe_p(bnm, fctx)))) {
              return std::make_tuple(nullptr, nullptr);
            } else {
              const auto mst2 = xaf_match_literal_binder_node(tlhs, nlhs, eval_menv, mst1);
              if (al_is_null(mst2)) {
                return std::make_tuple(nullptr, nullptr);
              } else {
                const auto cbound2 = al_if(al_is_null(bnm), [&]() { return cbound; }, [&]() { return al_put(cbound, bnm, true); });
                const auto ctloc2 = al_if((al_is_null(xaf_unq_inner(tlhs)) && (!al_is_null(tbnm))), [&]() { return al_put(ctloc, tbnm, true); }, [&]() { return ctloc; });
                const auto cur2 = std::vector<AlVal>{cbound2, fctx, cgs, ctloc2};
                return xaf_match_let_bnds(
                  al_tail(titems),
                  al_tail(nitems),
                  outer_menv,
                  cur2,
                  mst2,
                  seq_p,
                  new_gs,
                  seen_par2
                );
              }
            }
          }
        }
      }
    }
  }
}

/// Unify `lambda`/`mv-let`/`bind` parameter lists between a Tier 2 template and candidate AST.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_match_sym_binders(auto titems, auto nitems, auto outer_menv, auto cur_menv, auto mst, auto new_gs, auto seen_par, auto allow_rest) {
  if (al_is_null(titems) && al_is_null(nitems)) {
    const auto cbound = al_at_c<0>(cur_menv);
    const auto fctx = al_at_c<1>(cur_menv);
    const auto ctloc = al_at_c<3>(cur_menv);
    return std::make_tuple(mst, std::vector<AlVal>{cbound, fctx, xaf_append(new_gs, al_at_c<2>(outer_menv)), ctloc});
  } else if (al_is_null(titems) || al_is_null(nitems)) {
    return std::make_tuple(nullptr, nullptr);
  } else {
    const auto tn = xaf_item_node(al_head(titems));
    const auto nn = xaf_item_node(al_head(nitems));
    const auto t_rest = al_and(xaf_is_sym_node(tn), [&]() -> AlVal { return al_equal(al_at_c<2>(tn), "&rest"); });
    const auto n_rest = al_and(xaf_is_sym_node(nn), [&]() -> AlVal { return al_equal(al_at_c<2>(nn), "&rest"); });
    if (al_truthy(t_rest) || al_truthy(n_rest)) {
      if (al_truthy(allow_rest) &&
        al_truthy(t_rest) &&
        al_truthy(n_rest) &&
        al_is_pair(al_tail(titems)) &&
        al_is_null(al_tail(al_tail(titems))) &&
        al_is_pair(al_tail(nitems)) &&
        al_is_null(al_tail(al_tail(nitems)))) {
        return xaf_match_sym_binders(
          al_tail(titems),
          al_tail(nitems),
          outer_menv,
          cur_menv,
          mst,
          new_gs,
          seen_par,
          nullptr
        );
      } else {
        return std::make_tuple(nullptr, nullptr);
      }
    } else {
      const auto bnm = xaf_param_lhs_sym(nn);
      const auto cbound = al_at_c<0>(cur_menv);
      const auto fctx = al_at_c<1>(cur_menv);
      const auto cgs = al_at_c<2>(cur_menv);
      const auto ctloc = al_at_c<3>(cur_menv);
      if ((!al_is_null(bnm)) && al_has(seen_par, bnm)) {
        return std::make_tuple(nullptr, nullptr);
      } else {
        const auto seen_par2 = al_if(al_is_null(bnm), [&]() { return seen_par; }, [&]() { return al_put(seen_par, bnm, true); });
        if (al_truthy(xaf_is_gs_node_p(tn))) {
          const auto [ok1, g1, r1, ng1] = xaf_match_gs_binder(al_at_c<2>(tn), nn, al_at_c<1>(mst), al_at_c<2>(mst), new_gs);
          if (al_is_null(ok1)) {
            return std::make_tuple(nullptr, nullptr);
          } else {
            const auto mst1 = std::vector<AlVal>{al_at_c<0>(mst), g1, r1};
            const auto cbound2 = al_if(al_is_null(bnm), [&]() { return cbound; }, [&]() { return al_put(cbound, bnm, true); });
            const auto cur2 = std::vector<AlVal>{cbound2, fctx, cgs, ctloc};
            return xaf_match_sym_binders(
              al_tail(titems),
              al_tail(nitems),
              outer_menv,
              cur2,
              mst1,
              ng1,
              seen_par2,
              allow_rest
            );
          }
        } else {
          const auto tbnm = xaf_param_lhs_sym(tn);
          if ((al_is_null(xaf_unq_inner(tn)) &&
              (!al_is_null(tbnm)) &&
              al_truthy(xaf_binder_mod_unsafe_p(tbnm, fctx))) ||
            ((!al_is_null(xaf_unq_inner(tn))) &&
              (!al_is_null(bnm)) &&
              al_truthy(xaf_binder_mod_unsafe_p(bnm, fctx)))) {
            return std::make_tuple(nullptr, nullptr);
          } else {
            const auto mst1 = xaf_match_literal_binder_node(tn, nn, outer_menv, mst);
            if (al_is_null(mst1)) {
              return std::make_tuple(nullptr, nullptr);
            } else {
              const auto cbound2 = al_if(al_is_null(bnm), [&]() { return cbound; }, [&]() { return al_put(cbound, bnm, true); });
              const auto ctloc2 = al_if((al_is_null(xaf_unq_inner(tn)) && (!al_is_null(tbnm))), [&]() { return al_put(ctloc, tbnm, true); }, [&]() { return ctloc; });
              const auto cur2 = std::vector<AlVal>{cbound2, fctx, cgs, ctloc2};
              return xaf_match_sym_binders(
                al_tail(titems),
                al_tail(nitems),
                outer_menv,
                cur2,
                mst1,
                new_gs,
                seen_par2,
                allow_rest
              );
            }
          }
        }
      }
    }
  }
}

/// Unify `case` clauses between a Tier 2 template and candidate AST.
[[nodiscard]] AlVal xaf_match_case_cls(auto tcls, auto ncls, auto menv, auto mst) {
  if (al_is_null(tcls) && al_is_null(ncls)) {
    return mst;
  } else if (al_is_null(tcls) || al_is_null(ncls)) {
    return nullptr;
  } else {
    const auto tc = xaf_item_node(al_head(tcls));
    const auto nc = xaf_item_node(al_head(ncls));
    if ((!(al_eq(al_at_c<0>(tc), al_sym("list")))) ||
      (!(al_eq(al_at_c<0>(nc), al_sym("list")))) ||
      al_is_null(al_at_c<1>(tc)) ||
      al_is_null(al_at_c<1>(nc)) ||
      (!(xaf_list_len(al_at_c<1>(tc)) == xaf_list_len(al_at_c<1>(nc))))) {
      return nullptr;
    } else {
      const auto ttag = xaf_item_node(al_head(al_at_c<1>(tc)));
      const auto ntag = xaf_item_node(al_head(al_at_c<1>(nc)));
      const auto tbody = al_tail(al_at_c<1>(tc));
      const auto nbody = al_tail(al_at_c<1>(nc));
      const auto mst1 = [&]() -> AlVal {
        if (!al_is_null(xaf_unq_inner(ttag))) {
          return xaf_match_tmpl(ttag, ntag, menv, mst, nullptr);
        } else if (al_truthy(xaf_t2_quote_literal_ok_p(ttag)) && al_truthy(xaf_node_struct_eq(ttag, ntag))) {
          return mst;
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(mst1)) {
        return nullptr;
      } else {
        const auto mst2 = xaf_match_tmpl_items(tbody, nbody, menv, mst1);
        if (al_is_null(mst2)) {
          return nullptr;
        } else {
          return xaf_match_case_cls(al_tail(tcls), al_tail(ncls), menv, mst2);
        }
      }
    }
  }
}

/// Unify `match`/`recv-match` clauses between a Tier 2 template and candidate AST, binding pattern vars.
[[nodiscard]] AlVal xaf_match_match_cls(auto tcls, auto ncls, auto menv, auto mst, auto is_recv) {
  if (al_is_null(tcls) && al_is_null(ncls)) {
    return mst;
  } else if (al_is_null(tcls) || al_is_null(ncls)) {
    return nullptr;
  } else {
    const auto tc = xaf_item_node(al_head(tcls));
    const auto nc = xaf_item_node(al_head(ncls));
    if ((!(al_eq(al_at_c<0>(tc), al_sym("list")))) ||
      (!(al_eq(al_at_c<0>(nc), al_sym("list")))) ||
      al_is_null(al_at_c<1>(tc)) ||
      al_is_null(al_at_c<1>(nc)) ||
      al_is_null(al_tail(al_at_c<1>(tc))) ||
      al_is_null(al_tail(al_at_c<1>(nc))) ||
      (!(xaf_list_len(al_at_c<1>(tc)) == xaf_list_len(al_at_c<1>(nc))))) {
      return nullptr;
    } else {
      const auto tpat = xaf_item_node(al_head(al_at_c<1>(tc)));
      const auto npat = xaf_item_node(al_head(al_at_c<1>(nc)));
      const auto trest = al_tail(al_at_c<1>(tc));
      const auto nrest = al_tail(al_at_c<1>(nc));
      const auto fctx = al_at_c<1>(menv);
      const auto is_after = al_and(
        is_recv,
        [&]() -> AlVal {
          return (al_eq(al_at_c<0>(tpat), al_sym("list")) &&
            al_is_pair(al_at_c<1>(tpat)) &&
            al_equal(xaf_sym_low(xaf_item_node(al_head(al_at_c<1>(tpat)))), ":after"));
        }
      );
      if ((!al_truthy(is_after)) &&
        ((!(al_truthy(xaf_pat_binders_mod_ok_p(tpat, fctx)))) ||
          (!(al_truthy(xaf_pat_binders_mod_ok_p(npat, fctx)))))) {
        return nullptr;
      } else {
        const auto mst1 = xaf_match_tmpl(tpat, npat, menv, mst, nullptr);
        if (al_is_null(mst1)) {
          return nullptr;
        } else {
          const auto bmenv = [&]() -> AlVal {
            if (al_truthy(is_after)) {
              return menv;
            } else {
              return std::vector<AlVal>{
                xaf_bind_pat_vars(npat, al_at_c<0>(menv)),
                fctx,
                al_at_c<2>(menv),
                xaf_bind_pat_vars(tpat, al_at_c<3>(menv)),
              };
            }
          }();
          const auto mst2 = xaf_match_tmpl_items(trest, nrest, bmenv, mst1);
          if (al_is_null(mst2)) {
            return nullptr;
          } else {
            return xaf_match_match_cls(al_tail(tcls), al_tail(ncls), menv, mst2, is_recv);
          }
        }
      }
    }
  }
}

/// Sequentially unify corresponding items of a template list and candidate list.
[[nodiscard]] AlVal xaf_match_tmpl_items(auto titems, auto nitems, auto menv, auto mst) {
  if (al_is_null(titems) && al_is_null(nitems)) {
    return mst;
  } else if (al_is_null(titems) || al_is_null(nitems)) {
    return nullptr;
  } else {
    const auto mst1 = xaf_match_tmpl(
      xaf_item_node(al_head(titems)),
      xaf_item_node(al_head(nitems)),
      menv,
      mst,
      nullptr
    );
    if (al_is_null(mst1)) {
      return nullptr;
    } else {
      return xaf_match_tmpl_items(al_tail(titems), al_tail(nitems), menv, mst1);
    }
  }
}

/// Match an atom template node against a candidate atom node, checking gensyms, shadowing, and literals.
// local
[[nodiscard]] AlVal xaf_match_tmpl_atom(auto tnd, auto nd, auto menv, auto mst, auto is_head) {
  const auto bound = al_at_c<0>(menv);
  const auto fctx = al_at_c<1>(menv);
  const auto gs_scope = al_at_c<2>(menv);
  const auto tloc = al_at_c<3>(menv);
  const auto gsmap = al_at_c<1>(mst);
  if (al_truthy(xaf_is_gs_node_p(tnd))) {
    const auto gs = al_at_c<2>(tnd);
    if (xaf_list_mem_str(gs_scope, gs) &&
      al_truthy(xaf_is_sym_node(nd)) &&
      ((!al_truthy(is_head)) || (!al_truthy(xaf_is_core_sym_p(al_at_c<2>(nd))))) &&
      al_equal(al_at_c<2>(nd), al_get(gsmap, gs))) {
      return mst;
    } else {
      return nullptr;
    }
  } else if (al_truthy(xaf_has_trailing_hash_node_p(tnd))) {
    return nullptr;
  } else if (al_truthy(xaf_is_sym_node(tnd))) {
    const auto sym = al_at_c<2>(tnd);
    if (al_truthy(xaf_is_sym_node(nd)) &&
      al_equal(sym, al_at_c<2>(nd)) &&
      (!(al_truthy(xaf_gs_scope_collides_sym_p(sym, gs_scope, gsmap)))) &&
      ((!al_truthy(is_head)) || al_is_null(al_get(bound, sym)) || al_has(tloc, sym)) &&
      (al_has(tloc, sym) || (!(al_truthy(xaf_tmpl_sym_mod_unsafe_p(sym, fctx)))))) {
      return mst;
    } else {
      return nullptr;
    }
  } else {
    if ((!al_truthy(xaf_is_sym_node(nd))) && al_equal(al_at_c<2>(tnd), al_at_c<2>(nd))) {
      return mst;
    } else {
      return nullptr;
    }
  }
}

/// Match a list template node against a candidate list node, extending binder scopes on special forms.
// local
[[nodiscard]] AlVal xaf_match_tmpl_list(auto tnd, auto nd, auto menv, auto mst) {
  const auto bound = al_at_c<0>(menv);
  const auto fctx = al_at_c<1>(menv);
  const auto tits = al_at_c<1>(tnd);
  const auto nits = al_at_c<1>(nd);
  if (al_is_null(tits) && al_is_null(nits)) {
    return mst;
  } else if (al_is_null(tits) || al_is_null(nits)) {
    return nullptr;
  } else {
    const auto tlen = xaf_list_len(tits);
    if (!(tlen == xaf_list_len(nits))) {
      return nullptr;
    } else {
      const auto thd = xaf_item_node(al_head(tits));
      const auto nhd = xaf_item_node(al_head(nits));
      const auto thn = xaf_sym_low(thd);
      if (al_equal(thn, "quote")) {
        if ((tlen == int64_t{2}) &&
          al_truthy(xaf_core_unshadowed_p("quote", bound, fctx)) &&
          al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_head(al_tail(tits))))) &&
          al_truthy(xaf_node_struct_eq(tnd, nd))) {
          return mst;
        } else {
          return nullptr;
        }
      } else {
        const auto mst1 = xaf_match_tmpl(thd, nhd, menv, mst, true);
        if (al_is_null(mst1)) {
          return nullptr;
        } else if ((al_equal(thn, "let") ||
            al_equal(thn, "let*") ||
            (al_equal(thn, "par-let") &&
              (tlen >= int64_t{3}) &&
              al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(tits)))), al_sym("list")) &&
              al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(nits)))), al_sym("list")) &&
              al_truthy(xaf_all_bnds_valid_p(al_at_c<1>(xaf_item_node(al_head(al_tail(tits)))))) &&
              al_truthy(xaf_all_bnds_valid_p(al_at_c<1>(xaf_item_node(al_head(al_tail(nits)))))))) &&
          (tlen >= int64_t{3}) &&
          al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(tits)))), al_sym("list")) &&
          al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(nits)))), al_sym("list")) &&
          al_truthy(xaf_core_unshadowed_p(thn, bound, fctx))) {
          const auto [mst2, bmenv] = xaf_match_let_bnds(
            al_at_c<1>(xaf_item_node(al_head(al_tail(tits)))),
            al_at_c<1>(xaf_item_node(al_head(al_tail(nits)))),
            menv,
            menv,
            mst1,
            al_equal(thn, "let*"),
            nullptr,
            AlMap{}
          );
          if (al_is_null(mst2)) {
            return nullptr;
          } else {
            return xaf_match_tmpl_items(al_tail(al_tail(tits)), al_tail(al_tail(nits)), bmenv, mst2);
          }
        } else if (al_equal(thn, "lambda") &&
          (tlen >= int64_t{3}) &&
          al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(tits)))), al_sym("list")) &&
          al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(nits)))), al_sym("list")) &&
          al_truthy(xaf_core_unshadowed_p("lambda", bound, fctx))) {
          const auto [lhdr_t, lbody_t] = xaf_skip_lambda_header(al_tail(al_tail(tits)));
          const auto [lhdr_n, lbody_n] = xaf_skip_lambda_header(al_tail(al_tail(nits)));
          if (!(al_truthy(xaf_node_struct_eq_list(lhdr_t, lhdr_n)))) {
            return nullptr;
          } else {
            const auto [mst2, bmenv] = xaf_match_sym_binders(
              al_at_c<1>(xaf_item_node(al_head(al_tail(tits)))),
              al_at_c<1>(xaf_item_node(al_head(al_tail(nits)))),
              menv,
              menv,
              mst1,
              nullptr,
              AlMap{},
              true
            );
            if (al_is_null(mst2)) {
              return nullptr;
            } else {
              return xaf_match_tmpl_items(lbody_t, lbody_n, bmenv, mst2);
            }
          }
        } else if ((al_equal(thn, "mv-let") || al_equal(thn, "bind")) &&
          (tlen >= int64_t{4}) &&
          al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(tits)))), al_sym("list")) &&
          al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(nits)))), al_sym("list")) &&
          al_truthy(xaf_core_unshadowed_p(thn, bound, fctx))) {
          const auto mst2 = xaf_match_tmpl(
            xaf_item_node(al_nth(int64_t{2}, tits)),
            xaf_item_node(al_nth(int64_t{2}, nits)),
            menv,
            mst1,
            nullptr
          );
          if (al_is_null(mst2)) {
            return nullptr;
          } else {
            const auto [mst3, bmenv] = xaf_match_sym_binders(
              al_at_c<1>(xaf_item_node(al_head(al_tail(tits)))),
              al_at_c<1>(xaf_item_node(al_head(al_tail(nits)))),
              menv,
              menv,
              mst2,
              nullptr,
              AlMap{},
              nullptr
            );
            if (al_is_null(mst3)) {
              return nullptr;
            } else {
              return xaf_match_tmpl_items(
                al_tail(al_tail(al_tail(tits))),
                al_tail(al_tail(al_tail(nits))),
                bmenv,
                mst3
              );
            }
          }
        } else if (al_equal(thn, "case") &&
          (tlen >= int64_t{2}) &&
          al_truthy(xaf_core_unshadowed_p("case", bound, fctx))) {
          const auto mst2 = xaf_match_tmpl(
            xaf_item_node(al_head(al_tail(tits))),
            xaf_item_node(al_head(al_tail(nits))),
            menv,
            mst1,
            nullptr
          );
          if (al_is_null(mst2)) {
            return nullptr;
          } else {
            return xaf_match_case_cls(al_tail(al_tail(tits)), al_tail(al_tail(nits)), menv, mst2);
          }
        } else if (al_equal(thn, "match") &&
          (tlen >= int64_t{2}) &&
          al_truthy(xaf_core_unshadowed_p("match", bound, fctx))) {
          const auto mst2 = xaf_match_tmpl(
            xaf_item_node(al_head(al_tail(tits))),
            xaf_item_node(al_head(al_tail(nits))),
            menv,
            mst1,
            nullptr
          );
          if (al_is_null(mst2)) {
            return nullptr;
          } else {
            return xaf_match_match_cls(al_tail(al_tail(tits)), al_tail(al_tail(nits)), menv, mst2, nullptr);
          }
        } else if (al_equal(thn, "recv-match") && al_truthy(xaf_core_unshadowed_p("recv-match", bound, fctx))) {
          return xaf_match_match_cls(al_tail(tits), al_tail(nits), menv, mst1, true);
        } else {
          return xaf_match_tmpl_items(al_tail(tits), al_tail(nits), menv, mst1);
        }
      }
    }
  }
}

/// Anti-unify a Tier 2 macro template against a candidate CST node with capture, purity, and shadowing guards.
[[nodiscard]] AlVal xaf_match_tmpl(auto tnd, auto nd, auto menv, auto mst, auto is_head) {
  const auto unq = xaf_unq_inner(tnd);
  const auto bound = al_at_c<0>(menv);
  const auto fctx = al_at_c<1>(menv);
  const auto gs_scope = al_at_c<2>(menv);
  if (!al_is_null(unq)) {
    const auto p = al_at_c<2>(unq);
    const auto pmap = al_at_c<0>(mst);
    const auto gsmap = al_at_c<1>(mst);
    const auto revgs = al_at_c<2>(mst);
    if (al_truthy(xaf_gs_scope_captured_by_arg_p(nd, gs_scope, gsmap)) ||
      ((!al_is_null(gs_scope)) && al_truthy(xaf_has_user_mac_call_p(nd, bound)))) {
      return nullptr;
    } else if (al_has(pmap, p)) {
      const auto prev = al_get(pmap, p);
      if (al_truthy(xaf_node_struct_eq(al_head(prev), nd)) &&
        al_truthy(xaf_expr_pure_p(al_head(prev), al_tail(prev), fctx)) &&
        al_truthy(xaf_expr_pure_p(nd, bound, fctx))) {
        return mst;
      } else {
        return nullptr;
      }
    } else {
      return std::vector<AlVal>{al_put(pmap, p, al_cons(nd, bound)), gsmap, revgs};
    }
  } else {
    const auto tk = al_at_c<0>(tnd);
    const auto nk = al_at_c<0>(nd);
    if (!(al_eq(tk, nk))) {
      return nullptr;
    } else if (al_eq(tk, al_sym("atom"))) {
      return xaf_match_tmpl_atom(tnd, nd, menv, mst, is_head);
    } else if (al_eq(tk, al_sym("quote"))) {
      if (al_equal(al_at_c<1>(tnd), "'") &&
        al_truthy(xaf_t2_quote_literal_ok_p(xaf_item_node(al_at_c<2>(tnd)))) &&
        al_truthy(xaf_node_struct_eq(tnd, nd))) {
        return mst;
      } else {
        return nullptr;
      }
    } else if (al_eq(tk, al_sym("list"))) {
      return xaf_match_tmpl_list(tnd, nd, menv, mst);
    } else {
      return nullptr;
    }
  }
}

/// Instantiate every item of a template list for round-trip certification.
[[nodiscard]] AlVal xaf_inst_tmpl_items(auto titems, auto pmap, auto gsmap, auto acc) {
  if (al_is_null(titems)) {
    return al_reverse(acc);
  } else {
    const auto nd2 = xaf_inst_tmpl(xaf_item_node(al_head(titems)), pmap, gsmap);
    return xaf_inst_tmpl_items(
      al_tail(titems),
      pmap,
      gsmap,
      al_cons(xaf_mk_item(nullptr, nd2, ""), acc)
    );
  }
}

/// Re-expand a matched Tier 2 template with its captured arguments and gensyms to certify structural equality.
[[nodiscard]] AlVal xaf_inst_tmpl(auto tnd, auto pmap, auto gsmap) {
  const auto unq = xaf_unq_inner(tnd);
  if (!al_is_null(unq)) {
    return al_head(al_get(pmap, al_at_c<2>(unq)));
  } else {
    const auto k = al_at_c<0>(tnd);
    if (al_eq(k, al_sym("atom"))) {
      if (al_truthy(xaf_is_gs_node_p(tnd))) {
        const auto mapped = al_get(gsmap, al_at_c<2>(tnd));
        return std::vector<AlVal>{
          al_sym("atom"),
          mapped,
          mapped,
          int64_t{-1},
          int64_t{-1},
          int64_t{-1},
          true,
        };
      } else {
        return tnd;
      }
    } else if (al_eq(k, al_sym("quote"))) {
      return tnd;
    } else if (al_eq(k, al_sym("list"))) {
      if (al_equal(xaf_list_head_low(tnd), "quote")) {
        return tnd;
      } else {
        return xaf_mk_list_node(xaf_inst_tmpl_items(al_at_c<1>(tnd), pmap, gsmap, nullptr), nullptr);
      }
    } else {
      return tnd;
    }
  }
}

/// Assemble the ordered macro call argument items from a matched parameter map.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_build_t2_args(auto params, auto pmap, auto acc) {
  if (al_is_null(params)) {
    return std::make_tuple(true, al_reverse(acc));
  } else {
    const auto p = al_head(params);
    if (!(al_has(pmap, p))) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      return xaf_build_t2_args(
        al_tail(params),
        pmap,
        al_cons(xaf_mk_item(nullptr, al_head(al_get(pmap, p)), ""), acc)
      );
    }
  }
}

/// Core Tier 2 macro-folding matcher that checks shadowing, opaque imports, hygiene, AST shrinkage, comment preservation, and round-trip structural equality.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_try_one_t2_core(auto spec, auto nd, auto bound, auto fctx, auto skip_tmpl_int, auto file_has_int, auto site_has_cmts, auto known_sz) {
  const auto m_raw = al_at_c<0>(spec);
  const auto m_low = al_at_c<1>(spec);
  const auto params = al_at_c<2>(spec);
  const auto tmpl = al_at_c<3>(spec);
  if ((!(al_is_null(al_get(bound, m_low)))) ||
    al_truthy(xaf_tim_shadowed_p(m_low, bound)) ||
    al_truthy(al_at_c<7>(fctx)) ||
    xaf_t1_uses_name_p(al_at_c<0>(fctx), m_low) ||
    al_has(al_at_c<5>(fctx), m_low)) {
    return std::make_tuple(nullptr, nullptr, int64_t{0});
  } else {
    const auto em = AlMap{};
    const auto menv0 = std::vector<AlVal>{bound, fctx, nullptr, em};
    const auto mst0 = std::vector<AlVal>{em, em, em};
    const auto mst = xaf_match_tmpl(tmpl, nd, menv0, mst0, nullptr);
    if (al_is_null(mst) ||
      al_truthy(xaf_has_user_mac_call_p(tmpl, bound)) ||
      ((!al_truthy(skip_tmpl_int)) && al_truthy(xaf_has_internal_sym_loop(al_list(tmpl))))) {
      return std::make_tuple(nullptr, nullptr, int64_t{0});
    } else {
      const auto pmap = al_at_c<0>(mst);
      const auto gsmap = al_at_c<1>(mst);
      const auto [oka, arg_its] = xaf_build_t2_args(params, pmap, nullptr);
      if (al_is_null(oka) ||
        (al_truthy(file_has_int) && al_truthy(xaf_items_have_internal_sym_p(arg_its)))) {
        return std::make_tuple(nullptr, nullptr, int64_t{0});
      } else {
        const auto old_cnt = al_if((known_sz > int64_t{0}), [&]() { return known_sz; }, [&]() { return xaf_ast_node_count(nd); });
        const auto new_cnt = al_fx_add(int64_t{2}, xaf_ast_node_count_items(arg_its, int64_t{0}));
        if (!(new_cnt < old_cnt)) {
          return std::make_tuple(nullptr, nullptr, int64_t{0});
        } else {
          const auto call_nd = xaf_mk_list_node(al_cons(xaf_mk_sym_item(m_raw), arg_its), al_at_c<2>(nd));
          if (al_truthy(site_has_cmts) &&
            al_truthy(xaf_cst_has_cmts_p(nd)) &&
            (!(al_equal(xaf_cst_node_cmts(nd), xaf_cst_node_cmts(call_nd))))) {
            return std::make_tuple(nullptr, nullptr, int64_t{0});
          } else {
            const auto inst = xaf_inst_tmpl(tmpl, pmap, gsmap);
            if (al_truthy(xaf_node_struct_eq(inst, nd))) {
              return std::make_tuple(true, call_nd, new_cnt);
            } else {
              return std::make_tuple(nullptr, nullptr, int64_t{0});
            }
          }
        }
      }
    }
  }
}

/// Attempt to fold a CST node with one Tier 2 macro spec and verify round-trip equality, shrinkage, and comments.
[[nodiscard]] AlVal xaf_try_one_t2(auto spec, auto nd, auto bound, auto fctx) {
  return xaf_try_one_t2_core(spec, nd, bound, fctx, nullptr, true, true, int64_t{0});
}

/// Try all candidate Tier 2 macros against a node and pick the smallest valid fold.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_try_fold_t2_loop(auto specs, auto nd, auto bound, auto fctx, auto discovery_p, auto best_nd, auto best_cnt) {
  if (al_is_null(specs)) {
    if (al_is_null(best_nd)) {
      return std::make_tuple(nullptr, nd);
    } else {
      return std::make_tuple(true, best_nd);
    }
  } else {
    const auto spec = al_head(specs);
    if (al_truthy(discovery_p) && al_truthy(xaf_disc_captures_bound_p(al_at_c<4>(spec), bound))) {
      return xaf_try_fold_t2_loop(al_tail(specs), nd, bound, fctx, discovery_p, best_nd, best_cnt);
    } else {
      const auto [ok, cand, cnt] = xaf_try_one_t2(spec, nd, bound, fctx);
      if (al_truthy(ok) && (al_is_null(best_nd) || (cnt < best_cnt))) {
        return xaf_try_fold_t2_loop(al_tail(specs), nd, bound, fctx, discovery_p, cand, cnt);
      } else {
        return xaf_try_fold_t2_loop(al_tail(specs), nd, bound, fctx, discovery_p, best_nd, best_cnt);
      }
    }
  }
}

/// Entry point attempting Tier 2 macro folding on a list node when a fold context is active.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_try_fold_t2(auto nd, auto bound, auto discovery_p) {
  const auto fctx = al_get(bound, "__xaf_fold_ctx__");
  if (al_is_null(fctx) ||
    (!(al_eq(al_at_c<0>(nd), al_sym("list")))) ||
    al_is_null(al_at_c<1>(fctx))) {
    return std::make_tuple(nullptr, nd);
  } else {
    return xaf_try_fold_t2_loop(
      al_at_c<1>(fctx),
      nd,
      bound,
      fctx,
      discovery_p,
      nullptr,
      int64_t{0}
    );
  }
}

/// Finalize a transformed list node and optionally run Tier 2 macro folding when enabled.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_finish_list_node(auto chg, auto items, auto trail, auto orig, auto bound, auto flags) {
  const auto cur = al_if(al_truthy(chg), [&]() { return xaf_mk_list_node(items, trail); }, [&]() { return orig; });
  if (al_truthy(al_at_c<4>(flags)) && (!al_truthy(al_at_c<5>(flags)))) {
    const auto [fchg, fnd] = xaf_try_fold_t2(cur, bound, nullptr);
    if (al_truthy(fchg)) {
      return std::make_tuple(true, fnd);
    } else {
      return std::make_tuple(chg, cur);
    }
  } else {
    return std::make_tuple(chg, cur);
  }
}

/// ->> steps: a symbol-headed step is never macro-expanded by the expander, so only
/// transform its arguments, never the step node itself (no fold of the step head).
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_thread_steps(auto items, auto bound, auto flags, auto acc, auto any_chg) {
  if (al_is_null(items)) {
    return std::make_tuple(any_chg, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    const auto snd = xaf_item_node(it);
    if (al_eq(al_at_c<0>(snd), al_sym("list")) &&
      al_is_pair(al_at_c<1>(snd)) &&
      al_truthy(xaf_is_sym_node(xaf_item_node(al_head(al_at_c<1>(snd)))))) {
      const auto [chg, args2] = xaf_xform_items(
        al_tail(al_at_c<1>(snd)),
        al_narrow<AlMap>(bound),
        al_narrow<std::vector<AlVal>>(flags)
      );
      const auto it2 = [&]() -> AlVal {
        if (al_truthy(chg)) {
          return xaf_item_with_node(
            it,
            xaf_mk_list_node(al_cons(al_head(al_at_c<1>(snd)), args2), al_at_c<2>(snd))
          );
        } else {
          return it;
        }
      }();
      return xaf_xform_thread_steps(
        al_tail(items),
        bound,
        flags,
        al_cons(it2, acc),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    } else {
      const auto [chg, nd2] = xaf_xform_node(snd, bound, flags);
      const auto it2 = al_if(al_truthy(chg), [&]() { return xaf_item_with_node(it, nd2); }, [&]() { return it; });
      return xaf_xform_thread_steps(
        al_tail(items),
        bound,
        flags,
        al_cons(it2, acc),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    }
  }
}

/// Transform siblings bottom-up, then reverse the rebuilt list after the first edit.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_items_changed(std::vector<std::vector<AlVal>> items, AlMap bound, std::vector<AlVal> flags, std::vector<std::vector<AlVal>> acc) {
  if (al_list_empty(items)) {
    return std::make_tuple(true, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    const auto nd = xaf_item_node(it);
    if (al_eq(al_at_c<0>(nd), al_sym("list"))) {
      const auto [chg, nd2] = xaf_xform_node(nd, bound, flags);
      return xaf_xform_items_changed(
        al_tail(items),
        bound,
        flags,
        al_cons(al_if(al_truthy(chg), [&]() { return xaf_item_with_node(it, nd2); }, [&]() { return it; }), acc)
      );
    } else {
      return xaf_xform_items_changed(al_tail(items), bound, flags, al_cons(it, acc));
    }
  }
}

/// Copy only the prefix that precedes an actual rewrite.
// local
[[nodiscard]] std::vector<std::vector<AlVal>> xaf_xform_items_prefix(std::vector<std::vector<AlVal>> items, int64_t n, std::vector<std::vector<AlVal>> acc) {
  if (n == int64_t{0}) {
    return acc;
  } else {
    return xaf_xform_items_prefix(
      al_tail(items),
      al_fx_sub(n, int64_t{1}),
      al_cons(al_head(items), acc)
    );
  }
}

/// Scan unchanged siblings without allocating; only list nodes are transformable.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_items_loop(std::vector<std::vector<AlVal>> items, AlMap bound, std::vector<AlVal> flags, std::vector<std::vector<AlVal>> orig, int64_t n) {
  if (al_list_empty(items)) {
    return std::make_tuple(nullptr, orig);
  } else {
    const auto it = al_head(items);
    const auto nd = xaf_item_node(it);
    if (al_eq(al_at_c<0>(nd), al_sym("list"))) {
      const auto [chg, nd2] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_truthy(al_at_c<4>(flags))) {
          return xaf_xform_node(nd, bound, flags);
        } else {
          return xaf_xform_node_inner(nd, bound, flags);
        }
      }();
      if (al_truthy(chg)) {
        return xaf_xform_items_changed(
          al_tail(items),
          bound,
          flags,
          al_cons(xaf_item_with_node(it, nd2), xaf_xform_items_prefix(orig, n, {}))
        );
      } else {
        return xaf_xform_items_loop(al_tail(items), bound, flags, orig, al_fx_add(n, int64_t{1}));
      }
    } else {
      return xaf_xform_items_loop(al_tail(items), bound, flags, orig, al_fx_add(n, int64_t{1}));
    }
  }
}

/// Transform siblings under one lexical scope, sharing the input list when no node changed.
// local
[[nodiscard]] AlVal xaf_xform_items(std::vector<std::vector<AlVal>> items, AlMap bound, std::vector<AlVal> flags) {
  return xaf_xform_items_loop(items, bound, flags, items, int64_t{0});
}

/// Recognize function definition heads (`def`, `defun`, `def-`, `defun-local`).
[[nodiscard]] AlVal xaf_defun_head_p(auto name) {
  return (al_equal(name, "def") ||
    al_equal(name, "defun") ||
    al_equal(name, "def-") ||
    al_equal(name, "defun-local"));
}

/// Mark single-line predicate list items that exceed the column budget as synthetic so the emitter wraps them.
// local
[[nodiscard]] AlVal xaf_mark_over_col_items(auto items, auto src, auto limit, auto acc) {
  if (al_is_null(items)) {
    return al_reverse(acc);
  } else {
    const auto it = al_head(items);
    const auto nd = xaf_item_node(it);
    const auto it2 = [&]() -> AlVal {
      if (al_eq(al_at_c<0>(nd), al_sym("list")) &&
        al_is_pair(al_at_c<1>(nd)) &&
        al_is_pair(al_tail(al_at_c<1>(nd))) &&
        al_truthy(xaf_node_over_col_p(nd, src, limit))) {
        return xaf_item_with_node(it, xaf_mk_list_node(al_at_c<1>(nd), al_at_c<2>(nd)));
      } else {
        return it;
      }
    }();
    return xaf_mark_over_col_items(al_tail(items), src, limit, al_cons(it2, acc));
  }
}

/// Transform predicate expressions inside a refinement type `(Base b p1 p2 ...)` using ordinary expression rules.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_refinement_type(auto nd, auto items, auto bound, auto flags, auto src) {
  const auto base_it = al_head(items);
  const auto b_it = al_head(al_tail(items));
  const auto preds = al_tail(al_tail(items));
  const auto bnm = al_at_c<2>(xaf_item_node(b_it));
  const auto pbound = al_put(bound, bnm, true);
  const auto pflags = std::vector<AlVal>{
    al_at_c<0>(flags),
    al_at_c<1>(flags),
    al_at_c<2>(flags),
    al_at_c<3>(flags),
    nullptr,
    nullptr,
  };
  const auto [pchg, preds2] = xaf_xform_items(preds, pbound, pflags);
  const auto over = al_and(
    (!al_truthy(pchg)),
    [&]() -> AlVal {
      return xaf_node_over_col_p(nd, src, int64_t{88});
    }
  );
  if (al_truthy(pchg) || al_truthy(over)) {
    const auto preds3 = al_if(al_truthy(over), [&]() { return xaf_mark_over_col_items(preds2, src, int64_t{88}, nullptr); }, [&]() { return preds2; });
    return std::make_tuple(true, xaf_mk_list_node(al_cons(base_it, al_cons(b_it, preds3)), al_at_c<2>(nd)));
  } else {
    return std::make_tuple(nullptr, nd);
  }
}

/// Transform a list of sibling type-expression items, preserving unchanged items verbatim.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_type_items(auto items, auto bound, auto flags, auto acc, auto any_chg) {
  if (al_is_null(items)) {
    return std::make_tuple(any_chg, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    const auto nd = xaf_item_node(it);
    if (al_eq(al_at_c<0>(nd), al_sym("list"))) {
      const auto [chg, nd2] = xaf_xform_type_node(nd, bound, flags);
      const auto it2 = al_if(al_truthy(chg), [&]() { return xaf_item_with_node(it, nd2); }, [&]() { return it; });
      return xaf_xform_type_items(
        al_tail(items),
        bound,
        flags,
        al_cons(it2, acc),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    } else {
      return xaf_xform_type_items(al_tail(items), bound, flags, al_cons(it, acc), any_chg);
    }
  }
}

/// Transform parameter and return types inside a `(fn (A ...) R [eff])` function type.
// local
[[nodiscard]] AlVal xaf_xform_fn_type(auto nd, auto items, auto bound, auto flags) {
  const auto p_it = al_head(al_tail(items));
  const auto p_nd = xaf_item_node(p_it);
  const auto rest = al_tail(al_tail(items));
  const auto [pchg, p_it2] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_eq(al_at_c<0>(p_nd), al_sym("list"))) {
      const auto [c, ps2] = xaf_xform_type_items(al_at_c<1>(p_nd), bound, flags, nullptr, nullptr);
      if (al_truthy(c)) {
        return std::make_tuple(true, xaf_item_with_node(p_it, xaf_mk_list_node(ps2, al_at_c<2>(p_nd))));
      } else {
        return std::make_tuple(nullptr, p_it);
      }
    } else {
      return std::make_tuple(nullptr, p_it);
    }
  }();
  const auto [rchg, rest2] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_is_pair(rest)) {
      const auto [c, r2] = xaf_xform_type_node(xaf_item_node(al_head(rest)), bound, flags);
      if (al_truthy(c)) {
        return std::make_tuple(true, al_cons(xaf_item_with_node(al_head(rest), r2), al_tail(rest)));
      } else {
        return std::make_tuple(nullptr, rest);
      }
    } else {
      return std::make_tuple(nullptr, rest);
    }
  }();
  return xaf_ret_list_if(
    al_or(pchg, [&]() -> AlVal { return rchg; }),
    al_cons(al_head(items), al_cons(p_it2, rest2)),
    al_at_c<2>(nd),
    nd
  );
}

/// Transform a type expression: format refinement predicates and wrap over-wide singleton unions at 88 cols.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_type_node(auto nd, auto bound, auto flags) {
  if (al_truthy(al_at_c<5>(flags)) || (!(al_eq(al_at_c<0>(nd), al_sym("list"))))) {
    return std::make_tuple(nullptr, nd);
  } else {
    const auto items = al_at_c<1>(nd);
    if (al_is_null(items)) {
      return std::make_tuple(nullptr, nd);
    } else {
      const auto tmap = al_get(bound, "__xaf_types__");
      const auto src = al_get(bound, "__xaf_src__");
      const auto hd_it = al_head(items);
      const auto hn = xaf_sym_low(xaf_item_node(hd_it));
      if (al_truthy(xaf_is_refinement_type_p(nd, tmap))) {
        return xaf_xform_refinement_type(nd, items, bound, flags, src);
      } else if (al_equal(hn, "or") && al_is_pair(al_tail(items))) {
        const auto [chg, args2] = xaf_xform_type_items(al_tail(items), bound, flags, nullptr, nullptr);
        const auto new_args = al_if(al_truthy(chg), [&]() { return args2; }, [&]() { return al_tail(items); });
        const auto has_sing = xaf_items_have_singleton_type_p(new_args);
        const auto wrap_p = al_and(
          (!al_truthy(chg)),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(al_tail(items))),
              [&]() -> AlVal {
                return al_and(has_sing, [&]() -> AlVal { return xaf_node_over_col_p(nd, src, int64_t{88}); });
              }
            );
          }
        );
        if (al_truthy(chg) || al_truthy(wrap_p)) {
          return std::make_tuple(true, al_if(al_truthy(has_sing), [&]() { return xaf_mk_type_or_node(al_cons(hd_it, new_args), al_at_c<2>(nd)); }, [&]() { return xaf_mk_list_node(al_cons(hd_it, new_args), al_at_c<2>(nd)); }));
        } else {
          return std::make_tuple(nullptr, nd);
        }
      } else if (al_truthy(xaf_t15_record_head_p(hn))) {
        return xaf_t15_xform_record_type(nd, items, bound, flags, src);
      } else if ((!al_is_null(hn)) && al_truthy(xaf_t21_vecn_head_p(hn))) {
        return xaf_t21_xform_vecn_type(nd, items, bound, flags, src);
      } else if ((al_equal(hn, "fn") || al_equal(hn, "function")) && al_is_pair(al_tail(items))) {
        return xaf_xform_fn_type(nd, items, bound, flags);
      } else if (al_equal(hn, "quote")) {
        return std::make_tuple(nullptr, nd);
      } else {
        const auto [chg, args2] = xaf_xform_type_items(al_tail(items), bound, flags, nullptr, nullptr);
        return xaf_ret_list_if(chg, al_cons(hd_it, args2), al_at_c<2>(nd), nd);
      }
    }
  }
}

/// Transform the RHS type of a top-level or module `(type Name RHS)` alias declaration.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_type_decl_node(auto nd, auto bound, auto flags) {
  if (al_truthy(al_at_c<5>(flags)) ||
    (!(al_eq(al_at_c<0>(nd), al_sym("list")))) ||
    (!(xaf_list_len(al_at_c<1>(nd)) == int64_t{3}))) {
    return std::make_tuple(nullptr, nd);
  } else {
    const auto items = al_at_c<1>(nd);
    const auto hdr_nd = xaf_item_node(al_head(al_tail(items)));
    const auto rhs_it = al_nth(int64_t{2}, items);
    const auto b1 = [&]() -> AlVal {
      if (al_eq(al_at_c<0>(hdr_nd), al_sym("list")) &&
        al_is_pair(al_at_c<1>(hdr_nd)) &&
        al_is_pair(al_tail(al_at_c<1>(hdr_nd)))) {
        return al_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(
          al_tail(al_at_c<1>(hdr_nd)),
          al_map_get_or(bound, "__xaf_fn_tparams__", AlMap{})
        ));
      } else {
        return bound;
      }
    }();
    const auto [chg, rhs2] = xaf_xform_type_node(xaf_item_node(rhs_it), b1, flags);
    return xaf_ret_list_if(
      chg,
      al_list(al_head(items), al_head(al_tail(items)), xaf_item_with_node(rhs_it, rhs2)),
      al_at_c<2>(nd),
      nd
    );
  }
}

/// Transform the type annotation inside a single `(var Type)` binder item when present.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_typed_binder_item(auto it, auto bound, auto flags) {
  const auto nd = xaf_item_node(it);
  if (al_eq(al_at_c<0>(nd), al_sym("list")) &&
    al_truthy([&]() -> AlVal {
      const auto xs = al_at_c<1>(nd);
      return al_and(
        al_is_pair(xs),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_tail(xs)),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_tail(al_tail(xs))),
                [&]() -> AlVal {
                  return xaf_is_sym_node(xaf_item_node(al_head(xs)));
                }
              );
            }
          );
        }
      );
    }())) {
    const auto xs = al_at_c<1>(nd);
    const auto ty_it = al_head(al_tail(xs));
    const auto [chg, ty2] = xaf_xform_type_node(xaf_item_node(ty_it), bound, flags);
    if (al_truthy(chg)) {
      return std::make_tuple(true, xaf_item_with_node(
        it,
        xaf_mk_list_node(al_list(al_head(xs), xaf_item_with_node(ty_it, ty2)), al_at_c<2>(nd))
      ));
    } else {
      return std::make_tuple(nullptr, it);
    }
  } else {
    return std::make_tuple(nullptr, it);
  }
}

/// Transform type annotations across a list of parameter or `bind` binder items.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_typed_binders_loop(auto items, auto bound, auto flags, auto acc, auto any_chg) {
  if (al_is_null(items)) {
    return std::make_tuple(any_chg, al_reverse(acc));
  } else {
    const auto [chg, it2] = xaf_xform_typed_binder_item(al_head(items), bound, flags);
    return xaf_xform_typed_binders_loop(
      al_tail(items),
      bound,
      flags,
      al_cons(it2, acc),
      al_or(any_chg, [&]() -> AlVal { return chg; })
    );
  }
}

/// Transform type annotations inside a parenthesized parameter or `bind` binder list node.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_typed_binders_node(auto nd, auto bound, auto flags) {
  if (!(al_eq(al_at_c<0>(nd), al_sym("list")))) {
    return std::make_tuple(nullptr, nd);
  } else {
    const auto [chg, xs2] = xaf_xform_typed_binders_loop(al_at_c<1>(nd), bound, flags, nullptr, nullptr);
    return xaf_ret_list_if(chg, xs2, al_at_c<2>(nd), nd);
  }
}

/// Detect whether a return-type CST node contains a singleton union or refinement under the active scope `tmap`.
// local
[[nodiscard]] AlVal xaf_type_has_wrap_p(auto nd, auto tmap) {
  if (!(al_eq(al_at_c<0>(nd), al_sym("list")))) {
    return nullptr;
  } else {
    const auto items = al_at_c<1>(nd);
    if (al_is_null(items)) {
      return nullptr;
    } else {
      const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
      if (al_equal(hn, "or") &&
        al_is_pair(al_tail(items)) &&
        al_truthy(xaf_items_have_singleton_type_p(al_tail(items)))) {
        return true;
      } else if (al_truthy(xaf_is_refinement_type_p(nd, tmap))) {
        return true;
      } else if (al_truthy(xaf_t15_record_head_p(hn))) {
        return true;
      } else if ((!al_is_null(hn)) && al_truthy(xaf_t21_vecn_head_p(hn))) {
        return al_and(
          xaf_t21_poly_vec_head_p(hn),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_tail(items)),
              [&]() -> AlVal {
                return xaf_type_has_wrap_p(xaf_item_node(al_head(al_tail(items))), tmap);
              }
            );
          }
        );
      } else {
        return xaf_any_p(
          al_tail(items),
          [=](auto it) -> AlVal {
            return xaf_type_has_wrap_p(xaf_item_node(it), tmap);
          }
        );
      }
    }
  }
}

/// Tag the `->` atom of a rebuilt `def`/`lambda` return header when its return type follows the 88-col budget.
// local
[[nodiscard]] AlVal xaf_tag_t12_ret_hdr(auto hdr, auto tmap) {
  if (al_is_pair(hdr) &&
    al_is_pair(al_tail(hdr)) &&
    al_equal(xaf_sym_low(xaf_item_node(al_head(hdr))), "->") &&
    al_truthy(xaf_type_has_wrap_p(xaf_item_node(al_head(al_tail(hdr))), tmap))) {
    const auto a_it = al_head(hdr);
    const auto a_nd = xaf_item_node(a_it);
    const auto tagged = std::vector<AlVal>{
      al_sym("atom"),
      al_at_c<1>(a_nd),
      al_at_c<2>(a_nd),
      al_at_c<3>(a_nd),
      al_at_c<4>(a_nd),
      al_at_c<5>(a_nd),
      al_at_c<6>(a_nd),
      al_sym("t12-ret"),
    };
    return al_cons(xaf_item_with_node(a_it, tagged), al_tail(hdr));
  } else {
    return hdr;
  }
}

/// Test whether a declaration head (`struct`/`defstruct`/`data`) is shadowed by a local binder or top-level def.
// local
[[nodiscard]] bool xaf_decl_shadowed_p(std::string hn, AlMap bound) {
  return ((!(al_is_null(al_get(bound, hn)))) ||
    al_truthy([&]() -> AlVal {
      const auto ls = al_get(bound, "__xaf_ldef_set__");
      return ((!al_is_null(ls)) && al_has(ls, hn));
    }()));
}

/// Transform the return type inside an optional `(-> RetType [!caps])` header list.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_ret_hdr(auto hdr, auto bound, auto flags) {
  if (al_is_pair(hdr) &&
    al_is_pair(al_tail(hdr)) &&
    al_equal(xaf_sym_low(xaf_item_node(al_head(hdr))), "->")) {
    const auto r_it = al_head(al_tail(hdr));
    const auto [chg, r2] = xaf_xform_type_node(xaf_item_node(r_it), bound, flags);
    if (al_truthy(chg)) {
      return std::make_tuple(true, al_cons(al_head(hdr), al_cons(xaf_item_with_node(r_it, r2), al_tail(al_tail(hdr)))));
    } else {
      return std::make_tuple(nullptr, hdr);
    }
  } else {
    return std::make_tuple(nullptr, hdr);
  }
}

/// Transform field type annotations inside a `struct` or `data` variant field list.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_struct_fields(auto fields, auto bound, auto flags, auto acc, auto any_chg) {
  if (al_is_null(fields)) {
    return std::make_tuple(any_chg, al_reverse(acc));
  } else {
    const auto [chg, it2] = xaf_xform_typed_binder_item(al_head(fields), bound, flags);
    return xaf_xform_struct_fields(
      al_tail(fields),
      bound,
      flags,
      al_cons(it2, acc),
      al_or(any_chg, [&]() -> AlVal { return chg; })
    );
  }
}

/// Transform field type annotations inside a `struct`/`defstruct` declaration without touching field names.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_struct_form(auto nd, auto items, auto bound, auto flags) {
  if (al_is_null(al_tail(items)) || al_is_null(al_tail(al_tail(items)))) {
    return std::make_tuple(nullptr, nd);
  } else {
    const auto hdr_nd = xaf_item_node(al_head(al_tail(items)));
    const auto fields = al_tail(al_tail(items));
    const auto b1 = [&]() -> AlVal {
      if (al_eq(al_at_c<0>(hdr_nd), al_sym("list")) &&
        al_is_pair(al_at_c<1>(hdr_nd)) &&
        al_is_pair(al_tail(al_at_c<1>(hdr_nd)))) {
        return al_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(
          al_tail(al_at_c<1>(hdr_nd)),
          al_map_get_or(bound, "__xaf_fn_tparams__", AlMap{})
        ));
      } else {
        return bound;
      }
    }();
    if (al_is_null(al_tail(fields)) &&
      al_truthy([&]() -> AlVal {
        const auto f0 = xaf_item_node(al_head(fields));
        return (al_eq(al_at_c<0>(f0), al_sym("list")) &&
          al_is_pair(al_at_c<1>(f0)) &&
          al_eq(al_at_c<0>(xaf_item_node(al_head(al_at_c<1>(f0)))), al_sym("list")));
      }())) {
      const auto f0_it = al_head(fields);
      const auto f0_nd = xaf_item_node(al_head(fields));
      const auto [chg, fs2] = xaf_xform_struct_fields(al_at_c<1>(f0_nd), b1, flags, nullptr, nullptr);
      return xaf_ret_list_if(
        chg,
        al_list(
          al_head(items),
          al_head(al_tail(items)),
          xaf_item_with_node(f0_it, xaf_mk_list_node(fs2, al_at_c<2>(f0_nd)))
        ),
        al_at_c<2>(nd),
        nd
      );
    } else {
      const auto [chg, fs2] = xaf_xform_struct_fields(fields, b1, flags, nullptr, nullptr);
      return xaf_ret_list_if(
        chg,
        al_cons(al_head(items), al_cons(al_head(al_tail(items)), fs2)),
        al_at_c<2>(nd),
        nd
      );
    }
  }
}

/// Transform payload field types across all variants of a `data` declaration.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_data_variants(auto vars, auto bound, auto flags, auto acc, auto any_chg) {
  if (al_is_null(vars)) {
    return std::make_tuple(any_chg, al_reverse(acc));
  } else {
    const auto it = al_head(vars);
    const auto vnd = xaf_item_node(it);
    if (al_eq(al_at_c<0>(vnd), al_sym("list")) &&
      al_is_pair(al_at_c<1>(vnd)) &&
      al_is_pair(al_tail(al_at_c<1>(vnd)))) {
      const auto xs = al_at_c<1>(vnd);
      const auto [chg, fs2] = xaf_xform_struct_fields(al_tail(xs), bound, flags, nullptr, nullptr);
      const auto it2 = al_if(al_truthy(chg), [&]() { return xaf_item_with_node(it, xaf_mk_list_node(al_cons(al_head(xs), fs2), al_at_c<2>(vnd))); }, [&]() { return it; });
      return xaf_xform_data_variants(
        al_tail(vars),
        bound,
        flags,
        al_cons(it2, acc),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    } else {
      return xaf_xform_data_variants(al_tail(vars), bound, flags, al_cons(it, acc), any_chg);
    }
  }
}

/// Transform variant field type annotations inside a `data` ADT declaration.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_data_form(auto nd, auto items, auto bound, auto flags) {
  if (al_is_null(al_tail(items)) || al_is_null(al_tail(al_tail(items)))) {
    return std::make_tuple(nullptr, nd);
  } else {
    const auto hdr_nd = xaf_item_node(al_head(al_tail(items)));
    const auto b1 = [&]() -> AlVal {
      if (al_eq(al_at_c<0>(hdr_nd), al_sym("list")) &&
        al_is_pair(al_at_c<1>(hdr_nd)) &&
        al_is_pair(al_tail(al_at_c<1>(hdr_nd)))) {
        return al_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(
          al_tail(al_at_c<1>(hdr_nd)),
          al_map_get_or(bound, "__xaf_fn_tparams__", AlMap{})
        ));
      } else {
        return bound;
      }
    }();
    const auto [chg, vs2] = xaf_xform_data_variants(al_tail(al_tail(items)), b1, flags, nullptr, nullptr);
    return xaf_ret_list_if(
      chg,
      al_cons(al_head(items), al_cons(al_head(al_tail(items)), vs2)),
      al_at_c<2>(nd),
      nd
    );
  }
}

/// Transform top-level or direct `(module ...)` declaration items, formatting `(type ...)` RHS refinements and unions.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_decl_items(auto items, auto bound, auto flags, auto acc, auto any_chg) {
  if (al_is_null(items)) {
    return std::make_tuple(any_chg, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    const auto nd = xaf_item_node(it);
    if (al_truthy(xaf_node_depth_gt_p(nd, int64_t{2048}))) {
      return xaf_xform_decl_items(al_tail(items), bound, flags, al_cons(it, acc), any_chg);
    } else if (al_equal(xaf_list_head_low(nd), "type")) {
      const auto [chg, nd2] = xaf_xform_type_decl_node(nd, bound, flags);
      const auto it2 = al_if(al_truthy(chg), [&]() { return xaf_item_with_node(it, nd2); }, [&]() { return it; });
      return xaf_xform_decl_items(
        al_tail(items),
        bound,
        flags,
        al_cons(it2, acc),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    } else {
      const auto [chg, nd2] = xaf_xform_node(nd, bound, flags);
      const auto it2 = al_if(al_truthy(chg), [&]() { return xaf_item_with_node(it, nd2); }, [&]() { return it; });
      return xaf_xform_decl_items(
        al_tail(items),
        bound,
        flags,
        al_cons(it2, acc),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    }
  }
}

/// Transform top-level or module items in source order, updating the fold context at each `import`.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_scope_items(auto items, auto bound, auto flags, auto mmods, auto mexports, auto aconf, auto acc, auto any_chg) {
  if (al_is_null(items)) {
    return std::make_tuple(any_chg, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    const auto nd = xaf_item_node(it);
    const auto name = xaf_list_head_low(nd);
    if (al_equal(name, "import")) {
      const auto fctx2 = xaf_apply_import_to_fctx(nd, al_get(bound, "__xaf_fold_ctx__"), mmods, mexports, aconf);
      const auto b2 = al_put(bound, "__xaf_fold_ctx__", fctx2);
      return xaf_xform_scope_items(
        al_tail(items),
        b2,
        flags,
        mmods,
        mexports,
        aconf,
        al_cons(it, acc),
        any_chg
      );
    } else if (al_truthy(xaf_node_depth_gt_p(nd, int64_t{2048}))) {
      return xaf_xform_scope_items(
        al_tail(items),
        bound,
        flags,
        mmods,
        mexports,
        aconf,
        al_cons(it, acc),
        any_chg
      );
    } else if (al_equal(name, "type")) {
      if (al_truthy(al_at_c<5>(flags))) {
        return xaf_xform_scope_items(
          al_tail(items),
          bound,
          flags,
          mmods,
          mexports,
          aconf,
          al_cons(it, acc),
          any_chg
        );
      } else {
        const auto [chg, nd2] = xaf_xform_type_decl_node(nd, bound, flags);
        const auto it2 = al_if(al_truthy(chg), [&]() { return xaf_item_with_node(it, nd2); }, [&]() { return it; });
        return xaf_xform_scope_items(
          al_tail(items),
          bound,
          flags,
          mmods,
          mexports,
          aconf,
          al_cons(it2, acc),
          al_or(any_chg, [&]() -> AlVal { return chg; })
        );
      }
    } else if (al_truthy(al_at_c<5>(flags)) && (!al_truthy(xaf_defun_head_p(name)))) {
      return xaf_xform_scope_items(
        al_tail(items),
        bound,
        flags,
        mmods,
        mexports,
        aconf,
        al_cons(it, acc),
        any_chg
      );
    } else {
      const auto [chg, nd2] = xaf_xform_node(nd, bound, flags);
      const auto it2 = al_if(al_truthy(chg), [&]() { return xaf_item_with_node(it, nd2); }, [&]() { return it; });
      return xaf_xform_scope_items(
        al_tail(items),
        bound,
        flags,
        mmods,
        mexports,
        aconf,
        al_cons(it2, acc),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    }
  }
}

/// Transform typed LHS annotations and RHS expressions of `let`/`let*`/`par-let` bindings under lexical scope.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_xform_let_bnds(auto bitems, auto eval_bound, auto cur_bound, auto seq_p, auto flags, auto acc, auto any_chg) {
  if (al_is_null(bitems)) {
    return std::make_tuple(any_chg, al_reverse(acc), cur_bound);
  } else {
    const auto bi = al_head(bitems);
    const auto bnd = xaf_item_node(bi);
    if (al_eq(al_at_c<0>(bnd), al_sym("list")) &&
      al_truthy([&]() -> AlVal {
        const auto bs = al_at_c<1>(bnd);
        return (al_is_pair(bs) && al_is_pair(al_tail(bs)) && al_is_null(al_tail(al_tail(bs))));
      }())) {
      const auto bs = al_at_c<1>(bnd);
      const auto lhs_it = al_head(bs);
      const auto rhs_it = al_head(al_tail(bs));
      const auto lhs_nd = xaf_item_node(lhs_it);
      const auto rhs_nd = xaf_item_node(rhs_it);
      const auto nm = [&]() -> AlVal {
        if (al_truthy(xaf_is_sym_node(lhs_nd))) {
          return al_at_c<2>(lhs_nd);
        } else if (al_eq(al_at_c<0>(lhs_nd), al_sym("list")) &&
          al_is_pair(al_at_c<1>(lhs_nd)) &&
          al_truthy(xaf_is_sym_node(xaf_item_node(al_head(al_at_c<1>(lhs_nd)))))) {
          return al_at_c<2>(xaf_item_node(al_head(al_at_c<1>(lhs_nd))));
        } else {
          return nullptr;
        }
      }();
      const auto tag = [&]() -> AlVal {
        if (al_eq(al_at_c<0>(lhs_nd), al_sym("list")) &&
          al_truthy(xaf_lhs_is_uniq_p(lhs_nd, cur_bound))) {
          return al_sym("uniq");
        } else {
          return true;
        }
      }();
      const auto eb = al_if(al_truthy(seq_p), [&]() { return cur_bound; }, [&]() { return eval_bound; });
      const auto nb = al_if(al_is_null(nm), [&]() { return cur_bound; }, [&]() { return al_put(cur_bound, nm, tag); });
      const auto [lchg, lhs_it2] = xaf_xform_typed_binder_item(lhs_it, eb, flags);
      const auto [rchg, rhs2] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_eq(al_at_c<0>(rhs_nd), al_sym("list"))) {
          return xaf_xform_node(rhs_nd, eb, flags);
        } else {
          return std::make_tuple(nullptr, rhs_nd);
        }
      }();
      const auto chg = al_or(lchg, [&]() -> AlVal { return rchg; });
      const auto bi2 = [&]() -> AlVal {
        if (al_truthy(chg)) {
          return xaf_item_with_node(
            bi,
            xaf_mk_list_node(
              al_list(
                lhs_it2,
                al_if(al_truthy(rchg), [&]() { return xaf_item_with_node(rhs_it, rhs2); }, [&]() { return rhs_it; })
              ),
              al_at_c<2>(bnd)
            )
          );
        } else {
          return bi;
        }
      }();
      return xaf_xform_let_bnds(
        al_tail(bitems),
        eval_bound,
        nb,
        seq_p,
        flags,
        al_cons(bi2, acc),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    } else {
      return xaf_xform_let_bnds(
        al_tail(bitems),
        eval_bound,
        cur_bound,
        seq_p,
        flags,
        al_cons(bi, acc),
        any_chg
      );
    }
  }
}

/// Transform clause expressions, skipping the literal key in `case` but visiting the test in `cond`.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_clauses(bool keep_key, std::vector<std::vector<AlVal>> cls, AlMap bound, std::vector<AlVal> flags, std::vector<std::vector<AlVal>> acc, bool any_chg) {
  if (al_list_empty(cls)) {
    return std::make_tuple(any_chg, al_reverse(acc));
  } else {
    const auto ci = al_head(cls);
    const auto cnd = xaf_item_node(ci);
    if (al_eq(al_at_c<0>(cnd), al_sym("list")) && ((!keep_key) || al_is_pair(al_at_c<1>(cnd)))) {
      const auto items = al_at_c<1>(cnd);
      const auto [chg, body] = xaf_xform_items(
        al_if(keep_key, [&]() { return al_tail(items); }, [&]() { return items; }),
        bound,
        flags
      );
      const auto ci2 = [&]() -> AlVal {
        if (al_truthy(chg)) {
          return xaf_item_with_node(
            ci,
            xaf_mk_list_node(
              al_if(keep_key, [&]() { return al_cons(al_head(items), body); }, [&]() { return body; }),
              al_at_c<2>(cnd)
            )
          );
        } else {
          return ci;
        }
      }();
      return xaf_xform_clauses(
        keep_key,
        al_tail(cls),
        bound,
        flags,
        al_cons(ci2, acc),
        (any_chg || al_truthy(chg))
      );
    } else {
      return xaf_xform_clauses(keep_key, al_tail(cls), bound, flags, al_cons(ci, acc), any_chg);
    }
  }
}

/// Mark rewrite targets found in a pattern as shadowed in its clause.
// local
[[nodiscard]] AlMap xaf_bind_pat_specials_loop(auto pat_nd, AlMap bound, XafStrlist names) {
  if (al_is_null(names)) {
    return bound;
  } else {
    const auto name = al_head(names);
    return xaf_bind_pat_specials_loop(
      pat_nd,
      al_if(al_truthy(xaf_mentions_sym(pat_nd, name)), [&]() { return al_put(bound, name, true); }, [&]() { return bound; }),
      al_tail(names)
    );
  }
}

/// Keep formatter-introduced special forms from capturing pattern variables (including record puns).
[[nodiscard]] AlVal xaf_bind_pat_specials(auto pat_nd, auto bound) {
  return xaf_t18_bind_pat_pun_specials(
    pat_nd,
    xaf_bind_pat_specials_loop(
      pat_nd,
      al_narrow<AlMap>(bound),
      sexp("t", "cond", "and", "or", "->>", "let*")
    )
  );
}

/// Transform `match`/`recv-match` clause patterns (record/type/defaults), guards, and bodies with pattern variables bound.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_match_cls(auto cls, auto bound, auto flags, auto acc, auto any_chg) {
  if (al_is_null(cls)) {
    return std::make_tuple(any_chg, al_reverse(acc));
  } else {
    const auto ci = al_head(cls);
    const auto cnd = xaf_item_node(ci);
    if (al_eq(al_at_c<0>(cnd), al_sym("list")) &&
      al_is_pair(al_at_c<1>(cnd)) &&
      al_is_pair(al_tail(al_at_c<1>(cnd)))) {
      const auto pat_it = al_head(al_at_c<1>(cnd));
      const auto pat_nd = xaf_item_node(pat_it);
      const auto b1 = xaf_bind_pat_specials(pat_nd, bound);
      const auto b2 = al_if(al_truthy(al_at_c<4>(flags)), [&]() { return xaf_bind_pat_vars(pat_nd, b1); }, [&]() { return b1; });
      const auto rest = al_tail(al_at_c<1>(cnd));
      const auto [pchg, pat_nd2] = xaf_t18_xform_pat(pat_nd, bound, flags);
      const auto pat_it2 = al_if(al_truthy(pchg), [&]() { return xaf_item_with_node(pat_it, pat_nd2); }, [&]() { return pat_it; });
      if (al_equal(xaf_sym_low(xaf_item_node(al_head(rest))), ":when") &&
        al_is_pair(al_tail(rest)) &&
        al_is_pair(al_tail(al_tail(rest)))) {
        const auto [chg1, g2] = xaf_xform_node(xaf_item_node(al_head(al_tail(rest))), b2, flags);
        const auto [chg2, bd2] = xaf_xform_items(al_tail(al_tail(rest)), b2, al_narrow<std::vector<AlVal>>(flags));
        const auto chg = al_or(pchg, [&]() -> AlVal { return al_or(chg1, [&]() -> AlVal { return chg2; }); });
        const auto ci2 = [&]() -> AlVal {
          if (al_truthy(chg)) {
            return xaf_item_with_node(
              ci,
              xaf_mk_list_node(
                al_cons(pat_it2, al_cons(al_head(rest), al_cons(xaf_item_with_node(al_head(al_tail(rest)), g2), bd2))),
                al_at_c<2>(cnd)
              )
            );
          } else {
            return ci;
          }
        }();
        return xaf_xform_match_cls(
          al_tail(cls),
          bound,
          flags,
          al_cons(ci2, acc),
          al_or(any_chg, [&]() -> AlVal { return chg; })
        );
      } else {
        const auto [chg0, bd2] = xaf_xform_items(rest, b2, al_narrow<std::vector<AlVal>>(flags));
        const auto chg = al_or(pchg, [&]() -> AlVal { return chg0; });
        const auto ci2 = al_if(al_truthy(chg), [&]() { return xaf_item_with_node(ci, xaf_mk_list_node(al_cons(pat_it2, bd2), al_at_c<2>(cnd))); }, [&]() { return ci; });
        return xaf_xform_match_cls(
          al_tail(cls),
          bound,
          flags,
          al_cons(ci2, acc),
          al_or(any_chg, [&]() -> AlVal { return chg; })
        );
      }
    } else {
      return xaf_xform_match_cls(al_tail(cls), bound, flags, al_cons(ci, acc), any_chg);
    }
  }
}

/// Orchestrate Tier 1 let-folding, iterative `let`/`let*` flattening, `->>` threading, and Tier 2 folding on let forms.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_let_form(auto nd, auto hn, auto bound, auto flags) {
  const auto items = al_at_c<1>(nd);
  const auto bnds_it = al_head(al_tail(items));
  const auto bnds_nd = xaf_item_node(bnds_it);
  const auto body = al_tail(al_tail(items));
  const auto is_star = al_equal(hn, "let*");
  if (!(al_eq(al_at_c<0>(bnds_nd), al_sym("list")))) {
    return std::make_tuple(nullptr, nd);
  } else {
    const auto [lt1_chg, lt1_nd] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_truthy(al_at_c<4>(flags)) && (!al_truthy(al_at_c<5>(flags))) && al_equal(hn, "let")) {
        return xaf_try_fold_let_t1(nd, bound, flags);
      } else {
        return std::make_tuple(nullptr, nd);
      }
    }();
    if (al_truthy(lt1_chg)) {
      return std::make_tuple(true, lt1_nd);
    } else {
      const auto [flat_chg, fnd] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_truthy(al_at_c<0>(flags)) &&
          (!(al_has(bound, "let*"))) &&
          (al_equal(hn, "let") || al_equal(hn, "let*"))) {
          return xaf_flatten_let_loop(nd, nullptr, nullptr, nullptr, bound);
        } else {
          return std::make_tuple(nullptr, nd);
        }
      }();
      const auto fitems = al_at_c<1>(fnd);
      const auto fhn = xaf_sym_low(xaf_item_node(al_head(fitems)));
      const auto fbnds_it = al_head(al_tail(fitems));
      const auto fbnds_nd = xaf_item_node(fbnds_it);
      const auto fbody = al_tail(al_tail(fitems));
      const auto fstar = al_equal(fhn, "let*");
      const auto [bchg, b2, nb] = xaf_xform_let_bnds(al_at_c<1>(fbnds_nd), bound, bound, fstar, flags, nullptr, nullptr);
      const auto [bdchg, bd2] = xaf_xform_items(fbody, nb, al_narrow<std::vector<AlVal>>(flags));
      const auto any1 = al_or(flat_chg, [&]() -> AlVal { return al_or(bchg, [&]() -> AlVal { return bdchg; }); });
      const auto cur = [&]() -> AlVal {
        if (al_truthy(any1)) {
          return xaf_mk_list_node(
            al_cons(al_head(fitems), al_cons(xaf_item_with_node(
              fbnds_it,
              al_if(al_truthy(bchg), [&]() { return xaf_mk_list_node(b2, al_at_c<2>(fbnds_nd)); }, [&]() { return fbnds_nd; })
            ), bd2)),
            al_at_c<2>(fnd)
          );
        } else {
          return nd;
        }
      }();
      const auto [flat2, fnd2] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_truthy(bdchg) &&
          al_truthy(al_at_c<0>(flags)) &&
          (!(al_has(bound, "let*"))) &&
          (al_equal(fhn, "let") || al_equal(fhn, "let*"))) {
          return xaf_flatten_let_loop(cur, nullptr, nullptr, nullptr, bound);
        } else {
          return std::make_tuple(nullptr, cur);
        }
      }();
      const auto any2 = al_or(any1, [&]() -> AlVal { return flat2; });
      const auto c2items = al_at_c<1>(fnd2);
      const auto c2hn = xaf_sym_low(xaf_item_node(al_head(c2items)));
      const auto c2bnds = xaf_item_node(al_head(al_tail(c2items)));
      const auto c2body = al_tail(al_tail(c2items));
      const auto [res_chg, res_nd] = [&]() -> std::tuple<AlVal, AlVal> {
        if (al_truthy(al_at_c<1>(flags)) &&
          al_equal(c2hn, "let*") &&
          al_is_pair(c2body) &&
          al_is_null(al_tail(c2body)) &&
          al_eq(al_at_c<0>(c2bnds), al_sym("list"))) {
          const auto [tchg, tnd] = xaf_try_thread_letstar(
            al_head(c2items),
            al_head(al_tail(c2items)),
            al_head(c2body),
            al_at_c<2>(fnd2),
            bound
          );
          if (al_truthy(tchg)) {
            return std::make_tuple(true, tnd);
          } else {
            return std::make_tuple(any2, fnd2);
          }
        } else {
          return std::make_tuple(any2, fnd2);
        }
      }();
      if (al_truthy(al_at_c<4>(flags)) && (!al_truthy(al_at_c<5>(flags)))) {
        const auto [m2chg, m2nd] = xaf_try_fold_t2(res_nd, bound, nullptr);
        if (al_truthy(m2chg)) {
          return std::make_tuple(true, m2nd);
        } else {
          return std::make_tuple(res_chg, res_nd);
        }
      } else {
        return std::make_tuple(res_chg, res_nd);
      }
    }
  }
}

/// Orchestrate then-guard `and` folding, else-if `cond` flattening, and Tier 1/Tier 2 folding on `if` forms.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_if_form(auto nd, auto bound, auto flags) {
  const auto items = al_at_c<1>(nd);
  const auto [achg, a2] = xaf_xform_items(
    al_tail(items),
    al_narrow<AlMap>(bound),
    al_narrow<std::vector<AlVal>>(flags)
  );
  const auto cur = al_if(al_truthy(achg), [&]() { return xaf_mk_list_node(al_cons(al_head(items), a2), al_at_c<2>(nd)); }, [&]() { return nd; });
  const auto [gchg, gnd] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_truthy(al_at_c<3>(flags))) {
      return xaf_try_then_guard(cur, bound);
    } else {
      return std::make_tuple(nullptr, cur);
    }
  }();
  const auto cur2 = al_if(al_truthy(gchg), [&]() { return gnd; }, [&]() { return cur; });
  const auto [cchg, cnd] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_truthy(al_at_c<2>(flags))) {
      return xaf_try_elseif_to_cond(cur2, bound);
    } else {
      return std::make_tuple(nullptr, cur2);
    }
  }();
  const auto cur3 = al_if(al_truthy(cchg), [&]() { return cnd; }, [&]() { return cur2; });
  const auto any1 = al_or(achg, [&]() -> AlVal { return al_or(gchg, [&]() -> AlVal { return cchg; }); });
  if ((!al_truthy(al_at_c<4>(flags))) || al_truthy(al_at_c<5>(flags))) {
    return std::make_tuple(any1, cur3);
  } else {
    const auto [t1chg, t1nd] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_equal(xaf_list_head_low(cur3), "if")) {
        return xaf_try_fold_if_t1(cur3, bound);
      } else {
        return std::make_tuple(nullptr, cur3);
      }
    }();
    if (al_truthy(t1chg)) {
      return std::make_tuple(true, t1nd);
    } else {
      const auto [t2chg, t2nd] = xaf_try_fold_t2(cur3, bound, nullptr);
      if (al_truthy(t2chg)) {
        return std::make_tuple(true, t2nd);
      } else {
        return std::make_tuple(any1, cur3);
      }
    }
  }
}

/// Partition optional `-> RetType` and `!cap` annotations from a function definition's body items.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_skip_defun_header(auto rest) {
  const auto h1 = [&]() -> AlVal {
    if (al_is_pair(rest) &&
      al_equal(xaf_sym_low(xaf_item_node(al_head(rest))), "->") &&
      al_is_pair(al_tail(rest)) &&
      al_is_pair(al_tail(al_tail(rest)))) {
      return al_list(al_head(rest), al_head(al_tail(rest)));
    } else {
      return nullptr;
    }
  }();
  const auto r1 = al_if(al_list_empty(h1), [&]() { return rest; }, [&]() { return al_tail(al_tail(rest)); });
  const auto c0 = al_if((al_is_pair(r1) && al_is_pair(al_tail(r1))), [&]() { return xaf_item_node(al_head(r1)); }, [&]() { return nullptr; });
  const auto is_cap = al_and(
    (!al_is_null(c0)),
    [&]() -> AlVal {
      return al_or(
        al_and(
          xaf_is_sym_node(c0),
          [&]() -> AlVal {
            return ((al_len(al_at_c<2>(c0)) > int64_t{0}) && (al_at_c<0>(al_at_c<2>(c0)) == int64_t{33}));
          }
        ),
        [&]() -> AlVal {
          return al_and(
            al_eq(al_at_c<0>(c0), al_sym("list")),
            [&]() -> AlVal {
              return al_and(
                al_is_pair(al_at_c<1>(c0)),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto s = xaf_sym_low(xaf_item_node(al_head(al_at_c<1>(c0))));
                    return ((!al_is_null(s)) && (al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{33}));
                  }();
                }
              );
            }
          );
        }
      );
    }
  );
  if (al_truthy(is_cap)) {
    return std::make_tuple(xaf_append(h1, al_list(al_head(r1))), al_tail(r1));
  } else {
    return std::make_tuple(h1, r1);
  }
}

/// Partition an optional `-> RetType` return-type annotation from a `lambda` body list.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_skip_lambda_header(auto rest) {
  if (al_is_pair(rest) &&
    al_equal(xaf_sym_low(xaf_item_node(al_head(rest))), "->") &&
    al_is_pair(al_tail(rest)) &&
    al_is_pair(al_tail(al_tail(rest)))) {
    return std::make_tuple(al_list(al_head(rest), al_head(al_tail(rest))), al_tail(al_tail(rest)));
  } else {
    return std::make_tuple(nullptr, rest);
  }
}

/// Separate leading `requires`/`ensures`/`decreases`/`invariant` contracts so formatting does not rewrite them.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_skip_defun_contracts(auto rest, auto acc) {
  if (al_is_pair(rest) && al_is_pair(al_tail(rest))) {
    const auto hn = xaf_list_head_low(xaf_item_node(al_head(rest)));
    if (al_equal(hn, "requires") ||
      al_equal(hn, "ensures") ||
      al_equal(hn, "decreases") ||
      al_equal(hn, "invariant")) {
      return xaf_skip_defun_contracts(al_tail(rest), al_cons(al_head(rest), acc));
    } else {
      return std::make_tuple(al_reverse(acc), rest);
    }
  } else {
    return std::make_tuple(al_reverse(acc), rest);
  }
}

/// Transform parameter and return type annotations inside a bodyless trait method declaration.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_trait_method_decl(auto nd, auto bound, auto flags) {
  const auto xs = al_at_c<1>(nd);
  if (al_is_null(al_tail(xs)) ||
    (!(al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(xs)))), al_sym("list"))))) {
    return std::make_tuple(nullptr, nd);
  } else {
    const auto [pchg, ps2] = xaf_xform_typed_binders_node(xaf_item_node(al_head(al_tail(xs))), bound, flags);
    const auto [hchg, rest2] = xaf_xform_ret_hdr(al_tail(al_tail(xs)), bound, flags);
    return xaf_ret_list_if(
      al_or(pchg, [&]() -> AlVal { return hchg; }),
      al_cons(al_head(xs), al_cons(al_if(al_truthy(pchg), [&]() { return xaf_item_with_node(al_head(al_tail(xs)), ps2); }, [&]() { return al_head(al_tail(xs)); }), rest2)),
      al_at_c<2>(nd),
      nd
    );
  }
}

/// Transform member definitions (`def`, `def-`, `defun`, `defun-local`) and bodyless `trait` method type
/// signatures while leaving `impl` non-def forms untouched.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_trait_members(auto items, auto is_trait, auto bound, auto flags, auto acc, auto any_chg) {
  if (al_is_null(items)) {
    return std::make_tuple(any_chg, al_reverse(acc));
  } else {
    const auto it = al_head(items);
    const auto nd = xaf_item_node(it);
    const auto xs = al_if((al_eq(al_at_c<0>(nd), al_sym("list")) && al_is_pair(al_at_c<1>(nd))), [&]() { return al_at_c<1>(nd); }, [&]() { return nullptr; });
    const auto defp = al_and(
      (!al_is_null(xs)),
      [&]() -> AlVal {
        return al_and(
          xaf_defun_head_p(xaf_sym_low(xaf_item_node(al_head(xs)))),
          [&]() -> AlVal {
            return al_and(
              (xaf_list_len(xs) >= int64_t{4}),
              [&]() -> AlVal {
                return xaf_param_spec_node_p(xaf_item_node(al_nth(int64_t{2}, xs)));
              }
            );
          }
        );
      }
    );
    if (al_truthy(xaf_t15_assoc_entry_p(nd))) {
      return xaf_xform_trait_members(
        al_tail(items),
        is_trait,
        bound,
        flags,
        al_cons(it, acc),
        any_chg
      );
    } else if (al_truthy(defp)) {
      const auto [chg, nd2] = xaf_xform_node(nd, bound, flags);
      const auto it2 = al_if(al_truthy(chg), [&]() { return xaf_item_with_node(it, nd2); }, [&]() { return it; });
      return xaf_xform_trait_members(
        al_tail(items),
        is_trait,
        bound,
        flags,
        al_cons(it2, acc),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    } else if (al_truthy(is_trait) && (!al_is_null(xs))) {
      const auto [chg, nd2] = xaf_xform_trait_method_decl(nd, bound, flags);
      const auto it2 = al_if(al_truthy(chg), [&]() { return xaf_item_with_node(it, nd2); }, [&]() { return it; });
      return xaf_xform_trait_members(
        al_tail(items),
        is_trait,
        bound,
        flags,
        al_cons(it2, acc),
        al_or(any_chg, [&]() -> AlVal { return chg; })
      );
    } else {
      return xaf_xform_trait_members(
        al_tail(items),
        is_trait,
        bound,
        flags,
        al_cons(it, acc),
        any_chg
      );
    }
  }
}

/// Declaration-level handler for `(trait (C a) [:super ...] ...)` and `(impl [<constraints>] (C T) ...)`:
/// never rewrite or fold the form itself, its header, or a bodyless method declaration; only descend into member bodies.
// local
[[nodiscard]] AlVal xaf_xform_trait_impl_form(auto nd, auto hn, auto items, auto bound, auto flags) {
  const auto [hdr, members] = xaf_split_trait_impl_hdr(al_narrow<std::string>(hn), al_tail(items));
  const auto h0 = xaf_item_node(al_head(hdr));
  const auto b0 = [&]() -> AlVal {
    if (al_equal(hn, "trait") &&
      al_eq(al_at_c<0>(h0), al_sym("list")) &&
      al_is_pair(al_at_c<1>(h0)) &&
      al_is_pair(al_tail(al_at_c<1>(h0)))) {
      return al_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(
        al_tail(al_at_c<1>(h0)),
        al_map_get_or(bound, "__xaf_fn_tparams__", AlMap{})
      ));
    } else if (al_equal(hn, "impl") &&
      al_is_pair(al_tail(hdr)) &&
      al_eq(al_at_c<0>(h0), al_sym("list")) &&
      al_is_pair(al_at_c<1>(h0))) {
      return al_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(
        al_at_c<1>(h0),
        al_map_get_or(bound, "__xaf_fn_tparams__", AlMap{})
      ));
    } else {
      return bound;
    }
  }();
  const auto [chg, ms] = xaf_xform_trait_members(
    members,
    al_equal(hn, "trait"),
    b0,
    al_if(al_truthy(xaf_t15_no_fold_trait_impl_p(hn, hdr, members)), [&]() { return xaf_t15_flags_no_fold(flags); }, [&]() { return flags; }),
    nullptr,
    nullptr
  );
  return xaf_ret_list_if(
    al_or(chg, [&]() -> AlVal { return xaf_t18b_trait_hdr_change_p(hdr, bound); }),
    al_cons(al_head(items), xaf_append(hdr, ms)),
    al_at_c<2>(nd),
    nd
  );
}

/// Top-level CST node transformer; folds discovered templates in preorder before descending.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_node(auto nd, auto bound, auto flags) {
  if (al_truthy(al_at_c<5>(flags)) &&
    al_eq(al_at_c<0>(nd), al_sym("list")) &&
    al_is_pair(al_at_c<1>(nd))) {
    const auto head = xaf_item_node(al_head(al_at_c<1>(nd)));
    const auto name = xaf_sym_low(head);
    if (al_is_null(name) ||
      al_truthy(xaf_disc_skip_form_p(name, bound)) ||
      al_truthy(xaf_t2_bad_tmpl_head_p(head))) {
      return xaf_xform_node_inner(nd, bound, flags);
    } else {
      const auto [folded, result] = xaf_try_fold_t2(nd, bound, true);
      if (al_truthy(folded)) {
        return std::make_tuple(true, result);
      } else {
        return xaf_xform_node_inner(nd, bound, flags);
      }
    }
  } else {
    return xaf_xform_node_inner(nd, bound, flags);
  }
}

/// Check whether a head symbol belongs to the skip-untouched special/declaration forms (fast first-byte dispatch).
// local
[[nodiscard]] bool xaf_skip_head_p(std::string hn, int64_t c0) {
  const auto xar_case_k = c0;
  switch (al_int(xar_case_k)) {
    case int64_t{113}:
    {
      return (al_equal(hn, "quote") || al_equal(hn, "quasiquote"));
    }
    case int64_t{117}:
    {
      return (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing"));
    }
    case int64_t{100}:
    {
      return al_equal(hn, "defmacro");
    }
    case int64_t{95}:
    {
      return al_equal(hn, "__xa_vec_lit");
    }
    case int64_t{101}:
    {
      return (al_equal(hn, "export") || al_equal(hn, "extern-c") || al_equal(hn, "export-c"));
    }
    case int64_t{105}:
    {
      return al_equal(hn, "import");
    }
    case int64_t{108}:
    {
      return al_equal(hn, "law");
    }
    case int64_t{98}:
    {
      return al_equal(hn, "bidi-law");
    }
    case int64_t{118}:
    {
      return al_equal(hn, "verify-theorem");
    }
    default: {
      return false;
    }
  }
}

/// Transform a normal function-call list node, skipping head inspection and `xaf-finish-list-node` in standard mode.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_call_default(auto nd, auto items, auto bound, auto flags) {
  if ((!al_truthy(al_at_c<4>(flags))) &&
    (!(al_eq(al_at_c<0>(xaf_item_node(al_head(items))), al_sym("list"))))) {
    const auto [chg, xs2] = xaf_xform_items(
      al_tail(items),
      al_narrow<AlMap>(bound),
      al_narrow<std::vector<AlVal>>(flags)
    );
    if (al_truthy(chg)) {
      return std::make_tuple(true, xaf_mk_list_node(al_cons(al_head(items), xs2), al_at_c<2>(nd)));
    } else {
      return std::make_tuple(nullptr, nd);
    }
  } else {
    const auto [chg, xs2] = xaf_xform_items(
      al_narrow<std::vector<std::vector<AlVal>>>(items),
      al_narrow<AlMap>(bound),
      al_narrow<std::vector<AlVal>>(flags)
    );
    return xaf_finish_list_node(chg, xs2, al_at_c<2>(nd), nd, bound, flags);
  }
}

/// Recognize a `def` or `lambda` parameter-list node: a parenthesized list, `nil`, or a bare rest symbol.
// local
[[nodiscard]] AlVal xaf_param_spec_node_p(auto nd) {
  return al_or(al_eq(al_at_c<0>(nd), al_sym("list")), [&]() -> AlVal { return xaf_is_sym_node(nd); });
}

/// Extend `bmap` with all parameter names from a list, empty `nil`, or bare rest-symbol parameter spec.
// local
[[nodiscard]] AlVal xaf_bind_param_spec(auto nd, auto bmap) {
  if (al_eq(al_at_c<0>(nd), al_sym("list"))) {
    return xaf_bind_params_map(al_at_c<1>(nd), bmap);
  } else if (al_truthy(xaf_is_sym_node(nd))) {
    const auto s = al_at_c<2>(nd);
    if (al_equal(s, "nil")) {
      return bmap;
    } else {
      return al_put(bmap, s, true);
    }
  } else {
    return bmap;
  }
}

/// Transform a `def`/`def-`/`defun`/`defun-local` parameter types, return type, and body after binding tparams/params.
// local
[[nodiscard]] AlVal xaf_xform_defun_form(auto nd, auto items, auto bound, auto flags) {
  const auto hdr_nd = xaf_item_node(al_head(al_tail(items)));
  const auto p_it = al_nth(int64_t{2}, items);
  const auto p_nd = xaf_item_node(p_it);
  const auto b1 = [&]() -> AlVal {
    if (al_eq(al_at_c<0>(hdr_nd), al_sym("list")) &&
      al_is_pair(al_at_c<1>(hdr_nd)) &&
      al_is_pair(al_tail(al_at_c<1>(hdr_nd)))) {
      return al_put(bound, "__xaf_fn_tparams__", xaf_bind_tparams_map(
        al_tail(al_at_c<1>(hdr_nd)),
        al_map_get_or(bound, "__xaf_fn_tparams__", AlMap{})
      ));
    } else {
      return bound;
    }
  }();
  const auto b2 = xaf_bind_param_spec(p_nd, b1);
  const auto [wchg, hdr_nd2] = xaf_t15_xform_where_hdr(hdr_nd, bound);
  const auto [pchg, p_nd2] = xaf_xform_typed_binders_node(p_nd, b1, flags);
  const auto [hdr, rest1] = xaf_skip_defun_header(al_tail(al_tail(al_tail(items))));
  const auto [hchg, hdr2] = xaf_xform_ret_hdr(hdr, b1, flags);
  const auto [ctrs, body] = xaf_skip_defun_contracts(rest1, nullptr);
  const auto [bchg, body2] = xaf_xform_items(body, b2, al_narrow<std::vector<AlVal>>(flags));
  return xaf_ret_list_if(
    al_or(
      wchg,
      [&]() -> AlVal {
        return al_or(pchg, [&]() -> AlVal { return al_or(hchg, [&]() -> AlVal { return bchg; }); });
      }
    ),
    al_cons(al_head(items), al_cons(al_if(al_truthy(wchg), [&]() { return xaf_item_with_node(al_head(al_tail(items)), hdr_nd2); }, [&]() { return al_head(al_tail(items)); }), al_cons(al_if(al_truthy(pchg), [&]() { return xaf_item_with_node(p_it, p_nd2); }, [&]() { return p_it; }), xaf_append(
      xaf_tag_t12_ret_hdr(hdr2, al_get(b1, "__xaf_types__")),
      xaf_append(ctrs, body2)
    )))),
    al_at_c<2>(nd),
    nd
  );
}

/// Transform a `(module name ...)` body with module-scoped macros, types, and optional fold context.
// local
[[nodiscard]] AlVal xaf_xform_module_form(auto nd, auto items, auto bound, auto flags) {
  const auto modn = xaf_sym_low(xaf_item_node(al_head(al_tail(items))));
  const auto mmacs = xaf_collect_mod_macs(al_tail(al_tail(items)), nullptr);
  const auto mtypes = al_get(bound, "__xaf_mtypes__");
  const auto mb00 = xaf_add_mac_names(nullptr, mmacs, bound);
  const auto mb0 = al_if(((!al_is_null(modn)) && (!al_is_null(mtypes)) && al_has(mtypes, modn)), [&]() { return al_put(mb00, "__xaf_types__", al_get(mtypes, modn)); }, [&]() { return mb00; });
  if (al_truthy(al_at_c<4>(flags))) {
    const auto mmods = al_get(bound, "__xaf_mmods__");
    const auto mexports = al_get(bound, "__xaf_mexports__");
    const auto ftd = al_get(bound, "__xaf_file_topdefs__");
    const auto mfctx = xaf_build_fold_ctx_init(al_tail(al_tail(items)), true, ftd);
    const auto maconf = xaf_collect_alias_conflicts(al_tail(al_tail(items)), mmods, AlMap{});
    const auto mb = al_put(mb0, "__xaf_fold_ctx__", mfctx);
    const auto [chg, b2] = xaf_xform_scope_items(
      al_tail(al_tail(items)),
      mb,
      flags,
      mmods,
      mexports,
      maconf,
      nullptr,
      nullptr
    );
    return xaf_ret_list_if(
      chg,
      al_cons(al_head(items), al_cons(al_head(al_tail(items)), b2)),
      al_at_c<2>(nd),
      nd
    );
  } else {
    const auto [chg, b2] = xaf_xform_decl_items(al_tail(al_tail(items)), mb0, flags, nullptr, nullptr);
    return xaf_ret_list_if(
      chg,
      al_cons(al_head(items), al_cons(al_head(al_tail(items)), b2)),
      al_at_c<2>(nd),
      nd
    );
  }
}

/// Transform a `(mv-let ...)` or `(bind ...)` form, formatting typed binders and extending bound for the body.
// local
[[nodiscard]] AlVal xaf_xform_mvlet_form(auto nd, auto items, auto bound, auto flags) {
  const auto v_it = al_head(al_tail(items));
  const auto v_nd = xaf_item_node(v_it);
  const auto b2 = xaf_bind_params_map(al_at_c<1>(v_nd), bound);
  const auto [vchg, v_nd2] = xaf_xform_typed_binders_node(v_nd, bound, flags);
  const auto [chg1, p2] = xaf_xform_node(xaf_item_node(al_nth(int64_t{2}, items)), bound, flags);
  const auto [chg2, bd2] = xaf_xform_items(
    al_tail(al_tail(al_tail(items))),
    b2,
    al_narrow<std::vector<AlVal>>(flags)
  );
  return xaf_finish_list_node(
    al_or(vchg, [&]() -> AlVal { return al_or(chg1, [&]() -> AlVal { return chg2; }); }),
    al_cons(al_head(items), al_cons(al_if(al_truthy(vchg), [&]() { return xaf_item_with_node(v_it, v_nd2); }, [&]() { return v_it; }), al_cons(al_if(al_truthy(chg1), [&]() { return xaf_item_with_node(al_nth(int64_t{2}, items), p2); }, [&]() { return al_nth(int64_t{2}, items); }), bd2))),
    al_at_c<2>(nd),
    nd,
    bound,
    flags
  );
}

/// Dispatch lexical-scope-aware AST transformations across all Alien special forms and function calls.
[[nodiscard]] std::tuple<AlVal, AlVal> xaf_xform_node_inner(auto nd, auto bound, auto flags) {
  const auto k = al_at_c<0>(nd);
  if (!(al_eq(k, al_sym("list")))) {
    return std::make_tuple(nullptr, nd);
  } else {
    const auto items = al_at_c<1>(nd);
    if (al_is_null(items)) {
      return std::make_tuple(nullptr, nd);
    } else {
      const auto hn = xaf_sym_low(xaf_item_node(al_head(items)));
      if (al_is_null(hn) || (al_len(hn) == int64_t{0})) {
        return xaf_xform_call_default(nd, items, bound, flags);
      } else {
        const auto c0 = al_at_c<0>(hn);
        if (xaf_skip_head_p(hn, c0) ||
          al_truthy(xaf_is_user_mac_p(hn, bound)) ||
          (al_truthy(al_at_c<4>(flags)) &&
            (al_equal(hn, "requires") ||
              al_equal(hn, "ensures") ||
              al_equal(hn, "decreases") ||
              al_equal(hn, "invariant") ||
              al_truthy(xaf_is_t1_active_head_p(hn, bound))))) {
          return std::make_tuple(nullptr, nd);
        } else {
          const auto xar_case_k = c0;
          if (al_is_int(xar_case_k)) {
            switch (al_int(xar_case_k)) {
              case int64_t{100}:
              {
                if (al_truthy(xaf_defun_head_p(hn)) &&
                  (xaf_list_len(items) >= int64_t{4}) &&
                  al_truthy(xaf_param_spec_node_p(xaf_item_node(al_nth(int64_t{2}, items))))) {
                  return xaf_xform_defun_form(nd, items, bound, flags);
                } else if (al_equal(hn, "defstruct")) {
                  if (xaf_decl_shadowed_p(hn, al_narrow<AlMap>(bound))) {
                    return std::make_tuple(nullptr, nd);
                  } else {
                    return xaf_xform_struct_form(nd, items, bound, flags);
                  }
                } else if (al_equal(hn, "data")) {
                  if (xaf_decl_shadowed_p(hn, al_narrow<AlMap>(bound))) {
                    return std::make_tuple(nullptr, nd);
                  } else {
                    return xaf_xform_data_form(nd, items, bound, flags);
                  }
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              case int64_t{110}:
              {
                if (al_equal(hn, "newtype")) {
                  if (xaf_decl_shadowed_p(hn, al_narrow<AlMap>(bound))) {
                    return std::make_tuple(nullptr, nd);
                  } else {
                    return xaf_t21a_xform_newtype(nd, items, bound, flags);
                  }
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              case int64_t{115}:
              {
                if (al_equal(hn, "struct")) {
                  if (xaf_decl_shadowed_p(hn, al_narrow<AlMap>(bound))) {
                    return std::make_tuple(nullptr, nd);
                  } else {
                    return xaf_xform_struct_form(nd, items, bound, flags);
                  }
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              case int64_t{109}:
              {
                if (al_equal(hn, "module") && (xaf_list_len(items) >= int64_t{3})) {
                  return xaf_xform_module_form(nd, items, bound, flags);
                } else if (al_equal(hn, "mv-let") &&
                  (xaf_list_len(items) >= int64_t{4}) &&
                  al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
                  return xaf_xform_mvlet_form(nd, items, bound, flags);
                } else if (al_equal(hn, "match") && (xaf_list_len(items) >= int64_t{2})) {
                  const auto [chg1, s2] = xaf_xform_node(xaf_item_node(al_head(al_tail(items))), bound, flags);
                  const auto [chg2, c2] = xaf_xform_match_cls(al_tail(al_tail(items)), bound, flags, nullptr, nullptr);
                  return xaf_finish_list_node(
                    al_or(chg1, [&]() -> AlVal { return chg2; }),
                    al_cons(al_head(items), al_cons(xaf_item_with_node(al_head(al_tail(items)), s2), c2)),
                    al_at_c<2>(nd),
                    nd,
                    bound,
                    flags
                  );
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              case int64_t{108}:
              {
                if ((al_equal(hn, "let") || al_equal(hn, "let*")) && (xaf_list_len(items) >= int64_t{3})) {
                  return xaf_xform_let_form(nd, hn, bound, flags);
                } else if (al_equal(hn, "lambda") &&
                  (xaf_list_len(items) >= int64_t{3}) &&
                  al_truthy(xaf_param_spec_node_p(xaf_item_node(al_head(al_tail(items)))))) {
                  const auto p_it = al_head(al_tail(items));
                  const auto p_nd = xaf_item_node(p_it);
                  const auto b2 = xaf_bind_param_spec(p_nd, bound);
                  const auto [pchg, p_nd2] = xaf_xform_typed_binders_node(p_nd, bound, flags);
                  const auto [lhdr, lbody] = xaf_skip_lambda_header(al_tail(al_tail(items)));
                  const auto [hchg, lhdr2] = xaf_xform_ret_hdr(lhdr, bound, flags);
                  const auto [chg, bd2] = xaf_xform_items(lbody, b2, al_narrow<std::vector<AlVal>>(flags));
                  const auto any = al_or(pchg, [&]() -> AlVal { return al_or(hchg, [&]() -> AlVal { return chg; }); });
                  return xaf_finish_list_node(
                    any,
                    al_cons(al_head(items), al_cons(al_if(al_truthy(pchg), [&]() { return xaf_item_with_node(p_it, p_nd2); }, [&]() { return p_it; }), xaf_append(
                      al_if(al_truthy(any), [&]() { return xaf_tag_t12_ret_hdr(lhdr2, al_get(bound, "__xaf_types__")); }, [&]() { return lhdr2; }),
                      bd2
                    ))),
                    al_at_c<2>(nd),
                    nd,
                    bound,
                    flags
                  );
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              case int64_t{112}:
              {
                if (al_equal(hn, "pack-dyn")) {
                  return xaf_t18b_xform_pack(nd, items, bound, flags);
                } else if (al_equal(hn, "par-let") && (xaf_list_len(items) >= int64_t{3})) {
                  return xaf_xform_let_form(nd, hn, bound, flags);
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              case int64_t{98}:
              {
                if (al_equal(hn, "bind") &&
                  (xaf_list_len(items) >= int64_t{4}) &&
                  al_eq(al_at_c<0>(xaf_item_node(al_head(al_tail(items)))), al_sym("list"))) {
                  return xaf_xform_mvlet_form(nd, items, bound, flags);
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              case int64_t{105}:
              {
                if (al_equal(hn, "if")) {
                  return xaf_xform_if_form(nd, bound, flags);
                } else if (al_equal(hn, "if-some") || al_equal(hn, "if-match")) {
                  return xaf_t18_xform_form(nd, hn, items, bound, flags);
                } else if (al_equal(hn, "impl") &&
                  al_is_null(al_get(bound, hn)) &&
                  (xaf_list_len(items) >= int64_t{2})) {
                  return xaf_xform_trait_impl_form(nd, hn, items, bound, flags);
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              case int64_t{119}:
              {
                if (al_equal(hn, "when-some") || al_equal(hn, "when-match")) {
                  return xaf_t18_xform_form(nd, hn, items, bound, flags);
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              case int64_t{116}:
              {
                if (al_equal(hn, "trait") &&
                  al_is_null(al_get(bound, hn)) &&
                  (xaf_list_len(items) >= int64_t{2})) {
                  return xaf_xform_trait_impl_form(nd, hn, items, bound, flags);
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              case int64_t{99}:
              {
                if (al_equal(hn, "cond")) {
                  const auto [chg, cls2] = xaf_xform_clauses(
                    false,
                    al_tail(items),
                    al_narrow<AlMap>(bound),
                    al_narrow<std::vector<AlVal>>(flags),
                    {},
                    false
                  );
                  return xaf_finish_list_node(
                    chg,
                    al_cons(al_head(items), cls2),
                    al_at_c<2>(nd),
                    nd,
                    bound,
                    flags
                  );
                } else if (al_equal(hn, "case") && (xaf_list_len(items) >= int64_t{2})) {
                  const auto [chg1, k2] = xaf_xform_node(xaf_item_node(al_head(al_tail(items))), bound, flags);
                  const auto [chg2, c2] = xaf_xform_clauses(
                    true,
                    al_tail(al_tail(items)),
                    al_narrow<AlMap>(bound),
                    al_narrow<std::vector<AlVal>>(flags),
                    {},
                    false
                  );
                  return xaf_finish_list_node(
                    al_or(chg1, [&]() -> AlVal { return chg2; }),
                    al_cons(al_head(items), al_cons(xaf_item_with_node(al_head(al_tail(items)), k2), c2)),
                    al_at_c<2>(nd),
                    nd,
                    bound,
                    flags
                  );
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              case int64_t{114}:
              {
                if (al_equal(hn, "recv-match")) {
                  const auto [chg, c2] = xaf_xform_match_cls(al_tail(items), bound, flags, nullptr, nullptr);
                  return xaf_finish_list_node(chg, al_cons(al_head(items), c2), al_at_c<2>(nd), nd, bound, flags);
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              case int64_t{45}:
              {
                if (al_equal(hn, "->>") && al_is_pair(al_tail(items))) {
                  const auto [chg1, init2] = xaf_xform_node(xaf_item_node(al_head(al_tail(items))), bound, flags);
                  const auto [chg2, steps2] = xaf_xform_thread_steps(al_tail(al_tail(items)), bound, flags, nullptr, nullptr);
                  return xaf_finish_list_node(
                    al_or(chg1, [&]() -> AlVal { return chg2; }),
                    al_cons(al_head(items), al_cons(al_if(al_truthy(chg1), [&]() { return xaf_item_with_node(al_head(al_tail(items)), init2); }, [&]() { return al_head(al_tail(items)); }), steps2)),
                    al_at_c<2>(nd),
                    nd,
                    bound,
                    flags
                  );
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              case int64_t{97}:
              case int64_t{111}:
              {
                if (al_truthy(al_at_c<3>(flags)) &&
                  (al_equal(hn, "and") || al_equal(hn, "or")) &&
                  (!(al_has(bound, hn))) &&
                  al_is_pair(al_tail(items))) {
                  const auto [achg, a2] = xaf_xform_items(
                    al_tail(items),
                    al_narrow<AlMap>(bound),
                    al_narrow<std::vector<AlVal>>(flags)
                  );
                  const auto [fchg, flat_a, ftrail] = xaf_flatten_andor_items(a2, hn, nullptr, nullptr, al_at_c<2>(nd), nullptr);
                  return xaf_finish_list_node(
                    al_or(achg, [&]() -> AlVal { return fchg; }),
                    al_cons(al_head(items), flat_a),
                    ftrail,
                    nd,
                    bound,
                    flags
                  );
                } else {
                  return xaf_xform_call_default(nd, items, bound, flags);
                }
              }
              default: break;
            }
          }
          return xaf_xform_call_default(nd, items, bound, flags);
        }
      }
    }
  }
}

/// Splice nested same-operator `(and ...)` or `(or ...)` children while preserving comments and skipping 0-arg forms.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xaf_flatten_andor_items(auto items, auto op, auto acc, auto acc_trail, auto orig_trail, auto chg) {
  if (al_is_null(items)) {
    return std::make_tuple(chg, al_reverse(acc), xaf_append(acc_trail, orig_trail));
  } else {
    const auto it = al_head(items);
    const auto nd = xaf_item_node(it);
    if (al_equal(xaf_list_head_low(nd), op) && al_is_pair(al_tail(al_at_c<1>(nd)))) {
      const auto cargs = al_tail(al_at_c<1>(nd));
      const auto lead = xaf_append(
        xaf_strip_blank_triv(xaf_item_triv(it), nullptr),
        xaf_item_extra_cmts(al_head(al_at_c<1>(nd)))
      );
      const auto eol = xaf_item_eol(it);
      const auto cargs2 = al_if(al_is_null(lead), [&]() { return cargs; }, [&]() { return al_cons(xaf_prepend_triv_to_item(lead, al_head(cargs)), al_tail(cargs)); });
      const auto ctrail0 = xaf_strip_blank_triv(al_at_c<2>(nd), nullptr);
      const auto ctrail = al_if((al_len(eol) > int64_t{0}), [&]() { return xaf_append(ctrail0, al_list(al_cons(al_sym("cmt"), eol))); }, [&]() { return ctrail0; });
      const auto rem = al_tail(items);
      if (al_is_pair(rem) && (!al_is_null(ctrail))) {
        return xaf_flatten_andor_items(
          al_cons(xaf_prepend_triv_to_item(ctrail, al_head(rem)), al_tail(rem)),
          op,
          xaf_rev_append(cargs2, acc),
          acc_trail,
          orig_trail,
          true
        );
      } else {
        return xaf_flatten_andor_items(
          rem,
          op,
          xaf_rev_append(cargs2, acc),
          xaf_append(acc_trail, ctrail),
          orig_trail,
          true
        );
      }
    } else {
      return xaf_flatten_andor_items(
        al_tail(items),
        op,
        al_cons(it, acc),
        acc_trail,
        orig_trail,
        chg
      );
    }
  }
}

