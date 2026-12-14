// [Alien pure view (cpp) | 38 fns, 0 structs | 0 effectful]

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
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }

[[nodiscard]] int64_t xal_t15_head_end(std::string m, int64_t i, int64_t n);
[[nodiscard]] bool xal_t15_name_p(auto s);
[[nodiscard]] bool xal_t15_distinct_p(auto xs, XalStrset seen);
[[nodiscard]] bool xal_t15_self_super_p(auto sm, std::string tlow);
[[nodiscard]] bool xal_t15_mentions_p(auto stk, std::string nm);
[[nodiscard]] AlVal xal_t15_ctor_vars(auto vs, XalStrlist ivs, XalStrset seen);
[[nodiscard]] bool xal_t15_member_p(std::string s, XalStrlist xs);
[[nodiscard]] std::vector<AlVal> xal_t15_assoc_names(auto as, std::string tname, std::vector<AlVal> acc);
[[nodiscard]] std::string xal_t15_pats_show(auto ps, XalStrlist acc);
[[nodiscard]] AlVal xal_t15_nth1(auto x);
[[nodiscard]] bool xal_t15_where_p(auto cs);
[[nodiscard]] bool xal_t15_cons_p(auto cs);
[[nodiscard]] bool xal_t15_tyx_p(auto stk);
[[nodiscard]] AlVal xal_t15_app(auto xs, auto ys);
[[nodiscard]] AlVal xal_t15_app_rev(auto rx, auto ys);

/// Exact head symbol of one metadata text `(<head> ...)`, lowercased, so `__xa_impl_meta` and `__xa_impl_meta2`
/// are never confused by a prefix test.
[[nodiscard]] std::string xal_t15_meta_head(std::string m) {
  if ((al_len(m) < int64_t{2}) || (!(al_at_c<0>(m) == int64_t{40}))) {
    return "";
  } else {
    return al_string_downcase(al_sub(m, int64_t{1}, xal_t15_head_end(m, int64_t{1}, al_len(m))));
  }
}

/// Index of the first space, newline or closing parenthesis at or after `i`.
[[nodiscard]] int64_t xal_t15_head_end(std::string m, int64_t i, int64_t n) {
  if (i >= n) {
    return n;
  } else if (al_truthy([&]() -> AlVal {
    const auto c = al_at(m, i);
    return ((c == int64_t{32}) || (c == int64_t{10}) || (c == int64_t{9}) || (c == int64_t{41}));
  }())) {
    return i;
  } else {
    return xal_t15_head_end(m, al_fx_add(i, int64_t{1}), n);
  }
}

/// Tests whether a datum is a non-empty string.
[[nodiscard]] bool xal_t15_str_p(auto x) {
  return (al_is_str(x) && (al_len(x) > int64_t{0}));
}

/// Tests whether a datum is a proper list of non-empty strings.
[[nodiscard]] bool xal_t15_strs_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else if (xal_t15_str_p(al_head(xs))) {
    return xal_t15_strs_p(al_tail(xs));
  } else {
    return false;
  }
}

/// Tests whether every element of a list is a fixnum index below `n`.
[[nodiscard]] bool xal_t15_idxs_p(auto xs, int64_t n) {
  if (al_is_null(xs)) {
    return true;
  } else if (!al_is_pair(xs)) {
    return false;
  } else if (al_is_int(al_head(xs)) &&
    (!al_is_f64(al_head(xs))) &&
    (al_head(xs) >= int64_t{0}) &&
    (al_head(xs) < n)) {
    return xal_t15_idxs_p(al_tail(xs), n);
  } else {
    return false;
  }
}

/// Validates the method tuples of a meta2 trait record: name, parameter pairs, return type, effects, contracts.
[[nodiscard]] bool xal_t15_methods_p(auto ms, XalStrlist eparams) {
  if (al_is_null(ms)) {
    return true;
  } else if (!al_is_pair(ms)) {
    return false;
  } else {
    const auto m = al_head(ms);
    return (al_is_pair(m) &&
      al_truthy(xal_xif_proper_list_p(m)) &&
      (xal_list_len(m) == int64_t{5}) &&
      xal_t15_str_p(al_nth(int64_t{0}, m)) &&
      al_truthy(xal_xif_trait_params_p(al_nth(int64_t{1}, m))) &&
      (!(al_is_null(al_nth(int64_t{2}, m)))) &&
      al_truthy(xal_t18_method_effs_p(al_nth(int64_t{3}, m), eparams)) &&
      (al_is_null(al_nth(int64_t{4}, m)) ||
        al_truthy(xal_xif_trait_ctrs_p(al_nth(int64_t{4}, m)))) &&
      xal_t15_methods_p(al_tail(ms), eparams));
  }
}

/// Validates the supertrait slot: `("<super>" idx ...)` entries indexing the trait's own parameters.
[[nodiscard]] bool xal_t15_supers_p(auto ss, int64_t n) {
  if (al_is_null(ss)) {
    return true;
  } else if (!al_is_pair(ss)) {
    return false;
  } else {
    const auto e = al_head(ss);
    return (al_is_pair(e) &&
      al_truthy(xal_xif_proper_list_p(e)) &&
      xal_t15_str_p(al_head(e)) &&
      al_is_pair(al_tail(e)) &&
      xal_t15_idxs_p(al_tail(e), n) &&
      xal_t15_supers_p(al_tail(ss), n));
  }
}

/// Validates the associated type slot `(("<assoc>" ("<bound>" ...)) ...)`.
[[nodiscard]] bool xal_t15_assocs_p(auto as) {
  if (al_is_null(as)) {
    return true;
  } else if (!al_is_pair(as)) {
    return false;
  } else {
    const auto a = al_head(as);
    return (al_is_pair(a) &&
      al_truthy(xal_xif_proper_list_p(a)) &&
      (xal_list_len(a) == int64_t{2}) &&
      xal_t15_str_p(al_head(a)) &&
      xal_t15_strs_p(al_nth(int64_t{1}, a)) &&
      xal_t15_assocs_p(al_tail(as)));
  }
}

/// Validates a parsed `__xa_trait_meta2` record (mirrors `xa-trmp-valid-trait2-p` in the compiler; length 8 or 9).
[[nodiscard]] bool xal_t15_trait2_p(auto f) {
  const auto n = xal_list_len(f);
  return (((n == int64_t{8}) || (n == int64_t{9})) &&
    ((n == int64_t{8}) || al_truthy(xal_t18_trait_eff_p(al_nth(int64_t{8}, f)))) &&
    al_truthy([&]() -> AlVal {
      const auto eps = al_if((n == int64_t{9}), [&]() { return al_nth(int64_t{1}, al_nth(int64_t{8}, f)); }, [&]() { return nullptr; });
      return (xal_t15_name_p(al_nth(int64_t{1}, f)) &&
        xal_t15_str_p(al_nth(int64_t{2}, f)) &&
        al_is_pair(al_nth(int64_t{3}, f)) &&
        xal_t15_strs_p(al_nth(int64_t{3}, f)) &&
        xal_t15_distinct_p(al_nth(int64_t{3}, f), AlMap{}) &&
        al_is_pair(al_nth(int64_t{4}, f)) &&
        xal_t15_methods_p(al_nth(int64_t{4}, f), eps) &&
        xal_t15_supers_p(
          al_nth(int64_t{5}, f),
          al_fx_add(xal_list_len(al_nth(int64_t{3}, f)), xal_list_len(eps))
        ) &&
        (!(xal_t15_self_super_p(al_nth(int64_t{5}, f), al_nth(int64_t{1}, f)))) &&
        xal_t15_assocs_p(al_nth(int64_t{6}, f)) &&
        xal_t15_strs_p(al_nth(int64_t{7}, f)));
    }()));
}

/// A published trait name: a non-empty string that is neither space-led (reserved) nor a keyword.
[[nodiscard]] bool xal_t15_name_p(auto s) {
  return (xal_t15_str_p(s) && (!(al_at_c<0>(s) == int64_t{32})) && (!(al_at_c<0>(s) == int64_t{58})));
}

/// Tests that no string of a list repeats (case-insensitively).
[[nodiscard]] bool xal_t15_distinct_p(auto xs, XalStrset seen) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_has(seen, al_string_downcase(al_head(xs)))) {
    return false;
  } else {
    return xal_t15_distinct_p(al_tail(xs), al_put(seen, al_string_downcase(al_head(xs)), true));
  }
}

/// Tests whether a supertrait slot names the trait itself.
[[nodiscard]] bool xal_t15_self_super_p(auto sm, std::string tlow) {
  if (al_is_null(sm)) {
    return false;
  } else if (al_equal(al_string_downcase(al_head(al_head(sm))), al_string_downcase(tlow))) {
    return true;
  } else {
    return xal_t15_self_super_p(al_tail(sm), tlow);
  }
}

/// Tests whether every declared impl variable occurs in the published patterns.
[[nodiscard]] bool xal_t15_ivars_used_p(XalStrlist ivs, auto pats) {
  if (al_is_null(ivs)) {
    return true;
  } else if (xal_t15_mentions_p(al_list(pats), al_head(ivs))) {
    return xal_t15_ivars_used_p(al_tail(ivs), pats);
  } else {
    return false;
  }
}

/// Explicit-stack test of whether a symbol named `nm` (lowercase) occurs in a list of patterns.
[[nodiscard]] bool xal_t15_mentions_p(auto stk, std::string nm) {
  if (al_is_null(stk)) {
    return false;
  } else if (al_is_sym(al_head(stk)) && (!al_is_null(al_head(stk)))) {
    if (al_equal(al_string_downcase(al_str(al_head(stk))), nm)) {
      return true;
    } else {
      return xal_t15_mentions_p(al_tail(stk), nm);
    }
  } else if (al_is_pair(al_head(stk))) {
    return xal_t15_mentions_p(
      al_cons(al_head(al_head(stk)), al_cons(al_tail(al_head(stk)), al_tail(stk))),
      nm
    );
  } else {
    return xal_t15_mentions_p(al_tail(stk), nm);
  }
}

/// Lowercase variable names of a validated `(("<var>" "<trait>" ...) ...)` slot.
[[nodiscard]] XalStrlist xal_t15_ivar_names(auto es, XalStrlist acc) {
  if (al_is_null(es)) {
    return al_reverse(acc);
  } else {
    return xal_t15_ivar_names(al_tail(es), al_cons(al_string_downcase(al_head(al_head(es))), acc));
  }
}

/// Validates the variable slot: each entry a non-empty proper list of non-effect, non-keyword strings.
[[nodiscard]] bool xal_t15_ivars_p(auto es) {
  if (al_is_null(es)) {
    return true;
  } else if (!al_is_pair(es)) {
    return false;
  } else if (al_is_pair(al_head(es)) && al_truthy(xal_t18_ivar_entry_p(al_head(es)))) {
    return xal_t15_ivars_p(al_tail(es));
  } else {
    return false;
  }
}

/// Validates the patterns of an impl record: linear (each variable once), every variable declared, anchored (some
/// concrete or constructor position whenever the impl declares variables).
[[nodiscard]] bool xal_t15_pats_p(auto ps, XalStrlist ivs, XalStrset seen, auto anchored) {
  if (al_is_null(ps)) {
    return (al_truthy(anchored) || al_is_null(ivs));
  } else if (!al_is_pair(ps)) {
    return false;
  } else if (xal_t15_str_p(al_head(ps))) {
    return xal_t15_pats_p(al_tail(ps), ivs, seen, true);
  } else if (al_is_sym(al_head(ps)) && (!al_is_null(al_head(ps)))) {
    const auto v = al_string_downcase(al_str(al_head(ps)));
    return (xal_t15_member_p(v, ivs) &&
      (!(al_has(seen, v))) &&
      xal_t15_pats_p(al_tail(ps), ivs, al_put(seen, v, true), anchored));
  } else if (al_is_pair(al_head(ps)) &&
    al_truthy(xal_xif_proper_list_p(al_head(ps))) &&
    al_is_sym(al_head(al_head(ps))) &&
    al_is_pair(al_tail(al_head(ps)))) {
    const auto r = xal_t15_ctor_vars(al_tail(al_head(ps)), ivs, seen);
    return ((!al_is_null(r)) && xal_t15_pats_p(al_tail(ps), ivs, al_tail(r), true));
  } else {
    return false;
  }
}

/// Adds the distinct declared variables of one constructor pattern to `seen`, or nil when one is not a fresh
/// declared variable.
[[nodiscard]] AlVal xal_t15_ctor_vars(auto vs, XalStrlist ivs, XalStrset seen) {
  if (al_is_null(vs)) {
    return al_cons(true, seen);
  } else if (!(al_is_sym(al_head(vs)) && (!al_is_null(al_head(vs))))) {
    return nullptr;
  } else {
    const auto v = al_string_downcase(al_str(al_head(vs)));
    if (al_has(seen, v) || (!(xal_t15_member_p(v, ivs)))) {
      return nullptr;
    } else {
      return xal_t15_ctor_vars(al_tail(vs), ivs, al_put(seen, v, true));
    }
  }
}

/// Tests whether a string is in a list.
[[nodiscard]] bool xal_t15_member_p(std::string s, XalStrlist xs) {
  if (al_is_null(xs)) {
    return false;
  } else if (al_equal(s, al_head(xs))) {
    return true;
  } else {
    return xal_t15_member_p(s, al_tail(xs));
  }
}

/// Validates the binding slot `(("<assoc>" <type>) ...)`.
[[nodiscard]] bool xal_t15_binds_p(auto bs) {
  if (al_is_null(bs)) {
    return true;
  } else if (!al_is_pair(bs)) {
    return false;
  } else {
    const auto b = al_head(bs);
    return (al_is_pair(b) &&
      al_truthy(xal_xif_proper_list_p(b)) &&
      (xal_list_len(b) == int64_t{2}) &&
      xal_t15_str_p(al_head(b)) &&
      (!(al_is_null(al_nth(int64_t{1}, b)))) &&
      xal_t15_binds_p(al_tail(bs)));
  }
}

/// Validates a parsed `__xa_impl_meta2` record (mirrors `xa-trmp-valid-impl2-p` in the compiler; length 6 or 7).
[[nodiscard]] bool xal_t15_impl2_p(auto f) {
  const auto n = xal_list_len(f);
  return (((n == int64_t{6}) || (n == int64_t{7})) &&
    xal_t15_name_p(al_nth(int64_t{1}, f)) &&
    al_is_pair(al_nth(int64_t{2}, f)) &&
    al_truthy(xal_xif_proper_list_p(al_nth(int64_t{2}, f))) &&
    al_truthy(xal_xif_proper_list_p(al_nth(int64_t{4}, f))) &&
    xal_t15_ivars_p(al_nth(int64_t{4}, f)) &&
    al_truthy([&]() -> AlVal {
      const auto ivs = xal_t15_ivar_names(al_nth(int64_t{4}, f), nullptr);
      return al_and(
        xal_t15_pats_p(al_nth(int64_t{2}, f), ivs, AlMap{}, nullptr),
        [&]() -> AlVal {
          return al_and(
            xal_t15_ivars_used_p(ivs, al_nth(int64_t{2}, f)),
            [&]() -> AlVal {
              return al_and(
                xal_xif_proper_list_p(al_nth(int64_t{3}, f)),
                [&]() -> AlVal {
                  return al_and(
                    xal_xif_impl_methods_p(al_nth(int64_t{3}, f)),
                    [&]() -> AlVal {
                      return al_and(
                        xal_xif_proper_list_p(al_nth(int64_t{5}, f)),
                        [&]() -> AlVal {
                          return al_and(
                            xal_t15_binds_p(al_nth(int64_t{5}, f)),
                            [&]() -> AlVal {
                              return al_or(
                                (n == int64_t{6}),
                                [&]() -> AlVal {
                                  return xal_t18_impl_eff_p(al_nth(int64_t{6}, f), ivs);
                                }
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
    }()));
}

/// `xal-xif-valid-meta-p` arm for Wave-T15/T18/T21 heads: meta2 records, newtype metadata, and the feature marker.
[[nodiscard]] bool xal_xif_valid_meta2_p(std::string h, std::string m, auto f) {
  if (al_equal(h, "__xa_trait_meta2")) {
    return (al_string_eq_at(m, int64_t{0}, "(__xa_trait_meta2 ") && xal_t15_trait2_p(f));
  } else if (al_equal(h, "__xa_impl_meta2")) {
    return (al_string_eq_at(m, int64_t{0}, "(__xa_impl_meta2 ") && xal_t15_impl2_p(f));
  } else if (al_equal(h, "__xa_newtype_meta")) {
    return al_truthy(xal_t21a_meta_p(m, f));
  } else if (al_equal(h, "__xa_xif_feat")) {
    return al_truthy(xal_t18_feat_marker_p(m));
  } else {
    return false;
  }
}

/// Member names (`(name . trait)`) one meta2 trait record declares: its methods and its associated types, which
/// share one program-wide namespace, so a collision across units is caught like a method collision.
[[nodiscard]] std::vector<AlVal> xal_t15_trait2_members(auto f, std::vector<AlVal> acc) {
  const auto n = al_if(al_is_pair(f), [&]() { return xal_list_len(f); }, [&]() { return int64_t{0}; });
  if (((n == int64_t{8}) || (n == int64_t{9})) && al_is_str(al_nth(int64_t{1}, f))) {
    return xal_t15_assoc_names(
      al_nth(int64_t{6}, f),
      al_nth(int64_t{1}, f),
      xal_t15_assoc_names(al_nth(int64_t{4}, f), al_nth(int64_t{1}, f), acc)
    );
  } else {
    return acc;
  }
}

/// Pairs each associated type name of a record with its trait.
[[nodiscard]] std::vector<AlVal> xal_t15_assoc_names(auto as, std::string tname, std::vector<AlVal> acc) {
  if (!al_is_pair(as)) {
    return acc;
  } else {
    return xal_t15_assoc_names(
      al_tail(as),
      tname,
      al_if((al_is_pair(al_head(as)) && al_is_str(al_head(al_head(as)))), [&]() { return al_cons(al_cons(al_head(al_head(as)), tname), acc); }, [&]() { return acc; })
    );
  }
}

/// One impl target of a unit: `(vec trait patterns display unit-index)`, or nil for a record that names none.
/// A Wave-T11 record contributes its single type (concrete) or constructor (a constructor pattern).
[[nodiscard]] AlVal xal_t15_impl_target(std::string m, int64_t idx) {
  const auto h = xal_t15_meta_head(m);
  const auto r = al_if((al_equal(h, "__xa_impl_meta") || al_equal(h, "__xa_impl_meta2")), [&]() { return al_try_parse_lisp(m); }, [&]() { return nullptr; });
  const auto f = al_if((al_truthy(r) && al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_pair(al_at_c<1>(r))), [&]() { return al_head(al_at_c<1>(r)); }, [&]() { return nullptr; });
  if (!(al_is_pair(f) && (xal_list_len(f) >= int64_t{3}) && al_is_str(al_nth(int64_t{1}, f)))) {
    return nullptr;
  } else if (al_equal(h, "__xa_impl_meta2")) {
    return std::vector<AlVal>{
      al_nth(int64_t{1}, f),
      al_nth(int64_t{2}, f),
      xal_t15_pats_show(al_nth(int64_t{2}, f), nullptr),
      idx,
    };
  } else if (!(al_is_str(al_nth(int64_t{2}, f)))) {
    return nullptr;
  } else if (xal_list_len(f) == int64_t{5}) {
    return std::vector<AlVal>{
      al_nth(int64_t{1}, f),
      al_list(al_list(al_sym(al_nth(int64_t{2}, f)), al_sym("__xal_any"))),
      al_cat("(", al_nth(int64_t{2}, f), " ...)"),
      idx,
    };
  } else {
    return std::vector<AlVal>{
      al_nth(int64_t{1}, f),
      al_list(al_nth(int64_t{2}, f)),
      al_nth(int64_t{2}, f),
      idx,
    };
  }
}

/// Display of a published pattern tuple in diagnostics, `(i64 str)` / `((pair a b) str)`.
[[nodiscard]] std::string xal_t15_pats_show(auto ps, XalStrlist acc) {
  if (!al_is_pair(ps)) {
    return al_cat("(", al_string_join(al_reverse(acc), " "), ")");
  } else {
    return xal_t15_pats_show(
      al_tail(ps),
      al_cons(al_if(al_is_str(al_head(ps)), [&]() { return al_head(ps); }, [&]() { return al_format_sexp(al_head(ps)); }), acc)
    );
  }
}

/// Tests whether two published patterns unify: a variable symbol with anything, two key strings iff equal, two
/// constructor patterns iff their heads (and, when known, arities) agree; a key string never unifies with a
/// constructor pattern (a concrete impl target is a named type).
[[nodiscard]] bool xal_t15_pat_unify_p(auto p, auto q) {
  if (al_is_sym(p) || al_is_sym(q)) {
    return true;
  } else if (al_is_str(p) && al_is_str(q)) {
    return al_equal(p, q);
  } else if (al_is_pair(p) && al_is_pair(q)) {
    return (al_equal(al_string_downcase(al_str(al_head(p))), al_string_downcase(al_str(al_head(q)))) &&
      (al_eq(xal_t15_nth1(p), al_sym("__xal_any")) ||
        al_eq(xal_t15_nth1(q), al_sym("__xal_any")) ||
        (xal_list_len(p) == xal_list_len(q))));
  } else {
    return false;
  }
}

/// Second element of a list, or nil.
[[nodiscard]] AlVal xal_t15_nth1(auto x) {
  if (al_is_pair(x) && al_is_pair(al_tail(x))) {
    return al_head(al_tail(x));
  } else {
    return nullptr;
  }
}

/// Tests whether two pattern tuples overlap position-wise.
[[nodiscard]] bool xal_t15_overlap_p(auto ps, auto qs) {
  if (al_is_null(ps) && al_is_null(qs)) {
    return true;
  } else if ((!al_is_pair(ps)) || (!al_is_pair(qs))) {
    return false;
  } else if (xal_t15_pat_unify_p(al_head(ps), al_head(qs))) {
    return xal_t15_overlap_p(al_tail(ps), al_tail(qs));
  } else {
    return false;
  }
}

/// Compares one target against every earlier target of the same trait from a different unit.
[[nodiscard]] AlVal xal_t15_overlap_one(auto tg, std::vector<AlVal> prev, XalStrlist paths) {
  if (al_list_empty(prev)) {
    return nullptr;
  } else if (al_equal(al_at_c<0>(tg), al_at_c<0>(al_head(prev))) &&
    (!(al_at_c<3>(tg) == al_at_c<3>(al_head(prev)))) &&
    xal_t15_overlap_p(al_at_c<1>(tg), al_at_c<1>(al_head(prev)))) {
    return al_cat("Link error: overlapping impls of trait ", al_at_c<0>(tg), ": ", al_at_c<2>(al_head(prev)), " in ", al_nth(al_at_c<3>(al_head(prev)), paths), " and ", al_at_c<2>(tg), " in ", al_nth(al_at_c<3>(tg), paths));
  } else {
    return xal_t15_overlap_one(tg, al_tail(prev), paths);
  }
}

/// Walks every impl record of one unit against the targets collected so far; returns `(error . targets)`.
[[nodiscard]] AlVal xal_t15_overlap_unit(XalStrlist ms, int64_t idx, std::vector<AlVal> prev, XalStrlist paths) {
  if (al_is_null(ms)) {
    return al_cons(nullptr, prev);
  } else {
    const auto tg = xal_t15_impl_target(al_head(ms), idx);
    if (al_is_null(tg)) {
      return xal_t15_overlap_unit(al_tail(ms), idx, prev, paths);
    } else {
      const auto e = xal_t15_overlap_one(tg, prev, paths);
      if (al_truthy(e)) {
        return al_cons(e, prev);
      } else {
        return xal_t15_overlap_unit(al_tail(ms), idx, al_cons(tg, prev), paths);
      }
    }
  }
}

/// Manifest-wide coherence: applies the overlap test to every pair of impl records of one trait published by
/// different units (concrete vs concrete, concrete vs pattern, pattern vs pattern). Returns an error string or nil.
[[nodiscard]] AlVal xal_t15_overlap_check(int64_t i, int64_t n, XalIdxvecmap imap, XalStrlist paths, std::vector<AlVal> prev) {
  if (i >= n) {
    return nullptr;
  } else {
    const auto r = xal_t15_overlap_unit(al_at_c<1>(al_get(imap, i)), i, prev, paths);
    if (al_truthy(al_head(r))) {
      return al_head(r);
    } else {
      return xal_t15_overlap_check(al_fx_add(i, int64_t{1}), n, imap, paths, al_tail(r));
    }
  }
}

/// Wave-T15 linker checks: well-formed meta2 records and the feature marker accepted, malformed ones (wrong slot
/// counts, a non-linear or unanchored pattern, an out-of-range supertrait index, an undeclared variable, a bad
/// binding, a capitalized head) rejected; exact head matching; associated types counted as trait members; and the
/// manifest-wide overlap pass rejecting concrete vs pattern and pattern vs pattern overlaps across units only.
[[nodiscard]] std::optional<std::string> xal_run_self_test_t15() {
  const auto tr2 = "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\" \"b\") ((\"convert\" ((\"x\" a)) b nil nil)) () () ())";
  const auto seq2 = "(__xa_trait_meta2 \"seq\" \"Seq\" (\"c\") ((\"seq-len\" ((\"xs\" c)) i64 nil nil)) () ((\"elem\" (\"show\"))) (\"seq-len\"))";
  const auto im2 = "(__xa_impl_meta2 \"convert\" (\"i64\" \"str\") ((\"convert\" \"__xat_impl_convert_i64__str_convert\")) () ())";
  const auto pm2 = "(__xa_impl_meta2 \"convert\" ((pair a b) \"str\") ((\"convert\" \"__xat_bimpl_convert_pair__str_convert\")) ((\"a\" \"show\") (\"b\")) ())";
  const auto bl2 = "(__xa_impl_meta2 \"convert\" (a \"str\") () ((\"a\")) ())";
  const auto sb2 = "(__xa_impl_meta2 \"seq\" ((list a)) () ((\"a\")) ((\"elem\" a)))";
  const auto bad = al_list(
    "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\" \"b\") ((\"convert\" ((\"x\" a)) b nil nil)) ((\"s\" 2)) () ())",
    "(__xa_trait_meta2 \"convert\" \"Convert\" () ((\"convert\" ((\"x\" a)) b nil nil)) () () ())",
    "(__xa_trait_meta2 \"convert\" \"Convert\" (\"a\") ((\"convert\" ((\"x\" a)) b nil)) () () ())",
    "(__xa_impl_meta2 \"convert\" ((pair a a) \"str\") () ((\"a\")) ())",
    "(__xa_impl_meta2 \"convert\" (a b) () ((\"a\") (\"b\")) ())",
    "(__xa_impl_meta2 \"convert\" (z \"str\") () ((\"a\")) ())",
    "(__xa_impl_meta2 \"seq\" ((list a)) () ((\"a\")) ((\"elem\")))",
    "(__XA_IMPL_META2 \"convert\" (\"i64\" \"str\") () () ())",
    "(__xa_xif_feat \"t16\")"
  );
  const auto paths = al_list("a.xao", "b.xao", "c.xao");
  const auto imap = al_put(al_put(al_put(AlMap{}, int64_t{0}, std::vector<AlVal>{nullptr, al_list(tr2, pm2)}), int64_t{1}, std::vector<AlVal>{nullptr, al_list(im2)}), int64_t{2}, std::vector<AlVal>{nullptr, al_list(bl2)});
  if (!(al_truthy(xal_xif_valid_meta_p(tr2)) &&
    al_truthy(xal_xif_valid_meta_p(seq2)) &&
    al_truthy(xal_xif_valid_meta_p(im2)) &&
    al_truthy(xal_xif_valid_meta_p(pm2)) &&
    al_truthy(xal_xif_valid_meta_p(bl2)) &&
    al_truthy(xal_xif_valid_meta_p(sb2)) &&
    al_truthy(xal_xif_valid_meta_p("(__xa_xif_feat \"t15\")")))) {
    return "Self-test failed: XIF1 rejected a well-formed Wave-T15 meta2 record or the feature marker";
  } else if (al_truthy(xal_st_any_valid_meta_p(bad))) {
    return "Self-test failed: XIF1 accepted a malformed Wave-T15 meta2 record";
  } else if (!(al_equal(xal_t15_meta_head(im2), "__xa_impl_meta2") &&
    al_equal(xal_t15_meta_head("(__xa_impl_meta \"ord\" \"i64\" ())"), "__xa_impl_meta") &&
    al_is_null(xal_xif_meta_dup_key(im2)))) {
    return "Self-test failed: Wave-T15 exact head matching";
  } else if (!(al_equal(xal_xif_trait_methods_of(al_list(seq2), nullptr), al_list(al_cons("elem", "seq"), al_cons("seq-len", "seq"))))) {
    return "Self-test failed: associated types are not counted as trait members";
  } else if (!(al_truthy(xal_st_has_p(
    xal_t15_overlap_check(int64_t{0}, int64_t{3}, imap, paths, {}),
    "overlapping impls of trait convert: (i64 str) in b.xao"
  )))) {
    return "Self-test failed: a concrete impl overlapping a parameterized impl of another unit was accepted";
  } else if (!(al_truthy(xal_st_has_p(
    xal_t15_overlap_check(
      int64_t{0},
      int64_t{3},
      al_put(imap, int64_t{1}, std::vector<AlVal>{nullptr, nullptr}),
      paths,
      {}
    ),
    "in c.xao"
  )))) {
    return "Self-test failed: two parameterized impls overlapping across units were accepted";
  } else if (!(al_is_null(xal_t15_overlap_check(int64_t{0}, int64_t{1}, imap, paths, {})))) {
    return "Self-test failed: impls of one unit were reported by the manifest-wide overlap pass";
  } else if (!(xal_t15_where_p(
    al_list(
      al_list(al_sym("seq"), al_sym("c")),
      al_list(
        al_sym("="),
        al_list(al_sym("elem"), al_sym("c")),
        al_list(al_sym("f64-vec"), int64_t{4})
      )
    )
  ))) {
    return "Self-test failed: XIF1 rejected a length-indexed vector type in a :where constraint";
  } else if (xal_t15_where_p(
      al_list(
        al_list(
          al_sym("="),
          al_list(al_sym("elem"), al_sym("c")),
          al_list(al_sym("f64-vec"), int64_t{-1})
        )
      )
    ) ||
    xal_t15_where_p(
      al_list(
        al_list(
          al_sym("="),
          al_list(al_sym("elem"), al_sym("c")),
          al_list(al_sym("f64-vec"), 1.5)
        )
      )
    )) {
    return "Self-test failed: XIF1 accepted a negative or floating-point literal in a :where constraint";
  } else {
    return std::nullopt;
  }
}

/// A `:where` constraint tail of a published template header (Wave-T15): at least one constraint, each a proper
/// list `(Trait T ...)` or `(= (Assoc T ...) T)` of type expressions (mirrors `xa-trmp-tgx-where-p`).
[[nodiscard]] bool xal_t15_where_p(auto cs) {
  return (al_is_pair(cs) && xal_t15_cons_p(cs));
}

/// Each constraint of a `:where` tail.
[[nodiscard]] bool xal_t15_cons_p(auto cs) {
  if (al_is_null(cs)) {
    return true;
  } else if (al_is_pair(cs) &&
    al_is_pair(al_head(cs)) &&
    al_truthy(xal_xif_proper_list_p(al_head(cs))) &&
    al_is_sym(al_head(al_head(cs))) &&
    (!al_is_null(al_head(al_head(cs)))) &&
    al_is_pair(al_tail(al_head(cs))) &&
    xal_t15_tyx_p(al_list(al_tail(al_head(cs))))) {
    return xal_t15_cons_p(al_tail(cs));
  } else {
    return false;
  }
}

/// Explicit-stack test that a list of type expressions holds only symbols, non-negative integers and proper lists
/// (accepting length-indexed vector counts such as `(f64-vec 4)` in `:where` constraints).
[[nodiscard]] bool xal_t15_tyx_p(auto stk) {
  if (al_is_null(stk)) {
    return true;
  } else if (al_is_null(al_head(stk))) {
    return xal_t15_tyx_p(al_tail(stk));
  } else if (al_is_sym(al_head(stk))) {
    return xal_t15_tyx_p(al_tail(stk));
  } else if (al_is_int(al_head(stk)) && (!al_is_f64(al_head(stk))) && (al_head(stk) >= int64_t{0})) {
    return xal_t15_tyx_p(al_tail(stk));
  } else if (al_is_pair(al_head(stk)) && al_truthy(xal_xif_proper_list_p(al_head(stk)))) {
    return xal_t15_tyx_p(xal_t15_app(al_head(stk), al_tail(stk)));
  } else {
    return false;
  }
}

/// `xs` followed by `ys`.
[[nodiscard]] AlVal xal_t15_app(auto xs, auto ys) {
  if (al_is_null(xs)) {
    return ys;
  } else {
    return xal_t15_app_rev(al_reverse(xs), ys);
  }
}

/// Prepends the reversed list `rx` onto `ys`.
[[nodiscard]] AlVal xal_t15_app_rev(auto rx, auto ys) {
  if (al_is_null(rx)) {
    return ys;
  } else {
    return xal_t15_app_rev(al_tail(rx), al_cons(al_head(rx), ys));
  }
}

