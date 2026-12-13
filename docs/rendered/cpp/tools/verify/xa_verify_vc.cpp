// [Alien pure view (cpp) | 204 fns, 0 structs | 0 effectful]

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
template <typename K, typename C> inline AlVal al_assoc(const K&, const C&) { return nullptr; }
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
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

[[nodiscard]] AlVal xan_unify_list(auto ftys, auto aks, auto tp_set, auto bind);
[[nodiscard]] AlVal xan_lookup_struct_field_op(auto sym, auto sstr, auto sn, auto srec, auto fields, auto idx);
[[nodiscard]] AlVal xan_vc_eval_args_typed_loop(std::vector<AlVal> args, std::vector<AlVal> exp_ks, auto env, auto acc_brs, auto genv);
[[nodiscard]] AlVal xan_vc_eval_args_step_k(auto arg, auto ek, auto env, auto brs, auto genv, auto acc);
[[nodiscard]] AlVal xan_vc_rev_arg_brs(auto brs, auto acc);
[[nodiscard]] AlVal xan_vc_eval_args_step(auto arg, auto env, auto brs, auto genv, auto acc);
[[nodiscard]] AlVal xan_vc_append_arg_results(auto res_brs, auto prev_ids, auto prev_ks, auto acc);
[[nodiscard]] AlVal xan_vc_eval_cond(auto expr, auto env, auto st, auto genv);
[[nodiscard]] AlVal xan_vc_cond_and(auto args, auto env, auto tsts, auto fsts, auto genv);
[[nodiscard]] AlVal xan_vc_cond_or(auto args, auto env, auto tsts, auto fsts, auto genv);
[[nodiscard]] AlVal xan_vc_cond_over_env_sts(auto body, auto ests, auto genv, auto tacc, auto facc);
[[nodiscard]] AlVal xan_vc_cond_from_bool_brs(auto brs, auto tacc, auto facc);
[[nodiscard]] AlVal xan_vc_cond_cmp_brs(auto op, auto is_fx, auto brs, auto tacc, auto facc);
[[nodiscard]] AlVal xan_kind_decidable_eq_p(auto k, auto smap, auto dmap, auto seen);
[[nodiscard]] AlVal xan_vc_cond_equal_brs(auto brs, auto genv, auto tacc, auto facc);
[[nodiscard]] AlVal xan_vc_cond_eq_brs(auto brs, auto tacc, auto facc);
[[nodiscard]] AlVal xan_nonnull_validated_kind_p(auto k);
[[nodiscard]] AlVal xan_type_pred_op_p(auto op);
[[nodiscard]] bool xan_t15_rec_kind_p(auto k);
[[nodiscard]] AlVal xan_vc_cond_fixnump(auto brs, auto tacc, auto facc);
[[nodiscard]] AlVal xan_vc_cond_type_pred(auto op, auto brs, auto tacc, auto facc);
[[nodiscard]] AlVal xan_vc_cond_list_pred(auto op, auto brs, auto tacc, auto facc);
[[nodiscard]] AlVal xan_vc_eval_let_binds(auto binds, auto outer_env, auto ests, auto seq_p, auto genv);
[[nodiscard]] AlVal xan_vc_eval_one_bind(auto nm, auto rhs, auto want, auto outer_env, auto ests, auto seq_p, auto genv, auto acc);
[[nodiscard]] AlVal xan_vc_check_let_kinds(auto nm, auto want, auto brs);
[[nodiscard]] AlVal xan_vc_bind_results(auto nm, auto want, auto base_env, auto brs, auto acc);
[[nodiscard]] AlVal xan_vc_eval_progn(auto exprs, auto env, auto st, auto genv, auto exp_k);
[[nodiscard]] AlVal xan_vc_eval_progn_rest(auto exprs, auto env, auto brs, auto genv, auto exp_k, auto acc);
[[nodiscard]] AlVal xan_vc_known_const_loop(auto vid, auto hyps, auto lo, auto hi);
[[nodiscard]] AlVal xan_pats_any_wild_like_p(auto ps, auto vmap);
[[nodiscard]] AlVal xan_vc_match_adt_ctor(auto hd, auto pats, auto sv, auto sk, auto env, auto st, auto genv, auto trust_inv);
[[nodiscard]] AlVal xan_vc_tag_env(auto env, auto sts, auto acc);
[[nodiscard]] AlVal xan_vc_field_kinds(auto fspecs, auto smap, auto dmap, auto tp_bind, auto acc);
[[nodiscard]] AlVal xan_vc_alloc_adt_fields(auto pats, auto fks, auto st, auto acc);
[[nodiscard]] AlVal xan_vc_add_adt_sizeof_eq(auto sv_sz, auto fids, auto fks, auto st);
[[nodiscard]] AlVal xan_vc_sum_adt_sizes(auto fids, auto fks, auto st, auto lin_acc);
[[nodiscard]] AlVal xan_vc_match_subpats(auto pats, auto fids, auto fks, auto ests, auto fsts, auto genv, auto trust_inv);
[[nodiscard]] AlVal xan_vc_match_subpat_one(auto pat, auto fid, auto fk, auto ests, auto genv, auto trust_inv, auto macc, auto facc);
[[nodiscard]] AlVal xan_vc_match_or_alts(auto alts, auto sv, auto sk, auto env, auto rem_sts, auto genv, auto trust_inv, auto macc);
[[nodiscard]] AlVal xan_vc_match_or_step(auto pat, auto sv, auto sk, auto env, auto sts, auto genv, auto trust_inv, auto macc, auto facc);
[[nodiscard]] AlVal xan_vc_expand_adt_sts(auto sv, auto sk, auto sts, auto genv, auto acc);
[[nodiscard]] AlVal xan_pats_any_ctor_refut_p(auto ps, auto vmap, auto smap);
[[nodiscard]] AlVal xan_prescan_arg_or(auto k, auto alts, auto vmap, auto smap, auto marks);
[[nodiscard]] AlVal xan_prescan_ctor_args(auto cname, auto args, auto idx, auto vmap, auto smap, auto marks);
[[nodiscard]] AlVal xan_prescan_top_or(auto alts, auto sk, auto utd_adt_p, auto vmap, auto smap, auto marks);
[[nodiscard]] AlVal xan_st_event_list(auto sts, auto kind, auto tids, auto acc);
[[nodiscard]] AlVal xan_ev_ctor_term_p(auto sv, auto st);
[[nodiscard]] AlVal xan_ev_pats_flat_p(auto cls, auto vmap);
[[nodiscard]] AlVal xan_ev_match_kind(auto cls, auto vmap, auto st);
[[nodiscard]] AlVal xan_vc_eval_match_clauses_loop(auto cls, auto sv, auto sk, auto env, auto sts, auto cov_adts, auto genv, auto exp_k, auto acc_brs);
[[nodiscard]] AlVal xan_vc_match_arm_sts(auto pat, auto sv, auto sk, auto env, auto sts, auto genv, auto is_top, auto trust_inv, auto macc, auto facc);

/// Create the initial symbolic state with canonical boolean literal terms t (id 0), nil (id 1), and t != nil.
[[nodiscard]] AlVal xan_st_init() {
  const auto t0 = al_put(al_put(AlMap{}, int64_t{0}, std::vector<AlVal>{
    al_sym("app"),
    al_cons(al_sym("bool-lit"), true),
    nullptr,
    al_sym("bool"),
  }), int64_t{1}, std::vector<AlVal>{
    al_sym("app"),
    al_cons(al_sym("bool-lit"), nullptr),
    nullptr,
    al_sym("bool"),
  });
  const auto c0 = al_put(al_put(AlMap{}, "bool:t", int64_t{0}), "bool:nil", int64_t{1});
  return std::vector<AlVal>{
    int64_t{2},
    t0,
    c0,
    nullptr,
    nullptr,
    al_list(al_cons(int64_t{0}, int64_t{1})),
    int64_t{0},
    int64_t{0},
    nullptr,
    nullptr,
  };
}

/// Return the reserved symbolic term ID (0) representing boolean true.
[[nodiscard]] AlVal xan_st_true_id() {
  return int64_t{0};
}

/// Return the reserved symbolic term ID (1) representing boolean false/nil.
[[nodiscard]] AlVal xan_st_false_id() {
  return int64_t{1};
}

/// Return the path's trap-event log: (vec kind term-ids) entries for runtime checks that definitely executed.
[[nodiscard]] AlVal xan_st_evs(auto st) {
  return al_vec_get_or(st, int64_t{8}, nullptr);
}

/// Return the equivalence check-mode flag (non-nil: event sites must be justified by the log, never extend it).
[[nodiscard]] AlVal xan_st_mode(auto st) {
  return al_vec_get_or(st, int64_t{9}, nullptr);
}

/// Allocate a new uncached symbolic term ID with the given descriptor in the state.
[[nodiscard]] AlVal xan_st_alloc_fresh(auto st, auto desc) {
  const auto id = al_at_c<0>(st);
  return al_cons(id, std::vector<AlVal>{
    al_fx_add(id, int64_t{1}),
    al_put(al_at_c<1>(st), id, desc),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_at_c<5>(st),
    al_at_c<6>(st),
    al_at_c<7>(st),
    xan_st_evs(st),
    xan_st_mode(st),
  });
}

/// Hash-cons a deterministic symbolic term by string key so identical expressions share one term ID.
[[nodiscard]] AlVal xan_st_alloc_cached(auto st, auto key, auto desc) {
  const auto tc = al_at_c<2>(st);
  if (al_has(tc, key)) {
    return al_cons(al_get(tc, key), st);
  } else {
    const auto id = al_at_c<0>(st);
    return al_cons(id, std::vector<AlVal>{
      al_fx_add(id, int64_t{1}),
      al_put(al_at_c<1>(st), id, desc),
      al_put(tc, key, id),
      al_at_c<3>(st),
      al_at_c<4>(st),
      al_at_c<5>(st),
      al_at_c<6>(st),
      al_at_c<7>(st),
      xan_st_evs(st),
      xan_st_mode(st),
    });
  }
}

/// Conjoin a canonical linear inequality hypothesis (lin <= 0) onto a symbolic path state.
[[nodiscard]] AlVal xan_st_add_le(auto st, auto lin) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_cons(lin, al_at_c<3>(st)),
    al_at_c<4>(st),
    al_at_c<5>(st),
    al_at_c<6>(st),
    al_at_c<7>(st),
    xan_st_evs(st),
    xan_st_mode(st),
  };
}

/// Conjoin an exact integer equality (lin = 0) as both lin <= 0 and -lin <= 0.
[[nodiscard]] AlVal xan_st_add_eq_int(auto st, auto lin) {
  return xan_st_add_le(xan_st_add_le(st, lin), xan_lin_neg(lin));
}

/// Record a term equality hypothesis (t1 = t2), also adding linear equalities when both terms are integers.
[[nodiscard]] AlVal xan_st_add_teq(auto st, auto t1, auto t2) {
  if (t1 == t2) {
    return st;
  } else {
    const auto s1 = std::vector<AlVal>{
      al_at_c<0>(st),
      al_at_c<1>(st),
      al_at_c<2>(st),
      al_at_c<3>(st),
      al_cons(al_cons(t1, t2), al_at_c<4>(st)),
      al_at_c<5>(st),
      al_at_c<6>(st),
      al_at_c<7>(st),
      xan_st_evs(st),
      xan_st_mode(st),
    };
    const auto terms = al_at_c<1>(s1);
    if (al_truthy(xan_term_is_int_p(t1, terms)) && al_truthy(xan_term_is_int_p(t2, terms))) {
      return xan_st_add_eq_int(s1, xan_lin_diff(t1, t2));
    } else {
      return s1;
    }
  }
}

/// Record a term disequality hypothesis (t1 != t2) onto a symbolic path state.
[[nodiscard]] AlVal xan_st_add_tne(auto st, auto t1, auto t2) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_cons(al_cons(t1, t2), al_at_c<5>(st)),
    al_at_c<6>(st),
    al_at_c<7>(st),
    xan_st_evs(st),
    xan_st_mode(st),
  };
}

/// Increment the state's verified VC and kernel-checked certificate counters.
[[nodiscard]] AlVal xan_st_bump_vc(auto st, auto n_vc, auto n_cert) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_at_c<5>(st),
    al_fx_add(al_at_c<6>(st), n_vc),
    al_fx_add(al_at_c<7>(st), n_cert),
    xan_st_evs(st),
    xan_st_mode(st),
  };
}

/// Return the state with a replaced trap-event log and check-mode flag (all path facts and counters kept).
[[nodiscard]] AlVal xan_st_with_evs(auto st, auto evs, auto mode) {
  return std::vector<AlVal>{
    al_at_c<0>(st),
    al_at_c<1>(st),
    al_at_c<2>(st),
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_at_c<5>(st),
    al_at_c<6>(st),
    al_at_c<7>(st),
    evs,
    mode,
  };
}

/// Intern a cached symbolic term constrained to equal a specific exact BigInt constant.
[[nodiscard]] AlVal xan_st_int_const(auto st, auto n) {
  const auto key = al_cat("int:", al_str(n));
  const auto tc = al_at_c<2>(st);
  if (al_has(tc, key)) {
    return al_cons(al_get(tc, key), st);
  } else {
    const auto ar = xan_st_alloc_cached(
      st,
      key,
      std::vector<AlVal>{al_sym("var"), al_cat("__c_", al_str(n)), al_sym("int")}
    );
    const auto id = al_head(ar);
    const auto s1 = al_tail(ar);
    const auto s2 = xan_st_add_eq_int(s1, xan_lin_add(xan_lin_var(id), xan_lin_const((int64_t{0} - n))));
    return al_cons(id, s2);
  }
}

/// Intern a cached symbolic literal term (string, symbol, or empty list) with its semantic kind.
[[nodiscard]] AlVal xan_st_lit(auto st, auto val, auto kind) {
  const auto key = al_cat("lit:", al_str(kind), ":", al_str(val));
  return xan_st_alloc_cached(
    st,
    key,
    std::vector<AlVal>{al_sym("app"), al_cons(al_sym("lit"), val), nullptr, kind}
  );
}

/// Conjoin lower and upper integer range hypotheses (lo <= vid <= hi) onto a symbolic state.
[[nodiscard]] AlVal xan_st_assume_range(auto st, auto vid, auto lo, auto hi) {
  const auto s1 = xan_st_add_le(st, xan_lin_add(xan_lin_var_c(vid, int64_t{-1}), xan_lin_const(lo)));
  const auto s2 = xan_st_add_le(s1, xan_lin_add(xan_lin_var(vid), xan_lin_const((int64_t{0} - hi))));
  return s2;
}

/// Intern the cached non-negative container length term vlen(vid) bounded by [0, xan-vlen-max].
[[nodiscard]] AlVal xan_st_vlen(auto st, auto vid) {
  const auto key = al_cat("vlen:", al_str(vid));
  const auto tc = al_at_c<2>(st);
  if (al_has(tc, key)) {
    return al_cons(al_get(tc, key), st);
  } else {
    const auto ar = xan_st_alloc_cached(
      st,
      key,
      std::vector<AlVal>{al_sym("app"), al_sym("vlen"), al_list(vid), al_sym("int")}
    );
    const auto lid = al_head(ar);
    const auto s1 = xan_st_assume_range(al_tail(ar), lid, int64_t{0}, xan_vlen_max());
    return al_cons(lid, s1);
  }
}

/// Intern the cached positive ADT structural size term sizeof(tid) >= 1 for termination proofs.
[[nodiscard]] AlVal xan_st_sizeof(auto st, auto tid) {
  const auto key = al_cat("sizeof:", al_str(tid));
  const auto tc = al_at_c<2>(st);
  if (al_has(tc, key)) {
    return al_cons(al_get(tc, key), st);
  } else {
    const auto ar = xan_st_alloc_cached(
      st,
      key,
      std::vector<AlVal>{al_sym("app"), al_sym("sizeof"), al_list(tid), al_sym("int")}
    );
    const auto sid = al_head(ar);
    const auto s1 = xan_st_add_le(
      al_tail(ar),
      xan_lin_add(xan_lin_var_c(sid, int64_t{-1}), xan_lin_const(int64_t{1}))
    );
    return al_cons(sid, s1);
  }
}

/// Format a list of argument term IDs into a comma-separated hash-cons key fragment.
[[nodiscard]] AlVal xan_ids_key(auto ids, auto acc) {
  if (al_is_null(ids)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xan_ids_key(al_tail(ids), al_cons(al_cat(",", al_str(al_head(ids))), acc));
  }
}

/// Intern a cached uninterpreted/interpreted application term (app op arg-ids kind) in the state, keyed by kind.
[[nodiscard]] AlVal xan_st_app(auto st, auto op_key, auto op, auto arg_ids, auto kind0) {
  const auto kind = xan_t12_term_kind_view(kind0);
  const auto key = al_cat(op_key, ":", al_format_sexp(kind), "(", xan_ids_key(arg_ids, nullptr), ")");
  return xan_st_alloc_cached(st, key, std::vector<AlVal>{al_sym("app"), op, arg_ids, kind});
}

/// Check if a state is dead (contradictory under current path hypotheses)
/// Returns (cons 'dead st-bumped) | (cons 'alive st) | (cons 'kernel-err msg)
[[nodiscard]] AlVal xan_st_check_dead(auto st) {
  const auto r = xan_prove_refutation(
    al_at_c<3>(st),
    al_at_c<4>(st),
    al_at_c<5>(st),
    al_at_c<0>(st),
    al_at_c<1>(st)
  );
  if (al_eq(al_head(r), al_sym("ok"))) {
    return al_cons(al_sym("dead"), xan_st_bump_vc(st, int64_t{0}, int64_t{1}));
  } else if (al_eq(al_head(r), al_sym("kernel-err"))) {
    return r;
  } else {
    return al_cons(al_sym("alive"), st);
  }
}

/// Discharge one VC by refuting the state's facts plus the negated-goal hypotheses `hyps`, counting one certified VC.
// local
[[nodiscard]] AlVal xan_vc_prove_by_refuting(auto st, auto hyps, auto desc) {
  const auto r = xan_prove_refutation(
    hyps,
    al_at_c<4>(st),
    al_at_c<5>(st),
    al_at_c<0>(st),
    al_at_c<1>(st)
  );
  if (al_eq(al_head(r), al_sym("ok"))) {
    return al_cons(true, xan_st_bump_vc(st, int64_t{1}, int64_t{1}));
  } else if (al_eq(al_head(r), al_sym("kernel-err"))) {
    return al_cons(nullptr, al_tail(r));
  } else {
    return xan_err_cat("Verification failed: could not prove ", desc);
  }
}

/// Prove a single linear inequality lin <= 0 on state st (by refuting -lin + 1 <= 0, i.e., lin >= 1)
[[nodiscard]] AlVal xan_vc_prove_le(auto st, auto lin, auto desc) {
  return xan_vc_prove_by_refuting(
    st,
    al_cons(xan_lin_add(xan_lin_neg(lin), xan_lin_const(int64_t{1})), al_at_c<3>(st)),
    desc
  );
}

/// Prove integer non-zero (v != 0) by refuting v = 0
[[nodiscard]] AlVal xan_vc_prove_nz(auto st, auto vid, auto desc) {
  return xan_vc_prove_by_refuting(
    st,
    al_cons(xan_lin_var(vid), al_cons(xan_lin_var_c(vid, int64_t{-1}), al_at_c<3>(st))),
    desc
  );
}

/// Prove 0 <= idx < len for a vector/tuple access, labelling both VCs with the access description prefix.
// local
[[nodiscard]] AlVal xan_vc_prove_index(auto st, auto idx, auto len_id, auto what) {
  return xan_let_ok(
    (r1(xan_vc_prove_le(st, xan_lin_var_c(idx, int64_t{-1}), al_cat(what, " index >= 0"))))(),
    xan_vc_prove_le(r1, xan_lin_lt(idx, len_id), al_cat(what, " index < len"))
  );
}

/// Prove integer equality v1 = v2
[[nodiscard]] AlVal xan_vc_prove_int_eq(auto st, auto v1, auto v2, auto desc) {
  return xan_let_ok(
    (r1(xan_vc_prove_le(st, xan_lin_diff(v1, v2), desc)))(),
    xan_vc_prove_le(r1, xan_lin_diff(v2, v1), desc)
  );
}

/// Prove range lo <= vid <= hi
[[nodiscard]] AlVal xan_vc_prove_range(auto st, auto vid, auto lo, auto hi, auto desc) {
  return xan_let_ok(
    (r1(
      xan_vc_prove_le(
        st,
        xan_lin_add(xan_lin_var_c(vid, int64_t{-1}), xan_lin_const(lo)),
        al_cat(desc, " >= ", al_str(lo))
      )
    ))(),
    xan_vc_prove_le(
      r1,
      xan_lin_add(xan_lin_var(vid), xan_lin_const((int64_t{0} - hi))),
      al_cat(desc, " <= ", al_str(hi))
    )
  );
}

/// Prove all states in a list are dead (used for proving any boolean condition!)
[[nodiscard]] AlVal xan_vc_refute_all_states(auto sts, auto desc, auto vc_acc, auto cert_acc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_cons(vc_acc, cert_acc));
  } else {
    const auto st = al_head(sts);
    const auto r = xan_prove_refutation(
      al_at_c<3>(st),
      al_at_c<4>(st),
      al_at_c<5>(st),
      al_at_c<0>(st),
      al_at_c<1>(st)
    );
    if (al_eq(al_head(r), al_sym("ok"))) {
      return xan_vc_refute_all_states(
        al_tail(sts),
        desc,
        al_fx_add(vc_acc, int64_t{1}),
        al_fx_add(cert_acc, int64_t{1})
      );
    } else if (al_eq(al_head(r), al_sym("kernel-err"))) {
      return al_cons(nullptr, al_tail(r));
    } else {
      return xan_err_cat("Verification failed: could not prove ", desc);
    }
  }
}

/// Filter out provably dead states from a list (with branch limit!)
[[nodiscard]] AlVal xan_vc_prune_states(auto sts, auto acc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto dr = xan_st_check_dead(al_head(sts));
    if (al_eq(al_head(dr), al_sym("kernel-err"))) {
      return al_cons(nullptr, al_tail(dr));
    } else if (al_eq(al_head(dr), al_sym("dead"))) {
      return xan_vc_prune_states(al_tail(sts), acc);
    } else {
      return xan_vc_prune_states(al_tail(sts), al_cons(al_tail(dr), acc));
    }
  }
}

/// Filter out provably dead (value, kind, state) evaluation branches using the kernel-gated refuter.
[[nodiscard]] AlVal xan_vc_prune_branches(auto brs, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto br = al_head(brs);
    const auto dr = xan_st_check_dead(al_at_c<2>(br));
    if (al_eq(al_head(dr), al_sym("kernel-err"))) {
      return al_cons(nullptr, al_tail(dr));
    } else if (al_eq(al_head(dr), al_sym("dead"))) {
      return xan_vc_prune_branches(al_tail(brs), acc);
    } else {
      return xan_vc_prune_branches(
        al_tail(brs),
        al_cons(std::vector<AlVal>{al_at_c<0>(br), al_at_c<1>(br), al_tail(dr)}, acc)
      );
    }
  }
}

/// Does kind k occur in the kind list ks (exact `equal`, kinds may carry pattern or type text)?
[[nodiscard]] AlVal xan_ev_kind_in_p(auto k, auto ks) {
  if (al_is_null(ks)) {
    return nullptr;
  } else if (al_equal(k, al_head(ks))) {
    return true;
  } else {
    return xan_ev_kind_in_p(k, al_tail(ks));
  }
}

/// Are terms a and b provably equal on this path (identical ids, or a kernel-certified refutation of a != b)?
[[nodiscard]] AlVal xan_ev_term_eq_p(auto st, auto a, auto b) {
  if (a == b) {
    return true;
  } else if (!(al_equal(xan_term_kind(a, al_at_c<1>(st)), xan_term_kind(b, al_at_c<1>(st))))) {
    return nullptr;
  } else {
    return al_eq(al_head(xan_st_check_dead(xan_st_add_tne(st, a, b))), al_sym("dead"));
  }
}

/// Are two term-id lists of equal length pairwise provably equal on this path?
[[nodiscard]] AlVal xan_ev_terms_eq_p(auto st, auto as, auto bs) {
  if (al_is_null(as) && al_is_null(bs)) {
    return true;
  } else if (al_is_null(as) || al_is_null(bs)) {
    return nullptr;
  } else if (al_truthy(xan_ev_term_eq_p(st, al_head(as), al_head(bs)))) {
    return xan_ev_terms_eq_p(st, al_tail(as), al_tail(bs));
  } else {
    return nullptr;
  }
}

/// Does the event log hold an event whose kind is in ks and whose terms are provably equal to tids?
[[nodiscard]] AlVal xan_ev_logged_p(auto st, auto ks, auto tids, auto evs) {
  if (al_is_null(evs)) {
    return nullptr;
  } else if (al_truthy(xan_ev_kind_in_p(al_at_c<0>(al_head(evs)), ks)) &&
    al_truthy(xan_ev_terms_eq_p(st, al_at_c<1>(al_head(evs)), tids))) {
    return true;
  } else {
    return xan_ev_logged_p(st, ks, tids, al_tail(evs));
  }
}

/// Append a path fact (never a runtime check) to the trap-event log in every mode, e.g. a `deriv` (r a b) entry.
[[nodiscard]] AlVal xan_st_add_ev_fact(auto st, auto kind, auto tids) {
  return xan_st_with_evs(
    st,
    al_cons(std::vector<AlVal>{kind, tids}, xan_st_evs(st)),
    xan_st_mode(st)
  );
}

/// Record an `int-ok` fact for every validated i64 constructor argument: a payload or generic field read back from the
/// freshly built value is bound unvalidated, yet is that same integer term. The fact only ever justifies such an exact
/// read-back (xan-ev-int-ok-rb-p), never a term that is merely provably equal to the argument.
[[nodiscard]] AlVal xan_st_add_int_facts(auto st, auto aids, auto aks) {
  if (al_is_null(aids) || al_is_null(aks)) {
    return st;
  } else if (al_truthy(xan_int_k_p(al_head(aks)))) {
    return xan_st_add_int_facts(
      xan_st_add_ev_fact(st, al_sym("int-ok"), al_list(al_head(aids))),
      al_tail(aids),
      al_tail(aks)
    );
  } else {
    return xan_st_add_int_facts(st, al_tail(aids), al_tail(aks));
  }
}

/// Is term id x in the id list xs?
[[nodiscard]] AlVal xan_ev_id_in_p(auto x, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (x == al_head(xs)) {
    return true;
  } else {
    return xan_ev_id_in_p(x, al_tail(xs));
  }
}

/// Seed the integer-known id set with the terms of logged int/fix61/raw64 checks (runtime checks that executed).
[[nodiscard]] AlVal xan_ev_int_seed(auto evs, auto acc) {
  if (al_is_null(evs)) {
    return acc;
  } else if (al_truthy(xan_ev_kind_in_p(
    al_at_c<0>(al_head(evs)),
    al_list(al_sym("int"), al_sym("fix"), al_sym("raw"))
  ))) {
    return xan_ev_int_seed(al_tail(evs), al_cons(al_head(al_at_c<1>(al_head(evs))), acc));
  } else {
    return xan_ev_int_seed(al_tail(evs), acc);
  }
}

/// Collect the argument term ids of the `int-ok` facts on this path (validated i64 constructor arguments).
[[nodiscard]] AlVal xan_ev_int_ok_ids(auto evs, auto acc) {
  if (al_is_null(evs)) {
    return acc;
  } else if (al_eq(al_at_c<0>(al_head(evs)), al_sym("int-ok"))) {
    return xan_ev_int_ok_ids(al_tail(evs), al_cons(al_head(al_at_c<1>(al_head(evs))), acc));
  } else {
    return xan_ev_int_ok_ids(al_tail(evs), acc);
  }
}

/// Is term tid an exact read-back of a validated i64 constructor argument (an `int-ok` id in oks)? Either that argument's
/// own term (a match binder on a constructor term binds the payload term itself) or a struct accessor applied directly to
/// an `smake` term whose accessed argument is one. Structural only: a term that is merely provably equal to such an
/// argument (through a requires equality that never ran, say) is not a read-back, so an unrelated constructor call on a
/// validated x can never stand in for an integer check on an unvalidated element (rev-1 R34 HIGH-2).
[[nodiscard]] AlVal xan_ev_int_ok_rb_p(auto st, auto tid, auto oks) {
  return al_or(
    xan_ev_id_in_p(tid, oks),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto d = al_get(al_at_c<1>(st), tid);
        return al_and(
          (!al_is_null(d)),
          [&]() -> AlVal {
            return al_and(
              al_eq(al_at_c<0>(d), al_sym("app")),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(al_at_c<1>(d)),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(al_head(al_at_c<1>(d)), al_sym("sget")),
                      [&]() -> AlVal {
                        return al_and(
                          al_is_pair(al_at_c<2>(d)),
                          [&]() -> AlVal {
                            return [&]() -> AlVal {
                              const auto sd = al_get(al_at_c<1>(st), al_head(al_at_c<2>(d)));
                              return al_and(
                                (!al_is_null(sd)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_eq(al_at_c<0>(sd), al_sym("app")),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_is_pair(al_at_c<1>(sd)),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_eq(al_head(al_at_c<1>(sd)), al_sym("smake")),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_eq(al_tail(al_at_c<1>(sd)), al_head(al_tail(al_at_c<1>(d)))),
                                                [&]() -> AlVal {
                                                  return [&]() -> AlVal {
                                                    const auto aid = al_nth(al_tail(al_tail(al_at_c<1>(d))), al_at_c<2>(sd));
                                                    return al_and((!al_is_null(aid)), [&]() -> AlVal { return xan_ev_id_in_p(aid, oks); });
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
      }();
    }
  );
}

/// Add every derivation operand that is an exact int-ok read-back to an integer-known id set.
[[nodiscard]] AlVal xan_ev_int_rb_seed(auto st, auto evs, auto oks, auto acc) {
  if (al_is_null(evs)) {
    return acc;
  } else if (al_eq(al_at_c<0>(al_head(evs)), al_sym("deriv"))) {
    const auto ids = al_at_c<1>(al_head(evs));
    const auto a1 = [&]() -> AlVal {
      if ((!(al_truthy(xan_ev_id_in_p(al_nth(int64_t{1}, ids), acc)))) &&
        al_truthy(xan_ev_int_ok_rb_p(st, al_nth(int64_t{1}, ids), oks))) {
        return al_cons(al_nth(int64_t{1}, ids), acc);
      } else {
        return acc;
      }
    }();
    const auto a2 = [&]() -> AlVal {
      if ((!(al_truthy(xan_ev_id_in_p(al_nth(int64_t{2}, ids), a1)))) &&
        al_truthy(xan_ev_int_ok_rb_p(st, al_nth(int64_t{2}, ids), oks))) {
        return al_cons(al_nth(int64_t{2}, ids), a1);
      } else {
        return a1;
      }
    }();
    return xan_ev_int_rb_seed(st, al_tail(evs), oks, a2);
  } else {
    return xan_ev_int_rb_seed(st, al_tail(evs), oks, acc);
  }
}

/// One closure step over `deriv` (r a b) facts: r known gives a and b; a and b known give r.
[[nodiscard]] AlVal xan_ev_int_step(auto k, auto evs) {
  if (al_is_null(evs)) {
    return k;
  } else {
    const auto e = al_head(evs);
    if (!(al_eq(al_at_c<0>(e), al_sym("deriv")))) {
      return xan_ev_int_step(k, al_tail(evs));
    } else {
      const auto ids = al_at_c<1>(e);
      const auto r = al_nth(int64_t{0}, ids);
      const auto a = al_nth(int64_t{1}, ids);
      const auto b = al_nth(int64_t{2}, ids);
      const auto k1 = [&]() -> AlVal {
        if (al_truthy(xan_ev_id_in_p(r, k))) {
          const auto ka = al_if(al_truthy(xan_ev_id_in_p(a, k)), [&]() { return k; }, [&]() { return al_cons(a, k); });
          if (al_truthy(xan_ev_id_in_p(b, ka))) {
            return ka;
          } else {
            return al_cons(b, ka);
          }
        } else if (al_truthy(xan_ev_id_in_p(a, k)) && al_truthy(xan_ev_id_in_p(b, k))) {
          return al_cons(r, k);
        } else {
          return k;
        }
      }();
      return xan_ev_int_step(k1, al_tail(evs));
    }
  }
}

/// Saturate the integer-known id set (each step only grows it; the ids are finite).
[[nodiscard]] AlVal xan_ev_int_close(auto k, auto evs) {
  const auto k2 = xan_ev_int_step(k, evs);
  if (xan_proper_list_len(k2) == xan_proper_list_len(k)) {
    return k;
  } else {
    return xan_ev_int_close(k2, evs);
  }
}

/// Does some id of k provably equal term tid on this path?
[[nodiscard]] AlVal xan_ev_any_eq_p(auto st, auto tid, auto k) {
  if (al_is_null(k)) {
    return nullptr;
  } else if (al_truthy(xan_ev_term_eq_p(st, tid, al_head(k)))) {
    return true;
  } else {
    return xan_ev_any_eq_p(st, tid, al_tail(k));
  }
}

/// Is "term tid is an exact integer" established on this path? Either by a logged int, fix61 or raw64 check (on tid or a
/// provably equal term), closed under derivations, or by an exact read-back of a validated constructor argument (the
/// read-back term itself, or a derivation closed over such read-backs and checks). int-ok facts never close through
/// provable equality: an argument x that some constructor received is not an integer check on any term equal to x.
[[nodiscard]] AlVal xan_ev_int_known_p(auto st, auto tid) {
  const auto evs = xan_st_evs(st);
  const auto kc = xan_ev_int_close(xan_ev_int_seed(evs, nullptr), evs);
  if (al_truthy(xan_ev_id_in_p(tid, kc))) {
    return true;
  } else {
    const auto oks = xan_ev_int_ok_ids(evs, nullptr);
    if ((!al_is_null(oks)) && al_truthy(xan_ev_int_ok_rb_p(st, tid, oks))) {
      return true;
    } else if ((!al_is_null(oks)) &&
      al_truthy(xan_ev_id_in_p(tid, xan_ev_int_close(xan_ev_int_rb_seed(st, evs, oks, kc), evs)))) {
      return true;
    } else {
      return xan_ev_any_eq_p(st, tid, kc);
    }
  }
}

/// Is term tid integer-known from exact read-backs alone (an int-ok read-back, or a derivation closed over such
/// read-backs only), with no logged check and no provable equality involved?
[[nodiscard]] AlVal xan_ev_int_rb_known_p(auto st, auto tid, auto oks) {
  return al_or(
    xan_ev_int_ok_rb_p(st, tid, oks),
    [&]() -> AlVal {
      return xan_ev_id_in_p(
        tid,
        xan_ev_int_close(xan_ev_int_rb_seed(st, xan_st_evs(st), oks, nullptr), xan_st_evs(st))
      );
    }
  );
}

/// Can this runtime check never trap? An integer check on an exact read-back of a validated constructor argument (or on a
/// derivation over such read-backs), a two-operand numeric check on two of them, or a fix61/raw64 check on one whose range
/// is provable. Such a vacuous check is no trap event, so normal mode never logs it: re-reading x out of a constructor of x
/// tests nothing, and must never stand in for a real check on another term that a requires equality equates with x
/// (rev-1 R34 HIGH-2). In check mode the same check is still justified through xan-ev-int-known-p.
[[nodiscard]] AlVal xan_ev_vacuous_p(auto st, auto kind, auto tids) {
  const auto oks = xan_ev_int_ok_ids(xan_st_evs(st), nullptr);
  if (al_is_null(oks)) {
    return nullptr;
  } else if (al_eq(kind, al_sym("int"))) {
    return xan_ev_int_rb_known_p(st, al_head(tids), oks);
  } else if (al_eq(kind, al_sym("num2")) ||
    al_eq(kind, al_sym("num2d")) ||
    al_eq(kind, al_sym("num2i"))) {
    return al_and(
      xan_ev_int_rb_known_p(st, al_head(tids), oks),
      [&]() -> AlVal {
        return xan_ev_int_rb_known_p(st, al_head(al_tail(tids)), oks);
      }
    );
  } else if (al_eq(kind, al_sym("fix")) || al_eq(kind, al_sym("raw"))) {
    return al_and(
      xan_ev_int_rb_known_p(st, al_head(tids), oks),
      [&]() -> AlVal {
        return al_head([&]() -> AlVal {
          if (al_eq(kind, al_sym("fix"))) {
            return xan_vc_prove_range(st, al_head(tids), xan_fx_min(), xan_fx_max(), "vacuous fix61 check");
          } else {
            return xan_vc_prove_range(
              st,
              al_head(tids),
              xan_i64_raw_min(),
              xan_i64_raw_max(),
              "vacuous raw64 check"
            );
          }
        }());
      }
    );
  } else {
    return nullptr;
  }
}

/// Error for a runtime check that the other body never performed (so one body may trap where the other returns); the
/// equivalence driver prefixes the function name.
[[nodiscard]] AlVal xan_ev_fail(auto kind) {
  return al_cons(nullptr, al_cat("runtime check (", al_format_sexp(kind), ") performed by one body is missing from the other, so one may trap where the other returns"));
}

/// Justify one check-mode event: an identical-kind logged event on provably equal terms, an integer check implied
/// by a logged integer/range check (two known-integer operands never trap: a divisor was proved nonzero on this path),
/// or a fix61/raw64 range provable from the path once integrality is known.
[[nodiscard]] AlVal xan_ev_justify(auto st, auto kind, auto tids) {
  if (al_truthy(xan_ev_logged_p(
    st,
    al_if(al_eq(kind, al_sym("raw")), [&]() { return al_list(al_sym("raw"), al_sym("fix")); }, [&]() { return al_list(kind); }),
    tids,
    xan_st_evs(st)
  ))) {
    return al_cons(true, st);
  } else if (al_eq(kind, al_sym("int")) && al_truthy(xan_ev_int_known_p(st, al_head(tids)))) {
    return al_cons(true, st);
  } else if ((al_eq(kind, al_sym("num2")) ||
      al_eq(kind, al_sym("num2d")) ||
      al_eq(kind, al_sym("num2i"))) &&
    al_truthy(xan_ev_int_known_p(st, al_head(tids))) &&
    al_truthy(xan_ev_int_known_p(st, al_head(al_tail(tids))))) {
    return al_cons(true, st);
  } else if ((al_eq(kind, al_sym("fix")) || al_eq(kind, al_sym("raw"))) &&
    al_truthy(xan_ev_int_known_p(st, al_head(tids)))) {
    const auto r = [&]() -> AlVal {
      if (al_eq(kind, al_sym("fix"))) {
        return xan_vc_prove_range(
          st,
          al_head(tids),
          xan_fx_min(),
          xan_fx_max(),
          "equivalence fix61 check"
        );
      } else {
        return xan_vc_prove_range(
          st,
          al_head(tids),
          xan_i64_raw_min(),
          xan_i64_raw_max(),
          "equivalence raw64 check"
        );
      }
    }();
    if (al_truthy(al_head(r))) {
      return r;
    } else {
      return xan_ev_fail(kind);
    }
  } else {
    return xan_ev_fail(kind);
  }
}

/// Record (normal mode), justify (check mode) or ignore (mode 'off) one runtime-check event on a path state; a check that
/// can never trap (xan-ev-vacuous-p) is not recorded.
[[nodiscard]] AlVal xan_st_event(auto st, auto kind, auto tids) {
  const auto m = xan_st_mode(st);
  if (al_is_null(m)) {
    if (al_truthy(xan_ev_vacuous_p(st, kind, tids))) {
      return al_cons(true, st);
    } else {
      return al_cons(true, xan_st_with_evs(st, al_cons(std::vector<AlVal>{kind, tids}, xan_st_evs(st)), nullptr));
    }
  } else if (al_eq(m, al_sym("off"))) {
    return al_cons(true, st);
  } else {
    return xan_ev_justify(st, kind, tids);
  }
}

/// Silence event logging/checking on a state (contract evaluation is never executed by compiled code).
[[nodiscard]] AlVal xan_st_ev_off(auto st) {
  return xan_st_with_evs(st, xan_st_evs(st), al_sym("off"));
}

/// Restore the trap-event log and mode of `from` onto `st` after a silenced contract evaluation.
[[nodiscard]] AlVal xan_st_ev_restore(auto st, auto from) {
  return xan_st_with_evs(st, xan_st_evs(from), xan_st_mode(from));
}

/// Restore the trap-event log and mode of `from` onto every state in a list.
[[nodiscard]] AlVal xan_st_ev_restore_list(auto sts, auto from, auto acc) {
  if (al_is_null(sts)) {
    return al_reverse(acc);
  } else {
    return xan_st_ev_restore_list(
      al_tail(sts),
      from,
      al_cons(xan_st_ev_restore(al_head(sts), from), acc)
    );
  }
}

/// Reset each (env . state) pair to an empty trap-event log in normal mode (the entry state after a silenced requires).
[[nodiscard]] AlVal xan_st_ev_reset_ests(auto ests, auto acc) {
  if (al_is_null(ests)) {
    return al_reverse(acc);
  } else {
    return xan_st_ev_reset_ests(
      al_tail(ests),
      al_cons(al_cons(al_head(al_head(ests)), xan_st_with_evs(al_tail(al_head(ests)), nullptr, nullptr)), acc)
    );
  }
}

/// Global VC Environment accessors
/// genv = (vec smap dmap vmap fnmap tsigs cg cur-fn cur-p-ids cur-decs cur-adt-ps inline-depth sopmap tctx)
/// Return the struct declarations map from the global VC environment.
[[nodiscard]] AlVal xan_ge_smap(auto g) {
  return al_at_c<0>(g);
}

/// Return the ADT data declarations map from the global VC environment.
[[nodiscard]] AlVal xan_ge_dmap(auto g) {
  return al_at_c<1>(g);
}

/// Return the ADT variant-to-declaration map from the global VC environment.
[[nodiscard]] AlVal xan_ge_vmap(auto g) {
  return al_at_c<2>(g);
}

/// Return the parsed defun declarations map from the global VC environment.
[[nodiscard]] AlVal xan_ge_fnmap(auto g) {
  return al_at_c<3>(g);
}

/// Return the verified typed function signatures map from the global VC environment.
[[nodiscard]] AlVal xan_ge_tsigs(auto g) {
  return al_at_c<4>(g);
}

/// Return the pure function call graph from the global VC environment.
[[nodiscard]] AlVal xan_ge_cg(auto g) {
  return al_at_c<5>(g);
}

/// Return the currently verified function name (or nil in contract/equiv contexts to disable self-IH).
[[nodiscard]] AlVal xan_ge_cur_fn(auto g) {
  return al_at_c<6>(g);
}

/// Return the symbolic parameter term IDs of the currently verified function.
[[nodiscard]] AlVal xan_ge_cur_pids(auto g) {
  return al_at_c<7>(g);
}

/// Return the evaluated entry decreases-measure term IDs for the currently verified recursive function.
[[nodiscard]] AlVal xan_ge_cur_decs(auto g) {
  return al_at_c<8>(g);
}

/// Return the (param-index . term-id) list of ADT parameters used for structural termination.
[[nodiscard]] AlVal xan_ge_cur_adts(auto g) {
  return al_at_c<9>(g);
}

/// Return the current non-recursive callee inlining depth (capped at 4).
[[nodiscard]] AlVal xan_ge_idepth(auto g) {
  return al_at_c<10>(g);
}

/// Return the struct operator lookup table (make-S, S-f, S-with-f) from the global VC environment.
[[nodiscard]] AlVal xan_ge_sopmap(auto g) {
  return al_at_c<11>(g);
}

/// Return the type resolution context (vec tmap norm-amap tp-bind tp-set ep-set) from the global VC environment.
[[nodiscard]] AlVal xan_ge_tctx(auto g) {
  return al_at_c<12>(g);
}

/// Return type parameter kinds for annotations in the current function's expressions.
[[nodiscard]] AlVal xan_ge_tparams(auto g) {
  const auto tc = al_vec_get_or(g, int64_t{12}, nullptr);
  if (al_is_null(tc)) {
    return nullptr;
  } else {
    return al_at_c<2>(tc);
  }
}

/// Change lexical type scope when entering a callee while preserving the verification context.
[[nodiscard]] AlVal xan_ge_with_scope(auto g, auto depth, auto tp_bind) {
  const auto otctx = al_vec_get_or(g, int64_t{12}, nullptr);
  const auto ntctx = [&]() -> AlVal {
    if (al_is_null(otctx)) {
      return nullptr;
    } else {
      return std::vector<AlVal>{
        al_at_c<0>(otctx),
        al_at_c<1>(otctx),
        tp_bind,
        al_at_c<3>(otctx),
        al_at_c<4>(otctx),
      };
    }
  }();
  return std::vector<AlVal>{
    al_at_c<0>(g),
    al_at_c<1>(g),
    al_at_c<2>(g),
    al_at_c<3>(g),
    al_at_c<4>(g),
    al_at_c<5>(g),
    al_at_c<6>(g),
    al_at_c<7>(g),
    al_at_c<8>(g),
    al_at_c<9>(g),
    depth,
    al_at_c<11>(g),
    ntctx,
  };
}

/// Clone the global VC environment for inlining a callee with updated depth and callee type context.
[[nodiscard]] AlVal xan_ge_with_inline(auto g, auto d, auto new_tctx) {
  return std::vector<AlVal>{
    al_at_c<0>(g),
    al_at_c<1>(g),
    al_at_c<2>(g),
    al_at_c<3>(g),
    al_at_c<4>(g),
    al_at_c<5>(g),
    al_at_c<6>(g),
    al_at_c<7>(g),
    al_at_c<8>(g),
    al_at_c<9>(g),
    d,
    al_at_c<11>(g),
    new_tctx,
  };
}

/// Clone the global VC environment for verifying a lambda body with self-recursion IH disabled.
[[nodiscard]] AlVal xan_ge_for_lambda(auto g) {
  return std::vector<AlVal>{
    al_at_c<0>(g),
    al_at_c<1>(g),
    al_at_c<2>(g),
    al_at_c<3>(g),
    al_at_c<4>(g),
    al_at_c<5>(g),
    nullptr,
    al_at_c<7>(g),
    nullptr,
    al_at_c<9>(g),
    al_at_c<10>(g),
    al_at_c<11>(g),
    al_at_c<12>(g),
  };
}

/// Constrain vlen(vid) = n exactly (a literal or fixed-arity vector/tuple term).
[[nodiscard]] AlVal xan_st_assume_vlen(auto st, auto vid, auto n) {
  const auto lr = xan_st_vlen(st, vid);
  return xan_st_add_eq_int(
    al_tail(lr),
    xan_lin_add(xan_lin_var(al_head(lr)), xan_lin_const((int64_t{0} - n)))
  );
}

/// Constrain vlen(vid) = N for a fixed-arity (tuple T1 ... TN) symbolic term.
[[nodiscard]] AlVal xan_st_assume_tuple_len(auto st, auto vid, auto tk) {
  return xan_st_assume_vlen(st, vid, xan_proper_list_len(al_tail(tk)));
}

/// Resolve a raw type expression inside a function body (bind/mv-let/lambda) into (expanded-type . kind).
[[nodiscard]] AlVal xan_vc_resolve_local_kind(auto raw_ty, auto genv, auto allow_val, auto ctx) {
  const auto tctx = xan_ge_tctx(genv);
  const auto tmap = al_at_c<0>(tctx);
  const auto norm_amap = al_at_c<1>(tctx);
  const auto tp_bind = al_at_c<2>(tctx);
  const auto tp_set = al_at_c<3>(tctx);
  const auto ep_set = al_at_c<4>(tctx);
  return xan_let_ok(
    (exp_(al_if(al_truthy(allow_val), [&]() { return xan_resolve_ret_type_expr(raw_ty, tmap, norm_amap, tp_set, ep_set, ctx); }, [&]() { return xan_resolve_type_expr(raw_ty, tmap, norm_amap, tp_set, ep_set, ctx); })))(),
    [&]() -> AlVal {
      if (al_truthy(xan_type_mentions_future_p(exp_, xan_ge_smap(genv), xan_ge_dmap(genv), AlMap{}))) {
        return al_cons(nullptr, al_cat("Verification error in ", ctx, ": future / (future T) is impure concurrency and fails closed"));
      } else {
        const auto k = xan_type_kind(exp_, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind);
        if (al_is_null(k)) {
          return al_cons(nullptr, al_cat("Unmodeled type in ", ctx, ": ", al_str(exp_)));
        } else {
          return al_cons(true, al_cons(exp_, k));
        }
      }
    }()
  );
}

/// Build type-param binding map from formal tparams and actual type-arg kinds
[[nodiscard]] AlVal xan_bind_tparams(auto tps, auto ks, auto m) {
  if (al_is_null(tps) || al_is_null(ks)) {
    return m;
  } else {
    return xan_bind_tparams(al_tail(tps), al_tail(ks), al_put(m, al_head(tps), al_head(ks)));
  }
}

/// Unify formal type expression against actual kind to infer polymorphic type parameters (an unvalidated actual
/// binds through its validated shape; trust is tracked on values, never inside type arguments).
[[nodiscard]] AlVal xan_unify_one(auto fty0, auto ak0, auto tp_set, auto bind) {
  const auto ak = xan_strip_utd(ak0);
  const auto fty = xan_t12_fty_base(fty0);
  if (al_is_sym(fty) && al_has(tp_set, fty)) {
    if (al_has(bind, fty)) {
      const auto prev = al_get(bind, fty);
      if (al_truthy(xan_kind_compat_p(ak, prev))) {
        return al_cons(true, bind);
      } else if (al_truthy(xan_t12_ref_k_p(prev)) &&
        al_truthy(xan_kind_compat_p(ak, xan_t12_ref_k_base(prev)))) {
        return al_cons(true, bind);
      } else if (al_eq(prev, al_sym("empty-list")) && al_truthy(xan_list_kind_p(ak))) {
        return al_cons(true, al_put(bind, fty, ak));
      } else if (al_eq(prev, al_sym("null")) &&
        (al_truthy(xan_list_kind_p(ak)) ||
          al_truthy(xan_opt_kind_p(ak)) ||
          al_eq(ak, al_sym("bool")))) {
        return al_cons(true, al_put(bind, fty, ak));
      } else {
        return al_cons(nullptr, nullptr);
      }
    } else {
      return al_cons(true, al_put(bind, fty, ak));
    }
  } else if (al_is_pair(fty) && al_truthy(xan_proper_list_p(fty)) && al_is_sym(al_head(fty))) {
    const auto hs = al_string_downcase(al_str(al_head(fty)));
    const auto n = xan_proper_list_len(fty);
    if (al_equal(hs, "?") && (n == int64_t{2})) {
      if (al_truthy(xan_opt_kind_p(ak))) {
        return xan_unify_one(al_head(al_tail(fty)), al_tail(ak), tp_set, bind);
      } else if (al_eq(ak, al_sym("null"))) {
        return al_cons(true, bind);
      } else {
        return xan_unify_one(al_head(al_tail(fty)), ak, tp_set, bind);
      }
    } else if (al_equal(hs, "tuple") && (n >= int64_t{2}) && al_truthy(xan_tuple_kind_p(ak))) {
      return xan_unify_list(al_tail(fty), al_tail(ak), tp_set, bind);
    } else if (al_equal(hs, "values") && (n >= int64_t{2}) && al_truthy(xan_values_kind_p(ak))) {
      return xan_unify_list(al_tail(fty), al_tail(ak), tp_set, bind);
    } else if (al_equal(hs, "list") &&
      (n == int64_t{2}) &&
      al_is_pair(ak) &&
      al_eq(al_head(ak), al_sym("list"))) {
      return xan_unify_one(al_head(al_tail(fty)), al_tail(ak), tp_set, bind);
    } else if (al_equal(hs, "pid") &&
      (n == int64_t{2}) &&
      al_is_pair(ak) &&
      al_eq(al_head(ak), al_sym("pid"))) {
      return xan_unify_one(al_head(al_tail(fty)), al_tail(ak), tp_set, bind);
    } else if (al_equal(hs, "or") &&
      (n >= int64_t{3}) &&
      al_truthy(xan_union_kind_p(ak)) &&
      (xan_proper_list_len(al_tail(fty)) == xan_proper_list_len(al_tail(ak)))) {
      return xan_unify_list(al_tail(fty), al_tail(ak), tp_set, bind);
    } else if ((al_equal(hs, "vec") || al_equal(hs, "!vec")) &&
      (n == int64_t{2}) &&
      al_is_pair(ak) &&
      al_eq(al_head(ak), al_sym("vec"))) {
      return xan_unify_one(al_head(al_tail(fty)), al_tail(ak), tp_set, bind);
    } else if (al_equal(hs, "pvec") &&
      (n == int64_t{2}) &&
      al_is_pair(ak) &&
      al_eq(al_head(ak), al_sym("pvec"))) {
      return xan_unify_one(al_head(al_tail(fty)), al_tail(ak), tp_set, bind);
    } else if ((al_equal(hs, "map") || al_equal(hs, "!map")) &&
      (n == int64_t{3}) &&
      al_is_pair(ak) &&
      al_eq(al_head(ak), al_sym("map")) &&
      al_is_pair(al_tail(ak))) {
      return xan_let_ok(
        (b1(xan_unify_one(al_nth(int64_t{1}, fty), al_head(al_tail(ak)), tp_set, bind)))(),
        xan_unify_one(al_nth(int64_t{2}, fty), al_tail(al_tail(ak)), tp_set, b1)
      );
    } else if (al_equal(hs, "pair") &&
      (n == int64_t{3}) &&
      al_is_pair(ak) &&
      al_eq(al_head(ak), al_sym("pair")) &&
      al_is_pair(al_tail(ak))) {
      return xan_let_ok(
        (b1(xan_unify_one(al_nth(int64_t{1}, fty), al_head(al_tail(ak)), tp_set, bind)))(),
        xan_unify_one(al_nth(int64_t{2}, fty), al_tail(al_tail(ak)), tp_set, b1)
      );
    } else if (al_equal(hs, "fn") &&
      ((n == int64_t{3}) || (n == int64_t{4})) &&
      al_truthy(xan_proper_list_p(al_nth(int64_t{1}, fty))) &&
      al_is_pair(ak) &&
      (al_eq(al_head(ak), al_sym("fn")) || al_eq(al_head(ak), al_sym("fn-eff")))) {
      const auto ak_body = al_if(al_eq(al_head(ak), al_sym("fn-eff")), [&]() { return al_tail(al_tail(ak)); }, [&]() { return al_tail(ak); });
      if (al_is_pair(ak_body)) {
        return xan_let_ok(
          (b1(xan_unify_list(al_nth(int64_t{1}, fty), al_head(ak_body), tp_set, bind)))(),
          xan_unify_one(al_nth(int64_t{2}, fty), al_tail(ak_body), tp_set, b1)
        );
      } else {
        return al_cons(true, bind);
      }
    } else if (al_is_pair(ak) &&
      (al_eq(al_head(ak), al_sym("struct")) || al_eq(al_head(ak), al_sym("data"))) &&
      al_eq(al_head(fty), al_head(al_tail(ak)))) {
      return xan_unify_list(al_tail(fty), al_tail(al_tail(ak)), tp_set, bind);
    } else {
      return al_cons(true, bind);
    }
  } else {
    return al_cons(true, bind);
  }
}

/// Pointwise-unify formal field types against actual argument kinds to infer generic type parameters.
[[nodiscard]] AlVal xan_unify_list(auto ftys, auto aks, auto tp_set, auto bind) {
  if (al_is_null(ftys) && al_is_null(aks)) {
    return al_cons(true, bind);
  } else if (al_is_null(ftys) || al_is_null(aks)) {
    return al_cons(nullptr, nullptr);
  } else {
    return xan_let_ok(
      (r(xan_unify_one(al_head(ftys), al_head(aks), tp_set, bind)))(),
      xan_unify_list(al_tail(ftys), al_tail(aks), tp_set, r)
    );
  }
}

/// Extract the list of raw field type expressions from (field-name . field-type) specs.
[[nodiscard]] AlVal xan_extract_field_types(auto fspecs, auto acc) {
  if (al_is_null(fspecs)) {
    return al_reverse(acc);
  } else {
    return xan_extract_field_types(al_tail(fspecs), al_cons(al_tail(al_head(fspecs)), acc));
  }
}

/// Resolve every formal type parameter against a unification map, failing if any remains unconstrained.
[[nodiscard]] AlVal xan_resolve_tp_args(auto tps, auto bind, auto acc) {
  if (al_is_null(tps)) {
    return al_cons(true, al_reverse(acc));
  } else if (al_has(bind, al_head(tps))) {
    return xan_resolve_tp_args(al_tail(tps), bind, al_cons(al_get(bind, al_head(tps)), acc));
  } else {
    return al_cons(nullptr, nullptr);
  }
}

/// Lookup struct op kind: returns nil or (vec 'make sname) | (vec 'get sname fidx fty) | (vec 'with sname fidx fty)
[[nodiscard]] AlVal xan_lookup_struct_op(auto sym, auto smap, auto snames) {
  if (al_is_null(snames)) {
    return nullptr;
  } else {
    const auto sn = al_head(snames);
    const auto sstr = al_string_downcase(al_str(sn));
    const auto srec = al_get(smap, sn);
    const auto fields = al_at_c<1>(srec);
    if (al_eq(sym, sym(al_cat("make-", sstr)))) {
      return std::vector<AlVal>{al_sym("make"), sn, srec};
    } else {
      const auto fr = xan_lookup_struct_field_op(sym, sstr, sn, srec, fields, int64_t{0});
      if (!al_is_null(fr)) {
        return fr;
      } else {
        return xan_lookup_struct_op(sym, smap, al_tail(snames));
      }
    }
  }
}

/// Match a symbol against a struct's generated field accessor (S-f) or updater (S-with-f) names.
[[nodiscard]] AlVal xan_lookup_struct_field_op(auto sym, auto sstr, auto sn, auto srec, auto fields, auto idx) {
  if (al_is_null(fields)) {
    return nullptr;
  } else {
    const auto f = al_head(fields);
    const auto fstr = al_string_downcase(al_str(al_head(f)));
    if (al_eq(sym, sym(al_cat(sstr, "-", fstr)))) {
      return std::vector<AlVal>{al_sym("get"), sn, srec, idx, al_tail(f)};
    } else if (al_eq(sym, sym(al_cat(sstr, "-with-", fstr)))) {
      return std::vector<AlVal>{al_sym("with"), sn, srec, idx, al_tail(f)};
    } else {
      return xan_lookup_struct_field_op(
        sym,
        sstr,
        sn,
        srec,
        al_tail(fields),
        al_fx_add(idx, int64_t{1})
      );
    }
  }
}

/// Evaluate a list of argument expressions sequentially across branches
/// Returns (cons t (list (vec arg-ids arg-kinds st))) | (cons nil err)
/// Evaluate argument expressions with optional per-argument expected kinds (bidirectional inference)
[[nodiscard]] AlVal xan_vc_eval_args_typed(auto args, auto exp_ks, auto env, auto st, auto genv) {
  return xan_vc_eval_args_typed_loop(
    al_narrow<std::vector<AlVal>>(args),
    al_narrow<std::vector<AlVal>>(exp_ks),
    env,
    al_list(std::vector<AlVal>{nullptr, nullptr, st}),
    genv
  );
}

/// Sequentially symbolically evaluate argument expressions across live branches with a 128-branch explosion cap.
[[nodiscard]] AlVal xan_vc_eval_args_typed_loop(std::vector<AlVal> args, std::vector<AlVal> exp_ks, auto env, auto acc_brs, auto genv) {
  if (al_list_empty(args)) {
    return al_cons(true, xan_vc_rev_arg_brs(acc_brs, nullptr));
  } else {
    const auto ek = al_list_head_or(exp_ks, nullptr);
    const auto next_eks = al_if(al_is_pair(exp_ks), [&]() { return al_tail(exp_ks); }, [&]() { return nullptr; });
    return xan_let_ok(
      (r(xan_vc_eval_args_step_k(al_head(args), ek, env, acc_brs, genv, nullptr)))(),
      al_if((xan_proper_list_len(r) > int64_t{128}), [&]() { return al_cons(nullptr, "Verification failed: branch explosion limit (128) exceeded"); }, [&]() { return xan_vc_eval_args_typed_loop(al_tail(args), next_eks, env, r, genv); })
    );
  }
}

/// Evaluate one argument expression with its expected kind across all currently accumulated branches.
[[nodiscard]] AlVal xan_vc_eval_args_step_k(auto arg, auto ek, auto env, auto brs, auto genv, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    return xan_let_ok(
      (er(xan_vc_eval(arg, env, al_at_c<2>(b), genv, ek)))(nacc(xan_vc_append_arg_results(er, al_at_c<0>(b), al_at_c<1>(b), acc))),
      xan_vc_eval_args_step_k(arg, ek, env, al_tail(brs), genv, nacc)
    );
  }
}

/// Derive bidirectional expected field kinds for an ADT constructor call from an outer expected data kind.
[[nodiscard]] AlVal xan_vc_expected_adt_arg_ks(auto cname, auto genv, auto exp_k) {
  const auto vrec = al_get(xan_ge_vmap(genv), cname);
  const auto dname = al_at_c<0>(vrec);
  const auto fspecs = al_at_c<2>(vrec);
  if (al_is_pair(exp_k) &&
    al_eq(al_head(exp_k), al_sym("data")) &&
    al_eq(al_head(al_tail(exp_k)), dname)) {
    const auto drec = al_get(xan_ge_dmap(genv), dname);
    const auto tp_bind = xan_bind_tparams(al_at_c<0>(drec), al_tail(al_tail(exp_k)), AlMap{});
    const auto fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, nullptr);
    if (al_truthy(al_head(fkr))) {
      return al_tail(fkr);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Derive bidirectional expected field kinds for a make-S call from an outer expected struct kind.
[[nodiscard]] AlVal xan_vc_expected_struct_arg_ks(auto sinfo, auto genv, auto exp_k) {
  if (al_eq(al_at_c<0>(sinfo), al_sym("make"))) {
    const auto sn = al_at_c<1>(sinfo);
    const auto srec = al_at_c<2>(sinfo);
    const auto fspecs = al_at_c<1>(srec);
    if (al_is_pair(exp_k) &&
      al_eq(al_head(exp_k), al_sym("struct")) &&
      al_eq(al_head(al_tail(exp_k)), sn)) {
      const auto tp_bind = xan_bind_tparams(al_at_c<0>(srec), al_tail(al_tail(exp_k)), AlMap{});
      const auto fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, nullptr);
      if (al_truthy(al_head(fkr))) {
        return al_tail(fkr);
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Symbolically evaluate a call's argument list without bidirectional expected kinds.
[[nodiscard]] AlVal xan_vc_eval_args(auto args, auto env, auto st, auto genv) {
  return xan_vc_eval_args_typed(args, nullptr, env, st, genv);
}

/// Untyped-expectation sequential argument evaluator enforcing the 128-branch cap.
[[nodiscard]] AlVal xan_vc_eval_args_loop(auto args, auto env, auto acc_brs, auto genv) {
  if (al_is_null(args)) {
    return al_cons(true, xan_vc_rev_arg_brs(acc_brs, nullptr));
  } else {
    return xan_let_ok(
      (r(xan_vc_eval_args_step(al_head(args), env, acc_brs, genv, nullptr)))(),
      al_if((xan_proper_list_len(r) > int64_t{128}), [&]() { return al_cons(nullptr, "Verification failed: branch explosion limit (128) exceeded"); }, [&]() { return xan_vc_eval_args_loop(al_tail(args), env, r, genv); })
    );
  }
}

/// Reverse accumulated per-branch argument ID and kind lists back into left-to-right argument order.
[[nodiscard]] AlVal xan_vc_rev_arg_brs(auto brs, auto acc) {
  if (al_is_null(brs)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(brs);
    return xan_vc_rev_arg_brs(
      al_tail(brs),
      al_cons(std::vector<AlVal>{al_reverse(al_at_c<0>(b)), al_reverse(al_at_c<1>(b)), al_at_c<2>(b)}, acc)
    );
  }
}

/// Evaluate one argument expression without an expected kind across all current branches.
[[nodiscard]] AlVal xan_vc_eval_args_step(auto arg, auto env, auto brs, auto genv, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    return xan_let_ok(
      (er(xan_vc_eval(arg, env, al_at_c<2>(b), genv, nullptr)))(nacc(xan_vc_append_arg_results(er, al_at_c<0>(b), al_at_c<1>(b), acc))),
      xan_vc_eval_args_step(arg, env, al_tail(brs), genv, nacc)
    );
  }
}

/// Extend accumulated argument ID/kind prefixes with each branch, rejecting multi-value (values ...) args.
[[nodiscard]] AlVal xan_vc_append_arg_results(auto res_brs, auto prev_ids, auto prev_ks, auto acc) {
  if (al_is_null(res_brs)) {
    return al_cons(true, acc);
  } else {
    const auto rb = al_head(res_brs);
    if (al_truthy(xan_values_kind_p(al_at_c<1>(rb)))) {
      return al_cons(nullptr, "Multi-value (values ...) cannot be used in a single-value argument position");
    } else {
      return xan_vc_append_arg_results(
        al_tail(res_brs),
        prev_ids,
        prev_ks,
        al_cons(std::vector<AlVal>{
          al_cons(al_at_c<0>(rb), prev_ids),
          al_cons(al_at_c<1>(rb), prev_ks),
          al_at_c<2>(rb),
        }, acc)
      );
    }
  }
}

/// Prove predicate pred holds on state st -> (cons t st-bumped) | (cons nil err)
[[nodiscard]] AlVal xan_vc_prove_pred(auto pred, auto env, auto st, auto genv, auto desc) {
  return xan_let_ok(
    (cr(xan_vc_eval_cond(pred, env, st, genv)))(),
    [&]() -> AlVal {
      const auto fsts = al_tail(cr);
      return xan_let_ok(
        (counts(xan_vc_refute_all_states(fsts, desc, int64_t{0}, int64_t{0})))(),
        al_cons(true, xan_st_bump_vc(
          st,
          al_if((al_head(counts) == int64_t{0}), [&]() { return int64_t{1}; }, [&]() { return al_head(counts); }),
          al_tail(counts)
        ))
      );
    }()
  );
}

/// Assume predicate pred holds on a list of states -> (cons t true-states) | (cons nil err)
[[nodiscard]] AlVal xan_vc_assume_pred_list(auto pred, auto env, auto sts, auto genv, auto acc) {
  if (al_is_null(sts)) {
    return xan_vc_prune_states(al_reverse(acc), nullptr);
  } else {
    return xan_let_ok(
      (cr(xan_vc_eval_cond(pred, env, al_head(sts), genv)))(),
      xan_vc_assume_pred_list(pred, env, al_tail(sts), genv, xan_rev_append(al_head(cr), acc))
    );
  }
}

/// Progressively assume a sequence of contract precondition predicates, pruning dead states after each.
[[nodiscard]] AlVal xan_vc_assume_preds(auto preds, auto env, auto sts, auto genv) {
  if (al_is_null(preds)) {
    return al_cons(true, sts);
  } else {
    return xan_let_ok(
      (r(xan_vc_assume_pred_list(al_head(preds), env, sts, genv, nullptr)))(),
      xan_vc_assume_preds(al_tail(preds), env, r, genv)
    );
  }
}

/// Prove every predicate in a contract clause list (requires or ensures) holds on a symbolic state.
[[nodiscard]] AlVal xan_vc_prove_preds_on_st(auto preds, auto env, auto st, auto genv, auto ctx) {
  if (al_is_null(preds)) {
    return al_cons(true, st);
  } else {
    return xan_let_ok(
      (r(xan_vc_prove_pred(al_head(preds), env, st, genv, ctx)))(),
      xan_vc_prove_preds_on_st(al_tail(preds), env, r, genv, ctx)
    );
  }
}

/// Evaluate a condition expression into (cons t (cons true-states false-states)) | (cons nil err)
[[nodiscard]] AlVal xan_vc_eval_cond(auto expr, auto env, auto st, auto genv) {
  if (al_eq(expr, true)) {
    return al_cons(true, al_cons(al_list(st), nullptr));
  } else if (al_is_null(expr)) {
    return al_cons(true, al_cons(nullptr, al_list(st)));
  } else if (al_is_sym(expr)) {
    if (!(al_has(env, expr))) {
      return xan_err_cat("Unbound variable in condition: ", al_str(expr));
    } else {
      const auto bk = al_get(env, expr);
      const auto vid = al_head(bk);
      const auto k = al_tail(bk);
      if (al_eq(k, al_sym("null"))) {
        return al_cons(true, al_cons(nullptr, al_list(st)));
      } else if (!al_truthy(xan_boolish_kind_p(k))) {
        return xan_err_cat("Non-bool variable used as condition: ", al_str(expr));
      } else {
        return xan_let_ok(
          (t_pr(xan_vc_prune_states(al_list(xan_st_add_tne(st, vid, xan_st_false_id())), nullptr)))(f_pr(xan_vc_prune_states(al_list(xan_st_add_teq(st, vid, xan_st_false_id())), nullptr))),
          al_cons(true, al_cons(t_pr, f_pr))
        );
      }
    }
  } else if (al_is_pair(expr) && al_truthy(xan_proper_list_p(expr)) && al_is_sym(al_head(expr))) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto alen = xan_proper_list_len(args);
    if (al_has(env, hd)) {
      return al_cons(nullptr, al_cat("Hygiene violation: cannot call local variable '", al_str(hd), "' in condition"));
    } else if (al_eq(hd, al_sym("not"))) {
      if (!(alen == int64_t{1})) {
        return xan_err_cat("Arity error: 'not' expects 1 argument, got ", al_str(alen));
      } else {
        return xan_let_ok(
          (r(xan_vc_eval_cond(al_head(args), env, st, genv)))(),
          al_cons(true, al_cons(al_tail(r), al_head(r)))
        );
      }
    } else if (al_eq(hd, al_sym("and"))) {
      return xan_vc_cond_and(args, env, al_list(st), nullptr, genv);
    } else if (al_eq(hd, al_sym("or"))) {
      return xan_vc_cond_or(args, env, nullptr, al_list(st), genv);
    } else if (al_eq(hd, al_sym("<")) ||
      al_eq(hd, al_sym("<=")) ||
      al_eq(hd, al_sym(">")) ||
      al_eq(hd, al_sym(">=")) ||
      al_eq(hd, al_sym("=")) ||
      al_eq(hd, al_sym("fx<")) ||
      al_eq(hd, al_sym("fx<=")) ||
      al_eq(hd, al_sym("fx>")) ||
      al_eq(hd, al_sym("fx>=")) ||
      al_eq(hd, al_sym("fx="))) {
      if (!(alen == int64_t{2})) {
        return al_cons(nullptr, al_cat("Arity error: '", al_str(hd), "' expects 2 arguments, got ", al_str(alen)));
      } else {
        const auto is_fx = (al_eq(hd, al_sym("fx<")) ||
          al_eq(hd, al_sym("fx<=")) ||
          al_eq(hd, al_sym("fx>")) ||
          al_eq(hd, al_sym("fx>=")) ||
          al_eq(hd, al_sym("fx=")));
        return xan_let_ok(
          (ar(xan_vc_eval_args(args, env, st, genv)))(),
          xan_vc_cond_cmp_brs(hd, is_fx, ar, nullptr, nullptr)
        );
      }
    } else if (al_eq(hd, al_sym("equal"))) {
      if (!(alen == int64_t{2})) {
        return xan_err_cat("Arity error: 'equal' expects 2 arguments, got ", al_str(alen));
      } else {
        return xan_let_ok(
          (ar(xan_vc_eval_args(args, env, st, genv)))(),
          xan_vc_cond_equal_brs(ar, genv, nullptr, nullptr)
        );
      }
    } else if (al_eq(hd, al_sym("eq"))) {
      if (!(alen == int64_t{2})) {
        return xan_err_cat("Arity error: 'eq' expects 2 arguments, got ", al_str(alen));
      } else {
        return xan_let_ok(
          (ar(xan_vc_eval_args(args, env, st, genv)))(),
          xan_vc_cond_eq_brs(ar, nullptr, nullptr)
        );
      }
    } else if (al_eq(hd, al_sym("null")) || al_eq(hd, al_sym("pairp"))) {
      if (!(alen == int64_t{1})) {
        return al_cons(nullptr, al_cat("Arity error: '", al_str(hd), "' expects 1 argument, got ", al_str(alen)));
      } else {
        return xan_let_ok(
          (ar(xan_vc_eval(al_head(args), env, st, genv, nullptr)))(),
          xan_vc_cond_list_pred(hd, ar, nullptr, nullptr)
        );
      }
    } else if (al_eq(hd, al_sym("fixnump"))) {
      if (!(alen == int64_t{1})) {
        return al_cons(nullptr, al_cat("Arity error: 'fixnump' expects 1 argument, got ", al_str(alen)));
      } else {
        return xan_let_ok(
          (ar(xan_vc_eval(al_head(args), env, st, genv, nullptr)))(),
          xan_vc_cond_fixnump(ar, nullptr, nullptr)
        );
      }
    } else if (al_truthy(xan_type_pred_op_p(hd))) {
      if (!(alen == int64_t{1})) {
        return al_cons(nullptr, al_cat("Arity error: '", al_str(hd), "' expects 1 argument, got ", al_str(alen)));
      } else {
        return xan_let_ok(
          (ar(xan_vc_eval(al_head(args), env, st, genv, nullptr)))(),
          xan_vc_cond_type_pred(hd, ar, nullptr, nullptr)
        );
      }
    } else if (al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) {
      if (alen < int64_t{2}) {
        return al_cons(nullptr, al_cat("Malformed ", al_str(hd), " in condition"));
      } else {
        return xan_let_ok(
          (br(
            xan_vc_eval_let_binds(
              al_head(args),
              env,
              al_list(al_cons(env, st)),
              al_eq(hd, al_sym("let*")),
              genv
            )
          ))(),
          xan_vc_cond_over_env_sts(al_tail(args), br, genv, nullptr, nullptr)
        );
      }
    } else {
      return xan_let_ok(
        (er(xan_vc_eval(expr, env, st, genv, al_sym("bool"))))(),
        xan_vc_cond_from_bool_brs(er, nullptr, nullptr)
      );
    }
  } else {
    return al_cons(nullptr, "Unsupported expression in boolean condition");
  }
}

/// Extract bare states from a list of (env . state) pairs.
[[nodiscard]] AlVal xan_vc_ests_states(auto ests, auto acc) {
  if (al_is_null(ests)) {
    return al_reverse(acc);
  } else {
    return xan_vc_ests_states(al_tail(ests), al_cons(al_tail(al_head(ests)), acc));
  }
}

/// Symbolically split states across short-circuiting (and ...), narrowing non-null vars across conjuncts.
[[nodiscard]] AlVal xan_vc_cond_and_ests(auto args, auto tests, auto fsts, auto genv) {
  if (al_is_null(args) || al_is_null(tests)) {
    return al_cons(true, al_cons(xan_vc_ests_states(tests, nullptr), fsts));
  } else {
    return xan_let_ok(
      (r(xan_vc_cond_map_ests(al_head(args), tests, genv, nullptr, nullptr)))(),
      xan_vc_cond_and_ests(
        al_tail(args),
        al_head(r),
        xan_append_fast(fsts, xan_vc_ests_states(al_tail(r), nullptr)),
        genv
      )
    );
  }
}

/// Symbolically split states across short-circuiting (and ...), collecting surviving true and false path sets.
[[nodiscard]] AlVal xan_vc_cond_and(auto args, auto env, auto tsts, auto fsts, auto genv) {
  return xan_vc_cond_and_ests(args, xan_vc_tag_env(env, tsts, nullptr), fsts, genv);
}

/// Symbolically split states across short-circuiting (or ...), narrowing non-null vars across falsy disjuncts.
[[nodiscard]] AlVal xan_vc_cond_or_ests(auto args, auto tsts, auto fests, auto genv) {
  if (al_is_null(args) || al_is_null(fests)) {
    return al_cons(true, al_cons(tsts, xan_vc_ests_states(fests, nullptr)));
  } else {
    return xan_let_ok(
      (r(xan_vc_cond_map_ests(al_head(args), fests, genv, nullptr, nullptr)))(),
      xan_vc_cond_or_ests(
        al_tail(args),
        xan_append_fast(tsts, xan_vc_ests_states(al_head(r), nullptr)),
        al_tail(r),
        genv
      )
    );
  }
}

/// Symbolically split states across short-circuiting (or ...), collecting surviving true and false path sets.
[[nodiscard]] AlVal xan_vc_cond_or(auto args, auto env, auto tsts, auto fsts, auto genv) {
  return xan_vc_cond_or_ests(args, tsts, xan_vc_tag_env(env, fsts, nullptr), genv);
}

/// Evaluate a boolean predicate across a list of states and partition into true- and false-state lists.
[[nodiscard]] AlVal xan_vc_cond_map_list(auto pred, auto env, auto sts, auto genv, auto tacc, auto facc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_cons(al_reverse(tacc), al_reverse(facc)));
  } else {
    return xan_let_ok(
      (r(xan_vc_eval_cond(pred, env, al_head(sts), genv)))(),
      xan_vc_cond_map_list(
        pred,
        env,
        al_tail(sts),
        genv,
        xan_rev_append(al_head(r), tacc),
        xan_rev_append(al_tail(r), facc)
      )
    );
  }
}

/// Evaluate a let/let* body as a boolean condition across each bound (env . state) branch.
[[nodiscard]] AlVal xan_vc_cond_over_env_sts(auto body, auto ests, auto genv, auto tacc, auto facc) {
  if (al_is_null(ests)) {
    return al_cons(true, al_cons(al_reverse(tacc), al_reverse(facc)));
  } else {
    const auto es = al_head(ests);
    const auto env1 = al_head(es);
    const auto st1 = al_tail(es);
    if (al_is_null(al_tail(body))) {
      return xan_let_ok(
        (r(xan_vc_eval_cond(al_head(body), env1, st1, genv)))(),
        xan_vc_cond_over_env_sts(
          body,
          al_tail(ests),
          genv,
          xan_rev_append(al_head(r), tacc),
          xan_rev_append(al_tail(r), facc)
        )
      );
    } else {
      return xan_let_ok(
        (er(xan_vc_eval_progn(body, env1, st1, genv, al_sym("bool"))))(fr(xan_vc_cond_from_bool_brs(er, nullptr, nullptr))),
        xan_vc_cond_over_env_sts(
          body,
          al_tail(ests),
          genv,
          xan_rev_append(al_head(fr), tacc),
          xan_rev_append(al_tail(fr), facc)
        )
      );
    }
  }
}

/// Finish a condition split: prune the reversed true/false state accumulators and return (cons t (true . false)).
// local
[[nodiscard]] AlVal xan_vc_prune_split(auto tacc, auto facc) {
  return xan_let_ok(
    (tp(xan_vc_prune_states(al_reverse(tacc), nullptr)))(fp(xan_vc_prune_states(al_reverse(facc), nullptr))),
    al_cons(true, al_cons(tp, fp))
  );
}

/// Prepend the two strict-inequality states a < b and b < a (the integer disequality a != b) onto acc.
// local
[[nodiscard]] AlVal xan_st_int_ne_states(auto st, auto a, auto b, auto acc) {
  return al_cons(xan_st_add_le(st, xan_lin_lt(b, a)), al_cons(xan_st_add_le(st, xan_lin_lt(a, b)), acc));
}

/// Split bool-valued expression branches into truthy (val != nil) and falsy (val = nil) path states.
[[nodiscard]] AlVal xan_vc_cond_from_bool_brs(auto brs, auto tacc, auto facc) {
  if (al_is_null(brs)) {
    return xan_vc_prune_split(tacc, facc);
  } else {
    const auto b = al_head(brs);
    const auto vid = al_at_c<0>(b);
    const auto k = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    if (!al_truthy(xan_boolish_kind_p(k))) {
      return xan_err_cat("Expected bool expression in condition, got ", al_str(k));
    } else {
      return xan_vc_cond_from_bool_brs(
        al_tail(brs),
        al_cons(xan_st_add_tne(st, vid, xan_st_false_id()), tacc),
        al_cons(xan_st_add_teq(st, vid, xan_st_false_id()), facc)
      );
    }
  }
}

/// Admissible int operand kinds for a comparison (or a validated-result arithmetic op): both validated, or exactly
/// one unvalidated and non-fx (the runtime traps on any non-integer operand there, so exact integer semantics hold).
[[nodiscard]] AlVal xan_int_operands_ok_p(auto ka, auto kb, auto is_fx) {
  if (al_truthy(is_fx)) {
    return (al_eq(ka, al_sym("int")) && al_eq(kb, al_sym("int")));
  } else {
    return al_or(
      al_and(xan_int_k_p(ka), [&]() -> AlVal { return xan_int_k_p(kb); }),
      [&]() -> AlVal {
        return al_or(
          al_and(xan_int_k_p(ka), [&]() -> AlVal { return xan_utd_int_p(kb); }),
          [&]() -> AlVal {
            return al_and(xan_utd_int_p(ka), [&]() -> AlVal { return xan_int_k_p(kb); });
          }
        );
      }
    );
  }
}

/// True for the exact unbounded integer kind, validated or read back unvalidated. Arithmetic over one may never
/// report the fix61-bounded `i64` kind: a downstream `i64` boundary assumes a range from that kind, and nothing
/// ever proved one for an exact `int`.
[[nodiscard]] AlVal xan_exint_ish_p(auto k) {
  return al_or(
    al_eq(k, al_sym("exint")),
    [&]() -> AlVal {
      return al_and(xan_utd_p(k), [&]() -> AlVal { return al_eq(al_tail(k), al_sym("exint")); });
    }
  );
}

/// Result kind of a non-fx int arithmetic op, or nil when inadmissible: two unvalidated operands give an unvalidated
/// result (float + float does not trap), any validated operand gives a validated int (mixed operands trap). An
/// exact `int` operand carries its exactness into the result, so the result never crosses an `i64` boundary free.
[[nodiscard]] AlVal xan_arith_result_kind(auto ka, auto kb, auto is_fx) {
  const auto ex = al_or(xan_exint_ish_p(ka), [&]() -> AlVal { return xan_exint_ish_p(kb); });
  if (al_truthy(xan_int_operands_ok_p(ka, kb, is_fx))) {
    if (al_truthy(ex)) {
      return al_sym("exint");
    } else {
      return al_sym("int");
    }
  } else if ((!al_truthy(is_fx)) && al_truthy(xan_utd_int_p(ka)) && al_truthy(xan_utd_int_p(kb))) {
    if (al_truthy(ex)) {
      return al_cons(al_sym("utd"), al_sym("exint"));
    } else {
      return al_cons(al_sym("utd"), al_sym("int"));
    }
  } else {
    return nullptr;
  }
}

/// Split numeric comparison branches (<, <=, >, >=, =, fx*) into true/false linear constraints, proving fixnum bounds on fx*.
[[nodiscard]] AlVal xan_vc_cond_cmp_brs(auto op, auto is_fx, auto brs, auto tacc, auto facc) {
  if (al_is_null(brs)) {
    return xan_vc_prune_split(tacc, facc);
  } else {
    const auto b = al_head(brs);
    const auto a = al_nth(int64_t{0}, al_at_c<0>(b));
    const auto v2 = al_nth(int64_t{1}, al_at_c<0>(b));
    const auto ka = al_nth(int64_t{0}, al_at_c<1>(b));
    const auto kb = al_nth(int64_t{1}, al_at_c<1>(b));
    const auto st0 = al_at_c<2>(b);
    if (!(al_truthy(xan_int_operands_ok_p(ka, kb, is_fx)))) {
      return al_cons(nullptr, al_cat("Numeric comparison '", al_str(op), "' requires int operands, got ", al_str(ka), " and ", al_str(kb)));
    } else {
      return xan_let_ok(
        (sr(
          [&]() -> AlVal {
            if (al_truthy(is_fx)) {
              return xan_let_ok(
                (r1(
                  xan_vc_prove_range(
                    st0,
                    a,
                    xan_fx_min(),
                    xan_fx_max(),
                    al_cat(al_str(op), " lhs fixnum")
                  )
                ))(),
                xan_vc_prove_range(
                  r1,
                  v2,
                  xan_fx_min(),
                  xan_fx_max(),
                  al_cat(al_str(op), " rhs fixnum")
                )
              );
            } else if (al_truthy(xan_utd_p(ka))) {
              return xan_st_event(st0, al_sym("int"), al_list(a));
            } else if (al_truthy(xan_utd_p(kb))) {
              return xan_st_event(st0, al_sym("int"), al_list(v2));
            } else {
              return al_cons(true, st0);
            }
          }()
        ))(),
        [&]() -> AlVal {
          const auto st = sr;
          const auto is_lt = (al_eq(op, al_sym("<")) ||
            al_eq(op, al_sym("fx<")) ||
            al_eq(op, al_sym("<=")) ||
            al_eq(op, al_sym("fx<=")));
          const auto is_gt = (al_eq(op, al_sym(">")) ||
            al_eq(op, al_sym("fx>")) ||
            al_eq(op, al_sym(">=")) ||
            al_eq(op, al_sym("fx>=")));
          const auto strict = (al_eq(op, al_sym("<")) ||
            al_eq(op, al_sym("fx<")) ||
            al_eq(op, al_sym(">")) ||
            al_eq(op, al_sym("fx>")));
          const auto x = al_if(al_truthy(is_gt), [&]() { return v2; }, [&]() { return a; });
          const auto y = al_if(al_truthy(is_gt), [&]() { return a; }, [&]() { return v2; });
          if (al_truthy(is_lt) || al_truthy(is_gt)) {
            return xan_vc_cond_cmp_brs(
              op,
              is_fx,
              al_tail(brs),
              al_cons(xan_st_add_le(
                st,
                al_if(al_truthy(strict), [&]() { return xan_lin_lt(x, y); }, [&]() { return xan_lin_diff(x, y); })
              ), tacc),
              al_cons(xan_st_add_le(
                st,
                al_if(al_truthy(strict), [&]() { return xan_lin_diff(y, x); }, [&]() { return xan_lin_lt(y, x); })
              ), facc)
            );
          } else {
            return xan_vc_cond_cmp_brs(
              op,
              is_fx,
              al_tail(brs),
              al_cons(xan_st_add_teq(st, a, v2), tacc),
              xan_st_int_ne_states(st, a, v2, facc)
            );
          }
        }()
      );
    }
  }
}

/// Coinductive check: does kind k have exact mathematical equality (no IEEE-754 floats or untyped containers)?
[[nodiscard]] AlVal xan_kind_list_decidable_eq_p(auto ks, auto smap, auto dmap, auto seen) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_truthy(xan_kind_decidable_eq_p(al_head(ks), smap, dmap, seen))) {
    return xan_kind_list_decidable_eq_p(al_tail(ks), smap, dmap, seen);
  } else {
    return nullptr;
  }
}

/// Coinductively check that every field of every variant of an ADT supports exact mathematical equality.
[[nodiscard]] AlVal xan_data_variants_decidable_eq_p(auto vs, auto tp_bind, auto smap, auto dmap, auto seen) {
  if (al_is_null(vs)) {
    return true;
  } else {
    const auto fkr = xan_vc_field_kinds(al_tail(al_head(vs)), smap, dmap, tp_bind, nullptr);
    if (al_truthy(al_head(fkr)) &&
      al_truthy(xan_kind_list_decidable_eq_p(al_tail(fkr), smap, dmap, seen))) {
      return xan_data_variants_decidable_eq_p(al_tail(vs), tp_bind, smap, dmap, seen);
    } else {
      return nullptr;
    }
  }
}

/// Coinductively decide whether a semantic kind has exact equality (forbidding IEEE-754 floats and untyped containers).
[[nodiscard]] AlVal xan_kind_decidable_eq_p(auto k, auto smap, auto dmap, auto seen) {
  if (al_truthy(xan_int_k_p(k)) ||
    al_eq(k, al_sym("bool")) ||
    al_eq(k, al_sym("null")) ||
    al_eq(k, al_sym("str")) ||
    al_eq(k, al_sym("sym")) ||
    al_eq(k, al_sym("empty-list")) ||
    al_eq(k, al_sym("i64vec")) ||
    al_eq(k, al_sym("i32vec")) ||
    al_eq(k, al_sym("u8vec"))) {
    return true;
  } else if (al_truthy(xan_t12_symset_k_p(k))) {
    return true;
  } else if (al_eq(k, al_sym("float")) ||
    al_eq(k, al_sym("num")) ||
    al_eq(k, al_sym("f32vec")) ||
    al_eq(k, al_sym("f64vec")) ||
    al_eq(k, al_sym("vec")) ||
    al_eq(k, al_sym("map")) ||
    al_eq(k, al_sym("list"))) {
    return nullptr;
  } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("list"))) {
    return xan_kind_decidable_eq_p(al_tail(k), smap, dmap, seen);
  } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("opt"))) {
    return xan_kind_decidable_eq_p(al_tail(k), smap, dmap, seen);
  } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("union"))) {
    return xan_kind_list_decidable_eq_p(al_tail(k), smap, dmap, seen);
  } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("pair"))) {
    return al_and(
      xan_kind_decidable_eq_p(al_head(al_tail(k)), smap, dmap, seen),
      [&]() -> AlVal {
        return xan_kind_decidable_eq_p(al_tail(al_tail(k)), smap, dmap, seen);
      }
    );
  } else if (al_is_pair(k) &&
    (al_eq(al_head(k), al_sym("tuple")) || al_eq(al_head(k), al_sym("values")))) {
    return xan_kind_list_decidable_eq_p(al_tail(k), smap, dmap, seen);
  } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("struct"))) {
    const auto key = al_str(k);
    if (al_has(seen, key)) {
      return true;
    } else if (!(al_has(smap, al_head(al_tail(k))))) {
      return nullptr;
    } else {
      const auto srec = al_get(smap, al_head(al_tail(k)));
      const auto tp_bind = xan_bind_tparams(al_at_c<0>(srec), al_tail(al_tail(k)), AlMap{});
      const auto fkr = xan_vc_field_kinds(al_at_c<1>(srec), smap, dmap, tp_bind, nullptr);
      return al_and(
        al_head(fkr),
        [&]() -> AlVal {
          return xan_kind_list_decidable_eq_p(al_tail(fkr), smap, dmap, al_put(seen, key, true));
        }
      );
    }
  } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("data"))) {
    const auto key = al_str(k);
    if (al_has(seen, key)) {
      return true;
    } else if (!(al_has(dmap, al_head(al_tail(k))))) {
      return nullptr;
    } else {
      const auto drec = al_get(dmap, al_head(al_tail(k)));
      const auto tp_bind = xan_bind_tparams(al_at_c<0>(drec), al_tail(al_tail(k)), AlMap{});
      return xan_data_variants_decidable_eq_p(
        al_at_c<1>(drec),
        tp_bind,
        smap,
        dmap,
        al_put(seen, key, true)
      );
    }
  } else {
    return nullptr;
  }
}

/// May runtime `equal` on validated values of kind k be modelled as term equality? Only for scalars: elements,
/// fields and payloads are never checked (NaN, floats, forged slots), so structural equal can be non-reflexive.
[[nodiscard]] AlVal xan_kind_runtime_equal_p(auto k) {
  return al_or(
    xan_int_k_p(k),
    [&]() -> AlVal {
      return al_or(
        al_eq(k, al_sym("bool")),
        [&]() -> AlVal {
          return al_or(
            al_eq(k, al_sym("str")),
            [&]() -> AlVal {
              return al_or(
                al_eq(k, al_sym("sym")),
                [&]() -> AlVal {
                  return al_or(
                    al_eq(k, al_sym("empty-list")),
                    [&]() -> AlVal {
                      return al_or(
                        xan_t12_symset_k_p(k),
                        [&]() -> AlVal {
                          return (al_eq(k, al_sym("i64vec")) || al_eq(k, al_sym("i32vec")) || al_eq(k, al_sym("u8vec")));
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

/// Split (equal a b) branches into equality and disequality states, failing closed on floats or mismatched types.
[[nodiscard]] AlVal xan_vc_cond_equal_brs(auto brs, auto genv, auto tacc, auto facc) {
  if (al_is_null(brs)) {
    return xan_vc_prune_split(tacc, facc);
  } else {
    const auto b = al_head(brs);
    const auto a = al_nth(int64_t{0}, al_at_c<0>(b));
    const auto v2 = al_nth(int64_t{1}, al_at_c<0>(b));
    const auto ka = al_nth(int64_t{0}, al_at_c<1>(b));
    const auto kb = al_nth(int64_t{1}, al_at_c<1>(b));
    const auto st = al_at_c<2>(b);
    if (al_truthy(xan_utd_p(ka)) || al_truthy(xan_utd_p(kb))) {
      return al_cons(nullptr, al_cat("equal is unmodeled on an unvalidated value (container element, ADT payload, generic field or bool): ", al_str(ka), " / ", al_str(kb)));
    } else if ((al_eq(ka, al_sym("bool")) || al_eq(ka, al_sym("null"))) &&
      (al_eq(kb, al_sym("bool")) || al_eq(kb, al_sym("null")))) {
      return xan_vc_cond_equal_brs(
        al_tail(brs),
        genv,
        al_cons(xan_st_add_teq(st, a, v2), tacc),
        al_cons(xan_st_add_tne(st, a, v2), facc)
      );
    } else if (!(al_truthy(xan_kind_compat_p(ka, kb)) || al_truthy(xan_kind_compat_p(kb, ka)))) {
      return al_cons(nullptr, al_cat("equal requires matching types, got ", al_str(ka), " and ", al_str(kb)));
    } else if (!((al_eq(ka, al_sym("empty-list")) && al_truthy(xan_list_kind_p(kb))) ||
      (al_eq(kb, al_sym("empty-list")) && al_truthy(xan_list_kind_p(ka))) ||
      (al_truthy(xan_kind_runtime_equal_p(ka)) && al_truthy(xan_kind_runtime_equal_p(kb))))) {
      return al_cons(nullptr, al_cat("equal is unmodeled on float/container/struct/ADT type: ", al_str(ka), " / ", al_str(kb)));
    } else if (al_truthy(xan_int_k_p(ka))) {
      return xan_vc_cond_equal_brs(
        al_tail(brs),
        genv,
        al_cons(xan_st_add_teq(st, a, v2), tacc),
        xan_st_int_ne_states(st, a, v2, facc)
      );
    } else {
      return xan_vc_cond_equal_brs(
        al_tail(brs),
        genv,
        al_cons(xan_st_add_teq(st, a, v2), tacc),
        al_cons(xan_st_add_tne(st, a, v2), facc)
      );
    }
  }
}

/// Split (eq a b) branches safely on proven 61-bit fixnums, booleans, and symbols, rejecting heap/BigInt eq.
[[nodiscard]] AlVal xan_vc_cond_eq_brs(auto brs, auto tacc, auto facc) {
  if (al_is_null(brs)) {
    return xan_vc_prune_split(tacc, facc);
  } else {
    const auto b = al_head(brs);
    const auto a = al_nth(int64_t{0}, al_at_c<0>(b));
    const auto v2 = al_nth(int64_t{1}, al_at_c<0>(b));
    const auto ka = al_nth(int64_t{0}, al_at_c<1>(b));
    const auto kb = al_nth(int64_t{1}, al_at_c<1>(b));
    const auto st0 = al_at_c<2>(b);
    if (al_truthy(xan_int_k_p(ka)) && al_truthy(xan_int_k_p(kb))) {
      return xan_let_ok(
        (r1(xan_vc_prove_range(st0, a, xan_fx_min(), xan_fx_max(), "eq lhs fixnum")))(r2(xan_vc_prove_range(r1, v2, xan_fx_min(), xan_fx_max(), "eq rhs fixnum"))),
        xan_vc_cond_eq_brs(
          al_tail(brs),
          al_cons(xan_st_add_teq(r2, a, v2), tacc),
          xan_st_int_ne_states(r2, a, v2, facc)
        )
      );
    } else if (((al_eq(ka, al_sym("bool")) || al_eq(ka, al_sym("null"))) &&
        (al_eq(kb, al_sym("bool")) || al_eq(kb, al_sym("null")))) ||
      (al_eq(xan_t12_sym_view(ka), al_sym("sym")) && al_eq(xan_t12_sym_view(kb), al_sym("sym"))) ||
      (al_eq(xan_t12_sym_view(xan_strip_utd(ka)), al_sym("sym")) &&
        al_eq(xan_t12_sym_view(kb), al_sym("sym"))) ||
      (al_eq(xan_t12_sym_view(ka), al_sym("sym")) &&
        al_eq(xan_t12_sym_view(xan_strip_utd(kb)), al_sym("sym"))) ||
      (al_is_pair(ka) &&
        al_eq(al_head(ka), al_sym("tparam")) &&
        (al_eq(kb, al_sym("bool")) ||
          al_eq(kb, al_sym("null")) ||
          al_eq(xan_t12_sym_view(kb), al_sym("sym")))) ||
      (al_is_pair(kb) &&
        al_eq(al_head(kb), al_sym("tparam")) &&
        (al_eq(ka, al_sym("bool")) ||
          al_eq(ka, al_sym("null")) ||
          al_eq(xan_t12_sym_view(ka), al_sym("sym"))))) {
      return xan_vc_cond_eq_brs(
        al_tail(brs),
        al_cons(xan_st_add_teq(st0, a, v2), tacc),
        al_cons(xan_st_add_tne(st0, a, v2), facc)
      );
    } else {
      return al_cons(nullptr, al_cat("eq is unmodeled/unsafe on heap or mismatched types: ", al_str(ka), ", ", al_str(kb)));
    }
  }
}

/// Return true if every member kind in a list is a validated non-null kind.
[[nodiscard]] AlVal xan_all_nonnull_validated_p(auto ks) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_truthy(xan_nonnull_validated_kind_p(al_head(ks)))) {
    return xan_all_nonnull_validated_p(al_tail(ks));
  } else {
    return nullptr;
  }
}

/// Return true if a validated kind can never hold runtime nil (so (null x) is always false).
[[nodiscard]] AlVal xan_nonnull_validated_kind_p(auto k) {
  if (al_truthy(xan_t12_symset_k_p(k))) {
    return true;
  } else if (al_truthy(xan_int_k_p(k)) ||
    al_eq(k, al_sym("num")) ||
    al_eq(k, al_sym("float")) ||
    al_eq(k, al_sym("str")) ||
    al_eq(k, al_sym("sym")) ||
    al_eq(k, al_sym("slice")) ||
    al_eq(k, al_sym("strbuf")) ||
    al_eq(k, al_sym("ext-bytes")) ||
    al_eq(k, al_sym("mut-bytes")) ||
    al_eq(k, al_sym("pid")) ||
    al_eq(k, al_sym("i64vec")) ||
    al_eq(k, al_sym("i32vec")) ||
    al_eq(k, al_sym("u8vec")) ||
    al_eq(k, al_sym("f32vec")) ||
    al_eq(k, al_sym("f64vec")) ||
    al_eq(k, al_sym("vec")) ||
    al_eq(k, al_sym("pvec")) ||
    al_eq(k, al_sym("map")) ||
    al_eq(k, al_sym("pair")) ||
    al_eq(k, al_sym("fn"))) {
    return true;
  } else if (al_is_pair(k)) {
    const auto tag = al_head(k);
    return al_or(
      al_eq(tag, al_sym("vec")),
      [&]() -> AlVal {
        return al_or(
          al_eq(tag, al_sym("pvec")),
          [&]() -> AlVal {
            return al_or(
              al_eq(tag, al_sym("map")),
              [&]() -> AlVal {
                return al_or(
                  al_eq(tag, al_sym("pair")),
                  [&]() -> AlVal {
                    return al_or(
                      al_eq(tag, al_sym("pid")),
                      [&]() -> AlVal {
                        return al_or(
                          al_eq(tag, al_sym("fn")),
                          [&]() -> AlVal {
                            return al_or(
                              al_eq(tag, al_sym("fn-eff")),
                              [&]() -> AlVal {
                                return al_or(
                                  al_eq(tag, al_sym("tuple")),
                                  [&]() -> AlVal {
                                    return al_or(
                                      al_eq(tag, al_sym("struct")),
                                      [&]() -> AlVal {
                                        return al_or(
                                          al_eq(tag, al_sym("data")),
                                          [&]() -> AlVal {
                                            return al_and(
                                              al_eq(tag, al_sym("union")),
                                              [&]() -> AlVal {
                                                return xan_all_nonnull_validated_p(al_tail(k));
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

/// Recognize the 1-argument runtime type-discriminating predicates modeled for union and optional narrowing.
[[nodiscard]] AlVal xan_type_pred_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("stringp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("numberp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64p"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("symbolp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pidp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("slicep"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("strbufp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("ext-bytes-p"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mut-bytes-p"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mapp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("functionp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pvecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vecp"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64-vecp"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Recognize any 1-argument narrowing predicate (null, pairp, fixnump, or a runtime type predicate).
[[nodiscard]] AlVal xan_narrow_pred_op_p(auto op) {
  return al_or(
    al_eq(op, al_sym("null")),
    [&]() -> AlVal {
      return al_or(
        al_eq(op, al_sym("pairp")),
        [&]() -> AlVal {
          return al_or(al_eq(op, al_sym("fixnump")), [&]() -> AlVal { return xan_type_pred_op_p(op); });
        }
      );
    }
  );
}

/// Kind a `fixnump` receiver takes in the TRUE branch, or `nil` when nothing is learned. `fixnump`
/// holds exactly for an exact integer inside the 61-bit tagged-fixnum range `[-2^60, 2^60 - 1]`, so
/// an `int` (`exint`), `num` or untyped receiver narrows to the bounded `i64` kind there. It is a
/// refinement, not a disjoint runtime tag, so no branch is ever pruned and the false branch and any
/// unvalidated (`utd`) operand keep the kind they already had.
[[nodiscard]] AlVal xan_fixnump_true_kind(auto k) {
  if (al_truthy(xan_utd_p(k))) {
    return nullptr;
  } else if (al_eq(k, al_sym("int"))) {
    return al_sym("int");
  } else if (al_eq(k, al_sym("exint"))) {
    return al_sym("int");
  } else if (al_eq(k, al_sym("num"))) {
    return al_sym("int");
  } else if (al_eq(k, al_sym("any"))) {
    return al_sym("int");
  } else {
    return nullptr;
  }
}

/// True when a `fixnump` receiver's kind is an exact-integer kind, so the narrowed term may be
/// equated with the original one in LIA instead of standing free.
[[nodiscard]] bool xan_fixnump_int_src_p(auto k) {
  return (al_eq(k, al_sym("int")) || al_eq(k, al_sym("exint")));
}

/// Classify whether runtime predicate op holds on an atomic (non-opt, non-union) kind k: 'yes (always), 'no (never), or 'maybe.
[[nodiscard]] AlVal xan_pred_kind_match(auto op, auto k) {
  if (al_eq(k, al_sym("any")) || (al_is_pair(k) && al_eq(al_head(k), al_sym("tparam")))) {
    return al_sym("maybe");
  } else if (al_eq(op, al_sym("null"))) {
    if (al_eq(k, al_sym("null")) || al_eq(k, al_sym("empty-list"))) {
      return al_sym("yes");
    } else if (al_eq(k, al_sym("bool")) || al_truthy(xan_list_kind_p(k))) {
      return al_sym("maybe");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("pairp"))) {
    if (al_eq(k, al_sym("pair")) || (al_is_pair(k) && al_eq(al_head(k), al_sym("pair")))) {
      return al_sym("yes");
    } else if (al_eq(k, al_sym("list")) || (al_is_pair(k) && al_eq(al_head(k), al_sym("list")))) {
      return al_sym("maybe");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("stringp"))) {
    if (al_eq(k, al_sym("str"))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("numberp"))) {
    if (al_truthy(xan_int_k_p(k))) {
      return al_sym("yes");
    } else if (al_eq(k, al_sym("num"))) {
      return al_sym("maybe");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("f64p"))) {
    if (al_eq(k, al_sym("float"))) {
      return al_sym("yes");
    } else if (al_eq(k, al_sym("num"))) {
      return al_sym("maybe");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("symbolp"))) {
    if (al_eq(k, al_sym("sym"))) {
      return al_sym("yes");
    } else if (al_truthy(xan_t12_symset_k_p(k))) {
      return al_sym("yes");
    } else if (al_eq(k, al_sym("bool"))) {
      return al_sym("maybe");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("pidp"))) {
    if (al_truthy(xan_pid_kind_p(k))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("slicep"))) {
    if (al_eq(k, al_sym("slice"))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("strbufp"))) {
    if (al_eq(k, al_sym("strbuf"))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("ext-bytes-p"))) {
    if (al_eq(k, al_sym("ext-bytes"))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("mut-bytes-p"))) {
    if (al_eq(k, al_sym("mut-bytes"))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("mapp"))) {
    if (al_eq(k, al_sym("map")) ||
      (al_is_pair(k) && al_eq(al_head(k), al_sym("map"))) ||
      xan_t15_rec_kind_p(k)) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("functionp"))) {
    if (al_eq(k, al_sym("fn")) ||
      (al_is_pair(k) && (al_eq(al_head(k), al_sym("fn")) || al_eq(al_head(k), al_sym("fn-eff"))))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("i64-vecp"))) {
    if (al_eq(k, al_sym("i64vec"))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("i32-vecp"))) {
    if (al_eq(k, al_sym("i32vec"))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("u8-vecp"))) {
    if (al_eq(k, al_sym("u8vec"))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("f32-vecp"))) {
    if (al_eq(k, al_sym("f32vec"))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("f64-vecp"))) {
    if (al_eq(k, al_sym("f64vec"))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("pvecp"))) {
    if (al_eq(k, al_sym("pvec")) || (al_is_pair(k) && al_eq(al_head(k), al_sym("pvec")))) {
      return al_sym("yes");
    } else if (al_truthy(xan_vec_kind_p(k)) || al_truthy(xan_tuple_kind_p(k))) {
      return al_sym("maybe");
    } else {
      return al_sym("no");
    }
  } else if (al_eq(op, al_sym("vecp"))) {
    if ((!xan_t15_rec_kind_p(k)) &&
      (al_truthy(xan_vec_kind_p(k)) ||
        al_truthy(xan_tuple_kind_p(k)) ||
        al_eq(k, al_sym("pvec")) ||
        (al_is_pair(k) && al_eq(al_head(k), al_sym("pvec"))) ||
        (al_is_pair(k) &&
          (al_eq(al_head(k), al_sym("struct")) || al_eq(al_head(k), al_sym("data")))))) {
      return al_sym("yes");
    } else {
      return al_sym("no");
    }
  } else {
    return al_sym("maybe");
  }
}

/// Expand a validated kind (including opt and union) into its flat list of atomic member kinds (with 'null for opt).
[[nodiscard]] AlVal xan_kind_atomic_members(auto k) {
  if (al_truthy(xan_opt_kind_p(k))) {
    return al_cons(al_sym("null"), xan_kind_atomic_members(al_tail(k)));
  } else if (al_truthy(xan_union_kind_p(k))) {
    return al_tail(k);
  } else {
    return al_list(k);
  }
}

/// Filter atomic member kinds according to predicate op and branch polarity (t keeps 'yes/'maybe; nil keeps 'no/'maybe).
[[nodiscard]] AlVal xan_filter_pred_members(auto op, auto polarity, auto ms, auto acc) {
  if (al_is_null(ms)) {
    return al_reverse(acc);
  } else {
    const auto m = al_head(ms);
    const auto r = xan_pred_kind_match(op, m);
    const auto keep = (al_truthy(polarity) ? (!(al_eq(r, al_sym("no")))) : (!(al_eq(r, al_sym("yes")))));
    return xan_filter_pred_members(
      op,
      polarity,
      al_tail(ms),
      al_if(al_truthy(keep), [&]() { return al_cons(m, acc); }, [&]() { return acc; })
    );
  }
}

/// Compute the narrowed semantic kind for a stripped kind k under (op x) = polarity, or nil if that branch is empty.
[[nodiscard]] AlVal xan_narrow_kind_by_pred(auto op, auto polarity, auto k) {
  const auto kept = xan_filter_pred_members(op, polarity, xan_kind_atomic_members(k), nullptr);
  if (al_is_null(kept)) {
    return nullptr;
  } else {
    return xan_make_union_kind(kept);
  }
}

/// Return the unique disjoint runtime type-tag ID (1..19) for a pairwise-exclusive predicate, or nil for pvecp.
[[nodiscard]] AlVal xan_pred_disjoint_tag(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("numberp"))) {
    return int64_t{1};
  } else if (al_equal(xar_case_k, al_sym("stringp"))) {
    return int64_t{2};
  } else if (al_equal(xar_case_k, al_sym("symbolp"))) {
    return int64_t{3};
  } else if (al_equal(xar_case_k, al_sym("f64p"))) {
    return int64_t{4};
  } else if (al_equal(xar_case_k, al_sym("pidp"))) {
    return int64_t{5};
  } else if (al_equal(xar_case_k, al_sym("slicep"))) {
    return int64_t{6};
  } else if (al_equal(xar_case_k, al_sym("mapp"))) {
    return int64_t{7};
  } else if (al_equal(xar_case_k, al_sym("functionp"))) {
    return int64_t{8};
  } else if (al_equal(xar_case_k, al_sym("i64-vecp"))) {
    return int64_t{9};
  } else if (al_equal(xar_case_k, al_sym("i32-vecp"))) {
    return int64_t{10};
  } else if (al_equal(xar_case_k, al_sym("u8-vecp"))) {
    return int64_t{11};
  } else if (al_equal(xar_case_k, al_sym("f32-vecp"))) {
    return int64_t{12};
  } else if (al_equal(xar_case_k, al_sym("f64-vecp"))) {
    return int64_t{13};
  } else if (al_equal(xar_case_k, al_sym("null"))) {
    return int64_t{14};
  } else if (al_equal(xar_case_k, al_sym("pairp"))) {
    return int64_t{15};
  } else if (al_equal(xar_case_k, al_sym("vecp"))) {
    return int64_t{16};
  } else if (al_equal(xar_case_k, al_sym("strbufp"))) {
    return int64_t{17};
  } else if (al_equal(xar_case_k, al_sym("ext-bytes-p"))) {
    return int64_t{18};
  } else if (al_equal(xar_case_k, al_sym("mut-bytes-p"))) {
    return int64_t{19};
  } else {
    return nullptr;
  }
}

/// Return the unique disjoint runtime type-tag ID (1..19) guaranteed for every value of validated kind k, or nil.
[[nodiscard]] AlVal xan_kind_disjoint_tag(auto k) {
  if (al_truthy(xan_int_k_p(k))) {
    return int64_t{1};
  } else if (al_eq(k, al_sym("str"))) {
    return int64_t{2};
  } else if (al_eq(k, al_sym("sym"))) {
    return int64_t{3};
  } else if (al_truthy(xan_t12_symset_k_p(k))) {
    return int64_t{3};
  } else if (al_eq(k, al_sym("float"))) {
    return int64_t{4};
  } else if (al_truthy(xan_pid_kind_p(k))) {
    return int64_t{5};
  } else if (al_eq(k, al_sym("slice"))) {
    return int64_t{6};
  } else if (al_eq(k, al_sym("map")) ||
    (al_is_pair(k) && al_eq(al_head(k), al_sym("map"))) ||
    xan_t15_rec_kind_p(k)) {
    return int64_t{7};
  } else if (al_eq(k, al_sym("fn")) ||
    (al_is_pair(k) && (al_eq(al_head(k), al_sym("fn")) || al_eq(al_head(k), al_sym("fn-eff"))))) {
    return int64_t{8};
  } else if (al_eq(k, al_sym("i64vec"))) {
    return int64_t{9};
  } else if (al_eq(k, al_sym("i32vec"))) {
    return int64_t{10};
  } else if (al_eq(k, al_sym("u8vec"))) {
    return int64_t{11};
  } else if (al_eq(k, al_sym("f32vec"))) {
    return int64_t{12};
  } else if (al_eq(k, al_sym("f64vec"))) {
    return int64_t{13};
  } else if (al_eq(k, al_sym("null")) || al_eq(k, al_sym("empty-list"))) {
    return int64_t{14};
  } else if (al_eq(k, al_sym("pair")) || (al_is_pair(k) && al_eq(al_head(k), al_sym("pair")))) {
    return int64_t{15};
  } else if ((!xan_t15_rec_kind_p(k)) &&
    (al_truthy(xan_vec_kind_p(k)) ||
      al_truthy(xan_tuple_kind_p(k)) ||
      al_eq(k, al_sym("pvec")) ||
      (al_is_pair(k) && al_eq(al_head(k), al_sym("pvec"))) ||
      (al_is_pair(k) &&
        (al_eq(al_head(k), al_sym("struct")) || al_eq(al_head(k), al_sym("data")))))) {
    return int64_t{16};
  } else if (al_eq(k, al_sym("strbuf"))) {
    return int64_t{17};
  } else if (al_eq(k, al_sym("ext-bytes"))) {
    return int64_t{18};
  } else if (al_eq(k, al_sym("mut-bytes"))) {
    return int64_t{19};
  } else {
    return nullptr;
  }
}

/// Record val-tag(root-vid) = tag-num in both LIA and CC tables for kernel-certified predicate disjointness.
[[nodiscard]] AlVal xan_st_assert_val_tag_eq(auto st, auto root_vid, auto tag_num) {
  const auto tr = xan_st_app(st, "val-tag", al_sym("val-tag"), al_list(root_vid), al_sym("int"));
  const auto tid = al_head(tr);
  const auto cr = xan_st_int_const(al_tail(tr), tag_num);
  const auto cid = al_head(cr);
  const auto s1 = xan_st_add_teq(al_tail(cr), tid, cid);
  return xan_st_add_eq_int(
    s1,
    xan_lin_add(xan_lin_var(tid), xan_lin_const((int64_t{0} - tag_num)))
  );
}

/// Record val-tag(root-vid) != tag-num in CC without introducing extra linear branch splits.
[[nodiscard]] AlVal xan_st_assert_val_tag_ne(auto st, auto root_vid, auto tag_num) {
  const auto tr = xan_st_app(st, "val-tag", al_sym("val-tag"), al_list(root_vid), al_sym("int"));
  const auto tid = al_head(tr);
  const auto cr = xan_st_int_const(al_tail(tr), tag_num);
  return xan_st_add_tne(al_tail(cr), tid, al_head(cr));
}

/// Build one true-state and false-state pair for a 1-arg predicate on (vid, k, st), respecting utd non-pruning.
[[nodiscard]] AlVal xan_vc_split_type_pred_one(auto op, auto vid, auto k, auto st) {
  const auto root_vid = xan_vc_narrow_root_vid(vid, al_at_c<1>(st));
  const auto ar = xan_st_app(
    st,
    al_cat("pred:", al_str(op)),
    al_cons(al_sym("pred"), op),
    al_list(root_vid),
    al_sym("bool")
  );
  const auto pid = al_head(ar);
  const auto s1 = al_tail(ar);
  const auto dtag = xan_pred_disjoint_tag(op);
  const auto t_base = [&]() -> AlVal {
    const auto st_t = xan_st_add_tne(s1, pid, xan_st_false_id());
    if (al_is_null(dtag)) {
      return st_t;
    } else {
      return xan_st_assert_val_tag_eq(st_t, root_vid, dtag);
    }
  }();
  const auto f_base = [&]() -> AlVal {
    const auto st_f = xan_st_add_teq(s1, pid, xan_st_false_id());
    if (al_is_null(dtag)) {
      return st_f;
    } else {
      return xan_st_assert_val_tag_ne(st_f, root_vid, dtag);
    }
  }();
  if (al_truthy(xan_utd_p(k))) {
    return al_cons(al_list(t_base), al_list(f_base));
  } else {
    const auto pos_k = xan_narrow_kind_by_pred(op, true, k);
    const auto neg_k = xan_narrow_kind_by_pred(op, nullptr, k);
    const auto ptag = al_if(al_is_null(pos_k), [&]() { return nullptr; }, [&]() { return xan_kind_disjoint_tag(pos_k); });
    const auto ntag = al_if(al_is_null(neg_k), [&]() { return nullptr; }, [&]() { return xan_kind_disjoint_tag(neg_k); });
    const auto t_st = al_if((al_is_null(pos_k) || al_is_null(ptag)), [&]() { return t_base; }, [&]() { return xan_st_assert_val_tag_eq(t_base, root_vid, ptag); });
    const auto f_st = al_if((al_is_null(neg_k) || al_is_null(ntag)), [&]() { return f_base; }, [&]() { return xan_st_assert_val_tag_eq(f_base, root_vid, ntag); });
    if (al_is_null(pos_k)) {
      return al_cons(nullptr, al_list(f_st));
    } else if (al_is_null(neg_k)) {
      return al_cons(al_list(t_st), nullptr);
    } else {
      return al_cons(al_list(t_st), al_list(f_st));
    }
  }
}

/// True when semantic kind `k` is the Wave-T15 struct encoding of a structural record (a map at runtime).
[[nodiscard]] bool xan_t15_rec_kind_p(auto k) {
  return (al_is_pair(k) &&
    al_eq(al_head(k), al_sym("struct")) &&
    al_is_sym(al_head(al_tail(k))) &&
    al_truthy(xan_str_contains_p(al_string_downcase(al_str(al_head(al_tail(k)))), xan_t15_rec_pfx())));
}

/// Split `(fixnump x)` into true/false states. For a validated exact-integer operand (`'int` / `'exint`),
/// `fixnump` is equivalent to `fx-min <= x <= fx-max`, so the true state asserts that range and the false
/// state splits into `x < fx-min` and `x > fx-max`. For other kinds (`num`, `any`, `utd`, non-ints), the
/// true state asserts `val-tag(root) = 1` (pruning provably non-integer kinds) and the false state keeps `pid = false`.
[[nodiscard]] AlVal xan_vc_cond_fixnump(auto brs, auto tacc, auto facc) {
  if (al_is_null(brs)) {
    return xan_vc_prune_split(tacc, facc);
  } else {
    const auto b = al_head(brs);
    const auto vid = al_at_c<0>(b);
    const auto k = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    if (al_truthy(xan_values_kind_p(xan_strip_utd(k)))) {
      return al_cons(nullptr, "fixnump cannot take multi-value (values ...) operand");
    } else {
      const auto root_vid = xan_vc_narrow_root_vid(vid, al_at_c<1>(st));
      const auto ar = xan_st_app(
        st,
        "pred:fixnump",
        al_cons(al_sym("pred"), al_sym("fixnump")),
        al_list(root_vid),
        al_sym("bool")
      );
      const auto pid = al_head(ar);
      const auto s1 = al_tail(ar);
      const auto t_base = xan_st_assert_val_tag_eq(
        xan_st_add_tne(s1, pid, xan_st_false_id()),
        root_vid,
        int64_t{1}
      );
      const auto f_base = xan_st_add_teq(s1, pid, xan_st_false_id());
      if (al_truthy(xan_int_k_p(k))) {
        const auto t_st = xan_st_assume_range(t_base, vid, xan_fx_min(), xan_fx_max());
        const auto f_lo = xan_st_add_le(
          f_base,
          xan_lin_add(xan_lin_var(vid), xan_lin_const((int64_t{1} - xan_fx_min())))
        );
        const auto f_hi = xan_st_add_le(
          f_base,
          xan_lin_add(xan_lin_var_c(vid, int64_t{-1}), xan_lin_const((xan_fx_max() + int64_t{1})))
        );
        return xan_vc_cond_fixnump(
          al_tail(brs),
          al_cons(t_st, tacc),
          al_cons(f_lo, al_cons(f_hi, facc))
        );
      } else {
        const auto dtag = al_if(al_truthy(xan_utd_p(k)), [&]() { return nullptr; }, [&]() { return xan_kind_disjoint_tag(k); });
        if ((!al_is_null(dtag)) && (!(dtag == int64_t{1}))) {
          return xan_vc_cond_fixnump(al_tail(brs), tacc, al_cons(f_base, facc));
        } else {
          return xan_vc_cond_fixnump(al_tail(brs), al_cons(t_base, tacc), al_cons(f_base, facc));
        }
      }
    }
  }
}

/// Split 1-arg type-predicate branches (stringp, numberp, symbolp, pidp, vecp, etc.) into true/false states;
/// unvalidated (utd) operands never prune branches as dead so unverified container elements cannot prove false VCs.
[[nodiscard]] AlVal xan_vc_cond_type_pred(auto op, auto brs, auto tacc, auto facc) {
  if (al_is_null(brs)) {
    return xan_vc_prune_split(tacc, facc);
  } else {
    const auto b = al_head(brs);
    const auto vid = al_at_c<0>(b);
    const auto k = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    if (al_truthy(xan_values_kind_p(xan_strip_utd(k)))) {
      return al_cons(nullptr, al_cat(al_str(op), " cannot take multi-value (values ...) operand"));
    } else {
      const auto sp = xan_vc_split_type_pred_one(op, vid, k, st);
      return xan_vc_cond_type_pred(
        op,
        al_tail(brs),
        xan_rev_append(al_head(sp), tacc),
        xan_rev_append(al_tail(sp), facc)
      );
    }
  }
}

/// Split (null x) and (pairp x) branches using exact list-length, nullable (? T), union (or ...), or bool nil constraints.
[[nodiscard]] AlVal xan_vc_cond_list_pred(auto op, auto brs, auto tacc, auto facc) {
  if (al_is_null(brs)) {
    return xan_vc_prune_split(tacc, facc);
  } else {
    const auto b = al_head(brs);
    const auto vid = al_at_c<0>(b);
    const auto k = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    if (al_eq(op, al_sym("null")) && al_eq(k, al_sym("null"))) {
      return xan_vc_cond_list_pred(op, al_tail(brs), al_cons(st, tacc), facc);
    } else if (al_eq(op, al_sym("pairp")) && al_eq(k, al_sym("null"))) {
      return xan_vc_cond_list_pred(op, al_tail(brs), tacc, al_cons(st, facc));
    } else if (al_eq(op, al_sym("null")) && al_truthy(xan_boolish_kind_p(k))) {
      return xan_vc_cond_list_pred(
        op,
        al_tail(brs),
        al_cons(xan_st_add_teq(st, vid, xan_st_false_id()), tacc),
        al_cons(xan_st_add_tne(st, vid, xan_st_false_id()), facc)
      );
    } else if (al_eq(op, al_sym("null")) &&
      (al_truthy(xan_opt_kind_p(k)) ||
        (al_truthy(xan_utd_p(k)) && al_truthy(xan_opt_kind_p(al_tail(k)))))) {
      const auto bk = xan_strip_utd(k);
      const auto nlr = xan_st_lit(st, nullptr, bk);
      const auto nid = al_head(nlr);
      const auto s1 = al_tail(nlr);
      return xan_vc_cond_list_pred(
        op,
        al_tail(brs),
        al_cons(xan_st_add_teq(s1, vid, nid), tacc),
        al_cons(xan_st_add_tne(s1, vid, nid), facc)
      );
    } else if (al_eq(op, al_sym("null")) && al_truthy(xan_nonnull_validated_kind_p(k))) {
      return xan_vc_cond_list_pred(op, al_tail(brs), tacc, al_cons(st, facc));
    } else if (al_truthy(xan_list_kind_p(k))) {
      const auto lr = xan_st_vlen(st, vid);
      const auto lid = al_head(lr);
      const auto s1 = al_tail(lr);
      const auto eq0 = xan_st_add_eq_int(s1, xan_lin_var(lid));
      const auto ge1 = xan_st_add_le(
        s1,
        xan_lin_add(xan_lin_var_c(lid, int64_t{-1}), xan_lin_const(int64_t{1}))
      );
      if (al_eq(op, al_sym("null"))) {
        return xan_vc_cond_list_pred(op, al_tail(brs), al_cons(eq0, tacc), al_cons(ge1, facc));
      } else {
        return xan_vc_cond_list_pred(op, al_tail(brs), al_cons(ge1, tacc), al_cons(eq0, facc));
      }
    } else if (al_truthy(xan_union_kind_p(xan_strip_utd(k))) ||
      (al_is_pair(xan_strip_utd(k)) && al_eq(al_head(xan_strip_utd(k)), al_sym("tparam"))) ||
      (al_eq(op, al_sym("pairp")) &&
        (al_truthy(xan_opt_kind_p(xan_strip_utd(k))) ||
          al_truthy(xan_nonnull_validated_kind_p(xan_strip_utd(k)))))) {
      const auto sp = xan_vc_split_type_pred_one(op, vid, k, st);
      return xan_vc_cond_list_pred(
        op,
        al_tail(brs),
        xan_rev_append(al_head(sp), tacc),
        xan_rev_append(al_tail(sp), facc)
      );
    } else {
      return al_cons(nullptr, al_cat(al_str(op), " requires list, union, or nullable operand in verified contract, got ", al_str(k)));
    }
  }
}

/// Evaluate let / par-let / let* bindings -> (cons t (list (cons new-env st))) | (cons nil err)
[[nodiscard]] AlVal xan_vc_eval_let_binds(auto binds, auto outer_env, auto ests, auto seq_p, auto genv) {
  if (al_is_null(binds)) {
    return al_cons(true, ests);
  } else {
    const auto b = al_head(binds);
    const auto lp = xan_let_lhs_parts(al_head(b));
    const auto nm = al_head(lp);
    const auto ty = al_tail(lp);
    const auto want = al_if(al_truthy(ty), [&]() { return xan_type_kind(ty, xan_ge_smap(genv), xan_ge_dmap(genv), xan_ge_tparams(genv)); }, [&]() { return nullptr; });
    const auto rhs = al_head(al_tail(b));
    return xan_let_ok(
      (_ty(
        [&]() -> AlVal {
          if (al_truthy(ty) &&
            al_truthy(xan_type_mentions_future_p(ty, xan_ge_smap(genv), xan_ge_dmap(genv), AlMap{}))) {
            return al_cons(nullptr, al_cat("Verification error in let binding ", al_str(nm), ": future / (future T) is impure concurrency and fails closed"));
          } else if (al_truthy(ty) && al_is_null(want)) {
            return xan_err_cat("Unsupported typed let binding: ", al_str(nm));
          } else {
            return al_cons(true, nullptr);
          }
        }()
      ))(r(xan_vc_eval_one_bind(nm, rhs, want, outer_env, ests, seq_p, genv, nullptr))),
      al_if((xan_proper_list_len(r) > int64_t{128}), [&]() { return al_cons(nullptr, "Verification failed: branch explosion limit (128) exceeded in let"); }, [&]() { return xan_vc_eval_let_binds(al_tail(binds), outer_env, r, seq_p, genv); })
    );
  }
}

/// Symbolically evaluate one let/let*/par-let binding RHS across active (env . state) pairs and bind its result.
[[nodiscard]] AlVal xan_vc_eval_one_bind(auto nm, auto rhs, auto want, auto outer_env, auto ests, auto seq_p, auto genv, auto acc) {
  if (al_is_null(ests)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto es = al_head(ests);
    const auto cur_env = al_head(es);
    const auto st = al_tail(es);
    const auto eval_env = al_if(al_truthy(seq_p), [&]() { return cur_env; }, [&]() { return outer_env; });
    return xan_let_ok(
      (er(
        xan_vc_eval(
          rhs,
          eval_env,
          st,
          genv,
          al_if(al_eq(want, al_sym("any")), [&]() { return nullptr; }, [&]() { return want; })
        )
      ))(_ty(xan_vc_check_let_kinds(nm, want, er)), nacc(xan_vc_bind_results(nm, want, cur_env, er, acc))),
      xan_vc_eval_one_bind(nm, rhs, want, outer_env, al_tail(ests), seq_p, genv, nacc)
    );
  }
}

/// Check all RHS exit kinds without granting runtime validation that a let annotation does not perform.
[[nodiscard]] AlVal xan_vc_check_let_kinds(auto nm, auto want, auto brs) {
  if (al_is_null(want) || al_eq(want, al_sym("any")) || al_is_null(brs)) {
    return al_cons(true, nullptr);
  } else {
    const auto got = xan_strip_utd(al_at_c<1>(al_head(brs)));
    if (al_truthy(xan_kind_compat_p(got, want)) || (al_is_pair(got) && al_eq(al_head(got), want))) {
      return xan_vc_check_let_kinds(nm, want, al_tail(brs));
    } else {
      return al_cons(nullptr, al_cat("Type mismatch in let binding ", al_str(nm), ": expected ", al_str(want), ", got ", al_str(got)));
    }
  }
}

/// Kind a binder carrying an explicit `int` or `num` annotation takes. Those two annotations are the binder's
/// whole type: `int` grants no fix61 range and `num` is not modelled numerically, so a narrower initializer
/// kind is widened back to the declaration instead of leaking a fixnum fact the declared type does not carry.
[[nodiscard]] AlVal xan_vc_declared_bind_kind(auto want, auto rk) {
  if ((al_eq(want, al_sym("exint")) || al_eq(want, al_sym("num"))) &&
    (!al_truthy(xan_values_kind_p(rk)))) {
    if (al_truthy(xan_utd_p(rk))) {
      return al_cons(al_sym("utd"), want);
    } else {
      return want;
    }
  } else {
    return rk;
  }
}

/// Extend a lexical symbolic environment with a newly bound variable across all result branches, rejecting multi-value (values ...).
[[nodiscard]] AlVal xan_vc_bind_results(auto nm, auto want, auto base_env, auto brs, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, acc);
  } else {
    const auto b = al_head(brs);
    if (al_truthy(xan_values_kind_p(al_at_c<1>(b)))) {
      return al_cons(nullptr, al_cat("Multi-value (values ...) cannot be bound in let/let*/par-let for '", al_str(nm), "' (use bind/mv-let)"));
    } else {
      return xan_vc_bind_results(
        nm,
        want,
        base_env,
        al_tail(brs),
        al_cons(al_cons(al_put(base_env, nm, al_cons(al_at_c<0>(b), xan_vc_declared_bind_kind(want, al_at_c<1>(b)))), al_at_c<2>(b)), acc)
      );
    }
  }
}

/// Evaluate progn over a list of expressions (checking safety on all non-final exprs!)
[[nodiscard]] AlVal xan_vc_eval_progn(auto exprs, auto env, auto st, auto genv, auto exp_k) {
  if (al_is_null(exprs)) {
    return al_cons(nullptr, "Empty progn");
  } else if (al_is_null(al_tail(exprs))) {
    return xan_vc_eval(al_head(exprs), env, st, genv, exp_k);
  } else {
    return xan_let_ok(
      (er(xan_vc_eval(al_head(exprs), env, st, genv, nullptr)))(),
      xan_vc_eval_progn_rest(al_tail(exprs), env, er, genv, exp_k, nullptr)
    );
  }
}

/// Continue evaluating remaining progn expressions across each branch produced by an earlier side expression.
[[nodiscard]] AlVal xan_vc_eval_progn_rest(auto exprs, auto env, auto brs, auto genv, auto exp_k, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (er(xan_vc_eval_progn(exprs, env, al_at_c<2>(al_head(brs)), genv, exp_k)))(),
      xan_vc_eval_progn_rest(exprs, env, al_tail(brs), genv, exp_k, xan_rev_append(er, acc))
    );
  }
}

/// Symbolically evaluate a body expression sequence across every bound (env . state) pair.
[[nodiscard]] AlVal xan_vc_eval_over_ests(auto body, auto ests, auto genv, auto exp_k, auto acc) {
  if (al_is_null(ests)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto es = al_head(ests);
    return xan_let_ok(
      (er(xan_vc_eval_progn(body, al_head(es), al_tail(es), genv, exp_k)))(),
      xan_vc_eval_over_ests(body, al_tail(ests), genv, exp_k, xan_rev_append(er, acc))
    );
  }
}

/// Check constant value of an integer var-id from its term/hyps (for constant divisor/mul detection)
[[nodiscard]] AlVal xan_vc_known_const(auto vid, auto hyps_le) {
  return xan_vc_known_const_loop(vid, hyps_le, nullptr, nullptr);
}

/// Scan unit bounds in linear hypotheses to detect when an integer variable is pinned to an exact constant.
[[nodiscard]] AlVal xan_vc_known_const_loop(auto vid, auto hyps, auto lo, auto hi) {
  if (al_is_null(hyps)) {
    if ((!al_is_null(lo)) && (!al_is_null(hi)) && (lo == hi)) {
      return lo;
    } else {
      return nullptr;
    }
  } else {
    const auto l = al_head(hyps);
    const auto cs = al_tail(l);
    if (al_is_pair(cs) && al_is_null(al_tail(cs)) && (al_head(al_head(cs)) == vid)) {
      const auto s = al_tail(al_head(cs));
      const auto k = al_head(l);
      if (s == int64_t{-1}) {
        return xan_vc_known_const_loop(
          vid,
          al_tail(hyps),
          al_if((al_is_null(lo) || (k > lo)), [&]() { return k; }, [&]() { return lo; }),
          hi
        );
      } else if (s == int64_t{1}) {
        const auto u = (int64_t{0} - k);
        return xan_vc_known_const_loop(
          vid,
          al_tail(hyps),
          lo,
          al_if((al_is_null(hi) || (u < hi)), [&]() { return u; }, [&]() { return hi; })
        );
      } else {
        return xan_vc_known_const_loop(vid, al_tail(hyps), lo, hi);
      }
    } else {
      return xan_vc_known_const_loop(vid, al_tail(hyps), lo, hi);
    }
  }
}

/// Evaluate binary arithmetic op on arg branches
/// Compute exact BigInt 2^k for constant fxshl shift multiplication.
[[nodiscard]] AlVal xan_pow2_loop(auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xan_pow2_loop(al_fx_sub(k, int64_t{1}), (acc * int64_t{2}));
  }
}

/// Prove every integer-typed argument in a call or constructor fits within its required runtime domain [lo, hi].
[[nodiscard]] AlVal xan_vc_prove_int_args_range(auto aids, auto ks, auto lo, auto hi, auto st, auto desc) {
  if (al_is_null(aids)) {
    return al_cons(true, st);
  } else {
    const auto aid = al_head(aids);
    const auto k = al_head(ks);
    if (al_eq(k, al_sym("int"))) {
      return xan_let_ok(
        (r(xan_vc_prove_range(st, aid, lo, hi, desc)))(),
        xan_vc_prove_int_args_range(al_tail(aids), al_tail(ks), lo, hi, r, desc)
      );
    } else {
      return xan_vc_prove_int_args_range(al_tail(aids), al_tail(ks), lo, hi, st, desc);
    }
  }
}

/// Discharge the i64 range of int and (? i64) boundary args: prove it for validated actuals; assume it for unvalidated
/// int args where the boundary has a runtime guard (gs flag); reject unvalidated values at (? i64) boundaries.
[[nodiscard]] AlVal xan_vc_guard_int_args(auto aids, auto aks, auto ks, auto gs, auto lo, auto hi, auto st, auto desc) {
  if (al_is_null(aids)) {
    return al_cons(true, st);
  } else {
    const auto aid = al_head(aids);
    const auto ak = al_head(aks);
    const auto k = al_head(ks);
    const auto g = al_head(gs);
    if (al_truthy(xan_kind_opt_or_union_has_int_p(k))) {
      if (al_eq(ak, al_sym("int"))) {
        return xan_let_ok(
          (r(xan_vc_prove_range(st, aid, lo, hi, desc)))(),
          xan_vc_guard_int_args(
            al_tail(aids),
            al_tail(aks),
            al_tail(ks),
            al_tail(gs),
            lo,
            hi,
            r,
            desc
          )
        );
      } else if (al_truthy(xan_utd_p(ak))) {
        return al_cons(nullptr, al_cat("Unvalidated value cannot cross ", al_str(k), " boundary in ", desc));
      } else {
        return xan_vc_guard_int_args(
          al_tail(aids),
          al_tail(aks),
          al_tail(ks),
          al_tail(gs),
          lo,
          hi,
          st,
          desc
        );
      }
    } else if (!(al_eq(k, al_sym("int")))) {
      return xan_vc_guard_int_args(
        al_tail(aids),
        al_tail(aks),
        al_tail(ks),
        al_tail(gs),
        lo,
        hi,
        st,
        desc
      );
    } else if (al_truthy(xan_utd_int_p(ak))) {
      return xan_vc_guard_int_args(
        al_tail(aids),
        al_tail(aks),
        al_tail(ks),
        al_tail(gs),
        lo,
        hi,
        al_if((al_truthy(g) && al_is_null(xan_st_mode(st))), [&]() { return xan_st_assume_range(st, aid, lo, hi); }, [&]() { return st; }),
        desc
      );
    } else {
      return xan_let_ok(
        (r(xan_vc_prove_range(st, aid, lo, hi, desc)))(),
        xan_vc_guard_int_args(
          al_tail(aids),
          al_tail(aks),
          al_tail(ks),
          al_tail(gs),
          lo,
          hi,
          r,
          desc
        )
      );
    }
  }
}

/// Allocate a fresh int term named nm constrained equal to linear form x, returning (term-id . state).
// local
[[nodiscard]] AlVal xan_st_fresh_int_eq(auto st, auto nm, auto x) {
  const auto ar = xan_st_alloc_fresh(st, std::vector<AlVal>{al_sym("var"), nm, al_sym("int")});
  const auto rid = al_head(ar);
  return al_cons(rid, xan_st_add_eq_int(al_tail(ar), xan_lin_sub(xan_lin_var(rid), x)));
}

/// Result term of an exact-integer arithmetic op on validated operands a, v2: Ok (term-id . state) after proving any
/// nonzero divisor, or an error for a non-constant fxshl count or an unsupported op. Fixnum range checks are the caller's.
// local
[[nodiscard]] AlVal xan_vc_arith_int_term(auto op, auto a, auto v2, auto st) {
  if (al_eq(op, al_sym("+")) || al_eq(op, al_sym("fx+"))) {
    return al_cons(true, xan_st_fresh_int_eq(st, "__add", xan_lin_add(xan_lin_var(a), xan_lin_var(v2))));
  } else if (al_eq(op, al_sym("-")) || al_eq(op, al_sym("fx-"))) {
    return al_cons(true, xan_st_fresh_int_eq(st, "__sub", xan_lin_diff(a, v2)));
  } else if (al_eq(op, al_sym("*")) || al_eq(op, al_sym("fx*"))) {
    const auto ca = xan_vc_known_const(a, al_at_c<3>(st));
    const auto cb = xan_vc_known_const(v2, al_at_c<3>(st));
    return al_cons(true, [&]() -> AlVal {
      if (!al_is_null(ca)) {
        return xan_st_fresh_int_eq(st, "__mulc", xan_lin_var_c(v2, ca));
      } else if (!al_is_null(cb)) {
        return xan_st_fresh_int_eq(st, "__mulc", xan_lin_var_c(a, cb));
      } else {
        return xan_st_alloc_cached(
          st,
          al_cat("mul:", al_str(a), ":", al_str(v2)),
          std::vector<AlVal>{al_sym("mul"), a, v2}
        );
      }
    }());
  } else if (al_eq(op, al_sym("/")) ||
    al_eq(op, al_sym("mod")) ||
    al_eq(op, al_sym("fx/")) ||
    al_eq(op, al_sym("fxmod"))) {
    return xan_let_ok(
      (s1(xan_vc_prove_nz(st, v2, al_cat(al_str(op), " divisor != 0"))))(),
      [&]() -> AlVal {
        const auto cd = xan_vc_known_const(v2, al_at_c<3>(s1));
        const auto is_div = (al_eq(op, al_sym("/")) || al_eq(op, al_sym("fx/")));
        return al_cons(true, [&]() -> AlVal {
          if ((!al_is_null(cd)) && (!(cd == int64_t{0}))) {
            const auto qr = xan_st_alloc_cached(
              s1,
              al_cat("fdivc:", al_str(a), ":", al_str(cd)),
              std::vector<AlVal>{al_sym("fdiv-c"), a, cd}
            );
            if (al_truthy(is_div)) {
              return qr;
            } else {
              return xan_st_alloc_cached(
                al_tail(qr),
                al_cat("fmodc:", al_str(a), ":", al_str(cd)),
                std::vector<AlVal>{al_sym("fmod-c"), a, cd}
              );
            }
          } else {
            const auto qr = xan_st_alloc_cached(
              s1,
              al_cat("fdiv:", al_str(a), ":", al_str(v2)),
              std::vector<AlVal>{al_sym("fdiv"), a, v2}
            );
            const auto qid = al_head(qr);
            const auto rr = xan_st_alloc_cached(
              al_tail(qr),
              al_cat("fmod:", al_str(a), ":", al_str(v2)),
              std::vector<AlVal>{al_sym("fmod"), a, v2}
            );
            const auto pr = xan_st_alloc_cached(
              al_tail(rr),
              al_cat("mul:", al_str(qid), ":", al_str(v2)),
              std::vector<AlVal>{al_sym("mul"), qid, v2}
            );
            return al_cons(al_if(al_truthy(is_div), [&]() { return qid; }, [&]() { return al_head(rr); }), al_tail(pr));
          }
        }());
      }()
    );
  } else if (al_eq(op, al_sym("fxshl"))) {
    const auto ck = xan_vc_known_const(v2, al_at_c<3>(st));
    if (al_is_null(ck) || (ck < int64_t{0}) || (ck > int64_t{60})) {
      return al_cons(nullptr, "fxshl requires provably constant shift count in 0..60");
    } else {
      return al_cons(true, xan_st_fresh_int_eq(st, "__fxshl", xan_lin_var_c(a, xan_pow2_loop(ck, int64_t{1}))));
    }
  } else {
    return al_cons(nullptr, al_cat("Unsupported arithmetic op: ", al_str(op)));
  }
}

/// Symbolically evaluate exact and fixnum arithmetic (+, -, *, /, mod, fx*, fxshl), generating overflow and div!=0 VCs.
[[nodiscard]] AlVal xan_vc_eval_arith_op(auto op, auto is_fx, auto brs, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto ids = al_at_c<0>(b);
    const auto ks = al_at_c<1>(b);
    const auto st0 = al_at_c<2>(b);
    const auto a = al_nth(int64_t{0}, ids);
    const auto v2 = al_nth(int64_t{1}, ids);
    const auto ka = al_nth(int64_t{0}, ks);
    const auto kb = al_nth(int64_t{1}, ks);
    const auto rk = xan_arith_result_kind(ka, kb, is_fx);
    if (al_is_null(rk)) {
      return al_cons(nullptr, al_cat("Arithmetic op '", al_str(op), "' requires int operands, got ", al_str(ka), " and ", al_str(kb)));
    } else {
      return xan_let_ok(
        (st(
          [&]() -> AlVal {
            if (al_truthy(is_fx)) {
              return xan_let_ok(
                (r1(
                  xan_vc_prove_range(
                    st0,
                    a,
                    xan_fx_min(),
                    xan_fx_max(),
                    al_cat(al_str(op), " lhs fixnum")
                  )
                ))(),
                xan_vc_prove_range(
                  r1,
                  v2,
                  xan_fx_min(),
                  xan_fx_max(),
                  al_cat(al_str(op), " rhs fixnum")
                )
              );
            } else if (al_truthy(xan_utd_p(rk))) {
              return xan_st_event(
                st0,
                [&]() -> AlVal {
                  if (al_eq(op, al_sym("mod"))) {
                    return al_sym("num2i");
                  } else if (al_eq(op, al_sym("/"))) {
                    return al_sym("num2d");
                  } else {
                    return al_sym("num2");
                  }
                }(),
                al_list(a, v2)
              );
            } else if (al_truthy(xan_utd_p(ka))) {
              return xan_st_event(st0, al_sym("int"), al_list(a));
            } else if (al_truthy(xan_utd_p(kb))) {
              return xan_st_event(st0, al_sym("int"), al_list(v2));
            } else {
              return al_cons(true, st0);
            }
          }()
        ))(),
        [&]() -> AlVal {
          if (al_truthy(xan_utd_p(rk))) {
            return xan_let_ok(
              (s1(al_if((al_eq(op, al_sym("/")) || al_eq(op, al_sym("mod"))), [&]() { return xan_vc_prove_nz(st, v2, al_cat(al_str(op), " divisor != 0")); }, [&]() { return al_cons(true, st); })))(),
              [&]() -> AlVal {
                const auto ar = xan_st_alloc_cached(
                  s1,
                  al_cat("utdarith:", al_str(op), ":", al_str(a), ":", al_str(v2)),
                  std::vector<AlVal>{al_sym("var"), "__utd_arith", al_sym("int")}
                );
                const auto s2 = xan_st_add_ev_fact(al_tail(ar), al_sym("deriv"), al_list(al_head(ar), a, v2));
                return xan_vc_eval_arith_op(
                  op,
                  is_fx,
                  al_tail(brs),
                  al_cons(std::vector<AlVal>{al_head(ar), rk, s2}, acc)
                );
              }()
            );
          } else {
            return xan_let_ok(
              (rp(xan_vc_arith_int_term(op, a, v2, st)))(),
              [&]() -> AlVal {
                const auto rid = al_head(rp);
                const auto s1 = al_tail(rp);
                return xan_let_ok(
                  (sr1(
                    [&]() -> AlVal {
                      if (al_truthy(is_fx) || al_eq(op, al_sym("fxshl"))) {
                        return xan_vc_prove_range(
                          s1,
                          rid,
                          xan_fx_min(),
                          xan_fx_max(),
                          al_cat(al_str(op), " result fixnum")
                        );
                      } else {
                        return al_cons(true, s1);
                      }
                    }()
                  ))(),
                  xan_vc_eval_arith_op(
                    op,
                    is_fx,
                    al_tail(brs),
                    al_cons(std::vector<AlVal>{rid, rk, sr1}, acc)
                  )
                );
              }()
            );
          }
        }()
      );
    }
  }
}

/// Evaluate typed vector operations with FULL runtime bounds, cap & domain safety VCs
/// Return the runtime maximum allocation length cap for a typed vector kind.
[[nodiscard]] AlVal xan_vc_vec_cap_for(auto vt) {
  const auto xar_case_k = vt;
  if (al_equal(xar_case_k, al_sym("i64vec"))) {
    return xan_i64vec_cap();
  } else if (al_equal(xar_case_k, al_sym("i32vec"))) {
    return xan_i32vec_cap();
  } else if (al_equal(xar_case_k, al_sym("u8vec"))) {
    return xan_u8vec_cap();
  } else if (al_equal(xar_case_k, al_sym("f32vec"))) {
    return xan_f32vec_cap();
  } else if (al_equal(xar_case_k, al_sym("f64vec"))) {
    return xan_i64vec_cap();
  } else {
    return int64_t{0};
  }
}

/// Prove a vector element value fits within the domain of i64-vec, i32-vec, u8-vec, or f32-vec.
[[nodiscard]] AlVal xan_vc_prove_vec_elem_range(auto st, auto vt, auto val_id, auto val_k) {
  if (al_eq(vt, al_sym("i64vec"))) {
    if (!(al_eq(val_k, al_sym("int")))) {
      return al_cons(nullptr, "i64-vec element must be int");
    } else {
      return xan_vc_prove_range(
        st,
        val_id,
        xan_i64_raw_min(),
        xan_i64_raw_max(),
        "i64-vec element i64"
      );
    }
  } else if (al_eq(vt, al_sym("i32vec"))) {
    if (!(al_eq(val_k, al_sym("int")))) {
      return al_cons(nullptr, "i32-vec element must be int");
    } else {
      return xan_vc_prove_range(st, val_id, xan_i32_min(), xan_i32_max(), "i32-vec element i32");
    }
  } else if (al_eq(vt, al_sym("u8vec"))) {
    if (!(al_eq(val_k, al_sym("int")))) {
      return al_cons(nullptr, "u8-vec element must be int");
    } else {
      return xan_vc_prove_range(st, val_id, int64_t{0}, int64_t{255}, "u8-vec element u8");
    }
  } else if (al_eq(vt, al_sym("f32vec"))) {
    if (al_eq(val_k, al_sym("float")) || al_eq(val_k, al_sym("int"))) {
      return al_cons(true, st);
    } else {
      return al_cons(nullptr, "f32-vec element must be float or int");
    }
  } else {
    return al_cons(nullptr, "unknown vector type");
  }
}

/// Return the symbolic element kind ('float for f32-vec, 'int for integer vectors).
[[nodiscard]] AlVal xan_vc_vec_elem_kind(auto vt) {
  if (al_eq(vt, al_sym("f32vec"))) {
    return al_sym("float");
  } else {
    return al_sym("int");
  }
}

/// Return true if every kind in a non-empty list is equal to the first element's kind.
[[nodiscard]] AlVal xan_all_kinds_equal_loop(auto k0, auto ks) {
  if (al_is_null(ks)) {
    return true;
  } else if (al_equal(k0, al_head(ks))) {
    return xan_all_kinds_equal_loop(k0, al_tail(ks));
  } else {
    return nullptr;
  }
}

/// Return true if a non-empty tuple element-kind list is homogeneous.
[[nodiscard]] AlVal xan_all_kinds_equal_p(auto ks) {
  return al_and(
    al_is_pair(ks),
    [&]() -> AlVal {
      return xan_all_kinds_equal_loop(al_head(ks), al_tail(ks));
    }
  );
}

/// Length branch (vec len-id 'int st) of a vector/str/list operand, first pinning a tuple operand's fixed length.
// local
[[nodiscard]] AlVal xan_vc_len_br(auto st, auto vid, auto k) {
  const auto lr = xan_st_vlen(
    al_if(al_truthy(xan_tuple_kind_p(k)), [&]() { return xan_st_assume_tuple_len(st, vid, k); }, [&]() { return st; }),
    vid
  );
  return std::vector<AlVal>{al_head(lr), al_sym("int"), al_tail(lr)};
}

/// Length-style vector ops (*-vec-len, vec-len, len, length): type-check the operand and return its length branch.
[[nodiscard]] AlVal xan_vc_vec_op_len_br(auto op, auto ids, auto ks, auto st, auto nargs) {
  if (al_eq(op, al_sym("i64-vec-len")) ||
    al_eq(op, al_sym("i32-vec-len")) ||
    al_eq(op, al_sym("u8-vec-len")) ||
    al_eq(op, al_sym("f32-vec-len"))) {
    const auto want = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("i64-vec-len"))) {
        return al_sym("i64vec");
      } else if (al_equal(xar_case_k, al_sym("i32-vec-len"))) {
        return al_sym("i32vec");
      } else if (al_equal(xar_case_k, al_sym("u8-vec-len"))) {
        return al_sym("u8vec");
      } else {
        return al_sym("f32vec");
      }
    }();
    if (!((nargs == int64_t{1}) && al_eq(al_nth(int64_t{0}, ks), want))) {
      return al_cons(nullptr, al_cat(al_str(op), " requires 1 arg of type ", al_str(want)));
    } else {
      return al_cons(true, xan_vc_len_br(st, al_nth(int64_t{0}, ids), want));
    }
  } else if (al_eq(op, al_sym("vec-len"))) {
    if (!(nargs == int64_t{1})) {
      return al_cons(nullptr, "vec-len requires 1 arg");
    } else {
      const auto k0 = al_nth(int64_t{0}, ks);
      const auto v0 = al_nth(int64_t{0}, ids);
      if (al_truthy(xan_tuple_kind_p(k0)) || al_truthy(xan_vec_kind_p(k0))) {
        return al_cons(true, xan_vc_len_br(st, v0, k0));
      } else {
        return xan_err_cat("vec-len unsupported on type ", al_str(k0));
      }
    }
  } else if (al_eq(op, al_sym("len"))) {
    if (!(nargs == int64_t{1})) {
      return al_cons(nullptr, "len requires 1 arg");
    } else {
      const auto k0 = al_nth(int64_t{0}, ks);
      const auto v0 = al_nth(int64_t{0}, ids);
      if (al_truthy(xan_tuple_kind_p(k0)) ||
        al_eq(k0, al_sym("i64vec")) ||
        al_eq(k0, al_sym("i32vec")) ||
        al_eq(k0, al_sym("u8vec")) ||
        al_eq(k0, al_sym("f32vec")) ||
        al_eq(k0, al_sym("f64vec")) ||
        al_eq(k0, al_sym("str")) ||
        al_truthy(xan_vec_kind_p(k0)) ||
        al_truthy(xan_list_kind_p(k0))) {
        return al_cons(true, xan_vc_len_br(st, v0, k0));
      } else {
        return xan_err_cat("len unsupported on type ", al_str(k0));
      }
    }
  } else if (al_eq(op, al_sym("length"))) {
    if (!(nargs == int64_t{1})) {
      return al_cons(nullptr, "length requires 1 arg");
    } else {
      const auto k0 = al_nth(int64_t{0}, ks);
      const auto v0 = al_nth(int64_t{0}, ids);
      if (al_truthy(xan_tuple_kind_p(k0)) ||
        al_eq(k0, al_sym("str")) ||
        al_truthy(xan_vec_kind_p(k0)) ||
        al_truthy(xan_list_kind_p(k0))) {
        return al_cons(true, xan_vc_len_br(st, v0, k0));
      } else {
        return al_cons(nullptr, al_cat("length unsupported on typed vector/type ", al_str(k0), " (use len)"));
      }
    }
  } else {
    return xan_err_cat("Unsupported vector op: ", al_str(op));
  }
}

/// vec-ref branch: constant-index or homogeneous tuple indexing and bounds-checked (vec T) indexing.
[[nodiscard]] AlVal xan_vc_vec_op_ref_br(auto op, auto ids, auto ks, auto st, auto nargs) {
  if (al_eq(op, al_sym("vec-ref"))) {
    if (!(nargs == int64_t{2})) {
      return al_cons(nullptr, "vec-ref requires 2 args");
    } else {
      const auto k0 = al_nth(int64_t{0}, ks);
      const auto k1 = al_nth(int64_t{1}, ks);
      const auto v_id = al_nth(int64_t{0}, ids);
      const auto i_id = al_nth(int64_t{1}, ids);
      if (!(al_eq(k1, al_sym("int")))) {
        return al_cons(nullptr, al_cat("vec-ref requires int index, got ", al_str(k1)));
      } else if (al_truthy(xan_tuple_kind_p(k0))) {
        const auto elem_ks = al_tail(k0);
        const auto tn = xan_proper_list_len(elem_ks);
        const auto s1 = xan_st_assume_tuple_len(st, v_id, k0);
        const auto lr = xan_st_vlen(s1, v_id);
        const auto lid = al_head(lr);
        const auto s1b = al_tail(lr);
        const auto c = xan_vc_known_const(i_id, al_at_c<3>(s1b));
        if (!al_is_null(c)) {
          if ((c < int64_t{0}) || (c >= tn)) {
            return al_cons(nullptr, al_cat("vec-ref tuple index ", al_str(c), " out of bounds for tuple of length ", al_str(tn)));
          } else {
            return xan_let_ok(
              (r2(xan_vc_prove_index(s1b, i_id, lid, "vec-ref tuple")))(),
              [&]() -> AlVal {
                const auto ek = al_nth(c, elem_ks);
                const auto vd = al_get(al_at_c<1>(r2), v_id);
                if (al_eq(al_at_c<0>(vd), al_sym("app")) &&
                  al_eq(al_at_c<1>(vd), al_sym("tuple")) &&
                  (c < xan_proper_list_len(al_at_c<2>(vd)))) {
                  return al_cons(true, std::vector<AlVal>{al_nth(c, al_at_c<2>(vd)), ek, r2});
                } else {
                  const auto ar = xan_st_app(
                    r2,
                    al_cat("tup-ref:", al_str(c)),
                    al_cons(al_sym("tup-ref"), c),
                    al_list(v_id),
                    ek
                  );
                  return al_cons(true, std::vector<AlVal>{al_head(ar), xan_utd_kind(ek), al_tail(ar)});
                }
              }()
            );
          }
        } else if (!al_truthy(xan_all_kinds_equal_p(elem_ks))) {
          return al_cons(nullptr, "vec-ref on heterogeneous tuple requires a provably constant index");
        } else {
          return xan_let_ok(
            (r2(xan_vc_prove_index(s1b, i_id, lid, "vec-ref tuple")))(),
            [&]() -> AlVal {
              const auto ek = al_head(elem_ks);
              const auto ar = xan_st_app(
                r2,
                "vref:tuple",
                al_cons(al_sym("vref"), al_sym("tuple")),
                al_list(v_id, i_id),
                ek
              );
              return al_cons(true, std::vector<AlVal>{al_head(ar), xan_utd_kind(ek), al_tail(ar)});
            }()
          );
        }
      } else if (al_is_pair(k0) && al_eq(al_head(k0), al_sym("vec"))) {
        const auto ek = al_tail(k0);
        const auto lr = xan_st_vlen(st, v_id);
        const auto lid = al_head(lr);
        const auto s1 = al_tail(lr);
        return xan_let_ok(
          (r2(xan_vc_prove_index(s1, i_id, lid, "vec-ref")))(),
          [&]() -> AlVal {
            const auto ar = xan_st_app(
              r2,
              "vref:vec",
              al_cons(al_sym("vref"), al_sym("vec")),
              al_list(v_id, i_id),
              ek
            );
            return al_cons(true, std::vector<AlVal>{al_head(ar), xan_utd_kind(ek), al_tail(ar)});
          }()
        );
      } else {
        return al_cons(nullptr, al_cat("vec-ref requires tuple or parameterized (vec T), got ", al_str(k0)));
      }
    }
  } else {
    return xan_err_cat("Unsupported vector op: ", al_str(op));
  }
}

/// Typed vector constructors and accessors (*-vec-make, *-vec-ref, *-vec-set) with cap, bounds and domain VCs.
[[nodiscard]] AlVal xan_vc_vec_op_typed_br(auto op, auto ids, auto ks, auto st, auto nargs) {
  if (al_eq(op, al_sym("i64-vec-make")) ||
    al_eq(op, al_sym("i32-vec-make")) ||
    al_eq(op, al_sym("u8-vec-make")) ||
    al_eq(op, al_sym("f32-vec-make"))) {
    if (!(nargs == int64_t{2})) {
      return xan_err_cat(al_str(op), " requires 2 args");
    } else {
      const auto vt = [&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("i64-vec-make"))) {
          return al_sym("i64vec");
        } else if (al_equal(xar_case_k, al_sym("i32-vec-make"))) {
          return al_sym("i32vec");
        } else if (al_equal(xar_case_k, al_sym("u8-vec-make"))) {
          return al_sym("u8vec");
        } else {
          return al_sym("f32vec");
        }
      }();
      const auto n_id = al_nth(int64_t{0}, ids);
      const auto v_id = al_nth(int64_t{1}, ids);
      if (!(al_eq(al_nth(int64_t{0}, ks), al_sym("int")))) {
        return xan_err_cat(al_str(op), " size must be int");
      } else {
        return xan_let_ok(
          (r1(
            xan_vc_prove_range(
              st,
              n_id,
              int64_t{0},
              xan_vc_vec_cap_for(vt),
              al_cat(al_str(op), " length cap")
            )
          ))(r2(xan_vc_prove_vec_elem_range(r1, vt, v_id, al_nth(int64_t{1}, ks)))),
          [&]() -> AlVal {
            const auto ar = xan_st_app(
              r2,
              al_cat("vmake:", al_str(vt)),
              al_cons(al_sym("vmake"), vt),
              al_list(n_id, v_id),
              vt
            );
            const auto vid = al_head(ar);
            const auto lr = xan_st_vlen(al_tail(ar), vid);
            const auto s3 = xan_st_add_eq_int(al_tail(lr), xan_lin_sub(xan_lin_var(al_head(lr)), xan_lin_var(n_id)));
            return al_cons(true, std::vector<AlVal>{vid, vt, s3});
          }()
        );
      }
    }
  } else if (al_eq(op, al_sym("i64-vec-ref")) ||
    al_eq(op, al_sym("i32-vec-ref")) ||
    al_eq(op, al_sym("u8-vec-ref")) ||
    al_eq(op, al_sym("f32-vec-ref"))) {
    if (!(nargs == int64_t{2})) {
      return xan_err_cat(al_str(op), " requires 2 args");
    } else {
      const auto vt = [&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("i64-vec-ref"))) {
          return al_sym("i64vec");
        } else if (al_equal(xar_case_k, al_sym("i32-vec-ref"))) {
          return al_sym("i32vec");
        } else if (al_equal(xar_case_k, al_sym("u8-vec-ref"))) {
          return al_sym("u8vec");
        } else {
          return al_sym("f32vec");
        }
      }();
      const auto v_id = al_nth(int64_t{0}, ids);
      const auto i_id = al_nth(int64_t{1}, ids);
      if (!(al_eq(al_nth(int64_t{0}, ks), vt) && al_eq(al_nth(int64_t{1}, ks), al_sym("int")))) {
        return xan_err_cat(al_str(op), " type mismatch");
      } else {
        const auto lr = xan_st_vlen(st, v_id);
        const auto lid = al_head(lr);
        const auto s1 = al_tail(lr);
        return xan_let_ok(
          (r2(xan_vc_prove_index(s1, i_id, lid, al_str(op))))(),
          [&]() -> AlVal {
            const auto ek = xan_vc_vec_elem_kind(vt);
            const auto ar = xan_st_app(
              r2,
              al_cat("vref:", al_str(vt)),
              al_cons(al_sym("vref"), vt),
              al_list(v_id, i_id),
              ek
            );
            const auto rid = al_head(ar);
            const auto s2 = al_tail(ar);
            const auto s3 = [&]() -> AlVal {
              if (al_eq(vt, al_sym("u8vec"))) {
                return xan_st_add_le(
                  xan_st_add_le(s2, xan_lin_var_c(rid, int64_t{-1})),
                  xan_lin_add(xan_lin_var(rid), xan_lin_const(int64_t{-255}))
                );
              } else if (al_eq(vt, al_sym("i32vec"))) {
                return xan_st_add_le(
                  xan_st_add_le(
                    s2,
                    xan_lin_add(xan_lin_var_c(rid, int64_t{-1}), xan_lin_const(xan_i32_min()))
                  ),
                  xan_lin_add(xan_lin_var(rid), xan_lin_const((int64_t{0} - xan_i32_max())))
                );
              } else if (al_eq(vt, al_sym("i64vec"))) {
                return xan_st_assume_range(s2, rid, xan_i64_raw_min(), xan_i64_raw_max());
              } else {
                return s2;
              }
            }();
            return al_cons(true, std::vector<AlVal>{rid, ek, s3});
          }()
        );
      }
    }
  } else if (al_eq(op, al_sym("i64-vec-set")) ||
    al_eq(op, al_sym("i32-vec-set")) ||
    al_eq(op, al_sym("u8-vec-set")) ||
    al_eq(op, al_sym("f32-vec-set"))) {
    if (!(nargs == int64_t{3})) {
      return xan_err_cat(al_str(op), " requires 3 args");
    } else {
      const auto vt = [&]() -> AlVal {
        const auto xar_case_k = op;
        if (al_equal(xar_case_k, al_sym("i64-vec-set"))) {
          return al_sym("i64vec");
        } else if (al_equal(xar_case_k, al_sym("i32-vec-set"))) {
          return al_sym("i32vec");
        } else if (al_equal(xar_case_k, al_sym("u8-vec-set"))) {
          return al_sym("u8vec");
        } else {
          return al_sym("f32vec");
        }
      }();
      const auto v_id = al_nth(int64_t{0}, ids);
      const auto i_id = al_nth(int64_t{1}, ids);
      const auto x_id = al_nth(int64_t{2}, ids);
      if (!(al_eq(al_nth(int64_t{0}, ks), vt) && al_eq(al_nth(int64_t{1}, ks), al_sym("int")))) {
        return xan_err_cat(al_str(op), " type mismatch");
      } else {
        const auto lr = xan_st_vlen(st, v_id);
        const auto lid = al_head(lr);
        const auto s1 = al_tail(lr);
        return xan_let_ok(
          (r2(xan_vc_prove_index(s1, i_id, lid, al_str(op))))(r3(xan_vc_prove_vec_elem_range(r2, vt, x_id, al_nth(int64_t{2}, ks)))),
          [&]() -> AlVal {
            const auto ar = xan_st_app(
              r3,
              al_cat("vset:", al_str(vt)),
              al_cons(al_sym("vset"), vt),
              al_list(v_id, i_id, x_id),
              vt
            );
            const auto nid = al_head(ar);
            const auto nlr = xan_st_vlen(al_tail(ar), nid);
            const auto s4 = xan_st_add_eq_int(
              al_tail(nlr),
              xan_lin_sub(xan_lin_var(al_head(nlr)), xan_lin_var(lid))
            );
            return al_cons(true, std::vector<AlVal>{nid, vt, s4});
          }()
        );
      }
    }
  } else {
    return xan_err_cat("Unsupported vector op: ", al_str(op));
  }
}

/// Typed vector arithmetic and scans (add/dot, f32 scale, u8 find, *-vec-sum) with length and range facts.
[[nodiscard]] AlVal xan_vc_vec_op_arith_br(auto op, auto ids, auto ks, auto st, auto nargs) {
  if (al_eq(op, al_sym("i32-vec-add")) ||
    al_eq(op, al_sym("f32-vec-add")) ||
    al_eq(op, al_sym("i32-vec-dot"))) {
    if (!(nargs == int64_t{2})) {
      return xan_err_cat(al_str(op), " requires 2 args");
    } else {
      const auto vt = (al_eq(op, al_sym("f32-vec-add")) ? al_sym("f32vec") : al_sym("i32vec"));
      const auto a_id = al_nth(int64_t{0}, ids);
      const auto b_id = al_nth(int64_t{1}, ids);
      if (!(al_eq(al_nth(int64_t{0}, ks), vt) && al_eq(al_nth(int64_t{1}, ks), vt))) {
        return xan_err_cat(al_str(op), " type mismatch");
      } else {
        const auto la = xan_st_vlen(st, a_id);
        const auto lb = xan_st_vlen(al_tail(la), b_id);
        return xan_let_ok(
          (er(
            xan_vc_prove_int_eq(
              al_tail(lb),
              al_head(la),
              al_head(lb),
              al_cat(al_str(op), " equal lengths")
            )
          ))(),
          [&]() -> AlVal {
            if (al_eq(op, al_sym("i32-vec-dot"))) {
              const auto ar = xan_st_app(er, "i32dot", al_sym("i32dot"), al_list(a_id, b_id), al_sym("int"));
              return al_cons(true, std::vector<AlVal>{al_head(ar), al_sym("int"), al_tail(ar)});
            } else {
              const auto ar = xan_st_app(
                er,
                al_cat("vadd:", al_str(vt)),
                al_cons(al_sym("vadd"), vt),
                al_list(a_id, b_id),
                vt
              );
              const auto nid = al_head(ar);
              const auto nlr = xan_st_vlen(al_tail(ar), nid);
              const auto s3 = xan_st_add_eq_int(
                al_tail(nlr),
                xan_lin_sub(xan_lin_var(al_head(nlr)), xan_lin_var(al_head(la)))
              );
              return al_cons(true, std::vector<AlVal>{nid, vt, s3});
            }
          }()
        );
      }
    }
  } else if (al_eq(op, al_sym("f32-vec-scale"))) {
    if (!(nargs == int64_t{2})) {
      return al_cons(nullptr, "f32-vec-scale requires 2 args");
    } else {
      const auto a_id = al_nth(int64_t{0}, ids);
      const auto k_id = al_nth(int64_t{1}, ids);
      if (!(al_eq(al_nth(int64_t{0}, ks), al_sym("f32vec")) &&
        al_eq(al_nth(int64_t{1}, ks), al_sym("float")))) {
        return al_cons(nullptr, "f32-vec-scale type mismatch (expected f32-vec and f64)");
      } else {
        const auto la = xan_st_vlen(st, a_id);
        const auto ar = xan_st_app(
          al_tail(la),
          "f32scale",
          al_sym("f32scale"),
          al_list(a_id, k_id),
          al_sym("f32vec")
        );
        const auto nid = al_head(ar);
        const auto nlr = xan_st_vlen(al_tail(ar), nid);
        const auto s3 = xan_st_add_eq_int(
          al_tail(nlr),
          xan_lin_sub(xan_lin_var(al_head(nlr)), xan_lin_var(al_head(la)))
        );
        return al_cons(true, std::vector<AlVal>{nid, al_sym("f32vec"), s3});
      }
    }
  } else if (al_eq(op, al_sym("u8-vec-find"))) {
    if (!(nargs == int64_t{3})) {
      return al_cons(nullptr, "u8-vec-find requires 3 args");
    } else {
      const auto v_id = al_nth(int64_t{0}, ids);
      const auto b_id = al_nth(int64_t{1}, ids);
      const auto s_id = al_nth(int64_t{2}, ids);
      if (!(al_eq(al_nth(int64_t{0}, ks), al_sym("u8vec")) &&
        al_eq(al_nth(int64_t{1}, ks), al_sym("int")) &&
        al_eq(al_nth(int64_t{2}, ks), al_sym("int")))) {
        return al_cons(nullptr, "u8-vec-find type mismatch");
      } else {
        const auto lr = xan_st_vlen(st, v_id);
        const auto lid = al_head(lr);
        const auto s1 = al_tail(lr);
        return xan_let_ok(
          (r1(xan_vc_prove_range(s1, b_id, int64_t{0}, int64_t{255}, "u8-vec-find byte")))(r2(xan_vc_prove_le(r1, xan_lin_var_c(s_id, int64_t{-1}), "u8-vec-find start >= 0")), r3(xan_vc_prove_le(r2, xan_lin_diff(s_id, lid), "u8-vec-find start <= len"))),
          [&]() -> AlVal {
            const auto ar = xan_st_app(r3, "u8find", al_sym("u8find"), al_list(v_id, b_id, s_id), al_sym("int"));
            const auto rid = al_head(ar);
            const auto s4 = xan_st_add_le(
              al_tail(ar),
              xan_lin_add(xan_lin_var_c(rid, int64_t{-1}), xan_lin_const(int64_t{-1}))
            );
            const auto s5 = xan_st_add_le(s4, xan_lin_lt(rid, lid));
            return al_cons(true, std::vector<AlVal>{rid, al_sym("int"), s5});
          }()
        );
      }
    }
  } else if (al_eq(op, al_sym("i64-vec-sum")) ||
    al_eq(op, al_sym("i32-vec-sum")) ||
    al_eq(op, al_sym("u8-vec-sum"))) {
    const auto want = [&]() -> AlVal {
      const auto xar_case_k = op;
      if (al_equal(xar_case_k, al_sym("i64-vec-sum"))) {
        return al_sym("i64vec");
      } else if (al_equal(xar_case_k, al_sym("i32-vec-sum"))) {
        return al_sym("i32vec");
      } else {
        return al_sym("u8vec");
      }
    }();
    if (!((nargs == int64_t{1}) && al_eq(al_nth(int64_t{0}, ks), want))) {
      return al_cons(nullptr, al_cat(al_str(op), " requires 1 arg of type ", al_str(want)));
    } else {
      const auto vid = al_nth(int64_t{0}, ids);
      const auto lr = xan_st_vlen(st, vid);
      const auto lid = al_head(lr);
      const auto ar = xan_st_app(
        al_tail(lr),
        al_cat("vsum:", al_str(want)),
        al_cons(al_sym("vsum"), want),
        al_list(vid),
        al_sym("int")
      );
      const auto rid = al_head(ar);
      const auto s0 = al_tail(ar);
      const auto s1 = [&]() -> AlVal {
        if (al_eq(op, al_sym("u8-vec-sum"))) {
          return xan_st_add_le(
            xan_st_add_le(s0, xan_lin_var_c(rid, int64_t{-1})),
            xan_lin_sub(xan_lin_var(rid), xan_lin_var_c(lid, int64_t{255}))
          );
        } else if (al_eq(op, al_sym("i32-vec-sum"))) {
          return xan_st_add_le(
            xan_st_add_le(
              s0,
              xan_lin_add(xan_lin_var_c(lid, xan_i32_min()), xan_lin_var_c(rid, int64_t{-1}))
            ),
            xan_lin_sub(xan_lin_var(rid), xan_lin_var_c(lid, xan_i32_max()))
          );
        } else {
          return xan_st_add_le(
            xan_st_add_le(
              s0,
              xan_lin_add(xan_lin_var_c(lid, xan_i64_raw_min()), xan_lin_var_c(rid, int64_t{-1}))
            ),
            xan_lin_sub(xan_lin_var(rid), xan_lin_var_c(lid, xan_i64_raw_max()))
          );
        }
      }();
      return al_cons(true, std::vector<AlVal>{rid, al_sym("int"), s1});
    }
  } else {
    return xan_err_cat("Unsupported vector op: ", al_str(op));
  }
}

/// Route one vector-op branch to its group evaluator, returning (cons t branch) or a (cons nil msg) rejection.
[[nodiscard]] AlVal xan_vc_vec_op_br(auto op, auto ids, auto ks, auto st, auto nargs) {
  if (al_eq(op, al_sym("i64-vec-len")) ||
    al_eq(op, al_sym("i32-vec-len")) ||
    al_eq(op, al_sym("u8-vec-len")) ||
    al_eq(op, al_sym("f32-vec-len")) ||
    al_eq(op, al_sym("vec-len")) ||
    al_eq(op, al_sym("len")) ||
    al_eq(op, al_sym("length"))) {
    return xan_vc_vec_op_len_br(op, ids, ks, st, nargs);
  } else if (al_eq(op, al_sym("vec-ref"))) {
    return xan_vc_vec_op_ref_br(op, ids, ks, st, nargs);
  } else if (al_eq(op, al_sym("i64-vec-make")) ||
    al_eq(op, al_sym("i32-vec-make")) ||
    al_eq(op, al_sym("u8-vec-make")) ||
    al_eq(op, al_sym("f32-vec-make")) ||
    al_eq(op, al_sym("i64-vec-ref")) ||
    al_eq(op, al_sym("i32-vec-ref")) ||
    al_eq(op, al_sym("u8-vec-ref")) ||
    al_eq(op, al_sym("f32-vec-ref")) ||
    al_eq(op, al_sym("i64-vec-set")) ||
    al_eq(op, al_sym("i32-vec-set")) ||
    al_eq(op, al_sym("u8-vec-set")) ||
    al_eq(op, al_sym("f32-vec-set"))) {
    return xan_vc_vec_op_typed_br(op, ids, ks, st, nargs);
  } else {
    return xan_vc_vec_op_arith_br(op, ids, ks, st, nargs);
  }
}

/// Symbolically evaluate typed vector ops, tuple vec-len/vec-ref, and len/length, discharging bounds, cap, and domain VCs.
[[nodiscard]] AlVal xan_vc_eval_vec_op(auto op, auto brs, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto ids = al_at_c<0>(b);
    return xan_let_ok(
      (br(xan_vc_vec_op_br(op, ids, al_at_c<1>(b), al_at_c<2>(b), xan_proper_list_len(ids))))(),
      xan_vc_eval_vec_op(op, al_tail(brs), al_cons(br, acc))
    );
  }
}

/// Shared result of the *-get-or / list-head-or lookups: prove an int default fix61 where the element kind ek may
/// hold an int, then return the lookup branch, whose value is unvalidated (stored values are never checked against T).
// local
[[nodiscard]] AlVal xan_vc_get_or_br(auto op, auto app_op, auto ids, auto dflt_id, auto dk, auto ek, auto st) {
  return xan_let_ok(
    (s1(
      [&]() -> AlVal {
        if (al_eq(dk, al_sym("int")) &&
          (al_eq(ek, al_sym("int")) || al_truthy(xan_kind_opt_or_union_has_int_p(ek)))) {
          return xan_vc_prove_range(
            st,
            dflt_id,
            xan_fx_min(),
            xan_fx_max(),
            al_cat(al_str(op), " default fix61")
          );
        } else {
          return al_cons(true, st);
        }
      }()
    ))(),
    [&]() -> AlVal {
      const auto ar = xan_st_app(s1, al_str(app_op), app_op, ids, ek);
      return al_cons(true, std::vector<AlVal>{al_head(ar), xan_utd_kind(ek), al_tail(ar)});
    }()
  );
}

/// Symbolically evaluate safe stdlib helpers (map-get-or, get-or, vec-get-or, pvec-get-or, list-head-or, try-parse-lisp),
/// checking argument types and fix61 defaults; element results are opaque terms of unvalidated (utd) kind.
[[nodiscard]] AlVal xan_vc_eval_safe_stdlib(auto op, auto brs, auto acc) {
  if (al_is_null(brs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(brs);
    const auto ids = al_at_c<0>(b);
    const auto ks = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    const auto nargs = xan_proper_list_len(ids);
    if (al_eq(op, al_sym("map-get-or")) || al_eq(op, al_sym("get-or"))) {
      if (!(nargs == int64_t{3})) {
        return xan_err_cat(al_str(op), " requires 3 args");
      } else {
        const auto mk = al_nth(int64_t{0}, ks);
        const auto kk = al_nth(int64_t{1}, ks);
        const auto dk = al_nth(int64_t{2}, ks);
        if (!(al_is_pair(mk) && al_eq(al_head(mk), al_sym("map")) && al_is_pair(al_tail(mk)))) {
          return xan_err_cat(al_str(op), " requires parameterized (map K V) container");
        } else if (!(al_truthy(xan_kind_compat_p(kk, al_head(al_tail(mk)))) &&
          al_truthy(xan_kind_compat_p(dk, al_tail(al_tail(mk)))))) {
          return xan_err_cat(al_str(op), " key/default type mismatch");
        } else {
          return xan_let_ok(
            (br(
              xan_vc_get_or_br(
                op,
                al_sym("map-get-or"),
                ids,
                al_nth(int64_t{2}, ids),
                dk,
                al_tail(al_tail(mk)),
                st
              )
            ))(),
            xan_vc_eval_safe_stdlib(op, al_tail(brs), al_cons(br, acc))
          );
        }
      }
    } else if (al_eq(op, al_sym("vec-get-or")) || al_eq(op, al_sym("pvec-get-or"))) {
      if (!(nargs == int64_t{3})) {
        return xan_err_cat(al_str(op), " requires 3 args");
      } else {
        const auto tag = (al_eq(op, al_sym("vec-get-or")) ? al_sym("vec") : al_sym("pvec"));
        const auto vk = al_nth(int64_t{0}, ks);
        const auto ik = al_nth(int64_t{1}, ks);
        const auto dk = al_nth(int64_t{2}, ks);
        if (!(al_is_pair(vk) && al_eq(al_head(vk), tag) && al_eq(ik, al_sym("int")))) {
          return al_cons(nullptr, al_cat(al_str(op), " requires parameterized (", al_str(tag), " T) and i64 index"));
        } else if (!(al_truthy(xan_kind_compat_p(dk, al_tail(vk))))) {
          return xan_err_cat(al_str(op), " default type mismatch");
        } else {
          return xan_let_ok(
            (br(xan_vc_get_or_br(op, op, ids, al_nth(int64_t{2}, ids), dk, al_tail(vk), st)))(),
            xan_vc_eval_safe_stdlib(op, al_tail(brs), al_cons(br, acc))
          );
        }
      }
    } else if (al_eq(op, al_sym("list-head-or"))) {
      if (!(nargs == int64_t{2})) {
        return al_cons(nullptr, "list-head-or requires 2 args");
      } else {
        const auto lk = al_nth(int64_t{0}, ks);
        const auto dk = al_nth(int64_t{1}, ks);
        if (al_eq(lk, al_sym("empty-list"))) {
          return xan_vc_eval_safe_stdlib(
            op,
            al_tail(brs),
            al_cons(std::vector<AlVal>{al_nth(int64_t{1}, ids), dk, st}, acc)
          );
        } else if (al_is_pair(lk) && al_eq(al_head(lk), al_sym("list"))) {
          const auto ek = al_tail(lk);
          if (!(al_truthy(xan_kind_compat_p(dk, ek)))) {
            return al_cons(nullptr, "list-head-or default type mismatch");
          } else {
            return xan_let_ok(
              (br(xan_vc_get_or_br(op, op, ids, al_nth(int64_t{1}, ids), dk, ek, st)))(),
              xan_vc_eval_safe_stdlib(op, al_tail(brs), al_cons(br, acc))
            );
          }
        } else {
          return al_cons(nullptr, "list-head-or requires parameterized (list T) container");
        }
      }
    } else if (al_eq(op, al_sym("try-parse-lisp"))) {
      if (!((nargs == int64_t{1}) && al_eq(al_nth(int64_t{0}, ks), al_sym("str")))) {
        return al_cons(nullptr, "try-parse-lisp requires 1 str argument");
      } else {
        const auto ar = xan_st_app(st, "try-parse-lisp", al_sym("try-parse-lisp"), ids, al_sym("vec"));
        const auto rid = al_head(ar);
        return xan_vc_eval_safe_stdlib(
          op,
          al_tail(brs),
          al_cons(std::vector<AlVal>{rid, al_sym("vec"), al_tail(ar)}, acc)
        );
      }
    } else {
      return xan_err_cat("Unsupported safe stdlib op: ", al_str(op));
    }
  }
}

/// Extract (ctor-name . field-ids) if a term ID directly denotes an ADT constructor application.
[[nodiscard]] AlVal xan_vc_ctor_info_of(auto tid, auto terms) {
  if (!(al_has(terms, tid))) {
    return nullptr;
  } else {
    const auto d = al_get(terms, tid);
    if (al_eq(al_at_c<0>(d), al_sym("app")) &&
      al_is_pair(al_at_c<1>(d)) &&
      al_eq(al_head(al_at_c<1>(d)), al_sym("ctor"))) {
      return al_cons(al_tail(al_at_c<1>(d)), al_at_c<2>(d));
    } else {
      return nullptr;
    }
  }
}

/// Search path term-equality hypotheses to find a known ADT constructor bound to a scrutinee term.
[[nodiscard]] AlVal xan_vc_find_bound_ctor_loop(auto sv, auto teqs, auto terms) {
  if (al_is_null(teqs)) {
    return nullptr;
  } else {
    const auto p = al_head(teqs);
    const auto other = [&]() -> AlVal {
      if (al_head(p) == sv) {
        return al_tail(p);
      } else if (al_tail(p) == sv) {
        return al_head(p);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(other)) {
      return xan_vc_find_bound_ctor_loop(sv, al_tail(teqs), terms);
    } else {
      const auto ci = xan_vc_ctor_info_of(other, terms);
      if (!al_is_null(ci)) {
        return ci;
      } else {
        return xan_vc_find_bound_ctor_loop(sv, al_tail(teqs), terms);
      }
    }
  }
}

/// Return the known ADT constructor and field IDs for a scrutinee term from its descriptor or path equalities.
[[nodiscard]] AlVal xan_vc_find_bound_ctor(auto sv, auto st) {
  const auto c0 = xan_vc_ctor_info_of(sv, al_at_c<1>(st));
  if (!al_is_null(c0)) {
    return c0;
  } else {
    return xan_vc_find_bound_ctor_loop(sv, al_at_c<4>(st), al_at_c<1>(st));
  }
}

/// Is a match pattern catch-all-like (_, else, t, a binding variable, or an (or ...) with such an alternative)?
[[nodiscard]] AlVal xan_pat_wild_like_p(auto pat, auto vmap) {
  if (al_eq(pat, al_sym("_")) || al_eq(pat, al_sym("else")) || al_eq(pat, true)) {
    return true;
  } else if (al_eq(pat, al_sym("__xt18a_end"))) {
    return nullptr;
  } else if (al_is_sym(pat) && (!al_is_null(pat))) {
    return (!(al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat)))));
  } else if (al_is_pair(pat) && al_eq(al_head(pat), al_sym("or"))) {
    return xan_pats_any_wild_like_p(al_tail(pat), vmap);
  } else {
    return nullptr;
  }
}

/// Does any pattern in a list look like a catch-all (see xan-pat-wild-like-p)?
[[nodiscard]] AlVal xan_pats_any_wild_like_p(auto ps, auto vmap) {
  if (!al_is_pair(ps)) {
    return nullptr;
  } else if (al_truthy(xan_pat_wild_like_p(al_head(ps), vmap))) {
    return true;
  } else {
    return xan_pats_any_wild_like_p(al_tail(ps), vmap);
  }
}

/// Match an arm against scrutinee (sv, sk0) -> (cons t (vec matched-env-sts fallthrough-sts)) | (cons nil err); a utd
/// scrutinee matches on its stripped kind, binders stay utd, and catch-all or t/nil arms on it fail closed.
/// `trust-inv` tracks whether the scrutinee comes from a validated ADT value so variant field invariants may be assumed.
[[nodiscard]] AlVal xan_vc_match_pat(auto pat, auto sv, auto sk0, auto env, auto st, auto genv, auto from_or, auto is_top, auto trust_inv) {
  const auto u = xan_utd_p(sk0);
  const auto sk = xan_strip_utd(sk0);
  if (al_truthy(xan_t18a_pat_p(pat))) {
    return xan_t18a_vc_match_pat(pat, sv, sk0, env, st, genv, trust_inv);
  } else if (al_truthy(u) &&
    al_truthy(is_top) &&
    al_is_pair(sk) &&
    (al_eq(al_head(sk), al_sym("data")) || al_eq(al_head(sk), al_sym("struct"))) &&
    al_truthy(xan_pat_wild_like_p(pat, xan_ge_vmap(genv)))) {
    return al_cons(nullptr, al_cat("Catch-all match arm on an unvalidated ADT/struct value (payload, element or generic field) is unmodeled; match every constructor explicitly: ", al_str(sk)));
  } else if (al_truthy(u) && (al_eq(pat, true) || al_is_null(pat))) {
    return al_cons(nullptr, al_cat("Pattern t/nil on an unvalidated value is unmodeled: ", al_str(sk)));
  } else if (al_truthy(u) && (al_is_int(pat) || al_is_str(pat))) {
    return al_cons(nullptr, al_cat("Literal pattern on an unvalidated value (payload, element or generic field) is unmodeled: ", al_str(sk)));
  } else if (al_eq(pat, al_sym("_"))) {
    return al_cons(true, std::vector<AlVal>{al_list(al_cons(env, st)), nullptr});
  } else if (al_truthy(xan_name_sym_p(pat))) {
    const auto vmap = xan_ge_vmap(genv);
    if (al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat)))) {
      if (!(al_is_pair(sk) &&
        al_eq(al_head(sk), al_sym("data")) &&
        al_eq(al_head(al_tail(sk)), al_at_c<0>(al_get(vmap, pat))))) {
        return al_cons(nullptr, al_cat("ADT pattern '", al_str(pat), "' does not match scrutinee type ", al_str(sk)));
      } else {
        const auto bc = xan_vc_find_bound_ctor(sv, st);
        if (!al_is_null(bc)) {
          if (al_eq(al_head(bc), pat)) {
            return al_cons(true, std::vector<AlVal>{al_list(al_cons(env, st)), nullptr});
          } else {
            return al_cons(true, std::vector<AlVal>{nullptr, al_list(st)});
          }
        } else {
          const auto cr = xan_st_app(st, al_cat("ctor:", al_str(pat)), al_cons(al_sym("ctor"), pat), nullptr, sk);
          const auto cid = al_head(cr);
          const auto s1 = al_tail(cr);
          const auto m_st = xan_st_add_teq(s1, sv, cid);
          const auto f_st = xan_st_add_tne(s1, sv, cid);
          return xan_let_ok(
            (mp(xan_vc_prune_states(al_list(m_st), nullptr)))(fp(xan_vc_prune_states(al_list(f_st), nullptr))),
            al_cons(true, std::vector<AlVal>{xan_vc_tag_env(env, mp, nullptr), fp})
          );
        }
      }
    } else {
      return al_cons(true, std::vector<AlVal>{al_list(al_cons(al_put(env, pat, al_cons(sv, sk0)), st)), nullptr});
    }
  } else if (al_eq(pat, true)) {
    if (al_eq(sk, al_sym("bool"))) {
      return xan_let_ok(
        (mp(xan_vc_prune_states(al_list(xan_st_add_teq(st, sv, xan_st_true_id())), nullptr)))(fp(xan_vc_prune_states(al_list(xan_st_add_tne(st, sv, xan_st_true_id())), nullptr))),
        al_cons(true, std::vector<AlVal>{xan_vc_tag_env(env, mp, nullptr), fp})
      );
    } else if (al_truthy(is_top) &&
      (!al_truthy(from_or)) &&
      al_is_pair(sk) &&
      al_eq(al_head(sk), al_sym("data"))) {
      return al_cons(true, std::vector<AlVal>{al_list(al_cons(env, st)), nullptr});
    } else {
      return xan_err_cat("Pattern 't' is not a valid wildcard for type ", al_str(sk));
    }
  } else if (al_is_null(pat)) {
    if (al_eq(sk, al_sym("bool"))) {
      return xan_let_ok(
        (mp(xan_vc_prune_states(al_list(xan_st_add_teq(st, sv, xan_st_false_id())), nullptr)))(fp(xan_vc_prune_states(al_list(xan_st_add_tne(st, sv, xan_st_false_id())), nullptr))),
        al_cons(true, std::vector<AlVal>{xan_vc_tag_env(env, mp, nullptr), fp})
      );
    } else if (al_truthy(xan_list_kind_p(sk))) {
      const auto lr = xan_st_vlen(st, sv);
      const auto lid = al_head(lr);
      const auto s1 = al_tail(lr);
      return xan_let_ok(
        (mp(xan_vc_prune_states(al_list(xan_st_add_eq_int(s1, xan_lin_var(lid))), nullptr)))(fp(
          xan_vc_prune_states(
            al_list(
              xan_st_add_le(
                s1,
                xan_lin_add(xan_lin_var_c(lid, int64_t{-1}), xan_lin_const(int64_t{1}))
              )
            ),
            nullptr
          )
        )),
        al_cons(true, std::vector<AlVal>{xan_vc_tag_env(env, mp, nullptr), fp})
      );
    } else {
      return xan_err_cat("Pattern 'nil' does not match type ", al_str(sk));
    }
  } else if (al_is_int(pat)) {
    if (!al_truthy(xan_int_k_p(sk))) {
      return al_cons(nullptr, al_cat("Integer pattern ", al_str(pat), " does not match type ", al_str(sk)));
    } else {
      const auto m_st = xan_st_add_eq_int(st, xan_lin_add(xan_lin_var(sv), xan_lin_const((int64_t{0} - pat))));
      const auto f1 = xan_st_add_le(
        st,
        xan_lin_add(xan_lin_var(sv), xan_lin_const((int64_t{1} + (int64_t{0} - pat))))
      );
      const auto f2 = xan_st_add_le(
        st,
        xan_lin_add(xan_lin_var_c(sv, int64_t{-1}), xan_lin_const((pat + int64_t{1})))
      );
      return xan_let_ok(
        (mp(xan_vc_prune_states(al_list(m_st), nullptr)))(fp(xan_vc_prune_states(al_list(f1, f2), nullptr))),
        al_cons(true, std::vector<AlVal>{xan_vc_tag_env(env, mp, nullptr), fp})
      );
    }
  } else if (al_is_str(pat)) {
    if (!(al_eq(sk, al_sym("str")))) {
      return xan_err_cat("String pattern does not match type ", al_str(sk));
    } else {
      const auto lr = xan_st_lit(st, pat, al_sym("str"));
      const auto lid = al_head(lr);
      const auto s1 = al_tail(lr);
      return xan_let_ok(
        (mp(xan_vc_prune_states(al_list(xan_st_add_teq(s1, sv, lid)), nullptr)))(fp(xan_vc_prune_states(al_list(xan_st_add_tne(s1, sv, lid)), nullptr))),
        al_cons(true, std::vector<AlVal>{xan_vc_tag_env(env, mp, nullptr), fp})
      );
    }
  } else if (al_is_pair(pat) && al_truthy(xan_proper_list_p(pat)) && al_is_sym(al_head(pat))) {
    const auto hd = al_head(pat);
    if (al_eq(hd, al_sym("or"))) {
      return xan_vc_match_or_alts(al_tail(pat), sv, sk0, env, al_list(st), genv, trust_inv, nullptr);
    } else if (al_has(xan_ge_vmap(genv), hd)) {
      return xan_vc_match_adt_ctor(hd, al_tail(pat), sv, sk, env, st, genv, trust_inv);
    } else {
      return xan_err_cat("Unsupported match pattern: ", al_str(hd));
    }
  } else {
    return al_cons(nullptr, "Unsupported match pattern");
  }
}

/// Match an ADT constructor pattern `(hd pats...)` against scrutinee `(sv, sk)`, assuming declared and instantiated
/// field invariants on non-wildcard binders whenever `trust-inv` holds and `sv` was not passed unvalidated.
[[nodiscard]] AlVal xan_vc_match_adt_ctor(auto hd, auto pats, auto sv, auto sk, auto env, auto st, auto genv, auto trust_inv) {
  const auto vrec = al_get(xan_ge_vmap(genv), hd);
  const auto dname = al_at_c<0>(vrec);
  const auto fspecs = al_at_c<2>(vrec);
  if (!(al_is_pair(sk) && al_eq(al_head(sk), al_sym("data")) && al_eq(al_head(al_tail(sk)), dname))) {
    return al_cons(nullptr, al_cat("ADT pattern '", al_str(hd), "' does not match scrutinee type ", al_str(sk)));
  } else {
    const auto drec = al_get(xan_ge_dmap(genv), dname);
    const auto tp_bind = xan_bind_tparams(al_at_c<0>(drec), al_tail(al_tail(sk)), AlMap{});
    const auto fks_r = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, nullptr);
    if (al_is_null(al_head(fks_r))) {
      return xan_err_cat("Could not resolve ADT field types for ", al_str(hd));
    } else {
      const auto fks = al_tail(fks_r);
      const auto bc = xan_vc_find_bound_ctor(sv, st);
      const auto eff_trust = al_and(trust_inv, [&]() -> AlVal { return (!(al_truthy(xan_t12_ev_utd_arg_p(sv, st)))); });
      if (!al_is_null(bc)) {
        if (al_eq(al_head(bc), hd)) {
          return xan_let_ok(
            (msts(al_if(al_truthy(eff_trust), [&]() { return xan_t12_match_field_invs(pats, fspecs, tp_bind, al_tail(bc), fks, al_list(st), genv); }, [&]() { return al_cons(true, al_list(st)); })))(),
            xan_vc_match_subpats(
              pats,
              al_tail(bc),
              fks,
              xan_vc_tag_env(env, msts, nullptr),
              nullptr,
              genv,
              eff_trust
            )
          );
        } else {
          return al_cons(true, std::vector<AlVal>{nullptr, al_list(st)});
        }
      } else {
        const auto ar = xan_vc_alloc_adt_fields(pats, fks, st, nullptr);
        const auto fids = al_head(ar);
        const auto s1 = al_tail(ar);
        const auto cr = xan_st_app(s1, al_cat("ctor:", al_str(hd)), al_cons(al_sym("ctor"), hd), fids, sk);
        const auto cid = al_head(cr);
        const auto s2 = al_tail(cr);
        const auto sr_sv = xan_st_sizeof(s2, sv);
        const auto s3 = xan_vc_add_adt_sizeof_eq(al_head(sr_sv), fids, fks, al_tail(sr_sv));
        const auto m_st = xan_st_add_teq(s3, sv, cid);
        const auto f_st = xan_st_add_tne(s2, sv, cid);
        return xan_let_ok(
          (mp(xan_vc_prune_states(al_list(m_st), nullptr)))(fp(xan_vc_prune_states(al_list(f_st), nullptr)), msts(al_if(al_truthy(eff_trust), [&]() { return xan_t12_match_field_invs(pats, fspecs, tp_bind, fids, fks, mp, genv); }, [&]() { return al_cons(true, mp); }))),
          xan_vc_match_subpats(
            pats,
            fids,
            fks,
            xan_vc_tag_env(env, msts, nullptr),
            fp,
            genv,
            eff_trust
          )
        );
      }
    }
  }
}

/// Pair a symbolic environment with every state in a list.
[[nodiscard]] AlVal xan_vc_tag_env(auto env, auto sts, auto acc) {
  if (al_is_null(sts)) {
    return al_reverse(acc);
  } else {
    return xan_vc_tag_env(env, al_tail(sts), al_cons(al_cons(env, al_head(sts)), acc));
  }
}

/// Resolve formal struct/ADT field type specs into concrete semantic kinds under a type-parameter binding map.
[[nodiscard]] AlVal xan_vc_field_kinds(auto fspecs, auto smap, auto dmap, auto tp_bind, auto acc) {
  if (al_is_null(fspecs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto k = xan_type_kind(al_tail(al_head(fspecs)), smap, dmap, tp_bind);
    if (al_is_null(k)) {
      return al_cons(nullptr, nullptr);
    } else {
      return xan_vc_field_kinds(al_tail(fspecs), smap, dmap, tp_bind, al_cons(k, acc));
    }
  }
}

/// Allocate fresh symbolic variables for unpacked ADT constructor fields. No range is assumed: payloads are never
/// checked by `match` (a forged or generic payload may be a BigInt, float or any other value).
[[nodiscard]] AlVal xan_vc_alloc_adt_fields(auto pats, auto fks, auto st, auto acc) {
  if (al_is_null(fks)) {
    return al_cons(al_reverse(acc), st);
  } else {
    const auto fk = al_head(fks);
    const auto ar = xan_st_alloc_fresh(
      st,
      std::vector<AlVal>{al_sym("var"), "__adt_f", xan_t12_term_kind_view(fk)}
    );
    return xan_vc_alloc_adt_fields(
      al_tail(pats),
      al_tail(fks),
      al_tail(ar),
      al_cons(al_head(ar), acc)
    );
  }
}

/// Constrain sizeof(ctor) = 1 + sum(sizeof(adt_field_i)) to enable structural termination proofs.
[[nodiscard]] AlVal xan_vc_add_adt_sizeof_eq(auto sv_sz, auto fids, auto fks, auto st) {
  const auto r = xan_vc_sum_adt_sizes(fids, fks, st, xan_lin_const(int64_t{1}));
  return xan_st_add_eq_int(al_tail(r), xan_lin_sub(xan_lin_var(sv_sz), al_head(r)));
}

/// Sum the structural sizeof terms of all ADT-typed fields of a constructor.
[[nodiscard]] AlVal xan_vc_sum_adt_sizes(auto fids, auto fks, auto st, auto lin_acc) {
  if (al_is_null(fids)) {
    return al_cons(lin_acc, st);
  } else {
    const auto k = al_head(fks);
    if (al_is_pair(k) && al_eq(al_head(k), al_sym("data"))) {
      const auto sr = xan_st_sizeof(st, al_head(fids));
      return xan_vc_sum_adt_sizes(
        al_tail(fids),
        al_tail(fks),
        al_tail(sr),
        xan_lin_add(lin_acc, xan_lin_var(al_head(sr)))
      );
    } else {
      return xan_vc_sum_adt_sizes(al_tail(fids), al_tail(fks), st, lin_acc);
    }
  }
}

/// Match constructor sub-patterns left-to-right against unpacked field IDs, collecting matched and fallthrough states.
[[nodiscard]] AlVal xan_vc_match_subpats(auto pats, auto fids, auto fks, auto ests, auto fsts, auto genv, auto trust_inv) {
  if (al_is_null(pats) || al_is_null(ests)) {
    return al_cons(true, std::vector<AlVal>{ests, fsts});
  } else {
    return xan_let_ok(
      (r(
        xan_vc_match_subpat_one(
          al_head(pats),
          al_head(fids),
          al_head(fks),
          ests,
          genv,
          trust_inv,
          nullptr,
          fsts
        )
      ))(),
      xan_vc_match_subpats(
        al_tail(pats),
        al_tail(fids),
        al_tail(fks),
        al_at_c<0>(r),
        al_at_c<1>(r),
        genv,
        trust_inv
      )
    );
  }
}

/// Match one constructor field pattern, expanding nested ADT fields into disjoint variants when refutable.
/// The field value is bound as unvalidated (utd): `match` never checks payload types.
[[nodiscard]] AlVal xan_vc_match_subpat_one(auto pat, auto fid, auto fk, auto ests, auto genv, auto trust_inv, auto macc, auto facc) {
  if (al_is_null(ests)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(macc), facc});
  } else {
    const auto es = al_head(ests);
    const auto env1 = al_head(es);
    const auto st1 = al_tail(es);
    const auto child_trust = al_and(trust_inv, [&]() -> AlVal { return (!(al_truthy(xan_t12_ev_utd_arg_p(fid, st1)))); });
    const auto st1_2 = al_if(al_truthy(child_trust), [&]() { return xan_st_add_ev_fact(st1, al_sym("inv-ok"), al_list(fid)); }, [&]() { return st1; });
    const auto need_exp = (al_is_pair(fk) &&
      al_eq(al_head(fk), al_sym("data")) &&
      (!(al_truthy(xan_pat_irrefutable_p(pat, xan_ge_vmap(genv))))));
    return xan_let_ok(
      (er(al_if(al_truthy(need_exp), [&]() { return xan_vc_expand_adt_sts(fid, fk, al_list(st1_2), genv, nullptr); }, [&]() { return al_cons(true, al_list(st1_2)); })))(sr(
        xan_vc_match_arm_sts(
          pat,
          fid,
          xan_utd_kind(fk),
          env1,
          er,
          genv,
          nullptr,
          child_trust,
          nullptr,
          nullptr
        )
      )),
      xan_vc_match_subpat_one(
        pat,
        fid,
        fk,
        al_tail(ests),
        genv,
        trust_inv,
        xan_rev_append(al_at_c<0>(sr), macc),
        xan_rev_append(al_at_c<1>(sr), facc)
      )
    );
  }
}

/// Evaluate (or ...) pattern alternatives sequentially, threading unmatched states to subsequent alternatives.
[[nodiscard]] AlVal xan_vc_match_or_alts(auto alts, auto sv, auto sk, auto env, auto rem_sts, auto genv, auto trust_inv, auto macc) {
  if (al_is_null(alts) || al_is_null(rem_sts)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(macc), rem_sts});
  } else {
    return xan_let_ok(
      (r(
        xan_vc_match_or_step(
          al_head(alts),
          sv,
          sk,
          env,
          rem_sts,
          genv,
          trust_inv,
          nullptr,
          nullptr
        )
      ))(),
      xan_vc_match_or_alts(
        al_tail(alts),
        sv,
        sk,
        env,
        al_at_c<1>(r),
        genv,
        trust_inv,
        xan_rev_append(al_at_c<0>(r), macc)
      )
    );
  }
}

/// Match one (or ...) alternative pattern across all remaining unmatched states.
[[nodiscard]] AlVal xan_vc_match_or_step(auto pat, auto sv, auto sk, auto env, auto sts, auto genv, auto trust_inv, auto macc, auto facc) {
  if (al_is_null(sts)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(macc), al_reverse(facc)});
  } else {
    return xan_let_ok(
      (r(xan_vc_match_pat(pat, sv, sk, env, al_head(sts), genv, true, nullptr, trust_inv)))(),
      xan_vc_match_or_step(
        pat,
        sv,
        sk,
        env,
        al_tail(sts),
        genv,
        trust_inv,
        xan_rev_append(al_at_c<0>(r), macc),
        xan_rev_append(al_at_c<1>(r), facc)
      )
    );
  }
}

/// Expand a data-typed value sv into disjoint variant states so nested ADT matches close cleanly!
[[nodiscard]] AlVal xan_vc_expand_adt_variants(auto vlist, auto sv, auto sk, auto tp_bind, auto st, auto genv, auto acc) {
  if (al_is_null(vlist)) {
    return xan_vc_prune_states(al_reverse(acc), nullptr);
  } else {
    const auto v = al_head(vlist);
    const auto vn = al_head(v);
    const auto fspecs = al_tail(v);
    const auto fkr = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_bind, nullptr);
    if (al_is_null(al_head(fkr))) {
      return xan_err_cat("Could not resolve ADT variant field types for ", al_str(vn));
    } else {
      const auto fks = al_tail(fkr);
      const auto ar = xan_vc_alloc_adt_fields(fspecs, fks, st, nullptr);
      const auto fids = al_head(ar);
      const auto s1 = al_tail(ar);
      const auto cr = xan_st_app(s1, al_cat("ctor:", al_str(vn)), al_cons(al_sym("ctor"), vn), fids, sk);
      const auto cid = al_head(cr);
      const auto s2 = al_tail(cr);
      const auto sr_sv = xan_st_sizeof(s2, sv);
      const auto s3 = xan_vc_add_adt_sizeof_eq(al_head(sr_sv), fids, fks, al_tail(sr_sv));
      const auto s4 = xan_st_add_teq(s3, sv, cid);
      return xan_vc_expand_adt_variants(al_tail(vlist), sv, sk, tp_bind, st, genv, al_cons(s4, acc));
    }
  }
}

/// Expand every unexpanded ADT scrutinee state into disjoint variant cases before matching.
[[nodiscard]] AlVal xan_vc_expand_adt_sts(auto sv, auto sk, auto sts, auto genv, auto acc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto st = al_head(sts);
    if (al_is_pair(sk) &&
      al_eq(al_head(sk), al_sym("data")) &&
      al_has(xan_ge_dmap(genv), al_head(al_tail(sk))) &&
      al_is_null(xan_vc_find_bound_ctor(sv, st))) {
      const auto drec = al_get(xan_ge_dmap(genv), al_head(al_tail(sk)));
      const auto tp_bind = xan_bind_tparams(al_at_c<0>(drec), al_tail(al_tail(sk)), AlMap{});
      return xan_let_ok(
        (er(xan_vc_expand_adt_variants(al_at_c<1>(drec), sv, sk, tp_bind, st, genv, nullptr)))(),
        xan_vc_expand_adt_sts(sv, sk, al_tail(sts), genv, xan_rev_append(er, acc))
      );
    } else {
      return xan_vc_expand_adt_sts(sv, sk, al_tail(sts), genv, al_cons(st, acc));
    }
  }
}

/// Check if pattern `p` is a refutable ADT/struct constructor pattern (directly or inside `(or ...)`).
[[nodiscard]] AlVal xan_pat_is_ctor_refut_p(auto p, auto vmap, auto smap) {
  if (al_is_sym(p) &&
    (!al_is_null(p)) &&
    al_has(vmap, p) &&
    al_is_null(al_at_c<2>(al_get(vmap, p)))) {
    return true;
  } else if (al_is_pair(p) && al_eq(al_head(p), al_sym("or"))) {
    return xan_pats_any_ctor_refut_p(al_tail(p), vmap, smap);
  } else if (al_is_pair(p) &&
    al_is_sym(al_head(p)) &&
    (al_has(vmap, al_head(p)) || al_has(smap, al_head(p)))) {
    return true;
  } else {
    return nullptr;
  }
}

/// True iff any pattern in `ps` is a refutable ADT/struct constructor pattern.
[[nodiscard]] AlVal xan_pats_any_ctor_refut_p(auto ps, auto vmap, auto smap) {
  if (!al_is_pair(ps)) {
    return nullptr;
  } else if (al_truthy(xan_pat_is_ctor_refut_p(al_head(ps), vmap, smap))) {
    return true;
  } else {
    return xan_pats_any_ctor_refut_p(al_tail(ps), vmap, smap);
  }
}

/// Pre-scan nested constructor sub-patterns inside `pat`, threading `marks` left-to-right across `(or ...)` alternatives.
[[nodiscard]] AlVal xan_prescan_nested_pat(auto pat, auto vmap, auto smap, auto marks) {
  if (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    (al_has(vmap, al_head(pat)) || al_has(smap, al_head(pat)))) {
    return xan_prescan_ctor_args(al_str(al_head(pat)), al_tail(pat), int64_t{0}, vmap, smap, marks);
  } else {
    return al_cons(true, marks);
  }
}

/// Pre-scan one constructor argument at key `k = "ctor:idx"`, walking nested `(or ...)` alternatives sequentially.
[[nodiscard]] AlVal xan_prescan_ctor_arg(auto k, auto a, auto vmap, auto smap, auto marks) {
  if (al_is_pair(a) && al_eq(al_head(a), al_sym("or"))) {
    return xan_prescan_arg_or(k, al_tail(a), vmap, smap, marks);
  } else if (al_has(marks, k) && al_truthy(xan_pat_wild_like_p(a, vmap))) {
    return al_cons(nullptr, "Nested catch-all sub-pattern on an unvalidated ADT/struct payload is unmodeled; match every constructor explicitly");
  } else {
    return xan_let_ok(
      (m1(xan_prescan_nested_pat(a, vmap, smap, marks)))(),
      al_cons(true, al_if(al_truthy(xan_pat_is_ctor_refut_p(a, vmap, smap)), [&]() { return al_put(m1, k, true); }, [&]() { return m1; }))
    );
  }
}

/// Walk alternatives of a nested `(or ...)` inside a constructor argument, updating `marks` after each alternative.
[[nodiscard]] AlVal xan_prescan_arg_or(auto k, auto alts, auto vmap, auto smap, auto marks) {
  if (!al_is_pair(alts)) {
    return al_cons(true, marks);
  } else {
    return xan_let_ok(
      (m1(xan_prescan_ctor_arg(k, al_head(alts), vmap, smap, marks)))(),
      xan_prescan_arg_or(k, al_tail(alts), vmap, smap, m1)
    );
  }
}

/// Walk constructor sub-patterns `args` from left to right, rejecting marked catch-alls and updating `marks`.
[[nodiscard]] AlVal xan_prescan_ctor_args(auto cname, auto args, auto idx, auto vmap, auto smap, auto marks) {
  if (!al_is_pair(args)) {
    return al_cons(true, marks);
  } else {
    const auto k = al_cat(cname, al_cat(":", al_str(idx)));
    return xan_let_ok(
      (m1(xan_prescan_ctor_arg(k, al_head(args), vmap, smap, marks)))(),
      xan_prescan_ctor_args(cname, al_tail(args), al_fx_add(idx, int64_t{1}), vmap, smap, m1)
    );
  }
}

/// Pre-scan one top-level clause pattern, threading `marks` sequentially across top-level `(or ...)` alternatives.
[[nodiscard]] AlVal xan_prescan_top_pat(auto pat, auto sk, auto utd_adt_p, auto vmap, auto smap, auto marks) {
  if (al_is_pair(pat) && al_eq(al_head(pat), al_sym("or"))) {
    return xan_prescan_top_or(al_tail(pat), sk, utd_adt_p, vmap, smap, marks);
  } else if (al_truthy(utd_adt_p) && al_truthy(xan_pat_wild_like_p(pat, vmap))) {
    return al_cons(nullptr, al_cat("Catch-all match arm on an unvalidated ADT/struct value (payload, element or generic field) is unmodeled; match every constructor explicitly: ", al_str(sk)));
  } else if ((al_len(marks) > int64_t{0}) && al_truthy(xan_pat_wild_like_p(pat, vmap))) {
    return al_cons(nullptr, "Catch-all match arm after a nested ADT/struct payload pattern is unmodeled (forged payload fallthrough); match every constructor explicitly");
  } else {
    return xan_prescan_nested_pat(pat, vmap, smap, marks);
  }
}

/// Walk top-level `(or ...)` alternatives sequentially so later catch-alls after refutable patterns fail closed.
[[nodiscard]] AlVal xan_prescan_top_or(auto alts, auto sk, auto utd_adt_p, auto vmap, auto smap, auto marks) {
  if (!al_is_pair(alts)) {
    return al_cons(true, marks);
  } else {
    return xan_let_ok(
      (m1(xan_prescan_top_pat(al_head(alts), sk, utd_adt_p, vmap, smap, marks)))(),
      xan_prescan_top_or(al_tail(alts), sk, utd_adt_p, vmap, smap, m1)
    );
  }
}

/// Pre-scan ALL clauses of a match before state-reduction short-circuiting so V-05 rejects:
/// (1) any catch-all arm on an unvalidated ADT/struct scrutinee (even trailing after exhaustive constructors), and
/// (2) any catch-all arm (outer, nested, or later inside an `(or ...)`) following a refutable nested ADT/struct pattern.
[[nodiscard]] AlVal xan_vc_prescan_match_utd(auto cls, auto sk, auto utd_adt_p, auto vmap, auto smap, auto marks) {
  if (al_is_null(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto sr = xan_split_match_clause(al_head(cls));
    if (al_is_null(al_at_c<0>(sr))) {
      return al_cons(nullptr, "Malformed match clause");
    } else {
      return xan_let_ok(
        (marks2(xan_prescan_top_pat(al_at_c<1>(sr), sk, utd_adt_p, vmap, smap, marks)))(),
        xan_vc_prescan_match_utd(al_tail(cls), sk, utd_adt_p, vmap, smap, marks2)
      );
    }
  }
}

/// Match arm dispatcher across all clauses (pre-scans all arms for V-05 soundness, then expands ADT scrutinee!)
[[nodiscard]] AlVal xan_vc_eval_match_clauses(auto cls, auto sv, auto sk, auto env, auto sts, auto cov_adts, auto genv, auto exp_k, auto acc_brs) {
  const auto bk = xan_strip_utd(sk);
  const auto utd_adt_p = al_and(
    xan_utd_p(sk),
    [&]() -> AlVal {
      return (al_is_pair(bk) &&
        (al_eq(al_head(bk), al_sym("data")) || al_eq(al_head(bk), al_sym("struct"))));
    }
  );
  const auto is_adt = (al_is_pair(bk) && al_eq(al_head(bk), al_sym("data")));
  return xan_let_ok(
    (_chk(
      xan_vc_prescan_match_utd(
        cls,
        bk,
        utd_adt_p,
        xan_ge_vmap(genv),
        xan_ge_smap(genv),
        AlMap{}
      )
    ))(ests(
      [&]() -> AlVal {
        if (al_truthy(is_adt) &&
          (!(al_truthy(xan_ev_ctor_term_p(sv, al_head(sts))) &&
            al_truthy(xan_ev_pats_flat_p(cls, xan_ge_vmap(genv)))))) {
          return xan_st_event_list(
            sts,
            xan_ev_match_kind(cls, xan_ge_vmap(genv), al_head(sts)),
            al_list(sv),
            nullptr
          );
        } else {
          return al_cons(true, sts);
        }
      }()
    )),
    xan_let_ok(
      (er(al_if(al_truthy(is_adt), [&]() { return xan_vc_expand_adt_sts(sv, bk, ests, genv, nullptr); }, [&]() { return al_cons(true, ests); })))(),
      xan_vc_eval_match_clauses_loop(cls, sv, sk, env, er, cov_adts, genv, exp_k, acc_brs)
    )
  );
}

/// Record or justify one trap event on every state of a list.
[[nodiscard]] AlVal xan_st_event_list(auto sts, auto kind, auto tids, auto acc) {
  if (al_is_null(sts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xan_let_ok(
      (s1(xan_st_event(al_head(sts), kind, tids)))(),
      xan_st_event_list(al_tail(sts), kind, tids, al_cons(s1, acc))
    );
  }
}

/// Canonical arity-check shape of a match pattern: binders become `_` (they never trap), constructor heads and
/// literals stay, so matches differing only in binder names share one trap-event kind.
[[nodiscard]] AlVal xan_ev_pat_shape(auto pat, auto vmap) {
  if (al_truthy(xan_name_sym_p(pat))) {
    if (al_has(vmap, pat) && al_is_null(al_at_c<2>(al_get(vmap, pat)))) {
      return pat;
    } else {
      return al_sym("_");
    }
  } else if (al_is_pair(pat) &&
    al_truthy(xan_proper_list_p(pat)) &&
    (!(al_eq(al_head(pat), al_sym("quote"))))) {
    return al_cons(al_head(pat), xan_list_map(
      [=](auto p) -> AlVal {
        return xan_ev_pat_shape(p, vmap);
      },
      al_tail(pat)
    ));
  } else {
    return pat;
  }
}

/// Is term sv an ADT constructor application built on this path (a freshly constructed, well-formed value)?
[[nodiscard]] AlVal xan_ev_ctor_term_p(auto sv, auto st) {
  const auto d = al_get(al_at_c<1>(st), sv);
  return ((!al_is_null(d)) &&
    al_eq(al_at_c<0>(d), al_sym("app")) &&
    al_is_pair(al_at_c<1>(d)) &&
    al_eq(al_head(al_at_c<1>(d)), al_sym("ctor")));
}

/// Is a canonical pattern shape flat: a top-level constructor (or `_`) whose arguments are only `_` or literals, so
/// matching it checks just the scrutinee's own tag/arity and never inspects a payload?
[[nodiscard]] AlVal xan_ev_pat_flat_p(auto sh, auto top) {
  if (al_eq(sh, al_sym("_"))) {
    return true;
  } else if (al_is_null(sh) || al_eq(sh, true) || al_is_int(sh) || al_is_str(sh)) {
    return true;
  } else if (al_is_sym(sh)) {
    return top;
  } else if (al_truthy(top) && al_is_pair(sh) && al_eq(al_head(sh), al_sym("or"))) {
    return xan_list_all_p(
      [=](auto x) -> AlVal {
        return xan_ev_pat_flat_p(x, true);
      },
      al_tail(sh)
    );
  } else if (al_truthy(top) &&
    al_is_pair(sh) &&
    al_is_sym(al_head(sh)) &&
    (!(al_eq(al_head(sh), al_sym("quote"))))) {
    return xan_list_all_p(
      [=](auto x) -> AlVal {
        return xan_ev_pat_flat_p(x, nullptr);
      },
      al_tail(sh)
    );
  } else {
    return nullptr;
  }
}

/// Are all clause patterns flat (see xan-ev-pat-flat-p)?
[[nodiscard]] AlVal xan_ev_pats_flat_p(auto cls, auto vmap) {
  return xan_list_all_p(
    [=](auto cl) -> AlVal {
      return xan_ev_pat_flat_p(xan_ev_pat_shape(al_at_c<1>(xan_split_match_clause(cl)), vmap), true);
    },
    cls
  );
}

/// Trap-event kind of an ADT match: the clause pattern shapes; a `:when` guard decides which later arm runs its checks,
/// so a guarded match gets a site-unique kind that no other evaluation can justify (fail closed).
[[nodiscard]] AlVal xan_ev_match_kind(auto cls, auto vmap, auto st) {
  if (al_truthy(xan_list_any_p(
    [=](auto cl) -> AlVal {
      return al_at_c<2>(xan_split_match_clause(cl));
    },
    cls
  ))) {
    return al_cons(al_sym("match-guarded"), al_at_c<0>(st));
  } else {
    return al_cons(al_sym("match"), al_format_sexp(xan_list_map(
      [=](auto cl) -> AlVal {
        return xan_ev_pat_shape(al_at_c<1>(xan_split_match_clause(cl)), vmap);
      },
      cls
    )));
  }
}

/// Retype a matched-ADT branch returning a known constructor `vn` from `(data D s1..sn)` to `exp-k = (data D t1..tn)`
/// when `vn`'s instantiated field kinds are identical under both parameter lists (e.g. `(Err e)` / `(None)` short-circuit).
[[nodiscard]] AlVal xan_vc_retype_ctor_brs(auto brs, auto exp_k, auto genv, auto acc) {
  if (al_is_null(brs)) {
    return al_reverse(acc);
  } else {
    const auto b = al_head(brs);
    const auto rid = al_at_c<0>(b);
    const auto rk = al_at_c<1>(b);
    const auto st = al_at_c<2>(b);
    const auto bk = xan_strip_utd(rk);
    const auto ek = xan_strip_utd(exp_k);
    const auto b2 = [&]() -> AlVal {
      if (al_is_pair(bk) &&
        al_eq(al_head(bk), al_sym("data")) &&
        al_is_pair(ek) &&
        al_eq(al_head(ek), al_sym("data")) &&
        al_eq(al_head(al_tail(bk)), al_head(al_tail(ek))) &&
        (!(al_equal(bk, ek)))) {
        const auto ci = xan_vc_find_bound_ctor(rid, st);
        if (al_is_null(ci)) {
          return b;
        } else {
          const auto vn = al_head(ci);
          const auto drec = al_get(xan_ge_dmap(genv), al_head(al_tail(bk)));
          const auto vrec = al_if(al_is_null(drec), [&]() { return nullptr; }, [&]() { return al_assoc(vn, al_at_c<1>(drec)); });
          if (al_is_null(vrec)) {
            return b;
          } else {
            const auto fspecs = al_tail(vrec);
            const auto tp_b = xan_bind_tparams(al_at_c<0>(drec), al_tail(al_tail(bk)), AlMap{});
            const auto tp_e = xan_bind_tparams(al_at_c<0>(drec), al_tail(al_tail(ek)), AlMap{});
            const auto fkb = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_b, nullptr);
            const auto fke = xan_vc_field_kinds(fspecs, xan_ge_smap(genv), xan_ge_dmap(genv), tp_e, nullptr);
            if (al_truthy(al_head(fkb)) &&
              al_truthy(al_head(fke)) &&
              al_equal(al_tail(fkb), al_tail(fke)) &&
              al_equal(xan_t12_field_refs(fspecs, tp_b, nullptr), xan_t12_field_refs(fspecs, tp_e, nullptr))) {
              return std::vector<AlVal>{
                rid,
                al_if(al_truthy(xan_utd_p(rk)), [&]() { return xan_utd_kind(ek); }, [&]() { return ek; }),
                st,
              };
            } else {
              return b;
            }
          }
        }
      } else {
        return b;
      }
    }();
    return xan_vc_retype_ctor_brs(al_tail(brs), exp_k, genv, al_cons(b2, acc));
  }
}

/// Walk match clauses, evaluating :when guards and bodies on matched states and failing on reachable fallthrough.
[[nodiscard]] AlVal xan_vc_eval_match_clauses_loop(auto cls, auto sv, auto sk, auto env, auto sts, auto cov_adts, auto genv, auto exp_k, auto acc_brs) {
  if (al_is_null(sts)) {
    return al_cons(true, al_reverse(acc_brs));
  } else if (al_is_null(cls)) {
    return al_cons(nullptr, "Match error: reachable non-exhaustive fallthrough in verified function");
  } else {
    const auto sr = xan_split_match_clause(al_head(cls));
    if (al_is_null(al_at_c<0>(sr))) {
      return al_cons(nullptr, "Malformed match clause");
    } else {
      const auto pat = al_at_c<1>(sr);
      const auto hasg = al_at_c<2>(sr);
      const auto guard = al_at_c<3>(sr);
      const auto body = al_at_c<4>(sr);
      return xan_let_ok(
        (mr(
          xan_vc_match_arm_sts(
            pat,
            sv,
            sk,
            env,
            sts,
            genv,
            true,
            (!al_truthy(xan_utd_p(sk))),
            nullptr,
            nullptr
          )
        ))(),
        [&]() -> AlVal {
          const auto m_ests = al_at_c<0>(mr);
          const auto f_sts = al_at_c<1>(mr);
          return xan_let_ok(
            (gr(xan_t18a_guard_ests(hasg, guard, m_ests, env, genv)))(),
            [&]() -> AlVal {
              const auto run_ests = al_head(gr);
              const auto gfail_sts = al_tail(gr);
              return xan_let_ok(
                (br0(xan_vc_eval_over_ests(body, run_ests, genv, exp_k, nullptr)))(),
                [&]() -> AlVal {
                  const auto br = al_if(al_is_null(exp_k), [&]() { return br0; }, [&]() { return xan_vc_retype_ctor_brs(br0, exp_k, genv, nullptr); });
                  const auto next_sts = xan_append_fast(f_sts, gfail_sts);
                  const auto cv = al_if(al_truthy(hasg), [&]() { return nullptr; }, [&]() { return xan_pat_top_ctor_covered(pat, xan_ge_vmap(genv)); });
                  const auto ncov = al_if(al_is_null(cv), [&]() { return cov_adts; }, [&]() { return al_put(cov_adts, cv, true); });
                  return xan_vc_eval_match_clauses_loop(
                    al_tail(cls),
                    sv,
                    sk,
                    env,
                    next_sts,
                    ncov,
                    genv,
                    exp_k,
                    xan_rev_append(br, acc_brs)
                  );
                }()
              );
            }()
          );
        }()
      );
    }
  }
}

/// Match a single clause's top-level pattern against every currently surviving fallthrough state.
[[nodiscard]] AlVal xan_vc_match_arm_sts(auto pat, auto sv, auto sk, auto env, auto sts, auto genv, auto is_top, auto trust_inv, auto macc, auto facc) {
  if (al_is_null(sts)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(macc), al_reverse(facc)});
  } else {
    return xan_let_ok(
      (r(xan_vc_match_pat(pat, sv, sk, env, al_head(sts), genv, nullptr, is_top, trust_inv)))(),
      xan_vc_match_arm_sts(
        pat,
        sv,
        sk,
        env,
        al_tail(sts),
        genv,
        is_top,
        trust_inv,
        xan_rev_append(al_at_c<0>(r), macc),
        xan_rev_append(al_at_c<1>(r), facc)
      )
    );
  }
}

/// Split pattern-matched (env . state) pairs across a :when guard into guard-true and guard-false paths.
[[nodiscard]] AlVal xan_vc_eval_guard_ests(auto guard, auto ests, auto genv, auto tacc, auto facc) {
  if (al_is_null(ests)) {
    return al_cons(true, al_cons(al_reverse(tacc), al_reverse(facc)));
  } else {
    const auto es = al_head(ests);
    const auto env1 = al_head(es);
    const auto st1 = al_tail(es);
    return xan_let_ok(
      (r(xan_vc_eval_cond(guard, env1, st1, genv)))(),
      xan_vc_eval_guard_ests(
        guard,
        al_tail(ests),
        genv,
        xan_rev_append(xan_vc_tag_env(env1, al_head(r), nullptr), tacc),
        xan_rev_append(al_tail(r), facc)
      )
    );
  }
}

/// Termination & Decreases Measure Verification on Self-Recursive Calls
[[nodiscard]] AlVal xan_vc_eval_measure_expr(auto mexpr, auto env, auto st, auto genv) {
  return xan_let_ok(
    (er(xan_vc_eval(mexpr, env, st, genv, nullptr)))(),
    [&]() -> AlVal {
      if (!(xan_proper_list_len(er) == int64_t{1})) {
        return al_cons(nullptr, "decreases measure must be deterministic (single branch)");
      } else {
        const auto b = al_head(er);
        const auto id = al_at_c<0>(b);
        const auto k = al_at_c<1>(b);
        const auto s1 = al_at_c<2>(b);
        if (al_truthy(xan_int_k_p(k))) {
          return al_cons(true, al_cons(id, s1));
        } else if (al_eq(k, al_sym("i64vec")) ||
          al_eq(k, al_sym("i32vec")) ||
          al_eq(k, al_sym("u8vec")) ||
          al_eq(k, al_sym("f32vec")) ||
          al_truthy(xan_list_kind_p(k))) {
          const auto lr = xan_st_vlen(s1, id);
          return al_cons(true, al_cons(al_head(lr), al_tail(lr)));
        } else if (al_is_pair(k) && al_eq(al_head(k), al_sym("data"))) {
          const auto sr = xan_st_sizeof(s1, id);
          return al_cons(true, al_cons(al_head(sr), al_tail(sr)));
        } else {
          return al_cons(nullptr, al_cat("Unsupported decreases measure type: ", al_str(k)));
        }
      }
    }()
  );
}

