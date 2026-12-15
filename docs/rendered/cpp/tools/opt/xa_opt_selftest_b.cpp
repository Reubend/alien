// [Alien pure view (cpp) | 63 fns, 0 structs | 55 effectful]
// effects: sys-exec=20, spawn=2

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

template <typename M = void>
struct AlPid {
  int64_t id{};
  AlPid() = default;
  AlPid(int64_t v) : id(v) {}
  template <typename U, std::enable_if_t<!std::is_same_v<U, M> && (std::is_void_v<U> || std::is_void_v<M>), int> = 0>
  AlPid(const AlPid<U>& o) : id(o.id) {}
  operator int64_t() const { return id; }
  bool operator==(const AlPid&) const = default;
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
template <typename T> inline double al_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);
  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;
  else { (void)x; return 0.0; }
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
[[noreturn]] inline AlVal al_big_int(const char* s) { throw std::overflow_error(std::string("Alien integer literal ") + s + " exceeds the C++20 view's 64-bit range"); }
inline AlVal al_recv() { return nullptr; }
inline std::string al_format_sexp(const AlVal&) { return {}; }
template <typename C> inline std::string al_string_join(const C& xs, const std::string& sep) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; bool first = true;
    for (const auto& s : xs) { if (!first) out += sep; first = false; out += al_str(s); }
    return out;
  } else { (void)xs; (void)sep; return {}; }
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
inline AlVal al_monitor(const AlVal&) { return nullptr; }

[[nodiscard]] std::string xao_st_r3_live_cert(auto laws, std::string tmp_dir);
[[nodiscard]] bool xao_st_defer_kernel_check(std::string name, std::string lean_txt, std::vector<AlVal> certs);
[[nodiscard]] std::string xao_st_opt_e2e_lean_cert(auto laws, std::string tmp_dir);
[[nodiscard]] AlVal xao_st_t9a_type_validation(auto laws, auto tmp_dir, auto tp_a, auto ep_e);
[[nodiscard]] AlVal xao_st_t9a_ret_union(auto laws, auto tmp_dir);
[[nodiscard]] AlVal xao_st_t9a_params_purity(auto laws, auto tmp_dir, auto ep_e);
[[nodiscard]] AlVal xao_st_t9a_law_guards(auto laws, auto tmp_dir);
[[nodiscard]] AlVal xao_st_t9a_round_trip(auto laws, auto tmp_dir);
[[nodiscard]] AlVal xao_st_t9a_adversarial(auto laws, auto tmp_dir);
[[nodiscard]] AlVal xao_st_t9a_round2(auto laws, auto tmp_dir);
[[nodiscard]] AlVal xao_st_t9b_eparam_headers(auto laws, auto tmp_dir, auto certs, auto empty_sym);
[[nodiscard]] AlVal xao_st_t9b_eparam_decls(auto laws, auto tmp_dir, auto certs, auto tp_a, auto ep_e);
[[nodiscard]] AlVal xao_st_t9b_vec_lengths(auto laws, auto tmp_dir, auto certs, auto tp_a, auto ep_e);
[[nodiscard]] AlVal xao_st_t9b_ret_split(auto laws, auto tmp_dir, auto certs, auto ep_e);
[[nodiscard]] AlVal xao_st_t9b_e2e(auto laws, auto tmp_dir, auto certs);
[[nodiscard]] AlVal xao_st_t9b_adversarial(auto laws, auto tmp_dir, auto certs);
[[nodiscard]] AlVal xao_st_t9b_f4_imported_types(auto laws, auto tmp_dir, auto certs);
[[nodiscard]] AlVal xao_st_t9c_generic_headers(auto laws, auto tmp_dir, auto empty_sym);
[[nodiscard]] AlVal xao_st_t9c_macro_guard_impl(auto laws, auto tmp_dir);
[[nodiscard]] AlVal xao_st_t9c_parallel_parity(auto laws, auto tmp_dir);
[[nodiscard]] AlVal xao_st_test_t11_types(auto laws);
[[nodiscard]] AlVal xao_st_test_t11_laws(auto laws);
[[nodiscard]] AlVal xao_st_test_t11_taint(auto laws);
[[nodiscard]] AlVal xao_st_test_t11_decl_taint(auto laws);
[[nodiscard]] AlVal xao_st_test_t11_traits(auto laws, auto tmp_dir);
[[nodiscard]] std::vector<std::string> xao_st_rep_list(std::string s, int64_t n, std::vector<std::string> acc);
[[nodiscard]] bool xao_st_deep_and_wide_ast(auto laws);

/// Self-test review round 3: the declared-return root exception (cancel-demo in plain and Lean-cert mode, no exception
/// without a plain matching return type or below the root), trivial dropped if branches, and the run_verify live module.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xao_st_test_r3_root(auto laws, auto tmp_dir, auto certs) {
  const auto cd_src = "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))";
  const auto cd_exp = sexp(
    sexp(
      al_sym("def"),
      al_sym("cancel-demo"),
      sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
      al_sym("->"),
      al_sym("i64"),
      al_sym("x")
    )
  );
  const auto cd_p = xao_parse_program(cd_src);
  const auto cd_lean_ok = al_and(
    al_head(cd_p),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto [of, sv, cr] = xao_optimize_program_guarded(
          al_tail(cd_p),
          laws,
          int64_t{4},
          int64_t{250},
          true,
          tmp_dir
        );
        return al_and(
          al_equal(of, cd_exp),
          [&]() -> AlVal {
            return al_and(
              (al_at_c<1>(sv) == int64_t{1}),
              [&]() -> AlVal {
                return al_and(
                  (al_at_c<2>(sv) == int64_t{1}),
                  [&]() -> AlVal {
                    return xao_str_contains_p(xao_emit_lean_proof_text(cr, laws), "theorem opt_cancel_demo_sound");
                  }
                );
              }
            );
          }
        );
      }();
    }
  );
  const auto oc_lean = xao_st_r3_live_cert(laws, al_narrow<std::string>(tmp_dir));
  const auto oc_thm_ok = al_and(
    xao_str_contains_p(oc_lean, "theorem opt_cert_laws_certified"),
    [&]() -> AlVal {
      return al_and(
        xao_str_contains_p(oc_lean, "theorem opt_cert_steps_certified"),
        [&]() -> AlVal {
          return al_and(
            xao_str_contains_p(oc_lean, "theorem opt_factor_demo_sound"),
            [&]() -> AlVal {
              return al_and(
                xao_str_contains_p(oc_lean, "theorem opt_cancel_demo_sound"),
                [&]() -> AlVal {
                  return al_and(
                    xao_str_contains_p(oc_lean, "theorem opt_strength_demo_sound"),
                    [&]() -> AlVal {
                      return al_and(
                        xao_str_contains_p(oc_lean, "theorem opt_dead_branch_demo_sound"),
                        [&]() -> AlVal {
                          return al_and(
                            xao_str_contains_p(oc_lean, "theorem opt_let_demo_sound"),
                            [&]() -> AlVal {
                              return al_and(
                                xao_str_contains_p(oc_lean, "theorem opt_strict_let_demo_sound"),
                                [&]() -> AlVal {
                                  return xao_str_contains_p(oc_lean, "(by exact isFixRes_evalFxShl _ _)");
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
  const auto iv = al_put(al_put(AlMap{}, al_sym("x"), al_sym("fix")), al_sym("y"), al_sym("fix"));
  const auto lm = xao_build_law_map(laws);
  const auto st1 = al_list(
    al_list(
      sexp(al_sym("-"), sexp(al_sym("+"), al_sym("x"), al_sym("y")), al_sym("y")),
      al_sym("x"),
      al_sym("sub-add-cancel"),
      al_sym("fwd")
    )
  );
  const auto st2 = al_list(
    al_list(
      sexp(al_sym("list"), sexp(al_sym("+"), al_sym("x"), int64_t{0})),
      sexp(al_sym("list"), al_sym("x")),
      al_sym("add-zero-r"),
      al_sym("fwd")
    )
  );
  const auto vk_ok = al_and(
    xao_verify_chain_loop_k(
      sexp(al_sym("-"), sexp(al_sym("+"), al_sym("x"), al_sym("y")), al_sym("y")),
      al_sym("x"),
      st1,
      lm,
      nullptr,
      AlMap{},
      iv,
      al_sym("i64")
    ),
    [&]() -> AlVal {
      return al_and(
        al_is_null(xao_verify_chain_loop_k(
          sexp(al_sym("-"), sexp(al_sym("+"), al_sym("x"), al_sym("y")), al_sym("y")),
          al_sym("x"),
          st1,
          lm,
          nullptr,
          AlMap{},
          iv,
          nullptr
        )),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xao_verify_chain_loop_k(
              sexp(al_sym("-"), sexp(al_sym("+"), al_sym("x"), al_sym("y")), al_sym("y")),
              al_sym("x"),
              st1,
              lm,
              nullptr,
              AlMap{},
              iv,
              al_sym("str")
            )),
            [&]() -> AlVal {
              return al_and(
                al_is_null(xao_verify_chain_loop_k(
                  sexp(al_sym("list"), sexp(al_sym("+"), al_sym("x"), int64_t{0})),
                  sexp(al_sym("list"), al_sym("x")),
                  st2,
                  lm,
                  nullptr,
                  AlMap{},
                  iv,
                  al_sym("i64")
                )),
                [&]() -> AlVal {
                  return al_and(
                    xao_verify_chain_loop_k(
                      sexp(al_sym("+"), int64_t{1}, int64_t{2}),
                      int64_t{3},
                      al_list(
                        al_list(
                          sexp(al_sym("+"), int64_t{1}, int64_t{2}),
                          int64_t{3},
                          al_sym("const-fold"),
                          al_sym("fwd")
                        )
                      ),
                      lm,
                      nullptr,
                      AlMap{},
                      iv,
                      al_sym("i64")
                    ),
                    [&]() -> AlVal {
                      return al_is_null(xao_verify_chain_loop_k(
                        sexp(al_sym("+"), int64_t{1}, int64_t{2}),
                        int64_t{3},
                        al_list(
                          al_list(
                            sexp(al_sym("+"), int64_t{1}, int64_t{2}),
                            int64_t{3},
                            al_sym("const-fold"),
                            al_sym("fwd")
                          )
                        ),
                        lm,
                        nullptr,
                        AlMap{},
                        iv,
                        al_sym("str")
                      ));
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
  return xao_all_pass(
    xao_st_check_guarded("r3-root-cancel-demo", cd_src, cd_exp, int64_t{1}, tmp_dir, laws),
    xao_st_report(
      "r3-root-cancel-demo-lean",
      cd_lean_ok,
      "cancel-demo rewritten and certified (opt_cancel_demo_sound) in Lean-cert mode"
    ),
    xao_st_kept_guarded_list(
      al_list(
        al_cons("r3-root-no-return-type", "(def cancel-demo ((x i64) (y i64)) (- (+ x y) y))"),
        al_cons("r3-root-mismatched-type", "(def cancel-demo ((x i64) (y i64)) -> str (- (+ x y) y))")
      ),
      tmp_dir,
      laws
    ),
    xao_st_kept_guarded(
      "r3-root-excluded-defs",
      al_cat("(def f1 ((x i64) (y i64)) -> i64 1 (- (+ x y) y)) (def (f2 a) ((x i64) (y i64) (z a)) -> i64 (- (+ x y) y))", " (def f3 ((x i64) (y i64)) -> i64 (ensures (> result 0)) (- (+ x y) y))", " (def f4 ((x i64) (y i64)) -> (i64 (> result 0)) (- (+ x y) y)) (def f5 ((x i64) (y i64)) -> bool (- (+ x y) y))"),
      tmp_dir,
      laws
    ),
    xao_st_check_guarded(
      "r3-root-forms",
      al_cat("(def a () -> i64 (+ 1 2)) (def b ((x i64)) -> i64 (car (cons x 0))) (def c () -> string (and t \"s\"))", " (def e () -> symbol (car (cons (quote q) 0))) (def g ((x i64)) -> fixnum (* x 1))"),
      sexp(
        sexp(al_sym("def"), al_sym("a"), nullptr, al_sym("->"), al_sym("i64"), int64_t{3}),
        sexp(
          al_sym("def"),
          al_sym("b"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          al_sym("x")
        ),
        sexp(al_sym("def"), al_sym("c"), nullptr, al_sym("->"), al_sym("string"), "s"),
        sexp(
          al_sym("def"),
          al_sym("e"),
          nullptr,
          al_sym("->"),
          al_sym("symbol"),
          sexp(al_sym("quote"), al_sym("q"))
        ),
        sexp(
          al_sym("def"),
          al_sym("g"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("fixnum"),
          al_sym("x")
        )
      ),
      int64_t{5},
      tmp_dir,
      laws
    ),
    xao_st_check_text(
      "r3-root-float",
      "(def d () -> float (or nil 1.5)) (def k () -> f64 (+ 1.5 0))",
      "(def d nil -> float 1.5)\n\n(def k nil -> f64 (+ 1.5 0))\n",
      laws
    ),
    xao_st_kept_guarded(
      "r3-root-kept-cases",
      al_cat("(def a () (+ 1 2)) (def b () -> str (+ 1 2)) (def c ((x i64) (y i64)) -> i64 (car (cons x (fx+ y 1))))", " (def d ((x i64)) -> i64 (if t x \"s\")) (def e ((x i64) (c bool)) -> i64 (if c (+ x 0) x))", " (def f ((x i64)) -> i64 (list (+ x 0))) (def g () -> i64 (car (cons 1 undefined-var)))"),
      tmp_dir,
      laws
    ),
    xao_st_report(
      "r3-root-verifier",
      vk_ok,
      "root narrowing and generic folds verify only on the whole expression with the declared class; nested narrowing never"
    ),
    xao_st_kept_guarded(
      "r3-if-drop-trivial",
      "(def f () (if t 1 (fx+ undefined 1))) (def g ((x i64)) (if nil (fx+ x 1) 5))",
      tmp_dir,
      laws
    ),
    xao_st_report(
      "r3-live-module-8-theorems",
      oc_thm_ok,
      "run_verify live module: rewritten=6 verified=6 with all 8 required theorems and a direct fx closure guard"
    ),
    [&]() -> AlVal {
      if (al_len(oc_lean) == int64_t{0}) {
        return xao_st_report("r3-live-module-lean-kernel", nullptr, "no certificate emitted");
      } else {
        return xao_st_defer_kernel_check(
          "r3-live-module-lean-kernel",
          oc_lean,
          al_narrow<std::vector<AlVal>>(certs)
        );
      }
    }()
  );
}

/// Locate a trusted Lean 4 executable like alien-verify does (PATH hit, else an owner-verified ~/.local or ~/.elan
/// install); nil when absent.
// effects: (!fs-ro !exec)
[[nodiscard]] AlVal xao_st_probe_lean() {
  const auto sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ?\?\?\?\?\?\?\?w*) return 1;; ?\?\?\?\?w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) ;; *) p=;; esac; if [ -n \"$p\" ] && [ -f \"$p\" ] && [ -x \"$p\" ]; then printf %s \"$p\"; else nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf %s \"$c\"; break; fi; done ;; esac ;; esac; fi";
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd), "");
  const auto out = al_nth(int64_t{1}, ex);
  if ((al_len(out) > int64_t{0}) &&
    (al_at_c<0>(out) == int64_t{47}) &&
    al_truthy(xao_executable_p(out))) {
    return out;
  } else {
    return nullptr;
  }
}

/// bench/verify/alien_opt_rules.lean of the checkout this binary was built in, or nil.
// effects: (!fs-ro !exec)
[[nodiscard]] AlVal xao_st_rules_file() {
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", "exec /usr/bin/readlink -n -- \"/proc/$PPID/exe\""), "");
  const auto path = al_nth(int64_t{1}, ex);
  const auto cand = [&]() -> AlVal {
    if ((al_head(ex) == int64_t{0}) &&
      (al_len(path) > int64_t{0}) &&
      (al_at_c<0>(path) == int64_t{47})) {
      return xao_path_join(xao_dirname(xao_dirname(path)), "bench/verify/alien_opt_rules.lean");
    } else {
      return nullptr;
    }
  }();
  if ((!al_is_null(cand)) && al_truthy(xao_regular_file_p(cand))) {
    return cand;
  } else {
    return nullptr;
  }
}

/// Compile the trusted rule module once in private self-test scratch; never reuse a persistent .olean. The module is
/// the critical path of the self-test, so Lean elaborates its independent declarations on 4 threads.
// local
// effects: (!fs !exec)
[[nodiscard]] std::vector<AlVal> xao_st_prepare_lean(std::string tmp_dir) {
  const auto lean = xao_st_probe_lean();
  const auto rules = xao_st_rules_file();
  if (al_is_null(lean)) {
    return std::vector<AlVal>{al_sym("skip"), "lean not found"};
  } else if (al_is_null(rules)) {
    return std::vector<AlVal>{al_sym("skip"), "bench/verify/alien_opt_rules.lean not found"};
  } else {
    const auto rl = xao_path_join(tmp_dir, "alien_opt_rules.lean");
    [[maybe_unused]] const auto _w = al_write_file(rl, al_read_file(rules));
    const auto r = al_sys_exec(al_list(
      lean,
      "-j",
      "4",
      "-R",
      tmp_dir,
      "-o",
      xao_path_join(tmp_dir, "alien_opt_rules.olean"),
      rl
    ), "");
    const auto diag = al_cat(al_nth(int64_t{1}, r), al_nth(int64_t{2}, r));
    if ((al_head(r) == int64_t{0}) && (!(al_truthy(xao_str_contains_p(diag, "sorry"))))) {
      return std::vector<AlVal>{al_sym("ok"), lean};
    } else {
      return std::vector<AlVal>{
        al_sym("fail"),
        al_cat("Lean rule module: ", al_str(al_head(r)), " ", diag),
      };
    }
  }
}

/// Lean certificate of the run_verify live module (xao-st-test-r3-root) in Lean-certificate mode, or "" unless all six
/// defs were rewritten and verified.
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::string xao_st_r3_live_cert(auto laws, std::string tmp_dir) {
  const auto oc_p = xao_parse_program(al_cat("(def factor-demo ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))\n", "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n", "(def strength-demo ((x i64)) -> i64 (fx* x 8))\n", "(def dead-branch-demo ((c bool) (x i64) (y i64)) -> i64 (+ (if t x y) (if c y y)))\n", "(def let-demo ((x i64) (y i64)) -> i64 (let* ((a (+ x 0)) (b (fx* a 4))) (- (+ b y) y)))\n", "(def strict-let-demo (x) (let ((a (car x))) (if a 1 1)))\n"));
  if (al_truthy(al_head(oc_p))) {
    const auto [_of, sv, cr] = xao_optimize_program_guarded(
      al_tail(oc_p),
      laws,
      int64_t{4},
      int64_t{250},
      true,
      tmp_dir
    );
    if ((al_at_c<1>(sv) == int64_t{6}) && (al_at_c<2>(sv) == int64_t{6})) {
      return xao_emit_lean_proof_text(cr, laws);
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/// Lean certificate of the T9B F2 router-let program (xao-st-test-t9b), or "" unless it rewrote exactly as expected.
// local
[[nodiscard]] std::string xao_st_t9b_f2_cert(auto laws) {
  const auto f2_p = xao_parse_program(al_cat("(struct (Router !e) (h (fn (i64) i64 !e)))\n", "(def (f !e) ((r (Router !e)) (n i64)) -> i64 !e (fx* (let (((w (Router !e)) r)) n) 8))\n"));
  if (al_truthy(al_head(f2_p))) {
    const auto [of, sv, cr] = xao_optimize_program_cert_ex(al_tail(f2_p), laws, int64_t{4}, int64_t{250}, true);
    if (al_equal(of, sexp(
        sexp(
          al_sym("struct"),
          sexp(al_sym("router"), al_sym("!e")),
          sexp(al_sym("h"), sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e")))
        ),
        sexp(
          al_sym("def"),
          sexp(al_sym("f"), al_sym("!e")),
          sexp(
            sexp(al_sym("r"), sexp(al_sym("router"), al_sym("!e"))),
            sexp(al_sym("n"), al_sym("i64"))
          ),
          al_sym("->"),
          al_sym("i64"),
          al_sym("!e"),
          sexp(
            al_sym("fxshl"),
            sexp(
              al_sym("let"),
              sexp(sexp(sexp(al_sym("w"), sexp(al_sym("router"), al_sym("!e"))), al_sym("r"))),
              al_sym("n")
            ),
            int64_t{3}
          )
        )
      )) &&
      (al_at_c<1>(sv) == int64_t{1}) &&
      (al_at_c<2>(sv) == int64_t{1})) {
      return xao_emit_lean_proof_text(cr, laws);
    } else {
      return "";
    }
  } else {
    return "";
  }
}

/// The (name . certificate) list the background Lean chain kernel-checks, in reporting order.
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::vector<AlVal> xao_st_kernel_certs(auto laws, std::string tmp_dir) {
  return std::vector<AlVal>{
    al_cons("r3-live-module-lean-kernel", xao_st_r3_live_cert(laws, tmp_dir)),
    al_cons("opt-e2e-lean-kernel", xao_st_opt_e2e_lean_cert(laws, tmp_dir)),
    al_cons("t9b-f2-lean-kernel-router-let", xao_st_t9b_f2_cert(laws)),
  };
}

/// Certificate queued under name, or nil.
// local
[[nodiscard]] AlVal xao_st_cert_text(std::string name, std::vector<AlVal> certs) {
  if (al_list_empty(certs)) {
    return nullptr;
  } else if (al_equal(al_head(al_head(certs)), name)) {
    return al_tail(al_head(certs));
  } else {
    return xao_st_cert_text(name, al_tail(certs));
  }
}

/// A kernel check runs in the background Lean chain and is reported after the last test; at the test's own position
/// only confirm that the certificate it built is exactly the one queued for checking.
// local
// effects: !io
[[nodiscard]] bool xao_st_defer_kernel_check(std::string name, std::string lean_txt, std::vector<AlVal> certs) {
  if (al_equal(xao_st_cert_text(name, certs), lean_txt)) {
    return true;
  } else {
    return al_truthy(xao_st_report(
      name,
      nullptr,
      "certificate differs from the one queued for the kernel check"
    ));
  }
}

/// Kernel-check worker actor: write one certificate and check it against the compiled rules (LEAN_PATH = scratch),
/// replying (cert name (rc out err)) to parent; a raised error replies rc -1.
// effects: (!actors !fs !exec !try)
[[nodiscard]] AlVal xao_st_cert_worker(auto parent, std::string name, std::string lean, std::string tmp_dir, std::string txt) {
  const auto cp = xao_path_join(tmp_dir, al_cat(name, ".lean"));
  const auto r = al_try([=]() -> AlVal {
    (void)(al_write_file(cp, txt));
    return al_sys_exec(al_list("/bin/sh", "-c", "LEAN_PATH=\"$1\" exec \"$2\" \"$3\"", "sh", tmp_dir, lean, cp), "");
  });
  return al_send(parent, al_list(
    al_sym("cert"),
    name,
    al_if(al_eq(al_at_c<0>(r), al_sym("ok")), [&]() { return al_at_c<1>(r); }, [&]() { return al_list(int64_t{-1}, "", al_cat("kernel check raised: ", al_str(al_at_c<1>(r)))); })
  ));
}

/// Spawn and monitor one kernel-check worker per nonempty certificate; returns the pid -> name map.
// local
// effects: (!actors !fs !exec !try)
[[nodiscard]] AlVal xao_st_spawn_cert_workers(std::string lean, std::string tmp_dir, std::vector<AlVal> certs, auto pids) {
  if (al_list_empty(certs)) {
    return pids;
  } else {
    const auto c = al_head(certs);
    if (al_len(al_tail(c)) == int64_t{0}) {
      return xao_st_spawn_cert_workers(lean, tmp_dir, al_tail(certs), pids);
    } else {
      const auto pid = al_spawn(xao_st_cert_worker, al_list(al_self(), al_head(c), lean, tmp_dir, al_tail(c)));
      (void)(al_monitor(pid));
      return xao_st_spawn_cert_workers(lean, tmp_dir, al_tail(certs), al_put(pids, pid, al_head(c)));
    }
  }
}

/// Collect n worker replies into a name -> (rc out err) map; a worker that dies first counts as a failed check, and
/// the normal-exit notices are ignored.
// local
// effects: (!actors)
[[nodiscard]] AlVal xao_st_collect_certs(auto pids, auto results, int64_t n) {
  if (n <= int64_t{0}) {
    return results;
  } else {
    const auto msg = al_recv();
    if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("cert"))) {
      return xao_st_collect_certs(
        pids,
        al_put(results, al_nth(int64_t{1}, msg), al_nth(int64_t{2}, msg)),
        al_fx_sub(n, int64_t{1})
      );
    } else if (al_is_pair(msg) &&
      al_eq(al_head(msg), al_sym("down")) &&
      al_has(pids, al_nth(int64_t{1}, msg)) &&
      (!(al_eq(al_nth(int64_t{2}, msg), al_sym("normal")))) &&
      (!(al_has(results, al_get(pids, al_nth(int64_t{1}, msg)))))) {
      return xao_st_collect_certs(
        pids,
        al_put(results, al_get(pids, al_nth(int64_t{1}, msg)), al_list(int64_t{-1}, "", "kernel check worker crashed")),
        al_fx_sub(n, int64_t{1})
      );
    } else {
      return xao_st_collect_certs(pids, results, n);
    }
  }
}

/// Background half of the self-test, started before the first test: compile the trusted rule module once, then
/// kernel-check every queued certificate concurrently against it. Replies (lean-chain rules-result results) to parent.
// effects: (!actors !fs !exec !try)
[[nodiscard]] AlVal xao_st_lean_chain(auto parent, std::string tmp_dir, std::vector<AlVal> certs) {
  const auto rr = xao_st_prepare_lean(tmp_dir);
  const auto res = [&]() -> AlVal {
    if (al_eq(al_at_c<0>(rr), al_sym("ok"))) {
      const auto pids = xao_st_spawn_cert_workers(al_at_c<1>(rr), tmp_dir, certs, AlMap{});
      return xao_st_collect_certs(pids, AlMap{}, al_len(pids));
    } else {
      return AlMap{};
    }
  }();
  return al_send(parent, al_list(al_sym("lean-chain"), rr, res));
}

/// Start the background Lean chain under a monitor; returns its pid.
// local
// effects: (!actors !fs !exec !try)
[[nodiscard]] AlVal xao_st_start_lean_chain(std::string tmp_dir, std::vector<AlVal> certs) {
  const auto pid = al_spawn(xao_st_lean_chain, al_list(al_self(), tmp_dir, certs));
  (void)(al_monitor(pid));
  return pid;
}

/// Wait for the background Lean chain; a chain that dies first is reported as a failed rule-module build.
// local
// effects: !actors
[[nodiscard]] std::vector<AlVal> xao_st_await_lean_chain(auto pid) {
  const auto msg = al_recv();
  if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("lean-chain"))) {
    return std::vector<AlVal>{al_nth(int64_t{1}, msg), al_nth(int64_t{2}, msg)};
  } else if (al_is_pair(msg) &&
    al_eq(al_head(msg), al_sym("down")) &&
    al_equal(al_nth(int64_t{1}, msg), pid)) {
    return std::vector<AlVal>{
      std::vector<AlVal>{
        al_sym("fail"),
        al_cat("Lean chain died: ", al_str(al_nth(int64_t{2}, msg))),
      },
      AlMap{},
    };
  } else {
    return xao_st_await_lean_chain(pid);
  }
}

/// Report the kernel checks in queue order like the inline checks did: SKIP without lean or rules, the build failure
/// for every check when the rule module failed, else exit 0 with no sorry for each nonempty certificate.
// local
// effects: !io
[[nodiscard]] bool xao_st_report_kernel_certs(std::vector<AlVal> certs, std::vector<AlVal> rr, auto results, bool acc) {
  if (al_list_empty(certs)) {
    return acc;
  } else {
    const auto name = al_head(al_head(certs));
    const auto txt = al_tail(al_head(certs));
    const auto status = al_at_c<0>(rr);
    const auto detail = al_at_c<1>(rr);
    const auto ok = [&]() -> AlVal {
      if (al_eq(status, al_sym("skip"))) {
        (void)(al_print(al_cat("[SKIP] ", name, ": ", detail)));
        return true;
      } else if (!(al_eq(status, al_sym("ok")))) {
        return xao_st_report(name, nullptr, detail);
      } else if (al_len(txt) == int64_t{0}) {
        return xao_st_report(name, nullptr, "no certificate emitted");
      } else {
        const auto r = al_map_get_or(results, name, al_list(int64_t{-1}, "", "missing kernel check result"));
        const auto diag = al_cat(al_nth(int64_t{1}, r), al_nth(int64_t{2}, r));
        const auto pass = ((al_head(r) == int64_t{0}) && (!(al_truthy(xao_str_contains_p(diag, "sorry")))));
        return xao_st_report(
          name,
          pass,
          al_if(al_truthy(pass), [&]() { return "Lean-mode certificate kernel-checked (exit 0, no sorry)"; }, [&]() { return al_cat("lean exit ", al_str(al_head(r)), " ", al_if((al_len(diag) < int64_t{300}), [&]() { return diag; }, [&]() { return al_sub(diag, int64_t{0}, int64_t{300}); })); })
        );
      }
    }();
    return xao_st_report_kernel_certs(al_tail(certs), rr, results, (acc && al_truthy(ok)));
  }
}

/// Join the background Lean chain after the last test and report its kernel checks.
// local
// effects: (!io !actors)
[[nodiscard]] bool xao_st_finish_lean_chain(auto pid, std::vector<AlVal> certs) {
  const auto r = xao_st_await_lean_chain(pid);
  return xao_st_report_kernel_certs(certs, al_at_c<0>(r), al_at_c<1>(r), true);
}

/// Source of the Lean-certificate-mode e2e parity program (xao-st-test-opt-e2e-lean): four certified rewrites and
/// three type-narrowing cases that must get no theorem.
// local
[[nodiscard]] std::string xao_st_opt_e2e_lean_src() {
  return al_cat("(def fold ((x i64)) -> i64 (fx+ (fx* x 8) (fx+ 2 3)))\n", "(def dead ((x i64) (y i64)) -> i64 (if t (fx+ x 0) y))\n", "(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n", "(def fold3 () -> i64 (+ 1 2))\n", "(def n1 ((c bool)) (if c (+ (if t t 0) 1) 7))\n", "(def n2 (c) (if c (string-length (car (cons 5 0))) 7))\n", "(def n3 (c (y i64)) (if c (string-length (+ y 0)) 7))\n", "(def main () (list (fold 5) (dead 1 2) (cancel-demo 3 4) (fold3) (n1 nil) (n2 nil) (n3 nil 2)))\n");
}

/// Lean certificate of the e2e parity program in Lean-certificate mode ("" when it does not parse).
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::string xao_st_opt_e2e_lean_cert(auto laws, std::string tmp_dir) {
  const auto pres = xao_parse_program(xao_st_opt_e2e_lean_src());
  if (al_is_null(al_head(pres))) {
    return "";
  } else {
    const auto [_of, _sv, cr] = xao_optimize_program_guarded(
      al_tail(pres),
      laws,
      int64_t{4},
      int64_t{250},
      true,
      tmp_dir
    );
    return xao_emit_lean_proof_text(cr, laws);
  }
}

/// E2E parity in Lean-certificate mode: the cert-mode output compiles and runs like the original, the type-narrowing
/// cases get no theorem, and the certificate kernel-checks with lean when it is installed (in the background chain).
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xao_st_test_opt_e2e_lean(auto laws, auto tmp_dir, auto certs) {
  const auto comp = xao_resolve_compiler();
  if (al_is_null(comp)) {
    return xao_st_report("opt-e2e-lean-parity", nullptr, "alien-compiler binary not found");
  } else {
    const auto src = xao_st_opt_e2e_lean_src();
    const auto pres = xao_parse_program(src);
    if (al_is_null(al_head(pres))) {
      return xao_st_report("opt-e2e-lean-parity", nullptr, al_tail(pres));
    } else {
      const auto [oforms, sv, cr] = xao_optimize_program_guarded(
        al_tail(pres),
        laws,
        int64_t{4},
        int64_t{250},
        true,
        tmp_dir
      );
      const auto lean_txt = xao_emit_lean_proof_text(cr, laws);
      const auto sp = xao_path_join(tmp_dir, "lean-e2e-orig.aln");
      const auto op = xao_path_join(tmp_dir, "lean-e2e-opt.aln");
      const auto sb = xao_path_join(tmp_dir, "lean-e2e-orig.elf");
      const auto ob = xao_path_join(tmp_dir, "lean-e2e-opt.elf");
      [[maybe_unused]] const auto _w1 = al_write_file(sp, src);
      [[maybe_unused]] const auto _w2 = al_write_file(op, xao_format_out(oforms));
      const auto c1 = al_sys_exec(al_list(
        comp,
        "--call",
        "xa-compile-air-m4b-elf-packed",
        "--aln-file-arg",
        sp,
        "--out-elf",
        sb
      ), "");
      const auto c2 = al_sys_exec(al_list(
        comp,
        "--call",
        "xa-compile-air-m4b-elf-packed",
        "--aln-file-arg",
        op,
        "--out-elf",
        ob
      ), "");
      const auto r1 = al_if((al_head(c1) == int64_t{0}), [&]() { return al_sys_exec(al_list(sb, "--call", "main"), ""); }, [&]() { return al_list(int64_t{1}, ""); });
      const auto r2 = al_if((al_head(c2) == int64_t{0}), [&]() { return al_sys_exec(al_list(ob, "--call", "main"), ""); }, [&]() { return al_list(int64_t{1}, ""); });
      const auto par = ((al_head(c1) == int64_t{0}) &&
        (al_head(c2) == int64_t{0}) &&
        (al_head(r1) == int64_t{0}) &&
        (al_head(r2) == int64_t{0}) &&
        al_equal(al_nth(int64_t{1}, r1), al_nth(int64_t{1}, r2)));
      const auto thm = al_and(
        xao_str_contains_p(lean_txt, "theorem opt_fold_sound"),
        [&]() -> AlVal {
          return al_and(
            xao_str_contains_p(lean_txt, "theorem opt_dead_sound"),
            [&]() -> AlVal {
              return al_and(
                xao_str_contains_p(lean_txt, "theorem opt_cancel_demo_sound"),
                [&]() -> AlVal {
                  return al_and(
                    xao_str_contains_p(lean_txt, "theorem opt_fold3_sound"),
                    [&]() -> AlVal {
                      return ((!(al_truthy(xao_str_contains_p(lean_txt, "theorem opt_n1_sound")))) &&
                        (!(al_truthy(xao_str_contains_p(lean_txt, "theorem opt_n2_sound")))) &&
                        (!(al_truthy(xao_str_contains_p(lean_txt, "theorem opt_n3_sound")))));
                    }
                  );
                }
              );
            }
          );
        }
      );
      const auto ok = al_and(
        par,
        [&]() -> AlVal {
          return al_and(
            thm,
            [&]() -> AlVal {
              return ((al_at_c<1>(sv) == int64_t{4}) && (al_at_c<2>(sv) == int64_t{4}));
            }
          );
        }
      );
      return al_and(
        xao_st_report(
          "opt-e2e-lean-parity",
          ok,
          al_cat("cert-mode rewritten=", al_str(al_at_c<1>(sv)), " verified=", al_str(al_at_c<2>(sv)), (al_truthy(par) ? " parity=EXACT" : " parity=MISMATCH"), (al_truthy(thm) ? "" : " theorems=WRONG"))
        ),
        [&]() -> AlVal {
          return xao_st_defer_kernel_check(
            "opt-e2e-lean-kernel",
            lean_txt,
            al_narrow<std::vector<AlVal>>(certs)
          );
        }
      );
    }
  }
}

/// Compile both sides independently and wait for both exit codes before running either binary.
// local
// effects: !exec
[[nodiscard]] int64_t xao_st_compile_parity(std::string comp, std::string sp, std::string op, std::string sb, std::string ob) {
  return al_head(al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    al_cat("\"$1\" --call xa-compile-air-m4b-elf-packed --aln-file-arg \"$2\" --out-elf \"$4\" & orig=$!; ", "\"$1\" --call xa-compile-air-m4b-elf-packed --aln-file-arg \"$3\" --out-elf \"$5\"; opt_rc=$?; ", "wait \"$orig\" || exit 101; [ \"$opt_rc\" = 0 ] || exit 102"),
    "sh",
    comp,
    sp,
    op,
    sb,
    ob
  ), ""));
}

/// E2E parity for one program: compile both versions, then require identical run exit codes and output.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xao_st_e2e_pair(auto comp, auto tmp_dir, auto tag, auto src, auto laws) {
  const auto pres = xao_parse_program(src);
  if (al_is_null(al_head(pres))) {
    return al_cons(nullptr, al_cat(tag, ": ", al_tail(pres)));
  } else {
    const auto [oforms, sv, _cr] = xao_optimize_program_guarded(
      al_tail(pres),
      laws,
      int64_t{4},
      int64_t{250},
      nullptr,
      tmp_dir
    );
    const auto sp = xao_path_join(tmp_dir, al_cat(tag, "-orig.aln"));
    const auto op = xao_path_join(tmp_dir, al_cat(tag, "-opt.aln"));
    const auto sb = xao_path_join(tmp_dir, al_cat(tag, "-orig.elf"));
    const auto ob = xao_path_join(tmp_dir, al_cat(tag, "-opt.elf"));
    [[maybe_unused]] const auto _w1 = al_write_file(sp, src);
    [[maybe_unused]] const auto _w2 = al_write_file(op, xao_format_out(oforms));
    const auto rc = xao_st_compile_parity(al_narrow<std::string>(comp), sp, op, sb, ob);
    if (rc == int64_t{101}) {
      return al_cons(nullptr, al_cat(tag, ": original failed to compile"));
    } else if (!(rc == int64_t{0})) {
      return al_cons(nullptr, al_cat(tag, ": optimized output or compile driver failed (exit ", al_str(rc), ")"));
    } else {
      const auto r1 = al_sys_exec(al_list(sb, "--call", "main"), "");
      const auto r2 = al_sys_exec(al_list(ob, "--call", "main"), "");
      if ((al_head(r1) == al_head(r2)) && al_equal(al_nth(int64_t{1}, r1), al_nth(int64_t{1}, r2))) {
        return al_cons(true, al_cat(tag, " rewritten=", al_str(al_at_c<1>(sv))));
      } else {
        return al_cons(nullptr, al_cat(tag, ": run mismatch ", al_str(al_head(r1)), "/", al_str(al_head(r2)), " ", al_format_sexp(al_nth(int64_t{1}, r1)), " vs ", al_format_sexp(al_nth(int64_t{1}, r2))));
      }
    }
  }
}

/// Run every e2e parity program, stopping at the first mismatch; returns (ok . detail).
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xao_st_e2e_pairs(auto comp, auto tmp_dir, auto items, auto laws) {
  if (al_is_null(items)) {
    return al_cons(true, "");
  } else {
    const auto r = xao_st_e2e_pair(comp, tmp_dir, al_head(al_head(items)), al_tail(al_head(items)), laws);
    if (al_truthy(al_head(r))) {
      return xao_st_e2e_pairs(comp, tmp_dir, al_tail(items), laws);
    } else {
      return r;
    }
  }
}

/// E2E parity for the OPT-1..9 and review-round reproducers: original and optimized programs behave identically when
/// compiled.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xao_st_test_opt_e2e(auto laws, auto tmp_dir) {
  const auto comp = xao_resolve_compiler();
  if (al_is_null(comp)) {
    return xao_st_report("opt-e2e-parity", nullptr, "alien-compiler binary not found");
  } else {
    const auto main_src = al_cat("(defmacro mym (x) (list (quote quote) x))\n", "(defmacro idm (x) x)\n", "(defmacro mylist (a . rest) `(list ,a ,@rest))\n", "(defmacro quote-it (x) (list (quote quote) x))\n", "(def requires (s) !io (print s) nil)\n", "(def o1a (and) ((if t and and) 10 20))\n", "(def o1b (if) ((if t if if) 10 20))\n", "(def o1c (progn) ((if t progn progn) 10 20))\n", "(def o1d (or) ((if t or or) 10 20))\n", "(def o1e (values) ((if t values values) 10 20))\n", "(def o1f (let) ((if t let let) 10 20))\n", "(def o1g (c) (if c ((if t (lambda (x) x) 0) 1 2) 7))\n", "(def o1i (if) ((car (cons if 0)) 10 20))\n", "(def o1h (c g h) ((if c (car (cons g 0)) h) 10 20))\n", "(def o2a () !io (if t (requires \"SIDE_EFFECT_RAN\") (requires \"SIDE_EFFECT_RAN\")) 42)\n", "(def o2b (->) (if t -> ->))\n", "(def o3a (:when) (match 1 (_ (if t :when :when) nil 42) (_ 99)))\n", "(def o3b (:when) !actors (progn (send (self) 1) (recv-match (_ (if t :when :when) nil 42) (_ 99))))\n", "(def o6a (k) (case k (quote (mym (fx+ 1 2))) (else 0)))\n", "(module A (export f) (def f (x) (idm (+ x 1))))\n", "(def __xao-kept (n) (+ n 100))\n", "(module B (export f) (def f (x) (__xao-kept 0)))\n", "(import B :as b)\n", "(def o8a (x) `(,x . 1))\n", "(def main () (!io !actors)\n", "  (list (o1a (lambda (a b) (+ a b))) (o1b (lambda (a b) (+ a b 30))) (o1c (lambda (a b) (+ a b)))\n", "        (o1d (lambda (a b) (+ a b))) (o1e (lambda (a b) (+ a b))) (o1f (lambda (a b) (+ a b)))\n", "        (o1g nil) (o1h t (lambda (a b) (- a b)) nil) (o1i (lambda (a b) (+ a b 30)))\n", "        (o2a) (o2b 5) (o3a 0) (o3b 0)\n", "        (o6a (quote quote)) (b/f 5) (o8a 42) (mylist 1 2 3) (quote-it (->>))))\n");
    const auto items = al_list(
      al_cons("o-main", main_src),
      al_cons("o-cap", "(def !io () (/ 1 0))\n(def f () (if t (!io) (!io)) 42)\n(def main () (f))\n"),
      al_cons("o-arrow", "(def f (-> i64) (if t -> ->) (i64 (/ 1 0)) 42)\n(def main () (f (lambda (x) x) 5))\n"),
      al_cons("o-arrow2", "(def f (-> i64 x) (if t -> ->) i64 x)\n(def main () (f 1 2 \"s\"))\n"),
      al_cons("o-strict", "(defmacro gen-fx () (quote (def fx* (a b) 999)))\n(gen-fx)\n(def f ((x i64)) -> i64 (fx* x 8))\n(def main () (f 42))\n"),
      al_cons("o-type", "(def type ((x i64)) -> i64 (fx* x 8))\n(def main () (type 42))\n"),
      al_cons("o-modens", al_cat("(def ensures (x) (+ x 1000))\n(module M (export f) (def ensures (x) (+ x 1)) (def f (x) (if t (ensures x) (ensures x))))\n", "(import M :as m)\n(def main () (m/f 5))\n")),
      al_cons("o-lambda", al_cat("(def apply2 ((g (fn (i64 i64) i64))) -> i64 (g 1 2))\n", "(def k (c) (let ((g (if t (lambda (x y) x) (lambda (x y) x)))) (g 1 2)))\n", "(def m (c) (let ((g (car (cons (lambda (x y) x) 0)))) (g 1 2)))\n", "(def h (c) (apply2 (if c (lambda (x y) x) (lambda (x y) x))))\n", "(def e (c) (let (((g (fn (i64 i64) i64)) (if t (lambda (x y) x) (lambda (x y) x)))) (g 1 2)))\n", "(def q (c) (funcall (car (cons (lambda (x y) x) 0)) 1 2))\n", "(def p (c) !try (xa-try (if c (lambda () 1) (lambda () 1))))\n", "(def main () !try (list (k nil) (m nil) (h nil) (e nil) (q nil) (p nil)))\n")),
      al_cons("o-dotted", al_cat("(defmacro car-of-pair (p) (list (quote quote) (car p)))\n", "(def f (t) (->> 1 t))\n", "(def g (x) (match x ((quote (1 . 2)) 42) (_ 0)))\n", "(def main () (list (car-of-pair (1 . 2)) (case (quote (1 . 2)) (((1 . 2)) 42) (else 0)) (f (lambda (x) (+ x 10))) (g (cons 1 2))))\n")),
      al_cons("r2-vec", al_cat("(data myadt (mk (x i64)))\n(struct box (x str))\n(def take-vec ((v (vec any))) -> i64 (len v))\n", "(def f1 () (take-vec (vec (if t (quote __pvec) (quote __pvec)) 1 2 3 4)))\n", "(def f2 () (take-vec (vec (if t (quote __struct_box) (quote __struct_box)) \"hi\")))\n", "(def f3 () (take-vec (vec (fx+ 4416359 1) 1)))\n", "(def main () (list (f1) (f2) (f3)))\n")),
      al_cons("r2-narrow-a", "(def f ((c bool)) (if c (+ (if t t 0) 1) 7))\n(def main () (f nil))\n"),
      al_cons("r2-narrow-b", "(def f ((c bool)) (if c (let ((tmp (if t t 0))) (let (((x i64) tmp)) (+ x 1))) 7))\n(def main () (f nil))\n"),
      al_cons("r2-narrow-c", al_cat("(def two ((x i64) (y i64)) -> i64 x)\n(def apply1 ((g (fn (i64) i64))) -> i64 (g 1))\n", "(def f (c) (if c (apply1 (if t two nil)) 7))\n(def main () (f nil))\n")),
      al_cons("r2-narrow-d", "(def apply1 ((x i64)) -> i64 (+ x 1))\n(def f (c) (if c (apply1 (car (cons \"bad\" 0))) 7))\n(def main () (f nil))\n"),
      al_cons("r2-narrow-e", "(def g ((x i64)) -> i64 x)\n(def f (c (x i64)) (if c ((if t (+ x 1) g) 1) 7))\n(def main () (f nil 5))\n"),
      al_cons("r2-narrow-arith", "(def f (c (y i64)) (if c (list (string-length (+ y 0)) (string-length (- 0 5))) 7))\n(def main () (f nil 2))\n"),
      al_cons("r3-root", al_cat("(def cancel-demo ((x i64) (y i64)) -> i64 (- (+ x y) y))\n", "(def fold3 () -> i64 (+ 1 2))\n(def cc ((x i64)) -> int (car (cons x 0)))\n", "(def ss () -> string (or nil \"s\"))\n(def apply-o ((g (fn (i64 i64) i64))) -> i64 (g 1 2))\n", "(def no-ret ((y i64)) (+ y 0))\n", "(def main () (list (cancel-demo 5 7) (fold3) (cc 9) (ss) (apply-o cancel-demo) (no-ret 4)))\n")),
      al_cons("r3-root-untyped", al_cat("(def h ((x i64) (y i64)) -> i64 (- (+ x y) y))\n", "(def mism ((x i64) (y i64)) -> str (- (+ x y) y))\n", "(def f (c) (if c (string-length (no-ret 1)) (h 2 3)))\n(def no-ret ((y i64)) (+ y 0))\n", "(def main () (list (f nil) (h 4 5)))\n")),
      al_cons("r2-vecscan", al_cat("(defmacro gen-mac () (list (quote defmacro) (sym (cat \"my\" \"m\")) (quote (x)) (quote (list (quote quote) x))))\n", "(gen-mac)\n(def f () `#(,(mym (->>))))\n(def main () (f))\n"))
    );
    const auto r = xao_st_e2e_pairs(comp, tmp_dir, items, laws);
    return xao_st_report(
      "opt-e2e-parity",
      al_head(r),
      al_if(al_truthy(al_head(r)), [&]() { return "OPT-1..9 and review-round reproducers: identical exit codes and output after optimization"; }, [&]() { return al_tail(r); })
    );
  }
}

/// Self-test W8 optimizer regressions: lambda arrow hijack guard, Lean unusedVariables option, unbound if-same
/// condition, and struct/ADT type names that shadow a builtin without naming any runtime value.
// effects: (!io !fs !try)
[[nodiscard]] AlVal xao_st_test_w8_fixes(auto laws, auto tmp_dir) {
  const auto lam_src1 = "(def f ((-> i64) (str i64)) (funcall (lambda () (if t -> ->) str 42)))";
  const auto lam_src2 = "(def f ((-> i64) (i64 i64)) (!io !dyn) (let ((list (lambda (v) (print v) (cons v nil)))) (funcall (lambda () (if t -> ->) (list i64) (list 1)))))";
  const auto lam_src3 = "(def f ((-> i64) (str i64) (n i64)) (funcall (lambda () (if t -> ->) str (fx+ n 0))))";
  const auto lam_exp3 = sexp(
    sexp(
      al_sym("def"),
      al_sym("f"),
      sexp(
        sexp(al_sym("->"), al_sym("i64")),
        sexp(al_sym("str"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      sexp(
        al_sym("funcall"),
        sexp(
          al_sym("lambda"),
          nullptr,
          sexp(al_sym("if"), true, al_sym("->"), al_sym("->")),
          al_sym("str"),
          al_sym("n")
        )
      )
    )
  );
  const auto r1 = al_and(
    xao_st_kept_guarded("w8-opt1-lambda-arrow-hijack", lam_src1, tmp_dir, laws),
    [&]() -> AlVal {
      return al_and(
        xao_st_kept_guarded("w8-opt1-lambda-arrow-drop-call", lam_src2, tmp_dir, laws),
        [&]() -> AlVal {
          return xao_st_check_prog("w8-opt1-lambda-arrow-tail-opt", lam_src3, lam_exp3, laws);
        }
      );
    }
  );
  const auto unused_src = "(def (eff-f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 !e (fx+ n 0))\n(def f ((x (? i64)) (n i64)) -> i64 (fx+ n 0))\n";
  const auto unused_p = xao_parse_program(unused_src);
  const auto unused_lean = [&]() -> AlVal {
    if (al_truthy(al_head(unused_p))) {
      const auto [_of, sv, cr] = xao_optimize_program_guarded(
        al_tail(unused_p),
        laws,
        int64_t{4},
        int64_t{250},
        true,
        tmp_dir
      );
      if ((al_at_c<1>(sv) == int64_t{2}) && (al_at_c<2>(sv) == int64_t{2})) {
        return xao_emit_lean_proof_text(cr, laws);
      } else {
        return "";
      }
    } else {
      return "";
    }
  }();
  const auto r2 = xao_st_report(
    "w8-opt2-lean-unused-vars-option",
    al_and(
      xao_str_contains_p(unused_lean, "set_option linter.unusedVariables false"),
      [&]() -> AlVal {
        return al_and(
          xao_str_contains_p(unused_lean, "theorem opt_eff_f_sound"),
          [&]() -> AlVal {
            return xao_str_contains_p(unused_lean, "theorem opt_f_sound");
          }
        );
      }
    ),
    "Lean cert emits set_option linter.unusedVariables false for unused params"
  );
  const auto undef_src1 = "(def f () -> i64 (if undefined-var 42 42))";
  const auto undef_src2 = "(def f () -> i64 (if (numberp undefined-var) 42 42))";
  const auto bound_src = "(def f ((c bool)) -> i64 (if c 42 42))";
  const auto bound_exp = sexp(
    sexp(
      al_sym("def"),
      al_sym("f"),
      sexp(sexp(al_sym("c"), al_sym("bool"))),
      al_sym("->"),
      al_sym("i64"),
      int64_t{42}
    )
  );
  const auto r3 = al_and(
    xao_st_kept_guarded("w8-opt3-if-same-undef-var", undef_src1, tmp_dir, laws),
    [&]() -> AlVal {
      return al_and(
        xao_st_kept_guarded("w8-opt3-if-same-undef-in-pred", undef_src2, tmp_dir, laws),
        [&]() -> AlVal {
          return xao_st_check_prog("w8-opt3-if-same-bound-var", bound_src, bound_exp, laws);
        }
      );
    }
  );
  const auto ty_src1 = "(struct Pt (x i64))\n(def f () -> i64 (if Pt 1 1))";
  const auto ty_src2 = "(data Opt (None) (Some (v i64)))\n(def f () -> i64 (if (numberp Opt) 1 1))";
  const auto ty_src3 = "(module Q (struct Pt (x i64)))\n(def f () -> i64 (if q/Pt 1 1))";
  const auto ty_src4 = "(module M (export Pt) (struct Pt (x i64)) (def h (x) x))\n(import M)\n(def f () -> i64 (if Pt 1 1))";
  const auto ty_src5 = "(module M (struct Pt (x i64)) (def h (x) x))\n(import M :only (Pt))\n(def f () -> i64 (if Pt 1 1))";
  const auto bnd_src1 = "(struct Pt (x i64))\n(def f (Pt) -> i64 (if Pt 1 1))";
  const auto bnd_exp1 = sexp(
    sexp(al_sym("struct"), al_sym("pt"), sexp(al_sym("x"), al_sym("i64"))),
    sexp(
      al_sym("def"),
      al_sym("f"),
      sexp(al_sym("pt")),
      al_sym("->"),
      al_sym("i64"),
      int64_t{1}
    )
  );
  const auto bnd_src2 = "(data Opt (None) (Some (v i64)))\n(def f () -> i64 (if None 1 1))";
  const auto bnd_exp2 = sexp(
    sexp(
      al_sym("data"),
      al_sym("opt"),
      sexp(al_sym("none")),
      sexp(al_sym("some"), sexp(al_sym("v"), al_sym("i64")))
    ),
    sexp(al_sym("def"), al_sym("f"), nullptr, al_sym("->"), al_sym("i64"), int64_t{1})
  );
  const auto bnd_src3 = "(module M (export h) (def h () 1))\n(import M)\n(def f () -> i64 (if h 1 1))";
  const auto bnd_exp3 = sexp(
    sexp(
      al_sym("module"),
      al_sym("m"),
      sexp(al_sym("export"), al_sym("h")),
      sexp(al_sym("def"), al_sym("h"), nullptr, int64_t{1})
    ),
    sexp(al_sym("import"), al_sym("m")),
    sexp(al_sym("def"), al_sym("f"), nullptr, al_sym("->"), al_sym("i64"), int64_t{1})
  );
  const auto r4 = al_and(
    xao_st_kept_guarded("w8-opt4-if-same-struct-type-name", ty_src1, tmp_dir, laws),
    [&]() -> AlVal {
      return al_and(
        xao_st_kept_guarded("w8-opt4-if-same-data-type-name-in-pred", ty_src2, tmp_dir, laws),
        [&]() -> AlVal {
          return al_and(
            xao_st_kept_guarded("w8-opt4-mod-qualified-type-name", ty_src3, tmp_dir, laws),
            [&]() -> AlVal {
              return al_and(
                xao_st_kept_guarded("w8-opt4-exported-type-name", ty_src4, tmp_dir, laws),
                [&]() -> AlVal {
                  return al_and(
                    xao_st_kept_guarded("w8-opt4-only-imported-type-name", ty_src5, tmp_dir, laws),
                    [&]() -> AlVal {
                      return al_and(
                        xao_st_check_prog("w8-opt4-struct-param-bound", bnd_src1, bnd_exp1, laws),
                        [&]() -> AlVal {
                          return al_and(
                            xao_st_check_prog("w8-opt4-data-variant-bound", bnd_src2, bnd_exp2, laws),
                            [&]() -> AlVal {
                              return xao_st_check_guarded(
                                "w8-opt4-exported-defun-bound",
                                bnd_src3,
                                bnd_exp3,
                                int64_t{1},
                                tmp_dir,
                                laws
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
  return al_and(
    r1,
    [&]() -> AlVal {
      return al_and(r2, [&]() -> AlVal { return al_and(r3, [&]() -> AlVal { return r4; }); });
    }
  );
}

/// Self-test Wave-T9A support: (pid M), (or T1 T2 ...) unions, &rest (xs (list T)), return-type vs refinement split, purity, i64 law guards, and round-trip preservation.
// effects: (!io !fs !try)
[[nodiscard]] AlVal xao_st_test_t9a(auto laws, auto tmp_dir) {
  const auto tp_a = al_put(AlMap{}, "a", true);
  const auto ep_e = al_put(AlMap{}, "!e", true);
  const auto r1 = xao_st_t9a_type_validation(laws, tmp_dir, tp_a, ep_e);
  const auto r2 = xao_st_t9a_ret_union(laws, tmp_dir);
  const auto r3 = xao_st_t9a_params_purity(laws, tmp_dir, ep_e);
  const auto r4 = xao_st_t9a_law_guards(laws, tmp_dir);
  const auto r5 = xao_st_t9a_round_trip(laws, tmp_dir);
  const auto r6 = xao_st_t9a_adversarial(laws, tmp_dir);
  const auto r7 = xao_st_t9a_round2(laws, tmp_dir);
  return al_and(
    r1,
    [&]() -> AlVal {
      return al_and(
        r2,
        [&]() -> AlVal {
          return al_and(
            r3,
            [&]() -> AlVal {
              return al_and(
                r4,
                [&]() -> AlVal {
                  return al_and(r5, [&]() -> AlVal { return al_and(r6, [&]() -> AlVal { return r7; }); });
                }
              );
            }
          );
        }
      );
    }
  );
}

/// t9a part 1: type constructors and validation for (pid M) and (or T1 T2 ...).
// effects: (!io !fs !try)
[[nodiscard]] AlVal xao_st_t9a_type_validation([[maybe_unused]] auto laws, [[maybe_unused]] auto tmp_dir, auto tp_a, auto ep_e) {
  const auto t_types_ok = al_and(
    xao_builtin_type_ctor_p("pid"),
    [&]() -> AlVal {
      return al_and(
        xao_builtin_type_ctor_p("or"),
        [&]() -> AlVal {
          return al_and(
            xao_type_expr_p_with(al_sym("pid"), nullptr, nullptr),
            [&]() -> AlVal {
              return al_and(
                xao_type_expr_p_with(sexp(al_sym("pid"), al_sym("i64")), nullptr, nullptr),
                [&]() -> AlVal {
                  return al_and(
                    xao_type_expr_p_with(
                      sexp(al_sym("pid"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))),
                      nullptr,
                      nullptr
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xao_type_expr_p_with(sexp(al_sym("pid"), al_sym("a")), tp_a, nullptr),
                        [&]() -> AlVal {
                          return al_and(
                            xao_type_expr_p_with(sexp(al_sym("or"), al_sym("i64"), al_sym("str")), nullptr, nullptr),
                            [&]() -> AlVal {
                              return al_and(
                                xao_type_expr_p_with(
                                  sexp(al_sym("or"), al_sym("i64"), al_sym("str"), al_sym("bool")),
                                  nullptr,
                                  nullptr
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xao_type_expr_p_with(
                                      sexp(al_sym("or"), sexp(al_sym("or"), al_sym("i64"), al_sym("str")), al_sym("bool")),
                                      nullptr,
                                      nullptr
                                    ),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xao_type_expr_p_with(sexp(al_sym("or"), al_sym("i64"), nullptr), nullptr, nullptr),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xao_type_expr_p_with(sexp(al_sym("or"), nullptr, al_sym("i64")), nullptr, nullptr),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xao_type_expr_p_with(
                                                  sexp(al_sym("or"), sexp(al_sym("or"), al_sym("i64"), nullptr), al_sym("str")),
                                                  nullptr,
                                                  nullptr
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xao_type_expr_p_with(
                                                      sexp(al_sym("or"), sexp(al_sym("pid"), al_sym("i64")), al_sym("str")),
                                                      nullptr,
                                                      nullptr
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xao_type_expr_p_with_eff(
                                                          sexp(
                                                            al_sym("or"),
                                                            sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e")),
                                                            al_sym("str")
                                                          ),
                                                          nullptr,
                                                          ep_e,
                                                          nullptr
                                                        ),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xao_type_expr_p_with_eff(
                                                              sexp(
                                                                al_sym("pid"),
                                                                sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e"))
                                                              ),
                                                              nullptr,
                                                              ep_e,
                                                              nullptr
                                                            ),
                                                            [&]() -> AlVal {
                                                              return (al_is_null(xao_type_expr_p_with(al_sym("or"), nullptr, true)) &&
                                                                al_is_null(xao_type_expr_p_with(sexp(al_sym("or")), nullptr, true)) &&
                                                                al_is_null(xao_type_expr_p_with(sexp(al_sym("or"), al_sym("i64")), nullptr, true)) &&
                                                                al_is_null(xao_type_expr_p_with(sexp(al_sym("or"), nullptr, nullptr), nullptr, true)) &&
                                                                al_is_null(xao_type_expr_p_with(
                                                                  sexp(al_sym("or"), nullptr, sexp(al_sym("or"), nullptr, nullptr)),
                                                                  nullptr,
                                                                  true
                                                                )) &&
                                                                al_is_null(xao_type_expr_p_with(sexp(al_sym("or"), al_sym("!vec"), al_sym("i64")), nullptr, true)) &&
                                                                al_is_null(xao_type_expr_p_with(
                                                                  sexp(al_sym("or"), al_sym("i64"), sexp(al_sym("!vec"), al_sym("i64"))),
                                                                  nullptr,
                                                                  true
                                                                )) &&
                                                                al_is_null(xao_type_expr_p_with(
                                                                  sexp(al_sym("or"), al_sym("i64"), sexp(al_sym("or"), al_sym("str"), al_sym("!map"))),
                                                                  nullptr,
                                                                  true
                                                                )) &&
                                                                al_is_null(xao_type_expr_p_with(
                                                                  sexp(al_sym("or"), sexp(al_sym("list"), nullptr), al_sym("i64")),
                                                                  nullptr,
                                                                  true
                                                                )) &&
                                                                al_is_null(xao_type_expr_p_with(sexp(al_sym("pid")), nullptr, true)) &&
                                                                al_is_null(xao_type_expr_p_with(sexp(al_sym("pid"), al_sym("i64"), al_sym("str")), nullptr, true)) &&
                                                                al_is_null(xao_type_expr_p_with(sexp(al_sym("pid"), nullptr), nullptr, true)) &&
                                                                al_is_null(xao_type_expr_p_with(sexp(al_sym("pid"), al_sym("!vec")), nullptr, true)) &&
                                                                al_is_null(xao_type_expr_p_with(
                                                                  sexp(al_sym("pid"), sexp(al_sym("!vec"), al_sym("i64"))),
                                                                  nullptr,
                                                                  true
                                                                )) &&
                                                                al_is_null(xao_type_expr_p_with(
                                                                  sexp(al_sym("pid"), sexp(al_sym("or"), al_sym("!vec"), al_sym("i64"))),
                                                                  nullptr,
                                                                  true
                                                                )) &&
                                                                al_is_null(xao_type_expr_p_with_eff(
                                                                  sexp(
                                                                    al_sym("or"),
                                                                    sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e")),
                                                                    al_sym("str")
                                                                  ),
                                                                  nullptr,
                                                                  nullptr,
                                                                  true
                                                                )) &&
                                                                al_is_null(xao_type_expr_p_with_eff(
                                                                  sexp(
                                                                    al_sym("pid"),
                                                                    sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e"))
                                                                  ),
                                                                  nullptr,
                                                                  nullptr,
                                                                  true
                                                                )));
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
  const auto r1 = xao_st_report(
    "t9a-type-validation",
    t_types_ok,
    "(pid M) and (or T1 T2 ...) validation, nested or, (or T nil), and !unique/arity rejections"
  );
  return r1;
}

/// t9a part 2: return type vs refinement disambiguation for unions.
// effects: (!io !fs !try)
[[nodiscard]] AlVal xao_st_t9a_ret_union([[maybe_unused]] auto laws, [[maybe_unused]] auto tmp_dir) {
  const auto ret_ok = al_and(
    xao_proper_list_all_p(
      sexp(
        sexp(al_sym("or"), al_sym("i64"), al_sym("str")),
        sexp(al_sym("or"), al_sym("i64"), al_sym("str"), al_sym("bool")),
        sexp(al_sym("or"), al_sym("i64"), nullptr)
      ),
      [=](auto ty) -> AlVal {
        return xao_st_unsplit_type_p(ty);
      }
    ),
    [&]() -> AlVal {
      return al_and(
        al_equal(xao_split_ret_refinement_with(
          sexp(
            sexp(al_sym("or"), al_sym("i64"), al_sym("str")),
            sexp(al_sym("not"), sexp(al_sym("null"), al_sym("result")))
          ),
          nullptr
        ), al_cons(sexp(al_sym("or"), al_sym("i64"), al_sym("str")), sexp(al_sym("not"), sexp(al_sym("null"), al_sym("result"))))),
        [&]() -> AlVal {
          return al_and(
            xao_proper_list_all_p(
              sexp(
                sexp(al_sym("pid"), al_sym("i64")),
                sexp(al_sym("pid"), sexp(al_sym("list"), al_sym("i64"))),
                sexp(al_sym("pid"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))),
                sexp(al_sym("list"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))),
                sexp(al_sym("option"), sexp(al_sym("or"), al_sym("i64"), al_sym("str")))
              ),
              [=](auto ty) -> AlVal {
                return xao_st_unsplit_type_p(ty);
              }
            ),
            [&]() -> AlVal {
              return (al_equal(xao_split_ret_refinement_with(
                  sexp(
                    sexp(al_sym("pid"), al_sym("i64")),
                    sexp(al_sym("not"), sexp(al_sym("null"), al_sym("result")))
                  ),
                  nullptr
                ), al_cons(sexp(al_sym("pid"), al_sym("i64")), sexp(al_sym("not"), sexp(al_sym("null"), al_sym("result"))))) &&
                al_equal(xao_split_ret_refinement_with(
                  sexp(al_sym("pid"), sexp(al_sym("not"), sexp(al_sym("null"), al_sym("result")))),
                  nullptr
                ), al_cons(al_sym("pid"), sexp(al_sym("not"), sexp(al_sym("null"), al_sym("result"))))) &&
                al_equal(xao_split_ret_refinement_with(
                  sexp(
                    al_sym("pid"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym("eq"), al_sym("result"), al_sym("p")),
                      sexp(al_sym("null"), al_sym("result"))
                    )
                  ),
                  nullptr
                ), al_cons(al_sym("pid"), sexp(
                  al_sym("or"),
                  sexp(al_sym("eq"), al_sym("result"), al_sym("p")),
                  sexp(al_sym("null"), al_sym("result"))
                ))) &&
                al_equal(xao_split_ret_refinement_with(
                  sexp(
                    al_sym("list"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym(">"), al_sym("x"), int64_t{0}),
                      sexp(al_sym("<"), al_sym("x"), int64_t{10})
                    )
                  ),
                  nullptr
                ), al_cons(al_sym("list"), sexp(
                  al_sym("or"),
                  sexp(al_sym(">"), al_sym("x"), int64_t{0}),
                  sexp(al_sym("<"), al_sym("x"), int64_t{10})
                ))) &&
                al_equal(xao_split_ret_refinement_with(
                  sexp(
                    al_sym("i64"),
                    sexp(
                      al_sym("or"),
                      sexp(al_sym(">"), al_sym("result"), int64_t{0}),
                      sexp(al_sym("="), al_sym("result"), int64_t{-1})
                    )
                  ),
                  nullptr
                ), al_cons(al_sym("i64"), sexp(
                  al_sym("or"),
                  sexp(al_sym(">"), al_sym("result"), int64_t{0}),
                  sexp(al_sym("="), al_sym("result"), int64_t{-1})
                ))) &&
                al_is_null(xao_user_struct_ret_p(sexp(al_sym("or"), al_sym("i64"), al_sym("str")))) &&
                al_is_null(xao_user_struct_ret_p(sexp(al_sym("pid"), al_sym("i64")))) &&
                al_is_null(xao_user_struct_ret_p(
                  sexp(
                    sexp(al_sym("or"), al_sym("i64"), al_sym("str")),
                    sexp(al_sym("not"), sexp(al_sym("null"), al_sym("result")))
                  )
                )) &&
                (!(al_is_null(al_head(xao_parse_program("(def f ((x i64)) -> (or i64 str) (->> x (+ 1)))"))))) &&
                al_is_null(al_head(xao_parse_program("(def f ((x i64)) -> ((or i64 str) (->>)) x)"))));
            }
          );
        }
      );
    }
  );
  const auto r2 = xao_st_report(
    "t9a-ret-union-vs-refinement",
    ret_ok,
    "-> (or i64 str) and -> (pid M) parsed as types, not refinements; true refinements preserved"
  );
  return r2;
}

/// t9a part 3: &rest params, lambda validation and purity classification.
// effects: (!io !fs !try)
[[nodiscard]] AlVal xao_st_t9a_params_purity([[maybe_unused]] auto laws, [[maybe_unused]] auto tmp_dir, auto ep_e) {
  const auto params_ok = al_and(
    [&]() -> AlVal {
      const auto [ok, fp, rp] = xao_parse_params(
        sexp(
          sexp(al_sym("a"), al_sym("i64")),
          al_sym("&rest"),
          sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("str")))
        )
      );
      return al_and(
        ok,
        [&]() -> AlVal {
          return (al_equal(fp, sexp(sexp(al_sym("a"), al_sym("i64")))) &&
            al_equal(rp, sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("str")))));
        }
      );
    }(),
    [&]() -> AlVal {
      return al_and(
        [&]() -> AlVal {
          const auto [ok, fp, rp] = xao_parse_params(
            sexp(
              al_sym("&rest"),
              sexp(
                al_sym("xs"),
                sexp(al_sym("list"), sexp(al_sym("or"), al_sym("i64"), al_sym("str")))
              )
            )
          );
          return al_and(
            ok,
            [&]() -> AlVal {
              return (al_is_null(fp) &&
                al_equal(rp, sexp(
                  al_sym("xs"),
                  sexp(al_sym("list"), sexp(al_sym("or"), al_sym("i64"), al_sym("str")))
                )));
            }
          );
        }(),
        [&]() -> AlVal {
          return al_and(
            [&]() -> AlVal {
              const auto [ok, fp, rp] = xao_parse_params(sexp(al_sym("a"), al_sym("&rest"), al_sym("xs")));
              return al_and(
                ok,
                [&]() -> AlVal {
                  return (al_equal(fp, sexp(al_sym("a"))) && al_equal(rp, al_sym("xs")));
                }
              );
            }(),
            [&]() -> AlVal {
              return al_and(
                [&]() -> AlVal {
                  const auto [ok, fp, rp] = xao_parse_params(
                    sexp(
                      sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64"))),
                      al_sym("&rest"),
                      sexp(al_sym("xs"), al_sym("list"))
                    )
                  );
                  return al_and(
                    ok,
                    [&]() -> AlVal {
                      return (al_equal(fp, sexp(sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64"))))) &&
                        al_equal(rp, sexp(al_sym("xs"), al_sym("list"))));
                    }
                  );
                }(),
                [&]() -> AlVal {
                  return al_and(
                    [&]() -> AlVal {
                      const auto [ok, _fp, _rp] = xao_parse_params(sexp(al_sym("a"), al_sym("&rest")));
                      return al_is_null(ok);
                    }(),
                    [&]() -> AlVal {
                      return al_and(
                        [&]() -> AlVal {
                          const auto [ok, _fp, _rp] = xao_parse_params(sexp(al_sym("&rest"), al_sym("a"), al_sym("b")));
                          return al_is_null(ok);
                        }(),
                        [&]() -> AlVal {
                          return al_and(
                            [&]() -> AlVal {
                              const auto [ok, _fp, _rp] = xao_parse_params(sexp(al_sym("&rest"), al_sym("&rest")));
                              return al_is_null(ok);
                            }(),
                            [&]() -> AlVal {
                              return al_and(
                                [&]() -> AlVal {
                                  const auto [ok, _fp, _rp] = xao_parse_params(sexp(al_sym("a"), al_sym("&rest"), sexp(al_sym("xs"), al_sym("i64"))));
                                  return al_is_null(ok);
                                }(),
                                [&]() -> AlVal {
                                  return al_and(
                                    [&]() -> AlVal {
                                      const auto [ok, _fp, _rp] = xao_parse_params(
                                        sexp(
                                          al_sym("a"),
                                          al_sym("&rest"),
                                          sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("!vec")))
                                        )
                                      );
                                      return al_is_null(ok);
                                    }(),
                                    [&]() -> AlVal {
                                      return al_and(
                                        [&]() -> AlVal {
                                          const auto [ok, _fp, _rp] = xao_parse_params(
                                            sexp(
                                              al_sym("a"),
                                              al_sym("&rest"),
                                              sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("i64"), al_sym("str")))
                                            )
                                          );
                                          return al_is_null(ok);
                                        }(),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xao_valid_lambda_form_p(
                                              sexp(
                                                al_sym("lambda"),
                                                sexp(
                                                  sexp(al_sym("x"), al_sym("i64")),
                                                  al_sym("&rest"),
                                                  sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("str")))
                                                ),
                                                al_sym("->"),
                                                sexp(al_sym("or"), al_sym("i64"), al_sym("str")),
                                                al_sym("x")
                                              )
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xao_valid_lambda_form_p(
                                                  sexp(
                                                    al_sym("lambda"),
                                                    sexp(
                                                      sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64"))),
                                                      al_sym("&rest"),
                                                      sexp(al_sym("xs"), sexp(al_sym("list"), sexp(al_sym("pid"), al_sym("i64"))))
                                                    ),
                                                    al_sym("->"),
                                                    sexp(al_sym("pid"), al_sym("i64")),
                                                    al_sym("p")
                                                  )
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xao_valid_lambda_form_p(sexp(al_sym("lambda"), sexp(al_sym("x"), al_sym("&rest"), al_sym("xs")), al_sym("xs"))),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_is_null(xao_valid_lambda_form_p(sexp(al_sym("lambda"), sexp(al_sym("x"), al_sym("&rest")), al_sym("x")))),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            al_is_null(xao_valid_lambda_form_p(
                                                              sexp(
                                                                al_sym("lambda"),
                                                                sexp(al_sym("&rest"), sexp(al_sym("xs"), al_sym("i64"))),
                                                                al_sym("xs")
                                                              )
                                                            )),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                al_is_null(xao_valid_lambda_form_p(
                                                                  sexp(
                                                                    al_sym("lambda"),
                                                                    sexp(al_sym("&rest"), sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("!vec")))),
                                                                    al_sym("xs")
                                                                  )
                                                                )),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    al_is_null(xao_valid_lambda_form_p(
                                                                      sexp(
                                                                        al_sym("lambda"),
                                                                        sexp(sexp(al_sym("x"), sexp(al_sym("or"), al_sym("!vec"), al_sym("i64")))),
                                                                        al_sym("x")
                                                                      )
                                                                    )),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        al_is_null(xao_valid_lambda_form_p(
                                                                          sexp(
                                                                            al_sym("lambda"),
                                                                            sexp(sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("!vec")))),
                                                                            al_sym("p")
                                                                          )
                                                                        )),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            al_is_null(xao_valid_lambda_form_p(
                                                                              sexp(
                                                                                al_sym("lambda"),
                                                                                sexp(sexp(al_sym("x"), al_sym("i64"))),
                                                                                al_sym("->"),
                                                                                sexp(al_sym("or"), al_sym("!vec"), al_sym("i64")),
                                                                                al_sym("x")
                                                                              )
                                                                            )),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                al_is_null(xao_valid_lambda_form_p(
                                                                                  sexp(
                                                                                    al_sym("lambda"),
                                                                                    sexp(sexp(al_sym("x"), al_sym("i64"))),
                                                                                    al_sym("->"),
                                                                                    sexp(al_sym("pid"), al_sym("!vec")),
                                                                                    al_sym("x")
                                                                                  )
                                                                                )),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    xao_valid_lambda_form_with_p(
                                                                                      sexp(
                                                                                        al_sym("lambda"),
                                                                                        sexp(
                                                                                          sexp(
                                                                                            al_sym("f"),
                                                                                            sexp(
                                                                                              al_sym("or"),
                                                                                              sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e")),
                                                                                              al_sym("str")
                                                                                            )
                                                                                          ),
                                                                                          al_sym("&rest"),
                                                                                          sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("i64")))
                                                                                        ),
                                                                                        al_sym("->"),
                                                                                        al_sym("i64"),
                                                                                        int64_t{1}
                                                                                      ),
                                                                                      ep_e
                                                                                    ),
                                                                                    [&]() -> AlVal {
                                                                                      return al_is_null(xao_valid_lambda_form_p(
                                                                                        sexp(
                                                                                          al_sym("lambda"),
                                                                                          sexp(
                                                                                            sexp(
                                                                                              al_sym("f"),
                                                                                              sexp(
                                                                                                al_sym("or"),
                                                                                                sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e")),
                                                                                                al_sym("str")
                                                                                              )
                                                                                            )
                                                                                          ),
                                                                                          al_sym("->"),
                                                                                          al_sym("i64"),
                                                                                          int64_t{1}
                                                                                        )
                                                                                      ));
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
  const auto imp_forms = al_tail(xao_parse_program(al_cat("(def pid-pass ((p (pid i64))) -> (pid i64) p)\n", "(def rest-pure ((n i64) &rest (xs (list (or i64 str)))) -> i64 n)\n", "(def actor-send ((p (pid i64)) (m i64)) !actors (send p m))\n", "(def bad-rest ((n i64) &rest (xs i64)) n)\n")));
  const auto imp_map = xao_find_impure_defuns(imp_forms);
  const auto pure_ok = al_and(
    xao_pure_expr_p(sexp(al_sym("pidp"), al_sym("p"))),
    [&]() -> AlVal {
      return al_and(
        xao_pure_expr_p(sexp(al_sym("list"), al_sym("p"), al_sym("q"))),
        [&]() -> AlVal {
          return al_and(
            xao_pure_expr_p(
              sexp(
                al_sym("lambda"),
                sexp(sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64")))),
                al_sym("->"),
                sexp(al_sym("pid"), al_sym("i64")),
                al_sym("p")
              )
            ),
            [&]() -> AlVal {
              return al_and(
                xao_pure_expr_p(
                  sexp(
                    al_sym("lambda"),
                    sexp(sexp(al_sym("x"), sexp(al_sym("or"), al_sym("i64"), al_sym("str")))),
                    al_sym("->"),
                    sexp(al_sym("or"), al_sym("i64"), al_sym("str")),
                    al_sym("x")
                  )
                ),
                [&]() -> AlVal {
                  return al_and(
                    xao_pure_expr_p(
                      sexp(
                        al_sym("lambda"),
                        sexp(
                          sexp(al_sym("n"), al_sym("i64")),
                          al_sym("&rest"),
                          sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("i64")))
                        ),
                        al_sym("->"),
                        sexp(al_sym("list"), al_sym("i64")),
                        al_sym("xs")
                      )
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xao_pure_expr_p(
                          sexp(
                            al_sym("let"),
                            sexp(
                              sexp(sexp(al_sym("x"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))), int64_t{1}),
                              sexp(sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64"))), al_sym("q"))
                            ),
                            sexp(al_sym("list"), al_sym("x"), al_sym("p"))
                          )
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xao_pure_expr_p(
                              sexp(
                                al_sym("bind"),
                                sexp(
                                  sexp(al_sym("x"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))),
                                  sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64")))
                                ),
                                al_sym("q"),
                                sexp(al_sym("list"), al_sym("x"), al_sym("p"))
                              )
                            ),
                            [&]() -> AlVal {
                              return (al_is_null(xao_pure_expr_p(
                                  sexp(
                                    al_sym("bind"),
                                    sexp(sexp(al_sym("x"), sexp(al_sym("or"), al_sym("!vec"), al_sym("i64")))),
                                    al_sym("q"),
                                    al_sym("x")
                                  )
                                )) &&
                                al_is_null(xao_pure_expr_p(
                                  sexp(
                                    al_sym("bind"),
                                    sexp(sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("!vec")))),
                                    al_sym("q"),
                                    al_sym("p")
                                  )
                                )) &&
                                al_is_null(xao_pure_expr_p(sexp(al_sym("send"), al_sym("p"), int64_t{1}))) &&
                                al_is_null(xao_pure_expr_p(sexp(al_sym("recv")))) &&
                                al_is_null(xao_pure_expr_p(sexp(al_sym("recv-match"), sexp(al_sym("m"), al_sym("m"))))) &&
                                al_is_null(xao_pure_expr_p(sexp(al_sym("spawn"), al_sym("worker"), int64_t{0}))) &&
                                al_is_null(xao_pure_expr_p(sexp(al_sym("self")))) &&
                                al_is_null(xao_pure_expr_p(
                                  sexp(
                                    al_sym("lambda"),
                                    sexp(sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("!vec")))),
                                    al_sym("p")
                                  )
                                )) &&
                                al_is_null(xao_pure_expr_p(sexp(al_sym("lambda"), sexp(al_sym("x"), al_sym("&rest")), al_sym("x")))) &&
                                (!(al_has(imp_map, al_sym("pid-pass")))) &&
                                (!(al_has(imp_map, al_sym("rest-pure")))) &&
                                al_has(imp_map, al_sym("actor-send")) &&
                                al_has(imp_map, al_sym("bad-rest")));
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
  const auto r3 = xao_st_report(
    "t9a-params-lambda-purity",
    al_and(params_ok, [&]() -> AlVal { return pure_ok; }),
    al_if((al_truthy(params_ok) && al_truthy(pure_ok)), [&]() { return "&rest params, lambda forms, pure (pid M)/union/rest values, and impure actor ops classified"; }, [&]() { return al_cat("params=", al_str(params_ok), " pure=", al_str(pure_ok)); })
  );
  return r3;
}

/// t9a part 4: i64 law guards are blocked on union/pid vars and stay active on plain i64 vars.
// effects: (!io !fs !try)
[[nodiscard]] AlVal xao_st_t9a_law_guards(auto laws, [[maybe_unused]] auto tmp_dir) {
  const auto law_src = al_cat("(def u-union ((x (or i64 str))) (list (fx+ x 0) (fx* x 1) (fx* x 0) (fx* x 8) (fx- x x) (+ x 0)))\n", "(def u-opt ((x (or i64 nil))) (list (fx+ x 0) (fx* x 8)))\n", "(def u-pid ((p (pid i64))) (list (fx+ p 0) (fx* p 8) (fx* p 0)))\n", "(def u-pid-bare ((p pid)) (list (fx+ p 0) (fx* p 8)))\n", "(def u-let () (let (((x (or i64 str)) 5)) (list (fx+ x 0) (fx* x 8))))\n", "(def u-lam () (lambda ((x (or i64 str)) (p (pid i64))) -> (or i64 str) (list (fx+ x 0) (fx* x 8) (fx* p 8))))\n", "(def u-bind ((q (pid i64))) (bind ((x (or i64 str)) (p (pid i64))) (values 5 q) (list (fx+ x 0) (fx* x 8) (fx* p 8))))\n", "(def u-setq ((x (or i64 str))) (progn (setq x 5) (fx* x 8)))\n", "(def ok-i64 ((x i64) (u (or i64 str)) (p (pid i64))) -> (or i64 str) (if (null u) (fx+ x 0) (fx* x 8)))\n", "(def ok-rest ((n i64) &rest (xs (list i64))) -> i64 (if (null xs) (fx+ n 0) (fx* n 8)))\n", "(def keep-rest-var ((n i64) &rest (xs (list i64))) (fx* xs 8))\n", "(def bad-def-union ((x (or !vec i64)) (n i64)) -> i64 (fx+ n 0))\n", "(def bad-def-pid ((p (pid !vec)) (n i64)) -> i64 (fx+ n 0))\n", "(def bad-def-rest ((n i64) &rest (xs i64)) -> i64 (fx+ n 0))\n");
  const auto law_exp = sexp(
    sexp(
      al_sym("def"),
      al_sym("u-union"),
      sexp(sexp(al_sym("x"), sexp(al_sym("or"), al_sym("i64"), al_sym("str")))),
      sexp(
        al_sym("list"),
        sexp(al_sym("fx+"), al_sym("x"), int64_t{0}),
        sexp(al_sym("fx*"), al_sym("x"), int64_t{1}),
        sexp(al_sym("fx*"), al_sym("x"), int64_t{0}),
        sexp(al_sym("fx*"), al_sym("x"), int64_t{8}),
        sexp(al_sym("fx-"), al_sym("x"), al_sym("x")),
        sexp(al_sym("+"), al_sym("x"), int64_t{0})
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("u-opt"),
      sexp(sexp(al_sym("x"), sexp(al_sym("or"), al_sym("i64"), nullptr))),
      sexp(
        al_sym("list"),
        sexp(al_sym("fx+"), al_sym("x"), int64_t{0}),
        sexp(al_sym("fx*"), al_sym("x"), int64_t{8})
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("u-pid"),
      sexp(sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64")))),
      sexp(
        al_sym("list"),
        sexp(al_sym("fx+"), al_sym("p"), int64_t{0}),
        sexp(al_sym("fx*"), al_sym("p"), int64_t{8}),
        sexp(al_sym("fx*"), al_sym("p"), int64_t{0})
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("u-pid-bare"),
      sexp(sexp(al_sym("p"), al_sym("pid"))),
      sexp(
        al_sym("list"),
        sexp(al_sym("fx+"), al_sym("p"), int64_t{0}),
        sexp(al_sym("fx*"), al_sym("p"), int64_t{8})
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("u-let"),
      nullptr,
      sexp(
        al_sym("let"),
        sexp(sexp(sexp(al_sym("x"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))), int64_t{5})),
        sexp(
          al_sym("list"),
          sexp(al_sym("fx+"), al_sym("x"), int64_t{0}),
          sexp(al_sym("fx*"), al_sym("x"), int64_t{8})
        )
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("u-lam"),
      nullptr,
      sexp(
        al_sym("lambda"),
        sexp(
          sexp(al_sym("x"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))),
          sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64")))
        ),
        al_sym("->"),
        sexp(al_sym("or"), al_sym("i64"), al_sym("str")),
        sexp(
          al_sym("list"),
          sexp(al_sym("fx+"), al_sym("x"), int64_t{0}),
          sexp(al_sym("fx*"), al_sym("x"), int64_t{8}),
          sexp(al_sym("fx*"), al_sym("p"), int64_t{8})
        )
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("u-bind"),
      sexp(sexp(al_sym("q"), sexp(al_sym("pid"), al_sym("i64")))),
      sexp(
        al_sym("bind"),
        sexp(
          sexp(al_sym("x"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))),
          sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64")))
        ),
        sexp(al_sym("values"), int64_t{5}, al_sym("q")),
        sexp(
          al_sym("list"),
          sexp(al_sym("fx+"), al_sym("x"), int64_t{0}),
          sexp(al_sym("fx*"), al_sym("x"), int64_t{8}),
          sexp(al_sym("fx*"), al_sym("p"), int64_t{8})
        )
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("u-setq"),
      sexp(sexp(al_sym("x"), sexp(al_sym("or"), al_sym("i64"), al_sym("str")))),
      sexp(
        al_sym("progn"),
        sexp(al_sym("setq"), al_sym("x"), int64_t{5}),
        sexp(al_sym("fx*"), al_sym("x"), int64_t{8})
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("ok-i64"),
      sexp(
        sexp(al_sym("x"), al_sym("i64")),
        sexp(al_sym("u"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))),
        sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64")))
      ),
      al_sym("->"),
      sexp(al_sym("or"), al_sym("i64"), al_sym("str")),
      sexp(
        al_sym("if"),
        sexp(al_sym("null"), al_sym("u")),
        al_sym("x"),
        sexp(al_sym("fxshl"), al_sym("x"), int64_t{3})
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("ok-rest"),
      sexp(
        sexp(al_sym("n"), al_sym("i64")),
        al_sym("&rest"),
        sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("i64")))
      ),
      al_sym("->"),
      al_sym("i64"),
      sexp(
        al_sym("if"),
        sexp(al_sym("null"), al_sym("xs")),
        al_sym("n"),
        sexp(al_sym("fxshl"), al_sym("n"), int64_t{3})
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("keep-rest-var"),
      sexp(
        sexp(al_sym("n"), al_sym("i64")),
        al_sym("&rest"),
        sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("i64")))
      ),
      sexp(al_sym("fx*"), al_sym("xs"), int64_t{8})
    ),
    sexp(
      al_sym("def"),
      al_sym("bad-def-union"),
      sexp(
        sexp(al_sym("x"), sexp(al_sym("or"), al_sym("!vec"), al_sym("i64"))),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      al_sym("i64"),
      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
    ),
    sexp(
      al_sym("def"),
      al_sym("bad-def-pid"),
      sexp(
        sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("!vec"))),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      al_sym("i64"),
      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
    ),
    sexp(
      al_sym("def"),
      al_sym("bad-def-rest"),
      sexp(
        sexp(al_sym("n"), al_sym("i64")),
        al_sym("&rest"),
        sexp(al_sym("xs"), al_sym("i64"))
      ),
      al_sym("->"),
      al_sym("i64"),
      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
    )
  );
  const auto law_prog_ok = xao_st_check_prog("t9a-law-guards-prog", law_src, law_exp, laws);
  const auto lmap = xao_build_law_map(laws);
  const auto iv_nonint = al_put(al_put(AlMap{}, al_sym("u"), al_sym("non-int")), al_sym("n"), al_sym("fix"));
  const auto ver_ok = al_and(
    al_is_null(xao_verify_one_step_ctx(
      sexp(al_sym("fx*"), al_sym("u"), int64_t{8}),
      sexp(al_sym("fxshl"), al_sym("u"), int64_t{3}),
      al_sym("fxmul-8-r"),
      al_sym("fwd"),
      lmap,
      nullptr,
      AlMap{},
      iv_nonint
    )),
    [&]() -> AlVal {
      return al_and(
        al_is_null(xao_verify_one_step_ctx(
          sexp(al_sym("fx+"), al_sym("u"), int64_t{0}),
          al_sym("u"),
          al_sym("fxadd-zero-r"),
          al_sym("fwd"),
          lmap,
          nullptr,
          AlMap{},
          iv_nonint
        )),
        [&]() -> AlVal {
          return al_and(
            xao_verify_one_step_ctx(
              sexp(al_sym("fx*"), al_sym("n"), int64_t{8}),
              sexp(al_sym("fxshl"), al_sym("n"), int64_t{3}),
              al_sym("fxmul-8-r"),
              al_sym("fwd"),
              lmap,
              nullptr,
              AlMap{},
              iv_nonint
            ),
            [&]() -> AlVal {
              return xao_verify_one_step_ctx(
                sexp(
                  al_sym("lambda"),
                  sexp(
                    sexp(al_sym("x"), al_sym("i64")),
                    al_sym("&rest"),
                    sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("str")))
                  ),
                  al_sym("->"),
                  sexp(al_sym("or"), al_sym("i64"), al_sym("str")),
                  sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                ),
                sexp(
                  al_sym("lambda"),
                  sexp(
                    sexp(al_sym("x"), al_sym("i64")),
                    al_sym("&rest"),
                    sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("str")))
                  ),
                  al_sym("->"),
                  sexp(al_sym("or"), al_sym("i64"), al_sym("str")),
                  al_sym("n")
                ),
                al_sym("fxadd-zero-r"),
                al_sym("fwd"),
                lmap,
                nullptr,
                AlMap{},
                iv_nonint
              );
            }
          );
        }
      );
    }
  );
  const auto r4 = xao_st_report(
    "t9a-law-guards-and-verifier",
    al_and(law_prog_ok, [&]() -> AlVal { return ver_ok; }),
    "i64 laws blocked on union/pid/rest vars, active on plain i64, verifier consistent"
  );
  return r4;
}

/// t9a part 5: round-trip preservation across def/lambda/let/bind/struct/data/type plus Lean cert emission.
// effects: (!io !fs !try)
[[nodiscard]] AlVal xao_st_t9a_round_trip(auto laws, [[maybe_unused]] auto tmp_dir) {
  const auto rt_src = al_cat("(type msg-t (or i64 str))\n", "(struct box-t (val (or i64 str)) (dst (pid msg-t)))\n", "(data ev-t (ping (p (pid i64))) (val-ev (v (or i64 str nil))))\n", "(def rt-fn ((n i64) (p (pid msg-t)) &rest (xs (list (or i64 str)))) -> (or i64 str) (let (((u (or i64 str)) \"ok\")) (bind ((v (or i64 str)) (q (pid msg-t))) (values u p) (funcall (lambda ((k i64) &rest (ys (list i64))) -> (or i64 str) (if (null ys) v (fx+ n 0))) (fx+ n 0)))))\n");
  const auto rt_exp = al_cat("(type msg-t (or i64 str))\n\n", "(struct box-t (val (or i64 str)) (dst (pid msg-t)))\n\n", "(data ev-t (ping (p (pid i64))) (val-ev (v (or i64 str nil))))\n\n", "(def rt-fn ((n i64) (p (pid msg-t)) &rest (xs (list (or i64 str)))) -> (or i64 str) (let (((u (or i64 str)) \"ok\")) (bind ((v (or i64 str)) (q (pid msg-t))) (values u p) (funcall (lambda ((k i64) &rest (ys (list i64))) -> (or i64 str) (if (null ys) v n)) n))))\n");
  const auto rt_ok = xao_st_check_text("t9a-round-trip-text", rt_src, rt_exp, laws);
  const auto cert_p = xao_parse_program(al_cat("(def cert-t9a ((n i64) (u (or i64 str)) (p (pid i64)) &rest (xs (list str))) -> i64 (fx+ n 0))\n", "(def cert-t9a-let ((n i64)) -> i64 (let (((u (or i64 str)) 5)) (fx+ n 0)))\n"));
  const auto cert_ok = al_and(
    al_head(cert_p),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto [of, _sv, cr] = xao_optimize_program_cert_ex(al_tail(cert_p), laws, int64_t{4}, int64_t{250}, true);
        const auto lean_txt = xao_emit_lean_proof_text(cr, laws);
        return al_and(
          al_equal(of, sexp(
            sexp(
              al_sym("def"),
              al_sym("cert-t9a"),
              sexp(
                sexp(al_sym("n"), al_sym("i64")),
                sexp(al_sym("u"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))),
                sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64"))),
                al_sym("&rest"),
                sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("str")))
              ),
              al_sym("->"),
              al_sym("i64"),
              al_sym("n")
            ),
            sexp(
              al_sym("def"),
              al_sym("cert-t9a-let"),
              sexp(sexp(al_sym("n"), al_sym("i64"))),
              al_sym("->"),
              al_sym("i64"),
              sexp(
                al_sym("let"),
                sexp(sexp(sexp(al_sym("u"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))), int64_t{5})),
                al_sym("n")
              )
            )
          )),
          [&]() -> AlVal {
            return al_and(
              xao_str_contains_p(lean_txt, "theorem opt_cert_t9a_sound"),
              [&]() -> AlVal {
                return al_and(
                  xao_str_contains_p(lean_txt, "theorem opt_cert_t9a_let_sound"),
                  [&]() -> AlVal {
                    return al_and(
                      xao_str_contains_p(lean_txt, "(p_n : BitVec 61)"),
                      [&]() -> AlVal {
                        return al_and(
                          xao_str_contains_p(lean_txt, "(p_u : OptVal)"),
                          [&]() -> AlVal {
                            return al_and(
                              xao_str_contains_p(lean_txt, "(p_p : OptVal)"),
                              [&]() -> AlVal {
                                return al_and(
                                  xao_str_contains_p(lean_txt, "(p_xs : OptVal)"),
                                  [&]() -> AlVal {
                                    return (!(al_truthy(xao_str_contains_p(lean_txt, "p___rest"))));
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
  const auto r5 = xao_st_report(
    "t9a-round-trip-and-lean-cert",
    al_and(rt_ok, [&]() -> AlVal { return cert_ok; }),
    "byte-identical annotation round-trip across def/lambda/let/bind/struct/data/type and Lean cert ok"
  );
  return r5;
}

/// t9a part 6: adversarial audit regressions CRITICAL-1/2, HIGH-1/2/3 and MEDIUM-1/2.
// effects: (!io !fs !try)
[[nodiscard]] AlVal xao_st_t9a_adversarial(auto laws, [[maybe_unused]] auto tmp_dir) {
  const auto adv_unit_ok = al_and(
    xao_type_expr_p_with(
      sexp(al_sym("result"), al_sym("i64"), al_sym("str")),
      nullptr,
      true
    ),
    [&]() -> AlVal {
      return al_and(
        xao_type_expr_p_with(
          sexp(al_sym("pid"), sexp(al_sym("result"), al_sym("i64"), al_sym("str"))),
          nullptr,
          true
        ),
        [&]() -> AlVal {
          return al_and(
            xao_type_expr_p_with(
              sexp(al_sym("or"), sexp(al_sym("result"), al_sym("i64"), al_sym("str")), nullptr),
              nullptr,
              true
            ),
            [&]() -> AlVal {
              return al_and(
                al_equal(xao_split_ret_refinement_with(
                  sexp(al_sym("pid"), sexp(al_sym("result"), al_sym("i64"), al_sym("str"))),
                  nullptr
                ), al_cons(sexp(al_sym("pid"), sexp(al_sym("result"), al_sym("i64"), al_sym("str"))), nullptr)),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xao_split_ret_refinement_with(
                      sexp(al_sym("list"), sexp(al_sym("result"), al_sym("i64"), al_sym("str"))),
                      nullptr
                    ), al_cons(sexp(al_sym("list"), sexp(al_sym("result"), al_sym("i64"), al_sym("str"))), nullptr)),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xao_split_ret_refinement_with(
                          sexp(al_sym("option"), sexp(al_sym("result"), al_sym("i64"), al_sym("str"))),
                          nullptr
                        ), al_cons(sexp(al_sym("option"), sexp(al_sym("result"), al_sym("i64"), al_sym("str"))), nullptr)),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xao_split_ret_refinement_with(
                              sexp(al_sym("pid"), sexp(al_sym("or"), al_sym("!vec"), al_sym("i64"))),
                              nullptr
                            ), al_cons(sexp(al_sym("pid"), sexp(al_sym("or"), al_sym("!vec"), al_sym("i64"))), nullptr)),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(xao_split_ret_refinement_with(
                                  sexp(al_sym("option"), sexp(al_sym("or"), al_sym("!vec"), al_sym("i64"))),
                                  nullptr
                                ), al_cons(sexp(al_sym("option"), sexp(al_sym("or"), al_sym("!vec"), al_sym("i64"))), nullptr)),
                                [&]() -> AlVal {
                                  return al_and(
                                    [&]() -> AlVal {
                                      const auto [ok, _fp, _rp] = xao_parse_params(sexp(al_sym("a"), al_sym("&rest"), true));
                                      return al_is_null(ok);
                                    }(),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_is_null(xao_valid_lambda_form_p(
                                          sexp(
                                            al_sym("lambda"),
                                            sexp(al_sym("a"), al_sym("&rest"), sexp(true, sexp(al_sym("list"), al_sym("i64")))),
                                            al_sym("a")
                                          )
                                        )),
                                        [&]() -> AlVal {
                                          return al_and(
                                            [&]() -> AlVal {
                                              const auto [ok, _fp, _rp] = xao_parse_params(
                                                sexp(
                                                  al_sym("xs"),
                                                  al_sym("&rest"),
                                                  sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("i64")))
                                                )
                                              );
                                              return al_is_null(ok);
                                            }(),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_is_null(xao_valid_lambda_form_p(sexp(al_sym("lambda"), sexp(al_sym("xs"), al_sym("&rest"), al_sym("xs")), al_sym("xs")))),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    [&]() -> AlVal {
                                                      const auto [ok, _fp, _rp] = xao_parse_params(
                                                        sexp(
                                                          al_sym("_"),
                                                          al_sym("_"),
                                                          al_sym("&rest"),
                                                          sexp(al_sym("xs"), sexp(al_sym("list"), al_sym("i64")))
                                                        )
                                                      );
                                                      return ok;
                                                    }(),
                                                    [&]() -> AlVal {
                                                      return (al_is_null(xao_pure_expr_p(
                                                          sexp(
                                                            al_sym("let"),
                                                            sexp(sexp(sexp(al_sym("x"), sexp(al_sym("or"), al_sym("!vec"), al_sym("i64"))), int64_t{1})),
                                                            al_sym("x")
                                                          )
                                                        )) &&
                                                        al_is_null(xao_pure_expr_p(
                                                          sexp(
                                                            al_sym("let"),
                                                            sexp(sexp(sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("!vec"))), al_sym("q"))),
                                                            al_sym("p")
                                                          )
                                                        )) &&
                                                        al_is_null(xao_pure_expr_p(
                                                          sexp(
                                                            al_sym("let*"),
                                                            sexp(sexp(sexp(al_sym("x"), sexp(al_sym("or"), nullptr, nullptr)), int64_t{1})),
                                                            al_sym("x")
                                                          )
                                                        )) &&
                                                        al_is_null(xao_pure_expr_p(
                                                          sexp(
                                                            al_sym("let"),
                                                            sexp(sexp(sexp(al_sym("&rest"), al_sym("i64")), int64_t{1})),
                                                            int64_t{1}
                                                          )
                                                        )) &&
                                                        al_is_null(xao_pure_expr_p(
                                                          sexp(
                                                            al_sym("let"),
                                                            sexp(sexp(sexp(al_sym("x"), al_sym("i64"), al_sym("extra"))), int64_t{1}),
                                                            al_sym("x")
                                                          )
                                                        )));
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
  const auto adv_src = al_cat("(type msg-t (or i64 str))\n", "(def c1-compound ((u (or i64 str)) (p (pid i64)) &rest (xs (list (or i64 str)))) (list (fx* (let ((y u)) y) 8) (fx* (cond (t u)) 8) (fx* (match u (v v)) 8) (fx* (car xs) 8) (fx* (or u \"hi\") 8) (fx* (and t u) 8) (fx* (case 1 (1 p)) 8) (fx* (bind (a) u a) 8) (fx* (with-arena u) 8) (fx* (pidp p) 8) (fx* (list p) 8) (fx* 'foo 8)))\n", "(def c2-alias ((c bool) (u (or i64 str)) (p (pid i64)) &rest xs) (list (let ((y u)) (fx* y 8)) (let* ((y p)) (fx* y 8)) (let ((y xs)) (fx* y 8)) (let ((y (if c u 5))) (fx* y 8)) (fx* xs 8) (lambda ((n i64) &rest ys) (fx* ys 8))))\n", "(def c2-type-alias ((m msg-t)) (list (fx* m 8) (let (((k msg-t) 5)) (fx+ k 0))))\n", "(def c2-match-setq ((u (or i64 str))) !actors (list (match u (v (fx* v 8))) (match u (u (fx* u 8))) (recv-match (m (fx* m 8))) (let ((y 5)) (setq y u) (fx* y 8))))\n", "(def h1-result-param ((r (Result i64 str)) (n i64)) -> i64 (fx+ n 0))\n", "(def h1-result-ret ((r (Result i64 str)) (n i64)) -> (Result i64 str) (Ok (fx+ 2 3)))\n", "(def h2-bad1 ((n i64)) -> (pid (or !vec i64)) (fx+ n 0))\n", "(def h2-bad2 ((n i64)) -> (list (or !vec i64)) (fx+ n 0))\n", "(def h2-bad3 ((n i64)) -> (pid (or nil nil)) (fx+ n 0))\n", "(def h2-bad4 ((n i64)) -> (pid (or i64)) (fx+ n 0))\n", "(def h2-bad5 ((n i64)) -> (pid (or (fn (i64) i64 !e) str)) (fx+ n 0))\n", "(def h2-bad6 ((n i64)) -> (Option (or !vec i64)) (fx+ n 0))\n", "(def h3-bad-let ((n i64)) -> i64 (let (((x (or !vec i64)) 1)) (fx+ n 0)))\n");
  const auto adv_exp = sexp(
    sexp(al_sym("type"), al_sym("msg-t"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))),
    sexp(
      al_sym("def"),
      al_sym("c1-compound"),
      sexp(
        sexp(al_sym("u"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))),
        sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64"))),
        al_sym("&rest"),
        sexp(
          al_sym("xs"),
          sexp(al_sym("list"), sexp(al_sym("or"), al_sym("i64"), al_sym("str")))
        )
      ),
      sexp(
        al_sym("list"),
        sexp(
          al_sym("fx*"),
          sexp(al_sym("let"), sexp(sexp(al_sym("y"), al_sym("u"))), al_sym("y")),
          int64_t{8}
        ),
        sexp(al_sym("fx*"), sexp(al_sym("cond"), sexp(true, al_sym("u"))), int64_t{8}),
        sexp(
          al_sym("fx*"),
          sexp(al_sym("match"), al_sym("u"), sexp(al_sym("v"), al_sym("v"))),
          int64_t{8}
        ),
        sexp(al_sym("fx*"), sexp(al_sym("car"), al_sym("xs")), int64_t{8}),
        sexp(al_sym("fx*"), sexp(al_sym("or"), al_sym("u"), "hi"), int64_t{8}),
        sexp(al_sym("fx*"), sexp(al_sym("and"), true, al_sym("u")), int64_t{8}),
        sexp(
          al_sym("fx*"),
          sexp(al_sym("case"), int64_t{1}, sexp(int64_t{1}, al_sym("p"))),
          int64_t{8}
        ),
        sexp(
          al_sym("fx*"),
          sexp(al_sym("bind"), sexp(al_sym("a")), al_sym("u"), al_sym("a")),
          int64_t{8}
        ),
        sexp(al_sym("fx*"), sexp(al_sym("with-arena"), al_sym("u")), int64_t{8}),
        sexp(al_sym("fx*"), sexp(al_sym("pidp"), al_sym("p")), int64_t{8}),
        sexp(al_sym("fx*"), sexp(al_sym("list"), al_sym("p")), int64_t{8}),
        sexp(al_sym("fx*"), sexp(al_sym("quote"), al_sym("foo")), int64_t{8})
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("c2-alias"),
      sexp(
        sexp(al_sym("c"), al_sym("bool")),
        sexp(al_sym("u"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))),
        sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64"))),
        al_sym("&rest"),
        al_sym("xs")
      ),
      sexp(
        al_sym("list"),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("y"), al_sym("u"))),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
        ),
        sexp(
          al_sym("let*"),
          sexp(sexp(al_sym("y"), al_sym("p"))),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("y"), al_sym("xs"))),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("y"), sexp(al_sym("if"), al_sym("c"), al_sym("u"), int64_t{5}))),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
        ),
        sexp(al_sym("fx*"), al_sym("xs"), int64_t{8}),
        sexp(
          al_sym("lambda"),
          sexp(sexp(al_sym("n"), al_sym("i64")), al_sym("&rest"), al_sym("ys")),
          sexp(al_sym("fx*"), al_sym("ys"), int64_t{8})
        )
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("c2-type-alias"),
      sexp(sexp(al_sym("m"), al_sym("msg-t"))),
      sexp(
        al_sym("list"),
        sexp(al_sym("fx*"), al_sym("m"), int64_t{8}),
        sexp(
          al_sym("let"),
          sexp(sexp(sexp(al_sym("k"), al_sym("msg-t")), int64_t{5})),
          sexp(al_sym("fx+"), al_sym("k"), int64_t{0})
        )
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("c2-match-setq"),
      sexp(sexp(al_sym("u"), sexp(al_sym("or"), al_sym("i64"), al_sym("str")))),
      al_sym("!actors"),
      sexp(
        al_sym("list"),
        sexp(
          al_sym("match"),
          al_sym("u"),
          sexp(al_sym("v"), sexp(al_sym("fx*"), al_sym("v"), int64_t{8}))
        ),
        sexp(
          al_sym("match"),
          al_sym("u"),
          sexp(al_sym("u"), sexp(al_sym("fx*"), al_sym("u"), int64_t{8}))
        ),
        sexp(
          al_sym("recv-match"),
          sexp(al_sym("m"), sexp(al_sym("fx*"), al_sym("m"), int64_t{8}))
        ),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("y"), int64_t{5})),
          sexp(al_sym("setq"), al_sym("y"), al_sym("u")),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
        )
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("h1-result-param"),
      sexp(
        sexp(al_sym("r"), sexp(al_sym("result"), al_sym("i64"), al_sym("str"))),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      al_sym("i64"),
      al_sym("n")
    ),
    sexp(
      al_sym("def"),
      al_sym("h1-result-ret"),
      sexp(
        sexp(al_sym("r"), sexp(al_sym("result"), al_sym("i64"), al_sym("str"))),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      sexp(al_sym("result"), al_sym("i64"), al_sym("str")),
      sexp(al_sym("ok"), int64_t{5})
    ),
    sexp(
      al_sym("def"),
      al_sym("h2-bad1"),
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("pid"), sexp(al_sym("or"), al_sym("!vec"), al_sym("i64"))),
      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
    ),
    sexp(
      al_sym("def"),
      al_sym("h2-bad2"),
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("list"), sexp(al_sym("or"), al_sym("!vec"), al_sym("i64"))),
      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
    ),
    sexp(
      al_sym("def"),
      al_sym("h2-bad3"),
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("pid"), sexp(al_sym("or"), nullptr, nullptr)),
      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
    ),
    sexp(
      al_sym("def"),
      al_sym("h2-bad4"),
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("pid"), sexp(al_sym("or"), al_sym("i64"))),
      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
    ),
    sexp(
      al_sym("def"),
      al_sym("h2-bad5"),
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(
        al_sym("pid"),
        sexp(
          al_sym("or"),
          sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e")),
          al_sym("str")
        )
      ),
      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
    ),
    sexp(
      al_sym("def"),
      al_sym("h2-bad6"),
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(al_sym("option"), sexp(al_sym("or"), al_sym("!vec"), al_sym("i64"))),
      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
    ),
    sexp(
      al_sym("def"),
      al_sym("h3-bad-let"),
      sexp(sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      al_sym("i64"),
      sexp(
        al_sym("let"),
        sexp(sexp(sexp(al_sym("x"), sexp(al_sym("or"), al_sym("!vec"), al_sym("i64"))), int64_t{1})),
        sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
      )
    )
  );
  const auto adv_prog_ok = xao_st_check_prog("t9a-adv-regressions-prog", adv_src, adv_exp, laws);
  const auto res_imp_map = xao_find_impure_defuns(al_tail(xao_parse_program("(def h1-pure ((r (Result i64 str))) -> (Result i64 str) r)")));
  const auto adv_imp_ok = (!(al_has(res_imp_map, al_sym("h1-pure"))));
  const auto r6 = xao_st_report(
    "t9a-adversarial-regressions",
    al_and(
      adv_unit_ok,
      [&]() -> AlVal {
        return al_and(adv_prog_ok, [&]() -> AlVal { return adv_imp_ok; });
      }
    ),
    al_if((al_truthy(adv_unit_ok) && al_truthy(adv_prog_ok) && al_truthy(adv_imp_ok)), [&]() { return "CRITICAL-1/2, HIGH-1/2/3, MEDIUM-1/2 regressions all verified"; }, [&]() { return al_cat("unit=", al_str(adv_unit_ok), " prog=", al_str(adv_prog_ok), " imp=", al_str(adv_imp_ok)); })
  );
  return r6;
}

/// t9a part 7: round-2 cross-tool adversarial regressions (HIGH-1/2, MEDIUM-1/3/4, LOW-1).
// effects: (!io !fs !try)
[[nodiscard]] AlVal xao_st_t9a_round2(auto laws, [[maybe_unused]] auto tmp_dir) {
  const auto h2_src = al_cat("(def (f !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (let (((h (fn (i64) i64 !e)) g)) (fx+ n 0)))\n", "(def (f2 !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (fx* (let (((h (fn (i64) i64 !e)) g)) n) 8))\n", "(def (f3 !e) ((g (fn (i64) i64 !e)) (n i64)) -> i64 (let* (((h (fn (i64) i64 !e)) g)) (fx+ n 0)))\n");
  const auto h2_exp = sexp(
    sexp(
      al_sym("def"),
      sexp(al_sym("f"), al_sym("!e")),
      sexp(
        sexp(al_sym("g"), sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e"))),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      al_sym("i64"),
      sexp(
        al_sym("let"),
        sexp(
          sexp(
            sexp(al_sym("h"), sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e"))),
            al_sym("g")
          )
        ),
        al_sym("n")
      )
    ),
    sexp(
      al_sym("def"),
      sexp(al_sym("f2"), al_sym("!e")),
      sexp(
        sexp(al_sym("g"), sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e"))),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      al_sym("i64"),
      sexp(
        al_sym("fxshl"),
        sexp(
          al_sym("let"),
          sexp(
            sexp(
              sexp(al_sym("h"), sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e"))),
              al_sym("g")
            )
          ),
          al_sym("n")
        ),
        int64_t{3}
      )
    ),
    sexp(
      al_sym("def"),
      sexp(al_sym("f3"), al_sym("!e")),
      sexp(
        sexp(al_sym("g"), sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e"))),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      al_sym("->"),
      al_sym("i64"),
      sexp(
        al_sym("let*"),
        sexp(
          sexp(
            sexp(al_sym("h"), sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e"))),
            al_sym("g")
          )
        ),
        al_sym("n")
      )
    )
  );
  const auto h2_p = xao_parse_program(h2_src);
  const auto h2_ok = al_and(
    al_head(h2_p),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto [of1, sv1, _cr1] = xao_optimize_program_cert_ex(al_tail(h2_p), laws, int64_t{4}, int64_t{250}, nullptr);
        const auto [of2, sv2, cr2] = xao_optimize_program_cert_ex(al_tail(h2_p), laws, int64_t{4}, int64_t{250}, true);
        const auto lt = xao_emit_lean_proof_text(cr2, laws);
        return al_and(
          al_equal(of1, h2_exp),
          [&]() -> AlVal {
            return al_and(
              al_equal(of2, h2_exp),
              [&]() -> AlVal {
                return al_and(
                  (al_at_c<1>(sv1) == int64_t{3}),
                  [&]() -> AlVal {
                    return al_and(
                      (al_at_c<1>(sv2) == int64_t{3}),
                      [&]() -> AlVal {
                        return al_and(
                          (al_at_c<2>(sv2) == int64_t{3}),
                          [&]() -> AlVal {
                            return al_and(
                              xao_str_contains_p(lt, "theorem opt_f_sound"),
                              [&]() -> AlVal {
                                return al_and(
                                  xao_str_contains_p(lt, "theorem opt_f2_sound"),
                                  [&]() -> AlVal {
                                    return xao_str_contains_p(lt, "theorem opt_f3_sound");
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
  const auto h1_src = al_cat("(def h1-a ((u (or i64 str))) (bind (x) (values u) (fx* x 8)))\n", "(def h1-b ((p (pid i64))) (bind (x) (values p) (fx* x 8)))\n", "(def h1-c ((u (or i64 str))) (mv-let (x) (values u) (fx* x 8)))\n", "(def h1-d ((u (or i64 str)) (n i64)) (bind (x y) (values u n) (list (fx* x 8) (fx* y 8))))\n");
  const auto h1_exp = sexp(
    sexp(
      al_sym("def"),
      al_sym("h1-a"),
      sexp(sexp(al_sym("u"), sexp(al_sym("or"), al_sym("i64"), al_sym("str")))),
      sexp(
        al_sym("bind"),
        sexp(al_sym("x")),
        sexp(al_sym("values"), al_sym("u")),
        sexp(al_sym("fx*"), al_sym("x"), int64_t{8})
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("h1-b"),
      sexp(sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64")))),
      sexp(
        al_sym("bind"),
        sexp(al_sym("x")),
        sexp(al_sym("values"), al_sym("p")),
        sexp(al_sym("fx*"), al_sym("x"), int64_t{8})
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("h1-c"),
      sexp(sexp(al_sym("u"), sexp(al_sym("or"), al_sym("i64"), al_sym("str")))),
      sexp(
        al_sym("mv-let"),
        sexp(al_sym("x")),
        sexp(al_sym("values"), al_sym("u")),
        sexp(al_sym("fx*"), al_sym("x"), int64_t{8})
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("h1-d"),
      sexp(
        sexp(al_sym("u"), sexp(al_sym("or"), al_sym("i64"), al_sym("str"))),
        sexp(al_sym("n"), al_sym("i64"))
      ),
      sexp(
        al_sym("bind"),
        sexp(al_sym("x"), al_sym("y")),
        sexp(al_sym("values"), al_sym("u"), al_sym("n")),
        sexp(
          al_sym("list"),
          sexp(al_sym("fx*"), al_sym("x"), int64_t{8}),
          sexp(al_sym("fxshl"), al_sym("y"), int64_t{3})
        )
      )
    )
  );
  const auto h1_ok = xao_st_check_prog("t9a-r2-h1-bind-mv-prog", h1_src, h1_exp, laws);
  const auto m1_src = al_cat("(def ok-p ((x i64)) -> bool t)\n", "(def m1-f ((p pid) (n i64)) -> (pid (or (ok-p n) (= n 0))) (progn (fx+ n 0) p))\n", "(def m1-g ((p pid) (n i64)) -> (pid (or (ok-p n) (ok-p 1))) (progn (fx+ n 0) p))\n", "(def m1-g2 ((p pid) (n i64)) -> (pid (or (ok-p n) (ok-p n))) (progn (fx+ n 0) p))\n", "(def m1-h ((p pid)) -> (pid (or t)) p)\n");
  const auto m1_exp = sexp(
    sexp(
      al_sym("def"),
      al_sym("ok-p"),
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      al_sym("bool"),
      true
    ),
    sexp(
      al_sym("def"),
      al_sym("m1-f"),
      sexp(sexp(al_sym("p"), al_sym("pid")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(
        al_sym("pid"),
        sexp(
          al_sym("or"),
          sexp(al_sym("ok-p"), al_sym("n")),
          sexp(al_sym("="), al_sym("n"), int64_t{0})
        )
      ),
      sexp(al_sym("progn"), al_sym("n"), al_sym("p"))
    ),
    sexp(
      al_sym("def"),
      al_sym("m1-g"),
      sexp(sexp(al_sym("p"), al_sym("pid")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(
        al_sym("pid"),
        sexp(al_sym("or"), sexp(al_sym("ok-p"), al_sym("n")), sexp(al_sym("ok-p"), int64_t{1}))
      ),
      sexp(al_sym("progn"), al_sym("n"), al_sym("p"))
    ),
    sexp(
      al_sym("def"),
      al_sym("m1-g2"),
      sexp(sexp(al_sym("p"), al_sym("pid")), sexp(al_sym("n"), al_sym("i64"))),
      al_sym("->"),
      sexp(
        al_sym("pid"),
        sexp(al_sym("or"), sexp(al_sym("ok-p"), al_sym("n")), sexp(al_sym("ok-p"), al_sym("n")))
      ),
      sexp(al_sym("progn"), al_sym("n"), al_sym("p"))
    ),
    sexp(
      al_sym("def"),
      al_sym("m1-h"),
      sexp(sexp(al_sym("p"), al_sym("pid"))),
      al_sym("->"),
      sexp(al_sym("pid"), sexp(al_sym("or"), true)),
      al_sym("p")
    )
  );
  const auto m1_ok = xao_st_check_prog("t9a-r2-m1-or-pred-prog", m1_src, m1_exp, laws);
  const auto m3_ok = al_and(
    xao_st_check_prog(
      "t9a-r2-m3a-alias-uniq-reject",
      "(type UV (!vec i64))\n(def f ((n i64) (x (or i64 UV)) (p (pid UV))) -> i64 (fx+ n 0))\n",
      sexp(
        sexp(al_sym("type"), al_sym("uv"), sexp(al_sym("!vec"), al_sym("i64"))),
        sexp(
          al_sym("def"),
          al_sym("f"),
          sexp(
            sexp(al_sym("n"), al_sym("i64")),
            sexp(al_sym("x"), sexp(al_sym("or"), al_sym("i64"), al_sym("uv"))),
            sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("uv")))
          ),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
        )
      ),
      laws
    ),
    [&]() -> AlVal {
      return al_and(
        xao_st_check_prog(
          "t9a-r2-m3b-alias-rest-list",
          "(type StrList (list str))\n(def f ((n i64) &rest (xs StrList)) -> i64 !io (fx+ n 0))\n",
          sexp(
            sexp(al_sym("type"), al_sym("strlist"), sexp(al_sym("list"), al_sym("str"))),
            sexp(
              al_sym("def"),
              al_sym("f"),
              sexp(
                sexp(al_sym("n"), al_sym("i64")),
                al_sym("&rest"),
                sexp(al_sym("xs"), al_sym("strlist"))
              ),
              al_sym("->"),
              al_sym("i64"),
              al_sym("!io"),
              al_sym("n")
            )
          ),
          laws
        ),
        [&]() -> AlVal {
          return al_and(
            xao_st_check_prog(
              "t9a-r2-m3c-reserved-pid-alias",
              "(type (pid a) (list a))\n(def f ((n i64) (p (pid i64))) -> i64 (fx+ n 0))\n",
              sexp(
                sexp(
                  al_sym("type"),
                  sexp(al_sym("pid"), al_sym("a")),
                  sexp(al_sym("list"), al_sym("a"))
                ),
                sexp(
                  al_sym("def"),
                  al_sym("f"),
                  sexp(
                    sexp(al_sym("n"), al_sym("i64")),
                    sexp(al_sym("p"), sexp(al_sym("pid"), al_sym("i64")))
                  ),
                  al_sym("->"),
                  al_sym("i64"),
                  sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                )
              ),
              laws
            ),
            [&]() -> AlVal {
              return al_and(
                xao_st_check_prog(
                  "t9a-r2-m3d-bad-alias-nil-nil",
                  "(type U (or nil nil))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                  sexp(
                    sexp(al_sym("type"), al_sym("u"), sexp(al_sym("or"), nullptr, nullptr)),
                    sexp(
                      al_sym("def"),
                      al_sym("f"),
                      sexp(sexp(al_sym("n"), al_sym("i64"))),
                      al_sym("->"),
                      al_sym("i64"),
                      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                    )
                  ),
                  laws
                ),
                [&]() -> AlVal {
                  return al_and(
                    xao_st_check_prog(
                      "t9a-r2-m3e-bad-alias-arity",
                      "(type U (or i64))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                      sexp(
                        sexp(al_sym("type"), al_sym("u"), sexp(al_sym("or"), al_sym("i64"))),
                        sexp(
                          al_sym("def"),
                          al_sym("f"),
                          sexp(sexp(al_sym("n"), al_sym("i64"))),
                          al_sym("->"),
                          al_sym("i64"),
                          sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                        )
                      ),
                      laws
                    ),
                    [&]() -> AlVal {
                      return xao_st_check_prog(
                        "t9a-r2-m3f-cyclic-alias",
                        "(type A B)\n(type B A)\n(def f ((n i64) (x A)) -> i64 (fx+ n 0))\n",
                        sexp(
                          sexp(al_sym("type"), al_sym("a"), al_sym("b")),
                          sexp(al_sym("type"), al_sym("b"), al_sym("a")),
                          sexp(
                            al_sym("def"),
                            al_sym("f"),
                            sexp(sexp(al_sym("n"), al_sym("i64")), sexp(al_sym("x"), al_sym("a"))),
                            al_sym("->"),
                            al_sym("i64"),
                            sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                          )
                        ),
                        laws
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
  const auto m4_l1_ok = al_and(
    al_is_null(xao_type_expr_p_with(
      sexp(al_sym("or"), al_sym("i64"), sexp(al_sym("values"), al_sym("i64"), al_sym("str"))),
      nullptr,
      true
    )),
    [&]() -> AlVal {
      return al_and(
        al_is_null(xao_type_expr_p_with(
          sexp(al_sym("pid"), sexp(al_sym("values"), al_sym("i64"), al_sym("str"))),
          nullptr,
          true
        )),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xao_type_expr_p_with(al_list(al_sym("or"), al_sym("i64"), al_sym("nil")), nullptr, true)),
            [&]() -> AlVal {
              return al_and(
                xao_st_check_prog(
                  "t9a-r2-m4-nested-values-reject",
                  "(def f ((n i64) (x (or i64 (values i64 str))) (p (pid (values i64 str)))) -> i64 (fx+ n 0))\n",
                  sexp(
                    sexp(
                      al_sym("def"),
                      al_sym("f"),
                      sexp(
                        sexp(al_sym("n"), al_sym("i64")),
                        sexp(
                          al_sym("x"),
                          sexp(al_sym("or"), al_sym("i64"), sexp(al_sym("values"), al_sym("i64"), al_sym("str")))
                        ),
                        sexp(
                          al_sym("p"),
                          sexp(al_sym("pid"), sexp(al_sym("values"), al_sym("i64"), al_sym("str")))
                        )
                      ),
                      al_sym("->"),
                      al_sym("i64"),
                      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                    )
                  ),
                  laws
                ),
                [&]() -> AlVal {
                  return xao_st_check_prog(
                    "t9a-r2-l1-escaped-nil-reject",
                    "(def f ((n i64) (x (or i64 |nil|))) -> i64 (fx+ n 0))\n",
                    al_list(
                      al_list(
                        al_sym("def"),
                        al_sym("f"),
                        al_list(
                          sexp(al_sym("n"), al_sym("i64")),
                          al_list(al_sym("x"), al_list(al_sym("or"), al_sym("i64"), al_sym("nil")))
                        ),
                        al_sym("->"),
                        al_sym("i64"),
                        sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                      )
                    ),
                    laws
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto r7 = xao_st_report(
    "t9a-round2-cross-tool-regressions",
    al_and(
      h2_ok,
      [&]() -> AlVal {
        return al_and(
          h1_ok,
          [&]() -> AlVal {
            return al_and(m1_ok, [&]() -> AlVal { return al_and(m3_ok, [&]() -> AlVal { return m4_l1_ok; }); });
          }
        );
      }
    ),
    [&]() -> AlVal {
      if (al_truthy(h2_ok) &&
        al_truthy(h1_ok) &&
        al_truthy(m1_ok) &&
        al_truthy(m3_ok) &&
        al_truthy(m4_l1_ok)) {
        return "HIGH-2, HIGH-1, MEDIUM-1, MEDIUM-3, MEDIUM-4, LOW-1 all verified";
      } else {
        return al_cat("h2=", al_str(h2_ok), " h1=", al_str(h1_ok), " m1=", al_str(m1_ok), " m3=", al_str(m3_ok), " m4l1=", al_str(m4_l1_ok));
      }
    }()
  );
  return r7;
}

/// Check a type-declaration fixture without involving the optimizer or relying on a particular error message.
// local
[[nodiscard]] bool xao_st_invalid_decl_p(std::string src) {
  return al_is_null(al_head(xao_collect_and_validate_aliases(al_tail(xao_parse_program(src)), AlMap{})));
}

/// Self-test Wave-T9B support: !e effect parameters in struct/data/type headers, length-indexed vectors, return-refinement preservation, end-to-end round-trips, and adversarial review regressions (F1..F8).
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xao_st_test_t9b(auto laws, auto tmp_dir, auto certs) {
  const auto tp_a = al_put(AlMap{}, "a", true);
  const auto ep_e = al_put(AlMap{}, "!e", true);
  const auto empty_sym = al_sym("");
  const auto r1 = xao_st_t9b_eparam_headers(laws, tmp_dir, certs, empty_sym);
  const auto r2 = xao_st_t9b_eparam_decls(laws, tmp_dir, certs, tp_a, ep_e);
  const auto r3 = xao_st_t9b_vec_lengths(laws, tmp_dir, certs, tp_a, ep_e);
  const auto r4 = xao_st_t9b_ret_split(laws, tmp_dir, certs, ep_e);
  const auto r5 = xao_st_t9b_e2e(laws, tmp_dir, certs);
  const auto r6 = xao_st_t9b_adversarial(laws, tmp_dir, certs);
  return al_and(
    r1,
    [&]() -> AlVal {
      return al_and(
        r2,
        [&]() -> AlVal {
          return al_and(
            r3,
            [&]() -> AlVal {
              return al_and(r4, [&]() -> AlVal { return al_and(r5, [&]() -> AlVal { return r6; }); });
            }
          );
        }
      );
    }
  );
}

/// t9b part 1: effect parameters !e in struct/defstruct/data/type headers, positives and every forbidden
/// binder class.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xao_st_t9b_eparam_headers([[maybe_unused]] auto laws, [[maybe_unused]] auto tmp_dir, [[maybe_unused]] auto certs, auto empty_sym) {
  const auto hdr_ok = al_and(
    xao_type_hdr_valid_p(sexp(al_sym("router"), al_sym("!e"))),
    [&]() -> AlVal {
      return al_and(
        al_equal(xao_type_hdr_name(sexp(al_sym("router"), al_sym("!e"))), al_sym("router")),
        [&]() -> AlVal {
          return al_and(
            al_equal(xao_type_hdr_params(sexp(al_sym("router"), al_sym("!e"))), sexp(al_sym("!e"))),
            [&]() -> AlVal {
              return al_and(
                al_is_null(xao_type_hdr_tparams(sexp(al_sym("router"), al_sym("!e")))),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xao_type_hdr_eparams(sexp(al_sym("router"), al_sym("!e"))), sexp(al_sym("!e"))),
                    [&]() -> AlVal {
                      return al_and(
                        xao_type_hdr_valid_p(sexp(al_sym("pipe"), al_sym("a"), al_sym("!e"))),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xao_type_hdr_params(sexp(al_sym("pipe"), al_sym("a"), al_sym("!e"))), sexp(al_sym("a"), al_sym("!e"))),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(xao_type_hdr_tparams(sexp(al_sym("pipe"), al_sym("a"), al_sym("!e"))), sexp(al_sym("a"))),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(xao_type_hdr_eparams(sexp(al_sym("pipe"), al_sym("a"), al_sym("!e"))), sexp(al_sym("!e"))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xao_type_hdr_valid_p(sexp(al_sym("handler"), al_sym("!e1"), al_sym("!e2"))),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_equal(xao_type_hdr_eparams(sexp(al_sym("handler"), al_sym("!e1"), al_sym("!e2"))), sexp(al_sym("!e1"), al_sym("!e2"))),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xao_proper_list_all_p(
                                                  sexp(
                                                    al_sym("!io"),
                                                    al_sym("!dyn"),
                                                    al_sym("!fs"),
                                                    al_sym("!fs-ro"),
                                                    al_sym("!fs-rw"),
                                                    al_sym("!net"),
                                                    al_sym("!exec"),
                                                    al_sym("!actors"),
                                                    al_sym("!jit"),
                                                    al_sym("!try"),
                                                    al_sym("!pure"),
                                                    al_sym("!vec"),
                                                    al_sym("!map"),
                                                    al_sym("!i64-vec"),
                                                    al_sym("!f64-vec"),
                                                    al_sym("!f32-vec"),
                                                    al_sym("!i32-vec"),
                                                    al_sym("!u8-vec"),
                                                    al_sym("!")
                                                  ),
                                                  [=](auto binder) -> AlVal {
                                                    return al_is_null(xao_type_hdr_valid_p(al_list(al_sym("router"), binder)));
                                                  }
                                                ),
                                                [&]() -> AlVal {
                                                  return (al_is_null(xao_type_hdr_valid_p(sexp(al_sym("pipe"), true, al_sym("!e")))) &&
                                                    al_is_null(xao_type_hdr_valid_p(sexp(al_sym("pipe"), al_sym("i64"), al_sym("!e")))) &&
                                                    al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), true))) &&
                                                    al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), al_sym("i64")))) &&
                                                    al_is_null(xao_type_hdr_valid_p(sexp(al_sym("router"), al_sym("!e"), al_sym("!e")))) &&
                                                    al_is_null(xao_type_hdr_valid_p(sexp(al_sym("router"), al_sym("!e"), al_sym("!e")))) &&
                                                    al_is_null(xao_type_hdr_valid_p(sexp(al_sym("pipe"), al_sym("a"), al_sym("a")))) &&
                                                    al_is_null(xao_type_hdr_valid_p(sexp(al_sym("pipe"), al_sym("a"), al_sym("a")))) &&
                                                    al_is_null(xao_type_hdr_valid_p(al_list(al_sym("router"), al_sym("!e/x")))) &&
                                                    al_is_null(xao_type_hdr_valid_p(al_list(al_sym("router"), al_sym("!mod/e")))) &&
                                                    al_is_null(xao_type_hdr_valid_p(al_list(al_sym("router"), al_sym("!/")))) &&
                                                    al_is_null(xao_type_hdr_valid_p(al_list(al_sym("pipe"), al_sym("a/b"), al_sym("!e")))) &&
                                                    al_is_null(xao_eparam_sym_p(al_sym("!e/x"))) &&
                                                    al_is_null(xao_fn_hdr_valid_p(al_list(al_sym("f"), al_sym("!e/x")))) &&
                                                    al_is_null(xao_type_hdr_valid_p(sexp(al_sym("router")))) &&
                                                    al_is_null(xao_type_hdr_valid_p(al_list(al_sym("router"), empty_sym))));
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
  const auto r1 = xao_st_report(
    "t9b-eparam-type-headers",
    hdr_ok,
    "struct/data/type !e header binders accepted; caps, unique sigils, reserved binders, duplicates, and '/' rejected"
  );
  return r1;
}

/// t9b part 2: declaration body validation, undeclared !e rejection and arity/use-site validation.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xao_st_t9b_eparam_decls([[maybe_unused]] auto laws, [[maybe_unused]] auto tmp_dir, [[maybe_unused]] auto certs, auto tp_a, auto ep_e) {
  const auto decl_p = xao_parse_program(al_cat("(struct (Router !e) (handler (fn (i64) i64 !e)))\n", "(defstruct (Router2 !e) (handler (fn (i64) i64 !e)))\n", "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n", "(type (Handler !e) (fn (i64) i64 !e))\n", "(type (PipeAlias a !e) (Pipe a !e))\n"));
  const auto decl_ar = al_if(al_truthy(al_head(decl_p)), [&]() { return xao_collect_and_validate_aliases(al_tail(decl_p), AlMap{}); }, [&]() { return al_cons(nullptr, nullptr); });
  const auto decl_al = al_tail(decl_ar);
  const auto tctx_e = xao_make_tctx(ep_e, decl_al);
  const auto tctx_0 = xao_make_tctx(nullptr, decl_al);
  const auto decls_ok = al_and(
    al_head(decl_p),
    [&]() -> AlVal {
      return al_and(
        al_head(decl_ar),
        [&]() -> AlVal {
          return al_and(
            xao_type_expr_p_with_eff(sexp(al_sym("router"), al_sym("!e")), nullptr, tctx_e, true),
            [&]() -> AlVal {
              return al_and(
                xao_type_expr_p_with_eff(sexp(al_sym("router"), al_sym("!io")), nullptr, tctx_0, true),
                [&]() -> AlVal {
                  return al_and(
                    xao_type_expr_p_with_eff(sexp(al_sym("router"), al_sym("!pure")), nullptr, tctx_0, true),
                    [&]() -> AlVal {
                      return al_and(
                        xao_type_expr_p_with_eff(sexp(al_sym("router"), nullptr), nullptr, tctx_0, true),
                        [&]() -> AlVal {
                          return al_and(
                            xao_type_expr_p_with_eff(
                              sexp(al_sym("router"), sexp(al_sym("!io"), al_sym("!fs-ro"))),
                              nullptr,
                              tctx_0,
                              true
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xao_type_expr_p_with_eff(
                                  sexp(al_sym("router"), sexp(al_sym("!io"), al_sym("!e"))),
                                  nullptr,
                                  tctx_e,
                                  true
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xao_type_expr_p_with_eff(sexp(al_sym("router2"), al_sym("!io")), nullptr, tctx_0, true),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xao_type_expr_p_with_eff(
                                          sexp(al_sym("pipe"), al_sym("i64"), al_sym("!e")),
                                          nullptr,
                                          tctx_e,
                                          true
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xao_type_expr_p_with_eff(
                                              sexp(al_sym("pipe"), al_sym("a"), al_sym("!e")),
                                              tp_a,
                                              tctx_e,
                                              true
                                            ),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xao_type_expr_p_with_eff(
                                                  sexp(al_sym("pipe"), sexp(al_sym("i64-vec"), int64_t{4}), al_sym("!io")),
                                                  nullptr,
                                                  tctx_0,
                                                  true
                                                ),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xao_type_expr_p_with_eff(sexp(al_sym("handler"), al_sym("!e")), nullptr, tctx_e, true),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xao_type_expr_p_with_eff(sexp(al_sym("handler"), al_sym("!io")), nullptr, tctx_0, true),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xao_type_expr_p_with_eff(
                                                              sexp(al_sym("handler"), sexp(al_sym("!io"), al_sym("!e"))),
                                                              nullptr,
                                                              tctx_e,
                                                              true
                                                            ),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xao_type_expr_p_with_eff(
                                                                  sexp(al_sym("pipealias"), al_sym("i64"), al_sym("!e")),
                                                                  nullptr,
                                                                  tctx_e,
                                                                  true
                                                                ),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xao_type_expr_p_with_eff(sexp(al_sym("extrouter"), al_sym("!e")), nullptr, ep_e, true),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        xao_type_expr_p_with_eff(
                                                                          sexp(al_sym("extrouter"), al_sym("!io")),
                                                                          nullptr,
                                                                          nullptr,
                                                                          true
                                                                        ),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            xao_type_expr_p_with_eff(
                                                                              sexp(al_sym("extpipe"), al_sym("i64"), al_sym("!e")),
                                                                              nullptr,
                                                                              ep_e,
                                                                              true
                                                                            ),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                xao_type_expr_p_with_eff(
                                                                                  sexp(al_sym("extrouter"), sexp(al_sym("!io"), al_sym("!e"))),
                                                                                  nullptr,
                                                                                  ep_e,
                                                                                  true
                                                                                ),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    al_is_null(xao_type_expr_p_with_eff(
                                                                                      sexp(al_sym("extrouter"), al_sym("!e")),
                                                                                      nullptr,
                                                                                      nullptr,
                                                                                      true
                                                                                    )),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        al_is_null(xao_type_expr_p_with_eff(sexp(al_sym("extrouter"), al_sym("!vec")), nullptr, ep_e, true)),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            al_is_null(xao_type_expr_p_with_eff(
                                                                                              sexp(al_sym("extrouter"), sexp(al_sym("!vec"), al_sym("i64"))),
                                                                                              nullptr,
                                                                                              ep_e,
                                                                                              true
                                                                                            )),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                al_is_null(xao_type_expr_p_with_eff(al_sym("router"), nullptr, tctx_e, true)),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_and(
                                                                                                    al_is_null(xao_type_expr_p_with_eff(sexp(al_sym("router")), nullptr, tctx_e, true)),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_and(
                                                                                                        al_is_null(xao_type_expr_p_with_eff(
                                                                                                          sexp(al_sym("router"), al_sym("!io"), al_sym("!fs")),
                                                                                                          nullptr,
                                                                                                          tctx_e,
                                                                                                          true
                                                                                                        )),
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_and(
                                                                                                            al_is_null(xao_type_expr_p_with_eff(sexp(al_sym("router"), al_sym("i64")), nullptr, tctx_e, true)),
                                                                                                            [&]() -> AlVal {
                                                                                                              return al_and(
                                                                                                                al_is_null(xao_type_expr_p_with_eff(sexp(al_sym("router"), al_sym("!vec")), nullptr, tctx_e, true)),
                                                                                                                [&]() -> AlVal {
                                                                                                                  return al_and(
                                                                                                                    al_is_null(xao_type_expr_p_with_eff(sexp(al_sym("router"), al_sym("!e")), nullptr, tctx_0, true)),
                                                                                                                    [&]() -> AlVal {
                                                                                                                      return al_and(
                                                                                                                        al_is_null(xao_type_expr_p_with_eff(sexp(al_sym("pipe"), al_sym("i64")), nullptr, tctx_e, true)),
                                                                                                                        [&]() -> AlVal {
                                                                                                                          return al_and(
                                                                                                                            al_is_null(xao_type_expr_p_with_eff(
                                                                                                                              sexp(al_sym("pipe"), al_sym("!io"), al_sym("i64")),
                                                                                                                              nullptr,
                                                                                                                              tctx_e,
                                                                                                                              true
                                                                                                                            )),
                                                                                                                            [&]() -> AlVal {
                                                                                                                              return al_and(
                                                                                                                                al_is_null(xao_type_expr_p_with_eff(
                                                                                                                                  sexp(al_sym("pipe"), sexp(al_sym("!vec"), al_sym("i64")), al_sym("!io")),
                                                                                                                                  nullptr,
                                                                                                                                  tctx_0,
                                                                                                                                  true
                                                                                                                                )),
                                                                                                                                [&]() -> AlVal {
                                                                                                                                  return al_and(
                                                                                                                                    al_is_null(xao_type_expr_p_with_eff(al_sym("handler"), nullptr, tctx_e, true)),
                                                                                                                                    [&]() -> AlVal {
                                                                                                                                      return al_and(
                                                                                                                                        al_is_null(xao_type_expr_p_with_eff(sexp(al_sym("handler")), nullptr, tctx_e, true)),
                                                                                                                                        [&]() -> AlVal {
                                                                                                                                          return al_and(
                                                                                                                                            al_is_null(xao_type_expr_p_with_eff(sexp(al_sym("handler"), al_sym("i64")), nullptr, tctx_e, true)),
                                                                                                                                            [&]() -> AlVal {
                                                                                                                                              return al_and(
                                                                                                                                                al_is_null(xao_type_expr_p_with_eff(sexp(al_sym("handler"), al_sym("!e")), nullptr, tctx_0, true)),
                                                                                                                                                [&]() -> AlVal {
                                                                                                                                                  return xao_proper_list_all_p(
                                                                                                                                                    sexp(
                                                                                                                                                      "(struct (Router !e) (handler (fn (i64) i64 !other)))",
                                                                                                                                                      "(struct Router (handler (fn (i64) i64 !e)))",
                                                                                                                                                      "(defstruct (Router !e) (handler (fn (i64) i64 !bad)))",
                                                                                                                                                      "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !other))))",
                                                                                                                                                      "(data (Pipe a) (PNone) (PStep (f (fn (a) a !e))))",
                                                                                                                                                      "(type (Handler !e) (fn (i64) i64 !other))",
                                                                                                                                                      "(type Handler (fn (i64) i64 !e))",
                                                                                                                                                      "(struct (Bad !e) (x !e))",
                                                                                                                                                      "(type (Bad !e) !e)"
                                                                                                                                                    ),
                                                                                                                                                    [=](auto src) -> AlVal {
                                                                                                                                                      return xao_st_invalid_decl_p(al_narrow<std::string>(src));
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
  const auto r2 = xao_st_report(
    "t9b-eparam-decls-and-uses",
    decls_ok,
    "struct/defstruct/data/type !e bodies, arity, and use-site validation verified"
  );
  return r2;
}

/// t9b part 3: length-indexed vectors, bounds 0..1048576 and negatives.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xao_st_t9b_vec_lengths([[maybe_unused]] auto laws, [[maybe_unused]] auto tmp_dir, [[maybe_unused]] auto certs, auto tp_a, auto ep_e) {
  const auto vlen_ok = al_and(
    xao_proper_list_all_p(
      sexp(
        "i64-vec",
        "!i64-vec",
        "f64-vec",
        "!f64-vec",
        "f32-vec",
        "!f32-vec",
        "i32-vec",
        "!i32-vec",
        "u8-vec",
        "!u8-vec"
      ),
      [=](auto name) -> AlVal {
        return xao_builtin_type_ctor_p(name);
      }
    ),
    [&]() -> AlVal {
      return al_and(
        xao_type_expr_p_with(sexp(al_sym("vec"), al_sym("i64"), int64_t{0}), nullptr, nullptr),
        [&]() -> AlVal {
          return al_and(
            xao_type_expr_p_with(sexp(al_sym("vec"), al_sym("i64"), int64_t{4}), nullptr, nullptr),
            [&]() -> AlVal {
              return al_and(
                xao_type_expr_p_with(
                  sexp(al_sym("vec"), al_sym("i64"), int64_t{1048576}),
                  nullptr,
                  nullptr
                ),
                [&]() -> AlVal {
                  return al_and(
                    xao_type_expr_p_with(sexp(al_sym("vec"), al_sym("a"), int64_t{4}), tp_a, nullptr),
                    [&]() -> AlVal {
                      return al_and(
                        xao_proper_list_all_p(
                          sexp(
                            sexp(al_sym("vec"), sexp(al_sym("i64-vec"), int64_t{4}), int64_t{8}),
                            sexp(al_sym("!vec"), al_sym("i64"), int64_t{0}),
                            sexp(al_sym("!vec"), al_sym("i64"), int64_t{4}),
                            sexp(al_sym("!vec"), al_sym("i64"), int64_t{1048576}),
                            sexp(al_sym("i64-vec"), int64_t{0}),
                            sexp(al_sym("i64-vec"), int64_t{4}),
                            sexp(al_sym("i64-vec"), int64_t{1048576}),
                            sexp(al_sym("!i64-vec"), int64_t{4}),
                            sexp(al_sym("f64-vec"), int64_t{8}),
                            sexp(al_sym("!f64-vec"), int64_t{8}),
                            sexp(al_sym("f32-vec"), int64_t{3}),
                            sexp(al_sym("!f32-vec"), int64_t{3}),
                            sexp(al_sym("i32-vec"), int64_t{2}),
                            sexp(al_sym("!i32-vec"), int64_t{2}),
                            sexp(al_sym("u8-vec"), int64_t{16}),
                            sexp(al_sym("!u8-vec"), int64_t{16}),
                            sexp(al_sym("list"), sexp(al_sym("i64-vec"), int64_t{4})),
                            sexp(al_sym("or"), sexp(al_sym("i64-vec"), int64_t{4}), al_sym("str")),
                            sexp(al_sym("pid"), sexp(al_sym("u8-vec"), int64_t{16}))
                          ),
                          [=](auto ty) -> AlVal {
                            return xao_type_expr_p_with(ty, nullptr, nullptr);
                          }
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xao_type_expr_p_with_eff(
                              sexp(
                                al_sym("fn"),
                                sexp(sexp(al_sym("f32-vec"), int64_t{4})),
                                sexp(al_sym("f64-vec"), int64_t{4}),
                                al_sym("!e")
                              ),
                              nullptr,
                              ep_e,
                              nullptr
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xao_proper_list_all_p(
                                  sexp(
                                    sexp(al_sym("i64-vec"), int64_t{-1}),
                                    sexp(al_sym("!i64-vec"), int64_t{-1}),
                                    sexp(al_sym("vec"), al_sym("i64"), int64_t{-1}),
                                    sexp(al_sym("!vec"), al_sym("i64"), int64_t{-1}),
                                    sexp(al_sym("f64-vec"), int64_t{-5}),
                                    sexp(al_sym("i64-vec"), int64_t{1048577}),
                                    sexp(al_sym("!vec"), al_sym("i64"), int64_t{1048577}),
                                    sexp(al_sym("u8-vec"), int64_t{1048577}),
                                    sexp(al_sym("i64-vec"), al_big_int("999999999999999999999999999"))
                                  ),
                                  [=](auto ty) -> AlVal {
                                    return al_is_null(xao_type_expr_p_with(ty, nullptr, true));
                                  }
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_null(xao_type_expr_p_with(al_list(al_sym("i64-vec"), al_f64("4.0")), nullptr, true)),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xao_proper_list_all_p(
                                          sexp(
                                            sexp(al_sym("i64-vec"), sexp(al_sym("%f64"), "4.0")),
                                            sexp(al_sym("i64-vec"), "4"),
                                            sexp(al_sym("i64-vec"), al_sym("n")),
                                            sexp(al_sym("vec"), al_sym("i64"), al_sym("str")),
                                            sexp(al_sym("i64-vec")),
                                            sexp(al_sym("!i64-vec")),
                                            sexp(al_sym("i64-vec"), int64_t{4}, int64_t{5}),
                                            sexp(al_sym("vec"), al_sym("i64"), int64_t{4}, int64_t{5}),
                                            sexp(al_sym("!vec"), al_sym("i64"), int64_t{4}, int64_t{5}),
                                            sexp(al_sym("list"), sexp(al_sym("!i64-vec"), int64_t{4})),
                                            sexp(al_sym("vec"), sexp(al_sym("!i64-vec"), int64_t{4}), int64_t{2}),
                                            sexp(al_sym("vec"), sexp(al_sym("!vec"), al_sym("i64"), int64_t{4}), int64_t{2}),
                                            sexp(al_sym("or"), sexp(al_sym("!i64-vec"), int64_t{4}), al_sym("str")),
                                            sexp(al_sym("pid"), sexp(al_sym("!u8-vec"), int64_t{16}))
                                          ),
                                          [=](auto ty) -> AlVal {
                                            return al_is_null(xao_type_expr_p_with(ty, nullptr, true));
                                          }
                                        ),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_is_null(xao_valid_lambda_form_p(
                                              sexp(
                                                al_sym("lambda"),
                                                sexp(sexp(al_sym("v"), sexp(al_sym("!i64-vec"), int64_t{4}))),
                                                al_sym("v")
                                              )
                                            )),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_is_null(xao_valid_lambda_form_p(
                                                  sexp(
                                                    al_sym("lambda"),
                                                    sexp(al_sym("v")),
                                                    al_sym("->"),
                                                    sexp(al_sym("!i64-vec"), int64_t{4}),
                                                    al_sym("v")
                                                  )
                                                )),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    xao_valid_lambda_form_p(
                                                      sexp(
                                                        al_sym("lambda"),
                                                        sexp(sexp(al_sym("v"), sexp(al_sym("i64-vec"), int64_t{4}))),
                                                        al_sym("->"),
                                                        sexp(al_sym("i64-vec"), int64_t{4}),
                                                        al_sym("v")
                                                      )
                                                    ),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_is_null(xao_pure_expr_p(
                                                          sexp(
                                                            al_sym("bind"),
                                                            sexp(sexp(al_sym("v"), sexp(al_sym("!vec"), al_sym("i64"), int64_t{4}))),
                                                            al_sym("q"),
                                                            al_sym("v")
                                                          )
                                                        )),
                                                        [&]() -> AlVal {
                                                          return xao_pure_expr_p(
                                                            sexp(
                                                              al_sym("bind"),
                                                              sexp(sexp(al_sym("v"), sexp(al_sym("i64-vec"), int64_t{4}))),
                                                              al_sym("q"),
                                                              al_sym("v")
                                                            )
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
  const auto r3 = xao_st_report(
    "t9b-length-indexed-vecs",
    vlen_ok,
    "length-indexed vec/!vec/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec validation and bounds enforced"
  );
  return r3;
}

/// t9b part 4: return-refinement splitting and xao-user-struct-ret-p never strip a length or !e.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xao_st_t9b_ret_split([[maybe_unused]] auto laws, [[maybe_unused]] auto tmp_dir, [[maybe_unused]] auto certs, auto ep_e) {
  const auto split_ok = al_and(
    xao_proper_list_all_p(
      sexp(
        sexp(al_sym("i64-vec"), int64_t{4}),
        sexp(al_sym("i64-vec"), sexp(al_sym("%f64"), "4.0")),
        sexp(al_sym("!i64-vec"), int64_t{4}),
        sexp(al_sym("f64-vec"), int64_t{8}),
        sexp(al_sym("!f64-vec"), int64_t{8}),
        sexp(al_sym("f32-vec"), int64_t{3}),
        sexp(al_sym("i32-vec"), int64_t{2}),
        sexp(al_sym("u8-vec"), int64_t{16}),
        sexp(al_sym("!u8-vec"), int64_t{16}),
        sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
        sexp(al_sym("!vec"), al_sym("i64"), int64_t{4})
      ),
      [=](auto ty) -> AlVal {
        return xao_st_unsplit_type_p(ty);
      }
    ),
    [&]() -> AlVal {
      return al_and(
        al_equal(xao_split_ret_refinement_with(
          sexp(
            sexp(al_sym("i64-vec"), int64_t{4}),
            sexp(al_sym(">"), sexp(al_sym("i64-vec-len"), al_sym("result")), int64_t{0})
          ),
          nullptr
        ), al_cons(sexp(al_sym("i64-vec"), int64_t{4}), sexp(al_sym(">"), sexp(al_sym("i64-vec-len"), al_sym("result")), int64_t{0}))),
        [&]() -> AlVal {
          return al_and(
            al_equal(xao_split_ret_refinement_with(
              sexp(
                sexp(al_sym("!i64-vec"), int64_t{4}),
                sexp(al_sym(">"), sexp(al_sym("i64-vec-len"), al_sym("result")), int64_t{0})
              ),
              nullptr
            ), al_cons(sexp(al_sym("!i64-vec"), int64_t{4}), sexp(al_sym(">"), sexp(al_sym("i64-vec-len"), al_sym("result")), int64_t{0}))),
            [&]() -> AlVal {
              return al_and(
                al_equal(xao_split_ret_refinement_with(
                  sexp(
                    sexp(al_sym("vec"), al_sym("i64"), int64_t{4}),
                    sexp(al_sym(">"), sexp(al_sym("vec-len"), al_sym("result")), int64_t{0})
                  ),
                  nullptr
                ), al_cons(sexp(al_sym("vec"), al_sym("i64"), int64_t{4}), sexp(al_sym(">"), sexp(al_sym("vec-len"), al_sym("result")), int64_t{0}))),
                [&]() -> AlVal {
                  return al_and(
                    al_equal(xao_split_ret_refinement_with(
                      sexp(
                        al_sym("i64-vec"),
                        sexp(al_sym(">"), sexp(al_sym("i64-vec-len"), al_sym("result")), int64_t{0})
                      ),
                      nullptr
                    ), al_cons(al_sym("i64-vec"), sexp(al_sym(">"), sexp(al_sym("i64-vec-len"), al_sym("result")), int64_t{0}))),
                    [&]() -> AlVal {
                      return al_and(
                        al_equal(xao_split_ret_refinement_with_eff(sexp(al_sym("router"), al_sym("!e")), nullptr, ep_e), al_cons(sexp(al_sym("router"), al_sym("!e")), nullptr)),
                        [&]() -> AlVal {
                          return al_and(
                            al_equal(xao_split_ret_refinement_with_eff(
                              sexp(al_sym("router"), al_sym("!io")),
                              nullptr,
                              nullptr
                            ), al_cons(sexp(al_sym("router"), al_sym("!io")), nullptr)),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(xao_split_ret_refinement_with_eff(
                                  sexp(al_sym("router"), sexp(al_sym("!io"), al_sym("!e"))),
                                  nullptr,
                                  ep_e
                                ), al_cons(sexp(al_sym("router"), sexp(al_sym("!io"), al_sym("!e"))), nullptr)),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(xao_split_ret_refinement_with_eff(
                                      sexp(
                                        sexp(al_sym("router"), al_sym("!e")),
                                        sexp(al_sym("not"), sexp(al_sym("null"), al_sym("result")))
                                      ),
                                      nullptr,
                                      ep_e
                                    ), al_cons(sexp(al_sym("router"), al_sym("!e")), sexp(al_sym("not"), sexp(al_sym("null"), al_sym("result"))))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_equal(xao_split_ret_refinement_with_eff(
                                          sexp(al_sym("pipe"), al_sym("i64"), al_sym("!e")),
                                          nullptr,
                                          ep_e
                                        ), al_cons(sexp(al_sym("pipe"), al_sym("i64"), al_sym("!e")), nullptr)),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_equal(xao_split_ret_refinement_with(
                                              sexp(al_sym("option"), sexp(al_sym("i64-vec"), int64_t{4})),
                                              nullptr
                                            ), al_cons(sexp(al_sym("option"), sexp(al_sym("i64-vec"), int64_t{4})), nullptr)),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_equal(xao_split_ret_refinement_with_eff(
                                                  sexp(al_sym("option"), sexp(al_sym("router"), al_sym("!e"))),
                                                  nullptr,
                                                  ep_e
                                                ), al_cons(sexp(al_sym("option"), sexp(al_sym("router"), al_sym("!e"))), nullptr)),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_equal(xao_split_ret_refinement_with(
                                                      sexp(
                                                        al_sym("pid"),
                                                        sexp(al_sym("or"), sexp(al_sym("i64-vec"), int64_t{4}), al_sym("str"))
                                                      ),
                                                      nullptr
                                                    ), al_cons(sexp(
                                                      al_sym("pid"),
                                                      sexp(al_sym("or"), sexp(al_sym("i64-vec"), int64_t{4}), al_sym("str"))
                                                    ), nullptr)),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_equal(xao_split_ret_refinement_with(
                                                          sexp(
                                                            al_sym("list"),
                                                            sexp(al_sym("or"), sexp(al_sym("vec"), al_sym("i64"), int64_t{4}), al_sym("str"))
                                                          ),
                                                          nullptr
                                                        ), al_cons(sexp(
                                                          al_sym("list"),
                                                          sexp(al_sym("or"), sexp(al_sym("vec"), al_sym("i64"), int64_t{4}), al_sym("str"))
                                                        ), nullptr)),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            al_is_null(xao_user_struct_ret_p(sexp(al_sym("i64-vec"), int64_t{4}))),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                al_is_null(xao_user_struct_ret_p(sexp(al_sym("!i64-vec"), int64_t{4}))),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    al_is_null(xao_user_struct_ret_p(sexp(al_sym("f64-vec"), int64_t{8}))),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        al_is_null(xao_user_struct_ret_p(sexp(al_sym("!u8-vec"), int64_t{16}))),
                                                                        [&]() -> AlVal {
                                                                          return al_and(
                                                                            al_is_null(xao_user_struct_ret_p(sexp(al_sym("vec"), al_sym("i64"), int64_t{4}))),
                                                                            [&]() -> AlVal {
                                                                              return al_and(
                                                                                al_is_null(xao_user_struct_ret_p(sexp(al_sym("!vec"), al_sym("i64"), int64_t{4}))),
                                                                                [&]() -> AlVal {
                                                                                  return al_and(
                                                                                    al_is_null(xao_user_struct_ret_p(
                                                                                      sexp(
                                                                                        sexp(al_sym("i64-vec"), int64_t{4}),
                                                                                        sexp(al_sym(">"), sexp(al_sym("i64-vec-len"), al_sym("result")), int64_t{0})
                                                                                      )
                                                                                    )),
                                                                                    [&]() -> AlVal {
                                                                                      return al_and(
                                                                                        xao_user_struct_ret_p_with_eff(sexp(al_sym("router"), al_sym("!e")), nullptr, ep_e),
                                                                                        [&]() -> AlVal {
                                                                                          return al_and(
                                                                                            xao_user_struct_ret_p_with_eff(
                                                                                              sexp(al_sym("pipe"), al_sym("i64"), al_sym("!e")),
                                                                                              nullptr,
                                                                                              ep_e
                                                                                            ),
                                                                                            [&]() -> AlVal {
                                                                                              return al_and(
                                                                                                xao_user_struct_ret_p_with_eff(
                                                                                                  sexp(
                                                                                                    sexp(al_sym("router"), al_sym("!e")),
                                                                                                    sexp(al_sym("not"), sexp(al_sym("null"), al_sym("result")))
                                                                                                  ),
                                                                                                  nullptr,
                                                                                                  ep_e
                                                                                                ),
                                                                                                [&]() -> AlVal {
                                                                                                  return ((!(al_is_null(al_head(xao_parse_program("(def f ((v (i64-vec 4))) -> (i64-vec 4) (->> v))"))))) &&
                                                                                                    (!(al_is_null(al_head(xao_parse_program("(def f ((v (i64-vec 4))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (->> v))"))))) &&
                                                                                                    al_is_null(al_head(xao_parse_program("(def f ((v (i64-vec 4))) -> ((i64-vec 4) (->>)) v)"))) &&
                                                                                                    al_is_null(al_head(xao_parse_program("(def (f !e) ((r (Router !e))) -> ((Router !e) (->>)) !e r)"))));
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
  const auto r4 = xao_st_report(
    "t9b-ret-split-no-strip",
    split_ok,
    "-> (i64-vec 4) and -> (Router !e) preserved unsplit; true refinements and xao-user-struct-ret-p exact"
  );
  return r4;
}

/// t9b part 5: parse, optimize, format and reparse round-trip plus fail-closed negatives.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xao_st_t9b_e2e(auto laws, [[maybe_unused]] auto tmp_dir, [[maybe_unused]] auto certs) {
  const auto rt_src = al_cat("(struct (Router !e) (handler (fn (i64) i64 !e)))\n", "(defstruct (FixedBuf !e) (buf (i64-vec 4)) (cb (fn ((i64-vec 4)) (i64-vec 4) !e)))\n", "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !e))))\n", "(type (Handler !e) (fn (i64) i64 !e))\n", "(type Vec4 (i64-vec 4))\n", "(def (use-router !e) ((r (Router !e)) (h (Handler !e)) (n i64)) -> (Router !e) !e (progn (funcall h (fx+ 1 2)) r))\n", "(def use-router-io ((r (Router !io)) (p (Pipe i64 !io)) (n i64)) -> i64 !io (fx+ n 0))\n", "(def (use-pipe a !e) ((p (Pipe a !e)) (n i64)) -> (Pipe a !e) !e (let (((q (Pipe a !e)) p)) (progn (fx+ 2 3) q)))\n", "(def use-v4-ret ((v (i64-vec 4)) (n i64)) -> (i64-vec 4) (progn (fx+ n 0) v))\n", "(def use-v4 ((v (i64-vec 4)) (u (!vec i64 4)) (n i64) &rest (xs (list (u8-vec 16)))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (let (((tmp (!i64-vec 4)) (i64-vec-make 4 (fx+ n 0)))) (bind ((f (f64-vec 8))) (values (f64-vec-make 8 0.0)) (progn (funcall (lambda ((w (f32-vec 3))) -> (f32-vec 3) w) (f32-vec-make 3 0.0)) (fx* v 8) v))))\n");
  const auto rt_exp = al_cat("(struct (router !e) (handler (fn (i64) i64 !e)))\n\n", "(defstruct (fixedbuf !e) (buf (i64-vec 4)) (cb (fn ((i64-vec 4)) (i64-vec 4) !e)))\n\n", "(data (pipe a !e) (pnone) (pstep (f (fn (a) a !e))))\n\n", "(type (handler !e) (fn (i64) i64 !e))\n\n", "(type vec4 (i64-vec 4))\n\n", "(def (use-router !e) ((r (router !e)) (h (handler !e)) (n i64)) -> (router !e) !e (progn (funcall h 3) r))\n\n", "(def use-router-io ((r (router !io)) (p (pipe i64 !io)) (n i64)) -> i64 !io n)\n\n", "(def (use-pipe a !e) ((p (pipe a !e)) (n i64)) -> (pipe a !e) !e (let (((q (pipe a !e)) p)) (progn 5 q)))\n\n", "(def use-v4-ret ((v (i64-vec 4)) (n i64)) -> (i64-vec 4) (progn n v))\n\n", "(def use-v4 ((v (i64-vec 4)) (u (!vec i64 4)) (n i64) &rest (xs (list (u8-vec 16)))) -> ((i64-vec 4) (> (i64-vec-len result) 0)) (let (((tmp (!i64-vec 4)) (i64-vec-make 4 n))) (bind ((f (f64-vec 8))) (values (f64-vec-make 8 0.0)) (progn (funcall (lambda ((w (f32-vec 3))) -> (f32-vec 3) w) (f32-vec-make 3 0.0)) (fx* v 8) v))))\n");
  const auto rt_p1 = xao_parse_program(rt_src);
  const auto rt_e2e_ok = al_and(
    al_head(rt_p1),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto [of, _dc, rcnt, vcnt, _on, _nn] = xao_optimize_program(al_tail(rt_p1), laws, int64_t{4}, int64_t{250});
        const auto txt = xao_format_out(of);
        const auto rt_p2 = xao_parse_program(txt);
        return al_and(
          (rcnt == vcnt),
          [&]() -> AlVal {
            return al_and(
              (rcnt == int64_t{5}),
              [&]() -> AlVal {
                return al_and(
                  al_equal(txt, rt_exp),
                  [&]() -> AlVal {
                    return al_and(al_head(rt_p2), [&]() -> AlVal { return al_equal(al_tail(rt_p2), of); });
                  }
                );
              }
            );
          }
        );
      }();
    }
  );
  const auto neg_ok = al_and(
    xao_st_check_prog(
      "t9b-neg-bad-struct-hdr-cap",
      "(struct (Router !io) (h (fn (i64) i64 !io)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
      sexp(
        sexp(
          al_sym("struct"),
          sexp(al_sym("router"), al_sym("!io")),
          sexp(al_sym("h"), sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!io")))
        ),
        sexp(
          al_sym("def"),
          al_sym("f"),
          sexp(sexp(al_sym("n"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
        )
      ),
      laws
    ),
    [&]() -> AlVal {
      return al_and(
        xao_st_check_prog(
          "t9b-neg-bad-struct-undeclared-eff",
          "(struct (Router !e) (h (fn (i64) i64 !other)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
          sexp(
            sexp(
              al_sym("struct"),
              sexp(al_sym("router"), al_sym("!e")),
              sexp(
                al_sym("h"),
                sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!other"))
              )
            ),
            sexp(
              al_sym("def"),
              al_sym("f"),
              sexp(sexp(al_sym("n"), al_sym("i64"))),
              al_sym("->"),
              al_sym("i64"),
              sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
            )
          ),
          laws
        ),
        [&]() -> AlVal {
          return al_and(
            xao_st_check_prog(
              "t9b-neg-bad-data-undeclared-eff",
              "(data (Pipe a !e) (PNone) (PStep (f (fn (a) a !bad))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
              sexp(
                sexp(
                  al_sym("data"),
                  sexp(al_sym("pipe"), al_sym("a"), al_sym("!e")),
                  sexp(al_sym("pnone")),
                  sexp(
                    al_sym("pstep"),
                    sexp(al_sym("f"), sexp(al_sym("fn"), sexp(al_sym("a")), al_sym("a"), al_sym("!bad")))
                  )
                ),
                sexp(
                  al_sym("def"),
                  al_sym("f"),
                  sexp(sexp(al_sym("n"), al_sym("i64"))),
                  al_sym("->"),
                  al_sym("i64"),
                  sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                )
              ),
              laws
            ),
            [&]() -> AlVal {
              return al_and(
                xao_st_check_prog(
                  "t9b-neg-bad-type-undeclared-eff",
                  "(type (Handler !e) (fn (i64) i64 !bad))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                  sexp(
                    sexp(
                      al_sym("type"),
                      sexp(al_sym("handler"), al_sym("!e")),
                      sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!bad"))
                    ),
                    sexp(
                      al_sym("def"),
                      al_sym("f"),
                      sexp(sexp(al_sym("n"), al_sym("i64"))),
                      al_sym("->"),
                      al_sym("i64"),
                      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                    )
                  ),
                  laws
                ),
                [&]() -> AlVal {
                  return al_and(
                    xao_st_check_prog(
                      "t9b-neg-use-arity-mismatch",
                      "(struct (Router !e) (h (fn (i64) i64 !e)))\n(def f ((r (Router !io !fs)) (n i64)) -> i64 (fx+ n 0))\n",
                      sexp(
                        sexp(
                          al_sym("struct"),
                          sexp(al_sym("router"), al_sym("!e")),
                          sexp(al_sym("h"), sexp(al_sym("fn"), sexp(al_sym("i64")), al_sym("i64"), al_sym("!e")))
                        ),
                        sexp(
                          al_sym("def"),
                          al_sym("f"),
                          sexp(
                            sexp(al_sym("r"), sexp(al_sym("router"), al_sym("!io"), al_sym("!fs"))),
                            sexp(al_sym("n"), al_sym("i64"))
                          ),
                          al_sym("->"),
                          al_sym("i64"),
                          sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                        )
                      ),
                      laws
                    ),
                    [&]() -> AlVal {
                      return al_and(
                        xao_st_check_prog(
                          "t9b-neg-bad-vec-len-neg",
                          "(def f ((v (i64-vec -1)) (n i64)) -> i64 (fx+ n 0))\n",
                          sexp(
                            sexp(
                              al_sym("def"),
                              al_sym("f"),
                              sexp(
                                sexp(al_sym("v"), sexp(al_sym("i64-vec"), int64_t{-1})),
                                sexp(al_sym("n"), al_sym("i64"))
                              ),
                              al_sym("->"),
                              al_sym("i64"),
                              sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                            )
                          ),
                          laws
                        ),
                        [&]() -> AlVal {
                          return al_and(
                            xao_st_check_prog(
                              "t9b-neg-bad-vec-len-over",
                              "(def f ((n i64)) -> (u8-vec 1048577) (fx+ n 0))\n",
                              sexp(
                                sexp(
                                  al_sym("def"),
                                  al_sym("f"),
                                  sexp(sexp(al_sym("n"), al_sym("i64"))),
                                  al_sym("->"),
                                  sexp(al_sym("u8-vec"), int64_t{1048577}),
                                  sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                                )
                              ),
                              laws
                            ),
                            [&]() -> AlVal {
                              return al_and(
                                xao_st_check_prog(
                                  "t9b-neg-nested-uniq-vec-len",
                                  "(def f ((xs (list (!i64-vec 4))) (n i64)) -> i64 (fx+ n 0))\n",
                                  sexp(
                                    sexp(
                                      al_sym("def"),
                                      al_sym("f"),
                                      sexp(
                                        sexp(al_sym("xs"), sexp(al_sym("list"), sexp(al_sym("!i64-vec"), int64_t{4}))),
                                        sexp(al_sym("n"), al_sym("i64"))
                                      ),
                                      al_sym("->"),
                                      al_sym("i64"),
                                      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                                    )
                                  ),
                                  laws
                                ),
                                [&]() -> AlVal {
                                  return al_and(
                                    xao_st_check_prog(
                                      "t9b-neg-ret-union-bad-vec-len",
                                      "(def f ((n i64)) -> (pid (or (i64-vec -1) str)) (fx+ n 0))\n",
                                      sexp(
                                        sexp(
                                          al_sym("def"),
                                          al_sym("f"),
                                          sexp(sexp(al_sym("n"), al_sym("i64"))),
                                          al_sym("->"),
                                          sexp(
                                            al_sym("pid"),
                                            sexp(al_sym("or"), sexp(al_sym("i64-vec"), int64_t{-1}), al_sym("str"))
                                          ),
                                          sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                                        )
                                      ),
                                      laws
                                    ),
                                    [&]() -> AlVal {
                                      return xao_st_check_prog(
                                        "t9b-neg-ret-refined-bad-vec-len",
                                        "(def f ((n i64)) -> ((i64-vec -1) (> (i64-vec-len result) 0)) (fx+ n 0))\n",
                                        sexp(
                                          sexp(
                                            al_sym("def"),
                                            al_sym("f"),
                                            sexp(sexp(al_sym("n"), al_sym("i64"))),
                                            al_sym("->"),
                                            sexp(
                                              sexp(al_sym("i64-vec"), int64_t{-1}),
                                              sexp(al_sym(">"), sexp(al_sym("i64-vec-len"), al_sym("result")), int64_t{0})
                                            ),
                                            sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                                          )
                                        ),
                                        laws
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
  const auto r5 = xao_st_report(
    "t9b-e2e-roundtrip-and-negatives",
    al_and(rt_e2e_ok, [&]() -> AlVal { return neg_ok; }),
    al_if((al_truthy(rt_e2e_ok) && al_truthy(neg_ok)), [&]() { return "end-to-end xao-parse-program round-trip preserved all T9B types and fail-closed negatives held"; }, [&]() { return al_cat("e2e=", al_str(rt_e2e_ok), " neg=", al_str(neg_ok)); })
  );
  return r5;
}

/// t9b part 6: adversarial review regressions F1..F8 (F2 defers its Lean kernel check to certs).
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xao_st_t9b_adversarial(auto laws, auto tmp_dir, auto certs) {
  const auto f1_ok = al_and(
    xao_st_check_prog(
      "t9b-f1-reserved-def-t",
      "(def (f T) ((x T) (n i64)) -> i64 (fx+ n 0))\n",
      sexp(
        sexp(
          al_sym("def"),
          sexp(al_sym("f"), true),
          sexp(sexp(al_sym("x"), true), sexp(al_sym("n"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
        )
      ),
      laws
    ),
    [&]() -> AlVal {
      return xao_st_check_prog(
        "t9b-f1-reserved-data-t",
        "(data (Pipe T !e) (PNone) (PStep (f (fn (T) T !e))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
        sexp(
          sexp(
            al_sym("data"),
            sexp(al_sym("pipe"), true, al_sym("!e")),
            sexp(al_sym("pnone")),
            sexp(
              al_sym("pstep"),
              sexp(al_sym("f"), sexp(al_sym("fn"), sexp(true), true, al_sym("!e")))
            )
          ),
          sexp(
            al_sym("def"),
            al_sym("f"),
            sexp(sexp(al_sym("n"), al_sym("i64"))),
            al_sym("->"),
            al_sym("i64"),
            sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
          )
        ),
        laws
      );
    }
  );
  const auto f2_lean = xao_st_t9b_f2_cert(laws);
  const auto f2_ok = al_and(
    (al_len(f2_lean) > int64_t{0}),
    [&]() -> AlVal {
      return al_and(
        xao_str_contains_p(f2_lean, "theorem opt_f_sound"),
        [&]() -> AlVal {
          return al_and(
            xao_str_contains_p(f2_lean, "law_fxmul_8_r_sound"),
            [&]() -> AlVal {
              return ((!(al_truthy(xao_str_contains_p(f2_lean, "congrArg")))) &&
                xao_st_defer_kernel_check(
                  "t9b-f2-lean-kernel-router-let",
                  f2_lean,
                  al_narrow<std::vector<AlVal>>(certs)
                ));
            }
          );
        }
      );
    }
  );
  const auto f3_ok = al_and(
    xao_st_check_prog(
      "t9b-f3-alias-val-slot-eff-reject",
      "(type (Wrap a) (ExtBox a))\n(def f ((x (Wrap !io)) (n i64)) -> i64 (fx+ n 0))\n",
      sexp(
        sexp(
          al_sym("type"),
          sexp(al_sym("wrap"), al_sym("a")),
          sexp(al_sym("extbox"), al_sym("a"))
        ),
        sexp(
          al_sym("def"),
          al_sym("f"),
          sexp(
            sexp(al_sym("x"), sexp(al_sym("wrap"), al_sym("!io"))),
            sexp(al_sym("n"), al_sym("i64"))
          ),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
        )
      ),
      laws
    ),
    [&]() -> AlVal {
      return al_and(
        xao_st_check_prog(
          "t9b-f3-alias-unused-arg-reject",
          "(type (Phantom a) i64)\n(def f ((x (Phantom !io)) (n i64)) -> i64 (fx+ n 0))\n",
          sexp(
            sexp(al_sym("type"), sexp(al_sym("phantom"), al_sym("a")), al_sym("i64")),
            sexp(
              al_sym("def"),
              al_sym("f"),
              sexp(
                sexp(al_sym("x"), sexp(al_sym("phantom"), al_sym("!io"))),
                sexp(al_sym("n"), al_sym("i64"))
              ),
              al_sym("->"),
              al_sym("i64"),
              sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
            )
          ),
          laws
        ),
        [&]() -> AlVal {
          return al_and(
            xao_st_check_prog(
              "t9b-f3-alias-unused-bad-vec-reject",
              "(type (Phantom a) i64)\n(def f ((x (Phantom (i64-vec -1))) (n i64)) -> i64 (fx+ n 0))\n",
              sexp(
                sexp(al_sym("type"), sexp(al_sym("phantom"), al_sym("a")), al_sym("i64")),
                sexp(
                  al_sym("def"),
                  al_sym("f"),
                  sexp(
                    sexp(al_sym("x"), sexp(al_sym("phantom"), sexp(al_sym("i64-vec"), int64_t{-1}))),
                    sexp(al_sym("n"), al_sym("i64"))
                  ),
                  al_sym("->"),
                  al_sym("i64"),
                  sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                )
              ),
              laws
            ),
            [&]() -> AlVal {
              return al_and(
                xao_st_check_prog(
                  "t9b-f3-alias-union-subst-reject",
                  "(type (Opt a) (or a nil))\n(def f ((x (Opt nil)) (n i64)) -> i64 (fx+ n 0))\n",
                  sexp(
                    sexp(
                      al_sym("type"),
                      sexp(al_sym("opt"), al_sym("a")),
                      sexp(al_sym("or"), al_sym("a"), nullptr)
                    ),
                    sexp(
                      al_sym("def"),
                      al_sym("f"),
                      sexp(sexp(al_sym("x"), sexp(al_sym("opt"), nullptr)), sexp(al_sym("n"), al_sym("i64"))),
                      al_sym("->"),
                      al_sym("i64"),
                      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                    )
                  ),
                  laws
                ),
                [&]() -> AlVal {
                  return xao_st_check_prog(
                    "t9b-f3-alias-union-uniq-reject",
                    "(type (U a) (or a str))\n(def f ((x (U (!vec i64))) (n i64)) -> i64 (fx+ n 0))\n",
                    sexp(
                      sexp(
                        al_sym("type"),
                        sexp(al_sym("u"), al_sym("a")),
                        sexp(al_sym("or"), al_sym("a"), al_sym("str"))
                      ),
                      sexp(
                        al_sym("def"),
                        al_sym("f"),
                        sexp(
                          sexp(al_sym("x"), sexp(al_sym("u"), sexp(al_sym("!vec"), al_sym("i64")))),
                          sexp(al_sym("n"), al_sym("i64"))
                        ),
                        al_sym("->"),
                        al_sym("i64"),
                        sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                      )
                    ),
                    laws
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto f4_ok = xao_st_t9b_f4_imported_types(laws, tmp_dir, certs);
  const auto f5_ok = al_and(
    xao_st_check_prog(
      "t9b-f5-float-len-no-split",
      "(def f ((x i64)) -> (i64-vec 4.0) (fx+ x 0))\n",
      sexp(
        sexp(
          al_sym("def"),
          al_sym("f"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          sexp(al_sym("i64-vec"), sexp(al_sym("%f64"), "4.0")),
          sexp(al_sym("fx+"), al_sym("x"), int64_t{0})
        )
      ),
      laws
    ),
    [&]() -> AlVal {
      return xao_st_check_prog(
        "t9b-f5-float-ref-no-split",
        "(def f ((x i64)) -> (i64 4.0) (fx+ x 0))\n",
        sexp(
          sexp(
            al_sym("def"),
            al_sym("f"),
            sexp(sexp(al_sym("x"), al_sym("i64"))),
            al_sym("->"),
            sexp(al_sym("i64"), sexp(al_sym("%f64"), "4.0")),
            sexp(al_sym("fx+"), al_sym("x"), int64_t{0})
          )
        ),
        laws
      );
    }
  );
  const auto f6_ok = xao_st_check_prog(
    "t9b-f6-nested-alias-cycle-restore",
    "(type (Box a) (list a))\n(struct Grid (rows (Box (Box i64))))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
    sexp(
      sexp(
        al_sym("type"),
        sexp(al_sym("box"), al_sym("a")),
        sexp(al_sym("list"), al_sym("a"))
      ),
      sexp(
        al_sym("struct"),
        al_sym("grid"),
        sexp(al_sym("rows"), sexp(al_sym("box"), sexp(al_sym("box"), al_sym("i64"))))
      ),
      sexp(
        al_sym("def"),
        al_sym("f"),
        sexp(sexp(al_sym("n"), al_sym("i64"))),
        al_sym("->"),
        al_sym("i64"),
        al_sym("n")
      )
    ),
    laws
  );
  const auto f7_ok = al_and(
    xao_st_check_prog(
      "t9b-f7-legacy-nil-field-ok",
      "(data Choice (One (x nil)) (Two))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
      sexp(
        sexp(
          al_sym("data"),
          al_sym("choice"),
          sexp(al_sym("one"), sexp(al_sym("x"), nullptr)),
          sexp(al_sym("two"))
        ),
        sexp(
          al_sym("def"),
          al_sym("f"),
          sexp(sexp(al_sym("n"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          al_sym("n")
        )
      ),
      laws
    ),
    [&]() -> AlVal {
      return al_and(
        xao_st_check_prog(
          "t9b-f7-unique-struct-field-reject",
          "(struct S (v (!vec i64)))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
          sexp(
            sexp(
              al_sym("struct"),
              al_sym("s"),
              sexp(al_sym("v"), sexp(al_sym("!vec"), al_sym("i64")))
            ),
            sexp(
              al_sym("def"),
              al_sym("f"),
              sexp(sexp(al_sym("n"), al_sym("i64"))),
              al_sym("->"),
              al_sym("i64"),
              sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
            )
          ),
          laws
        ),
        [&]() -> AlVal {
          return al_and(
            xao_st_check_prog(
              "t9b-f7-dup-decl-reject",
              "(struct S (x i64))\n(struct S (y str))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
              sexp(
                sexp(al_sym("struct"), al_sym("s"), sexp(al_sym("x"), al_sym("i64"))),
                sexp(al_sym("struct"), al_sym("s"), sexp(al_sym("y"), al_sym("str"))),
                sexp(
                  al_sym("def"),
                  al_sym("f"),
                  sexp(sexp(al_sym("n"), al_sym("i64"))),
                  al_sym("->"),
                  al_sym("i64"),
                  sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                )
              ),
              laws
            ),
            [&]() -> AlVal {
              return al_and(
                xao_st_check_prog(
                  "t9b-f7-dup-field-reject",
                  "(struct S (x i64) (x str))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                  sexp(
                    sexp(
                      al_sym("struct"),
                      al_sym("s"),
                      sexp(al_sym("x"), al_sym("i64")),
                      sexp(al_sym("x"), al_sym("str"))
                    ),
                    sexp(
                      al_sym("def"),
                      al_sym("f"),
                      sexp(sexp(al_sym("n"), al_sym("i64"))),
                      al_sym("->"),
                      al_sym("i64"),
                      sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                    )
                  ),
                  laws
                ),
                [&]() -> AlVal {
                  return xao_st_check_prog(
                    "t9b-f7-dup-variant-reject",
                    "(data D (A) (A))\n(def f ((n i64)) -> i64 (fx+ n 0))\n",
                    sexp(
                      sexp(al_sym("data"), al_sym("d"), sexp(al_sym("a")), sexp(al_sym("a"))),
                      sexp(
                        al_sym("def"),
                        al_sym("f"),
                        sexp(sexp(al_sym("n"), al_sym("i64"))),
                        al_sym("->"),
                        al_sym("i64"),
                        sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                      )
                    ),
                    laws
                  );
                }
              );
            }
          );
        }
      );
    }
  );
  const auto f8_ok = xao_st_check_prog(
    "t9b-f8-user-fn-i64-vec-ret-split",
    "(def i64-vec ((k i64)) -> bool nil)\n(def f ((x any) (n i64)) -> (list (or (i64-vec 4) (futurep x))) (list (fx+ n 0)))\n",
    sexp(
      sexp(
        al_sym("def"),
        al_sym("i64-vec"),
        sexp(sexp(al_sym("k"), al_sym("i64"))),
        al_sym("->"),
        al_sym("bool"),
        nullptr
      ),
      sexp(
        al_sym("def"),
        al_sym("f"),
        sexp(sexp(al_sym("x"), al_sym("any")), sexp(al_sym("n"), al_sym("i64"))),
        al_sym("->"),
        sexp(
          al_sym("list"),
          sexp(
            al_sym("or"),
            sexp(al_sym("i64-vec"), int64_t{4}),
            sexp(al_sym("futurep"), al_sym("x"))
          )
        ),
        sexp(al_sym("list"), al_sym("n"))
      )
    ),
    laws
  );
  const auto r6 = xao_st_report(
    "t9b-adversarial-regressions-f1-f8",
    al_and(
      f1_ok,
      [&]() -> AlVal {
        return al_and(
          f2_ok,
          [&]() -> AlVal {
            return al_and(
              f3_ok,
              [&]() -> AlVal {
                return al_and(
                  f4_ok,
                  [&]() -> AlVal {
                    return al_and(
                      f5_ok,
                      [&]() -> AlVal {
                        return al_and(f6_ok, [&]() -> AlVal { return al_and(f7_ok, [&]() -> AlVal { return f8_ok; }); });
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }
    ),
    [&]() -> AlVal {
      if (al_truthy(f1_ok) &&
        al_truthy(f2_ok) &&
        al_truthy(f3_ok) &&
        al_truthy(f4_ok) &&
        al_truthy(f5_ok) &&
        al_truthy(f6_ok) &&
        al_truthy(f7_ok) &&
        al_truthy(f8_ok)) {
        return "all 8 adversarial review findings (F1..F8) verified including live Lean 4 kernel check";
      } else {
        return al_cat("f1=", al_str(f1_ok), " f2=", al_str(f2_ok), " f3=", al_str(f3_ok), " f4=", al_str(f4_ok), " f5=", al_str(f5_ok), " f6=", al_str(f6_ok), " f7=", al_str(f7_ok), " f8=", al_str(f8_ok));
      }
    }()
  );
  return r6;
}

/// t9b F4: imported parameterized types enforce arity and effect-slot checks, for an in-file module and
/// for external module files.
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xao_st_t9b_f4_imported_types(auto laws, auto tmp_dir, [[maybe_unused]] auto certs) {
  const auto f4_mod_path = xao_path_join(tmp_dir, "t9b_extmod.aln");
  [[maybe_unused]] const auto _w_f4 = al_write_file(f4_mod_path, al_cat("(export Box Router)\n", "(struct (Box a) (v a))\n", "(struct (Router !e) (h (fn (i64) i64 !e)))\n", "(struct (Priv a) (p a))\n"));
  const auto f4_ext_bad_p = xao_parse_program(al_cat("(import t9b_extmod)\n", "(def bad-arity ((x (t9b_extmod/Box i64 str)) (n i64)) -> i64 (fx+ n 0))\n", "(def bad-eff ((r (t9b_extmod/Router i64)) (n i64)) -> i64 (fx+ n 0))\n", "(def bad-priv ((p (t9b_extmod/Priv i64)) (n i64)) -> i64 (fx+ n 0))\n", "(def good-use ((x (t9b_extmod/Box i64)) (r (Router !io)) (n i64)) -> i64 !io (fx+ n 0))\n"));
  const auto f4_ext_ok = al_and(
    al_head(f4_ext_bad_p),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto [of, sv, _cr] = xao_optimize_program_guarded(
          al_tail(f4_ext_bad_p),
          laws,
          int64_t{4},
          int64_t{250},
          nullptr,
          tmp_dir
        );
        return ((al_at_c<1>(sv) == int64_t{1}) &&
          al_equal(of, sexp(
            sexp(al_sym("import"), al_sym("t9b_extmod")),
            sexp(
              al_sym("def"),
              al_sym("bad-arity"),
              sexp(
                sexp(al_sym("x"), sexp(al_sym("t9b_extmod/box"), al_sym("i64"), al_sym("str"))),
                sexp(al_sym("n"), al_sym("i64"))
              ),
              al_sym("->"),
              al_sym("i64"),
              sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
            ),
            sexp(
              al_sym("def"),
              al_sym("bad-eff"),
              sexp(
                sexp(al_sym("r"), sexp(al_sym("t9b_extmod/router"), al_sym("i64"))),
                sexp(al_sym("n"), al_sym("i64"))
              ),
              al_sym("->"),
              al_sym("i64"),
              sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
            ),
            sexp(
              al_sym("def"),
              al_sym("bad-priv"),
              sexp(
                sexp(al_sym("p"), sexp(al_sym("t9b_extmod/priv"), al_sym("i64"))),
                sexp(al_sym("n"), al_sym("i64"))
              ),
              al_sym("->"),
              al_sym("i64"),
              sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
            ),
            sexp(
              al_sym("def"),
              al_sym("good-use"),
              sexp(
                sexp(al_sym("x"), sexp(al_sym("t9b_extmod/box"), al_sym("i64"))),
                sexp(al_sym("r"), sexp(al_sym("router"), al_sym("!io"))),
                sexp(al_sym("n"), al_sym("i64"))
              ),
              al_sym("->"),
              al_sym("i64"),
              al_sym("!io"),
              al_sym("n")
            )
          )));
      }();
    }
  );
  const auto f4_wrap_path = xao_path_join(tmp_dir, "t9b_wrapmod.aln");
  [[maybe_unused]] const auto _w_f4w = al_write_file(f4_wrap_path, al_cat("(module t9b_wrapmod\n", "  (export SupNotice SupCtl WrapBox)\n", "  (type PrivId sym)\n", "  (type SupNotice (list (or sym PrivId)))\n", "  (type SupCtl (or sym (pid SupNotice)))\n", "  (struct (WrapBox a) (v a)))\n"));
  const auto f4_wrap_p = xao_parse_program(al_cat("(module client_mod\n", "  (import t9b_wrapmod :as sup)\n", "  (type WsSupCmd sup/SupCtl)\n", "  (type WsSupNotice sup/SupNotice)\n", "  (struct WsServer (sup (pid WsSupCmd)))\n", "  (def- step ((t-idx i64) (w !i64-vec)) -> i64-vec (progn (fx* t-idx 4) w))\n", "  (def bad-arity ((x (sup/WrapBox i64 str)) (n i64)) -> i64 (fx+ n 0))\n", "  (def bad-priv ((x sup/PrivId) (n i64)) -> i64 (fx+ n 0)))\n"));
  const auto f4_wrap_ok = al_and(
    al_head(f4_wrap_p),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto [of, sv, _cr] = xao_optimize_program_guarded(
          al_tail(f4_wrap_p),
          laws,
          int64_t{4},
          int64_t{250},
          nullptr,
          tmp_dir
        );
        return ((al_at_c<1>(sv) == int64_t{1}) &&
          al_equal(of, sexp(
            sexp(
              al_sym("module"),
              al_sym("client_mod"),
              sexp(al_sym("import"), al_sym("t9b_wrapmod"), al_sym(":as"), al_sym("sup")),
              sexp(al_sym("type"), al_sym("wssupcmd"), al_sym("sup/supctl")),
              sexp(al_sym("type"), al_sym("wssupnotice"), al_sym("sup/supnotice")),
              sexp(
                al_sym("struct"),
                al_sym("wsserver"),
                sexp(al_sym("sup"), sexp(al_sym("pid"), al_sym("wssupcmd")))
              ),
              sexp(
                al_sym("def-"),
                al_sym("step"),
                sexp(sexp(al_sym("t-idx"), al_sym("i64")), sexp(al_sym("w"), al_sym("!i64-vec"))),
                al_sym("->"),
                al_sym("i64-vec"),
                sexp(al_sym("progn"), sexp(al_sym("fxshl"), al_sym("t-idx"), int64_t{2}), al_sym("w"))
              ),
              sexp(
                al_sym("def"),
                al_sym("bad-arity"),
                sexp(
                  sexp(al_sym("x"), sexp(al_sym("sup/wrapbox"), al_sym("i64"), al_sym("str"))),
                  sexp(al_sym("n"), al_sym("i64"))
                ),
                al_sym("->"),
                al_sym("i64"),
                sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
              ),
              sexp(
                al_sym("def"),
                al_sym("bad-priv"),
                sexp(sexp(al_sym("x"), al_sym("sup/privid")), sexp(al_sym("n"), al_sym("i64"))),
                al_sym("->"),
                al_sym("i64"),
                sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
              )
            )
          )));
      }();
    }
  );
  const auto f4_ok = al_and(
    f4_ext_ok,
    [&]() -> AlVal {
      return al_and(
        f4_wrap_ok,
        [&]() -> AlVal {
          return al_and(
            xao_st_check_prog(
              "t9b-f4-infile-mod-arity-reject",
              "(module M (export Box) (struct (Box a) (v a)))\n(import M)\n(def bad ((x (M/Box i64 str)) (n i64)) -> i64 (fx+ n 0))\n(def ok ((x (M/Box i64)) (n i64)) -> i64 (fx+ n 0))\n",
              sexp(
                sexp(
                  al_sym("module"),
                  al_sym("m"),
                  sexp(al_sym("export"), al_sym("box")),
                  sexp(al_sym("struct"), sexp(al_sym("box"), al_sym("a")), sexp(al_sym("v"), al_sym("a")))
                ),
                sexp(al_sym("import"), al_sym("m")),
                sexp(
                  al_sym("def"),
                  al_sym("bad"),
                  sexp(
                    sexp(al_sym("x"), sexp(al_sym("m/box"), al_sym("i64"), al_sym("str"))),
                    sexp(al_sym("n"), al_sym("i64"))
                  ),
                  al_sym("->"),
                  al_sym("i64"),
                  sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                ),
                sexp(
                  al_sym("def"),
                  al_sym("ok"),
                  sexp(
                    sexp(al_sym("x"), sexp(al_sym("m/box"), al_sym("i64"))),
                    sexp(al_sym("n"), al_sym("i64"))
                  ),
                  al_sym("->"),
                  al_sym("i64"),
                  al_sym("n")
                )
              ),
              laws
            ),
            [&]() -> AlVal {
              return xao_st_check_prog(
                "t9b-f4-unknown-qual-reject",
                "(def bad ((x (Unknown/Box i64)) (n i64)) -> i64 (fx+ n 0))\n",
                sexp(
                  sexp(
                    al_sym("def"),
                    al_sym("bad"),
                    sexp(
                      sexp(al_sym("x"), sexp(al_sym("unknown/box"), al_sym("i64"))),
                      sexp(al_sym("n"), al_sym("i64"))
                    ),
                    al_sym("->"),
                    al_sym("i64"),
                    sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
                  )
                ),
                laws
              );
            }
          );
        }
      );
    }
  );
  return f4_ok;
}

/// Self-test Wave-T9C trait support: constrained generic `(tyvar TraitName)` headers, verbatim `(trait ...)` and impl
/// wrapper preservation, impl member optimization, fail-closed malformed constraints, and sequential/parallel parity.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xao_st_test_t9c(auto laws, auto tmp_dir) {
  const auto empty_sym = al_sym("");
  const auto r1 = xao_st_t9c_generic_headers(laws, tmp_dir, empty_sym);
  const auto r2 = xao_st_check_prog(
    "t9c-trait-roundtrip",
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64 (ensures (fx>= 1 0))) (eqv ((x a) (y a)) -> bool))\n", "(def plain ((n i64)) -> i64 (fx+ n 0))\n"),
    sexp(
      sexp(
        al_sym("trait"),
        sexp(al_sym("ord"), al_sym("a")),
        sexp(
          al_sym("cmp"),
          sexp(sexp(al_sym("x"), al_sym("a")), sexp(al_sym("y"), al_sym("a"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("ensures"), sexp(al_sym("fx>="), int64_t{1}, int64_t{0}))
        ),
        sexp(
          al_sym("eqv"),
          sexp(sexp(al_sym("x"), al_sym("a")), sexp(al_sym("y"), al_sym("a"))),
          al_sym("->"),
          al_sym("bool")
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("plain"),
        sexp(sexp(al_sym("n"), al_sym("i64"))),
        al_sym("->"),
        al_sym("i64"),
        al_sym("n")
      )
    ),
    laws
  );
  const auto r3 = xao_st_check_prog(
    "t9c-impl-members-optimized",
    al_cat("(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (+ x 0))", " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n"),
    sexp(
      sexp(
        al_sym("impl"),
        sexp(al_sym("ord"), al_sym("i64")),
        sexp(
          al_sym("def"),
          al_sym("cmp"),
          sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          al_sym("x")
        ),
        sexp(
          al_sym("def"),
          al_sym("eqv"),
          sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
          al_sym("->"),
          al_sym("bool"),
          sexp(al_sym("fx="), al_sym("x"), al_sym("y"))
        )
      )
    ),
    laws
  );
  const auto r4 = xao_st_check_prog(
    "t9c-impl-malformed-passthrough",
    al_cat("(impl (Ord) (def c1 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl (i64 i64) (def c2 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl (Ord i64 Extra) (def c3 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl (Ord i64) \"doc\" (def c4 ((x i64)) -> i64 (fx+ x 0)))\n"),
    sexp(
      sexp(
        al_sym("impl"),
        sexp(al_sym("ord")),
        sexp(
          al_sym("def"),
          al_sym("c1"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("fx+"), al_sym("x"), int64_t{0})
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("i64"), al_sym("i64")),
        sexp(
          al_sym("def"),
          al_sym("c2"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("fx+"), al_sym("x"), int64_t{0})
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("ord"), al_sym("i64"), al_sym("extra")),
        sexp(
          al_sym("def"),
          al_sym("c3"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          al_sym("x")
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("ord"), al_sym("i64")),
        "doc",
        sexp(
          al_sym("def"),
          al_sym("c4"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          al_sym("x")
        )
      )
    ),
    laws
  );
  const auto r5 = xao_st_check_prog(
    "t9c-constrained-generic-body-optimized",
    "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (n i64)) -> a (progn (fx* n 8) x))\n",
    sexp(
      sexp(
        al_sym("def"),
        sexp(
          al_sym("max-of"),
          sexp(al_sym("a"), al_sym("ord")),
          sexp(al_sym("b"), al_sym("show")),
          al_sym("!e")
        ),
        sexp(
          sexp(al_sym("x"), al_sym("a")),
          sexp(al_sym("y"), al_sym("a")),
          sexp(al_sym("n"), al_sym("i64"))
        ),
        al_sym("->"),
        al_sym("a"),
        sexp(al_sym("progn"), sexp(al_sym("fxshl"), al_sym("n"), int64_t{3}), al_sym("x"))
      )
    ),
    laws
  );
  const auto r6 = xao_st_check_prog(
    "t9c-malformed-constraint-kept",
    al_cat("(def (bad-ty (a i64)) ((n i64)) -> i64 (fx+ n 0))\n", "(def (bad-dup-tr (a Ord Ord)) ((n i64)) -> i64 (fx+ n 0))\n", "(def (bad-dup (a Ord) (a Show)) ((n i64)) -> i64 (fx+ n 0))\n"),
    sexp(
      sexp(
        al_sym("def"),
        sexp(al_sym("bad-ty"), sexp(al_sym("a"), al_sym("i64"))),
        sexp(sexp(al_sym("n"), al_sym("i64"))),
        al_sym("->"),
        al_sym("i64"),
        sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
      ),
      sexp(
        al_sym("def"),
        sexp(al_sym("bad-dup-tr"), sexp(al_sym("a"), al_sym("ord"), al_sym("ord"))),
        sexp(sexp(al_sym("n"), al_sym("i64"))),
        al_sym("->"),
        al_sym("i64"),
        sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
      ),
      sexp(
        al_sym("def"),
        sexp(
          al_sym("bad-dup"),
          sexp(al_sym("a"), al_sym("ord")),
          sexp(al_sym("a"), al_sym("show"))
        ),
        sexp(sexp(al_sym("n"), al_sym("i64"))),
        al_sym("->"),
        al_sym("i64"),
        sexp(al_sym("fx+"), al_sym("n"), int64_t{0})
      )
    ),
    laws
  );
  const auto r6b = xao_st_check_prog(
    "w10-t9c-multi-constraint-shadow-and-opt",
    al_cat("(trait (Eq a) (same ((x a) (y a)) -> bool))\n", "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "(impl (Eq i64) (def same ((x i64) (y i64)) -> bool (= x y)))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (- x y)))\n", "(def (fx+ (a Eq Ord)) ((x a) (y a)) -> i64 (if (same x y) (fx* 50 2) (cmp x y)))\n", "(def caller ((x i64)) -> i64 (fx+ x 0))\n"),
    sexp(
      sexp(
        al_sym("trait"),
        sexp(al_sym("eq"), al_sym("a")),
        sexp(
          al_sym("same"),
          sexp(sexp(al_sym("x"), al_sym("a")), sexp(al_sym("y"), al_sym("a"))),
          al_sym("->"),
          al_sym("bool")
        )
      ),
      sexp(
        al_sym("trait"),
        sexp(al_sym("ord"), al_sym("a")),
        sexp(
          al_sym("cmp"),
          sexp(sexp(al_sym("x"), al_sym("a")), sexp(al_sym("y"), al_sym("a"))),
          al_sym("->"),
          al_sym("i64")
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("eq"), al_sym("i64")),
        sexp(
          al_sym("def"),
          al_sym("same"),
          sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
          al_sym("->"),
          al_sym("bool"),
          sexp(al_sym("="), al_sym("x"), al_sym("y"))
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("ord"), al_sym("i64")),
        sexp(
          al_sym("def"),
          al_sym("cmp"),
          sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("-"), al_sym("x"), al_sym("y"))
        )
      ),
      sexp(
        al_sym("def"),
        sexp(al_sym("fx+"), sexp(al_sym("a"), al_sym("eq"), al_sym("ord"))),
        sexp(sexp(al_sym("x"), al_sym("a")), sexp(al_sym("y"), al_sym("a"))),
        al_sym("->"),
        al_sym("i64"),
        sexp(
          al_sym("if"),
          sexp(al_sym("same"), al_sym("x"), al_sym("y")),
          int64_t{100},
          sexp(al_sym("cmp"), al_sym("x"), al_sym("y"))
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("caller"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        al_sym("i64"),
        sexp(al_sym("fx+"), al_sym("x"), int64_t{0})
      )
    ),
    laws
  );
  const auto r7 = xao_st_t9c_macro_guard_impl(laws, tmp_dir);
  const auto r8 = xao_st_t9c_parallel_parity(laws, tmp_dir);
  return al_and(
    r1,
    [&]() -> AlVal {
      return al_and(
        r2,
        [&]() -> AlVal {
          return al_and(
            r3,
            [&]() -> AlVal {
              return al_and(
                r4,
                [&]() -> AlVal {
                  return al_and(
                    r5,
                    [&]() -> AlVal {
                      return al_and(
                        r6,
                        [&]() -> AlVal {
                          return al_and(r6b, [&]() -> AlVal { return al_and(r7, [&]() -> AlVal { return r8; }); });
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

/// t9c part 1: constrained generic headers, accepted shapes, binder extraction and every malformed
/// constraint class.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xao_st_t9c_generic_headers([[maybe_unused]] auto laws, [[maybe_unused]] auto tmp_dir, auto empty_sym) {
  const auto hdr_ok = al_and(
    xao_fn_hdr_valid_p(sexp(al_sym("max-of"), sexp(al_sym("a"), al_sym("ord")))),
    [&]() -> AlVal {
      return al_and(
        al_equal(xao_fn_hdr_name(
          sexp(
            al_sym("max-of"),
            sexp(al_sym("a"), al_sym("ord")),
            sexp(al_sym("b"), al_sym("show")),
            al_sym("!e")
          )
        ), al_sym("max-of")),
        [&]() -> AlVal {
          return al_and(
            al_equal(xao_fn_hdr_tparams(
              sexp(
                al_sym("max-of"),
                sexp(al_sym("a"), al_sym("ord")),
                sexp(al_sym("b"), al_sym("show")),
                al_sym("!e")
              )
            ), sexp(al_sym("a"), al_sym("b"))),
            [&]() -> AlVal {
              return al_and(
                al_equal(xao_fn_hdr_eparams(
                  sexp(
                    al_sym("max-of"),
                    sexp(al_sym("a"), al_sym("ord")),
                    sexp(al_sym("b"), al_sym("show")),
                    al_sym("!e")
                  )
                ), sexp(al_sym("!e"))),
                [&]() -> AlVal {
                  return al_and(
                    al_has(xao_tparams_set(
                      xao_fn_hdr_tparams(
                        sexp(
                          al_sym("max-of"),
                          sexp(al_sym("a"), al_sym("ord")),
                          sexp(al_sym("b"), al_sym("show")),
                          al_sym("!e")
                        )
                      ),
                      AlMap{}
                    ), "a"),
                    [&]() -> AlVal {
                      return al_and(
                        al_has(xao_tparams_set(
                          xao_fn_hdr_tparams(
                            sexp(
                              al_sym("max-of"),
                              sexp(al_sym("a"), al_sym("ord")),
                              sexp(al_sym("b"), al_sym("show")),
                              al_sym("!e")
                            )
                          ),
                          AlMap{}
                        ), "b"),
                        [&]() -> AlVal {
                          return al_and(
                            xao_fn_hdr_valid_p(sexp(al_sym("mix"), al_sym("a"), sexp(al_sym("b"), al_sym("ord")), al_sym("!e"))),
                            [&]() -> AlVal {
                              return al_and(
                                al_equal(xao_fn_hdr_tparams(sexp(al_sym("mix"), al_sym("a"), sexp(al_sym("b"), al_sym("ord")), al_sym("!e"))), sexp(al_sym("a"), al_sym("b"))),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_equal(xao_fn_hdr_eparams(sexp(al_sym("mix"), al_sym("a"), sexp(al_sym("b"), al_sym("ord")), al_sym("!e"))), sexp(al_sym("!e"))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xao_fn_hdr_valid_p(sexp(al_sym("rel"), sexp(al_sym("a"), al_sym("eq"), al_sym("ord")))),
                                        [&]() -> AlVal {
                                          return (al_equal(xao_fn_hdr_name(sexp(al_sym("rel"), sexp(al_sym("a"), al_sym("eq"), al_sym("ord")), al_sym("!e"))), al_sym("rel")) &&
                                            al_equal(xao_fn_hdr_tparams(sexp(al_sym("rel"), sexp(al_sym("a"), al_sym("eq"), al_sym("ord")), al_sym("!e"))), sexp(al_sym("a"))) &&
                                            al_equal(xao_fn_hdr_eparams(sexp(al_sym("rel"), sexp(al_sym("a"), al_sym("eq"), al_sym("ord")), al_sym("!e"))), sexp(al_sym("!e"))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("a"), al_sym("ord"), al_sym("ord"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("a"), al_sym("ord"), al_sym("i64"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(al_list(al_sym("f"), al_list(al_sym("a"), al_sym("ord"), int64_t{7})))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("a"), al_sym("i64"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("a"), al_sym("str"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("a"), al_sym("bool"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("a"), al_sym("vec"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("a"), al_sym("map"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("a"), al_sym("fn"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("a"), al_sym("type"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("a"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), nullptr))) &&
                                            al_is_null(xao_fn_hdr_valid_p(al_list(al_sym("f"), al_list(al_sym("a"), "Ord")))) &&
                                            al_is_null(xao_fn_hdr_valid_p(al_list(al_sym("f"), al_list(al_sym("a"), int64_t{7})))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(sexp(al_sym("a")), al_sym("ord"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("!e"), al_sym("ord"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("a"), al_sym("!e"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(true, al_sym("ord"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("i64"), al_sym("ord"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(al_list(al_sym("f"), al_list(al_sym("a/b"), al_sym("ord"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(al_list(al_sym("f"), al_list(al_sym("a"), al_sym("m/Ord"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(al_list(al_sym("f"), al_list(empty_sym, al_sym("ord"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(al_list(al_sym("f"), al_list(al_sym("a"), empty_sym)))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("a"), al_sym("ord")), sexp(al_sym("a"), al_sym("show"))))) &&
                                            al_is_null(xao_fn_hdr_valid_p(sexp(al_sym("f"), sexp(al_sym("a"), al_sym("ord")), al_sym("a")))));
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
  const auto r1 = xao_st_report(
    "t9c-constrained-generic-headers",
    hdr_ok,
    "(tyvar TraitName) binders accepted and typed as value type params; builtin trait names, wrong arity, non-symbols, ! binders, '/' names and duplicates rejected"
  );
  return r1;
}

/// t9c part 7: impl members count as defuns and a trait/impl file never falls back to strict macro-guard
/// mode; the member calling a known macro is restored verbatim.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xao_st_t9c_macro_guard_impl(auto laws, auto tmp_dir) {
  const auto mg_src = al_cat("(defmacro twice (e) (list 'fx+ e e))\n", "(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (twice (fx+ x 0)))", " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n", "(def plain ((n i64)) -> i64 (fx+ n 0))\n");
  const auto mg_p = xao_parse_program(mg_src);
  const auto mg_ok = al_and(
    al_head(mg_p),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto [mg_of, mg_sv, _mg_cr] = xao_optimize_program_guarded(
          al_tail(mg_p),
          laws,
          int64_t{4},
          int64_t{250},
          nullptr,
          tmp_dir
        );
        return (al_equal(mg_of, sexp(
            sexp(
              al_sym("defmacro"),
              al_sym("twice"),
              sexp(al_sym("e")),
              sexp(al_sym("list"), sexp(al_sym("quote"), al_sym("fx+")), al_sym("e"), al_sym("e"))
            ),
            sexp(
              al_sym("trait"),
              sexp(al_sym("ord"), al_sym("a")),
              sexp(
                al_sym("cmp"),
                sexp(sexp(al_sym("x"), al_sym("a")), sexp(al_sym("y"), al_sym("a"))),
                al_sym("->"),
                al_sym("i64")
              )
            ),
            sexp(
              al_sym("impl"),
              sexp(al_sym("ord"), al_sym("i64")),
              sexp(
                al_sym("def"),
                al_sym("cmp"),
                sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
                al_sym("->"),
                al_sym("i64"),
                sexp(al_sym("twice"), sexp(al_sym("fx+"), al_sym("x"), int64_t{0}))
              ),
              sexp(
                al_sym("def"),
                al_sym("eqv"),
                sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
                al_sym("->"),
                al_sym("bool"),
                sexp(al_sym("fx="), al_sym("x"), al_sym("y"))
              )
            ),
            sexp(
              al_sym("def"),
              al_sym("plain"),
              sexp(sexp(al_sym("n"), al_sym("i64"))),
              al_sym("->"),
              al_sym("i64"),
              al_sym("n")
            )
          )) &&
          (al_at_c<0>(mg_sv) == int64_t{3}) &&
          (al_at_c<1>(mg_sv) == int64_t{2}));
      }();
    }
  );
  const auto r7 = xao_st_report(
    "t9c-macro-guard-impl-member",
    mg_ok,
    "trait/impl keep the file out of strict mode; the macro-calling impl member is restored verbatim, defuns=3 rewritten=2"
  );
  return r7;
}

/// t9c part 8: sequential and pmap-vec parallel paths agree exactly on a trait/impl/constrained-generic
/// program.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xao_st_t9c_parallel_parity(auto laws, [[maybe_unused]] auto tmp_dir) {
  const auto par_src = al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64) (eqv ((x a) (y a)) -> bool))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))", " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n", "(impl (Ord str) (def cmp ((x str) (y str)) -> i64 (fx+ 1 2)))\n", "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (n i64)) -> a (progn (fx* n 8) x))\n", "(def q0 ((x i64)) -> i64 (fx+ x 0))\n", "(def q1 ((x i64)) -> i64 (fx* x 8))\n", "(def q2 ((x i64)) -> i64 (fx- x x))\n", "(def q3 ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))\n", "(def q4 ((x i64)) -> i64 (fx+ (fx* 3 4) (fx- 10 5)))\n", "(def q5 ((x i64)) -> i64 (if t (fx+ x 0) 9))\n");
  const auto par_p = xao_parse_lisp(par_src);
  const auto par_ok = al_and(
    al_head(par_p),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto pf = al_tail(par_p);
        const auto imp = xao_find_impure_defuns(pf);
        const auto sh = xao_collect_top_shadow(pf, AlMap{});
        const auto bmap = xao_builtin_law_names_map();
        const auto [par_of, par_sv, par_cr] = xao_optimize_program_cert(pf, laws, int64_t{4}, int64_t{250});
        const auto [seq_of, seq_cnt, seq_cr] = xao_opt_program_seq_loop(
          pf,
          laws,
          int64_t{4},
          int64_t{250},
          imp,
          sh,
          true,
          bmap,
          nullptr,
          nullptr,
          nullptr,
          int64_t{0},
          int64_t{0},
          int64_t{0}
        );
        const auto [nc_of, _nc_d, nc_rc, nc_vc, nc_on, nc_nn] = xao_optimize_program(pf, laws, int64_t{4}, int64_t{250});
        const auto lean_par = xao_emit_lean_proof_text(par_cr, laws);
        const auto lean_seq = xao_emit_lean_proof_text(seq_cr, laws);
        return al_and(
          al_equal(par_of, seq_of),
          [&]() -> AlVal {
            return al_and(
              (al_at_c<0>(par_sv) == al_at_c<0>(seq_cnt)),
              [&]() -> AlVal {
                return al_and(
                  (al_at_c<1>(par_sv) == al_at_c<1>(seq_cnt)),
                  [&]() -> AlVal {
                    return al_and(
                      (al_at_c<2>(par_sv) == al_at_c<2>(seq_cnt)),
                      [&]() -> AlVal {
                        return al_and(
                          al_equal(lean_par, lean_seq),
                          [&]() -> AlVal {
                            return al_and(
                              (al_at_c<0>(par_sv) == int64_t{10}),
                              [&]() -> AlVal {
                                return al_and(
                                  (al_at_c<1>(par_sv) == int64_t{9}),
                                  [&]() -> AlVal {
                                    return al_and(
                                      (al_at_c<2>(par_sv) == int64_t{9}),
                                      [&]() -> AlVal {
                                        return al_and(
                                          xao_str_contains_p(lean_par, "theorem opt_cmp_sound "),
                                          [&]() -> AlVal {
                                            return al_and(
                                              xao_str_contains_p(lean_par, "theorem opt_cmp_sound_1 "),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  xao_str_contains_p(lean_par, "theorem opt_eqv_sound "),
                                                  [&]() -> AlVal {
                                                    return (al_equal(al_nth(int64_t{0}, par_of), al_nth(int64_t{0}, pf)) &&
                                                      (nc_rc == int64_t{10}) &&
                                                      (nc_vc == int64_t{10}) &&
                                                      (nc_nn < nc_on) &&
                                                      al_equal(al_nth(int64_t{3}, nc_of), sexp(
                                                        al_sym("def"),
                                                        sexp(
                                                          al_sym("max-of"),
                                                          sexp(al_sym("a"), al_sym("ord")),
                                                          sexp(al_sym("b"), al_sym("show")),
                                                          al_sym("!e")
                                                        ),
                                                        sexp(
                                                          sexp(al_sym("x"), al_sym("a")),
                                                          sexp(al_sym("y"), al_sym("a")),
                                                          sexp(al_sym("n"), al_sym("i64"))
                                                        ),
                                                        al_sym("->"),
                                                        al_sym("a"),
                                                        sexp(al_sym("progn"), sexp(al_sym("fxshl"), al_sym("n"), int64_t{3}), al_sym("x"))
                                                      )));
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
  const auto r8 = xao_st_report(
    "t9c-trait-impl-parallel-parity",
    par_ok,
    "10 top-forms (trait + 2 impls + constrained generic) pmap-vec AST, count & Lean4 cert exact parity, defuns=10 certified=9 uncertified-rewritten=10"
  );
  return r8;
}

/// Self-test Wave-T11 semantics: an exact `int` (alias `integer`) and the numeric union `num` (alias `number`) never
/// receive a fixnum-only rewrite, every i64/fixnum rewrite still fires, the i64-only root exception and generic fold
/// fail closed on an `int` return, and Traits v2 supertraits, default methods and parameterized impls survive,
/// shadow their method names, and optimize with sequential == pmap-vec parity.  The five parts run in sequence and
/// every part is evaluated before their results are combined, so each reports whether or not an earlier one failed.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xao_st_test_t11(auto laws, auto tmp_dir) {
  const auto p1 = xao_st_test_t11_types(laws);
  const auto p2 = xao_st_test_t11_laws(laws);
  const auto p3 = xao_st_test_t11_taint(laws);
  const auto p4 = xao_st_test_t11_decl_taint(laws);
  const auto p5 = xao_st_test_t11_traits(laws, tmp_dir);
  return al_and(
    p1,
    [&]() -> AlVal {
      return al_and(
        p2,
        [&]() -> AlVal {
          return al_and(p3, [&]() -> AlVal { return al_and(p4, [&]() -> AlVal { return p5; }); });
        }
      );
    }
  );
}

/// Wave-T11 part 1: int/num are primitive type names of their own, only i64/fixnum carries a fix61 fact, and the
/// parameter-kind split, the zero-trust root-step verifier and the Lean certificate binders all agree on that.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xao_st_test_t11_types(auto laws) {
  const auto lm = xao_build_law_map(laws);
  const auto iv_fix = al_put(AlMap{}, al_sym("x"), al_sym("fix"));
  const auto iv_int = al_put(AlMap{}, al_sym("x"), al_sym("exact-int"));
  const auto iv_num = al_put(AlMap{}, al_sym("x"), al_sym("num"));
  const auto pred_ok = al_and(
    xao_i64_type_p(al_sym("i64")),
    [&]() -> AlVal {
      return al_and(
        xao_i64_type_p(al_sym("fixnum")),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xao_i64_type_p(al_sym("int"))),
            [&]() -> AlVal {
              return al_and(
                al_is_null(xao_i64_type_p(al_sym("integer"))),
                [&]() -> AlVal {
                  return al_and(
                    al_is_null(xao_i64_type_p(al_sym("num"))),
                    [&]() -> AlVal {
                      return al_and(
                        al_is_null(xao_i64_type_p(al_sym("number"))),
                        [&]() -> AlVal {
                          return al_and(
                            xao_exact_int_type_p(al_sym("int")),
                            [&]() -> AlVal {
                              return al_and(
                                xao_exact_int_type_p(al_sym("integer")),
                                [&]() -> AlVal {
                                  return al_and(
                                    xao_num_type_p(al_sym("num")),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xao_num_type_p(al_sym("number")),
                                        [&]() -> AlVal {
                                          return al_and(
                                            xao_int_type_p(al_sym("int")),
                                            [&]() -> AlVal {
                                              return al_and(
                                                xao_int_type_p(al_sym("i64")),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_is_null(xao_int_type_p(al_sym("num"))),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        xao_known_field_type_p(al_sym("num")),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            xao_known_field_type_p(al_sym("number")),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                xao_known_field_type_p(al_sym("int")),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    xao_known_field_type_p(al_sym("integer")),
                                                                    [&]() -> AlVal {
                                                                      return (al_is_null(xao_reserved_type_alias_name_p("num")) &&
                                                                        al_is_null(xao_reserved_type_alias_name_p("number")) &&
                                                                        al_eq(xao_declared_type_kind(al_sym("int")), al_sym("exact-int")) &&
                                                                        al_eq(xao_declared_type_kind(al_sym("number")), al_sym("num")) &&
                                                                        al_is_null(xao_declared_type_kind(al_sym("i64"))) &&
                                                                        al_eq(xao_def_root_class(nullptr, sexp(al_sym("->"), al_sym("i64")), sexp(al_sym("x"))), al_sym("i64")) &&
                                                                        al_eq(xao_def_root_class(nullptr, sexp(al_sym("->"), al_sym("fixnum")), sexp(al_sym("x"))), al_sym("i64")) &&
                                                                        al_is_null(xao_def_root_class(nullptr, sexp(al_sym("->"), al_sym("int")), sexp(al_sym("x")))) &&
                                                                        al_is_null(xao_def_root_class(nullptr, sexp(al_sym("->"), al_sym("integer")), sexp(al_sym("x")))) &&
                                                                        al_is_null(xao_def_root_class(nullptr, sexp(al_sym("->"), al_sym("num")), sexp(al_sym("x")))));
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
  const auto r1 = xao_st_report(
    "t11-int-num-type-predicates",
    pred_ok,
    "int/integer and num/number are primitive types distinct from i64/fixnum, reserve no user type name, and only an i64/fixnum return keeps the root exception"
  );
  const auto r1b = xao_st_check_prog(
    "t11-user-num-type-still-optimizes",
    al_cat("(struct Num (val i64) (end i64))\n", "(type num2 i64)\n", "(def nf ((x i64)) -> i64 (fx* x 8))\n", "(def ng ((x num2)) -> num2 (fx* x 8))\n"),
    sexp(
      sexp(
        al_sym("struct"),
        al_sym("num"),
        sexp(al_sym("val"), al_sym("i64")),
        sexp(al_sym("end"), al_sym("i64"))
      ),
      sexp(al_sym("type"), al_sym("num2"), al_sym("i64")),
      sexp(
        al_sym("def"),
        al_sym("nf"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        al_sym("i64"),
        sexp(al_sym("fxshl"), al_sym("x"), int64_t{3})
      ),
      sexp(
        al_sym("def"),
        al_sym("ng"),
        sexp(sexp(al_sym("x"), al_sym("num2"))),
        al_sym("->"),
        al_sym("num2"),
        sexp(al_sym("fx*"), al_sym("x"), int64_t{8})
      )
    ),
    laws
  );
  const auto kinds_ok = [&]() -> AlVal {
    const auto [_psh, piv] = xao_split_param_info(
      sexp(
        sexp(al_sym("x"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("int")),
        sexp(al_sym("m"), al_sym("integer")),
        sexp(al_sym("y"), al_sym("num")),
        sexp(al_sym("z"), al_sym("number"))
      ),
      AlMap{},
      AlMap{},
      nullptr
    );
    return al_and(
      al_eq(al_map_get_or(piv, al_sym("x"), nullptr), al_sym("fix")),
      [&]() -> AlVal {
        return al_and(
          al_eq(al_map_get_or(piv, al_sym("n"), nullptr), al_sym("exact-int")),
          [&]() -> AlVal {
            return al_and(
              al_eq(al_map_get_or(piv, al_sym("m"), nullptr), al_sym("exact-int")),
              [&]() -> AlVal {
                return al_and(
                  al_eq(al_map_get_or(piv, al_sym("y"), nullptr), al_sym("num")),
                  [&]() -> AlVal {
                    return al_and(
                      al_eq(al_map_get_or(piv, al_sym("z"), nullptr), al_sym("num")),
                      [&]() -> AlVal {
                        return al_and(
                          xao_var_is_fix_p(al_sym("x"), piv),
                          [&]() -> AlVal {
                            return al_and(
                              al_is_null(xao_var_is_fix_p(al_sym("n"), piv)),
                              [&]() -> AlVal {
                                return al_and(
                                  al_is_null(xao_var_is_fix_p(al_sym("y"), piv)),
                                  [&]() -> AlVal {
                                    return al_and(
                                      xao_var_is_int_p(al_sym("n"), piv),
                                      [&]() -> AlVal {
                                        return al_and(
                                          al_is_null(xao_var_is_int_p(al_sym("y"), piv)),
                                          [&]() -> AlVal {
                                            return al_and(
                                              xao_var_is_nonfix_typed_p(al_sym("n"), piv),
                                              [&]() -> AlVal {
                                                return al_and(
                                                  xao_var_is_nonfix_typed_p(al_sym("y"), piv),
                                                  [&]() -> AlVal {
                                                    return al_and(
                                                      al_is_null(xao_var_is_nonfix_typed_p(al_sym("x"), piv)),
                                                      [&]() -> AlVal {
                                                        return al_and(
                                                          xao_total_int_p(al_sym("n"), AlMap{}, piv),
                                                          [&]() -> AlVal {
                                                            return al_and(
                                                              al_is_null(xao_total_fix_p(al_sym("n"), AlMap{}, piv)),
                                                              [&]() -> AlVal {
                                                                return al_and(
                                                                  al_is_null(xao_total_int_p(al_sym("y"), AlMap{}, piv)),
                                                                  [&]() -> AlVal {
                                                                    return al_and(
                                                                      xao_expr_has_nonfix_typed_p(
                                                                        sexp(al_sym("fx+"), sexp(al_sym("fx*"), al_sym("n"), int64_t{2}), int64_t{1}),
                                                                        piv
                                                                      ),
                                                                      [&]() -> AlVal {
                                                                        return al_and(
                                                                          xao_expr_has_nonfix_typed_p(sexp(al_sym("list"), sexp(al_sym("vec"), al_sym("y"))), piv),
                                                                          [&]() -> AlVal {
                                                                            return al_is_null(xao_expr_has_nonfix_typed_p(
                                                                              sexp(al_sym("fx+"), sexp(al_sym("fx*"), al_sym("x"), int64_t{2}), int64_t{1}),
                                                                              piv
                                                                            ));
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
  }();
  const auto r2 = xao_st_report(
    "t11-int-num-param-kinds",
    kinds_ok,
    "int/num parameters carry no fix61 fact, int stays a total exact integer, and the nested-operand scan finds both"
  );
  const auto ver_ok = al_and(
    xao_verify_root_step(
      sexp(al_sym("fx+"), al_sym("x"), int64_t{0}),
      al_sym("x"),
      al_sym("fxadd-zero-r"),
      al_sym("fwd"),
      lm,
      nullptr,
      AlMap{},
      iv_fix
    ),
    [&]() -> AlVal {
      return al_and(
        al_is_null(xao_verify_root_step(
          sexp(al_sym("fx+"), al_sym("x"), int64_t{0}),
          al_sym("x"),
          al_sym("fxadd-zero-r"),
          al_sym("fwd"),
          lm,
          nullptr,
          AlMap{},
          iv_int
        )),
        [&]() -> AlVal {
          return al_and(
            al_is_null(xao_verify_root_step(
              sexp(al_sym("fx+"), al_sym("x"), int64_t{0}),
              al_sym("x"),
              al_sym("fxadd-zero-r"),
              al_sym("fwd"),
              lm,
              nullptr,
              AlMap{},
              iv_num
            )),
            [&]() -> AlVal {
              return al_and(
                xao_verify_root_step(
                  sexp(al_sym("fx*"), al_sym("x"), int64_t{2}),
                  sexp(al_sym("fxshl"), al_sym("x"), int64_t{1}),
                  al_sym("fxmul-2-r"),
                  al_sym("fwd"),
                  lm,
                  nullptr,
                  AlMap{},
                  iv_fix
                ),
                [&]() -> AlVal {
                  return (al_is_null(xao_verify_root_step(
                      sexp(al_sym("fx*"), al_sym("x"), int64_t{2}),
                      sexp(al_sym("fxshl"), al_sym("x"), int64_t{1}),
                      al_sym("fxmul-2-r"),
                      al_sym("fwd"),
                      lm,
                      nullptr,
                      AlMap{},
                      iv_int
                    )) &&
                    al_is_null(xao_verify_root_step(
                      sexp(al_sym("fx*"), al_sym("x"), int64_t{2}),
                      sexp(al_sym("fxshl"), al_sym("x"), int64_t{1}),
                      al_sym("fxmul-2-r"),
                      al_sym("fwd"),
                      lm,
                      nullptr,
                      AlMap{},
                      iv_num
                    )) &&
                    al_is_null(xao_verify_root_step(
                      sexp(al_sym("fxand"), al_sym("x"), int64_t{0}),
                      int64_t{0},
                      al_sym("fxand-zero-r"),
                      al_sym("fwd"),
                      lm,
                      nullptr,
                      AlMap{},
                      iv_int
                    )));
                }
              );
            }
          );
        }
      );
    }
  );
  const auto r3 = xao_st_report(
    "t11-verifier-rejects-fixnum-step-on-int-num",
    ver_ok,
    "the zero-trust step verifier accepts fx laws on a fixnum and rejects the same steps on int and num"
  );
  const auto cert_ok = [&]() -> AlVal {
    const auto [cok, cbinders, _cvmap, cpmap] = xao_build_param_cert_envs(
      sexp(
        sexp(al_sym("x"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("int")),
        sexp(al_sym("y"), al_sym("num"))
      ),
      nullptr,
      AlMap{},
      nullptr,
      AlMap{},
      AlMap{}
    );
    return al_and(
      cok,
      [&]() -> AlVal {
        return (al_equal(cbinders, al_list("(p_x : BitVec 61)", "(p_n : Int)", "(p_y : OptVal)")) &&
          al_eq(al_map_get_or(cpmap, al_sym("x"), nullptr), al_sym("tfix")) &&
          al_eq(al_map_get_or(cpmap, al_sym("n"), nullptr), al_sym("tint")) &&
          al_eq(al_map_get_or(cpmap, al_sym("y"), nullptr), al_sym("total")));
      }
    );
  }();
  const auto r4 = xao_st_report(
    "t11-lean-cert-int-is-not-bitvec61",
    cert_ok,
    "an int parameter is modelled as a mathematical Int and a num parameter as an opaque total OptVal, never as BitVec 61"
  );
  return al_and(
    r1,
    [&]() -> AlVal {
      return al_and(
        r1b,
        [&]() -> AlVal {
          return al_and(r2, [&]() -> AlVal { return al_and(r3, [&]() -> AlVal { return r4; }); });
        }
      );
    }
  );
}

/// Wave-T11 part 2: whole-program behaviour, where every fixnum-only law fails closed on int/integer and on
/// num/number, i64 and fixnum keep every rewrite, exact ring laws still fire, and no binder launders the taint.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xao_st_test_t11_laws(auto laws) {
  const auto r5 = xao_st_check_prog(
    "t11-int-fixnum-laws-fail-closed",
    al_cat("(def f1 ((x int)) -> int (fx+ x 0))\n", "(def f2 ((x int)) -> int (fx* x 8))\n", "(def f3 ((x int) (y int)) -> int (fx- (fx+ x y) y))\n", "(def f4 ((x int)) -> int (fxand x 0))\n", "(def f5 ((x integer)) -> integer (fx+ x 0))\n", "(def f6 ((x int)) -> int (fxshl x 0))\n"),
    sexp(
      sexp(
        al_sym("def"),
        al_sym("f1"),
        sexp(sexp(al_sym("x"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(al_sym("fx+"), al_sym("x"), int64_t{0})
      ),
      sexp(
        al_sym("def"),
        al_sym("f2"),
        sexp(sexp(al_sym("x"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(al_sym("fx*"), al_sym("x"), int64_t{8})
      ),
      sexp(
        al_sym("def"),
        al_sym("f3"),
        sexp(sexp(al_sym("x"), al_sym("int")), sexp(al_sym("y"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(al_sym("fx-"), sexp(al_sym("fx+"), al_sym("x"), al_sym("y")), al_sym("y"))
      ),
      sexp(
        al_sym("def"),
        al_sym("f4"),
        sexp(sexp(al_sym("x"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(al_sym("fxand"), al_sym("x"), int64_t{0})
      ),
      sexp(
        al_sym("def"),
        al_sym("f5"),
        sexp(sexp(al_sym("x"), al_sym("integer"))),
        al_sym("->"),
        al_sym("integer"),
        sexp(al_sym("fx+"), al_sym("x"), int64_t{0})
      ),
      sexp(
        al_sym("def"),
        al_sym("f6"),
        sexp(sexp(al_sym("x"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(al_sym("fxshl"), al_sym("x"), int64_t{0})
      )
    ),
    laws
  );
  const auto r6 = xao_st_check_prog(
    "t11-num-arith-laws-fail-closed",
    al_cat("(def g1 ((y num)) -> num (fx+ y 0))\n", "(def g2 ((y num)) -> num (+ y 0))\n", "(def g3 ((y number)) -> number (fx* y 8))\n", "(def g4 ((y num)) (- y y))\n", "(def g5 ((y num)) (* y 0))\n"),
    sexp(
      sexp(
        al_sym("def"),
        al_sym("g1"),
        sexp(sexp(al_sym("y"), al_sym("num"))),
        al_sym("->"),
        al_sym("num"),
        sexp(al_sym("fx+"), al_sym("y"), int64_t{0})
      ),
      sexp(
        al_sym("def"),
        al_sym("g2"),
        sexp(sexp(al_sym("y"), al_sym("num"))),
        al_sym("->"),
        al_sym("num"),
        sexp(al_sym("+"), al_sym("y"), int64_t{0})
      ),
      sexp(
        al_sym("def"),
        al_sym("g3"),
        sexp(sexp(al_sym("y"), al_sym("number"))),
        al_sym("->"),
        al_sym("number"),
        sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
      ),
      sexp(
        al_sym("def"),
        al_sym("g4"),
        sexp(sexp(al_sym("y"), al_sym("num"))),
        sexp(al_sym("-"), al_sym("y"), al_sym("y"))
      ),
      sexp(
        al_sym("def"),
        al_sym("g5"),
        sexp(sexp(al_sym("y"), al_sym("num"))),
        sexp(al_sym("*"), al_sym("y"), int64_t{0})
      )
    ),
    laws
  );
  const auto r7 = xao_st_check_prog(
    "t11-i64-fixnum-laws-still-fire",
    al_cat("(def h1 ((x i64)) -> i64 (fx* x 8))\n", "(def h2 ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))\n", "(def h3 ((x fixnum)) -> fixnum (fx+ x 0))\n", "(def h4 ((x i64)) -> i64 (fxand x 0))\n"),
    sexp(
      sexp(
        al_sym("def"),
        al_sym("h1"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        al_sym("i64"),
        sexp(al_sym("fxshl"), al_sym("x"), int64_t{3})
      ),
      sexp(
        al_sym("def"),
        al_sym("h2"),
        sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
        al_sym("->"),
        al_sym("i64"),
        al_sym("x")
      ),
      sexp(
        al_sym("def"),
        al_sym("h3"),
        sexp(sexp(al_sym("x"), al_sym("fixnum"))),
        al_sym("->"),
        al_sym("fixnum"),
        al_sym("x")
      ),
      sexp(
        al_sym("def"),
        al_sym("h4"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        al_sym("i64"),
        int64_t{0}
      )
    ),
    laws
  );
  const auto r8 = xao_st_check_prog(
    "t11-int-exact-ring-law-ok",
    "(def e1 ((a int) (b int) (c int)) (+ (* a b) (* a c)))\n",
    sexp(
      sexp(
        al_sym("def"),
        al_sym("e1"),
        sexp(
          sexp(al_sym("a"), al_sym("int")),
          sexp(al_sym("b"), al_sym("int")),
          sexp(al_sym("c"), al_sym("int"))
        ),
        sexp(al_sym("*"), al_sym("a"), sexp(al_sym("+"), al_sym("b"), al_sym("c")))
      )
    ),
    laws
  );
  const auto r9 = xao_st_check_prog(
    "t11-int-root-exception-fails-closed",
    al_cat("(def a1 () -> int (+ 1 2))\n", "(def a2 () -> i64 (+ 1 2))\n", "(def a3 ((x i64)) -> int (car (cons x 0)))\n", "(def a4 ((x i64)) -> i64 (car (cons x 0)))\n"),
    sexp(
      sexp(
        al_sym("def"),
        al_sym("a1"),
        nullptr,
        al_sym("->"),
        al_sym("int"),
        sexp(al_sym("+"), int64_t{1}, int64_t{2})
      ),
      sexp(al_sym("def"), al_sym("a2"), nullptr, al_sym("->"), al_sym("i64"), int64_t{3}),
      sexp(
        al_sym("def"),
        al_sym("a3"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        al_sym("int"),
        sexp(al_sym("car"), sexp(al_sym("cons"), al_sym("x"), int64_t{0}))
      ),
      sexp(
        al_sym("def"),
        al_sym("a4"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        al_sym("i64"),
        al_sym("x")
      )
    ),
    laws
  );
  const auto r10 = xao_st_check_prog(
    "t11-int-binders-fail-closed",
    al_cat("(def l1 ((x i64)) (let (((y int) (fx+ x 1))) (fx+ y 0)))\n", "(def l2 ((x i64)) (lambda ((y int)) (fx+ y 0)))\n", "(def l3 ((x i64)) (let* (((y num) (fx+ x 1))) (fx* y 2)))\n", "(def l4 ((x i64)) (bind ((y int)) (values (fx+ x 1)) (fx+ y 0)))\n"),
    sexp(
      sexp(
        al_sym("def"),
        al_sym("l1"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        sexp(
          al_sym("let"),
          sexp(sexp(sexp(al_sym("y"), al_sym("int")), sexp(al_sym("fx+"), al_sym("x"), int64_t{1}))),
          sexp(al_sym("fx+"), al_sym("y"), int64_t{0})
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("l2"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        sexp(
          al_sym("lambda"),
          sexp(sexp(al_sym("y"), al_sym("int"))),
          sexp(al_sym("fx+"), al_sym("y"), int64_t{0})
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("l3"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        sexp(
          al_sym("let*"),
          sexp(sexp(sexp(al_sym("y"), al_sym("num")), sexp(al_sym("fx+"), al_sym("x"), int64_t{1}))),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{2})
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("l4"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        sexp(
          al_sym("bind"),
          sexp(sexp(al_sym("y"), al_sym("int"))),
          sexp(al_sym("values"), sexp(al_sym("fx+"), al_sym("x"), int64_t{1})),
          sexp(al_sym("fx+"), al_sym("y"), int64_t{0})
        )
      )
    ),
    laws
  );
  const auto r10b = xao_st_check_prog(
    "t11-untyped-binder-taint-fails-closed",
    al_cat("(def b1 ((x int)) -> int (let ((y x)) (fx* y 8)))\n", "(def b2 ((x int)) -> int (let ((y (+ x 1))) (fx* y 4)))\n", "(def b3 ((x int)) -> int (let* ((y x) (z y)) (fx* z 8)))\n", "(def b4 ((x int)) -> int (par-let ((y x)) (fx* y 8)))\n", "(def b5 ((x int)) -> int (bind (y) (values x) (fx* y 8)))\n", "(def b6 ((x int)) -> int (bind (y) x (fx* y 8)))\n", "(def b7 ((x int)) -> int (mv-let (y) (values x) (fx* y 8)))\n", "(def b8 ((x int)) -> int (match x (y (fx* y 8))))\n", "(def b9 ((x int)) -> int (let ((y (fx+ x 1))) (fx* y 8)))\n", "(def b10 ((x num)) -> num (let ((y (if t x 1))) (fx* y 8)))\n"),
    sexp(
      sexp(
        al_sym("def"),
        al_sym("b1"),
        sexp(sexp(al_sym("x"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("y"), al_sym("x"))),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("b2"),
        sexp(sexp(al_sym("x"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("y"), sexp(al_sym("+"), al_sym("x"), int64_t{1}))),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{4})
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("b3"),
        sexp(sexp(al_sym("x"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(
          al_sym("let*"),
          sexp(sexp(al_sym("y"), al_sym("x")), sexp(al_sym("z"), al_sym("y"))),
          sexp(al_sym("fx*"), al_sym("z"), int64_t{8})
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("b4"),
        sexp(sexp(al_sym("x"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(
          al_sym("par-let"),
          sexp(sexp(al_sym("y"), al_sym("x"))),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("b5"),
        sexp(sexp(al_sym("x"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(
          al_sym("bind"),
          sexp(al_sym("y")),
          sexp(al_sym("values"), al_sym("x")),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("b6"),
        sexp(sexp(al_sym("x"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(
          al_sym("bind"),
          sexp(al_sym("y")),
          al_sym("x"),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("b7"),
        sexp(sexp(al_sym("x"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(
          al_sym("mv-let"),
          sexp(al_sym("y")),
          sexp(al_sym("values"), al_sym("x")),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("b8"),
        sexp(sexp(al_sym("x"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(
          al_sym("match"),
          al_sym("x"),
          sexp(al_sym("y"), sexp(al_sym("fx*"), al_sym("y"), int64_t{8}))
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("b9"),
        sexp(sexp(al_sym("x"), al_sym("int"))),
        al_sym("->"),
        al_sym("int"),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("y"), sexp(al_sym("fx+"), al_sym("x"), int64_t{1}))),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("b10"),
        sexp(sexp(al_sym("x"), al_sym("num"))),
        al_sym("->"),
        al_sym("num"),
        sexp(
          al_sym("let"),
          sexp(sexp(al_sym("y"), sexp(al_sym("if"), true, al_sym("x"), int64_t{1}))),
          sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
        )
      )
    ),
    laws
  );
  return al_and(
    r5,
    [&]() -> AlVal {
      return al_and(
        r6,
        [&]() -> AlVal {
          return al_and(
            r7,
            [&]() -> AlVal {
              return al_and(
                r8,
                [&]() -> AlVal {
                  return al_and(r9, [&]() -> AlVal { return al_and(r10, [&]() -> AlVal { return r10b; }); });
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Wave-T11 part 3: a trusted custom law is never certified sound over exact integers, expression taint kinds
/// propagate exact-int and num correctly, and a container impl optimizes its members like any other impl.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xao_st_test_t11_taint(auto laws) {
  const auto cl_parsed = xao_parse_law_forms(
    sexp(
      sexp(
        al_sym("law"),
        al_sym("t11-fx-id"),
        sexp(al_sym("a")),
        sexp(al_sym("fx*"), al_sym("a"), int64_t{1}),
        sexp(al_sym("fx+"), al_sym("a"), int64_t{0})
      )
    )
  );
  const auto cl_laws = al_if(al_truthy(al_head(cl_parsed)), [&]() { return xao_append_fast(laws, al_tail(cl_parsed)); }, [&]() { return laws; });
  const auto r10c = al_and(
    (!al_is_null(al_head(cl_parsed))),
    [&]() -> AlVal {
      return xao_st_check_prog(
        "t11-custom-law-blocked-on-int-num",
        al_cat("(def d1 ((x int)) -> int (let ((y x)) (fx* y 1)))\n", "(def d2 ((x num)) -> num (let ((y x)) (fx* y 1)))\n", "(def d3 ((x int)) -> int (fx* x 1))\n", "(def d4 ((x num)) -> num (match x (y (fx* y 1))))\n"),
        sexp(
          sexp(
            al_sym("def"),
            al_sym("d1"),
            sexp(sexp(al_sym("x"), al_sym("int"))),
            al_sym("->"),
            al_sym("int"),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("y"), al_sym("x"))),
              sexp(al_sym("fx*"), al_sym("y"), int64_t{1})
            )
          ),
          sexp(
            al_sym("def"),
            al_sym("d2"),
            sexp(sexp(al_sym("x"), al_sym("num"))),
            al_sym("->"),
            al_sym("num"),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("y"), al_sym("x"))),
              sexp(al_sym("fx*"), al_sym("y"), int64_t{1})
            )
          ),
          sexp(
            al_sym("def"),
            al_sym("d3"),
            sexp(sexp(al_sym("x"), al_sym("int"))),
            al_sym("->"),
            al_sym("int"),
            sexp(al_sym("fx*"), al_sym("x"), int64_t{1})
          ),
          sexp(
            al_sym("def"),
            al_sym("d4"),
            sexp(sexp(al_sym("x"), al_sym("num"))),
            al_sym("->"),
            al_sym("num"),
            sexp(
              al_sym("match"),
              al_sym("x"),
              sexp(al_sym("y"), sexp(al_sym("fx*"), al_sym("y"), int64_t{1}))
            )
          )
        ),
        cl_laws
      );
    }
  );
  const auto taint_ok = [&]() -> AlVal {
    const auto [_tsh, tiv] = xao_split_param_info(
      sexp(
        sexp(al_sym("x"), al_sym("i64")),
        sexp(al_sym("n"), al_sym("int")),
        sexp(al_sym("y"), al_sym("num"))
      ),
      AlMap{},
      AlMap{},
      nullptr
    );
    return (al_is_null(xao_expr_taint_kind(sexp(al_sym("fx+"), al_sym("x"), int64_t{1}), AlMap{}, tiv)) &&
      al_eq(xao_expr_taint_kind(al_sym("n"), AlMap{}, tiv), al_sym("exact-int")) &&
      al_eq(xao_expr_taint_kind(sexp(al_sym("+"), al_sym("n"), int64_t{1}), AlMap{}, tiv), al_sym("exact-int")) &&
      al_eq(xao_expr_taint_kind(sexp(al_sym("if"), true, al_sym("n"), int64_t{1}), AlMap{}, tiv), al_sym("num")) &&
      al_eq(xao_expr_taint_kind(al_sym("y"), AlMap{}, tiv), al_sym("num")) &&
      al_eq(xao_expr_taint_kind(sexp(al_sym("+"), al_sym("n"), al_sym("y")), AlMap{}, tiv), al_sym("num")) &&
      al_eq(xao_scrutinee_pvar_kind(al_sym("n"), nullptr, AlMap{}, tiv), al_sym("exact-int")) &&
      al_eq(xao_scrutinee_pvar_kind(al_sym("y"), true, AlMap{}, tiv), al_sym("num")) &&
      al_eq(xao_scrutinee_pvar_kind(
        sexp(al_sym("cons"), al_sym("x"), int64_t{1}),
        true,
        AlMap{},
        tiv
      ), al_sym("non-int")) &&
      al_is_null(xao_scrutinee_pvar_kind(al_sym("x"), nullptr, AlMap{}, tiv)) &&
      al_eq(al_map_get_or(xao_intvars_bind_pat_vars(sexp(al_sym("p"), al_sym("q")), al_sym("exact-int"), AlMap{}), al_sym("p"), nullptr), al_sym("exact-int")) &&
      al_eq(al_map_get_or(xao_intvars_bind_pat_vars(sexp(al_sym("p")), al_sym("non-int"), AlMap{}), al_sym("p"), nullptr), al_sym("non-int")) &&
      al_is_null(al_map_get_or(xao_intvars_bind_pat_vars(
        sexp(al_sym("p")),
        nullptr,
        al_put(AlMap{}, al_sym("p"), al_sym("fix"))
      ), al_sym("p"), nullptr)));
  }();
  const auto r10d = xao_st_report(
    "t11-expr-taint-kinds",
    taint_ok,
    "an int-valued expression taints a binder as exact-int, anything mentioning num as num, and pattern binders inherit that kind"
  );
  const auto r10e = xao_st_check_prog(
    "t11-container-impl-members-optimized",
    al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "(impl (Ord (list i64)) (def cmp ((x i64) (y i64)) -> i64 (fx+ x 0))", " (def len ((x i64)) -> str \"s\"))\n", "(def user ((ys (list i64))) (if t (len ys) 1))\n"),
    sexp(
      sexp(
        al_sym("trait"),
        sexp(al_sym("ord"), al_sym("a")),
        sexp(
          al_sym("cmp"),
          sexp(sexp(al_sym("x"), al_sym("a")), sexp(al_sym("y"), al_sym("a"))),
          al_sym("->"),
          al_sym("i64")
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("ord"), sexp(al_sym("list"), al_sym("i64"))),
        sexp(
          al_sym("def"),
          al_sym("cmp"),
          sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          al_sym("x")
        ),
        sexp(
          al_sym("def"),
          al_sym("len"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("str"),
          "s"
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("user"),
        sexp(sexp(al_sym("ys"), sexp(al_sym("list"), al_sym("i64")))),
        sexp(al_sym("if"), true, sexp(al_sym("len"), al_sym("ys")), int64_t{1})
      )
    ),
    laws
  );
  return al_and(r10c, [&]() -> AlVal { return al_and(r10d, [&]() -> AlVal { return r10e; }); });
}

/// Wave-T11 part 4: declared `int`/`num` result positions the optimizer only sees through a callee signature or a
/// field (struct fields, ADT variant fields, def returns, module-qualified callees, setq-mutated binders) and the
/// taint index that records them.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xao_st_test_t11_decl_taint(auto laws) {
  const auto cl_parsed = xao_parse_law_forms(
    sexp(
      sexp(
        al_sym("law"),
        al_sym("t11-fx-id"),
        sexp(al_sym("a")),
        sexp(al_sym("fx*"), al_sym("a"), int64_t{1}),
        sexp(al_sym("fx+"), al_sym("a"), int64_t{0})
      )
    )
  );
  const auto cl_laws = al_if(al_truthy(al_head(cl_parsed)), [&]() { return xao_append_fast(laws, al_tail(cl_parsed)); }, [&]() { return laws; });
  const auto decl_src = al_cat("(struct S (v int) (w i64) (q num))\n", "(data T (A (n int)) (B (m i64)) (C (p num)))\n", "(def g ((x i64)) -> int (+ x 1))\n", "(def gn ((x i64)) -> num (+ x 1))\n", "(module mm (def mf ((x i64)) -> int (+ x 1)))\n", "(def e1 ((s S)) (fx* (s-v s) 8))\n", "(def e2 ((s S)) (fx* (s-q s) 8))\n", "(def e3 ((t T)) (fx* (A-n t) 8))\n", "(def e4 ((t T)) (fx* (C-p t) 8))\n", "(def e5 ((x i64)) (fx* (g x) 8))\n", "(def e6 ((x i64)) (fx* (gn x) 8))\n", "(def e7 ((x i64)) (fx* (mm/mf x) 8))\n", "(def e8 ((s S)) (let ((y (s-v s))) (fx* y 8)))\n", "(def e9 ((x i64)) (match (g x) (y (fx* y 8))))\n");
  const auto decl_exp = sexp(
    sexp(
      al_sym("struct"),
      al_sym("s"),
      sexp(al_sym("v"), al_sym("int")),
      sexp(al_sym("w"), al_sym("i64")),
      sexp(al_sym("q"), al_sym("num"))
    ),
    sexp(
      al_sym("data"),
      true,
      sexp(al_sym("a"), sexp(al_sym("n"), al_sym("int"))),
      sexp(al_sym("b"), sexp(al_sym("m"), al_sym("i64"))),
      sexp(al_sym("c"), sexp(al_sym("p"), al_sym("num")))
    ),
    sexp(
      al_sym("def"),
      al_sym("g"),
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      al_sym("int"),
      sexp(al_sym("+"), al_sym("x"), int64_t{1})
    ),
    sexp(
      al_sym("def"),
      al_sym("gn"),
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      al_sym("->"),
      al_sym("num"),
      sexp(al_sym("+"), al_sym("x"), int64_t{1})
    ),
    sexp(
      al_sym("module"),
      al_sym("mm"),
      sexp(
        al_sym("def"),
        al_sym("mf"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        al_sym("int"),
        sexp(al_sym("+"), al_sym("x"), int64_t{1})
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("e1"),
      sexp(sexp(al_sym("s"), al_sym("s"))),
      sexp(al_sym("fx*"), sexp(al_sym("s-v"), al_sym("s")), int64_t{8})
    ),
    sexp(
      al_sym("def"),
      al_sym("e2"),
      sexp(sexp(al_sym("s"), al_sym("s"))),
      sexp(al_sym("fx*"), sexp(al_sym("s-q"), al_sym("s")), int64_t{8})
    ),
    sexp(
      al_sym("def"),
      al_sym("e3"),
      sexp(sexp(true, true)),
      sexp(al_sym("fx*"), sexp(al_sym("a-n"), true), int64_t{8})
    ),
    sexp(
      al_sym("def"),
      al_sym("e4"),
      sexp(sexp(true, true)),
      sexp(al_sym("fx*"), sexp(al_sym("c-p"), true), int64_t{8})
    ),
    sexp(
      al_sym("def"),
      al_sym("e5"),
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      sexp(al_sym("fx*"), sexp(al_sym("g"), al_sym("x")), int64_t{8})
    ),
    sexp(
      al_sym("def"),
      al_sym("e6"),
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      sexp(al_sym("fx*"), sexp(al_sym("gn"), al_sym("x")), int64_t{8})
    ),
    sexp(
      al_sym("def"),
      al_sym("e7"),
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      sexp(al_sym("fx*"), sexp(al_sym("mm/mf"), al_sym("x")), int64_t{8})
    ),
    sexp(
      al_sym("def"),
      al_sym("e8"),
      sexp(sexp(al_sym("s"), al_sym("s"))),
      sexp(
        al_sym("let"),
        sexp(sexp(al_sym("y"), sexp(al_sym("s-v"), al_sym("s")))),
        sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
      )
    ),
    sexp(
      al_sym("def"),
      al_sym("e9"),
      sexp(sexp(al_sym("x"), al_sym("i64"))),
      sexp(
        al_sym("match"),
        sexp(al_sym("g"), al_sym("x")),
        sexp(al_sym("y"), sexp(al_sym("fx*"), al_sym("y"), int64_t{8}))
      )
    )
  );
  const auto r10g = xao_st_check_prog("t11-declared-result-taint-fails-closed", decl_src, decl_exp, laws);
  const auto r10h = al_and(
    (!al_is_null(al_head(cl_parsed))),
    [&]() -> AlVal {
      return xao_st_check_prog(
        "t11-declared-result-taint-custom-law-blocked",
        al_cat("(struct S (v int) (q num))\n", "(data T (A (n int)) (C (p num)))\n", "(def g ((x i64)) -> int (+ x 1))\n", "(def gn ((x i64)) -> num (+ x 1))\n", "(def c1 ((s S)) (fx* (s-v s) 1))\n", "(def c2 ((s S)) (fx* (s-q s) 1))\n", "(def c3 ((t T)) (fx* (A-n t) 1))\n", "(def c4 ((t T)) (fx* (C-p t) 1))\n", "(def c5 ((x i64)) (fx* (g x) 1))\n", "(def c6 ((x i64)) (fx* (gn x) 1))\n", "(def c7 ((s S)) (let ((y (s-v s))) (fx* y 1)))\n"),
        sexp(
          sexp(
            al_sym("struct"),
            al_sym("s"),
            sexp(al_sym("v"), al_sym("int")),
            sexp(al_sym("q"), al_sym("num"))
          ),
          sexp(
            al_sym("data"),
            true,
            sexp(al_sym("a"), sexp(al_sym("n"), al_sym("int"))),
            sexp(al_sym("c"), sexp(al_sym("p"), al_sym("num")))
          ),
          sexp(
            al_sym("def"),
            al_sym("g"),
            sexp(sexp(al_sym("x"), al_sym("i64"))),
            al_sym("->"),
            al_sym("int"),
            sexp(al_sym("+"), al_sym("x"), int64_t{1})
          ),
          sexp(
            al_sym("def"),
            al_sym("gn"),
            sexp(sexp(al_sym("x"), al_sym("i64"))),
            al_sym("->"),
            al_sym("num"),
            sexp(al_sym("+"), al_sym("x"), int64_t{1})
          ),
          sexp(
            al_sym("def"),
            al_sym("c1"),
            sexp(sexp(al_sym("s"), al_sym("s"))),
            sexp(al_sym("fx*"), sexp(al_sym("s-v"), al_sym("s")), int64_t{1})
          ),
          sexp(
            al_sym("def"),
            al_sym("c2"),
            sexp(sexp(al_sym("s"), al_sym("s"))),
            sexp(al_sym("fx*"), sexp(al_sym("s-q"), al_sym("s")), int64_t{1})
          ),
          sexp(
            al_sym("def"),
            al_sym("c3"),
            sexp(sexp(true, true)),
            sexp(al_sym("fx*"), sexp(al_sym("a-n"), true), int64_t{1})
          ),
          sexp(
            al_sym("def"),
            al_sym("c4"),
            sexp(sexp(true, true)),
            sexp(al_sym("fx*"), sexp(al_sym("c-p"), true), int64_t{1})
          ),
          sexp(
            al_sym("def"),
            al_sym("c5"),
            sexp(sexp(al_sym("x"), al_sym("i64"))),
            sexp(al_sym("fx*"), sexp(al_sym("g"), al_sym("x")), int64_t{1})
          ),
          sexp(
            al_sym("def"),
            al_sym("c6"),
            sexp(sexp(al_sym("x"), al_sym("i64"))),
            sexp(al_sym("fx*"), sexp(al_sym("gn"), al_sym("x")), int64_t{1})
          ),
          sexp(
            al_sym("def"),
            al_sym("c7"),
            sexp(sexp(al_sym("s"), al_sym("s"))),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("y"), sexp(al_sym("s-v"), al_sym("s")))),
              sexp(al_sym("fx*"), al_sym("y"), int64_t{1})
            )
          )
        ),
        cl_laws
      );
    }
  );
  const auto idx = xao_collect_taint_decls(
    sexp(
      sexp(
        al_sym("struct"),
        al_sym("s"),
        sexp(al_sym("v"), al_sym("int")),
        sexp(al_sym("w"), al_sym("i64")),
        sexp(al_sym("q"), al_sym("num"))
      ),
      sexp(
        al_sym("data"),
        true,
        sexp(al_sym("a"), sexp(al_sym("n"), al_sym("int"))),
        sexp(al_sym("b"), sexp(al_sym("m"), al_sym("i64"))),
        sexp(al_sym("c"), sexp(al_sym("p"), al_sym("num")))
      ),
      sexp(
        al_sym("def"),
        al_sym("g"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        al_sym("int"),
        sexp(al_sym("+"), al_sym("x"), int64_t{1})
      ),
      sexp(
        al_sym("def"),
        al_sym("gn"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        al_sym("num"),
        sexp(al_sym("+"), al_sym("x"), int64_t{1})
      ),
      sexp(
        al_sym("def"),
        al_sym("gi"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        al_sym("i64"),
        sexp(al_sym("+"), al_sym("x"), int64_t{1})
      ),
      sexp(
        al_sym("def"),
        al_sym("gr"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("int"), sexp(al_sym(">"), al_sym("result"), int64_t{0})),
        sexp(al_sym("+"), al_sym("x"), int64_t{1})
      ),
      sexp(
        al_sym("module"),
        al_sym("mm"),
        sexp(
          al_sym("def"),
          al_sym("mf"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("int"),
          sexp(al_sym("+"), al_sym("x"), int64_t{1})
        )
      )
    ),
    AlMap{}
  );
  const auto idx_ok = al_and(
    al_eq(al_map_get_or(idx, al_sym("s-v"), nullptr), al_sym("ret-exact-int")),
    [&]() -> AlVal {
      return al_and(
        al_eq(al_map_get_or(idx, al_sym("s-q"), nullptr), al_sym("ret-num")),
        [&]() -> AlVal {
          return al_and(
            al_is_null(al_map_get_or(idx, al_sym("s-w"), nullptr)),
            [&]() -> AlVal {
              return al_and(
                al_is_null(al_map_get_or(idx, al_sym("s-with-v"), nullptr)),
                [&]() -> AlVal {
                  return al_and(
                    al_eq(al_map_get_or(idx, al_sym("a-n"), nullptr), al_sym("ret-exact-int")),
                    [&]() -> AlVal {
                      return al_and(
                        al_eq(al_map_get_or(idx, al_sym("c-p"), nullptr), al_sym("ret-num")),
                        [&]() -> AlVal {
                          return al_and(
                            al_is_null(al_map_get_or(idx, al_sym("b-m"), nullptr)),
                            [&]() -> AlVal {
                              return al_and(
                                al_eq(al_map_get_or(idx, al_sym("g"), nullptr), al_sym("ret-exact-int")),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_eq(al_map_get_or(idx, al_sym("gn"), nullptr), al_sym("ret-num")),
                                    [&]() -> AlVal {
                                      return al_and(
                                        al_is_null(al_map_get_or(idx, al_sym("gi"), nullptr)),
                                        [&]() -> AlVal {
                                          return al_and(
                                            al_eq(al_map_get_or(idx, al_sym("gr"), nullptr), al_sym("ret-exact-int")),
                                            [&]() -> AlVal {
                                              return al_and(
                                                al_eq(al_map_get_or(idx, al_sym("mm/mf"), nullptr), al_sym("ret-exact-int")),
                                                [&]() -> AlVal {
                                                  return al_and(
                                                    al_eq(xao_decl_result_taint_kind(al_sym("integer")), al_sym("ret-exact-int")),
                                                    [&]() -> AlVal {
                                                      return al_and(
                                                        al_eq(xao_decl_result_taint_kind(al_sym("number")), al_sym("ret-num")),
                                                        [&]() -> AlVal {
                                                          return al_and(
                                                            al_is_null(xao_decl_result_taint_kind(sexp(al_sym("list"), al_sym("int")))),
                                                            [&]() -> AlVal {
                                                              return al_and(
                                                                al_is_null(xao_decl_result_taint_kind(al_sym("i64"))),
                                                                [&]() -> AlVal {
                                                                  return al_and(
                                                                    al_is_null(xao_var_is_int_p(al_sym("g"), idx)),
                                                                    [&]() -> AlVal {
                                                                      return al_and(
                                                                        al_is_null(xao_var_is_fix_p(al_sym("g"), idx)),
                                                                        [&]() -> AlVal {
                                                                          return xao_var_is_nonfix_typed_p(al_sym("g"), idx);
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
  const auto r10i = xao_st_report(
    "t11-declared-result-taint-index",
    idx_ok,
    "def, impl and field result types index as ret-exact-int/ret-num under plain and module-qualified names, i64 and field updaters not at all"
  );
  const auto r10f = al_and(
    (!al_is_null(al_head(cl_parsed))),
    [&]() -> AlVal {
      return xao_st_check_prog(
        "t11-setq-mutated-int-stays-fail-closed",
        al_cat("(def m1 ((x int)) -> int (let ((y x)) (setq y y) (fx* y 1)))\n", "(def m2 ((x int)) -> int (let (((y int) x)) (setq y y) (fx* y 1)))\n", "(def m3 ((x num)) -> num (let ((y x)) (setq y y) (fx* y 1)))\n", "(def m4 ((x int)) -> int (let ((y x)) (setq y y) (fx* y 8)))\n"),
        sexp(
          sexp(
            al_sym("def"),
            al_sym("m1"),
            sexp(sexp(al_sym("x"), al_sym("int"))),
            al_sym("->"),
            al_sym("int"),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("y"), al_sym("x"))),
              sexp(al_sym("setq"), al_sym("y"), al_sym("y")),
              sexp(al_sym("fx*"), al_sym("y"), int64_t{1})
            )
          ),
          sexp(
            al_sym("def"),
            al_sym("m2"),
            sexp(sexp(al_sym("x"), al_sym("int"))),
            al_sym("->"),
            al_sym("int"),
            sexp(
              al_sym("let"),
              sexp(sexp(sexp(al_sym("y"), al_sym("int")), al_sym("x"))),
              sexp(al_sym("setq"), al_sym("y"), al_sym("y")),
              sexp(al_sym("fx*"), al_sym("y"), int64_t{1})
            )
          ),
          sexp(
            al_sym("def"),
            al_sym("m3"),
            sexp(sexp(al_sym("x"), al_sym("num"))),
            al_sym("->"),
            al_sym("num"),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("y"), al_sym("x"))),
              sexp(al_sym("setq"), al_sym("y"), al_sym("y")),
              sexp(al_sym("fx*"), al_sym("y"), int64_t{1})
            )
          ),
          sexp(
            al_sym("def"),
            al_sym("m4"),
            sexp(sexp(al_sym("x"), al_sym("int"))),
            al_sym("->"),
            al_sym("int"),
            sexp(
              al_sym("let"),
              sexp(sexp(al_sym("y"), al_sym("x"))),
              sexp(al_sym("setq"), al_sym("y"), al_sym("y")),
              sexp(al_sym("fx*"), al_sym("y"), int64_t{8})
            )
          )
        ),
        cl_laws
      );
    }
  );
  return al_and(
    r10g,
    [&]() -> AlVal {
      return al_and(r10h, [&]() -> AlVal { return al_and(r10i, [&]() -> AlVal { return r10f; }); });
    }
  );
}

/// Wave-T11 part 5: Traits v2 supertraits, default methods and parameterized impls survive a roundtrip and
/// optimize, a default method shadows a builtin, malformed impls fail closed, the macro guard stays off, and the
/// sequential and pmap-vec paths agree exactly.
// effects: (!io !fs-ro !try)
[[nodiscard]] AlVal xao_st_test_t11_traits(auto laws, auto tmp_dir) {
  const auto r11 = xao_st_check_prog(
    "t11-traits-v2-roundtrip-and-opt",
    al_cat("(trait (Eq a) (def eqv ((x a) (y a)) -> bool))\n", "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64)", " (def le ((x a) (y a)) -> bool (fx<= (fx+ (cmp x y) 0) 0)))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y)))\n", "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (fx* 3 1)))\n", "(impl ((a Ord) (b Ord)) (Ord (pair a b)) \"doc\" (def cmp ((x i64) (y i64)) -> i64 (fx+ x 0)))\n", "(def q0 ((x i64)) -> i64 (fx* x 8))\n"),
    sexp(
      sexp(
        al_sym("trait"),
        sexp(al_sym("eq"), al_sym("a")),
        sexp(
          al_sym("def"),
          al_sym("eqv"),
          sexp(sexp(al_sym("x"), al_sym("a")), sexp(al_sym("y"), al_sym("a"))),
          al_sym("->"),
          al_sym("bool")
        )
      ),
      sexp(
        al_sym("trait"),
        sexp(al_sym("ord"), al_sym("a")),
        al_sym(":super"),
        sexp(al_sym("eq"), al_sym("a")),
        sexp(
          al_sym("def"),
          al_sym("cmp"),
          sexp(sexp(al_sym("x"), al_sym("a")), sexp(al_sym("y"), al_sym("a"))),
          al_sym("->"),
          al_sym("i64")
        ),
        sexp(
          al_sym("def"),
          al_sym("le"),
          sexp(sexp(al_sym("x"), al_sym("a")), sexp(al_sym("y"), al_sym("a"))),
          al_sym("->"),
          al_sym("bool"),
          sexp(
            al_sym("fx<="),
            sexp(al_sym("fx+"), sexp(al_sym("cmp"), al_sym("x"), al_sym("y")), int64_t{0}),
            int64_t{0}
          )
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(al_sym("ord"), al_sym("i64")),
        sexp(
          al_sym("def"),
          al_sym("cmp"),
          sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          al_sym("x")
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(sexp(al_sym("a"), al_sym("ord"))),
        sexp(al_sym("ord"), sexp(al_sym("list"), al_sym("a"))),
        sexp(
          al_sym("def"),
          al_sym("cmp"),
          sexp(
            sexp(al_sym("x"), sexp(al_sym("list"), al_sym("a"))),
            sexp(al_sym("y"), sexp(al_sym("list"), al_sym("a")))
          ),
          al_sym("->"),
          al_sym("i64"),
          int64_t{3}
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(sexp(al_sym("a"), al_sym("ord")), sexp(al_sym("b"), al_sym("ord"))),
        sexp(al_sym("ord"), sexp(al_sym("pair"), al_sym("a"), al_sym("b"))),
        "doc",
        sexp(
          al_sym("def"),
          al_sym("cmp"),
          sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          al_sym("x")
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("q0"),
        sexp(sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        al_sym("i64"),
        sexp(al_sym("fxshl"), al_sym("x"), int64_t{3})
      )
    ),
    laws
  );
  const auto r12 = xao_st_check_prog(
    "t11-traits-v2-default-method-shadows-builtin",
    al_cat("(trait (Shown a) (def len ((x a)) -> str \"s\"))\n", "(def user ((ys (list i64))) (if t (len ys) 1))\n"),
    sexp(
      sexp(
        al_sym("trait"),
        sexp(al_sym("shown"), al_sym("a")),
        sexp(
          al_sym("def"),
          al_sym("len"),
          sexp(sexp(al_sym("x"), al_sym("a"))),
          al_sym("->"),
          al_sym("str"),
          "s"
        )
      ),
      sexp(
        al_sym("def"),
        al_sym("user"),
        sexp(sexp(al_sym("ys"), sexp(al_sym("list"), al_sym("i64")))),
        sexp(al_sym("if"), true, sexp(al_sym("len"), al_sym("ys")), int64_t{1})
      )
    ),
    laws
  );
  const auto r13 = xao_st_check_prog(
    "t11-param-impl-malformed-fail-closed",
    al_cat("(impl ((a)) (Ord (list a)) (def c1 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl ((a Ord)) (Ord) (def c2 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl ((a Ord) (a Show)) (Ord (list a)) (def c3 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl ((a i64)) (Ord (list a)) (def c4 ((x i64)) -> i64 (fx+ x 0)))\n", "(impl () (Ord (list a)) (def c5 ((x i64)) -> i64 (fx+ x 0)))\n"),
    sexp(
      sexp(
        al_sym("impl"),
        sexp(sexp(al_sym("a"))),
        sexp(al_sym("ord"), sexp(al_sym("list"), al_sym("a"))),
        sexp(
          al_sym("def"),
          al_sym("c1"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("fx+"), al_sym("x"), int64_t{0})
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(sexp(al_sym("a"), al_sym("ord"))),
        sexp(al_sym("ord")),
        sexp(
          al_sym("def"),
          al_sym("c2"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("fx+"), al_sym("x"), int64_t{0})
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(sexp(al_sym("a"), al_sym("ord")), sexp(al_sym("a"), al_sym("show"))),
        sexp(al_sym("ord"), sexp(al_sym("list"), al_sym("a"))),
        sexp(
          al_sym("def"),
          al_sym("c3"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("fx+"), al_sym("x"), int64_t{0})
        )
      ),
      sexp(
        al_sym("impl"),
        sexp(sexp(al_sym("a"), al_sym("i64"))),
        sexp(al_sym("ord"), sexp(al_sym("list"), al_sym("a"))),
        sexp(
          al_sym("def"),
          al_sym("c4"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("fx+"), al_sym("x"), int64_t{0})
        )
      ),
      sexp(
        al_sym("impl"),
        nullptr,
        sexp(al_sym("ord"), sexp(al_sym("list"), al_sym("a"))),
        sexp(
          al_sym("def"),
          al_sym("c5"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("fx+"), al_sym("x"), int64_t{0})
        )
      )
    ),
    laws
  );
  const auto mg_src = al_cat("(defmacro twice (e) (list 'fx+ e e))\n", "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64))\n", "(impl ((a Ord)) (Ord (list a)) (def cmp ((x i64) (y i64)) -> i64 (twice (fx+ x 0)))", " (def eqv ((x i64) (y i64)) -> bool (fx= (fx+ x 0) y)))\n", "(def plain ((n i64)) -> i64 (fx+ n 0))\n");
  const auto mg_p = xao_parse_program(mg_src);
  const auto mg_ok = al_and(
    al_head(mg_p),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto [mg_of, mg_sv, _mg_cr] = xao_optimize_program_guarded(
          al_tail(mg_p),
          laws,
          int64_t{4},
          int64_t{250},
          nullptr,
          tmp_dir
        );
        return (al_equal(mg_of, sexp(
            sexp(
              al_sym("defmacro"),
              al_sym("twice"),
              sexp(al_sym("e")),
              sexp(al_sym("list"), sexp(al_sym("quote"), al_sym("fx+")), al_sym("e"), al_sym("e"))
            ),
            sexp(
              al_sym("trait"),
              sexp(al_sym("ord"), al_sym("a")),
              al_sym(":super"),
              sexp(al_sym("eq"), al_sym("a")),
              sexp(
                al_sym("def"),
                al_sym("cmp"),
                sexp(sexp(al_sym("x"), al_sym("a")), sexp(al_sym("y"), al_sym("a"))),
                al_sym("->"),
                al_sym("i64")
              )
            ),
            sexp(
              al_sym("impl"),
              sexp(sexp(al_sym("a"), al_sym("ord"))),
              sexp(al_sym("ord"), sexp(al_sym("list"), al_sym("a"))),
              sexp(
                al_sym("def"),
                al_sym("cmp"),
                sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
                al_sym("->"),
                al_sym("i64"),
                sexp(al_sym("twice"), sexp(al_sym("fx+"), al_sym("x"), int64_t{0}))
              ),
              sexp(
                al_sym("def"),
                al_sym("eqv"),
                sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
                al_sym("->"),
                al_sym("bool"),
                sexp(al_sym("fx="), al_sym("x"), al_sym("y"))
              )
            ),
            sexp(
              al_sym("def"),
              al_sym("plain"),
              sexp(sexp(al_sym("n"), al_sym("i64"))),
              al_sym("->"),
              al_sym("i64"),
              al_sym("n")
            )
          )) &&
          (al_at_c<0>(mg_sv) == int64_t{3}) &&
          (al_at_c<1>(mg_sv) == int64_t{2}));
      }();
    }
  );
  const auto r14 = xao_st_report(
    "t11-param-impl-macro-guard",
    mg_ok,
    "a parameterized impl keeps the file out of strict mode; its macro-calling member is restored verbatim, defuns=3 rewritten=2"
  );
  const auto par_src = al_cat("(trait (Eq a) (def eqv ((x a) (y a)) -> bool))\n", "(trait (Ord a) :super (Eq a) (def cmp ((x a) (y a)) -> i64)", " (def le ((x a) (y a)) -> bool (fx<= (fx+ (cmp x y) 0) 0)))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y)))\n", "(impl ((a Ord)) (Ord (list a)) (def cmp ((x (list a)) (y (list a))) -> i64 (fx* 3 1)))\n", "(def p0 ((x int)) -> int (fx+ x 0))\n", "(def p1 ((y num)) -> num (fx* y 8))\n", "(def p2 ((x i64)) -> i64 (fx* x 8))\n", "(def p3 ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))\n", "(def p4 ((a int) (b int) (c int)) (+ (* a b) (* a c)))\n", "(def p5 ((x integer)) -> integer (fxshl x 0))\n");
  const auto par_p = xao_parse_lisp(par_src);
  const auto par_ok = al_and(
    al_head(par_p),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto pf = al_tail(par_p);
        const auto imp = xao_find_impure_defuns(pf);
        const auto sh = xao_collect_top_shadow(pf, AlMap{});
        const auto bmap = xao_builtin_law_names_map();
        const auto [par_of, par_sv, par_cr] = xao_optimize_program_cert(pf, laws, int64_t{4}, int64_t{250});
        const auto [seq_of, seq_cnt, seq_cr] = xao_opt_program_seq_loop(
          pf,
          laws,
          int64_t{4},
          int64_t{250},
          imp,
          sh,
          true,
          bmap,
          nullptr,
          nullptr,
          nullptr,
          int64_t{0},
          int64_t{0},
          int64_t{0}
        );
        return (al_equal(par_of, seq_of) &&
          (al_at_c<0>(par_sv) == al_at_c<0>(seq_cnt)) &&
          (al_at_c<1>(par_sv) == al_at_c<1>(seq_cnt)) &&
          (al_at_c<2>(par_sv) == al_at_c<2>(seq_cnt)) &&
          al_equal(xao_emit_lean_proof_text(par_cr, laws), xao_emit_lean_proof_text(seq_cr, laws)) &&
          (al_at_c<0>(par_sv) == int64_t{8}) &&
          (al_at_c<1>(par_sv) == int64_t{5}) &&
          (al_at_c<2>(par_sv) == int64_t{5}) &&
          al_equal(al_nth(int64_t{0}, par_of), al_nth(int64_t{0}, pf)) &&
          al_equal(al_nth(int64_t{1}, par_of), al_nth(int64_t{1}, pf)) &&
          al_equal(al_nth(int64_t{4}, par_of), al_nth(int64_t{4}, pf)) &&
          al_equal(al_nth(int64_t{5}, par_of), al_nth(int64_t{5}, pf)) &&
          al_equal(al_nth(int64_t{9}, par_of), al_nth(int64_t{9}, pf)));
      }();
    }
  );
  const auto r15 = xao_st_report(
    "t11-traits-v2-int-num-parallel-parity",
    par_ok,
    "Traits v2 plus int/num program: pmap-vec AST, count and Lean 4 certificate parity with the sequential path"
  );
  return al_and(
    r11,
    [&]() -> AlVal {
      return al_and(
        r12,
        [&]() -> AlVal {
          return al_and(r13, [&]() -> AlVal { return al_and(r14, [&]() -> AlVal { return r15; }); });
        }
      );
    }
  );
}

/// R29 adversarial soundness regressions: quote arity, lambda totality, module/import visibility, case catch-all, and cert float arith.
// effects: (!io !fs !try)
[[nodiscard]] AlVal xao_st_test_r29_soundness(auto laws, auto tmp_dir) {
  [[maybe_unused]] const auto _wext = al_write_file(xao_path_join(tmp_dir, "r29ext.aln"), "(module r29ext (export pub) (def pub () 1) (def priv () 2))\n");
  const auto ok_q2 = xao_st_kept_guarded(
    "r29-quote-2arg-kept",
    "(def f () (if (quote 1 2) 1 1))",
    tmp_dir,
    laws
  );
  const auto ok_q0 = xao_st_kept_guarded("r29-quote-0arg-kept", "(def f () (if (quote) 1 1))", tmp_dir, laws);
  const auto ok_lam_tot = al_is_null(xao_total_expr_p(
    sexp(al_sym("lambda"), sexp(al_sym("x")), al_sym("unbound-r29")),
    AlMap{},
    AlMap{}
  ));
  const auto ok_lam_ver = al_is_null(xao_verify_rewrite(
    sexp(
      al_sym("if"),
      sexp(al_sym("lambda"), sexp(al_sym("x")), al_sym("unbound-r29")),
      int64_t{1},
      int64_t{1}
    ),
    int64_t{1},
    al_list(
      al_list(
        sexp(
          al_sym("if"),
          sexp(al_sym("lambda"), sexp(al_sym("x")), al_sym("unbound-r29")),
          int64_t{1},
          int64_t{1}
        ),
        int64_t{1},
        al_sym("if-same"),
        al_sym("fwd")
      )
    ),
    laws
  ));
  const auto ok_mod_priv = xao_st_kept_guarded(
    "r29-mod-private-kept",
    "(module m (export a) (def a () 1) (def secret () 2)) (def f () (if m/secret 1 1))",
    tmp_dir,
    laws
  );
  const auto ok_ext_as = xao_st_kept_guarded(
    "r29-ext-alias-kept",
    "(import r29ext :as em) (def f () (if r29ext/priv 1 1)) (def g () (if r29ext/pub 1 1))",
    tmp_dir,
    laws
  );
  const auto ok_imp_ord = xao_st_kept_guarded(
    "r29-forward-import-kept",
    "(module m (export a) (def a () 1)) (def f () (if a 1 1)) (import m)",
    tmp_dir,
    laws
  );
  const auto ok_no_exp = xao_st_kept_guarded(
    "r29-no-export-mod-kept",
    "(module m (def secret () 2)) (import m) (def f () (if secret 1 1))",
    tmp_dir,
    laws
  );
  const auto ok_case_ni = al_and(
    xao_expr_may_be_non_int_p(
      sexp(
        al_sym("case"),
        al_sym("x"),
        sexp(int64_t{1}, int64_t{5}),
        sexp(al_sym("otherwise"), int64_t{6})
      ),
      AlMap{},
      al_put(AlMap{}, al_sym("x"), al_sym("fix"))
    ),
    [&]() -> AlVal {
      return (!(al_truthy(xao_expr_may_be_non_int_p(
        sexp(al_sym("case"), al_sym("x"), sexp(int64_t{1}, int64_t{5}), sexp(true, int64_t{6})),
        AlMap{},
        al_put(AlMap{}, al_sym("x"), al_sym("fix"))
      ))));
    }
  );
  const auto ok_cert_fl = (al_is_null(xao_cert_infer_pred(
      sexp(al_sym("+"), al_sym("a"), al_sym("b")),
      al_put(al_put(AlMap{}, al_sym("a"), al_sym("total")), al_sym("b"), al_sym("total")),
      AlMap{}
    )) &&
    al_eq(xao_cert_infer_pred(
      sexp(al_sym("+"), al_sym("a"), al_sym("b")),
      al_put(al_put(AlMap{}, al_sym("a"), al_sym("int")), al_sym("b"), al_sym("int")),
      AlMap{}
    ), al_sym("int")) &&
    al_eq(xao_cert_infer_pred(
      sexp(al_sym("+"), al_sym("a"), al_sym("b")),
      al_put(al_put(AlMap{}, al_sym("a"), al_sym("tint")), al_sym("b"), al_sym("tint")),
      AlMap{}
    ), al_sym("tint")));
  const auto ok_extra = xao_st_report(
    "r29-totality-case-cert-guards",
    al_and(
      ok_lam_tot,
      [&]() -> AlVal {
        return al_and(
          ok_lam_ver,
          [&]() -> AlVal {
            return al_and(ok_case_ni, [&]() -> AlVal { return ok_cert_fl; });
          }
        );
      }
    ),
    "lambda totality/verifier, case otherwise vs t non-int, and cert float + guard verified"
  );
  return al_and(
    ok_q2,
    [&]() -> AlVal {
      return al_and(
        ok_q0,
        [&]() -> AlVal {
          return al_and(
            ok_mod_priv,
            [&]() -> AlVal {
              return al_and(
                ok_ext_as,
                [&]() -> AlVal {
                  return al_and(
                    ok_imp_ord,
                    [&]() -> AlVal {
                      return al_and(ok_no_exp, [&]() -> AlVal { return ok_extra; });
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

/// Builds d nested `(module m ... (def f (x) x) ...)` source text iteratively.
// local
[[nodiscard]] std::string xao_st_nested_mod_src(int64_t d, int64_t i, std::vector<std::string> open, std::vector<std::string> close) {
  if (i >= d) {
    return al_cat(al_string_join(open, ""), "(def f (x) x)", al_string_join(close, ""));
  } else {
    return xao_st_nested_mod_src(
      d,
      al_fx_add(i, int64_t{1}),
      al_cons("(module m ", open),
      al_cons(")", close)
    );
  }
}

/// Builds a d-deep nested `(+ (+ ... x 0.0) ...)` expression iteratively for O(1)-stack e-graph/codec verification.
// local
[[nodiscard]] AlVal xao_st_deep_float_expr(int64_t d, AlVal acc) {
  if (d <= int64_t{0}) {
    return acc;
  } else {
    return xao_st_deep_float_expr(
      al_fx_sub(d, int64_t{1}),
      al_list(al_sym("+"), acc, al_list(al_sym("%f64"), "0.0"))
    );
  }
}

/// Regressions for O(D^3) nested-module DoS guard and O(1)-stack xao-add-expr / float-wrapper codec on 50k-deep expressions.
// local
// effects: (!io !fs-ro !try)
[[nodiscard]] bool xao_st_nested_mod_and_deep_add(auto laws, auto tmp_dir) {
  const auto msrc = xao_st_nested_mod_src(int64_t{1000}, int64_t{0}, {}, {});
  const auto mpr = xao_parse_program_raw(msrc);
  const auto mforms = al_if(al_truthy(al_head(mpr)), [&]() { return al_tail(mpr); }, [&]() { return nullptr; });
  const auto t0 = al_sys_time_ns();
  const auto mres = xao_mg_resolve(mforms, tmp_dir, nullptr);
  const auto mok = al_and(
    al_head(mpr),
    [&]() -> AlVal {
      return al_and(
        xao_mod_depth_exceeded_p(mforms),
        [&]() -> AlVal {
          return al_and(
            al_at_c<1>(mres),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto [of, sv, _cr] = xao_optimize_program_guarded_res(mforms, laws, int64_t{4}, int64_t{250}, nullptr, mres);
                return ((al_at_c<0>(sv) == int64_t{1}) && (al_at_c<1>(sv) == int64_t{0}) && (!al_is_null(of)));
              }();
            }
          );
        }
      );
    }
  );
  const auto m_ms = xao_ms_since(t0);
  const auto dexpr = xao_st_deep_float_expr(int64_t{50000}, al_sym("x"));
  const auto dec = xao_fl_dec_m(dexpr, int64_t{0});
  const auto enc = xao_enc_core(dec);
  const auto dok = [&]() -> AlVal {
    const auto [rn, eg] = xao_add_expr(dexpr, xao_eg_empty(), AlMap{}, AlMap{});
    return ((rn >= int64_t{0}) && (xao_eg_next(eg) > int64_t{50000}) && al_is_pair(enc));
  }();
  const auto ok = al_and(
    mok,
    [&]() -> AlVal {
      return al_and((m_ms < int64_t{2000}), [&]() -> AlVal { return dok; });
    }
  );
  (void)(al_print(al_cat("  [", (al_truthy(ok) ? "PASS" : "FAIL"), "] hostile-nested-module-1k-and-deep-50k-add-expr (mod_ms=", al_str(m_ms), ")")));
  return al_truthy(ok);
}

/// Execute the full internal optimizer self-test suite inside a pre-validated private scratch directory. The Lean chain
/// (rule module build plus the kernel checks of three precomputed certificates) runs in the background while the
/// in-process tests run, and its checks are reported after them.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xao_run_self_test_in(auto tmp_dir) {
  const auto t0 = al_sys_time_ns();
  const auto laws = xao_builtin_laws();
  const auto certs = xao_st_kernel_certs(laws, al_narrow<std::string>(tmp_dir));
  const auto chain = xao_st_start_lean_chain(al_narrow<std::string>(tmp_dir), certs);
  const auto all_ok = xao_all_pass(
    xao_st_check_prog(
      "greedy-trap-factor",
      "(def f ((a i64) (b i64) (c i64)) -> i64 (+ (* a b) (* a c)))",
      sexp(
        sexp(
          al_sym("def"),
          al_sym("f"),
          sexp(
            sexp(al_sym("a"), al_sym("i64")),
            sexp(al_sym("b"), al_sym("i64")),
            sexp(al_sym("c"), al_sym("i64"))
          ),
          al_sym("->"),
          al_sym("i64"),
          sexp(al_sym("*"), al_sym("a"), sexp(al_sym("+"), al_sym("b"), al_sym("c")))
        )
      ),
      laws
    ),
    xao_st_check_prog(
      "greedy-trap-cancel-r",
      "(def f ((x i64) (y i64)) -> i64 (fx- (fx+ x y) y))",
      sexp(
        sexp(
          al_sym("def"),
          al_sym("f"),
          sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          al_sym("x")
        )
      ),
      laws
    ),
    xao_st_check_prog(
      "greedy-trap-cancel-comm",
      "(def f ((x i64) (y i64)) -> i64 (fx- (fx+ x y) x))",
      sexp(
        sexp(
          al_sym("def"),
          al_sym("f"),
          sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("y"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          al_sym("y")
        )
      ),
      laws
    ),
    xao_st_opt_list(
      al_list(
        al_list(
          "strength-reduce-8",
          sexp(al_sym("fx*"), al_sym("x"), int64_t{8}),
          sexp(al_sym("fxshl"), al_sym("x"), int64_t{3})
        ),
        al_list(
          "strength-reduce-4-l",
          sexp(al_sym("fx*"), int64_t{4}, al_sym("x")),
          sexp(al_sym("fxshl"), al_sym("x"), int64_t{2})
        ),
        al_list(
          "dead-branch-same",
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("c"), int64_t{1})),
            sexp(
              al_sym("if"),
              al_sym("c"),
              sexp(al_sym("+"), al_sym("a"), al_sym("b")),
              sexp(al_sym("+"), al_sym("a"), al_sym("b"))
            )
          ),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("c"), int64_t{1})),
            sexp(al_sym("+"), al_sym("a"), al_sym("b"))
          )
        )
      ),
      laws
    ),
    xao_st_check_opt(
      "dead-branch-const",
      sexp(
        al_sym("if"),
        true,
        int64_t{1},
        sexp(al_sym("if"), nullptr, int64_t{2}, int64_t{3})
      ),
      int64_t{1},
      laws
    ),
    xao_st_check_prog(
      "keep-reverse-copies",
      "(def f (a b) (reverse (reverse (list a b))))",
      sexp(
        sexp(
          al_sym("def"),
          al_sym("f"),
          sexp(al_sym("a"), al_sym("b")),
          sexp(
            al_sym("reverse"),
            sexp(al_sym("reverse"), sexp(al_sym("list"), al_sym("a"), al_sym("b")))
          )
        )
      ),
      laws
    ),
    xao_st_kept(
      "stream-fusion-car-cons-typed-any-kept",
      sexp(
        al_sym("car"),
        sexp(al_sym("cons"), sexp(al_sym("append"), nullptr, al_sym("xs")), al_sym("ys"))
      ),
      laws
    ),
    xao_st_check_opt(
      "const-fold-fx",
      sexp(
        al_sym("fx+"),
        sexp(al_sym("fx*"), int64_t{3}, int64_t{4}),
        sexp(al_sym("fx-"), int64_t{10}, int64_t{5})
      ),
      int64_t{17},
      laws
    ),
    xao_st_kept_list(
      al_list(
        al_cons("side-effect-mul-zero", sexp(al_sym("*"), sexp(al_sym("print"), int64_t{1}), int64_t{0})),
        al_cons("side-effect-if-same", sexp(al_sym("if"), sexp(al_sym("print"), int64_t{1}), al_sym("a"), al_sym("a"))),
        al_cons("side-effect-distrib", sexp(
          al_sym("+"),
          sexp(al_sym("*"), sexp(al_sym("print"), int64_t{1}), al_sym("b")),
          sexp(al_sym("*"), sexp(al_sym("print"), int64_t{1}), al_sym("c"))
        ))
      ),
      laws
    ),
    xao_st_test_custom_laws(laws, tmp_dir),
    xao_st_test_tampered(laws),
    xao_st_e2e_parity(laws, tmp_dir),
    xao_st_test_soundness(laws),
    xao_st_test_emit_lean_proof(laws),
    xao_st_test_sprint234(laws),
    xao_st_test_parallel_parity(laws),
    xao_st_check_prog(
      "par-let-no-ast-corrupt",
      "(def f () (par-let ((car (cons 1 2))) (let ((y 1)) y)))",
      sexp(
        sexp(
          al_sym("def"),
          al_sym("f"),
          nullptr,
          sexp(
            al_sym("par-let"),
            sexp(sexp(al_sym("car"), sexp(al_sym("cons"), int64_t{1}, int64_t{2}))),
            sexp(al_sym("let"), sexp(sexp(al_sym("y"), int64_t{1})), al_sym("y"))
          )
        )
      ),
      laws
    ),
    xao_st_check_prog(
      "par-let-shadow-intvar",
      "(def f ((x i64)) -> i64 (par-let ((x \"str\")) (+ x 0)))",
      sexp(
        sexp(
          al_sym("def"),
          al_sym("f"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(
            al_sym("par-let"),
            sexp(sexp(al_sym("x"), "str")),
            sexp(al_sym("+"), al_sym("x"), int64_t{0})
          )
        )
      ),
      laws
    ),
    xao_st_check_prog(
      "par-let-shadow-plus",
      "(def f () (par-let ((+ (lambda (a b) 99))) (+ 1 2)))",
      sexp(
        sexp(
          al_sym("def"),
          al_sym("f"),
          nullptr,
          sexp(
            al_sym("par-let"),
            sexp(sexp(al_sym("+"), sexp(al_sym("lambda"), sexp(al_sym("a"), al_sym("b")), int64_t{99}))),
            sexp(al_sym("+"), int64_t{1}, int64_t{2})
          )
        )
      ),
      laws
    ),
    xao_st_check_prog(
      "future-opt-preserve",
      "(def f ((x i64)) -> i64 (let ((a (future (/ 1 0))) (b (future (fx+ x 0)))) (force b)))",
      sexp(
        sexp(
          al_sym("def"),
          al_sym("f"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(
            al_sym("let"),
            sexp(
              sexp(al_sym("a"), sexp(al_sym("future"), sexp(al_sym("/"), int64_t{1}, int64_t{0}))),
              sexp(al_sym("b"), sexp(al_sym("future"), al_sym("x")))
            ),
            sexp(al_sym("force"), al_sym("b"))
          )
        )
      ),
      laws
    ),
    xao_st_test_float_literals(laws),
    xao_st_test_reader_parity(laws),
    xao_st_test_encoding(laws),
    xao_st_check_prog(
      "thread-last-opt-preserve",
      "(def f ((x i64)) -> i64 (->> x (+ 1) (* 2)))",
      sexp(
        sexp(
          al_sym("def"),
          al_sym("f"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          al_sym("->"),
          al_sym("i64"),
          sexp(
            al_sym("->>"),
            al_sym("x"),
            sexp(al_sym("+"), int64_t{1}),
            sexp(al_sym("*"), int64_t{2})
          )
        )
      ),
      laws
    ),
    xao_st_check_prog(
      "thread-last-nested-opaque",
      "(def f ((x int)) (+ 1 (->> x (+ 2 0)))) (def g ((x int)) (+ 1 (->> 5 (- x 0))))",
      sexp(
        sexp(
          al_sym("def"),
          al_sym("f"),
          sexp(sexp(al_sym("x"), al_sym("int"))),
          sexp(
            al_sym("+"),
            int64_t{1},
            sexp(al_sym("->>"), al_sym("x"), sexp(al_sym("+"), int64_t{2}, int64_t{0}))
          )
        ),
        sexp(
          al_sym("def"),
          al_sym("g"),
          sexp(sexp(al_sym("x"), al_sym("int"))),
          sexp(
            al_sym("+"),
            int64_t{1},
            sexp(al_sym("->>"), int64_t{5}, sexp(al_sym("-"), al_sym("x"), int64_t{0}))
          )
        )
      ),
      laws
    ),
    xao_st_check_prog(
      "setq-in-quote-clause-kept",
      "(def s1 ((x i64) (k symbol)) (case k (quote (setq x \"boom\") (+ x 0)) (else 0))) (def s2 ((x i64)) (let ((quote (setq x \"boom\"))) (+ x 0))) (def s3 ((x i64)) (cond (quote (setq x \"boom\") (+ x 0)) (t 0))) (def s4 ((x i64) (k symbol)) (match k (quote (setq x \"boom\") (+ x 0))))",
      sexp(
        sexp(
          al_sym("def"),
          al_sym("s1"),
          sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("k"), al_sym("symbol"))),
          sexp(
            al_sym("case"),
            al_sym("k"),
            sexp(
              al_sym("quote"),
              sexp(al_sym("setq"), al_sym("x"), "boom"),
              sexp(al_sym("+"), al_sym("x"), int64_t{0})
            ),
            sexp(al_sym("else"), int64_t{0})
          )
        ),
        sexp(
          al_sym("def"),
          al_sym("s2"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          sexp(
            al_sym("let"),
            sexp(sexp(al_sym("quote"), sexp(al_sym("setq"), al_sym("x"), "boom"))),
            sexp(al_sym("+"), al_sym("x"), int64_t{0})
          )
        ),
        sexp(
          al_sym("def"),
          al_sym("s3"),
          sexp(sexp(al_sym("x"), al_sym("i64"))),
          sexp(
            al_sym("cond"),
            sexp(
              al_sym("quote"),
              sexp(al_sym("setq"), al_sym("x"), "boom"),
              sexp(al_sym("+"), al_sym("x"), int64_t{0})
            ),
            sexp(true, int64_t{0})
          )
        ),
        sexp(
          al_sym("def"),
          al_sym("s4"),
          sexp(sexp(al_sym("x"), al_sym("i64")), sexp(al_sym("k"), al_sym("symbol"))),
          sexp(
            al_sym("match"),
            al_sym("k"),
            sexp(
              al_sym("quote"),
              sexp(al_sym("setq"), al_sym("x"), "boom"),
              sexp(al_sym("+"), al_sym("x"), int64_t{0})
            )
          )
        )
      ),
      laws
    ),
    xao_st_test_macro_guard_and_laws(laws),
    xao_st_test_r5_r4_soundness(laws, tmp_dir),
    xao_st_test_w2c(laws, tmp_dir),
    xao_st_test_n07_import_soundness(laws, tmp_dir),
    xao_st_test_r16_import_cache(tmp_dir),
    xao_st_test_t7(laws, tmp_dir),
    xao_st_test_syntax_slots(laws, tmp_dir),
    xao_st_test_macro_guard_2(laws, tmp_dir),
    xao_st_test_redteam_fixes(laws, tmp_dir),
    xao_st_test_r2_fixes(laws, tmp_dir),
    xao_st_test_r3_root(laws, tmp_dir, certs),
    xao_st_test_opt_e2e(laws, tmp_dir),
    xao_st_test_opt_e2e_lean(laws, tmp_dir, certs),
    xao_st_test_w8_fixes(laws, tmp_dir),
    xao_st_test_t9a(laws, tmp_dir),
    xao_st_test_t9b(laws, tmp_dir, certs),
    xao_st_test_t9c(laws, tmp_dir),
    xao_st_test_t11(laws, tmp_dir),
    xao_st_test_r29_soundness(laws, tmp_dir),
    [&]() -> AlVal {
      const auto bad_ver = xao_verify_one_step_ctx(
        sexp(al_sym("->>"), int64_t{5}, sexp(al_sym("-"), al_sym("x"), int64_t{0})),
        sexp(al_sym("->>"), int64_t{5}, al_sym("x")),
        "sub_zero_r",
        int64_t{0},
        xao_build_law_map(laws),
        AlMap{},
        AlMap{},
        al_put(AlMap{}, al_sym("x"), true)
      );
      (void)(al_print(al_cat("  [", (al_is_null(bad_ver) ? "PASS" : "FAIL"), "] thread-last-verify-reject")));
      return al_is_null(bad_ver);
    }(),
    al_and(
      xao_st_check_prog(
        "equal-nontotal-depth-trap-preserved",
        "(def f (a b) (if (equal a b) 1 1))\n",
        sexp(
          sexp(
            al_sym("def"),
            al_sym("f"),
            sexp(al_sym("a"), al_sym("b")),
            sexp(
              al_sym("if"),
              sexp(al_sym("equal"), al_sym("a"), al_sym("b")),
              int64_t{1},
              int64_t{1}
            )
          )
        ),
        laws
      ),
      [&]() -> AlVal {
        return xao_st_check_prog(
          "eq-still-total-if-same",
          "(def f (a b) (if (eq a b) 1 1))\n",
          sexp(sexp(al_sym("def"), al_sym("f"), sexp(al_sym("a"), al_sym("b")), int64_t{1})),
          laws
        );
      }
    ),
    xao_st_test_t12(laws, tmp_dir),
    xao_st_test_t15(laws),
    xao_st_test_t18(laws),
    xao_st_test_t18b(laws),
    xao_st_test_t21(laws),
    xao_st_test_t21a(laws),
    xao_st_deep_and_wide_ast(laws),
    xao_st_nested_mod_and_deep_add(laws, tmp_dir),
    [&]() -> AlVal {
      const auto sym_tgt = al_cat(tmp_dir, "/opt_sym_tgt.txt");
      const auto sym_out = al_cat(tmp_dir, "/opt_sym.out");
      const auto el_a = al_cat(tmp_dir, "/opt_eloop_a.aln");
      const auto el_b = al_cat(tmp_dir, "/opt_eloop_b.aln");
      const auto ff = al_cat(tmp_dir, "/opt_fifo.aln");
      [[maybe_unused]] const auto _w = al_write_file(sym_tgt, "KEEP");
      [[maybe_unused]] const auto _l = al_sys_exec(al_list("/bin/ln", "-s", sym_tgt, sym_out), "");
      [[maybe_unused]] const auto _la = al_sys_exec(al_list("/bin/ln", "-s", el_b, el_a), "");
      [[maybe_unused]] const auto _lb = al_sys_exec(al_list("/bin/ln", "-s", el_a, el_b), "");
      const auto mkf = al_sys_exec(al_list("/usr/bin/mkfifo", ff), "");
      const auto e_sym = xao_validate_out_path("--out", sym_out);
      const auto e_dir = xao_validate_out_path("--out", tmp_dir);
      const auto e_ok = xao_validate_out_path("--out", al_cat(tmp_dir, "/opt_ok.aln"));
      const auto p_dd_bad = xao_parse_args_loop(al_list("--file", sym_tgt, "--", "--bogus"), xao_default_opts());
      const auto p_dd_ok = xao_parse_args_loop(al_list("--file", sym_tgt, "--"), xao_default_opts());
      const auto out_ok = ((!al_is_null(e_sym)) &&
        (!al_is_null(e_dir)) &&
        al_is_null(e_ok) &&
        (!al_truthy(xao_mod_file_p(el_a))) &&
        (!al_truthy(xao_mod_file_p("/dev/null"))) &&
        ((!(al_head(mkf) == int64_t{0})) || (!al_truthy(xao_mod_file_p(ff)))) &&
        al_is_null(al_head(p_dd_bad)) &&
        (!al_is_null(al_head(p_dd_ok))) &&
        al_equal(al_read_file(sym_tgt), "KEEP"));
      (void)(al_print(al_cat("  [", (al_truthy(out_ok) ? "PASS" : "FAIL"), "] cli-out-symlink-eloop-fifo-and-dashdash-guard")));
      return out_ok;
    }(),
    xao_st_finish_lean_chain(chain, certs)
  );
  const auto ms = xao_format_ms((al_sys_time_ns() - t0));
  (void)(al_print(al_cat("SELF-TEST ", (al_truthy(all_ok) ? "ALL PASSED" : "FAILED"), " in ", ms, " ms")));
  if (al_truthy(all_ok)) {
    return int64_t{0};
  } else {
    return int64_t{1};
  }
}

/// --self-test-in is a hidden entry for the --self-test parent but is reachable by users, and the suite writes fixed file
/// names into <dir>. Refuse unless <dir> is a real directory (not a symlink, no trailing-slash trick), owned by the
/// invoking user, mode 0700 and empty; fail closed if the checking tools are unavailable. Contents are removed afterwards.
// effects: !exec
[[nodiscard]] bool xao_self_test_dir_ok_p(std::string dir) {
  return (al_is_str(dir) &&
    (al_len(dir) > int64_t{0}) &&
    (al_head(al_sys_exec(al_list(
      "/bin/sh",
      "-c",
      "d=$1; case $d in */) exit 1;; esac; [ ! -L \"$d\" ] && [ -d \"$d\" ] && [ \"$(/usr/bin/stat -c '%u %a' -- \"$d\")\" = \"$(/usr/bin/id -u) 700\" ] && [ -z \"$(/bin/ls -A -- \"$d\")\" ]",
      "_",
      dir
    ), "")) == int64_t{0}));
}

/// Build an n-deep nested expression wrapping leaf with open/close fragments (O(N), O(1) stack).
// local
[[nodiscard]] std::string xao_st_nest_src(std::string open, std::string leaf, std::string close, int64_t n, std::vector<std::string> acc) {
  if (n <= int64_t{0}) {
    return al_cat(al_string_join(acc, ""), leaf, al_string_join(xao_st_rep_list(close, al_len(acc), {}), ""));
  } else {
    return xao_st_nest_src(open, leaf, close, al_fx_sub(n, int64_t{1}), al_cons(open, acc));
  }
}

/// Build a list of n copies of s (O(1) stack).
// local
[[nodiscard]] std::vector<std::string> xao_st_rep_list(std::string s, int64_t n, std::vector<std::string> acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xao_st_rep_list(s, al_fx_sub(n, int64_t{1}), al_cons(s, acc));
  }
}

/// Verify hostile deep (20k add/match/let) and wide (100k args) ASTs optimize without stack overflow.
// local
// effects: !io
[[nodiscard]] bool xao_st_deep_and_wide_ast(auto laws) {
  const auto s_add = al_cat("(def f ((x i64)) -> i64 ", xao_st_nest_src("(+ x ", "0", ")", int64_t{20000}, {}), ")\n");
  const auto s_wide = al_cat("(def f () -> i64 (+ ", al_string_join(xao_st_rep_list("1", int64_t{100000}, {}), " "), "))\n");
  const auto s_match = al_cat("(def f ((x i64)) -> i64 ", xao_st_nest_src("(match x (_ ", "x", "))", int64_t{20000}, {}), ")\n");
  const auto s_let = al_cat("(def f ((x i64)) -> i64 ", xao_st_nest_src("(let ((y x)) ", "y", ")", int64_t{20000}, {}), ")\n");
  const auto s_wlist = al_cat("(def f ((x i64)) (list ", al_string_join(xao_st_rep_list("(fx+ x 0)", int64_t{600}, {}), " "), "))\n");
  const auto ok1 = [&]() -> AlVal {
    const auto r = xao_parse_program_raw(s_add);
    return al_and(
      al_head(r),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto [of, _sv, _cr] = xao_optimize_program_cert_with_shadow_ex_tl(
            al_tail(r),
            laws,
            int64_t{4},
            int64_t{250},
            nullptr,
            AlMap{},
            AlMap{},
            AlMap{},
            true
          );
          return al_is_pair(of);
        }();
      }
    );
  }();
  const auto ok2 = [&]() -> AlVal {
    const auto r = xao_parse_program_raw(s_wide);
    return al_and(
      al_head(r),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto [of, _sv, _cr] = xao_optimize_program_cert_with_shadow_ex_tl(
            al_tail(r),
            laws,
            int64_t{4},
            int64_t{250},
            nullptr,
            AlMap{},
            AlMap{},
            AlMap{},
            true
          );
          return al_is_pair(of);
        }();
      }
    );
  }();
  const auto ok3 = [&]() -> AlVal {
    const auto r = xao_parse_program_raw(s_match);
    return al_and(
      al_head(r),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto [of, _sv, _cr] = xao_optimize_program_cert_with_shadow_ex_tl(
            al_tail(r),
            laws,
            int64_t{4},
            int64_t{250},
            nullptr,
            AlMap{},
            AlMap{},
            AlMap{},
            true
          );
          return al_is_pair(of);
        }();
      }
    );
  }();
  const auto ok4 = [&]() -> AlVal {
    const auto r = xao_parse_program_raw(s_let);
    return al_and(
      al_head(r),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto [of, _sv, _cr] = xao_optimize_program_cert_with_shadow_ex_tl(
            al_tail(r),
            laws,
            int64_t{4},
            int64_t{250},
            nullptr,
            AlMap{},
            AlMap{},
            AlMap{},
            true
          );
          return al_is_pair(of);
        }();
      }
    );
  }();
  const auto ok5 = [&]() -> AlVal {
    const auto r = xao_parse_program_raw(s_wlist);
    return al_and(
      al_head(r),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto [of, sv, _cr] = xao_optimize_program_cert_with_shadow_ex_tl(
            al_tail(r),
            laws,
            int64_t{4},
            int64_t{250},
            nullptr,
            AlMap{},
            AlMap{},
            AlMap{},
            true
          );
          return (al_is_pair(of) &&
            (al_at_c<1>(sv) == int64_t{1}) &&
            (al_at_c<2>(sv) == int64_t{1}) &&
            (!(al_truthy(xao_str_contains_p(al_format_sexp(al_head(of)), "fx+")))));
        }();
      }
    );
  }();
  const auto ok6 = [&]() -> AlVal {
    const auto lm = xao_build_law_map(laws);
    return al_is_null(xao_vstep_match(
      al_sym("match"),
      sexp(al_sym("match"), al_sym("x"), sexp(int64_t{0}, al_sym("a"))),
      sexp(
        al_sym("match"),
        al_sym("x"),
        sexp(int64_t{0}, sexp(al_sym("fx+"), al_sym("a"), int64_t{0}))
      ),
      al_sym("fxadd-zero-r"),
      al_sym("fwd"),
      lm,
      nullptr,
      AlMap{},
      AlMap{},
      nullptr
    ));
  }();
  const auto ok = al_and(
    ok1,
    [&]() -> AlVal {
      return al_and(
        ok2,
        [&]() -> AlVal {
          return al_and(
            ok3,
            [&]() -> AlVal {
              return al_and(ok4, [&]() -> AlVal { return al_and(ok5, [&]() -> AlVal { return ok6; }); });
            }
          );
        }
      );
    }
  );
  (void)(al_print(al_cat("  [", (al_truthy(ok) ? "PASS" : "FAIL"), "] hostile-deep-20k-and-wide-100k-no-stack-overflow")));
  return al_truthy(ok);
}

/// Validate the scratch directory passed to --self-test-in, run the suite, and delete all scratch contents.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] int64_t xao_run_self_test_in_guarded(std::string dir) {
  if (xao_self_test_dir_ok_p(dir)) {
    const auto rc = xao_run_self_test_in(dir);
    const auto cl = al_sys_exec(al_list("/usr/bin/find", dir, "-mindepth", "1", "-delete"), "");
    return rc;
  } else {
    return xao_err("--self-test-in requires a fresh empty directory owned by you with mode 0700 (and not a symlink); use --self-test");
  }
}

/// Spawn an isolated child --self-test-in process with a private mktemp -d directory and always clean up.
// effects: (!io !fs !exec)
[[nodiscard]] int64_t xao_run_self_test() {
  const auto ex = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "umask 077 && exec /usr/bin/mktemp -d \"$1\"",
    "_",
    "/tmp/alien-opt-test.XXXXXXXX"
  ), "");
  const auto out = al_nth(int64_t{1}, ex);
  if ((!(al_head(ex) == int64_t{0})) || (al_len(out) == int64_t{0})) {
    return xao_err("could not create private optimizer self-test directory");
  } else {
    const auto tmp_dir = al_if((al_at(out, int64_t{-1}) == int64_t{10}), [&]() { return al_sub(out, int64_t{0}, al_fx_sub(al_len(out), int64_t{1})); }, [&]() { return out; });
    const auto child = al_sys_exec(al_list("/proc/self/exe", "--self-test-in", tmp_dir), "");
    const auto cleanup = al_sys_exec(al_list("/usr/bin/rm", "-rf", "--", tmp_dir), "");
    if (al_is_str(al_nth(int64_t{1}, child))) {
      (void)(xao_write_stdout(al_nth(int64_t{1}, child)));
    }
    if (al_is_str(al_nth(int64_t{2}, child)) && (al_len(al_nth(int64_t{2}, child)) > int64_t{0})) {
      (void)(xao_write_stderr(al_nth(int64_t{2}, child)));
    }
    if (!(al_head(cleanup) == int64_t{0})) {
      return xao_err("could not remove private optimizer self-test directory");
    } else if (al_head(child) == int64_t{0}) {
      return int64_t{0};
    } else {
      return xao_err(al_cat("optimizer self-test failed (child exit ", al_str(al_head(child)), ")"));
    }
  }
}

