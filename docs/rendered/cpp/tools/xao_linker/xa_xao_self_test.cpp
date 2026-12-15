// [Alien pure view (cpp) | 51 fns, 0 structs | 14 effectful]
// effects: sys-exec=6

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
template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) * AlVal(b); }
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
inline AlVal al_values() { return {}; }
template <typename First, typename... Rest> inline std::decay_t<First> al_values(First&& first, Rest&&...) { return std::forward<First>(first); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_format_sexp(const AlVal&) { return {}; }
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline std::string al_sha256(const std::string&) { return std::string(32, '\0'); }
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_bytes_u32(int64_t) { return std::string(4, '\0'); }
inline std::string al_bytes_u64(int64_t) { return std::string(8, '\0'); }
inline AlVal al_parse_lisp(const std::string&) { return {}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline std::vector<std::string> al_sys_argv() { return {}; }

[[nodiscard]] std::optional<std::string> xal_st_ref_marks();
[[nodiscard]] bool xal_st_all_valid_meta_p(XalStrlist ms);
[[nodiscard]] AlVal xal_run_self_test_xif();
[[nodiscard]] AlVal xal_run_self_test_t7_types();
[[nodiscard]] AlVal xal_run_self_test_t7_multi_unit_eff();
[[nodiscard]] AlVal xal_run_self_test_w8_fixes();
[[nodiscard]] AlVal xal_run_self_test_t9a_types();
[[nodiscard]] AlVal xal_run_self_test_t9b_types();
[[nodiscard]] AlVal xal_run_self_test_t9c_types();
[[nodiscard]] AlVal xal_run_self_test_t11_types();
[[nodiscard]] std::optional<std::string> xal_st_sig_overrides();
[[nodiscard]] AlVal xal_run_self_test_xif_closure();
[[nodiscard]] AlVal xal_st_dollar_u_checks();
[[nodiscard]] AlVal xal_st_reencode(std::vector<AlVal> o);
[[nodiscard]] std::tuple<AlVal, AlVal> xal_st_cap_roundtrip(std::string raw);
[[nodiscard]] AlVal xal_st_cap_link_verdicts(auto q1, auto q2m, auto q2b, auto q2c, auto q2cn, auto q2c2, auto q2k, auto q2ck, auto qself, auto qpic, auto qd1, auto qd2b, auto qd2t, auto qdsb, auto qu1, auto qu2);
[[nodiscard]] std::optional<std::string> xal_run_self_test_t14_tgen();
[[nodiscard]] bool xal_st_any_valid_meta_p(XalStrlist ms);
[[nodiscard]] bool xal_st_has_p(auto s, std::string needle);

/// Self-test helper appending an x86-64 RIP-relative instruction prefix, 4-byte placeholder, and TEXT_REL32 record.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xal_emit_rip(XalStrlist code_rev, std::vector<XalIntstrpair> rels_rev, int64_t cur_len, std::string pfx_bytes, std::string sym) {
  const auto plen = al_len(pfx_bytes);
  const auto rel_off = al_fx_add(cur_len, plen);
  const auto nc = al_cons(al_bytes_u32(int64_t{0}), al_cons(pfx_bytes, code_rev));
  const auto nr = al_cons(al_cons(rel_off, sym), rels_rev);
  return std::make_tuple(nc, nr, al_fx_add(rel_off, int64_t{4}));
}

/// Self-test helper appending literal machine code bytes to the synthetic object code buffer.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_emit_raw(XalStrlist code_rev, int64_t cur_len, std::string b) {
  return std::make_tuple(al_cons(b, code_rev), al_fx_add(cur_len, al_len(b)));
}

/// Construct a synthetic x86-64 XaoObject verifying global bounds, exports table, and cross-object relocations (returns exit code 42).
[[nodiscard]] std::vector<AlVal> xal_self_test_build_obj2() {
  return xal_binds(
    ((c1(r1, l1))(xal_emit_rip(
      nullptr,
      {},
      int64_t{0},
      xal_bytes_of(sexp(int64_t{72}, int64_t{141}, int64_t{5})),
      "xg_const_val"
    )))(c2(l2)(xal_emit_raw(
      c1,
      l1,
      xal_bytes_of(
        sexp(
          int64_t{72},
          int64_t{199},
          int64_t{0},
          int64_t{10},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      )
    )), (c3(r3, l3))(xal_emit_rip(
      c2,
      r1,
      l2,
      xal_bytes_of(sexp(int64_t{72}, int64_t{141}, int64_t{5})),
      "xm_mut_accum"
    )), c4(l4)(xal_emit_raw(
      c3,
      l3,
      xal_bytes_of(
        sexp(
          int64_t{72},
          int64_t{199},
          int64_t{0},
          int64_t{2},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{195}
        )
      )
    ))),
    [&]() -> AlVal {
      const auto pad = xal_align_pad(l4, int64_t{16});
      const auto c5 = al_if((pad > int64_t{0}), [&]() { return al_cons(xal_nops(pad), c4); }, [&]() { return c4; });
      const auto fn_off = al_fx_add(l4, pad);
      return xal_binds(
        ((c6(r6, l6))(xal_emit_rip(
          c5,
          r3,
          fn_off,
          xal_bytes_of(sexp(int64_t{72}, int64_t{141}, int64_t{53})),
          "obj2_glob_bounds"
        )))(c7(l7)(xal_emit_raw(
          c6,
          l6,
          xal_bytes_of(
            sexp(
              int64_t{72},
              int64_t{139},
              int64_t{6},
              int64_t{72},
              int64_t{59},
              int64_t{70},
              int64_t{8},
              int64_t{116},
              int64_t{6},
              int64_t{184},
              int64_t{91},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{195}
            )
          )
        )), (c8(r8, l8))(xal_emit_rip(
          c7,
          r6,
          l7,
          xal_bytes_of(sexp(int64_t{72}, int64_t{141}, int64_t{21})),
          "xg_const_val"
        )), c9(l9)(xal_emit_raw(
          c8,
          l8,
          xal_bytes_of(
            sexp(
              int64_t{72},
              int64_t{59},
              int64_t{86},
              int64_t{8},
              int64_t{115},
              int64_t{6},
              int64_t{184},
              int64_t{92},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{195},
              int64_t{72},
              int64_t{59},
              int64_t{86},
              int64_t{16},
              int64_t{114},
              int64_t{6},
              int64_t{184},
              int64_t{92},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{195}
            )
          )
        )), c10(l10)(xal_emit_raw(
          c9,
          l9,
          xal_bytes_of(
            sexp(
              int64_t{72},
              int64_t{139},
              int64_t{70},
              int64_t{16},
              int64_t{72},
              int64_t{59},
              int64_t{70},
              int64_t{24},
              int64_t{116},
              int64_t{6},
              int64_t{184},
              int64_t{93},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{195}
            )
          )
        )), (c11(r11, l11))(xal_emit_rip(
          c10,
          r8,
          l10,
          xal_bytes_of(sexp(int64_t{72}, int64_t{141}, int64_t{13})),
          "xm_mut_accum"
        )), c12(l12)(xal_emit_raw(
          c11,
          l11,
          xal_bytes_of(
            sexp(
              int64_t{72},
              int64_t{59},
              int64_t{78},
              int64_t{24},
              int64_t{115},
              int64_t{6},
              int64_t{184},
              int64_t{94},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{195},
              int64_t{72},
              int64_t{59},
              int64_t{78},
              int64_t{32},
              int64_t{114},
              int64_t{6},
              int64_t{184},
              int64_t{94},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{195}
            )
          )
        )), c13(l13)(xal_emit_raw(
          c12,
          l12,
          xal_bytes_of(
            sexp(
              int64_t{72},
              int64_t{139},
              int64_t{70},
              int64_t{32},
              int64_t{72},
              int64_t{59},
              int64_t{70},
              int64_t{40},
              int64_t{116},
              int64_t{6},
              int64_t{184},
              int64_t{95},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{195}
            )
          )
        )), (c14(r14, l14))(xal_emit_rip(
          c13,
          r11,
          l13,
          xal_bytes_of(sexp(int64_t{76}, int64_t{139}, int64_t{5})),
          "obj2_exports_ref"
        )), c15(l15)(xal_emit_raw(c14, l14, xal_bytes_of(sexp(int64_t{77}, int64_t{139}, int64_t{0})))), (c16(r16, l16))(xal_emit_rip(
          c15,
          r14,
          l15,
          xal_bytes_of(sexp(int64_t{76}, int64_t{141}, int64_t{13})),
          "obj2_name_cstr"
        )), c17(l17)(xal_emit_raw(
          c16,
          l16,
          xal_bytes_of(
            sexp(
              int64_t{77},
              int64_t{57},
              int64_t{200},
              int64_t{116},
              int64_t{6},
              int64_t{184},
              int64_t{99},
              int64_t{0},
              int64_t{0},
              int64_t{0},
              int64_t{195},
              int64_t{72},
              int64_t{139},
              int64_t{2},
              int64_t{72},
              int64_t{3},
              int64_t{1}
            )
          )
        )), (c18(r18, l18))(xal_emit_rip(
          c17,
          r16,
          l17,
          xal_bytes_of(sexp(int64_t{76}, int64_t{139}, int64_t{5})),
          "rt_ptr_to_obj2"
        )), c19(_l19)(xal_emit_raw(
          c18,
          l18,
          xal_bytes_of(sexp(int64_t{73}, int64_t{3}, int64_t{0}, int64_t{195}))
        ))),
        [&]() -> AlVal {
          const auto cdata = al_bytes_concat(al_list(
            al_bytes_u64(int64_t{30}),
            al_bytes_u64(int64_t{0}),
            "mock-fn",
            al_bytes_byte(int64_t{0}),
            al_bytes_u64(int64_t{0}),
            xal_zeros(int64_t{48})
          ));
          return xal_build_obj(
            "o_mock2_",
            "init_obj2",
            nullptr,
            al_bytes_concat(al_reverse(c19)),
            al_list(al_cons("init_obj2", int64_t{0}), al_cons("obj2_get_exit_code", fn_off)),
            al_reverse(r18),
            al_bytes_u64(int64_t{0}),
            al_list(al_cons("xg_const_val", int64_t{0})),
            al_bytes_u64(int64_t{0}),
            al_list(al_cons("xm_mut_accum", int64_t{0})),
            cdata,
            al_list(
              al_cons("obj2_cval", int64_t{0}),
              al_cons("obj2_clo_ptr", int64_t{8}),
              al_cons("obj2_name_cstr", int64_t{16}),
              al_cons("obj2_exports_ref", int64_t{24}),
              al_cons("obj2_glob_bounds", int64_t{32})
            ),
            al_list(
              al_cons(int64_t{8}, "obj2_get_exit_code"),
              al_cons(int64_t{24}, "xa_exports_table"),
              al_cons(int64_t{32}, "xa_user_globals_start"),
              al_cons(int64_t{40}, "xa_const_globals_start"),
              al_cons(int64_t{48}, "xa_const_globals_end"),
              al_cons(int64_t{56}, "xa_mut_globals_start"),
              al_cons(int64_t{64}, "xa_mut_globals_end"),
              al_cons(int64_t{72}, "xa_user_globals_end")
            ),
            al_list(std::vector<AlVal>{"mock-fn", "obj2_clo_ptr", "obj2_name_cstr", int64_t{0}})
          );
        }()
      );
    }()
  );
}

/// Check lexical scanning, extern serialization and splice reference tracking.
// local
[[nodiscard]] std::optional<std::string> xal_st_sigs_reader() {
  const auto sample = al_bytes_concat(al_list(
    "; comment (def fake (x) x)\n",
    "(def g-str () \"(def in-str (a) a)\")\n",
    "'(def quoted-fn (q) q)\n",
    "'\"str-clears-quote\" (def after-str (s) s)\n",
    "(defun add-two ; inline comment\n",
    "  (a b) (+ a b *ext-g* (ext-fn a)))\n",
    "(def- helper () nil)\n",
    "(def zero-nil nil 7)\n"
  ));
  const auto sig = xal_scan_sigs(sample);
  const auto df = al_at_c<0>(sig);
  const auto ldf = al_at_c<1>(sig);
  const auto refs = al_at_c<3>(sig);
  const XalStranypair ext_e0 = al_cons("ext-fn", int64_t{1});
  const XalStranypair ext_e1 = al_cons("mut", al_cons(int64_t{1}, int64_t{1}));
  const XalStranypair ext_e2 = al_cons("log1", al_cons(int64_t{1}, al_cons(int64_t{0}, int64_t{1})));
  const XalStranypair ext_e3 = al_cons("um", al_cons(int64_t{2}, al_cons(int64_t{1}, int64_t{257})));
  const auto ext_str = xal_format_externs(al_list(ext_e0, ext_e1, ext_e2, ext_e3));
  if (!((al_len(df) == int64_t{4}) &&
    (al_get(df, "g-str") == int64_t{0}) &&
    (al_get(df, "after-str") == int64_t{1}) &&
    (al_get(df, "add-two") == int64_t{2}) &&
    (al_get(df, "zero-nil") == int64_t{0}))) {
    return "Self-test failed: bad defuns map";
  } else if (!((al_len(ldf) == int64_t{1}) && (al_get(ldf, "helper") == int64_t{0}))) {
    return "Self-test failed: bad local-defuns map";
  } else if (!(al_has(refs, "*ext-g*") && al_has(refs, "ext-fn"))) {
    return "Self-test failed: missing referenced_syms";
  } else if (al_has(refs, "fake") || al_has(refs, "in-str")) {
    return "Self-test failed: comment or string leaked into referenced_syms";
  } else if (al_has(df, "quoted-fn")) {
    return "Self-test failed: quoted-fn wrongly recorded as defun";
  } else if (!(al_equal(ext_str, "((\"ext-fn\" . 1) (\"mut\" 1 . 1) (\"log1\" 1 0 . 1) (\"um\" 2 1 . 257))\n"))) {
    return al_cat("Self-test failed: bad format-externs: ", ext_str);
  } else if (al_truthy([&]() -> AlVal {
    const auto evil_nm = "z . 0)) ((xif-sig \"id-vec\" 1 (def id-vec (v) -> !vec nil))) ;";
    const auto evil_ext = xal_format_externs(al_list(al_cons(evil_nm, int64_t{0})));
    const auto parsed_e = al_parse_lisp(evil_ext);
    return (!(al_is_pair(parsed_e) &&
      al_is_null(al_tail(parsed_e)) &&
      al_is_pair(al_head(parsed_e)) &&
      al_is_null(al_tail(al_head(parsed_e))) &&
      al_equal(al_head(al_head(al_head(parsed_e))), evil_nm) &&
      (al_tail(al_head(al_head(parsed_e))) == int64_t{0})));
  }())) {
    return "Self-test failed: xal-format-externs did not neutralize symbol injection";
  } else if (!(al_has(al_at_c<3>(xal_scan_sigs("(def f (xs) `(1 ,@xs))\n")), "xa-std-proper-list-p"))) {
    return "Self-test failed: ,@ splice scanner missed xa-std-proper-list-p ref";
  } else if (!(al_truthy(xal_is_int_slice("99999999999999999999", int64_t{0}, int64_t{20})))) {
    return "Self-test failed: BigInt token should scan as integer";
  } else {
    return std::nullopt;
  }
}

/// Check module export visibility, imports and CLI numeric bounds.
// local
[[nodiscard]] std::optional<std::string> xal_st_sigs_module() {
  const auto mod_sample = al_bytes_concat(al_list(
    "(import base)\n",
    "(module util.math (export add typed)\n",
    "  (import helper :as h)\n",
    "  (def- priv (x) x)\n",
    "  (def unexp () 1)\n",
    "  (def add (a b) (+ a b))\n",
    "  (def typed ((x i64) (y (vec i64))) -> i64 (+ x 1)))\n"
  ));
  const auto msig = xal_scan_sigs(mod_sample);
  const auto mdf = al_at_c<0>(msig);
  const auto mldf = al_at_c<1>(msig);
  const auto mimps = al_at_c<4>(msig);
  if (!((al_len(mdf) == int64_t{2}) &&
    (al_get(mdf, "util.math/add") == int64_t{2}) &&
    (al_get(mdf, "util.math/typed") == int64_t{2}))) {
    return "Self-test failed: bad module exported defuns map";
  } else if (!((al_len(mldf) == int64_t{2}) &&
    (al_get(mldf, "util.math/priv") == int64_t{1}) &&
    (al_get(mldf, "util.math/unexp") == int64_t{0}))) {
    return "Self-test failed: bad module local-defuns map";
  } else if (!(al_has(mimps, "base") && al_has(mimps, "helper"))) {
    return "Self-test failed: missing module imports";
  } else if (al_truthy([&]() -> AlVal {
    const auto [_ov, ok_ov] = xal_parse_int_slice("99999999999999999999", int64_t{0}, int64_t{20});
    return ok_ov;
  }())) {
    return "Self-test failed: integer overflow was not rejected";
  } else if (al_is_null(xal_err_of(xal_parse_cli(sexp("--workers", "65"), xal_default_cli_opts())))) {
    return "Self-test failed: --workers 65 was not rejected";
  } else if (al_is_null(xal_err_of(xal_parse_cli(sexp("--bss-size", "268435457"), xal_default_cli_opts())))) {
    return "Self-test failed: --bss-size > 256MiB was not rejected";
  } else {
    return std::nullopt;
  }
}

/// Check that private sibling-module definitions do not hide cross-module externs.
// local
[[nodiscard]] std::optional<std::string> xal_st_sigs_privacy() {
  const auto sum_mm = xal_scan_summary(
    "(module m (def helper () 99))\n(module n (export g) (def g () (helper)))\n",
    int64_t{72},
    int64_t{1},
    "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"
  );
  const auto sum_mm_loc = xal_scan_summary(
    "(module m (def helper () 99) (def f () (helper)))\n",
    int64_t{50},
    int64_t{1},
    "bbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbbb"
  );
  const auto hlp_tok = al_cat(al_bytes_u32(int64_t{6}), "helper");
  if ((al_string_find(al_at_c<5>(sum_mm), hlp_tok, int64_t{0}) < int64_t{0}) ||
    (al_string_find(al_at_c<5>(sum_mm_loc), hlp_tok, int64_t{0}) >= int64_t{0}) ||
    (al_string_find(al_at_c<10>(sum_mm_loc), hlp_tok, int64_t{0}) < int64_t{0})) {
    return "Self-test failed: cross-module top-level extern hidden by sibling module def";
  } else {
    return std::nullopt;
  }
}

/// Check declaration-key invalidation and XSG8 round-trip of declaration keys and pruned refs.
// local
[[nodiscard]] std::optional<std::string> xal_st_sigs_cache() {
  const auto s_a1 = al_at_c<7>(xal_scan_sigs("(struct pt (x i64))\n"));
  const auto s_a2 = al_at_c<7>(xal_scan_sigs("(struct pt (x i64) (y i64))\n"));
  const auto s_b1 = al_at_c<7>(xal_scan_sigs("(data box (Box (v i64)))\n"));
  const auto s_b2 = al_at_c<7>(xal_scan_sigs("(data box (Box (v i64)) Empty)\n"));
  const auto s_c1 = al_at_c<7>(xal_scan_sigs("(defmacro m (x) x)\n"));
  const auto s_c2 = al_at_c<7>(xal_scan_sigs("(defmacro m (x) (+ x 1))\n"));
  const auto s_d1 = al_at_c<7>(xal_scan_sigs("(module foo (export a) (import b :only (x) :as c) (def a () 1))\n"));
  const auto s_d2 = al_at_c<7>(xal_scan_sigs("(module foo (export a) (import b :only (x y) :as c) (def a () 1))\n"));
  const auto s_d3 = al_at_c<7>(xal_scan_sigs("(module foo (export a) (import b :only (x) :as d) (def a () 1))\n"));
  const auto s_d4 = al_at_c<7>(xal_scan_sigs("(module foo (export a e) (import b :only (x) :as c) (def a () 1))\n"));
  const auto cmap0 = al_put(AlMap{}, "u.aln", xal_scan_summary(
    "(struct pt (x i64))\n(def f () 1)\n",
    int64_t{30},
    int64_t{7},
    "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
  ));
  const auto blob = xal_enc_sig_entries(al_list("u.aln"), cmap0, al_list(al_bytes_u32(int64_t{1}), "XSG8"));
  const auto cmap1 = xal_dec_sig_entries(blob, int64_t{8}, al_len(blob), int64_t{1}, AlMap{});
  const auto f_tok = al_cat(al_bytes_u32(int64_t{1}), "f");
  if (al_equal(s_a1, s_a2) ||
    al_equal(s_b1, s_b2) ||
    al_equal(s_c1, s_c2) ||
    al_equal(s_d1, s_d2) ||
    al_equal(s_d1, s_d3) ||
    al_equal(s_d1, s_d4) ||
    (!(al_equal(al_at_c<7>(al_get(cmap1, "u.aln")), s_a1))) ||
    (al_string_find(al_at_c<10>(al_get(cmap1, "u.aln")), f_tok, int64_t{0}) < int64_t{0})) {
    return "Self-test failed: XSG8 decl signature or pruned-refs round-trip mismatch";
  } else {
    return std::nullopt;
  }
}

/// Check extraction, visibility and serialization of unique parameter masks.
// local
[[nodiscard]] std::optional<std::string> xal_st_sigs_unique() {
  const auto sum_u = xal_scan_summary(
    "(def mut ((v !vec)) -> !vec v)\n",
    int64_t{31},
    int64_t{1},
    "1111111111111111111111111111111111111111111111111111111111111111"
  );
  const auto sum_s = xal_scan_summary(
    "(def mut ((v vec)) -> vec v)\n",
    int64_t{30},
    int64_t{1},
    "2222222222222222222222222222222222222222222222222222222222222222"
  );
  const auto umap_u = xal_unpack_u64_map(al_at_c<8>(sum_u));
  const auto umap_s = xal_unpack_u64_map(al_at_c<8>(sum_s));
  const auto ext_u = xal_format_externs(al_list(al_cons("mut", xal_ext_sig_val("mut", int64_t{1}, umap_u, AlMap{}))));
  const auto ext_s = xal_format_externs(al_list(al_cons("mut", xal_ext_sig_val("mut", int64_t{1}, umap_s, AlMap{}))));
  const auto sum_m = xal_scan_summary(
    "(def mfn ((a i64) (b !i64-vec) (c (vec i64)) (d !map (> (len d) 0))) -> i64 0)\n",
    int64_t{79},
    int64_t{1},
    "3333333333333333333333333333333333333333333333333333333333333333"
  );
  const auto umap_m = xal_unpack_u64_map(al_at_c<8>(sum_m));
  const auto sum_mod = xal_scan_summary(
    "(module um (export mu) (def mu ((v !vec)) -> !vec v) (def hu ((v !vec)) v))\n",
    int64_t{73},
    int64_t{1},
    "4444444444444444444444444444444444444444444444444444444444444444"
  );
  const auto umap_mod = xal_unpack_u64_map(al_at_c<8>(sum_mod));
  if ((!(al_equal(al_get(umap_u, "mut"), int64_t{1}))) ||
    al_has(umap_s, "mut") ||
    al_equal(al_at_c<7>(sum_u), al_at_c<7>(sum_s)) ||
    (!(al_equal(al_get(umap_m, "mfn"), int64_t{10}))) ||
    (!(al_equal(al_get(umap_mod, "um/mu"), int64_t{1}))) ||
    al_has(umap_mod, "um/hu")) {
    return "Self-test failed: !unique umask extraction or hash invalidation";
  } else if ((!(al_equal(ext_u, "((\"mut\" 1 . 1))\n"))) || (!(al_equal(ext_s, "((\"mut\" . 1))\n")))) {
    return al_cat("Self-test failed: !unique externs formatting: ", ext_u, " / ", ext_s);
  } else {
    return std::nullopt;
  }
}

/// Check effect masks, foreign declarations and XSG8 capability round-trip.
// local
[[nodiscard]] std::optional<std::string> xal_st_sigs_effects() {
  const auto sum_c0 = xal_scan_summary(
    "(def cfn (x) x)\n",
    int64_t{15},
    int64_t{1},
    "5555555555555555555555555555555555555555555555555555555555555555"
  );
  const auto sum_c1 = xal_scan_summary(
    "(def cfn (x) !io (print x))\n",
    int64_t{27},
    int64_t{1},
    "6666666666666666666666666666666666666666666666666666666666666666"
  );
  const auto sum_c2 = xal_scan_summary(
    "(def cret ((x i64)) -> (vec i64) (!fs-ro !dyn) x)\n",
    int64_t{50},
    int64_t{1},
    "7777777777777777777777777777777777777777777777777777777777777777"
  );
  const auto sum_c3 = xal_scan_summary(
    "(def cnil nil -> (i64 (> result 0)) (!io !try) 1)\n",
    int64_t{49},
    int64_t{1},
    "8888888888888888888888888888888888888888888888888888888888888888"
  );
  const auto sum_cm = xal_scan_summary(
    "(module cm (export cpub) (def cpub () !exec 1) (def chid () !net 2))\n",
    int64_t{73},
    int64_t{1},
    "9999999999999999999999999999999999999999999999999999999999999999"
  );
  const auto sum_ffi1 = xal_scan_summary(
    "(def f1 (p) !ffi (ffi-ptr-add p 8))\n",
    int64_t{36},
    int64_t{1},
    "c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1c1"
  );
  const auto sum_ffi2 = xal_scan_summary(
    "(def f2 (p) (!ffi !ffi) (ffi-read-i64 p 0))\n",
    int64_t{44},
    int64_t{1},
    "c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2c2"
  );
  const auto sum_ffi3 = xal_scan_summary(
    "(def f3 (p) (!io !ffi) (ffi-write-i64 p 0 1))\n",
    int64_t{46},
    int64_t{1},
    "c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3c3"
  );
  const auto sum_ext1 = xal_scan_summary(
    "(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> f64)\n",
    int64_t{52},
    int64_t{1},
    "c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4c4"
  );
  const auto sum_ext2 = xal_scan_summary(
    "(extern-c c-hypot \"hypot\" ((x f64) (y f64)) -> i64)\n",
    int64_t{52},
    int64_t{1},
    "c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5c5"
  );
  const auto cpm_c0 = xal_unpack_u64_map(al_at_c<9>(sum_c0));
  const auto cpm_c1 = xal_unpack_u64_map(al_at_c<9>(sum_c1));
  const auto cpm_c2 = xal_unpack_u64_map(al_at_c<9>(sum_c2));
  const auto cpm_c3 = xal_unpack_u64_map(al_at_c<9>(sum_c3));
  const auto cpm_cm = xal_unpack_u64_map(al_at_c<9>(sum_cm));
  const auto cpm_f1 = xal_unpack_u64_map(al_at_c<9>(sum_ffi1));
  const auto cpm_f2 = xal_unpack_u64_map(al_at_c<9>(sum_ffi2));
  const auto cpm_f3 = xal_unpack_u64_map(al_at_c<9>(sum_ffi3));
  const auto ccache0 = al_put(AlMap{}, "c.aln", sum_c1);
  const auto cblob = xal_enc_sig_entries(
    al_list("c.aln"),
    ccache0,
    al_list(al_bytes_u32(int64_t{1}), "XSG8")
  );
  const auto ccache1 = xal_dec_sig_entries(cblob, int64_t{8}, al_len(cblob), int64_t{1}, AlMap{});
  if (al_has(cpm_c0, "cfn") ||
    (!(al_equal(al_get(cpm_c1, "cfn"), int64_t{1}))) ||
    al_equal(al_at_c<7>(sum_c0), al_at_c<7>(sum_c1)) ||
    (!(al_equal(al_get(cpm_c2, "cret"), int64_t{258}))) ||
    (!(al_equal(al_get(cpm_c3, "cnil"), int64_t{129}))) ||
    (!(al_equal(al_get(cpm_cm, "cm/cpub"), int64_t{16}))) ||
    al_has(cpm_cm, "cm/chid") ||
    (!(al_equal(al_at_c<9>(al_get(ccache1, "c.aln")), al_at_c<9>(sum_c1)))) ||
    (!(al_equal(al_get(cpm_f1, "f1"), int64_t{512}))) ||
    (!(al_equal(al_get(cpm_f2, "f2"), int64_t{512}))) ||
    (!(al_equal(al_get(cpm_f3, "f3"), int64_t{513}))) ||
    al_equal(al_at_c<7>(sum_ext1), al_at_c<7>(sum_ext2)) ||
    (!al_truthy(xal_cchk_mask_valid_p(int64_t{512}))) ||
    (!al_truthy(xal_cchk_mask_valid_p(int64_t{1023}))) ||
    al_truthy(xal_cchk_mask_valid_p(int64_t{1024})) ||
    (!al_truthy(xal_cchk_mask_valid_p(int64_t{66048}))) ||
    (!al_truthy(xal_cchk_mask_valid_p(int64_t{66559}))) ||
    al_truthy(xal_cchk_mask_valid_p(int64_t{66560})) ||
    (!(al_truthy(xal_unit_may_have_iface_p("(extern-c c-h \"hypot\" ((x f64)) -> f64)\n")))) ||
    (!(al_truthy(xal_unit_may_have_iface_p("(export-c \"my_fn\" my-fn ((x i64)) -> i64)\n"))))) {
    return "Self-test failed: effect cap cmask scan, !ffi bit 9, hash invalidation, or XSG8 cap round-trip";
  } else {
    return std::nullopt;
  }
}

/// Run the signature checks in order and report the first failure.
[[nodiscard]] std::optional<std::string> xal_run_self_test_sigs() {
  return al_or(
    xal_st_sigs_reader(),
    [&]() -> AlVal {
      return al_or(
        xal_st_sigs_module(),
        [&]() -> AlVal {
          return al_or(
            xal_run_self_test_xif(),
            [&]() -> AlVal {
              return al_or(
                xal_run_self_test_xif_closure(),
                [&]() -> AlVal {
                  return al_or(
                    xal_st_sig_overrides(),
                    [&]() -> AlVal {
                      return al_or(
                        xal_st_sigs_privacy(),
                        [&]() -> AlVal {
                          return al_or(
                            xal_st_sigs_cache(),
                            [&]() -> AlVal {
                              return al_or(
                                xal_st_sigs_unique(),
                                [&]() -> AlVal {
                                  return al_or(
                                    xal_st_sigs_effects(),
                                    [&]() -> AlVal {
                                      return al_or(
                                        xal_run_self_test_t14_tgen(),
                                        [&]() -> AlVal {
                                          return al_or(
                                            xal_run_self_test_t15(),
                                            [&]() -> AlVal {
                                              return al_or(
                                                xal_st_ref_marks(),
                                                [&]() -> AlVal {
                                                  return al_or(xal_run_self_test_xu(), [&]() -> AlVal { return xal_run_self_test_t18(); });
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

/// Wave-T18D: slot 5 of `__xa_type_meta` carries a refined alias's predicate (`(refine (b pred ...) ...)`) or a refined
/// container alias's raw target (`(ctr T)`); the linker accepts exactly those shapes and the legacy `t` marker, and
/// rejects reserved `__xa_` names, bad binders, non-call predicates, improper lists and non-container targets.
// local
[[nodiscard]] std::optional<std::string> xal_st_ref_marks() {
  const auto ok = al_list(
    "(__xa_type_meta \"port\" 0 nil i64 (refine (p (and (>= p 1) (<= p 65535)))))",
    "(__xa_type_meta \"privport\" 0 nil port (refine (q (<= q 1023))))",
    "(__xa_type_meta \"ports\" 0 nil (vec i64) (ctr (vec Port)))",
    "(__xa_type_meta \"pm\" 0 nil (map str i64) (ctr (map str Port)))",
    "(__xa_type_meta \"legacy\" 0 nil i64 t)",
    "(__xa_type_meta \"optport\" 0 nil (? i64) (ctr (? Port)))",
    "(__xa_type_meta \"rr\" 0 nil (record (:p i64)) (ctr (record (:p Port) (:q :opt (i64 q (> q 0))))))",
    "(__xa_type_meta \"p4\" 0 nil (vec i64 4) (ctr (vec Port 4)))",
    "(__xa_type_meta \"pos\" 0 nil (vec i64) (ctr (vec (i64 p (> p 0)))))",
    "(__xa_type_meta \"posf\" 0 nil f64 (refine (x (> x 0.0))))"
  );
  const auto bad = al_list(
    "(__xa_type_meta \"p\" 0 nil i64 (refine (p (__xa_contract_fail \"x\"))))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (__xa_re (> __xa_re 0))))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (:k (> 1 0))))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (p 5)))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (p)))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (p (> p . 0))))",
    "(__xa_type_meta \"p\" 0 nil i64 (ctr (fn (i64) i64)))",
    "(__xa_type_meta \"p\" 0 nil i64 (ctr (vec Port) extra))",
    "(__xa_type_meta \"p\" 0 nil i64 (assume (p (> p 0))))",
    "(__xa_type_meta \"p\" 0 nil i64 nil)",
    "(__xa_type_meta \"p\" 0 nil (vec i64) (ctr (vec (i64 p 123))))",
    "(__xa_type_meta \"p\" 0 nil (vec i64) (ctr (vec (i64 _ (> 1 0)))))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (_ (> 1 0))))",
    "(__xa_type_meta \"p\" 0 nil i64 (refine (a/b (> a/b 0))))",
    "(__xa_type_meta \"p\" 0 nil (? i64) (ctr (? (__xa_x))))",
    "(__xa_type_meta \"p\" 0 nil i64 (ctr Port))"
  );
  if (!xal_st_all_valid_meta_p(ok)) {
    return "Self-test failed: XIF1 rejected a well-formed refinement mark in __xa_type_meta";
  } else if (xal_st_any_valid_meta_p(bad)) {
    return "Self-test failed: XIF1 accepted a malformed refinement mark in __xa_type_meta";
  } else {
    return std::nullopt;
  }
}

/// True when every metadata text of a list passes `xal-xif-valid-meta-p`.
// local
[[nodiscard]] bool xal_st_all_valid_meta_p(XalStrlist ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_truthy(xal_xif_valid_meta_p(al_head(ms)))) {
    return xal_st_all_valid_meta_p(al_tail(ms));
  } else {
    return false;
  }
}

/// Interface (XIF1) protocol: trigger/meta/sig lines parse, escaped weird names round-trip, bad input is rejected
[[nodiscard]] AlVal xal_run_self_test_xif() {
  const auto txt = al_bytes_concat(al_list(
    "XIF1\n",
    "T pt make-pt mod:m a\\sb\n",
    "M (__xa_struct_meta \"pt\" 1 (0) 0 (any) nil)\n",
    "S make-pt 1 (def make-pt ((x any)) -> pt nil)\n",
    "S a\\s\"b 1 (def |a \"b| ((x i64)) -> i64 nil)\n"
  ));
  const auto [rec, err] = xal_xif_parse(txt);
  if (al_truthy(err)) {
    return al_cat("Self-test failed: interface parse: ", err);
  } else if (!(al_equal(al_at_c<0>(rec), al_list("pt", "make-pt", "mod:m", "a b")) &&
    (xal_list_len(al_at_c<1>(rec)) == int64_t{1}) &&
    al_equal(al_head(al_at_c<1>(rec)), "(__xa_struct_meta \"pt\" 1 (0) 0 (any) nil)") &&
    (xal_list_len(al_at_c<2>(rec)) == int64_t{2}) &&
    al_equal(al_at_c<0>(al_head(al_at_c<2>(rec))), "make-pt") &&
    (al_at_c<1>(al_head(al_at_c<2>(rec))) == int64_t{1}) &&
    al_equal(al_at_c<2>(al_head(al_at_c<2>(rec))), "(def make-pt ((x any)) -> pt nil)") &&
    al_equal(al_at_c<0>(al_head(al_tail(al_at_c<2>(rec)))), "a \"b") &&
    al_equal(xal_xif_meta_name("(__xa_struct_meta \"p\\\"t\" 1)"), "p\"t"))) {
    return "Self-test failed: bad interface record";
  } else if (al_truthy([&]() -> AlVal {
    const auto smap = al_put(AlMap{}, "a \"b", std::vector<AlVal>{int64_t{0}, int64_t{1}, "(def |a \"b| ((x i64)) -> i64 nil)"});
    const auto sits = xal_xif_sig_items(al_list("a \"b"), smap, nullptr);
    const auto parsed_s = al_parse_lisp(al_head(sits));
    return (!(al_is_pair(parsed_s) &&
      al_is_null(al_tail(parsed_s)) &&
      al_equal(al_nth(int64_t{1}, al_head(parsed_s)), "a \"b")));
  }())) {
    return "Self-test failed: xal-xif-sig-items did not escape quote in name";
  } else if (!(al_truthy(xal_err_of(xal_xif_parse("XIF0\n"))) &&
    al_truthy(xal_err_of(xal_xif_parse("XIF1\nS broken\n"))) &&
    al_truthy(xal_err_of(xal_xif_parse("XIF1\nS f 1 (def g (x) nil)\n"))) &&
    al_truthy(xal_err_of(xal_xif_parse("XIF1\nS f 1 (def f (x) nil) (def h () nil)\n"))) &&
    al_truthy(xal_err_of(xal_xif_parse("XIF1\nM (def bogus () 1)\n"))) &&
    al_truthy(xal_err_of(xal_xif_parse("XIF1\nT bad\\q\n"))))) {
    return "Self-test failed: malformed interface accepted";
  } else {
    return xal_binds(
      (k1(m1)(xal_iface_header_key("(struct pt (x i64))\n(def f ((a i64)) -> i64 (+ a 1))\n", "fh1")))(k2(m2)(xal_iface_header_key(
        "; comment\n(struct pt (x i64))\n(def f ((a i64)) -> i64 (+ a 999))\n",
        "fh2"
      )), k3(m3)(xal_iface_header_key("(struct pt (x i64))\n(def f ((a i64)) -> f64 (+ a 1))\n", "fh3")), k4(m4)(xal_iface_header_key("(def plain (x) (+ x 1))\n", "fh4")), k5(m5)(xal_iface_header_key("(defmacro m (x) x)\n(def f ((a i64)) -> i64 a)\n", "fh5")), k6(m6)(xal_iface_header_key("(def |f x| ((a i64)) -> i64 a)\n", "fh6"))),
      [&]() -> AlVal {
        if (!(al_truthy(m1) && al_truthy(m2) && al_equal(k1, k2) && (!(al_equal(k1, "fh1"))))) {
          return "Self-test failed: xal-iface-header-key changed on body-only edit";
        } else if ((!al_truthy(m3)) || al_equal(k1, k3)) {
          return "Self-test failed: xal-iface-header-key missed return-type change";
        } else if (al_truthy(m4)) {
          return "Self-test failed: xal-iface-header-key false positive on untyped file";
        } else if (!(al_truthy(m5) && al_equal(k5, "fh5"))) {
          return "Self-test failed: xal-iface-header-key did not fail closed on defmacro";
        } else if (!(al_truthy(m6) && al_equal(k6, "fh6"))) {
          return "Self-test failed: xal-iface-header-key did not fail closed on |...|";
        } else {
          return xal_run_self_test_t7_types();
        }
      }()
    );
  }
}

/// Wave-T15 Feature B: signature stubs carrying record types must follow the record grammar (keyword keys, one type
/// or `:opt` plus one type per field, no duplicate keys, `&open [r]` last, nested records too), and the
/// `(__xa_xif_feat "t15")` marker validates and is never treated as a duplicate across units.
[[nodiscard]] AlVal xal_run_self_test_t15_records() {
  if (!(al_truthy(xal_xif_valid_stub_p(
    "f",
    "(def f ((c (record (:host str) (:t :opt i64) &open))) -> (record (:x result)) nil)"
  )))) {
    return "Self-test failed: xal-xif-valid-stub-p rejected a well-formed record stub";
  } else if (!(al_truthy(xal_xif_valid_stub_p(
    "g",
    "(def (g r) ((c (!record (:a (record (:b i64))) &open r))) -> i64 nil)"
  )))) {
    return "Self-test failed: xal-xif-valid-stub-p rejected a row-polymorphic nested record stub";
  } else if (!(al_truthy(xal_xif_valid_stub_p("f", "(def f ((record i64)) -> i64 nil)")) &&
    al_truthy(xal_xif_valid_stub_p("g", "(def g (record x) -> i64 nil)")))) {
    return "Self-test failed: xal-xif-valid-stub-p read a parameter named record as a record type";
  } else if (al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record (:a i64) &open t))) -> i64 nil)"))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted t as a row variable";
  } else if (al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record (:k)))) -> i64 nil)"))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted the malformed record field (:k)";
  } else if (al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record (:k i64) (:k str)))) -> i64 nil)"))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted a duplicate record key";
  } else if (al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record &open (:k i64)))) -> i64 nil)"))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted a misplaced &open";
  } else if (al_truthy(xal_xif_valid_stub_p("f", "(def f ((c (record (k i64)))) -> i64 nil)"))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted a non-keyword record key";
  } else if (al_truthy(xal_xif_valid_stub_p(
    "f",
    "(def f ((c (list (record (:a (record (:b :maybe i64))))))) -> i64 nil)"
  ))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted a malformed nested record";
  } else if (!(al_truthy(xal_xif_valid_meta_p("(__xa_xif_feat \"t15\")")))) {
    return "Self-test failed: xal-xif-valid-meta-p rejected the t15 feature marker";
  } else if (!(al_truthy(xal_xif_valid_meta_p("(__xa_xif_feat \"t18\")")))) {
    return "Self-test failed: xal-xif-valid-meta-p rejected the t18 feature marker";
  } else if (al_truthy(xal_xif_valid_meta_p("(__xa_xif_feat \"t99\")"))) {
    return "Self-test failed: xal-xif-valid-meta-p accepted an unknown feature marker";
  } else if (!(al_is_null(xal_xif_meta_dup_key("(__xa_xif_feat \"t15\")")))) {
    return "Self-test failed: the t15 feature marker got a duplicate-detection key";
  } else {
    return nullptr;
  }
}

/// Verify XIF1 stub validation, header-key invalidation, and XSG8 sig scanning for T7 effect-poly defs and new types.
[[nodiscard]] AlVal xal_run_self_test_t7_types() {
  const auto stub_opt = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e nil)";
  const auto stub_t7 = "(def (t7-fn !e) ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) (!io !e) nil)";
  const auto stub_bad_hdr = "(def (bad-fn 123) ((x i64)) -> i64 nil)";
  const auto src_eff1 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None None)))\n";
  const auto src_eff2 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None (None))))\n";
  const auto src_eff3 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) (!io !e) (match o ((Some x) (Some (f x))) (None None)))\n";
  const auto src_eff4 = "(def (option-map a b !e) ((o (Option a)) (f (fn (a) b (!io !e)))) -> (Option b) !e (match o ((Some x) (Some (f x))) (None None)))\n";
  const auto src_cap1 = "(def log-x ((x i64)) -> i64 !io x)\n";
  const auto src_cap2 = "(def log-x ((x i64)) -> i64 !net x)\n";
  const auto src_t7a = "(def f ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) (if (null x) nil (vec (force fut) \"ok\")))\n";
  const auto src_t7b = "(def f ((x (? i64)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) nil)\n";
  const auto src_t7c = "(def f ((x (? str)) (t (tuple i64 str)) (fut (future i64))) -> (? (tuple i64 str)) nil)\n";
  const auto src_type1 = "(type OptInt (? i64))\n";
  const auto src_type2 = "(type OptInt (? str))\n";
  const auto sig_eff = xal_scan_sigs(src_eff1);
  const auto sig_ioe = xal_scan_sigs(src_eff3);
  const auto sig_rev = xal_scan_sigs("(def (rev-cap !e) ((f (fn () i64 (!e !net)))) -> i64 (!e !net) (f))\n");
  const auto sig_mod = xal_scan_sigs("(module em (export om) (def (om a b !e) ((o (Option a)) (f (fn (a) b !e))) -> (Option b) (!io !e) o))\n");
  const auto dh_t1 = al_at_c<7>(xal_scan_sigs(src_type1));
  const auto dh_t2 = al_at_c<7>(xal_scan_sigs(src_type2));
  if (!(al_truthy(xal_xif_valid_stub_p("option-map", stub_opt)))) {
    return "Self-test failed: xal-xif-valid-stub-p rejected effect-poly option-map stub";
  } else if (!(al_truthy(xal_xif_valid_stub_p("t7-fn", stub_t7)))) {
    return "Self-test failed: xal-xif-valid-stub-p rejected T7 (?/tuple/future/!e) stub";
  } else if (al_truthy(xal_xif_valid_stub_p("bad-fn", stub_bad_hdr))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted non-symbol generic header";
  } else if (al_truthy(xal_xif_valid_stub_p("bad-dot", "(def (bad-dot a) (x) nil . tail)"))) {
    return "Self-test failed: xal-xif-valid-stub-p accepted improper stub list";
  } else if (!((al_get(al_at_c<0>(sig_eff), "option-map") == int64_t{2}) &&
    (!(al_has(al_at_c<9>(sig_eff), "option-map"))) &&
    (al_get(al_at_c<0>(sig_ioe), "option-map") == int64_t{2}) &&
    (al_get(al_at_c<9>(sig_ioe), "option-map") == int64_t{1}) &&
    (al_get(al_at_c<0>(sig_rev), "rev-cap") == int64_t{1}) &&
    (al_get(al_at_c<9>(sig_rev), "rev-cap") == int64_t{8}) &&
    (al_get(al_at_c<0>(sig_mod), "em/om") == int64_t{2}) &&
    (al_get(al_at_c<9>(sig_mod), "em/om") == int64_t{1}) &&
    (al_len(al_at_c<0>(xal_scan_sigs("(def (. a) (x) x)\n(def (g . b) (x) x)\n"))) == int64_t{0}))) {
    return "Self-test failed: XSG8 scanner missed generic/effect-poly def arity, cap mask, or malformed header rejection";
  } else if (al_equal(dh_t1, dh_t2)) {
    return "Self-test failed: XSG8 decl hash missed (type ...) alias change";
  } else if (!(al_truthy(xal_unit_may_have_iface_p(src_eff1)) &&
    al_truthy(xal_unit_may_have_iface_p(src_t7a)) &&
    al_truthy(xal_unit_may_have_iface_p(src_type1)) &&
    al_truthy(xal_unit_may_have_iface_p("(def f (x) !io (print x))\n")) &&
    al_truthy(xal_unit_may_have_iface_p("(def f (x) (!io !net) (print x))\n")) &&
    al_truthy(xal_unit_may_have_iface_p("(def f (x) (|!io|) (print x))\n")) &&
    al_truthy(xal_unit_may_have_iface_p("(def f (x) (\\!io) (print x))\n")) &&
    al_truthy(xal_unit_may_have_iface_p("(def f (x) (|!io| !net) (print x))\n")) &&
    (!(al_truthy(xal_unit_may_have_iface_p("(def plain (x) (+ x 1))\n")))))) {
    return "Self-test failed: xal-unit-may-have-iface-p regression on T7 forms";
  } else {
    return xal_binds(
      (ke1(me1)(xal_iface_header_key(src_eff1, "e1")))(ke2(me2)(xal_iface_header_key(src_eff2, "e2")), ke3(me3)(xal_iface_header_key(src_eff3, "e3")), ke4(me4)(xal_iface_header_key(src_eff4, "e4")), kc1(mc1)(xal_iface_header_key(src_cap1, "c1")), kc2(mc2)(xal_iface_header_key(src_cap2, "c2")), kt1(mt1)(xal_iface_header_key(src_t7a, "t1")), kt2(mt2)(xal_iface_header_key(src_t7b, "t2")), kt3(mt3)(xal_iface_header_key(src_t7c, "t3"))),
      [&]() -> AlVal {
        if (!(al_truthy(me1) && al_truthy(me2) && al_equal(ke1, ke2) && (!(al_equal(ke1, "e1"))))) {
          return "Self-test failed: xal-iface-header-key failed on effect-poly body-only edit";
        } else if ((!al_truthy(me3)) || al_equal(ke1, ke3)) {
          return "Self-test failed: xal-iface-header-key missed !e -> (!io !e) cap change";
        } else if ((!al_truthy(me4)) || al_equal(ke1, ke4)) {
          return "Self-test failed: xal-iface-header-key missed fn effect param change";
        } else if ((!al_truthy(mc1)) || (!al_truthy(mc2)) || al_equal(kc1, kc2)) {
          return "Self-test failed: xal-iface-header-key missed !io -> !net cap change";
        } else if (!(al_truthy(mt1) && al_truthy(mt2) && al_equal(kt1, kt2) && (!(al_equal(kt1, "t1"))))) {
          return "Self-test failed: xal-iface-header-key changed on (?/tuple/future) body-only edit";
        } else if ((!al_truthy(mt3)) || al_equal(kt1, kt3)) {
          return "Self-test failed: xal-iface-header-key missed (? i64) -> (? str) change";
        } else {
          return al_or(
            xal_run_self_test_t15_records(),
            [&]() -> AlVal {
              return xal_run_self_test_t7_multi_unit_eff();
            }
          );
        }
      }()
    );
  }
}

/// Verify multi-unit XIF1/XSG8 propagation and !e -> (!io !e) header-key invalidation for effect-polymorphic apply-e.
[[nodiscard]] AlVal xal_run_self_test_t7_multi_unit_eff() {
  const auto stub_ae = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e nil)";
  const auto stub_ae_io = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 (!io !e) nil)";
  const auto src_u0_e = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (f x))\n";
  const auto src_u0_e2 = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 !e (+ (f x) 1))\n";
  const auto src_u0_ioe = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) -> i64 (!io !e) (f x))\n";
  const auto src_u0_noret_e = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) !e (f x))\n";
  const auto src_u0_noret_ioe = "(def (apply-e !e) ((f (fn (i64) i64 !e)) (x i64)) (!io !e) (f x))\n";
  const auto src_u1 = "(def main () -> i64 !io (apply-e (lambda ((n i64)) -> i64 (+ n 1)) 41))\n";
  const auto xif_u0_txt = al_cat("XIF1\nT apply-e\nS apply-e 2 ", stub_ae, "\n");
  const auto sum_u0_e = xal_scan_summary(
    src_u0_e,
    al_len(src_u0_e),
    int64_t{1},
    "1111111111111111111111111111111111111111111111111111111111111111"
  );
  const auto sum_u0_ioe = xal_scan_summary(
    src_u0_ioe,
    al_len(src_u0_ioe),
    int64_t{2},
    "2222222222222222222222222222222222222222222222222222222222222222"
  );
  const auto sum_u1 = xal_scan_summary(
    src_u1,
    al_len(src_u1),
    int64_t{1},
    "3333333333333333333333333333333333333333333333333333333333333333"
  );
  const auto cm_u0_e = xal_unpack_u64_map(al_at_c<9>(sum_u0_e));
  const auto cm_u0_ioe = xal_unpack_u64_map(al_at_c<9>(sum_u0_ioe));
  const auto [rec_u0, perr] = xal_xif_parse(xif_u0_txt);
  if (al_truthy(perr) ||
    (!(al_truthy(xal_xif_valid_stub_p("apply-e", stub_ae)))) ||
    (!(al_truthy(xal_xif_valid_stub_p("apply-e", stub_ae_io))))) {
    return "Self-test failed: XIF1 rejected apply-e effect-poly stub";
  } else {
    const auto imap = al_put(al_put(AlMap{}, int64_t{0}, rec_u0), int64_t{1}, std::vector<AlVal>{nullptr, nullptr, nullptr});
    const auto ictx = xal_xif_context(imap, int64_t{2}, AlMap{});
    const auto xif_for_u1 = xal_xif_text_for(int64_t{1}, al_at_c<5>(sum_u1), al_at_c<10>(sum_u1), "", ictx);
    return xal_binds(
      (ka1(ma1)(xal_iface_header_key(src_u0_e, "ae1")))(ka2(ma2)(xal_iface_header_key(src_u0_e2, "ae2")), ka3(ma3)(xal_iface_header_key(src_u0_ioe, "ae3")), kn1(mn1)(xal_iface_header_key(src_u0_noret_e, "an1")), kn2(mn2)(xal_iface_header_key(src_u0_noret_ioe, "an2"))),
      [&]() -> AlVal {
        if (al_string_find(xif_for_u1, al_cat("(xif-sig \"apply-e\" 2 ", stub_ae, ")"), int64_t{0}) < int64_t{0}) {
          return "Self-test failed: multi-unit XIF1 did not propagate apply-e effect-poly stub to caller unit";
        } else if (al_has(cm_u0_e, "apply-e") ||
          (!(al_get(cm_u0_ioe, "apply-e") == int64_t{1})) ||
          al_equal(al_at_c<7>(sum_u0_e), al_at_c<7>(sum_u0_ioe))) {
          return "Self-test failed: XSG8 cmask or decl-hash missed apply-e !e -> (!io !e) change";
        } else if (!(al_truthy(ma1) && al_truthy(ma2) && al_equal(ka1, ka2) && (!(al_equal(ka1, "ae1"))))) {
          return "Self-test failed: xal-iface-header-key changed on apply-e body-only edit";
        } else if ((!al_truthy(ma3)) || al_equal(ka1, ka3)) {
          return "Self-test failed: xal-iface-header-key missed apply-e !e -> (!io !e) invalidation";
        } else if ((!al_truthy(mn1)) || (!al_truthy(mn2)) || al_equal(kn1, kn2)) {
          return "Self-test failed: xal-iface-header-key missed no-ret apply-e !e -> (!io !e) invalidation";
        } else {
          return xal_run_self_test_w8_fixes();
        }
      }()
    );
  }
}

/// Verify W8 linker fixes: string return type + !io cap scanning, sole-body !io/(!io) not misparsed as caps,
/// untyped (values ...) XIF1 trigger, bit-16 clo-ok verification, CAP_CHECKED high-bit rejection at the
/// XAO1, binary cchk, and link-check boundaries, the private-xao-v8 cache key bump, and the tc CLI flags.
[[nodiscard]] AlVal xal_run_self_test_w8_fixes() {
  const auto s_str = xal_scan_sigs("(def f () -> \"i64\" !io (print 1))\n");
  const auto s_sb1 = xal_scan_sigs("(def f (!io) !io)\n");
  const auto s_sb2 = xal_scan_sigs("(def f () (!io))\n");
  const auto cm_str = al_at_c<9>(s_str);
  const auto cm_sb1 = al_at_c<9>(s_sb1);
  const auto cm_sb2 = al_at_c<9>(s_sb2);
  const auto mv_src = "(def get-p () (values 1 2))\n";
  const auto base_opts = xal_default_cli_opts();
  const auto x6_after = xal_xao6_cmd(al_list("comp", "--call", "xa-compile-xao-air-x64", "--strict-types", "--arg", "u0"));
  const auto x6_notc = xal_xao6_cmd(al_list("comp", "--call", "xa-compile-xao-a64", "--no-typecheck", "--arg", "u0"));
  const auto x6_before = xal_xao6_cmd(al_list("comp", "--strict-types", "--call", "xa-compile-xao-air-x64", "--arg", "u0"));
  const auto x6_val_skip = xal_xao6_cmd(al_list("comp", "--arg", "--call", "xa-compile-xao-air-x64"));
  const auto cchk_ok = al_put(AlMap{}, "noisy", int64_t{65537});
  const auto cchk_hi = al_put(AlMap{}, "noisy", int64_t{131073});
  const auto cchk_hi_clo = al_put(AlMap{}, "noisy", int64_t{196609});
  const auto cchk_mid = al_put(AlMap{}, "noisy", int64_t{1025});
  const auto cchk_bare = al_put(AlMap{}, "noisy", int64_t{65536});
  const auto cchk_neg = al_put(AlMap{}, "noisy", int64_t{-1});
  const auto cexp_io = al_put(AlMap{}, "noisy", al_cons(int64_t{1}, int64_t{1}));
  const auto want_bad = "Link error: invalid CAP_CHECKED mask for noisy";
  const auto bin_ok = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{5}),
    "noisy",
    al_bytes_u32(int64_t{65537}),
    al_bytes_u32(int64_t{0})
  ));
  const auto bin_hi17 = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{5}),
    "noisy",
    al_bytes_u32(int64_t{131073}),
    al_bytes_u32(int64_t{0})
  ));
  const auto bin_hi63 = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{5}),
    "noisy",
    al_bytes_u32(int64_t{1}),
    al_bytes_u32(int64_t{2147483648LL})
  ));
  const auto bin_short = al_bytes_concat(al_list(al_bytes_u32(int64_t{5}), "noisy", al_bytes_u32(int64_t{65537})));
  const auto xao1_hi = "XAO1 o_hi_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED noisy 131073\nEND\n";
  const auto key_v7 = xal_hash16_multi(al_list("private-xao-v7", "x86_64-linux", al_sha256("same")));
  const auto key_v8 = xal_compiler_cache_key("x86_64-linux", "same");
  const auto key_strict = xal_compiler_cache_key_tc("x86_64-linux", "strict", "same");
  const auto key_notc = xal_compiler_cache_key_tc("x86_64-linux", "notc", "same");
  return xal_binds(
    (kmv(mmv)(xal_iface_header_key(mv_src, "mv1")))(op1(e1)(xal_parse_cli(al_list("--strict-types"), base_opts)), op2(e2)(xal_parse_cli(al_list("--strict-types", "--no-typecheck"), base_opts)), op3(e3)(xal_parse_cli(al_list("--no-typecheck"), base_opts)), _op4(e4)(xal_parse_cli(al_list("--no-typecheck", "--strict-types"), base_opts)), _xo(e_xao1_hi)(xal_parse_xao1(xao1_hi))),
    [&]() -> AlVal {
      if (!(al_get(cm_str, "f") == int64_t{1})) {
        return "Self-test failed: XSG8 missed !io after string literal return type";
      } else if (al_has(cm_sb1, "f") || al_has(cm_sb2, "f")) {
        return "Self-test failed: XSG8 misparsed sole-body !io or (!io) as capability clause";
      } else if ((!al_truthy(xal_unit_may_have_iface_p(mv_src))) ||
        (!al_truthy(mmv)) ||
        (!(al_equal(kmv, "mv1")))) {
        return "Self-test failed: untyped (values ...) must trigger XIF1 extraction";
      } else if (!(al_is_null(xal_check_one_cap(
        al_sym("clo"),
        "noisy",
        int64_t{0},
        nullptr,
        cchk_ok,
        cexp_io,
        AlMap{}
      )))) {
        return "Self-test failed: bit-16 clo-ok flag in obj-cchk must allow verified effect-poly closure pass";
      } else if ((!(al_equal(xal_check_one_cap(
          al_sym("clo"),
          "noisy",
          int64_t{0},
          nullptr,
          cchk_hi,
          cexp_io,
          AlMap{}
        ), want_bad))) ||
        (!(al_equal(xal_check_one_cap(
          al_sym("clo"),
          "noisy",
          int64_t{0},
          nullptr,
          cchk_hi_clo,
          cexp_io,
          AlMap{}
        ), want_bad))) ||
        (!(al_equal(xal_check_one_cap(
          al_sym("fn"),
          "noisy",
          int64_t{0},
          nullptr,
          cchk_mid,
          cexp_io,
          AlMap{}
        ), want_bad))) ||
        (!(al_equal(xal_check_one_cap(
          al_sym("clo"),
          "noisy",
          int64_t{0},
          nullptr,
          cchk_bare,
          cexp_io,
          AlMap{}
        ), want_bad))) ||
        (!(al_equal(xal_check_one_cap(
          al_sym("fn"),
          "noisy",
          int64_t{1},
          nullptr,
          cchk_neg,
          cexp_io,
          AlMap{}
        ), want_bad)))) {
        return "Self-test failed: xal-check-one-cap did not reject unvalidated CAP_CHECKED bits";
      } else if (al_is_null(e_xao1_hi)) {
        return "Self-test failed: xal-parse-xao1 did not reject high-bit CAP_CHECKED";
      } else if ((!(al_truthy(xal_validate_cchk_bin(bin_ok, int64_t{0}, al_len(bin_ok))))) ||
        al_truthy(xal_validate_cchk_bin(bin_hi17, int64_t{0}, al_len(bin_hi17))) ||
        al_truthy(xal_validate_cchk_bin(bin_hi63, int64_t{0}, al_len(bin_hi63))) ||
        al_truthy(xal_validate_cchk_bin(bin_short, int64_t{0}, al_len(bin_short)))) {
        return "Self-test failed: xal-validate-cchk-bin did not reject high-bit, u64-hi, or truncated CAP_CHECKED";
      } else if (al_equal(key_v8, key_v7) ||
        al_equal(key_v8, key_strict) ||
        al_equal(key_v8, key_notc) ||
        al_equal(key_strict, key_notc)) {
        return "Self-test failed: private-xao-v8 cache key did not invalidate v7 or isolate tc-mode";
      } else if ((!(al_equal(x6_after, al_list("comp", "--call", "xa-compile-xao7-air-x64", "--strict-types", "--arg", "u0")))) ||
        (!(al_equal(x6_notc, al_list("comp", "--call", "xa-compile-xao7-a64", "--no-typecheck", "--arg", "u0")))) ||
        (!(al_equal(x6_before, al_list("comp", "--strict-types", "--call", "xa-compile-xao7-air-x64", "--arg", "u0")))) ||
        (!al_is_null(x6_val_skip))) {
        return "Self-test failed: xal-xao6-cmd did not preserve XAO7 fast path with tc flags";
      } else if (al_truthy(e1) ||
        (!(al_equal(al_at_c<9>(op1), "strict"))) ||
        al_truthy(e3) ||
        (!(al_equal(al_at_c<9>(op3), "notc")))) {
        return "Self-test failed: xal-parse-cli did not accept --strict-types / --no-typecheck";
      } else if (al_is_null(e2) || al_is_null(e4)) {
        return "Self-test failed: xal-parse-cli did not reject --strict-types with --no-typecheck";
      } else {
        return xal_run_self_test_t9a_types();
      }
    }()
  );
}

/// Verify XIF1 stub validation/serialization, XSG8 arity scanning, and header-key invalidation for the Wave-T9A
/// surface types: typed &rest binders, typed actors (pid M), and closed unions (or T1 T2 ...).
[[nodiscard]] AlVal xal_run_self_test_t9a_types() {
  const auto stub_rest = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 nil)";
  const auto stub_bare = "(def bare-rest (a &rest xs) nil)";
  const auto stub_pid = "(def ping ((p (pid Msg)) (x (or i64 str))) -> (pid Msg) nil)";
  const auto stub_union = "(def pick ((x (? (or i64 str)))) -> (or i64 str (list i64)) nil)";
  const auto meta_union = "(__xa_type_meta \"u\" 0 nil (or i64 str))";
  const auto src_rest = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs)))\n";
  const auto src_rest2 = "(def rest-sum ((a i64) &rest (xs (list i64))) -> i64 (+ a (len xs) 1))\n";
  const auto src_rest3 = "(def rest-sum ((a i64) &rest (xs (list str))) -> i64 (+ a (len xs)))\n";
  const auto src_bare = "(def bare-rest (a &rest xs) (list a xs))\n";
  const auto src_bare2 = "(def bare-rest (a b) (list a b))\n";
  const auto src_union = "(def pick ((x (or i64 str))) -> (or i64 str) x)\n";
  const auto src_union2 = "(def pick ((x (or i64 sym))) -> (or i64 str) x)\n";
  const auto src_pid = "(def ping ((p (pid i64))) -> (pid i64) p)\n";
  const auto src_pid2 = "(def ping ((p (pid str))) -> (pid i64) p)\n";
  const auto xif_txt = al_cat("XIF1\nT rest-sum ping pick\n", "M ", meta_union, "\n", "S rest-sum 2 ", stub_rest, "\n", "S ping 2 ", stub_pid, "\n", "S pick 1 ", stub_union, "\n");
  const auto df_rest = al_at_c<0>(xal_scan_sigs(src_rest));
  const auto df_bare = al_at_c<0>(xal_scan_sigs(src_bare));
  const auto df_pid = al_at_c<0>(xal_scan_sigs(src_pid));
  const auto df_union = al_at_c<0>(xal_scan_sigs(src_union));
  const auto [rec, perr] = xal_xif_parse(xif_txt);
  if (al_truthy(perr)) {
    return al_cat("Self-test failed: T9A interface parse: ", perr);
  } else if (!(al_truthy(xal_xif_valid_stub_p("rest-sum", stub_rest)) &&
    al_truthy(xal_xif_valid_stub_p("bare-rest", stub_bare)) &&
    al_truthy(xal_xif_valid_stub_p("ping", stub_pid)) &&
    al_truthy(xal_xif_valid_stub_p("pick", stub_union)) &&
    al_truthy(xal_xif_valid_meta_p(meta_union)))) {
    return "Self-test failed: XIF1 rejected a T9A typed &rest / bare &rest / (pid M) / (or ...) stub";
  } else if (!((xal_list_len(al_at_c<2>(rec)) == int64_t{3}) &&
    al_equal(al_at_c<0>(al_head(al_at_c<2>(rec))), "rest-sum") &&
    (al_at_c<1>(al_head(al_at_c<2>(rec))) == int64_t{2}) &&
    al_equal(al_at_c<2>(al_head(al_at_c<2>(rec))), stub_rest))) {
    return "Self-test failed: XIF1 did not round-trip the T9A typed &rest stub";
  } else if (!(al_map_get_or(df_rest, "rest-sum", int64_t{-1}) == int64_t{2})) {
    return "Self-test failed: XSG8 sig scan counted the &rest marker as a parameter";
  } else if (!(al_map_get_or(df_bare, "bare-rest", int64_t{-1}) == int64_t{2})) {
    return "Self-test failed: XSG8 sig scan miscounted a bare &rest parameter list";
  } else if (!((al_map_get_or(df_pid, "ping", int64_t{-1}) == int64_t{1}) &&
    (al_map_get_or(df_union, "pick", int64_t{-1}) == int64_t{1}))) {
    return "Self-test failed: XSG8 sig scan miscounted (pid M) / (or ...) parameters";
  } else {
    return xal_binds(
      (kr1(mr1)(xal_iface_header_key(src_rest, "r1")))(kr2(mr2)(xal_iface_header_key(src_rest2, "r2")), kr3(mr3)(xal_iface_header_key(src_rest3, "r3")), kb1(mb1)(xal_iface_header_key(src_bare, "b1")), kb2(mb2)(xal_iface_header_key(src_bare2, "b2")), ku1(mu1)(xal_iface_header_key(src_union, "u1")), ku2(mu2)(xal_iface_header_key(src_union2, "u2")), kp1(mp1)(xal_iface_header_key(src_pid, "p1")), kp2(mp2)(xal_iface_header_key(src_pid2, "p2"))),
      [&]() -> AlVal {
        if (!(al_truthy(mr1) && al_truthy(mr2) && al_equal(kr1, kr2) && (!(al_equal(kr1, "r1"))))) {
          return "Self-test failed: xal-iface-header-key changed on a typed &rest body-only edit";
        } else if ((!al_truthy(mr3)) || al_equal(kr1, kr3)) {
          return "Self-test failed: xal-iface-header-key missed &rest (list i64) -> (list str) change";
        } else if (!al_truthy(mb1)) {
          return "Self-test failed: xal-iface-header-key treated a bare &rest unit as interface-free";
        } else if (al_equal(kb1, kb2)) {
          return "Self-test failed: xal-iface-header-key missed bare (a &rest xs) -> (a b) change";
        } else if ((!al_truthy(mu1)) || (!al_truthy(mu2)) || al_equal(ku1, ku2)) {
          return "Self-test failed: xal-iface-header-key missed (or i64 str) -> (or i64 sym) change";
        } else if ((!al_truthy(mp1)) || (!al_truthy(mp2)) || al_equal(kp1, kp2)) {
          return "Self-test failed: xal-iface-header-key missed (pid i64) -> (pid str) change";
        } else {
          return xal_run_self_test_t9b_types();
        }
      }()
    );
  }
}

/// Verify XIF1 stub validation/serialization, XSG8 arity and uniqueness scanning, and header-key invalidation for the
/// Wave-T9B surface types: effect-parameterized struct/data/type headers and length-indexed vectors, plus a
/// real cross-unit `(type (Handler !e) ...)` alias pulled through the XIF closure by a sibling stub.
[[nodiscard]] AlVal xal_run_self_test_t9b_types() {
  const auto stub_eff = "(def (route !e) ((r (Router !e)) (x i64)) -> (Router !e) nil)";
  const auto stub_vecn = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> (u8-vec 2) nil)";
  const auto stub_uvecn = "(def mut ((v (!f64-vec 4)) (w (!vec i64 3))) -> (!u8-vec 2) nil)";
  const auto meta_eff = "(__xa_type_meta \"handler\" 1 (\"!e\") (fn (i64) i64 !e))";
  const auto meta_eff_bad = "(__xa_type_meta \"handler\" 1 (fn (i64) i64 !e) nil)";
  const auto meta_struct = "(__xa_struct_meta \"router\" 1 ((h (fn (i64) i64 !e))))";
  const auto src_eff = "(def (route !e) ((r (Router !e)) (x i64)) -> (Router !e) !e r)\n";
  const auto src_eff2 = "(def (route !e) ((r (Router !io)) (x i64)) -> (Router !e) !e r)\n";
  const auto src_vecn = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> i64 (f64-vec-len v))\n";
  const auto src_vecn2 = "(def lanes ((v (f64-vec 8)) (w (vec i64 3))) -> i64 (f64-vec-len v))\n";
  const auto src_vecn3 = "(def lanes ((v (f64-vec 4)) (w (vec i64 3))) -> i64 (fx+ 1 (f64-vec-len v)))\n";
  const auto src_uvecn = "(def mut ((v (!f64-vec 4)) (x i64)) -> i64 (f64-vec-len v))\n";
  const auto src_struct = "(struct (Router !e) (h (fn (i64) i64 !e)))\n";
  const auto src_struct2 = "(struct (Router !e) (h (fn (i64) i64 !e)) (nm str))\n";
  const auto xif_txt = al_cat("XIF1\nT route lanes mut\n", "M ", meta_eff, "\n", "M ", meta_struct, "\n", "S route 2 ", stub_eff, "\n", "S lanes 2 ", stub_vecn, "\n", "S mut 2 ", stub_uvecn, "\n");
  const auto df_eff = al_at_c<0>(xal_scan_sigs(src_eff));
  const auto df_vecn = al_at_c<0>(xal_scan_sigs(src_vecn));
  const auto imap_h = al_put(al_put(al_put(AlMap{}, int64_t{0}, std::vector<AlVal>{al_list("handler"), al_list(meta_eff), nullptr}), int64_t{1}, std::vector<AlVal>{
    nullptr,
    nullptr,
    al_list(
      std::vector<AlVal>{
        "use-h",
        int64_t{2},
        "(def (use-h !e) ((f (Handler !e)) (x i64)) -> i64 !e nil)",
      }
    ),
  }), int64_t{2}, std::vector<AlVal>{nullptr, nullptr, nullptr});
  const auto ictx_h = xal_xif_context(imap_h, int64_t{3}, AlMap{});
  const auto txt_h = xal_xif_text_for(
    int64_t{2},
    al_bytes_concat(al_list(al_bytes_u32(int64_t{5}), "use-h")),
    "",
    "",
    ictx_h
  );
  const auto uq_uvecn = al_at_c<8>(xal_scan_sigs(src_uvecn));
  const auto [rec, perr] = xal_xif_parse(xif_txt);
  if (al_truthy(perr)) {
    return al_cat("Self-test failed: T9B interface parse: ", perr);
  } else if (!(al_truthy(xal_xif_valid_stub_p("route", stub_eff)) &&
    al_truthy(xal_xif_valid_stub_p("lanes", stub_vecn)) &&
    al_truthy(xal_xif_valid_stub_p("mut", stub_uvecn)) &&
    al_truthy(xal_xif_valid_meta_p(meta_eff)) &&
    al_truthy(xal_xif_valid_meta_p(meta_struct)))) {
    return "Self-test failed: XIF1 rejected a T9B effect-parameterized / length-indexed stub or meta";
  } else if (al_truthy(xal_xif_valid_meta_p(meta_eff_bad))) {
    return "Self-test failed: XIF1 accepted a __xa_type_meta with tparams and target swapped";
  } else if ((al_string_find(txt_h, al_cat("(xif-meta ", al_cat(meta_eff, ")")), int64_t{0}) < int64_t{0}) ||
    (al_string_find(txt_h, "(xif-sig \"use-h\" 2 ", int64_t{0}) < int64_t{0})) {
    return "Self-test failed: XIF closure did not pull the cross-unit (type (Handler !e) ...) alias meta";
  } else if (!((xal_list_len(al_at_c<2>(rec)) == int64_t{3}) &&
    al_equal(al_at_c<0>(al_head(al_at_c<2>(rec))), "route") &&
    (al_at_c<1>(al_head(al_at_c<2>(rec))) == int64_t{2}) &&
    al_equal(al_at_c<2>(al_head(al_at_c<2>(rec))), stub_eff))) {
    return "Self-test failed: XIF1 did not round-trip the T9B effect-parameterized stub";
  } else if (!((al_map_get_or(df_eff, "route", int64_t{-1}) == int64_t{2}) &&
    (al_map_get_or(df_vecn, "lanes", int64_t{-1}) == int64_t{2}))) {
    return "Self-test failed: XSG8 sig scan miscounted (Router !e) / (f64-vec N) parameters";
  } else if (!(al_map_get_or(uq_uvecn, "mut", int64_t{-1}) == int64_t{1})) {
    return "Self-test failed: XSG8 sig scan lost the unique mask of a (!f64-vec N) parameter";
  } else {
    return xal_binds(
      (ke1(me1)(xal_iface_header_key(src_eff, "e1")))(ke2(me2)(xal_iface_header_key(src_eff2, "e2")), kv1(mv1)(xal_iface_header_key(src_vecn, "v1")), kv2(mv2)(xal_iface_header_key(src_vecn2, "v2")), kv3(mv3)(xal_iface_header_key(src_vecn3, "v3")), ks1(ms1)(xal_iface_header_key(src_struct, "s1")), ks2(ms2)(xal_iface_header_key(src_struct2, "s2"))),
      [&]() -> AlVal {
        if ((!al_truthy(me1)) || (!al_truthy(me2)) || al_equal(ke1, ke2)) {
          return "Self-test failed: xal-iface-header-key missed (Router !e) -> (Router !io) change";
        } else if ((!al_truthy(mv1)) || (!al_truthy(mv2)) || al_equal(kv1, kv2)) {
          return "Self-test failed: xal-iface-header-key missed (f64-vec 4) -> (f64-vec 8) change";
        } else if (!(al_truthy(mv3) && al_equal(kv1, kv3) && (!(al_equal(kv1, "v1"))))) {
          return "Self-test failed: xal-iface-header-key changed on a length-indexed body-only edit";
        } else if (!al_truthy(ms1)) {
          return "Self-test failed: xal-iface-header-key treated an (struct (Name !e) ...) unit as interface-free";
        } else if ((!al_truthy(ms2)) || al_equal(ks1, ks2)) {
          return "Self-test failed: xal-iface-header-key missed an effect-parameterized struct field change";
        } else {
          return xal_run_self_test_t9c_types();
        }
      }()
    );
  }
}

/// Verify Wave-T9C linking support: XIF1 validation of trait/impl metadata and trait-constrained generic stubs,
/// cross-unit duplicate-impl detection that still allows one trait to be implemented for several types, and XSG8
/// scanning that keeps impl method clauses out of a unit's top-level definition table.
[[nodiscard]] AlVal xal_run_self_test_t9c_types() {
  const auto stub_con = "(def (max-of (a Ord) (b Show) !e) ((x a) (y a) (tag b)) -> a nil)";
  const auto stub_bad = "(def (max-of (a Ord) 5) ((x a) (y a)) -> a nil)";
  const auto meta_trait = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ((\"cmp\" ((\"x\" a) (\"y\" a)) i64 nil)))";
  const auto meta_impl_i64 = "(__xa_impl_meta \"ord\" \"i64\" ((\"cmp\" \"__xat_impl_ord_i64_cmp\")))";
  const auto meta_impl_str = "(__xa_impl_meta \"ord\" \"str\" ((\"cmp\" \"__xat_impl_ord_str_cmp\")))";
  const auto meta_trait_bad = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ())";
  const auto meta_impl_bad = "(__xa_impl_meta \"ord\" 5 ((\"cmp\" \"__xat_impl_ord_i64_cmp\")))";
  const auto meta_trait_old = "(__xa_trait_meta \"ord\" \"a\" ((\"cmp\" 2)))";
  const auto meta_impl_old = "(__xa_impl_meta \"ord\" \"i64\" (\"cmp\"))";
  const auto meta_trait_noret = "(__xa_trait_meta \"ord\" \"Ord\" \"a\" ((\"cmp\" ((\"x\" a)) nil nil)))";
  const auto meta_impl_dotted = "(__xa_impl_meta \"ord\" \"i64\" ((\"cmp\" . \"__xat_impl_ord_i64_cmp\")))";
  const auto meta_trait_ctr = "(__xa_trait_meta \"pos\" \"Pos\" \"a\" ((\"bump\" ((\"x\" a)) i64 nil ((ensures (>= result 50))))))";
  const auto meta_trait_ctr_bad = "(__xa_trait_meta \"pos\" \"Pos\" \"a\" ((\"bump\" ((\"x\" a)) i64 nil (bogus))))";
  const auto meta_trait_ptx = "(__xa_trait_meta \"evil\" \"Evil\" \"a\" ((\"pt-x\" ((\"v\" a)) i64 nil)))";
  const auto imap_hij = al_put(al_put(AlMap{}, int64_t{0}, std::vector<AlVal>{al_list("evil", "pt-x"), al_list(meta_trait_ptx), nullptr}), int64_t{1}, std::vector<AlVal>{
    al_list("pt", "pt-x"),
    nullptr,
    al_list(std::vector<AlVal>{"pt-x", int64_t{1}, "(def pt-x ((v pt)) -> i64 nil)"}),
  });
  const auto imap_nohij = al_put(al_put(AlMap{}, int64_t{0}, std::vector<AlVal>{al_list("evil", "pt-x"), al_list(meta_trait_ptx), nullptr}), int64_t{1}, std::vector<AlVal>{
    al_list("pt"),
    nullptr,
    al_list(std::vector<AlVal>{"pt-y", int64_t{1}, "(def pt-y ((v pt)) -> i64 nil)"}),
  });
  const auto src_t9c = al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (if (< x y) -1 1)))\n", "(def (max-of (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n");
  const auto src_t9c2 = al_cat("(trait (Ord a) (cmp ((x a) (y a)) -> str))\n", "(impl (Ord i64) (def cmp ((x i64) (y i64)) -> str \"x\"))\n", "(def (max-of (a Ord)) ((x a) (y a)) -> a (if (> (len (cmp x y)) 0) x y))\n");
  const auto sig_t9c = xal_scan_sigs(src_t9c);
  const auto df_t9c = al_at_c<0>(sig_t9c);
  const auto paths = al_list("u0.aln", "u1.aln");
  const auto imap_dup = al_put(al_put(AlMap{}, int64_t{0}, std::vector<AlVal>{al_list("ord"), al_list(meta_trait, meta_impl_i64), nullptr}), int64_t{1}, std::vector<AlVal>{al_list("ord"), al_list(meta_impl_i64), nullptr});
  const auto imap_ok = al_put(al_put(AlMap{}, int64_t{0}, std::vector<AlVal>{al_list("ord"), al_list(meta_trait, meta_impl_i64), nullptr}), int64_t{1}, std::vector<AlVal>{al_list("ord"), al_list(meta_impl_str), nullptr});
  const auto xif_txt = al_cat("XIF1\nT ord cmp max-of\n", "M ", meta_trait, "\n", "M ", meta_impl_i64, "\n", "S max-of 3 ", stub_con, "\n");
  const auto [rec, perr] = xal_xif_parse(xif_txt);
  if (al_truthy(perr)) {
    return al_cat("Self-test failed: T9C interface parse: ", perr);
  } else if (!(al_truthy(xal_xif_valid_meta_p(meta_trait)) &&
    al_truthy(xal_xif_valid_meta_p(meta_impl_i64)) &&
    al_truthy(xal_xif_valid_stub_p("max-of", stub_con)))) {
    return "Self-test failed: XIF1 rejected a T9C trait/impl meta or trait-constrained generic stub";
  } else if (al_truthy(xal_xif_valid_meta_p(meta_trait_bad)) ||
    al_truthy(xal_xif_valid_meta_p(meta_impl_bad)) ||
    al_truthy(xal_xif_valid_meta_p(meta_trait_old)) ||
    al_truthy(xal_xif_valid_meta_p(meta_impl_old)) ||
    al_truthy(xal_xif_valid_meta_p(meta_trait_noret)) ||
    al_truthy(xal_xif_valid_meta_p(meta_impl_dotted))) {
    return "Self-test failed: XIF1 accepted a malformed T9C trait/impl meta";
  } else if (al_truthy(xal_xif_valid_stub_p("max-of", stub_bad))) {
    return "Self-test failed: XIF1 accepted a constrained generic header with a non-symbol constraint entry";
  } else if (!al_truthy(xal_xif_valid_meta_p(meta_trait_ctr))) {
    return "Self-test failed: XIF1 rejected a T9C trait meta carrying method contracts";
  } else if (al_truthy(xal_xif_valid_meta_p(meta_trait_ctr_bad))) {
    return "Self-test failed: XIF1 accepted a T9C trait meta with a malformed contract slot";
  } else if (al_is_null(xal_xif_trait_collide_check(imap_hij, nullptr, int64_t{2}, paths, AlMap{}))) {
    return "Self-test failed: linker accepted a trait method named like a sibling unit's struct accessor";
  } else if (!(al_is_null(xal_xif_trait_collide_check(imap_nohij, nullptr, int64_t{2}, paths, AlMap{})))) {
    return "Self-test failed: linker rejected a trait method that collides with nothing";
  } else if (al_is_null(xal_xif_trait_collide_check(
    imap_nohij,
    nullptr,
    int64_t{2},
    paths,
    al_put(AlMap{}, "pt-x", int64_t{1})
  ))) {
    return "Self-test failed: linker accepted a trait method named like a user macro";
  } else if (!(al_equal(xal_src_macro_names("#!/usr/bin/env alien-run\n(defmacro twice (e) e)\n(def f () 1)\n"), al_list("twice")))) {
    return "Self-test failed: linker missed a top-level defmacro name";
  } else if (!(al_equal(xal_src_macro_names("(DEFMACRO twice (e) e)\n"), al_list("twice")))) {
    return "Self-test failed: linker missed an uppercase top-level DEFMACRO name";
  } else if (!(al_equal(xal_src_macro_names("(|de\\fmacro| twice (e) e)\n"), al_list("twice")))) {
    return "Self-test failed: linker missed a pipe-escaped top-level defmacro name";
  } else if (al_is_null(xal_xif_trait_collide_check(
    imap_nohij,
    nullptr,
    int64_t{2},
    paths,
    xal_prelude_macro_owners(
      "(xao-pre-item 1 (defmacro pt-x (x) x))\n",
      int64_t{2},
      AlMap{}
    )
  ))) {
    return "Self-test failed: linker accepted a trait method named like a prelude wave-generated macro";
  } else if (!(al_equal(xal_parse_xme_meta(";; xao-xme-meta: ((\"bar\" \"m1\") (\"baz\"))\n(def main () 1)\n"), al_cons(al_list("bar", "m1"), al_list("baz"))))) {
    return "Self-test failed: linker misparsed a valid xao-xme-meta header";
  } else if (!(al_is_null(xal_parse_xme_meta("(def main () 1)\n")))) {
    return "Self-test failed: linker accepted an .xme payload missing xao-xme-meta";
  } else if (!(al_is_null(xal_parse_xme_meta(";; xao-xme-meta: ((123) ())\n(def main () 1)\n")))) {
    return "Self-test failed: linker accepted a malformed xao-xme-meta header";
  } else if (al_is_null(xal_xif_trait_collide_check_with(
    imap_nohij,
    nullptr,
    int64_t{2},
    paths,
    AlMap{},
    al_put(AlMap{}, "pt-x", int64_t{1}),
    AlMap{}
  ))) {
    return "Self-test failed: linker accepted a trait method named like an unqualified import";
  } else if (al_is_null(xal_xif_trait_collide_check_with(
    imap_nohij,
    nullptr,
    int64_t{2},
    paths,
    AlMap{},
    AlMap{},
    xal_unit_scope_owners(
      al_at_c<1>(al_try_parse_lisp("(module mc (export f) (import mb) (def f () (pt-x 1)))")),
      al_put(AlMap{}, "mb", al_list("pt-x")),
      int64_t{1},
      AlMap{}
    )
  ))) {
    return "Self-test failed: linker accepted a trait method named like a module-scope import its module calls";
  } else if (!(al_is_null(xal_xif_trait_collide_check_with(
    imap_nohij,
    nullptr,
    int64_t{2},
    paths,
    AlMap{},
    AlMap{},
    xal_unit_scope_owners(
      al_at_c<1>(al_try_parse_lisp("(module mc (export f) (import mb :as b) (def- pt-y () 0) (def f () (b/pt-x 1)))")),
      al_put(AlMap{}, "mb", al_list("pt-x")),
      int64_t{1},
      AlMap{}
    )
  )))) {
    return "Self-test failed: linker rejected a qualified module import or an uncalled module definition";
  } else if (!(al_equal(xal_src_unqual_import_names(
    "(IMPORT mb)\n(import mc :as c)\n(import md :only (qux))\n",
    al_put(al_put(AlMap{}, "mb", al_list("bar")), "mc", al_list("baz"))
  ), al_list("qux", "bar")))) {
    return "Self-test failed: linker miscollected unqualified import names from source";
  } else if (!((xal_list_len(al_at_c<2>(rec)) == int64_t{1}) &&
    al_equal(al_at_c<0>(al_head(al_at_c<2>(rec))), "max-of") &&
    al_equal(al_at_c<2>(al_head(al_at_c<2>(rec))), stub_con))) {
    return "Self-test failed: XIF1 did not round-trip the T9C trait-constrained generic stub";
  } else if (!(al_map_get_or(df_t9c, "max-of", int64_t{-1}) == int64_t{2})) {
    return "Self-test failed: XSG8 sig scan miscounted a trait-constrained generic def";
  } else if (al_has(df_t9c, "cmp")) {
    return "Self-test failed: XSG8 sig scan exported an impl method clause as a top-level definition";
  } else if (al_is_null(xal_xif_dup_check(int64_t{0}, int64_t{2}, imap_dup, paths, AlMap{}))) {
    return "Self-test failed: linker accepted the same (trait, type) impl from two units";
  } else if (!(al_is_null(xal_xif_dup_check(int64_t{0}, int64_t{2}, imap_ok, paths, AlMap{})))) {
    return "Self-test failed: linker rejected one trait implemented for two different types";
  } else {
    const auto [k1, m1] = xal_iface_header_key(src_t9c, "c1");
    const auto [k2, m2] = xal_iface_header_key(src_t9c2, "c2");
    if (!al_truthy(m1)) {
      return "Self-test failed: xal-iface-header-key treated a (trait ...) unit as interface-free";
    } else if ((!al_truthy(m2)) || al_equal(k1, k2)) {
      return "Self-test failed: xal-iface-header-key missed a trait method signature change";
    } else {
      return xal_run_self_test_t11_types();
    }
  }
}

/// Verify Wave-T11 linking support: `int`/`num` primitive types survive an XIF1 stub round trip, a
/// `__xa_trait_meta` may carry the `:super` supertrait slot and a default-method marker on a method entry, a
/// `__xa_impl_meta` may carry the constraint slot of a parameterized `(impl ((a Ord)) (Ord (list a)) ...)`, and
/// XSG8 scanning keeps both an impl method clause and a trait's default method out of the top-level table.
[[nodiscard]] AlVal xal_run_self_test_t11_types() {
  const auto stub_int = "(def t11-f ((x int) (y num)) -> int nil)";
  const auto stub_int_or = "(def t11-g ((x (or int str)) (y (? num))) -> (or int f64) nil)";
  const auto meta_super = al_cat("(__xa_trait_meta \"ord\" \"Ord\" \"a\" ", "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil) ", "(\"lt\" ((\"x\" a) (\"y\" a)) bool nil nil t)) (\"eq\"))");
  const auto meta_super_bad = al_cat("(__xa_trait_meta \"ord\" \"Ord\" \"a\" ", "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil)) (5))");
  const auto meta_super_dotted = al_cat("(__xa_trait_meta \"ord\" \"Ord\" \"a\" ", "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil)) . \"eq\")");
  const auto meta_impl_con = al_cat("(__xa_impl_meta \"ord\" \"list\" ", "((\"cmp\" \"__xat_impl_ord_list_cmp\")) ((\"a\" \"ord\")))");
  const auto meta_impl_con_bad = al_cat("(__xa_impl_meta \"ord\" \"list\" ", "((\"cmp\" \"__xat_impl_ord_list_cmp\")) ((\"a\")))");
  const auto meta_method_over = al_cat("(__xa_trait_meta \"ord\" \"Ord\" \"a\" ", "((\"cmp\" ((\"x\" a) (\"y\" a)) int nil nil t 9)))");
  const auto src_t11 = al_cat("(trait (Ord a) :super (Eq a)\n", "  (cmp ((x a) (y a)) -> int)\n", "  (def lt ((x a) (y a)) -> bool (fx< (cmp x y) 0)))\n", "(impl (Ord int) (def cmp ((x int) (y int)) -> int (fx- x y)))\n", "(impl ((a Ord)) (Ord (list a))\n", "  (def cmp ((x (list a)) (y (list a))) -> int 0))\n", "(def (t11-max (a Ord)) ((x a) (y a)) -> a (if (> (cmp x y) 0) x y))\n");
  const auto sig_t11 = xal_scan_sigs(src_t11);
  const auto df_t11 = al_at_c<0>(sig_t11);
  const auto xif_t11 = al_cat("XIF1\nT ord eq cmp lt t11-max\n", "M ", meta_super, "\n", "M ", meta_impl_con, "\n", "S t11-f 2 ", stub_int, "\n");
  const auto [rec, perr] = xal_xif_parse(xif_t11);
  if (al_truthy(perr)) {
    return al_cat("Self-test failed: T11 interface parse: ", perr);
  } else if (!(al_truthy(xal_xif_valid_stub_p("t11-f", stub_int)) &&
    al_truthy(xal_xif_valid_stub_p("t11-g", stub_int_or)))) {
    return "Self-test failed: XIF1 rejected an int/num stub";
  } else if (!al_truthy(xal_xif_valid_meta_p(meta_super))) {
    return "Self-test failed: XIF1 rejected a T11 trait meta with a :super slot or a default-method marker";
  } else if (!al_truthy(xal_xif_valid_meta_p(meta_impl_con))) {
    return "Self-test failed: XIF1 rejected a T11 parameterized impl meta";
  } else if (al_truthy(xal_xif_valid_meta_p(meta_super_bad)) ||
    al_truthy(xal_xif_valid_meta_p(meta_super_dotted)) ||
    al_truthy(xal_xif_valid_meta_p(meta_impl_con_bad)) ||
    al_truthy(xal_xif_valid_meta_p(meta_method_over))) {
    return "Self-test failed: XIF1 accepted a malformed T11 trait/impl meta";
  } else if (!((xal_list_len(al_at_c<2>(rec)) == int64_t{1}) &&
    al_equal(al_at_c<0>(al_head(al_at_c<2>(rec))), "t11-f") &&
    al_equal(al_at_c<2>(al_head(al_at_c<2>(rec))), stub_int))) {
    return "Self-test failed: XIF1 did not round-trip an int/num stub";
  } else if (!(al_map_get_or(df_t11, "t11-max", int64_t{-1}) == int64_t{2})) {
    return "Self-test failed: XSG8 sig scan miscounted a T11 trait-constrained generic def";
  } else if (al_has(df_t11, "cmp")) {
    return "Self-test failed: XSG8 sig scan exported a T11 impl method clause as a top-level definition";
  } else if (al_has(df_t11, "lt")) {
    return "Self-test failed: XSG8 sig scan exported a trait default method as a top-level definition";
  } else {
    const auto [k3, m3] = xal_iface_header_key(src_t11, "c3");
    if (al_truthy(m3)) {
      return nullptr;
    } else {
      return "Self-test failed: xal-iface-header-key treated a T11 trait unit as interface-free";
    }
  }
}

/// A generated helper a unit publishes over a stdlib name (`get-or` of `(newtype Get i64 or)`) joins the override set,
/// while module-qualified and non-stdlib names do not, and its own arity replaces the stdlib's with the stdlib's masks
/// dropped, unless a scanned top-level `def` (`sovr`) already supplied it.
// local
[[nodiscard]] std::optional<std::string> xal_st_sig_overrides() {
  const auto imap = al_put(al_put(AlMap{}, int64_t{0}, std::vector<AlVal>{
    nullptr,
    nullptr,
    al_list(
      std::vector<AlVal>{"get-or", int64_t{1}, "(def get-or ((__xa_sv get)) -> i64 nil)"},
      std::vector<AlVal>{"mk", int64_t{1}, "(def mk ((n i64)) -> get nil)"}
    ),
  }), int64_t{1}, std::vector<AlVal>{
    nullptr,
    nullptr,
    al_list(std::vector<AlVal>{"m/vec-get-or", int64_t{3}, "(def m/vec-get-or (v i d) nil)"}),
  });
  const auto std_ = al_put(al_put(AlMap{}, "get-or", int64_t{3}), "vec-get-or", int64_t{3});
  const auto ovr = xal_sig_stdlib_overrides(int64_t{0}, int64_t{2}, imap, std_, AlMap{});
  const auto smap = al_at_c<2>(xal_xif_context(imap, int64_t{2}, ovr));
  const auto cm = al_put(al_put(AlMap{}, "get-or", int64_t{2}), xal_t18c_bor_key("get-or"), int64_t{1});
  const auto [g1, u1, c1] = xal_sig_override_sigs(
    al_map_keys(smap),
    smap,
    ovr,
    AlMap{},
    std_,
    al_put(AlMap{}, "get-or", int64_t{1}),
    cm
  );
  const auto [g2, _u2, c2] = xal_sig_override_sigs(
    al_map_keys(smap),
    smap,
    ovr,
    al_put(AlMap{}, "get-or", true),
    std_,
    AlMap{},
    cm
  );
  if (!(al_has(ovr, "get-or") &&
    (!(al_has(ovr, "mk"))) &&
    (!(al_has(ovr, "vec-get-or"))) &&
    (!(al_has(ovr, "m/vec-get-or"))))) {
    return "Self-test failed: XIF1 signature stdlib-override set wrong";
  } else if (!((al_get(g1, "get-or") == int64_t{1}) &&
    (al_get(g1, "vec-get-or") == int64_t{3}) &&
    (!(al_has(u1, "get-or"))) &&
    (!(al_has(c1, "get-or"))) &&
    (!(al_has(c1, xal_t18c_bor_key("get-or")))))) {
    return "Self-test failed: a helper over a stdlib name kept the stdlib arity or masks";
  } else if (!((al_get(g2, "get-or") == int64_t{3}) && al_has(c2, "get-or"))) {
    return "Self-test failed: a scanned def over a stdlib name lost its own signature";
  } else {
    return std::nullopt;
  }
}

/// Self-test of per-unit XIF selection: a sibling stub naming alias `u` pulls the third unit that defines it (U7),
/// pruned local function tokens pull sibling type metas without pulling sibling sigs (B-R04), phase-2 gating skips
/// primitive/local structs while catching alias, 1-field, generic, and data fields (B-R05), and stdlib overrides work (U4).
[[nodiscard]] AlVal xal_run_self_test_xif_closure() {
  const auto imap = al_put(al_put(al_put(AlMap{}, int64_t{0}, std::vector<AlVal>{
    al_list("u"),
    al_list("(__xa_type_meta \"u\" 0 nil (!vec i64))"),
    nullptr,
  }), int64_t{1}, std::vector<AlVal>{
    nullptr,
    nullptr,
    al_list(std::vector<AlVal>{"mut-u", int64_t{2}, "(def mut-u ((v u) (x i64)) -> u nil)"}),
  }), int64_t{2}, std::vector<AlVal>{nullptr, nullptr, nullptr});
  const auto ictx = xal_xif_context(imap, int64_t{3}, al_put(AlMap{}, "vec-get-or", true));
  const auto cbin = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{5}),
    "mut-u",
    al_bytes_u32(int64_t{10}),
    "vec-get-or",
    al_bytes_u32(int64_t{10}),
    "map-get-or"
  ));
  const auto txt = xal_xif_text_for(int64_t{2}, cbin, "", "", ictx);
  const auto none = xal_xif_text_for(
    int64_t{2},
    al_bytes_concat(al_list(al_bytes_u32(int64_t{10}), "map-get-or")),
    "",
    "",
    ictx
  );
  const auto pbin = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{1}),
    "u",
    al_bytes_u32(int64_t{5}),
    "mut-u",
    al_bytes_u32(int64_t{10}),
    "vec-get-or"
  ));
  const auto ptxt = xal_xif_text_for(int64_t{2}, "", pbin, "", ictx);
  const auto r_prim = std::vector<AlVal>{
    al_list("loc"),
    al_list("(__xa_struct_meta \"loc\" 2 (2 2) 0 (i64 i64) nil)"),
    nullptr,
  };
  const auto r_self = std::vector<AlVal>{
    al_list("loc"),
    al_list("(__xa_struct_meta \"loc\" 2 (\"struct:loc\" 2) 0 (loc i64) nil)"),
    nullptr,
  };
  const auto r_alias = std::vector<AlVal>{
    al_list("pt"),
    al_list("(__xa_struct_meta \"pt\" 2 (\"struct:u\" \"struct:u\") 0 (u u) nil)"),
    nullptr,
  };
  const auto r_1f = std::vector<AlVal>{
    al_list("wrap"),
    al_list("(__xa_struct_meta \"wrap\" 2 (0 0) 0 (0 0) nil)"),
    al_list(std::vector<AlVal>{"make-wrap", int64_t{2}, "(def make-wrap (x u) -> wrap nil)"}),
  };
  const auto r_gen = std::vector<AlVal>{
    al_list("box"),
    al_list("(__xa_struct_meta \"box\" 2 (0 \"struct:u\") 1 (a u) (\"a\"))"),
    nullptr,
  };
  const auto r_data = std::vector<AlVal>{
    al_list("opt"),
    al_list("(__xa_data_meta \"opt\" 1000 ((\"some\" 1000 (x) (\"struct:u\"))) 0 nil ((\"some\" u)))"),
    nullptr,
  };
  const auto r_tparam = std::vector<AlVal>{
    al_list("box"),
    al_list("(__xa_struct_meta \"box\" 1 (0) 1 (u) (\"u\"))"),
    nullptr,
  };
  if (al_string_find(txt, "(xif-meta (__xa_type_meta \"u\" 0 nil (!vec i64)))", int64_t{0}) < int64_t{0}) {
    return "Self-test failed: XIF closure did not pull the transitive alias meta";
  } else if (al_string_find(txt, "(xif-sig \"mut-u\" 2 ", int64_t{0}) < int64_t{0}) {
    return "Self-test failed: XIF closure dropped the referenced sibling signature";
  } else if ((al_string_find(txt, "(xif-ustd \"vec-get-or\")", int64_t{0}) < int64_t{0}) ||
    (al_string_find(txt, "map-get-or", int64_t{0}) >= int64_t{0})) {
    return "Self-test failed: XIF stdlib-override items wrong";
  } else if (!(al_equal(none, ""))) {
    return "Self-test failed: XIF text for a plain builtin reference is not empty";
  } else if ((al_string_find(ptxt, "(xif-meta (__xa_type_meta \"u\" 0 nil (!vec i64)))", int64_t{0}) < int64_t{0}) ||
    (al_string_find(ptxt, "(xif-sig ", int64_t{0}) >= int64_t{0}) ||
    (al_string_find(ptxt, "(xif-ustd ", int64_t{0}) >= int64_t{0})) {
    return "Self-test failed: B-R04 pruned-ref meta scan leaked sig/ustd or missed sibling meta";
  } else if (al_truthy(xal_xif_sd_needs_refine_p(int64_t{2}, r_prim, ictx)) ||
    al_truthy(xal_xif_sd_needs_refine_p(int64_t{2}, r_self, ictx)) ||
    al_truthy(xal_xif_sd_needs_refine_p(int64_t{2}, r_tparam, ictx))) {
    return "Self-test failed: B-R05 refine gate false positive on primitive/self/tparam struct";
  } else if (!(al_truthy(xal_xif_sd_needs_refine_p(int64_t{2}, r_alias, ictx)) &&
    al_truthy(xal_xif_sd_needs_refine_p(int64_t{2}, r_1f, ictx)) &&
    al_truthy(xal_xif_sd_needs_refine_p(int64_t{2}, r_gen, ictx)) &&
    al_truthy(xal_xif_sd_needs_refine_p(int64_t{2}, r_data, ictx)))) {
    return "Self-test failed: B-R05 refine gate missed alias/1-field/generic/data sibling trigger";
  } else {
    return nullptr;
  }
}

/// Self-test suite verifying cross-unit !unique contract enforcement, closure-escape rejection, and defmacro prescan edge cases.
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_uniq_link_checks() {
  const auto u1_xao1 = al_bytes_concat(al_list(
    "XAO1 o_u1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\n",
    "TEXT_DEF xfn:mut$u 0\nGDATA_LEN 0\nGDATA_HEX \n",
    "CDATA_LEN 0\nCDATA_HEX \n",
    "UNIQ_EXPORT mut 1\nEND\n"
  ));
  const auto u2_miss_xao1 = al_bytes_concat(al_list(
    "XAO1 o_u2_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
    "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut\nGDATA_LEN 0\nGDATA_HEX \n",
    "CDATA_LEN 0\nCDATA_HEX \nEND\n"
  ));
  const auto u2_badm_xao1 = al_bytes_concat(al_list(
    "XAO1 o_u2b_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
    "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \n",
    "CDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut 2\nEND\n"
  ));
  const auto u2_clo_xao1 = al_bytes_concat(al_list(
    "XAO1 o_u2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\n",
    "TEXT_DEF _start 0\nTEXT_REL32 3 xclo:mut\nGDATA_LEN 0\nGDATA_HEX \n",
    "CDATA_LEN 0\nCDATA_HEX \nEND\n"
  ));
  const auto u2_ok_xao1 = al_bytes_concat(al_list(
    "XAO1 o_u2ok_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\n",
    "TEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \n",
    "CDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut 1\nEND\n"
  ));
  return xal_st_let_ok(
    xal_parse_xao1,
    "Self-test failed: XAO1 parse error in !unique test",
    o1(u1_xao1)(o2m(u2_miss_xao1), o2b(u2_badm_xao1), o2c(u2_clo_xao1), o2k(u2_ok_xao1)),
    xal_st_let_ok(
      xal_st_reencode,
      "Self-test failed: XAO7 round-trip error in !unique test",
      q1(o1)(q2m(o2m), q2b(o2b), q2c(o2c), q2k(o2k)),
      [&]() -> AlVal {
        const auto s1 = xal_serialize_xao1(q1);
        const auto err_m = xal_err_of(xal_link_xao_objects(al_list(q1, q2m), "/dev/null", int64_t{0}, int64_t{1}));
        const auto err_b = xal_err_of(xal_link_xao_objects(al_list(q1, q2b), "/dev/null", int64_t{0}, int64_t{1}));
        const auto err_c = xal_err_of(xal_link_xao_objects(al_list(q1, q2c), "/dev/null", int64_t{0}, int64_t{1}));
        const auto err_ok = xal_verify_uniq_links(xal_idx_list(al_list(q1, q2k), int64_t{0}, nullptr));
        if (al_string_find(s1, "UNIQ_EXPORT mut 1\n", int64_t{0}) < int64_t{0}) {
          return "Self-test failed: UNIQ_EXPORT missing from XAO1 serialization";
        } else if (!(al_equal(err_m, "Link error: cross-unit !unique contract mismatch for mut"))) {
          return al_cat("Self-test failed: missing UNIQ_CHECKED not caught: ", al_or(err_m, [&]() -> AlVal { return "nil"; }));
        } else if (!(al_equal(err_b, "Link error: cross-unit !unique contract mismatch for mut"))) {
          return al_cat("Self-test failed: mismatched UNIQ_CHECKED not caught: ", al_or(err_b, [&]() -> AlVal { return "nil"; }));
        } else if (!(al_equal(err_c, "Link error: !unique function mut cannot escape as closure across .xao2"))) {
          return al_cat("Self-test failed: cross-unit closure escape not caught: ", al_or(err_c, [&]() -> AlVal { return "nil"; }));
        } else if (al_truthy(err_ok)) {
          return al_cat("Self-test failed: valid UNIQ_CHECKED rejected: ", err_ok);
        } else {
          const auto s_uq = xal_scan_sigs("(defun f ((v (!unique vec)) (w !map)) v)");
          const auto u_map = al_at_c<8>(s_uq);
          const auto s_mr = xal_scan_summary(
            "(module M (def helper () 2))\n(def main () (helper))\n",
            int64_t{52},
            int64_t{1},
            "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
          );
          const auto cbin = al_at_c<5>(s_mr);
          if (!(al_get(u_map, "f") == int64_t{3})) {
            return al_cat("Self-test failed: (!unique vec) + !map umask expected 3, got ", al_str(al_get(u_map, "f")));
          } else if (al_string_find(cbin, al_cat(al_bytes_u32(int64_t{6}), "helper"), int64_t{0}) < int64_t{0}) {
            return "Self-test failed: mod-raw hid top-level external helper";
          } else if (!(al_truthy(xal_may_have_defmacro_p("(defmacro foo (x) x)")))) {
            return "Self-test failed: defmacro detector missed (defmacro ...)";
          } else if (!(al_truthy(xal_may_have_defmacro_p("(DEFMACRO foo (x) x)")))) {
            return "Self-test failed: defmacro detector missed uppercase DEFMACRO";
          } else if (al_truthy(xal_may_have_defmacro_p("; defmacro in comment\n\"defmacro in string\"\n(def my-defmacro-fn (x) x)"))) {
            return "Self-test failed: defmacro detector false positive";
          } else if (!(al_truthy(xal_may_have_defmacro_p("(|defmacro| foo (x) x)")))) {
            return "Self-test failed: defmacro detector missed |defmacro|";
          } else if (!(al_truthy(xal_may_have_defmacro_p("(|de\\fmacro| foo (x) x)")))) {
            return "Self-test failed: defmacro detector missed |de\\fmacro|";
          } else if (!(al_truthy(xal_may_have_defmacro_p("|a\"b|(defmacro foo (x) x)")))) {
            return "Self-test failed: defmacro detector broke on quote inside |...|";
          } else if (!(al_truthy(xal_may_have_defmacro_p("|a;b|(defmacro foo (x) x)")))) {
            return "Self-test failed: defmacro detector broke on semicolon inside |...|";
          } else if (al_truthy(xal_may_have_defmacro_p("(def |f| () 1e999)\n(def |a\\|defmacro| () 1)"))) {
            return "Self-test failed: defmacro detector false positive on |...|";
          } else {
            return xal_st_dollar_u_checks();
          }
        }
      }()
    )
  );
}

/// Verify functions literally named '*$u' cannot bypass cross-unit !unique or capability verification.
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_dollar_u_checks() {
  return xal_st_let_ok(
    xal_st_cap_roundtrip,
    "Self-test failed: XAO round-trip error in $u-suffix security test",
    (qu1("XAO1 o_du1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:mut$u 0\nTEXT_DEF xfn:mut$u$u 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUNIQ_EXPORT mut$u 1\nEND\n"))(qu2m("XAO1 o_du2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), qu2u("XAO1 o_du2u_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), qu2c("XAO1 o_du2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), qu2k("XAO1 o_du2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:mut$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nUNIQ_CHECKED mut$u 1\nEND\n"), qc1("XAO1 o_dc1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:evil$u 0\nTEXT_DEF xfn:evil$u$u 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT evil$u 17\nEND\n"), qc2m("XAO1 o_dc2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), qc2u("XAO1 o_dc2u_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), qc2c("XAO1 o_dc2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED evil$u$u 17\nEND\n"), qc2k("XAO1 o_dc2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:evil$u\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED evil$u 17\nEND\n")),
    [&]() -> AlVal {
      const auto um = xal_verify_uniq_links(xal_idx_list(al_list(qu1, qu2m), int64_t{0}, nullptr));
      const auto uu = xal_verify_uniq_links(xal_idx_list(al_list(qu1, qu2u), int64_t{0}, nullptr));
      const auto uc = xal_verify_uniq_links(xal_idx_list(al_list(qu1, qu2c), int64_t{0}, nullptr));
      const auto uk = xal_verify_uniq_links(xal_idx_list(al_list(qu1, qu2k), int64_t{0}, nullptr));
      const auto cm = xal_verify_cap_links(xal_idx_list(al_list(qc1, qc2m), int64_t{0}, nullptr));
      const auto cu = xal_verify_cap_links(xal_idx_list(al_list(qc1, qc2u), int64_t{0}, nullptr));
      const auto cc = xal_verify_cap_links(xal_idx_list(al_list(qc1, qc2c), int64_t{0}, nullptr));
      const auto ck = xal_verify_cap_links(xal_idx_list(al_list(qc1, qc2k), int64_t{0}, nullptr));
      if (!(al_equal(um, "Link error: cross-unit !unique contract mismatch for mut$u"))) {
        return al_cat("Self-test failed: *$u checked uniq bypass not caught: ", al_or(um, [&]() -> AlVal { return "nil"; }));
      } else if (!(al_equal(uu, "Link error: cross-unit !unique contract mismatch for mut$u"))) {
        return al_cat("Self-test failed: *$u unchecked uniq bypass not caught: ", al_or(uu, [&]() -> AlVal { return "nil"; }));
      } else if (!(al_equal(uc, "Link error: !unique function mut$u cannot escape as closure across .xao2"))) {
        return al_cat("Self-test failed: *$u closure uniq bypass not caught: ", al_or(uc, [&]() -> AlVal { return "nil"; }));
      } else if (al_truthy(uk)) {
        return al_cat("Self-test failed: valid *$u UNIQ_CHECKED rejected: ", uk);
      } else if (!(al_equal(cm, "Link error: cross-unit capability mismatch for evil$u"))) {
        return al_cat("Self-test failed: *$u checked cap bypass not caught: ", al_or(cm, [&]() -> AlVal { return "nil"; }));
      } else if (!(al_equal(cu, "Link error: cross-unit capability mismatch for evil$u"))) {
        return al_cat("Self-test failed: *$u unchecked cap bypass not caught: ", al_or(cu, [&]() -> AlVal { return "nil"; }));
      } else if (!(al_equal(cc, "Link error: effectful function evil$u cannot escape as closure across .xao2 without !dyn"))) {
        return al_cat("Self-test failed: *$u closure cap bypass not caught: ", al_or(cc, [&]() -> AlVal { return "nil"; }));
      } else if (al_truthy(ck)) {
        return al_cat("Self-test failed: valid *$u CAP_CHECKED rejected: ", ck);
      } else {
        return nullptr;
      }
    }()
  );
}

/// Self-test predicate: true when an expected diagnostic is missing (nil) or does not mention needle.
// local
[[nodiscard]] bool xal_st_lacks_p(auto s, std::string needle) {
  return (al_is_null(s) || (al_string_find(s, needle, int64_t{0}) < int64_t{0}));
}

/// Self-test helper re-encoding a parsed XAO object as XAO7 and decoding it again: (values obj err).
// local
[[nodiscard]] AlVal xal_st_reencode(std::vector<AlVal> o) {
  return xal_decode_xao2(xal_encode_xao2(o));
}

/// Self-test helper round-tripping an XAO1 snippet through XAO1 parse, XAO7 encode, and XAO7 decode.
[[nodiscard]] std::tuple<AlVal, AlVal> xal_st_cap_roundtrip(std::string raw) {
  const auto [o, pe] = xal_parse_xao1(raw);
  if (al_truthy(pe)) {
    return std::make_tuple(nullptr, pe);
  } else {
    const auto [q, de] = xal_decode_xao2(xal_encode_xao2(o));
    return std::make_tuple(q, de);
  }
}

/// Self-test suite verifying cross-unit CAP_EXPORT/CAP_CHECKED, EFF_ESCAPE, PURE_IND_CALL, and !dyn link rules.
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_cap_link_checks() {
  return xal_st_let_ok(
    xal_st_cap_roundtrip,
    "Self-test failed: XAO1/XAO7 round-trip error in cap test",
    (q1("XAO1 o_c1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:log1 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT log1 1\nEND\n"))(q2m("XAO1 o_c2m_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), q2b("XAO1 o_c2b_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 2\nEND\n"), q2c("XAO1 o_c2c_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 1\nEND\n"), q2cn("XAO1 o_c2cn_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), q2c2("XAO1 o_c2c2_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED log1 2\nEND\n"), q2k("XAO1 o_c2k_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED log1 1\nEND\n"), q2ck("XAO1 o_c2ck_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED log1 1\nEND\n"), qself("XAO1 o_cs_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF xfn:log1 0\nTEXT_REL32 3 xclo:log1\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT log1 1\nEFF_ESCAPE 1\nEND\n"), qpic("XAO1 o_cpic_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF _start 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nPURE_IND_CALL 1\nEND\n"), qd1("XAO1 o_cd1_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:dyn_fn 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT dyn_fn 256\nEND\n"), qd2b("XAO1 o_cd2b_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEND\n"), qd2t("XAO1 o_cd2t_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF _start 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_CHECKED dyn_fn 256\nEND\n"), qdsb("XAO1 o_cdsb_\nINIT NONE\nTEXT_LEN 7\nTEXT_HEX 488d0500000000\nTEXT_DEF xfn:dyn_fn 0\nTEXT_REL32 3 xclo:dyn_fn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT dyn_fn 256\nEND\n"), qu1("XAO1 o_cdu1_\nINIT NONE\nTEXT_LEN 5\nTEXT_HEX e800000000\nTEXT_DEF _start 0\nTEXT_REL32 1 xfn:apply-dyn\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nEFF_ESCAPE 1\nCAP_CHECKED apply-dyn 256\nEND\n"), qu2("XAO1 o_cdu2_\nINIT NONE\nTEXT_LEN 1\nTEXT_HEX c3\nTEXT_DEF xfn:apply-dyn 0\nGDATA_LEN 0\nGDATA_HEX \nCDATA_LEN 0\nCDATA_HEX \nCAP_EXPORT apply-dyn 256\nEND\n")),
    xal_st_cap_link_verdicts(
      q1,
      q2m,
      q2b,
      q2c,
      q2cn,
      q2c2,
      q2k,
      q2ck,
      qself,
      qpic,
      qd1,
      qd2b,
      qd2t,
      qdsb,
      qu1,
      qu2
    )
  );
}

/// Link-rule verdicts for the cap self-test objects: cross-unit references need the exact CAP_CHECKED mask, a closure
/// with neither CAP_CHECKED nor EFF_ESCAPE is an unaccounted escape, and same-unit closures are the compiler's call.
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_cap_link_verdicts(auto q1, auto q2m, auto q2b, auto q2c, auto q2cn, auto q2c2, auto q2k, auto q2ck, auto qself, auto qpic, auto qd1, auto qd2b, auto qd2t, auto qdsb, auto qu1, auto qu2) {
  const auto s1 = xal_serialize_xao1(q1);
  const auto s2ck = xal_serialize_xao1(q2ck);
  const auto spic = xal_serialize_xao1(qpic);
  if ((al_string_find(s1, "CAP_EXPORT log1 1\n", int64_t{0}) < int64_t{0}) ||
    (al_string_find(s2ck, "CAP_CHECKED log1 1\n", int64_t{0}) < int64_t{0}) ||
    (al_string_find(s2ck, "EFF_ESCAPE 1\n", int64_t{0}) < int64_t{0}) ||
    (al_string_find(spic, "PURE_IND_CALL 1\n", int64_t{0}) < int64_t{0})) {
    return "Self-test failed: cap directive missing from XAO1 serialization";
  } else {
    const auto err_m = xal_err_of(xal_link_xao_objects(al_list(q1, q2m), "/dev/null", int64_t{0}, int64_t{1}));
    const auto err_b = xal_err_of(xal_link_xao_objects(al_list(q1, q2b), "/dev/null", int64_t{0}, int64_t{1}));
    const auto err_c = xal_err_of(xal_link_xao_objects(al_list(q1, q2cn), "/dev/null", int64_t{0}, int64_t{1}));
    const auto err_c2 = xal_err_of(xal_link_xao_objects(al_list(q1, q2c2), "/dev/null", int64_t{0}, int64_t{1}));
    const auto err_pic = xal_err_of(xal_link_xao_objects(al_list(q2ck, qpic), "/dev/null", int64_t{0}, int64_t{1}));
    const auto err_dyn_esc = xal_err_of(xal_link_xao_objects(al_list(qd1, qd2b), "/dev/null", int64_t{0}, int64_t{1}));
    const auto err_ok = xal_verify_cap_links(xal_idx_list(al_list(q1, q2k), int64_t{0}, nullptr));
    const auto err_cok = xal_verify_cap_links(xal_idx_list(al_list(q1, q2ck), int64_t{0}, nullptr));
    const auto err_tok = xal_verify_cap_links(xal_idx_list(al_list(q1, q2c), int64_t{0}, nullptr));
    const auto err_sok = xal_verify_cap_links(xal_idx_list(al_list(qself), int64_t{0}, nullptr));
    const auto err_dyn_tok = xal_verify_cap_links(xal_idx_list(al_list(qd1, qd2t), int64_t{0}, nullptr));
    const auto err_dyn_self = xal_verify_cap_links(xal_idx_list(al_list(qdsb), int64_t{0}, nullptr));
    const auto err_dyn_ok = xal_verify_cap_links(xal_idx_list(al_list(qu1, qu2), int64_t{0}, nullptr));
    if (!(al_equal(err_m, "Link error: cross-unit capability mismatch for log1"))) {
      return al_cat("Self-test failed: missing CAP_CHECKED not caught: ", al_or(err_m, [&]() -> AlVal { return "nil"; }));
    } else if (!(al_equal(err_b, "Link error: cross-unit capability mismatch for log1"))) {
      return al_cat("Self-test failed: mismatched CAP_CHECKED not caught: ", al_or(err_b, [&]() -> AlVal { return "nil"; }));
    } else if (!(al_equal(err_c, "Link error: effectful function log1 cannot escape as closure across .xao2 without !dyn"))) {
      return al_cat("Self-test failed: unaccounted cap closure escape not caught: ", al_or(err_c, [&]() -> AlVal { return "nil"; }));
    } else if (!(al_equal(err_c2, "Link error: cross-unit capability mismatch for log1"))) {
      return al_cat("Self-test failed: cap closure escape CAP_CHECKED mismatch not caught: ", al_or(err_c2, [&]() -> AlVal { return "nil"; }));
    } else if (!(al_equal(err_pic, "Link error: cannot link pure dynamic closure call with escaping effectful closure"))) {
      return al_cat("Self-test failed: EFF_ESCAPE + PURE_IND_CALL not caught: ", al_or(err_pic, [&]() -> AlVal { return "nil"; }));
    } else if (xal_st_lacks_p(err_dyn_esc, "Link error")) {
      return al_cat("Self-test failed: unaccounted !dyn closure escape not caught: ", al_or(err_dyn_esc, [&]() -> AlVal { return "nil"; }));
    } else if (al_truthy(err_ok)) {
      return al_cat("Self-test failed: valid CAP_CHECKED rejected: ", err_ok);
    } else if (al_truthy(err_cok)) {
      return al_cat("Self-test failed: valid !dyn CAP_CHECKED closure rejected: ", err_cok);
    } else if (al_truthy(err_tok)) {
      return al_cat("Self-test failed: valid typed-effect/spawn closure (exact CAP_CHECKED, no EFF_ESCAPE) rejected: ", err_tok);
    } else if (al_truthy(err_sok)) {
      return al_cat("Self-test failed: valid same-unit !dyn closure rejected: ", err_sok);
    } else if (al_truthy(err_dyn_tok)) {
      return al_cat("Self-test failed: valid typed-effect !dyn(256) closure rejected: ", err_dyn_tok);
    } else if (al_truthy(err_dyn_self)) {
      return al_cat("Self-test failed: same-unit closure without EFF_ESCAPE rejected: ", err_dyn_self);
    } else if (al_truthy(err_dyn_ok)) {
      return al_cat("Self-test failed: valid EFF_ESCAPE + CAP_EXPORT !dyn(256) rejected: ", err_dyn_ok);
    } else {
      return nullptr;
    }
  }
}

/// Create a mode-0700 private temporary directory for linker self-tests, validating absolute TMPDIR and passing `--`.
// effects: !exec
[[nodiscard]] std::tuple<AlVal, AlVal> xal_mktemp_dir(std::string pfx) {
  const auto ex = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "PATH=/usr/bin:/bin; td=${TMPDIR:-/tmp}; case \"$td\" in /*) ;; *) td=/tmp;; esac; d=$(mktemp -d -- \"${td%/}/${1}.XXXXXX\") && chmod 700 \"$d\" && printf %s \"$d\"",
    "_",
    pfx
  ), "");
  const auto rc = al_head(ex);
  const auto out = al_head(al_tail(ex));
  if ((rc == int64_t{0}) && (al_len(out) > int64_t{0})) {
    const auto n = al_len(out);
    const auto clean = al_if((al_at(out, al_fx_sub(n, int64_t{1})) == int64_t{10}), [&]() { return al_sub(out, int64_t{0}, al_fx_sub(n, int64_t{1})); }, [&]() { return out; });
    return std::make_tuple(clean, nullptr);
  } else {
    return std::make_tuple(nullptr, "Failed to create private temporary directory");
  }
}

/// Recursively remove a temporary directory created during builds or self-tests.
// effects: !exec
[[nodiscard]] AlVal xal_rm_temp_dir(auto dir) {
  if (al_truthy(dir) && (al_len(dir) > int64_t{0})) {
    (void)(al_sys_exec(al_list("/bin/rm", "-rf", "--", dir), ""));
    return nullptr;
  } else {
    return nullptr;
  }
}

/// Reader parity: the dependency/signature scanner tokenizes |...|, strings and comments exactly like the compiler's reader.
/// Expected defuns come from builtin parse-lisp; the scanner must report the same (name . arity) set, keep scanning code
/// that follows tokens such as '|;| '|"| '|)|, and never leak comment/string/bar-token text into the symbol references.
/// Extract the expected public (name . arity) map from builtin parse-lisp output for reader-parity testing.
[[nodiscard]] XalIntmap xal_rc_expected_defs(std::vector<AlVal> forms, XalIntmap acc) {
  if (al_list_empty(forms)) {
    return acc;
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_equal(al_str(al_head(al_head(forms))), "def") &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_is_pair(al_tail(al_tail(al_head(forms))))) {
    const auto hdr = al_head(al_tail(al_head(forms)));
    const auto nm = [&]() -> AlVal {
      if (al_is_sym(hdr)) {
        return hdr;
      } else if (al_is_pair(hdr) && al_is_sym(al_head(hdr))) {
        return al_head(hdr);
      } else {
        return nullptr;
      }
    }();
    if (al_truthy(nm)) {
      return xal_rc_expected_defs(
        al_tail(forms),
        al_put(acc, al_str(nm), al_len(al_head(al_tail(al_tail(al_head(forms))))))
      );
    } else {
      return xal_rc_expected_defs(al_tail(forms), acc);
    }
  } else {
    return xal_rc_expected_defs(al_tail(forms), acc);
  }
}

/// Check that two defun arity maps agree on every key in ks.
[[nodiscard]] bool xal_rc_map_same(XalIntmap a, XalIntmap b, XalStrlist ks) {
  if (al_is_null(ks)) {
    return true;
  } else if (!(al_has(b, al_head(ks)) &&
    (al_map_get_or(a, al_head(ks), int64_t{-1}) == al_map_get_or(b, al_head(ks), int64_t{-2})))) {
    return false;
  } else {
    return xal_rc_map_same(a, b, al_tail(ks));
  }
}

/// Assert that xal-scan-sigs extracts the exact same public defun arities as builtin parse-lisp on a sample.
[[nodiscard]] AlVal xal_rc_check_text(std::string label, std::string txt) {
  const auto r = al_try_parse_lisp(txt);
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return al_cat(label, ": compiler reader rejects the sample: ", al_at_c<1>(r));
  } else {
    const auto want = xal_rc_expected_defs(al_at_c<1>(r), AlMap{});
    const auto sig = xal_scan_sigs(txt);
    const auto got = al_at_c<0>(sig);
    if ((al_len(want) == al_len(got)) && xal_rc_map_same(want, got, al_map_keys(want))) {
      return nullptr;
    } else {
      return al_cat(label, ": scanner defuns ", al_format_sexp(al_map_keys(got)), " differ from the compiler reader's ", al_format_sexp(al_map_keys(want)));
    }
  }
}

/// Locate tests/reader_corpus.aln relative to the current directory or parent directory.
// effects: !fs-ro
[[nodiscard]] AlVal xal_rc_corpus_path() {
  if (!al_is_null(al_sys_stat("tests/reader_corpus.aln"))) {
    return "tests/reader_corpus.aln";
  } else if (!al_is_null(al_sys_stat("../tests/reader_corpus.aln"))) {
    return "../tests/reader_corpus.aln";
  } else {
    return nullptr;
  }
}

/// Self-test checking signature-scanner parity with the compiler's reader on |...| escapes, strings, comments, and reader_corpus.aln.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xal_st_reader_parity() {
  const auto s1 = al_bytes_concat(al_list(
    "(def f1 (x) (+ x 1) '|;| (+ x 1000))\n",
    "(def |g h| (a b) '|\"| (zz a))\n",
    "(def f3 () '|)| (def-not 1))\n",
    "(def f4 (q) (ref-after |a b| |;| q))\n",
    "(def f5 () \"(def in-str (a) a) |\" ; (def in-comment () 1) |\n",
    "  (def |f 6| () 1))\n"
  ));
  const auto e1 = xal_rc_check_text("sample", s1);
  const auto sig1 = xal_scan_sigs(s1);
  const auto refs1 = al_at_c<3>(sig1);
  const auto e2 = [&]() -> AlVal {
    if (!(al_has(refs1, "zz") &&
      al_has(refs1, "def-not") &&
      al_has(refs1, "ref-after") &&
      al_has(refs1, "g h"))) {
      return "sample: code after |;| |\"| |)| tokens was not scanned as code";
    } else if (al_has(refs1, "in-str") || al_has(refs1, "in-comment") || al_has(refs1, "|g h|")) {
      return "sample: string/comment/bar-token text leaked into references";
    } else {
      return nullptr;
    }
  }();
  const auto cp = xal_rc_corpus_path();
  const auto e3 = al_if(al_is_null(cp), [&]() { return nullptr; }, [&]() { return xal_rc_check_text("corpus", al_read_file(cp)); });
  const auto sb_src = "#!/usr/bin/env alien-run ; (def in-shebang () 0) \"\n(def sb-f (x) (+ x 1))\n";
  const auto e4 = xal_rc_check_text("shebang", sb_src);
  const auto sb_refs = al_at_c<3>(xal_scan_sigs(sb_src));
  const auto e5 = al_if((al_has(sb_refs, "in-shebang") || al_has(sb_refs, "alien-run")), [&]() { return "shebang: shebang line text leaked into references"; }, [&]() { return nullptr; });
  const auto vec_src = "'#(def fake1 (x) x)\n#(def fake2 (x) x)\n(def real-v (x) (fake1 x))\n";
  const auto e6 = xal_rc_check_text("vec-lit-top", vec_src);
  const auto vt_sym = al_cat("a", al_bytes_byte(int64_t{11}), "b");
  const auto vt_src = al_cat("(def ", vt_sym, " ((x i64)) -> i64 (+ x 1))\n");
  const auto e7 = xal_rc_check_text("vt-sym", vt_src);
  const auto gen_src = "(def (gfn a) ((x a) (v (!vec a))) -> (!vec a) !io (print x) v)\n(def- (gpriv a) ((x a)) -> a x)\n";
  const auto e8 = xal_rc_check_text("generic-def", gen_src);
  const auto gsig = xal_scan_sigs(gen_src);
  const auto e9 = [&]() -> AlVal {
    if (!(al_map_get_or(al_at_c<8>(gsig), "gfn", int64_t{0}) == int64_t{2})) {
      return "generic-def: (!vec a) uniqueness mask missing";
    } else if (!(al_map_get_or(al_at_c<9>(gsig), "gfn", int64_t{0}) == int64_t{1})) {
      return "generic-def: !io capability mask missing";
    } else if (!(al_equal(xal_dup_defs_for_src(gen_src), al_list(al_cons("gfn", true), al_cons("gpriv", nullptr))))) {
      return "generic-def: xal-dup-defs-for-src missed generic headers";
    } else {
      return nullptr;
    }
  }();
  return al_or(
    e1,
    [&]() -> AlVal {
      return al_or(
        e2,
        [&]() -> AlVal {
          return al_or(
            e3,
            [&]() -> AlVal {
              return al_or(
                e4,
                [&]() -> AlVal {
                  return al_or(
                    e5,
                    [&]() -> AlVal {
                      return al_or(
                        e6,
                        [&]() -> AlVal {
                          return al_or(e7, [&]() -> AlVal { return al_or(e8, [&]() -> AlVal { return e9; }); });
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

/// Execute the full XAO1/XAO7/ELF64 linker self-test, linking and running a synthetic x86-64 binary expecting exit code 42.
// effects: (!fs !exec !actors !try)
[[nodiscard]] AlVal xal_run_self_test() {
  return xal_let_chain(
    nullptr,
    fail_if(xal_run_self_test_sigs())(fail_if(xal_st_uniq_link_checks()), fail_if(xal_st_cap_link_checks()), fail_if(xal_st_t18c_borrow_checks()), fail_if(xal_run_self_test_t21()), fail_if(xal_run_self_test_t21a()), rt_text(
      xal_bytes_of(
        sexp(
          int64_t{232},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{232},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{72},
          int64_t{137},
          int64_t{199},
          int64_t{184},
          int64_t{60},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{15},
          int64_t{5}
        )
      )
    ), rt_cdata(al_bytes_concat(al_list(al_bytes_u64(int64_t{10}), al_bytes_u64(int64_t{0})))), mock_rt(
      xal_build_obj(
        "_runtime",
        nullptr,
        true,
        rt_text,
        al_list(al_cons("_start", int64_t{0})),
        al_list(
          al_cons(int64_t{1}, "xa_init_program"),
          al_cons(int64_t{6}, "obj2_get_exit_code")
        ),
        "",
        nullptr,
        "",
        nullptr,
        rt_cdata,
        al_list(al_cons("rt_magic", int64_t{0}), al_cons("rt_ptr_to_obj2", int64_t{8})),
        al_list(al_cons(int64_t{8}, "obj2_cval")),
        nullptr
      )
    ), mock_obj2(xal_self_test_build_obj2()), wire_rt(xal_serialize_xao1(mock_rt)), wire_obj2(xal_serialize_xao1(mock_obj2)), fail_when(
      (al_string_find(wire_rt, "MDATA_", int64_t{0}) >= int64_t{0}),
      "Self-test failed: empty MDATA should be omitted in XAO1"
    ), fail_when(
      ((al_string_find(wire_obj2, "MDATA_LEN 8\n", int64_t{0}) < int64_t{0}) ||
        (al_string_find(wire_obj2, "MDATA_DEF xm_mut_accum 0\n", int64_t{0}) < int64_t{0})),
      "Self-test failed: MDATA directives missing from XAO1"
    ), [&]() -> AlVal {
      const auto [p_rt, e1] = xal_parse_xao1(wire_rt);
      return nullptr;
    }(), fail_when(e1, al_cat("Self-test XAO1 parse rt: ", e1)), [&]() -> AlVal {
      const auto [p_obj2, e2] = xal_parse_xao1(wire_obj2);
      return nullptr;
    }(), fail_when(e2, al_cat("Self-test XAO1 parse obj2: ", e2)), fail_when(
      al_or((!al_truthy(al_at_c<2>(p_rt))), [&]() -> AlVal { return al_at_c<2>(p_obj2); }),
      "Self-test failed: runtime detection mismatch"
    ), [&]() -> AlVal {
      const auto [q_rt, e3] = xal_decode_xao2(xal_encode_xao2(p_rt));
      return nullptr;
    }(), fail_when(e3, al_cat("Self-test XAO2 rt: ", e3)), [&]() -> AlVal {
      const auto [q_obj2, e4] = xal_decode_xao2(xal_encode_xao2(p_obj2));
      return nullptr;
    }(), fail_when(e4, al_cat("Self-test XAO2 obj2: ", e4)), bind_ok(td(td_err), xal_mktemp_dir("xa_xao_selftest")), elf_path(xal_path_join(td, "selftest_elf")), [&]() -> AlVal {
      const auto [stats, lerr] = xal_link_xao_objects(al_list(q_rt, q_obj2), elf_path, int64_t{180224}, int64_t{2});
      return nullptr;
    }()),
    [&]() -> AlVal {
      if (al_truthy(lerr)) {
        (void)(xal_rm_temp_dir(td));
        return al_values(nullptr, al_cat("Self-test link: ", lerr));
      } else {
        const auto st = al_sys_stat(elf_path);
        const auto is_exec = al_and(
          st,
          [&]() -> AlVal {
            return (!((al_nth(int64_t{2}, st) & int64_t{64}) == int64_t{0}));
          }
        );
        const auto exres = al_sys_exec(al_list(elf_path), "");
        const auto rc = al_head(exres);
        (void)(xal_rm_temp_dir(td));
        if (!al_truthy(is_exec)) {
          return al_values(nullptr, "Self-test failed: output ELF64 not executable");
        } else if (!(rc == int64_t{42})) {
          return al_values(nullptr, al_cat("Self-test ELF64 exited with ", al_str(rc), ", expected 42"));
        } else {
          return al_values(stats, nullptr);
        }
      }
    }()
  );
}

/// Packs symbol names as an XAO2 global definition table (`[u32 off, u32 slen, sym]*`, every offset 0).
[[nodiscard]] std::string xal_st_defs_bin(XalStrlist syms, XalStrlist acc) {
  if (al_is_null(syms)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xal_st_defs_bin(
      al_tail(syms),
      al_cons(al_head(syms), al_cons(al_bytes_u32(al_len(al_head(syms))), al_cons(al_bytes_u32(int64_t{0}), acc)))
    );
  }
}

/// A minimal user XaoObject for `xal-check-dup-syms`: global text defs and CAP_EXPORT masks.
[[nodiscard]] std::vector<AlVal> xal_st_dup_obj(std::string obj_id, XalStrlist syms, XalIntmap cexp) {
  return std::vector<AlVal>{
    obj_id,
    nullptr,
    nullptr,
    "",
    "",
    "",
    "",
    xal_st_defs_bin(syms, nullptr),
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    "",
    xal_pack_u64_map(cexp),
    "",
    nullptr,
    nullptr,
  };
}

/// Wave-T14 linker checks: `__xa_tgen_meta` validation (a well-formed record and the retry marker accepted; a header
/// naming another function, an unconstrained header, a forged link list crossing modules, a private top-level link,
/// an out-of-range capability mask, a stub of the wrong arity or with `&rest`, a reserved `__xat_` name and a dotted
/// entry rejected) and template-instance COMDAT folding (two units defining one `__xat_` instance with equal exports
/// fold, unequal exports or a duplicate ordinary symbol fail the link).
[[nodiscard]] std::optional<std::string> xal_run_self_test_t14_tgen() {
  const auto def_ok = "(defun (m/sort (a m/ord)) ((xs (list a))) -> (list a) (m/count xs 0))";
  const auto stub_ok = "(defun (m/count a) ((xs (list a)) (n i64)) -> i64 nil)";
  const auto link_ok = al_cat("((\"m/count\" 2 0 0 nil ", stub_ok, "))");
  const auto rec_ok = al_cat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ", link_ok, " (\"length\"))");
  const auto rec_caps = al_cat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"m/count\" 2 1152921504606846975 1 nil (defun (m/count a) ((xs (list a)) (n i64)) -> i64 !io nil))) ())");
  const auto none_ok = "(__xa_tgen_none \"m/sort\" \"it calls m/x\")";
  const auto bad = al_list(
    al_cat("(__xa_tgen_meta \"m/other\" t ", def_ok, " ", link_ok, " ())"),
    al_cat("(__xa_tgen_meta \"m/sort\" t (defun (m/sort a) ((xs (list a))) -> (list a) xs) ", link_ok, " ())"),
    al_cat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"q/count\" 2 0 0 nil (defun (q/count a) ((xs (list a)) (n i64)) nil))) ())"),
    "(__xa_tgen_meta \"sort\" t (defun (sort (a ord)) ((xs (list a))) (cnt xs)) ((\"cnt\" 1 0 0 nil (defun cnt (xs) nil))) ())",
    al_cat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"m/count\" 2 0 4096 nil ", stub_ok, ")) ())"),
    al_cat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"m/count\" 3 0 0 nil ", stub_ok, ")) ())"),
    al_cat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"m/count\" 1 0 0 nil (defun m/count (&rest xs) nil))) ())"),
    "(__xa_tgen_meta \"m/s__xat_i64\" t (defun (m/s__xat_i64 (a m/ord)) ((x a)) x) nil ())",
    al_cat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"m/count\" 2 0 0 nil . ", stub_ok, ")) ())"),
    al_cat("(__xa_tgen_meta \"m/sort\" maybe ", def_ok, " ", link_ok, " ())"),
    al_cat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ", link_ok, ")"),
    al_cat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ", link_ok, " (5))"),
    al_cat("(__xa_tgen_meta \"m/sort\" t (defun (m/sort (a m/ord)) ((xs (list a))) -> i64) ", link_ok, " ())"),
    al_cat("(__XA_TGEN_META \"m/sort\" t ", def_ok, " ", link_ok, " ())"),
    al_cat("(__xa_tgen_meta \"m/sort\" t ", def_ok, " ((\"m/count\" 2 0 0 nil (defun (m/count a) ((xs (list a)) (n i64)) -> i64 nil 7))) ())"),
    "(__xa_tgen_none \"m/sort\" \"\")",
    "(__XA_TGEN_RETRY)"
  );
  const auto inst = "xfn:m/sort__xat_i64";
  const auto gid = al_put(al_put(AlMap{}, "m/sort__xat_i64", int64_t{1}), "__xat_gid:m/sort__xat_i64", int64_t{77});
  const auto o1 = xal_st_dup_obj("o11111111_", al_list(inst, "xfn:m/a"), gid);
  const auto o2 = xal_st_dup_obj("o22222222_", al_list(inst, "xfn:m/b"), gid);
  const auto o3 = xal_st_dup_obj("o33333333_", al_list(inst), AlMap{});
  const auto o4 = xal_st_dup_obj("o44444444_", al_list("xfn:m/a"), AlMap{});
  const auto o5 = xal_st_dup_obj(
    "o55555555_",
    al_list(inst),
    al_put(gid, "__xat_gid:m/sort__xat_i64", int64_t{78})
  );
  const auto o6 = xal_st_dup_obj(
    "o66666666_",
    al_list(inst),
    al_put(AlMap{}, "m/sort__xat_i64", int64_t{1})
  );
  const auto clo = "xclo:m/sort__xat_str";
  const auto o7 = xal_st_dup_obj(
    "o77777777_",
    al_list(clo),
    al_put(AlMap{}, "__xat_gid:m/sort__xat_str", int64_t{5})
  );
  const auto o8 = xal_st_dup_obj(
    "o88888888_",
    al_list(clo),
    al_put(AlMap{}, "__xat_gid:m/sort__xat_str", int64_t{6})
  );
  if (!(al_truthy(xal_xif_valid_meta_p(rec_ok)) &&
    al_truthy(xal_xif_valid_meta_p(rec_caps)) &&
    al_truthy(xal_xif_valid_meta_p(none_ok)) &&
    al_truthy(xal_xif_valid_meta_p("(__xa_tgen_retry)")))) {
    return "Self-test failed: XIF1 rejected a well-formed __xa_tgen_meta / __xa_tgen_none record or the retry marker";
  } else if (xal_st_any_valid_meta_p(bad)) {
    return "Self-test failed: XIF1 accepted a malformed or forged Wave-T14 record";
  } else if (al_truthy(xal_xif_valid_meta_p("(__xa_tgen_retry 1)"))) {
    return "Self-test failed: XIF1 accepted a malformed __xa_tgen_retry marker";
  } else if (!(al_is_null(xal_check_dup_syms(al_list(al_cons(int64_t{0}, o1), al_cons(int64_t{1}, o2)))))) {
    return "Self-test failed: equal template instances in two units were not folded";
  } else if (!(xal_st_has_p(
    xal_check_dup_syms(al_list(al_cons(int64_t{0}, o1), al_cons(int64_t{1}, o3))),
    "different capability"
  ))) {
    return "Self-test failed: template instances with different exports were folded";
  } else if (!(xal_st_has_p(
    xal_check_dup_syms(al_list(al_cons(int64_t{0}, o1), al_cons(int64_t{1}, o4))),
    "is defined by both units"
  ))) {
    return "Self-test failed: an ordinary symbol defined by two units was accepted";
  } else if (!(xal_st_has_p(
    xal_check_dup_syms(al_list(al_cons(int64_t{0}, o1), al_cons(int64_t{1}, o5))),
    "differs between"
  ))) {
    return "Self-test failed: generated instances with different body identities were folded (t15c_comdat_assoc_mismatch_rej)";
  } else if (!(xal_st_has_p(
    xal_check_dup_syms(al_list(al_cons(int64_t{0}, o1), al_cons(int64_t{1}, o6))),
    "differs between"
  ))) {
    return "Self-test failed: a generated instance without a body identity was folded";
  } else if (!(xal_st_has_p(
    xal_check_dup_syms(al_list(al_cons(int64_t{0}, o7), al_cons(int64_t{1}, o8))),
    "differs between"
  ))) {
    return "Self-test failed: generated closures with different body identities were folded (t15c_comdat_closure_mismatch_rej)";
  } else if (!(al_truthy(xal_comdat_sym_p(inst)) &&
    al_truthy(xal_comdat_sym_p("xclo:m/sort__xat_str")) &&
    (!al_truthy(xal_comdat_sym_p("xfn:m/sort"))) &&
    (!al_truthy(xal_comdat_sym_p("xa_top_x__xat_i64"))))) {
    return "Self-test failed: COMDAT symbol classification";
  } else if (!((xal_stub_cap_mask(al_head(al_parse_lisp("(defun f (x) -> i64 (!io !fs-ro) nil)"))) == int64_t{3}) &&
    (xal_stub_cap_mask(al_head(al_parse_lisp("(defun __xat_impl_a_b_c (x) -> i64 nil)"))) == int64_t{0}))) {
    return "Self-test failed: S-stub capability mask";
  } else {
    return std::nullopt;
  }
}

/// True when some metadata text of a list passes `xal-xif-valid-meta-p`.
[[nodiscard]] bool xal_st_any_valid_meta_p(XalStrlist ms) {
  if (al_is_null(ms)) {
    return false;
  } else if (al_truthy(xal_xif_valid_meta_p(al_head(ms)))) {
    return true;
  } else {
    return xal_st_any_valid_meta_p(al_tail(ms));
  }
}

/// True when `s` is a string containing `needle`.
[[nodiscard]] bool xal_st_has_p(auto s, std::string needle) {
  return (al_is_str(s) && (al_string_find(s, needle, int64_t{0}) >= int64_t{0}));
}

/// The Wave-T14 library unit of the cross-unit checks: module `t14lib` with a trait, two impls, a public constrained
/// generic whose closure holds private templates (`sort-loop`, `insert-ord`) and private linked functions (the
/// unconstrained generic `count-up`, the effectful `say`), and a public non-template helper.
[[nodiscard]] std::string xal_st_t14_lib() {
  return al_cat("(module t14lib (export Ord cmp sort-ord show-max describe)\n", "  (trait (Ord a) (cmp ((x a) (y a)) -> i64))\n", "  (impl (Ord i64) (def cmp ((x i64) (y i64)) -> i64 (cond ((< x y) -1) ((> x y) 1) (t 0))))\n", "  (impl (Ord str) (def cmp ((x str) (y str)) -> i64 (cond ((< (len x) (len y)) -1) ((> (len x) (len y)) 1) (t 0))))\n", "  (def- (insert-ord (a Ord)) ((x a) (ys (list a))) -> (list a)\n", "    (cond ((null ys) (list x)) ((<= (cmp x (car ys)) 0) (cons x ys)) (t (cons (car ys) (insert-ord x (cdr ys))))))\n", "  (def- (count-up a) ((xs (list a)) (n i64)) -> i64 (if (null xs) n (count-up (cdr xs) (+ n 1))))\n", "  (def- (sort-loop (a Ord)) ((xs (list a)) (acc (list a))) -> (list a)\n", "    (if (null xs) acc (sort-loop (cdr xs) (insert-ord (car xs) acc))))\n", "  (def (sort-ord (a Ord)) ((xs (list a))) -> (list a) (if (< (count-up xs 0) 2) xs (sort-loop xs nil)))\n", "  (def- (say a) ((x a)) -> a !io (progn (if nil (print x) nil) x))\n", "  (def (show-max (a Ord)) ((x a) (y a)) -> a !io (say (if (>= (cmp x y) 0) x y)))\n", "  (def describe ((n i64)) -> str (cat \"n=\" (str n))))\n");
}

/// Wave-T14 across real units on `targets`: three units instantiate one library's constrained generic (two of them at
/// the same `i64` specializations, the effectful `show-max` included, folded at link, and one at a struct its own impl
/// declares), and every soundness
/// guard fails closed: a caller naming a private template or private linked function, redefining a linked name,
/// instantiating without an impl, calling an effectful instance from a pure function, or a unit redefining a
/// sibling module's public symbol.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] AlVal xal_st_xif_t14_cross_unit(std::string comp, std::string qemu) {
  const auto lib = xal_st_t14_lib();
  const auto tgts = sexp("x86_64-linux", "aarch64-linux");
  const auto imp = "(import t14lib :as a)\n";
  return al_or(
    xal_st_xif_build_on(
      comp,
      "t14 cross-unit constrained generic (3 callers, folded i64 instance, caller-local impl)",
      al_list(
        lib,
        al_cat(imp, "(def main () -> list !io (list (a/sort-ord (list 3 1 2)) (c-run) (d-run) (a/show-max 4 9)))\n"),
        al_cat(imp, "(def c-run () -> list !io (list (a/sort-ord (list 9 4)) (a/sort-ord (list \"bb\" \"a\")) (a/describe 7) (a/show-max 2 5)))\n"),
        al_cat(imp, "(struct MyRec (k i64) (tag str))\n", "(impl (a/Ord MyRec) (def cmp ((x MyRec) (y MyRec)) -> i64 (- (MyRec-k x) (MyRec-k y))))\n", "(def- tags ((rs (list MyRec)) (acc (list str))) -> (list str)\n", "  (if (null rs) (reverse acc) (tags (cdr rs) (cons (MyRec-tag (car rs)) acc))))\n", "(def d-run () -> (list str) (tags (a/sort-ord (list (make-MyRec 3 \"c\") (make-MyRec 1 \"a\") (make-MyRec 2 \"b\"))) nil))\n")
      ),
      "((1 2 3) ((4 9) (\"a\" \"bb\") \"n=7\" 5) (\"a\" \"b\" \"c\") 9)",
      nullptr,
      tgts,
      qemu
    ),
    [&]() -> AlVal {
      return al_or(
        xal_st_xif_build(
          comp,
          "t14 private template named by a caller",
          al_list(lib, "(def main () -> list (t14lib/insert-ord 1 (t14lib/sort-ord (list 2))))\n"),
          "is private to the separately compiled unit",
          true
        ),
        [&]() -> AlVal {
          return al_or(
            xal_st_xif_build(
              comp,
              "t14 private linked function named by a caller",
              al_list(
                lib,
                "(def main () -> i64 (+ (t14lib/count-up (list 1) 0) (len (t14lib/sort-ord (list 2 1)))))\n"
              ),
              "is private to the separately compiled unit",
              true
            ),
            [&]() -> AlVal {
              return al_or(
                xal_st_xif_build(
                  comp,
                  "t14 caller redefining a linked name",
                  al_list(
                    lib,
                    "(defun t14lib/count-up (xs n) 99)\n(def main () -> list (t14lib/sort-ord (list 2 1)))\n"
                  ),
                  "which a constrained generic of a separately compiled unit calls",
                  true
                ),
                [&]() -> AlVal {
                  return al_or(
                    xal_st_xif_build(
                      comp,
                      "t14 instantiation without an impl",
                      al_list(
                        lib,
                        al_cat(imp, "(def main () -> list (a/sort-ord (list (quote x) (quote y))))\n")
                      ),
                      "does not implement trait",
                      true
                    ),
                    [&]() -> AlVal {
                      return al_or(
                        xal_st_xif_build(
                          comp,
                          "t14 effectful instance in a pure caller",
                          al_list(lib, al_cat(imp, "(def main () -> i64 (a/show-max 3 8))\n")),
                          "requires !io",
                          true
                        ),
                        [&]() -> AlVal {
                          return xal_st_xif_build(
                            comp,
                            "t14 unit redefining a sibling module's public symbol",
                            al_list(
                              lib,
                              "(def t14lib/describe ((n i64)) -> str \"forged\")\n(def main () -> str (t14lib/describe 1))\n"
                            ),
                            "is defined by both units",
                            true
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

/// Build a minimal synthetic ELF64 with RW `PT_LOAD`, `.shstrtab`, and optional `.bss` `Elf64_Shdr` for self-testing.
// local
[[nodiscard]] std::string xal_st_synth_dbg_elf(bool with_bss, int64_t ei_class, int64_t ei_data, int64_t bss_addr) {
  const auto shnum = (with_bss ? int64_t{3} : int64_t{2});
  const auto shstrndx = (with_bss ? int64_t{2} : int64_t{1});
  const auto ehdr = al_bytes_concat(al_list(
    al_bytes_byte(int64_t{127}),
    "ELF",
    al_bytes_byte(ei_class),
    al_bytes_byte(ei_data),
    xal_zeros(int64_t{34}),
    al_bytes_u64(int64_t{192}),
    xal_zeros(int64_t{10}),
    al_bytes_byte(int64_t{64}),
    al_bytes_byte(int64_t{0}),
    al_bytes_byte(shnum),
    al_bytes_byte(int64_t{0}),
    al_bytes_byte(shstrndx),
    al_bytes_byte(int64_t{0})
  ));
  const auto ph_rx = xal_zeros(int64_t{56});
  const auto ph_rw = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{1}),
    al_bytes_u32(int64_t{6}),
    al_bytes_u64(int64_t{0}),
    al_bytes_u64(int64_t{4194304}),
    al_bytes_u64(int64_t{4194304}),
    al_bytes_u64(int64_t{4096}),
    al_bytes_u64(int64_t{184320}),
    al_bytes_u64(int64_t{4096})
  ));
  const auto shstr = al_bytes_concat(al_list(
    al_bytes_byte(int64_t{0}),
    ".bss",
    al_bytes_byte(int64_t{0}),
    ".shstrtab",
    al_bytes_byte(int64_t{0})
  ));
  const auto sh_null = xal_zeros(int64_t{64});
  const auto sh_bss = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{1}),
    al_bytes_u32(int64_t{8}),
    al_bytes_u64(int64_t{3}),
    al_bytes_u64(bss_addr),
    al_bytes_u64(int64_t{4096}),
    al_bytes_u64(int64_t{180224}),
    xal_zeros(int64_t{24})
  ));
  const auto sh_str = al_bytes_concat(al_list(
    al_bytes_u32(int64_t{6}),
    al_bytes_u32(int64_t{3}),
    al_bytes_u64(int64_t{0}),
    al_bytes_u64(int64_t{0}),
    al_bytes_u64(int64_t{176}),
    al_bytes_u64(int64_t{16}),
    xal_zeros(int64_t{24})
  ));
  if (with_bss) {
    return al_bytes_concat(al_list(ehdr, ph_rx, ph_rw, shstr, sh_null, sh_bss, sh_str));
  } else {
    return al_bytes_concat(al_list(ehdr, ph_rx, ph_rw, shstr, sh_null, sh_str));
  }
}

/// Rewrite `p_vaddr`, `p_memsz`, `.bss` `sh_addr`, and `.bss` `sh_size` in a synthetic ELF64 fixture.
// local
[[nodiscard]] std::string xal_st_patch_elf_ranges(std::string bs, int64_t pv, int64_t pm, int64_t sa, int64_t ss) {
  return al_bytes_concat(al_list(
    al_sub(bs, int64_t{0}, int64_t{136}),
    al_bytes_u64(pv),
    al_sub(bs, int64_t{144}, int64_t{160}),
    al_bytes_u64(pm),
    al_sub(bs, int64_t{168}, int64_t{272}),
    al_bytes_u64(sa),
    al_sub(bs, int64_t{280}, int64_t{288}),
    al_bytes_u64(ss),
    al_sub(bs, int64_t{296}, al_len(bs))
  ));
}

/// Verify `-g` / `--debug-prefix-map` CLI parity across all 6 targets, non-Linux `--acr` rejection, and ELF64 `.bss` shdr sync.
// effects: !try
[[nodiscard]] std::optional<std::string> xal_st_dbg_parity() {
  const auto ok_mac = xal_err_of(
    xal_parse_cli(
      sexp(
        "--target",
        "aarch64-apple-darwin",
        "-g",
        "--debug-prefix-map",
        "/a=/b",
        "--debug-prefix-map",
        "/c=/d"
      ),
      xal_default_cli_opts()
    )
  );
  const auto ok_ios = xal_err_of(
    xal_parse_cli(
      sexp("--target", "aarch64-apple-ios", "-g", "--debug-prefix-map", "/a=/b"),
      xal_default_cli_opts()
    )
  );
  const auto ok_sim = xal_err_of(xal_parse_cli(sexp("--target", "aarch64-apple-ios-sim", "-g"), xal_default_cli_opts()));
  const auto ok_win = xal_err_of(
    xal_parse_cli(
      sexp("--target", "x86_64-pc-windows-msvc", "-g", "--debug-prefix-map", "/x=/y"),
      xal_default_cli_opts()
    )
  );
  const auto ok_acr_lin = xal_err_of(xal_parse_cli(sexp("--target", "x86_64-linux", "--acr", "-g"), xal_default_cli_opts()));
  const auto ok_acr_a64 = xal_err_of(
    xal_parse_cli(
      sexp("--target", "aarch64-linux", "--acr-coop", "-g"),
      xal_default_cli_opts()
    )
  );
  const auto bad_map = xal_err_of(
    xal_parse_cli(
      sexp("--target", "aarch64-apple-darwin", "--debug-prefix-map", "/a=/b"),
      xal_default_cli_opts()
    )
  );
  const auto bad_acr_mac = xal_err_of(
    xal_parse_cli(
      sexp("--target", "aarch64-apple-darwin", "--acr-coop", "-g"),
      xal_default_cli_opts()
    )
  );
  const auto bad_acr_ios = xal_err_of(
    xal_parse_cli(
      sexp("--target", "aarch64-apple-ios", "--acr", "-g"),
      xal_default_cli_opts()
    )
  );
  const auto bad_acr_win = xal_err_of(
    xal_parse_cli(
      sexp("--target", "x86_64-pc-windows-msvc", "--acr", "-g"),
      xal_default_cli_opts()
    )
  );
  const auto mopts = [&]() -> AlVal {
    const auto [o, _e] = xal_parse_cli(
      sexp(
        "--target",
        "aarch64-apple-darwin",
        "-g",
        "--debug-prefix-map",
        "/a=/b",
        "--debug-prefix-map",
        "/c=/d"
      ),
      xal_default_cli_opts()
    );
    return o;
  }();
  const auto dflags = al_if(al_truthy(mopts), [&]() { return xal_dbg_obj_cli_flags(al_at_c<9>(mopts), "/wd", sexp("/wd/main.aln", "/wd/lib.aln")); }, [&]() { return nullptr; });
  const auto elf0 = xal_st_synth_dbg_elf(true, int64_t{2}, int64_t{1}, int64_t{4198400});
  const auto elf_same = xal_dbg_patch_elf_bss_size(elf0, int64_t{180224});
  const auto elf_big = xal_dbg_patch_elf_bss_size(elf0, int64_t{524288});
  const auto elf_nobss = xal_dbg_patch_elf_bss_size(
    xal_st_synth_dbg_elf(false, int64_t{2}, int64_t{1}, int64_t{4198400}),
    int64_t{524288}
  );
  const auto elf_cls32 = xal_dbg_patch_elf_bss_size(
    xal_st_synth_dbg_elf(true, int64_t{1}, int64_t{1}, int64_t{4198400}),
    int64_t{524288}
  );
  const auto elf_be = xal_dbg_patch_elf_bss_size(
    xal_st_synth_dbg_elf(true, int64_t{2}, int64_t{2}, int64_t{4198400}),
    int64_t{524288}
  );
  const auto elf_drift = xal_dbg_patch_elf_bss_size(
    xal_st_synth_dbg_elf(true, int64_t{2}, int64_t{1}, int64_t{4198408}),
    int64_t{524288}
  );
  if (al_truthy(ok_mac) ||
    al_truthy(ok_ios) ||
    al_truthy(ok_sim) ||
    al_truthy(ok_win) ||
    al_truthy(ok_acr_lin) ||
    al_truthy(ok_acr_a64)) {
    return al_cat("dbg-parity self-test: valid -g target rejected: ", al_str(al_or(
      ok_mac,
      [&]() -> AlVal {
        return al_or(
          ok_ios,
          [&]() -> AlVal {
            return al_or(
              ok_sim,
              [&]() -> AlVal {
                return al_or(
                  ok_win,
                  [&]() -> AlVal {
                    return al_or(ok_acr_lin, [&]() -> AlVal { return ok_acr_a64; });
                  }
                );
              }
            );
          }
        );
      }
    )));
  } else if (al_is_null(bad_map)) {
    return "dbg-parity self-test: --debug-prefix-map without -g was not rejected";
  } else if (al_is_null(bad_acr_mac) || al_is_null(bad_acr_ios) || al_is_null(bad_acr_win)) {
    return "dbg-parity self-test: non-Linux --acr/--acr-coop was not rejected";
  } else if (!(al_equal(dflags, sexp(
    "--debug-comp-dir",
    "/wd",
    "--debug-src",
    "/wd/main.aln",
    "--debug-src",
    "/wd/lib.aln",
    "--debug-map",
    "/a=/b",
    "--debug-map",
    "/c=/d"
  )))) {
    return al_cat("dbg-parity self-test: unexpected obj CLI debug flags: ", al_str(dflags));
  } else if (!(al_equal(elf_same, elf0))) {
    return "dbg-parity self-test: --bss-size 180224 mutated ELF bytes";
  } else if (al_is_null(elf_big) ||
    (!(al_len(elf_big) == al_len(elf0))) ||
    (!(xal_elf_u64le(elf_big, int64_t{160}) == int64_t{528384})) ||
    (!(xal_elf_u64le(elf_big, int64_t{288}) == int64_t{524288})) ||
    (!(al_equal(al_sub(elf_big, int64_t{0}, int64_t{160}), al_sub(elf0, int64_t{0}, int64_t{160})))) ||
    (!(al_equal(al_sub(elf_big, int64_t{168}, int64_t{288}), al_sub(elf0, int64_t{168}, int64_t{288})))) ||
    (!(al_equal(al_sub(elf_big, int64_t{296}, al_len(elf_big)), al_sub(elf0, int64_t{296}, al_len(elf0)))))) {
    return "dbg-parity self-test: ELF64 PT_LOAD/.bss sh_size patch mismatch";
  } else if ((!al_is_null(elf_nobss)) ||
    (!al_is_null(elf_cls32)) ||
    (!al_is_null(elf_be)) ||
    (!al_is_null(elf_drift))) {
    return "dbg-parity self-test: invalid ELF64 header or misaligned .bss did not fail closed";
  } else if (!(xal_elf_u64le(
    al_cat(al_bytes_u32(int64_t{0}), al_bytes_u32(int64_t{268435456})),
    int64_t{0}
  ) == int64_t{-1})) {
    return "dbg-parity self-test: xal-elf-u64le did not reject >= 2^60 value";
  } else if (!(al_is_null(xal_dbg_patch_elf_bss_size(
    xal_st_patch_elf_ranges(
      elf0,
      int64_t{0},
      int64_t{1152921504606846875LL},
      int64_t{0},
      int64_t{1152921504606846875LL}
    ),
    int64_t{524288}
  )))) {
    return "dbg-parity self-test: xal-dbg-patch-elf-bss-size did not reject p_memsz+delta 61-bit wrap";
  } else if (!(al_is_null(xal_dbg_patch_elf_bss_size(
    xal_st_patch_elf_ranges(
      elf0,
      int64_t{576460752303423488LL},
      int64_t{576460752303423488LL},
      int64_t{576460752303423488LL},
      int64_t{576460752303423488LL}
    ),
    int64_t{524288}
  )))) {
    return "dbg-parity self-test: xal-dbg-patch-elf-bss-size did not reject vaddr+memsz 61-bit wrap";
  } else if (!(al_is_null(xa_xao_ae_evex(
    xal_bytes_of(sexp(int64_t{98}, int64_t{13}, int64_t{125}, int64_t{72}, int64_t{111}, int64_t{192})),
    int64_t{0},
    int64_t{0},
    int64_t{6}
  )))) {
    return "dbg-parity self-test: xa-xao-ae-evex accepted reserved P0[3:2] bits";
  } else if (!(al_is_null(xa_xao_ae_evex(
    xal_bytes_of(sexp(int64_t{98}, int64_t{1}, int64_t{121}, int64_t{72}, int64_t{111}, int64_t{192})),
    int64_t{0},
    int64_t{0},
    int64_t{6}
  )))) {
    return "dbg-parity self-test: xa-xao-ae-evex accepted reserved P1[2]==0 bit";
  } else if (al_truthy(al_at_c<0>(xa_xao_ae_def_offs(
    al_cat(al_bytes_u32(int64_t{0}), al_bytes_u32(int64_t{99}), "abc"),
    int64_t{0},
    nullptr
  )))) {
    return "dbg-parity self-test: xa-xao-ae-def-offs did not fail closed on truncated slen";
  } else if (al_truthy([&]() -> AlVal {
    const auto wdef = al_cat(al_bytes_u32(int64_t{0}), al_bytes_u32(int64_t{10}), "__air_w_f1");
    const auto rdup = xa_xao_abi_entry_owners_bin(
      al_cat(wdef, wdef),
      int64_t{0},
      al_fx_mul(int64_t{2}, al_len(wdef)),
      int64_t{0},
      AlMap{}
    );
    return al_is_null(al_at_c<1>(rdup));
  }())) {
    return "dbg-parity self-test: duplicate __air_w_* within one object was not rejected";
  } else if (al_truthy([&]() -> AlVal {
    const auto obj = xal_build_obj(
      "o_trunc_",
      nullptr,
      nullptr,
      xal_bytes_of(sexp(int64_t{195})),
      nullptr,
      nullptr,
      "",
      nullptr,
      "",
      nullptr,
      "",
      nullptr,
      nullptr,
      nullptr
    );
    const auto bad_obj = al_put(obj, int64_t{7}, al_cat(al_bytes_u32(int64_t{0}), al_bytes_u32(int64_t{99}), "ab"));
    const auto bad_raw = xal_encode_xao2(bad_obj);
    const auto [dec, _err] = xal_decode_xao2_safe(bad_raw);
    return (!al_is_null(dec));
  }())) {
    return "dbg-parity self-test: truncated XAO2 text_defs was not rejected at decode";
  } else if (al_truthy([&]() -> AlVal {
    const auto z16 = xal_bytes_of(
      sexp(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    );
    const auto o0 = xal_build_obj(
      "o_xclo_",
      nullptr,
      nullptr,
      xal_bytes_of(sexp(int64_t{195})),
      nullptr,
      nullptr,
      "",
      nullptr,
      "",
      nullptr,
      "",
      nullptr,
      nullptr,
      nullptr
    );
    const auto o16 = xal_build_obj(
      "o_xclo16_",
      nullptr,
      nullptr,
      xal_bytes_of(sexp(int64_t{195})),
      nullptr,
      nullptr,
      "",
      nullptr,
      "",
      nullptr,
      z16,
      nullptr,
      nullptr,
      nullptr
    );
    const auto b_empty = xal_encode_xao2(al_put(o0, int64_t{15}, al_cat(al_bytes_u32(int64_t{0}), al_bytes_u32(int64_t{6}), "xclo:f")));
    const auto b_part = xal_encode_xao2(al_put(o16, int64_t{15}, al_cat(al_bytes_u32(int64_t{8}), al_bytes_u32(int64_t{6}), "xclo:f")));
    const auto b_max = xal_encode_xao2(al_put(o16, int64_t{15}, al_cat(al_bytes_u32(int64_t{4294967295LL}), al_bytes_u32(int64_t{6}), "xclo:f")));
    const auto b_ok = xal_encode_xao2(al_put(o16, int64_t{15}, al_cat(al_bytes_u32(int64_t{0}), al_bytes_u32(int64_t{6}), "xclo:f")));
    return al_or(
      [&]() -> AlVal {
        const auto [d1, _e1] = xal_decode_xao2_safe(b_empty);
        return (!al_is_null(d1));
      }(),
      [&]() -> AlVal {
        return al_or(
          [&]() -> AlVal {
            const auto [d2, _e2] = xal_decode_xao2_safe(b_part);
            return (!al_is_null(d2));
          }(),
          [&]() -> AlVal {
            return al_or(
              [&]() -> AlVal {
                const auto [d3, _e3] = xal_decode_xao2_safe(b_max);
                return (!al_is_null(d3));
              }(),
              [&]() -> AlVal {
                return [&]() -> AlVal {
                  const auto [d4, _e4] = xal_decode_xao2_safe(b_ok);
                  return al_is_null(d4);
                }();
              }
            );
          }
        );
      }
    );
  }())) {
    return "dbg-parity self-test: XAO2 xclo_defs .cdata offset bounds check failed";
  } else if (al_truthy(xa_xao_ae_worker_kind_ok_p(
      "raw-f64-v2",
      "x86_64-pc-windows-msvc",
      sexp(al_sym("f64"), al_sym("f64")),
      sexp(al_sym("f64"))
    )) ||
    al_truthy(xa_xao_ae_worker_kind_ok_p(
      "raw-mv",
      "x86_64-linux",
      sexp(al_sym("i64")),
      sexp(al_sym("i64"), al_sym("i64"), al_sym("i64"), al_sym("i64"), al_sym("i64"))
    )) ||
    al_truthy(xa_xao_ae_worker_kind_ok_p(
      "raw-mv",
      "x86_64-pc-windows-msvc",
      sexp(al_sym("f64")),
      sexp(
        al_sym("f64"),
        al_sym("f64"),
        al_sym("f64"),
        al_sym("f64"),
        al_sym("f64"),
        al_sym("f64"),
        al_sym("f64")
      )
    )) ||
    (!(al_truthy(xa_xao_ae_worker_kind_ok_p(
      "raw-mv",
      "aarch64-linux",
      sexp(al_sym("i64")),
      sexp(
        al_sym("i64"),
        al_sym("i64"),
        al_sym("i64"),
        al_sym("i64"),
        al_sym("i64"),
        al_sym("i64"),
        al_sym("i64"),
        al_sym("i64")
      )
    )))) ||
    (!(al_truthy(xa_xao_ae_worker_kind_ok_p(
      "raw-f64-v2",
      "x86_64-linux",
      sexp(al_sym("f64"), al_sym("f64")),
      sexp(al_sym("f64"))
    ))))) {
    return "dbg-parity self-test: XIF1 target-aware raw-f64-v2/raw-mv worker-kind check failed";
  } else {
    return std::nullopt;
  }
}

/// Verify cgroup v1/v2 CPU + memory auto-worker parsing, 61-bit overflow safety, period-0 guard, and path sanitization.
// effects: (!fs-ro !try)
[[nodiscard]] std::optional<std::string> xal_st_cgroup_workers() {
  const auto huge = "99999999999999999999999999999999999999999999999999";
  const auto cg1 = "4:cpuset:/cs\n5:cpu,cpuacct:/dock/c1\n6:memory:/dock/m1/\r\n";
  const auto dw = xal_default_workers();
  if ((!(xal_parse_cg_mem_bytes("805306368\n") == int64_t{805306368})) ||
    (!(xal_parse_cg_mem_bytes("max\n") == int64_t{-1})) ||
    (!(xal_parse_cg_mem_bytes("2305843009213693952\n") == int64_t{-2})) ||
    (!(xal_parse_cg_mem_bytes("2305843009213698048\n") == int64_t{-2})) ||
    (!(xal_parse_cg_mem_bytes("9223372036854771712\n") == int64_t{-2})) ||
    (!(xal_parse_cg_mem_bytes(al_cat(huge, "\n")) == int64_t{-2})) ||
    (!(xal_parse_cg_mem_bytes("0abc") == int64_t{-1})) ||
    (!(xal_parse_cg_mem_bytes("123 456") == int64_t{-1})) ||
    (!(xal_parse_cg_mem_bytes("  \n") == int64_t{-1}))) {
    return "cgroup-workers self-test: xal-parse-cg-mem-bytes overflow or malformed-input check failed";
  } else if ((!(xal_parse_cg2_cpu_max("max 100000\n") == int64_t{-1})) ||
    (!(xal_parse_cg2_cpu_max("0 100000\n") == int64_t{1})) ||
    (!(xal_parse_cg2_cpu_max("50000 100000\n") == int64_t{1})) ||
    (!(xal_parse_cg2_cpu_max("200000 100000\n") == int64_t{2})) ||
    (!(xal_parse_cg2_cpu_max("250000 100000\n") == int64_t{2})) ||
    (!(xal_parse_cg2_cpu_max("100000 0\n") == int64_t{-1})) ||
    (!(xal_parse_cg2_cpu_max(al_cat(huge, " 100000\n")) == int64_t{-1})) ||
    (!(xal_parse_cg2_cpu_max(al_cat("100000 ", huge, "\n")) == int64_t{-1})) ||
    (!(xal_parse_cg2_cpu_max("100000\n") == int64_t{-1})) ||
    (!(xal_parse_cg2_cpu_max("100000 100000 extra\n") == int64_t{-1})) ||
    (!(xal_parse_cg2_cpu_max("  \n") == int64_t{-1}))) {
    return "cgroup-workers self-test: xal-parse-cg2-cpu-max edge-case check failed";
  } else if ((!(xal_parse_cg1_cpu_quota("-1\n", "100000\n") == int64_t{-1})) ||
    (!(xal_parse_cg1_cpu_quota("0\n", "100000\n") == int64_t{1})) ||
    (!(xal_parse_cg1_cpu_quota("50000\n", "100000\n") == int64_t{1})) ||
    (!(xal_parse_cg1_cpu_quota("300000\n", "100000\n") == int64_t{3})) ||
    (!(xal_parse_cg1_cpu_quota("100000\n", "0\n") == int64_t{-1})) ||
    (!(xal_parse_cg1_cpu_quota(al_cat(huge, "\n"), "100000\n") == int64_t{-1})) ||
    (!(xal_parse_cg1_cpu_quota("", "100000\n") == int64_t{-1})) ||
    (!(xal_parse_cg1_cpu_quota("100000\n", "") == int64_t{-1}))) {
    return "cgroup-workers self-test: xal-parse-cg1-cpu-quota edge-case check failed";
  } else if ((!(al_equal(xal_cg_sanitize_path("/"), ""))) ||
    (!(al_equal(xal_cg_sanitize_path("/a/b/\r"), "/a/b"))) ||
    (!al_is_null(xal_cg_sanitize_path("/a/../b"))) ||
    (!al_is_null(xal_cg_sanitize_path("rel/path"))) ||
    (!(al_equal(xal_cg_find_v2_path("0::/user.slice/x\n"), "/user.slice/x"))) ||
    (!(al_equal(xal_cg_find_v1_path(cg1, "cpu"), "/dock/c1"))) ||
    (!(al_equal(xal_cg_find_v1_path(cg1, "memory"), "/dock/m1")))) {
    return "cgroup-workers self-test: cgroup path extraction or sanitization failed";
  } else if ((!(xal_compute_default_workers(int64_t{166}, int64_t{158000000}, int64_t{-1}, int64_t{-1}) == int64_t{12})) ||
    (!(xal_compute_default_workers(
      int64_t{166},
      int64_t{158000000},
      int64_t{786432},
      int64_t{-1}
    ) == int64_t{4})) ||
    (!(xal_compute_default_workers(int64_t{166}, int64_t{158000000}, int64_t{-1}, int64_t{1}) == int64_t{1})) ||
    (!(xal_compute_default_workers(int64_t{166}, int64_t{158000000}, int64_t{-1}, int64_t{2}) == int64_t{2})) ||
    (!(xal_compute_default_workers(int64_t{0}, int64_t{158000000}, int64_t{-1}, int64_t{1}) == int64_t{1})) ||
    (!(xal_compute_default_workers(int64_t{166}, int64_t{-2}, int64_t{-1}, int64_t{-1}) == int64_t{12})) ||
    (!(xal_compute_default_workers(int64_t{2}, int64_t{158000000}, int64_t{-1}, int64_t{8}) == int64_t{2})) ||
    (dw < int64_t{1}) ||
    (dw > int64_t{12})) {
    return "cgroup-workers self-test: xal-compute-default-workers or live xal-default-workers failed";
  } else {
    return std::nullopt;
  }
}

/// Verify parallel compile jobs always report the lowest-index failing unit even when LPT dispatches larger later units first.
// effects: (!io !fs !exec !actors !try)
[[nodiscard]] std::optional<std::string> xal_st_comp_err_order() {
  const auto mk_job = [=](int64_t idx, std::string nm, int64_t sz) -> AlVal {
    return std::vector<AlVal>{
      al_sym("user"),
      "",
      al_cat("/nonexistent/xal_st_", nm),
      al_cat("o", al_str(idx), "_"),
      std::vector<AlVal>{nm, "", "/tmp", idx, "0000000000000000", nm, "x86_64-linux", ""},
      "/tmp/xal_st_unused.xao2",
      sz,
      "",
    };
  };
  const auto jobs = al_list(
    mk_job(int64_t{0}, "u0.aln", int64_t{10}),
    mk_job(int64_t{1}, "u1.aln", int64_t{50}),
    mk_job(int64_t{2}, "u2.aln", int64_t{200}),
    mk_job(int64_t{3}, "u3.aln", int64_t{500})
  );
  const auto tagged = xal_tag_comp_jobs(jobs, int64_t{0}, nullptr);
  const auto pick = xal_comp_take_earliest(al_reverse(tagged), int64_t{3}, nullptr, nullptr);
  const auto p0 = al_head(pick);
  const auto err2 = xal_run_compile_jobs(jobs, int64_t{2});
  const auto err4 = xal_run_compile_jobs(jobs, int64_t{4});
  const auto want = "Source changed during XAO build: u0.aln";
  if (al_is_null(p0) ||
    (!(al_at_c<0>(p0) == int64_t{0})) ||
    (!(xal_list_len(al_tail(pick)) == int64_t{2}))) {
    return "comp-err-order self-test: xal-comp-take-earliest failed to pick lowest index and prune >= limit";
  } else if (!(al_equal(err2, want))) {
    return al_cat("comp-err-order self-test (--workers 2): expected ", want, ", got ", al_or(err2, [&]() -> AlVal { return "nil"; }));
  } else if (!(al_equal(err4, want))) {
    return al_cat("comp-err-order self-test (--workers 4): expected ", want, ", got ", al_or(err4, [&]() -> AlVal { return "nil"; }));
  } else {
    return std::nullopt;
  }
}

/// Verify CLI hardening: --acr/--acr-coop conflict in both orders, --self-test rejecting build-only flags, and absolute TMPDIR fallback.
// effects: (!io !fs !exec !try)
[[nodiscard]] std::optional<std::string> xal_st_cli_hardening() {
  const auto [o1, e1] = xal_parse_cli(al_list("--acr", "--acr-coop"), xal_default_cli_opts());
  const auto [o2, e2] = xal_parse_cli(al_list("--acr-coop", "--acr"), xal_default_cli_opts());
  const auto bin = al_head(al_sys_argv());
  const auto r_man = al_sys_exec(al_list(bin, "--self-test", "--manifest", "/nonexistent"), "");
  const auto r_o2 = al_sys_exec(al_list(bin, "--self-test", "-O2"), "");
  const auto r_tmp = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "TMPDIR=rel_bad_tmpdir; export TMPDIR; PATH=/usr/bin:/bin; td=${TMPDIR:-/tmp}; case \"$td\" in /*) ;; *) td=/tmp;; esac; d=$(mktemp -d -- \"${td%/}/xal_st_tmp.XXXXXX\") && chmod 700 \"$d\" && printf %s \"$d\" && rm -rf -- \"$d\""
  ), "");
  if ((!al_is_null(o1)) || al_is_null(e1)) {
    return "cli-hardening self-test: --acr --acr-coop was not rejected";
  } else if ((!al_is_null(o2)) || al_is_null(e2)) {
    return "cli-hardening self-test: --acr-coop --acr was not rejected";
  } else if (al_head(r_man) == int64_t{0}) {
    return "cli-hardening self-test: --self-test --manifest was not rejected";
  } else if (al_head(r_o2) == int64_t{0}) {
    return "cli-hardening self-test: --self-test -O2 was not rejected";
  } else if ((!(al_head(r_tmp) == int64_t{0})) ||
    (al_string_find(al_head(al_tail(r_tmp)), "/tmp/xal_st_tmp.", int64_t{0}) < int64_t{0})) {
    return "cli-hardening self-test: relative TMPDIR did not fall back to /tmp";
  } else {
    return std::nullopt;
  }
}

