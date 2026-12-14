// [Alien pure view (cpp) | 76 fns, 0 structs | 30 effectful]
// effects: sys-exec=2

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline AlVal al_print(const AlVal&) { return nullptr; }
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
inline int64_t al_bytes_skip_ws(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c == 32 || c == 9 || c == 10 || c == 13) ++i; else break;
  }
  return i;
}
inline int64_t al_bytes_scan_atom(const std::string& s, int64_t i) {
  while (i >= 0 && static_cast<std::size_t>(i) < s.size()) {
    const unsigned char c = static_cast<unsigned char>(s[static_cast<std::size_t>(i)]);
    if (c <= 32 || c == '(' || c == ')' || c == '"' || c == ';') break;
    ++i;
  }
  return i;
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }

[[nodiscard]] XacResult<AlVal> xac_parse_lisp(std::string src);
[[nodiscard]] bool xac_is_delim(int64_t cc);

/// Return true iff source text src contains none of the conservative actor/import/socket needles.
[[nodiscard]] bool xac_acr_no_needles_p(std::string src, XacStrlist needles) {
  if (al_is_null(needles)) {
    return true;
  } else if (al_string_find(src, al_head(needles), int64_t{0}) >= int64_t{0}) {
    return false;
  } else {
    return xac_acr_no_needles_p(src, al_tail(needles));
  }
}

/// Conservatively check whether single-file source path is strictly actor-free for stock delegation under --acr.
/// The reader folds ASCII case in every symbol (`SPAWN`, `|Import|` and `DefMacro` name the lowercase forms), so the
/// lowercase needles are matched against an ASCII-lowercased copy of the source.
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_acr_source_actor_free_p(std::string path) {
  const auto r = al_try([=]() -> AlVal {
    return al_read_file(path);
  });
  if (!(al_eq(al_at_c<0>(r), al_sym("ok")))) {
    return false;
  } else {
    return xac_acr_no_needles_p(
      al_string_downcase(al_at_c<1>(r)),
      al_list(
        "import",
        "load",
        "include",
        "require",
        "defmacro",
        "spawn",
        "self",
        "send",
        "recv",
        "receive",
        "monitor",
        "!actors",
        "supervisor",
        "link",
        "unlink",
        "trap-exit",
        "exit-actor",
        "epoll",
        "__acr",
        "acr-",
        "acr_",
        "unix-",
        "node-",
        "future",
        "pmap",
        "pfold",
        "par-run",
        "par-let",
        "proc-",
        "sys-exec",
        "read-line",
        "mmap-file",
        "xa-jit"
      )
    );
  }
}

/// Extract canonical manifest-safe file paths from resolved `(path . src)` pairs, returning nil if any path has CR/LF.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_xao_pair_paths_loop(std::vector<XacStrpair> pairs, XacStrlist acc) {
  if (al_list_empty(pairs)) {
    return al_reverse(acc);
  } else {
    const auto raw = al_head(al_head(pairs));
    const auto p = al_or(xac_realpath(raw), [&]() -> AlVal { return raw; });
    if ((al_string_find(p, "\n", int64_t{0}) >= int64_t{0}) ||
      (al_string_find(p, "\r", int64_t{0}) >= int64_t{0})) {
      return nullptr;
    } else {
      return xac_xao_pair_paths_loop(al_tail(pairs), al_cons(p, acc));
    }
  }
}

/// Ordered list of all output-affecting option keys hashed into `--mod-cache` Layer-3 keys.
// local
[[nodiscard]] XacStrlist xac_mc_hashed_opt_keys() {
  return al_list(
    "target",
    "o0",
    "o2",
    "opt-size",
    "o1-set",
    "shake",
    "no-shake",
    "caps",
    "pure",
    "strict-types",
    "no-typecheck",
    "strict-c-abi",
    "win64-leaf-tier2",
    "check-contracts",
    "lib",
    "lib-prefix",
    "lib-tc",
    "freestanding",
    "minos",
    "sdk-version",
    "android-api",
    "a64-lse",
    "a64-dotprod",
    "gc-size",
    "gc-max-heap",
    "fp-contract",
    "acr",
    "runtime-set",
    "acr-coop",
    "acr-rt-qos",
    "acr-workers",
    "no-actor-fastpath",
    "acr-fastpath",
    "opt",
    "opt-laws",
    "opt-bin",
    "trace",
    "wasm-no-eh",
    "wasm-no-simd",
    "wasm-no-tail-call",
    "wasm-compact",
    "wasm-strip",
    "wasm-import-memory",
    "wasm-embedded",
    "wasm-min-pages",
    "wasm-max-pages",
    "wasm-stack-size"
  );
}

/// Driver/routing option keys that do not alter compiled output bytes (safe to ignore in Layer-3 keys).
// local
[[nodiscard]] XacStrlist xac_mc_driver_opt_keys() {
  return al_list(
    "file",
    "bin",
    "out-obj",
    "mod-cache",
    "lib-dir",
    "compiler",
    "json",
    "no-macro-cache",
    "fast",
    "native",
    "orig-file",
    "target-set",
    "_mc-dir",
    "_mc-comp-fp"
  );
}

/// Deny-by-default check: every active option in `opts` must be explicitly allowlisted for Layer-3 caching.
// local
[[nodiscard]] bool xac_mc_opts_allowed_loop(XacOpts opts, XacStrlist ks, XacStrlist hashed, XacStrlist driver) {
  if (al_is_null(ks)) {
    return true;
  } else {
    const auto k = al_head(ks);
    if (al_is_null(al_get(opts, k))) {
      return xac_mc_opts_allowed_loop(opts, al_tail(ks), hashed, driver);
    } else if (al_truthy(xac_str_list_contains_p(hashed, k)) ||
      al_truthy(xac_str_list_contains_p(driver, k))) {
      return xac_mc_opts_allowed_loop(opts, al_tail(ks), hashed, driver);
    } else {
      return false;
    }
  }
}

/// True when `opts` is a pure single-output build with only allowlisted keys (fails closed on `--opt-stats`, `--run`, `-g`, etc.).
// local
[[nodiscard]] bool xac_mc_art_eligible_p(XacOpts opts) {
  const auto out_p = al_or(al_get(opts, "out-obj"), [&]() -> AlVal { return al_get(opts, "bin"); });
  return (al_is_str(out_p) &&
    (al_len(out_p) > int64_t{0}) &&
    xac_mc_opts_allowed_loop(
      opts,
      al_map_keys(opts),
      xac_mc_hashed_opt_keys(),
      xac_mc_driver_opt_keys()
    ));
}

/// Canonical string encoding of one option key/value pair for `--mod-cache` key derivation.
// local
[[nodiscard]] std::string xac_mc_opt_str(XacOpts opts, std::string k) {
  const auto v = al_get(opts, k);
  if (al_is_null(v)) {
    return "";
  } else if (al_eq(v, true)) {
    return al_cat(k, "=1\n");
  } else if (al_is_str(v)) {
    return al_cat(k, "=", v, "\n");
  } else {
    return al_cat(k, "=", al_str(v), "\n");
  }
}

/// Build the canonical frontend/target/codegen flags digest string for `--mod-cache` Layer-3 isolation.
// local
[[nodiscard]] std::string xac_mc_art_flags_loop(XacOpts opts, XacStrlist ks, XacStrlist acc) {
  if (al_is_null(ks)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xac_mc_art_flags_loop(
      opts,
      al_tail(ks),
      al_cons(xac_mc_opt_str(opts, al_head(ks)), acc)
    );
  }
}

/// Digest `--opt` external inputs (`alien-opt` binary SHA-256 and `--opt-laws` file content SHA-256); nil fails closed.
// local
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_mc_opt_extra_fp(XacOpts opts, std::string mc_dir, std::string self_dir) {
  if (al_is_null(al_get(opts, "opt"))) {
    return "";
  } else {
    const auto ob = xac_resolve_opt_bin(opts, self_dir);
    if (al_is_null(al_head(ob))) {
      return nullptr;
    } else {
      const auto ofp = xac_mc_comp_fp(mc_dir, al_tail(ob));
      if (!al_is_str(ofp)) {
        return nullptr;
      } else {
        const auto lp = al_get(opts, "opt-laws");
        if (al_is_null(lp)) {
          return al_cat("opt-bin-fp=", ofp, "\n");
        } else {
          const auto lr = al_try([=]() -> AlVal {
            return al_read_file(lp);
          });
          if (al_eq(al_at_c<0>(lr), al_sym("ok")) && al_is_str(al_at_c<1>(lr))) {
            return al_cat("opt-bin-fp=", ofp, "\nopt-laws-sha=", xac_macro_digest(al_at_c<1>(lr)), "\n");
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Compute the strict SHA-256 Layer-3 cache key (binding CLI self-fp, compiler fp, opt inputs, all flags, and source bytes), or nil.
// local
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xac_mc_art_key(XacOpts opts, std::string mc_dir, std::string self_fp, std::string comp_fp, std::string self_dir, std::string src) {
  const auto opt_extra = xac_mc_opt_extra_fp(opts, mc_dir, self_dir);
  if (al_is_null(opt_extra)) {
    return nullptr;
  } else {
    const auto fstr = xac_mc_art_flags_loop(
      opts,
      xac_mc_hashed_opt_keys(),
      al_list(((!(al_is_null(al_get(opts, "out-obj")))) ? "kind=obj\n" : "kind=elf\n"))
    );
    return xac_macro_digest(al_cat("ALNMC3\n", self_fp, "\n", comp_fp, "\n", opt_extra, fstr, "\n", al_str(al_len(src)), "\n", xac_macro_digest(src)));
  }
}

/// Read and verify a private mode-0600 `ALNMC3` cached binary artifact bound to `key`; returns raw bytes or nil.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_mc_art_read(std::string path, std::string key) {
  const auto st = xac_try_lstat(path);
  if (!(al_truthy(st) &&
    (al_nth(int64_t{2}, st) == int64_t{33152}) &&
    (al_head(st) <= int64_t{134217728}))) {
    return nullptr;
  } else {
    const auto r = al_try([=]() -> AlVal {
      return al_read_file(path);
    });
    if (!(al_eq(al_at_c<0>(r), al_sym("ok")) && al_is_str(al_at_c<1>(r)))) {
      return nullptr;
    } else {
      const auto raw = al_at_c<1>(r);
      const auto n = al_len(raw);
      if ((n < int64_t{74}) ||
        (!(al_equal(al_sub(raw, int64_t{0}, int64_t{7}), "ALNMC3\n"))) ||
        (!(al_at(raw, int64_t{71}) == int64_t{10}))) {
        return nullptr;
      } else {
        const auto csum = al_sub(raw, int64_t{7}, int64_t{71});
        const auto nl3 = al_bytes_find_byte(raw, int64_t{72}, int64_t{10});
        if ((nl3 < int64_t{73}) || (al_fx_add(nl3, int64_t{1}) >= n)) {
          return nullptr;
        } else {
          const auto dlen = al_sub(raw, int64_t{72}, nl3);
          const auto payload = al_sub(raw, al_fx_add(nl3, int64_t{1}), n);
          const auto want = xac_macro_digest(al_cat("ALNMC3-SUM\n", key, "\n", payload));
          if (al_equal(al_str(al_len(payload)), dlen) && al_equal(want, csum)) {
            return payload;
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Atomically write a key-bound mode-0600 `ALNMC3` artifact via random UUID temp + `sys-rename` + bounded pruning.
// local
// effects: (!fs !try)
[[nodiscard]] AlVal xac_mc_art_write(std::string dir, std::string path, std::string key, std::string payload) {
  const auto id = xac_read_proc_uuid();
  if (al_is_null(id)) {
    return nullptr;
  } else {
    const auto csum = xac_macro_digest(al_cat("ALNMC3-SUM\n", key, "\n", payload));
    const auto hdr = al_cat("ALNMC3\n", csum, "\n", al_str(al_len(payload)), "\n");
    const auto body = al_bytes_concat(al_list(hdr, payload));
    const auto tmp = xac_path_join(dir, al_cat(".tmp.", id, ".mc3"));
    const auto wr = al_try([=]() -> AlVal {
      return al_and(
        bytes_write_file(body, tmp, int64_t{384}),
        [&]() -> AlVal {
          return sys_rename(tmp, path);
        }
      );
    });
    if (al_eq(al_at_c<0>(wr), al_sym("ok")) && al_truthy(al_at_c<1>(wr))) {
      return xac_mc_prune_dir(dir, path);
    } else {
      (void)(al_try([=]() -> AlVal {
        return al_sys_unlink(tmp);
      }));
      return nullptr;
    }
  }
}

/// Atomically publish a Layer-3 cache hit via zero-fork CSPRNG sibling staging + `sys-rename` when the parent directory
/// is safe (falling back to a private staging dir), never following output symlinks.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] int64_t xac_mc_publish_hit(XacOpts opts, std::string art_hit, AlVal bpair, int64_t t0) {
  const auto is_obj = (!(al_is_null(al_get(opts, "out-obj"))));
  const auto out_p = al_if(al_truthy(is_obj), [&]() { return al_get(opts, "out-obj"); }, [&]() { return al_get(opts, "bin"); });
  const auto mode = (al_truthy(is_obj) ? int64_t{420} : int64_t{493});
  const auto pdir = xac_dirname(out_p);
  const auto uuid = al_if(al_truthy(xac_staging_dir_safe_for_file_p(pdir)), [&]() { return xac_read_proc_uuid(); }, [&]() { return nullptr; });
  const auto fast_tmp = al_if(al_truthy(uuid), [&]() { return xac_path_join(pdir, al_cat(".alien-out.", uuid)); }, [&]() { return nullptr; });
  if (al_is_str(fast_tmp) && al_is_null(xac_try_lstat(fast_tmp))) {
    const auto wr = al_try([=]() -> AlVal {
      return al_and(
        bytes_write_file(art_hit, fast_tmp, mode),
        [&]() -> AlVal {
          return sys_rename(fast_tmp, out_p);
        }
      );
    });
    const auto ok = al_and(al_eq(al_at_c<0>(wr), al_sym("ok")), [&]() -> AlVal { return al_at_c<1>(wr); });
    [[maybe_unused]] const auto _ul = [&]() -> AlVal {
      if (al_truthy(ok)) {
        return nullptr;
      } else {
        return al_try([=]() -> AlVal {
          return al_sys_unlink(fast_tmp);
        });
      }
    }();
    [[maybe_unused]] const auto _cb = xac_cleanup_bundle(bpair);
    if (al_truthy(ok)) {
      (void)(xac_emit_build_ok_sized(opts, out_p, "mod-cache", "", t0, al_len(art_hit)));
      return int64_t{0};
    } else {
      return xac_err_opts(
        opts,
        "compile",
        al_cat("could not publish output: ", out_p),
        int64_t{1},
        t0
      );
    }
  } else {
    return xac_let_ok_with(
      e(
        [&]() -> AlVal {
          (void)(xac_cleanup_bundle(bpair));
          return xac_err_opts(opts, "compile", e, int64_t{1}, t0);
        }()
      ),
      tmp_dir(xac_build_staging_dir(out_p))(),
      [&]() -> AlVal {
        const auto staged = xac_path_join(tmp_dir, "out.bin");
        const auto wr = al_try([=]() -> AlVal {
          return al_and(
            bytes_write_file(art_hit, staged, mode),
            [&]() -> AlVal {
              return sys_rename(staged, out_p);
            }
          );
        });
        [[maybe_unused]] const auto _rm = xac_rm_temp_dir(tmp_dir);
        [[maybe_unused]] const auto _cb = xac_cleanup_bundle(bpair);
        if (al_eq(al_at_c<0>(wr), al_sym("ok")) && al_truthy(al_at_c<1>(wr))) {
          (void)(xac_emit_build_ok_sized(opts, out_p, "mod-cache", "", t0, al_len(art_hit)));
          return int64_t{0};
        } else {
          return xac_err_opts(
            opts,
            "compile",
            al_cat("could not publish output: ", out_p),
            int64_t{1},
            t0
          );
        }
      }()
    );
  }
}

/// Execute the miss path for `--file`: run optional E-Graph opt / Tier-2 macro pass (reusing `pre-src` when non-nil),
/// compile, and publish Layer-3 artifact.
// local
// effects: (!io !fs !net !exec !try)
[[nodiscard]] int64_t xac_compile_staged_miss(XacOpts eff_opts, std::string compiler, std::string self_dir, int64_t t0, AlVal mc_dir, AlVal comp_fp, AlVal art_key, AlVal art_path, std::string eff_work_path, AlVal bpair, AlVal direct_stage, AlVal pre_src) {
  const auto opts_mc = al_if((al_is_str(mc_dir) && al_is_str(comp_fp)), [&]() { return al_put(al_put(eff_opts, "_mc-dir", mc_dir), "_mc-comp-fp", comp_fp); }, [&]() { return eff_opts; });
  const auto opts_w = al_put(al_put(opts_mc, "orig-file", xac_orig_label(eff_opts, "file")), "file", eff_work_path);
  const auto rc = [&]() -> AlVal {
    if (al_truthy(al_get(opts_w, "opt"))) {
      return xac_let_tagged(
        e(
          [&]() -> AlVal {
            (void)(xac_cleanup_source_stage(direct_stage));
            (void)(xac_cleanup_bundle(bpair));
            return xac_err_opts(opts_w, "opt", e, int64_t{1}, t0);
          }()
        ),
        al_sym("expanded"),
        mac_path,
        mpair,
        xac_macro_source_input_src(
          opts_w,
          al_cons(nullptr, compiler),
          eff_work_path,
          bpair,
          true,
          pre_src
        ),
        xac_let_ok_with(
          e(
            [&]() -> AlVal {
              (void)(xac_cleanup_mac(mpair));
              (void)(xac_cleanup_source_stage(direct_stage));
              (void)(xac_cleanup_bundle(bpair));
              return xac_err_opts(opts_w, "opt", e, int64_t{1}, t0);
            }()
          ),
          (opt_pair(xac_run_egraph_opt(opts_w, self_dir, mac_path)))(),
          [&]() -> AlVal {
            const auto r2 = xac_do_compile_with(al_put(opts_w, "file", al_tail(opt_pair)), compiler, self_dir, t0);
            (void)(xac_cleanup_opt_pair(opt_pair));
            (void)(xac_cleanup_mac(mpair));
            (void)(xac_cleanup_source_stage(direct_stage));
            (void)(xac_cleanup_bundle(bpair));
            return r2;
          }()
        )
      );
    } else {
      const auto mac = xac_macro_compile_input_src(
        opts_w,
        al_cons(nullptr, compiler),
        eff_work_path,
        bpair,
        pre_src
      );
      const auto mpair = al_if(al_eq(al_head(mac), al_sym("expanded")), [&]() { return al_tail(mac); }, [&]() { return nullptr; });
      const auto run_opts = al_if(al_truthy(mpair), [&]() { return al_put(opts_w, "file", al_tail(mpair)); }, [&]() { return opts_w; });
      const auto r2 = xac_do_compile_with(run_opts, compiler, self_dir, t0);
      (void)(xac_cleanup_mac(mpair));
      (void)(xac_cleanup_source_stage(direct_stage));
      (void)(xac_cleanup_bundle(bpair));
      return r2;
    }
  }();
  if ((rc == int64_t{0}) && al_is_str(art_path) && al_is_str(art_key) && al_is_str(mc_dir)) {
    const auto out_p = al_or(al_get(eff_opts, "out-obj"), [&]() -> AlVal { return al_get(eff_opts, "bin"); });
    const auto rd = al_try([=]() -> AlVal {
      return al_read_file(out_p);
    });
    if (al_eq(al_at_c<0>(rd), al_sym("ok")) && al_is_str(al_at_c<1>(rd))) {
      (void)(xac_mc_art_write(mc_dir, art_path, art_key, al_at_c<1>(rd)));
    }
  }
  return rc;
}

/// Compile a single --file input via import bundling + optional `--mod-cache` (single batched stat, zero-disk-write Layer-3 hit).
// local
// effects: (!io !fs !net !exec !try)
[[nodiscard]] int64_t xac_do_compile_bundled(XacOpts eff_opts, std::string file_p, std::string compiler, std::string self_dir, int64_t t0, bool lib_ok) {
  const auto mc_res = xac_mc_resolve_dir_checked(eff_opts);
  if (al_eq(al_head(mc_res), al_sym("err"))) {
    return xac_err_opts(eff_opts, "compile", al_tail(mc_res), int64_t{1}, t0);
  } else {
    const auto mc_dir = al_if(al_eq(al_head(mc_res), al_sym("ok")), [&]() { return al_tail(mc_res); }, [&]() { return nullptr; });
    const auto fps = al_if(al_is_str(mc_dir), [&]() { return xac_mc_dual_fps(mc_dir, compiler); }, [&]() { return nullptr; });
    const auto comp_rec = al_if(al_truthy(fps), [&]() { return al_at_c<0>(fps); }, [&]() { return nullptr; });
    const auto comp_fp = al_if(al_truthy(comp_rec), [&]() { return al_at_c<2>(comp_rec); }, [&]() { return nullptr; });
    const auto self_fp = al_if(al_truthy(fps), [&]() { return al_at_c<1>(fps); }, [&]() { return nullptr; });
    const auto pre_mc = al_if((al_is_str(mc_dir) && al_is_str(self_fp)), [&]() { return al_cons(al_sym("ok"), al_cons(mc_dir, self_fp)); }, [&]() { return al_cons(al_sym("off"), nullptr); });
    const auto art_elig = (al_is_str(self_fp) && al_is_str(comp_fp) && xac_mc_art_eligible_p(eff_opts));
    const auto bres = xac_prepare_bundle_src_opt(
      eff_opts,
      file_p,
      lib_ok,
      self_dir,
      al_cons(nullptr, compiler),
      pre_mc,
      comp_rec,
      (!al_truthy(art_elig)),
      true
    );
    if (al_eq(al_head(bres), al_sym("err"))) {
      return xac_err_opts(eff_opts, "compile", al_tail(bres), int64_t{1}, t0);
    } else if (al_eq(al_head(bres), al_sym("raw")) || al_eq(al_head(bres), al_sym("direct-src"))) {
      const auto is_dir = al_eq(al_head(bres), al_sym("direct-src"));
      const auto raw_src = al_if(al_truthy(is_dir), [&]() { return al_tail(al_tail(bres)); }, [&]() { return al_at_c<2>(al_tail(bres)); });
      const auto art_key = xac_mc_art_key(eff_opts, mc_dir, self_fp, comp_fp, self_dir, raw_src);
      const auto art_path = al_if(al_is_str(art_key), [&]() { return xac_path_join(mc_dir, al_cat("art_", art_key, ".mc3")); }, [&]() { return nullptr; });
      const auto art_hit = al_if(al_is_str(art_path), [&]() { return xac_mc_art_read(art_path, art_key); }, [&]() { return nullptr; });
      if (al_is_str(art_hit)) {
        return xac_mc_publish_hit(eff_opts, art_hit, nullptr, t0);
      } else {
        const auto mv = [&]() -> AlVal {
          if (al_truthy(is_dir)) {
            return nullptr;
          } else {
            const auto rv = al_tail(bres);
            return xac_finish_bundle_macros(
              eff_opts,
              self_dir,
              al_cons(nullptr, compiler),
              comp_rec,
              al_at_c<0>(rv),
              al_at_c<1>(rv)
            );
          }
        }();
        const auto work_src = al_if(al_truthy(is_dir), [&]() { return raw_src; }, [&]() { return al_at_c<3>(mv); });
        const auto st_res = al_if(((!al_truthy(is_dir)) || al_is_str(art_key)), [&]() { return xac_stage_source(work_src); }, [&]() { return al_cons(true, nullptr); });
        if (!al_truthy(al_head(st_res))) {
          return xac_err_opts(eff_opts, "compile", al_tail(st_res), int64_t{1}, t0);
        } else {
          const auto st_pair = al_tail(st_res);
          const auto bpair = al_if(al_truthy(is_dir), [&]() { return nullptr; }, [&]() { return al_cons(std::vector<AlVal>{st_pair, al_at_c<0>(mv), al_at_c<1>(mv), al_at_c<2>(mv)}, al_tail(st_pair)); });
          const auto direct_stage = al_if(al_truthy(is_dir), [&]() { return st_pair; }, [&]() { return nullptr; });
          const auto eff_work_path = al_if(al_truthy(st_pair), [&]() { return al_tail(st_pair); }, [&]() { return al_head(al_tail(bres)); });
          return xac_compile_staged_miss(
            eff_opts,
            compiler,
            self_dir,
            t0,
            mc_dir,
            comp_fp,
            art_key,
            art_path,
            eff_work_path,
            bpair,
            direct_stage,
            al_if(al_truthy(is_dir), [&]() { return raw_src; }, [&]() { return work_src; })
          );
        }
      }
    } else if (al_eq(al_head(bres), al_sym("direct-fast"))) {
      return xac_compile_staged_miss(
        eff_opts,
        compiler,
        self_dir,
        t0,
        mc_dir,
        comp_fp,
        nullptr,
        nullptr,
        al_head(al_tail(bres)),
        nullptr,
        nullptr,
        al_tail(al_tail(bres))
      );
    } else {
      const auto is_b = al_eq(al_head(bres), al_sym("bundled"));
      const auto bpair = al_if(al_truthy(is_b), [&]() { return al_tail(bres); }, [&]() { return nullptr; });
      const auto work_path = al_if(al_truthy(is_b), [&]() { return al_tail(bpair); }, [&]() { return al_tail(bres); });
      return xac_compile_staged_miss(
        eff_opts,
        compiler,
        self_dir,
        t0,
        mc_dir,
        comp_fp,
        nullptr,
        nullptr,
        work_path,
        bpair,
        nullptr,
        nullptr
      );
    }
  }
}

/// Compile a single --file input, routing through XAO dependency caching or import bundling + optional macro/E-Graph passes.
// local
// effects: (!io !fs !net !exec !try)
[[nodiscard]] int64_t xac_do_compile_file_ex(XacOpts opts, std::string file_p, std::string compiler, std::string self_dir, int64_t t0, bool lib_ok) {
  const auto want_xao = ((!(al_is_null(al_get(opts, "xao-cache")))) || (!(al_is_null(al_get(opts, "auto-xao")))));
  const auto acr_fp = al_and(
    al_get(opts, "acr"),
    [&]() -> AlVal {
      return ((!al_truthy(want_xao)) &&
        al_is_null(al_get(opts, "acr-coop")) &&
        al_is_null(al_get(opts, "acr-rt-qos")) &&
        al_is_null(al_get(opts, "acr-workers")) &&
        al_is_null(al_get(opts, "no-actor-fastpath")) &&
        (!al_truthy(xac_a64_target_p(opts))) &&
        (!al_truthy(xac_apple_target_p(opts))) &&
        xac_acr_source_actor_free_p(file_p));
    }
  );
  const auto opts0 = al_if(al_truthy(acr_fp), [&]() { return al_put(opts, "acr-fastpath", true); }, [&]() { return opts; });
  const auto eff_opts = al_if((al_truthy(al_get(opts0, "auto-xao")) && al_is_null(al_get(opts0, "xao-cache"))), [&]() { return al_put(opts0, "xao-cache", xac_path_join(xac_dirname(file_p), ".alien_xao_cache")); }, [&]() { return opts0; });
  const auto xao_dir = al_get(eff_opts, "xao-cache");
  const auto use_xao = ((!al_is_null(xao_dir)) && al_is_null(al_get(eff_opts, "opt")));
  if (al_truthy(use_xao)) {
    const auto sec_err = xac_unsupported_xao_flags_err(
      eff_opts,
      (al_truthy(al_get(eff_opts, "auto-xao")) ? "--auto-xao" : "--xao-cache")
    );
    if (!al_is_null(sec_err)) {
      return xac_err_opts(eff_opts, "compile", sec_err, int64_t{1}, t0);
    } else {
      const auto dres = xac_resolve_entry_deps_ex(eff_opts, file_p, lib_ok);
      if (al_eq(al_head(dres), al_sym("err"))) {
        return xac_err_opts(eff_opts, "compile", al_tail(dres), int64_t{1}, t0);
      } else if (al_eq(al_head(dres), al_sym("direct"))) {
        const auto abs_f = al_or(xac_realpath(file_p), [&]() -> AlVal { return file_p; });
        return xac_do_compile_with(
          al_put(al_put(eff_opts, "xao-files", al_list(abs_f)), "xao-nan-fallback", true),
          compiler,
          self_dir,
          t0
        );
      } else {
        const auto xpaths = xac_xao_pair_paths_loop(al_tail(dres), nullptr);
        if (!al_is_null(xpaths)) {
          return xac_do_compile_with(
            al_put(al_put(al_put(eff_opts, "orig-file", xac_orig_label(eff_opts, "file")), "xao-files", xpaths), "xao-nan-fallback", true),
            compiler,
            self_dir,
            t0
          );
        } else {
          const auto bsrc = xac_concat_pair_contents_loop(al_tail(dres), nullptr);
          return xac_let_ok_with(
            e(xac_err_opts(eff_opts, "compile", e, int64_t{1}, t0)),
            (cached(xac_ensure_bundle_cached(xao_dir, bsrc)))(),
            xac_do_compile_with(
              al_put(al_put(al_put(eff_opts, "orig-file", xac_orig_label(eff_opts, "file")), "xao-files", al_list(cached)), "xao-nan-fallback", true),
              compiler,
              self_dir,
              t0
            )
          );
        }
      }
    }
  } else {
    return xac_do_compile_bundled(eff_opts, file_p, compiler, self_dir, t0, lib_ok);
  }
}

/// Compile a single --file input, routing through XAO dependency caching or import bundling + optional macro/E-Graph passes.
// effects: (!io !fs !net !exec !try)
[[nodiscard]] int64_t xac_do_compile_file(XacOpts opts, std::string file_p, std::string compiler, std::string self_dir, int64_t t0) {
  return xac_do_compile_file_ex(opts, file_p, compiler, self_dir, t0, false);
}

/// Compare precomputed stat tuples for output and input, falling back to realpath / test -ef only when size/mtime/mode match.
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_output_alias_sts_p(AlVal output, AlVal out_st, AlVal input, AlVal in_st) {
  if (al_is_null(output) || al_is_null(out_st) || al_is_null(input) || al_is_null(in_st)) {
    return false;
  } else if ((!(al_equal(al_nth(int64_t{0}, out_st), al_nth(int64_t{0}, in_st)))) ||
    (!(al_equal(al_nth(int64_t{1}, out_st), al_nth(int64_t{1}, in_st)))) ||
    (!(al_nth(int64_t{2}, out_st) == al_nth(int64_t{2}, in_st)))) {
    return false;
  } else {
    const auto ro = xac_realpath(output);
    const auto ri = xac_realpath(input);
    if (al_truthy(ro) && al_truthy(ri) && al_equal(ro, ri)) {
      return true;
    } else {
      return (al_head(al_sys_exec(al_list("/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", output, input), "")) == int64_t{0});
    }
  }
}

/// Check whether output (with precomputed sys-stat tuple out-st) aliases input, falling back to shell test -ef only for distinct canonical paths sharing size/mtime/mode (hard links).
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_output_alias_st_p(AlVal output, AlVal out_st, AlVal input) {
  if (al_is_null(output) || al_is_null(out_st) || al_is_null(input)) {
    return false;
  } else {
    return xac_output_alias_sts_p(output, out_st, input, xac_try_stat(input));
  }
}

/// Check whether two existing paths refer to the same file without forking in the common non-hardlink case.
// effects: (!fs-ro !exec !try)
[[nodiscard]] bool xac_output_alias_p(AlVal output, AlVal input) {
  if (al_is_null(output) || al_is_null(input)) {
    return false;
  } else {
    return xac_output_alias_st_p(output, xac_try_stat(output), input);
  }
}

/// Scan every non-comment manifest entry to ensure a build output path does not alias any manifest input file.
// effects: (!exec !fs-ro !try)
[[nodiscard]] bool xac_manifest_output_alias_loop(std::string text, int64_t pos, std::string output, AlVal out_st, AlVal man_dir) {
  if (pos >= al_len(text)) {
    return false;
  } else {
    const auto nl = al_string_find(text, "\n", pos);
    const auto end = al_if((nl < int64_t{0}), [&]() { return al_len(text); }, [&]() { return nl; });
    const auto entry = xac_trim(al_sub(text, pos, end));
    if ((al_len(entry) > int64_t{0}) &&
      (!(al_at_c<0>(entry) == int64_t{35})) &&
      xac_output_alias_st_p(
        output,
        out_st,
        [&]() -> AlVal {
          if (al_truthy(man_dir) &&
            (!al_truthy(xac_abs_path_p(entry))) &&
            (!al_truthy(xac_regular_file_p(entry)))) {
            return xac_path_join(man_dir, entry);
          } else {
            return entry;
          }
        }()
      )) {
      return true;
    } else {
      return xac_manifest_output_alias_loop(
        text,
        al_fx_add(end, int64_t{1}),
        output,
        out_st,
        man_dir
      );
    }
  }
}

/// Check whether a proposed build output aliases the compiler, source, manifest, or manifest members, reusing cached stat tuples.
// local
// effects: (!exec !fs-ro !try)
[[nodiscard]] bool xac_build_output_alias_with_st_p(XacOpts opts, AlVal output, std::string compiler, AlVal comp_st, AlVal file_st) {
  if (al_is_null(output)) {
    return false;
  } else {
    const auto out_st = xac_try_stat(output);
    if (al_is_null(out_st)) {
      return false;
    } else {
      const auto manifest = al_get(opts, "manifest");
      const auto file_p = al_get(opts, "file");
      return (al_truthy((al_is_null(comp_st) ? xac_output_alias_st_p(output, out_st, compiler) : xac_output_alias_sts_p(output, out_st, compiler, comp_st))) ||
        al_truthy([&]() -> AlVal {
          if (al_is_null(file_p)) {
            return nullptr;
          } else if (al_is_null(file_st)) {
            return xac_output_alias_st_p(output, out_st, file_p);
          } else {
            return xac_output_alias_sts_p(output, out_st, file_p, file_st);
          }
        }()) ||
        xac_output_alias_st_p(output, out_st, manifest) ||
        (al_truthy(manifest) &&
          al_truthy([&]() -> AlVal {
            const auto mr = xac_try_read_file(manifest);
            return al_and(
              al_head(mr),
              [&]() -> AlVal {
                return xac_manifest_output_alias_loop(
                  al_tail(mr),
                  int64_t{0},
                  output,
                  out_st,
                  al_if(al_truthy(al_get(opts, "xao-cache")), [&]() { return xac_dirname(manifest); }, [&]() { return nullptr; })
                );
              }
            );
          }())));
    }
  }
}

/// Check whether a proposed build output aliases the compiler binary, source file, manifest, or any manifest member.
// effects: (!exec !fs-ro !try)
[[nodiscard]] bool xac_build_output_alias_p(XacOpts opts, AlVal output, std::string compiler) {
  return xac_build_output_alias_with_st_p(opts, output, compiler, nullptr, nullptr);
}

/// Cross-file duplicate top-level definitions (`def`/`defun`/`def-`/`defun-local` directly at file level; forms inside
/// `module` are namespaced and never collide) are a compile error in every build mode. Repeats inside one file keep
/// their historical meaning (the later definition wins). Unparsable files are left to the compiler to diagnose.
/// `strict` (whole-program build, one flat scope) also rejects private `def-` collisions; XAO builds give every file its
/// own scope for private helpers (a private helper may shadow a public name of another file inside its own unit), so only
/// two PUBLIC definitions of one name in different files are an error there.
/// Extract (name . is-public) from a top-level def/defun/def-/defun-local form (plain or generic), or nil for other forms.
[[nodiscard]] AlVal xac_dup_def_name(AlVal f) {
  if (al_is_pair(f) &&
    al_is_pair(al_tail(f)) &&
    al_is_sym(al_head(f)) &&
    (al_equal(al_str(al_head(f)), "def") ||
      al_equal(al_str(al_head(f)), "defun") ||
      al_equal(al_str(al_head(f)), "def-") ||
      al_equal(al_str(al_head(f)), "defun-local"))) {
    const auto hdr = al_nth(int64_t{1}, f);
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
      return al_cons(al_str(nm), (al_equal(al_str(al_head(f)), "def") || al_equal(al_str(al_head(f)), "defun")));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Scan one file's top-level forms for cross-file duplicate definitions under strict or public-only rules.
[[nodiscard]] AlVal xac_dup_scan_forms(std::vector<AlVal> forms, std::string path, XacDupseenmap seen, bool strict) {
  if (al_list_empty(forms)) {
    return seen;
  } else {
    const auto d = xac_dup_def_name(al_head(forms));
    const auto nm = al_if(al_truthy(d), [&]() { return al_head(d); }, [&]() { return nullptr; });
    const auto prev = al_if(al_truthy(nm), [&]() { return al_get(seen, nm); }, [&]() { return nullptr; });
    const auto pub_path = al_if(al_truthy(prev), [&]() { return al_tail(prev); }, [&]() { return nullptr; });
    if (al_is_null(nm)) {
      return xac_dup_scan_forms(al_tail(forms), path, seen, strict);
    } else if (strict && al_truthy(prev) && (!(al_equal(al_head(prev), path)))) {
      return al_cat("Duplicate definition of ", nm, " (in ", al_head(prev), " and ", path, ")");
    } else if (al_truthy(al_tail(d)) && al_truthy(pub_path) && (!(al_equal(pub_path, path)))) {
      return al_cat("Duplicate definition of ", nm, " (in ", pub_path, " and ", path, ")");
    } else {
      return xac_dup_scan_forms(
        al_tail(forms),
        path,
        al_put(seen, nm, al_cons(al_if(al_truthy(prev), [&]() { return al_head(prev); }, [&]() { return path; }), [&]() -> AlVal {
          if (al_truthy(al_tail(d))) {
            if (al_truthy(pub_path)) {
              return pub_path;
            } else {
              return path;
            }
          } else {
            return pub_path;
          }
        }())),
        strict
      );
    }
  }
}

/// Parse and check a list of manifest files for duplicate top-level definitions across files.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_dup_scan_files(XacStrlist paths, XacDupseenmap seen, bool strict) {
  if (al_is_null(paths)) {
    return nullptr;
  } else {
    const auto rd = xac_try_read_file(al_head(paths));
    if (al_is_null(al_head(rd))) {
      return al_tail(rd);
    } else {
      const auto pr = xac_parse_lisp(al_tail(rd));
      const auto r = al_if(al_truthy(al_head(pr)), [&]() { return xac_dup_scan_forms(al_tail(pr), al_head(paths), seen, strict); }, [&]() { return seen; });
      if (al_is_str(r)) {
        return r;
      } else {
        return xac_dup_scan_files(al_tail(paths), r, strict);
      }
    }
  }
}

/// Resolve non-comment regular file paths listed in a manifest for cross-file duplicate checking.
// effects: (!fs-ro !try)
[[nodiscard]] XacStrlist xac_manifest_dup_paths(std::string text, int64_t pos, std::string man_dir, XacStrlist acc) {
  if (pos >= al_len(text)) {
    return al_reverse(acc);
  } else {
    const auto nl = al_string_find(text, "\n", pos);
    const auto end = al_if((nl < int64_t{0}), [&]() { return al_len(text); }, [&]() { return nl; });
    const auto entry = xac_trim(al_sub(text, pos, end));
    const auto p = al_if(((!al_truthy(xac_abs_path_p(entry))) && (!al_truthy(xac_regular_file_p(entry)))), [&]() { return xac_path_join(man_dir, entry); }, [&]() { return entry; });
    return xac_manifest_dup_paths(
      text,
      al_fx_add(end, int64_t{1}),
      man_dir,
      [&]() -> AlVal {
        if ((al_len(entry) > int64_t{0}) &&
          (!(al_at_c<0>(entry) == int64_t{35})) &&
          al_truthy(xac_regular_file_p(p))) {
          return al_cons(p, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Run cross-file duplicate definition validation over all files referenced by a manifest.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xac_manifest_dup_err(std::string manifest, bool strict) {
  const auto rd = xac_try_read_file(manifest);
  if (al_is_null(al_head(rd))) {
    return al_tail(rd);
  } else {
    return xac_dup_scan_files(
      xac_manifest_dup_paths(al_tail(rd), int64_t{0}, xac_dirname(manifest), nullptr),
      AlMap{},
      strict
    );
  }
}

/// Name defined by a top-level `def`/`defun`/`def-`/`defun-local` form (plain or generic `(name tp ...)` header), or nil.
[[nodiscard]] AlVal xac_top_def_name(AlVal f) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_is_pair(al_tail(f)) &&
    al_truthy(xac_str_list_contains_p(
      al_list("def", "defun", "def-", "defun-local"),
      al_str(al_head(f))
    ))) {
    const auto nm = al_nth(int64_t{1}, f);
    if (al_is_sym(nm)) {
      return al_str(nm);
    } else if (al_is_pair(nm) && al_is_sym(al_head(nm)) && al_is_pair(al_tail(nm))) {
      return al_str(al_head(nm));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// True when a top-level `(export ...)` form's symbol list names `nm`.
[[nodiscard]] bool xac_export_names_p(AlVal syms, std::string nm) {
  if (!al_is_pair(syms)) {
    return false;
  } else if (al_is_sym(al_head(syms)) && al_equal(al_str(al_head(syms)), nm)) {
    return true;
  } else {
    return xac_export_names_p(al_tail(syms), nm);
  }
}

/// Scan top-level forms into `#(cli-main-public fn-defined exports-seen cli-main-listed)` for `xac-run-shadowed-p`.
[[nodiscard]] std::vector<AlVal> xac_run_shadow_scan(AlVal forms, std::string fn, std::vector<AlVal> acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    const auto hd = al_if((al_is_pair(f) && al_is_sym(al_head(f))), [&]() { return al_str(al_head(f)); }, [&]() { return ""; });
    const auto nm = xac_top_def_name(f);
    return xac_run_shadow_scan(
      al_tail(forms),
      fn,
      [&]() -> AlVal {
        if (al_equal(hd, "export")) {
          return std::vector<AlVal>{
            al_at_c<0>(acc),
            al_at_c<1>(acc),
            true,
            al_or(
              al_at_c<3>(acc),
              [&]() -> AlVal {
                return xac_export_names_p(al_tail(f), "xa-cli-main");
              }
            ),
          };
        } else if (al_is_null(nm)) {
          return acc;
        } else {
          return std::vector<AlVal>{
            al_or(
              al_at_c<0>(acc),
              [&]() -> AlVal {
                return (al_equal(nm, "xa-cli-main") && (al_equal(hd, "def") || al_equal(hd, "defun")));
              }
            ),
            al_or(al_at_c<1>(acc), [&]() -> AlVal { return al_equal(nm, fn); }),
            al_at_c<2>(acc),
            al_at_c<3>(acc),
          };
        }
      }()
    );
  }
}

/// A compiled program whose exported `xa-cli-main` owns argv ignores `--call`, so `--run <fn>` naming another
/// top-level function of the entry file would silently run `xa-cli-main` instead (`--jit-aln` calls `fn`).
// effects: (!fs-ro !try)
[[nodiscard]] bool xac_run_shadowed_p(std::string path, AlVal fn) {
  if ((!al_is_str(fn)) || al_equal(al_string_downcase(fn), "xa-cli-main")) {
    return false;
  } else {
    const auto r = al_try([=]() -> AlVal {
      return al_read_file(path);
    });
    const auto txt = al_if(al_eq(al_at_c<0>(r), al_sym("ok")), [&]() { return al_at_c<1>(r); }, [&]() { return ""; });
    if (al_string_find(al_string_downcase(txt), "xa-cli-main", int64_t{0}) < int64_t{0}) {
      return false;
    } else {
      const auto pr = al_try_parse_lisp(txt);
      if (!(al_eq(al_at_c<0>(pr), al_sym("ok")))) {
        return false;
      } else {
        const auto acc = xac_run_shadow_scan(
          al_at_c<1>(pr),
          al_string_downcase(fn),
          std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr}
        );
        return (al_truthy(al_at_c<0>(acc)) &&
          al_truthy(al_at_c<1>(acc)) &&
          ((!al_truthy(al_at_c<2>(acc))) || al_truthy(al_at_c<3>(acc))));
      }
    }
  }
}

/// Guard a writable output path against empty strings, control chars, symlinks, input aliasing, directories, and special files, optionally permitting legal POSIX tab/LF/CR bytes.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_validate_out_path_ex(XacOpts opts, std::string flag, AlVal out_p, std::string compiler, bool allow_ws_ctrl) {
  if (al_is_null(out_p)) {
    return nullptr;
  } else if ((al_len(out_p) == int64_t{0}) ||
    al_truthy(al_if(allow_ws_ctrl, [&]() { return xac_has_bad_ctrl_p(out_p); }, [&]() { return xac_has_bad_path_ctrl_p(out_p); }))) {
    return al_cat("invalid ", flag, " path: ", out_p);
  } else {
    const auto shit = xac_path_symlink_hit_ex(out_p, allow_ws_ctrl);
    if (!al_is_null(shit)) {
      return al_cat("Security error: refusing symlinked ", flag, " path: ", shit);
    } else if (xac_build_output_alias_p(opts, out_p, compiler)) {
      return al_cat(flag, " aliases a compiler input");
    } else if (al_truthy([&]() -> AlVal {
      const auto st = xac_try_stat(out_p);
      return al_and(st, [&]() -> AlVal { return al_nth(int64_t{3}, st); });
    }())) {
      return al_cat(flag, " path is a directory: ", out_p);
    } else if (al_truthy([&]() -> AlVal {
      const auto lst = xac_try_lstat(out_p);
      return al_and(
        lst,
        [&]() -> AlVal {
          return (!((al_nth(int64_t{2}, lst) & int64_t{61440}) == int64_t{32768}));
        }
      );
    }())) {
      return al_cat("Security error: refusing non-regular ", flag, " path: ", out_p);
    } else {
      return nullptr;
    }
  }
}

/// Guard a writable output path against empty strings, control chars, symlinks, input aliasing, directories, and special files.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_validate_out_path(XacOpts opts, std::string flag, AlVal out_p, std::string compiler) {
  return xac_validate_out_path_ex(opts, flag, out_p, compiler, false);
}

/// Validate all active object/link/header output paths and check for output-to-header aliasing.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_validate_obj_outputs(XacOpts opts, std::string compiler) {
  const auto out_obj = al_get(opts, "out-obj");
  const auto link_exe = al_get(opts, "link-exe");
  const auto link_shared = al_get(opts, "link-shared");
  const auto link_static = al_get(opts, "link-staticlib");
  const auto hdr = al_get(opts, "emit-header");
  const auto primary = al_or(
    out_obj,
    [&]() -> AlVal {
      return al_or(
        link_exe,
        [&]() -> AlVal {
          return al_or(link_shared, [&]() -> AlVal { return link_static; });
        }
      );
    }
  );
  const auto e1 = xac_validate_out_path(opts, "--out-obj", out_obj, compiler);
  const auto e2 = al_if(al_truthy(e1), [&]() { return e1; }, [&]() { return xac_validate_out_path(opts, "--link-exe", link_exe, compiler); });
  const auto e3 = al_if(al_truthy(e2), [&]() { return e2; }, [&]() { return xac_validate_out_path(opts, "--link-shared", link_shared, compiler); });
  const auto e4 = al_if(al_truthy(e3), [&]() { return e3; }, [&]() { return xac_validate_out_path(opts, "--link-staticlib", link_static, compiler); });
  const auto mm = al_get(opts, "emit-modulemap");
  const auto e5 = al_if(al_truthy(e4), [&]() { return e4; }, [&]() { return xac_validate_out_path(opts, "--emit-header", hdr, compiler); });
  const auto e6 = al_if(al_truthy(e5), [&]() { return e5; }, [&]() { return xac_validate_out_path(opts, "--emit-modulemap", mm, compiler); });
  if (!al_is_null(e6)) {
    return e6;
  } else if (al_truthy(xac_wasm_flags_p(opts)) &&
    (!(al_truthy(xac_wasm_target_p(opts)) && (!al_is_null(out_obj))))) {
    return "--wasm-* flags require --target wasm32-unknown-unknown or wasm32-wasi with --out-obj <path.wasm>";
  } else if (al_truthy(al_get(opts, "wasm-import-memory")) &&
    (!(al_equal(al_get(opts, "target"), "wasm32-unknown-unknown")))) {
    return "--wasm-import-memory requires --target wasm32-web (wasm32-unknown-unknown)";
  } else if (!al_is_null(xac_soname_err(opts))) {
    return xac_soname_err(opts);
  } else if ((!al_is_null(hdr)) &&
    (!al_is_null(primary)) &&
    al_truthy(xac_fs_paths_alias_p(hdr, primary))) {
    return "--emit-header path aliases the primary build output";
  } else if ((!al_is_null(mm)) &&
    (!al_is_null(primary)) &&
    al_truthy(xac_fs_paths_alias_p(mm, primary))) {
    return "--emit-modulemap path aliases the primary build output";
  } else if ((!al_is_null(mm)) && (!al_is_null(hdr)) && al_truthy(xac_fs_paths_alias_p(mm, hdr))) {
    return "--emit-modulemap path aliases the --emit-header path";
  } else {
    return nullptr;
  }
}

/// Run opt-in static warnings (`--warn=...`) on `file-p`, emitting stderr/JSON output and failing under `-Werror`.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] XacResult<AlVal> xac_run_static_warnings(XacOpts opts, std::string file_p, int64_t t0) {
  const auto mask = al_map_get_or(opts, "warn-mask", int64_t{0});
  if (mask == int64_t{0}) {
    return al_cons(true, opts);
  } else {
    const auto rd = al_try([=]() -> AlVal {
      return al_read_file(file_p);
    });
    const auto src = al_if((al_eq(al_at_c<0>(rd), al_sym("ok")) && al_is_str(al_at_c<1>(rd))), [&]() { return al_at_c<1>(rd); }, [&]() { return ""; });
    const auto ws = xac_warn_analyze_src(src, mask);
    const auto wjson = xac_warn_json_array(file_p, ws, nullptr);
    if (al_is_null(ws)) {
      return al_cons(true, al_if(al_truthy(al_get(opts, "json")), [&]() { return al_put(opts, "warn-json", "[]"); }, [&]() { return opts; }));
    } else if (al_truthy(al_get(opts, "warn-error"))) {
      if (al_truthy(al_get(opts, "json"))) {
        const auto ms = xac_format_ms((al_sys_time_ns() - t0));
        (void)(al_print(al_cat("{\"ok\":false,\"stage\":\"compile\",\"error\":\"warnings treated as errors (-Werror)\",\"warnings\":", wjson, ",\"ms\":", ms, "}")));
      } else {
        (void)(xac_write_stderr(xac_warn_format_text(file_p, src, ws, xac_diag_plain_p(opts), nullptr)));
        (void)(xac_write_stderr("xa_cli: error: warnings treated as errors (-Werror)\n"));
      }
      return al_cons(nullptr, int64_t{1});
    } else {
      if (!(al_truthy(al_get(opts, "json")))) {
        (void)(xac_write_stderr(xac_warn_format_text(file_p, src, ws, xac_diag_plain_p(opts), nullptr)));
      }
      return al_cons(true, al_if(al_truthy(al_get(opts, "json")), [&]() { return al_put(opts, "warn-json", wjson); }, [&]() { return opts; }));
    }
  }
}

/// Top-level compile mode dispatcher with optional precomputed sys-stat tuple for --file.
// local
// effects: (!io !fs !net !exec !try)
[[nodiscard]] int64_t xac_do_compile_st(XacOpts opts, std::string self_dir, int64_t t0, AlVal cached_file_st) {
  if (al_truthy(xac_freestanding_target_p(opts))) {
    return xac_dispatch_freestanding(opts, self_dir, t0);
  } else {
    const auto file_p = al_get(opts, "file");
    const auto man_p = al_get(opts, "manifest");
    const auto file_st = al_if(al_is_null(file_p), [&]() { return nullptr; }, [&]() { return al_or(cached_file_st, [&]() -> AlVal { return xac_try_stat(file_p); }); });
    if (al_truthy(al_get(opts, "sandbox")) || al_truthy(al_get(opts, "safe-jit"))) {
      return xac_err_opts(
        opts,
        "cli",
        "--sandbox and --safe-jit require --jit-aln <path>",
        int64_t{1},
        t0
      );
    } else if (!al_is_null(xac_debug_info_err(opts))) {
      return xac_err_opts(opts, "cli", xac_debug_info_err(opts), int64_t{1}, t0);
    } else if (!al_is_null(xac_o0_conflict_err(opts))) {
      return xac_err_opts(opts, "cli", xac_o0_conflict_err(opts), int64_t{1}, t0);
    } else if ((!(al_is_null(al_get(opts, "gc-max-heap")))) && al_truthy(xac_wasm_target_p(opts))) {
      return xac_err_opts(
        opts,
        "cli",
        "--gc-max-heap is not supported on wasm32 targets (use --wasm-max-pages <N>)",
        int64_t{1},
        t0
      );
    } else if ((!(al_is_null(al_get(opts, "gc-max-heap")))) &&
      (al_truthy(xac_obj_mode_p(opts)) || (!al_truthy(xac_elf_exe_target_p(opts))))) {
      return xac_err_opts(
        opts,
        "cli",
        "--gc-max-heap applies to native ELF executables (set ALIEN_MAX_HEAP=<bytes> at runtime for libraries)",
        int64_t{1},
        t0
      );
    } else if (al_is_null(file_p) && al_is_null(man_p)) {
      return xac_err_opts(
        opts,
        "cli",
        "provide --file <path>, --aln-manifest <path>, --jit-aln <path>, --compile-daemon, or --assemble <dir>",
        int64_t{1},
        t0
      );
    } else if ((!al_is_null(file_p)) && (!al_truthy(xac_stat_regular_p(file_st)))) {
      return xac_err_opts(opts, "cli", al_cat("input file not found: ", file_p), int64_t{1}, t0);
    } else if ((!al_is_null(man_p)) && (!al_truthy(xac_regular_file_p(man_p)))) {
      return xac_err_opts(opts, "cli", al_cat("manifest file not found: ", man_p), int64_t{1}, t0);
    } else if ((!al_is_null(file_p)) && xac_run_shadowed_p(file_p, al_get(opts, "run"))) {
      return xac_err_opts(
        opts,
        "run",
        al_cat("--run ", al_get(opts, "run"), " would run xa-cli-main instead: the program exports xa-cli-main, which owns argv", " and ignores --call (pass --run xa-cli-main to run the script entry, or use --jit-aln to call ", al_get(opts, "run"), ")"),
        int64_t{1},
        t0
      );
    } else {
      const auto dup_err = al_if(al_is_null(man_p), [&]() { return nullptr; }, [&]() { return xac_manifest_dup_err(man_p, al_is_null(al_get(opts, "xao-cache"))); });
      if (al_is_str(dup_err)) {
        return xac_err_opts(opts, "compile", dup_err, int64_t{1}, t0);
      } else {
        const auto lib_err = xac_validate_lib_dir(opts);
        if (!al_is_null(lib_err)) {
          return xac_err_opts(opts, "cli", lib_err, int64_t{1}, t0);
        } else {
          return xac_let_ok_with(
            e(xac_err_opts(opts, "compile", e, int64_t{1}, t0)),
            (comp_pair(xac_resolve_compiler_st(opts, self_dir)))(),
            [&]() -> AlVal {
              const auto compiler = al_head(comp_pair);
              const auto comp_st = al_tail(comp_pair);
              const auto binary = al_get(opts, "bin");
              const auto obj_err = xac_validate_obj_outputs(opts, compiler);
              const auto bin_err = [&]() -> AlVal {
                if (!al_is_null(obj_err)) {
                  return nullptr;
                } else if (xac_build_output_alias_with_st_p(opts, binary, compiler, comp_st, file_st)) {
                  return "output aliases a compiler input";
                } else {
                  return xac_validate_out_path_ex(opts, "--out-elf", binary, compiler, true);
                }
              }();
              if (!al_is_null(obj_err)) {
                return xac_err_opts(opts, "compile", obj_err, int64_t{1}, t0);
              } else if (!al_is_null(bin_err)) {
                return xac_err_opts(opts, "compile", bin_err, int64_t{1}, t0);
              } else if (al_truthy(file_p)) {
                const auto wr = xac_run_static_warnings(opts, file_p, t0);
                if (al_truthy(al_head(wr))) {
                  return xac_do_compile_file_ex(al_tail(wr), file_p, compiler, self_dir, t0, true);
                } else {
                  return al_tail(wr);
                }
              } else {
                return xac_do_compile_with(opts, compiler, self_dir, t0);
              }
            }()
          );
        }
      }
    }
  }
}

/// Top-level compile mode dispatcher: validate inputs, duplicate definitions, --lib-dir, --run shadowing and output aliasing before building.
// effects: (!io !fs !net !exec !try)
[[nodiscard]] int64_t xac_do_compile(XacOpts opts, std::string self_dir, int64_t t0) {
  return xac_do_compile_st(opts, self_dir, t0, nullptr);
}

/// The limits are spliced unquoted into the daemon request: digits only, positive, no bignums.
[[nodiscard]] bool xac_eval_limit_ok_p(AlVal s) {
  return (al_truthy(xac_pos_uint_str(s)) && (al_len(s) <= int64_t{18}));
}

/// Resolve and authenticate the local endpoint, then require the daemon to run the selected compiler build before
/// sending the eval request: a daemon left over from a replaced compiler would otherwise evaluate with the stale build
/// (`--fast` builds cold in that case).
// local
// effects: (!fs-ro !exec !try)
[[nodiscard]] XacResult<std::string> xac_eval_rpc(XacOpts opts, std::string compiler, std::string req) {
  return xac_let_ok(
    (endpoint(xac_daemon_client_endpoint(opts, compiler)))(),
    [&]() -> AlVal {
      const auto sock = al_head(endpoint);
      const auto idr = xac_ux_rpc(sock, "(identity)", "7s", "7000");
      if (al_is_null(al_head(idr))) {
        return idr;
      } else if (al_truthy(xac_daemon_identity_matches_p(idr, al_tail(endpoint)))) {
        return xac_ux_rpc(sock, req, "7s", "7000");
      } else {
        return al_cons(nullptr, "the daemon runs a different compiler build (restart it: --daemon-stop, then --daemon-start)");
      }
    }()
  );
}

/// Handle --eval-fast: validate limits/syntax, check daemon socket trust and compiler identity, and run a sandboxed
/// eval RPC over AF_UNIX.
// effects: (!io !fs !net !exec !try)
[[nodiscard]] int64_t xac_do_eval_fast(XacOpts opts, std::string self_dir, int64_t t0) {
  const auto fn_name = al_get(opts, "run");
  if (al_is_null(fn_name)) {
    return xac_err_opts(opts, "eval-fast", "--eval-fast requires --run <fn>", int64_t{1}, t0);
  } else {
    const auto code_str = al_get(opts, "eval-fast");
    const auto args_str = al_map_get_or(opts, "args", "()");
    const auto caps_str = al_map_get_or(opts, "caps", "none");
    const auto max_bytes = al_map_get_or(opts, "max-bytes", "1048576");
    const auto max_steps = al_map_get_or(opts, "max-steps", "1000000");
    if (al_len(code_str) > int64_t{1048576}) {
      return xac_err_opts(
        opts,
        "eval-fast",
        "eval-fast expression exceeds 1048576 byte limit",
        int64_t{1},
        t0
      );
    } else if (al_len(args_str) > int64_t{1048576}) {
      return xac_err_opts(
        opts,
        "eval-fast",
        "eval-fast --args exceeds 1048576 byte limit",
        int64_t{1},
        t0
      );
    } else if (!(xac_eval_limit_ok_p(max_bytes) && xac_eval_limit_ok_p(max_steps))) {
      return xac_err_opts(
        opts,
        "eval-fast",
        "--max-bytes and --max-steps must be positive decimal integers (at most 18 digits)",
        int64_t{1},
        t0
      );
    } else if (al_truthy(xac_has_bad_ctrl_p(code_str)) ||
      al_truthy(xac_has_bad_ctrl_p(fn_name)) ||
      al_truthy(xac_has_bad_ctrl_p(args_str)) ||
      al_truthy(xac_has_bad_ctrl_p(caps_str))) {
      return xac_err_opts(
        opts,
        "eval-fast",
        "unsafe control character in eval-fast input",
        int64_t{1},
        t0
      );
    } else {
      return xac_let_ok_with(
        e(xac_err_opts(opts, "eval-fast", al_cat("parse error: ", e), int64_t{1}, t0)),
        _pchk(xac_parse_lisp(code_str))(),
        [&]() -> AlVal {
          const auto no_tc_part = [&]() -> AlVal {
            if (al_truthy(al_get(opts, "no-typecheck"))) {
              return " t";
            } else if (al_truthy(al_get(opts, "strict-types"))) {
              return " strict";
            } else {
              return "";
            }
          }();
          const auto req = al_bytes_concat(al_list(
            "(eval ",
            xac_lisp_str(code_str),
            " ",
            xac_lisp_str(fn_name),
            " ",
            xac_lisp_str(args_str),
            " ",
            xac_lisp_str(caps_str),
            " ",
            max_bytes,
            " ",
            max_steps,
            no_tc_part,
            ")"
          ));
          return xac_let_ok_with(
            e(
              xac_err_opts(
                opts,
                "eval-fast",
                al_if(al_equal(e, "daemon not running"), [&]() { return "eval-fast requires a running daemon (run --daemon-start first)"; }, [&]() { return e; }),
                int64_t{1},
                t0
              )
            ),
            (compiler(xac_resolve_compiler(opts, self_dir)))(rep(xac_eval_rpc(opts, compiler, req))),
            [&]() -> AlVal {
              if (al_truthy(xac_starts_with_p(rep, "OK "))) {
                const auto val_s = al_sub(rep, int64_t{3}, al_len(rep));
                const auto ms = xac_format_ms((al_sys_time_ns() - t0));
                if (al_truthy(al_get(opts, "json"))) {
                  (void)(al_print(al_bytes_concat(al_list(
                    "{\"ok\":true,\"stage\":\"eval-fast\",\"fn\":",
                    xac_json_str(fn_name),
                    ",\"result\":",
                    xac_json_str(val_s),
                    ",\"ms\":",
                    ms,
                    "}"
                  ))));
                } else {
                  (void)(al_print(val_s));
                }
                return int64_t{0};
              } else if (al_truthy(xac_starts_with_p(rep, "ERR "))) {
                const auto emsg = al_sub(rep, int64_t{4}, al_len(rep));
                if (al_truthy(al_get(opts, "json"))) {
                  return xac_emit_json_err_fn("eval-fast", emsg, fn_name, int64_t{1}, t0);
                } else {
                  (void)(xac_write_stderr(al_cat("xa_cli: error: ", emsg, "\n")));
                  return int64_t{1};
                }
              } else {
                return xac_err_opts(
                  opts,
                  "eval-fast",
                  al_cat("unexpected daemon reply: ", rep),
                  int64_t{1},
                  t0
                );
              }
            }()
          );
        }()
      );
    }
  }
}

/// Locate a trusted Lean 4 executable in PATH or owner-verified ~/.local/~/.elan directories.
// effects: (!fs-ro !exec !try)
[[nodiscard]] AlVal xac_probe_lean_exe() {
  const auto sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ?\?\?\?\?\?\?\?w*) return 1;; ?\?\?\?\?w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) ;; *) p=;; esac; if [ -n \"$p\" ] && [ -f \"$p\" ] && [ -x \"$p\" ]; then printf %s \"$p\"; else nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf %s \"$c\"; break; fi; done ;; esac ;; esac; fi";
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd), "");
  const auto out = xac_trim(al_nth(int64_t{1}, ex));
  if ((al_len(out) > int64_t{0}) && al_truthy(xac_executable_p(out))) {
    return out;
  } else {
    return nullptr;
  }
}

/// Tail-recursively count occurrences of a single byte value in text using bytes-find-byte.
[[nodiscard]] int64_t xac_count_byte_loop(std::string text, int64_t b, int64_t pos, int64_t acc) {
  const auto hit = al_bytes_find_byte(text, pos, b);
  if (hit < int64_t{0}) {
    return acc;
  } else {
    return xac_count_byte_loop(text, b, al_fx_add(hit, int64_t{1}), al_fx_add(acc, int64_t{1}));
  }
}

/// Tail-recursively count non-overlapping occurrences of a multi-byte substring.
[[nodiscard]] int64_t xac_count_substr_loop(std::string text, std::string needle, int64_t pos, int64_t nlen, int64_t acc) {
  const auto hit = al_string_find(text, needle, pos);
  if (hit < int64_t{0}) {
    return acc;
  } else {
    return xac_count_substr_loop(text, needle, (hit + nlen), nlen, (acc + int64_t{1}));
  }
}

/// Count occurrences of needle in text, dispatching single-byte needles to the fast byte scanner.
[[nodiscard]] int64_t xac_count_substr(AlVal text, AlVal needle) {
  if (al_is_null(text) || al_is_null(needle) || (al_len(needle) == int64_t{0})) {
    return int64_t{0};
  } else if (al_len(needle) == int64_t{1}) {
    return xac_count_byte_loop(text, al_at_c<0>(needle), int64_t{0}, int64_t{0});
  } else {
    return xac_count_substr_loop(text, needle, int64_t{0}, al_len(needle), int64_t{0});
  }
}

/// Count lines in a text buffer for verification summary metrics.
[[nodiscard]] int64_t xac_count_lines(AlVal text) {
  if (al_is_null(text) || (al_len(text) == int64_t{0})) {
    return int64_t{0};
  } else {
    const auto nls = xac_count_substr(text, "\n");
    if (al_at(text, int64_t{-1}) == int64_t{10}) {
      return nls;
    } else {
      return (nls + int64_t{1});
    }
  }
}

/// Check whether a byte can start a Lean 4 identifier (ASCII letter or underscore).
[[nodiscard]] bool xac_lean_ident_start_p(int64_t c) {
  return (((c >= int64_t{97}) && (c <= int64_t{122})) ||
    ((c >= int64_t{65}) && (c <= int64_t{90})) ||
    (c == int64_t{95}));
}

/// Check whether a byte can continue a Lean 4 identifier (alphanumeric, underscore, or prime).
[[nodiscard]] bool xac_lean_ident_char_p(int64_t c) {
  return (((c >= int64_t{97}) && (c <= int64_t{122})) ||
    ((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{48}) && (c <= int64_t{57})) ||
    (c == int64_t{95}) ||
    (c == int64_t{39}));
}

/// Advance past a Lean 4 character literal (including escapes and UTF-8 code points) when scanning Lean source.
[[nodiscard]] int64_t xac_lean_skip_char(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return i;
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{39}) || (c == int64_t{10}) || (c == int64_t{13})) {
      return i;
    } else if (c == int64_t{92}) {
      if (al_fx_add(i, int64_t{1}) >= n) {
        return i;
      } else {
        const auto e1 = al_at(s, al_fx_add(i, int64_t{1}));
        const auto close_pos = [&]() -> AlVal {
          if (e1 == int64_t{120}) {
            return al_fx_add(i, int64_t{4});
          } else if (e1 == int64_t{117}) {
            return al_fx_add(i, int64_t{6});
          } else if (e1 == int64_t{85}) {
            return al_fx_add(i, int64_t{10});
          } else {
            return al_fx_add(i, int64_t{2});
          }
        }();
        if ((close_pos < n) && (al_at(s, close_pos) == int64_t{39})) {
          return al_fx_add(close_pos, int64_t{1});
        } else {
          return i;
        }
      }
    } else {
      const auto w = [&]() -> AlVal {
        if (c < int64_t{128}) {
          return int64_t{1};
        } else if ((c >= int64_t{192}) && (c < int64_t{224})) {
          return int64_t{2};
        } else if ((c >= int64_t{224}) && (c < int64_t{240})) {
          return int64_t{3};
        } else if (c >= int64_t{240}) {
          return int64_t{4};
        } else {
          return int64_t{1};
        }
      }();
      const auto close_pos = al_fx_add(i, w);
      if ((close_pos < n) && (al_at(s, close_pos) == int64_t{39})) {
        return al_fx_add(close_pos, int64_t{1});
      } else {
        return i;
      }
    }
  }
}

/// Identify Lean 4 soundness-bypassing tokens (sorry, admit, sorryAx, axiom, opaque, unsafe, extern, partial, native_decide).
/// Extraction leaves unmodelled results to an explicit AValModel, so no `opaque` constant is ever legitimate output.
[[nodiscard]] bool xac_lean_forbidden_tok_p(std::string tok) {
  return (al_equal(tok, "sorry") ||
    al_equal(tok, "admit") ||
    al_equal(tok, "sorryAx") ||
    al_equal(tok, "axiom") ||
    al_equal(tok, "opaque") ||
    al_equal(tok, "unsafe") ||
    al_equal(tok, "implemented_by") ||
    al_equal(tok, "extern") ||
    al_equal(tok, "partial") ||
    al_equal(tok, "native_decide"));
}

/// Scan Lean 4 output lines for any case-insensitive 'warning:' diagnostic.
[[nodiscard]] bool xac_has_lean_warning_loop(std::string text, int64_t i, int64_t n) {
  if (i >= n) {
    return false;
  } else {
    const auto nl = xac_find_nl(text, i, n);
    const auto line = al_string_downcase(al_sub(text, i, nl));
    const auto nxt = al_if((nl < n), [&]() { return al_fx_add(nl, int64_t{1}); }, [&]() { return n; });
    if (al_truthy(xac_str_contains_p(line, "warning:"))) {
      return true;
    } else {
      return xac_has_lean_warning_loop(text, nxt, n);
    }
  }
}

/// Return true if Lean 4 kernel output contains any warning line.
[[nodiscard]] bool xac_has_lean_warning_p(AlVal text) {
  if (al_is_null(text)) {
    return false;
  } else {
    return xac_has_lean_warning_loop(text, int64_t{0}, al_len(text));
  }
}

/// Skip from '--' through the end of the current line in Lean 4 source.
[[nodiscard]] int64_t xac_lean_skip_line_comment(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return n;
  } else if (al_at(s, i) == int64_t{10}) {
    return al_fx_add(i, int64_t{1});
  } else {
    return xac_lean_skip_line_comment(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Skip nested Lean 4 '/- ... -/' block comments while tracking nesting depth.
[[nodiscard]] int64_t xac_lean_skip_block_comment(std::string s, int64_t i, int64_t n, int64_t depth) {
  if ((i >= n) || (depth <= int64_t{0})) {
    return i;
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{47}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{45})) {
      return xac_lean_skip_block_comment(
        s,
        al_fx_add(i, int64_t{2}),
        n,
        al_fx_add(depth, int64_t{1})
      );
    } else if ((c == int64_t{45}) &&
      (al_fx_add(i, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{47})) {
      return xac_lean_skip_block_comment(
        s,
        al_fx_add(i, int64_t{2}),
        n,
        al_fx_sub(depth, int64_t{1})
      );
    } else {
      return xac_lean_skip_block_comment(s, al_fx_add(i, int64_t{1}), n, depth);
    }
  }
}

/// Skip a double-quoted Lean 4 string literal, respecting backslash escapes.
[[nodiscard]] int64_t xac_lean_skip_str(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return n;
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{34}) {
      return al_fx_add(i, int64_t{1});
    } else if (c == int64_t{92}) {
      return xac_lean_skip_str(s, al_fx_add(i, int64_t{2}), n);
    } else {
      return xac_lean_skip_str(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Scan inside an interpolated Lean 4 s!"..." string until closing quote or an embedded '{' expression.
[[nodiscard]] std::pair<bool, int64_t> xac_lean_skip_interp_str(std::string s, int64_t i, int64_t n) {
  if (i >= n) {
    return std::pair<bool, int64_t>{nullptr, n};
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{34}) {
      return std::pair<bool, int64_t>{nullptr, al_fx_add(i, int64_t{1})};
    } else if (c == int64_t{92}) {
      return xac_lean_skip_interp_str(s, al_fx_add(i, int64_t{2}), n);
    } else if (c == int64_t{123}) {
      return std::pair<bool, int64_t>{true, al_fx_add(i, int64_t{1})};
    } else {
      return xac_lean_skip_interp_str(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Count leading '#' delimiters of a Lean 4 raw string literal r#"..."#.
[[nodiscard]] std::pair<int64_t, int64_t> xac_lean_count_hashes(std::string s, int64_t i, int64_t n, int64_t cnt) {
  if ((i < n) && (al_at(s, i) == int64_t{35})) {
    return xac_lean_count_hashes(s, al_fx_add(i, int64_t{1}), n, al_fx_add(cnt, int64_t{1}));
  } else {
    return std::pair<int64_t, int64_t>{cnt, i};
  }
}

/// Check whether the exact closing count of '#' characters immediately follows a raw string quote.
[[nodiscard]] bool xac_lean_match_hashes_p(std::string s, int64_t i, int64_t n, int64_t rem) {
  if (rem <= int64_t{0}) {
    return true;
  } else if (i >= n) {
    return false;
  } else if (al_at(s, i) == int64_t{35}) {
    return xac_lean_match_hashes_p(s, al_fx_add(i, int64_t{1}), n, al_fx_sub(rem, int64_t{1}));
  } else {
    return false;
  }
}

/// Advance past a Lean 4 raw string literal matching its opening '#' count.
[[nodiscard]] int64_t xac_lean_skip_raw_str(std::string s, int64_t i, int64_t n, int64_t hashes) {
  if (i >= n) {
    return n;
  } else if ((al_at(s, i) == int64_t{34}) &&
    xac_lean_match_hashes_p(s, al_fx_add(i, int64_t{1}), n, hashes)) {
    return al_fx_add(al_fx_add(i, int64_t{1}), hashes);
  } else {
    return xac_lean_skip_raw_str(s, al_fx_add(i, int64_t{1}), n, hashes);
  }
}

/// Scan to the end of a Lean 4 identifier token starting at index i.
[[nodiscard]] int64_t xac_lean_scan_ident_end(std::string s, int64_t i, int64_t n) {
  if ((i < n) && xac_lean_ident_char_p(al_at(s, i))) {
    return xac_lean_scan_ident_end(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return i;
  }
}

/// Source reader: the compiler's own pure try-parse-lisp (authoritative; same grammar every mode compiles with), adapted
/// to the (ok-flag . forms-or-message) convention used here.
/// the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
[[nodiscard]] AlVal xac_lc_first(AlVal msg) {
  if (al_is_str(msg) && (al_len(msg) > int64_t{0})) {
    return al_cat(al_string_downcase(al_sub(msg, int64_t{0}, int64_t{1})), al_sub(msg, int64_t{1}, al_len(msg)));
  } else {
    return msg;
  }
}

/// Parse Alien source via pure try-parse-lisp, normalizing errors to (nil . msg) without requiring !try.
[[nodiscard]] XacResult<AlVal> xac_parse_lisp(std::string src) {
  const auto r = al_try_parse_lisp(src);
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return al_cons(true, al_at_c<1>(r));
  } else {
    return al_cons(nullptr, xac_lc_first(al_at_c<1>(r)));
  }
}

/// Check whether a byte is Alien Lisp whitespace (space, tab, LF, CR).
[[nodiscard]] bool xac_is_ws(int64_t cc) {
  return ((cc == int64_t{32}) || (cc == int64_t{9}) || (cc == int64_t{10}) || (cc == int64_t{13}));
}

/// Skip whitespace and `;...\n` comments in raw Alien source bytes.
// local
[[nodiscard]] int64_t xac_fs_skip_ws(std::string s, int64_t i, int64_t n) {
  const auto p = al_bytes_skip_ws(s, i);
  if ((p < n) && (al_at(s, p) == int64_t{59})) {
    const auto nl = al_bytes_find_byte(s, al_fx_add(p, int64_t{1}), int64_t{10});
    if (nl < int64_t{0}) {
      return n;
    } else {
      return xac_fs_skip_ws(s, al_fx_add(nl, int64_t{1}), n);
    }
  } else {
    return p;
  }
}

/// Skip a `"..."` or `|...|` literal body starting after the opening quote `q`, returning index after closing `q` or -1.
// local
[[nodiscard]] int64_t xac_fs_skip_lit(std::string s, int64_t i, int64_t n, int64_t q) {
  if (i >= n) {
    return int64_t{-1};
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{92}) {
      if (al_fx_add(i, int64_t{1}) < n) {
        return xac_fs_skip_lit(s, al_fx_add(i, int64_t{2}), n, q);
      } else {
        return int64_t{-1};
      }
    } else if (c == q) {
      return al_fx_add(i, int64_t{1});
    } else {
      return xac_fs_skip_lit(s, al_fx_add(i, int64_t{1}), n, q);
    }
  }
}

/// Skip balanced `(...)` bytes starting at `i` with open `depth`, returning index after matching `)` or -1 on syntax/dot edge cases.
// local
[[nodiscard]] int64_t xac_fs_skip_balanced(std::string s, int64_t i, int64_t n, int64_t depth) {
  if (i >= n) {
    return int64_t{-1};
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{32}) || (c == int64_t{9}) || (c == int64_t{10}) || (c == int64_t{13})) {
      return xac_fs_skip_balanced(s, al_bytes_skip_ws(s, i), n, depth);
    } else if (c == int64_t{59}) {
      const auto nl = al_bytes_find_byte(s, al_fx_add(i, int64_t{1}), int64_t{10});
      if (nl < int64_t{0}) {
        return int64_t{-1};
      } else {
        return xac_fs_skip_balanced(s, al_fx_add(nl, int64_t{1}), n, depth);
      }
    } else if (c == int64_t{34}) {
      const auto e = xac_fs_skip_lit(s, al_fx_add(i, int64_t{1}), n, int64_t{34});
      if (e < int64_t{0}) {
        return int64_t{-1};
      } else {
        return xac_fs_skip_balanced(s, e, n, depth);
      }
    } else if (c == int64_t{124}) {
      const auto e = xac_fs_skip_lit(s, al_fx_add(i, int64_t{1}), n, int64_t{124});
      if (e < int64_t{0}) {
        return int64_t{-1};
      } else {
        return xac_fs_skip_balanced(s, e, n, depth);
      }
    } else if (c == int64_t{40}) {
      return xac_fs_skip_balanced(s, al_fx_add(i, int64_t{1}), n, al_fx_add(depth, int64_t{1}));
    } else if (c == int64_t{41}) {
      if (depth <= int64_t{1}) {
        return al_fx_add(i, int64_t{1});
      } else {
        return xac_fs_skip_balanced(s, al_fx_add(i, int64_t{1}), n, al_fx_sub(depth, int64_t{1}));
      }
    } else if ((c == int64_t{39}) || (c == int64_t{96}) || (c == int64_t{44})) {
      const auto j = [&]() -> AlVal {
        if ((c == int64_t{44}) &&
          (al_fx_add(i, int64_t{1}) < n) &&
          (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{64})) {
          return al_fx_add(i, int64_t{2});
        } else {
          return al_fx_add(i, int64_t{1});
        }
      }();
      const auto q = xac_fs_skip_ws(s, j, n);
      if ((q >= n) || (al_at(s, q) == int64_t{41})) {
        return int64_t{-1};
      } else {
        return xac_fs_skip_balanced(s, j, n, depth);
      }
    } else if (c == int64_t{35}) {
      if ((al_fx_add(i, int64_t{1}) < n) && (al_at(s, al_fx_add(i, int64_t{1})) == int64_t{40})) {
        return xac_fs_skip_balanced(s, al_fx_add(i, int64_t{2}), n, al_fx_add(depth, int64_t{1}));
      } else {
        const auto e = al_bytes_scan_atom(s, i);
        if (e <= i) {
          return int64_t{-1};
        } else {
          return xac_fs_skip_balanced(s, e, n, depth);
        }
      }
    } else {
      const auto e = al_bytes_scan_atom(s, i);
      if ((al_fx_sub(e, i) == int64_t{1}) && (c == int64_t{46})) {
        return int64_t{-1};
      } else {
        return xac_fs_skip_balanced(s, e, n, depth);
      }
    }
  }
}

/// Skip one S-expression datum starting at non-whitespace `i`, returning index after datum or -1 on malformed input.
// local
[[nodiscard]] int64_t xac_fs_skip_datum(std::string s, int64_t i, int64_t n) {
  const auto p = xac_fs_skip_ws(s, i, n);
  if (p >= n) {
    return int64_t{-1};
  } else {
    const auto c = al_at(s, p);
    if (c == int64_t{41}) {
      return int64_t{-1};
    } else if (c == int64_t{40}) {
      return xac_fs_skip_balanced(s, al_fx_add(p, int64_t{1}), n, int64_t{1});
    } else if (c == int64_t{34}) {
      return xac_fs_skip_lit(s, al_fx_add(p, int64_t{1}), n, int64_t{34});
    } else if (c == int64_t{124}) {
      return xac_fs_skip_lit(s, al_fx_add(p, int64_t{1}), n, int64_t{124});
    } else if ((c == int64_t{39}) || (c == int64_t{96})) {
      return xac_fs_skip_datum(s, al_fx_add(p, int64_t{1}), n);
    } else if (c == int64_t{44}) {
      const auto nx = al_if(((al_fx_add(p, int64_t{1}) < n) && (al_at(s, al_fx_add(p, int64_t{1})) == int64_t{64})), [&]() { return al_fx_add(p, int64_t{2}); }, [&]() { return al_fx_add(p, int64_t{1}); });
      return xac_fs_skip_datum(s, nx, n);
    } else if ((c == int64_t{35}) &&
      (al_fx_add(p, int64_t{1}) < n) &&
      (al_at(s, al_fx_add(p, int64_t{1})) == int64_t{40})) {
      return xac_fs_skip_balanced(s, al_fx_add(p, int64_t{2}), n, int64_t{1});
    } else {
      const auto e = al_bytes_scan_atom(s, p);
      if ((e <= p) || ((al_fx_sub(e, p) == int64_t{1}) && (c == int64_t{46}))) {
        return int64_t{-1};
      } else {
        return e;
      }
    }
  }
}

/// Parse a single isolated `(import ...)` slice with `xac-parse-lisp` and validate it via `xac-check-import-form`.
// local
[[nodiscard]] std::vector<AlVal> xac_fs_parse_import(std::string slice, AlVal cur_mod, XacStrset seen, XacStrlist imps_rev) {
  const auto pr = xac_parse_lisp(slice);
  if (!(al_truthy(al_head(pr)) && al_is_pair(al_tail(pr)) && al_is_null(al_tail(al_tail(pr))))) {
    return std::vector<AlVal>{al_sym("fallback"), nullptr, nullptr};
  } else {
    const auto ir = xac_check_import_form(al_head(al_tail(pr)), cur_mod, seen, imps_rev);
    if (al_truthy(al_head(ir))) {
      return std::vector<AlVal>{al_sym("ok"), al_head(al_tail(ir)), al_tail(al_tail(ir))};
    } else {
      return std::vector<AlVal>{al_sym("err"), al_tail(ir), nullptr};
    }
  }
}

/// Scan immediate children of `(module <name> ...)` for `(import ...)` forms without constructing a full AST.
// local
[[nodiscard]] std::vector<AlVal> xac_fs_mod_body(std::string s, int64_t i, int64_t n, std::string cur_mod, XacStrset seen, XacStrlist imps_rev) {
  const auto p = xac_fs_skip_ws(s, i, n);
  if (p >= n) {
    return std::vector<AlVal>{al_sym("fallback"), int64_t{0}, nullptr, nullptr};
  } else {
    const auto c = al_at(s, p);
    if (c == int64_t{41}) {
      return std::vector<AlVal>{al_sym("ok"), al_fx_add(p, int64_t{1}), seen, imps_rev};
    } else if (c == int64_t{40}) {
      const auto hp = xac_fs_skip_ws(s, al_fx_add(p, int64_t{1}), n);
      if (hp >= n) {
        return std::vector<AlVal>{al_sym("fallback"), int64_t{0}, nullptr, nullptr};
      } else {
        const auto hc = al_at(s, hp);
        if (hc == int64_t{124}) {
          return std::vector<AlVal>{al_sym("fallback"), int64_t{0}, nullptr, nullptr};
        } else if ((hc == int64_t{41}) ||
          (hc == int64_t{40}) ||
          (hc == int64_t{34}) ||
          (hc == int64_t{39}) ||
          (hc == int64_t{96}) ||
          (hc == int64_t{44}) ||
          (hc == int64_t{35})) {
          const auto end = xac_fs_skip_balanced(s, al_fx_add(p, int64_t{1}), n, int64_t{1});
          if (end < int64_t{0}) {
            return std::vector<AlVal>{al_sym("fallback"), int64_t{0}, nullptr, nullptr};
          } else {
            return xac_fs_mod_body(s, end, n, cur_mod, seen, imps_rev);
          }
        } else {
          const auto he = al_bytes_scan_atom(s, hp);
          const auto hlen = al_fx_sub(he, hp);
          const auto hd = al_if((hlen == int64_t{6}), [&]() { return al_string_downcase(al_sub(s, hp, he)); }, [&]() { return ""; });
          if (al_equal(hd, "module")) {
            return std::vector<AlVal>{al_sym("fallback"), int64_t{0}, nullptr, nullptr};
          } else if (al_equal(hd, "import")) {
            const auto end = xac_fs_skip_balanced(s, he, n, int64_t{1});
            if (end < int64_t{0}) {
              return std::vector<AlVal>{al_sym("fallback"), int64_t{0}, nullptr, nullptr};
            } else {
              const auto ir = xac_fs_parse_import(al_sub(s, p, end), cur_mod, seen, imps_rev);
              if (al_eq(al_at_c<0>(ir), al_sym("ok"))) {
                return xac_fs_mod_body(s, end, n, cur_mod, al_at_c<1>(ir), al_at_c<2>(ir));
              } else if (al_eq(al_at_c<0>(ir), al_sym("err"))) {
                return std::vector<AlVal>{al_sym("err"), int64_t{0}, al_at_c<1>(ir), nullptr};
              } else {
                return std::vector<AlVal>{al_sym("fallback"), int64_t{0}, nullptr, nullptr};
              }
            }
          } else {
            const auto end = xac_fs_skip_balanced(s, he, n, int64_t{1});
            if (end < int64_t{0}) {
              return std::vector<AlVal>{al_sym("fallback"), int64_t{0}, nullptr, nullptr};
            } else {
              return xac_fs_mod_body(s, end, n, cur_mod, seen, imps_rev);
            }
          }
        }
      }
    } else {
      const auto end = xac_fs_skip_datum(s, p, n);
      if (end < int64_t{0}) {
        return std::vector<AlVal>{al_sym("fallback"), int64_t{0}, nullptr, nullptr};
      } else {
        return xac_fs_mod_body(s, end, n, cur_mod, seen, imps_rev);
      }
    }
  }
}

/// Scan top-level forms in raw source bytes, extracting inline module names, imports, and single-module flag without full AST allocation.
// local
[[nodiscard]] std::vector<AlVal> xac_fs_top(std::string s, int64_t i, int64_t n, XacStrset inlines, XacStrset seen, XacStrlist imps_rev, int64_t top_cnt, bool first_mod) {
  const auto p = xac_fs_skip_ws(s, i, n);
  if (p >= n) {
    return std::vector<AlVal>{
      al_sym("ok"),
      inlines,
      al_reverse(imps_rev),
      al_and((top_cnt == int64_t{1}), [&]() -> AlVal { return first_mod; }),
    };
  } else {
    const auto c = al_at(s, p);
    if (c == int64_t{41}) {
      return std::vector<AlVal>{al_sym("fallback"), nullptr, nullptr, nullptr};
    } else if (c == int64_t{40}) {
      const auto hp = xac_fs_skip_ws(s, al_fx_add(p, int64_t{1}), n);
      if (hp >= n) {
        return std::vector<AlVal>{al_sym("fallback"), nullptr, nullptr, nullptr};
      } else {
        const auto hc = al_at(s, hp);
        if (hc == int64_t{124}) {
          return std::vector<AlVal>{al_sym("fallback"), nullptr, nullptr, nullptr};
        } else if ((hc == int64_t{41}) ||
          (hc == int64_t{40}) ||
          (hc == int64_t{34}) ||
          (hc == int64_t{39}) ||
          (hc == int64_t{96}) ||
          (hc == int64_t{44}) ||
          (hc == int64_t{35})) {
          const auto end = xac_fs_skip_balanced(s, al_fx_add(p, int64_t{1}), n, int64_t{1});
          if (end < int64_t{0}) {
            return std::vector<AlVal>{al_sym("fallback"), nullptr, nullptr, nullptr};
          } else {
            return xac_fs_top(
              s,
              end,
              n,
              inlines,
              seen,
              imps_rev,
              al_fx_add(top_cnt, int64_t{1}),
              first_mod
            );
          }
        } else {
          const auto he = al_bytes_scan_atom(s, hp);
          const auto hlen = al_fx_sub(he, hp);
          const auto hd = al_if((hlen == int64_t{6}), [&]() { return al_string_downcase(al_sub(s, hp, he)); }, [&]() { return ""; });
          if (al_equal(hd, "import")) {
            const auto end = xac_fs_skip_balanced(s, he, n, int64_t{1});
            if (end < int64_t{0}) {
              return std::vector<AlVal>{al_sym("fallback"), nullptr, nullptr, nullptr};
            } else {
              const auto ir = xac_fs_parse_import(al_sub(s, p, end), nullptr, seen, imps_rev);
              if (al_eq(al_at_c<0>(ir), al_sym("ok"))) {
                return xac_fs_top(
                  s,
                  end,
                  n,
                  inlines,
                  al_at_c<1>(ir),
                  al_at_c<2>(ir),
                  al_fx_add(top_cnt, int64_t{1}),
                  first_mod
                );
              } else if (al_eq(al_at_c<0>(ir), al_sym("err"))) {
                return std::vector<AlVal>{al_sym("err"), al_at_c<1>(ir), nullptr, nullptr};
              } else {
                return std::vector<AlVal>{al_sym("fallback"), nullptr, nullptr, nullptr};
              }
            }
          } else if (al_equal(hd, "module")) {
            const auto np = xac_fs_skip_ws(s, he, n);
            const auto nc = al_if((np < n), [&]() { return al_at(s, np); }, [&]() { return int64_t{0}; });
            if ((np >= n) ||
              xac_is_delim(nc) ||
              (nc == int64_t{34}) ||
              (nc == int64_t{124}) ||
              (nc == int64_t{39}) ||
              (nc == int64_t{96}) ||
              (nc == int64_t{44})) {
              return std::vector<AlVal>{al_sym("fallback"), nullptr, nullptr, nullptr};
            } else {
              const auto ne = al_bytes_scan_atom(s, np);
              const auto npr = xac_parse_lisp(al_sub(s, np, ne));
              const auto msym = [&]() -> AlVal {
                if (al_truthy(al_head(npr)) &&
                  al_is_pair(al_tail(npr)) &&
                  al_is_null(al_tail(al_tail(npr))) &&
                  al_is_sym(al_head(al_tail(npr))) &&
                  (!al_is_null(al_head(al_tail(npr))))) {
                  return al_head(al_tail(npr));
                } else {
                  return nullptr;
                }
              }();
              if (al_is_null(msym)) {
                return std::vector<AlVal>{al_sym("fallback"), nullptr, nullptr, nullptr};
              } else {
                const auto mnm = al_str(msym);
                const auto mb = xac_fs_mod_body(s, ne, n, mnm, seen, imps_rev);
                if (al_eq(al_at_c<0>(mb), al_sym("ok"))) {
                  return xac_fs_top(
                    s,
                    al_at_c<1>(mb),
                    n,
                    al_put(inlines, mnm, true),
                    al_at_c<2>(mb),
                    al_at_c<3>(mb),
                    al_fx_add(top_cnt, int64_t{1}),
                    (first_mod || (top_cnt == int64_t{0}))
                  );
                } else if (al_eq(al_at_c<0>(mb), al_sym("err"))) {
                  return std::vector<AlVal>{al_sym("err"), al_at_c<2>(mb), nullptr, nullptr};
                } else {
                  return std::vector<AlVal>{al_sym("fallback"), nullptr, nullptr, nullptr};
                }
              }
            }
          } else {
            const auto end = xac_fs_skip_balanced(s, he, n, int64_t{1});
            if (end < int64_t{0}) {
              return std::vector<AlVal>{al_sym("fallback"), nullptr, nullptr, nullptr};
            } else {
              return xac_fs_top(
                s,
                end,
                n,
                inlines,
                seen,
                imps_rev,
                al_fx_add(top_cnt, int64_t{1}),
                first_mod
              );
            }
          }
        }
      }
    } else {
      const auto end = xac_fs_skip_datum(s, p, n);
      if (end < int64_t{0}) {
        return std::vector<AlVal>{al_sym("fallback"), nullptr, nullptr, nullptr};
      } else {
        return xac_fs_top(
          s,
          end,
          n,
          inlines,
          seen,
          imps_rev,
          al_fx_add(top_cnt, int64_t{1}),
          first_mod
        );
      }
    }
  }
}

/// Zero-AST fast import/module header scanner returning `#('ok inlines imps single-p)`, `#('err msg ...)`, or `#('fallback ...)`.
[[nodiscard]] std::vector<AlVal> xac_fast_scan_imports(std::string txt) {
  const auto n = al_len(txt);
  const auto start = xac_skip_shebang(txt, n);
  return xac_fs_top(txt, start, n, AlMap{}, AlMap{}, nullptr, int64_t{0}, false);
}

/// Check whether a byte terminates an Alien Lisp symbol token (whitespace, parens, comment, quote, comma, backquote).
[[nodiscard]] bool xac_is_delim(int64_t cc) {
  return (xac_is_ws(cc) ||
    (cc == int64_t{40}) ||
    (cc == int64_t{41}) ||
    (cc == int64_t{59}) ||
    (cc == int64_t{34}) ||
    (cc == int64_t{39}) ||
    (cc == int64_t{44}) ||
    (cc == int64_t{96}));
}

/// Skip an Alien ';' line comment up to the next LF byte or end of buffer.
[[nodiscard]] int64_t xac_skip_comment(std::string s, int64_t idx, int64_t n) {
  const auto nl = al_bytes_find_byte(s, idx, int64_t{10});
  if (nl < int64_t{0}) {
    return n;
  } else {
    return nl;
  }
}

/// Skip an Alien double-quoted string literal, honoring backslash escapes.
[[nodiscard]] int64_t xac_skip_str_bytes(std::string s, int64_t idx, int64_t n) {
  if (idx >= n) {
    return n;
  } else {
    const auto cc = al_at(s, idx);
    if (cc == int64_t{34}) {
      return al_fx_add(idx, int64_t{1});
    } else if ((cc == int64_t{92}) && (al_fx_add(idx, int64_t{1}) < n)) {
      return xac_skip_str_bytes(s, al_fx_add(idx, int64_t{2}), n);
    } else {
      return xac_skip_str_bytes(s, al_fx_add(idx, int64_t{1}), n);
    }
  }
}

/// Forward the opt-in wasm32 flags onto a reversed compiler argv; the preset goes first so an explicit
/// --wasm-min-pages after it still overrides its page floor.
[[nodiscard]] XacStrlist xac_push_wasm_flags(XacOpts opts, XacStrlist rev) {
  const auto r0 = xac_push_opt_flag(rev, "--wasm-embedded", al_get(opts, "wasm-embedded"));
  const auto r1 = xac_push_opt_flag(r0, "--wasm-no-eh", al_get(opts, "wasm-no-eh"));
  const auto r2 = xac_push_opt_flag(r1, "--wasm-no-simd", al_get(opts, "wasm-no-simd"));
  const auto r3 = xac_push_opt_flag(r2, "--wasm-no-tail-call", al_get(opts, "wasm-no-tail-call"));
  const auto r4 = xac_push_opt_flag(r3, "--wasm-compact", al_get(opts, "wasm-compact"));
  const auto r5 = xac_push_opt_flag(r4, "--wasm-strip", al_get(opts, "wasm-strip"));
  const auto r6 = xac_push_opt_flag(r5, "--wasm-import-memory", al_get(opts, "wasm-import-memory"));
  const auto r7 = xac_push_opt_kv(r6, "--wasm-min-pages", al_get(opts, "wasm-min-pages"));
  const auto r8 = xac_push_opt_kv(r7, "--wasm-max-pages", al_get(opts, "wasm-max-pages"));
  return xac_push_opt_kv(r8, "--wasm-stack-size", al_get(opts, "wasm-stack-size"));
}

