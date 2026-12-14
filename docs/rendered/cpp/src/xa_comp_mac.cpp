// [Alien pure view (cpp) | 197 fns, 0 structs | 0 effectful]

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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}

/// List of strings used in compiler-analysis symbol and binding passes.
using XaCompAnaStrList = std::vector<std::string>;

/// Pair of strings used in compiler-analysis rename and alias maps.
using XaCompAnaStrPair = std::pair<std::string, std::string>;

/// Generic list of `(a . b)` pairs for compiler-analysis association tables.
template <typename A = AlVal, typename B = AlVal>
using XaCompAnaPairList = std::vector<std::pair<A, B>>;

[[nodiscard]] AlVal xa_cmod_fncaps(auto mod);
[[nodiscard]] AlVal xa_cmod_ffi(auto mod);
[[nodiscard]] AlVal xa_builtin_info_fd(auto name);
[[nodiscard]] AlVal xa_proper_list_p(auto xs);
[[nodiscard]] AlVal xa_lookup_tdecl_info(auto nm, auto stbl, auto isstypes);
[[nodiscard]] AlVal xa_norm_type_validate_core(auto stk, auto stbl, auto isstypes, auto tpset, auto allow_alltp, auto partial, auto pending);
[[nodiscard]] AlVal xa_norm_type_validate_app(auto expr, auto intarg, auto rem, auto stbl, auto isstypes, auto tpset, auto allow_alltp, auto partial, auto pending);
[[nodiscard]] AlVal xa_norm_type_validate_rec(auto expr, auto intarg, auto rem, auto stbl, auto isstypes, auto tpset, auto allow_alltp, auto partial, auto pending);
[[nodiscard]] AlVal xa_norm_or_desc_p(auto c);
[[nodiscard]] AlVal xa_norm_or_add_list(auto ms, auto acc);
[[nodiscard]] AlVal xa_norm_type_in(auto typ, auto stbl, auto isstypes, auto tpset, auto allow_alltp);
[[nodiscard]] AlVal xa_norm_sym_type(auto s);
[[nodiscard]] AlVal xa_typ_desc_name(auto typ);
[[nodiscard]] AlVal xa_typ_name_join(auto xs, auto acc);
[[nodiscard]] AlVal xa_typ_is_opt_p(auto tp);
[[nodiscard]] AlVal xa_typ_opt_inner(auto tp);

/// Constructs the 27-field compiler module state (hot/cold code streams, label counter, and 24-slot metadata vector).
[[nodiscard]] AlVal make_xa_cmod(auto xcmcode, auto xcmcold, auto xcmid, auto xcmfuns, auto xcmfunord, auto xcmglobs, auto xcmglobord, auto xcmtops, auto xcmlams, auto xcmsyms, auto xcmsymord, auto xcmstrs, auto xcmstrord, auto xcmbigs, auto xcmbigord, auto xcmquos, auto xcmdata, auto xcminline, auto xcmlocals, auto xcmexports, auto xcmfixparams, auto xcmprof, auto xcmobjpfx, auto xcmpure, auto xcmo2, auto xcmqlbls, auto xcmdbg) {
  return al_cons(xcmcode, al_cons(xcmcold, al_cons(xcmid, std::vector<AlVal>{
    xcmfuns,
    xcmfunord,
    xcmglobs,
    xcmglobord,
    xcmtops,
    xcmlams,
    xcmsyms,
    xcmsymord,
    xcmstrs,
    xcmstrord,
    xcmbigs,
    xcmbigord,
    xcmquos,
    xcmdata,
    xcminline,
    xcmlocals,
    xcmexports,
    xcmfixparams,
    xcmprof,
    xcmobjpfx,
    xcmpure,
    xcmo2,
    xcmqlbls,
    xcmdbg,
  })));
}

/// Functionally replaces the 24-slot metadata vector of an xa-cmod while keeping its hot/cold code lists and id counter.
[[nodiscard]] AlVal xa_cmod_with_v(auto mod, auto nv) {
  const auto r1 = al_tail(mod);
  const auto r2 = al_tail(r1);
  return al_cons(al_head(mod), al_cons(al_head(r1), al_cons(al_head(r2), nv)));
}

/// Returns the module's hot IR instruction stream (stored in reverse emission order).
[[nodiscard]] AlVal xa_cmod_xcmcode(auto item) {
  return al_head(item);
}

/// Returns the module's cold IR instruction stream for slow paths and runtime error traps.
[[nodiscard]] AlVal xa_cmod_xcmcold(auto item) {
  return al_head(al_tail(item));
}

/// Returns the module's next monotonic numeric id for labels, symbols, strings, and quoted data.
[[nodiscard]] AlVal xa_cmod_xcmid(auto item) {
  return al_head(al_tail(al_tail(item)));
}

/// Returns the module's compiled function table mapping function names to metadata.
[[nodiscard]] AlVal xa_cmod_xcmfuns(auto item) {
  return al_at_c<0>(al_tail(al_tail(al_tail(item))));
}

/// Returns the deterministic emission order list of compiled functions in the module.
[[nodiscard]] AlVal xa_cmod_xcmfunord(auto item) {
  return al_at_c<1>(al_tail(al_tail(al_tail(item))));
}

/// Returns the module's global variable table.
[[nodiscard]] AlVal xa_cmod_xcmglobs(auto item) {
  return al_at_c<2>(al_tail(al_tail(al_tail(item))));
}

/// Returns the deterministic declaration order list of module globals.
[[nodiscard]] AlVal xa_cmod_xcmglobord(auto item) {
  return al_at_c<3>(al_tail(al_tail(al_tail(item))));
}

/// Returns the list of top-level initialization expressions to emit into the module entry point.
[[nodiscard]] AlVal xa_cmod_xcmtops(auto item) {
  return al_at_c<4>(al_tail(al_tail(al_tail(item))));
}

/// Returns the table of closure-lifted anonymous lambda definitions in the module.
[[nodiscard]] AlVal xa_cmod_xcmlams(auto item) {
  return al_at_c<5>(al_tail(al_tail(al_tail(item))));
}

/// Returns the interned symbol lookup map (lowercased name -> numeric symbol id).
[[nodiscard]] AlVal xa_cmod_xcmsyms(auto item) {
  return al_at_c<6>(al_tail(al_tail(al_tail(item))));
}

/// Returns the deterministic registration order of interned symbols for static data emission.
[[nodiscard]] AlVal xa_cmod_xcmsymord(auto item) {
  return al_at_c<7>(al_tail(al_tail(al_tail(item))));
}

/// Returns the interned string literal map (string -> numeric string id).
[[nodiscard]] AlVal xa_cmod_xcmstrs(auto item) {
  return al_at_c<8>(al_tail(al_tail(al_tail(item))));
}

/// Returns the deterministic registration order of interned string literals.
[[nodiscard]] AlVal xa_cmod_xcmstrord(auto item) {
  return al_at_c<9>(al_tail(al_tail(al_tail(item))));
}

/// Returns the interned bigint literal map (decimal string -> numeric bigint id).
[[nodiscard]] AlVal xa_cmod_xcmbigs(auto item) {
  return al_at_c<10>(al_tail(al_tail(al_tail(item))));
}

/// Returns the deterministic registration order of interned bigint literals.
[[nodiscard]] AlVal xa_cmod_xcmbigord(auto item) {
  return al_at_c<11>(al_tail(al_tail(al_tail(item))));
}

/// Returns the list of registered quoted-datum constants awaiting static/init construction.
[[nodiscard]] AlVal xa_cmod_xcmquos(auto item) {
  return al_at_c<12>(al_tail(al_tail(al_tail(item))));
}

/// Returns the module's static data segment entries.
[[nodiscard]] AlVal xa_cmod_xcmdata(auto item) {
  return al_at_c<13>(al_tail(al_tail(al_tail(item))));
}

/// Returns the inline-candidate table populated for direct function inlining.
[[nodiscard]] AlVal xa_cmod_xcminline(auto item) {
  return al_at_c<14>(al_tail(al_tail(al_tail(item))));
}

/// Returns the set of module-local (`defun-local`/`def-`) function names.
[[nodiscard]] AlVal xa_cmod_xcmlocals(auto item) {
  return al_at_c<15>(al_tail(al_tail(al_tail(item))));
}

/// Returns the module's explicit export list for cross-module visibility and tree shaking.
[[nodiscard]] AlVal xa_cmod_xcmexports(auto item) {
  return al_at_c<16>(al_tail(al_tail(al_tail(item))));
}

/// Returns the fixnum-parameter analysis table recording parameters proven to hold tagged fixnums.
[[nodiscard]] AlVal xa_cmod_xcmfixparams(auto item) {
  return al_at_c<17>(al_tail(al_tail(al_tail(item))));
}

/// Returns whether compiler profiling instrumentation is enabled for the module.
[[nodiscard]] AlVal xa_cmod_xcmprof(auto item) {
  return al_at_c<18>(al_tail(al_tail(al_tail(item))));
}

/// Returns the symbol/label prefix used when compiling separate `.xao` object files.
[[nodiscard]] AlVal xa_cmod_xcmobjpfx(auto item) {
  return al_at_c<19>(al_tail(al_tail(al_tail(item))));
}

/// Returns whether `--pure` immutability semantics are enforced on the module.
[[nodiscard]] AlVal xa_cmod_xcmpure(auto item) {
  return al_at_c<20>(al_tail(al_tail(al_tail(item))));
}

/// Returns the `-O2` flag or extended analysis tuple `(o2-p lintbl typtbl cflags retguard extra)`.
[[nodiscard]] AlVal xa_cmod_xcmo2(auto item) {
  return al_at_c<21>(al_tail(al_tail(al_tail(item))));
}

/// Reports whether `-O2` optimization mode is enabled, handling both bare boolean, `'size` (`-Os`), and tuple `xcmo2` forms.
[[nodiscard]] AlVal xa_cmod_o2_p(auto mod) {
  const auto o2 = xa_cmod_xcmo2(mod);
  if (al_is_pair(o2)) {
    return al_head(o2);
  } else {
    return (!al_is_null(o2));
  }
}

/// Reports whether `-Os` size-aware optimization mode (`'size`) is enabled on `mod`.
[[nodiscard]] AlVal xa_cmod_opt_size_p(auto mod) {
  const auto o2 = xa_cmod_xcmo2(mod);
  return al_eq(al_if(al_is_pair(o2), [&]() { return al_head(o2); }, [&]() { return o2; }), al_sym("size"));
}

/// Extracts the FBIP linear-ownership table from slot 1 of the module's `xcmo2` tuple.
[[nodiscard]] AlVal xa_cmod_lintbl(auto mod) {
  const auto o2 = xa_cmod_xcmo2(mod);
  if (al_is_pair(o2)) {
    const auto r1 = al_tail(o2);
    if (al_is_pair(r1)) {
      return al_head(r1);
    } else {
      return r1;
    }
  } else {
    return nullptr;
  }
}

/// Extracts the gradual type-checker table `(fntypes . stypes)` from slot 2 of `xcmo2`.
[[nodiscard]] AlVal xa_cmod_typtbl(auto mod) {
  const auto o2 = xa_cmod_xcmo2(mod);
  if (al_is_pair(o2) && al_is_pair(al_tail(o2)) && al_is_pair(al_tail(al_tail(o2)))) {
    return al_nth(int64_t{2}, o2);
  } else {
    return nullptr;
  }
}

/// Extracts the compiler-flags tuple `(contracts caps sandbox trace-fn)` from slot 3 of `xcmo2`.
[[nodiscard]] AlVal xa_cmod_cflags(auto mod) {
  const auto o2 = xa_cmod_xcmo2(mod);
  if (al_is_pair(o2) &&
    al_is_pair(al_tail(o2)) &&
    al_is_pair(al_tail(al_tail(o2))) &&
    al_is_pair(al_tail(al_tail(al_tail(o2))))) {
    return al_nth(int64_t{3}, o2);
  } else {
    return nullptr;
  }
}

/// Reports whether runtime `requires`/`ensures`/`decreases` contract checking is active.
[[nodiscard]] AlVal xa_cmod_contracts_p(auto mod) {
  const auto cf = xa_cmod_cflags(mod);
  if (al_is_pair(cf)) {
    return (!al_is_null(al_head(cf)));
  } else {
    return nullptr;
  }
}

/// Extracts the static `--caps` capability allowlist from the module's compiler flags.
[[nodiscard]] AlVal xa_cmod_caps(auto mod) {
  const auto cf = xa_cmod_cflags(mod);
  if (al_is_pair(cf) && al_is_pair(al_tail(cf))) {
    return al_nth(int64_t{1}, cf);
  } else {
    return nullptr;
  }
}

/// Reports whether sandbox compilation mode is enabled (disallowing JIT and capability escapes).
[[nodiscard]] AlVal xa_cmod_sandbox_p(auto mod) {
  const auto cf = xa_cmod_cflags(mod);
  if (al_is_pair(cf) && al_is_pair(al_tail(cf)) && al_is_pair(al_tail(al_tail(cf)))) {
    return (!(al_is_null(al_nth(int64_t{2}, cf))));
  } else {
    return nullptr;
  }
}

/// Extracts the optional `--trace` target function pattern from the module's compiler flags.
[[nodiscard]] AlVal xa_cmod_trace_fn(auto mod) {
  const auto cf = xa_cmod_cflags(mod);
  if (al_is_pair(cf) &&
    al_is_pair(al_tail(cf)) &&
    al_is_pair(al_tail(al_tail(cf))) &&
    al_is_pair(al_tail(al_tail(al_tail(cf))))) {
    return al_nth(int64_t{3}, cf);
  } else {
    return nullptr;
  }
}

/// Returns t when `fname` is an internal embedded stdlib helper excluded from `--trace "*"` (preventing recursive
/// tracing when the tracer calls `xa-std-json-str` -> `xa-json-*` escapers, or traced key sorts reach `xa-u32-cmp`).
[[nodiscard]] bool xa_trace_std_helper_p(std::string fname) {
  const auto n = al_len(fname);
  return (((n >= int64_t{7}) && al_equal(al_sub(fname, int64_t{0}, int64_t{7}), "xa-std-")) ||
    ((n >= int64_t{8}) && al_equal(al_sub(fname, int64_t{0}, int64_t{8}), "xa-json-")) ||
    ((n >= int64_t{7}) && al_equal(al_sub(fname, int64_t{0}, int64_t{7}), "xa-u32-")) ||
    ((n >= int64_t{8}) && al_equal(al_sub(fname, int64_t{0}, int64_t{8}), "xa-kcmp-")) ||
    ((n >= int64_t{8}) && al_equal(al_sub(fname, int64_t{0}, int64_t{8}), "xa-pvec-")));
}

/// Tests whether a function name matches the `--trace` filter; wildcard `*` excludes internal stdlib helpers.
[[nodiscard]] bool xa_trace_matches_p(auto tfn, std::string fname) {
  if (al_is_null(tfn) ||
    al_equal(al_len(tfn), int64_t{0}) ||
    al_equal(al_len(fname), int64_t{0})) {
    return false;
  } else if (al_equal(tfn, "*")) {
    return (!xa_trace_std_helper_p(fname));
  } else {
    return al_equal(tfn, fname);
  }
}

/// Bounds-safe list indexing helper for reading optional trailing slots of versioned metadata tuples.
[[nodiscard]] AlVal xa_nth_safe(int64_t n, auto xs) {
  if (!al_is_pair(xs)) {
    return nullptr;
  } else if (n == int64_t{0}) {
    return al_head(xs);
  } else if (!al_is_pair(al_tail(xs))) {
    return nullptr;
  } else if (n == int64_t{1}) {
    return al_head(al_tail(xs));
  } else {
    return xa_nth_safe(al_fx_sub(n, int64_t{2}), al_tail(al_tail(xs)));
  }
}

/// Rejects incompatible `--strict-types` and `--no-typecheck` flags when both `cflags` slots 6 and 8 are set.
[[nodiscard]] AlVal xa_check_strict_notc_conflict(auto mod) {
  const auto cf = xa_cmod_cflags(mod);
  if ((!(al_is_null(xa_nth_safe(int64_t{6}, cf)))) &&
    (!(al_is_null(xa_nth_safe(int64_t{8}, cf))))) {
    throw std::runtime_error(al_str("CLI error: --strict-types cannot be combined with --no-typecheck"));
  } else {
    return true;
  }
}

/// Extracts the return-guard analysis table from slot 4 of the module's `xcmo2` tuple.
[[nodiscard]] AlVal xa_cmod_retguard(auto mod) {
  const auto o2 = xa_cmod_xcmo2(mod);
  if (al_is_pair(o2)) {
    return xa_nth_safe(int64_t{4}, o2);
  } else {
    return nullptr;
  }
}

/// Extracts the extended analysis pair `(utbl fncaps)` from slot 5 of `xcmo2`.
[[nodiscard]] AlVal xa_cmod_extra(auto mod) {
  const auto o2 = xa_cmod_xcmo2(mod);
  if (al_is_pair(o2)) {
    return xa_nth_safe(int64_t{5}, o2);
  } else {
    return nullptr;
  }
}

/// Functionally replaces slot 21 (`xcmo2`) inside the module's metadata vector.
[[nodiscard]] AlVal xa_cmod_set_o2(auto mod, auto o2val) {
  return xa_cmod_with_v(mod, al_put(al_tail(al_tail(al_tail(mod))), int64_t{21}, o2val));
}

/// Updates the FBIP linear-ownership table inside `xcmo2` while preserving all sibling slots.
[[nodiscard]] AlVal xa_cmod_set_lintbl(auto mod, auto lintbl) {
  return xa_cmod_set_o2(
    mod,
    al_list(
      xa_cmod_o2_p(mod),
      lintbl,
      xa_cmod_typtbl(mod),
      xa_cmod_cflags(mod),
      xa_cmod_retguard(mod),
      xa_cmod_extra(mod)
    )
  );
}

/// Updates the gradual type table inside `xcmo2` while preserving all sibling slots.
[[nodiscard]] AlVal xa_cmod_set_typtbl(auto mod, auto typtbl) {
  return xa_cmod_set_o2(
    mod,
    al_list(
      xa_cmod_o2_p(mod),
      xa_cmod_lintbl(mod),
      typtbl,
      xa_cmod_cflags(mod),
      xa_cmod_retguard(mod),
      xa_cmod_extra(mod)
    )
  );
}

/// Updates the compiler-flags tuple inside `xcmo2` while preserving all sibling slots.
[[nodiscard]] AlVal xa_cmod_set_cflags(auto mod, auto cflags) {
  return xa_cmod_set_o2(
    mod,
    al_list(
      xa_cmod_o2_p(mod),
      xa_cmod_lintbl(mod),
      xa_cmod_typtbl(mod),
      cflags,
      xa_cmod_retguard(mod),
      xa_cmod_extra(mod)
    )
  );
}

/// Updates the extended analysis tuple `(utbl fncaps)` in slot 5 of `xcmo2`.
[[nodiscard]] AlVal xa_cmod_set_extra(auto mod, auto extra) {
  return xa_cmod_set_o2(
    mod,
    al_list(
      xa_cmod_o2_p(mod),
      xa_cmod_lintbl(mod),
      xa_cmod_typtbl(mod),
      xa_cmod_cflags(mod),
      xa_cmod_retguard(mod),
      extra
    )
  );
}

/// Extracts the affine/linear uniqueness (`!T`) ownership table from the module's extra payload.
[[nodiscard]] AlVal xa_cmod_utbl(auto mod) {
  const auto ex = xa_cmod_extra(mod);
  if (al_is_pair(ex)) {
    return al_head(ex);
  } else {
    return nullptr;
  }
}

/// Updates the uniqueness-ownership table in the module's extra payload while keeping `fncaps` and `ffi`.
[[nodiscard]] AlVal xa_cmod_set_utbl(auto mod, auto utbl) {
  return xa_cmod_set_extra(mod, al_list(utbl, xa_cmod_fncaps(mod), xa_cmod_ffi(mod)));
}

/// Extracts the per-function capability table from slot 1 of the module's extra payload.
[[nodiscard]] AlVal xa_cmod_fncaps(auto mod) {
  const auto ex = xa_cmod_extra(mod);
  if (al_is_pair(ex) && al_is_pair(al_tail(ex))) {
    return al_head(al_tail(ex));
  } else {
    return nullptr;
  }
}

/// Updates the per-function capability table in the module's extra payload while keeping `utbl` and `ffi`.
[[nodiscard]] AlVal xa_cmod_set_fncaps(auto mod, auto fncaps) {
  return xa_cmod_set_extra(mod, al_list(xa_cmod_utbl(mod), fncaps, xa_cmod_ffi(mod)));
}

/// Extracts the FFI declarations pair `(externs . exports)` from slot 2 of the module's extra payload.
[[nodiscard]] AlVal xa_cmod_ffi(auto mod) {
  const auto ex = xa_cmod_extra(mod);
  if (al_is_pair(ex) && al_is_pair(al_tail(ex)) && al_is_pair(al_tail(al_tail(ex)))) {
    return al_head(al_tail(al_tail(ex)));
  } else {
    return nullptr;
  }
}

/// Updates the FFI declarations pair `(externs . exports)` in the module's extra payload while keeping `utbl` and `fncaps`.
[[nodiscard]] AlVal xa_cmod_set_ffi(auto mod, auto ffi) {
  return xa_cmod_set_extra(mod, al_list(xa_cmod_utbl(mod), xa_cmod_fncaps(mod), ffi));
}

/// Constructs the 14-slot per-function codegen context tracking stack layout, lexical env, TCO/leaf state, and regs.
[[nodiscard]] AlVal make_xa_fnctx(auto xfcfn, auto xfcbodylbl, auto xfcenv, auto xfcparlocs, auto xfcslot, auto xfcmaxslot, auto xfcboxed, auto xfccapt, auto xfcparams, auto xfcmut, auto xfcleaf, auto xfcfreeregs, auto xfcinlinedepth, auto xfcfix) {
  return std::vector<AlVal>{
    xfcfn,
    xfcbodylbl,
    xfcenv,
    xfcparlocs,
    xfcslot,
    xfcmaxslot,
    xfcboxed,
    xfccapt,
    xfcparams,
    xfcmut,
    xfcleaf,
    xfcfreeregs,
    xfcinlinedepth,
    xfcfix,
  };
}

/// Returns the name of the function currently being compiled.
[[nodiscard]] AlVal xa_fnctx_xfcfn(auto item) {
  return al_at_c<0>(item);
}

/// Returns the loop-entry label used by self-tail-call optimization (self-TCO).
[[nodiscard]] AlVal xa_fnctx_xfcbodylbl(auto item) {
  return al_at_c<1>(item);
}

/// Returns the lexical variable-to-location environment for the current function.
[[nodiscard]] AlVal xa_fnctx_xfcenv(auto item) {
  return al_at_c<2>(item);
}

/// Returns the ordered parameter storage locations used to reload arguments on self-TCO jumps.
[[nodiscard]] AlVal xa_fnctx_xfcparlocs(auto item) {
  return al_at_c<3>(item);
}

/// Returns the next available stack-frame spill slot index.
[[nodiscard]] AlVal xa_fnctx_xfcslot(auto item) {
  return al_at_c<4>(item);
}

/// Returns the high-water mark of stack slots allocated in the current function frame.
[[nodiscard]] AlVal xa_fnctx_xfcmaxslot(auto item) {
  return al_at_c<5>(item);
}

/// Returns the set of mutable captured variables allocated in heap boxes.
[[nodiscard]] AlVal xa_fnctx_xfcboxed(auto item) {
  return al_at_c<6>(item);
}

/// Returns the closure capture list for the current lambda or function.
[[nodiscard]] AlVal xa_fnctx_xfccapt(auto item) {
  return al_at_c<7>(item);
}

/// Returns the current function's formal parameter list.
[[nodiscard]] AlVal xa_fnctx_xfcparams(auto item) {
  return al_at_c<8>(item);
}

/// Returns the set of variables mutated via assignment inside the current function.
[[nodiscard]] AlVal xa_fnctx_xfcmut(auto item) {
  return al_at_c<9>(item);
}

/// Returns whether the current function is a zero-call leaf eligible for frameless/fast codegen.
[[nodiscard]] AlVal xa_fnctx_xfcleaf(auto item) {
  return al_at_c<10>(item);
}

/// Returns the list of currently unallocated callee-saved registers available for local bindings.
[[nodiscard]] AlVal xa_fnctx_xfcfreeregs(auto item) {
  return al_at_c<11>(item);
}

/// Returns the current direct-inlining recursion depth to bound code growth.
[[nodiscard]] AlVal xa_fnctx_xfcinlinedepth(auto item) {
  return al_at_c<12>(item);
}

/// Returns the set of variables statically known to hold tagged fixnums in the current function.
[[nodiscard]] AlVal xa_fnctx_xfcfix(auto item) {
  return al_at_c<13>(item);
}

/// Linear string-key alist lookup used by the `xa-cmod-upd` and `xa-fnctx-upd` record-update macros.
[[nodiscard]] AlVal xa_upd_assoc_get(auto k, auto al) {
  if (al_is_null(al)) {
    return nullptr;
  } else if (al_equal(k, al_head(al_head(al)))) {
    return al_head(al);
  } else {
    return xa_upd_assoc_get(k, al_tail(al));
  }
}

/// Validates keyword/value pairs for record-update macros, rejecting odd counts, unknown fields, and duplicates.
[[nodiscard]] AlVal xa_upd_parse_kvs(auto kvs, auto fields, auto seen) {
  if (al_is_null(kvs)) {
    return seen;
  } else if (al_is_null(al_is_pair(al_tail(kvs)))) {
    throw std::runtime_error(al_str("xa-upd: odd number of keyword/value arguments"));
  } else if (al_is_null(al_is_sym(al_head(kvs)))) {
    throw std::runtime_error(al_str("xa-upd: expected keyword symbol"));
  } else {
    const auto kn = al_string_downcase(al_str(al_head(kvs)));
    if (al_is_null(xa_upd_assoc_get(kn, fields))) {
      throw std::runtime_error(al_str(al_cat("xa-upd: unknown field ", kn)));
    } else if (!(al_is_null(xa_upd_assoc_get(kn, seen)))) {
      throw std::runtime_error(al_str(al_cat("xa-upd: duplicate field ", kn)));
    } else {
      return xa_upd_parse_kvs(
        al_tail(al_tail(kvs)),
        fields,
        al_cons(al_cons(kn, al_head(al_tail(kvs))), seen)
      );
    }
  }
}

/// Builds the positional constructor argument list for a record-update macro, keeping unchanged fields via getters.
[[nodiscard]] AlVal xa_upd_build_args(auto fields, auto mvar, auto kvmap, auto acc) {
  if (al_is_null(fields)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fields);
    const auto hit = xa_upd_assoc_get(al_head(f), kvmap);
    const auto expr = al_if(al_is_null(hit), [&]() { return al_list(al_tail(f), mvar); }, [&]() { return al_tail(hit); });
    return xa_upd_build_args(al_tail(fields), mvar, kvmap, al_cons(expr, acc));
  }
}

/// Canonical ordered keyword-to-accessor table for all 27 `xa-cmod` fields, driving `xa-cmod-upd`.
[[nodiscard]] AlVal xa_cmod_fields_alist() {
  return al_list(
    al_cons(":code", al_sym("xa-cmod-xcmcode")),
    al_cons(":cold", al_sym("xa-cmod-xcmcold")),
    al_cons(":id", al_sym("xa-cmod-xcmid")),
    al_cons(":funs", al_sym("xa-cmod-xcmfuns")),
    al_cons(":funord", al_sym("xa-cmod-xcmfunord")),
    al_cons(":globs", al_sym("xa-cmod-xcmglobs")),
    al_cons(":globord", al_sym("xa-cmod-xcmglobord")),
    al_cons(":tops", al_sym("xa-cmod-xcmtops")),
    al_cons(":lams", al_sym("xa-cmod-xcmlams")),
    al_cons(":syms", al_sym("xa-cmod-xcmsyms")),
    al_cons(":symord", al_sym("xa-cmod-xcmsymord")),
    al_cons(":strs", al_sym("xa-cmod-xcmstrs")),
    al_cons(":strord", al_sym("xa-cmod-xcmstrord")),
    al_cons(":bigs", al_sym("xa-cmod-xcmbigs")),
    al_cons(":bigord", al_sym("xa-cmod-xcmbigord")),
    al_cons(":quos", al_sym("xa-cmod-xcmquos")),
    al_cons(":data", al_sym("xa-cmod-xcmdata")),
    al_cons(":inline", al_sym("xa-cmod-xcminline")),
    al_cons(":locals", al_sym("xa-cmod-xcmlocals")),
    al_cons(":exports", al_sym("xa-cmod-xcmexports")),
    al_cons(":fixparams", al_sym("xa-cmod-xcmfixparams")),
    al_cons(":prof", al_sym("xa-cmod-xcmprof")),
    al_cons(":objpfx", al_sym("xa-cmod-xcmobjpfx")),
    al_cons(":pure", al_sym("xa-cmod-xcmpure")),
    al_cons(":o2", al_sym("xa-cmod-xcmo2")),
    al_cons(":qlbls", al_sym("xa-cmod-xcmqlbls")),
    al_cons(":dbg", al_sym("xa-cmod-xcmdbg"))
  );
}

/// Canonical ordered keyword-to-accessor table for all 14 `xa-fnctx` fields, driving `xa-fnctx-upd`.
[[nodiscard]] AlVal xa_fnctx_fields_alist() {
  return al_list(
    al_cons(":fn", al_sym("xa-fnctx-xfcfn")),
    al_cons(":bodylbl", al_sym("xa-fnctx-xfcbodylbl")),
    al_cons(":env", al_sym("xa-fnctx-xfcenv")),
    al_cons(":parlocs", al_sym("xa-fnctx-xfcparlocs")),
    al_cons(":slot", al_sym("xa-fnctx-xfcslot")),
    al_cons(":maxslot", al_sym("xa-fnctx-xfcmaxslot")),
    al_cons(":boxed", al_sym("xa-fnctx-xfcboxed")),
    al_cons(":capt", al_sym("xa-fnctx-xfccapt")),
    al_cons(":params", al_sym("xa-fnctx-xfcparams")),
    al_cons(":mut", al_sym("xa-fnctx-xfcmut")),
    al_cons(":leaf", al_sym("xa-fnctx-xfcleaf")),
    al_cons(":freeregs", al_sym("xa-fnctx-xfcfreeregs")),
    al_cons(":inlinedepth", al_sym("xa-fnctx-xfcinlinedepth")),
    al_cons(":fix", al_sym("xa-fnctx-xfcfix"))
  );
}

/// Functional record-update macro for `xa-cmod`; binds non-symbol targets once to avoid duplicate evaluation.
// macro
[[nodiscard]] AlVal xa_cmod_upd(auto mod, const std::vector<AlVal>& kvs) {
  const auto fields = xa_cmod_fields_alist();
  const auto kvmap = xa_upd_parse_kvs(kvs, fields, nullptr);
  if (al_is_sym(mod)) {
    return al_cons(al_sym("make-xa-cmod"), xa_upd_build_args(fields, mod, kvmap, nullptr));
  } else {
    const auto mv = al_quasiquote(al_sym("m#"));
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_unquote(mv), al_unquote(mod))),
      al_unquote(al_cons(al_sym("make-xa-cmod"), xa_upd_build_args(fields, mv, kvmap, nullptr)))
    ));
  }
}

/// Functional record-update macro for `xa-fnctx`; binds non-symbol targets once to avoid duplicate evaluation.
// macro
[[nodiscard]] AlVal xa_fnctx_upd(auto ctx, const std::vector<AlVal>& kvs) {
  const auto fields = xa_fnctx_fields_alist();
  const auto kvmap = xa_upd_parse_kvs(kvs, fields, nullptr);
  if (al_is_sym(ctx)) {
    return al_cons(al_sym("make-xa-fnctx"), xa_upd_build_args(fields, ctx, kvmap, nullptr));
  } else {
    const auto cv = al_quasiquote(al_sym("c#"));
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_unquote(cv), al_unquote(ctx))),
      al_unquote(al_cons(al_sym("make-xa-fnctx"), xa_upd_build_args(fields, cv, kvmap, nullptr)))
    ));
  }
}

/// Expands a list of string keys into `(equal v ...)` test forms for `xa-str-in` and `xa-str-case`.
// local
[[nodiscard]] AlVal xa_str_eq_list(auto v, auto ks, auto acc) {
  if (al_is_null(ks)) {
    return al_reverse(acc);
  } else if (al_is_pair(ks) && al_is_str(al_head(ks))) {
    return xa_str_eq_list(v, al_tail(ks), al_cons(al_list(al_sym("equal"), v, al_head(ks)), acc));
  } else {
    throw std::runtime_error(al_str("xa-str-case: invalid key pattern"));
  }
}

/// Lowers `xa-str-case` branches into `cond` clauses, validating string/list keys and requiring `else`/`t` last.
// local
[[nodiscard]] AlVal xa_str_case_clauses(auto v, auto cls, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl)) || al_is_null(al_tail(cl))) {
      throw std::runtime_error(al_str("xa-str-case: malformed clause"));
    } else {
      const auto pat = al_head(cl);
      const auto body = al_tail(cl);
      if (al_is_sym(pat) && (al_eq(pat, true) || al_equal(al_string_downcase(al_str(pat)), "else"))) {
        if (!al_is_null(al_tail(cls))) {
          throw std::runtime_error(al_str("xa-str-case: else/t clause must be last"));
        } else {
          return xa_str_case_clauses(v, al_tail(cls), al_cons(al_cons(true, body), acc));
        }
      } else if (al_is_str(pat)) {
        return xa_str_case_clauses(
          v,
          al_tail(cls),
          al_cons(al_cons(al_list(al_sym("equal"), v, pat), body), acc)
        );
      } else if (al_is_pair(pat) && al_is_null(al_tail(pat)) && al_is_str(al_head(pat))) {
        return xa_str_case_clauses(
          v,
          al_tail(cls),
          al_cons(al_cons(al_list(al_sym("equal"), v, al_head(pat)), body), acc)
        );
      } else if (al_is_pair(pat)) {
        return xa_str_case_clauses(
          v,
          al_tail(cls),
          al_cons(al_cons(al_cons(al_sym("or"), xa_str_eq_list(v, pat, nullptr)), body), acc)
        );
      } else {
        throw std::runtime_error(al_str("xa-str-case: invalid key pattern"));
      }
    }
  }
}

/// Stage-0 string membership macro expanding to `equal` tests while evaluating non-atomic scrutinees once.
// macro
[[nodiscard]] AlVal xa_str_in(auto v, const std::vector<AlVal>& ks) {
  if (al_list_empty(ks)) {
    if (al_is_sym(v) || al_is_str(v) || al_is_int(v)) {
      return nullptr;
    } else {
      return al_quasiquote(sexp(al_sym("progn"), al_unquote(v), nullptr));
    }
  } else if (al_list_empty(al_tail(ks))) {
    return al_quasiquote(sexp(al_sym("equal"), al_unquote(v), al_unquote(al_head(ks))));
  } else if (al_is_sym(v) && (!al_is_null(v)) && (!(al_eq(v, true)))) {
    return al_cons(al_sym("or"), xa_str_eq_list(v, ks, nullptr));
  } else {
    const auto sv = al_quasiquote(al_sym("v#"));
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_unquote(sv), al_unquote(v))),
      al_unquote(al_cons(al_sym("or"), xa_str_eq_list(sv, ks, nullptr)))
    ));
  }
}

/// Stage-0 string dispatch macro expanding to `cond` over `equal` tests with single scrutinee evaluation.
// macro
[[nodiscard]] AlVal xa_str_case(auto v, const std::vector<AlVal>& clauses) {
  if (al_list_empty(clauses)) {
    if (al_is_sym(v) || al_is_str(v) || al_is_int(v)) {
      return nullptr;
    } else {
      return al_quasiquote(sexp(al_sym("progn"), al_unquote(v), nullptr));
    }
  } else if (al_is_sym(v) && (!al_is_null(v)) && (!(al_eq(v, true)))) {
    return al_cons(al_sym("cond"), xa_str_case_clauses(v, clauses, nullptr));
  } else {
    const auto sv = al_quasiquote(al_sym("v#"));
    return al_quasiquote(sexp(
      al_sym("let"),
      sexp(sexp(al_unquote(sv), al_unquote(v))),
      al_unquote(al_cons(al_sym("cond"), xa_str_case_clauses(sv, clauses, nullptr)))
    ));
  }
}

/// Initializes a fresh empty `xa-cmod` with label counter 1, `--pure` enabled by default, and empty tables.
[[nodiscard]] AlVal xa_cmod_new() {
  return make_xa_cmod(
    nullptr,
    nullptr,
    int64_t{1},
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    nullptr,
    "",
    true,
    nullptr,
    nullptr,
    nullptr
  );
}

/// Allocates the next monotonic integer id from `xa-cmod` in O(1) without copying the 23-slot metadata vector.
[[nodiscard]] AlVal xa_cmod_next_id(auto mod) {
  const auto r1 = al_tail(mod);
  const auto r2 = al_tail(r1);
  const auto nid = al_head(r2);
  [[maybe_unused]] const auto _x_th_1 = al_cons(al_fx_add(nid, int64_t{1}), al_tail(r2));
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_head(r1), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_head(mod), _x_th_2);
  return al_cons(nid, _x_th_3);
}

/// Allocates a fresh numeric code label id on the module.
[[nodiscard]] AlVal xa_cmod_label([[maybe_unused]] auto pfx, auto mod) {
  return xa_cmod_next_id(mod);
}

/// Prepends one IR instruction to the module's hot code stream in O(1).
[[nodiscard]] AlVal xa_cmod_emit(auto ins, auto mod) {
  return al_cons(al_cons(ins, al_head(mod)), al_tail(mod));
}

/// Prepends one static data item to the module's data segment (metadata slot 13).
[[nodiscard]] AlVal xa_cmod_emit_data(auto ins, auto mod) {
  const auto v = al_tail(al_tail(al_tail(mod)));
  return xa_cmod_with_v(mod, al_put(v, int64_t{13}, al_cons(ins, al_at_c<13>(v))));
}

/// Case-insensitively interns a symbol in the module table, assigning a deterministic id and recording emission order.
[[nodiscard]] AlVal xa_cmod_intern_sym(auto sname, auto mod) {
  const auto low = al_string_downcase(sname);
  const auto hit = xa_sb_get_val(low, xa_cmod_xcmsyms(mod));
  if (!al_is_null(hit)) {
    return al_cons(hit, mod);
  } else {
    const auto pair = xa_cmod_next_id(mod);
    const auto sid = al_head(pair);
    const auto mod2 = al_tail(pair);
    const auto v = al_tail(al_tail(al_tail(mod2)));
    const auto ntbl = xa_sb_put(low, sid, al_at_c<6>(v));
    [[maybe_unused]] const auto _x_th_1 = al_cons(al_cons(sid, low), al_at_c<7>(v));
    [[maybe_unused]] const auto _x_th_2 = al_put(al_put(v, int64_t{6}, ntbl), int64_t{7}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_cmod_with_v(mod2, _x_th_2);
    return al_cons(sid, _x_th_3);
  }
}

/// Interns a string literal in the module pool, deduplicating static data while preserving emission order.
[[nodiscard]] AlVal xa_cmod_intern_str(auto sval, auto mod) {
  const auto hit = xa_sb_get_val(sval, xa_cmod_xcmstrs(mod));
  if (!al_is_null(hit)) {
    return al_cons(hit, mod);
  } else {
    const auto pair = xa_cmod_next_id(mod);
    const auto sid = al_head(pair);
    const auto mod2 = al_tail(pair);
    const auto v = al_tail(al_tail(al_tail(mod2)));
    const auto ntbl = xa_sb_put(sval, sid, al_at_c<8>(v));
    [[maybe_unused]] const auto _x_th_1 = al_cons(al_cons(sid, sval), al_at_c<9>(v));
    [[maybe_unused]] const auto _x_th_2 = al_put(al_put(v, int64_t{8}, ntbl), int64_t{9}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_cmod_with_v(mod2, _x_th_2);
    return al_cons(sid, _x_th_3);
  }
}

/// Interns a decimal bigint literal string in the module pool for static initialization.
[[nodiscard]] AlVal xa_cmod_intern_big(auto decstr, auto mod) {
  const auto hit = xa_sb_get_val(decstr, xa_cmod_xcmbigs(mod));
  if (!al_is_null(hit)) {
    return al_cons(hit, mod);
  } else {
    const auto pair = xa_cmod_next_id(mod);
    const auto bid = al_head(pair);
    const auto mod2 = al_tail(pair);
    const auto v = al_tail(al_tail(al_tail(mod2)));
    const auto ntbl = xa_sb_put(decstr, bid, al_at_c<10>(v));
    [[maybe_unused]] const auto _x_th_1 = al_cons(al_cons(bid, decstr), al_at_c<11>(v));
    [[maybe_unused]] const auto _x_th_2 = al_put(al_put(v, int64_t{10}, ntbl), int64_t{11}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_cmod_with_v(mod2, _x_th_2);
    return al_cons(bid, _x_th_3);
  }
}

/// Registers a quoted datum in the module's quote table under a fresh id.
[[nodiscard]] AlVal xa_cmod_add_quote(auto qval, auto mod) {
  const auto pair = xa_cmod_next_id(mod);
  const auto qid = al_head(pair);
  const auto mod2 = al_tail(pair);
  const auto v = al_tail(al_tail(al_tail(mod2)));
  const auto nq = al_cons(al_cons(qid, qval), al_at_c<12>(v));
  return al_cons(qid, xa_cmod_with_v(mod2, al_put(v, int64_t{12}, nq)));
}

/// Checks whether a non-f64 integer fits in Alien's 61-bit signed tagged fixnum range `[-2^60, 2^60 - 1]`.
[[nodiscard]] AlVal xa_fixnum_fits(auto n) {
  return ((!al_is_f64(n)) &&
    (n >= int64_t{-1152921504606846976LL}) &&
    (n <= int64_t{1152921504606846975LL}));
}

/// Builtin table partition (`a*`): maps name to `(arity direct-rt-label closure-rt-label)`.
[[nodiscard]] AlVal xa_builtin_info_a(auto name) {
  if (al_equal(name, "at")) {
    return al_list(int64_t{2}, "rt_b_at", "rt_clo_at");
  } else if (al_equal(name, "append")) {
    return al_list(int64_t{-1}, "rt_b_append", "rt_clo_append");
  } else if (al_equal(name, "append-file")) {
    return al_list(int64_t{2}, "rt_b_append_file", "rt_clo_append_file");
  } else if (al_equal(name, "assoc")) {
    return al_list(int64_t{2}, "rt_b_assoc", "rt_clo_assoc");
  } else if (al_equal(name, "apply")) {
    return al_list(int64_t{-1}, "rt_b_apply", "rt_clo_apply");
  } else if (al_equal(name, "adler32-update")) {
    return al_list(int64_t{4}, "rt_b_adler32_update", "rt_clo_adler32_update");
  } else if (al_equal(name, "adler32-combine")) {
    return al_list(int64_t{3}, "rt_b_adler32_combine", "rt_clo_adler32_combine");
  } else {
    return xa_word_builtin_info(name);
  }
}

/// Builtin table partition (`b*`): byte/bytes primitives mapped to `(arity direct-rt-label closure-rt-label)`.
[[nodiscard]] AlVal xa_builtin_info_b(auto name) {
  if (al_equal(name, "byte")) {
    return al_list(int64_t{2}, "rt_b_char_code_at", "rt_clo_char_code_at");
  } else if (al_equal(name, "bytes-byte")) {
    return al_list(int64_t{1}, "rt_b_bytes_byte", "rt_clo_bytes_byte");
  } else if (al_equal(name, "bytes-u32")) {
    return al_list(int64_t{1}, "rt_b_bytes_u32", "rt_clo_bytes_u32");
  } else if (al_equal(name, "bytes-u64")) {
    return al_list(int64_t{1}, "rt_b_bytes_u64", "rt_clo_bytes_u64");
  } else if (al_equal(name, "bytes-concat")) {
    return al_list(int64_t{1}, "rt_b_bytes_concat", "rt_clo_bytes_concat");
  } else if (al_equal(name, "bytes-patch-u32")) {
    return al_list(int64_t{3}, "rt_b_bytes_patch_u32", "rt_clo_bytes_patch_u32");
  } else if (al_equal(name, "bytes-write-file")) {
    return al_list(int64_t{3}, "rt_b_bytes_write_file", "rt_clo_bytes_write_file");
  } else if (al_equal(name, "bytes-u32-at")) {
    return al_list(int64_t{2}, "rt_b_bytes_u32_at", "rt_clo_bytes_u32_at");
  } else if (al_equal(name, "bytes-u64-at")) {
    return al_list(int64_t{2}, "rt_b_bytes_u64_at", "rt_clo_bytes_u64_at");
  } else if (al_equal(name, "bytes-skip-ws")) {
    return al_list(int64_t{2}, "rt_b_bytes_skip_ws", "rt_clo_bytes_skip_ws");
  } else if (al_equal(name, "bytes-scan-atom")) {
    return al_list(int64_t{2}, "rt_b_bytes_scan_atom", "rt_clo_bytes_scan_atom");
  } else if (al_equal(name, "bytes-find-byte")) {
    return al_list(int64_t{3}, "rt_b_bytes_find_byte", "rt_clo_bytes_find_byte");
  } else if (al_equal(name, "bytes-find-non-ascii")) {
    return al_list(int64_t{2}, "rt_b_bytes_find_non_ascii", "rt_clo_bytes_find_non_ascii");
  } else if (al_equal(name, "bytes-find-html-special")) {
    return al_list(int64_t{2}, "rt_b_bytes_find_html_special", "rt_clo_bytes_find_html_special");
  } else if (al_equal(name, "bytes-find-byte-in")) {
    return al_list(int64_t{4}, "rt_b_bytes_find_byte_in", "rt_clo_bytes_find_byte_in");
  } else if (al_equal(name, "bytes-find-json-special")) {
    return al_list(int64_t{3}, "rt_b_bytes_find_json_special", "rt_clo_bytes_find_json_special");
  } else if (al_equal(name, "bytes-skip-json-ws")) {
    return al_list(int64_t{3}, "rt_b_bytes_skip_json_ws", "rt_clo_bytes_skip_json_ws");
  } else if (al_equal(name, "bytes-span-eq")) {
    return al_list(int64_t{3}, "rt_b_string_eq_at", "rt_clo_string_eq_at");
  } else if (al_equal(name, "bytes-crc32c")) {
    return al_list(int64_t{3}, "rt_b_bytes_crc32c", "rt_clo_bytes_crc32c");
  } else if (al_equal(name, "bytes-to-i64-vec")) {
    return al_list(int64_t{3}, "rt_b_bytes_to_i64_vec", "rt_clo_bytes_to_i64_vec");
  } else if (al_equal(name, "bytes-to-f64-vec")) {
    return al_list(int64_t{3}, "rt_b_bytes_to_f64_vec", "rt_clo_bytes_to_f64_vec");
  } else if (al_equal(name, "bytes-to-i32-vec")) {
    return al_list(int64_t{3}, "rt_b_bytes_to_i32_vec", "rt_clo_bytes_to_i32_vec");
  } else if (al_equal(name, "bytes-to-f32-vec")) {
    return al_list(int64_t{3}, "rt_b_bytes_to_f32_vec", "rt_clo_bytes_to_f32_vec");
  } else if (al_equal(name, "bytes-from-tvec")) {
    return al_list(int64_t{3}, "rt_b_bytes_from_tvec", "rt_clo_bytes_from_tvec");
  } else if (al_equal(name, "bytes-i64-at")) {
    return al_list(int64_t{2}, "rt_b_bytes_i64_at", "rt_clo_bytes_i64_at");
  } else {
    return xa_word_builtin_info(name);
  }
}

/// Builtin table partition (`c*`): cons/list/char/cli primitives mapped to `(arity direct-rt-label closure-rt-label)`.
[[nodiscard]] AlVal xa_builtin_info_c(auto name) {
  if (al_equal(name, "cat")) {
    return al_list(int64_t{-1}, "rt_b_string_append", "rt_clo_string_append");
  } else if (al_equal(name, "cons")) {
    return al_list(int64_t{2}, "rt_b_cons", "rt_clo_cons");
  } else if (al_equal(name, "car")) {
    return al_list(int64_t{1}, "rt_b_car", "rt_clo_car");
  } else if (al_equal(name, "cdr")) {
    return al_list(int64_t{1}, "rt_b_cdr", "rt_clo_cdr");
  } else if (al_equal(name, "cadr")) {
    return al_list(int64_t{1}, "rt_b_cadr", "rt_clo_cadr");
  } else if (al_equal(name, "cddr")) {
    return al_list(int64_t{1}, "rt_b_cddr", "rt_clo_cddr");
  } else if (al_equal(name, "caar")) {
    return al_list(int64_t{1}, "rt_b_caar", "rt_clo_caar");
  } else if (al_equal(name, "cdar")) {
    return al_list(int64_t{1}, "rt_b_cdar", "rt_clo_cdar");
  } else if (al_equal(name, "char-code")) {
    return al_list(int64_t{1}, "rt_b_char_code", "rt_clo_char_code");
  } else if (al_equal(name, "char-code-at")) {
    return al_list(int64_t{2}, "rt_b_char_code_at", "rt_clo_char_code_at");
  } else if (al_equal(name, "cli-args")) {
    return al_list(int64_t{0}, "rt_b_cli_args", "rt_clo_cli_args");
  } else if (al_equal(name, "crc32c-u8-vec")) {
    return al_list(int64_t{4}, "rt_b_crc32c_u8_vec", "rt_clo_crc32c_u8_vec");
  } else if (al_equal(name, "crc32c-str")) {
    return al_list(int64_t{4}, "rt_b_crc32c_str", "rt_clo_crc32c_str");
  } else if (al_equal(name, "crc32-ieee-u8-vec")) {
    return al_list(int64_t{4}, "rt_b_crc32_ieee_u8_vec", "rt_clo_crc32_ieee_u8_vec");
  } else if (al_equal(name, "crc32-ieee-str")) {
    return al_list(int64_t{4}, "rt_b_crc32_ieee_str", "rt_clo_crc32_ieee_str");
  } else {
    return xa_word_builtin_info(name);
  }
}

/// Builtin table partition (`e*`): equality, element access, and error mapped to runtime labels.
[[nodiscard]] AlVal xa_builtin_info_e(auto name) {
  if (al_equal(name, "eq")) {
    return al_list(int64_t{2}, "rt_b_eq", "rt_clo_eq");
  } else if (al_equal(name, "equal")) {
    return al_list(int64_t{2}, "rt_b_equal", "rt_clo_equal");
  } else if (al_equal(name, "elt")) {
    return al_list(int64_t{2}, "rt_b_elt", "rt_clo_elt");
  } else if (al_equal(name, "error")) {
    return al_list(int64_t{-1}, "rt_b_error", "rt_clo_error");
  } else if (al_equal(name, "ext-bytes-p")) {
    return al_list(int64_t{1}, "rt_ext_bytes_p", "rt_clo_ext_bytes_p");
  } else if (al_equal(name, "ext-bytes-from-str")) {
    return al_list(int64_t{1}, "rt_ext_bytes_from_str", "rt_clo_ext_bytes_from_str");
  } else if (al_equal(name, "ext-bytes-len")) {
    return al_list(int64_t{1}, "rt_ext_bytes_len", "rt_clo_ext_bytes_len");
  } else if (al_equal(name, "ext-bytes-u8-at")) {
    return al_list(int64_t{2}, "rt_ext_bytes_u8_at", "rt_clo_ext_bytes_u8_at");
  } else if (al_equal(name, "ext-bytes-u16-at")) {
    return al_list(int64_t{2}, "rt_ext_bytes_u16_at", "rt_clo_ext_bytes_u16_at");
  } else if (al_equal(name, "ext-bytes-u32-at")) {
    return al_list(int64_t{2}, "rt_ext_bytes_u32_at", "rt_clo_ext_bytes_u32_at");
  } else if (al_equal(name, "ext-bytes-i64-at")) {
    return al_list(int64_t{2}, "rt_ext_bytes_i64_at", "rt_clo_ext_bytes_i64_at");
  } else if (al_equal(name, "ext-bytes-u64-at")) {
    return al_list(int64_t{2}, "rt_ext_bytes_u64_at", "rt_clo_ext_bytes_u64_at");
  } else if (al_equal(name, "ext-bytes-slice")) {
    return al_list(int64_t{3}, "rt_ext_bytes_slice", "rt_clo_ext_bytes_slice");
  } else if (al_equal(name, "ext-bytes-to-str")) {
    return al_list(int64_t{3}, "rt_ext_bytes_to_str", "rt_clo_ext_bytes_to_str");
  } else if (al_equal(name, "ext-bytes-crc32c")) {
    return al_list(int64_t{4}, "rt_ext_bytes_crc32c", "rt_clo_ext_bytes_crc32c");
  } else if (al_equal(name, "ext-bytes-eq")) {
    return al_list(int64_t{2}, "rt_ext_bytes_eq", "rt_clo_ext_bytes_eq");
  } else if (al_equal(name, "ext-bytes-eq-str-at")) {
    return al_list(int64_t{3}, "rt_ext_bytes_eq_str_at", "rt_clo_ext_bytes_eq_str_at");
  } else if (al_equal(name, "ext-bytes-cmp-str-range")) {
    return al_list(int64_t{4}, "rt_ext_bytes_cmp_str_range", "rt_clo_ext_bytes_cmp_str_range");
  } else if (al_equal(name, "ext-bytes-f32-dot-at")) {
    return al_list(int64_t{4}, "rt_ext_bytes_f32_dot_at", "rt_clo_ext_bytes_f32_dot_at");
  } else if (al_equal(name, "ext-bytes-f32-l2-at")) {
    return al_list(int64_t{4}, "rt_ext_bytes_f32_l2_at", "rt_clo_ext_bytes_f32_l2_at");
  } else if (al_equal(name, "ext-bytes-f32-dot-batch")) {
    return al_list(int64_t{9}, "rt_b_ext_bytes_f32_dot_batch", "rt_clo_ext_bytes_f32_dot_batch");
  } else if (al_equal(name, "ext-bytes-f32-certify-slab")) {
    return al_list(
      int64_t{5},
      "rt_b_ext_bytes_f32_certify_slab",
      "rt_clo_ext_bytes_f32_certify_slab"
    );
  } else if (al_equal(name, "ext-bytes-f32-beam-search")) {
    return al_list(
      int64_t{4},
      "rt_b_ext_bytes_f32_beam_search",
      "rt_clo_ext_bytes_f32_beam_search"
    );
  } else {
    return nullptr;
  }
}

/// Builtin table partition (`fx*`): tagged fixnum arithmetic, comparisons, and bitwise ops.
[[nodiscard]] AlVal xa_builtin_info_fx(auto name) {
  if (al_equal(name, "fx+")) {
    return al_list(int64_t{2}, "rt_b_fx_add", "rt_clo_fx_add");
  } else if (al_equal(name, "fx-")) {
    return al_list(int64_t{-1}, "rt_b_fx_sub_v", "rt_clo_fx_sub");
  } else if (al_equal(name, "fx*")) {
    return al_list(int64_t{2}, "rt_b_fx_mul", "rt_clo_fx_mul");
  } else if (al_equal(name, "fx/")) {
    return al_list(int64_t{2}, "rt_b_fx_div", "rt_clo_fx_div");
  } else if (al_equal(name, "fxmod")) {
    return al_list(int64_t{2}, "rt_b_fx_mod", "rt_clo_fx_mod");
  } else if (al_equal(name, "fx<")) {
    return al_list(int64_t{2}, "rt_b_fx_lt", "rt_clo_fx_lt");
  } else if (al_equal(name, "fx>")) {
    return al_list(int64_t{2}, "rt_b_fx_gt", "rt_clo_fx_gt");
  } else if (al_equal(name, "fx<=")) {
    return al_list(int64_t{2}, "rt_b_fx_le", "rt_clo_fx_le");
  } else if (al_equal(name, "fx>=")) {
    return al_list(int64_t{2}, "rt_b_fx_ge", "rt_clo_fx_ge");
  } else if (al_equal(name, "fx=")) {
    return al_list(int64_t{2}, "rt_b_fx_eq", "rt_clo_fx_eq");
  } else if (al_equal(name, "fxand")) {
    return al_list(int64_t{2}, "rt_b_fxand", "rt_clo_fxand");
  } else if (al_equal(name, "fxor")) {
    return al_list(int64_t{2}, "rt_b_fxor", "rt_clo_fxor");
  } else if (al_equal(name, "fxxor")) {
    return al_list(int64_t{2}, "rt_b_fxxor", "rt_clo_fxxor");
  } else if (al_equal(name, "fxshl")) {
    return al_list(int64_t{2}, "rt_b_fxshl", "rt_clo_fxshl");
  } else if (al_equal(name, "fxshr")) {
    return al_list(int64_t{2}, "rt_b_fxshr", "rt_clo_fxshr");
  } else {
    return xa_word_builtin_info(name);
  }
}

/// Builtin table partition (`f64*`): scalar f64 math and unboxed f64-vec SIMD/vector ops.
[[nodiscard]] AlVal xa_builtin_info_f64(auto name) {
  if (al_equal(name, "f64-vec-from-list")) {
    return al_list(int64_t{1}, "rt_b_f64_vec_from_list", "rt_clo_f64_vec_from_list");
  } else if (al_equal(name, "f64-vec-len")) {
    return al_list(int64_t{1}, "rt_b_f64_vec_len", "rt_clo_f64_vec_len");
  } else if (al_equal(name, "f64-vec-ref")) {
    return al_list(int64_t{2}, "rt_b_f64_vec_ref", "rt_clo_f64_vec_ref");
  } else if (al_equal(name, "f64-vec-dot")) {
    return al_list(int64_t{2}, "rt_b_f64_vec_dot", "rt_clo_f64_vec_dot");
  } else if (al_equal(name, "f64-vec-add")) {
    return al_list(int64_t{2}, "rt_b_f64_vec_add", "rt_clo_f64_vec_add");
  } else if (al_equal(name, "f64-vec-mul")) {
    return al_list(int64_t{2}, "rt_b_f64_vec_mul", "rt_clo_f64_vec_mul");
  } else if (al_equal(name, "f64-vec-scale")) {
    return al_list(int64_t{2}, "rt_b_f64_vec_scale", "rt_clo_f64_vec_scale");
  } else if (al_equal(name, "f64-vec-sum")) {
    return al_list(int64_t{1}, "rt_b_f64_vec_sum", "rt_clo_f64_vec_sum");
  } else if (al_equal(name, "f64")) {
    return al_list(int64_t{1}, "rt_b_f64", "rt_clo_f64");
  } else if (al_equal(name, "f64->int")) {
    return al_list(int64_t{1}, "rt_b_f64_to_int", "rt_clo_f64_to_int");
  } else if (al_equal(name, "f64->str")) {
    return al_list(int64_t{1}, "rt_b_f64_to_str", "rt_clo_f64_to_str");
  } else if (al_equal(name, "f64p")) {
    return al_list(int64_t{1}, "rt_b_f64p", "rt_clo_f64p");
  } else if (al_equal(name, "f64+")) {
    return al_list(int64_t{2}, "rt_b_f64_add", "rt_clo_f64_add");
  } else if (al_equal(name, "f64-")) {
    return al_list(int64_t{2}, "rt_b_f64_sub", "rt_clo_f64_sub");
  } else if (al_equal(name, "f64*")) {
    return al_list(int64_t{2}, "rt_b_f64_mul", "rt_clo_f64_mul");
  } else if (al_equal(name, "f64/")) {
    return al_list(int64_t{2}, "rt_b_f64_div", "rt_clo_f64_div");
  } else if (al_equal(name, "f64sqrt")) {
    return al_list(int64_t{1}, "rt_b_f64_sqrt", "rt_clo_f64_sqrt");
  } else if (al_equal(name, "f64-floor")) {
    return al_list(int64_t{1}, "rt_b_f64_floor", "rt_clo_f64_floor");
  } else if (al_equal(name, "f64-ceil")) {
    return al_list(int64_t{1}, "rt_b_f64_ceil", "rt_clo_f64_ceil");
  } else if (al_equal(name, "f64-trunc")) {
    return al_list(int64_t{1}, "rt_b_f64_trunc", "rt_clo_f64_trunc");
  } else if (al_equal(name, "f64-fma")) {
    return al_list(int64_t{3}, "rt_b_f64_fma", "rt_clo_f64_fma");
  } else if (al_equal(name, "f64<")) {
    return al_list(int64_t{2}, "rt_b_f64_lt", "rt_clo_f64_lt");
  } else if (al_equal(name, "f64>")) {
    return al_list(int64_t{2}, "rt_b_f64_gt", "rt_clo_f64_gt");
  } else if (al_equal(name, "f64=")) {
    return al_list(int64_t{2}, "rt_b_f64_eq", "rt_clo_f64_eq");
  } else if (al_equal(name, "f64-vec-axpy")) {
    return al_list(int64_t{3}, "rt_b_f64_vec_axpy", "rt_clo_f64_vec_axpy");
  } else if (al_equal(name, "f64-vec-set")) {
    return al_list(int64_t{3}, "rt_b_f64_vec_set", "rt_clo_f64_vec_set");
  } else if (al_equal(name, "f64-vecp")) {
    return al_list(int64_t{1}, "rt_b_f64_vecp", "rt_clo_f64_vecp");
  } else if (al_equal(name, "f64-vec-filter-sel")) {
    return al_list(int64_t{5}, "rt_b_f64_vec_filter_sel", "rt_clo_f64_vec_filter_sel");
  } else if (al_equal(name, "f64-vec-scatter-add")) {
    return al_list(int64_t{5}, "rt_b_f64_vec_scatter_add", "rt_clo_f64_vec_scatter_add");
  } else if (al_equal(name, "f64-vec-mul-add1")) {
    return al_list(int64_t{3}, "rt_b_f64_vec_mul_add1", "rt_clo_f64_vec_mul_add1");
  } else if (al_equal(name, "f64-vec-scatter-add2")) {
    return al_list(int64_t{6}, "rt_b_f64_vec_scatter_add2", "rt_clo_f64_vec_scatter_add2");
  } else if (al_equal(name, "f64-vec-dot-sel")) {
    return al_list(int64_t{3}, "rt_b_f64_vec_dot_sel", "rt_clo_f64_vec_dot_sel");
  } else if (al_equal(name, "f64-vec-mask-filter")) {
    return al_list(int64_t{6}, "rt_b_f64_vec_mask_filter", "rt_clo_f64_vec_mask_filter");
  } else if (al_equal(name, "f64-vec-mask-dot")) {
    return al_list(int64_t{4}, "rt_b_f64_vec_mask_dot", "rt_clo_f64_vec_mask_dot");
  } else if (al_equal(name, "f64-beam-reset")) {
    return al_list(int64_t{4}, "rt_b_f64_beam_reset", "rt_clo_f64_beam_reset");
  } else if (al_equal(name, "f64-beam-merge")) {
    return al_list(int64_t{7}, "rt_b_f64_beam_merge", "rt_clo_f64_beam_merge");
  } else if (al_equal(name, "f64-beam-pop")) {
    return al_list(int64_t{2}, "rt_b_f64_beam_pop", "rt_clo_f64_beam_pop");
  } else if (al_equal(name, "f64-beam-sort")) {
    return al_list(int64_t{3}, "rt_b_f64_beam_sort", "rt_clo_f64_beam_sort");
  } else {
    return xa_word_builtin_info(name);
  }
}

/// Builtin table partition (`f32*`): binary32 arithmetic and unboxed vector operations.
[[nodiscard]] AlVal xa_builtin_info_f32(auto name) {
  if (al_equal(name, "f32-fma")) {
    return al_list(int64_t{3}, "rt_b_f32_fma", "rt_clo_f32_fma");
  } else if (al_equal(name, "f32-vec-make")) {
    return al_list(int64_t{2}, "rt_b_f32_vec_make", "rt_clo_f32_vec_make");
  } else if (al_equal(name, "f32-vec-from-list")) {
    return al_list(int64_t{1}, "rt_b_f32_vec_from_list", "rt_clo_f32_vec_from_list");
  } else if (al_equal(name, "f32-vecp")) {
    return al_list(int64_t{1}, "rt_b_f32_vecp", "rt_clo_f32_vecp");
  } else if (al_equal(name, "f32-vec-len")) {
    return al_list(int64_t{1}, "rt_b_f32_vec_len", "rt_clo_f32_vec_len");
  } else if (al_equal(name, "f32-vec-ref")) {
    return al_list(int64_t{2}, "rt_b_f32_vec_ref", "rt_clo_f32_vec_ref");
  } else if (al_equal(name, "f32-vec-set")) {
    return al_list(int64_t{3}, "rt_b_f32_vec_set", "rt_clo_f32_vec_set");
  } else if (al_equal(name, "f32-vec-dot")) {
    return al_list(int64_t{2}, "rt_b_f32_vec_dot", "rt_clo_f32_vec_dot");
  } else if (al_equal(name, "f32-vec-add")) {
    return al_list(int64_t{2}, "rt_b_f32_vec_add", "rt_clo_f32_vec_add");
  } else if (al_equal(name, "f32-vec-scale")) {
    return al_list(int64_t{2}, "rt_b_f32_vec_scale", "rt_clo_f32_vec_scale");
  } else if (al_equal(name, "f32-vec-sum")) {
    return al_list(int64_t{1}, "rt_b_f32_vec_sum", "rt_clo_f32_vec_sum");
  } else if (al_equal(name, "f32-vec-dot-batch")) {
    return al_list(int64_t{8}, "rt_b_f32_vec_dot_batch", "rt_clo_f32_vec_dot_batch");
  } else if (al_equal(name, "f32-vec-dot-rows")) {
    return al_list(int64_t{7}, "rt_b_f32_vec_dot_rows", "rt_clo_f32_vec_dot_rows");
  } else if (al_equal(name, "f32-vec-dot-at")) {
    return al_list(int64_t{5}, "rt_b_f32_vec_dot_at", "rt_clo_f32_vec_dot_at");
  } else if (al_equal(name, "f32-beam-step")) {
    return al_list(int64_t{10}, "rt_b_f32_beam_step", "rt_clo_f32_beam_step");
  } else if (al_equal(name, "f32-beam-search")) {
    return al_list(int64_t{10}, "rt_b_f32_beam_search", "rt_clo_f32_beam_search");
  } else if (al_equal(name, "f32-vec-rng-select")) {
    return al_list(int64_t{10}, "rt_b_f32_vec_rng_select", "rt_clo_f32_vec_rng_select");
  } else {
    return xa_word_builtin_info(name);
  }
}

/// Builtin table partition (`ffi-*`): foreign memory and null-pointer primitives.
[[nodiscard]] AlVal xa_builtin_info_ffi(auto name) {
  if (al_equal(name, "ffi-null-ptr")) {
    return al_list(int64_t{0}, "rt_ffi_null_ptr", "rt_clo_ffi_null_ptr");
  } else if (al_equal(name, "ffi-ptr-null?")) {
    return al_list(int64_t{1}, "rt_ffi_ptr_null_p", "rt_clo_ffi_ptr_null_p");
  } else if (al_equal(name, "ffi-ptr-add")) {
    return al_list(int64_t{2}, "rt_ffi_ptr_add", "rt_clo_ffi_ptr_add");
  } else if (al_equal(name, "ffi-read-bytes")) {
    return al_list(int64_t{2}, "rt_ffi_read_bytes", "rt_clo_ffi_read_bytes");
  } else if (al_equal(name, "ffi-write-bytes")) {
    return al_list(int64_t{3}, "rt_ffi_write_bytes", "rt_clo_ffi_write_bytes");
  } else if (al_equal(name, "ffi-read-str")) {
    return al_list(int64_t{2}, "rt_ffi_read_str", "rt_clo_ffi_read_str");
  } else if (al_equal(name, "ffi-read-cstr")) {
    return al_list(int64_t{2}, "rt_ffi_read_cstr", "rt_clo_ffi_read_cstr");
  } else if (al_equal(name, "ffi-read-i64")) {
    return al_list(int64_t{2}, "rt_ffi_read_i64", "rt_clo_ffi_read_i64");
  } else if (al_equal(name, "ffi-read-i64-fx")) {
    return al_list(int64_t{2}, "rt_ffi_read_i64_fx", "rt_clo_ffi_read_i64_fx");
  } else if (al_equal(name, "ffi-write-i64")) {
    return al_list(int64_t{3}, "rt_ffi_write_i64", "rt_clo_ffi_write_i64");
  } else if (al_equal(name, "ffi-read-i32")) {
    return al_list(int64_t{2}, "rt_ffi_read_i32", "rt_clo_ffi_read_i32");
  } else if (al_equal(name, "ffi-read-u32")) {
    return al_list(int64_t{2}, "rt_ffi_read_u32", "rt_clo_ffi_read_u32");
  } else if (al_equal(name, "ffi-write-i32")) {
    return al_list(int64_t{3}, "rt_ffi_write_i32", "rt_clo_ffi_write_i32");
  } else if (al_equal(name, "ffi-read-f64")) {
    return al_list(int64_t{2}, "rt_ffi_read_f64", "rt_clo_ffi_read_f64");
  } else if (al_equal(name, "ffi-write-f64")) {
    return al_list(int64_t{3}, "rt_ffi_write_f64", "rt_clo_ffi_write_f64");
  } else if (al_equal(name, "ffi-read-f32")) {
    return al_list(int64_t{2}, "rt_ffi_read_f32", "rt_clo_ffi_read_f32");
  } else if (al_equal(name, "ffi-write-f32")) {
    return al_list(int64_t{3}, "rt_ffi_write_f32", "rt_clo_ffi_write_f32");
  } else if (al_equal(name, "ffi-read-u32-be")) {
    return al_list(int64_t{2}, "rt_ffi_read_u32_be", "rt_clo_ffi_read_u32_be");
  } else if (al_equal(name, "ffi-write-u32-be")) {
    return al_list(int64_t{3}, "rt_ffi_write_u32_be", "rt_clo_ffi_write_u32_be");
  } else if (al_equal(name, "ffi-read-u64-be")) {
    return al_list(int64_t{2}, "rt_ffi_read_u64_be", "rt_clo_ffi_read_u64_be");
  } else if (al_equal(name, "ffi-write-u64-be")) {
    return al_list(int64_t{3}, "rt_ffi_write_u64_be", "rt_clo_ffi_write_u64_be");
  } else if (al_equal(name, "ffi-alloc-buf")) {
    return al_list(int64_t{1}, "rt_ffi_alloc_buf", "rt_clo_ffi_alloc_buf");
  } else if (al_equal(name, "ffi-free-buf")) {
    return al_list(int64_t{2}, "rt_ffi_free_buf", "rt_clo_ffi_free_buf");
  } else if (al_equal(name, "ffi-state-get")) {
    return al_list(int64_t{0}, "rt_ffi_state_get", "rt_clo_ffi_state_get");
  } else if (al_equal(name, "ffi-state-set")) {
    return al_list(int64_t{1}, "rt_ffi_state_set", "rt_clo_ffi_state_set");
  } else if (al_equal(name, "ffi-handle-new")) {
    return al_list(int64_t{1}, "rt_ffi_handle_new", "rt_clo_ffi_handle_new");
  } else if (al_equal(name, "ffi-handle-get")) {
    return al_list(int64_t{1}, "rt_ffi_handle_get", "rt_clo_ffi_handle_get");
  } else if (al_equal(name, "ffi-handle-set")) {
    return al_list(int64_t{2}, "rt_ffi_handle_set", "rt_clo_ffi_handle_set");
  } else if (al_equal(name, "ffi-handle-take")) {
    return al_list(int64_t{1}, "rt_ffi_handle_take", "rt_clo_ffi_handle_take");
  } else if (al_equal(name, "ffi-handle-put")) {
    return al_list(int64_t{2}, "rt_ffi_handle_put", "rt_clo_ffi_handle_put");
  } else if (al_equal(name, "ffi-handle-poison")) {
    return al_list(int64_t{1}, "rt_ffi_handle_poison", "rt_clo_ffi_handle_poison");
  } else if (al_equal(name, "ffi-handle-free")) {
    return al_list(int64_t{1}, "rt_ffi_handle_free", "rt_clo_ffi_handle_free");
  } else if (al_equal(name, "ffi-handle-valid-p")) {
    return al_list(int64_t{1}, "rt_ffi_handle_valid_p", "rt_clo_ffi_handle_valid_p");
  } else if (al_equal(name, "ffi-ext-bytes-wrap")) {
    return al_list(int64_t{1}, "rt_ffi_ext_bytes_wrap", "rt_clo_ffi_ext_bytes_wrap");
  } else if (al_equal(name, "ffi-secret-alloc")) {
    return al_list(int64_t{1}, "rt_ffi_secret_alloc", "rt_clo_ffi_secret_alloc");
  } else if (al_equal(name, "ffi-zeroize!")) {
    return al_list(int64_t{2}, "rt_ffi_zeroize", "rt_clo_ffi_zeroize");
  } else if (al_equal(name, "ffi-read-u8")) {
    return al_list(int64_t{2}, "rt_ffi_read_u8", "rt_clo_ffi_read_u8");
  } else if (al_equal(name, "ffi-write-u8")) {
    return al_list(int64_t{3}, "rt_ffi_write_u8", "rt_clo_ffi_write_u8");
  } else if (al_equal(name, "ffi-memcpy")) {
    return al_list(int64_t{3}, "rt_ffi_memcpy", "rt_clo_ffi_memcpy");
  } else if (al_equal(name, "ffi-find-json-special")) {
    return al_list(int64_t{3}, "rt_ffi_find_json_special", "rt_clo_ffi_find_json_special");
  } else if (al_equal(name, "ffi-skip-json-ws")) {
    return al_list(int64_t{3}, "rt_ffi_skip_json_ws", "rt_clo_ffi_skip_json_ws");
  } else if (al_equal(name, "ffi-memset")) {
    return al_list(int64_t{3}, "rt_ffi_memset", "rt_clo_ffi_memset");
  } else if (al_equal(name, "ffi-span-eq")) {
    return al_list(int64_t{3}, "rt_ffi_span_eq", "rt_clo_ffi_span_eq");
  } else if (al_equal(name, "ffi-copy-at")) {
    return al_list(int64_t{5}, "rt_ffi_copy_at", "rt_clo_ffi_copy_at");
  } else if (al_equal(name, "ffi-scan-copy-json-str")) {
    return al_list(int64_t{6}, "rt_ffi_scan_copy_json_str", "rt_clo_ffi_scan_copy_json_str");
  } else if (al_equal(name, "ffi-parse-i64-to")) {
    return al_list(int64_t{5}, "rt_ffi_parse_i64_to", "rt_clo_ffi_parse_i64_to");
  } else if (al_equal(name, "ffi-parse-f64-to")) {
    return al_list(int64_t{5}, "rt_ffi_parse_f64_to", "rt_clo_ffi_parse_f64_to");
  } else if (al_equal(name, "ffi-memeq")) {
    return al_list(int64_t{5}, "rt_ffi_memeq", "rt_clo_ffi_memeq");
  } else if (al_equal(name, "ffi-read-leb128-to")) {
    return al_list(int64_t{5}, "rt_ffi_read_leb128_to", "rt_clo_ffi_read_leb128_to");
  } else if (al_equal(name, "ffi-read-zigzag-to")) {
    return al_list(int64_t{5}, "rt_ffi_read_zigzag_to", "rt_clo_ffi_read_zigzag_to");
  } else if (al_equal(name, "ffi-read-zigzag-array")) {
    return al_list(int64_t{5}, "rt_ffi_read_zigzag_array", "rt_clo_ffi_read_zigzag_array");
  } else if (al_equal(name, "ffi-write-leb128")) {
    return al_list(int64_t{4}, "rt_ffi_write_leb128", "rt_clo_ffi_write_leb128");
  } else if (al_equal(name, "ffi-write-zigzag")) {
    return al_list(int64_t{4}, "rt_ffi_write_zigzag", "rt_clo_ffi_write_zigzag");
  } else if (al_equal(name, "ffi-write-i64-dec")) {
    return al_list(int64_t{4}, "rt_ffi_write_i64_dec", "rt_clo_ffi_write_i64_dec");
  } else if (al_equal(name, "ffi-write-zigzag-from")) {
    return al_list(int64_t{5}, "rt_ffi_write_zigzag_from", "rt_clo_ffi_write_zigzag_from");
  } else if (al_equal(name, "ffi-write-zigzag-array")) {
    return al_list(int64_t{5}, "rt_ffi_write_zigzag_array", "rt_clo_ffi_write_zigzag_array");
  } else if (al_equal(name, "ffi-read-f64-vec")) {
    return al_list(int64_t{2}, "rt_ffi_read_f64_vec", "rt_clo_ffi_read_f64_vec");
  } else if (al_equal(name, "ffi-read-f64-vec-into!")) {
    return al_list(int64_t{3}, "rt_ffi_read_f64_vec_into", "rt_clo_ffi_read_f64_vec_into");
  } else if (al_equal(name, "ffi-write-f64-vec")) {
    return al_list(int64_t{3}, "rt_ffi_write_f64_vec", "rt_clo_ffi_write_f64_vec");
  } else if (al_equal(name, "ffi-read-i64-vec")) {
    return al_list(int64_t{2}, "rt_ffi_read_i64_vec", "rt_clo_ffi_read_i64_vec");
  } else if (al_equal(name, "ffi-write-i64-vec")) {
    return al_list(int64_t{3}, "rt_ffi_write_i64_vec", "rt_clo_ffi_write_i64_vec");
  } else if (al_equal(name, "ffi-f64-dot-ptr")) {
    return al_list(int64_t{3}, "rt_ffi_f64_dot_ptr", "rt_clo_ffi_f64_dot_ptr");
  } else if (al_equal(name, "ffi-f64-dot-norm-ptr")) {
    return al_list(int64_t{3}, "rt_ffi_f64_dot_norm_ptr", "rt_clo_ffi_f64_dot_norm_ptr");
  } else {
    return nullptr;
  }
}

/// Second-char dispatcher for `f*` builtins (`fx*`, `f64*`, `f32*`, `ffi-*`, function/future/format/force).
[[nodiscard]] AlVal xa_builtin_info_f(auto name) {
  if (al_len(name) < int64_t{2}) {
    return nullptr;
  } else {
    const auto xar_case_k = al_at_c<1>(name);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{102}:
        {
          return xa_builtin_info_ffi(name);
        }
        case int64_t{120}:
        {
          return xa_builtin_info_fx(name);
        }
        case int64_t{54}:
        {
          return xa_builtin_info_f64(name);
        }
        case int64_t{51}:
        {
          return xa_builtin_info_f32(name);
        }
        case int64_t{49}:
        {
          return xa_word_builtin_info(name);
        }
        case int64_t{117}:
        {
          if (al_equal(name, "functionp")) {
            return al_list(int64_t{1}, "rt_b_functionp", "rt_clo_functionp");
          } else if (al_equal(name, "funcall")) {
            return al_list(int64_t{-1}, "rt_b_funcall", "rt_clo_funcall");
          } else if (al_equal(name, "futurep")) {
            return al_list(int64_t{1}, "rt_b_futurep", "rt_clo_futurep");
          } else {
            return nullptr;
          }
        }
        case int64_t{100}:
        {
          return xa_builtin_info_fd(name);
        }
        case int64_t{105}:
        {
          if (al_equal(name, "fixnump")) {
            return al_list(int64_t{1}, "rt_b_fixnump", "rt_clo_fixnump");
          } else {
            return nullptr;
          }
        }
        case int64_t{111}:
        {
          if (al_equal(name, "format-sexp")) {
            return al_list(int64_t{1}, "rt_b_format_sexp", "rt_clo_format_sexp");
          } else if (al_equal(name, "format-program")) {
            return al_list(int64_t{1}, "rt_b_format_program", "rt_clo_format_program");
          } else if (al_equal(name, "force")) {
            return al_list(int64_t{1}, "rt_b_force", "rt_clo_force");
          } else {
            return nullptr;
          }
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Builtin table partition for `fd-*` file descriptor I/O builtins.
[[nodiscard]] AlVal xa_builtin_info_fd(auto name) {
  if (al_equal(name, "fd-open")) {
    return al_list(int64_t{3}, "rt_b_fd_open", "rt_clo_fd_open");
  } else if (al_equal(name, "fd-close")) {
    return al_list(int64_t{1}, "rt_b_fd_close", "rt_clo_fd_close");
  } else if (al_equal(name, "fd-size")) {
    return al_list(int64_t{1}, "rt_b_fd_size", "rt_clo_fd_size");
  } else if (al_equal(name, "fd-pread")) {
    return al_list(int64_t{3}, "rt_b_fd_pread", "rt_clo_fd_pread");
  } else if (al_equal(name, "fd-pwrite")) {
    return al_list(int64_t{3}, "rt_b_fd_pwrite", "rt_clo_fd_pwrite");
  } else if (al_equal(name, "fd-write-append")) {
    return al_list(int64_t{2}, "rt_b_fd_write_append", "rt_clo_fd_write_append");
  } else if (al_equal(name, "fd-pread-u8")) {
    return al_list(int64_t{3}, "rt_b_fd_pread_u8", "rt_clo_fd_pread_u8");
  } else if (al_equal(name, "fd-pwrite-u8")) {
    return al_list(int64_t{5}, "rt_b_fd_pwrite_u8", "rt_clo_fd_pwrite_u8");
  } else if (al_equal(name, "fd-pwrite-u8-slice")) {
    return al_list(int64_t{5}, "rt_b_fd_pwrite_u8", "rt_clo_fd_pwrite_u8_slice");
  } else if (al_equal(name, "fd-fdatasync")) {
    return al_list(int64_t{1}, "rt_b_fd_fdatasync", "rt_clo_fd_fdatasync");
  } else if (al_equal(name, "fd-ftruncate")) {
    return al_list(int64_t{2}, "rt_b_fd_ftruncate", "rt_clo_fd_ftruncate");
  } else if (al_equal(name, "fd-fallocate")) {
    return al_list(int64_t{3}, "rt_b_fd_fallocate", "rt_clo_fd_fallocate");
  } else if (al_equal(name, "fd-fallocate-keep-size")) {
    return al_list(int64_t{3}, "rt_b_fd_fallocate_keep_size", "rt_clo_fd_fallocate_keep_size");
  } else if (al_equal(name, "fd-fsync-dir")) {
    return al_list(int64_t{1}, "rt_b_fd_fsync_dir", "rt_clo_fd_fsync_dir");
  } else if (al_equal(name, "fd-flock")) {
    return al_list(int64_t{2}, "rt_b_fd_flock", "rt_clo_fd_flock");
  } else if (al_equal(name, "fd-mmap-ro")) {
    return al_list(int64_t{3}, "rt_b_fd_mmap_ro", "rt_clo_fd_mmap_ro");
  } else if (al_equal(name, "fd-munmap")) {
    return al_list(int64_t{1}, "rt_b_fd_munmap", "rt_clo_fd_munmap");
  } else if (al_equal(name, "fd-mmap-len")) {
    return al_list(int64_t{1}, "rt_b_fd_mmap_len", "rt_clo_fd_mmap_len");
  } else if (al_equal(name, "fd-mmap-read-u8")) {
    return al_list(int64_t{3}, "rt_b_fd_mmap_read_u8", "rt_clo_fd_mmap_read_u8");
  } else if (al_equal(name, "fd-mmap-read-i64")) {
    return al_list(int64_t{2}, "rt_b_fd_mmap_read_i64", "rt_clo_fd_mmap_read_i64");
  } else if (al_equal(name, "fd-mmap-read-i64-vec")) {
    return al_list(int64_t{3}, "rt_b_fd_mmap_read_i64_vec", "rt_clo_fd_mmap_read_i64_vec");
  } else if (al_equal(name, "fd-mmap-read-f64-vec")) {
    return al_list(int64_t{3}, "rt_b_fd_mmap_read_f64_vec", "rt_clo_fd_mmap_read_f64_vec");
  } else if (al_equal(name, "fd-mmap-read-i32-vec")) {
    return al_list(int64_t{3}, "rt_b_fd_mmap_read_i32_vec", "rt_clo_fd_mmap_read_i32_vec");
  } else if (al_equal(name, "fd-mmap-read-f32-vec")) {
    return al_list(int64_t{3}, "rt_b_fd_mmap_read_f32_vec", "rt_clo_fd_mmap_read_f32_vec");
  } else {
    return nullptr;
  }
}

/// Builtin table partition (`m*`): HAMT map, actor monitor, mmap, and list member ops.
[[nodiscard]] AlVal xa_builtin_info_m(auto name) {
  if (al_equal(name, "mod")) {
    return al_list(int64_t{2}, "rt_mod2", "rt_clo_mod");
  } else if (al_equal(name, "member")) {
    return al_list(int64_t{2}, "rt_b_member", "rt_clo_member");
  } else if (al_equal(name, "make-map")) {
    return al_list(int64_t{0}, "rt_b_make_map", "rt_clo_make_map");
  } else if (al_equal(name, "map")) {
    return al_list(int64_t{-1}, "rt_b_map_new", "rt_clo_map");
  } else if (al_equal(name, "make-pid")) {
    return al_list(int64_t{2}, "rt_b_make_pid", "rt_clo_make_pid");
  } else if (al_equal(name, "map-get")) {
    return al_list(int64_t{2}, "rt_b_map_get", "rt_clo_map_get");
  } else if (al_equal(name, "map-put")) {
    return al_list(int64_t{3}, "rt_b_map_put", "rt_clo_map_put");
  } else if (al_equal(name, "map-has")) {
    return al_list(int64_t{2}, "rt_b_map_has", "rt_clo_map_has");
  } else if (al_equal(name, "map-del")) {
    return al_list(int64_t{2}, "rt_b_map_del", "rt_clo_map_del");
  } else if (al_equal(name, "map-len")) {
    return al_list(int64_t{1}, "rt_b_map_len", "rt_clo_map_len");
  } else if (al_equal(name, "mut-bytes-p")) {
    return al_list(int64_t{1}, "rt_mut_bytes_p", "rt_clo_mut_bytes_p");
  } else if (al_equal(name, "mut-bytes-len")) {
    return al_list(int64_t{1}, "rt_mut_bytes_len", "rt_clo_mut_bytes_len");
  } else if (al_equal(name, "mut-bytes-u8-at")) {
    return al_list(int64_t{2}, "rt_mut_bytes_u8_at", "rt_clo_mut_bytes_u8_at");
  } else if (al_equal(name, "mut-bytes-u16-at")) {
    return al_list(int64_t{2}, "rt_mut_bytes_u16_at", "rt_clo_mut_bytes_u16_at");
  } else if (al_equal(name, "mut-bytes-u32-at")) {
    return al_list(int64_t{2}, "rt_mut_bytes_u32_at", "rt_clo_mut_bytes_u32_at");
  } else if (al_equal(name, "mut-bytes-i64-at")) {
    return al_list(int64_t{2}, "rt_mut_bytes_i64_at", "rt_clo_mut_bytes_i64_at");
  } else if (al_equal(name, "mut-bytes-set-u8!")) {
    return al_list(int64_t{3}, "rt_mut_bytes_set_u8", "rt_clo_mut_bytes_set_u8");
  } else if (al_equal(name, "mut-bytes-set-u16!")) {
    return al_list(int64_t{3}, "rt_mut_bytes_set_u16", "rt_clo_mut_bytes_set_u16");
  } else if (al_equal(name, "mut-bytes-set-u32!")) {
    return al_list(int64_t{3}, "rt_mut_bytes_set_u32", "rt_clo_mut_bytes_set_u32");
  } else if (al_equal(name, "mut-bytes-set-i64!")) {
    return al_list(int64_t{3}, "rt_mut_bytes_set_i64", "rt_clo_mut_bytes_set_i64");
  } else if (al_equal(name, "mut-bytes-fill!")) {
    return al_list(int64_t{4}, "rt_mut_bytes_fill", "rt_clo_mut_bytes_fill");
  } else if (al_equal(name, "mut-bytes-copy-from!")) {
    return al_list(int64_t{5}, "rt_mut_bytes_copy_from", "rt_clo_mut_bytes_copy_from");
  } else if (al_equal(name, "mut-bytes-swizzle4!")) {
    return al_list(int64_t{6}, "rt_mut_bytes_swizzle4", "rt_clo_mut_bytes_swizzle4");
  } else if (al_equal(name, "mut-bytes-color-conv!")) {
    return al_list(int64_t{9}, "rt_mut_bytes_color_conv", "rt_clo_mut_bytes_color_conv");
  } else if (al_equal(name, "mut-bytes-png-unfilter-row!")) {
    return al_list(int64_t{9}, "rt_mut_bytes_png_unfilter", "rt_clo_mut_bytes_png_unfilter");
  } else if (al_equal(name, "mut-bytes-yuv420-to-rgba!")) {
    return al_list(int64_t{9}, "rt_mut_bytes_yuv420_to_rgba", "rt_clo_mut_bytes_yuv420_to_rgba");
  } else if (al_equal(name, "map-keys")) {
    return al_list(int64_t{1}, "rt_b_map_keys", "rt_clo_map_keys");
  } else if (al_equal(name, "mapp")) {
    return al_list(int64_t{1}, "rt_b_mapp", "rt_clo_mapp");
  } else if (al_equal(name, "map-from-pairs")) {
    return al_list(int64_t{1}, "rt_b_map_from_pairs", "rt_clo_map_from_pairs");
  } else if (al_equal(name, "map-merge")) {
    return al_list(int64_t{2}, "rt_b_map_merge", "rt_clo_map_merge");
  } else if (al_equal(name, "map-fold")) {
    return al_list(int64_t{3}, "rt_b_map_fold", "rt_clo_map_fold");
  } else if (al_equal(name, "monitor")) {
    return al_list(int64_t{1}, "rt_b_monitor", "rt_clo_monitor");
  } else if (al_equal(name, "mmap-file")) {
    return al_list(int64_t{1}, "rt_b_mmap_file", "rt_clo_mmap_file");
  } else {
    return nullptr;
  }
}

/// Builtin table partition (`n*`): null/not/number predicates, nth, and distributed node ops.
[[nodiscard]] AlVal xa_builtin_info_n(auto name) {
  if (al_equal(name, "null")) {
    return al_list(int64_t{1}, "rt_b_null", "rt_clo_null");
  } else if (al_equal(name, "not")) {
    return al_list(int64_t{1}, "rt_b_not", "rt_clo_not");
  } else if (al_equal(name, "numberp")) {
    return al_list(int64_t{1}, "rt_b_numberp", "rt_clo_numberp");
  } else if (al_equal(name, "nth")) {
    return al_list(int64_t{2}, "rt_b_nth", "rt_clo_nth");
  } else if (al_equal(name, "number-to-string")) {
    return al_list(int64_t{1}, "rt_b_number_to_string", "rt_clo_number_to_string");
  } else if (al_equal(name, "node-listen")) {
    return al_list(int64_t{2}, "rt_b_node_listen", "rt_clo_node_listen");
  } else if (al_equal(name, "node-connect")) {
    return al_list(int64_t{3}, "rt_b_node_connect", "rt_clo_node_connect");
  } else {
    return nullptr;
  }
}

/// Builtin table partition (`p*`): pair/pid predicates, I/O print, parallel map/fold, and Lisp parser.
[[nodiscard]] AlVal xa_builtin_info_p(auto name) {
  if (al_equal(name, "put")) {
    return al_list(int64_t{3}, "rt_b_put", "rt_clo_put");
  } else if (al_equal(name, "pairp")) {
    return al_list(int64_t{1}, "rt_b_pairp", "rt_clo_pairp");
  } else if (al_equal(name, "print")) {
    return al_list(int64_t{-1}, "rt_b_print", "rt_clo_print");
  } else if (al_equal(name, "print-err")) {
    return al_list(int64_t{-1}, "rt_b_print_err", "rt_clo_print_err");
  } else if (al_equal(name, "pidp")) {
    return al_list(int64_t{1}, "rt_b_pidp", "rt_clo_pidp");
  } else if (al_equal(name, "pmap")) {
    return al_list(int64_t{2}, "rt_b_pmap", "rt_clo_pmap");
  } else if (al_equal(name, "pmap-vec")) {
    return al_list(int64_t{2}, "rt_b_pmap_vec", "rt_clo_pmap_vec");
  } else if (al_equal(name, "pfold")) {
    return al_list(int64_t{4}, "rt_b_pfold", "rt_clo_pfold");
  } else if (al_equal(name, "parse-lisp")) {
    return al_list(int64_t{1}, "rt_b_parse_lisp", "rt_clo_parse_lisp");
  } else if (al_equal(name, "proc-spawn")) {
    return al_list(int64_t{1}, "rt_b_proc_spawn", "rt_clo_proc_spawn");
  } else if (al_equal(name, "proc-write")) {
    return al_list(int64_t{2}, "rt_b_proc_write", "rt_clo_proc_write");
  } else if (al_equal(name, "proc-read-line")) {
    return al_list(int64_t{1}, "rt_b_proc_read_line", "rt_clo_proc_read_line");
  } else if (al_equal(name, "proc-wait")) {
    return al_list(int64_t{1}, "rt_b_proc_wait", "rt_clo_proc_wait");
  } else {
    return nullptr;
  }
}

/// Builtin table partition (`r*`): list reverse, file/stdin reads, and actor mailbox recv.
[[nodiscard]] AlVal xa_builtin_info_r(auto name) {
  if (al_equal(name, "reverse")) {
    return al_list(int64_t{1}, "rt_b_reverse", "rt_clo_reverse");
  } else if (al_equal(name, "read-file")) {
    return al_list(int64_t{1}, "rt_b_read_file", "rt_clo_read_file");
  } else if (al_equal(name, "read-line")) {
    return al_list(int64_t{0}, "rt_b_read_line", "rt_clo_read_line");
  } else if (al_equal(name, "recv")) {
    return al_list(int64_t{0}, "rt_b_recv", "rt_clo_recv");
  } else if (al_equal(name, "recv-timeout")) {
    return al_list(int64_t{1}, "rt_b_recv_timeout", "rt_clo_recv_timeout");
  } else {
    return nullptr;
  }
}

/// Builtin table partition (`st*`): string inspection, search, join, and conversion primitives.
[[nodiscard]] AlVal xa_builtin_info_st(auto name) {
  if (al_equal(name, "strbuf-new")) {
    return al_list(int64_t{1}, "rt_b_strbuf_new", "rt_clo_strbuf_new");
  } else if (al_equal(name, "strbufp")) {
    return al_list(int64_t{1}, "rt_b_strbufp", "rt_clo_strbufp");
  } else if (al_equal(name, "strbuf-len")) {
    return al_list(int64_t{1}, "rt_b_strbuf_len", "rt_clo_strbuf_len");
  } else if (al_equal(name, "strbuf-push-byte!")) {
    return al_list(int64_t{2}, "rt_b_strbuf_push_byte", "rt_clo_strbuf_push_byte");
  } else if (al_equal(name, "strbuf-push-str!")) {
    return al_list(int64_t{2}, "rt_b_strbuf_push_str", "rt_clo_strbuf_push_str");
  } else if (al_equal(name, "strbuf-push-slice!")) {
    return al_list(int64_t{4}, "rt_b_strbuf_push_slice", "rt_clo_strbuf_push_slice");
  } else if (al_equal(name, "strbuf-push-backref!")) {
    return al_list(int64_t{3}, "rt_b_strbuf_push_backref", "rt_clo_strbuf_push_backref");
  } else if (al_equal(name, "strbuf-push-i64!")) {
    return al_list(int64_t{2}, "rt_b_strbuf_push_i64", "rt_clo_strbuf_push_i64");
  } else if (al_equal(name, "strbuf-to-str")) {
    return al_list(int64_t{1}, "rt_b_strbuf_to_str", "rt_clo_strbuf_to_str");
  } else if (al_equal(name, "strbuf-clear!")) {
    return al_list(int64_t{1}, "rt_b_strbuf_clear", "rt_clo_strbuf_clear");
  } else if (al_equal(name, "str")) {
    return al_list(int64_t{1}, "rt_b_str", "rt_clo_str");
  } else if (al_equal(name, "stringp")) {
    return al_list(int64_t{1}, "rt_b_stringp", "rt_clo_stringp");
  } else if (al_equal(name, "string-length")) {
    return al_list(int64_t{1}, "rt_b_string_length", "rt_clo_string_length");
  } else if (al_equal(name, "string-ref")) {
    return al_list(int64_t{2}, "rt_b_string_ref", "rt_clo_string_ref");
  } else if (al_equal(name, "string-append")) {
    return al_list(int64_t{-1}, "rt_b_string_append", "rt_clo_string_append");
  } else if (al_equal(name, "string-downcase")) {
    return al_list(int64_t{1}, "rt_b_string_downcase", "rt_clo_string_downcase");
  } else if (al_equal(name, "string-to-symbol")) {
    return al_list(int64_t{1}, "rt_b_string_to_symbol", "rt_clo_string_to_symbol");
  } else if (al_equal(name, "string-to-number")) {
    return al_list(int64_t{1}, "rt_b_string_to_number", "rt_clo_string_to_number");
  } else if (al_equal(name, "string-eq-at")) {
    return al_list(int64_t{3}, "rt_b_string_eq_at", "rt_clo_string_eq_at");
  } else if (al_equal(name, "string-find")) {
    return al_list(int64_t{3}, "rt_b_string_find", "rt_clo_string_find");
  } else if (al_equal(name, "string-join")) {
    return al_list(int64_t{2}, "rt_b_string_join", "rt_clo_string_join");
  } else {
    return xa_word_builtin_info(name);
  }
}

/// Builtin table partition (`sy*`): symbol conversions and Linux filesystem/process syscalls.
[[nodiscard]] AlVal xa_builtin_info_sy(auto name) {
  if (al_equal(name, "sym")) {
    return al_list(int64_t{1}, "rt_b_sym", "rt_clo_sym");
  } else if (al_equal(name, "symbolp")) {
    return al_list(int64_t{1}, "rt_b_symbolp", "rt_clo_symbolp");
  } else if (al_equal(name, "symbol-to-string")) {
    return al_list(int64_t{1}, "rt_b_symbol_to_string", "rt_clo_symbol_to_string");
  } else if (al_equal(name, "sys-argv")) {
    return al_list(int64_t{0}, "rt_b_sys_argv", "rt_clo_sys_argv");
  } else if (al_equal(name, "sys-stat")) {
    return al_list(int64_t{1}, "rt_b_sys_stat", "rt_clo_sys_stat");
  } else if (al_equal(name, "sys-random-bytes")) {
    return al_list(int64_t{1}, "rt_b_sys_random_bytes", "rt_clo_sys_random_bytes");
  } else if (al_equal(name, "sys-lstat")) {
    return al_list(int64_t{1}, "rt_b_sys_lstat", "rt_clo_sys_lstat");
  } else if (al_equal(name, "sys-readlink")) {
    return al_list(int64_t{1}, "rt_b_sys_readlink", "rt_clo_sys_readlink");
  } else if (al_equal(name, "sys-getcwd")) {
    return al_list(int64_t{0}, "rt_b_sys_getcwd", "rt_clo_sys_getcwd");
  } else if (al_equal(name, "sys-mkdir")) {
    return al_list(int64_t{1}, "rt_b_sys_mkdir", "rt_clo_sys_mkdir");
  } else if (al_equal(name, "sys-rename")) {
    return al_list(int64_t{2}, "rt_b_sys_rename", "rt_clo_sys_rename");
  } else if (al_equal(name, "sys-unlink")) {
    return al_list(int64_t{1}, "rt_b_sys_unlink", "rt_clo_sys_unlink");
  } else if (al_equal(name, "sys-time-ns")) {
    return al_list(int64_t{0}, "rt_b_sys_time_ns", "rt_clo_sys_time_ns");
  } else if (al_equal(name, "sys-wall-seconds")) {
    return al_list(int64_t{0}, "rt_b_sys_wall_seconds", "rt_clo_sys_wall_seconds");
  } else if (al_equal(name, "sys-readdir")) {
    return al_list(int64_t{1}, "rt_b_sys_readdir", "rt_clo_sys_readdir");
  } else if (al_equal(name, "sys-exec")) {
    return al_list(int64_t{2}, "rt_b_sys_exec", "rt_clo_sys_exec");
  } else if (al_equal(name, "sys-fd-read-ptr")) {
    return al_list(int64_t{3}, "rt_b_sys_fd_read_ptr", "rt_clo_sys_fd_read_ptr");
  } else if (al_equal(name, "sys-fd-read-exact-ptr")) {
    return al_list(int64_t{3}, "rt_b_sys_fd_read_exact_ptr", "rt_clo_sys_fd_read_exact_ptr");
  } else if (al_equal(name, "sys-fd-write-ptr")) {
    return al_list(int64_t{3}, "rt_b_sys_fd_write_ptr", "rt_clo_sys_fd_write_ptr");
  } else if (al_equal(name, "sys-fd-read-bytes")) {
    return al_list(int64_t{2}, "rt_b_sys_fd_read_bytes", "rt_clo_sys_fd_read_bytes");
  } else if (al_equal(name, "sys-fd-write-bytes")) {
    return al_list(int64_t{4}, "rt_b_sys_fd_write_bytes", "rt_clo_sys_fd_write_bytes");
  } else {
    return nullptr;
  }
}

/// Builtin table partition (`sl*`): zero-copy string slice primitives.
[[nodiscard]] AlVal xa_builtin_info_sl(auto name) {
  if (al_equal(name, "slice")) {
    return al_list(int64_t{3}, "rt_b_slice", "rt_clo_slice");
  } else if (al_equal(name, "slicep")) {
    return al_list(int64_t{1}, "rt_b_slicep", "rt_clo_slicep");
  } else if (al_equal(name, "slice-len")) {
    return al_list(int64_t{1}, "rt_b_slice_len", "rt_clo_slice_len");
  } else if (al_equal(name, "slice-ref")) {
    return al_list(int64_t{2}, "rt_b_slice_ref", "rt_clo_slice_ref");
  } else if (al_equal(name, "slice-to-string")) {
    return al_list(int64_t{1}, "rt_b_slice_to_string", "rt_clo_slice_to_string");
  } else if (al_equal(name, "slice-to-symbol")) {
    return al_list(int64_t{1}, "rt_b_slice_to_symbol", "rt_clo_slice_to_symbol");
  } else if (al_equal(name, "slice-eq")) {
    return al_list(int64_t{2}, "rt_b_slice_eq", "rt_clo_slice_eq");
  } else {
    return nullptr;
  }
}

/// Second-char dispatcher for `s*` builtins (`st*`, `sy*`, `sl*`, `sha256`, `shm-ring-*`, `sub`, `spawn`, `self`, `send`).
[[nodiscard]] AlVal xa_builtin_info_s(auto name) {
  if (al_len(name) < int64_t{2}) {
    return nullptr;
  } else {
    const auto xar_case_k = al_at_c<1>(name);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{116}:
        {
          return xa_builtin_info_st(name);
        }
        case int64_t{104}:
        {
          if (al_equal(name, "sha256")) {
            return al_list(int64_t{1}, "rt_b_sha256", "rt_clo_sha256");
          } else if (al_equal(name, "shm-ring-attach")) {
            return al_list(int64_t{1}, "rt_b_shm_ring_attach", "rt_clo_shm_ring_attach");
          } else if (al_equal(name, "shm-ring-call")) {
            return al_list(int64_t{3}, "rt_b_shm_ring_call", "rt_clo_shm_ring_call");
          } else if (al_equal(name, "shm-ring-close")) {
            return al_list(int64_t{1}, "rt_b_shm_ring_close", "rt_clo_shm_ring_close");
          } else {
            return nullptr;
          }
        }
        case int64_t{121}:
        {
          return xa_builtin_info_sy(name);
        }
        case int64_t{108}:
        {
          return xa_builtin_info_sl(name);
        }
        case int64_t{117}:
        {
          if (al_equal(name, "substring") || al_equal(name, "sub")) {
            return al_list(int64_t{3}, "rt_b_substring", "rt_clo_substring");
          } else {
            return nullptr;
          }
        }
        case int64_t{112}:
        {
          if (al_equal(name, "spawn")) {
            return al_list(int64_t{2}, "rt_b_spawn", "rt_clo_spawn");
          } else {
            return nullptr;
          }
        }
        case int64_t{101}:
        {
          if (al_equal(name, "self")) {
            return al_list(int64_t{0}, "rt_b_self", "rt_clo_self");
          } else if (al_equal(name, "send")) {
            return al_list(int64_t{2}, "rt_b_send", "rt_clo_send");
          } else {
            return xa_word_builtin_info(name);
          }
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Builtin table partition (`v*`): boxed polymorphic vector primitives and family-polymorphic vector ops.
[[nodiscard]] AlVal xa_builtin_info_v(auto name) {
  if (al_equal(name, "vec")) {
    return al_list(int64_t{-1}, "rt_b_vec", "rt_clo_vec");
  } else if (al_equal(name, "vec-ref")) {
    return al_list(int64_t{2}, "rt_b_vec_ref", "rt_clo_vec_ref");
  } else if (al_equal(name, "vec-set")) {
    return al_list(int64_t{3}, "rt_b_vec_set", "rt_clo_vec_set");
  } else if (al_equal(name, "vec-len")) {
    return al_list(int64_t{1}, "rt_b_vec_len", "rt_clo_vec_len");
  } else if (al_equal(name, "vecp")) {
    return al_list(int64_t{1}, "rt_b_vecp", "rt_clo_vecp");
  } else if (al_equal(name, "vec-append")) {
    return al_list(int64_t{2}, "rt_b_vecx_append", "rt_clo_vecx_append");
  } else if (al_equal(name, "vec-push")) {
    return al_list(int64_t{2}, "rt_b_vecx_push", "rt_clo_vecx_push");
  } else if (al_equal(name, "vec-sub")) {
    return al_list(int64_t{3}, "rt_b_vecx_sub", "rt_clo_vecx_sub");
  } else if (al_equal(name, "vec-take")) {
    return al_list(int64_t{2}, "rt_b_vecx_take", "rt_clo_vecx_take");
  } else if (al_equal(name, "vec-drop")) {
    return al_list(int64_t{2}, "rt_b_vecx_drop", "rt_clo_vecx_drop");
  } else if (al_equal(name, "vec-tail")) {
    return al_list(int64_t{1}, "rt_b_vecx_tail", "rt_clo_vecx_tail");
  } else {
    return xa_word_builtin_info(name);
  }
}

/// Builtin table partition (`i32*`): unboxed i32-vec constructors, element ops, and reductions.
[[nodiscard]] AlVal xa_builtin_info_i32(auto name) {
  if (al_equal(name, "i32-vec-make")) {
    return al_list(int64_t{2}, "rt_b_i32_vec_make", "rt_clo_i32_vec_make");
  } else if (al_equal(name, "i32-vec-from-list")) {
    return al_list(int64_t{1}, "rt_b_i32_vec_from_list", "rt_clo_i32_vec_from_list");
  } else if (al_equal(name, "i32-vecp")) {
    return al_list(int64_t{1}, "rt_b_i32_vecp", "rt_clo_i32_vecp");
  } else if (al_equal(name, "i32-vec-len")) {
    return al_list(int64_t{1}, "rt_b_i32_vec_len", "rt_clo_i32_vec_len");
  } else if (al_equal(name, "i32-vec-ref")) {
    return al_list(int64_t{2}, "rt_b_i32_vec_ref", "rt_clo_i32_vec_ref");
  } else if (al_equal(name, "i32-vec-set")) {
    return al_list(int64_t{3}, "rt_b_i32_vec_set", "rt_clo_i32_vec_set");
  } else if (al_equal(name, "i32-vec-add")) {
    return al_list(int64_t{2}, "rt_b_i32_vec_add", "rt_clo_i32_vec_add");
  } else if (al_equal(name, "i32-vec-dot")) {
    return al_list(int64_t{2}, "rt_b_i32_vec_dot", "rt_clo_i32_vec_dot");
  } else if (al_equal(name, "i32-vec-sum")) {
    return al_list(int64_t{1}, "rt_b_i32_vec_sum", "rt_clo_i32_vec_sum");
  } else if (al_equal(name, "i32-vec-filter-range")) {
    return al_list(int64_t{5}, "rt_b_i32_vec_filter_range", "rt_clo_i32_vec_filter_range");
  } else if (al_equal(name, "i32-vec-hist")) {
    return al_list(int64_t{4}, "rt_b_i32_vec_hist", "rt_clo_i32_vec_hist");
  } else if (al_equal(name, "i32-vec-pack-cond")) {
    return al_list(int64_t{7}, "rt_b_i32_vec_pack_cond", "rt_clo_i32_vec_pack_cond");
  } else if (al_equal(name, "i32-vec-filter-sel")) {
    return al_list(int64_t{4}, "rt_b_i32_vec_filter_sel", "rt_clo_i32_vec_filter_sel");
  } else if (al_equal(name, "i32-vec-mask-range")) {
    return al_list(int64_t{5}, "rt_b_i32_vec_mask_range", "rt_clo_i32_vec_mask_range");
  } else if (al_equal(name, "i32-vec-argon2-fill-block")) {
    return al_list(
      int64_t{7},
      "rt_b_i32_vec_argon2_fill_block",
      "rt_clo_i32_vec_argon2_fill_block"
    );
  } else if (al_equal(name, "i32-vec-vp8l-xform")) {
    return al_list(int64_t{6}, "rt_b_i32_vec_vp8l_xform", "rt_clo_i32_vec_vp8l_xform");
  } else if (al_equal(name, "i32-vec-jpeg-idct8x8")) {
    return al_list(int64_t{5}, "rt_b_i32_vec_jpeg_idct8x8", "rt_clo_i32_vec_jpeg_idct8x8");
  } else {
    return nullptr;
  }
}

/// Builtin table partition (`i*`): `int` conversion, the exact-integer predicate, unboxed `i64-vec*`, and fallback to `i32-vec*`.
[[nodiscard]] AlVal xa_builtin_info_i(auto name) {
  if (al_equal(name, "int")) {
    return al_list(int64_t{1}, "rt_b_int", "rt_clo_int");
  } else if (al_equal(name, "integerp")) {
    return al_list(int64_t{1}, "rt_b_numberp", "rt_clo_numberp");
  } else if (al_equal(name, "i64-vec-make")) {
    return al_list(int64_t{2}, "rt_b_i64_vec_make", "rt_clo_i64_vec_make");
  } else if (al_equal(name, "i64-vec-from-list")) {
    return al_list(int64_t{1}, "rt_b_i64_vec_from_list", "rt_clo_i64_vec_from_list");
  } else if (al_equal(name, "i64-vec-len")) {
    return al_list(int64_t{1}, "rt_b_i64_vec_len", "rt_clo_i64_vec_len");
  } else if (al_equal(name, "i64-vec-ref")) {
    return al_list(int64_t{2}, "rt_b_i64_vec_ref", "rt_clo_i64_vec_ref");
  } else if (al_equal(name, "i64-vec-set")) {
    return al_list(int64_t{3}, "rt_b_i64_vec_set", "rt_clo_i64_vec_set");
  } else if (al_equal(name, "i64-vec-sum")) {
    return al_list(int64_t{1}, "rt_b_i64_vec_sum", "rt_clo_i64_vec_sum");
  } else if (al_equal(name, "i64-vecp")) {
    return al_list(int64_t{1}, "rt_b_i64_vecp", "rt_clo_i64_vecp");
  } else if (al_equal(name, "i64-vec-radix-part8")) {
    return al_list(int64_t{4}, "rt_b_i64_vec_radix_part8", "rt_clo_i64_vec_radix_part8");
  } else if (al_equal(name, "i64-vec-count-distinct-sel")) {
    return al_list(
      int64_t{2},
      "rt_b_i64_vec_count_distinct_sel",
      "rt_clo_i64_vec_count_distinct_sel"
    );
  } else if (al_equal(name, "i64-vec-hash-sum")) {
    return al_list(int64_t{4}, "rt_b_i64_vec_hash_sum", "rt_clo_i64_vec_hash_sum");
  } else if (al_equal(name, "i64-vec-ntt")) {
    return al_list(int64_t{4}, "rt_b_i64_vec_ntt", "rt_clo_i64_vec_ntt");
  } else if (al_equal(name, "i64-vec-pqmul")) {
    return al_list(int64_t{4}, "rt_b_i64_vec_pqmul", "rt_clo_i64_vec_pqmul");
  } else if (al_equal(name, "i64-vec-ecc")) {
    return al_list(int64_t{4}, "rt_b_i64_vec_ecc", "rt_clo_i64_vec_ecc");
  } else if (al_equal(name, "i64-vec-jpeg-fdct8x8")) {
    return al_list(int64_t{7}, "rt_b_i64_vec_jpeg_fdct8x8", "rt_clo_i64_vec_jpeg_fdct8x8");
  } else if (al_equal(name, "i64-popcnt")) {
    return al_list(int64_t{1}, "rt_b_i64_popcnt", "rt_clo_i64_popcnt");
  } else if (al_equal(name, "i64-ctz")) {
    return al_list(int64_t{1}, "rt_b_i64_ctz", "rt_clo_i64_ctz");
  } else if (al_equal(name, "i64-clz")) {
    return al_list(int64_t{1}, "rt_b_i64_clz", "rt_clo_i64_clz");
  } else {
    return xa_builtin_info_i32(name);
  }
}

/// Builtin table partition (`u8*`): unboxed byte-vector (`u8-vec`) constructors, indexing, byte and 2D rectangle
/// copies, find, sum, and the compact-code row scans.
[[nodiscard]] AlVal xa_builtin_info_u8(auto name) {
  if (al_equal(name, "u8-vec-make")) {
    return al_list(int64_t{2}, "rt_b_u8_vec_make", "rt_clo_u8_vec_make");
  } else if (al_equal(name, "u8-vec-from-list")) {
    return al_list(int64_t{1}, "rt_b_u8_vec_from_list", "rt_clo_u8_vec_from_list");
  } else if (al_equal(name, "u8-vecp")) {
    return al_list(int64_t{1}, "rt_b_u8_vecp", "rt_clo_u8_vecp");
  } else if (al_equal(name, "u8-vec-len")) {
    return al_list(int64_t{1}, "rt_b_u8_vec_len", "rt_clo_u8_vec_len");
  } else if (al_equal(name, "u8-vec-ref")) {
    return al_list(int64_t{2}, "rt_b_u8_vec_ref", "rt_clo_u8_vec_ref");
  } else if (al_equal(name, "u8-vec-set")) {
    return al_list(int64_t{3}, "rt_b_u8_vec_set", "rt_clo_u8_vec_set");
  } else if (al_equal(name, "u8-vec-copy-str")) {
    return al_list(int64_t{3}, "rt_b_u8_vec_copy_str", "rt_clo_u8_vec_copy_str");
  } else if (al_equal(name, "u8-vec-copy-str-2d")) {
    return al_list(int64_t{5}, "rt_b_u8_vec_copy_str_2d", "rt_clo_u8_vec_copy_str_2d");
  } else if (al_equal(name, "u8-vec-blit-2d")) {
    return al_list(int64_t{8}, "rt_b_u8_vec_blit_2d", "rt_clo_u8_vec_blit_2d");
  } else if (al_equal(name, "u8-vec-u16-at")) {
    return al_list(int64_t{2}, "rt_b_u8_vec_u16_at", "rt_clo_u8_vec_u16_at");
  } else if (al_equal(name, "u8-vec-u32-at")) {
    return al_list(int64_t{2}, "rt_b_u8_vec_u32_at", "rt_clo_u8_vec_u32_at");
  } else if (al_equal(name, "u8-vec-u56-at")) {
    return al_list(int64_t{2}, "rt_b_u8_vec_u56_at", "rt_clo_u8_vec_u56_at");
  } else if (al_equal(name, "u8-vec-set-u16")) {
    return al_list(int64_t{3}, "rt_b_u8_vec_set_u16", "rt_clo_u8_vec_set_u16");
  } else if (al_equal(name, "u8-vec-set-u32")) {
    return al_list(int64_t{3}, "rt_b_u8_vec_set_u32", "rt_clo_u8_vec_set_u32");
  } else if (al_equal(name, "u8-vec-set-u56")) {
    return al_list(int64_t{3}, "rt_b_u8_vec_set_u56", "rt_clo_u8_vec_set_u56");
  } else if (al_equal(name, "u8-vec-copy")) {
    return al_list(int64_t{5}, "rt_b_u8_vec_copy", "rt_clo_u8_vec_copy");
  } else if (al_equal(name, "u8-vec-fill")) {
    return al_list(int64_t{4}, "rt_b_u8_vec_fill", "rt_clo_u8_vec_fill");
  } else if (al_equal(name, "u8-vec-eq-range")) {
    return al_list(int64_t{5}, "rt_b_u8_vec_eq_range", "rt_clo_u8_vec_eq_range");
  } else if (al_equal(name, "u8-vec-byte-op")) {
    return al_list(int64_t{8}, "rt_b_u8_vec_byte_op", "rt_clo_u8_vec_byte_op");
  } else if (al_equal(name, "u8-vec-lut256")) {
    return al_list(int64_t{6}, "rt_b_u8_vec_lut256", "rt_clo_u8_vec_lut256");
  } else if (al_equal(name, "u8-vec-swizzle4")) {
    return al_list(int64_t{6}, "rt_b_u8_vec_swizzle4", "rt_clo_u8_vec_swizzle4");
  } else if (al_equal(name, "u8-vec-deinterleave")) {
    return al_list(int64_t{7}, "rt_b_u8_vec_deinterleave", "rt_clo_u8_vec_deinterleave");
  } else if (al_equal(name, "u8-vec-interleave")) {
    return al_list(int64_t{7}, "rt_b_u8_vec_interleave", "rt_clo_u8_vec_interleave");
  } else if (al_equal(name, "u8-vec-macc-u8")) {
    return al_list(int64_t{8}, "rt_b_u8_vec_macc_u8", "rt_clo_u8_vec_macc_u8");
  } else if (al_equal(name, "u8-vec-resample-h")) {
    return al_list(int64_t{8}, "rt_b_u8_vec_resample_h", "rt_clo_u8_vec_resample_h");
  } else if (al_equal(name, "u8-vec-resample-v16")) {
    return al_list(int64_t{8}, "rt_b_u8_vec_resample_v16", "rt_clo_u8_vec_resample_v16");
  } else if (al_equal(name, "u8-vec-png-unfilter-row")) {
    return al_list(int64_t{9}, "rt_b_u8_vec_png_unfilter_row", "rt_clo_u8_vec_png_unfilter_row");
  } else if (al_equal(name, "u8-vec-vp8-lpf")) {
    return al_list(int64_t{6}, "rt_b_u8_vec_vp8_lpf", "rt_clo_u8_vec_vp8_lpf");
  } else if (al_equal(name, "u8-vec-find")) {
    return al_list(int64_t{3}, "rt_b_u8_vec_find", "rt_clo_u8_vec_find");
  } else if (al_equal(name, "u8-vec-sum")) {
    return al_list(int64_t{1}, "rt_b_u8_vec_sum", "rt_clo_u8_vec_sum");
  } else if (al_equal(name, "u8-vec-hamming-rows")) {
    return al_list(int64_t{6}, "rt_b_u8_vec_hamming_rows", "rt_clo_u8_vec_hamming_rows");
  } else if (al_equal(name, "u8-vec-adc-rows")) {
    return al_list(int64_t{6}, "rt_b_u8_vec_adc_rows", "rt_clo_u8_vec_adc_rows");
  } else {
    return xa_word_builtin_info(name);
  }
}

/// Builtin table partition (`u*`): Unix-domain socket I/O primitives with fallback to `u8-vec*`.
[[nodiscard]] AlVal xa_builtin_info_u(auto name) {
  if (al_equal(name, "unix-listen")) {
    return al_list(int64_t{1}, "rt_b_unix_listen", "rt_clo_unix_listen");
  } else if (al_equal(name, "unix-accept")) {
    return al_list(int64_t{1}, "rt_b_unix_accept", "rt_clo_unix_accept");
  } else if (al_equal(name, "unix-connect")) {
    return al_list(int64_t{1}, "rt_b_unix_connect", "rt_clo_unix_connect");
  } else if (al_equal(name, "unix-read-line")) {
    return al_list(int64_t{1}, "rt_b_unix_read_line", "rt_clo_unix_read_line");
  } else if (al_equal(name, "unix-read-line-bounded")) {
    return al_list(int64_t{3}, "rt_b_unix_read_line_bounded", "rt_clo_unix_read_line_bounded");
  } else if (al_equal(name, "unix-write")) {
    return al_list(int64_t{2}, "rt_b_unix_write", "rt_clo_unix_write");
  } else if (al_equal(name, "unix-write-bounded")) {
    return al_list(int64_t{3}, "rt_b_unix_write_bounded", "rt_clo_unix_write_bounded");
  } else if (al_equal(name, "unix-close")) {
    return al_list(int64_t{1}, "rt_b_unix_close", "rt_clo_unix_close");
  } else if (al_equal(name, "uring-probe")) {
    return al_list(int64_t{0}, "rt_b_uring_probe", "rt_clo_uring_probe");
  } else if (al_equal(name, "uring-batch-pwrite-sync")) {
    return al_list(int64_t{4}, "rt_b_uring_batch_pwrite_sync", "rt_clo_uring_batch_pwrite_sync");
  } else if (al_equal(name, "uring-batch-pread-u8")) {
    return al_list(int64_t{3}, "rt_b_uring_batch_pread_u8", "rt_clo_uring_batch_pread_u8");
  } else if (al_equal(name, "uring-open")) {
    return al_list(int64_t{1}, "rt_b_uring_open", "rt_clo_uring_open");
  } else if (al_equal(name, "uring-close")) {
    return al_list(int64_t{1}, "rt_b_uring_close", "rt_clo_uring_close");
  } else if (al_equal(name, "uring-ring-pwrite-sync")) {
    return al_list(int64_t{5}, "rt_b_uring_ring_pwrite_sync", "rt_clo_uring_ring_pwrite_sync");
  } else if (al_equal(name, "uring-ring-pread-u8")) {
    return al_list(int64_t{4}, "rt_b_uring_ring_pread_u8", "rt_clo_uring_ring_pread_u8");
  } else {
    return xa_builtin_info_u8(name);
  }
}

/// Builtin table partition (`__*`): internal compiler runtime hooks for `recv-match`, `par-let`, and `future`.
[[nodiscard]] AlVal xa_builtin_info_under(auto name) {
  if (al_equal(name, "__xa_recv_stash_take")) {
    return al_list(int64_t{0}, "rt_b_recv_stash_take", "rt_clo_recv_stash_take");
  } else if (al_equal(name, "__xa_recv_stash_put")) {
    return al_list(int64_t{1}, "rt_b_recv_stash_put", "rt_clo_recv_stash_put");
  } else if (al_equal(name, "__xa_recv_deadline")) {
    return al_list(int64_t{1}, "rt_b_recv_deadline", "rt_clo_recv_deadline");
  } else if (al_equal(name, "__xa_recv_mbox_raw")) {
    return al_list(int64_t{1}, "rt_b_recv_mbox_raw", "rt_clo_recv_mbox_raw");
  } else if (al_equal(name, "__xa_par_run")) {
    return al_list(int64_t{1}, "rt_b_par_run", "rt_clo_par_run");
  } else if (al_equal(name, "__xa_par_vec")) {
    return al_list(int64_t{-1}, "rt_b_vec", "rt_clo_vec");
  } else if (al_equal(name, "__xa_par_ref")) {
    return al_list(int64_t{2}, "rt_b_vec_ref", "rt_clo_vec_ref");
  } else if (al_equal(name, "__xa_future")) {
    return al_list(int64_t{1}, "rt_b_future", "rt_clo_future");
  } else {
    return nullptr;
  }
}

/// First-character indexed lookup for the 142+ runtime builtins returning `(arity direct-label closure-label)` or nil.
[[nodiscard]] AlVal xa_builtin_info(auto name) {
  if (al_len(name) == int64_t{0}) {
    return nullptr;
  } else {
    const auto xar_case_k = al_at_c<0>(name);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{42}:
        {
          if (al_equal(name, "*")) {
            return al_list(int64_t{-1}, "rt_b_mul", "rt_clo_mul");
          } else {
            return nullptr;
          }
        }
        case int64_t{43}:
        {
          if (al_equal(name, "+")) {
            return al_list(int64_t{-1}, "rt_b_add", "rt_clo_add");
          } else {
            return nullptr;
          }
        }
        case int64_t{45}:
        {
          if (al_equal(name, "-")) {
            return al_list(int64_t{-1}, "rt_b_sub", "rt_clo_sub");
          } else {
            return nullptr;
          }
        }
        case int64_t{47}:
        {
          if (al_equal(name, "/")) {
            return al_list(int64_t{2}, "rt_div2", "rt_clo_div");
          } else {
            return nullptr;
          }
        }
        case int64_t{60}:
        {
          if (al_equal(name, "<")) {
            return al_list(int64_t{2}, "rt_b_lt", "rt_clo_lt");
          } else if (al_equal(name, "<=")) {
            return al_list(int64_t{2}, "rt_b_le", "rt_clo_le");
          } else {
            return nullptr;
          }
        }
        case int64_t{61}:
        {
          if (al_equal(name, "=")) {
            return al_list(int64_t{2}, "rt_b_num_eq", "rt_clo_num_eq");
          } else {
            return nullptr;
          }
        }
        case int64_t{62}:
        {
          if (al_equal(name, ">")) {
            return al_list(int64_t{2}, "rt_b_gt", "rt_clo_gt");
          } else if (al_equal(name, ">=")) {
            return al_list(int64_t{2}, "rt_b_ge", "rt_clo_ge");
          } else {
            return nullptr;
          }
        }
        case int64_t{95}:
        {
          return xa_builtin_info_under(name);
        }
        case int64_t{97}:
        {
          return xa_builtin_info_a(name);
        }
        case int64_t{98}:
        {
          return xa_builtin_info_b(name);
        }
        case int64_t{99}:
        {
          return xa_builtin_info_c(name);
        }
        case int64_t{100}:
        {
          if (al_equal(name, "del")) {
            return al_list(int64_t{2}, "rt_b_map_del", "rt_clo_map_del");
          } else {
            return nullptr;
          }
        }
        case int64_t{101}:
        {
          return xa_builtin_info_e(name);
        }
        case int64_t{102}:
        {
          return xa_builtin_info_f(name);
        }
        case int64_t{103}:
        {
          if (al_equal(name, "get")) {
            return al_list(int64_t{2}, "rt_b_map_get", "rt_clo_map_get");
          } else {
            return nullptr;
          }
        }
        case int64_t{105}:
        {
          return xa_builtin_info_i(name);
        }
        case int64_t{104}:
        {
          if (al_equal(name, "has")) {
            return al_list(int64_t{2}, "rt_b_map_has", "rt_clo_map_has");
          } else if (al_equal(name, "hmac-sha256")) {
            return al_list(int64_t{2}, "rt_b_hmac_sha256", "rt_clo_hmac_sha256");
          } else {
            return nullptr;
          }
        }
        case int64_t{108}:
        {
          if (al_equal(name, "len")) {
            return al_list(int64_t{1}, "rt_b_len", "rt_clo_len");
          } else if (al_equal(name, "list")) {
            return al_list(int64_t{-1}, "rt_b_list", "rt_clo_list");
          } else if (al_equal(name, "length")) {
            return al_list(int64_t{1}, "rt_b_length", "rt_clo_length");
          } else {
            return nullptr;
          }
        }
        case int64_t{109}:
        {
          return xa_builtin_info_m(name);
        }
        case int64_t{110}:
        {
          return xa_builtin_info_n(name);
        }
        case int64_t{112}:
        {
          return xa_builtin_info_p(name);
        }
        case int64_t{114}:
        {
          return xa_builtin_info_r(name);
        }
        case int64_t{115}:
        {
          return xa_builtin_info_s(name);
        }
        case int64_t{117}:
        {
          return xa_builtin_info_u(name);
        }
        case int64_t{118}:
        {
          return xa_builtin_info_v(name);
        }
        case int64_t{119}:
        {
          if (al_equal(name, "write-file")) {
            return al_list(int64_t{2}, "rt_b_write_file", "rt_clo_write_file");
          } else if (al_equal(name, "write-stdout")) {
            return al_list(int64_t{1}, "rt_b_write_stdout", "rt_clo_write_stdout");
          } else {
            return nullptr;
          }
        }
        case int64_t{120}:
        {
          if (al_equal(name, "xa-jit-call")) {
            return al_list(int64_t{3}, "rt_b_xa_jit_call", "rt_clo_xa_jit_call");
          } else if (al_equal(name, "xa-jit-sandbox")) {
            return al_list(int64_t{-1}, "rt_b_xa_jit_sandbox", "rt_clo_xa_jit_sandbox");
          } else if (al_equal(name, "xa-jit-sandbox-stats")) {
            return al_list(int64_t{-1}, "rt_b_xa_jit_sandbox_stats", "rt_clo_xa_jit_sandbox_stats");
          } else if (al_equal(name, "xa-jit-sandbox-isolated")) {
            return al_list(int64_t{-1}, "rt_b_xa_jit_sandbox_isolated", "rt_clo_xa_jit_sandbox_isolated");
          } else if (al_equal(name, "xa-write-elf-raw")) {
            return al_list(int64_t{2}, "rt_b_write_elf_raw", "rt_clo_write_elf_raw");
          } else if (al_equal(name, "xa-try")) {
            return al_list(int64_t{1}, "rt_b_xa_try", "rt_clo_xa_try");
          } else {
            return nullptr;
          }
        }
        default: break;
      }
    }
    return nullptr;
  }
}

/// Accepted argument-count range (min . max, max -1 = unbounded) of a builtin. Fixed-arity entries accept exactly
/// their table arity; the variadic (-1) entries are listed here from their runtime implementations.
[[nodiscard]] AlVal xa_builtin_arity_range(auto name, auto arity) {
  if (arity >= int64_t{0}) {
    return al_cons(arity, arity);
  } else if (al_equal(name, "-")) {
    return al_cons(int64_t{1}, int64_t{-1});
  } else if (al_equal(name, "apply")) {
    return al_cons(int64_t{2}, int64_t{-1});
  } else if (al_equal(name, "funcall")) {
    return al_cons(int64_t{1}, int64_t{-1});
  } else if (al_equal(name, "fx-")) {
    return al_cons(int64_t{1}, int64_t{2});
  } else if (al_equal(name, "xa-jit-sandbox") || al_equal(name, "xa-jit-sandbox-stats")) {
    return al_cons(int64_t{6}, int64_t{6});
  } else if (al_equal(name, "xa-jit-sandbox-isolated")) {
    return al_cons(int64_t{6}, int64_t{7});
  } else {
    return al_cons(int64_t{0}, int64_t{-1});
  }
}

/// Formats and raises a compile-time arity mismatch error from an `(min . max)` range and actual count.
[[nodiscard]] AlVal xa_arity_error(auto name, auto rng, auto argc) {
  throw std::runtime_error(al_str(al_cat("Arity mismatch: ", al_cat(name, al_cat(" expects ", al_cat([&]() -> AlVal {
  if (al_equal(al_head(rng), al_tail(rng))) {
    return al_cat(al_str(al_head(rng)), (al_equal(al_head(rng), int64_t{1}) ? " argument" : " arguments"));
  } else if (al_tail(rng) < int64_t{0}) {
    return al_cat("at least ", al_cat(al_str(al_head(rng)), (al_equal(al_head(rng), int64_t{1}) ? " argument" : " arguments")));
  } else {
    return al_cat(al_str(al_head(rng)), al_cat(" to ", al_cat(al_str(al_tail(rng)), " arguments")));
  }
}(), al_cat(", got ", al_str(argc))))))));
}

/// Verifies an argument count satisfies an `(min . max)` range (negative max = unbounded), failing on mismatch.
[[nodiscard]] AlVal xa_arity_check(auto name, auto rng, auto argc) {
  if ((argc >= al_head(rng)) && ((al_tail(rng) < int64_t{0}) || (argc <= al_tail(rng)))) {
    return true;
  } else {
    return xa_arity_error(name, rng, argc);
  }
}

/// Recognizes container base types eligible for `!T` affine uniqueness ownership and FBIP in-place updates.
[[nodiscard]] AlVal xa_type_fbip_base_p(auto s) {
  return (al_equal(s, "strbuf") ||
    al_equal(s, "vec") ||
    al_equal(s, "map") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec"));
}

/// Predicate testing whether a type symbol or string carries the `!` uniqueness-ownership prefix.
[[nodiscard]] AlVal xa_type_is_unique_p(auto typ) {
  if (al_truthy(xa_nt_ntu_p(typ))) {
    return true;
  } else if (al_is_sym(typ) || al_is_str(typ)) {
    const auto s = al_if(al_is_str(typ), [&]() { return typ; }, [&]() { return al_str(typ); });
    return ((al_len(s) > int64_t{0}) && al_equal(al_at_c<0>(s), int64_t{33}));
  } else if (al_is_pair(typ) && al_is_sym(al_head(typ))) {
    const auto s = al_str(al_head(typ));
    return ((al_len(s) > int64_t{0}) && al_equal(al_at_c<0>(s), int64_t{33}));
  } else {
    return nullptr;
  }
}

/// Strips the `!` prefix and enforces that only FBIP-capable container types carry uniqueness annotations.
[[nodiscard]] AlVal xa_type_unique_base(auto typ) {
  if (al_truthy(xa_nt_ntu_p(typ))) {
    return xa_type_unique_base(al_nth(int64_t{2}, typ));
  } else if (al_is_sym(typ) || al_is_str(typ)) {
    const auto s = al_if(al_is_str(typ), [&]() { return typ; }, [&]() { return al_str(typ); });
    const auto base = al_if((al_len(s) > int64_t{1}), [&]() { return al_string_downcase(al_sub(s, int64_t{1}, al_len(s))); }, [&]() { return ""; });
    if (al_truthy(xa_type_fbip_base_p(base))) {
      return base;
    } else {
      throw std::runtime_error(al_str("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec"));
    }
  } else if (al_is_pair(typ) && al_is_sym(al_head(typ))) {
    if (al_is_null(xa_proper_list_p(typ))) {
      throw std::runtime_error(al_str(al_cat("Type error: invalid unique parameterized type ", al_str(typ))));
    } else {
      const auto s = al_str(al_head(typ));
      const auto base = al_if((al_len(s) > int64_t{1}), [&]() { return al_string_downcase(al_sub(s, int64_t{1}, al_len(s))); }, [&]() { return ""; });
      const auto argc = xa_list_len(al_tail(typ));
      if (al_equal(base, "record")) {
        return "map";
      } else if (al_equal(base, "vec")) {
        if (al_equal(argc, int64_t{1})) {
          return "vec";
        } else if (al_equal(argc, int64_t{2}) && (!al_is_null(xa_vecn_parse(typ)))) {
          return "vec";
        } else {
          throw std::runtime_error(al_str(al_cat("Type error: Type !vec expects 1 type argument, got ", al_str(argc))));
        }
      } else if (al_equal(base, "map")) {
        if (al_equal(argc, int64_t{2})) {
          return "map";
        } else {
          throw std::runtime_error(al_str(al_cat("Type error: Type !map expects 2 type arguments, got ", al_str(argc))));
        }
      } else if (al_truthy(xa_vecn_packed_kind_p(base)) &&
        al_equal(argc, int64_t{1}) &&
        (!al_is_null(xa_vecn_parse(typ)))) {
        return base;
      } else {
        throw std::runtime_error(al_str(al_cat("Uniqueness annotation ! parameterized form only supported on (!vec T), (!vec T N), (!map K V) and (!f64-vec N), got ", s)));
      }
    }
  } else {
    throw std::runtime_error(al_str("Uniqueness annotation ! only supported on vec/map/i64-vec/f64-vec/f32-vec/i32-vec/u8-vec"));
  }
}

/// Recognizes built-in parameterized type constructors (`vec`, `list`, `pvec`, `map`, `pair`, `values`, `fn`, `struct`, `?`, `tuple`, `future`, `pid`, `or`).
[[nodiscard]] AlVal xa_builtin_type_ctor_p(auto s) {
  return (al_equal(s, "vec") ||
    al_equal(s, "list") ||
    al_equal(s, "pvec") ||
    al_equal(s, "map") ||
    al_equal(s, "pair") ||
    al_equal(s, "values") ||
    al_equal(s, "fn") ||
    al_equal(s, "struct") ||
    al_equal(s, "?") ||
    al_equal(s, "tuple") ||
    al_equal(s, "future") ||
    al_equal(s, "pid") ||
    al_equal(s, "or"));
}

/// Recognizes the Wave-T11 numeric type names `num` / `number`. They are ordinary built-in types that any
/// declaration may still shadow (a pre-existing `(trait (Num a) ...)` or `(type num i64)` keeps working), so
/// they stay out of the reserved-name list and are recognized as atomic type arguments here instead.
[[nodiscard]] AlVal xa_numeric_type_name_p(auto s) {
  return (al_equal(s, "num") || al_equal(s, "number"));
}

/// Recognizes reserved built-in type names so generic declarations reject them as type parameter names.
[[nodiscard]] AlVal xa_builtin_type_name_p(auto s) {
  return xa_str_in(
    s,
    "any",
    "t",
    "nil",
    "_",
    "i64",
    "int",
    "fixnum",
    "f64",
    "float",
    "bool",
    "boolean",
    "str",
    "string",
    "sym",
    "symbol",
    "slice",
    "strbuf",
    "ext-bytes",
    "mut-bytes",
    "f64-vec",
    "i64-vec",
    "f32-vec",
    "i32-vec",
    "u8-vec",
    "vec",
    "vector",
    "pvec",
    "map",
    "pid",
    "pair",
    "list",
    "fn",
    "function",
    "values",
    "struct",
    "data",
    "type",
    "module",
    "import",
    "?",
    "tuple",
    "future",
    "or",
    "record",
    "dyn"
  );
}

/// True for the two Wave-T11 numeric-tower spellings. They name the `num` primitive in every signature, but a
/// user program may still declare a `Num` struct, ADT, alias or trait that shadows them, so they are kept out
/// of `xa-builtin-type-name-p`, which is what guards declaration names.
[[nodiscard]] AlVal xa_num_prim_name_p(auto s) {
  return (al_equal(s, "num") || al_equal(s, "number"));
}

/// True for every name a type annotation resolves to a primitive: the builtin type names plus `num` and
/// `number`. This is the predicate a type-parameter name is rejected against, so `(trait (Ord num) ...)`,
/// `(def (pick (num Ord)) ...)` and `(impl ((num Show)) ...)` are refused exactly as `alien-eval` and
/// `alien-verify` refuse them.
[[nodiscard]] AlVal xa_prim_type_name_p(auto s) {
  return al_or(xa_builtin_type_name_p(s), [&]() -> AlVal { return xa_num_prim_name_p(s); });
}

/// True when the program declares a struct, ADT or type alias named `s`. The normalizer is handed two shapes
/// of declaration table: the `__typ_decl:` map macro expansion builds, and the `struct:` / `data:` /
/// ` ?typmeta:` keys of the struct-type table the later passes carry. Only `num` and `number` ever need this
/// question asked, so both shapes are consulted rather than threading a flag through every caller.
[[nodiscard]] AlVal xa_tdecl_any_p(auto s, auto stbl) {
  return ((!al_is_null(stbl)) &&
    ((!(al_is_null(xa_avl_get(al_cat("__typ_decl:", s), stbl)))) ||
      (!(al_is_null(xa_sb_get_val(al_cat(" ?typmeta:", s), stbl)))) ||
      (!(al_is_null(xa_sb_has_p(al_cat("data:", s), stbl)))) ||
      (!(al_is_null(xa_sb_has_p(al_cat("struct:", s), stbl))))));
}

/// True when `s` names a primitive *here*: as `xa-prim-type-name-p`, except that a `num` or `number` the
/// program declares a struct, ADT or alias for resolves to that declaration instead. Recognition sites ask
/// this one so a user `(struct Num (v i64))` shadows the primitive cleanly.
[[nodiscard]] AlVal xa_prim_type_name_in_p(auto s, auto stbl, auto isstypes) {
  return al_or(
    xa_builtin_type_name_p(s),
    [&]() -> AlVal {
      return al_and(
        xa_num_prim_name_p(s),
        [&]() -> AlVal {
          return (al_is_null(xa_lookup_tdecl_info(s, stbl, isstypes)) && al_is_null(xa_tdecl_any_p(s, stbl)));
        }
      );
    }
  );
}

/// Tail-recursive scan locating the final `/` in a qualified name to separate module prefix from local name.
[[nodiscard]] XaCompAnaStrPair xa_split_mod_prefix_loop(std::string s, int64_t i, int64_t last) {
  if (i >= al_len(s)) {
    if (last < int64_t{0}) {
      return XaCompAnaStrPair{"", s};
    } else {
      return XaCompAnaStrPair{al_sub(s, int64_t{0}, (last + int64_t{1})), al_sub(s, (last + int64_t{1}), al_len(s))};
    }
  } else {
    return xa_split_mod_prefix_loop(
      s,
      (i + int64_t{1}),
      (al_equal(al_at(s, i), int64_t{47}) ? i : last)
    );
  }
}

/// Splits a qualified name into `(mod-prefix-with-slash . base-name)` so generated helpers preserve module scope.
[[nodiscard]] XaCompAnaStrPair xa_split_mod_prefix(std::string s) {
  return xa_split_mod_prefix_loop(s, int64_t{0}, int64_t{-1});
}

/// Builds an AVL membership set from a list of strings for O(log n) type-parameter and name lookups.
[[nodiscard]] AlVal xa_str_list_to_avl(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_str_list_to_avl(al_tail(xs), xa_avl_put(al_head(xs), true, acc));
  }
}

/// Tail-recursively checks that a list is nil-terminated (rejecting improper dotted lists).
[[nodiscard]] AlVal xa_proper_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    return xa_proper_list_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Validates generic type parameters on `struct`/`data` headers, rejecting non-symbols, `!`, `/`, builtins, and dups.
[[nodiscard]] AlVal xa_parse_tparams_loop(auto ps, auto nstr, auto seen, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    if (al_is_null(al_is_sym(p))) {
      throw std::runtime_error(al_str(al_cat("Type error: invalid type parameter ", al_cat(al_str(p), al_cat(" in ", nstr)))));
    } else {
      const auto raw = al_str(p);
      const auto low = al_string_downcase(raw);
      if (al_equal(al_len(raw), int64_t{0}) ||
        al_equal(al_at_c<0>(raw), int64_t{33}) ||
        (al_string_find(raw, "/", int64_t{0}) >= int64_t{0}) ||
        al_truthy(xa_prim_type_name_p(low))) {
        throw std::runtime_error(al_str(al_cat("Type error: invalid type parameter ", al_cat(raw, al_cat(" in ", nstr)))));
      } else if (!(al_is_null(xa_sb_has_p(low, seen)))) {
        throw std::runtime_error(al_str(al_cat("Type error: duplicate type parameter ", al_cat(low, al_cat(" in ", nstr)))));
      } else {
        return xa_parse_tparams_loop(al_tail(ps), nstr, xa_avl_put(low, true, seen), al_cons(low, acc));
      }
    }
  }
}

/// Validates the parameters of a `struct`/`data`/`type` header in declaration order, accepting generic type
/// parameters and `!e` effect parameters (kept with their `!` prefix) while rejecting `/`-qualified names,
/// builtin type names, concrete capabilities such as `!io` as binders, and duplicates in either namespace.
[[nodiscard]] AlVal xa_parse_tparams_ord_loop(auto ps, auto nstr, auto seen_tp, auto seen_eff, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else {
    const auto p = al_head(ps);
    if (al_is_null(al_is_sym(p))) {
      throw std::runtime_error(al_str(al_cat("Type error: invalid type parameter ", al_cat(al_str(p), al_cat(" in ", nstr)))));
    } else {
      const auto raw = al_str(p);
      const auto low = al_string_downcase(raw);
      if (al_equal(al_len(raw), int64_t{0}) ||
        (al_string_find(raw, "/", int64_t{0}) >= int64_t{0}) ||
        al_equal(al_at_c<0>(raw), int64_t{32})) {
        throw std::runtime_error(al_str(al_cat("Type error: invalid type parameter ", al_cat(raw, al_cat(" in ", nstr)))));
      } else if (al_equal(al_at_c<0>(raw), int64_t{58})) {
        throw std::runtime_error(al_str(al_cat("Type error: keyword ", al_cat(raw, " is not a type parameter"))));
      } else if (al_equal(al_at_c<0>(raw), int64_t{33})) {
        const auto ename = al_if((al_len(low) > int64_t{1}), [&]() { return al_sub(low, int64_t{1}, al_len(low)); }, [&]() { return ""; });
        if (al_equal(al_len(ename), int64_t{0}) ||
          al_equal(ename, "pure") ||
          al_equal(ename, "unique") ||
          al_truthy(xa_cap_name_valid_p(ename)) ||
          al_truthy(xa_type_fbip_base_p(ename))) {
          throw std::runtime_error(al_str(al_cat("Type error: invalid effect parameter ", al_cat(raw, al_cat(" in ", nstr)))));
        } else if (!(al_is_null(xa_sb_has_p(ename, seen_eff)))) {
          throw std::runtime_error(al_str(al_cat("Type error: duplicate effect parameter ", al_cat(raw, al_cat(" in ", nstr)))));
        } else {
          return xa_parse_tparams_ord_loop(
            al_tail(ps),
            nstr,
            seen_tp,
            xa_avl_put(ename, true, seen_eff),
            al_cons(low, acc)
          );
        }
      } else if (al_truthy(xa_prim_type_name_p(low))) {
        throw std::runtime_error(al_str(al_cat("Type error: invalid type parameter ", al_cat(raw, al_cat(" in ", nstr)))));
      } else if (!(al_is_null(xa_sb_has_p(low, seen_tp)))) {
        throw std::runtime_error(al_str(al_cat("Type error: duplicate type parameter ", al_cat(low, al_cat(" in ", nstr)))));
      } else {
        return xa_parse_tparams_ord_loop(
          al_tail(ps),
          nstr,
          xa_avl_put(low, true, seen_tp),
          seen_eff,
          al_cons(low, acc)
        );
      }
    }
  }
}

/// Keeps only the generic type parameters of an ordered header parameter list.
[[nodiscard]] AlVal xa_hdr_tparams_only(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_equal(al_at_c<0>(al_head(ps)), int64_t{33})) {
    return xa_hdr_tparams_only(al_tail(ps), acc);
  } else {
    return xa_hdr_tparams_only(al_tail(ps), al_cons(al_head(ps), acc));
  }
}

/// Keeps only the effect parameters of an ordered header parameter list, without their `!` prefix.
[[nodiscard]] AlVal xa_hdr_effparams_only(auto ps, auto acc) {
  if (al_is_null(ps)) {
    return al_reverse(acc);
  } else if (al_equal(al_at_c<0>(al_head(ps)), int64_t{33})) {
    return xa_hdr_effparams_only(
      al_tail(ps),
      al_cons(al_sub(al_head(ps), int64_t{1}, al_len(al_head(ps))), acc)
    );
  } else {
    return xa_hdr_effparams_only(al_tail(ps), acc);
  }
}

/// Wave-T15 hardening of a declared type, trait or associated type name: a keyword (`:foo`) or a name starting
/// with a space (spellable only as `| x|`) is rejected, so no declaration can collide with a keyword marker or with
/// the reserved space-led encodings of the checker.
[[nodiscard]] AlVal xa_decl_name_bad_p(auto x) {
  return (al_is_sym(x) &&
    (!al_is_null(x)) &&
    (al_len(al_str(x)) > int64_t{0}) &&
    (al_equal(al_at_c<0>(al_str(x)), int64_t{58}) ||
      al_equal(al_at_c<0>(al_str(x)), int64_t{32})));
}

/// Parses a plain or generic `(Name T1 ... !e ...)` type header (a space-led name fails with the reserved-name
/// diagnostic of `xa-rec-chk-decl-name`, a keyword name as an invalid type name) into
/// `(name arity ordered-params effparams)`; `ordered-params` keeps declaration order with effect parameters
/// marked by their `!` prefix, so arity checks and positional type-argument binding stay uniform.
[[nodiscard]] AlVal xa_parse_type_hdr(auto hdr, auto errpfx) {
  if (al_truthy(xa_decl_name_bad_p(al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; })))) {
    [[maybe_unused]] const auto _sp = xa_rec_chk_decl_name(al_str(al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; })));
    throw std::runtime_error(al_str(al_cat("Type error: invalid type name ", al_str(al_if(al_is_pair(hdr), [&]() { return al_head(hdr); }, [&]() { return hdr; })))));
  } else if (al_is_sym(hdr)) {
    return al_list(al_string_downcase(al_str(hdr)), int64_t{0}, nullptr, nullptr);
  } else if (al_is_pair(hdr) && al_truthy(xa_proper_list_p(hdr)) && al_is_sym(al_head(hdr))) {
    const auto nstr = al_string_downcase(al_str(al_head(hdr)));
    if (al_is_null(al_is_pair(al_tail(hdr)))) {
      throw std::runtime_error(al_str(al_cat("Type error: generic ", al_cat(nstr, " expects at least 1 type parameter"))));
    } else {
      const auto tps = xa_parse_tparams_ord_loop(al_tail(hdr), nstr, nullptr, nullptr, nullptr);
      return al_list(nstr, xa_list_len(tps), tps, xa_hdr_effparams_only(tps, nullptr));
    }
  } else {
    throw std::runtime_error(al_str(al_cat(errpfx, ": expected type name")));
  }
}

/// Tests whether a `(a Trait1 Trait2)` constraint list names only plain trait symbols.
[[nodiscard]] AlVal xa_tr_cnames_ok_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_is_sym(al_head(xs)) &&
    al_is_null(al_is_null(al_head(xs))) &&
    al_is_null(xa_sym_bang_p(al_head(xs)))) {
    return xa_tr_cnames_ok_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Unwraps a trait-constrained header parameter `(a Ord)` to its bare type-parameter symbol so every
/// existing header consumer keeps seeing a plain parameter list; plain parameters pass through.
[[nodiscard]] AlVal xa_tr_hdr_param_sym(auto p, auto nstr) {
  if (al_is_null(al_is_pair(p))) {
    return p;
  } else if (al_truthy(xa_proper_list_p(p)) &&
    al_is_sym(al_head(p)) &&
    al_is_null(al_is_null(al_head(p))) &&
    al_is_null(xa_sym_bang_p(al_head(p))) &&
    al_is_pair(al_tail(p)) &&
    al_truthy(xa_tr_cnames_ok_p(al_tail(p)))) {
    return al_head(p);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: invalid type parameter ", al_cat(al_format_sexp(p), al_cat(" in ", nstr)))));
  }
}

/// Wave-T15 keyword hardening of one header element: nil for an ordinary element, `'where` for the `:where` marker
/// that starts a non-empty constraint tail, and an error for an empty `:where` or any other keyword, which is never a
/// type parameter (zero uses in the repository).
[[nodiscard]] AlVal xa_hdr_kw_class(auto ps) {
  const auto p = al_head(ps);
  if (al_is_null((al_is_sym(p) &&
    (!al_is_null(p)) &&
    (al_len(al_str(p)) > int64_t{0}) &&
    al_equal(al_at_c<0>(al_str(p)), int64_t{58})))) {
    return nullptr;
  } else if (al_is_null(al_equal(al_string_downcase(al_str(p)), ":where"))) {
    throw std::runtime_error(al_str(al_cat("Type error: keyword ", al_cat(al_str(p), " is not a type parameter"))));
  } else if (al_is_null(al_is_pair(al_tail(ps)))) {
    throw std::runtime_error(al_str("Type error: :where needs at least one constraint"));
  } else {
    return al_sym("where");
  }
}

/// Validates generic type parameters and `!e` effect parameters on a `def`/`defun` header, separating them into `(tparams effparams)`.
/// A Wave-T15 `:where` tail ends the parameter list; its constraints are read by the trait passes.
[[nodiscard]] AlVal xa_parse_fn_tparams_loop(auto ps, auto nstr, auto seen_tp, auto seen_eff, auto tp_acc, auto eff_acc) {
  if (al_is_null(ps) || (al_is_pair(ps) && al_truthy(xa_hdr_kw_class(ps)))) {
    return al_list(al_reverse(tp_acc), al_reverse(eff_acc));
  } else {
    const auto p = xa_tr_hdr_param_sym(al_head(ps), nstr);
    if (al_is_null(al_is_sym(p))) {
      throw std::runtime_error(al_str(al_cat("Type error: invalid type parameter ", al_cat(al_str(p), al_cat(" in ", nstr)))));
    } else {
      const auto raw = al_str(p);
      const auto low = al_string_downcase(raw);
      if (al_equal(al_len(raw), int64_t{0}) ||
        (al_string_find(raw, "/", int64_t{0}) >= int64_t{0}) ||
        al_equal(al_at_c<0>(raw), int64_t{32})) {
        throw std::runtime_error(al_str(al_cat("Type error: invalid type parameter ", al_cat(raw, al_cat(" in ", nstr)))));
      } else if (al_equal(al_at_c<0>(raw), int64_t{33})) {
        const auto ename = al_if((al_len(low) > int64_t{1}), [&]() { return al_sub(low, int64_t{1}, al_len(low)); }, [&]() { return ""; });
        if (al_equal(al_len(ename), int64_t{0}) ||
          al_equal(ename, "pure") ||
          al_equal(ename, "unique") ||
          al_truthy(xa_cap_name_valid_p(ename)) ||
          al_truthy(xa_type_fbip_base_p(ename))) {
          throw std::runtime_error(al_str(al_cat("Type error: invalid effect parameter ", al_cat(raw, al_cat(" in ", nstr)))));
        } else if (!(al_is_null(xa_sb_has_p(ename, seen_eff)))) {
          throw std::runtime_error(al_str(al_cat("Type error: duplicate effect parameter ", al_cat(raw, al_cat(" in ", nstr)))));
        } else {
          return xa_parse_fn_tparams_loop(
            al_tail(ps),
            nstr,
            seen_tp,
            xa_avl_put(ename, true, seen_eff),
            tp_acc,
            al_cons(ename, eff_acc)
          );
        }
      } else if (al_truthy(xa_prim_type_name_p(low))) {
        throw std::runtime_error(al_str(al_cat("Type error: invalid type parameter ", al_cat(raw, al_cat(" in ", nstr)))));
      } else if (!(al_is_null(xa_sb_has_p(low, seen_tp)))) {
        throw std::runtime_error(al_str(al_cat("Type error: duplicate type parameter ", al_cat(low, al_cat(" in ", nstr)))));
      } else {
        return xa_parse_fn_tparams_loop(
          al_tail(ps),
          nstr,
          xa_avl_put(low, true, seen_tp),
          seen_eff,
          al_cons(low, tp_acc),
          eff_acc
        );
      }
    }
  }
}

/// Parses a plain or generic `(Name T1 ... !e ...)` function header into `(name ntparams tparams effparams)`.
[[nodiscard]] AlVal xa_parse_fn_hdr(auto hdr, auto errpfx) {
  if (al_is_sym(hdr)) {
    return al_list(al_string_downcase(al_str(hdr)), int64_t{0}, nullptr, nullptr);
  } else if (al_is_pair(hdr) && al_truthy(xa_proper_list_p(hdr)) && al_is_sym(al_head(hdr))) {
    const auto nstr = al_string_downcase(al_str(al_head(hdr)));
    if (al_is_null(al_is_pair(al_tail(hdr)))) {
      throw std::runtime_error(al_str(al_cat("Type error: generic ", al_cat(nstr, " expects at least 1 type parameter"))));
    } else {
      const auto res = xa_parse_fn_tparams_loop(al_tail(hdr), nstr, nullptr, nullptr, nullptr, nullptr);
      const auto tps = al_nth(int64_t{0}, res);
      const auto eps = al_nth(int64_t{1}, res);
      return al_list(nstr, xa_list_len(tps), tps, eps);
    }
  } else {
    throw std::runtime_error(al_str(al_cat(errpfx, ": expected function name")));
  }
}

/// Checks whether every element of an effect-spec list `(!c1 !e1 ...)` is a syntactically valid capability or effect var.
[[nodiscard]] AlVal xa_fn_eff_list_syntax_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_null(al_is_pair(xs))) {
    return nullptr;
  } else if (al_is_sym(al_head(xs))) {
    const auto raw = al_str(al_head(xs));
    const auto low = al_if((al_len(raw) > int64_t{1}), [&]() { return al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw))); }, [&]() { return ""; });
    if ((al_len(raw) > int64_t{1}) &&
      al_equal(al_at_c<0>(raw), int64_t{33}) &&
      (al_string_find(raw, "/", int64_t{0}) < int64_t{0}) &&
      (!(al_equal(low, "pure"))) &&
      (al_truthy(xa_cap_name_valid_p(low)) || al_is_null(xa_type_fbip_base_p(low)))) {
      return xa_fn_eff_list_syntax_p(al_tail(xs));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Classifies a bare `!x` symbol appearing in type position: `'cap` for a concrete capability or `!pure`,
/// the lowercase variable name for an effect variable, and `nil` for a uniqueness annotation (`!vec`,
/// `!map`, `!f64-vec`, ...) or anything that is not an effect token at all.
[[nodiscard]] AlVal xa_eff_token_name(auto x) {
  if (al_is_null(al_is_sym(x))) {
    return nullptr;
  } else {
    const auto raw = al_str(x);
    if ((al_len(raw) < int64_t{2}) ||
      al_is_null(al_equal(al_at_c<0>(raw), int64_t{33})) ||
      (al_string_find(raw, "/", int64_t{0}) >= int64_t{0})) {
      return nullptr;
    } else {
      const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
      if (al_equal(low, "pure")) {
        return al_sym("cap");
      } else if (al_truthy(xa_cap_name_valid_p(low))) {
        return al_sym("cap");
      } else if (al_truthy(xa_type_fbip_base_p(low))) {
        return nullptr;
      } else {
        return low;
      }
    }
  }
}

/// Predicate testing syntactic validity of a `(fn (A ...) R eff)` effect argument (`()`, `!pure`, `!cap`, `!e`, or `(!c ...)`).
[[nodiscard]] AlVal xa_fn_eff_syntax_p(auto eff) {
  if (al_is_null(eff)) {
    return true;
  } else if (al_is_sym(eff)) {
    const auto raw = al_str(eff);
    const auto low = al_if((al_len(raw) > int64_t{1}), [&]() { return al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw))); }, [&]() { return ""; });
    return al_and(
      (al_len(raw) > int64_t{1}),
      [&]() -> AlVal {
        return al_and(
          al_equal(al_at_c<0>(raw), int64_t{33}),
          [&]() -> AlVal {
            return al_and(
              (al_string_find(raw, "/", int64_t{0}) < int64_t{0}),
              [&]() -> AlVal {
                return al_or(
                  al_equal(low, "pure"),
                  [&]() -> AlVal {
                    return al_or(
                      xa_cap_name_valid_p(low),
                      [&]() -> AlVal {
                        return al_is_null(xa_type_fbip_base_p(low));
                      }
                    );
                  }
                );
              }
            );
          }
        );
      }
    );
  } else if (al_is_pair(eff) && al_truthy(xa_proper_list_p(eff))) {
    return xa_fn_eff_list_syntax_p(eff);
  } else {
    return nullptr;
  }
}

/// Parses a non-empty list of `!cap`/`!e` items inside `(fn (A ...) R (!c ...))` into `("eff" mask evars)`.
[[nodiscard]] AlVal xa_parse_fn_type_eff_list(auto xs, auto effset, auto check_scope, auto mask, auto seen, auto evs) {
  if (al_is_null(xs)) {
    return al_list("eff", mask, al_reverse(evs));
  } else {
    const auto it = al_head(xs);
    if (al_is_null(al_is_sym(it))) {
      throw std::runtime_error(al_str(al_cat("Type error: invalid fn effect specifier ", al_str(it))));
    } else {
      const auto raw = al_str(it);
      if ((al_len(raw) < int64_t{2}) ||
        (!(al_equal(al_at_c<0>(raw), int64_t{33}))) ||
        (al_string_find(raw, "/", int64_t{0}) >= int64_t{0})) {
        throw std::runtime_error(al_str(al_cat("Type error: invalid fn effect specifier ", raw)));
      } else {
        const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
        if (al_equal(low, "pure")) {
          throw std::runtime_error(al_str("Type error: !pure cannot be combined inside an effect list"));
        } else if (al_truthy(xa_cap_name_valid_p(low))) {
          return xa_parse_fn_type_eff_list(
            al_tail(xs),
            effset,
            check_scope,
            (mask | xa_cap_one_mask(low)),
            seen,
            evs
          );
        } else if (al_truthy(xa_type_fbip_base_p(low))) {
          throw std::runtime_error(al_str(al_cat("Type error: invalid fn effect specifier ", raw)));
        } else if (al_truthy(check_scope) && (al_is_null(effset) || al_is_null(xa_sb_has_p(low, effset)))) {
          throw std::runtime_error(al_str(al_cat("Capability error: undeclared effect variable ", raw)));
        } else if (al_truthy(xa_sb_has_p(low, seen))) {
          return xa_parse_fn_type_eff_list(al_tail(xs), effset, check_scope, mask, seen, evs);
        } else {
          return xa_parse_fn_type_eff_list(
            al_tail(xs),
            effset,
            check_scope,
            mask,
            xa_avl_put(low, true, seen),
            al_cons(low, evs)
          );
        }
      }
    }
  }
}

/// Parses and validates the optional 3rd effect argument of `(fn (A ...) R eff)` into `("eff" mask evars)`.
[[nodiscard]] AlVal xa_parse_fn_type_eff(auto eff, auto effset, auto check_scope) {
  if (al_is_null(eff)) {
    return al_list("eff", int64_t{0}, nullptr);
  } else if (al_is_sym(eff)) {
    const auto raw = al_str(eff);
    if ((al_len(raw) < int64_t{2}) ||
      (!(al_equal(al_at_c<0>(raw), int64_t{33}))) ||
      (al_string_find(raw, "/", int64_t{0}) >= int64_t{0})) {
      throw std::runtime_error(al_str(al_cat("Type error: invalid fn effect specifier ", raw)));
    } else {
      const auto low = al_string_downcase(al_sub(raw, int64_t{1}, al_len(raw)));
      if (al_equal(low, "pure")) {
        return al_list("eff", int64_t{0}, nullptr);
      } else if (al_truthy(xa_cap_name_valid_p(low))) {
        return al_list("eff", xa_cap_one_mask(low), nullptr);
      } else if (al_truthy(xa_type_fbip_base_p(low))) {
        throw std::runtime_error(al_str(al_cat("Type error: invalid fn effect specifier ", raw)));
      } else if (al_truthy(check_scope) && (al_is_null(effset) || al_is_null(xa_sb_has_p(low, effset)))) {
        throw std::runtime_error(al_str(al_cat("Capability error: undeclared effect variable ", raw)));
      } else {
        return al_list("eff", int64_t{0}, al_list(low));
      }
    }
  } else if (al_is_pair(eff) && al_truthy(xa_proper_list_p(eff))) {
    return xa_parse_fn_type_eff_list(eff, effset, check_scope, int64_t{0}, nullptr, nullptr);
  } else {
    throw std::runtime_error(al_str(al_cat("Type error: invalid fn effect specifier ", al_str(eff))));
  }
}

/// Trait arity of an associated type name `hs` in macro-expansion `stbl` (before Pass B), or nil.
/// Always nil when `isstypes` is true so post-Pass-B typechecking never defers unnormalized projections.
[[nodiscard]] AlVal xa_mac_assoc_arity(auto hs, auto stbl, auto isstypes) {
  if (al_truthy(isstypes) || al_is_null(stbl)) {
    return nullptr;
  } else {
    const auto at = xa_avl_get("__assoc_types", stbl);
    if (al_is_null(at)) {
      return nullptr;
    } else {
      const auto h = xa_avl_get(hs, al_tail(at));
      if (al_is_null(h)) {
        return nullptr;
      } else {
        return al_tail(h);
      }
    }
  }
}

/// Queries declared type existence and generic arity from either the typechecker's `stypes` or macro AVL table.
[[nodiscard]] AlVal xa_lookup_tdecl_info(auto nm, auto stbl, auto isstypes) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else if (al_truthy(isstypes)) {
    const auto tm = xa_sb_get_val(al_cat(" ?typmeta:", nm), stbl);
    if (!al_is_null(tm)) {
      return al_list(true, al_head(tm));
    } else if (al_truthy(xa_sb_has_p(al_cat("data:", nm), stbl))) {
      return al_list(true, int64_t{0});
    } else if (al_truthy(xa_sb_has_p(al_cat("struct:", nm), stbl))) {
      return al_list(true, int64_t{0});
    } else {
      return nullptr;
    }
  } else {
    const auto th = xa_avl_get(al_cat("__typ_decl:", nm), stbl);
    if (al_is_null(al_is_null(th))) {
      return al_list(true, al_nth(int64_t{1}, al_tail(th)));
    } else {
      return nullptr;
    }
  }
}

/// Non-nil members of a closed union's member list, in order. A `nil` member spells nullability, so
/// `(or nil T ...)` is exactly `(? (or T ...))`; only the other members are type arguments.
[[nodiscard]] AlVal xa_or_nonnil_args(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else if (al_is_null(al_head(xs))) {
    return xa_or_nonnil_args(al_tail(xs), acc);
  } else {
    return xa_or_nonnil_args(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Maps every `nil` member of a closed union's member list to the `"nil"` type the canonicalizer hoists into
/// the surrounding `(? ...)`, so a raw `(or nil T)` infers as `(? T)` instead of being poisoned to `any`.
[[nodiscard]] AlVal xa_or_nil_members_as_type(auto xs, auto acc) {
  if (al_is_null(al_is_pair(xs))) {
    return al_reverse(acc);
  } else if (al_is_null(al_head(xs))) {
    return xa_or_nil_members_as_type(al_tail(xs), al_cons("nil", acc));
  } else {
    return xa_or_nil_members_as_type(al_tail(xs), al_cons(al_head(xs), acc));
  }
}

/// Checks whether a name appears in the module-wide set of declared generic type parameter names.
[[nodiscard]] AlVal xa_all_tparams_has_p(auto low, auto stbl, auto isstypes) {
  if (al_is_null(stbl)) {
    return nullptr;
  } else if (al_truthy(isstypes)) {
    const auto hit = xa_sb_get(" ?all_tparams", stbl);
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      return (!(al_is_null(xa_sb_has_p(low, al_tail(hit)))));
    }
  } else {
    const auto hit = xa_avl_get("__all_tparams", stbl);
    if (al_is_null(hit)) {
      return nullptr;
    } else {
      return (!(al_is_null(xa_sb_has_p(low, al_tail(hit)))));
    }
  }
}

/// Tests whether a lowercase name is a struct, ADT or newtype the unit declares with no type parameters, so a bare
/// mention of it in a type position is that declared type.
[[nodiscard]] AlVal xa_tparam_shadowed_p(auto low, auto stbl, auto isstypes) {
  const auto td = xa_lookup_tdecl_info(low, stbl, isstypes);
  return ((!al_is_null(td)) && al_equal(al_nth(int64_t{1}, td), int64_t{0}));
}

/// `xa-all-tparams-has-p` for a type-name position: a generic declaration's header parameter is implicitly in scope
/// outside its own header, but never over a declared nullary type of the same name (`(struct Foo ...)` next to
/// `(struct (Box foo) ...)` keeps `Foo` meaning the struct); callers consult the enclosing header's own scope first.
[[nodiscard]] AlVal xa_all_tparams_type_p(auto low, auto stbl, auto isstypes) {
  return al_and(
    xa_all_tparams_has_p(low, stbl, isstypes),
    [&]() -> AlVal {
      return al_is_null(xa_tparam_shadowed_p(low, stbl, isstypes));
    }
  );
}

/// Pushes type arguments onto an explicit validation worklist tagged with `intarg` context.
[[nodiscard]] AlVal xa_push_targs_tag(auto xs, auto tag, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else {
    return xa_push_targs_tag(al_tail(xs), tag, al_cons(al_cons(al_head(xs), tag), stk));
  }
}

/// Explicit-stack walk checking whether an expression contains an unquoted reference to `result`.
[[nodiscard]] AlVal xa_ret_mentions_result_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(expr)) {
      if (al_equal(al_string_downcase(al_str(expr)), "result")) {
        return true;
      } else {
        return xa_ret_mentions_result_loop(rem);
      }
    } else if (al_is_pair(expr)) {
      const auto hd = al_head(expr);
      if (al_is_sym(hd) &&
        (al_equal(al_string_downcase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit"))) {
        return xa_ret_mentions_result_loop(rem);
      } else {
        return xa_ret_mentions_result_loop(al_cons(al_head(expr), al_cons(al_tail(expr), rem)));
      }
    } else {
      return xa_ret_mentions_result_loop(rem);
    }
  }
}

/// Detects whether a return-annotation subform mentions `result`, distinguishing refinement predicates from type args.
[[nodiscard]] AlVal xa_ret_mentions_result_p(auto expr) {
  return xa_ret_mentions_result_loop(al_list(expr));
}

/// Recognizes the list spelling of an effect type argument, `(!io !actors)`, so an effect-parameterized struct,
/// ADT or alias takes several effects where a bare `!io` token supplies one; `(!vec i64)` stays a uniqueness
/// annotation because its head is an FBIP base, not a capability or effect variable.
[[nodiscard]] AlVal xa_eff_list_targ_p(auto expr) {
  return al_and(
    al_is_pair(expr),
    [&]() -> AlVal {
      return al_and(
        xa_proper_list_p(expr),
        [&]() -> AlVal {
          return al_and(al_is_sym(al_head(expr)), [&]() -> AlVal { return xa_fn_eff_list_syntax_p(expr); });
        }
      );
    }
  );
}

/// Explicit-stack predicate verifying syntactic well-formedness and arity of a gradual/generic type expression.
[[nodiscard]] AlVal xa_is_type_expr_loop(auto stk, auto stbl, auto isstypes, auto tpset, auto allow_alltp, auto strict) {
  if (al_is_null(stk)) {
    return true;
  } else {
    const auto expr = al_head(al_head(stk));
    const auto intarg = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    if (al_is_null(intarg) && (al_truthy(xa_nt_ntu_p(expr)) || al_truthy(xa_nt_marker_p(expr)))) {
      return xa_is_type_expr_loop(
        al_cons(al_cons(al_nth(int64_t{1}, expr), nullptr), rem),
        stbl,
        isstypes,
        tpset,
        allow_alltp,
        strict
      );
    } else if (al_is_null(intarg) && al_truthy(xa_bor_type_p(expr))) {
      return xa_is_type_expr_loop(
        al_cons(al_cons(xa_bor_erase(expr), nullptr), rem),
        stbl,
        isstypes,
        tpset,
        allow_alltp,
        strict
      );
    } else if (al_is_sym(expr)) {
      const auto s = al_string_downcase(al_str(expr));
      if ((al_len(s) > int64_t{1}) && al_equal(al_at_c<0>(s), int64_t{33})) {
        if (!al_is_null(xa_eff_token_name(expr))) {
          return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict);
        } else if (al_is_null(intarg) && al_truthy(xa_type_fbip_base_p(al_sub(s, int64_t{1}, al_len(s))))) {
          return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict);
        } else {
          return nullptr;
        }
      } else if (al_truthy(xa_prim_type_name_in_p(s, stbl, isstypes))) {
        if (al_equal(s, "values") ||
          al_equal(s, "struct") ||
          al_equal(s, "data") ||
          al_equal(s, "type") ||
          al_equal(s, "module") ||
          al_equal(s, "import") ||
          al_equal(s, "t") ||
          al_equal(s, "nil") ||
          al_equal(s, "_") ||
          al_equal(s, "?") ||
          al_equal(s, "or") ||
          al_equal(s, "tuple")) {
          return nullptr;
        } else {
          return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict);
        }
      } else if ((!al_is_null(tpset)) && (!(al_is_null(xa_sb_has_p(s, tpset))))) {
        return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict);
      } else if (al_truthy(allow_alltp) && al_truthy(xa_all_tparams_type_p(s, stbl, isstypes))) {
        return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict);
      } else {
        const auto td = xa_lookup_tdecl_info(s, stbl, isstypes);
        if (al_is_null(td)) {
          if (al_truthy(strict) || al_truthy(intarg)) {
            return nullptr;
          } else {
            return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict);
          }
        } else if (al_nth(int64_t{1}, td) > int64_t{0}) {
          return nullptr;
        } else {
          return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict);
        }
      }
    } else if (al_is_pair(expr) && al_truthy(xa_proper_list_p(expr)) && al_is_sym(al_head(expr))) {
      const auto s = al_string_downcase(al_str(al_head(expr)));
      const auto args = al_tail(expr);
      const auto argc = xa_list_len(args);
      const auto td = xa_lookup_tdecl_info(s, stbl, isstypes);
      if (al_truthy(xa_rec_type_p(expr))) {
        if ((!al_is_null(intarg)) && al_truthy(xa_rec_unique_p(expr))) {
          return nullptr;
        } else {
          return xa_is_type_expr_loop(
            xa_push_targs_tag(al_reverse(xa_rec_raw_field_types(expr)), true, rem),
            stbl,
            isstypes,
            tpset,
            allow_alltp,
            strict
          );
        }
      } else if (al_truthy(xa_sym_type_quote_p(expr))) {
        if (al_is_null(xa_sym_quote_expr_name(expr))) {
          return nullptr;
        } else {
          return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict);
        }
      } else if ((!al_is_null(intarg)) && al_truthy(xa_eff_list_targ_p(expr))) {
        return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict);
      } else if ((!al_is_null(td)) && (al_nth(int64_t{1}, td) > int64_t{0})) {
        if (al_equal(al_nth(int64_t{1}, td), argc)) {
          return xa_is_type_expr_loop(
            xa_push_targs_tag(al_reverse(args), true, rem),
            stbl,
            isstypes,
            tpset,
            allow_alltp,
            strict
          );
        } else {
          return nullptr;
        }
      } else if (!al_is_null(xa_vecn_parse(expr))) {
        const auto pr = xa_vecn_parse(expr);
        if (al_is_null(xa_vecn_len_arg_ok_p(al_nth(int64_t{2}, pr), stbl, isstypes, tpset, allow_alltp))) {
          return nullptr;
        } else if (al_equal(al_at_c<0>(s), int64_t{33}) && (!al_is_null(intarg))) {
          return nullptr;
        } else if (al_equal(al_nth(int64_t{0}, pr), "vec")) {
          return xa_is_type_expr_loop(
            al_cons(al_cons(al_nth(int64_t{1}, pr), true), rem),
            stbl,
            isstypes,
            tpset,
            allow_alltp,
            strict
          );
        } else {
          return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict);
        }
      } else if (al_equal(s, "!vec")) {
        if (al_is_null(intarg) && al_equal(argc, int64_t{1})) {
          return xa_is_type_expr_loop(
            xa_push_targs_tag(al_reverse(args), true, rem),
            stbl,
            isstypes,
            tpset,
            allow_alltp,
            strict
          );
        } else {
          return nullptr;
        }
      } else if (al_equal(s, "!map")) {
        if (al_is_null(intarg) && al_equal(argc, int64_t{2})) {
          return xa_is_type_expr_loop(
            xa_push_targs_tag(al_reverse(args), true, rem),
            stbl,
            isstypes,
            tpset,
            allow_alltp,
            strict
          );
        } else {
          return nullptr;
        }
      } else if (al_truthy(xa_builtin_type_ctor_p(s))) {
        if (al_equal(s, "struct")) {
          if (al_equal(argc, int64_t{1}) && al_is_sym(al_head(args))) {
            return xa_is_type_expr_loop(rem, stbl, isstypes, tpset, allow_alltp, strict);
          } else {
            return nullptr;
          }
        } else if (al_equal(s, "vec") ||
          al_equal(s, "list") ||
          al_equal(s, "pvec") ||
          al_equal(s, "?") ||
          al_equal(s, "future") ||
          al_equal(s, "pid")) {
          if (al_equal(argc, int64_t{1})) {
            return xa_is_type_expr_loop(
              xa_push_targs_tag(al_reverse(args), true, rem),
              stbl,
              isstypes,
              tpset,
              allow_alltp,
              strict
            );
          } else {
            return nullptr;
          }
        } else if (al_equal(s, "or")) {
          const auto nn = xa_or_nonnil_args(args, nullptr);
          if ((argc >= int64_t{2}) && al_is_pair(nn)) {
            return xa_is_type_expr_loop(
              xa_push_targs_tag(al_reverse(nn), true, rem),
              stbl,
              isstypes,
              tpset,
              allow_alltp,
              strict
            );
          } else {
            return nullptr;
          }
        } else if (al_equal(s, "map") || al_equal(s, "pair")) {
          if (al_equal(argc, int64_t{2})) {
            return xa_is_type_expr_loop(
              xa_push_targs_tag(al_reverse(args), true, rem),
              stbl,
              isstypes,
              tpset,
              allow_alltp,
              strict
            );
          } else {
            return nullptr;
          }
        } else if (al_equal(s, "values") || al_equal(s, "tuple")) {
          if (argc >= int64_t{1}) {
            return xa_is_type_expr_loop(
              xa_push_targs_tag(al_reverse(args), true, rem),
              stbl,
              isstypes,
              tpset,
              allow_alltp,
              strict
            );
          } else {
            return nullptr;
          }
        } else if ((al_equal(argc, int64_t{2}) ||
            (al_equal(argc, int64_t{3}) && al_truthy(xa_fn_eff_syntax_p(al_nth(int64_t{2}, args))))) &&
          al_truthy(xa_proper_list_p(al_head(args)))) {
          return xa_is_type_expr_loop(
            xa_push_targs_tag(
              al_reverse(al_head(args)),
              true,
              al_cons(al_cons(al_nth(int64_t{1}, args), true), rem)
            ),
            stbl,
            isstypes,
            tpset,
            allow_alltp,
            strict
          );
        } else {
          return nullptr;
        }
      } else if (al_truthy([&]() -> AlVal {
        const auto aar = xa_mac_assoc_arity(s, stbl, isstypes);
        return al_and(aar, [&]() -> AlVal { return al_equal(aar, argc); });
      }())) {
        return xa_is_type_expr_loop(
          xa_push_targs_tag(al_reverse(args), true, rem),
          stbl,
          isstypes,
          tpset,
          allow_alltp,
          strict
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Validates a type expression, leaving a field provisional only in isolated XIF discovery.
[[nodiscard]] AlVal xa_norm_type_validate_loop(auto stk, auto stbl, auto isstypes, auto tpset, auto allow_alltp) {
  return xa_norm_type_validate_core(
    stk,
    stbl,
    isstypes,
    tpset,
    allow_alltp,
    (al_is_null(isstypes) && (!(al_is_null(xa_avl_get("__xif_partial_fields", stbl))))),
    nullptr
  );
}

/// Explicit-stack validation; returns nil if a Phase-1 field refers to any unresolved external type argument. A nested
/// `(values ...)` is rejected except in a `(fn (A ...) R)` return slot (tagged `'fnret`); it is only a return type.
[[nodiscard]] AlVal xa_norm_type_validate_core(auto stk, auto stbl, auto isstypes, auto tpset, auto allow_alltp, auto partial, auto pending) {
  if (al_is_null(stk)) {
    return al_is_null(pending);
  } else {
    const auto expr = al_head(al_head(stk));
    const auto intarg = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    if (al_is_null(expr) || al_equal(expr, int64_t{0}) || al_equal(expr, int64_t{1})) {
      if (al_truthy(intarg)) {
        throw std::runtime_error(al_str(al_cat("Type error: invalid type argument ", al_str(expr))));
      } else {
        return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
      }
    } else if (al_is_str(expr)) {
      if (al_truthy(intarg)) {
        throw std::runtime_error(al_str(al_cat("Type error: invalid type argument ", expr)));
      } else {
        return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
      }
    } else if (al_is_sym(expr)) {
      const auto s = al_string_downcase(al_str(expr));
      if (al_truthy(xa_bor_head_p(s))) {
        [[maybe_unused]] const auto _bb = [&]() -> AlVal {
          if (al_truthy(intarg)) {
            throw std::runtime_error(al_str(xa_bor_pos_msg()));
          } else {
            return xa_bor_base(expr);
          }
        }();
        return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
      } else if ((al_len(s) > int64_t{0}) && al_equal(al_at_c<0>(s), int64_t{33})) {
        if (!al_is_null(xa_eff_token_name(expr))) {
          return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
        } else if (al_truthy(intarg)) {
          throw std::runtime_error(al_str("Type error: uniqueness annotation ! is only allowed at top level"));
        } else {
          [[maybe_unused]] const auto _ub = xa_type_unique_base(s);
          return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
        }
      } else if (al_truthy(xa_prim_type_name_in_p(s, stbl, isstypes))) {
        if (al_equal(s, "?")) {
          throw std::runtime_error(al_str("Type error: Type ? expects 1 type argument, got 0"));
        } else if (al_equal(s, "or")) {
          throw std::runtime_error(al_str("Type error: Type or expects at least 2 type arguments, got 0"));
        } else if (al_equal(s, "tuple")) {
          throw std::runtime_error(al_str("Type error: tuple expects at least 1 type argument"));
        } else if (al_is_null(intarg) && al_equal(s, "values")) {
          throw std::runtime_error(al_str("Type error: invalid type expression values"));
        } else if (al_equal(s, "values") ||
          al_equal(s, "struct") ||
          al_equal(s, "data") ||
          al_equal(s, "type") ||
          al_equal(s, "module") ||
          al_equal(s, "import") ||
          al_equal(s, "_")) {
          throw std::runtime_error(al_str(al_cat((al_truthy(intarg) ? "Type error: invalid type argument " : "Type error: invalid type "), s)));
        } else if (al_truthy(intarg) && (al_equal(s, "t") || al_equal(s, "nil"))) {
          throw std::runtime_error(al_str(al_cat("Type error: invalid type argument ", s)));
        } else {
          return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
        }
      } else if (((!al_is_null(tpset)) && (!(al_is_null(xa_sb_has_p(s, tpset))))) ||
        (al_truthy(allow_alltp) && al_truthy(xa_all_tparams_type_p(s, stbl, isstypes)))) {
        return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
      } else {
        const auto td = xa_lookup_tdecl_info(s, stbl, isstypes);
        if ((!al_is_null(td)) && (al_nth(int64_t{1}, td) > int64_t{0})) {
          throw std::runtime_error(al_str(al_cat("Type error: Type ", al_cat(s, al_cat(" expects ", al_cat(al_str(al_nth(int64_t{1}, td)), al_cat((al_equal(al_nth(int64_t{1}, td), int64_t{1}) ? " type argument" : " type arguments"), ", got 0")))))));
        } else if (al_is_null(td) && al_truthy(intarg) && al_truthy(xa_numeric_type_name_p(s))) {
          return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
        } else if (al_is_null(td) && al_truthy(intarg)) {
          if (al_truthy(partial)) {
            return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, true);
          } else {
            throw std::runtime_error(al_str(al_cat("Type error: unknown type argument ", s)));
          }
        } else {
          return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
        }
      }
    } else if (al_is_pair(expr) && al_truthy(xa_proper_list_p(expr)) && al_is_sym(al_head(expr))) {
      return xa_norm_type_validate_app(
        expr,
        intarg,
        rem,
        stbl,
        isstypes,
        tpset,
        allow_alltp,
        partial,
        pending
      );
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: invalid type expression ", al_str(expr))));
    }
  }
}

/// Pair arm of `xa-norm-type-validate-core`: validates one parameterized application `(head args ...)` (records,
/// singleton quotes, length-indexed vectors, unique containers, declared generics and builtin constructors) and
/// continues the worklist. Split out so the core walker stays under the function size cap.
[[nodiscard]] AlVal xa_norm_type_validate_app(auto expr, auto intarg, auto rem, auto stbl, auto isstypes, auto tpset, auto allow_alltp, auto partial, auto pending) {
  const auto hs = al_string_downcase(al_str(al_head(expr)));
  const auto args = al_tail(expr);
  const auto td = xa_lookup_tdecl_info(hs, stbl, isstypes);
  const auto got = xa_list_len(args);
  if (al_equal(hs, "__xa_ntbase")) {
    return xa_norm_type_validate_core(
      al_cons(al_cons(al_head(args), nullptr), rem),
      stbl,
      isstypes,
      tpset,
      allow_alltp,
      partial,
      pending
    );
  } else if (al_truthy(intarg) && al_truthy(xa_str_in(hs, "__xa_ntu", "__xa_ntb"))) {
    throw std::runtime_error(al_str(al_if(al_equal(hs, "__xa_ntb"), [&]() { return xa_bor_pos_msg(); }, [&]() { return "Type error: uniqueness annotation ! is only allowed at top level"; })));
  } else if (al_truthy(xa_str_in(hs, "__xa_ntu", "__xa_ntb"))) {
    return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
  } else if (al_truthy(xa_bor_type_p(expr))) {
    [[maybe_unused]] const auto _bb = [&]() -> AlVal {
      if (al_truthy(intarg)) {
        throw std::runtime_error(al_str(xa_bor_pos_msg()));
      } else {
        return xa_bor_base(expr);
      }
    }();
    return xa_norm_type_validate_core(
      al_cons(al_cons(xa_bor_erase(expr), nullptr), rem),
      stbl,
      isstypes,
      tpset,
      allow_alltp,
      partial,
      pending
    );
  } else if (al_truthy(xa_rec_type_p(expr))) {
    return xa_norm_type_validate_rec(
      expr,
      intarg,
      rem,
      stbl,
      isstypes,
      tpset,
      allow_alltp,
      partial,
      pending
    );
  } else if (al_truthy(xa_sym_type_quote_p(expr))) {
    [[maybe_unused]] const auto _qn = xa_sym_type_quote_name(expr);
    return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
  } else if (!al_is_null(xa_vecn_parse(expr))) {
    const auto pr = xa_vecn_parse(expr);
    [[maybe_unused]] const auto _n = xa_vecn_norm_len(pr, expr, stbl, isstypes, tpset, allow_alltp);
    if (al_equal(al_at_c<0>(hs), int64_t{33}) && (!al_is_null(intarg))) {
      throw std::runtime_error(al_str("Type error: uniqueness annotation ! is only allowed at top level"));
    } else if (al_equal(al_nth(int64_t{0}, pr), "vec")) {
      return xa_norm_type_validate_core(
        al_cons(al_cons(al_nth(int64_t{1}, pr), true), rem),
        stbl,
        isstypes,
        tpset,
        allow_alltp,
        partial,
        pending
      );
    } else {
      return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
    }
  } else if ((al_len(hs) > int64_t{0}) && al_equal(al_at_c<0>(hs), int64_t{33})) {
    if ((!al_is_null(intarg)) && al_truthy(xa_eff_list_targ_p(expr))) {
      return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
    } else if (al_truthy(intarg)) {
      throw std::runtime_error(al_str("Type error: uniqueness annotation ! is only allowed at top level"));
    } else {
      [[maybe_unused]] const auto _ub = xa_type_unique_base(expr);
      return xa_norm_type_validate_core(
        xa_push_targs_tag(al_reverse(args), true, rem),
        stbl,
        isstypes,
        tpset,
        allow_alltp,
        partial,
        pending
      );
    }
  } else if ((!al_is_null(td)) && (al_nth(int64_t{1}, td) > int64_t{0})) {
    const auto want = al_nth(int64_t{1}, td);
    if (!(al_equal(want, got))) {
      throw std::runtime_error(al_str(al_cat("Type error: Type ", al_cat(hs, al_cat(" expects ", al_cat(al_str(want), al_cat((al_equal(want, int64_t{1}) ? " type argument, got " : " type arguments, got "), al_str(got))))))));
    } else {
      return xa_norm_type_validate_core(
        xa_push_targs_tag(al_reverse(args), true, rem),
        stbl,
        isstypes,
        tpset,
        allow_alltp,
        partial,
        pending
      );
    }
  } else if (al_truthy(xa_builtin_type_ctor_p(hs))) {
    if (al_equal(hs, "struct")) {
      if ((!(al_equal(got, int64_t{1}))) || al_is_null(al_is_sym(al_head(args)))) {
        throw std::runtime_error(al_str("Type error: invalid struct type specifier"));
      } else {
        return xa_norm_type_validate_core(rem, stbl, isstypes, tpset, allow_alltp, partial, pending);
      }
    } else if (al_equal(hs, "vec") ||
      al_equal(hs, "list") ||
      al_equal(hs, "pvec") ||
      al_equal(hs, "?") ||
      al_equal(hs, "future") ||
      al_equal(hs, "pid")) {
      if (!(al_equal(got, int64_t{1}))) {
        throw std::runtime_error(al_str(al_cat("Type error: Type ", al_cat(hs, al_cat(" expects 1 type argument, got ", al_str(got))))));
      } else {
        return xa_norm_type_validate_core(
          xa_push_targs_tag(al_reverse(args), true, rem),
          stbl,
          isstypes,
          tpset,
          allow_alltp,
          partial,
          pending
        );
      }
    } else if (al_equal(hs, "or")) {
      const auto nn = xa_or_nonnil_args(args, nullptr);
      if (got < int64_t{2}) {
        throw std::runtime_error(al_str(al_cat("Type error: Type or expects at least 2 type arguments, got ", al_str(got))));
      } else if (al_is_null(nn)) {
        throw std::runtime_error(al_str("Type error: union type or cannot contain only nil"));
      } else {
        return xa_norm_type_validate_core(
          xa_push_targs_tag(al_reverse(nn), true, rem),
          stbl,
          isstypes,
          tpset,
          allow_alltp,
          partial,
          pending
        );
      }
    } else if (al_equal(hs, "map") || al_equal(hs, "pair")) {
      if (!(al_equal(got, int64_t{2}))) {
        throw std::runtime_error(al_str(al_cat("Type error: Type ", al_cat(hs, al_cat(" expects 2 type arguments, got ", al_str(got))))));
      } else {
        return xa_norm_type_validate_core(
          xa_push_targs_tag(al_reverse(args), true, rem),
          stbl,
          isstypes,
          tpset,
          allow_alltp,
          partial,
          pending
        );
      }
    } else if (al_equal(hs, "values")) {
      if (got < int64_t{1}) {
        throw std::runtime_error(al_str("Type error: Type values expects at least 1 type argument, got 0"));
      } else if (al_truthy(intarg) && (!(al_eq(intarg, al_sym("fnret"))))) {
        throw std::runtime_error(al_str(al_cat("Type error: (values ...) is only allowed as a return type, got ", al_format_sexp(expr))));
      } else {
        return xa_norm_type_validate_core(
          xa_push_targs_tag(al_reverse(args), true, rem),
          stbl,
          isstypes,
          tpset,
          allow_alltp,
          partial,
          pending
        );
      }
    } else if (al_equal(hs, "tuple")) {
      if (got < int64_t{1}) {
        throw std::runtime_error(al_str("Type error: tuple expects at least 1 type argument"));
      } else {
        return xa_norm_type_validate_core(
          xa_push_targs_tag(al_reverse(args), true, rem),
          stbl,
          isstypes,
          tpset,
          allow_alltp,
          partial,
          pending
        );
      }
    } else if (al_equal(hs, "fn")) {
      if (((!(al_equal(got, int64_t{2}))) && (!(al_equal(got, int64_t{3})))) ||
        al_is_null(xa_proper_list_p(al_head(args)))) {
        throw std::runtime_error(al_str("Type error: invalid fn type specifier"));
      } else {
        [[maybe_unused]] const auto _eff = al_if(al_equal(got, int64_t{3}), [&]() { return xa_parse_fn_type_eff(al_nth(int64_t{2}, args), nullptr, nullptr); }, [&]() { return nullptr; });
        return xa_norm_type_validate_core(
          xa_push_targs_tag(
            al_reverse(al_head(args)),
            true,
            al_cons(al_cons(al_nth(int64_t{1}, args), al_sym("fnret")), rem)
          ),
          stbl,
          isstypes,
          tpset,
          allow_alltp,
          partial,
          pending
        );
      }
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: invalid type expression ", al_str(expr))));
    }
  } else if (al_is_null(td)) {
    const auto aar = xa_mac_assoc_arity(hs, stbl, isstypes);
    if (!al_is_null(aar)) {
      if (!(al_equal(aar, got))) {
        throw std::runtime_error(al_str(al_cat("Type error: associated type ", al_cat(hs, al_cat(" expects ", al_cat(al_str(aar), al_cat((al_equal(aar, int64_t{1}) ? " type argument, got " : " type arguments, got "), al_str(got))))))));
      } else {
        return xa_norm_type_validate_core(
          xa_push_targs_tag(al_reverse(args), true, rem),
          stbl,
          isstypes,
          tpset,
          allow_alltp,
          partial,
          pending
        );
      }
    } else if (al_truthy(xa_prim_type_name_p(hs))) {
      throw std::runtime_error(al_str(al_cat("Type error: Type ", al_cat(hs, al_cat(" expects 0 type arguments, got ", al_str(got))))));
    } else if (al_truthy(partial)) {
      return xa_norm_type_validate_core(
        xa_push_targs_tag(al_reverse(args), true, rem),
        stbl,
        isstypes,
        tpset,
        allow_alltp,
        partial,
        true
      );
    } else {
      throw std::runtime_error(al_str(al_cat("Type error: unknown parameterized type ", hs)));
    }
  } else {
    const auto want = al_nth(int64_t{1}, td);
    if (!(al_equal(want, got))) {
      throw std::runtime_error(al_str(al_cat("Type error: Type ", al_cat(hs, al_cat(" expects ", al_cat(al_str(want), al_cat((al_equal(want, int64_t{1}) ? " type argument, got " : " type arguments, got "), al_str(got))))))));
    } else {
      return xa_norm_type_validate_core(
        xa_push_targs_tag(al_reverse(args), true, rem),
        stbl,
        isstypes,
        tpset,
        allow_alltp,
        partial,
        pending
      );
    }
  }
}

/// Record arm of `xa-norm-type-validate-app`: parses the field grammar (keys, duplicates, `&open` placement),
/// rejects `!record` below the top level and an undeclared row variable, and queues every field type as a type
/// argument.
[[nodiscard]] AlVal xa_norm_type_validate_rec(auto expr, auto intarg, auto rem, auto stbl, auto isstypes, auto tpset, auto allow_alltp, auto partial, auto pending) {
  const auto pr = xa_rec_parse(expr);
  const auto rv = xa_rec_p_row(pr);
  [[maybe_unused]] const auto _l = xa_vlin_check_record_fields(xa_rec_raw_field_types(expr));
  if ((!al_is_null(intarg)) && al_truthy(xa_rec_unique_p(expr))) {
    throw std::runtime_error(al_str("Type error: uniqueness annotation ! is only allowed at top level"));
  } else if ((!al_is_null(rv)) &&
    (!al_is_null(stbl)) &&
    al_is_null(al_and((!al_is_null(tpset)), [&]() -> AlVal { return xa_sb_has_p(rv, tpset); })) &&
    al_is_null(al_and(allow_alltp, [&]() -> AlVal { return xa_all_tparams_has_p(rv, stbl, isstypes); }))) {
    throw std::runtime_error(al_str(al_cat("Type error: row variable ", al_cat(rv, " is not declared in the header"))));
  } else {
    return xa_norm_type_validate_core(
      xa_push_targs_tag(al_reverse(xa_rec_raw_field_types(expr)), true, rem),
      stbl,
      isstypes,
      tpset,
      allow_alltp,
      partial,
      pending
    );
  }
}

/// Validates a surface type expression against declared types and normalizes it to internal gradual-type form.
[[nodiscard]] AlVal xa_norm_type_val_in(auto typ, auto stbl, auto isstypes, auto tpset, auto allow_alltp) {
  [[maybe_unused]] const auto _v = xa_norm_type_validate_loop(
    al_list(al_cons(typ, nullptr)),
    stbl,
    isstypes,
    tpset,
    allow_alltp
  );
  return xa_norm_type_in(typ, stbl, isstypes, tpset, allow_alltp);
}

/// Peels one or more `(? ...)` nullable wrappers and normalizes the inner type to its runtime guard code.
[[nodiscard]] AlVal xa_norm_opt_type_in(auto inner, auto stbl, auto isstypes, auto tpset, auto allow_alltp) {
  if (al_is_pair(inner) &&
    al_is_sym(al_head(inner)) &&
    al_equal(al_string_downcase(al_str(al_head(inner))), "?") &&
    al_is_pair(al_tail(inner))) {
    return xa_norm_opt_type_in(al_nth(int64_t{1}, inner), stbl, isstypes, tpset, allow_alltp);
  } else {
    const auto c = xa_norm_type_in(inner, stbl, isstypes, tpset, allow_alltp);
    if (al_equal(c, int64_t{0}) || al_equal(c, "bool") || al_equal(c, "list")) {
      return c;
    } else if (al_equal(c, int64_t{1})) {
      return "opt:i64";
    } else if (al_is_str(c) &&
      (al_len(c) >= int64_t{4}) &&
      al_equal(al_sub(c, int64_t{0}, int64_t{4}), "opt:")) {
      return c;
    } else if (al_is_str(c)) {
      return al_cat("opt:", c);
    } else if (al_is_pair(c) && al_eq(al_head(c), al_sym("opt"))) {
      return c;
    } else if (al_truthy(xa_norm_or_desc_p(c))) {
      return al_cons(al_sym("opt"), c);
    } else {
      return int64_t{0};
    }
  }
}

/// Tests whether a normalized runtime type descriptor is the closed-union form `(or m1 m2 ...)`
/// (or the flow-narrowed `(or-inf m1 m2 ...)` variant the mono pass builds on false branches).
[[nodiscard]] AlVal xa_norm_or_desc_p(auto c) {
  return (al_is_pair(c) && (al_eq(al_head(c), al_sym("or")) || al_eq(al_head(c), al_sym("or-inf"))));
}

/// Tests whether a normalized runtime type descriptor carries no runtime information (`any`-like), so a
/// union containing it degrades to the unguarded `0` descriptor.
[[nodiscard]] AlVal xa_norm_or_trivial_p(auto c) {
  return (al_equal(c, int64_t{0}) || al_equal(c, "any") || al_equal(c, "bool"));
}

/// Tail-recursive membership test deduplicating normalized union members by structural equality.
[[nodiscard]] AlVal xa_norm_desc_member_p(auto c, auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_equal(al_head(xs), c)) {
    return true;
  } else {
    return xa_norm_desc_member_p(c, al_tail(xs));
  }
}

/// Prepends one normalized member to a union accumulator `(reversed-members . nullable-flag)`, flattening
/// nested `(or ...)` / `(opt ...)` descriptors, hoisting `"opt:<inner>"` nullability, and skipping duplicates.
[[nodiscard]] AlVal xa_norm_or_add(auto c, auto acc) {
  if (al_truthy(xa_norm_or_desc_p(c))) {
    return xa_norm_or_add_list(al_tail(c), acc);
  } else if (al_is_pair(c) && al_eq(al_head(c), al_sym("opt"))) {
    return xa_norm_or_add(al_tail(c), al_cons(al_head(acc), true));
  } else if (al_is_str(c) && al_truthy(xa_typ_is_opt_p(c))) {
    return xa_norm_or_add(xa_typ_opt_inner(c), al_cons(al_head(acc), true));
  } else if (al_truthy(xa_norm_desc_member_p(c, al_head(acc)))) {
    return acc;
  } else {
    return al_cons(al_cons(c, al_head(acc)), al_tail(acc));
  }
}

/// Folds a member list into a deduplicated union accumulator.
[[nodiscard]] AlVal xa_norm_or_add_list(auto ms, auto acc) {
  if (al_is_null(ms)) {
    return acc;
  } else {
    return xa_norm_or_add_list(al_tail(ms), xa_norm_or_add(al_head(ms), acc));
  }
}

/// Finalizes normalized union members into a runtime descriptor, keeping the legacy `"opt:<inner>"` string
/// form for a single nullable member so existing guard emitters stay unchanged.
[[nodiscard]] AlVal xa_norm_or_fin(auto rs, auto optp) {
  if (al_is_null(rs)) {
    return int64_t{0};
  } else if (al_is_null(al_tail(rs)) && al_is_null(optp)) {
    return al_head(rs);
  } else if (al_is_null(al_tail(rs))) {
    const auto m = al_head(rs);
    if (al_equal(m, int64_t{1})) {
      return "opt:i64";
    } else if (al_is_str(m)) {
      return al_cat("opt:", m);
    } else {
      return al_cons(al_sym("opt"), m);
    }
  } else if (al_truthy(optp)) {
    return al_cons(al_sym("opt"), al_cons(al_sym("or"), rs));
  } else {
    return al_cons(al_sym("or"), rs);
  }
}

/// Normalizes `(or T1 T2 ...)` to its runtime descriptor: `0` when any member is trivial (`any`/`bool`),
/// otherwise the deduplicated, nullability-hoisted `(or ...)` / `(opt or ...)` descriptor (a `nil` member
/// only marks the union nullable).
[[nodiscard]] AlVal xa_norm_or_members(auto ms, auto stbl, auto isstypes, auto tpset, auto allow_alltp, auto acc) {
  if (al_is_null(ms)) {
    return xa_norm_or_fin(al_reverse(al_head(acc)), al_tail(acc));
  } else if (al_is_null(al_head(ms))) {
    return xa_norm_or_members(
      al_tail(ms),
      stbl,
      isstypes,
      tpset,
      allow_alltp,
      al_cons(al_head(acc), true)
    );
  } else {
    const auto c = xa_norm_type_in(al_head(ms), stbl, isstypes, tpset, allow_alltp);
    if (al_truthy(xa_norm_or_trivial_p(c))) {
      return int64_t{0};
    } else {
      return xa_norm_or_members(
        al_tail(ms),
        stbl,
        isstypes,
        tpset,
        allow_alltp,
        xa_norm_or_add(c, acc)
      );
    }
  }
}

/// Normalizes a closed union type expression's member list to one runtime descriptor, rejecting a repeated
/// singleton symbol member first so an unreachable arm never reaches `case` exhaustiveness.
[[nodiscard]] AlVal xa_norm_or_type_in(auto ms, auto stbl, auto isstypes, auto tpset, auto allow_alltp) {
  [[maybe_unused]] const auto _d = xa_sym_chk_union_dups(ms);
  return xa_norm_or_members(ms, stbl, isstypes, tpset, allow_alltp, al_cons(nullptr, nullptr));
}

/// Tests whether a raw type is a bare symbol naming one of the enclosing header's own type parameters, which a
/// same-named newtype must not capture inside that header's scope.
[[nodiscard]] AlVal xa_norm_own_tparam_p(auto typ, auto tpset) {
  return (al_is_sym(typ) &&
    (!al_is_null(typ)) &&
    (!al_is_null(tpset)) &&
    (!(al_is_null(xa_sb_has_p(al_string_downcase(al_str(typ)), tpset)))));
}

/// Normalizes a type annotation to internal representation (`0`=any, `1`=i64, or canonical string), erasing type vars.
[[nodiscard]] AlVal xa_norm_type_in(auto typ, auto stbl, auto isstypes, auto tpset, auto allow_alltp) {
  const auto resolved = al_or(
    al_is_null(stbl),
    [&]() -> AlVal {
      return xa_norm_type_validate_loop(
        al_list(al_cons(typ, nullptr)),
        stbl,
        isstypes,
        tpset,
        allow_alltp
      );
    }
  );
  if (al_is_null(resolved) || al_is_null(typ)) {
    return int64_t{0};
  } else if (al_equal(typ, int64_t{0}) || al_equal(typ, int64_t{1})) {
    return typ;
  } else if (al_truthy(xa_nt_marker_p(typ))) {
    return xa_norm_type_in(al_nth(int64_t{1}, typ), stbl, isstypes, tpset, allow_alltp);
  } else if (al_truthy(xa_nt_ntu_p(typ)) || al_truthy(xa_nt_ntb_p(typ))) {
    return xa_norm_type_in(al_nth(int64_t{1}, typ), stbl, isstypes, tpset, allow_alltp);
  } else if ((!(al_is_null(xa_nt_code_of_raw(typ, stbl)))) &&
    al_is_null(xa_norm_own_tparam_p(typ, tpset))) {
    return xa_nt_norm_code(typ, stbl);
  } else if (al_truthy(xa_bor_type_p(typ))) {
    return xa_norm_type_in(xa_bor_erase(typ), stbl, isstypes, tpset, allow_alltp);
  } else if (!al_is_null(xa_vecn_parse(typ))) {
    const auto pr = xa_vecn_parse(typ);
    return xa_vecn_desc(
      al_nth(int64_t{0}, pr),
      xa_vecn_norm_len(pr, typ, stbl, isstypes, tpset, allow_alltp)
    );
  } else if (al_truthy(xa_rec_type_p(typ))) {
    [[maybe_unused]] const auto _l = xa_vlin_check_record_fields(xa_rec_raw_field_types(typ));
    return xa_rec_code(typ, al_list(stbl, isstypes, tpset, allow_alltp));
  } else if (al_truthy(xa_type_is_unique_p(typ))) {
    return xa_type_unique_base(typ);
  } else if (al_is_str(typ)) {
    if (al_equal(typ, "any")) {
      return int64_t{0};
    } else if (al_equal(typ, "i64") || al_equal(typ, "fixnum")) {
      return int64_t{1};
    } else if (al_equal(typ, "int")) {
      return "int";
    } else if (al_equal(typ, "num") || al_equal(typ, "number")) {
      return "num";
    } else {
      return typ;
    }
  } else if (al_is_sym(typ)) {
    const auto s = al_string_downcase(al_str(typ));
    if (((!al_is_null(tpset)) && (!(al_is_null(xa_sb_has_p(s, tpset))))) ||
      (al_truthy(allow_alltp) && al_truthy(xa_all_tparams_type_p(s, stbl, isstypes)))) {
      return int64_t{0};
    } else if (al_truthy(xa_num_prim_name_p(s)) &&
      ((!(al_is_null(xa_lookup_tdecl_info(s, stbl, isstypes)))) ||
        al_truthy(xa_tdecl_any_p(s, stbl)))) {
      return al_cat("struct:", s);
    } else {
      return xa_norm_sym_type(s);
    }
  } else if (al_is_pair(typ) && al_is_sym(al_head(typ))) {
    const auto hs = al_string_downcase(al_str(al_head(typ)));
    const auto td = xa_lookup_tdecl_info(hs, stbl, isstypes);
    if (al_truthy(xa_sym_type_quote_p(typ))) {
      return xa_sym_type_quote_norm(typ);
    } else if ((!al_is_null(td)) && (al_nth(int64_t{1}, td) > int64_t{0})) {
      return al_cat("struct:", hs);
    } else if (al_equal(hs, "vec")) {
      return "vec";
    } else if (al_equal(hs, "list")) {
      return "list";
    } else if (al_equal(hs, "pvec")) {
      return "pvec";
    } else if (al_equal(hs, "map")) {
      return "map";
    } else if (al_equal(hs, "pair")) {
      return "pair";
    } else if (al_equal(hs, "values")) {
      return int64_t{0};
    } else if (al_equal(hs, "fn")) {
      return "fn";
    } else if (al_equal(hs, "future")) {
      return "future";
    } else if (al_equal(hs, "pid")) {
      return "pid";
    } else if (al_equal(hs, "or")) {
      return xa_norm_or_type_in(al_tail(typ), stbl, isstypes, tpset, allow_alltp);
    } else if (al_equal(hs, "tuple")) {
      return al_cat("tup:", al_str(xa_list_len(al_tail(typ))));
    } else if (al_equal(hs, "?")) {
      return xa_norm_opt_type_in(al_nth(int64_t{1}, typ), stbl, isstypes, tpset, allow_alltp);
    } else if (al_equal(hs, "struct") && al_is_pair(al_tail(typ)) && al_is_sym(al_nth(int64_t{1}, typ))) {
      return al_cat("struct:", al_string_downcase(al_str(al_nth(int64_t{1}, typ))));
    } else {
      return al_cat("struct:", hs);
    }
  } else {
    return int64_t{0};
  }
}

/// Maps a lowercased atomic type symbol to `0` (`any`), `1` (`i64`), a primitive tag, or `"struct:<name>"`.
[[nodiscard]] AlVal xa_norm_sym_type(auto s) {
  if (al_equal(s, "any") || al_equal(s, "t") || al_equal(s, "nil")) {
    return int64_t{0};
  } else if (al_equal(s, "i64") || al_equal(s, "fixnum")) {
    return int64_t{1};
  } else if (al_equal(s, "int")) {
    return "int";
  } else if (al_equal(s, "num") || al_equal(s, "number")) {
    return "num";
  } else if (al_equal(s, "f64") || al_equal(s, "float")) {
    return "f64";
  } else if (al_equal(s, "bool") || al_equal(s, "boolean")) {
    return "bool";
  } else if (al_equal(s, "str") || al_equal(s, "string")) {
    return "str";
  } else if (al_equal(s, "sym") || al_equal(s, "symbol")) {
    return "sym";
  } else if (al_equal(s, "slice")) {
    return "slice";
  } else if (al_equal(s, "strbuf")) {
    return "strbuf";
  } else if (al_equal(s, "ext-bytes")) {
    return "ext-bytes";
  } else if (al_equal(s, "mut-bytes")) {
    return "mut-bytes";
  } else if (al_equal(s, "f64-vec") ||
    al_equal(s, "i64-vec") ||
    al_equal(s, "f32-vec") ||
    al_equal(s, "i32-vec") ||
    al_equal(s, "u8-vec")) {
    return s;
  } else if (al_equal(s, "vec") || al_equal(s, "vector")) {
    return "vec";
  } else if (al_equal(s, "pvec")) {
    return "pvec";
  } else if (al_equal(s, "map")) {
    return "map";
  } else if (al_equal(s, "pid")) {
    return "pid";
  } else if (al_equal(s, "pair")) {
    return "pair";
  } else if (al_equal(s, "list")) {
    return "list";
  } else if (al_equal(s, "fn") || al_equal(s, "function")) {
    return "fn";
  } else if (al_equal(s, "future")) {
    return "future";
  } else {
    return al_cat("struct:", s);
  }
}

/// Formats an internal gradual-type tag (`0`, `1`, string, or `(or ...)` / `(opt ...)` descriptor) back into a displayable name for error messages.
[[nodiscard]] AlVal xa_typ_name(auto typ) {
  if (al_equal(typ, int64_t{0})) {
    return "any";
  } else if (al_equal(typ, int64_t{1})) {
    return "i64";
  } else if (al_equal(typ, "i64b")) {
    return "int";
  } else if (al_truthy(xa_nt_code_p(typ))) {
    return xa_nt_code_name(typ);
  } else if (al_is_str(typ)) {
    if (al_truthy(xa_sym_lit_p(typ))) {
      return xa_sym_disp(typ);
    } else {
      return typ;
    }
  } else if (al_is_pair(typ)) {
    return xa_typ_desc_name(typ);
  } else {
    return "any";
  }
}

/// Formats a compound runtime type descriptor (`(or m ...)`, `(or-inf m ...)`, `(opt . inner)`) for diagnostics.
[[nodiscard]] AlVal xa_typ_desc_name(auto typ) {
  if (al_eq(al_head(typ), al_sym("or")) || al_eq(al_head(typ), al_sym("or-inf"))) {
    return al_cat("(or", al_cat(xa_typ_name_join(al_tail(typ), ""), ")"));
  } else if (al_eq(al_head(typ), al_sym("opt"))) {
    return al_cat("(? ", al_cat(xa_typ_name(al_tail(typ)), ")"));
  } else {
    return "any";
  }
}

/// Appends space-separated displayable names of every union member onto `acc`.
[[nodiscard]] AlVal xa_typ_name_join(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return acc;
  } else {
    return xa_typ_name_join(al_tail(xs), al_cat(acc, al_cat(" ", xa_typ_name(al_head(xs)))));
  }
}

/// Tests whether an internal gradual type represents a user-defined struct or ADT (`"struct:..."`).
[[nodiscard]] AlVal xa_typ_is_struct_p(auto tp) {
  return (al_is_str(tp) &&
    (al_len(tp) >= int64_t{7}) &&
    al_equal(al_sub(tp, int64_t{0}, int64_t{7}), "struct:"));
}

/// Tests whether an internal gradual type represents a nullable wrapper (`"opt:..."`).
[[nodiscard]] AlVal xa_typ_is_opt_p(auto tp) {
  return (al_is_str(tp) &&
    (al_len(tp) >= int64_t{4}) &&
    al_equal(al_sub(tp, int64_t{0}, int64_t{4}), "opt:"));
}

/// Unwraps an `"opt:..."` internal gradual type to its underlying non-nullable code (`"opt:i64"` -> `1`).
[[nodiscard]] AlVal xa_typ_opt_inner(auto tp) {
  const auto s = al_sub(tp, int64_t{4}, al_len(tp));
  if (al_equal(s, "i64")) {
    return int64_t{1};
  } else {
    return s;
  }
}

/// Tests whether an internal gradual type represents a fixed-arity tuple (`"tup:..."`).
[[nodiscard]] AlVal xa_typ_is_tup_p(auto tp) {
  return (al_is_str(tp) &&
    (al_len(tp) >= int64_t{4}) &&
    al_equal(al_sub(tp, int64_t{0}, int64_t{4}), "tup:"));
}

/// Exact-integer and numeric widening of the mono pass's descriptors: `i64 <: int <: num` and `f64 <: num`
/// hold one way only; signed 62..64-bit integer literals (`"i64b"`) widen to `i64`, `int`, and `num` (matching
/// the `allowbig` codegen path) without matching non-numeric types or nominal newtypes.
[[nodiscard]] AlVal xa_typ_num_widen_ok_p(auto t1, auto t2) {
  if (al_equal(t2, "num")) {
    return (al_equal(t1, int64_t{1}) ||
      al_equal(t1, "i64b") ||
      al_equal(t1, "int") ||
      al_equal(t1, "f64") ||
      al_equal(t1, "num"));
  } else if (al_equal(t2, "int")) {
    return (al_equal(t1, int64_t{1}) || al_equal(t1, "i64b") || al_equal(t1, "int"));
  } else if (al_equal(t2, int64_t{1})) {
    return al_equal(t1, "i64b");
  } else {
    return nullptr;
  }
}

/// Gradual type compatibility predicate for non-optional base types: `any` matches all, structs/tuples match `vec`, and `list`/`pair` interoperate.
[[nodiscard]] AlVal xa_typ_compat_core_p(auto t1, auto t2) {
  if (al_equal(t1, int64_t{0}) || al_equal(t2, int64_t{0})) {
    return true;
  } else if (al_equal(t1, t2)) {
    return true;
  } else if (al_truthy(xa_typ_num_widen_ok_p(t1, t2))) {
    return true;
  } else if (al_truthy(xa_sym_widen_ok_p(t1, t2))) {
    return true;
  } else if (al_truthy(xa_typ_rec_code_p(t1)) || al_truthy(xa_typ_rec_code_p(t2))) {
    return al_and(xa_typ_map_like_p(t1), [&]() -> AlVal { return xa_typ_map_like_p(t2); });
  } else if (al_truthy(xa_typ_is_vecn_p(t1)) || al_truthy(xa_typ_is_vecn_p(t2))) {
    return xa_typ_vecn_compat_p(t1, t2);
  } else if (al_truthy(xa_typ_is_struct_p(t1)) && al_equal(t2, "vec")) {
    return true;
  } else if (al_truthy(xa_typ_is_tup_p(t1)) && al_equal(t2, "vec")) {
    return true;
  } else if (al_equal(t1, "vec") && al_truthy(xa_typ_is_tup_p(t2))) {
    return true;
  } else {
    return ((al_equal(t1, "list") && al_equal(t2, "pair")) ||
      (al_equal(t1, "pair") && al_equal(t2, "list")));
  }
}

/// Coarse gradual type compatibility predicate for the legacy mono pass: enforces `"nil"` vs non-nullable
/// types while unwrapping `opt:` so flow-sensitive narrowing is enforced by `xa-gtyp-check-mod-lim`. Closed-union
/// descriptors stay permissive here (one matching member suffices); `xa-gtyp-check-mod-lim` applies the precise rule.
[[nodiscard]] AlVal xa_typ_compat_p(auto t1, auto t2) {
  if (al_equal(t1, int64_t{0}) || al_equal(t2, int64_t{0})) {
    return true;
  } else if (al_equal(t1, "nil") && al_truthy(xa_norm_or_desc_p(t2))) {
    return xa_typ_nil_ok_some_p(al_tail(t2));
  } else if (al_truthy(xa_norm_or_desc_p(t2))) {
    return xa_typ_compat_into_some_p(al_tail(t2), t1);
  } else if (al_truthy(xa_norm_or_desc_p(t1))) {
    return xa_typ_compat_some_p(al_tail(t1), t2);
  } else if (al_is_pair(t2) && al_eq(al_head(t2), al_sym("opt"))) {
    return al_or(al_equal(t1, "nil"), [&]() -> AlVal { return xa_typ_compat_p(t1, al_tail(t2)); });
  } else if (al_is_pair(t1) && al_eq(al_head(t1), al_sym("opt"))) {
    return xa_typ_compat_p(al_tail(t1), t2);
  } else if (al_equal(t1, "nil")) {
    return al_or(
      al_equal(t2, "nil"),
      [&]() -> AlVal {
        return al_or(
          al_equal(t2, "bool"),
          [&]() -> AlVal {
            return al_or(al_equal(t2, "list"), [&]() -> AlVal { return xa_typ_is_opt_p(t2); });
          }
        );
      }
    );
  } else if (al_equal(t2, "nil")) {
    return nullptr;
  } else if (al_equal(t1, t2)) {
    return true;
  } else if (al_truthy(xa_typ_is_opt_p(t1)) || al_truthy(xa_typ_is_opt_p(t2))) {
    return xa_typ_compat_core_p(
      al_if(al_truthy(xa_typ_is_opt_p(t1)), [&]() { return xa_typ_opt_inner(t1); }, [&]() { return t1; }),
      al_if(al_truthy(xa_typ_is_opt_p(t2)), [&]() { return xa_typ_opt_inner(t2); }, [&]() { return t2; })
    );
  } else {
    return xa_typ_compat_core_p(t1, t2);
  }
}

/// Looks up a struct's `(field-count . field-types)` entry in `stypes`, adding `"struct:"` prefix if bare.
[[nodiscard]] AlVal xa_typ_struct_rec(auto sname, auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  if (al_is_null(tt)) {
    return nullptr;
  } else {
    const auto st = al_head(al_tail(tt));
    if (al_is_null(st)) {
      return nullptr;
    } else {
      const auto hit = xa_sb_get_val(sname, st);
      if (!al_is_null(hit)) {
        return hit;
      } else if ((al_len(sname) >= int64_t{7}) &&
        al_equal(al_sub(sname, int64_t{0}, int64_t{7}), "struct:")) {
        return nullptr;
      } else {
        return xa_sb_get_val(al_cat("struct:", al_string_downcase(sname)), st);
      }
    }
  }
}

/// Looks up an ADT's metadata entry in `stypes`, normalizing bare or `"struct:"` keys to `"data:<name>"`.
[[nodiscard]] AlVal xa_typ_data_rec(auto dname, auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  if (al_is_null(tt)) {
    return nullptr;
  } else {
    const auto st = al_head(al_tail(tt));
    if (al_is_null(st)) {
      return nullptr;
    } else {
      const auto low = al_string_downcase(dname);
      const auto key = [&]() -> AlVal {
        if ((al_len(low) >= int64_t{5}) && al_equal(al_sub(low, int64_t{0}, int64_t{5}), "data:")) {
          return low;
        } else if ((al_len(low) >= int64_t{7}) && al_equal(al_sub(low, int64_t{0}, int64_t{7}), "struct:")) {
          return al_cat("data:", al_sub(low, int64_t{7}, al_len(low)));
        } else {
          return al_cat("data:", low);
        }
      }();
      return xa_sb_get_val(key, st);
    }
  }
}

/// Returns a struct's field count from `stypes`, or nil for unknown or negative-tagged ADT records.
[[nodiscard]] AlVal xa_typ_struct_nf(auto sname, auto mod) {
  const auto rec = xa_typ_struct_rec(sname, mod);
  if (al_is_null(rec)) {
    return nullptr;
  } else if (al_head(rec) < int64_t{0}) {
    return nullptr;
  } else {
    return al_head(rec);
  }
}

/// Verifies a struct has 1–6 fields and all are `f64`, qualifying it for unboxed raw-f64 layout.
[[nodiscard]] AlVal xa_typ_all_f64_fields_loop(auto ftypes, auto cnt) {
  if (al_is_null(ftypes)) {
    return ((cnt > int64_t{0}) && (cnt <= int64_t{6}));
  } else if (al_equal(al_head(ftypes), "f64") ||
    (al_truthy(xa_nt_code_p(al_head(ftypes))) && al_equal(xa_nt_code_cls(al_head(ftypes)), "f"))) {
    if (cnt >= int64_t{6}) {
      return nullptr;
    } else {
      return xa_typ_all_f64_fields_loop(al_tail(ftypes), (cnt + int64_t{1}));
    }
  } else {
    return nullptr;
  }
}

/// Tests whether a field-type list qualifies for unboxed raw-f64 struct representation (1–6 `f64` fields).
[[nodiscard]] AlVal xa_typ_all_f64_fields_p(auto ftypes) {
  return xa_typ_all_f64_fields_loop(ftypes, int64_t{0});
}

/// Checks `" ?typmeta:"` in `stypes` to see if a struct/ADT is generic (generic types stay boxed).
[[nodiscard]] AlVal xa_typ_stypes_generic_p(auto sname, auto stypes) {
  if (al_is_null(al_is_str(sname)) || al_is_null(stypes)) {
    return nullptr;
  } else {
    const auto base = [&]() -> AlVal {
      if ((al_len(sname) >= int64_t{7}) &&
        al_equal(al_sub(sname, int64_t{0}, int64_t{7}), "struct:")) {
        return al_sub(sname, int64_t{7}, al_len(sname));
      } else {
        return al_string_downcase(sname);
      }
    }();
    const auto hit = xa_sb_get_val(al_cat(" ?typmeta:", base), stypes);
    return ((!al_is_null(hit)) && (al_head(hit) > int64_t{0}));
  }
}

/// Reports whether a named struct/ADT in the module is parameterized, blocking raw unboxed struct lowering.
[[nodiscard]] AlVal xa_typ_struct_generic_p(auto sname, auto mod) {
  const auto tt = xa_cmod_typtbl(mod);
  if (al_is_null(tt)) {
    return nullptr;
  } else {
    return xa_typ_stypes_generic_p(sname, al_head(al_tail(tt)));
  }
}

/// Reports whether a non-generic struct uses the unboxed raw-f64 struct representation.
[[nodiscard]] AlVal xa_typ_struct_all_f64_p(auto st, auto mod) {
  if (al_is_null(al_is_str(st)) || al_truthy(xa_typ_struct_generic_p(st, mod))) {
    return nullptr;
  } else {
    const auto rec = xa_typ_struct_rec(st, mod);
    if (al_is_null(rec)) {
      return nullptr;
    } else if (al_head(rec) < int64_t{0}) {
      return nullptr;
    } else {
      return xa_typ_all_f64_fields_p(al_tail(rec));
    }
  }
}

/// Verifies a struct has 1–6 fields and all are `i64`, qualifying it for unboxed raw-i64 layout.
[[nodiscard]] AlVal xa_typ_all_i64_fields_loop(auto ftypes, auto cnt) {
  if (al_is_null(ftypes)) {
    return ((cnt > int64_t{0}) && (cnt <= int64_t{6}));
  } else if (al_equal(al_head(ftypes), int64_t{1}) ||
    al_equal(al_head(ftypes), "i64") ||
    (al_truthy(xa_nt_code_p(al_head(ftypes))) && al_equal(xa_nt_code_cls(al_head(ftypes)), "i"))) {
    if (cnt >= int64_t{6}) {
      return nullptr;
    } else {
      return xa_typ_all_i64_fields_loop(al_tail(ftypes), (cnt + int64_t{1}));
    }
  } else {
    return nullptr;
  }
}

/// Tests whether a field-type list qualifies for unboxed raw-i64 struct representation (1–6 `i64` fields).
[[nodiscard]] AlVal xa_typ_all_i64_fields_p(auto ftypes) {
  return xa_typ_all_i64_fields_loop(ftypes, int64_t{0});
}

/// Reports whether a non-generic struct uses the unboxed raw-i64 struct representation.
[[nodiscard]] AlVal xa_typ_struct_all_i64_p(auto st, auto mod) {
  if (al_is_null(al_is_str(st)) || al_truthy(xa_typ_struct_generic_p(st, mod))) {
    return nullptr;
  } else {
    const auto rec = xa_typ_struct_rec(st, mod);
    if (al_is_null(rec)) {
      return nullptr;
    } else if (al_head(rec) < int64_t{0}) {
      return nullptr;
    } else {
      return xa_typ_all_i64_fields_p(al_tail(rec));
    }
  }
}

/// Builtin gradual-type return table partition for tagged-fixnum (`1`) returning primitives by arity.
[[nodiscard]] AlVal xa_typ_builtin_ret_fix(auto hname, auto argc) {
  if (al_equal(argc, int64_t{0})) {
    if (al_equal(hname, "ffi-null-ptr") || al_equal(hname, "sys-wall-seconds")) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(argc, int64_t{1})) {
    if (al_truthy(xa_str_in(
      hname,
      "fx-",
      "string-length",
      "char-code",
      "length",
      "vec-len",
      "len",
      "map-len",
      "pvec-len",
      "slice-len",
      "f64-vec-len",
      "i64-vec-len",
      "f32-vec-len",
      "i32-vec-len",
      "u8-vec-len",
      "u8-vec-sum",
      "strbuf-len",
      "ffi-alloc-buf",
      "ffi-secret-alloc",
      "ffi-handle-new",
      "ffi-handle-poison",
      "ffi-handle-free",
      "ffi-handle-valid-p",
      "ext-bytes-len",
      "mut-bytes-len",
      "i64-popcnt",
      "i64-ctz",
      "i64-clz"
    ))) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(argc, int64_t{2})) {
    if (al_truthy(xa_word_pure2_p(hname)) ||
      al_truthy(xa_str_in(
        hname,
        "fx-",
        "fx+",
        "fx*",
        "fx/",
        "fxmod",
        "fxand",
        "fxor",
        "fxxor",
        "fxshl",
        "fxshr",
        "char-code-at",
        "byte",
        "bytes-skip-ws",
        "bytes-scan-atom",
        "bytes-find-html-special",
        "slice-ref",
        "i32-vec-ref",
        "u8-vec-ref",
        "i64-vec-count-distinct-sel",
        "ffi-ptr-add",
        "ffi-read-i64",
        "ffi-read-i64-fx",
        "ffi-read-i32",
        "ffi-read-u32",
        "ffi-read-u32-be",
        "ffi-read-u8",
        "ffi-zeroize!",
        "ffi-handle-set",
        "ffi-handle-put",
        "ext-bytes-u8-at",
        "ext-bytes-u16-at",
        "ext-bytes-u32-at",
        "mut-bytes-u8-at",
        "mut-bytes-u16-at",
        "mut-bytes-u32-at"
      ))) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(argc, int64_t{3})) {
    if (al_truthy(xa_str_in(
      hname,
      "string-find",
      "bytes-find-byte",
      "bytes-crc32c",
      "u8-vec-find",
      "ffi-write-bytes",
      "adler32-combine",
      "bytes-find-json-special",
      "bytes-skip-json-ws",
      "ffi-find-json-special",
      "ffi-skip-json-ws",
      "sys-fd-read-ptr",
      "sys-fd-read-exact-ptr",
      "sys-fd-write-ptr",
      "ffi-memcpy",
      "ffi-memset",
      "ffi-write-f64-vec",
      "ffi-write-i64-vec"
    ))) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(argc, int64_t{4})) {
    if (al_truthy(xa_str_in(
      hname,
      "bytes-find-byte-in",
      "sys-fd-write-bytes",
      "crc32c-u8-vec",
      "crc32c-str",
      "crc32-ieee-u8-vec",
      "crc32-ieee-str",
      "adler32-update",
      "ffi-write-leb128",
      "ffi-write-zigzag",
      "ffi-write-i64-dec",
      "ext-bytes-crc32c",
      "ext-bytes-cmp-str-range"
    ))) {
      return int64_t{1};
    } else {
      return int64_t{0};
    }
  } else if (al_equal(argc, int64_t{5}) &&
    al_truthy(xa_str_in(
      hname,
      "ffi-copy-at",
      "ffi-parse-i64-to",
      "ffi-parse-f64-to",
      "ffi-read-leb128-to",
      "ffi-read-zigzag-to",
      "ffi-read-zigzag-array",
      "ffi-write-zigzag-from",
      "ffi-write-zigzag-array"
    ))) {
    return int64_t{1};
  } else if (al_equal(argc, int64_t{6}) && al_equal(hname, "ffi-scan-copy-json-str")) {
    return int64_t{1};
  } else {
    return int64_t{0};
  }
}

/// Builtin gradual-type return table partition for boolean (`"bool"`) predicates and comparisons by arity.
[[nodiscard]] AlVal xa_typ_builtin_ret_bool(auto hname, auto argc) {
  if (al_equal(argc, int64_t{3}) &&
    al_truthy(xa_str_in(hname, "bytes-span-eq", "ffi-span-eq", "ext-bytes-eq-str-at"))) {
    return "bool";
  } else if (al_equal(argc, int64_t{5}) &&
    al_truthy(xa_str_in(hname, "ffi-memeq", "ext-bytes-f32-certify-slab"))) {
    return "bool";
  } else if (al_equal(argc, int64_t{1})) {
    if (al_truthy(xa_str_in(
      hname,
      "null",
      "not",
      "pairp",
      "numberp",
      "integerp",
      "fixnump",
      "stringp",
      "symbolp",
      "vecp",
      "pvecp",
      "mapp",
      "pidp",
      "slicep",
      "f64p",
      "i64-vecp",
      "f64-vecp",
      "f32-vecp",
      "i32-vecp",
      "u8-vecp",
      "strbufp",
      "ext-bytes-p",
      "mut-bytes-p",
      "functionp",
      "futurep",
      "unix-close",
      "ffi-ptr-null?",
      "shm-ring-close",
      "secret-slot-live-p"
    ))) {
      return "bool";
    } else {
      return int64_t{0};
    }
  } else if (al_equal(argc, int64_t{2})) {
    if (al_truthy(xa_str_in(
      hname,
      "eq",
      "equal",
      "map-has",
      "has",
      "slice-eq",
      "ext-bytes-eq",
      "unix-write",
      "fx<",
      "fx>",
      "fx<=",
      "fx>=",
      "fx=",
      "f64<",
      "f64>",
      "f64=",
      "<",
      ">",
      "<=",
      ">=",
      "="
    ))) {
      return "bool";
    } else {
      return int64_t{0};
    }
  } else if (al_equal(argc, int64_t{5}) && al_equal(hname, "u8-vec-eq-range")) {
    return "bool";
  } else {
    return int64_t{0};
  }
}

/// Builtin gradual-type return table partition for string (`"str"`) primitives by arity.
[[nodiscard]] AlVal xa_typ_builtin_ret_str(auto hname, auto argc) {
  if (al_truthy(xa_str_in(hname, "string-append", "cat"))) {
    return "str";
  } else if (al_equal(argc, int64_t{1})) {
    if (al_truthy(xa_str_in(
      hname,
      "string-downcase",
      "number-to-string",
      "sha256",
      "symbol-to-string",
      "slice-to-string",
      "f64->str",
      "bytes-concat",
      "str",
      "mmap-file",
      "strbuf-to-str"
    ))) {
      return "str";
    } else {
      return int64_t{0};
    }
  } else if (al_equal(argc, int64_t{2})) {
    if (al_truthy(xa_str_in(hname, "hmac-sha256", "string-ref", "ffi-read-str"))) {
      return "str";
    } else {
      return int64_t{0};
    }
  } else if (al_equal(argc, int64_t{3})) {
    if (al_truthy(xa_str_in(hname, "substring", "sub", "bytes-from-tvec", "ext-bytes-to-str"))) {
      return "str";
    } else {
      return int64_t{0};
    }
  } else {
    return int64_t{0};
  }
}

/// Infers the gradual return type of a builtin call at a given arity across scalar, typed-vec, map, slice, and pid ops.
[[nodiscard]] AlVal xa_typ_builtin_ret(auto hname, auto argc) {
  const auto fx = xa_typ_builtin_ret_fix(hname, argc);
  if (!(al_equal(fx, int64_t{0}))) {
    return fx;
  } else {
    const auto bl = xa_typ_builtin_ret_bool(hname, argc);
    if (!(al_equal(bl, int64_t{0}))) {
      return bl;
    } else {
      const auto sr = xa_typ_builtin_ret_str(hname, argc);
      if (!(al_equal(sr, int64_t{0}))) {
        return sr;
      } else if (al_equal(argc, int64_t{2}) &&
        al_truthy(xa_str_in(
          hname,
          "ffi-read-u64-be",
          "ext-bytes-i64-at",
          "ext-bytes-u64-at",
          "mut-bytes-i64-at"
        ))) {
        return "int";
      } else if ((al_equal(argc, int64_t{1}) &&
          al_truthy(xa_str_in(hname, "ext-bytes-from-str", "ffi-ext-bytes-wrap"))) ||
        (al_equal(argc, int64_t{3}) && al_equal(hname, "ext-bytes-slice"))) {
        return "ext-bytes";
      } else if ((al_equal(argc, int64_t{3}) &&
          al_truthy(xa_str_in(
            hname,
            "mut-bytes-set-u8!",
            "mut-bytes-set-u16!",
            "mut-bytes-set-u32!",
            "mut-bytes-set-i64!"
          ))) ||
        (al_equal(argc, int64_t{4}) && al_equal(hname, "mut-bytes-fill!")) ||
        (al_equal(argc, int64_t{5}) && al_equal(hname, "mut-bytes-copy-from!")) ||
        (al_equal(argc, int64_t{6}) && al_equal(hname, "mut-bytes-swizzle4!")) ||
        (al_equal(argc, int64_t{9}) &&
          al_truthy(xa_str_in(
            hname,
            "mut-bytes-color-conv!",
            "mut-bytes-png-unfilter-row!",
            "mut-bytes-yuv420-to-rgba!"
          )))) {
        return "mut-bytes";
      } else if ((al_equal(argc, int64_t{1}) && al_truthy(xa_str_in(hname, "strbuf-new", "strbuf-clear!"))) ||
        al_truthy(xa_strbuf_update_p(hname, argc))) {
        return "strbuf";
      } else if ((al_equal(argc, int64_t{1}) &&
          al_truthy(xa_str_in(
            hname,
            "f64",
            "f64sqrt",
            "f64-floor",
            "f64-ceil",
            "f64-trunc",
            "f64-vec-sum",
            "f32-vec-sum"
          ))) ||
        (al_equal(argc, int64_t{2}) &&
          al_truthy(xa_str_in(
            hname,
            "f64+",
            "f64-",
            "f64*",
            "f64/",
            "f64-vec-ref",
            "f64-vec-dot",
            "f32-vec-ref",
            "f32-vec-dot",
            "ffi-read-f64",
            "ffi-read-f32"
          ))) ||
        (al_equal(argc, int64_t{3}) &&
          al_truthy(xa_str_in(hname, "ffi-f64-dot-ptr", "f64-vec-dot-sel"))) ||
        (al_equal(argc, int64_t{4}) &&
          al_truthy(xa_str_in(hname, "f64-vec-mask-dot", "ext-bytes-f32-dot-at", "ext-bytes-f32-l2-at"))) ||
        (al_equal(argc, int64_t{5}) && al_equal(hname, "f32-vec-dot-at"))) {
        return "f64";
      } else if ((al_equal(argc, int64_t{1}) && al_equal(hname, "f64-vec-from-list")) ||
        (al_equal(argc, int64_t{2}) &&
          al_truthy(xa_str_in(hname, "f64-vec-add", "f64-vec-mul", "f64-vec-scale"))) ||
        (al_equal(argc, int64_t{2}) && al_equal(hname, "ffi-read-f64-vec")) ||
        (al_equal(argc, int64_t{3}) &&
          al_truthy(xa_str_in(
            hname,
            "f64-vec-axpy",
            "f64-vec-set",
            "f64-vec-mul-add1",
            "ffi-read-f64-vec-into!",
            "fd-mmap-read-f64-vec",
            "bytes-to-f64-vec"
          ))) ||
        (al_equal(argc, int64_t{5}) && al_equal(hname, "f64-vec-scatter-add")) ||
        (al_equal(argc, int64_t{8}) && al_equal(hname, "f32-vec-dot-batch")) ||
        (al_equal(argc, int64_t{9}) && al_equal(hname, "ext-bytes-f32-dot-batch")) ||
        (al_equal(argc, int64_t{7}) &&
          al_truthy(xa_str_in(hname, "f32-vec-dot-rows", "f64-beam-merge"))) ||
        (al_equal(argc, int64_t{10}) &&
          al_truthy(xa_str_in(hname, "f32-beam-step", "f32-beam-search"))) ||
        (al_equal(argc, int64_t{6}) &&
          al_truthy(xa_str_in(hname, "u8-vec-hamming-rows", "u8-vec-adc-rows"))) ||
        (al_equal(argc, int64_t{4}) &&
          al_truthy(xa_str_in(hname, "f64-beam-reset", "ext-bytes-f32-beam-search"))) ||
        (al_equal(argc, int64_t{2}) && al_equal(hname, "f64-beam-pop")) ||
        (al_equal(argc, int64_t{3}) && al_equal(hname, "f64-beam-sort"))) {
        return "f64-vec";
      } else if ((al_equal(argc, int64_t{1}) && al_equal(hname, "f32-vec-from-list")) ||
        (al_equal(argc, int64_t{2}) &&
          al_truthy(xa_str_in(hname, "f32-vec-make", "f32-vec-add", "f32-vec-scale"))) ||
        (al_equal(argc, int64_t{3}) &&
          al_truthy(xa_str_in(hname, "f32-vec-set", "fd-mmap-read-f32-vec", "bytes-to-f32-vec")))) {
        return "f32-vec";
      } else if ((al_equal(argc, int64_t{2}) && al_equal(hname, "i64-vec-make")) ||
        (al_equal(argc, int64_t{1}) && al_equal(hname, "i64-vec-from-list")) ||
        (al_equal(argc, int64_t{2}) && al_equal(hname, "ffi-read-i64-vec")) ||
        (al_equal(argc, int64_t{3}) &&
          al_truthy(xa_str_in(hname, "i64-vec-set", "fd-mmap-read-i64-vec", "bytes-to-i64-vec"))) ||
        (al_equal(argc, int64_t{4}) &&
          al_truthy(xa_str_in(hname, "i32-vec-hist", "i64-vec-ntt", "i64-vec-pqmul", "i64-vec-ecc"))) ||
        (al_equal(argc, int64_t{7}) && al_equal(hname, "i64-vec-jpeg-fdct8x8"))) {
        return "i64-vec";
      } else if ((al_equal(argc, int64_t{1}) && al_equal(hname, "i32-vec-from-list")) ||
        (al_equal(argc, int64_t{2}) && al_truthy(xa_str_in(hname, "i32-vec-make", "i32-vec-add"))) ||
        (al_equal(argc, int64_t{3}) &&
          al_truthy(xa_str_in(hname, "i32-vec-set", "fd-mmap-read-i32-vec", "bytes-to-i32-vec"))) ||
        (al_equal(argc, int64_t{4}) && al_equal(hname, "i32-vec-filter-sel")) ||
        (al_equal(argc, int64_t{5}) &&
          al_truthy(xa_str_in(hname, "i32-vec-filter-range", "f64-vec-filter-sel", "i32-vec-jpeg-idct8x8"))) ||
        (al_equal(argc, int64_t{6}) && al_equal(hname, "i32-vec-vp8l-xform")) ||
        (al_equal(argc, int64_t{7}) &&
          al_truthy(xa_str_in(hname, "i32-vec-pack-cond", "i32-vec-argon2-fill-block"))) ||
        (al_equal(argc, int64_t{8}) && al_equal(hname, "u8-vec-resample-h")) ||
        (al_equal(argc, int64_t{10}) && al_equal(hname, "f32-vec-rng-select"))) {
        return "i32-vec";
      } else if ((al_equal(argc, int64_t{1}) && al_equal(hname, "u8-vec-from-list")) ||
        (al_equal(argc, int64_t{2}) &&
          al_truthy(xa_str_in(hname, "u8-vec-make", "ffi-read-bytes", "sys-fd-read-bytes"))) ||
        (al_equal(argc, int64_t{3}) &&
          al_truthy(xa_str_in(
            hname,
            "u8-vec-set",
            "u8-vec-set-u16",
            "u8-vec-set-u32",
            "u8-vec-set-u56",
            "fd-mmap-read-u8"
          ))) ||
        (al_equal(argc, int64_t{4}) && al_equal(hname, "u8-vec-fill")) ||
        (al_equal(argc, int64_t{5}) &&
          al_truthy(xa_str_in(hname, "i32-vec-mask-range", "u8-vec-copy-str-2d", "u8-vec-copy"))) ||
        (al_equal(argc, int64_t{6}) &&
          al_truthy(xa_str_in(
            hname,
            "f64-vec-mask-filter",
            "u8-vec-lut256",
            "u8-vec-swizzle4",
            "u8-vec-vp8-lpf"
          ))) ||
        (al_equal(argc, int64_t{7}) &&
          al_truthy(xa_str_in(hname, "u8-vec-deinterleave", "u8-vec-interleave"))) ||
        (al_equal(argc, int64_t{8}) &&
          al_truthy(xa_str_in(
            hname,
            "u8-vec-blit-2d",
            "u8-vec-byte-op",
            "u8-vec-macc-u8",
            "u8-vec-resample-v16"
          ))) ||
        (al_equal(argc, int64_t{9}) && al_equal(hname, "u8-vec-png-unfilter-row"))) {
        return "u8-vec";
      } else if (al_equal(argc, int64_t{2}) && al_equal(hname, "ffi-read-cstr")) {
        return "opt:str";
      } else if (al_equal(argc, int64_t{1}) &&
        al_truthy(xa_str_in(hname, "string-to-symbol", "slice-to-symbol", "sym"))) {
        return "sym";
      } else if (al_equal(argc, int64_t{3}) && al_equal(hname, "slice")) {
        return "slice";
      } else if ((al_equal(argc, int64_t{0}) && al_equal(hname, "make-map")) ||
        (al_equal(argc, int64_t{1}) && al_equal(hname, "map-from-pairs")) ||
        (al_equal(argc, int64_t{2}) && al_truthy(xa_str_in(hname, "map-del", "del", "map-merge"))) ||
        (al_equal(argc, int64_t{3}) && al_equal(hname, "map-put"))) {
        return "map";
      } else if ((al_equal(argc, int64_t{0}) && al_equal(hname, "pvec-empty")) ||
        (al_equal(argc, int64_t{2}) && al_equal(hname, "pvec-push")) ||
        (al_equal(argc, int64_t{3}) && al_equal(hname, "pvec-set"))) {
        return "pvec";
      } else if (al_truthy(xa_str_in(
          hname,
          "vec",
          "__xa_par_vec",
          "xa-jit-sandbox",
          "xa-jit-sandbox-stats",
          "xa-jit-sandbox-isolated"
        )) ||
        (al_equal(argc, int64_t{1}) && al_equal(hname, "try-parse-lisp")) ||
        (al_equal(argc, int64_t{2}) && al_equal(hname, "pmap-vec")) ||
        (al_equal(argc, int64_t{1}) && al_equal(hname, "__xa_par_run")) ||
        (al_equal(argc, int64_t{3}) && al_equal(hname, "vec-set"))) {
        return "vec";
      } else if ((al_equal(argc, int64_t{0}) && al_equal(hname, "self")) ||
        (al_equal(argc, int64_t{2}) && al_truthy(xa_str_in(hname, "spawn", "make-pid")))) {
        return "pid";
      } else {
        return xa_word_ret_type(hname, argc);
      }
    }
  }
}

