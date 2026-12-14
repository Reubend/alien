// [Alien pure view (cpp) | 72 fns, 0 structs | 0 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}

[[nodiscard]] std::vector<std::string> xal_t18_rec_pred_names_loop(auto ks, auto rmap, auto acc);
[[nodiscard]] bool xal_t18_rinfo_refined_p(auto ri);
[[nodiscard]] bool xal_t18_fields_refined_p(auto fs);
[[nodiscard]] std::optional<std::string> xal_t18_pred_bool_join(auto ps, auto binder, std::string bvar, AlSym bkind, std::string op, auto acc);
[[nodiscard]] bool xal_t18_has_ref_list_p(auto xs, auto amap, auto tmap, int64_t depth);
[[nodiscard]] std::vector<AlVal> xal_t18_rw_ctr_elem(auto ty, auto ck, auto kty, auto elem, auto subject, auto amap, auto tmap);
[[nodiscard]] bool xal_t18_has_list_p(auto xs, auto msym, auto kexpr);
[[nodiscard]] AlVal xal_t18_drop_has(auto xs, auto sym, auto acc);
[[nodiscard]] AlVal xal_t18_rec_param_facts_in(auto params, auto ptypes, auto rmap, bool need_sym, auto acc);
[[nodiscard]] AlVal xal_t18_rec_spec_binders(auto rfacts, auto idx, auto acc);
[[nodiscard]] AlVal xal_t18_rec_arg_names(auto rfacts, auto idx, auto acc);
[[nodiscard]] std::optional<std::string> xal_t18_ret_inv_prop(auto ret_k, std::string call_rhs, auto rmap);
[[nodiscard]] bool xal_t18_needs_fix61_p(auto ptypes, auto ret_ty, auto rmap);
[[nodiscard]] bool xal_t18_ty_rec_or_ctr_p(auto ty, auto rmap);
[[nodiscard]] bool xal_t18_any_rec_or_ctr_p(auto tys, auto rmap);
[[nodiscard]] bool xal_t18_ty_refined_p(auto ty, auto rmap);
[[nodiscard]] bool xal_t18_any_refined_p(auto tys, auto rmap);
[[nodiscard]] AlVal xal_t18_find_field(auto fs, std::string k);

/// Emits core unboxing helpers, typed AVal element predicates, and checked write wrappers.
// local
[[nodiscard]] std::string xal_emit_prelude_t18_core() {
  return al_bytes_concat(al_list(
    "@[simp] def aUnboxInt : AVal -> Int | AVal.int n => n | _ => 0\n",
    "@[simp] def aUnboxStr : AVal -> List UInt8 | AVal.str s => s | _ => []\n",
    "@[simp] def aUnboxBool : AVal -> Bool | AVal.nil => false | _ => true\n",
    "@[simp] def aIntPred (p : Int -> Bool) : AVal -> Bool\n",
    "  | AVal.int n => p n\n",
    "  | _ => false\n",
    "@[simp] def aFix61Pred (p : Int -> Bool) : AVal -> Bool\n",
    "  | AVal.int n => decide (-1152921504606846976 ≤ n ∧ n ≤ 1152921504606846975) && p n\n",
    "  | _ => false\n",
    "@[simp] def aStrPred (p : List UInt8 -> Bool) : AVal -> Bool\n",
    "  | AVal.str s => p s\n",
    "  | _ => false\n",
    "@[simp] def aSymPred (p : AVal -> Bool) : AVal -> Bool\n",
    "  | AVal.sym s => p (AVal.sym s)\n",
    "  | _ => false\n",
    "theorem aIntPred_unbox (p : Int -> Bool) (v : AVal) (h : aIntPred p v = true) :\n",
    "    p (aUnboxInt v) = true := by\n",
    "  cases v <;> simp [aIntPred, aUnboxInt] at h ⊢; exact h\n",
    "theorem aFix61Pred_unbox (p : Int -> Bool) (v : AVal) (h : aFix61Pred p v = true) :\n",
    "    p (aUnboxInt v) = true := by\n",
    "  cases v <;> simp [aFix61Pred, aUnboxInt] at h ⊢; exact h.2\n",
    "theorem aFix61Pred_in61 (p : Int -> Bool) (v : AVal) (h : aFix61Pred p v = true) :\n",
    "    aIn61 v = true := by\n",
    "  cases v <;> simp [aFix61Pred, aIn61] at h ⊢; exact h.1\n",
    "theorem aStrPred_unbox (p : List UInt8 -> Bool) (v : AVal) (h : aStrPred p v = true) :\n",
    "    p (aUnboxStr v) = true := by\n",
    "  cases v <;> simp [aStrPred, aUnboxStr] at h ⊢; exact h\n",
    "theorem aSymPred_val (p : AVal -> Bool) (v : AVal) (h : aSymPred p v = true) :\n",
    "    p v = true := by\n",
    "  cases v <;> simp [aSymPred] at h ⊢; exact h\n",
    "@[simp] theorem aIntPred_noErr (p : Int -> Bool) (e : String) : aIntPred p (AVal.err e) = false := rfl\n",
    "@[simp] theorem aFix61Pred_noErr (p : Int -> Bool) (e : String) : aFix61Pred p (AVal.err e) = false := rfl\n",
    "@[simp] theorem aStrPred_noErr (p : List UInt8 -> Bool) (e : String) : aStrPred p (AVal.err e) = false := rfl\n",
    "@[simp] theorem aSymPred_noErr (p : AVal -> Bool) (e : String) : aSymPred p (AVal.err e) = false := rfl\n",
    "@[simp] def aAllList (P : AVal -> Bool) : AVal -> Bool\n",
    "  | AVal.nil => true\n",
    "  | AVal.pair h t => P h && aAllList P t\n",
    "  | _ => false\n",
    "@[simp] def aAllElems (P : AVal -> Bool) : List AVal -> Bool\n",
    "  | [] => true\n",
    "  | x :: xs => P x && aAllElems P xs\n",
    "@[simp] def aAllVec (P : AVal -> Bool) : AVal -> Bool\n",
    "  | AVal.vec xs => aAllElems P xs\n",
    "  | _ => false\n",
    "@[simp] def aAllMapPairs (P : AVal -> Bool) : List (AVal × AVal) -> Bool\n",
    "  | [] => true\n",
    "  | (_, v) :: rest => P v && aAllMapPairs P rest\n",
    "@[simp] def aAllMapVals (P : AVal -> Bool) : AVal -> Bool\n",
    "  | AVal.map kvs => aAllMapPairs P kvs\n",
    "  | _ => false\n",
    "mutual\n",
    "@[simp] def aAllPvecTrie (P : AVal -> Bool) : Nat -> AVal -> Bool\n",
    "  | 0, AVal.vec xs => aAllElems P xs\n",
    "  | _ + 1, AVal.nil => true\n",
    "  | k + 1, AVal.vec xs => aAllPvecNode P k xs\n",
    "  | _, _ => false\n",
    "@[simp] def aAllPvecNode (P : AVal -> Bool) (k : Nat) : List AVal -> Bool\n",
    "  | [] => true\n",
    "  | AVal.nil :: rest => aAllPvecNode P k rest\n",
    "  | node :: rest => aAllPvecTrie P k node && aAllPvecNode P k rest\n",
    "end\n",
    "@[simp] def aAllPvec (P : AVal -> Bool) : AVal -> Bool\n",
    "  | AVal.vec [AVal.sym \"__pvec\", AVal.int cnt, AVal.int sh, root, AVal.vec tail] =>\n",
    "    let toff : Int := if cnt < 32 then 0 else ((cnt - 1) / 32) * 32\n",
    "    let tlen : Nat := (cnt - toff).toNat\n",
    "    aIsPvec (AVal.vec [AVal.sym \"__pvec\", AVal.int cnt, AVal.int sh, root, AVal.vec tail]) &&\n",
    "    aAllElems P (tail.take tlen) &&\n",
    "    (match root with | AVal.nil => decide (toff = 0) | _ => aAllPvecTrie P (sh.toNat / 5) root)\n",
    "  | _ => false\n"
  ));
}

/// Emits list quantifier lemmas proved by structural recursion over AVal pair chains.
// local
[[nodiscard]] std::string xal_emit_prelude_t18_list() {
  return al_bytes_concat(al_list(
    "theorem aLenAcc_shift : ∀ (xs : AVal) (n : Int), aLenAcc xs n = aLenAcc xs 0 + n\n",
    "  | AVal.pair _ t, n => by simp only [aLenAcc]; rw [aLenAcc_shift t (n + 1), aLenAcc_shift t (0 + 1)]; omega\n",
    "  | AVal.nil, n => by simp [aLenAcc]\n",
    "  | AVal.int _, n => by simp [aLenAcc]\n",
    "  | AVal.float _, n => by simp [aLenAcc]\n",
    "  | AVal.str _, n => by simp [aLenAcc]\n",
    "  | AVal.sym _, n => by simp [aLenAcc]\n",
    "  | AVal.vec _, n => by simp [aLenAcc]\n",
    "  | AVal.rawStruct _ _ _, n => by simp [aLenAcc]\n",
    "  | AVal.i64vec _, n => by simp [aLenAcc]\n",
    "  | AVal.f64vec _, n => by simp [aLenAcc]\n",
    "  | AVal.f32vec _, n => by simp [aLenAcc]\n",
    "  | AVal.i32vec _, n => by simp [aLenAcc]\n",
    "  | AVal.u8vec _, n => by simp [aLenAcc]\n",
    "  | AVal.map _, n => by simp [aLenAcc]\n",
    "  | AVal.err _, n => by simp [aLenAcc]\n",
    "  | AVal.strbuf _, n => by simp [aLenAcc]\n",
    "theorem aAllList_car (P : AVal -> Bool) (xs : AVal)\n",
    "    (h : aAllList P xs = true) (hne : xs ≠ AVal.nil) : P (aCar xs) = true := by\n",
    "  cases xs with\n",
    "  | nil => exact absurd rfl hne\n",
    "  | pair hd tl => simp [aAllList, aCar] at h ⊢; exact h.1\n",
    "  | _ => simp [aAllList] at h\n",
    "@[simp] theorem aAllList_cdr (P : AVal -> Bool) (xs : AVal)\n",
    "    (h : aAllList P xs = true) : aAllList P (aCdr xs) = true := by\n",
    "  cases xs with\n",
    "  | nil => simp [aCdr, aAllList]\n",
    "  | pair hd tl => simp [aAllList, aCdr] at h ⊢; exact h.2\n",
    "  | _ => simp [aAllList] at h\n",
    "@[simp] theorem aAllList_cons (P : AVal -> Bool) (h t : AVal)\n",
    "    (hh : P h = true) (ht : aAllList P t = true) : aAllList P (aCons h t) = true := by\n",
    "  simp [aCons, aAllList, hh, ht]\n",
    "theorem aAllList_headOr (P : AVal -> Bool) (xs d : AVal)\n",
    "    (h : aAllList P xs = true) (hd : P d = true) : P (aListHeadOr xs d) = true := by\n",
    "  cases xs with\n",
    "  | nil => simp [aListHeadOr, hd]\n",
    "  | pair h0 t0 => simp [aAllList, aListHeadOr] at h ⊢; exact h.1\n",
    "  | _ => simp [aAllList] at h\n",
    "theorem aAllList_nthNat (P : AVal -> Bool) (n : Nat) (xs : AVal)\n",
    "    (h : aAllList P xs = true) (hbd : Int.ofNat n < aLenAcc xs 0) :\n",
    "    P (aNthNat n xs) = true := by\n",
    "  induction n generalizing xs with\n",
    "  | zero =>\n",
    "    cases xs with\n",
    "    | pair hd tl => simp [aAllList, aNthNat] at h ⊢; exact h.1\n",
    "    | nil => simp [aLenAcc] at hbd\n",
    "    | _ => simp [aAllList] at h\n",
    "  | succ k ih =>\n",
    "    cases xs with\n",
    "    | pair hd tl =>\n",
    "      simp only [aAllList, Bool.and_eq_true] at h\n",
    "      simp only [aNthNat]\n",
    "      apply ih tl h.2\n",
    "      simp only [aLenAcc] at hbd\n",
    "      rw [aLenAcc_shift tl (0 + 1)] at hbd\n",
    "      have hk : Int.ofNat (k + 1) = Int.ofNat k + 1 := rfl\n",
    "      omega\n",
    "    | nil => simp [aLenAcc] at hbd; omega\n",
    "    | _ => simp [aAllList] at h\n",
    "theorem aAllList_nth (P : AVal -> Bool) (i : Int) (xs : AVal)\n",
    "    (h : aAllList P xs = true) (hlo : 0 ≤ i) (hhi : i < aLenAcc xs 0) :\n",
    "    P (aNth (AVal.int i) xs) = true := by\n",
    "  simp only [aNth, Int.not_lt.mpr hlo, ↓reduceIte]\n",
    "  have heq : Int.ofNat i.toNat = i := Int.toNat_of_nonneg hlo\n",
    "  exact aAllList_nthNat P i.toNat xs h (by rw [heq]; exact hhi)\n",
    "theorem aAllList_append (P : AVal -> Bool) : ∀ (xs ys : AVal),\n",
    "    aAllList P xs = true → aAllList P ys = true → aAllList P (aAppend xs ys) = true\n",
    "  | AVal.nil, ys, _, hy => by simp [aAppend, hy]\n",
    "  | AVal.pair h t, ys, hx, hy => by\n",
    "    simp only [aAllList, Bool.and_eq_true] at hx\n",
    "    simp only [aAppend, aAllList, Bool.and_eq_true]\n",
    "    exact ⟨hx.1, aAllList_append P t ys hx.2 hy⟩\n",
    "  | AVal.int _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.float _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.str _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.sym _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.vec _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.rawStruct _ _ _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.i64vec _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.f64vec _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.f32vec _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.i32vec _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.u8vec _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.map _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.err _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.strbuf _, _, hx, _ => by simp [aAllList] at hx\n",
    "theorem aAllList_revAcc (P : AVal -> Bool) : ∀ (xs acc : AVal),\n",
    "    aAllList P xs = true → aAllList P acc = true → aAllList P (aRevAcc xs acc) = true\n",
    "  | AVal.nil, acc, _, ha => by simp [aRevAcc, ha]\n",
    "  | AVal.pair h t, acc, hx, ha => by\n",
    "    simp only [aAllList, Bool.and_eq_true] at hx\n",
    "    simp only [aRevAcc]\n",
    "    exact aAllList_revAcc P t (AVal.pair h acc) hx.2 (by simp [aAllList, hx.1, ha])\n",
    "  | AVal.int _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.float _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.str _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.sym _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.vec _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.rawStruct _ _ _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.i64vec _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.f64vec _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.f32vec _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.i32vec _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.u8vec _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.map _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.err _, _, hx, _ => by simp [aAllList] at hx\n",
    "  | AVal.strbuf _, _, hx, _ => by simp [aAllList] at hx\n",
    "@[simp] theorem aAllList_reverse (P : AVal -> Bool) (xs : AVal)\n",
    "    (hx : aAllList P xs = true) : aAllList P (aReverse xs) = true :=\n",
    "  aAllList_revAcc P xs AVal.nil hx rfl\n"
  ));
}

/// Emits vector quantifier lemmas and monotonicity over AVal.vec element lists.
// local
[[nodiscard]] std::string xal_emit_prelude_t18_vec() {
  return al_bytes_concat(al_list(
    "theorem aAllElems_getElemOpt (P : AVal -> Bool) (xs : List AVal) (n : Nat) (x : AVal)\n",
    "    (h : aAllElems P xs = true) (hg : xs[n]? = some x) : P x = true := by\n",
    "  induction xs generalizing n with\n",
    "  | nil => simp at hg\n",
    "  | cons hd tl ih =>\n",
    "    simp only [aAllElems, Bool.and_eq_true] at h\n",
    "    cases n with\n",
    "    | zero => simp at hg; subst hg; exact h.1\n",
    "    | succ k => simp at hg; exact ih k h.2 hg\n",
    "theorem aAllElems_set (P : AVal -> Bool) (xs : List AVal) (n : Nat) (x : AVal)\n",
    "    (h : aAllElems P xs = true) (hx : P x = true) : aAllElems P (xs.set n x) = true := by\n",
    "  induction xs generalizing n with\n",
    "  | nil => simp\n",
    "  | cons hd tl ih =>\n",
    "    simp only [aAllElems, Bool.and_eq_true] at h\n",
    "    cases n with\n",
    "    | zero => simp [aAllElems, hx, h.2]\n",
    "    | succ k => simp [aAllElems, h.1, ih k h.2]\n",
    "theorem aAllVec_ref (P : AVal -> Bool) (v : AVal) (i : Int)\n",
    "    (hv : aAllVec P v = true) (hnoerr : ∀ e, P (AVal.err e) = false)\n",
    "    (hlo : 0 ≤ i) (hhi : i < aUnboxInt (aVecLen v)) :\n",
    "    P (aVecRef v (AVal.int i)) = true := by\n",
    "  cases v with\n",
    "  | vec xs =>\n",
    "    simp only [aAllVec] at hv\n",
    "    simp only [aVecLen, aUnboxInt] at hhi\n",
    "    have hlt : i.toNat < xs.length := by omega\n",
    "    have hget : xs[i.toNat]? = some xs[i.toNat] := List.getElem?_eq_getElem hlt\n",
    "    have hp : P xs[i.toNat] = true := aAllElems_getElemOpt P xs i.toNat xs[i.toNat] hv hget\n",
    "    simp only [aVecRef, aVecRaw, Int.not_lt.mpr hlo, ↓reduceIte, hget, Option.getD_some]\n",
    "    generalize hxv : xs[i.toNat] = x at hp ⊢\n",
    "    cases x with\n",
    "    | err e => rw [hnoerr e] at hp; contradiction\n",
    "    | _ => exact hp\n",
    "  | _ => simp [aAllVec] at hv\n",
    "theorem aAllVec_getOr (P : AVal -> Bool) (v d : AVal) (i : Int)\n",
    "    (hv : aAllVec P v = true) (hd : P d = true) (hnoerr : ∀ e, P (AVal.err e) = false) :\n",
    "    P (aVecGetOr v (AVal.int i) d) = true := by\n",
    "  cases v with\n",
    "  | vec xs =>\n",
    "    simp only [aAllVec] at hv\n",
    "    simp only [aVecGetOr]\n",
    "    generalize hr : (if i < 0 then i + Int.ofNat xs.length else i) = ridx\n",
    "    by_cases hneg : ridx < 0\n",
    "    case pos => simp [hneg, hd]\n",
    "    case neg =>\n",
    "      simp only [hneg, ↓reduceIte]\n",
    "      cases hget : xs[ridx.toNat]? with\n",
    "      | none => exact hd\n",
    "      | some x =>\n",
    "        have hp : P x = true := aAllElems_getElemOpt P xs _ x hv hget\n",
    "        cases x with\n",
    "        | err e => rw [hnoerr e] at hp; contradiction\n",
    "        | _ => exact hp\n",
    "  | _ => simp [aAllVec] at hv\n",
    "theorem aAllVec_set (P : AVal -> Bool) (v x : AVal) (i : Int)\n",
    "    (hv : aAllVec P v = true) (hx : P x = true) :\n",
    "    aAllVec P (aVecSet v (AVal.int i) x) = true := by\n",
    "  cases v with\n",
    "  | vec xs =>\n",
    "    simp only [aAllVec] at hv\n",
    "    simp only [aVecSet]\n",
    "    generalize hr : (if i < 0 then i + Int.ofNat xs.length else i) = ridx\n",
    "    by_cases hneg : ridx < 0\n",
    "    case pos => simp [hneg, hv]\n",
    "    case neg => simp only [hneg, ↓reduceIte, aAllVec]; exact aAllElems_set P xs _ x hv hx\n",
    "  | _ => simp [aAllVec] at hv\n",
    "theorem aVecLen_set_vec (P : AVal -> Bool) (v x : AVal) (i : Int)\n",
    "    (hv : aAllVec P v = true) : aVecLen (aVecSet v (AVal.int i) x) = aVecLen v := by\n",
    "  cases v with\n",
    "  | vec xs =>\n",
    "    simp only [aVecSet]\n",
    "    generalize hr : (if i < 0 then i + Int.ofNat xs.length else i) = ridx\n",
    "    by_cases hneg : ridx < 0\n",
    "    case pos => simp [hneg]\n",
    "    case neg => simp [hneg, aVecLen]\n",
    "  | _ => simp [aAllVec] at hv\n"
  ));
}

/// Emits map/record association-list structural lemmas for remove, nodup, and length.
// local
[[nodiscard]] std::string xal_emit_prelude_t18_map_list() {
  return al_bytes_concat(al_list(
    "theorem aMapHasList_remove_imp (k x : AVal) (kvs : List (AVal × AVal))\n",
    "    (h : aMapHasList x (aMapRemoveList k kvs) = true) : aMapHasList x kvs = true := by\n",
    "  induction kvs with\n",
    "  | nil => simp [aMapRemoveList, aMapHasList] at h\n",
    "  | cons hd tl ih =>\n",
    "    obtain ⟨k1, v1⟩ := hd\n",
    "    simp only [aMapRemoveList] at h\n",
    "    split at h\n",
    "    case isTrue => simp only [aMapHasList]; split; rfl; exact ih h\n",
    "    case isFalse =>\n",
    "      simp only [aMapHasList] at h ⊢\n",
    "      split at h\n",
    "      case isTrue heq => simp [-aKeyEq, heq]\n",
    "      case isFalse hne => simp [-aKeyEq, hne]; exact ih h\n",
    "theorem aMapNoDupList_remove (k : AVal) (kvs : List (AVal × AVal))\n",
    "    (hnd : aMapNoDupList kvs = true) : aMapNoDupList (aMapRemoveList k kvs) = true := by\n",
    "  induction kvs with\n",
    "  | nil => rfl\n",
    "  | cons hd tl ih =>\n",
    "    obtain ⟨k1, v1⟩ := hd\n",
    "    simp only [aMapNoDupList, Bool.and_eq_true, Bool.not_eq_true'] at hnd\n",
    "    simp only [aMapRemoveList]\n",
    "    split\n",
    "    case isTrue => exact ih hnd.2\n",
    "    case isFalse =>\n",
    "      simp only [aMapNoDupList, Bool.and_eq_true, Bool.not_eq_true']\n",
    "      refine ⟨?_, ih hnd.2⟩\n",
    "      cases hh : aMapHasList k1 (aMapRemoveList k tl) with\n",
    "      | false => rfl\n",
    "      | true => have := aMapHasList_remove_imp k k1 tl hh; rw [hnd.1] at this; contradiction\n",
    "theorem aKeyEq_sym_iff (s : String) (k : AVal) : aKeyEq (AVal.sym s) k = true ↔ k = AVal.sym s := by\n",
    "  cases k <;> simp [aKeyEq, aValEq]; exact eq_comm\n",
    "theorem aKeyEq_sym_disjoint (s1 s2 : String) (hne : s1 ≠ s2) :\n",
    "    aKeysDisjoint (AVal.sym s1) (AVal.sym s2) := by\n",
    "  refine ⟨by simp [aKeyEq]; exact Ne.symm hne, fun k hk => ?_⟩\n",
    "  rw [aKeyEq_sym_iff] at hk; subst hk; simp [aKeyEq]; exact Ne.symm hne\n",
    "theorem aMapHasList_remove_sym_self (s : String) (kvs : List (AVal × AVal)) :\n",
    "    aMapHasList (AVal.sym s) (aMapRemoveList (AVal.sym s) kvs) = false := by\n",
    "  induction kvs with\n",
    "  | nil => rfl\n",
    "  | cons hd tl ih =>\n",
    "    obtain ⟨k1, v1⟩ := hd\n",
    "    simp only [aMapRemoveList]\n",
    "    cases hk : aKeyEq (AVal.sym s) k1 with\n",
    "    | true => exact ih\n",
    "    | false => simp [-aKeyEq, aMapHasList, hk, ih]\n",
    "theorem aMapRemoveList_len_not_has (k : AVal) (kvs : List (AVal × AVal))\n",
    "    (h : aMapHasList k kvs = false) : (aMapRemoveList k kvs).length = kvs.length := by\n",
    "  induction kvs with\n",
    "  | nil => rfl\n",
    "  | cons hd tl ih =>\n",
    "    obtain ⟨k1, v1⟩ := hd\n",
    "    simp only [aMapHasList] at h\n",
    "    cases hk : aKeyEq k k1 with\n",
    "    | true => simp [-aKeyEq, hk] at h\n",
    "    | false => simp [-aKeyEq, hk] at h; simp [-aKeyEq, aMapRemoveList, hk, ih h]\n",
    "theorem aMapRemoveList_len_sym_has (s : String) (kvs : List (AVal × AVal))\n",
    "    (hnd : aMapNoDupList kvs = true) (hhas : aMapHasList (AVal.sym s) kvs = true) :\n",
    "    (aMapRemoveList (AVal.sym s) kvs).length + 1 = kvs.length := by\n",
    "  induction kvs with\n",
    "  | nil => simp [aMapHasList] at hhas\n",
    "  | cons hd tl ih =>\n",
    "    obtain ⟨k1, v1⟩ := hd\n",
    "    simp only [aMapNoDupList, Bool.and_eq_true, Bool.not_eq_true'] at hnd\n",
    "    simp only [aMapHasList] at hhas\n",
    "    cases hk : aKeyEq (AVal.sym s) k1 with\n",
    "    | true =>\n",
    "      have hk1 : k1 = AVal.sym s := (aKeyEq_sym_iff s k1).mp hk\n",
    "      subst hk1\n",
    "      simp only [aMapRemoveList, hk, ↓reduceIte, List.length_cons]\n",
    "      rw [aMapRemoveList_len_not_has (AVal.sym s) tl hnd.1]\n",
    "    | false =>\n",
    "      simp [-aKeyEq, hk] at hhas\n",
    "      simp only [aMapRemoveList, hk, Bool.false_eq_true, ↓reduceIte, List.length_cons]\n",
    "      have := ih hnd.2 hhas; omega\n"
  ));
}

/// Emits map/record `AVal.sym`-keyed put and del preservation lemmas.
// local
[[nodiscard]] std::string xal_emit_prelude_t18_map_sym() {
  return al_bytes_concat(al_list(
    "theorem aIsMap_put_sym (m : AVal) (s : String) (v : AVal) (hm : aIsMap m = true) :\n",
    "    aIsMap (aMapPut m (AVal.sym s) v) = true := by\n",
    "  cases m <;> simp [aIsMap, aMapPut, aHasNaN] at hm ⊢\n",
    "theorem aIsMap_del_sym (m : AVal) (s : String) (hm : aIsMap m = true) :\n",
    "    aIsMap (aMapDel m (AVal.sym s)) = true := by\n",
    "  cases m <;> simp [aIsMap, aMapDel, aHasNaN] at hm ⊢\n",
    "theorem aMapNoDup_put_sym (m : AVal) (s : String) (v : AVal)\n",
    "    (hm : aIsMap m = true) (hnd : aMapNoDup m = true) :\n",
    "    aMapNoDup (aMapPut m (AVal.sym s) v) = true := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    simp only [aMapNoDup] at hnd\n",
    "    simp only [aMapPut, aHasNaN, aMapAnyDataTagCmp_sym, Bool.false_eq_true, ↓reduceIte, aMapNoDup, aMapNoDupList]\n",
    "    simp [aMapHasList_remove_sym_self, aMapNoDupList_remove _ _ hnd]\n",
    "  | _ => simp [aIsMap] at hm\n",
    "theorem aMapNoDup_del_sym (m : AVal) (s : String)\n",
    "    (hm : aIsMap m = true) (hnd : aMapNoDup m = true) :\n",
    "    aMapNoDup (aMapDel m (AVal.sym s)) = true := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    simp only [aMapNoDup] at hnd\n",
    "    simp only [aMapDel, aHasNaN, aMapAnyDataTagCmp_sym, Bool.false_eq_true, ↓reduceIte, aMapNoDup]\n",
    "    exact aMapNoDupList_remove _ _ hnd\n",
    "  | _ => simp [aIsMap] at hm\n",
    "theorem aMapHasB_put_sym_same (m : AVal) (s : String) (v : AVal) (hm : aIsMap m = true) :\n",
    "    aMapHasB (aMapPut m (AVal.sym s) v) (AVal.sym s) = true := by\n",
    "  cases m with\n",
    "  | map kvs => simp [aMapPut, aHasNaN, aMapHasB, aMapHasList, aKeyEq]\n",
    "  | _ => simp [aIsMap] at hm\n",
    "theorem aMapHasB_put_sym_ne (m : AVal) (s1 s2 : String) (v : AVal)\n",
    "    (hm : aIsMap m = true) (hne : s1 ≠ s2) :\n",
    "    aMapHasB (aMapPut m (AVal.sym s1) v) (AVal.sym s2) = aMapHasB m (AVal.sym s2) := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    have hd := aKeyEq_sym_disjoint s1 s2 hne\n",
    "    simp [-aKeyEq, aMapPut, aHasNaN, aMapHasB, aMapHasList, hd.1, aMapHasList_remove_ne _ _ _ hd]\n",
    "  | _ => simp [aIsMap] at hm\n",
    "theorem aMapGet_put_sym_same (m : AVal) (s : String) (v : AVal) (hm : aIsMap m = true) :\n",
    "    aMapGet (aMapPut m (AVal.sym s) v) (AVal.sym s) = v := by\n",
    "  cases m with\n",
    "  | map kvs => simp [aMapPut, aMapGet, aHasNaN, aMapGetList, aKeyEq]\n",
    "  | _ => simp [aIsMap] at hm\n",
    "theorem aMapGet_put_sym_ne (m : AVal) (s1 s2 : String) (v : AVal)\n",
    "    (hm : aIsMap m = true) (hne : s1 ≠ s2) :\n",
    "    aMapGet (aMapPut m (AVal.sym s1) v) (AVal.sym s2) = aMapGet m (AVal.sym s2) := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    have hd := aKeyEq_sym_disjoint s1 s2 hne\n",
    "    simp [-aKeyEq, aMapPut, aMapGet, aHasNaN, aMapGetList, hd.1, aMapGetList_remove_ne _ _ _ hd]\n",
    "  | _ => simp [aIsMap] at hm\n",
    "theorem aMapHasB_del_sym_same (m : AVal) (s : String) (hm : aIsMap m = true) :\n",
    "    aMapHasB (aMapDel m (AVal.sym s)) (AVal.sym s) = false := by\n",
    "  cases m with\n",
    "  | map kvs => simp [aMapDel, aHasNaN, aMapHasB, aMapHasList_remove_sym_self]\n",
    "  | _ => simp [aIsMap] at hm\n",
    "theorem aMapHasB_del_sym_ne (m : AVal) (s1 s2 : String)\n",
    "    (hm : aIsMap m = true) (hne : s1 ≠ s2) :\n",
    "    aMapHasB (aMapDel m (AVal.sym s1)) (AVal.sym s2) = aMapHasB m (AVal.sym s2) := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    have hd := aKeyEq_sym_disjoint s1 s2 hne\n",
    "    simp [aMapDel, aHasNaN, aMapHasB, aMapHasList_remove_ne _ _ _ hd]\n",
    "  | _ => simp [aIsMap] at hm\n",
    "theorem aMapGet_del_sym_ne (m : AVal) (s1 s2 : String)\n",
    "    (hm : aIsMap m = true) (hne : s1 ≠ s2) :\n",
    "    aMapGet (aMapDel m (AVal.sym s1)) (AVal.sym s2) = aMapGet m (AVal.sym s2) := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    have hd := aKeyEq_sym_disjoint s1 s2 hne\n",
    "    simp [aMapDel, aMapGet, aHasNaN, aMapGetList_remove_ne _ _ _ hd]\n",
    "  | _ => simp [aIsMap] at hm\n",
    "theorem aMapLenN_put_sym (m : AVal) (s : String) (v : AVal)\n",
    "    (hm : aIsMap m = true) (hnd : aMapNoDup m = true) :\n",
    "    aMapLenN (aMapPut m (AVal.sym s) v) = if aMapHasB m (AVal.sym s) then aMapLenN m else aMapLenN m + 1 := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    simp only [aMapNoDup] at hnd\n",
    "    simp only [aMapPut, aHasNaN, aMapAnyDataTagCmp_sym, Bool.false_eq_true, ↓reduceIte, aMapLenN, aMapHasB, List.length_cons]\n",
    "    by_cases hh : aMapHasList (AVal.sym s) kvs = true\n",
    "    case pos => have := aMapRemoveList_len_sym_has s kvs hnd hh; simp [hh, this]\n",
    "    case neg => have hf : aMapHasList (AVal.sym s) kvs = false := Bool.eq_false_iff.mpr hh; have := aMapRemoveList_len_not_has (AVal.sym s) kvs hf; simp [hf, this]\n",
    "  | _ => simp [aIsMap] at hm\n",
    "theorem aMapLenN_del_sym (m : AVal) (s : String)\n",
    "    (hm : aIsMap m = true) (hnd : aMapNoDup m = true) :\n",
    "    aMapLenN (aMapDel m (AVal.sym s)) = if aMapHasB m (AVal.sym s) then aMapLenN m - 1 else aMapLenN m := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    simp only [aMapNoDup] at hnd\n",
    "    simp only [aMapDel, aHasNaN, aMapAnyDataTagCmp_sym, Bool.false_eq_true, ↓reduceIte, aMapLenN, aMapHasB]\n",
    "    by_cases hh : aMapHasList (AVal.sym s) kvs = true\n",
    "    case pos => have := aMapRemoveList_len_sym_has s kvs hnd hh; simp [hh]; omega\n",
    "    case neg => have hf : aMapHasList (AVal.sym s) kvs = false := Bool.eq_false_iff.mpr hh; have := aMapRemoveList_len_not_has (AVal.sym s) kvs hf; simp [hf, this]\n",
    "  | _ => simp [aIsMap] at hm\n"
  ));
}

/// Emits map-value pair list and get-or lemmas.
// local
[[nodiscard]] std::string xal_emit_prelude_t18_mapvals_get() {
  return al_bytes_concat(al_list(
    "theorem aAllMapPairs_remove (P : AVal -> Bool) (k : AVal) (kvs : List (AVal × AVal))\n",
    "    (h : aAllMapPairs P kvs = true) : aAllMapPairs P (aMapRemoveList k kvs) = true := by\n",
    "  induction kvs with\n",
    "  | nil => rfl\n",
    "  | cons hd tl ih =>\n",
    "    obtain ⟨k1, v1⟩ := hd\n",
    "    simp only [aAllMapPairs, Bool.and_eq_true] at h\n",
    "    simp only [aMapRemoveList]\n",
    "    split\n",
    "    case isTrue => exact ih h.2\n",
    "    case isFalse => simp [aAllMapPairs, h.1, ih h.2]\n",
    "theorem aAllMapPairs_getList (P : AVal -> Bool) (k : AVal) (kvs : List (AVal × AVal))\n",
    "    (h : aAllMapPairs P kvs = true) (hh : aMapHasList k kvs = true) : P (aMapGetList k kvs) = true := by\n",
    "  induction kvs with\n",
    "  | nil => simp [aMapHasList] at hh\n",
    "  | cons hd tl ih =>\n",
    "    obtain ⟨k1, v1⟩ := hd\n",
    "    simp only [aAllMapPairs, Bool.and_eq_true] at h\n",
    "    simp only [aMapHasList] at hh\n",
    "    simp only [aMapGetList]\n",
    "    cases hk : aKeyEq k k1 with\n",
    "    | true => simp [-aKeyEq, h.1]\n",
    "    | false => simp [-aKeyEq, hk] at hh ⊢; exact ih h.2 hh\n",
    "theorem aAllMapPairs_getOrList (P : AVal -> Bool) (k d : AVal) (kvs : List (AVal × AVal))\n",
    "    (h : aAllMapPairs P kvs = true) (hd : P d = true) : P (aMapGetOrList k d kvs) = true := by\n",
    "  induction kvs with\n",
    "  | nil => exact hd\n",
    "  | cons p tl ih =>\n",
    "    obtain ⟨k1, v1⟩ := p\n",
    "    simp only [aAllMapPairs, Bool.and_eq_true] at h\n",
    "    simp only [aMapGetOrList]\n",
    "    split\n",
    "    case isTrue => exact h.1\n",
    "    case isFalse => exact ih h.2\n",
    "theorem aMapGetOrList_of_has (k d : AVal) (kvs : List (AVal × AVal))\n",
    "    (hh : aMapHasList k kvs = true) : aMapGetOrList k d kvs = aMapGetList k kvs := by\n",
    "  induction kvs with\n",
    "  | nil => simp [aMapHasList] at hh\n",
    "  | cons p tl ih =>\n",
    "    obtain ⟨k1, v1⟩ := p\n",
    "    simp only [aMapHasList] at hh\n",
    "    simp only [aMapGetOrList, aMapGetList]\n",
    "    cases hk : aKeyEq k k1 with\n",
    "    | true => simp [-aKeyEq]\n",
    "    | false => simp [-aKeyEq, hk] at hh ⊢; exact ih hh\n",
    "theorem aMapGetOrList_of_not_has (k d : AVal) (kvs : List (AVal × AVal))\n",
    "    (hh : aMapHasList k kvs = false) : aMapGetOrList k d kvs = d := by\n",
    "  induction kvs with\n",
    "  | nil => rfl\n",
    "  | cons p tl ih =>\n",
    "    obtain ⟨k1, v1⟩ := p\n",
    "    simp only [aMapHasList] at hh\n",
    "    cases hk : aKeyEq k k1 with\n",
    "    | true => simp [-aKeyEq, hk] at hh\n",
    "    | false => simp [-aKeyEq, hk] at hh; simp [-aKeyEq, aMapGetOrList, hk, ih hh]\n",
    "theorem aMapGetOr_sym_of_has (m : AVal) (s : String) (d : AVal)\n",
    "    (hm : aIsMap m = true) (hh : aMapHasB m (AVal.sym s) = true) (hnd : aIsErr d = false) :\n",
    "    aMapGetOr m (AVal.sym s) d = aMapGet m (AVal.sym s) := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    cases d <;> simp [aIsErr] at hnd\n",
    "    all_goals simp [aMapGetOr, aMapGet, aHasNaN, aMapHasB] at hh ⊢; exact aMapGetOrList_of_has _ _ _ hh\n",
    "  | _ => simp [aIsMap] at hm\n",
    "theorem aMapGetOr_sym_of_not_has (m : AVal) (s : String) (d : AVal)\n",
    "    (hm : aIsMap m = true) (hh : aMapHasB m (AVal.sym s) = false) (hnd : aIsErr d = false) :\n",
    "    aMapGetOr m (AVal.sym s) d = d := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    cases d <;> simp [aIsErr] at hnd\n",
    "    all_goals simp [aMapGetOr, aHasNaN, aMapHasB] at hh ⊢; exact aMapGetOrList_of_not_has _ _ _ hh\n",
    "  | _ => simp [aIsMap] at hm\n"
  ));
}

/// Emits map-value quantifier operations, checked write wrappers, and monotonicity lemmas.
// local
[[nodiscard]] std::string xal_emit_prelude_t18_mapvals_ops() {
  return al_bytes_concat(al_list(
    "theorem aAllMapVals_get_str (P : AVal -> Bool) (m : AVal) (k : List UInt8)\n",
    "    (hm : aAllMapVals P m = true) (hh : aMapHasB m (AVal.str k) = true) :\n",
    "    P (aMapGet m (AVal.str k)) = true := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    simp only [aAllMapVals] at hm; simp only [aMapHasB] at hh\n",
    "    simp only [aMapGet, aHasNaN, aMapAnyDataTagCmp_str, Bool.false_eq_true, ↓reduceIte]\n",
    "    exact aAllMapPairs_getList P (AVal.str k) kvs hm hh\n",
    "  | _ => simp [aAllMapVals] at hm\n",
    "theorem aAllMapVals_get_sym (P : AVal -> Bool) (m : AVal) (k : String)\n",
    "    (hm : aAllMapVals P m = true) (hh : aMapHasB m (AVal.sym k) = true) :\n",
    "    P (aMapGet m (AVal.sym k)) = true := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    simp only [aAllMapVals] at hm; simp only [aMapHasB] at hh\n",
    "    simp only [aMapGet, aHasNaN, aMapAnyDataTagCmp_sym, Bool.false_eq_true, ↓reduceIte]\n",
    "    exact aAllMapPairs_getList P (AVal.sym k) kvs hm hh\n",
    "  | _ => simp [aAllMapVals] at hm\n",
    "theorem aAllMapVals_getOr_str (P : AVal -> Bool) (m d : AVal) (k : List UInt8)\n",
    "    (hm : aAllMapVals P m = true) (hd : P d = true) (hnd : aIsErr d = false) :\n",
    "    P (aMapGetOr m (AVal.str k) d) = true := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    cases d <;> simp [aIsErr] at hnd\n",
    "    all_goals simp only [aAllMapVals] at hm; simp only [aMapGetOr, aHasNaN, aMapAnyDataTagCmp_str, Bool.false_eq_true, ↓reduceIte]; exact aAllMapPairs_getOrList P _ _ kvs hm hd\n",
    "  | _ => simp [aAllMapVals] at hm\n",
    "theorem aAllMapVals_getOr_sym (P : AVal -> Bool) (m d : AVal) (k : String)\n",
    "    (hm : aAllMapVals P m = true) (hd : P d = true) (hnd : aIsErr d = false) :\n",
    "    P (aMapGetOr m (AVal.sym k) d) = true := by\n",
    "  cases m with\n",
    "  | map kvs =>\n",
    "    cases d <;> simp [aIsErr] at hnd\n",
    "    all_goals simp only [aAllMapVals] at hm; simp only [aMapGetOr, aHasNaN, aMapAnyDataTagCmp_sym, Bool.false_eq_true, ↓reduceIte]; exact aAllMapPairs_getOrList P _ _ kvs hm hd\n",
    "  | _ => simp [aAllMapVals] at hm\n",
    "theorem aAllMapVals_put_str (P : AVal -> Bool) (m v : AVal) (k : List UInt8)\n",
    "    (hm : aAllMapVals P m = true) (hv : P v = true) :\n",
    "    aAllMapVals P (aMapPut m (AVal.str k) v) = true := by\n",
    "  cases m with\n",
    "  | map kvs => simp only [aAllMapVals] at hm; simp [aMapPut, aHasNaN, aAllMapVals, aAllMapPairs, hv, aAllMapPairs_remove P _ kvs hm]\n",
    "  | _ => simp [aAllMapVals] at hm\n",
    "theorem aAllMapVals_put_sym (P : AVal -> Bool) (m v : AVal) (k : String)\n",
    "    (hm : aAllMapVals P m = true) (hv : P v = true) :\n",
    "    aAllMapVals P (aMapPut m (AVal.sym k) v) = true := by\n",
    "  cases m with\n",
    "  | map kvs => simp only [aAllMapVals] at hm; simp [aMapPut, aHasNaN, aAllMapVals, aAllMapPairs, hv, aAllMapPairs_remove P _ kvs hm]\n",
    "  | _ => simp [aAllMapVals] at hm\n",
    "theorem aAllMapVals_del_str (P : AVal -> Bool) (m : AVal) (k : List UInt8)\n",
    "    (hm : aAllMapVals P m = true) : aAllMapVals P (aMapDel m (AVal.str k)) = true := by\n",
    "  cases m with\n",
    "  | map kvs => simp only [aAllMapVals] at hm; simp [aMapDel, aHasNaN, aAllMapVals, aAllMapPairs_remove P _ kvs hm]\n",
    "  | _ => simp [aAllMapVals] at hm\n",
    "theorem aAllMapVals_del_sym (P : AVal -> Bool) (m : AVal) (k : String)\n",
    "    (hm : aAllMapVals P m = true) : aAllMapVals P (aMapDel m (AVal.sym k)) = true := by\n",
    "  cases m with\n",
    "  | map kvs => simp only [aAllMapVals] at hm; simp [aMapDel, aHasNaN, aAllMapVals, aAllMapPairs_remove P _ kvs hm]\n",
    "  | _ => simp [aAllMapVals] at hm\n",
    "theorem aAllMapVals_get_isSym (P : AVal -> Bool) (m k : AVal)\n",
    "    (hm : aAllMapVals P m = true) (hk : aIsSym k = true) (hh : aMapHasB m k = true) :\n",
    "    P (aMapGet m k) = true := by\n",
    "  cases k with | sym s => exact aAllMapVals_get_sym P m s hm hh | _ => simp [aIsSym] at hk\n",
    "theorem aAllMapVals_getOr_isSym (P : AVal -> Bool) (m d k : AVal)\n",
    "    (hm : aAllMapVals P m = true) (hk : aIsSym k = true) (hd : P d = true) (hnd : aIsErr d = false) :\n",
    "    P (aMapGetOr m k d) = true := by\n",
    "  cases k with | sym s => exact aAllMapVals_getOr_sym P m d s hm hd hnd | _ => simp [aIsSym] at hk\n",
    "theorem aAllMapVals_put_isSym (P : AVal -> Bool) (m v k : AVal)\n",
    "    (hm : aAllMapVals P m = true) (hk : aIsSym k = true) (hv : P v = true) :\n",
    "    aAllMapVals P (aMapPut m k v) = true := by\n",
    "  cases k with | sym s => exact aAllMapVals_put_sym P m v s hm hv | _ => simp [aIsSym] at hk\n",
    "theorem aAllMapVals_del_isSym (P : AVal -> Bool) (m k : AVal)\n",
    "    (hm : aAllMapVals P m = true) (hk : aIsSym k = true) :\n",
    "    aAllMapVals P (aMapDel m k) = true := by\n",
    "  cases k with | sym s => exact aAllMapVals_del_sym P m s hm | _ => simp [aIsSym] at hk\n",
    "def aVecSetChecked (P : AVal -> Bool) (v i x : AVal)\n",
    "    (_hx : P x = true := by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | (grind [aAllList_car, aAllList_nth, aAllList_headOr, aAllVec_ref, aAllVec_getOr, aAllMapVals_get_str, aAllMapVals_get_sym, aAllMapVals_get_isSym, aAllMapVals_getOr_str, aAllMapVals_getOr_sym, aAllMapVals_getOr_isSym, aFix61Pred, aFix61Pred_unbox, aFix61Pred_in61, aFix61Pred_noErr, aIntPred, aIntPred_unbox, aIntPred_noErr, aStrPred, aStrPred_unbox, aStrPred_noErr, aSymPred, aSymPred_val, aSymPred_noErr]) | (simp_all; omega)) : AVal :=\n",
    "  aVecSet v i x\n",
    "@[simp] theorem aVecSetChecked_eq (P : AVal -> Bool) (v i x : AVal) (hx : P x = true) :\n",
    "    aVecSetChecked P v i x hx = aVecSet v i x := rfl\n",
    "def aMapPutChecked (P : AVal -> Bool) (m k x : AVal)\n",
    "    (_hx : P x = true := by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | (grind [aAllList_car, aAllList_nth, aAllList_headOr, aAllVec_ref, aAllVec_getOr, aAllMapVals_get_str, aAllMapVals_get_sym, aAllMapVals_get_isSym, aAllMapVals_getOr_str, aAllMapVals_getOr_sym, aAllMapVals_getOr_isSym, aFix61Pred, aFix61Pred_unbox, aFix61Pred_in61, aFix61Pred_noErr, aIntPred, aIntPred_unbox, aIntPred_noErr, aStrPred, aStrPred_unbox, aStrPred_noErr, aSymPred, aSymPred_val, aSymPred_noErr]) | (simp_all; omega)) : AVal :=\n",
    "  aMapPut m k x\n",
    "@[simp] theorem aMapPutChecked_eq (P : AVal -> Bool) (m k x : AVal) (hx : P x = true) :\n",
    "    aMapPutChecked P m k x hx = aMapPut m k x := rfl\n",
    "theorem aAllList_mono (P Q : AVal -> Bool) (h : ∀ x, P x = true → Q x = true) : ∀ (xs : AVal),\n",
    "    aAllList P xs = true → aAllList Q xs = true\n",
    "  | AVal.nil, _ => rfl\n",
    "  | AVal.pair hd tl, hx => by simp only [aAllList, Bool.and_eq_true] at hx ⊢; exact ⟨h hd hx.1, aAllList_mono P Q h tl hx.2⟩\n",
    "  | AVal.int _, hx => by simp [aAllList] at hx\n",
    "  | AVal.float _, hx => by simp [aAllList] at hx\n",
    "  | AVal.str _, hx => by simp [aAllList] at hx\n",
    "  | AVal.sym _, hx => by simp [aAllList] at hx\n",
    "  | AVal.vec _, hx => by simp [aAllList] at hx\n",
    "  | AVal.rawStruct _ _ _, hx => by simp [aAllList] at hx\n",
    "  | AVal.i64vec _, hx => by simp [aAllList] at hx\n",
    "  | AVal.f64vec _, hx => by simp [aAllList] at hx\n",
    "  | AVal.f32vec _, hx => by simp [aAllList] at hx\n",
    "  | AVal.i32vec _, hx => by simp [aAllList] at hx\n",
    "  | AVal.u8vec _, hx => by simp [aAllList] at hx\n",
    "  | AVal.map _, hx => by simp [aAllList] at hx\n",
    "  | AVal.err _, hx => by simp [aAllList] at hx\n",
    "  | AVal.strbuf _, hx => by simp [aAllList] at hx\n",
    "theorem aAllElems_mono (P Q : AVal -> Bool) (h : ∀ x, P x = true → Q x = true) (xs : List AVal)\n",
    "    (hx : aAllElems P xs = true) : aAllElems Q xs = true := by\n",
    "  induction xs with\n",
    "  | nil => rfl\n",
    "  | cons hd tl ih => simp only [aAllElems, Bool.and_eq_true] at hx ⊢; exact ⟨h hd hx.1, ih hx.2⟩\n",
    "theorem aAllVec_mono (P Q : AVal -> Bool) (h : ∀ x, P x = true → Q x = true) (v : AVal)\n",
    "    (hv : aAllVec P v = true) : aAllVec Q v = true := by\n",
    "  cases v with | vec xs => exact aAllElems_mono P Q h xs hv | _ => simp [aAllVec] at hv\n",
    "theorem aAllMapPairs_mono (P Q : AVal -> Bool) (h : ∀ x, P x = true → Q x = true) (kvs : List (AVal × AVal))\n",
    "    (hm : aAllMapPairs P kvs = true) : aAllMapPairs Q kvs = true := by\n",
    "  induction kvs with\n",
    "  | nil => rfl\n",
    "  | cons p tl ih => obtain ⟨k, v⟩ := p; simp only [aAllMapPairs, Bool.and_eq_true] at hm ⊢; exact ⟨h v hm.1, ih hm.2⟩\n",
    "theorem aAllMapVals_mono (P Q : AVal -> Bool) (h : ∀ x, P x = true → Q x = true) (m : AVal)\n",
    "    (hm : aAllMapVals P m = true) : aAllMapVals Q m = true := by\n",
    "  cases m with | map kvs => exact aAllMapPairs_mono P Q h kvs hm | _ => simp [aAllMapVals] at hm\n"
  ));
}

/// Concatenates all Wave-T18 prelude definitions and proved lemmas for the final prelude stage.
[[nodiscard]] std::string xal_emit_prelude_t18() {
  return al_bytes_concat(al_list(
    xal_emit_prelude_t18_core(),
    xal_emit_prelude_t18_list(),
    xal_emit_prelude_t18_vec(),
    xal_emit_prelude_t18_map_list(),
    xal_emit_prelude_t18_map_sym(),
    xal_emit_prelude_t18_mapvals_get(),
    xal_emit_prelude_t18_mapvals_ops()
  ));
}

/// Export list of all Wave-T18 prelude declarations re-exported into each self-test namespace.
[[nodiscard]] std::string xal_emit_prelude_t18_exports() {
  return al_bytes_concat(al_list(
    " aUnboxInt aUnboxStr aUnboxBool aIntPred aFix61Pred aStrPred aSymPred ",
    "aIntPred_unbox aFix61Pred_unbox aFix61Pred_in61 aStrPred_unbox aSymPred_val ",
    "aIntPred_noErr aFix61Pred_noErr aStrPred_noErr aSymPred_noErr ",
    "aAllList aAllElems aAllVec aAllMapPairs aAllMapVals aAllPvecTrie aAllPvecNode aAllPvec ",
    "aLenAcc_shift aAllList_car aAllList_cdr aAllList_cons aAllList_headOr aAllList_nthNat aAllList_nth ",
    "aAllList_append aAllList_revAcc aAllList_reverse ",
    "aAllElems_getElemOpt aAllElems_set aAllVec_ref aAllVec_getOr aAllVec_set aVecLen_set_vec ",
    "aMapHasList_remove_imp aMapNoDupList_remove aKeyEq_sym_iff aKeyEq_sym_disjoint ",
    "aMapHasList_remove_sym_self aMapRemoveList_len_not_has aMapRemoveList_len_sym_has ",
    "aIsMap_put_sym aIsMap_del_sym aMapNoDup_put_sym aMapNoDup_del_sym ",
    "aMapHasB_put_sym_same aMapHasB_put_sym_ne aMapGet_put_sym_same aMapGet_put_sym_ne ",
    "aMapHasB_del_sym_same aMapHasB_del_sym_ne aMapGet_del_sym_ne aMapLenN_put_sym aMapLenN_del_sym ",
    "aAllMapPairs_remove aAllMapPairs_getList aAllMapPairs_getOrList ",
    "aMapGetOrList_of_has aMapGetOrList_of_not_has aMapGetOr_sym_of_has aMapGetOr_sym_of_not_has ",
    "aAllMapVals_get_str aAllMapVals_get_sym aAllMapVals_getOr_str aAllMapVals_getOr_sym ",
    "aAllMapVals_put_str aAllMapVals_put_sym aAllMapVals_del_str aAllMapVals_del_sym ",
    "aAllMapVals_get_isSym aAllMapVals_getOr_isSym aAllMapVals_put_isSym aAllMapVals_del_isSym ",
    "aVecSetChecked aVecSetChecked_eq aMapPutChecked aMapPutChecked_eq aAllList_mono aAllElems_mono aAllVec_mono aAllMapPairs_mono aAllMapVals_mono"
  ));
}

/// Comma-separated lemma list handed to `grind` for container and record obligation discharge.
[[nodiscard]] std::string xal_t18_grind_base() {
  return al_cat("aAllList_car, aAllList_cdr, aAllList_cons, aAllList_headOr, aAllList_nth, aAllList_append, aAllList_reverse, ", "aAllVec_ref, aAllVec_getOr, aAllVec_set, aVecLen_set_vec, aVecSetChecked_eq, aMapPutChecked_eq, ", "aAllMapVals_get_str, aAllMapVals_get_sym, aAllMapVals_get_isSym, aAllMapVals_getOr_str, aAllMapVals_getOr_sym, aAllMapVals_getOr_isSym, ", "aAllMapVals_put_str, aAllMapVals_put_sym, aAllMapVals_put_isSym, aAllMapVals_del_str, aAllMapVals_del_sym, aAllMapVals_del_isSym, ", "aIsMap_put_sym, aIsMap_del_sym, aMapNoDup_put_sym, aMapNoDup_del_sym, ", "aMapHasB_put_sym_same, aMapHasB_put_sym_ne, aMapGet_put_sym_same, aMapGet_put_sym_ne, ", "aMapHasB_del_sym_same, aMapHasB_del_sym_ne, aMapGet_del_sym_ne, aMapLenN_put_sym, aMapLenN_del_sym, ", "aMapGetOr_sym_of_has, aMapGetOr_sym_of_not_has, ", "aFix61Pred, aFix61Pred_unbox, aFix61Pred_in61, aFix61Pred_noErr, ", "aIntPred, aIntPred_unbox, aIntPred_noErr, aStrPred, aStrPred_unbox, aStrPred_noErr, ", "aSymPred, aSymPred_val, aSymPred_noErr, aIn61, aIsInt, aIsStr, aIsSym, aIsMap, aIsErr, ", "aUnboxInt, aUnboxStr, aUnboxBool, aLenAcc");
}

/// Collects `aIsRec_<h>` and `aIsRecRef_<h>` names for every shape in `rmap`, for `grind` hints.
[[nodiscard]] std::vector<std::string> xal_t18_rec_pred_names(auto rmap) {
  if (al_is_null(rmap)) {
    return {};
  } else {
    return xal_t18_rec_pred_names_loop(al_map_keys(rmap), rmap, nullptr);
  }
}

/// Loop of xal-t18-rec-pred-names over registered shape names.
// local
[[nodiscard]] std::vector<std::string> xal_t18_rec_pred_names_loop(auto ks, auto rmap, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else {
    const auto sn = al_head(ks);
    const auto h = al_sub(sn, al_len(xal_t15_rec_pfx()), al_len(sn));
    const auto ri = al_get(rmap, sn);
    const auto acc1 = al_cons(al_cat("aIsRec_", h), acc);
    const auto acc2 = al_if(xal_t18_rinfo_refined_p(ri), [&]() { return al_cons(al_cat("aIsRecRef_", h), acc1); }, [&]() { return acc1; });
    return xal_t18_rec_pred_names_loop(al_tail(ks), rmap, acc2);
  }
}

/// Builds the full `grind [...]` argument list combining base T18 lemmas and active record predicates.
[[nodiscard]] std::string xal_t18_grind_args(auto tenv) {
  const auto rns = xal_t18_rec_pred_names(xal_tenv_rmap(tenv));
  if (al_list_empty(rns)) {
    return xal_t18_grind_base();
  } else {
    return al_cat(xal_join(rns, ", "), ", ", xal_t18_grind_base());
  }
}

/// Builds the auto-discharge tactic string for `_h_reqN` and `_h_recN` binders.
[[nodiscard]] std::string xal_t18_req_tac(auto tenv) {
  return al_cat("by first | rfl | decide | omega | (simp_all; done) | (simp_all; omega) | ", "(grind [", xal_t18_grind_args(tenv), "]) | ", "(simp_all [Int.fdiv_eq_ediv, Int.fmod_eq_emod]; omega)");
}

/// True when a record shape info `#(sname closed fields)` carries at least one field refinement predicate.
[[nodiscard]] bool xal_t18_rinfo_refined_p(auto ri) {
  if (al_is_null(ri)) {
    return false;
  } else {
    return xal_t18_fields_refined_p(al_at_c<2>(ri));
  }
}

/// Loop of xal-t18-rinfo-refined-p over canonical field vectors.
// local
[[nodiscard]] bool xal_t18_fields_refined_p(auto fs) {
  if (al_is_null(fs)) {
    return false;
  } else if (!al_is_null(al_at_c<5>(al_head(fs)))) {
    return true;
  } else {
    return xal_t18_fields_refined_p(al_tail(fs));
  }
}

/// Translates an integer arithmetic expression over `binder` (an `Int` variable) into Lean `Int` syntax, or nil.
// local
[[nodiscard]] std::optional<std::string> xal_t18_int_term(auto e, auto binder, std::string bvar, AlSym bkind) {
  if (al_is_int(e) && (!al_is_f64(e))) {
    return xal_lean_int(e);
  } else if (al_eq(e, binder) && al_eq(bkind, al_sym("int"))) {
    return bvar;
  } else if (!(al_is_pair(e) && al_truthy(xal_proper_list_p(e)) && al_is_sym(al_head(e)))) {
    return std::nullopt;
  } else {
    const auto hd = al_head(e);
    const auto args = al_tail(e);
    const auto n = xal_proper_list_len(al_tail(e));
    if ((al_eq(hd, al_sym("string-length")) || al_eq(hd, al_sym("len"))) &&
      (n == int64_t{1}) &&
      al_eq(al_head(args), binder) &&
      al_eq(bkind, al_sym("str"))) {
      return al_cat("(Int.ofNat (", bvar, ").length)");
    } else if (al_eq(hd, al_sym("-")) && (n == int64_t{1})) {
      const auto a = xal_t18_int_term(al_head(args), binder, bvar, bkind);
      if (al_is_null(a)) {
        return std::nullopt;
      } else {
        return al_cat("(0 - ", a, ")");
      }
    } else if (al_truthy(al_member(hd, sexp(al_sym("+"), al_sym("-"), al_sym("*")))) && (n == int64_t{2})) {
      const auto a = xal_t18_int_term(al_nth(int64_t{0}, args), binder, bvar, bkind);
      const auto b = xal_t18_int_term(al_nth(int64_t{1}, args), binder, bvar, bkind);
      if (al_is_null(a) || al_is_null(b)) {
        return std::nullopt;
      } else {
        return al_cat("(", a, " ", al_str(hd), " ", b, ")");
      }
    } else if (al_truthy(al_member(hd, sexp(al_sym("/"), al_sym("mod")))) &&
      (n == int64_t{2}) &&
      al_is_int(al_nth(int64_t{1}, args)) &&
      (!(al_is_f64(al_nth(int64_t{1}, args)))) &&
      (!(al_nth(int64_t{1}, args) == int64_t{0}))) {
      const auto a = xal_t18_int_term(al_nth(int64_t{0}, args), binder, bvar, bkind);
      if (al_is_null(a)) {
        return std::nullopt;
      } else {
        return al_cat("(", (al_eq(hd, al_sym("/")) ? "Int.fdiv" : "Int.fmod"), " ", a, " ", xal_lean_int(al_nth(int64_t{1}, args)), ")");
      }
    } else {
      return std::nullopt;
    }
  }
}

/// Translates a boolean refinement predicate over `binder` of kind `'int`, `'str`, or `'sym` into a Lean `Bool` expr.
[[nodiscard]] std::optional<std::string> xal_t18_pred_bool(auto p, auto binder, std::string bvar, AlSym bkind) {
  if (al_eq(p, true)) {
    return "true";
  } else if (al_is_null(p)) {
    return "false";
  } else if (!(al_is_pair(p) && al_truthy(xal_proper_list_p(p)) && al_is_sym(al_head(p)))) {
    return std::nullopt;
  } else {
    const auto hd = al_head(p);
    const auto args = al_tail(p);
    const auto n = xal_proper_list_len(al_tail(p));
    if ((al_eq(hd, al_sym("and")) || al_eq(hd, al_sym("or"))) && (n >= int64_t{1})) {
      return xal_t18_pred_bool_join(
        args,
        binder,
        bvar,
        bkind,
        (al_eq(hd, al_sym("and")) ? al_str(" && ") : al_str(" || ")),
        nullptr
      );
    } else if (al_eq(hd, al_sym("not")) && (n == int64_t{1})) {
      const auto r = xal_t18_pred_bool(al_head(args), binder, bvar, bkind);
      if (al_is_null(r)) {
        return std::nullopt;
      } else {
        return al_cat("(!", r, ")");
      }
    } else if (al_truthy(al_member(hd, sexp(al_sym("<"), al_sym("<="), al_sym(">"), al_sym(">="), al_sym("=")))) &&
      (n == int64_t{2})) {
      const auto a = xal_t18_int_term(al_nth(int64_t{0}, args), binder, bvar, bkind);
      const auto b = xal_t18_int_term(al_nth(int64_t{1}, args), binder, bvar, bkind);
      const auto op = [&]() -> AlVal {
        const auto xar_case_k = hd;
        if (al_equal(xar_case_k, al_sym("<"))) {
          return "<";
        } else if (al_equal(xar_case_k, al_sym("<="))) {
          return "≤";
        } else if (al_equal(xar_case_k, al_sym(">"))) {
          return ">";
        } else if (al_equal(xar_case_k, al_sym(">="))) {
          return "≥";
        } else {
          return "=";
        }
      }();
      if (al_is_null(a) || al_is_null(b)) {
        return std::nullopt;
      } else {
        return al_cat("(decide (", a, " ", op, " ", b, "))");
      }
    } else if ((al_eq(hd, al_sym("eq")) || al_eq(hd, al_sym("equal"))) &&
      (n == int64_t{2}) &&
      al_eq(bkind, al_sym("sym"))) {
      const auto a = al_nth(int64_t{0}, args);
      const auto b = al_nth(int64_t{1}, args);
      const auto sn = [&]() -> AlVal {
        if (al_eq(a, binder) && (!al_is_null(xal_t12_symlit_name(b)))) {
          return xal_t12_symlit_name(b);
        } else if (al_eq(b, binder) && (!al_is_null(xal_t12_symlit_name(a)))) {
          return xal_t12_symlit_name(a);
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(sn)) {
        return std::nullopt;
      } else {
        return al_cat("(decide (", bvar, " = AVal.sym ", xal_lean_str(sn), "))");
      }
    } else if (al_eq(hd, al_sym("equal")) && (n == int64_t{2}) && al_eq(bkind, al_sym("str"))) {
      const auto a = al_nth(int64_t{0}, args);
      const auto b = al_nth(int64_t{1}, args);
      const auto sv = [&]() -> AlVal {
        if (al_eq(a, binder) && al_is_str(b)) {
          return b;
        } else if (al_eq(b, binder) && al_is_str(a)) {
          return a;
        } else {
          return nullptr;
        }
      }();
      if (al_is_null(sv)) {
        return std::nullopt;
      } else {
        return al_cat("(decide (", bvar, " = ", xal_lean_bytes(sv), "))");
      }
    } else {
      return std::nullopt;
    }
  }
}

/// Joins a non-empty list of boolean predicate expressions with `&&` or `||`.
// local
[[nodiscard]] std::optional<std::string> xal_t18_pred_bool_join(auto ps, auto binder, std::string bvar, AlSym bkind, std::string op, auto acc) {
  if (al_is_null(ps)) {
    const auto xs = al_reverse(acc);
    if (al_is_null(al_tail(xs))) {
      return al_head(xs);
    } else {
      return al_cat("(", xal_join(xs, op), ")");
    }
  } else {
    const auto r = xal_t18_pred_bool(al_head(ps), binder, bvar, bkind);
    if (al_is_null(r)) {
      return std::nullopt;
    } else {
      return xal_t18_pred_bool_join(al_tail(ps), binder, bvar, bkind, op, al_cons(r, acc));
    }
  }
}

/// Maps a refined alias base type symbol to its `(pred-wrapper . bkind)` pair, or nil if unmodelled.
[[nodiscard]] AlVal xal_t18_base_wrap(auto base) {
  if (!(al_is_sym(base) && (!al_is_null(base)))) {
    return nullptr;
  } else {
    const auto s = al_string_downcase(al_str(base));
    if (al_equal(s, "i64") || al_equal(s, "fixnum")) {
      return al_cons("aFix61Pred", al_sym("int"));
    } else if (al_equal(s, "int") || al_equal(s, "integer")) {
      return al_cons("aIntPred", al_sym("int"));
    } else if (al_equal(s, "str") || al_equal(s, "string")) {
      return al_cons("aStrPred", al_sym("str"));
    } else if (al_equal(s, "sym") || al_equal(s, "symbol")) {
      return al_cons("aSymPred", al_sym("sym"));
    } else {
      return nullptr;
    }
  }
}

/// Builds the Lean `AVal -> Bool` predicate term for `(base binder preds)` (nil if outside the modelled subset).
[[nodiscard]] std::optional<std::string> xal_t18_elem_pred_lean(auto base, auto binder, auto preds) {
  const auto bw = xal_t18_base_wrap(base);
  if (al_is_null(bw) || al_is_null(preds)) {
    return std::nullopt;
  } else {
    const auto bvar = xal_lean_var(binder);
    const auto body = xal_t18_pred_bool_join(preds, binder, bvar, al_tail(bw), " && ", nullptr);
    if (al_is_null(body)) {
      return std::nullopt;
    } else {
      return al_cat("(", al_head(bw), " (fun ", bvar, " => ", body, "))");
    }
  }
}

/// Translates a T15 record field's refinement list over `__xal_fld` into a Lean `Bool` expression on `rd`, or `'bad`.
[[nodiscard]] AlVal xal_t18_rec_field_ref_lean(auto base, auto preds, std::string rd) {
  const auto lp = xal_t18_elem_pred_lean(base, al_sym("__xal_fld"), preds);
  if (al_is_null(lp)) {
    return al_sym("bad");
  } else {
    return al_cat("(", lp, " ", rd, ")");
  }
}

/// Recognizes the internal refined-container type marker `(__xal_t18_ctr ...)`.
[[nodiscard]] bool xal_t18_ctr_type_p(auto ty) {
  return (al_is_pair(ty) && al_eq(al_head(ty), al_sym("__xal_t18_ctr")));
}

/// Recognizes an internal Wave-T18 contract form `(__xal_t18_all ...)` or `(__xal_t18_rec ...)`.
[[nodiscard]] bool xal_t18_contract_head_p(auto hd) {
  return (al_eq(hd, al_sym("__xal_t18_all")) || al_eq(hd, al_sym("__xal_t18_rec")));
}

/// True when `ty` mentions any refined alias or inline refinement anywhere inside it.
[[nodiscard]] bool xal_t18_has_ref_anywhere_p(auto ty, auto amap, auto tmap, int64_t depth) {
  if (depth <= int64_t{0}) {
    return true;
  } else if (al_is_sym(ty) && (!al_is_null(ty))) {
    return (al_has(amap, ty) && al_eq(al_head(al_get(amap, ty)), al_sym("refine")));
  } else if (!(al_is_pair(ty) && al_truthy(xal_proper_list_p(ty)))) {
    return false;
  } else if (al_eq(al_head(ty), al_sym("quote"))) {
    return false;
  } else if (al_truthy(xal_t12_refine_form_p(ty, tmap))) {
    return true;
  } else {
    return xal_t18_has_ref_list_p(al_tail(ty), amap, tmap, al_fx_sub(depth, int64_t{1}));
  }
}

/// Loop of xal-t18-has-ref-anywhere-p across a list of type arguments.
// local
[[nodiscard]] bool xal_t18_has_ref_list_p(auto xs, auto amap, auto tmap, int64_t depth) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xal_t18_has_ref_anywhere_p(al_head(xs), amap, tmap, depth)) {
    return true;
  } else {
    return xal_t18_has_ref_list_p(al_tail(xs), amap, tmap, depth);
  }
}

/// Maps an unrefined map key type symbol to its supported internal kind (`'str`, `'sym`, `'int`), or nil.
// local
[[nodiscard]] AlVal xal_t18_map_key_kind(auto kty) {
  if (!(al_is_sym(kty) && (!al_is_null(kty)))) {
    return nullptr;
  } else {
    const auto s = al_string_downcase(al_str(kty));
    if (al_equal(s, "str") || al_equal(s, "string")) {
      return al_sym("str");
    } else if (al_equal(s, "sym") || al_equal(s, "symbol")) {
      return al_sym("sym");
    } else if (al_equal(s, "i64") ||
      al_equal(s, "fixnum") ||
      al_equal(s, "int") ||
      al_equal(s, "integer")) {
      return al_sym("int");
    } else {
      return nullptr;
    }
  }
}

/// True when `hs` is a built-in container or compound type head where an unmodelled nested refinement must fail closed.
[[nodiscard]] bool xal_t18_compound_ctr_head_p(std::string hs) {
  return (!(al_is_null(al_member(hs, sexp("list", "vec", "vector", "pvec", "map", "pair", "tuple", "or", "pid", "future")))));
}

/// Resolves a refined-element container type `(list R)` / `(vec R)` / `(pvec R)` / `(map K R)` into
/// `(vec 'ok new-type fact)`, `(vec 'none)` when `ty` is not a refined container, or `(vec nil err-msg)`
/// when `ty` uses an unmodelled nested/key/inline refined container shape (fail closed).
[[nodiscard]] std::vector<AlVal> xal_t18_rw_container(auto ty, auto subject, auto amap, auto tmap) {
  if (!(al_is_pair(ty) && al_truthy(xal_proper_list_p(ty)) && al_is_sym(al_head(ty)))) {
    return std::vector<AlVal>{al_sym("none")};
  } else {
    const auto hs = xal_unbang_type_str(al_head(ty));
    const auto args = al_tail(ty);
    const auto n = xal_proper_list_len(args);
    if ((al_equal(hs, "list") ||
        al_equal(hs, "vec") ||
        al_equal(hs, "vector") ||
        al_equal(hs, "pvec")) &&
      (n == int64_t{1})) {
      const auto elem = al_head(args);
      const auto ck = [&]() -> AlVal {
        if (al_equal(hs, "list")) {
          return al_sym("list");
        } else if (al_equal(hs, "pvec")) {
          return al_sym("pvec");
        } else {
          return al_sym("vec");
        }
      }();
      return xal_t18_rw_ctr_elem(ty, ck, nullptr, elem, subject, amap, tmap);
    } else if (al_equal(hs, "map") && (n == int64_t{2})) {
      const auto kty = al_nth(int64_t{0}, args);
      const auto vty = al_nth(int64_t{1}, args);
      if (xal_t18_has_ref_anywhere_p(kty, amap, tmap, int64_t{16})) {
        return std::vector<AlVal>{
          nullptr,
          al_cat("Lean verify error: refined map key type in ", al_format_sexp(ty), " is not modelled; only map value refinements are supported"),
        };
      } else if (!(xal_t18_has_ref_anywhere_p(vty, amap, tmap, int64_t{16}))) {
        return std::vector<AlVal>{al_sym("none")};
      } else if (al_is_null(xal_t18_map_key_kind(kty))) {
        return std::vector<AlVal>{
          nullptr,
          al_cat("Lean verify error: map key type ", al_format_sexp(kty), " in refined map ", al_format_sexp(ty), " is not modelled"),
        };
      } else {
        return xal_t18_rw_ctr_elem(ty, al_sym("map"), kty, vty, subject, amap, tmap);
      }
    } else if ((xal_t18_compound_ctr_head_p(hs) || al_equal(hs, "?")) &&
      xal_t18_has_ref_anywhere_p(ty, amap, tmap, int64_t{16})) {
      return std::vector<AlVal>{
        nullptr,
        al_cat("Lean verify error: refined alias nested inside ", al_format_sexp(ty), " is not modelled; only top-level (list R), (vec R), (pvec R), and (map K R) are supported"),
      };
    } else {
      return std::vector<AlVal>{al_sym("none")};
    }
  }
}

/// Validates and lowers the refined element type `elem` of container kind `ck` (`list`/`vec`/`pvec`/`map`).
// local
[[nodiscard]] std::vector<AlVal> xal_t18_rw_ctr_elem(auto ty, auto ck, auto kty, auto elem, auto subject, auto amap, auto tmap) {
  if (!(xal_t18_has_ref_anywhere_p(elem, amap, tmap, int64_t{16}))) {
    return std::vector<AlVal>{al_sym("none")};
  } else if (al_truthy(xal_t12_refine_form_p(elem, tmap))) {
    return std::vector<AlVal>{
      nullptr,
      al_cat("Type error: inline refinement inside container ", al_format_sexp(ty), " is not allowed; declare a (type ...) alias"),
    };
  } else if (!(al_is_sym(elem) &&
    (!al_is_null(elem)) &&
    al_has(amap, elem) &&
    al_eq(al_head(al_get(amap, elem)), al_sym("refine")))) {
    return std::vector<AlVal>{
      nullptr,
      al_cat("Lean verify error: nested refined container ", al_format_sexp(ty), " is not modelled; only single-level refined containers are supported"),
    };
  } else {
    const auto al = al_get(amap, elem);
    const auto res = xal_t12_resolve_refine(
      al_tail(al),
      amap,
      tmap,
      al_put(AlMap{}, elem, true),
      int64_t{32}
    );
    if (al_is_null(al_head(res))) {
      return std::vector<AlVal>{nullptr, al_tail(res)};
    } else {
      const auto base = al_head(al_tail(res));
      const auto binder = al_head(al_tail(al_tail(al)));
      const auto preds = al_tail(al_tail(res));
      const auto lp = xal_t18_elem_pred_lean(base, binder, preds);
      if (al_is_null(xal_t18_base_wrap(base))) {
        return std::vector<AlVal>{
          nullptr,
          al_cat("Lean verify error: refined container element base type ", al_str(base), " in ", al_format_sexp(ty), " is not modelled"),
        };
      } else if (al_is_null(lp)) {
        return std::vector<AlVal>{
          nullptr,
          al_cat("Lean verify error: refinement predicate on ", al_str(elem), " inside container ", al_format_sexp(ty), " is outside the modelled subset"),
        };
      } else {
        const auto nty = al_if(al_eq(ck, al_sym("map")), [&]() { return al_list(al_sym("__xal_t18_ctr"), al_sym("map"), kty, base, binder, preds); }, [&]() { return al_list(al_sym("__xal_t18_ctr"), ck, base, binder, preds); });
        const auto fact = al_list(
          al_sym("__xal_t18_all"),
          al_list(al_sym("quote"), al_list(ck, base, binder, preds)),
          subject
        );
        return std::vector<AlVal>{al_sym("ok"), nty, fact};
      }
    }
  }
}

/// Rejects any refined container appearing in a struct or ADT field type (only function boundaries are modelled).
[[nodiscard]] std::optional<std::string> xal_t18_check_field_ctr(auto ty, auto amap, auto tmap) {
  if (al_is_pair(ty) &&
    al_truthy(xal_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    xal_t18_compound_ctr_head_p(xal_unbang_type_str(al_head(ty))) &&
    xal_t18_has_ref_anywhere_p(ty, amap, tmap, int64_t{16})) {
    return al_cat("Lean verify error: refined container ", al_format_sexp(ty), " is only modelled at function parameter and return boundaries");
  } else {
    return std::nullopt;
  }
}

/// Resolves an internal `(__xal_t18_ctr ...)` marker into its internal typed kind descriptor.
[[nodiscard]] AlVal xal_t18_ctr_kind(auto ty) {
  const auto ck = al_nth(int64_t{1}, ty);
  const auto is_map = al_eq(ck, al_sym("map"));
  const auto kty = al_if(al_truthy(is_map), [&]() { return al_nth(int64_t{2}, ty); }, [&]() { return nullptr; });
  const auto base = al_if(al_truthy(is_map), [&]() { return al_nth(int64_t{3}, ty); }, [&]() { return al_nth(int64_t{2}, ty); });
  const auto binder = al_if(al_truthy(is_map), [&]() { return al_nth(int64_t{4}, ty); }, [&]() { return al_nth(int64_t{3}, ty); });
  const auto preds = al_if(al_truthy(is_map), [&]() { return al_nth(int64_t{5}, ty); }, [&]() { return al_nth(int64_t{4}, ty); });
  const auto bw = xal_t18_base_wrap(base);
  const auto lp = xal_t18_elem_pred_lean(base, binder, preds);
  if (al_is_null(bw) || al_is_null(lp)) {
    return nullptr;
  } else {
    const auto ek = al_tail(bw);
    if (al_eq(ck, al_sym("list"))) {
      return al_list(al_sym("rlist"), ek, base, binder, preds, lp);
    } else if (al_eq(ck, al_sym("vec"))) {
      return al_list(al_sym("rvec"), ek, base, binder, preds, lp);
    } else if (al_eq(ck, al_sym("pvec"))) {
      return al_list(al_sym("rpvec"), ek, base, binder, preds, lp);
    } else if (al_eq(ck, al_sym("map"))) {
      const auto kk = xal_t18_map_key_kind(kty);
      if (al_is_null(kk)) {
        return nullptr;
      } else {
        return al_list(al_sym("rmap"), kk, ek, base, binder, preds, lp);
      }
    } else {
      return nullptr;
    }
  }
}

/// True when `k` is one of the Wave-T18 AVal-backed container or record kinds.
[[nodiscard]] bool xal_t18_aval_kind_p(auto k) {
  return (al_is_pair(k) &&
    al_truthy(al_member(al_head(k), sexp(al_sym("rlist"), al_sym("rvec"), al_sym("rpvec"), al_sym("rmap"), al_sym("rec")))));
}

/// Boundary compatibility for Wave-T18 kinds: same container tag and scalar element/key kind (Lean proves pred entailment).
[[nodiscard]] bool xal_t18_kind_flow_ok_p(auto actual, auto expected) {
  return (al_is_pair(actual) &&
    al_is_pair(expected) &&
    al_eq(al_head(actual), al_head(expected)) &&
    al_truthy([&]() -> AlVal {
      if (al_truthy(al_member(al_head(actual), sexp(al_sym("rlist"), al_sym("rvec"), al_sym("rpvec"))))) {
        return al_equal(al_head(al_tail(actual)), al_head(al_tail(expected)));
      } else if (al_eq(al_head(actual), al_sym("rmap"))) {
        return (al_equal(al_nth(int64_t{1}, actual), al_nth(int64_t{1}, expected)) &&
          al_equal(al_nth(int64_t{2}, actual), al_nth(int64_t{2}, expected)));
      } else if (al_eq(al_head(actual), al_sym("rec"))) {
        return al_equal(al_head(al_tail(actual)), al_head(al_tail(expected)));
      } else {
        return nullptr;
      }
    }()));
}

/// Maps an internal `(__xal_t18_ctr ...)` type to its shallow AVal runtime guard predicate name.
[[nodiscard]] std::string xal_t18_ctr_aval_pred(auto ty) {
  const auto ck = al_nth(int64_t{1}, ty);
  if (al_eq(ck, al_sym("list"))) {
    return "aIsList";
  } else if (al_eq(ck, al_sym("pvec"))) {
    return "aIsPvec";
  } else if (al_eq(ck, al_sym("map"))) {
    return "aIsMap";
  } else {
    return "aIsVec";
  }
}

/// Translates `(__xal_t18_all '(ck base binder preds) subj)` into a Lean `Prop` (`aAll* P subj = true`).
[[nodiscard]] std::optional<std::string> xal_t18_all_prop(auto args, auto vt, auto tsigs, auto tenv) {
  if (!((xal_proper_list_len(args) == int64_t{2}) &&
    al_is_pair(al_nth(int64_t{0}, args)) &&
    al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("quote")) &&
    al_is_pair(al_tail(al_nth(int64_t{0}, args))) &&
    (xal_proper_list_len(al_head(al_tail(al_nth(int64_t{0}, args)))) == int64_t{4}))) {
    return std::nullopt;
  } else {
    const auto meta = al_head(al_tail(al_nth(int64_t{0}, args)));
    const auto ck = al_nth(int64_t{0}, meta);
    const auto base = al_nth(int64_t{1}, meta);
    const auto binder = al_nth(int64_t{2}, meta);
    const auto preds = al_nth(int64_t{3}, meta);
    const auto subj = al_nth(int64_t{1}, args);
    const auto lp = xal_t18_elem_pred_lean(base, binder, preds);
    const auto rs = xal_contract_term(subj, vt, tsigs, tenv, nullptr);
    const auto qfn = [&]() -> AlVal {
      if (al_eq(ck, al_sym("list"))) {
        return "aAllList";
      } else if (al_eq(ck, al_sym("vec"))) {
        return "aAllVec";
      } else if (al_eq(ck, al_sym("pvec"))) {
        return "aAllPvec";
      } else if (al_eq(ck, al_sym("map"))) {
        return "aAllMapVals";
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(lp) || al_is_null(rs) || al_is_null(qfn)) {
      return std::nullopt;
    } else {
      return al_cat("(", qfn, " ", lp, " ", al_tail(rs), " = true)");
    }
  }
}

/// Translates `(__xal_t18_rec 'sname subj)` into a Lean `Prop` (`aIsRecRef_<h> subj = true` or `aIsRec_<h> subj = true`).
[[nodiscard]] std::optional<std::string> xal_t18_rec_prop(auto args, auto vt, auto tsigs, auto tenv) {
  if (!((xal_proper_list_len(args) == int64_t{2}) &&
    al_is_pair(al_nth(int64_t{0}, args)) &&
    al_eq(al_head(al_nth(int64_t{0}, args)), al_sym("quote")) &&
    al_is_pair(al_tail(al_nth(int64_t{0}, args))) &&
    al_is_sym(al_head(al_tail(al_nth(int64_t{0}, args)))))) {
    return std::nullopt;
  } else {
    const auto sn_sym = al_head(al_tail(al_nth(int64_t{0}, args)));
    const auto subj = al_nth(int64_t{1}, args);
    const auto sn = al_string_downcase(al_str(sn_sym));
    const auto rmap = xal_tenv_rmap(tenv);
    const auto ri = al_if(al_is_null(rmap), [&]() { return nullptr; }, [&]() { return al_map_get_or(rmap, sn, nullptr); });
    const auto rs = xal_contract_term(subj, vt, tsigs, tenv, nullptr);
    if (al_is_null(ri) || al_is_null(rs) || (!al_truthy(xal_t15_rec_sym_ok_p(sn)))) {
      return std::nullopt;
    } else {
      const auto h = al_sub(sn, al_len(xal_t15_rec_pfx()), al_len(sn));
      const auto pfx = (xal_t18_rinfo_refined_p(ri) ? "aIsRecRef_" : "aIsRec_");
      return al_cat("(", pfx, h, " ", al_tail(rs), " = true)");
    }
  }
}

/// Marks `sym` as a known non-null refined list in `vt` (key 17).
[[nodiscard]] AlVal xal_t18_vt_mark_nonnull(auto vt, auto sym) {
  if (al_is_sym(sym)) {
    return al_put(vt, int64_t{17}, al_put(al_map_get_or(vt, int64_t{17}, AlMap{}), sym, true));
  } else {
    return vt;
  }
}

/// True when `sym` is statically known non-null in `vt` (either key 17 or minimum length >= 1).
[[nodiscard]] bool xal_t18_vt_nonnull_p(auto vt, auto sym) {
  return (al_is_sym(sym) &&
    (al_has(al_map_get_or(vt, int64_t{17}, AlMap{}), sym) ||
      al_truthy([&]() -> AlVal {
        const auto ml = xal_vt_get_vlen_min(vt, sym);
        return ((!al_is_null(ml)) && (ml >= int64_t{1}));
      }())));
}

/// Records that map/record `msym` is statically known to contain key `kexpr` in `vt` (key 18).
[[nodiscard]] AlVal xal_t18_vt_mark_has(auto vt, auto msym, auto kexpr) {
  if (al_is_sym(msym)) {
    return al_put(vt, int64_t{18}, al_cons(al_cons(msym, kexpr), al_map_get_or(vt, int64_t{18}, nullptr)));
  } else {
    return vt;
  }
}

/// True when `(has msym kexpr)` is recorded in `vt` (key 18).
[[nodiscard]] bool xal_t18_vt_has_p(auto vt, auto msym, auto kexpr) {
  return (al_is_sym(msym) &&
    xal_t18_has_list_p(al_map_get_or(vt, int64_t{18}, nullptr), msym, kexpr));
}

/// Scans recorded `(map-sym . key-expr)` presence pairs.
// local
[[nodiscard]] bool xal_t18_has_list_p(auto xs, auto msym, auto kexpr) {
  if (al_is_null(xs)) {
    return false;
  } else if (al_eq(al_head(al_head(xs)), msym) && al_equal(al_tail(al_head(xs)), kexpr)) {
    return true;
  } else {
    return xal_t18_has_list_p(al_tail(xs), msym, kexpr);
  }
}

/// Clears Wave-T18 non-null and key-presence facts referencing `sym` when `sym` is rebound.
[[nodiscard]] AlVal xal_t18_vt_clear(auto vt, auto sym) {
  const auto m17 = al_map_get_or(vt, int64_t{17}, AlMap{});
  const auto l18 = al_map_get_or(vt, int64_t{18}, nullptr);
  const auto vt1 = al_if(al_has(m17, sym), [&]() { return al_put(vt, int64_t{17}, al_del(m17, sym)); }, [&]() { return vt; });
  if (al_is_null(l18)) {
    return vt1;
  } else {
    return al_put(vt1, int64_t{18}, xal_t18_drop_has(l18, sym, nullptr));
  }
}

/// Drops any key-presence pair whose map or key mentions `sym`.
// local
[[nodiscard]] AlVal xal_t18_drop_has(auto xs, auto sym, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(xs);
    return xal_t18_drop_has(
      al_tail(xs),
      sym,
      al_if((al_eq(al_head(p), sym) || al_eq(al_tail(p), sym)), [&]() { return acc; }, [&]() { return al_cons(p, acc); })
    );
  }
}

/// True when any parameter type in `ptypes` is a refined `(map sym R)` container.
// local
[[nodiscard]] bool xal_t18_has_sym_rmap_p(auto ptypes) {
  if (!al_is_pair(ptypes)) {
    return false;
  } else if (xal_t18_ctr_type_p(al_head(ptypes)) &&
    al_eq(al_nth(int64_t{1}, al_head(ptypes)), al_sym("map")) &&
    al_eq(xal_t18_map_key_kind(al_nth(int64_t{2}, al_head(ptypes))), al_sym("sym"))) {
    return true;
  } else {
    return xal_t18_has_sym_rmap_p(al_tail(ptypes));
  }
}

/// Collects `(param . pred-name)` pairs for unrefined record parameters and `sym` keys of refined sym-maps.
[[nodiscard]] AlVal xal_t18_rec_param_facts(auto params, auto ptypes, auto rmap, auto acc) {
  return xal_t18_rec_param_facts_in(params, ptypes, rmap, xal_t18_has_sym_rmap_p(ptypes), acc);
}

/// Loop of xal-t18-rec-param-facts over parallel parameter name and type lists.
// local
[[nodiscard]] AlVal xal_t18_rec_param_facts_in(auto params, auto ptypes, auto rmap, bool need_sym, auto acc) {
  if (al_is_null(params) || al_is_null(ptypes)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(params);
    const auto pt = al_head(ptypes);
    const auto sn = al_if((al_is_sym(pt) && (!al_is_null(pt))), [&]() { return al_string_downcase(al_str(pt)); }, [&]() { return ""; });
    const auto ri = al_if(((!al_is_null(rmap)) && al_truthy(xal_t15_rec_sym_ok_p(sn))), [&]() { return al_map_get_or(rmap, sn, nullptr); }, [&]() { return nullptr; });
    const auto is_sym = al_and(need_sym, [&]() -> AlVal { return (al_equal(sn, "sym") || al_equal(sn, "symbol")); });
    return xal_t18_rec_param_facts_in(
      al_tail(params),
      al_tail(ptypes),
      rmap,
      need_sym,
      [&]() -> AlVal {
        if ((!al_is_null(ri)) && (!xal_t18_rinfo_refined_p(ri))) {
          return al_cons(al_cons(p, al_cat("aIsRec_", al_sub(sn, al_len(xal_t15_rec_pfx()), al_len(sn)))), acc);
        } else if (al_truthy(is_sym)) {
          return al_cons(al_cons(p, "aIsSym"), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Emits a `@[simp, grind =] private theorem __xal_inv_<lname>` recording the return invariant of a record/refined-container helper.
[[nodiscard]] std::string xal_t18_emit_inv_theorem(std::string lname, auto params, auto pkinds, auto ptypes, auto ret_ty, auto ret_k, auto vfacts, auto rfacts, auto reqs, auto vt0, auto tsigs, auto tenv, auto has_reqs, auto single_inv_spec) {
  const auto inv_prop_fn = xal_t18_ret_inv_prop(ret_k, "X", xal_tenv_rmap(tenv));
  if (al_is_null(inv_prop_fn)) {
    return "";
  } else {
    const auto rparams = xal_contract_req_params(reqs, int64_t{0}, vt0, tsigs, tenv, nullptr);
    if (al_is_null(al_head(rparams))) {
      return "";
    } else {
      const auto tpstr = xal_fmt_typed_params_loop(params, pkinds, nullptr);
      const auto vlstrs = xal_vlen_spec_binders(vfacts, int64_t{0}, nullptr);
      const auto rcstrs = xal_t18_rec_spec_binders(rfacts, int64_t{0}, nullptr);
      const auto fixstrs = al_if(xal_t18_needs_fix61_p(ptypes, ret_ty, xal_tenv_rmap(tenv)), [&]() { return xal_fix61_spec_binders(params, ptypes, int64_t{0}, nullptr); }, [&]() { return nullptr; });
      const auto rstrs = xal_append_fast(
        vlstrs,
        xal_append_fast(rcstrs, xal_append_fast(al_tail(rparams), fixstrs))
      );
      const auto all_binders = [&]() -> AlVal {
        if (al_is_null(rstrs)) {
          return tpstr;
        } else if (al_len(tpstr) == int64_t{0}) {
          return xal_join(rstrs, " ");
        } else {
          return al_cat(tpstr, " ", xal_join(rstrs, " "));
        }
      }();
      const auto pnames = xal_fmt_param_names(params, nullptr);
      const auto vlnames = xal_vlen_arg_names(vfacts, int64_t{0}, nullptr);
      const auto rcnames = xal_t18_rec_arg_names(rfacts, int64_t{0}, nullptr);
      const auto reqnames = al_if(al_truthy(has_reqs), [&]() { return xal_rec_req_names(reqs, int64_t{0}, nullptr); }, [&]() { return nullptr; });
      const auto rnames = xal_join(xal_append_fast(vlnames, xal_append_fast(rcnames, reqnames)), " ");
      const auto call_args = [&]() -> AlVal {
        if ((al_len(pnames) == int64_t{0}) && (al_len(rnames) == int64_t{0})) {
          return "";
        } else if (al_len(pnames) == int64_t{0}) {
          return rnames;
        } else if (al_len(rnames) == int64_t{0}) {
          return pnames;
        } else {
          return al_cat(pnames, " ", rnames);
        }
      }();
      const auto call_rhs = al_if((al_len(call_args) == int64_t{0}), [&]() { return al_cat(lname, "_typed"); }, [&]() { return al_cat(lname, "_typed ", call_args); });
      const auto spec_rhs = al_if((al_len(call_args) == int64_t{0}), [&]() { return al_cat(lname, "_spec"); }, [&]() { return al_cat(lname, "_spec ", call_args); });
      const auto prop = xal_t18_ret_inv_prop(ret_k, call_rhs, xal_tenv_rmap(tenv));
      const auto sig_binders = al_if((al_len(all_binders) == int64_t{0}), [&]() { return ""; }, [&]() { return al_cat(" ", all_binders); });
      const auto gargs = xal_t18_grind_args(tenv);
      if (al_is_null(prop) || (!al_is_null(fixstrs))) {
        return "";
      } else if (al_truthy(single_inv_spec)) {
        return al_cat("@[simp, grind =] private theorem __xal_inv_", lname, sig_binders, " :\n", "    ", prop, " :=\n", "  ", spec_rhs, "\n\n");
      } else {
        return al_cat("set_option linter.unusedSimpArgs false in\n", "@[simp, grind =] private theorem __xal_inv_", lname, sig_binders, " :\n", "    ", prop, " := by\n", "  (try unfold ", lname, "_typed at *); first | rfl | decide | (simp_all; done) | (try grind [", gargs, "])\n\n");
      }
    }
  }
}

/// Emits auto-discharged `(_h_recN : aIsRec_<h> p = true := by ...)` binders on `_typed` definitions.
[[nodiscard]] AlVal xal_t18_rec_typed_binders(auto rfacts, auto idx, auto tenv, auto acc) {
  if (al_is_null(rfacts)) {
    return al_reverse(acc);
  } else {
    const auto rf = al_head(rfacts);
    const auto lv = xal_lean_var(al_head(rf));
    const auto pn = al_tail(rf);
    return xal_t18_rec_typed_binders(
      al_tail(rfacts),
      al_fx_add(idx, int64_t{1}),
      tenv,
      al_cons(al_cat("(_h_rec", al_str(idx), " : ", pn, " ", lv, " = true := ", xal_t18_req_tac(tenv), ")"), acc)
    );
  }
}

/// Emits `(_h_recN : aIsRec_<h> p = true)` hypothesis binders on `_spec` and `__xal_inv_*` theorems.
[[nodiscard]] AlVal xal_t18_rec_spec_binders(auto rfacts, auto idx, auto acc) {
  if (al_is_null(rfacts)) {
    return al_reverse(acc);
  } else {
    const auto rf = al_head(rfacts);
    const auto lv = xal_lean_var(al_head(rf));
    const auto pn = al_tail(rf);
    return xal_t18_rec_spec_binders(
      al_tail(rfacts),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cat("(_h_rec", al_str(idx), " : ", pn, " ", lv, " = true)"), acc)
    );
  }
}

/// Generates ordered `_h_rec0`, `_h_rec1`, ... hypothesis names forwarded to `_typed`.
[[nodiscard]] AlVal xal_t18_rec_arg_names(auto rfacts, auto idx, auto acc) {
  if (al_is_null(rfacts)) {
    return al_reverse(acc);
  } else {
    return xal_t18_rec_arg_names(
      al_tail(rfacts),
      al_fx_add(idx, int64_t{1}),
      al_cons(al_cat("_h_rec", al_str(idx)), acc)
    );
  }
}

/// Returns the invariant `Prop` string for a record or refined-container return value `call-rhs`, or nil.
[[nodiscard]] std::optional<std::string> xal_t18_ret_inv_prop(auto ret_k, std::string call_rhs, auto rmap) {
  if (!al_is_pair(ret_k)) {
    return std::nullopt;
  } else if (al_eq(al_head(ret_k), al_sym("rec"))) {
    const auto sn = al_head(al_tail(ret_k));
    const auto ri = al_if(al_is_null(rmap), [&]() { return nullptr; }, [&]() { return al_map_get_or(rmap, sn, nullptr); });
    if (al_is_null(ri)) {
      return std::nullopt;
    } else {
      return al_cat((xal_t18_rinfo_refined_p(ri) ? "aIsRecRef_" : "aIsRec_"), al_sub(sn, al_len(xal_t15_rec_pfx()), al_len(sn)), " (", call_rhs, ") = true");
    }
  } else if (al_eq(al_head(ret_k), al_sym("rlist"))) {
    return al_cat("aAllList ", al_nth(int64_t{5}, ret_k), " (", call_rhs, ") = true");
  } else if (al_eq(al_head(ret_k), al_sym("rvec"))) {
    return al_cat("aAllVec ", al_nth(int64_t{5}, ret_k), " (", call_rhs, ") = true");
  } else if (al_eq(al_head(ret_k), al_sym("rpvec"))) {
    return al_cat("aAllPvec ", al_nth(int64_t{5}, ret_k), " (", call_rhs, ") = true");
  } else if (al_eq(al_head(ret_k), al_sym("rmap"))) {
    return al_cat("aAllMapVals ", al_nth(int64_t{6}, ret_k), " (", call_rhs, ") = true");
  } else {
    return std::nullopt;
  }
}

/// True when any parameter or return type is a record or refined container needing fix61 bounds on `i64` params.
[[nodiscard]] bool xal_t18_needs_fix61_p(auto ptypes, auto ret_ty, auto rmap) {
  return (xal_t18_ty_rec_or_ctr_p(ret_ty, rmap) || xal_t18_any_rec_or_ctr_p(ptypes, rmap));
}

/// True when one type is a record shape or refined-container marker.
// local
[[nodiscard]] bool xal_t18_ty_rec_or_ctr_p(auto ty, auto rmap) {
  return (xal_t18_ctr_type_p(ty) ||
    (al_is_sym(ty) &&
      (!al_is_null(ty)) &&
      al_truthy(xal_t15_rec_sym_ok_p(al_string_downcase(al_str(ty)))) &&
      (!al_is_null(rmap)) &&
      al_has(rmap, al_string_downcase(al_str(ty)))));
}

/// Loop of xal-t18-ty-rec-or-ctr-p across a list of types.
// local
[[nodiscard]] bool xal_t18_any_rec_or_ctr_p(auto tys, auto rmap) {
  if (!al_is_pair(tys)) {
    return false;
  } else if (xal_t18_ty_rec_or_ctr_p(al_head(tys), rmap)) {
    return true;
  } else {
    return xal_t18_any_rec_or_ctr_p(al_tail(tys), rmap);
  }
}

/// Seeds purity lexical bindings with key-size 1 for runtime-guarded exact scalar parameters (`str`, `sym`, `i64`, `int`).
[[nodiscard]] AlVal xal_t18_pure_add_typed_params(auto params, auto ptypes, auto acc) {
  if (al_is_null(params)) {
    return acc;
  } else {
    const auto p = al_head(params);
    const auto pt = al_if(al_is_pair(ptypes), [&]() { return al_head(ptypes); }, [&]() { return nullptr; });
    const auto s = al_if((al_is_sym(pt) && (!al_is_null(pt))), [&]() { return al_string_downcase(al_str(pt)); }, [&]() { return ""; });
    const auto v = al_if(al_truthy(al_member(s, sexp("str", "string", "sym", "symbol", "i64", "fixnum", "int", "integer"))), [&]() { return int64_t{1}; }, [&]() { return true; });
    return xal_t18_pure_add_typed_params(
      al_tail(params),
      al_if(al_is_pair(ptypes), [&]() { return al_tail(ptypes); }, [&]() { return nullptr; }),
      al_put(acc, p, v)
    );
  }
}

/// True when any defun in the program uses a refined record or refined-element container (for forgery audits).
[[nodiscard]] bool xal_t18_has_refined_types_p(auto defuns, auto rmap) {
  if (al_is_null(defuns)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto d = al_head(defuns);
    return (xal_t18_ty_refined_p(al_at_c<4>(d), rmap) || xal_t18_any_refined_p(al_at_c<3>(d), rmap));
  }())) {
    return true;
  } else {
    return xal_t18_has_refined_types_p(al_tail(defuns), rmap);
  }
}

/// True when `ty` is a refined-element container or a refined-field record shape.
// local
[[nodiscard]] bool xal_t18_ty_refined_p(auto ty, auto rmap) {
  return (xal_t18_ctr_type_p(ty) ||
    (al_is_sym(ty) &&
      (!al_is_null(ty)) &&
      al_truthy(xal_t15_rec_sym_ok_p(al_string_downcase(al_str(ty)))) &&
      (!al_is_null(rmap)) &&
      xal_t18_rinfo_refined_p(al_map_get_or(rmap, al_string_downcase(al_str(ty)), nullptr))));
}

/// Loop of xal-t18-ty-refined-p over a list of types.
// local
[[nodiscard]] bool xal_t18_any_refined_p(auto tys, auto rmap) {
  if (!al_is_pair(tys)) {
    return false;
  } else if (xal_t18_ty_refined_p(al_head(tys), rmap)) {
    return true;
  } else {
    return xal_t18_any_refined_p(al_tail(tys), rmap);
  }
}

/// Boxes a typed Lean expression `s` of kind `k` into an `AVal` term, or nil if unboxable.
[[nodiscard]] std::optional<std::string> xal_t18_box(auto k, std::string s) {
  const auto bk = xal_strip_utd(k);
  if (al_eq(bk, al_sym("int"))) {
    return al_cat("(AVal.int ", s, ")");
  } else if (al_eq(bk, al_sym("str"))) {
    return al_cat("(AVal.str ", s, ")");
  } else if (al_eq(bk, al_sym("bool")) || al_eq(bk, al_sym("tbool"))) {
    return al_cat("(aBool ", s, ")");
  } else if (al_truthy(xal_t12_symish_p(bk)) || xal_t18_aval_kind_p(bk) || al_eq(bk, al_sym("aval"))) {
    return s;
  } else if (al_truthy(xal_opt_kind_p(bk))) {
    const auto inner = xal_t18_box(al_head(al_tail(bk)), "__xal_ov");
    if (al_is_null(inner)) {
      return std::nullopt;
    } else {
      return al_cat("(match ", s, " with | none => AVal.nil | some __xal_ov => ", inner, ")");
    }
  } else {
    return std::nullopt;
  }
}

/// Unboxes an `AVal` term `s` into kind `k`, returning `(cons k lean-str)` or nil.
[[nodiscard]] AlVal xal_t18_unbox(auto k, std::string s) {
  if (al_eq(k, al_sym("int"))) {
    return al_cons(al_sym("int"), al_cat("(aUnboxInt ", s, ")"));
  } else if (al_eq(k, al_sym("str"))) {
    return al_cons(al_sym("str"), al_cat("(aUnboxStr ", s, ")"));
  } else if (al_eq(k, al_sym("bool"))) {
    return al_cons(al_sym("tbool"), al_cat("(aUnboxBool ", s, ")"));
  } else if (al_truthy(xal_t12_symish_p(k)) || xal_t18_aval_kind_p(k)) {
    return al_cons(k, s);
  } else if (al_truthy(xal_opt_kind_p(k))) {
    const auto in = xal_t18_unbox(al_head(al_tail(k)), "__xal_ov");
    if (al_is_null(in)) {
      return nullptr;
    } else {
      return al_cons(k, al_cat("(match ", s, " with | AVal.nil => none | __xal_ov => some ", al_tail(in), ")"));
    }
  } else {
    return nullptr;
  }
}

/// Translates a subexpression via either `xal-typed-expr` (`in-c` nil) or `xal-contract-term` (`in-c` t).
// local
[[nodiscard]] AlVal xal_t18_sub(auto e, auto vt, auto tsigs, auto tenv, auto ek, bool in_c) {
  if (in_c) {
    return xal_contract_term(e, vt, tsigs, tenv, ek);
  } else {
    return xal_typed_expr(e, vt, tsigs, tenv, nullptr, ek);
  }
}

/// Accepts only runtime-validated kinds (never unvalidated `(utd . K)` or truthiness-only `'tbool`).
// local
[[nodiscard]] bool xal_t18_exact_kind_ok_p(auto actual, auto expected) {
  return ((!al_truthy(xal_utd_p(actual))) &&
    (!(al_eq(actual, al_sym("tbool")))) &&
    (al_equal(actual, expected) ||
      al_truthy(xal_t12_symset_flow_ok_p(actual, expected)) ||
      xal_t18_kind_flow_ok_p(actual, expected)));
}

/// Translates and boxes a list of elements at kind `ek`.
// local
[[nodiscard]] AlVal xal_t18_box_list(auto xs, auto ek, auto vt, auto tsigs, auto tenv, bool in_c, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto r = xal_t18_sub(al_head(xs), vt, tsigs, tenv, ek, in_c);
    if (al_is_null(r) || (!(xal_t18_exact_kind_ok_p(al_head(r), ek)))) {
      return al_cons(nullptr, nullptr);
    } else {
      const auto bx = xal_t18_box(al_head(r), al_tail(r));
      if (al_is_null(bx)) {
        return al_cons(nullptr, nullptr);
      } else {
        return xal_t18_box_list(al_tail(xs), ek, vt, tsigs, tenv, in_c, al_cons(bx, acc));
      }
    }
  }
}

/// Translates a `(map k1 v1 ...)` literal for a refined `(rmap kk ek ...)` type using `aMapPutChecked`.
// local
[[nodiscard]] std::optional<std::string> xal_t18_rmap_lit(auto xs, auto kk, auto ek, std::string lp, auto vt, auto tsigs, auto tenv, bool in_c, std::string acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_null(al_tail(xs))) {
    return std::nullopt;
  } else {
    const auto rk = xal_t18_sub(al_head(xs), vt, tsigs, tenv, kk, in_c);
    const auto rv = xal_t18_sub(al_head(al_tail(xs)), vt, tsigs, tenv, ek, in_c);
    if (al_is_null(rk) ||
      al_is_null(rv) ||
      (!(xal_t18_exact_kind_ok_p(al_head(rk), kk))) ||
      (!(xal_t18_exact_kind_ok_p(al_head(rv), ek)))) {
      return std::nullopt;
    } else {
      const auto bk = xal_t18_box(al_head(rk), al_tail(rk));
      const auto bv = xal_t18_box(al_head(rv), al_tail(rv));
      if (al_is_null(bk) || al_is_null(bv)) {
        return std::nullopt;
      } else {
        return xal_t18_rmap_lit(
          al_tail(al_tail(xs)),
          kk,
          ek,
          lp,
          vt,
          tsigs,
          tenv,
          in_c,
          al_cat("(aMapPutChecked ", lp, " ", acc, " ", bk, " ", bv, ")")
        );
      }
    }
  }
}

/// Translates a `(map ':k1 v1 ...)` literal for a record `(rec sname)` type using `aMapPut`.
// local
[[nodiscard]] std::optional<std::string> xal_t18_rec_lit(auto xs, auto ri, auto vt, auto tsigs, auto tenv, bool in_c, std::string acc) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_null(al_tail(xs))) {
    return std::nullopt;
  } else {
    const auto kstr = xal_t15_lit_key(al_head(xs));
    if (al_is_null(kstr)) {
      return std::nullopt;
    } else {
      const auto f = xal_t18_find_field(al_at_c<2>(ri), kstr);
      const auto fk = al_if(al_is_null(f), [&]() { return nullptr; }, [&]() { return xal_type_kind(al_at_c<2>(f), xal_tenv_smap(tenv), xal_tenv_dmap(tenv)); });
      const auto rv = xal_t18_sub(al_head(al_tail(xs)), vt, tsigs, tenv, fk, in_c);
      if (al_is_null(rv) || ((!al_is_null(fk)) && (!(xal_t18_exact_kind_ok_p(al_head(rv), fk))))) {
        return std::nullopt;
      } else {
        const auto bv = xal_t18_box(al_head(rv), al_tail(rv));
        if (al_is_null(bv)) {
          return std::nullopt;
        } else {
          return xal_t18_rec_lit(
            al_tail(al_tail(xs)),
            ri,
            vt,
            tsigs,
            tenv,
            in_c,
            al_cat("(aMapPut ", acc, " (AVal.sym ", xal_lean_str(kstr), ") ", bv, ")")
          );
        }
      }
    }
  }
}

/// Looks up canonical record field info by lowercased keyword key string.
// local
[[nodiscard]] AlVal xal_t18_find_field(auto fs, std::string k) {
  if (al_is_null(fs)) {
    return nullptr;
  } else if (al_equal(al_at_c<0>(al_head(fs)), k)) {
    return al_head(fs);
  } else {
    return xal_t18_find_field(al_tail(fs), k);
  }
}

/// Translates record operations (`get`, `get-or`, `has`, `put`, `del`, `len`) on a record receiver `r0` of kind `(rec sname)`.
// local
[[nodiscard]] AlVal xal_t18_rec_op(auto hd, auto args, auto len, auto r0, auto vt, auto tsigs, auto tenv, auto prop_ctx, bool in_c) {
  const auto sn = al_head(al_tail(al_head(r0)));
  const auto rmap = xal_tenv_rmap(tenv);
  const auto ri = al_if(al_is_null(rmap), [&]() { return nullptr; }, [&]() { return al_map_get_or(rmap, sn, nullptr); });
  if (al_is_null(ri)) {
    return nullptr;
  } else if ((al_eq(hd, al_sym("len")) || al_eq(hd, al_sym("map-len"))) && (len == int64_t{1})) {
    if (al_truthy(al_at_c<1>(ri))) {
      return al_cons(al_sym("int"), al_cat("(Int.ofNat (aMapLenN ", al_tail(r0), "))"));
    } else {
      return nullptr;
    }
  } else if (len < int64_t{2}) {
    return nullptr;
  } else {
    const auto kstr = xal_t15_lit_key(al_nth(int64_t{1}, args));
    const auto f = al_if(al_is_null(kstr), [&]() { return nullptr; }, [&]() { return xal_t18_find_field(al_at_c<2>(ri), kstr); });
    if (al_is_null(f)) {
      return nullptr;
    } else {
      const auto lk = al_cat("(AVal.sym ", xal_lean_str(kstr), ")");
      const auto fk = xal_type_kind(al_at_c<2>(f), xal_tenv_smap(tenv), xal_tenv_dmap(tenv));
      const auto req = al_at_c<1>(f);
      if ((al_eq(hd, al_sym("has")) || al_eq(hd, al_sym("map-has"))) && (len == int64_t{2})) {
        const auto em = al_cat("(aMapHasB ", al_tail(r0), " ", lk, ")");
        return al_cons(al_sym("bool"), al_if(al_truthy(prop_ctx), [&]() { return al_cat(em, " = true"); }, [&]() { return em; }));
      } else if ((al_eq(hd, al_sym("get")) || al_eq(hd, al_sym("map-get"))) &&
        (len == int64_t{2}) &&
        (!al_is_null(fk))) {
        const auto rd = al_cat("(aMapGet ", al_tail(r0), " ", lk, ")");
        if (al_truthy(req) ||
          (al_is_sym(al_nth(int64_t{0}, args)) &&
            xal_t18_vt_has_p(vt, al_nth(int64_t{0}, args), al_nth(int64_t{1}, args)))) {
          return xal_t18_unbox(fk, rd);
        } else if (al_eq(fk, al_sym("int")) || al_eq(fk, al_sym("str")) || al_truthy(xal_t12_symish_p(fk))) {
          const auto ub = xal_t18_unbox(fk, rd);
          if (al_is_null(ub)) {
            return nullptr;
          } else {
            return al_cons(al_list(al_sym("opt"), fk), al_cat("(if aMapHasB ", al_tail(r0), " ", lk, " then some ", al_tail(ub), " else none)"));
          }
        } else {
          return nullptr;
        }
      } else if ((al_eq(hd, al_sym("get-or")) || al_eq(hd, al_sym("map-get-or"))) &&
        (len == int64_t{3}) &&
        (!al_is_null(fk))) {
        const auto rd = xal_t18_sub(al_nth(int64_t{2}, args), vt, tsigs, tenv, fk, in_c);
        if (al_is_null(rd) || (!(xal_t18_exact_kind_ok_p(al_head(rd), fk)))) {
          return nullptr;
        } else {
          const auto bd = xal_t18_box(al_head(rd), al_tail(rd));
          if (al_is_null(bd)) {
            return nullptr;
          } else {
            return xal_t18_unbox(fk, al_cat("(aMapGetOr ", al_tail(r0), " ", lk, " ", bd, ")"));
          }
        }
      } else if ((al_eq(hd, al_sym("put")) || al_eq(hd, al_sym("map-put"))) &&
        (len == int64_t{3}) &&
        (!al_is_null(fk))) {
        const auto rv = xal_t18_sub(al_nth(int64_t{2}, args), vt, tsigs, tenv, fk, in_c);
        if (al_is_null(rv) || (!(xal_t18_exact_kind_ok_p(al_head(rv), fk)))) {
          return nullptr;
        } else {
          const auto bv = xal_t18_box(al_head(rv), al_tail(rv));
          if (al_is_null(bv)) {
            return nullptr;
          } else {
            return al_cons(al_head(r0), al_cat("(aMapPut ", al_tail(r0), " ", lk, " ", bv, ")"));
          }
        }
      } else if ((al_eq(hd, al_sym("del")) || al_eq(hd, al_sym("map-del"))) &&
        (len == int64_t{2}) &&
        (!al_truthy(req))) {
        return al_cons(al_head(r0), al_cat("(aMapDel ", al_tail(r0), " ", lk, ")"));
      } else {
        return nullptr;
      }
    }
  }
}

/// Translates operations on a refined list `(rlist ek ...)` receiver.
// local
[[nodiscard]] AlVal xal_t18_rlist_op(auto hd, auto args, auto len, auto r0, auto vt, auto tsigs, auto tenv, auto prop_ctx, bool in_c) {
  const auto ek = al_head(al_tail(al_head(r0)));
  if (al_eq(hd, al_sym("null")) && (len == int64_t{1})) {
    const auto em = al_cat("(", al_tail(r0), " = AVal.nil)");
    return al_cons(al_sym("bool"), al_if(al_truthy(prop_ctx), [&]() { return em; }, [&]() { return al_cat("(decide ", em, ")"); }));
  } else if ((al_eq(hd, al_sym("len")) || al_eq(hd, al_sym("length"))) && (len == int64_t{1})) {
    return al_cons(al_sym("int"), al_cat("(aLenAcc ", al_tail(r0), " 0)"));
  } else if (al_eq(hd, al_sym("car")) && (len == int64_t{1})) {
    if (al_is_sym(al_head(args)) && xal_t18_vt_nonnull_p(vt, al_head(args))) {
      return xal_t18_unbox(ek, al_cat("(aCar ", al_tail(r0), ")"));
    } else {
      return nullptr;
    }
  } else if (al_eq(hd, al_sym("cdr")) && (len == int64_t{1})) {
    return al_cons(al_head(r0), al_cat("(aCdr ", al_tail(r0), ")"));
  } else if (al_eq(hd, al_sym("reverse")) && (len == int64_t{1})) {
    return al_cons(al_head(r0), al_cat("(aReverse ", al_tail(r0), ")"));
  } else if (al_eq(hd, al_sym("list-head-or")) && (len == int64_t{2})) {
    const auto rd = xal_t18_sub(al_nth(int64_t{1}, args), vt, tsigs, tenv, ek, in_c);
    if (al_is_null(rd) || (!(xal_t18_exact_kind_ok_p(al_head(rd), ek)))) {
      return nullptr;
    } else {
      const auto bd = xal_t18_box(al_head(rd), al_tail(rd));
      if (al_is_null(bd)) {
        return nullptr;
      } else {
        return xal_t18_unbox(ek, al_cat("(aListHeadOr ", al_tail(r0), " ", bd, ")"));
      }
    }
  } else if (al_eq(hd, al_sym("append")) && (len == int64_t{2})) {
    const auto r1 = xal_t18_sub(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_head(r0), in_c);
    if (al_is_null(r1) || (!(xal_t18_kind_flow_ok_p(al_head(r1), al_head(r0))))) {
      return nullptr;
    } else {
      return al_cons(al_head(r0), al_cat("(aAppend ", al_tail(r0), " ", al_tail(r1), ")"));
    }
  } else {
    return nullptr;
  }
}

/// Translates operations on a refined vector `(rvec ek ... lp)` receiver.
// local
[[nodiscard]] AlVal xal_t18_rvec_op(auto hd, auto args, auto len, auto r0, auto vt, auto tsigs, auto tenv, bool in_c) {
  const auto ek = al_head(al_tail(al_head(r0)));
  const auto lp = al_nth(int64_t{5}, al_head(r0));
  if ((al_eq(hd, al_sym("len")) || al_eq(hd, al_sym("vec-len"))) && (len == int64_t{1})) {
    return al_cons(al_sym("int"), al_cat("(aUnboxInt (aVecLen ", al_tail(r0), "))"));
  } else if ((al_eq(hd, al_sym("vec-ref")) || al_eq(hd, al_sym("at"))) && (len == int64_t{2})) {
    if (!(al_truthy(xal_vec_idx_safe_p(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), vt)))) {
      return nullptr;
    } else {
      const auto ri = xal_t18_sub(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int"), in_c);
      if (al_is_null(ri) || (!(al_truthy(xaln_tag_p(ri, al_sym("int")))))) {
        return nullptr;
      } else {
        return xal_t18_unbox(ek, al_cat("(aVecRef ", al_tail(r0), " (AVal.int ", al_tail(ri), "))"));
      }
    }
  } else if (al_eq(hd, al_sym("vec-get-or")) && (len == int64_t{3})) {
    const auto ri = xal_t18_sub(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int"), in_c);
    const auto rd = xal_t18_sub(al_nth(int64_t{2}, args), vt, tsigs, tenv, ek, in_c);
    if (al_is_null(ri) ||
      (!(al_truthy(xaln_tag_p(ri, al_sym("int"))))) ||
      al_is_null(rd) ||
      (!(xal_t18_exact_kind_ok_p(al_head(rd), ek)))) {
      return nullptr;
    } else {
      const auto bd = xal_t18_box(al_head(rd), al_tail(rd));
      if (al_is_null(bd)) {
        return nullptr;
      } else {
        return xal_t18_unbox(
          ek,
          al_cat("(aVecGetOr ", al_tail(r0), " (AVal.int ", al_tail(ri), ") ", bd, ")")
        );
      }
    }
  } else if ((al_eq(hd, al_sym("vec-set")) || al_eq(hd, al_sym("put"))) && (len == int64_t{3})) {
    if (!(al_truthy(xal_vec_idx_safe_p(al_nth(int64_t{0}, args), al_nth(int64_t{1}, args), vt)))) {
      return nullptr;
    } else {
      const auto ri = xal_t18_sub(al_nth(int64_t{1}, args), vt, tsigs, tenv, al_sym("int"), in_c);
      const auto rv = xal_t18_sub(al_nth(int64_t{2}, args), vt, tsigs, tenv, ek, in_c);
      if (al_is_null(ri) ||
        (!(al_truthy(xaln_tag_p(ri, al_sym("int"))))) ||
        al_is_null(rv) ||
        (!(xal_t18_exact_kind_ok_p(al_head(rv), ek)))) {
        return nullptr;
      } else {
        const auto bv = xal_t18_box(al_head(rv), al_tail(rv));
        if (al_is_null(bv)) {
          return nullptr;
        } else {
          return al_cons(al_head(r0), al_cat("(aVecSetChecked ", lp, " ", al_tail(r0), " (AVal.int ", al_tail(ri), ") ", bv, ")"));
        }
      }
    }
  } else {
    return nullptr;
  }
}

/// Translates operations on a refined map `(rmap kk ek ... lp)` receiver.
// local
[[nodiscard]] AlVal xal_t18_rmap_op(auto hd, auto args, auto len, auto r0, auto vt, auto tsigs, auto tenv, auto prop_ctx, bool in_c) {
  const auto kk = al_nth(int64_t{1}, al_head(r0));
  const auto ek = al_nth(int64_t{2}, al_head(r0));
  const auto lp = al_nth(int64_t{6}, al_head(r0));
  if ((al_eq(hd, al_sym("len")) || al_eq(hd, al_sym("map-len"))) && (len == int64_t{1})) {
    return al_cons(al_sym("int"), al_cat("(Int.ofNat (aMapLenN ", al_tail(r0), "))"));
  } else if (len < int64_t{2}) {
    return nullptr;
  } else {
    const auto rk = xal_t18_sub(al_nth(int64_t{1}, args), vt, tsigs, tenv, kk, in_c);
    if (al_is_null(rk) || (!(xal_t18_exact_kind_ok_p(al_head(rk), kk)))) {
      return nullptr;
    } else {
      const auto bk = xal_t18_box(al_head(rk), al_tail(rk));
      if (al_is_null(bk)) {
        return nullptr;
      } else if ((al_eq(hd, al_sym("has")) || al_eq(hd, al_sym("map-has"))) &&
        (len == int64_t{2}) &&
        (al_eq(kk, al_sym("str")) || al_eq(kk, al_sym("sym")))) {
        const auto em = al_cat("(aMapHasB ", al_tail(r0), " ", bk, ")");
        return al_cons(al_sym("bool"), al_if(al_truthy(prop_ctx), [&]() { return al_cat(em, " = true"); }, [&]() { return em; }));
      } else if ((al_eq(hd, al_sym("get")) || al_eq(hd, al_sym("map-get"))) &&
        (len == int64_t{2}) &&
        (al_eq(kk, al_sym("str")) || al_eq(kk, al_sym("sym")))) {
        if (al_is_sym(al_nth(int64_t{0}, args)) &&
          xal_t18_vt_has_p(vt, al_nth(int64_t{0}, args), al_nth(int64_t{1}, args))) {
          return xal_t18_unbox(ek, al_cat("(aMapGet ", al_tail(r0), " ", bk, ")"));
        } else {
          return nullptr;
        }
      } else if ((al_eq(hd, al_sym("get-or")) || al_eq(hd, al_sym("map-get-or"))) &&
        (len == int64_t{3}) &&
        (al_eq(kk, al_sym("str")) || al_eq(kk, al_sym("sym")))) {
        const auto rd = xal_t18_sub(al_nth(int64_t{2}, args), vt, tsigs, tenv, ek, in_c);
        if (al_is_null(rd) || (!(xal_t18_exact_kind_ok_p(al_head(rd), ek)))) {
          return nullptr;
        } else {
          const auto bd = xal_t18_box(al_head(rd), al_tail(rd));
          if (al_is_null(bd)) {
            return nullptr;
          } else {
            return xal_t18_unbox(ek, al_cat("(aMapGetOr ", al_tail(r0), " ", bk, " ", bd, ")"));
          }
        }
      } else if ((al_eq(hd, al_sym("put")) || al_eq(hd, al_sym("map-put"))) && (len == int64_t{3})) {
        const auto rv = xal_t18_sub(al_nth(int64_t{2}, args), vt, tsigs, tenv, ek, in_c);
        if (al_is_null(rv) || (!(xal_t18_exact_kind_ok_p(al_head(rv), ek)))) {
          return nullptr;
        } else {
          const auto bv = xal_t18_box(al_head(rv), al_tail(rv));
          if (al_is_null(bv)) {
            return nullptr;
          } else {
            return al_cons(al_head(r0), al_cat("(aMapPutChecked ", lp, " ", al_tail(r0), " ", bk, " ", bv, ")"));
          }
        }
      } else if ((al_eq(hd, al_sym("del")) || al_eq(hd, al_sym("map-del"))) && (len == int64_t{2})) {
        return al_cons(al_head(r0), al_cat("(aMapDel ", al_tail(r0), " ", bk, ")"));
      } else {
        return nullptr;
      }
    }
  }
}

/// Dispatches Wave-T18 container and record operations in typed expressions (`in-c` nil) and contract terms (`in-c` t).
[[nodiscard]] AlVal xal_t18_expr_dispatch(auto hd, auto args, auto len, auto vt, auto tsigs, auto tenv, auto prop_ctx, auto expected_k, bool in_c) {
  if (al_eq(hd, al_sym("list")) &&
    al_is_pair(expected_k) &&
    al_eq(al_head(expected_k), al_sym("rlist"))) {
    const auto rs = xal_t18_box_list(args, al_head(al_tail(expected_k)), vt, tsigs, tenv, in_c, nullptr);
    if (al_is_null(al_head(rs))) {
      return nullptr;
    } else {
      return al_cons(expected_k, al_cat("(aList [", xal_join(al_tail(rs), ", "), "])"));
    }
  } else if (al_eq(hd, al_sym("cons")) && (len == int64_t{2})) {
    const auto r1 = xal_t18_sub(al_nth(int64_t{1}, args), vt, tsigs, tenv, expected_k, in_c);
    if (al_is_null(r1) ||
      (!(al_is_pair(al_head(r1)) && al_eq(al_head(al_head(r1)), al_sym("rlist"))))) {
      return nullptr;
    } else {
      const auto ek = al_head(al_tail(al_head(r1)));
      const auto r0 = xal_t18_sub(al_nth(int64_t{0}, args), vt, tsigs, tenv, ek, in_c);
      if (al_is_null(r0) || (!(xal_t18_exact_kind_ok_p(al_head(r0), ek)))) {
        return nullptr;
      } else {
        const auto b0 = xal_t18_box(al_head(r0), al_tail(r0));
        if (al_is_null(b0)) {
          return nullptr;
        } else {
          return al_cons(al_head(r1), al_cat("(aCons ", b0, " ", al_tail(r1), ")"));
        }
      }
    }
  } else if (al_eq(hd, al_sym("nth")) && (len == int64_t{2})) {
    const auto r1 = xal_t18_sub(al_nth(int64_t{1}, args), vt, tsigs, tenv, nullptr, in_c);
    if (al_is_null(r1) ||
      (!(al_is_pair(al_head(r1)) && al_eq(al_head(al_head(r1)), al_sym("rlist")))) ||
      (!(al_truthy(xal_vec_idx_safe_p(al_nth(int64_t{1}, args), al_nth(int64_t{0}, args), vt))))) {
      return nullptr;
    } else {
      const auto ri = xal_t18_sub(al_nth(int64_t{0}, args), vt, tsigs, tenv, al_sym("int"), in_c);
      if (al_is_null(ri) || (!(al_truthy(xaln_tag_p(ri, al_sym("int")))))) {
        return nullptr;
      } else {
        return xal_t18_unbox(
          al_head(al_tail(al_head(r1))),
          al_cat("(aNth (AVal.int ", al_tail(ri), ") ", al_tail(r1), ")")
        );
      }
    }
  } else if (al_eq(hd, al_sym("vec")) &&
    al_is_pair(expected_k) &&
    al_eq(al_head(expected_k), al_sym("rvec"))) {
    const auto rs = xal_t18_box_list(args, al_head(al_tail(expected_k)), vt, tsigs, tenv, in_c, nullptr);
    if (al_is_null(al_head(rs))) {
      return nullptr;
    } else {
      return al_cons(expected_k, al_cat("(AVal.vec [", xal_join(al_tail(rs), ", "), "])"));
    }
  } else if (al_eq(hd, al_sym("make-map")) &&
    (len == int64_t{0}) &&
    al_is_pair(expected_k) &&
    al_eq(al_head(expected_k), al_sym("rmap"))) {
    return al_cons(expected_k, "aMapEmpty");
  } else if (al_eq(hd, al_sym("map")) &&
    al_is_pair(expected_k) &&
    al_eq(al_head(expected_k), al_sym("rmap"))) {
    const auto s = xal_t18_rmap_lit(
      args,
      al_nth(int64_t{1}, expected_k),
      al_nth(int64_t{2}, expected_k),
      al_nth(int64_t{6}, expected_k),
      vt,
      tsigs,
      tenv,
      in_c,
      "aMapEmpty"
    );
    if (al_is_null(s)) {
      return nullptr;
    } else {
      return al_cons(expected_k, s);
    }
  } else if (al_eq(hd, al_sym("map")) &&
    al_is_pair(expected_k) &&
    al_eq(al_head(expected_k), al_sym("rec"))) {
    const auto rmap = xal_tenv_rmap(tenv);
    const auto ri = al_if(al_is_null(rmap), [&]() { return nullptr; }, [&]() { return al_map_get_or(rmap, al_head(al_tail(expected_k)), nullptr); });
    if (al_is_null(ri)) {
      return nullptr;
    } else {
      const auto s = xal_t18_rec_lit(args, ri, vt, tsigs, tenv, in_c, "aMapEmpty");
      if (al_is_null(s)) {
        return nullptr;
      } else {
        return al_cons(expected_k, s);
      }
    }
  } else if ((len >= int64_t{1}) &&
    al_truthy(al_member(hd, sexp(
      al_sym("null"),
      al_sym("len"),
      al_sym("length"),
      al_sym("car"),
      al_sym("cdr"),
      al_sym("reverse"),
      al_sym("list-head-or"),
      al_sym("append"),
      al_sym("vec-len"),
      al_sym("vec-ref"),
      al_sym("at"),
      al_sym("vec-get-or"),
      al_sym("vec-set"),
      al_sym("get"),
      al_sym("map-get"),
      al_sym("get-or"),
      al_sym("map-get-or"),
      al_sym("has"),
      al_sym("map-has"),
      al_sym("put"),
      al_sym("map-put"),
      al_sym("del"),
      al_sym("map-del"),
      al_sym("map-len")
    )))) {
    const auto r0 = xal_t18_sub(al_nth(int64_t{0}, args), vt, tsigs, tenv, nullptr, in_c);
    if (al_is_null(r0) || (!al_is_pair(al_head(r0)))) {
      return nullptr;
    } else if (al_eq(al_head(al_head(r0)), al_sym("rec"))) {
      return xal_t18_rec_op(hd, args, len, r0, vt, tsigs, tenv, prop_ctx, in_c);
    } else if (al_eq(al_head(al_head(r0)), al_sym("rlist"))) {
      return xal_t18_rlist_op(hd, args, len, r0, vt, tsigs, tenv, prop_ctx, in_c);
    } else if (al_eq(al_head(al_head(r0)), al_sym("rvec"))) {
      return xal_t18_rvec_op(hd, args, len, r0, vt, tsigs, tenv, in_c);
    } else if (al_eq(al_head(al_head(r0)), al_sym("rmap"))) {
      return xal_t18_rmap_op(hd, args, len, r0, vt, tsigs, tenv, prop_ctx, in_c);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

