// [Alien pure view (cpp) | 73 fns, 0 structs | 0 effectful]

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
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}

[[nodiscard]] AlVal xa_gtyp_chk_fn_eff_val(auto hn, auto ft, auto state, auto subst);
[[nodiscard]] AlVal xa_gtyp_eval_ho_bi_core(auto hn, auto argc, auto args_orig, auto arg_vals, auto env, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_ho_het_chk(auto hn, auto tc, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_erase_uvset_cont(auto val, auto uvset, auto kstk);
[[nodiscard]] AlVal xa_gtyp_occ_unknown(auto pts, auto stk);
[[nodiscard]] AlVal xa_gtyp_tmap_merge(auto ks, auto src, auto dst);
[[nodiscard]] AlVal xa_gtyp_flags_clear(auto cands, auto grtbl);
[[nodiscard]] AlVal xa_gtyp_flag_cands_idx(auto names, auto funs, auto st0, auto gidx, auto grtbl, auto decl, auto acc);
[[nodiscard]] AlVal xa_gtyp_call_ret_bot(auto qs, auto tmap);
[[nodiscard]] AlVal xa_gtyp_call_ret_pres(auto qs, auto iptypes, auto arg_vals, auto subst, auto tmap);
[[nodiscard]] AlVal xa_gtyp_apply_call_val(auto hn, auto args_orig, auto arg_vals0, auto env, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_apcv_sys_head_p(auto hn, auto arg_vals, auto env, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_apply_call_val_sys(auto hn, auto args_orig, auto arg_vals, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_apcv_user(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto argc, auto ghit, auto curfn, auto ft2, auto st0, auto isinf);
[[nodiscard]] AlVal xa_gtyp_apcv_mono(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto argc, auto grhit, auto curfn, auto ft2, auto st0, auto isinf, auto mono);
[[nodiscard]] AlVal xa_gtyp_apcv_plain(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto argc, auto grhit, auto curfn, auto ft2, auto st0, auto isinf);
[[nodiscard]] AlVal xa_gtyp_apcv_gen(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto argc, auto ghit, auto grhit, auto curfn, auto ft2, auto st0, auto isinf, auto grtbl);
[[nodiscard]] AlVal xa_gtyp_apcv_gen_check(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto argc, auto rawps, auto rawret, auto fhit, auto fneff, auto tmap1, auto iptypes0, auto iptypes, auto la, auto grhit, auto curfn, auto ft2, auto st0, auto isinf, auto grtbl);
[[nodiscard]] AlVal xa_gtyp_apcv_bi(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto argc);
[[nodiscard]] AlVal xa_gtyp_apcv_fast_bi(auto hn, auto argc, auto arg_vals, auto state);
[[nodiscard]] AlVal xa_gtyp_apcv_bi_slow(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto argc);
[[nodiscard]] AlVal xa_gtyp_never_nil_all_p(auto ms);
[[nodiscard]] AlVal xa_gtyp_join_cond_arms(auto arms, auto tacc, auto exhaustive, auto env, auto kstk, auto state, auto dyn);
[[nodiscard]] AlVal xa_gtyp_last_elt(auto xs);
[[nodiscard]] AlVal xa_gtyp_push_clause_tails(auto cls, auto rem);
[[nodiscard]] AlVal xa_gtyp_try_atom_val(auto e, auto lex);

/// Higher-order builtin typing (`xa-gtyp-eval-ho-bi-core`) after `apply` through an unknown or bare `fn` callee checks
/// its arguments as `any` parameters would (`xa-gtyp-chk-apply-unk-callee`); returns `nil` if unhandled.
[[nodiscard]] AlVal xa_gtyp_eval_ho_bi(auto hn, auto argc, auto args_orig, auto arg_vals, auto env, auto state, auto dyn) {
  return xa_gtyp_eval_ho_bi_core(
    hn,
    argc,
    args_orig,
    arg_vals,
    env,
    state,
    xa_gtyp_chk_apply_unk_callee(hn, arg_vals, args_orig, env, state, dyn)
  );
}

/// Checks that every callable member of `ft` (a single `fn` or a union of functions) has an effect allowed in `state`.
// local
[[nodiscard]] AlVal xa_gtyp_chk_fn_eff_list(auto hn, auto ms, auto state, auto subst) {
  if (al_is_null(ms)) {
    return true;
  } else {
    [[maybe_unused]] const auto _ok = xa_gtyp_chk_fn_eff_val(hn, al_head(ms), state, subst);
    return xa_gtyp_chk_fn_eff_list(hn, al_tail(ms), state, subst);
  }
}

/// Checks that `ft` (a function type or closed union containing function types) only uses effects allowed in `state`.
// local
[[nodiscard]] AlVal xa_gtyp_chk_fn_eff_val(auto hn, auto ft, auto state, auto subst) {
  const auto d = xa_gtyp_deref(ft, subst);
  if (al_is_pair(d) && al_equal(al_head(d), "fn")) {
    return xa_gtyp_chk_call_eff_allowed(hn, xa_gtyp_fn_eff(d), state);
  } else if (al_truthy(xa_gtyp_or_p(d))) {
    return xa_gtyp_chk_fn_eff_list(hn, al_nth(int64_t{1}, d), state, subst);
  } else {
    return true;
  }
}

/// Type-checks `(map-fold fn init m)`: unifies `m`'s key/value types into `fn`'s `(acc k v)` parameters,
/// enforces callback effect bounds and `--strict-types` pid/record soundness, checks the second fold step with
/// `fn`'s return type, and joins `init` with it via `xa-gtyp-strict-fold-acc-join`.
// local
[[nodiscard]] AlVal xa_gtyp_apply_map_fold(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn) {
  const auto gid = al_tail(dyn);
  const auto uk = al_list("uv", gid);
  const auto uv = al_list("uv", (gid + int64_t{1}));
  const auto uacc = al_list("uv", (gid + int64_t{2}));
  const auto uret = al_list("uv", (gid + int64_t{3}));
  const auto fexp = al_list("fn", al_list(uacc, uk, uv), uret);
  const auto dyn0 = al_cons(al_head(dyn), (gid + int64_t{4}));
  const auto tm = xa_gtyp_vn_unindex(xa_gtyp_deref(al_nth(int64_t{2}, arg_vals), al_head(dyn0)));
  const auto is_gmap = (al_is_pair(tm) &&
    (al_equal(al_head(tm), "g") || al_equal(al_head(tm), "m")) &&
    al_equal(al_nth(int64_t{1}, tm), "map"));
  const auto is_rec = xa_gtrec_term_p(tm);
  const auto is_unk_m = (al_is_null(tm) || al_equal(tm, "map") || (al_is_pair(tm) && al_equal(al_head(tm), "uv")));
  const auto dyn1 = [&]() -> AlVal {
    if (al_truthy(is_rec)) {
      const auto fv = xa_gtrec_flat(tm, al_head(dyn0));
      const auto rr = xa_gtyp_rec_val_type(tm, dyn0, al_at_c<10>(state));
      const auto rv = al_head(rr);
      const auto rdyn = al_tail(rr);
      if ((al_eq(rv, al_sym("open")) || al_eq(rv, al_sym("het"))) &&
        al_truthy(xa_gtrec_neg_claim_p(xa_gtrec_f_fields(fv), al_head(rdyn)))) {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), ": map-fold cannot widen a record whose fields make a negative effect claim to any"))));
      } else if (al_eq(rv, al_sym("open"))) {
        if (al_truthy(al_at_c<10>(state))) {
          throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), ": map-fold on an open record leaves extra keys untyped under --strict-types"))));
        } else {
          return al_cons(xa_gtyp_absorb_unk_deep(uv, xa_avl_put(xa_gtyp_uv_key(gid), "sym", al_head(rdyn))), al_tail(rdyn));
        }
      } else if (al_eq(rv, al_sym("empty"))) {
        return al_cons(xa_avl_put(xa_gtyp_uv_key(gid), "sym", al_head(rdyn)), al_tail(rdyn));
      } else if (al_eq(rv, al_sym("het"))) {
        return al_cons(xa_gtyp_absorb_unk_deep(uv, xa_avl_put(xa_gtyp_uv_key(gid), "sym", al_head(rdyn))), al_tail(rdyn));
      } else {
        return al_cons(xa_avl_put(
          xa_gtyp_uv_key((gid + int64_t{1})),
          rv,
          xa_avl_put(xa_gtyp_uv_key(gid), "sym", al_head(rdyn))
        ), al_tail(rdyn));
      }
    } else if (al_truthy(is_unk_m)) {
      return al_cons(xa_gtyp_absorb_unk_deep(uv, xa_gtyp_absorb_unk_deep(uk, al_head(dyn0))), al_tail(dyn0));
    } else if (al_truthy(is_gmap) || al_equal(tm, "__err__")) {
      return dyn0;
    } else {
      throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to map-fold expected map, got ", xa_gtyp_fmt_eval(tm, al_head(dyn0), nullptr))))));
    }
  }();
  const auto mexp = al_if(al_truthy(is_gmap), [&]() { return al_list("g", "map", al_list(uk, uv)); }, [&]() { return nullptr; });
  const auto exps = al_list(fexp, uacc, mexp);
  const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, exps, state, dyn1);
  [[maybe_unused]] const auto _pe = xa_gtyp_strict_pid_chk_erasure(hn, arg_vals, exps, state, dyn2);
  [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, exps, state, dyn2);
  const auto dyn3 = xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, exps, env, state, dyn2);
  const auto ft = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn3));
  [[maybe_unused]] const auto _efok = xa_gtyp_chk_fn_eff_val(hn, ft, state, al_head(dyn3));
  const auto tinit = xa_gtyp_own_uv_or_nil(
    xa_gtyp_resolve_eval(uacc, al_head(dyn3), nullptr),
    (gid + int64_t{2})
  );
  const auto tret = xa_gtyp_own_uv_or_nil(
    xa_gtyp_resolve_eval(uret, al_head(dyn3), nullptr),
    (gid + int64_t{3})
  );
  const auto dyn4 = [&]() -> AlVal {
    if ((!al_is_null(tret)) && (!(al_equal(tret, "__err__")))) {
      const auto gid4 = al_tail(dyn3);
      const auto uret2 = al_list("uv", gid4);
      const auto rk = xa_gtyp_resolve_eval(uk, al_head(dyn3), nullptr);
      const auto rv = xa_gtyp_resolve_eval(uv, al_head(dyn3), nullptr);
      const auto fexp2 = al_list("fn", al_list(tret, rk, rv), uret2);
      const auto f0 = al_nth(int64_t{0}, args_orig);
      const auto dyn4a = al_cons(al_head(dyn3), (gid4 + int64_t{1}));
      if (al_is_pair(f0) && al_is_sym(al_head(f0)) && al_equal(al_str(al_head(f0)), "lambda")) {
        return xa_gtyp_refine_lambda_args(
          hn,
          al_list(f0),
          al_list(al_nth(int64_t{0}, arg_vals)),
          al_list(fexp2),
          env,
          state,
          dyn4a
        );
      } else {
        return xa_gtyp_chk_arg_pairs(
          hn,
          al_list(al_nth(int64_t{0}, arg_vals)),
          al_list(fexp2),
          state,
          dyn4a
        );
      }
    } else {
      return dyn3;
    }
  }();
  return xa_gtyp_strict_fold_acc_join(tinit, tret, dyn4, al_at_c<10>(state));
}

/// Type inference and checking for higher-order builtins (`funcall`, `apply`, `spawn`, `xa-try`, `pmap-vec`, `pmap`,
/// `pfold`, `map-fold`); returns `nil` if unhandled. `apply` and `spawn` route through `xa-gtyp-eval-apply-like` in
/// every mode, so a spawned function's claiming parameters (a refined newtype, an effect contract) are checked as a
/// direct call checks them; `xa-try` erases its thunk's result into the `any` slot of its `#(ok val)` vector, so the
/// thunk is checked as an `any` argument (`xa-gtyp-chk-any-args`).
[[nodiscard]] AlVal xa_gtyp_eval_ho_bi_core(auto hn, auto argc, auto args_orig, auto arg_vals, auto env, auto state, auto dyn) {
  if (al_equal(hn, "map-fold") && al_equal(argc, int64_t{3})) {
    return xa_gtyp_apply_map_fold(hn, args_orig, arg_vals, env, state, dyn);
  } else if (al_equal(hn, "funcall") && al_is_pair(arg_vals)) {
    [[maybe_unused]] const auto _sl0 = al_if(al_is_pair(args_orig), [&]() { return xa_gtyp_chk_strict_lam_args(al_list(al_head(args_orig)), nullptr, state, dyn); }, [&]() { return true; });
    return xa_gtyp_call_fn_type(
      "funcall",
      al_head(arg_vals),
      al_tail(arg_vals),
      al_if(al_is_pair(args_orig), [&]() { return al_tail(args_orig); }, [&]() { return nullptr; }),
      env,
      state,
      dyn
    );
  } else if (al_equal(hn, "apply") &&
    al_equal(argc, int64_t{2}) &&
    (!(al_is_null(xa_gtyp_apply_vec_elem(args_orig, arg_vals, env, state, al_head(dyn)))))) {
    return al_cons(al_list(
      "g",
      "vec",
      al_list(al_head(xa_gtyp_apply_vec_elem(args_orig, arg_vals, env, state, al_head(dyn))))
    ), dyn);
  } else if (al_equal(hn, "apply") && al_is_pair(arg_vals)) {
    return xa_gtyp_eval_apply_like("apply", args_orig, arg_vals, env, state, dyn);
  } else if (al_equal(hn, "spawn") && al_equal(argc, int64_t{2}) && al_is_pair(arg_vals)) {
    return xa_gtyp_eval_apply_like("spawn", args_orig, arg_vals, env, state, dyn);
  } else if (al_equal(hn, "xa-try") && al_equal(argc, int64_t{1})) {
    [[maybe_unused]] const auto _tk = xa_gtyp_chk_xatry_thunk(al_head(arg_vals), state, al_head(dyn));
    const auto dyn1 = xa_gtyp_chk_any_args(hn, arg_vals, state, dyn);
    return al_cons(xa_gtyp_xatry_ret(al_head(arg_vals), state, al_head(dyn1)), dyn1);
  } else if ((al_equal(hn, "pmap-vec") || al_equal(hn, "pmap")) && al_equal(argc, int64_t{2})) {
    const auto ctor = (al_equal(hn, "pmap-vec") ? "vec" : "list");
    const auto gid = al_tail(dyn);
    const auto ua = al_list("uv", gid);
    const auto ub = al_list("uv", (gid + int64_t{1}));
    const auto fexp = al_list("fn", al_list(ua), ub);
    const auto cexp = al_list("g", ctor, al_list(ua));
    const auto dyn1 = xa_gtyp_ho_het_chk(
      hn,
      al_nth(int64_t{1}, arg_vals),
      state,
      al_cons(al_head(dyn), (gid + int64_t{2}))
    );
    const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, al_list(fexp, cexp), state, dyn1);
    [[maybe_unused]] const auto _pe = xa_gtyp_strict_pid_chk_erasure(hn, arg_vals, al_list(fexp, cexp), state, dyn2);
    [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, al_list(fexp, cexp), state, dyn2);
    const auto dyn3 = xa_gtyp_refine_lambda_args(
      hn,
      args_orig,
      arg_vals,
      al_list(fexp, cexp),
      env,
      state,
      dyn2
    );
    [[maybe_unused]] const auto _wp = xa_gtyp_chk_worker_pure(hn, al_head(arg_vals), state, dyn3);
    const auto rb = xa_gtyp_resolve_eval(ub, al_head(dyn3), nullptr);
    if (al_is_null(rb) || al_is_null(xa_gtyp_own_uv_or_nil(rb, (gid + int64_t{1})))) {
      return al_cons(ctor, dyn3);
    } else {
      return al_cons(al_list("g", ctor, al_list(rb)), dyn3);
    }
  } else if (al_equal(hn, "pfold") && al_equal(argc, int64_t{4})) {
    const auto gid = al_tail(dyn);
    const auto ua = al_list("uv", gid);
    const auto ub = al_list("uv", (gid + int64_t{1}));
    const auto uacc = al_list("uv", (gid + int64_t{2}));
    const auto uret = al_list("uv", (gid + int64_t{3}));
    const auto fexp = al_list("fn", al_list(ua), ub);
    const auto cexp = al_list("fn", al_list(uacc, ub), uret);
    const auto dyn0 = xa_gtyp_ho_het_chk(
      hn,
      al_nth(int64_t{3}, arg_vals),
      state,
      al_cons(al_head(dyn), (gid + int64_t{4}))
    );
    const auto txs = xa_gtyp_vn_unindex(xa_gtyp_deref(al_nth(int64_t{3}, arg_vals), al_head(dyn0)));
    const auto dyn1 = [&]() -> AlVal {
      if (al_equal(txs, "i64-vec") || al_equal(txs, "i32-vec") || al_equal(txs, "u8-vec")) {
        return xa_gtyp_chk_arg_pairs(hn, al_list("i64"), al_list(ua), state, dyn0);
      } else if (al_equal(txs, "f64-vec") || al_equal(txs, "f32-vec")) {
        return xa_gtyp_chk_arg_pairs(hn, al_list("f64"), al_list(ua), state, dyn0);
      } else if (al_is_null(txs) || (al_is_pair(txs) && al_equal(al_head(txs), "uv"))) {
        return al_cons(xa_gtyp_absorb_unk_deep(ua, al_head(dyn0)), al_tail(dyn0));
      } else {
        return dyn0;
      }
    }();
    const auto xexp = [&]() -> AlVal {
      if (al_equal(txs, "vec") ||
        (al_is_pair(txs) && al_equal(al_head(txs), "h") && al_equal(al_nth(int64_t{1}, txs), "vec")) ||
        (al_is_pair(txs) &&
          al_equal(al_head(txs), "g") &&
          (al_equal(al_nth(int64_t{1}, txs), "vec") || al_equal(al_nth(int64_t{1}, txs), "tuple")))) {
        return al_list("g", "vec", al_list(ua));
      } else if (al_equal(txs, "list") ||
        al_equal(txs, "pair") ||
        al_equal(txs, "nil") ||
        (al_is_pair(txs) &&
          al_equal(al_head(txs), "h") &&
          al_equal(al_nth(int64_t{1}, txs), "list")) ||
        (al_is_pair(txs) &&
          al_equal(al_head(txs), "g") &&
          (al_equal(al_nth(int64_t{1}, txs), "list") || al_equal(al_nth(int64_t{1}, txs), "pair")))) {
        return al_list("g", "list", al_list(ua));
      } else if (al_truthy(xa_gtyp_packed_vec_str_p(txs)) ||
        al_is_null(txs) ||
        al_equal(txs, "__err__") ||
        (al_is_pair(txs) && al_equal(al_head(txs), "uv"))) {
        return nullptr;
      } else {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to pfold expected vec/list/packed-vec, got ", xa_gtyp_fmt_eval(txs, al_head(dyn1), nullptr))))));
      }
    }();
    const auto exps = al_list(fexp, cexp, uacc, xexp);
    const auto dyn2 = xa_gtyp_chk_arg_pairs(hn, arg_vals, exps, state, dyn1);
    [[maybe_unused]] const auto _pe = xa_gtyp_strict_pid_chk_erasure(hn, arg_vals, exps, state, dyn2);
    [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, exps, state, dyn2);
    const auto dyn3 = xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, exps, env, state, dyn2);
    [[maybe_unused]] const auto _wp = xa_gtyp_chk_workers_pure(
      hn,
      al_list(al_nth(int64_t{0}, arg_vals), al_nth(int64_t{1}, arg_vals)),
      state,
      dyn3
    );
    const auto tinit0 = xa_gtyp_resolve_eval(uacc, al_head(dyn3), nullptr);
    const auto tinit = xa_gtyp_own_uv_or_nil(tinit0, (gid + int64_t{2}));
    const auto tret0 = xa_gtyp_resolve_eval(uret, al_head(dyn3), nullptr);
    const auto tret = xa_gtyp_own_uv_or_nil(tret0, (gid + int64_t{3}));
    const auto dyn4 = [&]() -> AlVal {
      if ((!al_is_null(tret)) && (!(al_equal(tret, "__err__")))) {
        const auto gid4 = al_tail(dyn3);
        const auto uret2 = al_list("uv", gid4);
        const auto cexp2 = al_list("fn", al_list(tret, xa_gtyp_resolve_eval(ub, al_head(dyn3), nullptr)), uret2);
        const auto c0 = al_nth(int64_t{1}, args_orig);
        const auto dyn4a = al_cons(al_head(dyn3), (gid4 + int64_t{1}));
        if (al_is_pair(c0) && al_is_sym(al_head(c0)) && al_equal(al_str(al_head(c0)), "lambda")) {
          return xa_gtyp_refine_lambda_args(
            hn,
            al_list(c0),
            al_list(al_nth(int64_t{1}, arg_vals)),
            al_list(cexp2),
            env,
            state,
            dyn4a
          );
        } else {
          return xa_gtyp_chk_arg_pairs(
            hn,
            al_list(al_nth(int64_t{1}, arg_vals)),
            al_list(cexp2),
            state,
            dyn4a
          );
        }
      } else {
        return dyn3;
      }
    }();
    return xa_gtyp_strict_fold_acc_join(tinit, tret, dyn4, al_at_c<10>(state));
  } else {
    return nullptr;
  }
}

/// Refuses an element-less heterogeneous collection `tc` owing an effect obligation (slot 3), or outside
/// `--strict-types` (which keeps the elements opaque) a refined type parameter whose instance owes one, as the
/// collection of a higher-order builtin, whose callback would receive its elements as `any`
/// (`xa-gtyp-vecref-neg-chk`); returns `dyn`.
[[nodiscard]] AlVal xa_gtyp_ho_het_chk(auto hn, auto tc, auto state, auto dyn) {
  const auto d = xa_gtyp_deref(tc, al_head(dyn));
  if ((al_is_pair(d) && al_equal(al_head(d), "h") && al_is_null(xa_gtyp_het_elems(d))) ||
    (al_is_pair(d) && al_equal(al_head(d), "tp") && al_is_null(al_at_c<10>(state)))) {
    return al_tail(xa_gtyp_vecref_neg_chk(hn, d, nullptr, state, al_cons(nullptr, dyn)));
  } else {
    return dyn;
  }
}

/// Evaluates a call site in the generic typechecker and forwards its result to the same charged continuation.
[[nodiscard]] AlVal xa_gtyp_apply_call(auto hn, auto args_orig, auto arg_vals, auto env, auto kstk, auto state, auto dyn) {
  const auto res = xa_gtyp_apply_call_val(hn, args_orig, arg_vals, env, state, dyn);
  if (al_is_null(kstk) && al_is_null(al_at_c<8>(state))) {
    return res;
  } else {
    return xa_gtyp_cont(al_head(res), env, kstk, state, al_tail(res));
  }
}

/// Collects unification variable ids present in a call's instantiated parameter types `iptypes` into an AVL set.
[[nodiscard]] AlVal xa_gtyp_collect_uvs_loop(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(x)) {
      return xa_gtyp_collect_uvs_loop(rem, acc);
    } else if (al_equal(al_head(x), "uv")) {
      return xa_gtyp_collect_uvs_loop(rem, xa_avl_put(al_str(al_nth(int64_t{1}, x)), true, acc));
    } else {
      return xa_gtyp_collect_uvs_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), acc);
    }
  }
}

/// Replaces any unbound UV in `uvset` (introduced by an untyped `nil` call argument) with `nil` (`any`) in a resolved return type.
[[nodiscard]] AlVal xa_gtyp_erase_uvset_eval(auto t0, auto uvset, auto kstk) {
  if (!al_is_pair(t0)) {
    return xa_gtyp_erase_uvset_cont(t0, uvset, kstk);
  } else if (al_equal(al_head(t0), "uv")) {
    return xa_gtyp_erase_uvset_cont(
      al_if(al_truthy(xa_sb_has_p(al_str(al_nth(int64_t{1}, t0)), uvset)), [&]() { return nullptr; }, [&]() { return t0; }),
      uvset,
      kstk
    );
  } else if (al_equal(al_head(t0), "g") || al_equal(al_head(t0), "m")) {
    const auto as = al_nth(int64_t{2}, t0);
    if (al_is_null(as)) {
      return xa_gtyp_erase_uvset_cont(t0, uvset, kstk);
    } else {
      return xa_gtyp_erase_uvset_eval(
        al_head(as),
        uvset,
        al_cons(al_list(int64_t{0}, al_head(t0), al_nth(int64_t{1}, t0), nullptr, al_tail(as)), kstk)
      );
    }
  } else if (al_equal(al_head(t0), "fn")) {
    const auto ps = al_nth(int64_t{1}, t0);
    const auto rt = al_nth(int64_t{2}, t0);
    const auto ef = xa_gtyp_fn_eff(t0);
    if (al_is_null(ps)) {
      return xa_gtyp_erase_uvset_eval(rt, uvset, al_cons(al_list(int64_t{2}, nullptr, ef), kstk));
    } else {
      return xa_gtyp_erase_uvset_eval(
        al_head(ps),
        uvset,
        al_cons(al_list(int64_t{1}, nullptr, al_tail(ps), rt, ef), kstk)
      );
    }
  } else if (al_equal(al_head(t0), "values")) {
    const auto ts = al_nth(int64_t{1}, t0);
    if (al_is_null(ts)) {
      return xa_gtyp_erase_uvset_cont(t0, uvset, kstk);
    } else {
      return xa_gtyp_erase_uvset_eval(
        al_head(ts),
        uvset,
        al_cons(al_list(int64_t{5}, nullptr, al_tail(ts), xa_nth_safe(int64_t{2}, t0)), kstk)
      );
    }
  } else if (al_equal(al_head(t0), "?")) {
    return xa_gtyp_erase_uvset_eval(
      al_nth(int64_t{1}, t0),
      uvset,
      al_cons(al_list(int64_t{6}), kstk)
    );
  } else if (al_truthy(xa_gtyp_or_p(t0))) {
    const auto ms = al_nth(int64_t{1}, t0);
    return xa_gtyp_erase_uvset_eval(
      al_head(ms),
      uvset,
      al_cons(al_list(int64_t{9}, nullptr, al_tail(ms), xa_nth_safe(int64_t{2}, t0)), kstk)
    );
  } else if (al_equal(al_head(t0), "u")) {
    return xa_gtyp_erase_uvset_eval(
      al_nth(int64_t{1}, t0),
      uvset,
      al_cons(al_list(int64_t{3}, al_nth(int64_t{2}, t0)), kstk)
    );
  } else if (al_equal(al_head(t0), "vn")) {
    const auto len0 = al_if(al_truthy(xa_vlu_len_has_uv_in_p(al_nth(int64_t{3}, t0), uvset)), [&]() { return nullptr; }, [&]() { return al_nth(int64_t{3}, t0); });
    return xa_gtyp_erase_uvset_eval(
      al_nth(int64_t{2}, t0),
      uvset,
      al_cons(al_list(int64_t{10}, al_nth(int64_t{1}, t0), len0, xa_nth_safe(int64_t{4}, t0)), kstk)
    );
  } else {
    return xa_gtyp_erase_uvset_cont(t0, uvset, kstk);
  }
}

/// Continuation dispatcher for `xa-gtyp-erase-uvset-eval`.
[[nodiscard]] AlVal xa_gtyp_erase_uvset_cont(auto val, auto uvset, auto kstk) {
  if (al_is_null(kstk)) {
    return val;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_head(fr);
    if (al_equal(kind, int64_t{0})) {
      const auto ndone = al_cons(val, al_nth(int64_t{3}, fr));
      const auto rest = al_nth(int64_t{4}, fr);
      if (al_is_null(rest)) {
        return xa_gtyp_erase_uvset_cont(
          al_list(al_nth(int64_t{1}, fr), al_nth(int64_t{2}, fr), al_reverse(ndone)),
          uvset,
          rem
        );
      } else {
        return xa_gtyp_erase_uvset_eval(
          al_head(rest),
          uvset,
          al_cons(al_list(
            int64_t{0},
            al_nth(int64_t{1}, fr),
            al_nth(int64_t{2}, fr),
            ndone,
            al_tail(rest)
          ), rem)
        );
      }
    } else if (al_equal(kind, int64_t{1})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto rest = al_nth(int64_t{2}, fr);
      if (al_is_null(rest)) {
        return xa_gtyp_erase_uvset_eval(
          al_nth(int64_t{3}, fr),
          uvset,
          al_cons(al_list(int64_t{2}, al_reverse(ndone), al_nth(int64_t{4}, fr)), rem)
        );
      } else {
        return xa_gtyp_erase_uvset_eval(
          al_head(rest),
          uvset,
          al_cons(al_list(
            int64_t{1},
            ndone,
            al_tail(rest),
            al_nth(int64_t{3}, fr),
            al_nth(int64_t{4}, fr)
          ), rem)
        );
      }
    } else if (al_equal(kind, int64_t{2})) {
      return xa_gtyp_erase_uvset_cont(
        xa_gtyp_mk_fn(al_nth(int64_t{1}, fr), val, al_nth(int64_t{2}, fr)),
        uvset,
        rem
      );
    } else if (al_equal(kind, int64_t{3})) {
      return xa_gtyp_erase_uvset_eval(
        al_nth(int64_t{1}, fr),
        uvset,
        al_cons(al_list(int64_t{4}, val), rem)
      );
    } else if (al_equal(kind, int64_t{4})) {
      return xa_gtyp_erase_uvset_cont(al_list("u", al_nth(int64_t{1}, fr), val), uvset, rem);
    } else if (al_equal(kind, int64_t{5})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto rest = al_nth(int64_t{2}, fr);
      const auto expl = al_nth(int64_t{3}, fr);
      if (al_is_null(rest)) {
        return xa_gtyp_erase_uvset_cont(
          al_if(al_truthy(expl), [&]() { return al_list("values", al_reverse(ndone), true); }, [&]() { return al_list("values", al_reverse(ndone)); }),
          uvset,
          rem
        );
      } else {
        return xa_gtyp_erase_uvset_eval(
          al_head(rest),
          uvset,
          al_cons(al_list(int64_t{5}, ndone, al_tail(rest), expl), rem)
        );
      }
    } else if (al_equal(kind, int64_t{9})) {
      const auto ndone = al_cons(val, al_nth(int64_t{1}, fr));
      const auto rest = al_nth(int64_t{2}, fr);
      const auto inf = al_nth(int64_t{3}, fr);
      if (al_is_null(rest)) {
        return xa_gtyp_erase_uvset_cont(xa_gtyp_mk_or_k(al_reverse(ndone), inf), uvset, rem);
      } else {
        return xa_gtyp_erase_uvset_eval(
          al_head(rest),
          uvset,
          al_cons(al_list(int64_t{9}, ndone, al_tail(rest), inf), rem)
        );
      }
    } else if (al_equal(kind, int64_t{10})) {
      return xa_gtyp_erase_uvset_cont(
        [&]() -> AlVal {
          if (al_is_null(al_nth(int64_t{2}, fr))) {
            if (al_equal(al_nth(int64_t{1}, fr), "vec")) {
              return al_list("g", "vec", al_list(val));
            } else {
              return al_nth(int64_t{1}, fr);
            }
          } else {
            return xa_gtyp_mk_vn_k(
              al_nth(int64_t{1}, fr),
              val,
              al_nth(int64_t{2}, fr),
              al_nth(int64_t{3}, fr)
            );
          }
        }(),
        uvset,
        rem
      );
    } else {
      return xa_gtyp_erase_uvset_cont(xa_gtyp_mk_opt(val), uvset, rem);
    }
  }
}

/// Explicit-stack walk pairing an instantiated type `pt` with an actual type, classifying the occurrences of the
/// unification variable `uid` in `pt`: 0 none, 1 every occurrence meets bottom ("__err__"), 2 some may hold a value.
/// Occurrences under constructors other than `"g"` (functions, maps, unions, ...) conservatively count as values.
[[nodiscard]] AlVal xa_gtyp_occ_bot_loop(auto stk, auto uid, auto subst, auto st) {
  if (al_is_null(stk) || al_equal(st, int64_t{2})) {
    return st;
  } else {
    const auto pt = al_head(al_head(stk));
    const auto at = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    if (al_is_pair(pt) && al_equal(al_head(pt), "uv")) {
      if (al_equal(al_nth(int64_t{1}, pt), uid)) {
        return xa_gtyp_occ_bot_loop(
          rem,
          uid,
          subst,
          [&]() -> AlVal {
            if (al_equal(xa_gtyp_deref(at, subst), "__err__")) {
              if (al_equal(st, int64_t{0})) {
                return int64_t{1};
              } else {
                return st;
              }
            } else {
              return int64_t{2};
            }
          }()
        );
      } else {
        return xa_gtyp_occ_bot_loop(rem, uid, subst, st);
      }
    } else if (al_is_pair(pt) && al_equal(al_head(pt), "?")) {
      const auto d = xa_gtyp_deref(at, subst);
      if (al_equal(d, "__err__") || al_equal(d, "nil")) {
        return xa_gtyp_occ_bot_loop(
          al_cons(al_cons(al_nth(int64_t{1}, pt), "__err__"), rem),
          uid,
          subst,
          st
        );
      } else if (al_is_pair(d) && al_equal(al_head(d), "?")) {
        return xa_gtyp_occ_bot_loop(
          al_cons(al_cons(al_nth(int64_t{1}, pt), al_nth(int64_t{1}, d)), rem),
          uid,
          subst,
          st
        );
      } else {
        return xa_gtyp_occ_bot_loop(al_cons(al_cons(al_nth(int64_t{1}, pt), d), rem), uid, subst, st);
      }
    } else if (al_is_pair(pt) && al_equal(al_head(pt), "g")) {
      const auto d = xa_gtyp_deref(at, subst);
      const auto pargs = al_nth(int64_t{2}, pt);
      if (al_equal(d, "__err__")) {
        return xa_gtyp_occ_bot_loop(xa_gtyp_push_pairs(pargs, pargs, rem), uid, subst, st);
      } else if (al_is_pair(d) &&
        al_equal(al_head(d), "g") &&
        al_equal(al_nth(int64_t{1}, d), al_nth(int64_t{1}, pt)) &&
        al_equal(xa_list_len(al_nth(int64_t{2}, d)), xa_list_len(pargs))) {
        return xa_gtyp_occ_bot_loop(
          xa_gtyp_push_pairs(pargs, al_nth(int64_t{2}, d), rem),
          uid,
          subst,
          st
        );
      } else {
        return xa_gtyp_occ_bot_loop(xa_gtyp_occ_unknown(pargs, rem), uid, subst, st);
      }
    } else if (al_is_pair(pt) && al_truthy(xa_gtyp_occurs_p(uid, al_list(pt), nullptr))) {
      return int64_t{2};
    } else {
      return xa_gtyp_occ_bot_loop(rem, uid, subst, st);
    }
  }
}

/// Pairs every sub-type with `nil` (an unknown actual) for `xa-gtyp-occ-bot-loop`.
[[nodiscard]] AlVal xa_gtyp_occ_unknown(auto pts, auto stk) {
  if (al_is_null(pts)) {
    return stk;
  } else {
    return xa_gtyp_occ_unknown(al_tail(pts), al_cons(al_cons(al_head(pts), nullptr), stk));
  }
}

/// Lists the names in `qs` whose marker variables ("p:<q>") in a return template meet bottom at every occurrence
/// of an inferred body type.
[[nodiscard]] AlVal xa_gtyp_bot_qs(auto qs, auto template_, auto inf, auto acc) {
  if (al_is_null(qs)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_bot_qs(
      al_tail(qs),
      template_,
      inf,
      [&]() -> AlVal {
        if (al_equal(xa_gtyp_occ_bot_loop(
          al_list(al_cons(template_, inf)),
          al_cat("p:", al_head(qs)),
          nullptr,
          int64_t{0}
        ), int64_t{1})) {
          return al_cons(al_head(qs), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Maps every type parameter name of a return type to its marker variable ("uv" "p:<q>") for return templates.
[[nodiscard]] AlVal xa_gtyp_marker_tmap(auto qs, auto tmap) {
  if (al_is_null(qs)) {
    return tmap;
  } else {
    return xa_gtyp_marker_tmap(
      al_tail(qs),
      xa_avl_put(al_head(qs), al_list("uv", al_cat("p:", al_head(qs))), tmap)
    );
  }
}

/// Lists the type parameter names bound in a (possibly empty) type-parameter map.
[[nodiscard]] AlVal xa_gtyp_tmap_names(auto tmap) {
  if (al_is_null(tmap)) {
    return nullptr;
  } else {
    return al_map_keys(tmap);
  }
}

/// Fresh variables for the type parameters a polymorphic function's signature `(rawps rawret)` mentions: its own
/// explicit `(def (name tp ...) ...)` parameters, then the module-wide data/struct parameters no declared nullary type
/// shadows (or that it uses as a length or row variable).
[[nodiscard]] AlVal xa_gtyp_fn_tparam_tmap(auto fn, auto rawps, auto rawret, auto st0) {
  const auto sig = al_list(rawps, rawret);
  const auto fr = xa_gtyp_fresh_tmap_loop(
    sig,
    xa_str_list_to_avl(xa_sb_get_val(al_cat(" ?gfntp:", fn), st0), nullptr),
    nullptr,
    int64_t{0},
    nullptr
  );
  return al_head(xa_gtyp_fresh_tmap_loop(
    sig,
    xa_sb_get_val(" ?all_tparams", st0),
    al_head(fr),
    al_tail(fr),
    st0
  ));
}

/// Probes a polymorphic body's result with selected parameters overridden to bottom, reusing its mutability facts. The
/// probe's substitution carries `" ?probe"`: it only computes bottom flags, so bottom sink checks stay off there.
[[nodiscard]] AlVal xa_gtyp_probe_body(auto fn, auto funs, auto ft2, auto st0, auto msets, auto grtbl, auto tmap, auto wlim, auto w) {
  const auto frec = xa_sb_get_val(fn, funs);
  const auto rawps = al_head(xa_sb_get_val(al_cat(" ?gfn:", fn), st0));
  const auto body = al_nth(int64_t{3}, frec);
  const auto sktmap = xa_gtyp_skolem_tmap(xa_sb_get_val(al_cat(" ?gfntp:", fn), st0), nullptr);
  const auto ptmap = xa_gtyp_tmap_merge(xa_gtyp_tmap_names(tmap), tmap, sktmap);
  const auto ptypes = xa_gtyp_raw_list(rawps, ptmap, st0, nullptr);
  const auto env0 = xa_gtyp_env_bind_params(al_nth(int64_t{2}, frec), ptypes, al_cons(nullptr, nullptr));
  const auto state = xa_gtyp_make_state(fn, funs, ft2, st0, al_get(msets, fn), grtbl, true, sktmap, wlim);
  const auto d0 = xa_gtyp_with_fn(fn, xa_gtyp_init_dyn(st0, wlim, w));
  const auto er = xa_gtyp_eval(
    xa_typ_last_expr(body),
    env0,
    nullptr,
    state,
    al_cons(xa_avl_put(" ?probe", true, al_head(d0)), al_tail(d0))
  );
  return al_cons(xa_gtyp_resolve_eval(al_head(er), al_head(al_tail(er)), nullptr), al_if(al_is_null(wlim), [&]() { return w; }, [&]() { return al_tail(al_tail(er)); }));
}

/// Copies the entries named in `ks` from `src` over `dst`.
[[nodiscard]] AlVal xa_gtyp_tmap_merge(auto ks, auto src, auto dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    return xa_gtyp_tmap_merge(
      al_tail(ks),
      src,
      xa_avl_put(al_head(ks), al_tail(xa_avl_get(al_head(ks), src)), dst)
    );
  }
}

/// Keeps parameters whose result slots stay bottom when every corresponding input slot is bottom.
[[nodiscard]] AlVal xa_gtyp_pres_qs(auto qs, auto bot, auto template_, auto fn, auto funs, auto ft2, auto st0, auto msets, auto grtbl, auto acc, auto wlim, auto w) {
  if (al_is_null(qs)) {
    return al_cons(al_reverse(acc), w);
  } else if (al_truthy(al_member(al_head(qs), bot))) {
    return xa_gtyp_pres_qs(
      al_tail(qs),
      bot,
      template_,
      fn,
      funs,
      ft2,
      st0,
      msets,
      grtbl,
      al_cons(al_head(qs), acc),
      wlim,
      w
    );
  } else {
    const auto pr = xa_gtyp_probe_body(
      fn,
      funs,
      ft2,
      st0,
      msets,
      grtbl,
      xa_avl_put(al_head(qs), "__err__", nullptr),
      wlim,
      w
    );
    const auto inf = al_head(pr);
    return xa_gtyp_pres_qs(
      al_tail(qs),
      bot,
      template_,
      fn,
      funs,
      ft2,
      st0,
      msets,
      grtbl,
      [&]() -> AlVal {
        if (al_equal(xa_gtyp_occ_bot_loop(
          al_list(al_cons(template_, inf)),
          al_cat("p:", al_head(qs)),
          nullptr,
          int64_t{0}
        ), int64_t{1})) {
          return al_cons(al_head(qs), acc);
        } else {
          return acc;
        }
      }(),
      wlim,
      al_tail(pr)
    );
  }
}

/// Re-probes each function with surviving bottom flags, in order, without rewriting unchanged entries.
[[nodiscard]] AlVal xa_gtyp_flags_round(auto cands, auto funs, auto ft2, auto st0, auto msets, auto grtbl, auto changed, auto wlim, auto w) {
  if (al_is_null(cands)) {
    return al_list(grtbl, changed, w);
  } else {
    const auto c = al_head(cands);
    const auto fn = al_nth(int64_t{0}, c);
    const auto template_ = al_nth(int64_t{1}, c);
    const auto bkey = al_nth(int64_t{3}, c);
    const auto pkey = al_nth(int64_t{4}, c);
    const auto bot0 = xa_sb_get_val(bkey, grtbl);
    const auto pres0 = xa_sb_get_val(pkey, grtbl);
    if (al_is_null(bot0) && al_is_null(pres0)) {
      return xa_gtyp_flags_round(al_tail(cands), funs, ft2, st0, msets, grtbl, changed, wlim, w);
    } else {
      const auto bp = al_if(al_is_null(bot0), [&]() { return al_cons(nullptr, w); }, [&]() { return xa_gtyp_probe_body(fn, funs, ft2, st0, msets, grtbl, nullptr, wlim, w); });
      const auto bot1 = al_if(al_is_null(bot0), [&]() { return nullptr; }, [&]() { return xa_gtyp_bot_qs(bot0, template_, al_head(bp), nullptr); });
      const auto pr = xa_gtyp_pres_qs(
        pres0,
        bot1,
        template_,
        fn,
        funs,
        ft2,
        st0,
        msets,
        grtbl,
        nullptr,
        wlim,
        al_tail(bp)
      );
      const auto pres1 = al_head(pr);
      const auto bchg = (!(al_equal(bot0, bot1)));
      const auto pchg = (!(al_equal(pres0, pres1)));
      const auto gr1 = al_if(al_truthy(bchg), [&]() { return xa_sb_put(bkey, bot1, grtbl); }, [&]() { return grtbl; });
      const auto gr2 = al_if(al_truthy(pchg), [&]() { return xa_sb_put(pkey, pres1, gr1); }, [&]() { return gr1; });
      return xa_gtyp_flags_round(
        al_tail(cands),
        funs,
        ft2,
        st0,
        msets,
        gr2,
        al_or(changed, [&]() -> AlVal { return al_or(bchg, [&]() -> AlVal { return pchg; }); }),
        wlim,
        al_tail(pr)
      );
    }
  }
}

/// Iterates optimistic bottom flags to convergence, or drops all flags at the round cap.
[[nodiscard]] AlVal xa_gtyp_flags_fix(auto cands, auto funs, auto ft2, auto st0, auto msets, auto grtbl, auto rounds, auto wlim, auto w) {
  if (rounds > int64_t{64}) {
    return al_cons(xa_gtyp_flags_clear(cands, grtbl), w);
  } else {
    const auto r = xa_gtyp_flags_round(cands, funs, ft2, st0, msets, grtbl, nullptr, wlim, w);
    if (al_truthy(al_nth(int64_t{1}, r))) {
      return xa_gtyp_flags_fix(
        cands,
        funs,
        ft2,
        st0,
        msets,
        al_nth(int64_t{0}, r),
        (rounds + int64_t{1}),
        wlim,
        al_nth(int64_t{2}, r)
      );
    } else {
      return al_cons(al_nth(int64_t{0}, r), al_nth(int64_t{2}, r));
    }
  }
}

/// Drops the bottom flags of every candidate when the fixpoint fails to converge.
[[nodiscard]] AlVal xa_gtyp_flags_clear(auto cands, auto grtbl) {
  if (al_is_null(cands)) {
    return grtbl;
  } else {
    const auto c = al_head(cands);
    return xa_gtyp_flags_clear(
      al_tail(cands),
      xa_sb_put(
        al_nth(int64_t{4}, c),
        nullptr,
        xa_sb_put(al_nth(int64_t{3}, c), nullptr, grtbl)
      )
    );
  }
}

/// Seeds the optimistic fixpoint: every return-template parameter starts flagged both bottom and bottom-preserving.
[[nodiscard]] AlVal xa_gtyp_flags_seed(auto cands, auto grtbl) {
  if (al_is_null(cands)) {
    return grtbl;
  } else {
    const auto c = al_head(cands);
    return xa_gtyp_flags_seed(
      al_tail(cands),
      xa_sb_put(
        al_nth(int64_t{4}, c),
        al_nth(int64_t{2}, c),
        xa_sb_put(al_nth(int64_t{3}, c), al_nth(int64_t{2}, c), grtbl)
      )
    );
  }
}

/// Collects polymorphic return templates and their flag keys in declaration order.
[[nodiscard]] AlVal xa_gtyp_flag_cands(auto names, auto funs, auto st0, auto grtbl, auto decl, auto acc) {
  return xa_gtyp_flag_cands_idx(
    names,
    funs,
    st0,
    xa_sb_get_val(" ?gfn-index", st0),
    grtbl,
    decl,
    acc
  );
}

/// Indexed inner loop for `xa-gtyp-flag-cands` reusing `" ?gfn-index"` to avoid per-function key concatenation.
[[nodiscard]] AlVal xa_gtyp_flag_cands_idx(auto names, auto funs, auto st0, auto gidx, auto grtbl, auto decl, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto fn = al_head(names);
    const auto ghit = al_if(al_is_null(gidx), [&]() { return xa_sb_get_val(al_cat(" ?gfn:", fn), st0); }, [&]() { return al_get(gidx, fn); });
    const auto rawret = al_if(al_is_null(ghit), [&]() { return nullptr; }, [&]() { return al_tail(ghit); });
    const auto inf = al_if((al_truthy(decl) || al_truthy(rawret)), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(fn, grtbl); });
    const auto raw = [&]() -> AlVal {
      if (al_truthy(decl)) {
        return rawret;
      } else if (al_truthy(inf)) {
        return al_head(ghit);
      } else {
        return nullptr;
      }
    }();
    if (al_is_null(ghit) || al_is_null(raw) || al_is_null(al_nth(int64_t{3}, al_get(funs, fn)))) {
      return xa_gtyp_flag_cands_idx(al_tail(names), funs, st0, gidx, grtbl, decl, acc);
    } else {
      const auto qs = xa_gtyp_tmap_names(
        xa_gtyp_fn_tparam_tmap(
          fn,
          al_if(al_truthy(decl), [&]() { return nullptr; }, [&]() { return raw; }),
          al_if(al_truthy(decl), [&]() { return raw; }, [&]() { return nullptr; }),
          st0
        )
      );
      const auto c = [&]() -> AlVal {
        if (al_is_null(qs)) {
          return nullptr;
        } else {
          const auto tm = xa_gtyp_marker_tmap(qs, nullptr);
          const auto tpl = al_if(al_truthy(decl), [&]() { return xa_gtyp_raw_eval(raw, tm, st0, nullptr); }, [&]() { return al_nth(int64_t{0}, xa_gtyp_fresh_uvs_eval(inf, tm, nullptr, nullptr, int64_t{0})); });
          return al_list(fn, tpl, qs, al_cat(" ?bot:", fn), al_cat(" ?pres:", fn));
        }
      }();
      return xa_gtyp_flag_cands_idx(
        al_tail(names),
        funs,
        st0,
        gidx,
        grtbl,
        decl,
        al_if(al_is_null(c), [&]() { return acc; }, [&]() { return al_cons(c, acc); })
      );
    }
  }
}

/// Instantiates a polymorphic callee's result: a parameter whose result slots its body proves empty becomes bottom,
/// and so does a bottom-preserving parameter whose every argument slot is bottom; the rest keep their variables.
[[nodiscard]] AlVal xa_gtyp_call_ret_tmap(auto hn, auto tmap, auto iptypes, auto arg_vals, auto subst, auto grtbl) {
  if (al_is_null(tmap)) {
    return nullptr;
  } else {
    const auto bot = xa_sb_get_val(al_cat(" ?bot:", hn), grtbl);
    const auto pres = xa_sb_get_val(al_cat(" ?pres:", hn), grtbl);
    return xa_gtyp_call_ret_pres(pres, iptypes, arg_vals, subst, xa_gtyp_call_ret_bot(bot, tmap));
  }
}

/// Binds every body-proven bottom parameter to "__err__".
[[nodiscard]] AlVal xa_gtyp_call_ret_bot(auto qs, auto tmap) {
  if (al_is_null(qs)) {
    return tmap;
  } else {
    return xa_gtyp_call_ret_bot(al_tail(qs), xa_avl_put(al_head(qs), "__err__", tmap));
  }
}

/// Binds a bottom-preserving parameter to "__err__" when its variable is still unbound and all of its argument slots
/// are bottom.
[[nodiscard]] AlVal xa_gtyp_call_ret_pres(auto qs, auto iptypes, auto arg_vals, auto subst, auto tmap) {
  if (al_is_null(qs)) {
    return tmap;
  } else {
    const auto hit = xa_avl_get(al_head(qs), tmap);
    const auto u = al_if(al_is_null(hit), [&]() { return nullptr; }, [&]() { return al_tail(hit); });
    const auto d = al_if((al_is_pair(u) && al_equal(al_head(u), "uv")), [&]() { return xa_gtyp_deref(u, subst); }, [&]() { return nullptr; });
    const auto allbot = (al_is_pair(d) &&
      al_equal(al_head(d), "uv") &&
      al_equal(xa_gtyp_occ_bot_loop(
        xa_gtyp_push_pairs(iptypes, arg_vals, nullptr),
        al_nth(int64_t{1}, u),
        subst,
        int64_t{0}
      ), int64_t{1}));
    return xa_gtyp_call_ret_pres(
      al_tail(qs),
      iptypes,
      arg_vals,
      subst,
      al_if(al_truthy(allbot), [&]() { return xa_avl_put(al_head(qs), "__err__", tmap); }, [&]() { return tmap; })
    );
  }
}

/// Erases the call's own unbound type variables in its result (`uvset` built from `terms`) to `any`, so a parameter
/// the arguments do not determine and the body does not prove empty never acts as bottom in a later join.
[[nodiscard]] AlVal xa_gtyp_erase_call_uvs(auto r0, auto terms) {
  if (!al_is_pair(r0)) {
    return r0;
  } else {
    const auto uvset = xa_gtyp_collect_uvs_loop(terms, nullptr);
    if (al_is_null(uvset)) {
      return r0;
    } else {
      return xa_gtyp_erase_uvset_eval(r0, uvset, nullptr);
    }
  }
}

/// Extracts each thunk's primary return type for `__xa_par_vec` so `par-let` bindings preserve static types as a tuple.
[[nodiscard]] AlVal xa_gtyp_par_vec_slots(auto arg_vals, auto subst, auto acc) {
  if (al_is_null(arg_vals)) {
    return al_list("g", "tuple", al_reverse(acc));
  } else {
    const auto da = xa_gtyp_deref(al_head(arg_vals), subst);
    return xa_gtyp_par_vec_slots(
      al_tail(arg_vals),
      subst,
      al_cons(al_if((al_is_pair(da) && al_equal(al_head(da), "fn")), [&]() { return xa_gtyp_primary_type(al_nth(int64_t{2}, da), subst); }, [&]() { return nullptr; }), acc)
    );
  }
}

/// Computes optional expected argument types for `vec-set`/`put` so `--strict-types` checks untyped lambda values against concrete container slots.
[[nodiscard]] AlVal xa_gtyp_vecset_strict_exps(auto args_orig, auto arg_vals, auto subst) {
  const auto t0 = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), subst);
  if (al_is_pair(t0) &&
    al_equal(al_head(t0), "g") &&
    al_equal(al_nth(int64_t{1}, t0), "vec") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{1})) {
    return al_list(nullptr, nullptr, al_head(al_nth(int64_t{2}, t0)));
  } else if (al_is_pair(t0) &&
    al_equal(al_head(t0), "g") &&
    al_equal(al_nth(int64_t{1}, t0), "map") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, t0)), int64_t{2})) {
    return al_list(
      nullptr,
      al_nth(int64_t{0}, al_nth(int64_t{2}, t0)),
      al_nth(int64_t{1}, al_nth(int64_t{2}, t0))
    );
  } else if (al_is_pair(t0) && al_equal(al_head(t0), "g") && al_equal(al_nth(int64_t{1}, t0), "tuple")) {
    const auto idx = al_nth(int64_t{1}, args_orig);
    const auto ts = al_nth(int64_t{2}, t0);
    const auto n = xa_list_len(ts);
    if (al_is_int(idx) && (!al_is_f64(idx))) {
      const auto ridx = al_if((idx < int64_t{0}), [&]() { return (n + idx); }, [&]() { return idx; });
      if ((ridx >= int64_t{0}) && (ridx < n)) {
        return al_list(nullptr, nullptr, al_nth(ridx, ts));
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

/// True when every return type in `xs` is bottom (`"__err__"`).
[[nodiscard]] AlVal xa_gtyp_gen_union_all_err_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_equal(al_head(xs), "__err__")) {
    return xa_gtyp_gen_union_all_err_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// True when any return type in `xs` is a multi-value `("values" ...)` term.
[[nodiscard]] AlVal xa_gtyp_gen_union_has_vals_p(auto xs) {
  if (al_is_null(xs)) {
    return nullptr;
  } else if (al_is_pair(al_head(xs)) && al_equal(al_head(al_head(xs)), "values")) {
    return true;
  } else {
    return xa_gtyp_gen_union_has_vals_p(al_tail(xs));
  }
}

/// Joins a list of multi-value return types with `xa-gtyp-join2-strict`.
[[nodiscard]] AlVal xa_gtyp_gen_union_join_vals(auto xs, auto acc, auto dyn) {
  if (al_is_null(xs)) {
    return al_cons(acc, dyn);
  } else {
    const auto jr = xa_gtyp_join2_strict(acc, al_head(xs), dyn, true);
    return xa_gtyp_gen_union_join_vals(al_tail(xs), al_head(jr), al_tail(jr));
  }
}

/// Pre-checks that every closed-union member in `ms` is concrete (not `any` or an open `uv`) and fits a fresh
/// instantiation of the 1-arg generic callee described by `spec`, without side effects on failure.
[[nodiscard]] AlVal xa_gtyp_gen_union_fits_p(auto ms, auto spec, auto dyn) {
  if (al_is_null(ms)) {
    return true;
  } else {
    const auto dm = xa_gtyp_deref(al_head(ms), al_head(dyn));
    if (al_is_null(dm) || (al_is_pair(dm) && al_equal(al_head(dm), "uv"))) {
      return nullptr;
    } else {
      const auto rawps = al_at_c<1>(spec);
      const auto rawret = al_at_c<2>(spec);
      const auto fntps = al_at_c<4>(spec);
      const auto fneff = al_at_c<5>(spec);
      const auto alltp = al_at_c<6>(spec);
      const auto st0 = al_at_c<11>(spec);
      const auto fr0 = xa_gtyp_fresh_from_list(fntps, nullptr, al_tail(dyn));
      const auto fr = xa_gtyp_fresh_tmap_loop(al_list(rawps, rawret), alltp, al_head(fr0), al_tail(fr0), st0);
      const auto tmap1 = al_head(fr);
      const auto dyn1 = al_cons(al_head(dyn), al_tail(fr));
      const auto iptypes0 = xa_gtyp_raw_list(rawps, tmap1, st0, nullptr);
      const auto iptypes = al_if(al_is_null(fneff), [&]() { return iptypes0; }, [&]() { return xa_gtyp_inst_eff_ptypes(iptypes0, fneff, nullptr); });
      const auto fit = xa_gtyp_arg_pairs_fit(al_list(dm), iptypes, dyn1, int64_t{0});
      if (al_head(fit) < int64_t{0}) {
        return xa_gtyp_gen_union_fits_p(al_tail(ms), spec, al_tail(fit));
      } else {
        return nullptr;
      }
    }
  }
}

/// Evaluates a 1-arg generic call over every member of a closed union `ms` (already proven by
/// `xa-gtyp-gen-union-fits-p`), checking effects and generic recheck refs per member and combining all member
/// return types into a canonical closed union (or strict join for multi-value returns).
[[nodiscard]] AlVal xa_gtyp_gen_union_eval(auto ms, auto spec, auto state, auto dyn, auto acc) {
  if (al_is_null(ms)) {
    const auto rets = al_reverse(acc);
    if (al_is_null(rets)) {
      return al_cons(nullptr, dyn);
    } else if (al_truthy(xa_gtyp_gen_union_has_vals_p(rets))) {
      return xa_gtyp_gen_union_join_vals(al_tail(rets), al_head(rets), dyn);
    } else if (al_truthy(xa_gtyp_gen_union_all_err_p(rets))) {
      return al_cons("__err__", dyn);
    } else {
      return al_cons(xa_gtyp_mk_or(rets), dyn);
    }
  } else {
    const auto hn = al_at_c<0>(spec);
    const auto rawps = al_at_c<1>(spec);
    const auto rawret = al_at_c<2>(spec);
    const auto fhit = al_at_c<3>(spec);
    const auto fntps = al_at_c<4>(spec);
    const auto fneff = al_at_c<5>(spec);
    const auto alltp = al_at_c<6>(spec);
    const auto grhit = al_at_c<7>(spec);
    const auto isinf = al_at_c<8>(spec);
    const auto curfn = al_at_c<9>(spec);
    const auto ft2 = al_at_c<10>(spec);
    const auto st0 = al_at_c<11>(spec);
    const auto grtbl = al_at_c<12>(spec);
    const auto dm = xa_gtyp_deref(al_head(ms), al_head(dyn));
    const auto av = al_list(dm);
    const auto fr0 = xa_gtyp_fresh_from_list(fntps, nullptr, al_tail(dyn));
    const auto fr = xa_gtyp_fresh_tmap_loop(al_list(rawps, rawret), alltp, al_head(fr0), al_tail(fr0), st0);
    const auto tmap1 = al_head(fr);
    const auto dyn1 = al_cons(al_head(dyn), al_tail(fr));
    const auto iptypes0 = xa_gtyp_raw_list(rawps, tmap1, st0, nullptr);
    const auto iptypes = al_if(al_is_null(fneff), [&]() { return iptypes0; }, [&]() { return xa_gtyp_inst_eff_ptypes(iptypes0, fneff, nullptr); });
    const auto dyn2a = xa_gtyp_strict_pid_fix(
      hn,
      av,
      iptypes,
      state,
      al_tail(xa_gtyp_arg_pairs_fit(av, iptypes, dyn1, int64_t{0}))
    );
    [[maybe_unused]] const auto _pe = xa_gtyp_strict_pid_chk_erasure(hn, av, iptypes, state, dyn2a);
    const auto dyn2 = xa_gtyp_eff_tp_note_ref(hn, xa_gtyp_tmap_names(tmap1), tmap1, state, dyn2a);
    const auto emap = [&]() -> AlVal {
      if (al_is_null(fneff)) {
        return nullptr;
      } else {
        return xa_gtyp_bind_ret_only(
          hn,
          rawps,
          fneff,
          st0,
          xa_gtyp_bind_eff_work(
            xa_gtyp_push_eff_pairs(iptypes0, av, nullptr, nullptr),
            fneff,
            al_head(dyn2),
            nullptr,
            nullptr
          )
        );
      }
    }();
    [[maybe_unused]] const auto _effok = [&]() -> AlVal {
      if (al_is_null(fneff)) {
        return true;
      } else {
        return xa_gtyp_chk_call_eff_allowed(
          hn,
          xa_gtyp_eff_subst_one(
            xa_gtyp_fn_cap_eff(hn, st0),
            fneff,
            emap,
            al_sym("subst"),
            nullptr
          ),
          state
        );
      }
    }();
    const auto rr = [&]() -> AlVal {
      if (!al_is_null(rawret)) {
        const auto rtmap = xa_gtyp_call_ret_tmap(hn, tmap1, iptypes, av, al_head(dyn2), grtbl);
        const auto iret0 = xa_gtyp_raw_eval(rawret, rtmap, st0, nullptr);
        const auto iret = al_if(al_is_null(fneff), [&]() { return iret0; }, [&]() { return xa_gtyp_rw_eff_eval(iret0, fneff, emap, al_sym("substt"), nullptr); });
        const auto r0 = xa_gtyp_resolve_eval(iret, al_head(dyn2), nullptr);
        return al_cons(xa_gtyp_erase_call_uvs(r0, al_cons(iret, iptypes)), dyn2);
      } else if (al_truthy(xa_gtyp_widened_p(grhit))) {
        return al_cons(nullptr, dyn2);
      } else if (!al_is_null(grhit)) {
        const auto rtmap = xa_gtyp_call_ret_tmap(hn, tmap1, iptypes, av, al_head(dyn2), grtbl);
        const auto ufr = xa_gtyp_fresh_uvs_eval(grhit, rtmap, nullptr, nullptr, al_tail(dyn2));
        const auto dyn3 = al_cons(al_head(dyn2), al_nth(int64_t{2}, ufr));
        const auto iret = al_if(al_is_null(fneff), [&]() { return al_nth(int64_t{0}, ufr); }, [&]() { return xa_gtyp_rw_eff_eval(al_nth(int64_t{0}, ufr), fneff, emap, al_sym("substt"), nullptr); });
        const auto r0 = xa_gtyp_resolve_eval(iret, al_head(dyn3), nullptr);
        return al_cons(xa_gtyp_erase_call_uvs(r0, al_list(iret)), dyn3);
      } else if (al_truthy(isinf) && al_equal(hn, curfn)) {
        return al_cons("__err__", dyn2);
      } else {
        const auto rbase = al_if(al_is_null(fhit), [&]() { return nullptr; }, [&]() { return xa_gtyp_norm_base(al_tail(fhit)); });
        const auto iret = al_if(al_truthy(xa_typ_stypes_generic_p(rbase, st0)), [&]() { return nullptr; }, [&]() { return rbase; });
        return al_cons(xa_gtyp_resolve_eval(iret, al_head(dyn2), nullptr), dyn2);
      }
    }();
    return xa_gtyp_gen_union_eval(al_tail(ms), spec, state, al_tail(rr), al_cons(al_head(rr), acc));
  }
}

/// Attempts per-member checking of a 1-arg generic call on closed-union members `ms`, returning `(ret . dyn)`
/// when every member fits or `nil` to fall back to the normal raising path.
[[nodiscard]] AlVal xa_gtyp_gen_union_try(auto ms, auto spec, auto state, auto dyn) {
  if (al_truthy(xa_gtyp_gen_union_fits_p(ms, spec, dyn))) {
    return xa_gtyp_gen_union_eval(ms, spec, state, dyn, nullptr);
  } else {
    return nullptr;
  }
}

/// Rejects a call through a function VALUE that would put an argument value into a bottom slot of the function's
/// parameter type (`xa-gtyp-bot-sink-bad-p`): the function was checked or joined assuming that slot empty, as for the
/// `(fn ((Opt __err__)) i64)` join of `(mk (None))` and a `pf` trusting `(Opt (Router !pure))`.
[[nodiscard]] AlVal xa_gtyp_chk_bot_sinks(auto callee, auto args, auto fps, auto state, auto dyn) {
  if (al_is_null(al_is_pair(args)) || al_is_null(al_is_pair(fps))) {
    return true;
  } else if (al_truthy(xa_gtyp_bot_sink_bad_p(al_head(args), al_head(fps), al_head(dyn)))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": argument to ", al_cat(callee, al_cat(" expected ", al_cat(xa_gtyp_fmt_eval(al_head(fps), al_head(dyn), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(al_head(args), al_head(dyn), nullptr))))))))));
  } else {
    return xa_gtyp_chk_bot_sinks(callee, al_tail(args), al_tail(fps), state, dyn);
  }
}

/// Core generic call-site type inference/checking handling polymorphic user functions, higher-order calls,
/// `(future T)` thunks, generic structs/ADTs, tuples, and builtins.
[[nodiscard]] AlVal xa_gtyp_apply_call_val(auto hn, auto args_orig, auto arg_vals0, auto env, auto state, auto dyn) {
  const auto arg_vals = xa_gtyp_primary_list(arg_vals0, al_head(dyn), nullptr);
  const auto hlen = al_len(hn);
  const auto hc0 = al_if((hlen > int64_t{0}), [&]() { return al_at_c<0>(hn); }, [&]() { return int64_t{0}; });
  if (hlen == int64_t{0}) {
    if (al_is_pair(arg_vals)) {
      return xa_gtyp_call_fn_type(
        "<expr>",
        al_head(arg_vals),
        al_tail(arg_vals),
        al_if(al_is_pair(args_orig), [&]() { return al_tail(args_orig); }, [&]() { return nullptr; }),
        env,
        state,
        dyn
      );
    } else {
      return al_cons(nullptr, dyn);
    }
  } else if ((hc0 == int64_t{95}) && al_truthy(xa_gtyp_apcv_sys_head_p(hn, arg_vals, env, state, dyn))) {
    return xa_gtyp_apply_call_val_sys(hn, args_orig, arg_vals, state, dyn);
  } else if ((hc0 == int64_t{120}) &&
    al_equal(hn, "xa-try") &&
    al_is_pair(arg_vals) &&
    al_is_null(al_tail(arg_vals)) &&
    al_truthy(xa_gtyp_builtin_head_p(hn, env, state)) &&
    al_truthy(xa_gtyp_fn_arity_pos_p(al_head(arg_vals), dyn))) {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": xa-try expects a 0-argument thunk, got ", al_cat(al_str(xa_list_len(al_nth(int64_t{1}, xa_gtyp_deref(al_head(arg_vals), al_head(dyn))))), "-arg function"))))));
  } else {
    const auto ebh = xa_avl_get(hn, al_head(env));
    if (!al_is_null(ebh)) {
      const auto ir = xa_gtyp_env_lookup_inst(al_tail(ebh), dyn);
      return xa_gtyp_call_fn_type(hn, al_head(ir), arg_vals, args_orig, env, state, al_tail(ir));
    } else {
      const auto argc = al_len(arg_vals);
      const auto curfn = al_at_c<0>(state);
      const auto funs = al_at_c<1>(state);
      const auto ft2 = al_at_c<2>(state);
      const auto st0 = al_at_c<3>(state);
      const auto isinf = al_at_c<6>(state);
      const auto ghit = xa_gtyp_raw_signature(hn, state);
      const auto is_sp = xa_gtyp_std_poly_p(hn);
      const auto ustd = [&]() -> AlVal {
        if (al_truthy(is_sp)) {
          return ((!al_is_null(al_at_c<13>(state))) &&
            (!(al_is_null(xa_sb_get_val(al_cat(" ?user_std:", hn), st0)))));
        } else {
          return nullptr;
        }
      }();
      const auto is_ufn = al_if(al_truthy(is_sp), [&]() { return nullptr; }, [&]() { return al_or((!al_is_null(ghit)), [&]() -> AlVal { return xa_sb_has_p(hn, funs); }); });
      if (al_truthy(xa_gtrec_op_site_p(
        hn,
        argc,
        args_orig,
        arg_vals,
        al_if(al_truthy(is_sp), [&]() { return ustd; }, [&]() { return is_ufn; }),
        al_head(dyn)
      ))) {
        [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn);
        return xa_gtyp_rec_upd_keep_neg(
          hn,
          arg_vals,
          xa_gtrec_op(hn, args_orig, arg_vals, state, dyn),
          state
        );
      } else if (al_truthy(is_sp) && (!al_truthy(ustd)) && al_truthy(xa_gtyp_rawsig_untyped_p(ghit))) {
        [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn);
        return xa_gtyp_eval_std_poly(hn, argc, args_orig, arg_vals, state, dyn);
      } else if (al_truthy(is_ufn) ||
        (al_truthy(is_sp) && ((!al_is_null(ghit)) || al_truthy(xa_sb_has_p(hn, funs))))) {
        return xa_gtyp_apcv_user(
          hn,
          args_orig,
          arg_vals,
          env,
          state,
          dyn,
          argc,
          ghit,
          curfn,
          ft2,
          st0,
          isinf
        );
      } else {
        return xa_gtyp_apcv_bi(hn, args_orig, arg_vals, env, state, dyn, argc);
      }
    }
  }
}

/// Tests whether `hn` is one of the privileged `__xa_*` system builtins that `apply-call-val` handles directly: parallel
/// splits (`__xa_par_vec`, `__xa_par_run`, `__xa_par_ref`), bare `__xa_future`, and the 0-arg `__xa_b_xa-try` thunk check.
// local
[[nodiscard]] AlVal xa_gtyp_apcv_sys_head_p(auto hn, auto arg_vals, auto env, auto state, auto dyn) {
  if (al_equal(hn, "__xa_par_vec")) {
    return true;
  } else if (al_equal(hn, "__xa_par_run")) {
    return true;
  } else if (al_equal(hn, "__xa_par_ref")) {
    return true;
  } else if (al_equal(hn, "__xa_future")) {
    return true;
  } else if (al_equal(hn, "__xa_b_xa-try") &&
    al_is_pair(arg_vals) &&
    al_is_null(al_tail(arg_vals)) &&
    al_truthy(xa_gtyp_builtin_head_p(hn, env, state)) &&
    al_truthy(xa_gtyp_fn_arity_pos_p(al_head(arg_vals), dyn))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Types a privileged `__xa_*` system call: `par-vec` threads worker purity and tuple shape, `par-run` carries the
/// thunk's return, `par-ref` indexes a tuple literal, `__xa_future` wraps a pure lambda's return, and `__xa_b_xa-try`
/// without a 0-arg thunk raises.
// local
[[nodiscard]] AlVal xa_gtyp_apply_call_val_sys(auto hn, auto args_orig, auto arg_vals, auto state, auto dyn) {
  if (al_equal(hn, "__xa_par_vec")) {
    [[maybe_unused]] const auto _wp = xa_gtyp_chk_workers_pure("par-let", arg_vals, state, dyn);
    return al_cons(xa_gtyp_par_vec_slots(arg_vals, al_head(dyn), nullptr), dyn);
  } else if (al_equal(hn, "__xa_par_run")) {
    return al_cons(al_if(al_is_pair(arg_vals), [&]() { return xa_gtyp_deref(al_head(arg_vals), al_head(dyn)); }, [&]() { return "vec"; }), dyn);
  } else if (al_equal(hn, "__xa_par_ref")) {
    if (al_equal(xa_list_len(arg_vals), int64_t{2}) &&
      al_is_int(al_nth(int64_t{1}, args_orig)) &&
      (!(al_is_f64(al_nth(int64_t{1}, args_orig))))) {
      const auto pv = xa_gtyp_deref(al_nth(int64_t{0}, arg_vals), al_head(dyn));
      const auto idx = al_nth(int64_t{1}, args_orig);
      if (al_is_pair(pv) &&
        al_equal(al_head(pv), "g") &&
        al_equal(al_nth(int64_t{1}, pv), "tuple") &&
        (idx >= int64_t{0}) &&
        (idx < xa_list_len(al_nth(int64_t{2}, pv)))) {
        return al_cons(xa_gtyp_resolve_eval(al_nth(idx, al_nth(int64_t{2}, pv)), al_head(dyn), nullptr), dyn);
      } else {
        return al_cons(nullptr, dyn);
      }
    } else {
      return al_cons(nullptr, dyn);
    }
  } else if (al_equal(hn, "__xa_future")) {
    const auto t0 = al_if(al_is_pair(arg_vals), [&]() { return xa_gtyp_deref(al_head(arg_vals), al_head(dyn)); }, [&]() { return nullptr; });
    [[maybe_unused]] const auto _wp = xa_gtyp_chk_worker_pure("future", t0, state, dyn);
    if (al_is_pair(t0) && al_equal(al_head(t0), "fn")) {
      return al_cons(al_list(
        "g",
        "future",
        al_list(xa_gtyp_primary_type(al_nth(int64_t{2}, t0), al_head(dyn)))
      ), dyn);
    } else {
      return al_cons("future", dyn);
    }
  } else {
    throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": xa-try expects a 0-argument thunk, got ", al_cat(al_str(xa_list_len(al_nth(int64_t{1}, xa_gtyp_deref(al_head(arg_vals), al_head(dyn))))), "-arg function"))))));
  }
}

/// `apply-call-val` user/generic/mono function arm: splits into three sub-cases by whether `midx` holds a mono entry,
/// `ghit` is absent (plain concrete signature), or the generic raw-signature path with fresh tmap, lit args, and effect
/// polymorphism.
// local
[[nodiscard]] AlVal xa_gtyp_apcv_user(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto argc, auto ghit, auto curfn, auto ft2, auto st0, auto isinf) {
  const auto grhit = xa_sb_get_val(hn, al_at_c<5>(state));
  [[maybe_unused]] const auto _ph = xa_gtyp_chk_pure_ho_args(hn, arg_vals, state, dyn);
  const auto midx = al_at_c<11>(state);
  const auto mono = al_if((al_truthy(ghit) && al_truthy(midx)), [&]() { return al_get(midx, hn); }, [&]() { return nullptr; });
  if (!al_is_null(mono)) {
    return xa_gtyp_apcv_mono(
      hn,
      args_orig,
      arg_vals,
      env,
      state,
      dyn,
      argc,
      grhit,
      curfn,
      ft2,
      st0,
      isinf,
      mono
    );
  } else if (al_is_null(ghit)) {
    return xa_gtyp_apcv_plain(
      hn,
      args_orig,
      arg_vals,
      env,
      state,
      dyn,
      argc,
      grhit,
      curfn,
      ft2,
      st0,
      isinf
    );
  } else {
    return xa_gtyp_apcv_gen(
      hn,
      args_orig,
      arg_vals,
      env,
      state,
      dyn,
      argc,
      ghit,
      grhit,
      curfn,
      ft2,
      st0,
      isinf,
      al_at_c<5>(state)
    );
  }
}

/// `apcv-user` sub-case: a monomorphized generic entry `(mono ...)` was precomputed for `(hn, argc)`; checks arg
/// counts/types/strictness and, when the mono carries an exact return, returns it, else falls through to the generic or
/// concrete signature's result.
// local
[[nodiscard]] AlVal xa_gtyp_apcv_mono(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto argc, auto grhit, auto curfn, auto ft2, auto st0, auto isinf, auto mono) {
  if (!(argc == al_at_c<0>(mono))) {
    return al_cons(nullptr, dyn);
  } else {
    const auto iptypes = al_at_c<1>(mono);
    const auto dyn2 = [&]() -> AlVal {
      if (al_truthy(al_at_c<5>(mono))) {
        const auto dyn2a = xa_gtyp_chk_any_args(hn, arg_vals, state, dyn);
        [[maybe_unused]] const auto _sl = al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_chk_strict_lam_args(args_orig, iptypes, state, dyn2a); }, [&]() { return true; });
        return dyn2a;
      } else {
        const auto hasc = al_at_c<4>(mono);
        const auto la = al_if(al_truthy(hasc), [&]() { return xa_gtyp_lit_args(args_orig, arg_vals, iptypes, env, state, dyn, nullptr); }, [&]() { return al_cons(arg_vals, dyn); });
        const auto dyn2a = xa_gtyp_chk_arg_pairs(hn, al_head(la), iptypes, state, al_tail(la));
        [[maybe_unused]] const auto _pe = xa_gtyp_strict_pid_chk_erasure(hn, al_head(la), iptypes, state, dyn2a);
        [[maybe_unused]] const auto _sl = al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_chk_strict_lam_args(args_orig, iptypes, state, dyn2a); }, [&]() { return true; });
        if (al_truthy(hasc)) {
          return xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, iptypes, env, state, dyn2a);
        } else {
          return dyn2a;
        }
      }
    }();
    if (al_truthy(al_at_c<2>(mono))) {
      return al_cons(al_at_c<3>(mono), dyn2);
    } else if (al_truthy(xa_gtyp_widened_p(grhit))) {
      return al_cons(nullptr, dyn2);
    } else if (!al_is_null(grhit)) {
      const auto ufr = xa_gtyp_fresh_uvs_eval(grhit, nullptr, nullptr, nullptr, al_tail(dyn2));
      const auto dyn3 = al_cons(al_head(dyn2), al_nth(int64_t{2}, ufr));
      const auto r0 = xa_gtyp_resolve_eval(al_nth(int64_t{0}, ufr), al_head(dyn3), nullptr);
      return al_cons(xa_gtyp_erase_call_uvs(r0, al_list(al_nth(int64_t{0}, ufr))), dyn3);
    } else if (al_truthy(isinf) && al_equal(hn, curfn)) {
      return al_cons("__err__", dyn2);
    } else {
      const auto fhit = xa_sb_get_val(hn, ft2);
      const auto rbase = al_if(al_is_null(fhit), [&]() { return nullptr; }, [&]() { return xa_gtyp_norm_base(al_tail(fhit)); });
      const auto iret = al_if(al_truthy(xa_typ_stypes_generic_p(rbase, st0)), [&]() { return nullptr; }, [&]() { return rbase; });
      return al_cons(xa_gtyp_resolve_eval(iret, al_head(dyn2), nullptr), dyn2);
    }
  }
}

/// `apcv-user` sub-case: no raw-signature for `hn` (`ghit` absent); uses the pre-indexed `fnent` or the `ft2`
/// concrete signature, checks args against `ptypes`, and threads the inferred return (or the generic `grhit` fresh
/// uvar) back.
// local
[[nodiscard]] AlVal xa_gtyp_apcv_plain(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto argc, auto grhit, auto curfn, auto ft2, auto st0, auto isinf) {
  const auto fnidx = al_at_c<12>(state);
  const auto fnent = al_if(al_is_null(fnidx), [&]() { return nullptr; }, [&]() { return al_get(fnidx, hn); });
  const auto fhit = al_if((!al_is_null(fnent)), [&]() { return nullptr; }, [&]() { return xa_sb_get_val(hn, ft2); });
  const auto ptypes = [&]() -> AlVal {
    if (!al_is_null(fnent)) {
      return al_at_c<1>(fnent);
    } else if (al_is_null(fhit)) {
      return nullptr;
    } else {
      return xa_gtyp_norm_list(al_head(fhit), nullptr);
    }
  }();
  const auto hasf = ((!al_is_null(fnent)) || (!al_is_null(fhit)));
  const auto par = al_if((!al_is_null(fnent)), [&]() { return al_at_c<0>(fnent); }, [&]() { return xa_list_len(ptypes); });
  [[maybe_unused]] const auto _sl = al_if(al_truthy(al_at_c<10>(state)), [&]() { return xa_gtyp_chk_strict_lam_args(args_orig, ptypes, state, dyn); }, [&]() { return true; });
  [[maybe_unused]] const auto _nt = xa_nt_gchk_call(hn, argc, arg_vals, state, dyn);
  const auto dyn1 = [&]() -> AlVal {
    if (al_truthy(xa_gtyp_gen_pred_call_p(hn, argc, state))) {
      return dyn;
    } else if (al_truthy(hasf) && (argc == par) && (al_is_null(fnent) || al_is_null(al_at_c<4>(fnent)))) {
      const auto la = al_if((al_is_null(fnent) || al_truthy(al_at_c<3>(fnent))), [&]() { return xa_gtyp_lit_args(args_orig, arg_vals, ptypes, env, state, dyn, nullptr); }, [&]() { return al_cons(arg_vals, dyn); });
      const auto dn = xa_gtyp_chk_arg_pairs(hn, al_head(la), ptypes, state, al_tail(la));
      [[maybe_unused]] const auto _pe = xa_gtyp_strict_pid_chk_erasure(hn, al_head(la), ptypes, state, dn);
      return dn;
    } else if (al_is_null(hasf) || (argc == par)) {
      return xa_gtyp_chk_any_args(hn, arg_vals, state, dyn);
    } else {
      return dyn;
    }
  }();
  if (al_truthy(xa_gtyp_widened_p(grhit))) {
    return al_cons(nullptr, dyn1);
  } else if (!al_is_null(grhit)) {
    const auto fr = xa_gtyp_fresh_uvs_eval(grhit, nullptr, nullptr, nullptr, al_tail(dyn1));
    const auto rt = xa_gtyp_resolve_eval(al_nth(int64_t{0}, fr), al_head(dyn1), nullptr);
    return al_cons(rt, al_cons(al_head(dyn1), al_nth(int64_t{2}, fr)));
  } else if (al_truthy(isinf) && al_equal(hn, curfn)) {
    return al_cons("__err__", dyn1);
  } else if (!al_is_null(fnent)) {
    return al_cons(al_at_c<2>(fnent), dyn1);
  } else {
    const auto rbase = al_if(al_is_null(fhit), [&]() { return nullptr; }, [&]() { return xa_gtyp_norm_base(al_tail(fhit)); });
    const auto rt = al_if(al_truthy(xa_typ_stypes_generic_p(rbase, st0)), [&]() { return nullptr; }, [&]() { return rbase; });
    return al_cons(rt, dyn1);
  }
}

/// `apcv-user` sub-case: full generic raw-signature path. Builds a fresh tmap, maps raw params and return through it,
/// threads effect-polymorphic `fneff` substitution, tries a union-fanout when `argc` is 1, and otherwise checks args
/// before computing the return value.
// local
[[nodiscard]] AlVal xa_gtyp_apcv_gen(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto argc, auto ghit, auto grhit, auto curfn, auto ft2, auto st0, auto isinf, auto grtbl) {
  const auto rawps = al_head(ghit);
  const auto rawret = al_tail(ghit);
  if (!(al_equal(argc, xa_list_len(rawps)))) {
    return al_cons(nullptr, dyn);
  } else {
    const auto fhit = xa_sb_get_val(hn, ft2);
    const auto fntps = xa_sb_get_val(al_cat(" ?gfntp:", hn), st0);
    const auto fneff = xa_sb_get_val(al_cat(" ?gfneff:", hn), st0);
    const auto fr0 = xa_gtyp_fresh_from_list(fntps, nullptr, al_tail(dyn));
    const auto alltp = xa_sb_get_val(" ?all_tparams", st0);
    const auto fr = xa_gtyp_fresh_tmap_loop(al_list(rawps, rawret), alltp, al_head(fr0), al_tail(fr0), st0);
    const auto tmap1 = al_head(fr);
    const auto dyn1 = al_cons(al_head(dyn), al_tail(fr));
    const auto iptypes0 = xa_gtyp_raw_list(rawps, tmap1, st0, nullptr);
    const auto iptypes = al_if(al_is_null(fneff), [&]() { return iptypes0; }, [&]() { return xa_gtyp_inst_eff_ptypes(iptypes0, fneff, nullptr); });
    const auto la = xa_gtyp_lit_args(args_orig, arg_vals, iptypes, env, state, dyn1, nullptr);
    const auto d0 = al_if(al_equal(argc, int64_t{1}), [&]() { return xa_gtyp_deref(al_head(al_head(la)), al_head(al_tail(la))); }, [&]() { return nullptr; });
    const auto ucheck = [&]() -> AlVal {
      if (al_equal(argc, int64_t{1}) &&
        al_truthy(xa_gtyp_or_p(d0)) &&
        al_is_pair(al_nth(int64_t{1}, d0)) &&
        al_is_pair(al_tail(al_nth(int64_t{1}, d0))) &&
        (xa_list_len(al_nth(int64_t{1}, d0)) <= xa_gtyp_or_lim()) &&
        (al_head(xa_gtyp_arg_pairs_fit(al_head(la), iptypes, al_tail(la), int64_t{0})) >= int64_t{0})) {
        return xa_gtyp_gen_union_try(
          al_nth(int64_t{1}, d0),
          std::vector<AlVal>{
            hn,
            rawps,
            rawret,
            fhit,
            fntps,
            fneff,
            alltp,
            grhit,
            isinf,
            curfn,
            ft2,
            st0,
            grtbl,
          },
          state,
          dyn
        );
      } else {
        return nullptr;
      }
    }();
    if (!al_is_null(ucheck)) {
      return ucheck;
    } else {
      return xa_gtyp_apcv_gen_check(
        hn,
        args_orig,
        arg_vals,
        env,
        state,
        dyn,
        argc,
        rawps,
        rawret,
        fhit,
        fneff,
        tmap1,
        iptypes0,
        iptypes,
        la,
        grhit,
        curfn,
        ft2,
        st0,
        isinf,
        grtbl
      );
    }
  }
}

/// Finalizes `apcv-gen`: checks args, applies strict-lam/arg refinements, substitutes `fneff` into the return type and
/// through the capability check, and returns either the raw-return projection, a fresh-uvar generic return, or the
/// concrete fn-type return.
// local
[[nodiscard]] AlVal xa_gtyp_apcv_gen_check(auto hn, auto args_orig, auto arg_vals, auto env, auto state, [[maybe_unused]] auto dyn, [[maybe_unused]] auto argc, auto rawps, auto rawret, auto fhit, auto fneff, auto tmap1, auto iptypes0, auto iptypes, auto la, auto grhit, auto curfn, [[maybe_unused]] auto ft2, auto st0, auto isinf, auto grtbl) {
  const auto dyn2a = xa_vlu_chk_arg_pairs_tmap(hn, al_head(la), iptypes, tmap1, state, al_tail(la));
  [[maybe_unused]] const auto _pe = xa_gtyp_strict_pid_chk_erasure(hn, al_head(la), iptypes, state, dyn2a);
  [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, iptypes, state, dyn2a);
  const auto dyn2b = xa_gtyp_refine_lambda_args(hn, args_orig, arg_vals, iptypes, env, state, dyn2a);
  const auto dyn2 = xa_gtyp_eff_tp_note_ref(hn, xa_gtyp_tmap_names(tmap1), tmap1, state, dyn2b);
  const auto emap = [&]() -> AlVal {
    if (al_is_null(fneff)) {
      return nullptr;
    } else {
      return xa_gtyp_bind_ret_only(
        hn,
        rawps,
        fneff,
        st0,
        xa_gtyp_bind_eff_work(
          xa_gtyp_push_eff_pairs(iptypes0, arg_vals, nullptr, nullptr),
          fneff,
          al_head(dyn2),
          nullptr,
          nullptr
        )
      );
    }
  }();
  [[maybe_unused]] const auto _effok = [&]() -> AlVal {
    if (al_is_null(fneff)) {
      return true;
    } else {
      return xa_gtyp_chk_call_eff_allowed(
        hn,
        xa_gtyp_eff_subst_one(
          xa_gtyp_fn_cap_eff(hn, st0),
          fneff,
          emap,
          al_sym("subst"),
          nullptr
        ),
        state
      );
    }
  }();
  if (!al_is_null(rawret)) {
    const auto rtmap = xa_gtyp_call_ret_tmap(hn, tmap1, iptypes, arg_vals, al_head(dyn2), grtbl);
    const auto iret0 = xa_gtyp_raw_eval(rawret, rtmap, st0, nullptr);
    const auto iret = al_if(al_is_null(fneff), [&]() { return iret0; }, [&]() { return xa_gtyp_rw_eff_eval(iret0, fneff, emap, al_sym("substt"), nullptr); });
    const auto r0 = xa_gtyp_resolve_eval(iret, al_head(dyn2), nullptr);
    return al_cons(xa_gtyp_erase_call_uvs(r0, al_cons(iret, iptypes)), dyn2);
  } else if (al_truthy(xa_gtyp_widened_p(grhit))) {
    return al_cons(nullptr, dyn2);
  } else if (!al_is_null(grhit)) {
    const auto rtmap = xa_gtyp_call_ret_tmap(hn, tmap1, iptypes, arg_vals, al_head(dyn2), grtbl);
    const auto ufr = xa_gtyp_fresh_uvs_eval(grhit, rtmap, nullptr, nullptr, al_tail(dyn2));
    const auto dyn3 = al_cons(al_head(dyn2), al_nth(int64_t{2}, ufr));
    const auto iret = al_if(al_is_null(fneff), [&]() { return al_nth(int64_t{0}, ufr); }, [&]() { return xa_gtyp_rw_eff_eval(al_nth(int64_t{0}, ufr), fneff, emap, al_sym("substt"), nullptr); });
    const auto r0 = xa_gtyp_resolve_eval(iret, al_head(dyn3), nullptr);
    return al_cons(xa_gtyp_erase_call_uvs(r0, al_list(iret)), dyn3);
  } else if (al_truthy(isinf) && al_equal(hn, curfn)) {
    return al_cons("__err__", dyn2);
  } else {
    const auto rbase = al_if(al_is_null(fhit), [&]() { return nullptr; }, [&]() { return xa_gtyp_norm_base(al_tail(fhit)); });
    const auto iret = al_if(al_truthy(xa_typ_stypes_generic_p(rbase, st0)), [&]() { return nullptr; }, [&]() { return rbase; });
    return al_cons(xa_gtyp_resolve_eval(iret, al_head(dyn2), nullptr), dyn2);
  }
}

/// `apply-call-val` builtin arm: fast monomorphic bi-switch on `(at hn 0)`, then slow-path for `error`, `vec`, `at`,
/// `put`, `vec-make`, packed vectors, higher-order (`map`/`filter`/...), and `eval-bi-poly`-dispatched ops.
// local
[[nodiscard]] AlVal xa_gtyp_apcv_bi(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto argc) {
  const auto hn_2 = xa_bi_name(hn);
  [[maybe_unused]] const auto _dop = xa_trdyn_bi_opaque(hn_2, arg_vals, state, dyn);
  [[maybe_unused]] const auto _nte = xa_nt_gchk_call(hn_2, argc, arg_vals, state, dyn);
  const auto fast_bi = al_if(al_truthy(xa_nt_cast_head_p(hn_2)), [&]() { return al_sym("slow"); }, [&]() { return xa_gtyp_apcv_fast_bi(hn_2, argc, arg_vals, state); });
  if (al_truthy(xa_nt_cast_head_p(hn_2))) {
    return al_cons(xa_nt_gcast_term(args_orig, state), dyn);
  } else if (!(al_eq(fast_bi, al_sym("slow")))) {
    return al_cons(fast_bi, dyn);
  } else if (al_equal(hn_2, "error") || al_equal(hn_2, "__xa_contract_fail")) {
    [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn);
    return al_cons("__err__", dyn);
  } else if (al_equal(hn_2, "not")) {
    [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn);
    return al_cons("bool", dyn);
  } else if (al_equal(hn_2, "vec") ||
    al_equal(hn_2, "__xa_raw_f64_struct") ||
    al_equal(hn_2, "__xa_raw_i64_struct")) {
    [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn);
    return xa_gtyp_eval_vec(hn_2, args_orig, arg_vals, state, dyn);
  } else if (al_equal(hn_2, "__xa_raw_f64_ref")) {
    return al_cons("f64", dyn);
  } else if (al_equal(hn_2, "__xa_raw_i64_ref")) {
    return al_cons("i64", dyn);
  } else if (al_equal(hn_2, "__xa_plain_vec_p") ||
    al_equal(hn_2, "__xa_raw_f64_struct_p") ||
    al_equal(hn_2, "__xa_raw_i64_struct_p")) {
    return al_cons("bool", dyn);
  } else if ((al_equal(hn_2, "vec-ref") || al_equal(hn_2, "at")) && al_equal(argc, int64_t{2})) {
    [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn);
    const auto dyn1 = al_if(al_equal(hn_2, "at"), [&]() { return xa_gtyp_chk_bi_args(hn_2, argc, arg_vals, int64_t{0}, state, dyn); }, [&]() { return dyn; });
    return xa_gtyp_eval_vecref(hn_2, args_orig, arg_vals, env, state, dyn1);
  } else if ((al_equal(hn_2, "vec-set") || al_equal(hn_2, "put")) && al_equal(argc, int64_t{3})) {
    [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(
      args_orig,
      xa_gtyp_vecset_strict_exps(args_orig, arg_vals, al_head(dyn)),
      state,
      dyn
    );
    return xa_gtyp_upd_keep_neg(
      hn_2,
      al_tail(arg_vals),
      xa_gtyp_eval_vecset(hn_2, args_orig, arg_vals, state, dyn),
      state
    );
  } else if (al_equal(hn_2, "vec-make") && al_equal(argc, int64_t{2})) {
    [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn);
    return xa_gtyp_eval_vec_make(args_orig, arg_vals, env, state, dyn);
  } else if (al_truthy(xa_vlu_bi_p(hn_2, argc))) {
    [[maybe_unused]] const auto _sl = al_if(al_equal(hn_2, "vec-push"), [&]() { return true; }, [&]() { return xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn); });
    return xa_vlu_eval_bi(hn_2, argc, args_orig, arg_vals, env, state, dyn);
  } else if (al_truthy(xa_gtyp_packed_bi_p(hn_2, argc))) {
    [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn);
    const auto pres = xa_gtyp_eval_packed_vecn(hn_2, argc, args_orig, arg_vals, env, state, dyn);
    if (!al_is_null(pres)) {
      return pres;
    } else {
      const auto dyn1 = xa_gtyp_chk_bi_args(hn_2, argc, arg_vals, int64_t{0}, state, dyn);
      return al_cons(xa_gtyp_norm_base(xa_typ_builtin_ret(hn_2, argc)), dyn1);
    }
  } else {
    return xa_gtyp_apcv_bi_slow(hn_2, args_orig, arg_vals, env, state, dyn, argc);
  }
}

/// Fast monomorphic typing lookup for a handful of builtins keyed by `(at hn 0)`; returns the result base type or
/// `'slow` to fall through.
// local
[[nodiscard]] AlVal xa_gtyp_apcv_fast_bi(auto hn, auto argc, auto arg_vals, auto state) {
  if (al_is_null(al_at_c<10>(state)) && (al_len(hn) > int64_t{0})) {
    const auto xar_case_k = al_at_c<0>(hn);
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{98}:
        {
          if (al_equal(argc, int64_t{2}) && al_equal(hn, "byte")) {
            const auto t0 = al_nth(int64_t{0}, arg_vals);
            const auto t1 = al_nth(int64_t{1}, arg_vals);
            if ((al_is_null(t0) || al_equal(t0, "str")) && (al_is_null(t1) || al_equal(t1, "i64"))) {
              return "i64";
            } else {
              return al_sym("slow");
            }
          } else {
            return al_sym("slow");
          }
        }
        case int64_t{99}:
        {
          if (al_equal(argc, int64_t{2}) && al_equal(hn, "cat")) {
            const auto t0 = al_nth(int64_t{0}, arg_vals);
            const auto t1 = al_nth(int64_t{1}, arg_vals);
            if ((al_is_null(t0) || al_equal(t0, "str")) && (al_is_null(t1) || al_equal(t1, "str"))) {
              return "str";
            } else {
              return al_sym("slow");
            }
          } else {
            return al_sym("slow");
          }
        }
        case int64_t{101}:
        {
          if (al_equal(argc, int64_t{2}) && (al_equal(hn, "eq") || al_equal(hn, "equal"))) {
            return xa_trdyn_eq_chk(arg_vals, state, "bool");
          } else {
            return al_sym("slow");
          }
        }
        case int64_t{102}:
        {
          if (al_equal(argc, int64_t{1}) && al_equal(hn, "f64p")) {
            return "bool";
          } else if (al_equal(argc, int64_t{2}) &&
            (al_len(hn) >= int64_t{3}) &&
            (al_at_c<1>(hn) == int64_t{120})) {
            const auto t0 = al_nth(int64_t{0}, arg_vals);
            const auto t1 = al_nth(int64_t{1}, arg_vals);
            if ((al_is_null(t0) || al_equal(t0, "i64")) && (al_is_null(t1) || al_equal(t1, "i64"))) {
              if (al_truthy(xa_str_in(
                hn,
                "fx+",
                "fx-",
                "fx*",
                "fx/",
                "fxmod",
                "fxand",
                "fxor",
                "fxxor",
                "fxshl",
                "fxshr",
                "fxmulhi"
              ))) {
                return "i64";
              } else if (al_truthy(xa_str_in(hn, "fx=", "fx<", "fx>", "fx<=", "fx>="))) {
                return "bool";
              } else {
                return al_sym("slow");
              }
            } else {
              return al_sym("slow");
            }
          } else {
            return al_sym("slow");
          }
        }
        case int64_t{109}:
        {
          if (al_equal(argc, int64_t{1}) && al_equal(hn, "mapp")) {
            return "bool";
          } else {
            return al_sym("slow");
          }
        }
        case int64_t{110}:
        {
          if (al_equal(argc, int64_t{1}) &&
            (al_equal(hn, "null") || al_equal(hn, "not") || al_equal(hn, "numberp"))) {
            return "bool";
          } else {
            return al_sym("slow");
          }
        }
        case int64_t{112}:
        {
          if (al_equal(argc, int64_t{1}) && al_equal(hn, "pairp")) {
            return "bool";
          } else {
            return al_sym("slow");
          }
        }
        case int64_t{115}:
        {
          if (al_equal(argc, int64_t{1}) && al_equal(hn, "str")) {
            return "str";
          } else if (al_equal(argc, int64_t{1}) && (al_equal(hn, "symbolp") || al_equal(hn, "stringp"))) {
            return "bool";
          } else {
            return al_sym("slow");
          }
        }
        case int64_t{118}:
        {
          if (al_equal(argc, int64_t{1}) && al_equal(hn, "vecp")) {
            return "bool";
          } else {
            return al_sym("slow");
          }
        }
        default: break;
      }
    }
    return al_sym("slow");
  } else {
    return al_sym("slow");
  }
}

/// `apcv-bi` slow-path fallback: higher-order builtin override, then `eval-bi-poly`-handled polymorphic ops, and
/// finally the generic numeric/comparison/`int` bi result or the declared builtin return.
// local
[[nodiscard]] AlVal xa_gtyp_apcv_bi_slow(auto hn, auto args_orig, auto arg_vals, auto env, auto state, auto dyn, auto argc) {
  const auto hores = xa_gtyp_eval_ho_bi(hn, argc, args_orig, arg_vals, env, state, dyn);
  if (!al_is_null(hores)) {
    return hores;
  } else {
    [[maybe_unused]] const auto _sl = xa_gtyp_chk_strict_lam_args(args_orig, nullptr, state, dyn);
    const auto pres = xa_gtyp_eval_bi_poly(hn, argc, args_orig, arg_vals, state, dyn);
    if (!al_is_null(pres)) {
      return pres;
    } else {
      const auto dyn1 = xa_gtyp_chk_bi_args(hn, argc, arg_vals, int64_t{0}, state, dyn);
      if (al_equal(hn, "int") && al_equal(argc, int64_t{1})) {
        const auto t0 = xa_gtyp_deref(al_head(arg_vals), al_head(dyn1));
        return al_cons([&]() -> AlVal {
          if (al_equal(t0, "f64") || al_equal(t0, "i64")) {
            return "i64";
          } else if (al_equal(t0, "int") || al_equal(t0, "num")) {
            return "int";
          } else {
            return nullptr;
          }
        }(), dyn1);
      } else if (al_truthy(xa_str_in(hn, "+", "-", "*", "/"))) {
        const auto dyn2 = xa_gtyp_chk_num_ops(hn, arg_vals, state, dyn1);
        return al_cons(al_if((argc > int64_t{0}), [&]() { return xa_gtyp_num_res_type(arg_vals, al_head(dyn2), "i64"); }, [&]() { return "i64"; }), dyn2);
      } else if (al_equal(hn, "mod") && al_equal(argc, int64_t{2})) {
        return al_cons(xa_gtyp_num_res_type(al_tail(arg_vals), al_head(dyn1), "i64"), dyn1);
      } else if (al_truthy(xa_str_in(hn, "<", "<=", ">", ">=", "="))) {
        const auto dyn2 = xa_gtyp_chk_num_ops(hn, arg_vals, state, dyn1);
        return al_cons("bool", dyn2);
      } else if (al_truthy(xa_str_in(hn, "assoc", "member"))) {
        return xa_gtyp_upd_keep_neg(
          hn,
          arg_vals,
          al_cons(xa_gtyp_norm_base(xa_typ_builtin_ret(hn, argc)), dyn1),
          state
        );
      } else {
        return al_cons(xa_gtyp_bi_ret_type(hn, argc), dyn1);
      }
    }
  }
}

/// Builds `(arm-progn . refined-arm-env)` work items for every `case` clause using `xa-gtyp-case-arm-env`.
[[nodiscard]] AlVal xa_gtyp_push_case_items(auto scrut, auto cls, auto env, auto state, auto dyn, auto acc) {
  if (al_is_null(cls)) {
    return al_reverse(acc);
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl)) || al_is_null(al_is_pair(al_tail(cl)))) {
      return xa_gtyp_push_case_items(scrut, al_tail(cls), env, state, dyn, acc);
    } else {
      const auto aenv = xa_gtyp_case_arm_env(scrut, cl, env, state, dyn);
      return xa_gtyp_push_case_items(
        scrut,
        al_tail(cls),
        env,
        state,
        dyn,
        al_cons(al_cons(xa_mac_mk_progn(al_tail(cl)), aenv), acc)
      );
    }
  }
}

/// Checks whether a `case` form has an `else`/`t` default arm (required to avoid widening its join type to `nil`).
[[nodiscard]] AlVal xa_gtyp_case_has_def_p(auto cls, auto hasdef) {
  if (al_is_null(cls)) {
    return hasdef;
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl)) || al_is_null(al_is_pair(al_tail(cl)))) {
      return nullptr;
    } else {
      return xa_gtyp_case_has_def_p(
        al_tail(cls),
        al_or(hasdef, [&]() -> AlVal { return xa_case_is_def_head_p(al_head(cl)); })
      );
    }
  }
}

/// Expected argument type for `mut-bytes-*` builtins at `(argc, idx)`, or `0` (any).
[[nodiscard]] AlVal xa_typ_mut_bytes_arg_type(auto hn, auto argc, auto idx) {
  if (!(al_string_eq_at(hn, int64_t{0}, "mut-bytes-"))) {
    return int64_t{0};
  } else if (al_equal(argc, int64_t{1}) && al_equal(hn, "mut-bytes-len")) {
    return "mut-bytes";
  } else if (al_equal(argc, int64_t{2}) &&
    al_truthy(xa_str_in(
      hn,
      "mut-bytes-u8-at",
      "mut-bytes-u16-at",
      "mut-bytes-u32-at",
      "mut-bytes-i64-at"
    ))) {
    if (al_equal(idx, int64_t{0})) {
      return "mut-bytes";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{3}) &&
    al_truthy(xa_str_in(hn, "mut-bytes-set-u8!", "mut-bytes-set-u16!", "mut-bytes-set-u32!"))) {
    if (al_equal(idx, int64_t{0})) {
      return "mut-bytes";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{3}) && al_equal(hn, "mut-bytes-set-i64!")) {
    if (al_equal(idx, int64_t{0})) {
      return "mut-bytes";
    } else if (al_equal(idx, int64_t{1})) {
      return int64_t{1};
    } else {
      return "int";
    }
  } else if (al_equal(argc, int64_t{4}) && al_equal(hn, "mut-bytes-fill!")) {
    if (al_equal(idx, int64_t{0})) {
      return "mut-bytes";
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{5}) && al_equal(hn, "mut-bytes-copy-from!")) {
    if (al_equal(idx, int64_t{0})) {
      return "mut-bytes";
    } else if (al_equal(idx, int64_t{2})) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{6}) && al_equal(hn, "mut-bytes-swizzle4!")) {
    if (al_equal(idx, int64_t{0})) {
      return "mut-bytes";
    } else if (al_equal(idx, int64_t{2})) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{9}) &&
    al_truthy(xa_str_in(hn, "mut-bytes-color-conv!", "mut-bytes-png-unfilter-row!"))) {
    if (al_equal(idx, int64_t{2})) {
      return "mut-bytes";
    } else if (al_equal(idx, int64_t{4}) || al_equal(idx, int64_t{6})) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else if (al_equal(argc, int64_t{9}) && al_equal(hn, "mut-bytes-yuv420-to-rgba!")) {
    if (al_equal(idx, int64_t{0})) {
      return "mut-bytes";
    } else if (al_equal(idx, int64_t{2}) || al_equal(idx, int64_t{3}) || al_equal(idx, int64_t{4})) {
      return int64_t{0};
    } else {
      return int64_t{1};
    }
  } else {
    return int64_t{0};
  }
}

/// Tests whether a resolved generic type never holds `nil` at runtime: scalar, string, symbol, slice, pid, packed
/// vector, struct/ADT, function and non-`list` container types; `any`, `bool`, `list`, `(? T)` and variables may.
[[nodiscard]] AlVal xa_gtyp_never_nil_p(auto tp) {
  if (al_is_str(tp)) {
    return al_or(
      xa_typ_is_struct_p(tp),
      [&]() -> AlVal {
        return al_or(
          xa_sym_lit_p(tp),
          [&]() -> AlVal {
            return xa_str_in(
              tp,
              "i64",
              "f64",
              "str",
              "sym",
              "slice",
              "strbuf",
              "ext-bytes",
              "mut-bytes",
              "pid",
              "vec",
              "pvec",
              "map",
              "pair",
              "fn",
              "future",
              "i64-vec",
              "f64-vec",
              "f32-vec",
              "i32-vec",
              "u8-vec"
            );
          }
        );
      }
    );
  } else if (al_is_null(al_is_pair(tp))) {
    return nullptr;
  } else if (al_equal(al_head(tp), "fn")) {
    return true;
  } else if (al_equal(al_head(tp), "g") || al_equal(al_head(tp), "m")) {
    return (al_is_str(al_nth(int64_t{1}, tp)) && (!(al_equal(al_nth(int64_t{1}, tp), "list"))));
  } else if (al_equal(al_head(tp), "h")) {
    return al_equal(al_nth(int64_t{1}, tp), "vec");
  } else if (al_equal(al_head(tp), "vn")) {
    return true;
  } else if (al_equal(al_head(tp), "or")) {
    return xa_gtyp_never_nil_all_p(al_nth(int64_t{1}, tp));
  } else {
    return nullptr;
  }
}

/// Tests whether every member of a closed union never holds `nil` at runtime.
[[nodiscard]] AlVal xa_gtyp_never_nil_all_p(auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (al_truthy(xa_gtyp_never_nil_p(al_head(ms)))) {
    return xa_gtyp_never_nil_all_p(al_tail(ms));
  } else {
    return nullptr;
  }
}

/// Recognizes a `cond` test naming an unmutated local whose flow-refined generic type never holds `nil`, so the clause
/// always runs (a nullable, `bool` or untyped local keeps the fallthrough).
[[nodiscard]] AlVal xa_gtyp_cond_local_never_nil_p(auto test, auto env, auto state, auto subst) {
  if (al_is_null(test) || al_is_null(al_is_sym(test))) {
    return nullptr;
  } else {
    const auto nm = al_str(test);
    const auto hit = xa_avl_get(nm, al_head(env));
    return al_and(
      (!al_is_null(hit)),
      [&]() -> AlVal {
        return al_and(
          al_is_null(xa_sb_has_p(nm, al_at_c<4>(state))),
          [&]() -> AlVal {
            return xa_gtyp_never_nil_p(xa_gtyp_deref(al_tail(hit), subst));
          }
        );
      }
    );
  }
}

/// Pushes the paired structural children of `a` and `b` so `xa-gtyp-ja-wash-loop` detects any join-synthesized `"ja"`
/// paired against a negative-obligation member at top level or inside a compound type (including het-vec vs tuple).
// local
[[nodiscard]] AlVal xa_gtyp_ja_wash_push(auto a, auto b, auto rem, auto subst) {
  if (al_is_pair(a) && al_equal(al_head(a), "?") && al_is_pair(b) && al_equal(al_head(b), "?")) {
    return al_cons(al_cons(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)), rem);
  } else if (al_is_pair(a) && al_equal(al_head(a), "?")) {
    return al_cons(al_cons(al_nth(int64_t{1}, a), b), rem);
  } else if (al_is_pair(b) && al_equal(al_head(b), "?")) {
    return al_cons(al_cons(a, al_nth(int64_t{1}, b)), rem);
  } else if (al_is_pair(a) && al_equal(al_head(a), "u")) {
    return al_cons(al_cons(al_nth(int64_t{1}, a), b), al_cons(al_cons(al_nth(int64_t{2}, a), b), rem));
  } else if (al_is_pair(b) && al_equal(al_head(b), "u")) {
    return al_cons(al_cons(a, al_nth(int64_t{1}, b)), al_cons(al_cons(a, al_nth(int64_t{2}, b)), rem));
  } else if (al_is_null(al_is_pair(a)) || al_is_null(al_is_pair(b))) {
    return rem;
  } else if (al_truthy(xa_gtrec_term_p(a)) && al_truthy(xa_gtrec_term_p(b))) {
    return xa_gtrec_claim_pairs(a, b, rem);
  } else if (al_equal(al_head(a), "values") &&
    al_equal(al_head(b), "values") &&
    al_equal(xa_list_len(al_nth(int64_t{1}, a)), xa_list_len(al_nth(int64_t{1}, b)))) {
    return xa_gtyp_push_pairs(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b), rem);
  } else if ((al_equal(al_head(a), "g") || al_equal(al_head(a), "m")) &&
    (al_equal(al_head(b), "g") || al_equal(al_head(b), "m")) &&
    al_equal(al_nth(int64_t{1}, a), al_nth(int64_t{1}, b)) &&
    al_equal(xa_list_len(al_nth(int64_t{2}, a)), xa_list_len(al_nth(int64_t{2}, b)))) {
    return xa_gtyp_push_pairs(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b), rem);
  } else if (al_equal(al_head(a), "g") &&
    al_equal(al_head(b), "g") &&
    al_equal(al_nth(int64_t{1}, a), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, a)), int64_t{1}) &&
    al_equal(al_nth(int64_t{1}, b), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, b)), int64_t{2})) {
    const auto r1 = al_cons(al_cons(al_head(al_nth(int64_t{2}, a)), al_head(al_nth(int64_t{2}, b))), rem);
    if (al_equal(xa_gtyp_deref(al_nth(int64_t{1}, al_nth(int64_t{2}, b)), subst), "nil")) {
      return r1;
    } else {
      return al_cons(al_cons(a, al_nth(int64_t{1}, al_nth(int64_t{2}, b))), r1);
    }
  } else if (al_equal(al_head(a), "g") &&
    al_equal(al_head(b), "g") &&
    al_equal(al_nth(int64_t{1}, a), "pair") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, a)), int64_t{2}) &&
    al_equal(al_nth(int64_t{1}, b), "list") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, b)), int64_t{1})) {
    const auto r1 = al_cons(al_cons(al_head(al_nth(int64_t{2}, a)), al_head(al_nth(int64_t{2}, b))), rem);
    if (al_equal(xa_gtyp_deref(al_nth(int64_t{1}, al_nth(int64_t{2}, a)), subst), "nil")) {
      return r1;
    } else {
      return al_cons(al_cons(al_nth(int64_t{1}, al_nth(int64_t{2}, a)), b), r1);
    }
  } else if (al_equal(al_head(a), "fn") &&
    al_equal(al_head(b), "fn") &&
    al_equal(xa_list_len(al_nth(int64_t{1}, a)), xa_list_len(al_nth(int64_t{1}, b)))) {
    return al_cons(al_cons(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b)), rem);
  } else if (al_truthy(xa_gtyp_het_vec_slots_p(a)) &&
    al_truthy(xa_gtyp_het_vec_slots_p(b)) &&
    al_equal(xa_list_len(al_nth(int64_t{2}, a)), xa_list_len(al_nth(int64_t{2}, b)))) {
    return xa_gtyp_push_pairs(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b), rem);
  } else if (al_truthy(xa_gtyp_het_vec_slots_p(a)) &&
    al_equal(al_head(b), "g") &&
    al_equal(al_nth(int64_t{1}, b), "tuple") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, a)), xa_list_len(al_nth(int64_t{2}, b)))) {
    return xa_gtyp_push_pairs(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b), rem);
  } else if (al_truthy(xa_gtyp_het_vec_slots_p(b)) &&
    al_equal(al_head(a), "g") &&
    al_equal(al_nth(int64_t{1}, a), "tuple") &&
    al_equal(xa_list_len(al_nth(int64_t{2}, a)), xa_list_len(al_nth(int64_t{2}, b)))) {
    return xa_gtyp_push_pairs(al_nth(int64_t{2}, a), al_nth(int64_t{2}, b), rem);
  } else if (al_equal(al_head(a), "g") &&
    al_equal(al_nth(int64_t{1}, a), "vec") &&
    al_is_pair(xa_nth_safe(int64_t{3}, a)) &&
    al_equal(al_head(b), "g") &&
    al_equal(al_nth(int64_t{1}, b), "tuple") &&
    al_equal(xa_list_len(al_nth(int64_t{3}, a)), xa_list_len(al_nth(int64_t{2}, b)))) {
    return xa_gtyp_push_pairs(al_nth(int64_t{3}, a), al_nth(int64_t{2}, b), rem);
  } else if (al_equal(al_head(b), "g") &&
    al_equal(al_nth(int64_t{1}, b), "vec") &&
    al_is_pair(xa_nth_safe(int64_t{3}, b)) &&
    al_equal(al_head(a), "g") &&
    al_equal(al_nth(int64_t{1}, a), "tuple") &&
    al_equal(xa_list_len(al_nth(int64_t{3}, b)), xa_list_len(al_nth(int64_t{2}, a)))) {
    return xa_gtyp_push_pairs(al_nth(int64_t{2}, a), al_nth(int64_t{3}, b), rem);
  } else {
    return rem;
  }
}

/// Worklist worker of `xa-gtyp-ja-wash-p`: true when some paired slot puts a non-explicit `any` (`nil` or `("ja" ...)`)
/// against a type owing a negative effect obligation, so unification must not silently wash that slot; fails closed on overflow.
// local
[[nodiscard]] AlVal xa_gtyp_ja_wash_loop(auto stk, auto subst, auto n) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto pr = al_head(stk);
    const auto a = xa_gtyp_deref_raw(al_head(pr), subst);
    const auto b = xa_gtyp_deref_raw(al_tail(pr), subst);
    const auto rem = al_tail(stk);
    if (n > (int64_t{4} * xa_gtyp_size_lim())) {
      return true;
    } else if (al_truthy(xa_gtyp_ea_p(a)) ||
      al_truthy(xa_gtyp_ea_p(b)) ||
      al_equal(a, "__err__") ||
      al_equal(b, "__err__")) {
      return xa_gtyp_ja_wash_loop(rem, subst, (n + int64_t{1}));
    } else if ((al_is_pair(a) && al_equal(al_head(a), "eff")) ||
      (al_is_pair(b) && al_equal(al_head(b), "eff"))) {
      return xa_gtyp_ja_wash_loop(rem, subst, (n + int64_t{1}));
    } else if ((al_is_null(a) || al_truthy(xa_gtyp_ja_p(a))) &&
      al_truthy(xa_gtyp_eff_claim_neg_p(b, subst))) {
      return true;
    } else if ((al_is_null(b) || al_truthy(xa_gtyp_ja_p(b))) &&
      al_truthy(xa_gtyp_eff_claim_neg_p(a, subst))) {
      return true;
    } else if (al_is_null(a) || al_is_null(b) || al_truthy(xa_gtyp_ja_p(a)) || al_truthy(xa_gtyp_ja_p(b))) {
      return xa_gtyp_ja_wash_loop(rem, subst, (n + int64_t{1}));
    } else {
      return xa_gtyp_ja_wash_loop(xa_gtyp_ja_wash_push(a, b, rem, subst), subst, (n + int64_t{1}));
    }
  }
}

/// True when unifying `t1` and `t2` would silently wash a non-explicit `any` (`nil` or `("ja" ...)`) slot into a
/// negative-obligation member at top level or inside a compound type.
[[nodiscard]] AlVal xa_gtyp_ja_wash_p(auto t1, auto t2, auto subst) {
  return al_and(
    al_or(
      al_is_pair(t1),
      [&]() -> AlVal {
        return al_or(
          al_is_pair(t2),
          [&]() -> AlVal {
            return al_or(
              al_and(al_is_str(t1), [&]() -> AlVal { return xa_typ_is_struct_p(t1); }),
              [&]() -> AlVal {
                return al_and(al_is_str(t2), [&]() -> AlVal { return xa_typ_is_struct_p(t2); });
              }
            );
          }
        );
      }
    ),
    [&]() -> AlVal {
      return xa_gtyp_ja_wash_loop(al_list(al_cons(t1, t2)), subst, int64_t{0});
    }
  );
}

/// Finalizes a non-exhaustive `cond`/`case` join `acc`: keeps `(? acc)` when `acc` owes a negative effect obligation so
/// the implicit `nil` fallthrough never widens the obligation away, preserves explicit `("ea")` and join-synthesized
/// provenance `("ja" ...)` for concrete or `"ja"` accumulators, and keeps inferred `nil` for `nil`/`"__err__"`.
[[nodiscard]] AlVal xa_gtyp_join_nonexh(auto acc, auto subst) {
  const auto d = xa_gtyp_deref_raw(acc, subst);
  if (al_truthy(xa_gtyp_ea_p(d))) {
    return al_list("ea");
  } else if (al_is_null(d) || al_equal(d, "__err__")) {
    return nullptr;
  } else if (al_truthy(xa_gtyp_eff_claim_neg_p(d, subst))) {
    return xa_gtyp_join_nil_with(d, true);
  } else {
    return xa_gtyp_mk_ja(al_list(d, "nil"));
  }
}

/// Evaluates each reachable `cond` test before refining the environments for its body and fallthrough; `exh` records
/// that a never-`nil` local test already closed the fallthrough, and `tacc` holds pre-joined test-only clause types.
[[nodiscard]] AlVal xa_gtyp_eval_cond(auto cls, auto env, auto arms, auto tacc, auto kstk, auto state, auto dyn, auto exh) {
  if (al_is_null(cls)) {
    return xa_gtyp_join_cond_arms(arms, tacc, exh, env, kstk, state, dyn);
  } else if (al_is_pair(al_head(cls))) {
    return xa_gtyp_eval(
      al_head(al_head(cls)),
      env,
      al_cons(std::vector<AlVal>{int64_t{7}, cls, env, arms, exh, tacc}, kstk),
      state,
      dyn
    );
  } else {
    return xa_gtyp_eval_cond(al_tail(cls), env, arms, tacc, kstk, state, dyn, exh);
  }
}

/// Joins the reachable `cond` bodies after the last reachable test, seeding the accumulator with pre-joined
/// test-only clause types `tacc`; a non-exhaustive `cond` finalizes via `xa-gtyp-join-nonexh`.
[[nodiscard]] AlVal xa_gtyp_join_cond_arms(auto arms, auto tacc, auto exhaustive, auto env, auto kstk, auto state, auto dyn) {
  const auto items = al_reverse(arms);
  if (al_is_null(items)) {
    return xa_gtyp_cont(
      [&]() -> AlVal {
        if (al_equal(tacc, "__err__")) {
          return nullptr;
        } else if (al_truthy(exhaustive)) {
          return tacc;
        } else {
          return xa_gtyp_join_nonexh(tacc, al_head(dyn));
        }
      }(),
      env,
      kstk,
      state,
      dyn
    );
  } else {
    return xa_gtyp_eval(
      al_head(al_head(items)),
      al_tail(al_head(items)),
      al_cons(std::vector<AlVal>{int64_t{1}, tacc, al_tail(items), exhaustive}, kstk),
      state,
      dyn
    );
  }
}

/// Tail-recursive helper pairing each expression in a list with its active generic type environment.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] XaCompAnaPairList<A, B> xa_gtyp_push_pairs_env_loop(std::vector<A> xs, B env, XaCompAnaPairList<A, B> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else {
    return xa_gtyp_push_pairs_env_loop(al_tail(xs), env, al_cons(al_cons(al_head(xs), env), acc));
  }
}

/// Pairs a list of expressions with `env` for sequential generic type evaluation.
template <typename A = AlVal, typename B = AlVal>
[[nodiscard]] XaCompAnaPairList<A, B> xa_gtyp_push_pairs_env(std::vector<A> xs, B env) {
  return xa_gtyp_push_pairs_env_loop(xs, env, nullptr);
}

/// Pairs reachable short-circuit operands with flow-sensitive `then` (for `and`) or `else` (for `or`) refinements.
[[nodiscard]] AlVal xa_gtyp_short_circuit_items(auto args, auto truth, auto env, auto state, auto dyn, auto acc) {
  if (al_is_null(args)) {
    return al_reverse(acc);
  } else {
    const auto val = al_head(args);
    const auto done = al_cons(al_cons(val, env), acc);
    const auto next = xa_gtyp_f64_test_env(val, truth, env, state, al_head(dyn));
    if (al_truthy(next)) {
      const auto nenv = al_if(al_truthy(truth), [&]() { return xa_gtyp_if_then_env(val, al_tail(next), state, dyn); }, [&]() { return xa_gtyp_if_else_env(val, al_tail(next), state, dyn); });
      return xa_gtyp_short_circuit_items(al_tail(args), truth, nenv, state, dyn, done);
    } else {
      return al_reverse(done);
    }
  }
}

/// Explicit-stack scan of tail positions (`if`/`cond`/`case` arms, `let`/`let*`/`progn` bodies) for a literal
/// `lambda`, so a typed `fn` let binding checks such branch lambdas bidirectionally instead of only by unification.
[[nodiscard]] AlVal xa_gtyp_tail_lambda_p(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto e = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(e) && al_is_sym(al_head(e)) && al_truthy(xa_proper_list_p(e))) {
      const auto hn = al_str(al_head(e));
      const auto args = al_tail(e);
      if (al_equal(hn, "lambda")) {
        return true;
      } else if (al_equal(hn, "if")) {
        return xa_gtyp_tail_lambda_p(al_if(al_is_pair(args), [&]() { return xa_rev_prepend(al_tail(args), rem); }, [&]() { return rem; }));
      } else if (al_equal(hn, "progn") || al_equal(hn, "let") || al_equal(hn, "let*")) {
        const auto body = [&]() -> AlVal {
          if (al_equal(hn, "progn")) {
            return args;
          } else if (al_is_pair(args)) {
            return al_tail(args);
          } else {
            return nullptr;
          }
        }();
        return xa_gtyp_tail_lambda_p(al_if(al_is_pair(body), [&]() { return al_cons(xa_gtyp_last_elt(body), rem); }, [&]() { return rem; }));
      } else if (al_equal(hn, "cond") || al_equal(hn, "case")) {
        return xa_gtyp_tail_lambda_p(
          xa_gtyp_push_clause_tails(
            [&]() -> AlVal {
              if (al_equal(hn, "case")) {
                if (al_is_pair(args)) {
                  return al_tail(args);
                } else {
                  return nullptr;
                }
              } else {
                return args;
              }
            }(),
            rem
          )
        );
      } else if (al_equal(hn, "or")) {
        return xa_gtyp_tail_lambda_p(xa_rev_prepend(args, rem));
      } else if (al_equal(hn, "and")) {
        return xa_gtyp_tail_lambda_p(al_if(al_is_pair(args), [&]() { return al_cons(xa_gtyp_last_elt(args), rem); }, [&]() { return rem; }));
      } else {
        return xa_gtyp_tail_lambda_p(rem);
      }
    } else {
      return xa_gtyp_tail_lambda_p(rem);
    }
  }
}

/// Returns the last element of a non-empty proper list.
[[nodiscard]] AlVal xa_gtyp_last_elt(auto xs) {
  if (al_is_null(al_tail(xs))) {
    return al_head(xs);
  } else {
    return xa_gtyp_last_elt(al_tail(xs));
  }
}

/// Pushes the final body expression of every well-formed `cond`/`case` clause onto worklist `rem`.
[[nodiscard]] AlVal xa_gtyp_push_clause_tails(auto cls, auto rem) {
  if (al_is_null(al_is_pair(cls))) {
    return rem;
  } else if (al_is_pair(al_head(cls)) &&
    al_truthy(xa_proper_list_p(al_head(cls))) &&
    al_is_pair(al_tail(al_head(cls)))) {
    return xa_gtyp_push_clause_tails(
      al_tail(cls),
      al_cons(xa_gtyp_last_elt(al_tail(al_head(cls))), rem)
    );
  } else {
    return xa_gtyp_push_clause_tails(al_tail(cls), rem);
  }
}

/// Evaluates sequence operands without propagating their final type, retaining each work charge.
[[nodiscard]] AlVal xa_gtyp_eval_discard_args(auto args, auto env, auto kstk, auto state, auto dyn) {
  if (al_is_null(args)) {
    return xa_gtyp_cont(nullptr, env, kstk, state, dyn);
  } else {
    return xa_gtyp_eval(
      al_head(args),
      env,
      al_cons(std::vector<AlVal>{
        int64_t{4},
        xa_gtyp_push_pairs_env(al_tail(args), env),
        nullptr,
        nullptr,
      }, kstk),
      state,
      dyn
    );
  }
}

/// Types `(catch-return body...)` and `(return-val e)` (`hn`): in gradual mode both return `any`, while under
/// `--strict-types` `return-val` returns bottom `"__err__"` (never returns normally) and `catch-return` returns opaque
/// `"__unk__"` so a dynamic `return-val` cannot forge a nominal, typed pid, or scalar return. The escaped value is
/// always checked as an `any` argument (`xa-gtyp-chk-any-args`).
[[nodiscard]] AlVal xa_gtyp_eval_escape(auto hn, auto args, auto env, auto kstk, auto state, auto dyn) {
  const auto ret = [&]() -> AlVal {
    if (al_truthy(al_at_c<10>(state))) {
      if (al_equal(hn, "return-val")) {
        return "__err__";
      } else {
        return "__unk__";
      }
    } else {
      return nullptr;
    }
  }();
  if (al_is_null(args)) {
    return xa_gtyp_cont(ret, env, kstk, state, dyn);
  } else {
    return xa_gtyp_eval(
      al_head(args),
      env,
      al_cons(std::vector<AlVal>{
        int64_t{4},
        xa_gtyp_push_pairs_env(al_tail(args), env),
        true,
        std::vector<AlVal>{int64_t{12}, ret, env, hn},
      }, kstk),
      state,
      dyn
    );
  }
}

/// `(accessor type)` spec of an ADT `match` field-read marker `(__xa_uniq nil (vec-ref v i) nil (quote spec))`
/// emitted by `xa-mac-adt-fld-proj`, or nil for any other `__xa_uniq` form (Wave-T18 `__xa_` specs included).
[[nodiscard]] AlVal xa_gtyp_mfld_spec(auto args) {
  if (al_is_pair(args) &&
    al_is_null(xa_mty_marker_spec(args)) &&
    al_is_null(al_head(args)) &&
    al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_is_null(al_nth(int64_t{2}, args)) &&
    al_is_pair(al_tail(al_tail(al_tail(args)))) &&
    al_is_null(al_tail(al_tail(al_tail(al_tail(args)))))) {
    const auto q = al_nth(int64_t{3}, args);
    if (al_is_pair(q) &&
      al_equal(al_head(q), al_sym("quote")) &&
      al_is_pair(al_tail(q)) &&
      al_is_pair(al_nth(int64_t{1}, q)) &&
      al_is_sym(al_head(al_nth(int64_t{1}, q))) &&
      al_is_pair(al_tail(al_nth(int64_t{1}, q))) &&
      al_is_str(al_nth(int64_t{1}, al_nth(int64_t{1}, q))) &&
      al_is_null(xa_trdyn_mspec(args))) {
      return al_nth(int64_t{1}, q);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Types an ADT `match` field binder directly against the generated accessor's module signature (`xa-gtyp-apcv-user`),
/// bypassing local lexical shadowing of `acc` because runtime projection lowers to `__xa_b_vec-ref` and never calls
/// the shadowed local. Under `--strict-types`, rigid type parameters evaluate `rhs` directly, while a non-ADT scrutinee
/// or missing accessor binds a fresh opaque rigid type instead of `any`. A matched union holding a newtype over the
/// ADT is refused (`xa-mty-chk-nom-member`): the variant test passes the newtype's erased values too.
[[nodiscard]] AlVal xa_gtyp_eval_mfld(auto rhs, auto spec, auto env, auto kstk, auto state, auto dyn) {
  const auto vs = [&]() -> AlVal {
    if (al_is_pair(rhs) &&
      al_is_pair(al_tail(rhs)) &&
      al_is_sym(al_nth(int64_t{1}, rhs)) &&
      (!(al_is_null(al_nth(int64_t{1}, rhs))))) {
      return al_nth(int64_t{1}, rhs);
    } else {
      return nullptr;
    }
  }();
  const auto acc = al_str(al_head(spec));
  const auto tname = al_nth(int64_t{1}, spec);
  const auto av = al_if(al_is_null(vs), [&]() { return nullptr; }, [&]() { return xa_gtyp_try_atom_val(vs, al_head(env)); });
  const auto vt = al_if(al_is_null(av), [&]() { return nullptr; }, [&]() { return xa_gtyp_deref(al_tail(av), al_head(dyn)); });
  const auto adt_p = ((al_is_str(vt) && al_equal(vt, al_cat("struct:", tname))) ||
    (al_is_pair(vt) && al_equal(al_head(vt), "g") && al_equal(al_nth(int64_t{1}, vt), tname)));
  const auto strict_p = al_at_c<10>(state);
  [[maybe_unused]] const auto _nt = al_if((al_truthy(adt_p) || al_is_null(vt)), [&]() { return true; }, [&]() { return xa_mty_chk_nom_member(vt, tname, xa_mty_cx(state, dyn)); });
  if (al_truthy(strict_p) && al_is_pair(vt) && al_equal(al_head(vt), "tp")) {
    return xa_gtyp_eval(rhs, env, kstk, state, dyn);
  } else if (al_truthy(strict_p) && (!al_is_null(vt)) && (!al_truthy(adt_p))) {
    const auto gid = al_tail(dyn);
    return xa_gtyp_cont(
      al_list("tp", al_cons(nullptr, al_cat("#mf:", al_str(gid)))),
      env,
      kstk,
      state,
      al_cons(al_head(dyn), (gid + int64_t{1}))
    );
  } else if (al_is_null(vs)) {
    if (al_truthy(strict_p)) {
      const auto gid = al_tail(dyn);
      return xa_gtyp_cont(
        al_list("tp", al_cons(nullptr, al_cat("#mf:", al_str(gid)))),
        env,
        kstk,
        state,
        al_cons(al_head(dyn), (gid + int64_t{1}))
      );
    } else {
      return xa_gtyp_cont(nullptr, env, kstk, state, dyn);
    }
  } else {
    const auto ghit = xa_gtyp_raw_signature(acc, state);
    const auto res = xa_gtyp_apcv_user(
      acc,
      al_list(vs),
      al_list(al_if(al_truthy(adt_p), [&]() { return vt; }, [&]() { return nullptr; })),
      env,
      state,
      dyn,
      int64_t{1},
      ghit,
      al_at_c<0>(state),
      al_at_c<2>(state),
      al_at_c<3>(state),
      al_at_c<6>(state)
    );
    if (al_is_null(kstk) && al_is_null(al_at_c<8>(state))) {
      return res;
    } else {
      return xa_gtyp_cont(al_head(res), env, kstk, state, al_tail(res));
    }
  }
}

/// Checks a typed uniqueness/let-annotation wrapper (including bidirectional typed-lambda, effect, and branch checks),
/// preserving parameter static types across contract snapshot wrappers.
[[nodiscard]] AlVal xa_gtyp_eval_uniq(auto args, auto env, auto kstk, auto state, auto dyn) {
  if (al_truthy(xa_mty_marker_spec(args))) {
    return xa_mty_eval(xa_mty_marker_spec(args), args, env, kstk, state, dyn);
  } else if (al_truthy(xa_trdyn_mspec(args))) {
    return xa_trdyn_eval_marker(args, env, kstk, state, dyn);
  } else if (al_truthy(xa_gtyp_mfld_spec(args))) {
    return xa_gtyp_eval_mfld(
      al_nth(int64_t{1}, args),
      xa_gtyp_mfld_spec(args),
      env,
      kstk,
      state,
      dyn
    );
  } else if (al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_truthy(xa_cc_copy_tag_p(al_nth(int64_t{2}, args)))) {
    return xa_gtyp_eval(al_nth(int64_t{1}, al_nth(int64_t{2}, args)), env, kstk, state, dyn);
  } else if (al_is_pair(al_tail(args)) &&
    al_is_pair(al_tail(al_tail(args))) &&
    al_is_pair(al_nth(int64_t{2}, args)) &&
    al_equal(al_head(al_nth(int64_t{2}, args)), al_sym("quote")) &&
    al_is_pair(al_tail(al_nth(int64_t{2}, args)))) {
    const auto rawt = al_nth(int64_t{1}, al_nth(int64_t{2}, args));
    const auto declt = xa_gtyp_raw_eval(rawt, al_at_c<7>(state), al_at_c<3>(state), nullptr);
    const auto rhs = al_nth(int64_t{1}, args);
    if (al_is_pair(declt) &&
      al_equal(al_head(declt), "fn") &&
      al_is_pair(rhs) &&
      al_is_sym(al_head(rhs)) &&
      al_equal(al_str(al_head(rhs)), "lambda") &&
      al_is_pair(al_tail(rhs))) {
      const auto lh = xa_parse_lambda_hdr(al_tail(rhs));
      const auto rawps = al_nth(int64_t{0}, lh);
      const auto hasret = al_nth(int64_t{2}, lh);
      const auto rawret = al_nth(int64_t{3}, lh);
      const auto lbody = al_nth(int64_t{4}, lh);
      const auto fps = al_nth(int64_t{1}, declt);
      const auto fret = al_nth(int64_t{2}, declt);
      const auto deff = xa_gtyp_fn_eff(declt);
      if (!(al_equal(xa_list_len(rawps), xa_list_len(fps)))) {
        throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": let binding expected ", al_cat(xa_gtyp_fmt_eval(declt, al_head(dyn), nullptr), al_cat(", got ", al_cat(al_str(xa_list_len(rawps)), "-arg lambda"))))))));
      } else {
        const auto br = xa_gtyp_bind_lam_expected(rawps, fps, env, state, dyn);
        const auto nenv = al_head(br);
        const auto dyn0 = al_tail(br);
        const auto leff = xa_gtyp_lam_eff_body(lbody, nenv, state, al_head(dyn0));
        [[maybe_unused]] const auto _efchk = [&]() -> AlVal {
          if ((!al_is_null(deff)) && (!(al_truthy(xa_gtyp_eff_sub_p(leff, deff))))) {
            throw std::runtime_error(al_str(al_cat("Capability error in ", al_cat(al_at_c<0>(state), al_cat(": function effect ", al_cat(xa_gtyp_fmt_eff(leff), al_cat(" exceeds expected ", xa_gtyp_fmt_eff(deff))))))));
          } else {
            return true;
          }
        }();
        const auto dyn1 = [&]() -> AlVal {
          if (al_truthy(hasret)) {
            [[maybe_unused]] const auto _rv = xa_gtyp_validate_body_type(rawret, state);
            const auto dret = xa_gtyp_raw_eval(rawret, al_at_c<7>(state), al_at_c<3>(state), nullptr);
            const auto d1 = xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, dret, nullptr), state, dyn0);
            const auto ur = xa_gtyp_unify_one(dret, fret, d1);
            if (al_truthy(al_head(ur))) {
              return al_tail(ur);
            } else {
              throw std::runtime_error(al_str(al_cat("Type error in ", al_cat(al_at_c<0>(state), al_cat(": let binding expected return ", al_cat(xa_gtyp_fmt_eval(fret, al_head(d1), nullptr), al_cat(", got ", xa_gtyp_fmt_eval(dret, al_head(d1), nullptr))))))));
            }
          } else {
            return xa_gtyp_chk_loop(xa_gtyp_chk_push_seq(lbody, nenv, fret, nullptr), state, dyn0);
          }
        }();
        return xa_gtyp_cont(
          xa_gtyp_resolve_eval(declt, al_head(dyn1), nullptr),
          env,
          kstk,
          state,
          dyn1
        );
      }
    } else if (al_is_pair(declt) &&
      al_equal(al_head(declt), "fn") &&
      al_truthy(xa_gtyp_tail_lambda_p(al_list(rhs)))) {
      const auto dyn1 = xa_gtyp_chk_loop(al_list(al_list(rhs, env, declt)), state, dyn);
      return xa_gtyp_cont(
        xa_gtyp_resolve_eval(declt, al_head(dyn1), nullptr),
        env,
        kstk,
        state,
        dyn1
      );
    } else if ((!al_is_null(declt)) &&
      al_is_pair(rhs) &&
      al_is_sym(al_head(rhs)) &&
      al_is_null(xa_gtrec_top_rec_p(declt, al_head(dyn))) &&
      (al_truthy(xa_str_in(al_str(al_head(rhs)), "if", "cond", "case", "progn", "let", "let*", "mv-let")) ||
        (al_equal(al_str(al_head(rhs)), "lambda") &&
          al_truthy([&]() -> AlVal {
            const auto u = xa_gtyp_unwrap_opt(declt, al_head(dyn));
            return (al_is_pair(u) && al_equal(al_head(u), "fn"));
          }())) ||
        (al_equal(al_str(al_head(rhs)), "vec") &&
          al_truthy([&]() -> AlVal {
            const auto u = xa_gtyp_unwrap_opt(declt, al_head(dyn));
            return (al_is_pair(u) && al_equal(al_head(u), "g") && al_equal(al_nth(int64_t{1}, u), "tuple"));
          }())) ||
        (al_equal(al_str(al_head(rhs)), "values") &&
          al_is_pair(declt) &&
          al_equal(al_head(declt), "values")))) {
      const auto dyn1 = xa_gtyp_chk_loop(al_list(al_list(rhs, env, declt)), state, dyn);
      return xa_gtyp_cont(
        xa_gtyp_resolve_eval(declt, al_head(dyn1), nullptr),
        env,
        kstk,
        state,
        dyn1
      );
    } else {
      return xa_gtyp_eval(
        rhs,
        env,
        al_cons(std::vector<AlVal>{int64_t{11}, declt, env, rhs}, kstk),
        state,
        dyn
      );
    }
  } else if (al_is_pair(al_tail(args))) {
    return xa_gtyp_eval(al_nth(int64_t{1}, args), env, kstk, state, dyn);
  } else {
    return xa_gtyp_cont(nullptr, env, kstk, state, dyn);
  }
}

/// Fast zero-frame evaluator for atomic arguments (literals and non-scheme local variables); returns `('ok . typ)` or `nil`.
[[nodiscard]] AlVal xa_gtyp_try_atom_val(auto e, auto lex) {
  if (al_is_null(e)) {
    return al_cons(al_sym("ok"), "nil");
  } else if (al_is_f64(e)) {
    return al_cons(al_sym("ok"), "f64");
  } else if (al_is_int(e)) {
    if (al_truthy(xa_fixnum_fits(e))) {
      return al_cons(al_sym("ok"), "i64");
    } else if ((e >= int64_t{-9223372036854775807LL-1}) && (e <= int64_t{9223372036854775807LL})) {
      return al_cons(al_sym("ok"), "i64b");
    } else {
      return al_cons(al_sym("ok"), "int");
    }
  } else if (al_is_str(e)) {
    return al_cons(al_sym("ok"), "str");
  } else if (al_is_sym(e)) {
    const auto nm = al_str(e);
    const auto bh = xa_avl_get(nm, lex);
    if (!al_is_null(bh)) {
      const auto typ = al_tail(bh);
      if (al_is_pair(typ) && al_equal(al_head(typ), "poly")) {
        return nullptr;
      } else if (al_is_null(typ)) {
        return sexp(al_sym("ok"));
      } else {
        return al_cons(al_sym("ok"), typ);
      }
    } else if (al_eq(e, true)) {
      return al_cons(al_sym("ok"), "bool");
    } else {
      return nullptr;
    }
  } else if (al_is_null(al_is_pair(e))) {
    return al_cons(al_sym("ok"), nullptr);
  } else {
    return nullptr;
  }
}

