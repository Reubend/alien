// [Alien pure view (cpp) | 108 fns, 0 structs | 0 effectful]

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
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
inline AlVal al_unquote_splice(AlVal x) { return x; }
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

[[nodiscard]] AlVal xar_compact_pat_bind(auto pat, auto bound);
[[nodiscard]] std::string xar_compact_base_name_loop(std::string s, int64_t i, int64_t n);
[[nodiscard]] AlVal xar_compact_expr_ctx(auto expr, auto bound, auto stbl, auto mod_ctx);
[[nodiscard]] AlVal xar_compact_forms_ctx_loop(auto forms, auto top_bound, auto stbl, auto mod_ctx, auto acc);
[[nodiscard]] AlVal xar_drop_n(auto xs, int64_t n);
[[nodiscard]] AlVal xar_take_n(auto xs, int64_t n, auto acc);
[[nodiscard]] AlVal xar_fmt_compact_node(auto node, auto col);
[[nodiscard]] AlVal xar_cs_collect_topfns(auto forms);
[[nodiscard]] AlVal xar_mnorm_variant_names(auto vs, auto acc);
[[nodiscard]] AlVal xar_mnorm_alt_vars_list(auto pats, auto vars, auto acc);
[[nodiscard]] AlVal xar_mnorm_check_pats(auto pats, auto vars);
[[nodiscard]] AlVal xar_mnorm_check_alts(auto alts, auto vars, auto ref);
[[nodiscard]] AlVal xar_mnorm_seq_kind_p(auto p, auto kind);
[[nodiscard]] AlVal xar_mnorm_disjoint_list_p(auto ps1, auto ps2, auto vars);
[[nodiscard]] AlVal xar_mnorm_disjoint_all_p(auto p, auto ps, auto vars);
[[nodiscard]] AlVal xar_mnorm_bad_or_list_p(auto pats, auto vars, auto lang, auto hasg);
[[nodiscard]] AlVal xar_mnorm_items(auto forms, auto rest, std::vector<AlPair> edits, AlMap vars, std::string lang, std::vector<std::vector<AlVal>> kstk);
[[nodiscard]] AlVal xar_mnorm_cont(auto val, AlMap vars, std::string lang, std::vector<std::vector<AlVal>> kstk);
[[nodiscard]] AlVal xar_mnorm_patch(auto forms, std::vector<AlPair> edits, std::vector<AlVal> acc);
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_render_program_dispatch(auto forms, auto lang, auto annotate, auto cases, auto docmap);

/// Return true when symbol `x` equals any of the listed quoted symbols (evaluating `x` once).
// macro
[[nodiscard]] AlVal xar_cs_m_sym_in(auto x, const std::vector<AlVal>& syms) {
  const auto go = [=](auto self, auto v, auto xs, auto acc) -> AlVal {
    if (al_is_null(xs)) {
      return al_reverse(acc);
    } else {
      return self(self, v, al_tail(xs), al_cons(al_quasiquote(sexp(al_sym("eq"), al_unquote(v), sexp(al_sym("quote"), al_unquote(al_head(xs))))), acc));
    }
  };
  return al_quasiquote(sexp(
    al_sym("let"),
    sexp(sexp(al_sym("x#"), al_unquote(x))),
    sexp(
      al_sym("or"),
      al_unquote_splice(go(go, al_quasiquote(al_sym("x#")), syms, nullptr))
    )
  ));
}

/// Only aliases whose behaviour is identical for EVERY input (including ill-typed ones and
/// error messages) may be canonicalized: verified against the compiler.  The polymorphic
/// 1-token forms len/at/put/str/sym/int are NOT equivalent to the typed builtins
/// (string-length, vec-ref, vec-set, number-to-string, string-to-number, ...): the typed
/// ones raise on wrong types or differ on valid input (f64->str 5 = "5.0"), the polymorphic
/// ones silently accept, so rewriting one into the other would change behaviour.
[[nodiscard]] AlVal xar_compact_rename_builtin(auto hn) {
  return xar_pjtr_m_str_case(
    hn,
    "string-append"(al_sym("cat")),
    "substring"(al_sym("sub")),
    "map-get"(al_sym("get")),
    "map-get-or"(al_sym("get-or")),
    "map-has"(al_sym("has")),
    "map-del"(al_sym("del")),
    else_(nullptr)
  );
}

/// Record a non-wildcard bound symbol in the compact rewriter's lexical shadow set.
[[nodiscard]] AlVal xar_compact_bind_sym(auto sym, auto bound) {
  if (al_is_sym(sym)) {
    const auto nm = al_str(sym);
    if (al_equal(nm, "_")) {
      return bound;
    } else {
      return al_put(bound, nm, true);
    }
  } else {
    return bound;
  }
}

/// Extract the variable symbol from a possibly typed `let` binder and add it to the lexical shadow
/// set.
[[nodiscard]] AlVal xar_compact_bind_lhs(auto lhs, auto bound) {
  const auto [sym, _ht, _ty] = xar_split_let_lhs(lhs);
  return xar_compact_bind_sym(sym, bound);
}

/// Add all parameter symbols (including rest parameters) of a `def`/`lambda` to the compact rewriter's
/// shadow set.
[[nodiscard]] AlVal xar_compact_bind_params(auto ps, auto bound) {
  if (al_is_null(ps)) {
    return bound;
  } else if (al_is_pair(ps)) {
    const auto [sym, _ht, _ty] = xar_split_typed_item(al_head(ps));
    return xar_compact_bind_params(al_tail(ps), xar_compact_bind_sym(sym, bound));
  } else if (al_is_sym(ps)) {
    return xar_compact_bind_sym(ps, bound);
  } else {
    return bound;
  }
}

/// Recursively compact refinement predicates inside typed parameter declarations while leaving plain
/// parameters untouched.
[[nodiscard]] AlVal xar_compact_params_list_ctx(auto ps, auto bound, auto stbl, auto mod_ctx, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_is_pair(ps)) {
    const auto [sym, has_ty, ty, has_pred, pred] = xar_split_typed_param(al_head(ps));
    if (al_truthy(has_pred)) {
      return xar_compact_params_list_ctx(
        al_tail(ps),
        bound,
        stbl,
        mod_ctx,
        al_cons(al_list(sym, ty, xar_compact_expr_ctx(pred, bound, stbl, mod_ctx)), acc)
      );
    } else {
      return xar_compact_params_list_ctx(
        al_tail(ps),
        bound,
        stbl,
        mod_ctx,
        al_cons(al_head(ps), acc)
      );
    }
  } else {
    return xar_rev_append(acc, ps);
  }
}

/// Add all destructured binder variables of an `mv-let`/`bind` form to the compact rewriter's shadow
/// set.
[[nodiscard]] AlVal xar_compact_bind_var_list(auto vars, auto bound) {
  if (al_is_null(vars)) {
    return bound;
  } else if (al_is_pair(vars)) {
    return xar_compact_bind_var_list(al_tail(vars), xar_compact_bind_lhs(al_head(vars), bound));
  } else if (al_is_sym(vars)) {
    return xar_compact_bind_sym(vars, bound);
  } else {
    return bound;
  }
}

/// Collect lexical binders introduced by a list of match sub-patterns for the compact rewriter.
[[nodiscard]] AlVal xar_compact_pat_bind_list(auto pats, auto bound) {
  if (al_is_null(pats)) {
    return bound;
  } else if (al_is_pair(pats)) {
    return xar_compact_pat_bind_list(al_tail(pats), xar_compact_pat_bind(al_head(pats), bound));
  } else {
    return xar_compact_pat_bind(pats, bound);
  }
}

/// Record bindings introduced by `(record (:k) (:k pat) (:k :opt pat [dflt]) (:k :default e) &open rest)` field specs.
// local
[[nodiscard]] AlVal xar_compact_rec_pat_bind(auto fs, auto bound) {
  if (!al_is_pair(fs)) {
    return bound;
  } else {
    const auto f = al_head(fs);
    return xar_compact_rec_pat_bind(
      al_tail(fs),
      [&]() -> AlVal {
        if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
          const auto ks = al_str(al_head(f));
          const auto is_kw = ((al_len(ks) > int64_t{1}) && (al_at_c<0>(ks) == int64_t{58}));
          const auto tail = al_tail(f);
          const auto t0_low = al_if((al_is_pair(tail) && al_is_sym(al_head(tail)) && (!al_is_null(al_head(tail)))), [&]() { return al_string_downcase(al_str(al_head(tail))); }, [&]() { return ""; });
          if (al_truthy(is_kw) && (al_is_null(tail) || al_equal(t0_low, ":default"))) {
            const auto pun = al_string_downcase(al_sub(ks, int64_t{1}, al_len(ks)));
            if (al_equal(pun, "_") || al_equal(pun, "t") || al_equal(pun, "nil")) {
              return bound;
            } else {
              return al_put(bound, pun, true);
            }
          } else if (al_equal(t0_low, ":opt") && al_is_pair(al_tail(tail))) {
            return xar_compact_pat_bind(al_head(al_tail(tail)), bound);
          } else if (al_is_pair(tail)) {
            return xar_compact_pat_bind(al_head(tail), bound);
          } else {
            return bound;
          }
        } else if (al_is_sym(f) && (!al_is_null(f)) && (!(al_equal(al_string_downcase(al_str(f)), "&open")))) {
          return xar_compact_pat_bind(f, bound);
        } else {
          return bound;
        }
      }()
    );
  }
}

/// Record variable symbols bound by a `match` pattern (skipping literals, quotes, `_`, `nil`, `t`) so
/// body rewrites respect shadowing.
[[nodiscard]] AlVal xar_compact_pat_bind(auto pat, auto bound) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_f64(pat) || al_is_str(pat)) {
    return bound;
  } else if (al_is_sym(pat)) {
    const auto nm = al_str(pat);
    if (al_equal(nm, "_") || al_equal(nm, "nil") || al_equal(nm, "t")) {
      return bound;
    } else {
      return al_put(bound, nm, true);
    }
  } else if (!al_is_pair(pat)) {
    return bound;
  } else if (al_is_sym(al_head(pat)) &&
    (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit")))) {
    return bound;
  } else if (al_is_sym(al_head(pat)) && al_eq(al_head(pat), al_sym("record"))) {
    return xar_compact_rec_pat_bind(al_tail(pat), bound);
  } else if (al_is_sym(al_head(pat))) {
    return xar_compact_pat_bind_list(al_tail(pat), bound);
  } else {
    return bound;
  }
}

/// Apply semantics-preserving compact canonicalization to every expression in a list.
[[nodiscard]] AlVal xar_compact_expr_list_ctx(auto xs, auto bound, auto stbl, auto mod_ctx, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xar_compact_expr_list_ctx(
      al_tail(xs),
      bound,
      stbl,
      mod_ctx,
      al_cons(xar_compact_expr_ctx(al_head(xs), bound, stbl, mod_ctx), acc)
    );
  }
}

/// Compact parallel `let`/`par-let` binding RHS expressions under the outer shadow set while
/// accumulating newly bound names.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_compact_let_bnds_ctx(auto bnds, auto outer_bound, auto cur_bound, auto stbl, auto mod_ctx, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(al_reverse(acc), cur_bound);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b))) {
      const auto lhs = al_head(b);
      const auto rhs2 = xar_compact_expr_ctx(al_head(al_tail(b)), outer_bound, stbl, mod_ctx);
      const auto nb = al_cons(lhs, al_cons(rhs2, al_tail(al_tail(b))));
      const auto nbound = xar_compact_bind_lhs(lhs, cur_bound);
      return xar_compact_let_bnds_ctx(
        al_tail(bnds),
        outer_bound,
        nbound,
        stbl,
        mod_ctx,
        al_cons(nb, acc)
      );
    } else {
      return xar_compact_let_bnds_ctx(
        al_tail(bnds),
        outer_bound,
        xar_compact_bind_lhs(b, cur_bound),
        stbl,
        mod_ctx,
        al_cons(b, acc)
      );
    }
  }
}

/// Compact sequential `let*` bindings, extending the lexical shadow set after each binding.
[[nodiscard]] std::tuple<AlVal, AlVal> xar_compact_letstar_bnds_ctx(auto bnds, auto bound, auto stbl, auto mod_ctx, auto acc) {
  if (al_is_null(bnds)) {
    return std::make_tuple(al_reverse(acc), bound);
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) && al_is_pair(al_tail(b))) {
      const auto lhs = al_head(b);
      const auto rhs2 = xar_compact_expr_ctx(al_head(al_tail(b)), bound, stbl, mod_ctx);
      const auto nb = al_cons(lhs, al_cons(rhs2, al_tail(al_tail(b))));
      const auto nbound = xar_compact_bind_lhs(lhs, bound);
      return xar_compact_letstar_bnds_ctx(al_tail(bnds), nbound, stbl, mod_ctx, al_cons(nb, acc));
    } else {
      return xar_compact_letstar_bnds_ctx(
        al_tail(bnds),
        xar_compact_bind_lhs(b, bound),
        stbl,
        mod_ctx,
        al_cons(b, acc)
      );
    }
  }
}

/// Compact every test and body expression across all `(cond ...)` clauses.
[[nodiscard]] AlVal xar_compact_cond_clauses_ctx(auto clauses, auto bound, auto stbl, auto mod_ctx, auto acc) {
  if (al_is_null(clauses)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_truthy(xar_proper_list_p(cl))) {
      return xar_compact_cond_clauses_ctx(
        al_tail(clauses),
        bound,
        stbl,
        mod_ctx,
        al_cons(xar_compact_expr_list_ctx(cl, bound, stbl, mod_ctx, nullptr), acc)
      );
    } else {
      return xar_compact_cond_clauses_ctx(al_tail(clauses), bound, stbl, mod_ctx, al_cons(cl, acc));
    }
  }
}

/// Compact `case` clause bodies while leaving the literal key patterns in clause heads untouched.
[[nodiscard]] AlVal xar_compact_case_clauses_ctx(auto clauses, auto bound, auto stbl, auto mod_ctx, auto acc) {
  if (al_is_null(clauses)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_truthy(xar_proper_list_p(cl))) {
      const auto ncl = al_cons(al_head(cl), xar_compact_expr_list_ctx(al_tail(cl), bound, stbl, mod_ctx, nullptr));
      return xar_compact_case_clauses_ctx(al_tail(clauses), bound, stbl, mod_ctx, al_cons(ncl, acc));
    } else {
      return xar_compact_case_clauses_ctx(al_tail(clauses), bound, stbl, mod_ctx, al_cons(cl, acc));
    }
  }
}

/// Compact `match` clause `:when` guards and bodies under each clause's pattern-extended shadow set.
[[nodiscard]] AlVal xar_compact_match_clauses_ctx(auto clauses, auto bound, auto stbl, auto mod_ctx, auto acc) {
  if (al_is_null(clauses)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_truthy(xar_proper_list_p(cl)) && al_is_pair(al_tail(cl))) {
      const auto [pat, has_g, guard, body] = xar_split_match_clause(cl);
      const auto cbound = xar_compact_pat_bind(pat, bound);
      const auto body2 = xar_compact_expr_list_ctx(body, cbound, stbl, mod_ctx, nullptr);
      const auto ncl = al_if(al_truthy(has_g), [&]() { return al_cons(pat, al_cons(al_head(al_tail(cl)), al_cons(xar_compact_expr_ctx(guard, cbound, stbl, mod_ctx), body2))); }, [&]() { return al_cons(pat, body2); });
      return xar_compact_match_clauses_ctx(al_tail(clauses), bound, stbl, mod_ctx, al_cons(ncl, acc));
    } else {
      return xar_compact_match_clauses_ctx(al_tail(clauses), bound, stbl, mod_ctx, al_cons(cl, acc));
    }
  }
}

/// Compact `recv-match` `:after` timeout clauses and pattern-guarded message clauses.
[[nodiscard]] AlVal xar_compact_recv_clauses_ctx(auto clauses, auto bound, auto stbl, auto mod_ctx, auto acc) {
  if (al_is_null(clauses)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(clauses);
    if (al_is_pair(cl) && al_truthy(xar_proper_list_p(cl))) {
      if (al_is_pair(al_head(cl)) &&
        al_is_sym(al_head(al_head(cl))) &&
        al_equal(al_string_downcase(al_str(al_head(al_head(cl)))), ":after")) {
        const auto a0 = al_head(cl);
        const auto na0 = al_if(al_is_pair(al_tail(a0)), [&]() { return al_cons(al_head(a0), al_cons(xar_compact_expr_ctx(al_head(al_tail(a0)), bound, stbl, mod_ctx), al_tail(al_tail(a0)))); }, [&]() { return a0; });
        const auto ncl = al_cons(na0, xar_compact_expr_list_ctx(al_tail(cl), bound, stbl, mod_ctx, nullptr));
        return xar_compact_recv_clauses_ctx(al_tail(clauses), bound, stbl, mod_ctx, al_cons(ncl, acc));
      } else {
        const auto [pat, has_g, guard, body] = xar_split_match_clause(cl);
        const auto cbound = xar_compact_pat_bind(pat, bound);
        const auto body2 = xar_compact_expr_list_ctx(body, cbound, stbl, mod_ctx, nullptr);
        const auto ncl = al_if(al_truthy(has_g), [&]() { return al_cons(pat, al_cons(al_head(al_tail(cl)), al_cons(xar_compact_expr_ctx(guard, cbound, stbl, mod_ctx), body2))); }, [&]() { return al_cons(pat, body2); });
        return xar_compact_recv_clauses_ctx(al_tail(clauses), bound, stbl, mod_ctx, al_cons(ncl, acc));
      }
    } else {
      return xar_compact_recv_clauses_ctx(al_tail(clauses), bound, stbl, mod_ctx, al_cons(cl, acc));
    }
  }
}

/// Compact a function/lambda's optional return refinement predicate (with `result` bound and local
/// type parameters), capability/effect header, and body forms.
[[nodiscard]] AlVal xar_compact_ret_rest_tp_ev(auto rest, auto bound, auto stbl, auto tpset, auto evset, auto mod_ctx) {
  const auto [has_ret, raw_ret, has_cap, cap_spec, reqs, ens, decs, body] = xar_split_defun_parts_ev(rest, evset);
  const auto after_ret_list = [&]() -> AlVal {
    if (al_truthy(has_ret)) {
      const auto r2 = al_tail(al_tail(rest));
      if (al_truthy(has_cap)) {
        return al_tail(r2);
      } else {
        return r2;
      }
    } else if (al_truthy(has_cap)) {
      return al_tail(rest);
    } else {
      return rest;
    }
  }();
  const auto comp_rest = [&]() -> AlVal {
    if (al_is_null(has_ret) &&
      al_is_null(has_cap) &&
      al_is_null(reqs) &&
      al_is_null(ens) &&
      al_is_null(decs)) {
      return xar_compact_expr_list_ctx(rest, bound, stbl, mod_ctx, nullptr);
    } else {
      return xar_compact_expr_list_ctx(after_ret_list, bound, stbl, mod_ctx, nullptr);
    }
  }();
  const auto with_cap = al_if(al_truthy(has_cap), [&]() { return al_cons(cap_spec, comp_rest); }, [&]() { return comp_rest; });
  if (!al_truthy(has_ret)) {
    return with_cap;
  } else {
    const auto [rbase, has_rp, rpred] = xar_split_ret_refinement_tp(raw_ret, stbl, tpset, mod_ctx);
    const auto nret = [&]() -> AlVal {
      if (al_truthy(has_rp)) {
        return al_list(
          rbase,
          xar_compact_expr_ctx(rpred, al_put(bound, "result", true), stbl, mod_ctx)
        );
      } else {
        return raw_ret;
      }
    }();
    return al_cons(al_sym("->"), al_cons(nret, with_cap));
  }
}

/// Compact a function/lambda's optional return refinement predicate (with `result` bound and local
/// type parameters), static capability header, and body forms.
[[nodiscard]] AlVal xar_compact_ret_rest_tp(auto rest, auto bound, auto stbl, auto tpset, auto mod_ctx) {
  return xar_compact_ret_rest_tp_ev(rest, bound, stbl, tpset, nullptr, mod_ctx);
}

/// Compact a function/lambda's optional return refinement predicate (with `result` bound), capability
/// header, and body forms.
[[nodiscard]] AlVal xar_compact_ret_rest_ctx(auto rest, auto bound, auto stbl, auto mod_ctx) {
  return xar_compact_ret_rest_tp(rest, bound, stbl, nullptr, mod_ctx);
}

/// Quasiquote depth-aware walker for AST compact rewriting (Sol-5):
/// never rewrites heads or keywords inside quasiquoted data; only rewrites active unquoted code at depth 1.
[[nodiscard]] AlVal xar_compact_qq_ctx(auto expr, auto depth, auto bound, auto stbl, auto mod_ctx) {
  if (!al_is_pair(expr)) {
    return expr;
  } else if (al_is_sym(al_head(expr)) &&
    al_truthy(xar_proper_list_p(expr)) &&
    (xar_proper_list_len(expr) == int64_t{2})) {
    const auto hn = al_str(al_head(expr));
    if (al_equal(hn, "quasiquote")) {
      return al_list(
        al_head(expr),
        xar_compact_qq_ctx(
          al_head(al_tail(expr)),
          al_fx_add(depth, int64_t{1}),
          bound,
          stbl,
          mod_ctx
        )
      );
    } else if (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) {
      if (depth == int64_t{1}) {
        return al_list(
          al_head(expr),
          xar_compact_expr_ctx(al_head(al_tail(expr)), bound, stbl, mod_ctx)
        );
      } else {
        return al_list(
          al_head(expr),
          xar_compact_qq_ctx(
            al_head(al_tail(expr)),
            al_fx_sub(depth, int64_t{1}),
            bound,
            stbl,
            mod_ctx
          )
        );
      }
    } else {
      return al_cons(xar_compact_qq_ctx(al_head(expr), depth, bound, stbl, mod_ctx), xar_compact_qq_ctx(al_tail(expr), depth, bound, stbl, mod_ctx));
    }
  } else {
    return al_cons(xar_compact_qq_ctx(al_head(expr), depth, bound, stbl, mod_ctx), xar_compact_qq_ctx(al_tail(expr), depth, bound, stbl, mod_ctx));
  }
}

/// AST-level compact canonicalizer rewriting exact aliases (`mv-let`->`bind`, 0-arg `make-map`->`map`,
/// Strip any leading `mod/` prefix from a symbol name so qualified `lib/macros.aln` binders are recognized.
// local
[[nodiscard]] std::string xar_compact_base_name(std::string s) {
  const auto n = al_len(s);
  return xar_compact_base_name_loop(s, al_fx_sub(n, int64_t{1}), n);
}

/// Tail-recursive backward scan for `/` in `xar-compact-base-name`.
// local
[[nodiscard]] std::string xar_compact_base_name_loop(std::string s, int64_t i, int64_t n) {
  if (i < int64_t{0}) {
    return s;
  } else if (al_at(s, i) == int64_t{47}) {
    return al_sub(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return xar_compact_base_name_loop(s, al_fx_sub(i, int64_t{1}), n);
  }
}

/// Rewrite `let-some` / `let-result` (both standard and 2-ctor forms) with sequential `let*` scoping.
// local
[[nodiscard]] AlVal xar_compact_let_adt_ctx(auto hd, auto args, auto bound, auto stbl, auto mod_ctx) {
  if (al_is_pair(args) &&
    al_is_pair(al_head(args)) &&
    al_is_pair(al_head(al_head(args))) &&
    al_truthy(xar_proper_list_p(al_head(args)))) {
    const auto [bnds2, bound2] = xar_compact_letstar_bnds_ctx(al_head(args), bound, stbl, mod_ctx, nullptr);
    return al_cons(hd, al_cons(bnds2, xar_compact_expr_list_ctx(al_tail(args), bound2, stbl, mod_ctx, nullptr)));
  } else if (al_is_pair(args) &&
    al_is_pair(al_tail(args)) &&
    al_truthy(xar_proper_list_p(al_head(al_tail(args))))) {
    const auto [bnds2, bound2] = xar_compact_letstar_bnds_ctx(al_head(al_tail(args)), bound, stbl, mod_ctx, nullptr);
    return al_cons(hd, al_cons(al_head(args), al_cons(bnds2, xar_compact_expr_list_ctx(al_tail(al_tail(args)), bound2, stbl, mod_ctx, nullptr))));
  } else {
    return al_cons(hd, xar_compact_expr_list_ctx(args, bound, stbl, mod_ctx, nullptr));
  }
}

/// Compact single-binding `(x e)` or multi-binding `((x e) ((y T) e2) ...)` `if-some`/`when-some`/`if-let`/`when-let`.
// local
[[nodiscard]] AlVal xar_compact_some_form_ctx(auto hd, auto bhn, auto args, auto bound, auto stbl, auto mod_ctx) {
  const auto bnds = al_head(args);
  const auto rest = al_tail(args);
  const auto is_if = (al_equal(bhn, "if-some") || al_equal(bhn, "if-let"));
  const auto [nbnds, bound2] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_is_sym(al_head(bnds)) && al_is_pair(al_tail(bnds))) {
      const auto rhs2 = xar_compact_expr_ctx(al_head(al_tail(bnds)), bound, stbl, mod_ctx);
      return std::make_tuple(al_cons(al_head(bnds), al_cons(rhs2, al_tail(al_tail(bnds)))), xar_compact_bind_lhs(al_head(bnds), bound));
    } else {
      return xar_compact_letstar_bnds_ctx(bnds, bound, stbl, mod_ctx, nullptr);
    }
  }();
  if (al_truthy(is_if) && al_is_pair(rest) && al_is_pair(al_tail(rest))) {
    return al_cons(hd, al_cons(nbnds, al_cons(xar_compact_expr_ctx(al_head(rest), bound2, stbl, mod_ctx), al_cons(xar_compact_expr_ctx(al_head(al_tail(rest)), bound, stbl, mod_ctx), xar_compact_expr_list_ctx(al_tail(al_tail(rest)), bound, stbl, mod_ctx, nullptr)))));
  } else {
    return al_cons(hd, al_cons(nbnds, xar_compact_expr_list_ctx(rest, bound2, stbl, mod_ctx, nullptr)));
  }
}

/// Canonicalize an expression AST by rewriting long-form builtins (`defun`->`def`, `mv-let`->`bind`,
/// `string-append`->`cat`, etc.) while respecting lexical shadowing.
[[nodiscard]] AlVal xar_compact_expr_ctx(auto expr, auto bound, auto stbl, auto mod_ctx) {
  if ((!al_is_pair(expr)) || (!al_truthy(xar_proper_list_p(expr)))) {
    return expr;
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if (!al_is_sym(hd)) {
      return al_cons(xar_compact_expr_ctx(hd, bound, stbl, mod_ctx), xar_compact_expr_list_ctx(args, bound, stbl, mod_ctx, nullptr));
    } else {
      const auto hn = al_str(hd);
      const auto bhn = xar_compact_base_name(hn);
      if (al_truthy(xar_str_eq2(hn, "quote", "__xa_vec_lit"))) {
        return expr;
      } else if (al_equal(hn, "quasiquote") && (xar_proper_list_len(args) == int64_t{1})) {
        return al_list(hd, xar_compact_qq_ctx(al_head(args), int64_t{1}, bound, stbl, mod_ctx));
      } else if (al_truthy(xar_str_eq2(hn, "mv-let", "bind")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto vars = al_head(args);
        const auto prod2 = xar_compact_expr_ctx(al_head(al_tail(args)), bound, stbl, mod_ctx);
        const auto bound2 = xar_compact_bind_var_list(vars, bound);
        const auto body2 = xar_compact_expr_list_ctx(al_tail(al_tail(args)), bound2, stbl, mod_ctx, nullptr);
        return al_cons(al_sym("bind"), al_cons(vars, al_cons(prod2, body2)));
      } else if (al_truthy(xar_str_eq2(hn, "let", "par-let")) &&
        al_is_pair(args) &&
        al_truthy(xar_proper_list_p(al_head(args)))) {
        const auto [bnds2, bound2] = xar_compact_let_bnds_ctx(al_head(args), bound, bound, stbl, mod_ctx, nullptr);
        return al_cons((al_equal(hn, "par-let") ? al_sym("par-let") : al_sym("let")), al_cons(bnds2, xar_compact_expr_list_ctx(al_tail(args), bound2, stbl, mod_ctx, nullptr)));
      } else if ((al_equal(hn, "let*") || al_equal(bhn, "let-ok") || al_equal(bhn, "and-let*")) &&
        al_is_pair(args) &&
        al_truthy(xar_proper_list_p(al_head(args)))) {
        const auto [bnds2, bound2] = xar_compact_letstar_bnds_ctx(al_head(args), bound, stbl, mod_ctx, nullptr);
        return al_cons(hd, al_cons(bnds2, xar_compact_expr_list_ctx(al_tail(args), bound2, stbl, mod_ctx, nullptr)));
      } else if (al_equal(bhn, "let-some") || al_equal(bhn, "let-result")) {
        return xar_compact_let_adt_ctx(hd, args, bound, stbl, mod_ctx);
      } else if (al_equal(bhn, "do-with") &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args)) &&
        al_truthy(xar_proper_list_p(al_head(al_tail(args))))) {
        const auto bf2 = xar_compact_expr_ctx(al_head(args), bound, stbl, mod_ctx);
        const auto [bnds2, bound2] = xar_compact_letstar_bnds_ctx(al_head(al_tail(args)), bound, stbl, mod_ctx, nullptr);
        return al_cons(hd, al_cons(bf2, al_cons(bnds2, xar_compact_expr_list_ctx(al_tail(al_tail(args)), bound2, stbl, mod_ctx, nullptr))));
      } else if (al_equal(bhn, "as->") && al_is_pair(args) && al_is_pair(al_tail(args))) {
        const auto e2 = xar_compact_expr_ctx(al_head(args), bound, stbl, mod_ctx);
        const auto nm = al_head(al_tail(args));
        const auto bound2 = xar_compact_bind_lhs(nm, bound);
        return al_cons(hd, al_cons(e2, al_cons(nm, xar_compact_expr_list_ctx(al_tail(al_tail(args)), bound2, stbl, mod_ctx, nullptr))));
      } else if (al_equal(hn, "lambda") && al_is_pair(args)) {
        const auto params = al_head(args);
        const auto bound2 = xar_compact_bind_params(params, bound);
        const auto params2 = xar_compact_params_list_ctx(params, bound2, stbl, mod_ctx, nullptr);
        const auto rest2 = xar_compact_ret_rest_ctx(al_tail(args), bound2, stbl, mod_ctx);
        return al_cons(al_sym("lambda"), al_cons(params2, rest2));
      } else if (al_equal(hn, "cond")) {
        return al_cons(al_sym("cond"), xar_compact_cond_clauses_ctx(args, bound, stbl, mod_ctx, nullptr));
      } else if (al_equal(hn, "case") && al_is_pair(args)) {
        return al_cons(al_sym("case"), al_cons(xar_compact_expr_ctx(al_head(args), bound, stbl, mod_ctx), xar_compact_case_clauses_ctx(al_tail(args), bound, stbl, mod_ctx, nullptr)));
      } else if (al_equal(hn, "match") && al_is_pair(args)) {
        return al_cons(al_sym("match"), al_cons(xar_compact_expr_ctx(al_head(args), bound, stbl, mod_ctx), xar_compact_match_clauses_ctx(al_tail(args), bound, stbl, mod_ctx, nullptr)));
      } else if (al_equal(hn, "recv-match") && al_is_pair(args)) {
        return al_cons(al_sym("recv-match"), xar_compact_recv_clauses_ctx(args, bound, stbl, mod_ctx, nullptr));
      } else if ((al_equal(bhn, "if-some") ||
          al_equal(bhn, "when-some") ||
          al_equal(bhn, "if-let") ||
          al_equal(bhn, "when-let")) &&
        al_is_pair(args) &&
        al_is_pair(al_head(args)) &&
        al_truthy(xar_proper_list_p(al_head(args)))) {
        return xar_compact_some_form_ctx(hd, bhn, args, bound, stbl, mod_ctx);
      } else if ((al_equal(hn, "if-match") || al_equal(hn, "when-match")) &&
        al_is_pair(args) &&
        al_is_pair(al_tail(args))) {
        const auto pat = al_head(args);
        const auto scrut2 = xar_compact_expr_ctx(al_head(al_tail(args)), bound, stbl, mod_ctx);
        const auto bound2 = xar_compact_pat_bind(pat, bound);
        const auto rest = al_tail(al_tail(args));
        if (al_equal(hn, "if-match") && al_is_pair(rest) && al_is_pair(al_tail(rest))) {
          return al_cons(hd, al_cons(pat, al_cons(scrut2, al_cons(xar_compact_expr_ctx(al_head(rest), bound2, stbl, mod_ctx), al_cons(xar_compact_expr_ctx(al_head(al_tail(rest)), bound, stbl, mod_ctx), xar_compact_expr_list_ctx(al_tail(al_tail(rest)), bound, stbl, mod_ctx, nullptr))))));
        } else {
          return al_cons(hd, al_cons(pat, al_cons(scrut2, xar_compact_expr_list_ctx(rest, bound2, stbl, mod_ctx, nullptr))));
        }
      } else if (al_equal(hn, "pack-dyn") && al_is_pair(args) && al_is_pair(al_tail(args))) {
        return al_cons(hd, al_cons(al_head(args), xar_compact_expr_list_ctx(al_tail(args), bound, stbl, mod_ctx, nullptr)));
      } else if (al_truthy(xar_str_eq2(hn, "with-arena", "->>"))) {
        return al_cons(hd, xar_compact_expr_list_ctx(args, bound, stbl, mod_ctx, nullptr));
      } else if (al_equal(hn, "make-map") && al_is_null(args)) {
        if (al_has(bound, "make-map") || al_has(bound, "map")) {
          return expr;
        } else {
          return al_list(al_sym("map"));
        }
      } else {
        const auto ren = al_if(al_has(bound, hn), [&]() { return nullptr; }, [&]() { return xar_compact_rename_builtin(hn); });
        const auto nhd = al_if(((!al_is_null(ren)) && (!(al_has(bound, al_str(ren))))), [&]() { return ren; }, [&]() { return hd; });
        return al_cons(nhd, xar_compact_expr_list_ctx(args, bound, stbl, mod_ctx, nullptr));
      }
    }
  }
}

/// Canonicalize top-level declarations (`defun`->`def`, `defun-local`->`def-`, `defstruct`->`struct`)
/// with top-level shadow bindings seeded in `top-bound`.
[[nodiscard]] AlVal xar_compact_top_form_ctx_b(auto f, auto top_bound, auto stbl, auto mod_ctx) {
  if (!(al_is_pair(f) && al_is_sym(al_head(f)) && al_truthy(xar_proper_list_p(f)))) {
    return xar_compact_expr_ctx(f, top_bound, stbl, mod_ctx);
  } else {
    const auto hn = al_str(al_head(f));
    const auto flen = xar_proper_list_len(f);
    if ((al_equal(hn, "defun") ||
        al_equal(hn, "defun-local") ||
        al_equal(hn, "def") ||
        al_equal(hn, "def-")) &&
      (flen >= int64_t{3}) &&
      al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
      const auto [_fsym, _fraw, tps0] = xar_split_fn_hdr(al_head(al_tail(f)));
      const auto [tps, evs] = xar_partition_tparams(tps0);
      const auto nhd = (al_truthy(xar_str_eq2(hn, "defun", "def")) ? al_sym("def") : al_sym("def-"));
      const auto fname = al_head(al_tail(f));
      const auto tpset = al_if(al_is_null(tps), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(tps, AlMap{}); });
      const auto evset = al_if(al_is_null(evs), [&]() { return nullptr; }, [&]() { return xar_tparam_strs_to_set(evs, AlMap{}); });
      const auto params = al_head(al_tail(al_tail(f)));
      const auto rest = al_tail(al_tail(al_tail(f)));
      const auto bound = xar_compact_bind_params(params, top_bound);
      const auto params2 = xar_compact_params_list_ctx(params, bound, stbl, mod_ctx, nullptr);
      const auto rest2 = xar_compact_ret_rest_tp_ev(rest, bound, stbl, tpset, evset, mod_ctx);
      return al_cons(nhd, al_cons(fname, al_cons(params2, rest2)));
    } else if (al_truthy(xar_trait_form_p(f))) {
      return f;
    } else if (al_truthy(xar_t15_assoc_p(f))) {
      return f;
    } else if (al_truthy(xar_impl_form_p(f)) && al_truthy(xar_impl_param_p(f))) {
      return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(al_head(al_tail(al_tail(f))), xar_map_list(
        al_tail(al_tail(al_tail(f))),
        [=](auto d) -> AlVal {
          return xar_compact_top_form_ctx_b(d, top_bound, stbl, mod_ctx);
        }
      ))));
    } else if (al_truthy(xar_impl_form_p(f))) {
      return al_cons(al_head(f), al_cons(al_head(al_tail(f)), xar_map_list(
        al_tail(al_tail(f)),
        [=](auto d) -> AlVal {
          return xar_compact_top_form_ctx_b(d, top_bound, stbl, mod_ctx);
        }
      )));
    } else if (al_equal(hn, "defmacro") && (flen >= int64_t{4}) && al_is_sym(al_head(al_tail(f)))) {
      const auto params = al_head(al_tail(al_tail(f)));
      const auto body = al_tail(al_tail(al_tail(f)));
      const auto bound = xar_compact_bind_params(params, top_bound);
      return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(params, xar_compact_expr_list_ctx(body, bound, stbl, mod_ctx, nullptr))));
    } else if (al_truthy(xar_str_eq2(hn, "defstruct", "struct")) &&
      (flen >= int64_t{2}) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      return al_cons(al_sym("struct"), al_tail(f));
    } else if (al_equal(hn, "data") &&
      (flen >= int64_t{2}) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      return f;
    } else if (al_equal(hn, "type") &&
      (flen >= int64_t{3}) &&
      (al_is_sym(al_head(al_tail(f))) ||
        (al_is_pair(al_head(al_tail(f))) && al_is_sym(al_head(al_head(al_tail(f))))))) {
      return f;
    } else if (al_truthy(xar_t21a_newtype_form_p(f))) {
      return f;
    } else if (al_truthy(xar_str_eq2(hn, "export", "import"))) {
      return f;
    } else if (al_equal(hn, "module") && (flen >= int64_t{2}) && al_is_sym(al_head(al_tail(f)))) {
      const auto mpfx = al_string_downcase(al_str(al_head(al_tail(f))));
      return al_cons(al_sym("module"), al_cons(al_head(al_tail(f)), xar_compact_forms_ctx_loop(
        al_tail(al_tail(f)),
        top_bound,
        stbl,
        xar_mod_ctx_empty(mpfx),
        nullptr
      )));
    } else {
      return xar_compact_expr_ctx(f, top_bound, stbl, mod_ctx);
    }
  }
}

/// Canonicalize a top-level declaration without pre-seeded top-level shadow bindings.
[[nodiscard]] AlVal xar_compact_top_form_ctx(auto f, auto stbl, auto mod_ctx) {
  return xar_compact_top_form_ctx_b(f, AlMap{}, stbl, mod_ctx);
}

/// Inner loop for `xar-compact-forms-ctx` carrying top-level shadow bindings across forms.
[[nodiscard]] AlVal xar_compact_forms_ctx_loop(auto forms, auto top_bound, auto stbl, auto mod_ctx, auto acc) {
  if (al_is_null(forms)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    const auto mctx2 = al_if((al_is_pair(f) && al_is_sym(al_head(f)) && al_equal(al_str(al_head(f)), "import")), [&]() { return xar_mod_ctx_apply_import(mod_ctx, f, stbl); }, [&]() { return mod_ctx; });
    return xar_compact_forms_ctx_loop(
      al_tail(forms),
      top_bound,
      stbl,
      mctx2,
      al_cons(xar_compact_top_form_ctx_b(f, top_bound, stbl, mod_ctx), acc)
    );
  }
}

/// Canonicalize a sequence of top-level forms while propagating `(import ...)` context and
/// top-level user definitions (`def`/`defmacro`/`data`/`struct`) for shadow-safe renaming.
[[nodiscard]] AlVal xar_compact_forms_ctx(auto forms, auto stbl, auto mod_ctx, auto acc) {
  return xar_compact_forms_ctx_loop(forms, xar_cs_collect_topfns(forms), stbl, mod_ctx, acc);
}

/// Tail-recursive flat formatter (handles strings with escapes, 'quote, #(vec), dotted pairs)
/// Split a cons chain into its reversed proper elements and dotted tail, stopping before
/// `__xa_vec_lit` tails.
[[nodiscard]] AlVal xar_fmt_collect_list(auto cur, auto acc) {
  if (al_is_pair(cur) &&
    (!(al_is_sym(al_head(cur)) && al_eq(al_head(cur), al_sym("__xa_vec_lit"))))) {
    return xar_fmt_collect_list(al_tail(cur), al_cons(al_head(cur), acc));
  } else {
    return al_cons(acc, cur);
  }
}

/// Push reversed list elements separated by spaces onto the flat formatter's explicit work stack.
[[nodiscard]] AlVal xar_fmt_push_rev_elems(auto relems, auto stk) {
  if (al_is_null(relems)) {
    return stk;
  } else {
    const auto nxt = al_tail(relems);
    const auto s1 = al_cons(al_cons(int64_t{1}, al_head(relems)), stk);
    const auto s2 = al_if(al_is_null(nxt), [&]() { return s1; }, [&]() { return al_cons(al_cons(int64_t{0}, " "), s1); });
    return xar_fmt_push_rev_elems(nxt, s2);
  }
}

/// Tail-recursive stack machine serializing an S-expression onto a single line with escaped strings,
/// `'quote`, `#(vec)`, and dotted pairs.
[[nodiscard]] AlVal xar_fmt_compact_flat_loop(auto stk, auto out) {
  if (al_is_null(stk)) {
    return al_bytes_concat(al_reverse(out));
  } else {
    const auto top = al_head(stk);
    const auto rem = al_tail(stk);
    const auto tag = al_head(top);
    const auto item = al_tail(top);
    if (tag == int64_t{0}) {
      return xar_fmt_compact_flat_loop(rem, al_cons(item, out));
    } else if (al_is_null(item)) {
      return xar_fmt_compact_flat_loop(rem, al_cons("nil", out));
    } else if (al_eq(item, true)) {
      return xar_fmt_compact_flat_loop(rem, al_cons("t", out));
    } else if (al_is_sym(item)) {
      return xar_fmt_compact_flat_loop(rem, al_cons(al_format_sexp(item), out));
    } else if (al_is_int(item)) {
      return xar_fmt_compact_flat_loop(rem, al_cons(al_str(item), out));
    } else if (al_is_f64(item)) {
      return xar_fmt_compact_flat_loop(rem, al_cons(al_str(item), out));
    } else if (al_is_str(item)) {
      return xar_fmt_compact_flat_loop(rem, al_cons(al_format_sexp(item), out));
    } else if (al_is_vec(item)) {
      const auto relems = al_reverse(xar_vec_to_list(item));
      const auto s1 = al_cons(al_cons(int64_t{0}, ")"), rem);
      const auto s2 = xar_fmt_push_rev_elems(relems, s1);
      return xar_fmt_compact_flat_loop(s2, al_cons("#(", out));
    } else if (al_is_pair(item)) {
      if (al_is_sym(al_head(item)) &&
        al_eq(al_head(item), al_sym("quote")) &&
        al_is_pair(al_tail(item)) &&
        al_is_null(al_tail(al_tail(item)))) {
        return xar_fmt_compact_flat_loop(
          al_cons(al_cons(int64_t{1}, al_head(al_tail(item))), rem),
          al_cons("'", out)
        );
      } else if (al_is_sym(al_head(item)) &&
        al_eq(al_head(item), al_sym("__xa_vec_lit")) &&
        al_truthy(xar_proper_list_p(al_tail(item)))) {
        const auto relems = al_reverse(al_tail(item));
        const auto s1 = al_cons(al_cons(int64_t{0}, ")"), rem);
        const auto s2 = xar_fmt_push_rev_elems(relems, s1);
        return xar_fmt_compact_flat_loop(s2, al_cons("#(", out));
      } else if (al_is_sym(al_head(item)) &&
        (al_eq(al_head(item), al_sym("fn")) || al_eq(al_head(item), al_sym("function"))) &&
        al_is_pair(al_tail(item)) &&
        al_is_null(al_head(al_tail(item))) &&
        al_is_pair(al_tail(al_tail(item))) &&
        al_is_null(al_tail(al_tail(al_tail(item))))) {
        return xar_fmt_compact_flat_loop(
          al_cons(al_cons(int64_t{0}, al_cat("(", al_str(al_head(item)), " () ")), al_cons(al_cons(int64_t{1}, al_head(al_tail(al_tail(item)))), al_cons(al_cons(int64_t{0}, ")"), rem))),
          out
        );
      } else if (al_is_sym(al_head(item)) &&
        (al_eq(al_head(item), al_sym("fn")) || al_eq(al_head(item), al_sym("function"))) &&
        (xar_proper_list_len(item) == int64_t{4}) &&
        al_truthy(xar_eff_spec_valid_p(al_nth(int64_t{3}, item))) &&
        (al_is_null(al_head(al_tail(item))) || al_is_null(al_nth(int64_t{3}, item)))) {
        const auto pitem = al_head(al_tail(item));
        const auto ritem = al_nth(int64_t{2}, item);
        const auto eitem = al_nth(int64_t{3}, item);
        const auto s_end = al_if(al_is_null(eitem), [&]() { return al_cons(al_cons(int64_t{0}, " ())"), rem); }, [&]() { return al_cons(al_cons(int64_t{0}, " "), al_cons(al_cons(int64_t{1}, eitem), al_cons(al_cons(int64_t{0}, ")"), rem))); });
        const auto s_ret = al_cons(al_cons(int64_t{0}, " "), al_cons(al_cons(int64_t{1}, ritem), s_end));
        const auto s_par = al_if(al_is_null(pitem), [&]() { return al_cons(al_cons(int64_t{0}, al_cat("(", al_str(al_head(item)), " ()")), s_ret); }, [&]() { return al_cons(al_cons(int64_t{0}, al_cat("(", al_str(al_head(item)), " ")), al_cons(al_cons(int64_t{1}, pitem), s_ret)); });
        return xar_fmt_compact_flat_loop(s_par, out);
      } else {
        const auto col = xar_fmt_collect_list(item, nullptr);
        const auto relems = al_head(col);
        const auto tail = al_tail(col);
        const auto s1 = al_cons(al_cons(int64_t{0}, ")"), rem);
        const auto s2 = al_if(al_is_null(tail), [&]() { return s1; }, [&]() { return al_cons(al_cons(int64_t{0}, " . "), al_cons(al_cons(int64_t{1}, tail), s1)); });
        const auto s3 = xar_fmt_push_rev_elems(relems, s2);
        return xar_fmt_compact_flat_loop(s3, al_cons("(", out));
      }
    } else {
      return xar_fmt_compact_flat_loop(rem, al_cons(al_format_sexp(item), out));
    }
  }
}

/// Format an S-expression as a single flat canonical line.
[[nodiscard]] AlVal xar_fmt_compact_flat(auto val) {
  return xar_fmt_compact_flat_loop(al_list(al_cons(int64_t{1}, val)), nullptr);
}

/// Prevent single-line collapsing when an empty parameter/binding list (`nil`) must print as `()` via
/// multi-line formatting.
[[nodiscard]] AlVal xar_fmt_compact_has_empty_bindlist_p(auto node) {
  if (al_is_pair(node) && al_is_sym(al_head(node))) {
    const auto hn = al_str(al_head(node));
    if (al_equal(hn, "def") ||
      al_equal(hn, "def-") ||
      al_equal(hn, "defun") ||
      al_equal(hn, "defun-local")) {
      return (al_is_pair(al_tail(node)) &&
        al_is_pair(al_tail(al_tail(node))) &&
        al_is_null(al_head(al_tail(al_tail(node)))));
    } else if (al_equal(hn, "lambda") ||
      al_equal(hn, "let") ||
      al_equal(hn, "par-let") ||
      al_equal(hn, "let*") ||
      al_equal(hn, "bind") ||
      al_equal(hn, "mv-let")) {
      return (al_is_pair(al_tail(node)) && al_is_null(al_head(al_tail(node))));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Format a parameter or binder list, printing empty `nil` as `()` instead of `nil`.
[[nodiscard]] AlVal xar_fmt_compact_params(auto ps) {
  if (al_is_null(ps)) {
    return "()";
  } else {
    return xar_fmt_compact_flat(ps);
  }
}

/// Format a sequence of indented child forms separated by a precomputed newline-and-padding string.
[[nodiscard]] AlVal xar_fmt_compact_items(auto items, auto col, auto sep, auto acc) {
  if (al_is_null(items)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto s = xar_fmt_compact_node(al_head(items), col);
    return xar_fmt_compact_items(al_tail(items), col, sep, al_cons(s, al_cons(sep, acc)));
  }
}

/// Pretty-print a `let`/`let*` binding pair on one line if it fits within column limits, or break
/// before its RHS.
[[nodiscard]] AlVal xar_fmt_compact_binding(auto b, auto bcol) {
  const auto bflat = xar_fmt_compact_flat(b);
  if ((al_len(bflat) <= int64_t{72}) && (al_fx_add(bcol, al_len(bflat)) <= int64_t{96})) {
    return bflat;
  } else if (al_is_pair(b) && al_truthy(xar_proper_list_p(b)) && (xar_proper_list_len(b) == int64_t{2})) {
    const auto lhs_s = xar_fmt_compact_flat(al_head(b));
    const auto rhs = al_head(al_tail(b));
    const auto rhs_col = al_fx_add(bcol, al_fx_add(al_len(lhs_s), int64_t{2}));
    if (rhs_col <= int64_t{60}) {
      return al_cat("(", lhs_s, " ", xar_fmt_compact_node(rhs, rhs_col), ")");
    } else {
      return al_cat("(", lhs_s, "\n", xar_spaces_loop(al_fx_add(bcol, int64_t{2}), nullptr), xar_fmt_compact_node(rhs, al_fx_add(bcol, int64_t{2})), ")");
    }
  } else {
    return bflat;
  }
}

/// Pretty-print a `let`/`let*` binding list with each binding aligned at the opening binding column.
[[nodiscard]] AlVal xar_fmt_compact_bindings(auto bnds, auto bcol, auto first, auto acc) {
  if (al_is_null(bnds)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto bs = xar_fmt_compact_binding(al_head(bnds), bcol);
    const auto pfx = al_if(al_truthy(first), [&]() { return ""; }, [&]() { return al_cat("\n", xar_spaces_loop(bcol, nullptr)); });
    return xar_fmt_compact_bindings(al_tail(bnds), bcol, nullptr, al_cons(bs, al_cons(pfx, acc)));
  }
}

/// Pretty-print a `cond`/`case`/`match` clause flat when short, or with indented body lines when long.
[[nodiscard]] AlVal xar_fmt_compact_clause(auto cl, auto col) {
  const auto cflat = xar_fmt_compact_flat(cl);
  if ((al_len(cflat) <= int64_t{72}) && (al_fx_add(col, al_len(cflat)) <= int64_t{96})) {
    return cflat;
  } else if (al_is_pair(cl) && al_truthy(xar_proper_list_p(cl))) {
    const auto head_s = xar_fmt_compact_node(al_head(cl), al_fx_add(col, int64_t{1}));
    const auto sep = al_cat("\n", xar_spaces_loop(al_fx_add(col, int64_t{2}), nullptr));
    const auto body_s = xar_fmt_compact_items(al_tail(cl), al_fx_add(col, int64_t{2}), sep, nullptr);
    return al_cat("(", head_s, body_s, ")");
  } else {
    return cflat;
  }
}

/// Pretty-print a sequence of `cond`/`case`/`match` clauses separated by a newline and indentation.
[[nodiscard]] AlVal xar_fmt_compact_clauses(auto clauses, auto col, auto sep, auto acc) {
  if (al_is_null(clauses)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto cs = xar_fmt_compact_clause(al_head(clauses), col);
    return xar_fmt_compact_clauses(al_tail(clauses), col, sep, al_cons(cs, al_cons(sep, acc)));
  }
}

/// Pretty-print `def`/`def-`/`defun`/`lambda` keeping name, params, optional `-> RetType`, and
/// capability/effect spec on the header line.
[[nodiscard]] AlVal xar_fmt_compact_defun(auto hn, auto node, auto col) {
  const auto is_lam = al_equal(hn, "lambda");
  const auto evset = [&]() -> AlVal {
    if ((!al_truthy(is_lam)) && al_truthy(xar_fn_hdr_p(al_head(al_tail(node))))) {
      const auto [_fs, _fr, tps0] = xar_split_fn_hdr(al_head(al_tail(node)));
      const auto [_vt, evs] = xar_partition_tparams(tps0);
      if (al_is_null(evs)) {
        return nullptr;
      } else {
        return xar_tparam_strs_to_set(evs, AlMap{});
      }
    } else {
      return nullptr;
    }
  }();
  const auto params = al_if(al_truthy(is_lam), [&]() { return al_head(al_tail(node)); }, [&]() { return al_head(al_tail(al_tail(node))); });
  const auto pstr = xar_fmt_compact_params(params);
  const auto hdr0 = al_if(al_truthy(is_lam), [&]() { return al_cat("(lambda ", pstr); }, [&]() { return al_cat("(", hn, " ", xar_fmt_compact_flat(al_head(al_tail(node))), " ", pstr); });
  const auto rest = al_if(al_truthy(is_lam), [&]() { return al_tail(al_tail(node)); }, [&]() { return al_tail(al_tail(al_tail(node))); });
  const auto has_ret = (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_eq(al_head(rest), al_sym("->")) &&
    al_is_pair(al_tail(rest)) &&
    al_is_pair(al_tail(al_tail(rest))));
  const auto hdr1 = al_if(al_truthy(has_ret), [&]() { return al_cat(hdr0, " -> ", xar_fmt_compact_flat(al_head(al_tail(rest)))); }, [&]() { return hdr0; });
  const auto rest1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
  const auto has_cap = al_and(
    al_is_pair(rest1),
    [&]() -> AlVal {
      return al_and(
        al_or(
          xar_cap_spec_valid_ev_p(al_head(rest1), evset),
          [&]() -> AlVal {
            return xar_t18b_eff_arg_p(al_head(rest1));
          }
        ),
        [&]() -> AlVal {
          return al_is_pair(al_tail(rest1));
        }
      );
    }
  );
  const auto hdr = al_if(al_truthy(has_cap), [&]() { return al_cat(hdr1, " ", xar_fmt_compact_flat(al_head(rest1))); }, [&]() { return hdr1; });
  const auto body = al_if(al_truthy(has_cap), [&]() { return al_tail(rest1); }, [&]() { return rest1; });
  const auto bcol = al_fx_add(col, int64_t{2});
  const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
  return al_cat(hdr, xar_fmt_compact_items(body, bcol, sep, nullptr), ")");
}

/// Pretty-print `let`/`par-let`/`let*` with column-aligned bindings and 2-space indented body forms.
[[nodiscard]] AlVal xar_fmt_compact_let(auto hn, auto node, auto col) {
  const auto bnds = al_head(al_tail(node));
  const auto body = al_tail(al_tail(node));
  const auto bcol = al_fx_add(col, [&]() -> AlVal {
    if (al_equal(hn, "let")) {
      return int64_t{6};
    } else if (al_equal(hn, "let*")) {
      return int64_t{7};
    } else {
      return int64_t{10};
    }
  }());
  const auto bnds_s = al_if(al_is_null(bnds), [&]() { return "()"; }, [&]() { return al_cat("(", xar_fmt_compact_bindings(bnds, bcol, true, nullptr), ")"); });
  const auto body_col = al_fx_add(col, int64_t{2});
  const auto sep = al_cat("\n", xar_spaces_loop(body_col, nullptr));
  return al_cat("(", hn, " ", bnds_s, xar_fmt_compact_items(body, body_col, sep, nullptr), ")");
}

/// Pretty-print `bind`/`mv-let`, keeping short producer expressions on the header line and wrapping
/// long ones.
[[nodiscard]] AlVal xar_fmt_compact_bind(auto hn, auto node, auto col) {
  const auto vars_s = xar_fmt_compact_params(al_head(al_tail(node)));
  const auto prod = al_head(al_tail(al_tail(node)));
  const auto body = al_tail(al_tail(al_tail(node)));
  const auto pflat = xar_fmt_compact_flat(prod);
  const auto bcol = al_fx_add(col, int64_t{2});
  const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
  const auto pfx_len = al_fx_add(al_len(hn), al_fx_add(al_len(vars_s), int64_t{3}));
  const auto prod_s = [&]() -> AlVal {
    if ((al_len(pflat) <= int64_t{64}) &&
      (al_fx_add(col, al_fx_add(pfx_len, al_len(pflat))) <= int64_t{96})) {
      return al_cat(" ", pflat);
    } else {
      return al_cat(sep, xar_fmt_compact_node(prod, bcol));
    }
  }();
  return al_cat("(", hn, " ", vars_s, prod_s, xar_fmt_compact_items(body, bcol, sep, nullptr), ")");
}

/// Pretty-print `(if test then else)` with the test on the header line and branches indented by 2
/// spaces.
[[nodiscard]] AlVal xar_fmt_compact_if(auto node, auto col) {
  const auto tst = al_head(al_tail(node));
  const auto thn = al_head(al_tail(al_tail(node)));
  const auto els_rest = al_tail(al_tail(al_tail(node)));
  const auto tflat = xar_fmt_compact_flat(tst);
  const auto tst_s = al_if((al_fx_add(col, al_fx_add(int64_t{4}, al_len(tflat))) <= int64_t{88}), [&]() { return tflat; }, [&]() { return xar_fmt_compact_node(tst, al_fx_add(col, int64_t{4})); });
  const auto bcol = al_fx_add(col, int64_t{2});
  const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
  const auto thn_s = al_cat(sep, xar_fmt_compact_node(thn, bcol));
  const auto els_s = al_if(al_is_null(els_rest), [&]() { return ""; }, [&]() { return al_cat(sep, xar_fmt_compact_node(al_head(els_rest), bcol)); });
  return al_cat("(if ", tst_s, thn_s, els_s, ")");
}

/// Break a `trait` or `impl` across lines while keeping its header flat on the first line: the trait
/// header with any `:super` operand, or the impl header with a parameterized impl's constraint list.
[[nodiscard]] std::string xar_fmt_compact_trait_impl(auto node, auto col) {
  const auto is_trait = al_equal(al_str(al_head(node)), "trait");
  const auto nhead = [&]() -> AlVal {
    if (al_truthy(is_trait) &&
      al_is_pair(al_tail(al_tail(node))) &&
      al_is_sym(al_head(al_tail(al_tail(node)))) &&
      al_equal(al_string_downcase(al_str(al_head(al_tail(al_tail(node))))), ":super") &&
      al_is_pair(al_tail(al_tail(al_tail(node))))) {
      return int64_t{4};
    } else if ((!al_truthy(is_trait)) && al_truthy(xar_impl_param_p(node))) {
      return int64_t{3};
    } else {
      return int64_t{2};
    }
  }();
  const auto bcol = al_fx_add(col, int64_t{2});
  const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
  return al_cat("(", al_string_join(xar_map_list(
    xar_take_n(node, nhead, nullptr),
    [=](auto x) -> AlVal {
      return xar_fmt_compact_flat(x);
    }
  ), " "), xar_fmt_compact_items(xar_drop_n(node, nhead), bcol, sep, nullptr), ")");
}

/// List remaining after dropping the first `n` elements.
// local
[[nodiscard]] AlVal xar_drop_n(auto xs, int64_t n) {
  if ((n <= int64_t{0}) || (!al_is_pair(xs))) {
    return xs;
  } else {
    return xar_drop_n(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// First `n` elements of a list, in order.
// local
[[nodiscard]] AlVal xar_take_n(auto xs, int64_t n, auto acc) {
  if ((n <= int64_t{0}) || (!al_is_pair(xs))) {
    return al_reverse(acc);
  } else {
    return xar_take_n(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Pretty-print any compact S-expression node, keeping forms under 72 chars (and column 96) flat and
/// breaking special forms idiomatically.
[[nodiscard]] AlVal xar_fmt_compact_node(auto node, auto col) {
  if ((!al_is_pair(node)) || (!al_truthy(xar_proper_list_p(node)))) {
    return xar_fmt_compact_flat(node);
  } else {
    const auto hd = al_head(node);
    if (al_is_sym(hd) &&
      ((al_eq(hd, al_sym("quote")) &&
          al_is_pair(al_tail(node)) &&
          al_is_null(al_tail(al_tail(node)))) ||
        al_eq(hd, al_sym("__xa_vec_lit")))) {
      return xar_fmt_compact_flat(node);
    } else {
      const auto flat = xar_fmt_compact_flat(node);
      const auto flen = al_len(flat);
      const auto short_ok = ((flen <= int64_t{72}) &&
        (al_fx_add(col, flen) <= int64_t{96}) &&
        (!al_truthy(xar_fmt_compact_has_empty_bindlist_p(node))));
      if (al_truthy(short_ok)) {
        return flat;
      } else if (al_is_sym(hd)) {
        const auto hn = al_str(hd);
        const auto len = xar_proper_list_len(node);
        if ((al_equal(hn, "def") ||
            al_equal(hn, "def-") ||
            al_equal(hn, "defun") ||
            al_equal(hn, "defun-local")) &&
          (len >= int64_t{3})) {
          return xar_fmt_compact_defun(hn, node, col);
        } else if (al_equal(hn, "lambda") && (len >= int64_t{2})) {
          return xar_fmt_compact_defun(hn, node, col);
        } else if ((al_equal(hn, "struct") ||
            al_equal(hn, "defstruct") ||
            al_equal(hn, "data") ||
            al_equal(hn, "type")) &&
          (len >= int64_t{2})) {
          const auto bcol = al_fx_add(col, int64_t{2});
          const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
          return al_cat("(", hn, " ", xar_fmt_compact_flat(al_head(al_tail(node))), xar_fmt_compact_items(al_tail(al_tail(node)), bcol, sep, nullptr), ")");
        } else if ((al_equal(hn, "trait") && al_truthy(xar_trait_form_p(node))) ||
          (al_equal(hn, "impl") && al_truthy(xar_impl_form_p(node)))) {
          return xar_fmt_compact_trait_impl(node, col);
        } else if (al_truthy(xar_t15_record_p(node))) {
          const auto bcol = al_fx_add(col, int64_t{2});
          const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
          return al_cat("(", hn, xar_t15_compact_record_items(al_tail(node), bcol, sep, nullptr), ")");
        } else if (al_truthy(xar_str_eq2(hn, "fn", "function")) &&
          (((len == int64_t{3}) && al_is_null(al_head(al_tail(node)))) ||
            ((len == int64_t{4}) &&
              al_truthy(xar_eff_spec_valid_p(al_nth(int64_t{3}, node))) &&
              (al_is_null(al_head(al_tail(node))) || al_is_null(al_nth(int64_t{3}, node)))))) {
          const auto bcol = al_fx_add(col, int64_t{2});
          const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
          const auto p_s = al_if(al_is_null(al_head(al_tail(node))), [&]() { return " ()"; }, [&]() { return al_cat(sep, xar_fmt_compact_node(al_head(al_tail(node)), bcol)); });
          const auto r_s = xar_fmt_compact_node(al_nth(int64_t{2}, node), bcol);
          const auto e_s = al_if((len == int64_t{4}), [&]() { return al_cat(sep, al_if(al_is_null(al_nth(int64_t{3}, node)), [&]() { return "()"; }, [&]() { return xar_fmt_compact_node(al_nth(int64_t{3}, node), bcol); })); }, [&]() { return ""; });
          return al_cat("(", hn, p_s, sep, r_s, e_s, ")");
        } else if ((al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) &&
          (len >= int64_t{2}) &&
          al_truthy(xar_proper_list_p(al_head(al_tail(node))))) {
          return xar_fmt_compact_let(hn, node, col);
        } else if (al_truthy(xar_str_eq2(hn, "bind", "mv-let")) && (len >= int64_t{3})) {
          return xar_fmt_compact_bind(hn, node, col);
        } else if (al_equal(hn, "if") && ((len == int64_t{3}) || (len == int64_t{4}))) {
          return xar_fmt_compact_if(node, col);
        } else if (al_equal(hn, "cond")) {
          const auto bcol = al_fx_add(col, int64_t{2});
          const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
          return al_cat("(cond", xar_fmt_compact_clauses(al_tail(node), bcol, sep, nullptr), ")");
        } else if (al_truthy(xar_str_eq2(hn, "case", "match")) && (len >= int64_t{2})) {
          const auto scrut = al_head(al_tail(node));
          const auto sflat = xar_fmt_compact_flat(scrut);
          const auto scol = al_fx_add(col, al_fx_add(al_len(hn), int64_t{2}));
          const auto scrut_s = al_if((al_fx_add(scol, al_len(sflat)) <= int64_t{88}), [&]() { return sflat; }, [&]() { return xar_fmt_compact_node(scrut, scol); });
          const auto bcol = al_fx_add(col, int64_t{2});
          const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
          return al_cat("(", hn, " ", scrut_s, xar_fmt_compact_clauses(al_tail(al_tail(node)), bcol, sep, nullptr), ")");
        } else if (al_equal(hn, "progn")) {
          const auto bcol = al_fx_add(col, int64_t{2});
          const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
          return al_cat("(progn", xar_fmt_compact_items(al_tail(node), bcol, sep, nullptr), ")");
        } else if (al_equal(hn, "with-arena")) {
          const auto bcol = al_fx_add(col, int64_t{2});
          const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
          return al_cat("(with-arena", xar_fmt_compact_items(al_tail(node), bcol, sep, nullptr), ")");
        } else if (al_equal(hn, "recv-match") && (len >= int64_t{1})) {
          const auto bcol = al_fx_add(col, int64_t{2});
          const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
          return al_cat("(recv-match", xar_fmt_compact_clauses(al_tail(node), bcol, sep, nullptr), ")");
        } else if (al_equal(hn, "module") && (len >= int64_t{2})) {
          const auto bcol = al_fx_add(col, int64_t{2});
          const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
          return al_cat("(module ", xar_fmt_compact_flat(al_head(al_tail(node))), xar_fmt_compact_items(al_tail(al_tail(node)), bcol, sep, nullptr), ")");
        } else {
          const auto args = al_tail(node);
          const auto bcol = al_fx_add(col, int64_t{2});
          const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
          if (al_is_null(args)) {
            return al_cat("(", hn, ")");
          } else {
            const auto a0flat = xar_fmt_compact_flat(al_head(args));
            if (al_is_pair(al_tail(args)) &&
              (al_len(a0flat) <= int64_t{44}) &&
              (al_fx_add(col, al_fx_add(al_len(hn), al_fx_add(int64_t{2}, al_len(a0flat)))) <= int64_t{76})) {
              return al_cat("(", hn, " ", a0flat, xar_fmt_compact_items(al_tail(args), bcol, sep, nullptr), ")");
            } else {
              return al_cat("(", hn, xar_fmt_compact_items(args, bcol, sep, nullptr), ")");
            }
          }
        }
      } else {
        const auto hd_s = xar_fmt_compact_node(hd, al_fx_add(col, int64_t{1}));
        const auto bcol = al_fx_add(col, int64_t{2});
        const auto sep = al_cat("\n", xar_spaces_loop(bcol, nullptr));
        return al_cat("(", hd_s, xar_fmt_compact_items(al_tail(node), bcol, sep, nullptr), ")");
      }
    }
  }
}

/// Pretty-print all compacted top-level forms separated by blank lines with optional `; Alien:` source
/// annotations.
[[nodiscard]] AlVal xar_fmt_compact_top_loop(auto raw_forms, auto cmp_forms, auto annotate, auto acc) {
  if (al_is_null(cmp_forms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    const auto rf = al_head(raw_forms);
    const auto cf = al_head(cmp_forms);
    const auto ann = al_if(al_truthy(annotate), [&]() { return xar_annotate_line(rf, "compact"); }, [&]() { return ""; });
    const auto code = xar_fmt_compact_node(cf, int64_t{0});
    const auto tail = (al_is_null(al_tail(cmp_forms)) ? "\n" : "\n\n");
    return xar_fmt_compact_top_loop(
      al_tail(raw_forms),
      al_tail(cmp_forms),
      annotate,
      al_cons(tail, al_cons(code, al_cons(ann, acc)))
    );
  }
}

/// Run AST-based compact canonicalization and pretty-printing (used when comments/layout do not need
/// to be preserved).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_render_compact(auto forms, [[maybe_unused]] auto _path, auto opts) {
  const auto stats = xar_prescan(forms);
  const auto df = al_at_c<0>(stats);
  const auto st = al_at_c<1>(stats);
  const auto ef = al_at_c<2>(stats);
  const auto annotate = al_if(al_is_null(opts), [&]() { return nullptr; }, [&]() { return al_get(opts, "annotate"); });
  const auto cforms = xar_compact_forms_ctx(forms, al_at_c<7>(stats), AlMap{}, nullptr);
  const auto out = xar_fmt_compact_top_loop(forms, cforms, annotate, nullptr);
  const auto lines = xar_count_lines(out);
  return std::make_tuple(out, df, st, ef, lines);
}

/// Source-preserving, comment-preserving, indentation-preserving lexical-scope-aware rewriter
/// Map exact 1:1 long builtin names to their short Alien aliases as strings for in-place source
/// rewriting.
[[nodiscard]] AlVal xar_cs_rename_builtin(auto hn) {
  if (al_equal(hn, "string-append")) {
    return "cat";
  } else if (al_equal(hn, "substring")) {
    return "sub";
  } else if (al_equal(hn, "map-get")) {
    return "get";
  } else if (al_equal(hn, "map-get-or")) {
    return "get-or";
  } else if (al_equal(hn, "map-has")) {
    return "has";
  } else if (al_equal(hn, "map-del")) {
    return "del";
  } else {
    return nullptr;
  }
}

/// Collect top-level and inline-module user function names so the source rewriter never renames
/// shadowed builtins.
/// Record generated struct accessor (`S-field`) and updater (`S-with-field`) names in the top-level shadow map.
[[nodiscard]] AlVal xar_cs_add_struct_fields(auto sn, auto fnames, auto acc) {
  if (al_is_null(fnames)) {
    return acc;
  } else {
    const auto fn = al_string_downcase(al_str(al_head(fnames)));
    return xar_cs_add_struct_fields(
      sn,
      al_tail(fnames),
      al_put(al_put(acc, al_cat(sn, "-", fn), true), al_cat(sn, "-with-", fn), true)
    );
  }
}

/// Record generated data variant field accessor (`V-field`) names in the top-level shadow map.
[[nodiscard]] AlVal xar_cs_add_data_fields(auto vn, auto fnames, auto acc) {
  if (al_is_null(fnames)) {
    return acc;
  } else {
    const auto fn = al_string_downcase(al_str(al_head(fnames)));
    return xar_cs_add_data_fields(vn, al_tail(fnames), al_put(acc, al_cat(vn, "-", fn), true));
  }
}

/// Record generated data constructor, predicate (`V-p`), and field accessor names in the top-level shadow map.
[[nodiscard]] AlVal xar_cs_add_data_variants(auto vs, auto acc) {
  if (!al_is_pair(vs)) {
    return acc;
  } else {
    const auto v = al_head(vs);
    if (al_is_sym(v)) {
      const auto vn = al_string_downcase(al_str(v));
      return xar_cs_add_data_variants(
        al_tail(vs),
        al_put(al_put(acc, vn, true), al_cat(vn, "-p"), true)
      );
    } else if (al_is_pair(v) && al_is_sym(al_head(v))) {
      const auto vn = al_string_downcase(al_str(al_head(v)));
      [[maybe_unused]] const auto _x_th_1 = true;
      [[maybe_unused]] const auto _x_th_2 = al_put(al_put(acc, vn, true), al_cat(vn, "-p"), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xar_cs_add_data_fields(vn, xar_field_names_loop(al_tail(v), nullptr), _x_th_2);
      return xar_cs_add_data_variants(al_tail(vs), _x_th_3);
    } else {
      return xar_cs_add_data_variants(al_tail(vs), acc);
    }
  }
}

/// Record a list of imported symbol names in the top-level shadow map.
[[nodiscard]] AlVal xar_cs_add_sym_list(auto syms, auto acc) {
  if (!al_is_pair(syms)) {
    return acc;
  } else {
    const auto s = al_head(syms);
    return xar_cs_add_sym_list(
      al_tail(syms),
      al_if(al_is_sym(s), [&]() { return al_put(acc, al_string_downcase(al_str(s)), true); }, [&]() { return acc; })
    );
  }
}

/// Record a trait's method names as user definitions, so the compact rewriter never canonicalizes a
/// trait method that happens to share a name with a builtin alias.
[[nodiscard]] AlVal xar_cs_add_trait_methods(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xar_cs_add_trait_methods(
      al_tail(ms),
      al_put(acc, al_string_downcase(al_str(al_head(al_head(ms)))), true)
    );
  }
}

/// Record an impl's member names as user definitions for the same reason.
[[nodiscard]] AlVal xar_cs_add_impl_members(auto ds, auto acc) {
  if (al_is_null(ds)) {
    return acc;
  } else {
    return xar_cs_add_impl_members(
      al_tail(ds),
      al_put(acc, al_string_downcase(xar_impl_member_name(al_head(ds))), true)
    );
  }
}

/// Collect all top-level and module-nested definition, macro, struct, data, and `:only`-imported names that shadow builtin aliases.
[[nodiscard]] AlVal xar_cs_collect_topfns_loop(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto rem = al_tail(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      if ((al_eq(al_head(f), al_sym("defun")) ||
          al_eq(al_head(f), al_sym("def")) ||
          al_eq(al_head(f), al_sym("defun-local")) ||
          al_eq(al_head(f), al_sym("def-"))) &&
        al_is_pair(al_tail(f)) &&
        al_truthy(xar_fn_hdr_p(al_head(al_tail(f))))) {
        const auto [_fsym, fraw, _tps] = xar_split_fn_hdr(al_head(al_tail(f)));
        return xar_cs_collect_topfns_loop(rem, al_put(acc, al_string_downcase(fraw), true));
      } else if (al_eq(al_head(f), al_sym("defmacro")) &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_head(al_tail(f)))) {
        return xar_cs_collect_topfns_loop(
          rem,
          al_put(acc, al_string_downcase(al_str(al_head(al_tail(f)))), true)
        );
      } else if ((al_eq(al_head(f), al_sym("struct")) || al_eq(al_head(f), al_sym("defstruct"))) &&
        al_is_pair(al_tail(f))) {
        const auto [_ssym, sraw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
        if (al_len(sraw) == int64_t{0}) {
          return xar_cs_collect_topfns_loop(rem, acc);
        } else {
          const auto sn = al_string_downcase(sraw);
          const auto a1 = al_put(al_put(al_put(acc, al_cat("make-", sn), true), al_cat(sn, "-p"), true), al_cat(sn, "?"), true);
          const auto fnames = xar_field_names_loop(xar_struct_fields(f, nullptr), nullptr);
          const auto a2 = xar_cs_add_struct_fields(sn, fnames, a1);
          return xar_cs_collect_topfns_loop(rem, a2);
        }
      } else if (al_truthy(xar_t21a_newtype_form_p(f))) {
        return xar_cs_collect_topfns_loop(rem, xar_t21a_compact_add_topfns(f, acc));
      } else if (al_eq(al_head(f), al_sym("data")) && al_is_pair(al_tail(f))) {
        const auto [_dsym, draw, _tps] = xar_split_type_hdr(al_head(al_tail(f)));
        if (al_len(draw) == int64_t{0}) {
          return xar_cs_collect_topfns_loop(rem, acc);
        } else {
          const auto dn = al_string_downcase(draw);
          [[maybe_unused]] const auto _x_th_1 = true;
          [[maybe_unused]] const auto _x_th_2 = al_put(acc, al_cat(dn, "-p"), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xar_cs_add_data_variants(al_tail(al_tail(f)), _x_th_2);
          return xar_cs_collect_topfns_loop(rem, _x_th_3);
        }
      } else if (al_eq(al_head(f), al_sym("import")) && al_is_pair(al_tail(f))) {
        const auto [has_al, _alias, has_on, onlys] = xar_parse_import_opts(al_tail(al_tail(f)), nullptr, nullptr, nullptr, nullptr);
        const auto a1 = al_if(((!al_truthy(has_al)) && al_truthy(has_on) && al_is_pair(onlys)), [&]() { return xar_cs_add_sym_list(onlys, acc); }, [&]() { return acc; });
        return xar_cs_collect_topfns_loop(rem, a1);
      } else if (al_eq(al_head(f), al_sym("module")) &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f)))) {
        return xar_cs_collect_topfns_loop(rem, xar_cs_collect_topfns_loop(al_tail(al_tail(f)), acc));
      } else if (al_truthy(xar_trait_form_p(f))) {
        return xar_cs_collect_topfns_loop(rem, xar_cs_add_trait_methods(xar_trait_methods(f), acc));
      } else if (al_truthy(xar_impl_form_p(f))) {
        return xar_cs_collect_topfns_loop(
          rem,
          xar_cs_collect_topfns_loop(
            xar_impl_members(f),
            xar_cs_add_impl_members(xar_impl_members(f), acc)
          )
        );
      } else {
        return xar_cs_collect_topfns_loop(rem, acc);
      }
    } else {
      return xar_cs_collect_topfns_loop(rem, acc);
    }
  }
}

/// Build the set of user-defined top-level function names for shadowing checks in the
/// source-preserving compact rewriter.
[[nodiscard]] AlVal xar_cs_collect_topfns(auto forms) {
  return xar_cs_collect_topfns_loop(forms, AlMap{});
}

/// Advance past a backslash-escaped string literal during raw-source compact rewriting.
[[nodiscard]] AlVal xar_cs_skip_str_esc(auto s, auto idx, auto n) {
  if (idx >= n) {
    return n;
  } else {
    const auto cc = al_at(s, idx);
    if (cc == int64_t{34}) {
      return al_fx_add(idx, int64_t{1});
    } else if ((cc == int64_t{92}) && (al_fx_add(idx, int64_t{1}) < n)) {
      return xar_cs_skip_str_esc(s, al_fx_add(idx, int64_t{2}), n);
    } else {
      return xar_cs_skip_str_esc(s, al_fx_add(idx, int64_t{1}), n);
    }
  }
}

/// Skip over a string literal verbatim so comments and text inside strings are never rewritten.
[[nodiscard]] AlVal xar_cs_skip_str(auto s, auto start, auto n) {
  const auto q = al_bytes_find_byte(s, start, int64_t{34});
  if (q < int64_t{0}) {
    return n;
  } else {
    const auto bs = xar_find_bs_before(s, start, q);
    if (bs < int64_t{0}) {
      return al_fx_add(q, int64_t{1});
    } else {
      return xar_cs_skip_str_esc(s, bs, n);
    }
  }
}

/// Decode a |...| pipe-escaped symbol token using Alien's One Reader rules (\n, \t, \r, \x -> x)
[[nodiscard]] AlVal xar_cs_bar_name_loop(auto s, auto i, auto end, auto acc) {
  if (i >= end) {
    return al_bytes_concat(al_reverse(acc));
  } else if ((al_at(s, i) == int64_t{92}) && (al_fx_add(i, int64_t{1}) < end)) {
    const auto e = al_at(s, al_fx_add(i, int64_t{1}));
    return xar_cs_bar_name_loop(
      s,
      al_fx_add(i, int64_t{2}),
      end,
      al_cons([&]() -> AlVal {
        if (e == int64_t{110}) {
          return "\n";
        } else if (e == int64_t{116}) {
          return "\t";
        } else if (e == int64_t{114}) {
          return "\r";
        } else {
          return al_sub(s, al_fx_add(i, int64_t{1}), al_fx_add(i, int64_t{2}));
        }
      }(), acc)
    );
  } else {
    return xar_cs_bar_name_loop(
      s,
      al_fx_add(i, int64_t{1}),
      end,
      al_cons(al_sub(s, i, al_fx_add(i, int64_t{1})), acc)
    );
  }
}

[[nodiscard]] AlVal xar_cs_bar_tok_p(auto s, auto i, auto end) {
  return ((al_fx_sub(end, i) >= int64_t{2}) &&
    (al_at(s, i) == int64_t{124}) &&
    (al_at(s, al_fx_sub(end, int64_t{1})) == int64_t{124}));
}

[[nodiscard]] AlVal xar_cs_decode_sym(auto s, auto i, auto end) {
  if (al_truthy(xar_cs_bar_tok_p(s, i, end))) {
    return al_string_downcase(xar_cs_bar_name_loop(s, al_fx_add(i, int64_t{1}), al_fx_sub(end, int64_t{1}), nullptr));
  } else {
    return al_string_downcase(al_sub(s, i, end));
  }
}

/// Return the lowercased identifier name if a raw token can introduce a lexical binding (rejecting
/// numbers, `#`, `.`, `_`, `nil`, `t`).
[[nodiscard]] AlVal xar_cs_bindable_sym(auto s, auto i, auto end) {
  const auto len = al_fx_sub(end, i);
  if (len <= int64_t{0}) {
    return nullptr;
  } else if (al_truthy(xar_cs_bar_tok_p(s, i, end))) {
    const auto low = al_string_downcase(xar_cs_bar_name_loop(s, al_fx_add(i, int64_t{1}), al_fx_sub(end, int64_t{1}), nullptr));
    if (al_equal(low, "_")) {
      return nullptr;
    } else if (al_equal(low, "nil")) {
      return "|nil";
    } else {
      return low;
    }
  } else {
    const auto c0 = al_at(s, i);
    if ((c0 >= int64_t{48}) && (c0 <= int64_t{57})) {
      return nullptr;
    } else if (c0 == int64_t{35}) {
      return nullptr;
    } else if ((c0 == int64_t{45}) &&
      (len > int64_t{1}) &&
      al_truthy([&]() -> AlVal {
        const auto c1 = al_at(s, al_fx_add(i, int64_t{1}));
        return ((c1 >= int64_t{48}) && (c1 <= int64_t{57}));
      }())) {
      return nullptr;
    } else if ((len == int64_t{1}) && ((c0 == int64_t{46}) || (c0 == int64_t{95}))) {
      return nullptr;
    } else {
      const auto low = al_string_downcase(al_sub(s, i, end));
      if (al_truthy(xar_str_eq2(low, "nil", "t"))) {
        return nullptr;
      } else {
        return low;
      }
    }
  }
}

/// Apply pending reader prefixes ('q, 'qq, 'uq) in source order to parent (fq, qq) -> (values nfq nqq)
[[nodiscard]] std::tuple<AlVal, AlVal> xar_cs_apply_pending_loop(auto ops, auto fq, auto qq) {
  if (al_is_null(ops)) {
    return std::make_tuple(fq, qq);
  } else {
    const auto op = al_head(ops);
    if (fq > int64_t{0}) {
      return std::make_tuple(int64_t{1}, qq);
    } else if (al_eq(op, al_sym("q"))) {
      return std::make_tuple(int64_t{1}, qq);
    } else if (al_eq(op, al_sym("qq"))) {
      return xar_cs_apply_pending_loop(al_tail(ops), int64_t{0}, al_fx_add(qq, int64_t{1}));
    } else if (al_eq(op, al_sym("uq"))) {
      return xar_cs_apply_pending_loop(
        al_tail(ops),
        int64_t{0},
        al_if((qq > int64_t{0}), [&]() { return al_fx_sub(qq, int64_t{1}); }, [&]() { return int64_t{0}; })
      );
    } else {
      return xar_cs_apply_pending_loop(al_tail(ops), fq, qq);
    }
  }
}

[[nodiscard]] std::tuple<AlVal, AlVal> xar_cs_apply_pending(auto pending, auto fq, auto qq) {
  if (al_is_null(pending)) {
    return std::make_tuple(fq, qq);
  } else {
    return xar_cs_apply_pending_loop(al_reverse(pending), fq, qq);
  }
}

/// Increment a parser-stack frame's element index and clear transient `ret-ty` state after consuming
/// one form, reusing the frame untouched once `expr` argument index >= 1 or in `raw` mode.
[[nodiscard]] AlVal xar_cs_bump(auto fr) {
  const auto fk = al_at_c<0>(fr);
  const auto fidx = al_at_c<1>(fr);
  const auto ctx = al_at_c<5>(fr);
  if (al_is_null(ctx) &&
    (al_eq(fk, al_sym("raw")) || (al_eq(fk, al_sym("expr")) && (fidx >= int64_t{1})))) {
    return fr;
  } else {
    return std::vector<AlVal>{
      fk,
      al_fx_add(fidx, int64_t{1}),
      al_at_c<2>(fr),
      al_at_c<3>(fr),
      al_at_c<4>(fr),
      al_if(al_eq(ctx, al_sym("ret-ty")), [&]() { return nullptr; }, [&]() { return ctx; }),
      al_at_c<6>(fr),
    };
  }
}

/// Pop a completed S-expression frame in the source rewriter and propagate bound variables (`params`,
/// `bnds`, `pat`) into its parent.
[[nodiscard]] AlVal xar_cs_close_frame(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto fr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(rem)) {
      return nullptr;
    } else {
      const auto fk = al_at_c<0>(fr);
      const auto par = al_head(rem);
      const auto pk = al_at_c<0>(par);
      if (al_eq(pk, al_sym("expr")) &&
        (al_at_c<1>(par) >= int64_t{1}) &&
        al_is_null(al_at_c<5>(par)) &&
        (!(al_truthy(xar_cs_m_sym_in(
          fk,
          params,
          param_pair,
          bnd,
          bnds,
          bnds_star,
          some_bnds,
          pat,
          rec_field,
          rec_def
        ))))) {
        return rem;
      } else {
        const auto fextra0 = al_at_c<4>(fr);
        const auto fextra = al_if((al_eq(fk, al_sym("rec-field")) && al_is_str(al_at_c<5>(fr))), [&]() { return al_put(fextra0, al_at_c<5>(fr), true); }, [&]() { return fextra0; });
        const auto pidx = al_fx_add(al_at_c<1>(par), int64_t{1});
        const auto pq = al_at_c<2>(par);
        const auto pbound = al_at_c<3>(par);
        const auto pextra = al_at_c<4>(par);
        const auto pctx = [&]() -> AlVal {
          if (al_eq(al_at_c<5>(par), al_sym("ret-ty"))) {
            return nullptr;
          } else if (al_eq(pk, al_sym("rec-field")) && al_eq(fk, al_sym("pat"))) {
            return nullptr;
          } else if (al_eq(pk, al_sym("let-adt")) &&
            al_eq(fk, al_sym("bnds-star")) &&
            al_eq(al_at_c<5>(fr), al_sym("atom-pair"))) {
            return al_sym("need-bnds");
          } else if (al_eq(pk, al_sym("let-adt")) && al_eq(fk, al_sym("bnds-star"))) {
            return nullptr;
          } else {
            return al_at_c<5>(par);
          }
        }();
        const auto pqq = al_at_c<6>(par);
        const auto nb = [&]() -> AlVal {
          if (al_eq(fk, al_sym("params")) && (!(al_eq(pk, al_sym("bind"))))) {
            return fextra;
          } else if (al_eq(fk, al_sym("bnd")) && al_truthy(xar_cs_m_sym_in(pk, bnds_star, some_bnds))) {
            return fextra;
          } else if (al_eq(fk, al_sym("bnds-star")) &&
            al_eq(pk, al_sym("let-adt")) &&
            al_eq(al_at_c<5>(fr), al_sym("atom-pair"))) {
            return pbound;
          } else if (al_truthy(xar_cs_m_sym_in(fk, bnds, bnds_star)) &&
            al_truthy(xar_cs_m_sym_in(pk, let, par_let, let_star_, let_adt, do_with))) {
            return fextra;
          } else if (al_eq(fk, al_sym("pat")) && al_eq(pk, al_sym("match-cl"))) {
            return fextra;
          } else {
            return pbound;
          }
        }();
        const auto ne = [&]() -> AlVal {
          if (al_eq(fk, al_sym("params")) && al_eq(pk, al_sym("bind"))) {
            return fextra;
          } else if (al_eq(fk, al_sym("param-pair")) && al_truthy(xar_cs_m_sym_in(pk, params, bnd))) {
            return fextra;
          } else if (al_eq(fk, al_sym("bnd")) && al_truthy(xar_cs_m_sym_in(pk, bnds, bnds_star, some_bnds))) {
            return fextra;
          } else if (al_eq(fk, al_sym("some-bnds")) && al_truthy(xar_cs_m_sym_in(pk, if_some, when_some))) {
            return fextra;
          } else if (al_eq(fk, al_sym("pat")) &&
            al_truthy(xar_cs_m_sym_in(pk, pat, rec_field, if_match, when_match))) {
            return fextra;
          } else if ((al_eq(fk, al_sym("rec-field")) || al_eq(fk, al_sym("rec-def"))) &&
            al_eq(pk, al_sym("pat"))) {
            return fextra;
          } else {
            return pextra;
          }
        }();
        return al_cons(std::vector<AlVal>{pk, pidx, pq, nb, ne, pctx, pqq}, al_tail(rem));
      }
    }
  }
}

/// Push a context-typed frame (`expr`, `params`, `bnds`, `pat`, `raw`, etc.) on `(` to track lexical
/// scope and quote nesting.
[[nodiscard]] AlVal xar_cs_push_open(auto stk, auto pending) {
  if (al_is_null(stk)) {
    const auto [nfq, nqq] = xar_cs_apply_pending(pending, int64_t{0}, int64_t{0});
    return al_cons(std::vector<AlVal>{
      ((nfq > int64_t{0}) ? al_sym("raw") : al_sym("expr")),
      int64_t{0},
      nfq,
      AlMap{},
      nullptr,
      nullptr,
      nqq,
    }, nullptr);
  } else {
    const auto fr = al_head(stk);
    const auto fk = al_at_c<0>(fr);
    const auto fidx = al_at_c<1>(fr);
    const auto fq = al_at_c<2>(fr);
    const auto fbound = al_at_c<3>(fr);
    const auto fextra = al_at_c<4>(fr);
    const auto fctx = al_at_c<5>(fr);
    const auto fqq = al_at_c<6>(fr);
    const auto [nfq, nqq] = xar_cs_apply_pending(pending, fq, fqq);
    const auto child = [&]() -> AlVal {
      if ((!al_is_null(pending)) && (nfq > int64_t{0})) {
        return std::vector<AlVal>{
          al_sym("raw"),
          int64_t{0},
          int64_t{1},
          fbound,
          nullptr,
          nullptr,
          int64_t{0},
        };
      } else if (al_is_null(pending) && al_eq(fk, al_sym("params"))) {
        return std::vector<AlVal>{
          al_sym("param-pair"),
          int64_t{0},
          int64_t{1},
          fbound,
          fextra,
          nullptr,
          int64_t{0},
        };
      } else if (al_is_null(pending) && (al_eq(fk, al_sym("bnds")) || al_eq(fk, al_sym("bnds-star")))) {
        return std::vector<AlVal>{
          al_sym("bnd"),
          int64_t{0},
          int64_t{0},
          fbound,
          fextra,
          nullptr,
          int64_t{0},
        };
      } else if (al_is_null(pending) &&
        al_eq(fk, al_sym("some-bnds")) &&
        (!(al_eq(fctx, al_sym("single"))))) {
        return std::vector<AlVal>{
          al_sym("bnd"),
          int64_t{0},
          int64_t{0},
          fbound,
          fextra,
          nullptr,
          int64_t{0},
        };
      } else if (al_is_null(pending) && al_eq(fk, al_sym("bnd")) && (fidx == int64_t{0})) {
        return std::vector<AlVal>{
          al_sym("param-pair"),
          int64_t{0},
          int64_t{1},
          fbound,
          fextra,
          nullptr,
          int64_t{0},
        };
      } else if (al_is_null(pending) &&
        al_eq(fk, al_sym("pat")) &&
        al_eq(fctx, al_sym("rec-pat")) &&
        (fidx >= int64_t{1})) {
        return std::vector<AlVal>{
          al_sym("rec-field"),
          int64_t{0},
          int64_t{1},
          fbound,
          fextra,
          nullptr,
          int64_t{0},
        };
      } else if (al_is_null(pending) &&
        al_eq(fk, al_sym("rec-field")) &&
        ((fidx == int64_t{1}) || ((fidx == int64_t{2}) && al_eq(fctx, al_sym("opt"))))) {
        return std::vector<AlVal>{
          al_sym("pat"),
          int64_t{0},
          int64_t{1},
          fbound,
          fextra,
          nullptr,
          int64_t{0},
        };
      } else if (al_is_null(pending) &&
        al_eq(fk, al_sym("pat")) &&
        (!(al_eq(fctx, al_sym("no-bind")))) &&
        (fidx >= int64_t{1})) {
        return std::vector<AlVal>{
          al_sym("pat"),
          int64_t{0},
          int64_t{1},
          fbound,
          fextra,
          nullptr,
          int64_t{0},
        };
      } else if (nfq > int64_t{0}) {
        return std::vector<AlVal>{
          al_sym("raw"),
          int64_t{0},
          int64_t{1},
          fbound,
          nullptr,
          nullptr,
          int64_t{0},
        };
      } else if (nqq > int64_t{0}) {
        return std::vector<AlVal>{
          al_sym("expr"),
          int64_t{0},
          int64_t{0},
          fbound,
          nullptr,
          nullptr,
          nqq,
        };
      } else if (al_eq(fk, al_sym("defun")) && (fidx == int64_t{1})) {
        return std::vector<AlVal>{
          al_sym("raw"),
          int64_t{0},
          int64_t{1},
          fbound,
          nullptr,
          nullptr,
          int64_t{0},
        };
      } else if (al_eq(fk, al_sym("pack-dyn")) && (fidx == int64_t{1})) {
        return std::vector<AlVal>{
          al_sym("raw"),
          int64_t{0},
          int64_t{1},
          fbound,
          nullptr,
          nullptr,
          int64_t{0},
        };
      } else if ((al_eq(fk, al_sym("defun")) && (fidx == int64_t{2})) ||
        (al_eq(fk, al_sym("lambda")) && (fidx == int64_t{1})) ||
        (al_eq(fk, al_sym("bind")) && (fidx == int64_t{1}))) {
        return std::vector<AlVal>{
          al_sym("params"),
          int64_t{0},
          int64_t{1},
          fbound,
          fbound,
          nullptr,
          int64_t{0},
        };
      } else if ((al_eq(fk, al_sym("defun")) || al_eq(fk, al_sym("lambda"))) &&
        al_eq(fctx, al_sym("ret-ty"))) {
        return std::vector<AlVal>{
          al_sym("raw"),
          int64_t{0},
          int64_t{1},
          fbound,
          nullptr,
          nullptr,
          int64_t{0},
        };
      } else if ((al_eq(fk, al_sym("let")) || al_eq(fk, al_sym("par-let"))) && (fidx == int64_t{1})) {
        return std::vector<AlVal>{
          al_sym("bnds"),
          int64_t{0},
          int64_t{1},
          fbound,
          fbound,
          nullptr,
          int64_t{0},
        };
      } else if (al_eq(fk, al_sym("let*")) && (fidx == int64_t{1})) {
        return std::vector<AlVal>{
          al_sym("bnds-star"),
          int64_t{0},
          int64_t{1},
          fbound,
          fbound,
          nullptr,
          int64_t{0},
        };
      } else if (al_eq(fk, al_sym("let-adt")) && ((fidx == int64_t{1}) || al_eq(fctx, al_sym("need-bnds")))) {
        return std::vector<AlVal>{
          al_sym("bnds-star"),
          int64_t{0},
          int64_t{1},
          fbound,
          fbound,
          nullptr,
          int64_t{0},
        };
      } else if (al_eq(fk, al_sym("do-with")) && (fidx == int64_t{2})) {
        return std::vector<AlVal>{
          al_sym("bnds-star"),
          int64_t{0},
          int64_t{1},
          fbound,
          fbound,
          nullptr,
          int64_t{0},
        };
      } else if ((al_eq(fk, al_sym("if-some")) || al_eq(fk, al_sym("when-some"))) && (fidx == int64_t{1})) {
        return std::vector<AlVal>{
          al_sym("some-bnds"),
          int64_t{0},
          int64_t{0},
          fbound,
          fbound,
          nullptr,
          int64_t{0},
        };
      } else if ((al_eq(fk, al_sym("if-match")) || al_eq(fk, al_sym("when-match"))) && (fidx == int64_t{1})) {
        return std::vector<AlVal>{
          al_sym("pat"),
          int64_t{0},
          int64_t{1},
          fbound,
          fbound,
          nullptr,
          int64_t{0},
        };
      } else if (al_eq(fk, al_sym("case")) && (fidx >= int64_t{2})) {
        return std::vector<AlVal>{
          al_sym("case-cl"),
          int64_t{0},
          int64_t{0},
          fbound,
          nullptr,
          nullptr,
          int64_t{0},
        };
      } else if (al_eq(fk, al_sym("case-cl")) && (fidx == int64_t{0})) {
        return std::vector<AlVal>{
          al_sym("raw"),
          int64_t{0},
          int64_t{1},
          fbound,
          nullptr,
          nullptr,
          int64_t{0},
        };
      } else if (al_eq(fk, al_sym("match")) && (fidx >= int64_t{2})) {
        return std::vector<AlVal>{
          al_sym("match-cl"),
          int64_t{0},
          int64_t{0},
          fbound,
          nullptr,
          nullptr,
          int64_t{0},
        };
      } else if (al_eq(fk, al_sym("recv-match")) && (fidx >= int64_t{1})) {
        return std::vector<AlVal>{
          al_sym("match-cl"),
          int64_t{0},
          int64_t{0},
          fbound,
          nullptr,
          nullptr,
          int64_t{0},
        };
      } else if (al_eq(fk, al_sym("match-cl")) && (fidx == int64_t{0})) {
        return std::vector<AlVal>{
          al_sym("pat"),
          int64_t{0},
          int64_t{1},
          fbound,
          fbound,
          nullptr,
          int64_t{0},
        };
      } else {
        const auto ebound = [&]() -> AlVal {
          if ((al_eq(fk, al_sym("bind")) && (fidx >= int64_t{3})) ||
            (al_eq(fk, al_sym("if-some")) && (fidx == int64_t{2})) ||
            (al_eq(fk, al_sym("when-some")) && (fidx >= int64_t{2})) ||
            (al_eq(fk, al_sym("if-match")) && (fidx == int64_t{3})) ||
            (al_eq(fk, al_sym("when-match")) && (fidx >= int64_t{3}))) {
            return fextra;
          } else {
            return fbound;
          }
        }();
        return std::vector<AlVal>{
          al_sym("expr"),
          int64_t{0},
          int64_t{0},
          ebound,
          nullptr,
          nullptr,
          int64_t{0},
        };
      }
    }();
    return al_cons(child, stk);
  }
}

/// Update a `pat` or `rec-field` frame on one raw atom token (handling `:opt`, `:default`, and record field puns).
// local
[[nodiscard]] AlVal xar_cs_step_pat_frame(auto src, auto i, auto end, auto fr) {
  const auto fk = al_at_c<0>(fr);
  const auto fidx = al_at_c<1>(fr);
  const auto fq = al_at_c<2>(fr);
  const auto fbound = al_at_c<3>(fr);
  const auto fextra = al_at_c<4>(fr);
  const auto fctx = al_at_c<5>(fr);
  const auto fqq = al_at_c<6>(fr);
  if (al_eq(fk, al_sym("rec-field"))) {
    if (fidx == int64_t{0}) {
      const auto hn = xar_cs_decode_sym(src, i, end);
      const auto pun0 = [&]() -> AlVal {
        if ((al_len(hn) > int64_t{1}) &&
          (al_at_c<0>(hn) == int64_t{58}) &&
          (!(al_equal(hn, ":default"))) &&
          (!(al_equal(hn, ":opt")))) {
          return al_sub(hn, int64_t{1}, al_len(hn));
        } else {
          return nullptr;
        }
      }();
      const auto pun = al_if((al_is_null(pun0) || al_equal(pun0, "_") || al_equal(pun0, "t") || al_equal(pun0, "nil")), [&]() { return nullptr; }, [&]() { return pun0; });
      return std::vector<AlVal>{fk, int64_t{1}, fq, fbound, fextra, pun, fqq};
    } else if ((fidx == int64_t{1}) && al_equal(xar_cs_decode_sym(src, i, end), ":default")) {
      return std::vector<AlVal>{
        al_sym("rec-def"),
        int64_t{2},
        int64_t{0},
        fbound,
        al_if(al_is_str(fctx), [&]() { return al_put(fextra, fctx, true); }, [&]() { return fextra; }),
        nullptr,
        int64_t{0},
      };
    } else if ((fidx == int64_t{1}) && al_equal(xar_cs_decode_sym(src, i, end), ":opt")) {
      return std::vector<AlVal>{fk, int64_t{2}, fq, fbound, fextra, al_sym("opt"), fqq};
    } else if (fidx == int64_t{1}) {
      const auto nm = xar_cs_bindable_sym(src, i, end);
      return std::vector<AlVal>{
        fk,
        int64_t{2},
        fq,
        fbound,
        al_if(al_is_null(nm), [&]() { return fextra; }, [&]() { return al_put(fextra, nm, true); }),
        nullptr,
        fqq,
      };
    } else if ((fidx == int64_t{2}) && al_eq(fctx, al_sym("opt"))) {
      const auto nm = xar_cs_bindable_sym(src, i, end);
      return std::vector<AlVal>{
        al_sym("rec-def"),
        int64_t{3},
        int64_t{0},
        fbound,
        al_if(al_is_null(nm), [&]() { return fextra; }, [&]() { return al_put(fextra, nm, true); }),
        nullptr,
        int64_t{0},
      };
    } else if ((fidx == int64_t{2}) && al_equal(xar_cs_decode_sym(src, i, end), ":default")) {
      return std::vector<AlVal>{
        al_sym("rec-def"),
        int64_t{3},
        int64_t{0},
        fbound,
        fextra,
        nullptr,
        int64_t{0},
      };
    } else {
      return xar_cs_bump(fr);
    }
  } else if (fidx == int64_t{0}) {
    const auto hn = xar_cs_decode_sym(src, i, end);
    const auto nctx = [&]() -> AlVal {
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit") || al_equal(hn, ":after")) {
        return al_sym("no-bind");
      } else if (al_equal(hn, "record")) {
        return al_sym("rec-pat");
      } else {
        return fctx;
      }
    }();
    return std::vector<AlVal>{fk, int64_t{1}, fq, fbound, fextra, nctx, fqq};
  } else if (!(al_eq(fctx, al_sym("no-bind")))) {
    const auto nm = xar_cs_bindable_sym(src, i, end);
    if (al_is_null(nm) || (al_eq(fctx, al_sym("rec-pat")) && al_equal(nm, "&open"))) {
      return xar_cs_bump(fr);
    } else {
      return std::vector<AlVal>{
        fk,
        al_fx_add(fidx, int64_t{1}),
        fq,
        fbound,
        al_put(fextra, nm, true),
        fctx,
        fqq,
      };
    }
  } else {
    return xar_cs_bump(fr);
  }
}

/// Flush the unmodified raw-source slice up to the current token and append its canonical replacement.
[[nodiscard]] AlVal xar_cs_emit(auto src, auto span_start, auto i, auto rep, auto out) {
  const auto out1 = al_if((span_start < i), [&]() { return al_cons(al_sub(src, span_start, i), out); }, [&]() { return out; });
  return al_cons(rep, out1);
}

/// Process one raw atom token: update binding frames, track `->` return types, and rewrite unshadowed
/// aliases (`defun`, `mv-let`, `string-append`, etc.).
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xar_cs_handle_atom(auto src, auto i, auto end, auto n, auto topfns, auto stk, auto pending, auto span_start, auto out) {
  if (al_is_null(stk)) {
    return std::make_tuple(nullptr, span_start, out);
  } else {
    const auto fr = al_head(stk);
    const auto fk = al_at_c<0>(fr);
    const auto fidx = al_at_c<1>(fr);
    const auto fq = al_at_c<2>(fr);
    const auto fqq = al_at_c<6>(fr);
    if (al_is_null(pending) &&
      al_eq(fk, al_sym("expr")) &&
      (fidx >= int64_t{1}) &&
      (fq == int64_t{0}) &&
      (fqq == int64_t{0})) {
      return std::make_tuple(stk, span_start, out);
    } else {
      const auto rem = al_tail(stk);
      const auto fbound = al_at_c<3>(fr);
      const auto fextra = al_at_c<4>(fr);
      const auto fctx = al_at_c<5>(fr);
      const auto [afq, aqq] = xar_cs_apply_pending(pending, fq, fqq);
      if (!al_is_null(pending)) {
        return std::make_tuple(al_cons(xar_cs_bump(fr), rem), span_start, out);
      } else if (afq > int64_t{0}) {
        if (al_eq(fk, al_sym("params")) || (al_eq(fk, al_sym("param-pair")) && (fidx == int64_t{0}))) {
          const auto nm = xar_cs_bindable_sym(src, i, end);
          if (al_is_null(nm)) {
            return std::make_tuple(al_cons(xar_cs_bump(fr), rem), span_start, out);
          } else {
            return std::make_tuple(al_cons(std::vector<AlVal>{
              fk,
              al_fx_add(fidx, int64_t{1}),
              fq,
              fbound,
              al_put(fextra, nm, true),
              fctx,
              fqq,
            }, rem), span_start, out);
          }
        } else if (al_eq(fk, al_sym("bnds")) || al_eq(fk, al_sym("bnds-star"))) {
          const auto nm = xar_cs_bindable_sym(src, i, end);
          if (al_is_null(nm)) {
            return std::make_tuple(al_cons(xar_cs_bump(fr), rem), span_start, out);
          } else {
            const auto nextra = al_put(fextra, nm, true);
            const auto nbound = al_if(al_eq(fk, al_sym("bnds-star")), [&]() { return nextra; }, [&]() { return fbound; });
            return std::make_tuple(al_cons(std::vector<AlVal>{
              fk,
              al_fx_add(fidx, int64_t{1}),
              fq,
              nbound,
              nextra,
              al_sym("atom-pair"),
              fqq,
            }, rem), span_start, out);
          }
        } else if (al_eq(fk, al_sym("pat")) || al_eq(fk, al_sym("rec-field"))) {
          return std::make_tuple(al_cons(xar_cs_step_pat_frame(src, i, end, fr), rem), span_start, out);
        } else {
          return std::make_tuple(al_cons(xar_cs_bump(fr), rem), span_start, out);
        }
      } else if (aqq > int64_t{0}) {
        if (al_eq(fk, al_sym("expr")) && (fidx == int64_t{0})) {
          const auto hn = xar_cs_decode_sym(src, i, end);
          if (al_equal(hn, "quasiquote")) {
            return std::make_tuple(al_cons(std::vector<AlVal>{
              al_sym("qq"),
              int64_t{1},
              int64_t{0},
              fbound,
              fextra,
              nullptr,
              al_fx_add(fqq, int64_t{1}),
            }, rem), span_start, out);
          } else if (al_equal(hn, "unquote") || al_equal(hn, "unquote-splicing")) {
            return std::make_tuple(al_cons(std::vector<AlVal>{
              al_sym("uq"),
              int64_t{1},
              int64_t{0},
              fbound,
              fextra,
              nullptr,
              al_fx_sub(fqq, int64_t{1}),
            }, rem), span_start, out);
          } else {
            return std::make_tuple(al_cons(xar_cs_bump(fr), rem), span_start, out);
          }
        } else {
          return std::make_tuple(al_cons(xar_cs_bump(fr), rem), span_start, out);
        }
      } else if ((al_eq(fk, al_sym("bnd")) || al_eq(fk, al_sym("some-bnds"))) && (fidx == int64_t{0})) {
        const auto nm = xar_cs_bindable_sym(src, i, end);
        const auto nctx = al_if(al_eq(fk, al_sym("some-bnds")), [&]() { return al_sym("single"); }, [&]() { return fctx; });
        if (al_is_null(nm)) {
          return std::make_tuple(al_cons(std::vector<AlVal>{fk, int64_t{1}, int64_t{0}, fbound, fextra, nctx, int64_t{0}}, rem), span_start, out);
        } else {
          return std::make_tuple(al_cons(std::vector<AlVal>{
            fk,
            int64_t{1},
            int64_t{0},
            fbound,
            al_put(fextra, nm, true),
            nctx,
            int64_t{0},
          }, rem), span_start, out);
        }
      } else if ((al_eq(fk, al_sym("if-match")) || al_eq(fk, al_sym("when-match"))) && (fidx == int64_t{1})) {
        const auto nm = xar_cs_bindable_sym(src, i, end);
        if (al_is_null(nm)) {
          return std::make_tuple(al_cons(xar_cs_bump(fr), rem), span_start, out);
        } else {
          return std::make_tuple(al_cons(std::vector<AlVal>{
            fk,
            int64_t{2},
            int64_t{0},
            fbound,
            al_put(fextra, nm, true),
            fctx,
            int64_t{0},
          }, rem), span_start, out);
        }
      } else if (al_eq(fk, al_sym("match-cl")) && (fidx == int64_t{0})) {
        const auto nm = xar_cs_bindable_sym(src, i, end);
        if (al_is_null(nm)) {
          return std::make_tuple(al_cons(xar_cs_bump(fr), rem), span_start, out);
        } else {
          return std::make_tuple(al_cons(std::vector<AlVal>{
            fk,
            int64_t{1},
            int64_t{0},
            al_put(fbound, nm, true),
            fextra,
            fctx,
            int64_t{0},
          }, rem), span_start, out);
        }
      } else if (al_eq(fk, al_sym("as-arrow")) && (fidx == int64_t{2})) {
        const auto nm = xar_cs_bindable_sym(src, i, end);
        if (al_is_null(nm)) {
          return std::make_tuple(al_cons(xar_cs_bump(fr), rem), span_start, out);
        } else {
          return std::make_tuple(al_cons(std::vector<AlVal>{
            fk,
            int64_t{3},
            int64_t{0},
            al_put(fbound, nm, true),
            fextra,
            fctx,
            int64_t{0},
          }, rem), span_start, out);
        }
      } else if (al_eq(fk, al_sym("case-cl")) && (fidx == int64_t{0})) {
        return std::make_tuple(al_cons(xar_cs_bump(fr), rem), span_start, out);
      } else if ((al_eq(fk, al_sym("defun")) || al_eq(fk, al_sym("lambda"))) &&
        al_eq(fctx, al_sym("ret-ty"))) {
        return std::make_tuple(al_cons(std::vector<AlVal>{
          fk,
          al_fx_add(fidx, int64_t{1}),
          int64_t{0},
          fbound,
          fextra,
          nullptr,
          int64_t{0},
        }, rem), span_start, out);
      } else if ((al_eq(fk, al_sym("defun")) || al_eq(fk, al_sym("lambda"))) &&
        (fidx == (al_eq(fk, al_sym("defun")) ? int64_t{3} : int64_t{2}))) {
        if (al_equal(xar_cs_decode_sym(src, i, end), "->")) {
          return std::make_tuple(al_cons(std::vector<AlVal>{
            fk,
            al_fx_add(fidx, int64_t{1}),
            int64_t{0},
            fbound,
            fextra,
            al_sym("ret-ty"),
            int64_t{0},
          }, rem), span_start, out);
        } else {
          return std::make_tuple(al_cons(xar_cs_bump(fr), rem), span_start, out);
        }
      } else if (al_eq(fk, al_sym("expr")) && (fidx == int64_t{0})) {
        const auto hn = xar_cs_decode_sym(src, i, end);
        const auto bhn = xar_compact_base_name(hn);
        const auto is_bar = xar_cs_bar_tok_p(src, i, end);
        if (al_truthy(xar_pjtr_m_str_in(hn, "quote", "export", "import", ":type"))) {
          return std::make_tuple(al_cons(std::vector<AlVal>{fk, int64_t{1}, int64_t{1}, fbound, fextra, nullptr, int64_t{0}}, rem), span_start, out);
        } else if (al_equal(hn, "pack-dyn")) {
          return std::make_tuple(al_cons(std::vector<AlVal>{
            al_sym("pack-dyn"),
            int64_t{1},
            int64_t{0},
            fbound,
            fextra,
            nullptr,
            int64_t{0},
          }, rem), span_start, out);
        } else if (al_equal(hn, "quasiquote")) {
          return std::make_tuple(al_cons(std::vector<AlVal>{
            al_sym("qq"),
            int64_t{1},
            int64_t{0},
            fbound,
            fextra,
            nullptr,
            int64_t{1},
          }, rem), span_start, out);
        } else if (al_equal(hn, "make-map")) {
          const auto nfr = std::vector<AlVal>{
            al_sym("expr"),
            int64_t{1},
            int64_t{0},
            fbound,
            fextra,
            nullptr,
            int64_t{0},
          };
          if ((!al_truthy(is_bar)) &&
            (!(al_has(fbound, "make-map"))) &&
            (!(al_has(topfns, "make-map"))) &&
            (!(al_has(fbound, "map"))) &&
            (!(al_has(topfns, "map"))) &&
            al_truthy([&]() -> AlVal {
              const auto nxt = xar_skip_ws(src, end, n);
              return ((nxt < n) && (al_at(src, nxt) == int64_t{41}));
            }())) {
            return std::make_tuple(al_cons(nfr, rem), end, xar_cs_emit(src, span_start, i, "map", out));
          } else {
            return std::make_tuple(al_cons(nfr, rem), span_start, out);
          }
        } else if (al_truthy(xar_pjtr_m_str_in(
            hn,
            "defun",
            "def",
            "defun-local",
            "def-",
            "defmacro",
            "lambda",
            "let",
            "par-let",
            "let*",
            "mv-let",
            "bind",
            "if-some",
            "when-some",
            "if-match",
            "when-match",
            "case",
            "match",
            "recv-match",
            "defstruct",
            "struct",
            "data",
            "type"
          )) ||
          al_truthy(xar_pjtr_m_str_in(
            bhn,
            "if-let",
            "when-let",
            "let-ok",
            "and-let*",
            "let-some",
            "let-result",
            "do-with",
            "as->"
          ))) {
          const auto nfr = xar_pjtr_m_str_case(
            bhn,
            "if-let"("if-some")(std::vector<AlVal>{
              al_sym("if-some"),
              int64_t{1},
              int64_t{0},
              fbound,
              fbound,
              nullptr,
              int64_t{0},
            }),
            "when-let"("when-some")(std::vector<AlVal>{
              al_sym("when-some"),
              int64_t{1},
              int64_t{0},
              fbound,
              fbound,
              nullptr,
              int64_t{0},
            }),
            ("let*"("let-ok", "and-let*"))(std::vector<AlVal>{
              al_sym("let*"),
              int64_t{1},
              int64_t{0},
              fbound,
              fextra,
              nullptr,
              int64_t{0},
            }),
            "let-some"("let-result")(std::vector<AlVal>{
              al_sym("let-adt"),
              int64_t{1},
              int64_t{0},
              fbound,
              fextra,
              nullptr,
              int64_t{0},
            }),
            "do-with"(std::vector<AlVal>{
              al_sym("do-with"),
              int64_t{1},
              int64_t{0},
              fbound,
              fextra,
              nullptr,
              int64_t{0},
            }),
            "as->"(std::vector<AlVal>{
              al_sym("as-arrow"),
              int64_t{1},
              int64_t{0},
              fbound,
              fextra,
              nullptr,
              int64_t{0},
            }),
            else_(
              xar_pjtr_m_str_case(
                hn,
                ("defun"("def", "defun-local", "def-", "defmacro"))(std::vector<AlVal>{
                  al_sym("defun"),
                  int64_t{1},
                  int64_t{0},
                  fbound,
                  fextra,
                  nullptr,
                  int64_t{0},
                }),
                "lambda"(std::vector<AlVal>{
                  al_sym("lambda"),
                  int64_t{1},
                  int64_t{0},
                  fbound,
                  fextra,
                  nullptr,
                  int64_t{0},
                }),
                "let"(std::vector<AlVal>{
                  al_sym("let"),
                  int64_t{1},
                  int64_t{0},
                  fbound,
                  fextra,
                  nullptr,
                  int64_t{0},
                }),
                "par-let"(std::vector<AlVal>{
                  al_sym("par-let"),
                  int64_t{1},
                  int64_t{0},
                  fbound,
                  fextra,
                  nullptr,
                  int64_t{0},
                }),
                "mv-let"("bind")(std::vector<AlVal>{
                  al_sym("bind"),
                  int64_t{1},
                  int64_t{0},
                  fbound,
                  fbound,
                  nullptr,
                  int64_t{0},
                }),
                "if-match"(std::vector<AlVal>{
                  al_sym("if-match"),
                  int64_t{1},
                  int64_t{0},
                  fbound,
                  fbound,
                  nullptr,
                  int64_t{0},
                }),
                "when-match"(std::vector<AlVal>{
                  al_sym("when-match"),
                  int64_t{1},
                  int64_t{0},
                  fbound,
                  fbound,
                  nullptr,
                  int64_t{0},
                }),
                "case"(std::vector<AlVal>{
                  al_sym("case"),
                  int64_t{1},
                  int64_t{0},
                  fbound,
                  fextra,
                  nullptr,
                  int64_t{0},
                }),
                "match"(std::vector<AlVal>{
                  al_sym("match"),
                  int64_t{1},
                  int64_t{0},
                  fbound,
                  fextra,
                  nullptr,
                  int64_t{0},
                }),
                "recv-match"(std::vector<AlVal>{
                  al_sym("recv-match"),
                  int64_t{1},
                  int64_t{0},
                  fbound,
                  fextra,
                  nullptr,
                  int64_t{0},
                }),
                else_(
                  std::vector<AlVal>{
                    al_sym("struct"),
                    int64_t{1},
                    int64_t{1},
                    fbound,
                    fextra,
                    nullptr,
                    int64_t{0},
                  }
                )
              )
            )
          );
          const auto rep = [&]() -> AlVal {
            if (al_truthy(is_bar)) {
              return nullptr;
            } else {
              return xar_pjtr_m_str_case(
                hn,
                "defun"("def"),
                "defun-local"("def-"),
                "mv-let"("bind"),
                "defstruct"("struct"),
                else_(nullptr)
              );
            }
          }();
          if (al_is_null(rep)) {
            return std::make_tuple(al_cons(nfr, rem), span_start, out);
          } else {
            return std::make_tuple(al_cons(nfr, rem), end, xar_cs_emit(src, span_start, i, rep, out));
          }
        } else {
          const auto nfr = std::vector<AlVal>{
            al_sym("expr"),
            int64_t{1},
            int64_t{0},
            fbound,
            fextra,
            nullptr,
            int64_t{0},
          };
          const auto rep = al_if(al_truthy(is_bar), [&]() { return nullptr; }, [&]() { return xar_cs_rename_builtin(hn); });
          if ((!al_is_null(rep)) &&
            (!(al_has(fbound, hn))) &&
            (!(al_has(topfns, hn))) &&
            (!(al_has(fbound, rep))) &&
            (!(al_has(topfns, rep)))) {
            return std::make_tuple(al_cons(nfr, rem), end, xar_cs_emit(src, span_start, i, rep, out));
          } else {
            return std::make_tuple(al_cons(nfr, rem), span_start, out);
          }
        }
      } else {
        return std::make_tuple(al_cons(xar_cs_bump(fr), rem), span_start, out);
      }
    }
  }
}

/// Single-pass streaming source rewriter preserving comments, whitespace, and indentation while
/// canonicalizing exact aliases and optionally emitting `; Alien:` annotations before top-level forms.
[[nodiscard]] AlVal xar_cs_loop_ann(auto src, auto idx, auto n, auto topfns, auto stk, auto pending, auto span_start, auto out, auto annotate, auto rem_forms) {
  const auto i = xar_skip_ws(src, idx, n);
  if (i >= n) {
    const auto final_out = al_if((span_start < n), [&]() { return al_cons(al_sub(src, span_start, n), out); }, [&]() { return out; });
    return al_bytes_concat(al_reverse(final_out));
  } else {
    const auto cc = al_at(src, i);
    const auto need_ann = al_and(
      annotate,
      [&]() -> AlVal {
        return (al_is_null(stk) && al_is_null(pending) && al_is_pair(rem_forms) && (!(cc == int64_t{41})));
      }
    );
    const auto out0 = al_if(al_truthy(need_ann), [&]() { return xar_cs_emit(src, span_start, i, xar_annotate_line(al_head(rem_forms), "compact"), out); }, [&]() { return out; });
    const auto span0 = al_if(al_truthy(need_ann), [&]() { return i; }, [&]() { return span_start; });
    const auto rem0 = al_if(al_truthy(need_ann), [&]() { return al_tail(rem_forms); }, [&]() { return rem_forms; });
    if (cc == int64_t{39}) {
      return xar_cs_loop_ann(
        src,
        al_fx_add(i, int64_t{1}),
        n,
        topfns,
        stk,
        al_cons(al_sym("q"), pending),
        span0,
        out0,
        annotate,
        rem0
      );
    } else if (cc == int64_t{96}) {
      return xar_cs_loop_ann(
        src,
        al_fx_add(i, int64_t{1}),
        n,
        topfns,
        stk,
        al_cons(al_sym("qq"), pending),
        span0,
        out0,
        annotate,
        rem0
      );
    } else if (cc == int64_t{44}) {
      const auto nxt = al_if(((al_fx_add(i, int64_t{1}) < n) && (al_at(src, al_fx_add(i, int64_t{1})) == int64_t{64})), [&]() { return al_fx_add(i, int64_t{2}); }, [&]() { return al_fx_add(i, int64_t{1}); });
      return xar_cs_loop_ann(
        src,
        nxt,
        n,
        topfns,
        stk,
        al_cons(al_sym("uq"), pending),
        span0,
        out0,
        annotate,
        rem0
      );
    } else if (cc == int64_t{40}) {
      return xar_cs_loop_ann(
        src,
        al_fx_add(i, int64_t{1}),
        n,
        topfns,
        xar_cs_push_open(stk, pending),
        nullptr,
        span0,
        out0,
        annotate,
        rem0
      );
    } else if ((cc == int64_t{35}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(src, al_fx_add(i, int64_t{1})) == int64_t{40})) {
      const auto b = al_if(al_is_null(stk), [&]() { return AlMap{}; }, [&]() { return al_at_c<3>(al_head(stk)); });
      return xar_cs_loop_ann(
        src,
        al_fx_add(i, int64_t{2}),
        n,
        topfns,
        al_cons(std::vector<AlVal>{
          al_sym("raw"),
          int64_t{0},
          int64_t{1},
          b,
          nullptr,
          nullptr,
          int64_t{0},
        }, stk),
        nullptr,
        span0,
        out0,
        annotate,
        rem0
      );
    } else if (cc == int64_t{41}) {
      return xar_cs_loop_ann(
        src,
        al_fx_add(i, int64_t{1}),
        n,
        topfns,
        xar_cs_close_frame(stk),
        nullptr,
        span0,
        out0,
        annotate,
        rem0
      );
    } else if (cc == int64_t{34}) {
      const auto nidx = xar_cs_skip_str(src, al_fx_add(i, int64_t{1}), n);
      const auto nstk = al_if(al_is_null(stk), [&]() { return nullptr; }, [&]() { return al_cons(xar_cs_bump(al_head(stk)), al_tail(stk)); });
      return xar_cs_loop_ann(src, nidx, n, topfns, nstk, nullptr, span0, out0, annotate, rem0);
    } else {
      const auto end = xar_atom_end(src, i, n, al_fx_add(i, int64_t{1}));
      const auto [nstk, nspan, nout] = xar_cs_handle_atom(src, i, end, n, topfns, stk, pending, span0, out0);
      return xar_cs_loop_ann(src, end, n, topfns, nstk, nullptr, nspan, nout, annotate, rem0);
    }
  }
}

/// Entry point rewriting raw Alien source text in place with lexical-scope-aware compact alias
/// canonicalization and optional `; Alien:` top-level form annotations.
[[nodiscard]] AlVal xar_compact_src_rewrite_opts(auto src, auto forms, auto annotate) {
  const auto n = al_len(src);
  return xar_cs_loop_ann(
    src,
    xar_skip_shebang(src, n),
    n,
    xar_cs_collect_topfns(forms),
    nullptr,
    nullptr,
    int64_t{0},
    nullptr,
    annotate,
    forms
  );
}

/// Entry point rewriting raw Alien source text in place with lexical-scope-aware compact alias
/// canonicalization.
[[nodiscard]] AlVal xar_compact_src_rewrite(auto src, auto forms) {
  return xar_compact_src_rewrite_opts(src, forms, nullptr);
}

/// Render compact Alien by preserving original layout/comments via `xar-compact-src-rewrite-opts`
/// inside a temporary arena, honoring `--annotate`.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_render_compact_src(auto src, auto forms, auto opts) {
  const auto annotate = al_and((!al_is_null(opts)), [&]() -> AlVal { return al_get(opts, "annotate"); });
  const auto r = [&]() -> AlVal {
    // with-arena
    const auto stats = xar_prescan(forms);
    const auto out = xar_compact_src_rewrite_opts(src, forms, annotate);
    return std::vector<AlVal>{
      out,
      al_at_c<0>(stats),
      al_at_c<1>(stats),
      al_at_c<2>(stats),
      xar_count_lines(out),
    };
  }();
  return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r), al_at_c<4>(r));
}

/// Collects every declared ADT variant name (lowercased), descending into module bodies.
[[nodiscard]] AlVal xar_mnorm_variants(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_truthy(xar_proper_list_p(al_head(forms)))) {
    const auto f = al_head(forms);
    const auto hn = al_string_downcase(al_str(al_head(f)));
    return xar_mnorm_variants(
      al_tail(forms),
      [&]() -> AlVal {
        if (al_equal(hn, "data") && al_is_pair(al_tail(f))) {
          return xar_mnorm_variant_names(al_tail(al_tail(f)), acc);
        } else if (al_equal(hn, "module") && al_is_pair(al_tail(f))) {
          return xar_mnorm_variants(al_tail(al_tail(f)), acc);
        } else {
          return acc;
        }
      }()
    );
  } else {
    return xar_mnorm_variants(al_tail(forms), acc);
  }
}

/// Adds the names of a `data` form's variant specs (bare symbols or `(Name fields...)`).
[[nodiscard]] AlVal xar_mnorm_variant_names(auto vs, auto acc) {
  if (!al_is_pair(vs)) {
    return acc;
  } else if (al_is_sym(al_head(vs)) && (!al_is_null(al_head(vs)))) {
    return xar_mnorm_variant_names(
      al_tail(vs),
      al_put(acc, al_string_downcase(al_str(al_head(vs))), true)
    );
  } else if (al_is_pair(al_head(vs)) &&
    al_is_sym(al_head(al_head(vs))) &&
    (!al_is_null(al_head(al_head(vs))))) {
    return xar_mnorm_variant_names(
      al_tail(vs),
      al_put(acc, al_string_downcase(al_str(al_head(al_head(vs)))), true)
    );
  } else {
    return xar_mnorm_variant_names(al_tail(vs), acc);
  }
}

/// Collects the variables one `or` alternative binds (a nested `or` contributes its first alternative).
[[nodiscard]] AlVal xar_mnorm_alt_vars(auto pat, auto vars, auto acc) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_f64(pat) || al_is_str(pat)) {
    return acc;
  } else if (al_is_sym(pat)) {
    const auto nm = al_string_downcase(al_str(pat));
    if (al_equal(nm, "_") ||
      al_equal(nm, "nil") ||
      al_equal(nm, "t") ||
      al_has(vars, nm) ||
      (al_string_find(nm, "/", int64_t{0}) >= int64_t{0})) {
      return acc;
    } else {
      return al_put(acc, nm, true);
    }
  } else if (al_is_pair(pat) && al_truthy(xar_proper_list_p(pat)) && al_is_sym(al_head(pat))) {
    if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
      return acc;
    } else if (al_eq(al_head(pat), al_sym("or"))) {
      if (al_is_pair(al_tail(pat))) {
        return xar_mnorm_alt_vars(al_head(al_tail(pat)), vars, acc);
      } else {
        return acc;
      }
    } else {
      return xar_mnorm_alt_vars_list(al_tail(pat), vars, acc);
    }
  } else {
    return acc;
  }
}

/// Folds `xar-mnorm-alt-vars` over the sub-patterns of a compound pattern.
[[nodiscard]] AlVal xar_mnorm_alt_vars_list(auto pats, auto vars, auto acc) {
  if (al_is_pair(pats)) {
    return xar_mnorm_alt_vars_list(
      al_tail(pats),
      vars,
      xar_mnorm_alt_vars(al_head(pats), vars, acc)
    );
  } else {
    return acc;
  }
}

/// Raises the compiler's error for an empty `or` or for `or` alternatives binding different variables, at any depth.
[[nodiscard]] AlVal xar_mnorm_check_pat(auto pat, auto vars) {
  if (!(al_is_pair(pat) && al_truthy(xar_proper_list_p(pat)) && al_is_sym(al_head(pat)))) {
    return true;
  } else if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return true;
  } else if (al_eq(al_head(pat), al_sym("or"))) {
    if (al_is_null(al_tail(pat))) {
      throw std::runtime_error(al_str("Match error: invalid or-pattern"));
    } else {
      const auto ref = xar_mnorm_alt_vars(al_head(al_tail(pat)), vars, AlMap{});
      (void)(xar_mnorm_check_alts(al_tail(al_tail(pat)), vars, ref));
      return xar_mnorm_check_pats(al_tail(pat), vars);
    }
  } else {
    return xar_mnorm_check_pats(al_tail(pat), vars);
  }
}

/// Checks every sub-pattern of a compound pattern.
[[nodiscard]] AlVal xar_mnorm_check_pats(auto pats, auto vars) {
  if (al_is_pair(pats)) {
    (void)(xar_mnorm_check_pat(al_head(pats), vars));
    return xar_mnorm_check_pats(al_tail(pats), vars);
  } else {
    return true;
  }
}

/// Compares each remaining `or` alternative's bound-variable set with the first alternative's.
[[nodiscard]] AlVal xar_mnorm_check_alts(auto alts, auto vars, auto ref) {
  if (al_is_null(alts)) {
    return true;
  } else {
    const auto vs = xar_mnorm_alt_vars(al_head(alts), vars, AlMap{});
    if ((al_len(vs) == al_len(ref)) && al_truthy(xar_map_same_keys_loop(al_map_keys(vs), ref))) {
      return xar_mnorm_check_alts(al_tail(alts), vars, ref);
    } else {
      throw std::runtime_error(al_str("Match error: or-pattern alternatives must bind identical variables"));
    }
  }
}

/// Returns the ADT constructor an alternative requires (a declared variant name), or nil.
[[nodiscard]] AlVal xar_mnorm_ctor(auto pat, auto vars) {
  if (al_is_sym(pat) && (!al_is_null(pat)) && al_has(vars, al_string_downcase(al_str(pat)))) {
    return al_string_downcase(al_str(pat));
  } else if (al_is_pair(pat) &&
    al_is_sym(al_head(pat)) &&
    (!al_is_null(al_head(pat))) &&
    al_has(vars, al_string_downcase(al_str(al_head(pat))))) {
    return al_string_downcase(al_str(al_head(pat)));
  } else {
    return nullptr;
  }
}

/// Proves two patterns can never match the same value (different constructors, literals or vector arities at some
/// common position); nil means they may overlap.
[[nodiscard]] AlVal xar_mnorm_disjoint_p(auto p1, auto p2, auto vars) {
  const auto c1 = xar_mnorm_ctor(p1, vars);
  const auto c2 = xar_mnorm_ctor(p2, vars);
  if ((!al_is_null(c1)) && (!al_is_null(c2))) {
    if (al_equal(c1, c2)) {
      return al_and(
        al_is_pair(p1),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(p2),
            [&]() -> AlVal {
              return xar_mnorm_disjoint_list_p(al_tail(p1), al_tail(p2), vars);
            }
          );
        }
      );
    } else {
      return true;
    }
  } else if (al_is_int(p1) && al_is_int(p2)) {
    return (!(al_equal(p1, p2)));
  } else if (al_is_str(p1) && al_is_str(p2)) {
    return (!(al_equal(p1, p2)));
  } else if ((al_is_null(p1) && al_eq(p2, true)) || (al_eq(p1, true) && al_is_null(p2))) {
    return true;
  } else if (al_is_pair(p1) &&
    al_is_pair(p2) &&
    al_eq(al_head(p1), al_sym("cons")) &&
    al_eq(al_head(p2), al_sym("cons")) &&
    (xar_proper_list_len(p1) == int64_t{3}) &&
    (xar_proper_list_len(p2) == int64_t{3})) {
    return xar_mnorm_disjoint_list_p(al_tail(p1), al_tail(p2), vars);
  } else if (al_is_pair(p1) &&
    al_is_pair(p2) &&
    al_eq(al_head(p1), al_sym("vec")) &&
    al_eq(al_head(p2), al_sym("vec")) &&
    al_truthy(xar_proper_list_p(p1)) &&
    al_truthy(xar_proper_list_p(p2))) {
    if (xar_proper_list_len(p1) == xar_proper_list_len(p2)) {
      return xar_mnorm_disjoint_list_p(al_tail(p1), al_tail(p2), vars);
    } else {
      return true;
    }
  } else if (al_is_pair(p1) &&
    al_is_pair(p2) &&
    al_eq(al_head(p1), al_sym("list")) &&
    al_eq(al_head(p2), al_sym("list")) &&
    al_truthy(xar_proper_list_p(p1)) &&
    al_truthy(xar_proper_list_p(p2))) {
    if (xar_proper_list_len(p1) == xar_proper_list_len(p2)) {
      return xar_mnorm_disjoint_list_p(al_tail(p1), al_tail(p2), vars);
    } else {
      return true;
    }
  } else if ((al_truthy(xar_mnorm_seq_kind_p(p1, al_sym("list"))) &&
      al_truthy(xar_mnorm_seq_kind_p(p2, al_sym("vec")))) ||
    (al_truthy(xar_mnorm_seq_kind_p(p1, al_sym("vec"))) &&
      al_truthy(xar_mnorm_seq_kind_p(p2, al_sym("list"))))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Classifies a pattern as matching only lists (`cons`/`list`) or only vectors (`vec`), so the two never overlap.
[[nodiscard]] AlVal xar_mnorm_seq_kind_p(auto p, auto kind) {
  return al_and(
    al_is_pair(p),
    [&]() -> AlVal {
      return al_and(
        al_is_sym(al_head(p)),
        [&]() -> AlVal {
          return (al_eq(kind, al_sym("vec")) ? al_eq(al_head(p), al_sym("vec")) : (al_eq(al_head(p), al_sym("cons")) || al_eq(al_head(p), al_sym("list"))));
        }
      );
    }
  );
}

/// Tests whether some pair of corresponding sub-patterns is disjoint.
[[nodiscard]] AlVal xar_mnorm_disjoint_list_p(auto ps1, auto ps2, auto vars) {
  if ((!al_is_pair(ps1)) || (!al_is_pair(ps2))) {
    return nullptr;
  } else if (al_truthy(xar_mnorm_disjoint_p(al_head(ps1), al_head(ps2), vars))) {
    return true;
  } else {
    return xar_mnorm_disjoint_list_p(al_tail(ps1), al_tail(ps2), vars);
  }
}

/// Tests whether the alternatives of an `or` pattern are pairwise disjoint.
[[nodiscard]] AlVal xar_mnorm_alts_disjoint_p(auto alts, auto vars) {
  if (al_is_null(alts)) {
    return true;
  } else if (al_truthy(xar_mnorm_disjoint_all_p(al_head(alts), al_tail(alts), vars))) {
    return xar_mnorm_alts_disjoint_p(al_tail(alts), vars);
  } else {
    return nullptr;
  }
}

/// Tests whether an alternative is disjoint from every alternative in a list.
[[nodiscard]] AlVal xar_mnorm_disjoint_all_p(auto p, auto ps, auto vars) {
  if (al_is_null(ps)) {
    return true;
  } else if (al_truthy(xar_mnorm_disjoint_p(p, al_head(ps), vars))) {
    return xar_mnorm_disjoint_all_p(p, al_tail(ps), vars);
  } else {
    return nullptr;
  }
}

/// Finds a variable-binding `or` the target cannot render faithfully: a guarded overlapping one in
/// Rust/Erlang (they re-run the guard per alternative, while Alien runs it only on the first match).
[[nodiscard]] AlVal xar_mnorm_bad_or_p(auto pat, auto vars, auto lang, auto hasg) {
  if (!(al_is_pair(pat) && al_truthy(xar_proper_list_p(pat)) && al_is_sym(al_head(pat)))) {
    return nullptr;
  } else if (al_eq(al_head(pat), al_sym("quote")) || al_eq(al_head(pat), al_sym("__xa_vec_lit"))) {
    return nullptr;
  } else if (al_eq(al_head(pat), al_sym("or")) &&
    (al_len(xar_mnorm_alt_vars(pat, vars, AlMap{})) > int64_t{0}) &&
    al_truthy(hasg) &&
    (al_equal(lang, "rust") || al_equal(lang, "erl")) &&
    (!(al_truthy(xar_mnorm_alts_disjoint_p(al_tail(pat), vars))))) {
    return true;
  } else {
    return xar_mnorm_bad_or_list_p(al_tail(pat), vars, lang, hasg);
  }
}

/// Tests whether any sub-pattern contains an unsupported binding `or`.
[[nodiscard]] AlVal xar_mnorm_bad_or_list_p(auto pats, auto vars, auto lang, auto hasg) {
  if (!al_is_pair(pats)) {
    return nullptr;
  } else if (al_truthy(xar_mnorm_bad_or_p(al_head(pats), vars, lang, hasg))) {
    return true;
  } else {
    return xar_mnorm_bad_or_list_p(al_tail(pats), vars, lang, hasg);
  }
}

/// Normalizes and validates the clause patterns of a `match`/`recv-match` clause list (`:after` arms kept).
[[nodiscard]] AlVal xar_mnorm_clauses(auto cls, auto vars, auto lang, auto racc) {
  if (al_is_null(cls)) {
    return al_reverse(racc);
  } else if (!al_is_pair(cls)) {
    return xar_rev_append(racc, cls);
  } else if (!al_is_pair(al_head(cls))) {
    return xar_mnorm_clauses(al_tail(cls), vars, lang, al_cons(al_head(cls), racc));
  } else {
    const auto cl = al_head(cls);
    const auto pat = al_head(cl);
    const auto hasg = (al_is_pair(al_tail(cl)) &&
      al_is_sym(al_head(al_tail(cl))) &&
      (!al_is_null(al_head(al_tail(cl)))) &&
      al_equal(al_string_downcase(al_str(al_head(al_tail(cl)))), ":when"));
    if (al_is_pair(pat) &&
      al_is_sym(al_head(pat)) &&
      al_equal(al_string_downcase(al_str(al_head(pat))), ":after")) {
      return xar_mnorm_clauses(al_tail(cls), vars, lang, al_cons(cl, racc));
    } else if (al_is_sym(pat) && (!al_is_null(pat)) && al_equal(al_string_downcase(al_str(pat)), "else")) {
      return xar_mnorm_clauses(
        al_tail(cls),
        vars,
        lang,
        al_cons(al_cons(al_sym("_"), al_tail(cl)), racc)
      );
    } else {
      (void)(xar_mnorm_check_pat(pat, vars));
      if (al_truthy(xar_mnorm_bad_or_p(pat, vars, lang, hasg))) {
        throw std::runtime_error(al_str(al_cat("Match error: ", lang, " rendering does not support a guarded variable-binding or-pattern", " with overlapping alternatives")));
      }
      return xar_mnorm_clauses(al_tail(cls), vars, lang, al_cons(cl, racc));
    }
  }
}

/// Normalizes the clause patterns of one `match`/`recv-match` form.
[[nodiscard]] AlVal xar_mnorm_match_form(auto e, auto vars, auto lang) {
  if (al_eq(al_head(e), al_sym("recv-match"))) {
    return al_cons(al_head(e), xar_mnorm_clauses(al_tail(e), vars, lang, nullptr));
  } else if (al_is_pair(al_tail(e))) {
    return al_cons(al_head(e), al_cons(al_head(al_tail(e)), xar_mnorm_clauses(al_tail(al_tail(e)), vars, lang, nullptr)));
  } else {
    return e;
  }
}

/// Walk proper lists in depth-first order, retaining the original spine unless a descendant changed.
// local
[[nodiscard]] AlVal xar_mnorm_eval(auto e, AlMap vars, std::string lang, std::vector<std::vector<AlVal>> kstk) {
  if ((!al_is_pair(e)) ||
    (!al_truthy(xar_proper_list_p(e))) ||
    al_eq(al_head(e), al_sym("quote")) ||
    al_eq(al_head(e), al_sym("__xa_vec_lit")) ||
    al_eq(al_head(e), al_sym("quasiquote"))) {
    return xar_mnorm_cont(e, vars, lang, kstk);
  } else {
    const auto forms = al_if((al_eq(al_head(e), al_sym("match")) || al_eq(al_head(e), al_sym("recv-match"))), [&]() { return xar_mnorm_match_form(e, vars, lang); }, [&]() { return e; });
    return xar_mnorm_items(forms, forms, {}, vars, lang, kstk);
  }
}

/// Visit only compound children; atoms never need match normalization or a continuation frame.
// local
[[nodiscard]] AlVal xar_mnorm_items(auto forms, auto rest, std::vector<AlPair> edits, AlMap vars, std::string lang, std::vector<std::vector<AlVal>> kstk) {
  if (al_is_null(rest)) {
    return xar_mnorm_cont(
      al_if(al_list_empty(edits), [&]() { return forms; }, [&]() { return xar_mnorm_patch(forms, al_reverse(edits), {}); }),
      vars,
      lang,
      kstk
    );
  } else if (al_is_pair(al_head(rest))) {
    return xar_mnorm_eval(
      al_head(rest),
      vars,
      lang,
      al_cons(std::vector<AlVal>{forms, rest, edits}, kstk)
    );
  } else {
    return xar_mnorm_items(forms, al_tail(rest), edits, vars, lang, kstk);
  }
}

/// Record just the changed child and the identity of its original list cell.
// local
[[nodiscard]] AlVal xar_mnorm_cont(auto val, AlMap vars, std::string lang, std::vector<std::vector<AlVal>> kstk) {
  if (al_list_empty(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto cell = al_at_c<1>(fr);
    const auto edits = al_at_c<2>(fr);
    const auto next = al_if(al_eq(val, al_head(cell)), [&]() { return edits; }, [&]() { return al_cons(al_cons(cell, val), edits); });
    return xar_mnorm_items(al_at_c<0>(fr), al_tail(cell), next, vars, lang, al_tail(kstk));
  }
}

/// Rebuild through the last edited cell, sharing the untouched suffix with the input.
// local
[[nodiscard]] AlVal xar_mnorm_patch(auto forms, std::vector<AlPair> edits, std::vector<AlVal> acc) {
  if (al_list_empty(edits)) {
    return xar_rev_append(acc, forms);
  } else if (al_eq(forms, al_head(al_head(edits)))) {
    return xar_mnorm_patch(al_tail(forms), al_tail(edits), al_cons(al_tail(al_head(edits)), acc));
  } else {
    return xar_mnorm_patch(al_tail(forms), edits, al_cons(al_head(forms), acc));
  }
}

/// Zero-allocation check whether an AST subtree contains any unquoted `match` or `recv-match` form.
// local
[[nodiscard]] bool xar_mnorm_has_match_p(auto x) {
  if (!al_is_pair(x)) {
    return false;
  } else {
    const auto a = al_head(x);
    if (al_eq(a, al_sym("quote")) ||
      al_eq(a, al_sym("__xa_vec_lit")) ||
      al_eq(a, al_sym("quasiquote"))) {
      return false;
    } else if (al_eq(a, al_sym("match")) || al_eq(a, al_sym("recv-match"))) {
      return true;
    } else if (al_is_pair(a) && xar_mnorm_has_match_p(a)) {
      return true;
    } else {
      return xar_mnorm_has_match_p(al_tail(x));
    }
  }
}

/// Normalize top-level forms, running the continuation-passing rewriter only on forms containing `match`/`recv-match`.
// local
[[nodiscard]] AlVal xar_mnorm_top_loop(auto forms, auto vars, auto lang, auto acc, auto chg) {
  if (al_is_null(forms)) {
    if (al_truthy(chg)) {
      return al_reverse(acc);
    } else {
      return nullptr;
    }
  } else {
    const auto f = al_head(forms);
    const auto nf = al_if(xar_mnorm_has_match_p(f), [&]() { return xar_mnorm_eval(f, al_narrow<AlMap>(vars), al_narrow<std::string>(lang), {}); }, [&]() { return f; });
    return xar_mnorm_top_loop(
      al_tail(forms),
      vars,
      lang,
      al_cons(nf, acc),
      al_or(chg, [&]() -> AlVal { return (!(al_eq(nf, f))); })
    );
  }
}

/// Normalizes every match clause pattern of a program before rendering it in `lang`.
[[nodiscard]] AlVal xar_mnorm_forms(auto forms, auto lang) {
  if (!xar_mnorm_has_match_p(forms)) {
    return forms;
  } else {
    const auto vars = xar_mnorm_variants(forms, AlMap{});
    const auto res = xar_mnorm_top_loop(forms, vars, lang, nullptr, nullptr);
    if (al_is_null(res)) {
      return forms;
    } else {
      return res;
    }
  }
}

/// Return true when every byte in `s[i..end)` is a Python ASCII identifier character (`[A-Za-z0-9_]`).
[[nodiscard]] AlVal xar_py_ident_span_p(auto s, auto i, auto end) {
  if (i >= end) {
    return true;
  } else {
    const auto b = al_at(s, i);
    if (((b >= int64_t{97}) && (b <= int64_t{122})) ||
      ((b >= int64_t{65}) && (b <= int64_t{90})) ||
      ((b >= int64_t{48}) && (b <= int64_t{57})) ||
      (b == int64_t{95})) {
      return xar_py_ident_span_p(s, al_fx_add(i, int64_t{1}), end);
    } else {
      return nullptr;
    }
  }
}

/// Scan rendered Python lines for function parameter annotations (`def ...(...: ...):`) or top-level
/// annotated assignments (`ident: Type = ...`) that require `from __future__ import annotations`.
[[nodiscard]] AlVal xar_py_has_param_ann_loop(auto body, auto i, auto n) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto nl = al_bytes_find_byte(body, i, int64_t{10});
    const auto eol = al_if((nl < int64_t{0}), [&]() { return n; }, [&]() { return nl; });
    const auto llen = al_fx_sub(eol, i);
    if ((llen >= int64_t{6}) && al_string_eq_at(body, i, "def ")) {
      const auto lp = al_bytes_find_byte(body, al_fx_add(i, int64_t{4}), int64_t{40});
      if ((lp >= int64_t{0}) && (lp < eol)) {
        const auto col = al_string_find(body, ": ", al_fx_add(lp, int64_t{1}));
        if ((col >= int64_t{0}) && (col < eol)) {
          return true;
        } else {
          return xar_py_has_param_ann_loop(body, al_fx_add(eol, int64_t{1}), n);
        }
      } else {
        return xar_py_has_param_ann_loop(body, al_fx_add(eol, int64_t{1}), n);
      }
    } else if ((llen >= int64_t{6}) &&
      al_truthy([&]() -> AlVal {
        const auto c0 = al_at(body, i);
        return (((c0 >= int64_t{97}) && (c0 <= int64_t{122})) ||
          ((c0 >= int64_t{65}) && (c0 <= int64_t{90})) ||
          (c0 == int64_t{95}));
      }())) {
      const auto col = al_string_find(body, ": ", i);
      if ((col > i) &&
        (col < eol) &&
        al_truthy(xar_py_ident_span_p(body, i, col)) &&
        al_truthy([&]() -> AlVal {
          const auto eqp = al_string_find(body, " = ", al_fx_add(col, int64_t{2}));
          return ((eqp >= int64_t{0}) && (eqp < eol));
        }())) {
        return true;
      } else {
        return xar_py_has_param_ann_loop(body, al_fx_add(eol, int64_t{1}), n);
      }
    } else {
      return xar_py_has_param_ann_loop(body, al_fx_add(eol, int64_t{1}), n);
    }
  }
}

/// Detect whether rendered Python code references postponed annotations (`Any`, `Pid`, `Callable`,
/// type aliases, parameter/return annotations, or top-level annotated bindings) requiring
/// `from __future__ import annotations`.
[[nodiscard]] AlVal xar_py_needs_future_ann_p(auto body, auto stbl) {
  return al_or(
    al_has(stbl, "__has_type_alias"),
    [&]() -> AlVal {
      return al_or(
        xar_str_contains_p(body, "Callable["),
        [&]() -> AlVal {
          return al_or(
            xar_str_contains_p(body, "Future["),
            [&]() -> AlVal {
              return al_or(
                xar_str_contains_p(body, ": Any"),
                [&]() -> AlVal {
                  return al_or(
                    xar_str_contains_p(body, "-> Any"),
                    [&]() -> AlVal {
                      return al_or(
                        xar_str_contains_p(body, "[Any"),
                        [&]() -> AlVal {
                          return al_or(
                            xar_str_contains_p(body, ", Any"),
                            [&]() -> AlVal {
                              return al_or(
                                xar_str_contains_p(body, "Any |"),
                                [&]() -> AlVal {
                                  return al_or(
                                    xar_str_contains_p(body, ": Pid"),
                                    [&]() -> AlVal {
                                      return al_or(
                                        xar_str_contains_p(body, "-> Pid"),
                                        [&]() -> AlVal {
                                          return al_or(
                                            xar_str_contains_p(body, "[Pid"),
                                            [&]() -> AlVal {
                                              return al_or(
                                                xar_str_contains_p(body, ", Pid"),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    xar_str_contains_p(body, ") -> "),
                                                    [&]() -> AlVal {
                                                      return xar_py_has_param_ann_loop(body, int64_t{0}, al_len(body));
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

/// Full rendering pipeline: match normalization, then per target the Wave-T11 preparation, pre-scan,
/// injective mangling, PascalCase collision fix, TS import disambiguation, banner, body, minimal
/// `al_*` prelude, and UTF-8 byte escaping.
[[nodiscard]] AlVal xar_render_program_with_cases(auto forms0, auto lang, auto annotate, auto cases, auto docmap) {
  const auto forms = al_if(al_equal(lang, "compact"), [&]() { return forms0; }, [&]() { return xar_mnorm_forms(xar_ffi_cb_norm_forms(xar_t18_forms(forms0, lang)), lang); });
  return xar_render_program_dispatch(forms, lang, annotate, cases, docmap);
}

/// Dispatches a (normalized) program to the compact, Go, Erlang, C++20, Swift, Kotlin, or shared py/js/ts/rust renderer.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal, AlVal> xar_render_program_dispatch(auto forms, auto lang, auto annotate, auto cases, auto docmap) {
  if (al_equal(lang, "compact")) {
    return xar_render_compact(
      forms,
      "",
      al_if(al_truthy(annotate), [&]() { return al_put(AlMap{}, "annotate", true); }, [&]() { return AlMap{}; })
    );
  } else if (al_equal(lang, "go")) {
    return xar_render_go_program_full(forms, annotate, cases, docmap);
  } else if (al_equal(lang, "erl")) {
    return xar_render_erl_program_docs(forms, annotate, cases, docmap);
  } else if (al_equal(lang, "cpp")) {
    return xar_render_cpp_program_full(forms, annotate, cases, docmap);
  } else if (al_equal(lang, "swift")) {
    return xar_render_swift_program_full(forms, annotate, cases, docmap);
  } else if (al_equal(lang, "kotlin")) {
    return xar_render_kotlin_program_full(forms, annotate, cases, docmap);
  } else {
    const auto r = [&]() -> AlVal {
      // with-arena
      const auto [forms_2, info] = xar_t11_prepare(forms, lang);
      const auto stats = xar_prescan_with_cases(forms_2, cases);
      const auto stbl00 = xar_fix_pascal_collisions(al_put(al_at_c<7>(stats), al_cat("__kw_", lang), xar_build_mangle(forms_2, lang, al_at_c<7>(stats))));
      const auto stbl0 = xar_t11_stbl(stbl00, info, lang);
      const auto stbl1 = al_if(al_equal(lang, "ts"), [&]() { return xar_ts_prescan_imports(forms_2, stbl0); }, [&]() { return stbl0; });
      const auto stbl = al_if(al_equal(lang, "rust"), [&]() { return xar_t21_prescan_borfns(forms_2, stbl1, nullptr); }, [&]() { return stbl1; });
      const auto banner0 = xar_render_banner(stats, lang);
      const auto body = xar_render_top_loop_env(
        forms_2,
        stbl,
        lang,
        annotate,
        xar_env_seed_top_defs_in(forms_2, xar_env_empty_s(lang, stbl), stbl, lang),
        docmap,
        "t:",
        int64_t{0},
        nullptr
      );
      const auto banner1 = [&]() -> AlVal {
        if (al_equal(lang, "py") &&
          (!(al_truthy(xar_str_contains_p(banner0, "from __future__ import annotations")))) &&
          al_truthy(xar_py_needs_future_ann_p(body, stbl))) {
          return al_cat(banner0, "from __future__ import annotations\n");
        } else {
          return banner0;
        }
      }();
      const auto banner = al_if(al_equal(lang, "py"), [&]() { return al_cat(banner1, xar_t21_py_bor_imports(body)); }, [&]() { return banner1; });
      const auto prelude = al_cat(xar_t11_num_prelude(lang, stbl), xar_render_prelude(body, lang));
      const auto out = xar_fix_bytes(
        al_if((al_len(body) == int64_t{0}), [&]() { return banner; }, [&]() { return al_cat(banner, prelude, "\n", body); }),
        lang
      );
      return std::vector<AlVal>{
        out,
        al_at_c<0>(stats),
        al_at_c<1>(stats),
        al_at_c<2>(stats),
        xar_count_lines(out),
      };
    }();
    return std::make_tuple(al_at_c<0>(r), al_at_c<1>(r), al_at_c<2>(r), al_at_c<3>(r), al_at_c<4>(r));
  }
}

/// Render a parsed program while scanning raw source text first to preserve original type/variant
/// casing and positional docblocks across all rendered target languages.
[[nodiscard]] AlVal xar_render_program_src(auto src, auto forms, auto lang, auto annotate) {
  const auto docmap = al_if(al_equal(lang, "compact"), [&]() { return AlMap{}; }, [&]() { return xar_scan_docblocks(src); });
  return xar_render_program_with_cases(forms, lang, annotate, xar_scan_decl_cases(src), docmap);
}

/// Render a parsed program without raw source casing metadata.
[[nodiscard]] AlVal xar_render_program(auto forms, auto lang, auto annotate) {
  return xar_render_program_with_cases(forms, lang, annotate, AlMap{}, AlMap{});
}

