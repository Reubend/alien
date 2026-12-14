// [Alien pure view (cpp) | 174 fns, 0 structs | 1 effectful]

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
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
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
inline AlVal al_print(const AlVal&) { return nullptr; }

[[nodiscard]] AlVal xal_in_tag_of_list(auto tys, auto acc);
[[nodiscard]] AlVal xal_in_env_put(auto env, auto nm, auto ty);
[[nodiscard]] AlVal xal_in_bind_pat_fields(auto pat, auto env, auto vmap);
[[nodiscard]] AlVal xal_in_bind_pat_args(auto args, auto ftypes, auto env, auto vmap);
[[nodiscard]] AlVal xal_in_bind_pat_list(auto xs, auto env, auto vmap);
[[nodiscard]] AlVal xal_in_bind_mv_loop(auto vs, auto es, auto env);
[[nodiscard]] AlVal xal_in_lambda_env(auto ps, auto args, auto env);
[[nodiscard]] AlVal xal_in_ty_of(auto e, auto env);
[[nodiscard]] AlVal xal_in_check_expr(auto e, auto env, auto where);
[[nodiscard]] AlVal xal_in_check_no_num(auto e, auto env, auto where, auto what);
[[nodiscard]] AlVal xal_in_pats_all_var_p(auto cls);
[[nodiscard]] AlVal xal_in_check_sop(auto rec, auto args, auto env, auto where, auto op);
[[nodiscard]] AlVal xal_in_body_expr(auto body);
[[nodiscard]] AlVal xal_mod_trait_method_names(auto xs, auto acc);
[[nodiscard]] AlVal xal_mod_type_expr_p_with(auto expr, auto env, auto allow_bang, auto in_arg);
[[nodiscard]] AlVal xal_mod_rw_type_eval(auto texpr, auto tpset, auto env, auto kstk);
[[nodiscard]] AlVal xal_mod_rw_type_cont(auto res, auto tpset, auto env, auto kstk);
[[nodiscard]] AlVal xal_mod_pat_list(auto xs, auto env, auto pvars, auto kstk);
[[nodiscard]] AlVal xal_mod_pat_cont(auto res, auto pvars, auto env, auto kstk);
[[nodiscard]] AlVal xal_mod_rw_expr_eval(auto expr, auto lex, auto env, auto kstk);
[[nodiscard]] AlVal xal_mod_rw_expr_cont(auto res, auto lex, auto env, auto kstk);
[[nodiscard]] AlVal xal_mod_super_kw_p(auto x);
[[nodiscard]] AlVal xal_mod_assoc_entry_p(auto e);
[[nodiscard]] AlVal xal_mod_assoc_typmap(auto xs, auto n, auto typmap);
[[nodiscard]] AlVal xal_mod_rw_assoc_decl(auto e, auto curmod, auto env);
[[nodiscard]] AlVal xal_mod_rw_type_all(auto ts, auto tpset, auto env, auto acc);
[[nodiscard]] AlVal xal_mod_rev_onto(auto acc, auto tail);
[[nodiscard]] AlVal xal_mod_rw_where_cons(auto cs, auto env, auto acc);
[[nodiscard]] AlVal xal_mod_where_def_p(auto f);
[[nodiscard]] AlVal xal_mod_constrained_def_p(auto f);
[[nodiscard]] AlVal xal_t18c_lean_erase_forms(auto forms, auto acc);

/// Recursively verifies that every typed-vector op (`i64`/`i32`/`u8`/`f32`) has provable bounds, ranges, or matching lengths.
[[nodiscard]] AlVal xal_check_i64vec_expr(auto expr, auto vt, auto fn_name, auto vmap) {
  if (al_is_vec(expr)) {
    return al_cons(true, nullptr);
  } else if (!al_is_pair(expr)) {
    return al_cons(true, nullptr);
  } else {
    const auto hd = al_head(expr);
    if (!al_is_sym(hd)) {
      if (al_truthy(xal_proper_list_p(expr))) {
        return xal_check_i64vec_list(expr, vt, fn_name, vmap);
      } else {
        return al_cons(true, nullptr);
      }
    } else if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("__xa_vec_lit"))) {
      return al_cons(true, nullptr);
    } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("par-let")) || al_eq(hd, al_sym("let*"))) &&
      al_is_pair(al_tail(expr)) &&
      al_truthy(xal_proper_list_p(al_head(al_tail(expr))))) {
      return xal_let_ok(
        (rb(
          xal_check_i64vec_let_binds(
            al_head(al_tail(expr)),
            vt,
            vt,
            al_eq(hd, al_sym("let*")),
            fn_name,
            vmap
          )
        ))(),
        xal_check_i64vec_list(al_tail(al_tail(expr)), rb, fn_name, vmap)
      );
    } else if ((al_eq(hd, al_sym("mv-let")) || al_eq(hd, al_sym("bind"))) &&
      al_is_pair(al_tail(expr)) &&
      al_is_pair(al_tail(al_tail(expr)))) {
      return xal_let_ok(
        (rv(xal_check_i64vec_expr(al_nth(int64_t{2}, expr), vt, fn_name, vmap)))(),
        [&]() -> AlVal {
          const auto vt1 = al_if(al_truthy(xal_proper_list_p(al_head(al_tail(expr)))), [&]() { return xal_vt_clear_syms(vt, xal_extract_bind_syms(al_head(al_tail(expr)), nullptr)); }, [&]() { return vt; });
          return xal_check_i64vec_list(al_tail(al_tail(al_tail(expr))), vt1, fn_name, vmap);
        }()
      );
    } else if (al_eq(hd, al_sym("lambda")) && al_is_pair(al_tail(expr))) {
      const auto vt1 = [&]() -> AlVal {
        if (al_truthy(xal_proper_list_p(al_head(al_tail(expr))))) {
          return xal_bind_lambda_vlen_params(
            al_head(al_tail(expr)),
            xal_vt_clear_syms(vt, xal_extract_bind_syms(al_head(al_tail(expr)), nullptr))
          );
        } else {
          return vt;
        }
      }();
      const auto rest = al_tail(al_tail(expr));
      const auto body = [&]() -> AlVal {
        if (al_is_pair(rest) &&
          al_truthy(xal_arrow_sym_p(al_head(rest))) &&
          al_is_pair(al_tail(rest)) &&
          al_is_pair(al_tail(al_tail(rest)))) {
          return al_tail(al_tail(rest));
        } else {
          return rest;
        }
      }();
      return xal_check_i64vec_list(body, vt1, fn_name, vmap);
    } else if (al_eq(hd, al_sym("if")) &&
      al_truthy(xal_proper_list_p(expr)) &&
      ((xal_proper_list_len(expr) == int64_t{3}) || (xal_proper_list_len(expr) == int64_t{4}))) {
      const auto cond_e = al_nth(int64_t{1}, expr);
      return xal_let_ok(
        (rc(xal_check_i64vec_expr(cond_e, vt, fn_name, vmap)))(),
        [&]() -> AlVal {
          const auto rt = xal_check_i64vec_expr(
            al_nth(int64_t{2}, expr),
            xal_vt_add_nz_from_pred(cond_e, vt),
            fn_name,
            vmap
          );
          if (al_is_null(al_head(rt))) {
            return rt;
          } else if (xal_proper_list_len(expr) == int64_t{4}) {
            return xal_check_i64vec_expr(
              al_nth(int64_t{3}, expr),
              xal_vt_add_nz_from_pred(al_list(al_sym("not"), cond_e), vt),
              fn_name,
              vmap
            );
          } else {
            return al_cons(true, nullptr);
          }
        }()
      );
    } else if (al_eq(hd, al_sym("cond"))) {
      return xal_check_i64vec_cond(al_tail(expr), vt, fn_name, vmap);
    } else if ((al_eq(hd, al_sym("match")) || al_eq(hd, al_sym("case"))) && al_is_pair(al_tail(expr))) {
      return xal_let_ok(
        (rs(xal_check_i64vec_expr(al_head(al_tail(expr)), vt, fn_name, vmap)))(),
        xal_check_i64vec_match_clauses(
          al_tail(al_tail(expr)),
          vt,
          al_eq(hd, al_sym("match")),
          fn_name,
          vmap
        )
      );
    } else if (al_truthy(xal_t21c_vecx_op_p(hd))) {
      const auto args = al_tail(expr);
      const auto ra = al_if(al_truthy(xal_proper_list_p(args)), [&]() { return xal_check_i64vec_list(args, vt, fn_name, vmap); }, [&]() { return al_cons(true, nullptr); });
      if (al_is_null(al_head(ra))) {
        return ra;
      } else {
        return xal_t21c_audit_vecx_expr(hd, args, vt, fn_name);
      }
    } else if (al_truthy(xal_vec_safe_op_p(hd))) {
      const auto args = al_tail(expr);
      const auto ra = al_if(al_truthy(xal_proper_list_p(args)), [&]() { return xal_check_i64vec_list(args, vt, fn_name, vmap); }, [&]() { return al_cons(true, nullptr); });
      if (al_is_null(al_head(ra))) {
        return ra;
      } else if (al_truthy(xal_proper_list_p(args)) && al_truthy(xal_vec_safe_p(hd, args, vt))) {
        return al_cons(true, nullptr);
      } else {
        return al_cons(nullptr, al_cat("Lean verify error: unsafe ", al_str(hd), " in ", fn_name, " (missing provable bounds, range, or matching length guard)"));
      }
    } else {
      if (al_truthy(xal_proper_list_p(al_tail(expr)))) {
        return xal_check_i64vec_list(al_tail(expr), vt, fn_name, vmap);
      } else {
        return al_cons(true, nullptr);
      }
    }
  }
}

/// Audits `requires` clauses for typed-vector safety while accumulating their predicate facts into `vt`.
[[nodiscard]] AlVal xal_check_i64vec_reqs(auto reqs, auto vt, auto fn_name, auto vmap) {
  if (al_is_null(reqs)) {
    return al_cons(true, vt);
  } else {
    return xal_let_ok(
      (r(xal_check_i64vec_expr(al_head(reqs), vt, fn_name, vmap)))(),
      xal_check_i64vec_reqs(
        al_tail(reqs),
        xal_vt_add_nz_from_pred(al_head(reqs), vt),
        fn_name,
        vmap
      )
    );
  }
}

/// Worklist scan checking whether any expression references a typed-vector safe op so top-level i64-vec checking can skip irrelevant forms.
[[nodiscard]] AlVal xal_has_vec_safe_op_loop(auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto expr = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_pair(expr)) {
      const auto hd = al_head(expr);
      const auto tl = al_tail(expr);
      if (al_is_sym(hd)) {
        if (al_truthy(xal_vec_safe_op_p(hd)) || al_truthy(xal_t21c_vecx_op_p(hd))) {
          return true;
        } else {
          return xal_has_vec_safe_op_loop(al_if(al_is_null(tl), [&]() { return rem; }, [&]() { return al_cons(tl, rem); }));
        }
      } else if (al_is_pair(hd)) {
        return xal_has_vec_safe_op_loop(al_if(al_is_null(tl), [&]() { return al_cons(hd, rem); }, [&]() { return al_cons(hd, al_cons(tl, rem)); }));
      } else {
        return xal_has_vec_safe_op_loop(al_if(al_is_null(tl), [&]() { return rem; }, [&]() { return al_cons(tl, rem); }));
      }
    } else if (al_is_vec(expr)) {
      return xal_has_vec_safe_op_loop(rem);
    } else {
      return xal_has_vec_safe_op_loop(rem);
    }
  }
}

/// One pass verifying non-recursive zero-`requires` defuns whose bodies statically match their declared packed-vector return length.
// local
[[nodiscard]] AlVal xal_collect_defun_ret_vlens_pass(auto defuns, auto smap, auto dmap, auto acc, auto changed) {
  if (al_is_null(defuns)) {
    return al_cons(changed, acc);
  } else {
    const auto d = al_head(defuns);
    const auto nm = al_at_c<0>(d);
    const auto vl = xal_packed_vec_type_len(al_at_c<4>(d));
    if (al_is_null(vl) ||
      al_has(acc, nm) ||
      (!al_is_null(al_at_c<6>(d))) ||
      (!al_is_null(al_at_c<12>(d)))) {
      return xal_collect_defun_ret_vlens_pass(al_tail(defuns), smap, dmap, acc, changed);
    } else {
      const auto vt0a = xal_bind_i64_params_only(al_at_c<1>(d), al_at_c<3>(d), AlMap{}, smap, dmap, nullptr);
      const auto vt0 = al_if(al_list_empty(al_map_keys(acc)), [&]() { return vt0a; }, [&]() { return al_put(vt0a, int64_t{14}, acc); });
      if (al_equal(xal_progn_exact_vec_len(al_at_c<2>(d), vt0, nullptr), vl)) {
        return xal_collect_defun_ret_vlens_pass(
          al_tail(defuns),
          smap,
          dmap,
          al_put(acc, nm, al_cons(vl, xal_param_vlens_list(al_at_c<3>(d), nullptr))),
          true
        );
      } else {
        return xal_collect_defun_ret_vlens_pass(al_tail(defuns), smap, dmap, acc, changed);
      }
    }
  }
}

/// Fixed-point collection of `{fn-sym -> (ret-len . param-vlens)}` only for zero-`requires` defuns with verified body length.
// local
[[nodiscard]] AlVal xal_collect_defun_ret_vlens(auto defuns, auto smap, auto dmap, auto acc) {
  const auto res = xal_collect_defun_ret_vlens_pass(defuns, smap, dmap, acc, nullptr);
  if (al_truthy(al_head(res))) {
    return xal_collect_defun_ret_vlens(defuns, smap, dmap, al_tail(res));
  } else {
    return al_tail(res);
  }
}

/// Runs the typed-vector soundness audit across every pure function's preconditions, body, postconditions, and measures.
// local
[[nodiscard]] AlVal xal_check_i64vec_defuns_loop(auto defuns, auto smap, auto dmap, auto vmap, auto fn_vlens) {
  if (al_is_null(defuns)) {
    return al_cons(true, nullptr);
  } else {
    const auto d = al_head(defuns);
    const auto body = al_at_c<2>(d);
    const auto reqs = al_at_c<6>(d);
    const auto ens = al_at_c<7>(d);
    const auto decs = al_at_c<8>(d);
    const auto stk = xal_rev_append(reqs, xal_rev_append(ens, xal_rev_append(decs, body)));
    if (!al_truthy(xal_has_vec_safe_op_loop(stk))) {
      return xal_check_i64vec_defuns_loop(al_tail(defuns), smap, dmap, vmap, fn_vlens);
    } else {
      const auto nm = al_str(al_at_c<0>(d));
      const auto params = al_at_c<1>(d);
      const auto ptypes = al_at_c<3>(d);
      const auto ret_ty = al_at_c<4>(d);
      const auto fn_tparams = al_at_c<12>(d);
      const auto smap1 = xal_map_del_syms(smap, fn_tparams);
      const auto dmap1 = xal_map_del_syms(dmap, fn_tparams);
      const auto ret_k = xal_type_kind(ret_ty, smap1, dmap1);
      const auto allow_big = al_and(al_is_pair(ret_k), [&]() -> AlVal { return xaln_tag_p(ret_k, al_sym("struct")); });
      const auto vt0a = xal_bind_i64_params_only(params, ptypes, AlMap{}, smap1, dmap1, allow_big);
      const auto vt0 = al_if(al_list_empty(al_map_keys(fn_vlens)), [&]() { return vt0a; }, [&]() { return al_put(vt0a, int64_t{14}, fn_vlens); });
      return xal_let_ok(
        (vt(xal_check_i64vec_reqs(reqs, vt0, nm, vmap)))(rb(xal_check_i64vec_list(body, vt, nm, vmap)), re(xal_check_i64vec_list(ens, vt, nm, vmap)), rd(xal_check_i64vec_list(decs, vt, nm, vmap))),
        xal_check_i64vec_defuns_loop(al_tail(defuns), smap, dmap, vmap, fn_vlens)
      );
    }
  }
}

/// Entry point running the typed-vector soundness audit across all pure functions with verified return-length propagation.
[[nodiscard]] AlVal xal_check_i64vec_defuns(auto defuns, auto smap, auto dmap, auto vmap) {
  return xal_check_i64vec_defuns_loop(
    defuns,
    smap,
    dmap,
    vmap,
    xal_collect_defun_ret_vlens(defuns, smap, dmap, AlMap{})
  );
}

/// Verify typed-vector safety across both sides of every parsed `law`, `bidi-law`, or `verify-theorem`.
[[nodiscard]] AlVal xal_check_i64vec_laws(auto laws, auto vmap) {
  if (al_is_null(laws)) {
    return al_cons(true, nullptr);
  } else {
    const auto f = al_head(laws);
    return xal_let_ok(
      (r(
        xal_check_i64vec_list(
          al_list(al_nth(int64_t{3}, f), al_nth(int64_t{4}, f)),
          AlMap{},
          al_cat("law ", al_str(al_head(al_tail(f)))),
          vmap
        )
      ))(),
      xal_check_i64vec_laws(al_tail(laws), vmap)
    );
  }
}

/// Verify typed-vector safety for non-declaration top-level expressions when a vector-safe op is present.
[[nodiscard]] AlVal xal_check_i64vec_top_other(auto top_other, auto vmap) {
  if (al_is_null(top_other)) {
    return al_cons(true, nullptr);
  } else {
    return xal_let_ok(
      (r(xal_check_i64vec_expr(al_head(top_other), AlMap{}, "top-level", vmap)))(),
      xal_check_i64vec_top_other(al_tail(top_other), vmap)
    );
  }
}

/// Run typed-vector safety verification across pre-parsed defuns, laws, and (when vector-safe ops appear) other top-level expressions.
[[nodiscard]] AlVal xal_check_i64vec_parsed(auto defuns, auto laws, auto top_other, auto tenv) {
  const auto smap = xal_tenv_smap(tenv);
  const auto dmap = xal_tenv_dmap(tenv);
  const auto vmap = xal_tenv_vmap(tenv);
  return xal_let_ok(
    (rd(xal_check_i64vec_defuns(defuns, smap, dmap, vmap)))(rl(al_if(al_is_null(laws), [&]() { return al_cons(true, nullptr); }, [&]() { return xal_check_i64vec_laws(laws, vmap); }))),
    al_if((al_is_null(top_other) || (!al_truthy(xal_has_vec_safe_op_loop(top_other)))), [&]() { return al_cons(true, nullptr); }, [&]() { return xal_check_i64vec_top_other(top_other, vmap); })
  );
}

/// Classifies a type annotation as the exact `int` ('intx), the numeric union `num` ('num), or neither,
/// looking through `(? T)` and `(or ...)` so an optional or union-typed value keeps its tag.
[[nodiscard]] AlVal xal_in_tag_of_type(auto ty) {
  if (al_truthy(xal_int_exact_type_p(ty))) {
    return al_sym("intx");
  } else if (al_truthy(xal_num_type_p(ty))) {
    return al_sym("num");
  } else if (!(al_is_pair(ty) &&
    al_truthy(xal_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))))) {
    return nullptr;
  } else {
    const auto h = xal_unbang_type_str(al_head(ty));
    if (al_equal(h, "?") && (xal_proper_list_len(al_tail(ty)) == int64_t{1})) {
      return xal_in_tag_of_type(al_head(al_tail(ty)));
    } else if (al_equal(h, "or")) {
      return xal_in_tag_of_list(al_tail(ty), nullptr);
    } else {
      return nullptr;
    }
  }
}

/// Joins the tags of a union's members: `num` dominates, then `intx`.
[[nodiscard]] AlVal xal_in_tag_of_list(auto tys, auto acc) {
  if (!al_is_pair(tys)) {
    return acc;
  } else {
    const auto tg = xal_in_tag_of_type(al_head(tys));
    return xal_in_tag_of_list(
      al_tail(tys),
      [&]() -> AlVal {
        if (al_eq(acc, al_sym("num"))) {
          return acc;
        } else if (al_is_null(tg)) {
          return acc;
        } else {
          return tg;
        }
      }()
    );
  }
}

/// Element type of a container type, the type a `car`, `at`, `nth` or `vec-ref` read yields.
[[nodiscard]] AlVal xal_in_elem_ty(auto ty) {
  if (!(al_is_pair(ty) &&
    al_truthy(xal_proper_list_p(ty)) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))))) {
    return nullptr;
  } else {
    const auto h = xal_unbang_type_str(al_head(ty));
    const auto n = xal_proper_list_len(al_tail(ty));
    if ((al_equal(h, "list") || al_equal(h, "pvec")) && (n == int64_t{1})) {
      return al_head(al_tail(ty));
    } else if (al_equal(h, "vec") && (n >= int64_t{1})) {
      return al_head(al_tail(ty));
    } else if (al_equal(h, "pair") && (n == int64_t{2})) {
      return al_head(al_tail(ty));
    } else if (al_equal(h, "?") && (n == int64_t{1})) {
      return xal_in_elem_ty(al_head(al_tail(ty)));
    } else {
      return nullptr;
    }
  }
}

/// Recognizes every fixnum-only (`fx`-prefixed) operator, whose wrap/trap semantics need a proved fix61 range.
[[nodiscard]] AlVal xal_in_fx_op_p(auto op) {
  return al_and(
    al_is_sym(op),
    [&]() -> AlVal {
      return al_and(
        (!al_is_null(op)),
        [&]() -> AlVal {
          return al_and(
            (!(al_eq(op, true))),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto s = al_string_downcase(al_str(op));
                return ((al_len(s) >= int64_t{3}) &&
                  (al_at_c<0>(s) == int64_t{102}) &&
                  (al_at_c<1>(s) == int64_t{120}));
              }();
            }
          );
        }
      );
    }
  );
}

/// Recognizes the arithmetic and comparison operators that have no faithful model over the `num` union.
[[nodiscard]] AlVal xal_in_arith_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("+"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("/"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mod"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("rem"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("<"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym(">"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("<="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym(">="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("="))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("eq"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("equal"))) {
    return true;
  } else {
    return xal_in_fx_op_p(op);
  }
}

/// Recognizes the integer arithmetic heads whose result type is the join of their operand types.
[[nodiscard]] AlVal xal_in_arith_head_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("+"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("-"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("*"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("/"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("mod"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("rem"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Recognizes the reads that yield a container's element type.
[[nodiscard]] AlVal xal_in_elem_read_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("car"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("cadr"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("at"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("nth"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pvec-ref"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("list-head-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("vec-get-or"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("pvec-get-or"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Recognizes the packed-vector operations whose element argument the runtime range-checks as `i64` or `f32`.
[[nodiscard]] AlVal xal_in_packed_op_p(auto op) {
  const auto xar_case_k = op;
  if (al_equal(xar_case_k, al_sym("i64-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i64-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("i32-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("u8-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-set"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f32-vec-scale"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64-vec-make"))) {
    return true;
  } else if (al_equal(xar_case_k, al_sym("f64-vec-set"))) {
    return true;
  } else {
    return nullptr;
  }
}

/// Joins two static types at a control-flow merge for tag purposes: the more dangerous tag wins.
[[nodiscard]] AlVal xal_in_join_ty(auto a, auto b) {
  const auto ta = xal_in_tag_of_type(a);
  const auto tb = xal_in_tag_of_type(b);
  if (al_eq(ta, al_sym("num")) || al_eq(tb, al_sym("num"))) {
    return al_sym("num");
  } else if (al_eq(ta, al_sym("intx"))) {
    return a;
  } else if (al_eq(tb, al_sym("intx"))) {
    return b;
  } else {
    return nullptr;
  }
}

/// Joins the static types of a list of alternatives.
[[nodiscard]] AlVal xal_in_join_list(auto es, auto env, auto acc) {
  if (!al_is_pair(es)) {
    return acc;
  } else {
    return xal_in_join_list(al_tail(es), env, xal_in_join_ty(acc, xal_in_ty_of(al_head(es), env)));
  }
}

/// Static type of the last expression of a body, the value a `let`, `progn` or clause produces.
[[nodiscard]] AlVal xal_in_last_ty(auto es, auto env) {
  if (!al_is_pair(es)) {
    return nullptr;
  } else if (!al_is_pair(al_tail(es))) {
    return xal_in_ty_of(al_head(es), env);
  } else {
    return xal_in_last_ty(al_tail(es), env);
  }
}

/// Static types of the bodies of `cond`, `case` or `match` clauses, joined.
[[nodiscard]] AlVal xal_in_clauses_ty(auto cls, auto env, auto skip, auto acc) {
  if (!al_is_pair(cls)) {
    return acc;
  } else {
    const auto cl = al_head(cls);
    return xal_in_clauses_ty(
      al_tail(cls),
      env,
      skip,
      [&]() -> AlVal {
        if (al_is_pair(cl) && al_truthy(xal_proper_list_p(cl))) {
          return xal_in_join_ty(
            acc,
            xal_in_last_ty(
              al_if(al_truthy(skip), [&]() { return al_tail(cl); }, [&]() { return cl; }),
              env
            )
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Extends the variable-type environment with one `let`/`let*` binding list.
[[nodiscard]] AlVal xal_in_bind_env(auto binds, auto env, auto cur, auto seq_p) {
  if (!al_is_pair(binds)) {
    return cur;
  } else {
    const auto b = al_head(binds);
    if (!(al_is_pair(b) && (xal_proper_list_len(b) == int64_t{2}))) {
      return xal_in_bind_env(al_tail(binds), env, cur, seq_p);
    } else {
      const auto lp = xal_let_lhs_parts(al_head(b));
      return xal_in_bind_env(
        al_tail(binds),
        env,
        [&]() -> AlVal {
          if (al_is_null(lp)) {
            return cur;
          } else {
            return xal_in_env_put(
              cur,
              al_at_c<0>(lp),
              [&]() -> AlVal {
                if (al_truthy(al_at_c<1>(lp))) {
                  return al_at_c<2>(lp);
                } else {
                  return xal_in_ty_of(
                    al_head(al_tail(b)),
                    al_if(al_truthy(seq_p), [&]() { return cur; }, [&]() { return env; })
                  );
                }
              }()
            );
          }
        }(),
        seq_p
      );
    }
  }
}

/// Records one variable's static type (nil clears a shadowed outer binding).
[[nodiscard]] AlVal xal_in_env_put(auto env, auto nm, auto ty) {
  if (al_is_sym(nm) && (!al_is_null(nm)) && (!(al_eq(nm, true)))) {
    return std::vector<AlVal>{
      al_put(al_at_c<0>(env), nm, ty),
      al_at_c<1>(env),
      al_at_c<2>(env),
      al_at_c<3>(env),
      al_at_c<4>(env),
    };
  } else {
    return env;
  }
}

/// Clears a list of binder names so an inner binder never inherits an outer type.
[[nodiscard]] AlVal xal_in_env_clear(auto env, auto names) {
  if (al_is_null(names)) {
    return env;
  } else {
    return xal_in_env_clear(xal_in_env_put(env, al_head(names), nullptr), al_tail(names));
  }
}

/// Extends the environment with a typed parameter list (`(x int)` annotations; bare names clear).
[[nodiscard]] AlVal xal_in_env_params(auto ps, auto env) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    const auto nm = al_if(al_is_pair(p), [&]() { return al_head(p); }, [&]() { return p; });
    const auto ty = al_if((al_is_pair(p) && (xal_proper_list_len(p) >= int64_t{2})), [&]() { return al_head(al_tail(p)); }, [&]() { return nullptr; });
    return xal_in_env_params(al_tail(ps), xal_in_env_put(env, nm, ty));
  }
}

/// Binds a `match` pattern: a bare variable takes the scrutinee's type, a data-variant pattern binds each
/// field to its declared field type, and every other binder is cleared.
[[nodiscard]] AlVal xal_in_bind_pat(auto pat, auto sty, auto env) {
  const auto vmap = al_at_c<2>(env);
  const auto env0 = xal_in_env_clear(env, xal_collect_pat_vars(pat, vmap, nullptr));
  if (al_is_sym(pat) && (!al_is_null(pat)) && (!(al_eq(pat, true))) && (!(al_has(vmap, pat)))) {
    return xal_in_env_put(env0, pat, sty);
  } else {
    return xal_in_bind_pat_fields(pat, env0, vmap);
  }
}

/// Binds the positional fields of a data-variant pattern to their declared field types, at any depth.
[[nodiscard]] AlVal xal_in_bind_pat_fields(auto pat, auto env, auto vmap) {
  if (!(al_is_pair(pat) && al_truthy(xal_proper_list_p(pat)))) {
    return env;
  } else if (al_is_sym(al_head(pat)) && (!al_is_null(al_head(pat))) && al_has(vmap, al_head(pat))) {
    return xal_in_bind_pat_args(al_tail(pat), al_at_c<3>(al_get(vmap, al_head(pat))), env, vmap);
  } else {
    return xal_in_bind_pat_list(pat, env, vmap);
  }
}

/// Binds one data-variant pattern's arguments to the variant's declared field types.
[[nodiscard]] AlVal xal_in_bind_pat_args(auto args, auto ftypes, auto env, auto vmap) {
  if (!al_is_pair(args)) {
    return env;
  } else {
    const auto a = al_head(args);
    const auto ft = al_list_head_or(ftypes, nullptr);
    const auto env1 = al_if((al_is_sym(a) && (!al_is_null(a)) && (!(al_eq(a, true)))), [&]() { return xal_in_env_put(env, a, ft); }, [&]() { return xal_in_bind_pat_fields(a, env, vmap); });
    return xal_in_bind_pat_args(
      al_tail(args),
      al_if(al_is_pair(ftypes), [&]() { return al_tail(ftypes); }, [&]() { return nullptr; }),
      env1,
      vmap
    );
  }
}

/// Walks a sub-pattern list rebinding every nested data-variant pattern it contains.
[[nodiscard]] AlVal xal_in_bind_pat_list(auto xs, auto env, auto vmap) {
  if (!al_is_pair(xs)) {
    return env;
  } else {
    return xal_in_bind_pat_list(al_tail(xs), xal_in_bind_pat_fields(al_head(xs), env, vmap), vmap);
  }
}

/// Static types of a `match`/`recv-match` arm body list, joined, with pattern binders bound.
[[nodiscard]] AlVal xal_in_match_ty(auto cls, auto sty, auto env, auto acc) {
  if (!al_is_pair(cls)) {
    return acc;
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xal_proper_list_p(cl)))) {
      return xal_in_match_ty(al_tail(cls), sty, env, acc);
    } else {
      const auto sr = xal_split_match_clause(cl);
      if (al_is_null(al_at_c<0>(sr))) {
        return xal_in_match_ty(al_tail(cls), sty, env, acc);
      } else {
        return xal_in_match_ty(
          al_tail(cls),
          sty,
          env,
          xal_in_join_ty(
            acc,
            xal_in_last_ty(al_at_c<4>(sr), xal_in_bind_pat(al_at_c<1>(sr), sty, env))
          )
        );
      }
    }
  }
}

/// Binds the targets of a `bind`/`mv-let` to the component types of a direct `(values ...)` producer.
[[nodiscard]] AlVal xal_in_bind_mv(auto vars, auto prod, auto env) {
  const auto vs = xal_mv_binder_syms(vars, nullptr);
  if (al_is_pair(prod) &&
    al_truthy(xaln_tag_p(prod, al_sym("values"))) &&
    al_truthy(xal_proper_list_p(prod))) {
    return xal_in_bind_mv_loop(vs, al_tail(prod), env);
  } else {
    return xal_in_env_clear(env, vs);
  }
}

/// Binds each `bind` target to the static type of the matching `(values ...)` component.
[[nodiscard]] AlVal xal_in_bind_mv_loop(auto vs, auto es, auto env) {
  if (al_is_null(vs)) {
    return env;
  } else {
    return xal_in_bind_mv_loop(
      al_tail(vs),
      al_if(al_is_pair(es), [&]() { return al_tail(es); }, [&]() { return nullptr; }),
      xal_in_env_put(
        env,
        al_head(vs),
        al_if(al_is_pair(es), [&]() { return xal_in_ty_of(al_head(es), env); }, [&]() { return nullptr; })
      )
    );
  }
}

/// Static type of an applied lambda `((lambda (p ...) body) arg ...)`, with its parameters bound to the
/// argument types so a value passed into an untyped lambda keeps its type.
[[nodiscard]] AlVal xal_in_lambda_app_ty(auto hd, auto args, auto env) {
  if (!(al_truthy(xal_proper_list_p(hd)) &&
    (xal_proper_list_len(hd) >= int64_t{3}) &&
    al_truthy(xal_proper_list_p(al_head(al_tail(hd)))))) {
    return nullptr;
  } else {
    return xal_in_last_ty(al_tail(al_tail(hd)), xal_in_lambda_env(al_head(al_tail(hd)), args, env));
  }
}

/// Binds an applied lambda's parameters to the static types of the arguments at the call.
[[nodiscard]] AlVal xal_in_lambda_env(auto ps, auto args, auto env) {
  if (!al_is_pair(ps)) {
    return env;
  } else {
    const auto p = al_head(ps);
    const auto nm = al_if(al_is_pair(p), [&]() { return al_head(p); }, [&]() { return p; });
    const auto dty = al_if((al_is_pair(p) && (xal_proper_list_len(p) >= int64_t{2})), [&]() { return al_head(al_tail(p)); }, [&]() { return nullptr; });
    const auto aty = al_if(al_is_pair(args), [&]() { return xal_in_ty_of(al_head(args), env); }, [&]() { return nullptr; });
    return xal_in_lambda_env(
      al_tail(ps),
      al_if(al_is_pair(args), [&]() { return al_tail(args); }, [&]() { return nullptr; }),
      xal_in_env_put(
        env,
        nm,
        al_if(al_is_null(dty), [&]() { return aty; }, [&]() { return dty; })
      )
    );
  }
}

/// Static type of an expression: tracked variables, callee results, struct and variant field reads, element
/// reads, arithmetic joins and every control-flow merge.  nil means "not tracked", never "safe to wrap".
[[nodiscard]] AlVal xal_in_ty_of(auto e, auto env) {
  if (al_is_int(e)) {
    return nullptr;
  } else if (al_is_sym(e) && (!al_is_null(e)) && (!(al_eq(e, true)))) {
    return al_map_get_or(al_at_c<0>(env), e, nullptr);
  } else if (!(al_is_pair(e) && al_truthy(xal_proper_list_p(e)))) {
    return nullptr;
  } else if (al_is_pair(al_head(e)) && al_eq(al_head(al_head(e)), al_sym("lambda"))) {
    return xal_in_lambda_app_ty(al_head(e), al_tail(e), env);
  } else if (!(al_is_sym(al_head(e)) && (!al_is_null(al_head(e))))) {
    return nullptr;
  } else if (al_has(al_at_c<0>(env), al_head(e))) {
    return nullptr;
  } else {
    const auto hd = al_head(e);
    const auto args = al_tail(e);
    const auto n = xal_proper_list_len(al_tail(e));
    if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("quasiquote"))) {
      return nullptr;
    } else if (al_eq(hd, al_sym("if")) && (n >= int64_t{3})) {
      return xal_in_join_ty(
        xal_in_ty_of(al_nth(int64_t{2}, e), env),
        xal_in_ty_of(al_nth(int64_t{3}, e), env)
      );
    } else if (al_eq(hd, al_sym("if")) && (n == int64_t{2})) {
      return xal_in_ty_of(al_nth(int64_t{2}, e), env);
    } else if (al_eq(hd, al_sym("progn"))) {
      return xal_in_last_ty(args, env);
    } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("let*")) || al_eq(hd, al_sym("par-let"))) &&
      (n >= int64_t{1}) &&
      al_truthy(xal_proper_list_p(al_head(args)))) {
      return xal_in_last_ty(
        al_tail(args),
        xal_in_bind_env(al_head(args), env, env, (!(al_eq(hd, al_sym("let")))))
      );
    } else if (al_eq(hd, al_sym("cond"))) {
      return xal_in_clauses_ty(args, env, true, nullptr);
    } else if (al_eq(hd, al_sym("case")) && (n >= int64_t{1})) {
      return xal_in_clauses_ty(al_tail(args), env, true, nullptr);
    } else if ((al_eq(hd, al_sym("match")) || al_eq(hd, al_sym("recv-match"))) && (n >= int64_t{1})) {
      return xal_in_match_ty(al_tail(args), xal_in_ty_of(al_head(args), env), env, nullptr);
    } else if ((al_eq(hd, al_sym("bind")) || al_eq(hd, al_sym("mv-let"))) &&
      (n >= int64_t{2}) &&
      al_truthy(xal_proper_list_p(al_head(args)))) {
      return xal_in_last_ty(
        al_tail(al_tail(args)),
        xal_in_bind_mv(al_head(args), al_nth(int64_t{1}, args), env)
      );
    } else if (al_eq(hd, al_sym("with-arena")) && (n >= int64_t{1})) {
      return xal_in_last_ty(args, env);
    } else if (al_eq(hd, al_sym("catch-return")) && (n >= int64_t{1})) {
      return xal_in_last_ty(args, env);
    } else if (al_truthy(xal_in_arith_head_p(hd))) {
      return xal_in_join_list(args, env, nullptr);
    } else if (al_truthy(xal_in_elem_read_p(hd)) && (n >= int64_t{1})) {
      return xal_in_elem_ty(
        xal_in_ty_of(
          al_if(al_eq(hd, al_sym("nth")), [&]() { return al_nth(int64_t{2}, e); }, [&]() { return al_head(args); }),
          env
        )
      );
    } else if (al_has(al_at_c<3>(env), hd)) {
      const auto rec = al_get(al_at_c<3>(env), hd);
      if (al_eq(al_at_c<0>(rec), al_sym("get"))) {
        return al_at_c<3>(rec);
      } else if (al_eq(al_at_c<0>(rec), al_sym("make"))) {
        return al_at_c<1>(rec);
      } else {
        return nullptr;
      }
    } else if (al_has(al_at_c<1>(env), hd)) {
      return al_get(al_at_c<1>(env), hd);
    } else {
      return nullptr;
    }
  }
}

/// The static tag of an expression: the only two tags this pass acts on.
[[nodiscard]] AlVal xal_in_tag(auto e, auto env) {
  return xal_in_tag_of_type(xal_in_ty_of(e, env));
}

/// Reports the first argument carrying a rejected tag, or nil when every argument is acceptable.
[[nodiscard]] AlVal xal_in_bad_arg(auto args, auto env, auto want_num_only) {
  if (!al_is_pair(args)) {
    return nullptr;
  } else {
    const auto tg = xal_in_tag(al_head(args), env);
    if (al_eq(tg, al_sym("num")) || ((!al_truthy(want_num_only)) && al_eq(tg, al_sym("intx")))) {
      return al_cons(tg, al_head(args));
    } else {
      return xal_in_bad_arg(al_tail(args), env, want_num_only);
    }
  }
}

/// Rejects an operator application whose operand is statically `int` (fx ops) or `num` (all arithmetic).
[[nodiscard]] AlVal xal_in_check_op(auto hd, auto args, auto env, auto where) {
  const auto is_fx = xal_in_fx_op_p(hd);
  const auto is_ar = xal_in_arith_op_p(hd);
  if (!(al_truthy(is_fx) || al_truthy(is_ar))) {
    return al_cons(true, nullptr);
  } else {
    const auto bad = xal_in_bad_arg(args, env, (!al_truthy(is_fx)));
    if (al_is_null(bad)) {
      return al_cons(true, nullptr);
    } else if (al_eq(al_head(bad), al_sym("intx"))) {
      return al_cons(nullptr, al_cat("Type error: fixnum-only operator ", al_str(hd), " applied to the exact integer ", al_format_sexp(al_tail(bad)), " in ", where, ": an int carries no 61-bit fixnum range"));
    } else {
      return al_cons(nullptr, al_cat("Type error: operator ", al_str(hd), " applied to the num value ", al_format_sexp(al_tail(bad)), " in ", where, ": arithmetic over num is unmodelled float arithmetic"));
    }
  }
}

/// Rejects an `int` or `num` value flowing into a position the runtime range-checks as `i64`: narrowing is
/// never free, so it fails closed instead of extracting an unchecked boundary.
[[nodiscard]] AlVal xal_in_check_narrow(auto ty, auto e, auto env, auto where, auto what) {
  const auto tg = xal_in_tag(e, env);
  if (al_is_null(tg) || (!(al_truthy(xal_i64_type_p(ty)) || al_truthy(xal_f64_type_p(ty))))) {
    return al_cons(true, nullptr);
  } else {
    return al_cons(nullptr, al_cat("Type error: ", (al_eq(tg, al_sym("intx")) ? "exact integer " : "num value "), al_format_sexp(e), " flows into the ", xal_unbang_type_str(ty), " ", what, " in ", where, ": narrowing needs a proved 61-bit fixnum range"));
  }
}

/// Checks every argument of a call against the callee's declared parameter types.
[[nodiscard]] AlVal xal_in_check_args(auto args, auto ptypes, auto env, auto where, auto callee) {
  if ((!al_is_pair(args)) || (!al_is_pair(ptypes))) {
    return al_cons(true, nullptr);
  } else {
    return xal_let_ok(
      (r(
        xal_in_check_narrow(
          al_head(ptypes),
          al_head(args),
          env,
          where,
          al_cat("parameter of ", callee)
        )
      ))(),
      xal_in_check_args(al_tail(args), al_tail(ptypes), env, where, callee)
    );
  }
}

/// Checks the element arguments of a packed-vector operation, whose values the runtime range-checks.
[[nodiscard]] AlVal xal_in_check_packed(auto args, auto env, auto where, auto op) {
  if (!al_is_pair(args)) {
    return al_cons(true, nullptr);
  } else {
    const auto tg = xal_in_tag(al_head(args), env);
    if (al_is_null(tg)) {
      return xal_in_check_packed(al_tail(args), env, where, op);
    } else {
      return al_cons(nullptr, al_cat("Type error: ", (al_eq(tg, al_sym("intx")) ? "exact integer " : "num value "), al_format_sexp(al_head(args)), " passed to ", al_str(op), " in ", where, ": a packed vector element needs a proved 61-bit fixnum range"));
    }
  }
}

/// Threads the audit across a list of expressions, stopping at the first rejection.
[[nodiscard]] AlVal xal_in_check_list(auto es, auto env, auto where) {
  if (!al_is_pair(es)) {
    return al_cons(true, nullptr);
  } else {
    return xal_let_ok(
      (r(xal_in_check_expr(al_head(es), env, where)))(),
      xal_in_check_list(al_tail(es), env, where)
    );
  }
}

/// Checks one `let`/`let*` binding list and returns the extended environment.
[[nodiscard]] AlVal xal_in_check_binds(auto binds, auto env, auto cur, auto seq_p, auto where) {
  if (!al_is_pair(binds)) {
    return al_cons(true, cur);
  } else {
    const auto b = al_head(binds);
    if (!(al_is_pair(b) && (xal_proper_list_len(b) == int64_t{2}))) {
      return xal_in_check_binds(al_tail(binds), env, cur, seq_p, where);
    } else {
      const auto ev = al_if(al_truthy(seq_p), [&]() { return cur; }, [&]() { return env; });
      const auto lp = xal_let_lhs_parts(al_head(b));
      return xal_let_ok(
        (r(xal_in_check_expr(al_head(al_tail(b)), ev, where)))(_n(al_if(((!al_is_null(lp)) && al_truthy(al_at_c<1>(lp))), [&]() { return xal_in_check_narrow(al_at_c<2>(lp), al_head(al_tail(b)), ev, where, "binder"); }, [&]() { return al_cons(true, nullptr); }))),
        xal_in_check_binds(
          al_tail(binds),
          env,
          [&]() -> AlVal {
            if (al_is_null(lp)) {
              return cur;
            } else {
              return xal_in_env_put(
                cur,
                al_at_c<0>(lp),
                al_if(al_truthy(al_at_c<1>(lp)), [&]() { return al_at_c<2>(lp); }, [&]() { return xal_in_ty_of(al_head(al_tail(b)), ev); })
              );
            }
          }(),
          seq_p,
          where
        )
      );
    }
  }
}

/// Audits every arm of a `match`/`recv-match` with its pattern binders bound.
[[nodiscard]] AlVal xal_in_check_match(auto cls, auto sty, auto env, auto where) {
  if (!al_is_pair(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xal_proper_list_p(cl)))) {
      return xal_in_check_match(al_tail(cls), sty, env, where);
    } else {
      const auto sr = xal_split_match_clause(cl);
      if (al_is_null(al_at_c<0>(sr))) {
        return xal_in_check_match(al_tail(cls), sty, env, where);
      } else {
        const auto env2 = xal_in_bind_pat(al_at_c<1>(sr), sty, env);
        return xal_let_ok(
          (rg(al_if(al_truthy(al_at_c<2>(sr)), [&]() { return xal_in_check_expr(al_at_c<3>(sr), env2, where); }, [&]() { return al_cons(true, nullptr); })))(rb(xal_in_check_list(al_at_c<4>(sr), env2, where))),
          xal_in_check_match(al_tail(cls), sty, env, where)
        );
      }
    }
  }
}

/// Audits `case` clause bodies only: a clause head holds literal keys, never an applied operator.
[[nodiscard]] AlVal xal_in_check_case(auto cls, auto env, auto where) {
  if (!al_is_pair(cls)) {
    return al_cons(true, nullptr);
  } else {
    const auto cl = al_head(cls);
    if (!(al_is_pair(cl) && al_truthy(xal_proper_list_p(cl)))) {
      return xal_in_check_case(al_tail(cls), env, where);
    } else {
      return xal_let_ok(
        (rb(xal_in_check_list(al_tail(cl), env, where)))(),
        xal_in_check_case(al_tail(cls), env, where)
      );
    }
  }
}

/// Collects the binder names of a parameter list so they shadow any outer binding.
[[nodiscard]] AlVal xal_in_param_syms(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_if(al_is_pair(al_head(ps)), [&]() { return al_head(al_head(ps)); }, [&]() { return al_head(ps); });
    return xal_in_param_syms(
      al_tail(ps),
      al_if((al_is_sym(nm) && (!al_is_null(nm)) && (!(al_eq(nm, true)))), [&]() { return al_cons(nm, acc); }, [&]() { return acc; })
    );
  }
}

/// Recognizes `(fixnump x)` on a tracked variable: the Wave-T11 test whose true branch proves the value
/// is an exact integer inside the 61-bit fixnum range, so an `int` or `num` receiver narrows to `i64` there.
[[nodiscard]] bool xal_in_fixnump_test_p(auto e, auto env) {
  return (al_is_pair(e) &&
    al_truthy(xal_proper_list_p(e)) &&
    (xal_proper_list_len(e) == int64_t{2}) &&
    al_eq(al_head(e), al_sym("fixnump")) &&
    (!(al_has(al_at_c<0>(env), al_sym("fixnump")))) &&
    al_is_sym(al_head(al_tail(e))) &&
    (!al_is_null(al_head(al_tail(e)))) &&
    (!(al_eq(al_head(al_tail(e)), true))));
}

/// Recursively audits one expression for every Wave-T11 fail-closed rule.
[[nodiscard]] AlVal xal_in_check_expr(auto e, auto env, auto where) {
  if (!(al_is_pair(e) && al_truthy(xal_proper_list_p(e)))) {
    return al_cons(true, nullptr);
  } else if (al_is_pair(al_head(e)) && al_eq(al_head(al_head(e)), al_sym("lambda"))) {
    return xal_let_ok(
      (ra(xal_in_check_list(al_tail(e), env, where)))(),
      xal_in_check_list(
        al_tail(al_tail(al_head(e))),
        xal_in_lambda_env(al_head(al_tail(al_head(e))), al_tail(e), env),
        where
      )
    );
  } else {
    const auto hd = al_head(e);
    const auto args = al_tail(e);
    const auto n = xal_proper_list_len(al_tail(e));
    if (al_eq(hd, al_sym("quote")) || al_eq(hd, al_sym("quasiquote"))) {
      return al_cons(true, nullptr);
    } else if ((al_eq(hd, al_sym("let")) || al_eq(hd, al_sym("let*")) || al_eq(hd, al_sym("par-let"))) &&
      (n >= int64_t{1}) &&
      al_truthy(xal_proper_list_p(al_head(args)))) {
      return xal_let_ok(
        (env2(xal_in_check_binds(al_head(args), env, env, (!(al_eq(hd, al_sym("let")))), where)))(),
        xal_in_check_list(al_tail(args), env2, where)
      );
    } else if (al_eq(hd, al_sym("lambda")) &&
      (n >= int64_t{1}) &&
      al_truthy(xal_proper_list_p(al_head(args)))) {
      return xal_in_check_list(
        al_tail(args),
        xal_in_env_params(
          al_head(args),
          xal_in_env_clear(env, xal_in_param_syms(al_head(args), nullptr))
        ),
        where
      );
    } else if (al_eq(hd, al_sym("if")) && (n >= int64_t{2}) && xal_in_fixnump_test_p(al_head(args), env)) {
      return xal_let_ok(
        (rc(xal_in_check_expr(al_head(args), env, where)))(rt(
          xal_in_check_expr(
            al_nth(int64_t{1}, args),
            xal_in_env_put(env, al_head(al_tail(al_head(args))), al_sym("i64")),
            where
          )
        )),
        xal_in_check_list(al_tail(al_tail(args)), env, where)
      );
    } else if ((al_eq(hd, al_sym("match")) || al_eq(hd, al_sym("recv-match"))) && (n >= int64_t{1})) {
      return xal_let_ok(
        (rs(xal_in_check_expr(al_head(args), env, where)))(rn(al_if(al_truthy(xal_in_pats_all_var_p(al_tail(args))), [&]() { return al_cons(true, nullptr); }, [&]() { return xal_in_check_no_num(al_head(args), env, where, "match"); }))),
        xal_in_check_match(al_tail(args), xal_in_ty_of(al_head(args), env), env, where)
      );
    } else if (al_eq(hd, al_sym("case")) && (n >= int64_t{1})) {
      return xal_let_ok(
        (rs(xal_in_check_expr(al_head(args), env, where)))(rn(xal_in_check_no_num(al_head(args), env, where, "case"))),
        xal_in_check_case(al_tail(args), env, where)
      );
    } else if ((al_eq(hd, al_sym("bind")) || al_eq(hd, al_sym("mv-let"))) &&
      (n >= int64_t{2}) &&
      al_truthy(xal_proper_list_p(al_head(args)))) {
      return xal_let_ok(
        (rp(xal_in_check_expr(al_nth(int64_t{1}, args), env, where)))(),
        xal_in_check_list(
          al_tail(al_tail(args)),
          xal_in_bind_mv(al_head(args), al_nth(int64_t{1}, args), env),
          where
        )
      );
    } else if (!(al_is_sym(hd) && (!al_is_null(hd)) && (!(al_eq(hd, true))))) {
      return xal_in_check_list(e, env, where);
    } else if (al_has(al_at_c<0>(env), hd)) {
      return xal_in_check_list(args, env, where);
    } else {
      return xal_let_ok(
        (ro(xal_in_check_op(hd, args, env, where)))(rp(al_if(al_truthy(xal_in_packed_op_p(hd)), [&]() { return xal_in_check_packed(al_tail(args), env, where, hd); }, [&]() { return al_cons(true, nullptr); })), rc(al_if(al_has(al_at_c<4>(env), hd), [&]() { return xal_in_check_args(args, al_get(al_at_c<4>(env), hd), env, where, al_str(hd)); }, [&]() { return al_cons(true, nullptr); })), rs(al_if(al_has(al_at_c<3>(env), hd), [&]() { return xal_in_check_sop(al_get(al_at_c<3>(env), hd), args, env, where, hd); }, [&]() { return al_cons(true, nullptr); })), rv(al_if(al_has(al_at_c<2>(env), hd), [&]() { return xal_in_check_args(args, al_at_c<3>(al_get(al_at_c<2>(env), hd)), env, where, al_str(hd)); }, [&]() { return al_cons(true, nullptr); }))),
        xal_in_check_list(args, env, where)
      );
    }
  }
}

/// Rejects dispatching on a `num` scrutinee: a literal key is compared with the runtime's `equal`, which
/// parts company with the model on a float value.
[[nodiscard]] AlVal xal_in_check_no_num(auto e, auto env, auto where, auto what) {
  if (!(al_eq(xal_in_tag(e, env), al_sym("num")))) {
    return al_cons(true, nullptr);
  } else {
    return al_cons(nullptr, al_cat("Type error: ", what, " dispatches on the num value ", al_format_sexp(e), " in ", where, ": a num key comparison is unmodelled float equality"));
  }
}

/// True when every pattern of a `match` is a plain binder, which never compares the scrutinee.
[[nodiscard]] AlVal xal_in_pats_all_var_p(auto cls) {
  if (!al_is_pair(cls)) {
    return true;
  } else if (!(al_is_pair(al_head(cls)) && al_truthy(xal_proper_list_p(al_head(cls))))) {
    return true;
  } else {
    const auto sr = xal_split_match_clause(al_head(cls));
    return al_and(
      al_or(
        al_is_null(al_at_c<0>(sr)),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            const auto pat = al_at_c<1>(sr);
            return (al_is_sym(pat) && (!al_is_null(pat)));
          }();
        }
      ),
      [&]() -> AlVal {
        return xal_in_pats_all_var_p(al_tail(cls));
      }
    );
  }
}

/// Checks a struct constructor or `-with-` updater argument against the declared field type.
[[nodiscard]] AlVal xal_in_check_sop(auto rec, auto args, auto env, auto where, auto op) {
  if (al_eq(al_at_c<0>(rec), al_sym("make"))) {
    return xal_in_check_args(args, al_at_c<3>(rec), env, where, al_str(op));
  } else if (al_eq(al_at_c<0>(rec), al_sym("set"))) {
    if (al_is_pair(args) && al_is_pair(al_tail(args))) {
      return xal_in_check_narrow(
        al_at_c<3>(rec),
        al_nth(int64_t{1}, args),
        env,
        where,
        al_cat("field of ", al_str(op))
      );
    } else {
      return al_cons(true, nullptr);
    }
  } else {
    return al_cons(true, nullptr);
  }
}

/// Indexes every pure function's declared return type and parameter types, so a callee result keeps its tag
/// and an argument is checked against the parameter the runtime range-checks.
[[nodiscard]] AlVal xal_in_collect_sigs(auto defuns, auto rets, auto ptys) {
  if (al_is_null(defuns)) {
    return al_cons(rets, ptys);
  } else {
    return xal_in_collect_sigs(
      al_tail(defuns),
      [&]() -> AlVal {
        const auto rt = al_at_c<4>(al_head(defuns));
        if (al_is_null(rt)) {
          return rets;
        } else {
          return al_put(rets, al_at_c<0>(al_head(defuns)), rt);
        }
      }(),
      al_put(ptys, al_at_c<0>(al_head(defuns)), al_at_c<3>(al_head(defuns)))
    );
  }
}

/// Rebuilds `(name type)` pairs from a parsed defun's parallel parameter and parameter-type lists.
[[nodiscard]] AlVal xal_in_zip_params(auto names, auto types, auto acc) {
  if (!al_is_pair(names)) {
    return al_reverse(acc);
  } else {
    return xal_in_zip_params(
      al_tail(names),
      al_if(al_is_pair(types), [&]() { return al_tail(types); }, [&]() { return nullptr; }),
      al_cons(al_list(al_head(names), al_list_head_or(types, nullptr)), acc)
    );
  }
}

/// Audits one function: its body, its contracts (where `result` carries the declared return type), its
/// termination measures, and the narrowing its own return position performs.
[[nodiscard]] AlVal xal_in_check_defuns(auto defuns, auto env) {
  if (al_is_null(defuns)) {
    return al_cons(true, nullptr);
  } else {
    const auto d = al_head(defuns);
    const auto nm = al_cat("function ", al_str(al_at_c<0>(d)));
    const auto ret = al_at_c<4>(d);
    const auto env1 = xal_in_env_params(xal_in_zip_params(al_at_c<1>(d), al_at_c<3>(d), nullptr), env);
    const auto env2 = xal_in_env_put(env1, al_sym("result"), ret);
    return xal_let_ok(
      (rb(xal_in_check_list(al_at_c<2>(d), env1, nm)))(rr(al_if(al_is_null(ret), [&]() { return al_cons(true, nullptr); }, [&]() { return xal_in_check_narrow(ret, xal_in_body_expr(al_at_c<2>(d)), env1, nm, "return"); })), rq(xal_in_check_list(al_at_c<6>(d), env2, nm)), re(xal_in_check_list(al_at_c<7>(d), env2, nm)), rd(xal_in_check_list(al_at_c<8>(d), env2, nm))),
      xal_in_check_defuns(al_tail(defuns), env)
    );
  }
}

/// The expression a function's body returns, the one its declared return type range-checks.
[[nodiscard]] AlVal xal_in_body_expr(auto body) {
  if (!al_is_pair(body)) {
    return nullptr;
  } else if (!al_is_pair(al_tail(body))) {
    return al_head(body);
  } else {
    return xal_in_body_expr(al_tail(body));
  }
}

/// Audits both sides of every law under its quantified binders.
[[nodiscard]] AlVal xal_in_check_laws(auto laws, auto env) {
  if (al_is_null(laws)) {
    return al_cons(true, nullptr);
  } else {
    const auto f = al_head(laws);
    const auto env2 = xal_in_env_params(
      al_nth(int64_t{2}, f),
      xal_in_env_clear(env, xal_in_param_syms(al_nth(int64_t{2}, f), nullptr))
    );
    return xal_let_ok(
      (r(
        xal_in_check_list(
          al_list(al_nth(int64_t{3}, f), al_nth(int64_t{4}, f)),
          env2,
          al_cat("law ", al_str(al_head(al_tail(f))))
        )
      ))(),
      xal_in_check_laws(al_tail(laws), env)
    );
  }
}

/// Entry point of the Wave-T11 exact-int / num audit over all parsed defuns, laws and top-level forms.
[[nodiscard]] AlVal xal_check_intnum_parsed(auto defuns, auto laws, auto top_other, auto tenv) {
  const auto sigs = xal_in_collect_sigs(defuns, AlMap{}, AlMap{});
  const auto env = std::vector<AlVal>{
    AlMap{},
    al_head(sigs),
    xal_tenv_vmap(tenv),
    xal_tenv_sop(tenv),
    al_tail(sigs),
  };
  return xal_let_ok(
    (rd(xal_in_check_defuns(defuns, env)))(rl(xal_in_check_laws(laws, env))),
    xal_in_check_list(top_other, env, "top-level")
  );
}

/// Checks whether a byte is an ASCII letter or underscore allowed to start a module path segment.
[[nodiscard]] AlVal xal_mod_seg_start_p(auto c) {
  return (((c >= int64_t{65}) && (c <= int64_t{90})) ||
    ((c >= int64_t{97}) && (c <= int64_t{122})) ||
    (c == int64_t{95}));
}

/// Checks whether a byte is allowed inside a module path segment (alphanumeric, `_`, or `-`).
[[nodiscard]] AlVal xal_mod_seg_char_p(auto c) {
  return al_or(
    xal_mod_seg_start_p(c),
    [&]() -> AlVal {
      return (((c >= int64_t{48}) && (c <= int64_t{57})) || (c == int64_t{45}));
    }
  );
}

/// Verifies that every trailing character of a module segment satisfies `xal-mod-seg-char-p`.
[[nodiscard]] AlVal xal_mod_valid_seg_loop(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_truthy(xal_mod_seg_char_p(al_at(s, i)))) {
    return xal_mod_valid_seg_loop(s, al_fx_add(i, int64_t{1}), n);
  } else {
    return nullptr;
  }
}

/// Validates a single module alias or segment name (1–64 chars, valid start and body characters).
[[nodiscard]] AlVal xal_mod_valid_seg_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) >= int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (al_len(s) <= int64_t{64}),
            [&]() -> AlVal {
              return al_and(
                xal_mod_seg_start_p(al_at_c<0>(s)),
                [&]() -> AlVal {
                  return xal_mod_valid_seg_loop(s, int64_t{1}, al_len(s));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Validates a dot-separated module path, enforcing non-empty segments and at most 8 segments.
[[nodiscard]] AlVal xal_mod_valid_name_loop(auto s, auto i, auto n, auto seg_len, auto seg_cnt) {
  if (i >= n) {
    return ((seg_len > int64_t{0}) && (seg_cnt <= int64_t{8}));
  } else {
    const auto c = al_at(s, i);
    if (c == int64_t{46}) {
      if ((seg_len == int64_t{0}) || (seg_cnt >= int64_t{8})) {
        return nullptr;
      } else {
        return xal_mod_valid_name_loop(
          s,
          al_fx_add(i, int64_t{1}),
          n,
          int64_t{0},
          al_fx_add(seg_cnt, int64_t{1})
        );
      }
    } else if (seg_len == int64_t{0}) {
      if (al_truthy(xal_mod_seg_start_p(c))) {
        return xal_mod_valid_name_loop(s, al_fx_add(i, int64_t{1}), n, int64_t{1}, seg_cnt);
      } else {
        return nullptr;
      }
    } else if (al_truthy(xal_mod_seg_char_p(c))) {
      return xal_mod_valid_name_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(seg_len, int64_t{1}),
        seg_cnt
      );
    } else {
      return nullptr;
    }
  }
}

/// Validates a full dotted module name (1–64 chars, <= 8 segments) matching the compiler's module grammar.
[[nodiscard]] AlVal xal_mod_valid_name_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) >= int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            (al_len(s) <= int64_t{64}),
            [&]() -> AlVal {
              return xal_mod_valid_name_loop(s, int64_t{0}, al_len(s), int64_t{0}, int64_t{1});
            }
          );
        }
      );
    }
  );
}

/// Fast pre-check detecting whether a file contains any top-level `(module ...)` or `(import ...)` forms.
[[nodiscard]] AlVal xal_mod_has_forms_p(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (!al_is_null(al_head(f))) &&
      (!(al_truthy(xaln_tag_p(f, true))))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module") || al_equal(hn, "import")) {
        return true;
      } else {
        return xal_mod_has_forms_p(al_tail(forms));
      }
    } else {
      return xal_mod_has_forms_p(al_tail(forms));
    }
  }
}

/// Ensures a module-local declaration/export symbol contains no `/` and returns its lowercased name.
[[nodiscard]] AlVal xal_mod_check_no_slash_sym(auto sym, auto what) {
  if ((!al_is_sym(sym)) || al_is_null(sym) || al_eq(sym, true)) {
    return al_cons(nullptr, al_cat("Module error: expected identifier for ", what));
  } else {
    const auto s = al_str(sym);
    if (xal_last_slash_loop(s, int64_t{0}, int64_t{-1}) >= int64_t{0}) {
      return al_cons(nullptr, al_cat("Module error: identifier cannot contain '/': ", s));
    } else {
      return al_cons(true, al_string_downcase(s));
    }
  }
}

/// Converts a list of symbols/strings into a lowercased membership map (e.g. generic type params).
[[nodiscard]] AlVal xal_mod_str_list_to_map(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xal_mod_str_list_to_map(
      al_tail(xs),
      al_put(m, al_string_downcase(al_str(al_head(xs))), true)
    );
  }
}

/// Adds bare or `(name type)` parameter symbols (ignoring `&rest`) into a lowercased lexical-scope map.
[[nodiscard]] AlVal xal_mod_sym_list_to_str_map(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else {
    const auto nm = al_if(al_is_pair(al_head(xs)), [&]() { return al_head(al_head(xs)); }, [&]() { return al_head(xs); });
    return xal_mod_sym_list_to_str_map(
      al_tail(xs),
      al_if((al_is_sym(nm) && (!al_truthy(xal_rest_sym_p(nm)))), [&]() { return al_put(m, al_string_downcase(al_str(nm)), true); }, [&]() { return m; })
    );
  }
}

/// Copies key-value entries from a source map into a destination map.
[[nodiscard]] AlVal xal_mod_merge_maps(auto dst, auto src_keys, auto src) {
  if (al_is_null(src_keys)) {
    return dst;
  } else {
    return xal_mod_merge_maps(
      al_put(dst, al_head(src_keys), al_get(src, al_head(src_keys))),
      al_tail(src_keys),
      src
    );
  }
}

/// Pre-scans a module body for `struct`/`defstruct`/`data`/`type` declarations to map local type names to generic arity.
[[nodiscard]] AlVal xal_mod_collect_body_tnames(auto body, auto tmap) {
  if (al_is_null(body)) {
    return tmap;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (!al_is_null(al_head(f))) &&
      (xal_proper_list_len(f) >= int64_t{2})) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "struct") ||
        al_equal(hn, "defstruct") ||
        al_equal(hn, "data") ||
        al_equal(hn, "type")) {
        const auto hdr = xal_parse_type_header(al_head(al_tail(f)));
        if (!al_is_null(hdr)) {
          return xal_mod_collect_body_tnames(
            al_tail(body),
            al_put(tmap, al_at_c<0>(hdr), xal_tmap_entry_from_params(al_at_c<1>(hdr)))
          );
        } else {
          return xal_mod_collect_body_tnames(al_tail(body), tmap);
        }
      } else {
        return xal_mod_collect_body_tnames(al_tail(body), tmap);
      }
    } else {
      return xal_mod_collect_body_tnames(al_tail(body), tmap);
    }
  }
}

/// Extracts the field name symbol from either a bare field or typed `(field type)` specifier.
[[nodiscard]] AlVal xal_mod_field_name_sym(auto spec) {
  if (al_is_pair(spec)) {
    return al_head(spec);
  } else {
    return spec;
  }
}

/// Registers a module struct's generated getter (`S-f`) and updater (`S-with-f`) names in the module defmap.
[[nodiscard]] AlVal xal_mod_add_struct_defs(auto nstr, auto fields, auto defmap) {
  if (al_is_null(fields)) {
    return al_cons(true, defmap);
  } else {
    return xal_let_ok(
      (fnm(
        xal_mod_check_no_slash_sym(
          xal_mod_field_name_sym(al_head(fields)),
          al_cat("field of struct ", nstr)
        )
      ))(),
      [&]() -> AlVal {
        const auto d1 = al_put(defmap, al_cat(nstr, "-", fnm), true);
        const auto d2 = al_put(d1, al_cat(nstr, "-with-", fnm), true);
        return xal_mod_add_struct_defs(nstr, al_tail(fields), d2);
      }()
    );
  }
}

/// Registers a module ADT variant's generated field accessor names (`V-f`) in the module defmap.
[[nodiscard]] AlVal xal_mod_add_data_var_defs(auto vn, auto fspecs, auto defmap) {
  if (al_is_null(fspecs)) {
    return al_cons(true, defmap);
  } else {
    return xal_let_ok(
      (fr(
        xal_mod_check_no_slash_sym(
          xal_mod_field_name_sym(al_head(fspecs)),
          al_cat("field of variant ", vn)
        )
      ))(),
      xal_mod_add_data_var_defs(
        vn,
        al_tail(fspecs),
        al_put(defmap, al_cat(vn, "-", fr), true)
      )
    );
  }
}

/// Registers all variant constructors, predicates, field getters, and nullary/ctor tags for a module `data` form.
[[nodiscard]] AlVal xal_mod_add_data_vars(auto tname, auto vars, auto defmap, auto adtset, auto mname) {
  if (al_is_null(vars)) {
    return al_cons(true, al_cons(defmap, adtset));
  } else {
    const auto v = al_head(vars);
    const auto vsym = [&]() -> AlVal {
      if (al_is_sym(v)) {
        return v;
      } else if (al_is_pair(v)) {
        return al_head(v);
      } else {
        return nullptr;
      }
    }();
    return xal_let_ok(
      (vn(xal_mod_check_no_slash_sym(vsym, al_cat("variant of ", tname))))(),
      [&]() -> AlVal {
        const auto fspecs = [&]() -> AlVal {
          if (al_is_sym(v)) {
            return nullptr;
          } else if (al_truthy(xal_proper_list_p(al_tail(v)))) {
            return al_tail(v);
          } else {
            return nullptr;
          }
        }();
        const auto d1 = al_put(al_put(defmap, al_cat(vn, "-p"), true), vn, true);
        return xal_let_ok(
          (dr(xal_mod_add_data_var_defs(vn, fspecs, d1)))(),
          [&]() -> AlVal {
            const auto a1 = al_put(adtset, vn, (al_is_null(fspecs) ? al_sym("nullary") : al_sym("ctor")));
            return xal_mod_add_data_vars(tname, al_tail(vars), dr, a1, mname);
          }()
        );
      }()
    );
  }
}

/// Validates and collects exported symbol names from an `(export ...)` form inside a module.
[[nodiscard]] AlVal xal_mod_add_exports_loop(auto syms, auto mname, auto exps) {
  if (al_is_null(syms)) {
    return al_cons(true, exps);
  } else {
    return xal_let_ok(
      (sr(xal_mod_check_no_slash_sym(al_head(syms), al_cat("export in module ", mname))))(),
      xal_mod_add_exports_loop(al_tail(syms), mname, al_cons(sr, exps))
    );
  }
}

/// Registers every member name of a module-scoped trait (bodyless specs, default `def` methods and Wave-T15
/// `(:type Elem)` associated types) in the module defmap, so they qualify to `m/cmp` / `m/elem` and can be exported.
[[nodiscard]] AlVal xal_mod_scan_trait_methods(auto xs, auto mname, auto defmap) {
  if (al_is_null(xs)) {
    return al_cons(true, defmap);
  } else if (!al_is_pair(xs)) {
    return al_cons(nullptr, al_cat("Trait error: malformed trait body in module ", mname));
  } else if (al_truthy(xal_mod_super_kw_p(al_head(xs)))) {
    if (!al_is_pair(al_tail(xs))) {
      return al_cons(nullptr, al_cat("Trait error: :super needs a supertrait list in module ", mname));
    } else {
      return xal_mod_scan_trait_methods(al_tail(al_tail(xs)), mname, defmap);
    }
  } else if (!(al_is_pair(al_head(xs)) &&
    al_truthy(xal_proper_list_p(al_head(xs))) &&
    al_is_pair(al_tail(al_head(xs))))) {
    return al_cons(nullptr, al_cat("Trait error: malformed method spec in module ", mname));
  } else {
    const auto m = al_head(xs);
    const auto h = al_if(al_is_sym(al_head(m)), [&]() { return al_string_downcase(al_str(al_head(m))); }, [&]() { return ""; });
    const auto is_def = (al_equal(h, "def") || al_equal(h, "defun"));
    const auto nm = al_if((al_truthy(is_def) || al_equal(h, ":type")), [&]() { return al_head(al_tail(m)); }, [&]() { return al_head(m); });
    return xal_let_ok(
      (hr(al_if(al_truthy(is_def), [&]() { return xal_parse_defun_header_checked(nm); }, [&]() { return al_cons(true, std::vector<AlVal>{nm, nullptr}); })))(nr(
        xal_mod_check_no_slash_sym(
          al_if(al_truthy(is_def), [&]() { return al_at_c<0>(hr); }, [&]() { return nm; }),
          al_cat("trait method in module ", mname)
        )
      )),
      xal_mod_scan_trait_methods(al_tail(xs), mname, al_put(defmap, nr, true))
    );
  }
}

/// Returns (cons t (vec (reverse exps) defmap typmap adtset (reverse imps))) or (cons nil err)
[[nodiscard]] AlVal xal_mod_scan_body(auto body, auto mname, auto body_tmap, auto exps, auto defmap, auto typmap, auto adtset, auto imps) {
  if (al_is_null(body)) {
    return al_cons(true, std::vector<AlVal>{al_reverse(exps), defmap, typmap, adtset, al_reverse(imps)});
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module")) {
        return al_cons(nullptr, "Module error: nested modules are not allowed");
      } else if (al_equal(hn, "import")) {
        const auto imps1 = [&]() -> AlVal {
          if (al_truthy(xal_proper_list_p(f)) &&
            al_is_pair(al_tail(f)) &&
            al_is_sym(al_head(al_tail(f))) &&
            (!al_is_null(al_head(al_tail(f)))) &&
            (!(al_eq(al_head(al_tail(f)), true)))) {
            return al_cons(al_string_downcase(al_str(al_head(al_tail(f)))), imps);
          } else {
            return imps;
          }
        }();
        return xal_mod_scan_body(al_tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps1);
      } else if (al_equal(hn, "export")) {
        if (!al_truthy(xal_proper_list_p(f))) {
          return al_cons(nullptr, al_cat("Module error: invalid export form in module ", mname));
        } else {
          return xal_let_ok(
            (er(xal_mod_add_exports_loop(al_tail(f), mname, exps)))(),
            xal_mod_scan_body(al_tail(body), mname, body_tmap, er, defmap, typmap, adtset, imps)
          );
        }
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) >= int64_t{2}))) {
          return al_cons(nullptr, al_cat("Module error: malformed ", hn, " in module ", mname));
        } else if (al_truthy(xal_mod_where_def_p(f)) || al_truthy(xal_mod_constrained_def_p(f))) {
          return xal_let_ok(
            (nr(
              xal_mod_check_no_slash_sym(
                al_head(al_head(al_tail(f))),
                al_cat(hn, " in module ", mname)
              )
            ))(),
            xal_mod_scan_body(
              al_tail(body),
              mname,
              body_tmap,
              exps,
              al_put(defmap, nr, true),
              typmap,
              adtset,
              imps
            )
          );
        } else {
          return xal_let_ok(
            hr(xal_parse_defun_header_checked(al_head(al_tail(f))))(nr(xal_mod_check_no_slash_sym(al_at_c<0>(hr), al_cat(hn, " in module ", mname)))),
            xal_mod_scan_body(
              al_tail(body),
              mname,
              body_tmap,
              exps,
              al_put(defmap, nr, true),
              typmap,
              adtset,
              imps
            )
          );
        }
      } else if (al_equal(hn, "defvar")) {
        if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) >= int64_t{2}))) {
          return al_cons(nullptr, al_cat("Module error: malformed ", hn, " in module ", mname));
        } else {
          return xal_let_ok(
            (nr(xal_mod_check_no_slash_sym(al_head(al_tail(f)), al_cat(hn, " in module ", mname))))(),
            xal_mod_scan_body(
              al_tail(body),
              mname,
              body_tmap,
              exps,
              al_put(defmap, nr, true),
              typmap,
              adtset,
              imps
            )
          );
        }
      } else if (al_equal(hn, "type")) {
        if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) == int64_t{3}))) {
          return al_cons(nullptr, al_cat("Type error: malformed type alias in module ", mname));
        } else {
          return xal_let_ok(
            hr(xal_parse_type_alias_header_checked(al_head(al_tail(f))))(aname(xal_mod_check_no_slash_sym(al_at_c<0>(hr), al_cat("type alias in module ", mname)))),
            xal_mod_scan_body(
              al_tail(body),
              mname,
              body_tmap,
              exps,
              al_put(defmap, aname, true),
              al_put(typmap, aname, xal_tmap_entry_from_params(al_at_c<1>(hr))),
              adtset,
              imps
            )
          );
        }
      } else if (al_equal(hn, "law") || al_equal(hn, "bidi-law") || al_equal(hn, "verify-theorem")) {
        if (al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) >= int64_t{5})) {
          return xal_let_ok(
            (nr(xal_mod_check_no_slash_sym(al_head(al_tail(f)), al_cat(hn, " in module ", mname))))(),
            xal_mod_scan_body(al_tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps)
          );
        } else {
          return xal_mod_scan_body(al_tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps);
        }
      } else if (al_equal(hn, "trait")) {
        if (!(al_truthy(xal_proper_list_p(f)) &&
          (xal_proper_list_len(f) >= int64_t{3}) &&
          al_is_pair(al_head(al_tail(f))) &&
          al_truthy(xal_proper_list_p(al_head(al_tail(f)))))) {
          return al_cons(nullptr, al_cat("Trait error: malformed trait in module ", mname));
        } else {
          return xal_let_ok(
            (tn(
              xal_mod_check_no_slash_sym(
                al_head(al_head(al_tail(f))),
                al_cat("trait in module ", mname)
              )
            ))(dr(xal_mod_scan_trait_methods(al_tail(al_tail(f)), mname, al_put(defmap, tn, true)))),
            xal_mod_scan_body(
              al_tail(body),
              mname,
              body_tmap,
              exps,
              dr,
              xal_mod_assoc_typmap(
                al_tail(al_tail(f)),
                xal_proper_list_len(al_tail(al_head(al_tail(f)))),
                typmap
              ),
              adtset,
              imps
            )
          );
        }
      } else if (al_equal(hn, "impl")) {
        return xal_mod_scan_body(al_tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps);
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        if (!(al_truthy(xal_proper_list_p(f)) && al_is_pair(al_tail(f)))) {
          return al_cons(nullptr, al_cat("Module error: invalid struct in module ", mname));
        } else {
          const auto hdr = xal_parse_type_header(al_head(al_tail(f)));
          if (al_is_null(hdr)) {
            return al_cons(nullptr, al_cat("Module error: invalid struct header in module ", mname));
          } else {
            return xal_let_ok(
              (sname(xal_mod_check_no_slash_sym(al_at_c<0>(hdr), al_cat("struct in module ", mname))))(),
              [&]() -> AlVal {
                const auto tparams = al_at_c<2>(hdr);
                const auto fields = xal_defstruct_raw_fields_with(al_tail(al_tail(f)), body_tmap, tparams);
                const auto pres = xal_parse_param_list(fields);
                if (al_is_null(al_head(pres)) || (!al_is_null(al_at_c<3>(al_tail(pres))))) {
                  return al_cons(nullptr, al_cat("Module error: invalid struct fields in ", sname));
                } else {
                  const auto d0 = al_put(al_put(al_put(defmap, al_cat(sname, "-p"), true), al_cat("make-", sname), true), sname, true);
                  return xal_let_ok(
                    (dr(xal_mod_add_struct_defs(sname, fields, d0)))(),
                    xal_mod_scan_body(
                      al_tail(body),
                      mname,
                      body_tmap,
                      exps,
                      dr,
                      al_put(typmap, sname, xal_tmap_entry_from_params(al_at_c<1>(hdr))),
                      adtset,
                      imps
                    )
                  );
                }
              }()
            );
          }
        }
      } else if (al_equal(hn, "data")) {
        if (!(al_truthy(xal_proper_list_p(f)) && al_is_pair(al_tail(f)))) {
          return al_cons(nullptr, al_cat("Module error: invalid data type in module ", mname));
        } else {
          const auto hdr = xal_parse_type_header(al_head(al_tail(f)));
          if (al_is_null(hdr)) {
            return al_cons(nullptr, al_cat("Module error: invalid data header in module ", mname));
          } else {
            return xal_let_ok(
              (tname(xal_mod_check_no_slash_sym(al_at_c<0>(hdr), al_cat("data type in module ", mname))))(),
              [&]() -> AlVal {
                const auto d0 = al_put(al_put(defmap, al_cat(tname, "-p"), true), tname, true);
                return xal_let_ok(
                  (vr(xal_mod_add_data_vars(tname, al_tail(al_tail(f)), d0, adtset, mname)))(),
                  xal_mod_scan_body(
                    al_tail(body),
                    mname,
                    body_tmap,
                    exps,
                    al_head(vr),
                    al_put(typmap, tname, xal_tmap_entry_from_params(al_at_c<1>(hdr))),
                    al_tail(vr),
                    imps
                  )
                );
              }()
            );
          }
        }
      } else {
        return xal_mod_scan_body(al_tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps);
      }
    } else {
      return xal_mod_scan_body(al_tail(body), mname, body_tmap, exps, defmap, typmap, adtset, imps);
    }
  }
}

/// Collects each module-scoped trait's method names, so exporting the trait exports its methods too (a trait
/// is useless to an importer without them, and the compiler exports them with it).
[[nodiscard]] AlVal xal_mod_trait_methods_map(auto body, auto acc) {
  if (!al_is_pair(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    if (al_is_pair(f) &&
      al_truthy(xal_proper_list_p(f)) &&
      al_is_sym(al_head(f)) &&
      (!al_is_null(al_head(f))) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "trait") &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_head(al_tail(f))) &&
      al_is_sym(al_head(al_head(al_tail(f))))) {
      return xal_mod_trait_methods_map(
        al_tail(body),
        al_put(acc, al_string_downcase(al_str(al_head(al_head(al_tail(f))))), xal_mod_trait_method_names(al_tail(al_tail(f)), nullptr))
      );
    } else {
      return xal_mod_trait_methods_map(al_tail(body), acc);
    }
  }
}

/// Member names declared by one trait body: bodyless specs, default `def` methods and, as in the compiler's
/// module pass, associated types, so exporting a trait exports its `m/Elem` with it.
[[nodiscard]] AlVal xal_mod_trait_method_names(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return al_reverse(acc);
  } else if (al_truthy(xal_mod_super_kw_p(al_head(xs)))) {
    if (al_is_pair(al_tail(xs))) {
      return xal_mod_trait_method_names(al_tail(al_tail(xs)), acc);
    } else {
      return al_reverse(acc);
    }
  } else if (al_is_pair(al_head(xs)) &&
    al_truthy(xal_proper_list_p(al_head(xs))) &&
    al_is_pair(al_tail(al_head(xs))) &&
    al_is_sym(al_head(al_head(xs))) &&
    (!al_is_null(al_head(al_head(xs))))) {
    const auto m = al_head(xs);
    const auto h = al_string_downcase(al_str(al_head(m)));
    const auto nm = [&]() -> AlVal {
      if (al_equal(h, "def") || al_equal(h, "defun")) {
        if (al_is_pair(al_head(al_tail(m)))) {
          return al_head(al_head(al_tail(m)));
        } else {
          return al_head(al_tail(m));
        }
      } else if (al_equal(h, ":type")) {
        return al_head(al_tail(m));
      } else {
        return al_head(m);
      }
    }();
    return xal_mod_trait_method_names(
      al_tail(xs),
      al_if((al_is_sym(nm) && (!al_is_null(nm))), [&]() { return al_cons(al_string_downcase(al_str(nm)), acc); }, [&]() { return acc; })
    );
  } else {
    return xal_mod_trait_method_names(al_tail(xs), acc);
  }
}

/// Adds the method names of every exported trait to a module's export map.
[[nodiscard]] AlVal xal_mod_add_trait_exports(auto keys, auto tmeths, auto exps) {
  if (al_is_null(keys)) {
    return exps;
  } else {
    return xal_mod_add_trait_exports(
      al_tail(keys),
      tmeths,
      al_if(al_has(tmeths, al_head(keys)), [&]() { return xal_mod_str_list_to_map(al_get(tmeths, al_head(keys)), exps); }, [&]() { return exps; })
    );
  }
}

/// Verifies that every symbol listed in a module's `(export ...)` clauses is actually defined in that module.
[[nodiscard]] AlVal xal_mod_verify_exports(auto exps, auto defmap, auto mname, auto acc) {
  if (al_is_null(exps)) {
    return al_cons(true, acc);
  } else {
    const auto e = al_head(exps);
    if (!(al_has(defmap, e))) {
      return al_cons(nullptr, al_cat("Module error: exported symbol ", e, " is not defined in module ", mname));
    } else {
      return xal_mod_verify_exports(al_tail(exps), defmap, mname, al_put(acc, e, true));
    }
  }
}

/// Module record in modmap: (vec expmap defmap typmap adtset imps)
[[nodiscard]] AlVal xal_mod_collect_loop(auto forms, auto top_sym_tmap, auto modmap, auto mod_order, auto topdefs, auto toptypes, auto topadt) {
  if (al_is_null(forms)) {
    return al_cons(true, std::vector<AlVal>{modmap, al_reverse(mod_order), topdefs, toptypes, topadt});
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module")) {
        if ((!al_truthy(xal_proper_list_p(f))) ||
          (!al_is_pair(al_tail(f))) ||
          (!al_is_sym(al_head(al_tail(f)))) ||
          al_is_null(al_head(al_tail(f))) ||
          al_eq(al_head(al_tail(f)), true)) {
          return al_cons(nullptr, "Module error: expected (module name ...)");
        } else {
          const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
          if (!al_truthy(xal_mod_valid_name_p(mname))) {
            return al_cons(nullptr, al_cat("Module error: invalid module name ", al_str(al_head(al_tail(f)))));
          } else if (al_has(modmap, mname)) {
            return al_cons(nullptr, al_cat("Module error: duplicate module ", mname));
          } else {
            const auto body = al_tail(al_tail(f));
            const auto body_tmap = xal_mod_collect_body_tnames(body, top_sym_tmap);
            return xal_let_ok(
              (sc(xal_mod_scan_body(body, mname, body_tmap, nullptr, AlMap{}, AlMap{}, AlMap{}, nullptr)))(),
              [&]() -> AlVal {
                const auto exps = al_at_c<0>(sc);
                const auto defmap = al_at_c<1>(sc);
                const auto typmap = al_at_c<2>(sc);
                const auto adtset = al_at_c<3>(sc);
                const auto imps = al_at_c<4>(sc);
                return xal_let_ok(
                  (vr0(xal_mod_verify_exports(exps, defmap, mname, AlMap{})))(),
                  [&]() -> AlVal {
                    const auto tmeths = xal_mod_trait_methods_map(body, AlMap{});
                    const auto vr = xal_mod_add_trait_exports(al_map_keys(vr0), tmeths, vr0);
                    const auto mrec = std::vector<AlVal>{vr, defmap, typmap, adtset, imps};
                    return xal_mod_collect_loop(
                      al_tail(forms),
                      top_sym_tmap,
                      al_put(modmap, mname, mrec),
                      al_cons(mname, mod_order),
                      topdefs,
                      toptypes,
                      topadt
                    );
                  }()
                );
              }()
            );
          }
        }
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) >= int64_t{2}))) {
          return xal_mod_collect_loop(
            al_tail(forms),
            top_sym_tmap,
            modmap,
            mod_order,
            topdefs,
            toptypes,
            topadt
          );
        } else if (al_truthy(xal_mod_where_def_p(f)) || al_truthy(xal_mod_constrained_def_p(f))) {
          return xal_let_ok(
            (nr(xal_mod_check_no_slash_sym(al_head(al_head(al_tail(f))), hn)))(),
            xal_mod_collect_loop(
              al_tail(forms),
              top_sym_tmap,
              modmap,
              mod_order,
              al_put(topdefs, nr, true),
              toptypes,
              topadt
            )
          );
        } else {
          return xal_let_ok(
            hr(xal_parse_defun_header_checked(al_head(al_tail(f))))(nr(xal_mod_check_no_slash_sym(al_at_c<0>(hr), hn))),
            xal_mod_collect_loop(
              al_tail(forms),
              top_sym_tmap,
              modmap,
              mod_order,
              al_put(topdefs, nr, true),
              toptypes,
              topadt
            )
          );
        }
      } else if (al_equal(hn, "defvar")) {
        if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) >= int64_t{2}))) {
          return xal_mod_collect_loop(
            al_tail(forms),
            top_sym_tmap,
            modmap,
            mod_order,
            topdefs,
            toptypes,
            topadt
          );
        } else {
          return xal_let_ok(
            (nr(xal_mod_check_no_slash_sym(al_head(al_tail(f)), hn)))(),
            xal_mod_collect_loop(
              al_tail(forms),
              top_sym_tmap,
              modmap,
              mod_order,
              al_put(topdefs, nr, true),
              toptypes,
              topadt
            )
          );
        }
      } else if (al_equal(hn, "type")) {
        if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) == int64_t{3}))) {
          return al_cons(nullptr, "Type error: malformed type alias");
        } else {
          return xal_let_ok(
            hr(xal_parse_type_alias_header_checked(al_head(al_tail(f))))(aname(xal_mod_check_no_slash_sym(al_at_c<0>(hr), "type alias"))),
            xal_mod_collect_loop(
              al_tail(forms),
              top_sym_tmap,
              modmap,
              mod_order,
              topdefs,
              al_put(toptypes, aname, xal_tmap_entry_from_params(al_at_c<1>(hr))),
              topadt
            )
          );
        }
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        if (!(al_truthy(xal_proper_list_p(f)) && al_is_pair(al_tail(f)))) {
          return xal_mod_collect_loop(
            al_tail(forms),
            top_sym_tmap,
            modmap,
            mod_order,
            topdefs,
            toptypes,
            topadt
          );
        } else {
          const auto hdr = xal_parse_type_header(al_head(al_tail(f)));
          if (al_is_null(hdr)) {
            return xal_mod_collect_loop(
              al_tail(forms),
              top_sym_tmap,
              modmap,
              mod_order,
              topdefs,
              toptypes,
              topadt
            );
          } else {
            return xal_let_ok(
              (sr(xal_mod_check_no_slash_sym(al_at_c<0>(hdr), "struct")))(),
              xal_mod_collect_loop(
                al_tail(forms),
                top_sym_tmap,
                modmap,
                mod_order,
                topdefs,
                al_put(toptypes, sr, xal_tmap_entry_from_params(al_at_c<1>(hdr))),
                topadt
              )
            );
          }
        }
      } else if (al_equal(hn, "data")) {
        if (!(al_truthy(xal_proper_list_p(f)) && al_is_pair(al_tail(f)))) {
          return xal_mod_collect_loop(
            al_tail(forms),
            top_sym_tmap,
            modmap,
            mod_order,
            topdefs,
            toptypes,
            topadt
          );
        } else {
          const auto hdr = xal_parse_type_header(al_head(al_tail(f)));
          if (al_is_null(hdr)) {
            return xal_mod_collect_loop(
              al_tail(forms),
              top_sym_tmap,
              modmap,
              mod_order,
              topdefs,
              toptypes,
              topadt
            );
          } else {
            return xal_let_ok(
              (tr(xal_mod_check_no_slash_sym(al_at_c<0>(hdr), "data")))(vr(xal_mod_add_data_vars(tr, al_tail(al_tail(f)), topdefs, topadt, ""))),
              xal_mod_collect_loop(
                al_tail(forms),
                top_sym_tmap,
                modmap,
                mod_order,
                al_head(vr),
                al_put(toptypes, tr, xal_tmap_entry_from_params(al_at_c<1>(hdr))),
                al_tail(vr)
              )
            );
          }
        }
      } else {
        return xal_mod_collect_loop(
          al_tail(forms),
          top_sym_tmap,
          modmap,
          mod_order,
          topdefs,
          toptypes,
          topadt
        );
      }
    } else {
      return xal_mod_collect_loop(
        al_tail(forms),
        top_sym_tmap,
        modmap,
        mod_order,
        topdefs,
        toptypes,
        topadt
      );
    }
  }
}

/// Formats a circular module import path (`a -> b -> a`) from the DFS active stack for error reporting.
[[nodiscard]] AlVal xal_mod_fmt_cycle_loop(auto active, auto target, auto acc) {
  if (al_is_null(active)) {
    return xal_join(al_cons(target, acc), " -> ");
  } else {
    const auto m = al_head(active);
    if (al_equal(m, target)) {
      return xal_join(al_cons(m, acc), " -> ");
    } else {
      return xal_mod_fmt_cycle_loop(al_tail(active), target, al_cons(m, acc));
    }
  }
}

/// Pushes known imported module names onto the cycle-detection DFS stack.
[[nodiscard]] AlVal xal_mod_push_cycle_deps(auto imps, auto modmap, auto stk) {
  if (al_is_null(imps)) {
    return stk;
  } else {
    const auto imp = al_head(imps);
    if (al_has(modmap, imp)) {
      return xal_mod_push_cycle_deps(
        al_tail(imps),
        modmap,
        al_cons(al_cons(al_sym("visit"), imp), stk)
      );
    } else {
      return xal_mod_push_cycle_deps(al_tail(imps), modmap, stk);
    }
  }
}

/// Tail-recursive 3-color DFS over module imports that fails closed on circular module dependencies.
[[nodiscard]] AlVal xal_mod_cycle_dfs_loop(auto stk, auto visiting, auto active, auto visited, auto modmap) {
  if (al_is_null(stk)) {
    return al_cons(true, nullptr);
  } else {
    const auto fr = al_head(stk);
    const auto rem = al_tail(stk);
    const auto tag = al_head(fr);
    const auto mname = al_tail(fr);
    if (al_eq(tag, al_sym("finish"))) {
      return xal_mod_cycle_dfs_loop(
        rem,
        al_del(visiting, mname),
        al_tail(active),
        al_put(visited, mname, true),
        modmap
      );
    } else if (al_has(visited, mname)) {
      return xal_mod_cycle_dfs_loop(rem, visiting, active, visited, modmap);
    } else if (al_has(visiting, mname)) {
      return al_cons(nullptr, al_cat("Module error: circular import detected: ", xal_mod_fmt_cycle_loop(active, mname, al_list(mname))));
    } else {
      const auto imps = al_at_c<4>(al_get(modmap, mname));
      const auto st1 = al_cons(al_cons(al_sym("finish"), mname), rem);
      const auto st2 = xal_mod_push_cycle_deps(al_reverse(imps), modmap, st1);
      return xal_mod_cycle_dfs_loop(
        st2,
        al_put(visiting, mname, true),
        al_cons(mname, active),
        visited,
        modmap
      );
    }
  }
}

/// Builds the initial DFS worklist of `(visit . mod-name)` frames in module declaration order.
[[nodiscard]] AlVal xal_mod_init_cycle_stk(auto mod_order, auto acc) {
  if (al_is_null(mod_order)) {
    return al_reverse(acc);
  } else {
    return xal_mod_init_cycle_stk(
      al_tail(mod_order),
      al_cons(al_cons(al_sym("visit"), al_head(mod_order)), acc)
    );
  }
}

/// Checks the entire module dependency graph for circular imports before flattening.
[[nodiscard]] AlVal xal_mod_check_cycles(auto mod_order, auto modmap) {
  return xal_mod_cycle_dfs_loop(
    xal_mod_init_cycle_stk(mod_order, nullptr),
    AlMap{},
    nullptr,
    AlMap{},
    modmap
  );
}

/// Validates every symbol in an `(import mod :only (...))` list against the target module's export map.
[[nodiscard]] AlVal xal_mod_parse_only_list(auto syms, auto tname, auto expmap, auto onlyset) {
  if (al_is_null(syms)) {
    return al_cons(true, onlyset);
  } else {
    return xal_let_ok(
      (s(xal_mod_check_no_slash_sym(al_head(syms), al_cat(":only import of ", tname))))(),
      al_if((!(al_has(expmap, s))), [&]() { return al_cons(nullptr, al_cat("Module error: symbol ", s, " is not exported by module ", tname)); }, [&]() { return xal_mod_parse_only_list(al_tail(syms), tname, expmap, al_put(onlyset, s, true)); })
    );
  }
}

/// Parses `:as` alias and `:only` filter options on an `(import ...)` declaration, rejecting duplicates/unknowns.
[[nodiscard]] AlVal xal_mod_parse_imp_opts(auto opts, auto tname, auto expmap, auto alias, auto onlyset, auto hasonly) {
  if (al_is_null(opts)) {
    return al_cons(true, std::vector<AlVal>{alias, onlyset, hasonly});
  } else {
    const auto kw = al_head(opts);
    if (!al_is_sym(kw)) {
      return al_cons(nullptr, al_cat("Module error: invalid import option in import of ", tname));
    } else {
      const auto ks = al_string_downcase(al_str(kw));
      if (al_equal(ks, ":as")) {
        if (!al_is_null(alias)) {
          return al_cons(nullptr, al_cat("Module error: duplicate :as option in import of ", tname));
        } else if ((!al_is_pair(al_tail(opts))) ||
          (!al_is_sym(al_head(al_tail(opts)))) ||
          al_is_null(al_head(al_tail(opts))) ||
          al_eq(al_head(al_tail(opts)), true)) {
          return al_cons(nullptr, al_cat("Module error: invalid :as option in import of ", tname));
        } else {
          const auto al = al_string_downcase(al_str(al_head(al_tail(opts))));
          if (!al_truthy(xal_mod_valid_seg_p(al))) {
            return al_cons(nullptr, al_cat("Module error: invalid import alias ", al_str(al_head(al_tail(opts)))));
          } else {
            return xal_mod_parse_imp_opts(al_tail(al_tail(opts)), tname, expmap, al, onlyset, hasonly);
          }
        }
      } else if (al_equal(ks, ":only")) {
        if (al_truthy(hasonly) ||
          (!al_is_pair(al_tail(opts))) ||
          (!al_truthy(xal_proper_list_p(al_head(al_tail(opts)))))) {
          return al_cons(nullptr, al_cat("Module error: invalid :only option in import of ", tname));
        } else {
          return xal_let_ok(
            (xal_mod_parse_only_list(al_head(al_tail(opts)), tname, expmap, AlMap{}))(),
            xal_mod_parse_imp_opts(al_tail(al_tail(opts)), tname, expmap, alias, or_, true)
          );
        }
      } else {
        return al_cons(nullptr, al_cat("Module error: unknown import option ", ks));
      }
    }
  }
}

/// Binds unqualified imported names in scope while rejecting conflicts with local defs or other imports.
[[nodiscard]] AlVal xal_mod_bind_unqual_keys(auto keys, auto tname, auto curmod, auto localdefs, auto unqual) {
  if (al_is_null(keys)) {
    return al_cons(true, unqual);
  } else {
    const auto k = al_head(keys);
    if ((!al_is_null(curmod)) && al_has(localdefs, k)) {
      return al_cons(nullptr, al_cat("Module error: ambiguous import of ", k, " conflicts with local definition in ", curmod));
    } else {
      const auto prev = al_get(unqual, k);
      const auto nq = al_cat(tname, "/", k);
      if ((!al_is_null(prev)) && (!(al_equal(al_tail(prev), nq)))) {
        return al_cons(nullptr, al_cat("Module error: ambiguous unqualified import of ", k, " from ", al_head(prev), " and ", tname));
      } else {
        return xal_mod_bind_unqual_keys(
          al_tail(keys),
          tname,
          curmod,
          localdefs,
          al_put(unqual, k, al_cons(tname, nq))
        );
      }
    }
  }
}

/// Validates an `(import ...)` form (self-import, unknown module, alias clash) and updates unqualified/alias maps.
[[nodiscard]] AlVal xal_mod_process_import(auto impform, auto curmod, auto localdefs, auto unqual, auto aliases, auto modmap) {
  if ((!al_truthy(xal_proper_list_p(impform))) ||
    (!al_is_pair(al_tail(impform))) ||
    (!al_is_sym(al_head(al_tail(impform)))) ||
    al_is_null(al_head(al_tail(impform))) ||
    al_eq(al_head(al_tail(impform)), true)) {
    return al_cons(nullptr, "Module error: invalid import declaration");
  } else {
    const auto tname = al_string_downcase(al_str(al_head(al_tail(impform))));
    if (!al_truthy(xal_mod_valid_name_p(tname))) {
      return al_cons(nullptr, al_cat("Module error: invalid module name ", al_str(al_head(al_tail(impform)))));
    } else if ((!al_is_null(curmod)) && al_equal(tname, curmod)) {
      return al_cons(nullptr, al_cat("Module error: module cannot import itself: ", curmod));
    } else if (!(al_has(modmap, tname))) {
      return al_cons(nullptr, al_cat("Module error: unknown module ", tname));
    } else {
      const auto mrec = al_get(modmap, tname);
      const auto expmap = al_at_c<0>(mrec);
      return xal_let_ok(
        (op(
          xal_mod_parse_imp_opts(
            al_tail(al_tail(impform)),
            tname,
            expmap,
            nullptr,
            AlMap{},
            nullptr
          )
        ))(),
        [&]() -> AlVal {
          const auto alias = al_at_c<0>(op);
          const auto onlyset = al_at_c<1>(op);
          const auto hasonly = al_at_c<2>(op);
          const auto allowed = al_if(al_truthy(hasonly), [&]() { return onlyset; }, [&]() { return expmap; });
          const auto qallowed = al_if(al_is_null(alias), [&]() { return expmap; }, [&]() { return allowed; });
          const auto apfx = al_if(al_is_null(alias), [&]() { return tname; }, [&]() { return alias; });
          const auto aprev = al_get(aliases, apfx);
          if ((!al_is_null(aprev)) && (!(al_equal(al_at_c<0>(aprev), tname)))) {
            return al_cons(nullptr, al_cat("Module error: duplicate import alias ", apfx));
          } else {
            const auto naliases = al_put(aliases, apfx, std::vector<AlVal>{tname, qallowed, expmap});
            if (al_is_null(alias)) {
              return xal_let_ok(
                (ur(xal_mod_bind_unqual_keys(al_map_keys(allowed), tname, curmod, localdefs, unqual)))(),
                al_cons(true, al_cons(ur, naliases))
              );
            } else {
              return al_cons(true, al_cons(unqual, naliases));
            }
          }
        }()
      );
    }
  }
}

/// env = (vec curmod defmap typmap adtset unqual aliases modmap tpset toptypes)
/// Returns the generic arity of an exported type in a target module, or nil if absent or unexported.
[[nodiscard]] AlVal xal_mod_type_arity_in_mod(auto tmod, auto nm, auto modmap) {
  if (!(al_has(modmap, tmod))) {
    return nullptr;
  } else {
    const auto mrec = al_get(modmap, tmod);
    const auto expmap = al_at_c<0>(mrec);
    const auto typmap = al_at_c<2>(mrec);
    if (al_has(expmap, nm) && al_has(typmap, nm)) {
      return al_get(typmap, nm);
    } else {
      return nullptr;
    }
  }
}

/// Tests whether a name is an exported `struct` or `data` type of a given module.
[[nodiscard]] AlVal xal_mod_is_exported_type_p(auto tmod, auto nm, auto modmap) {
  return (!(al_is_null(xal_mod_type_arity_in_mod(tmod, nm, modmap))));
}

/// Tests whether a symbol name is recorded as a nullary ADT constructor in an `adtset` map.
[[nodiscard]] AlVal xal_mod_is_nullary_adt_p(auto nm, auto adtset) {
  return ((!al_is_null(adtset)) &&
    al_has(adtset, nm) &&
    al_eq(al_get(adtset, nm), al_sym("nullary")));
}

/// Checks whether an unqualified match-pattern symbol resolves to a local or imported nullary ADT constructor.
[[nodiscard]] AlVal xal_mod_is_adt_ctor_p(auto nm, auto unqual, auto env) {
  const auto curmod = al_at_c<0>(env);
  const auto adtset = al_at_c<3>(env);
  const auto modmap = al_at_c<6>(env);
  if ((!al_is_null(curmod)) && al_truthy(xal_mod_is_nullary_adt_p(nm, adtset))) {
    return true;
  } else if (al_is_null(unqual) || (!(al_has(unqual, nm)))) {
    return nullptr;
  } else {
    const auto tmod = al_head(al_get(unqual, nm));
    if (!(al_has(modmap, tmod))) {
      return nullptr;
    } else {
      const auto mrec = al_get(modmap, tmod);
      return al_and(
        al_has(al_at_c<0>(mrec), nm),
        [&]() -> AlVal {
          return xal_mod_is_nullary_adt_p(nm, al_at_c<3>(mrec));
        }
      );
    }
  }
}

/// Rewrites a value or type symbol to its canonical `mod/name` form, enforcing export/import visibility rules.
[[nodiscard]] AlVal xal_mod_rw_sym(auto s, auto lex, auto istype, auto env) {
  if ((!al_is_sym(s)) || al_is_null(s) || al_eq(s, true)) {
    return al_cons(true, s);
  } else {
    const auto nm = al_string_downcase(al_str(s));
    if (al_equal(nm, "/") || al_equal(nm, "fx/") || al_equal(nm, "f64/")) {
      return al_cons(true, s);
    } else if ((!al_is_null(lex)) && al_has(lex, nm)) {
      return al_cons(true, s);
    } else {
      const auto curmod = al_at_c<0>(env);
      const auto defmap = al_at_c<1>(env);
      const auto typmap = al_at_c<2>(env);
      const auto unqual = al_at_c<4>(env);
      const auto aliases = al_at_c<5>(env);
      const auto modmap = al_at_c<6>(env);
      const auto sl = xal_last_slash_loop(nm, int64_t{0}, int64_t{-1});
      if (sl >= int64_t{0}) {
        const auto pfx = al_sub(nm, int64_t{0}, sl);
        const auto mem = al_sub(nm, al_fx_add(sl, int64_t{1}), al_len(nm));
        if ((al_len(pfx) == int64_t{0}) || (al_len(mem) == int64_t{0})) {
          return al_cons(nullptr, al_cat("Module error: invalid qualified symbol ", nm));
        } else if (!(al_has(aliases, pfx))) {
          if (!(al_has(modmap, pfx))) {
            return al_cons(nullptr, al_cat("Module error: undefined alias ", pfx, " in ", nm));
          } else {
            const auto expmap = al_at_c<0>(al_get(modmap, pfx));
            if (!(al_has(expmap, mem))) {
              return al_cons(nullptr, al_cat("Module error: symbol ", mem, " is not exported by module ", pfx));
            } else {
              return al_cons(nullptr, al_cat("Module error: module ", pfx, " is not imported for ", nm));
            }
          }
        } else {
          const auto arec = al_get(aliases, pfx);
          const auto tm = al_at_c<0>(arec);
          const auto imp_allowed = al_at_c<1>(arec);
          const auto exp_allowed = al_at_c<2>(arec);
          if (!(al_has(exp_allowed, mem))) {
            return al_cons(nullptr, al_cat("Module error: symbol ", mem, " is not exported by module ", tm));
          } else if (!(al_has(imp_allowed, mem))) {
            return al_cons(nullptr, al_cat("Module error: symbol ", mem, " is not imported from module ", tm));
          } else {
            return al_cons(true, al_sym(al_cat(tm, "/", mem)));
          }
        }
      } else if (al_truthy(istype)) {
        if ((!al_is_null(curmod)) && (!al_is_null(typmap)) && al_has(typmap, nm)) {
          return al_cons(true, al_sym(al_cat(curmod, "/", nm)));
        } else if ((!al_is_null(unqual)) && al_has(unqual, nm)) {
          const auto uhit = al_get(unqual, nm);
          if (al_truthy(xal_mod_is_exported_type_p(al_head(uhit), nm, modmap))) {
            return al_cons(true, al_sym(al_tail(uhit)));
          } else {
            return al_cons(true, s);
          }
        } else {
          return al_cons(true, s);
        }
      } else if ((!al_is_null(curmod)) && (!al_is_null(defmap)) && al_has(defmap, nm)) {
        return al_cons(true, al_sym(al_cat(curmod, "/", nm)));
      } else if ((!al_is_null(unqual)) && al_has(unqual, nm)) {
        return al_cons(true, al_sym(al_tail(al_get(unqual, nm))));
      } else {
        return al_cons(true, s);
      }
    }
  }
}

/// Adds unqualified imported exported types and their generic arities to the active type-arity map.
[[nodiscard]] AlVal xal_mod_collect_typs_unqual(auto ks, auto unqual, auto modmap, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    const auto tmod = al_head(al_get(unqual, k));
    const auto ar = xal_mod_type_arity_in_mod(tmod, k, modmap);
    return xal_mod_collect_typs_unqual(
      al_tail(ks),
      unqual,
      modmap,
      al_if(al_is_null(ar), [&]() { return acc; }, [&]() { return al_put(acc, k, ar); })
    );
  }
}

/// Combines top-level types, current-module types, and unqualified imported types into a unified type-arity map.
[[nodiscard]] AlVal xal_mod_all_types_env(auto env) {
  const auto typmap = al_at_c<2>(env);
  const auto unqual = al_at_c<4>(env);
  const auto modmap = al_at_c<6>(env);
  const auto toptypes = al_at_c<8>(env);
  const auto base0 = al_if(al_is_null(toptypes), [&]() { return AlMap{}; }, [&]() { return toptypes; });
  const auto base1 = al_if(al_is_null(typmap), [&]() { return base0; }, [&]() { return xal_mod_merge_maps(base0, al_map_keys(typmap), typmap); });
  return xal_mod_collect_typs_unqual(
    al_if(al_is_null(unqual), [&]() { return nullptr; }, [&]() { return al_map_keys(unqual); }),
    unqual,
    modmap,
    base1
  );
}

/// Converts a string-keyed type-arity map into a symbol-keyed map for `xal-defstruct-raw-fields-with`.
[[nodiscard]] AlVal xal_mod_to_sym_tmap(auto keys, auto m, auto acc) {
  if (al_is_null(keys)) {
    return acc;
  } else {
    const auto k = al_head(keys);
    return xal_mod_to_sym_tmap(al_tail(keys), m, al_put(acc, al_sym(k), al_get(m, k)));
  }
}

/// Resolves the generic arity of a local, unqualified-imported, top-level, or alias-qualified type symbol.
[[nodiscard]] AlVal xal_mod_type_arity_sym(auto t0, auto env) {
  if ((!al_is_sym(t0)) || al_is_null(t0) || al_eq(t0, true)) {
    return nullptr;
  } else {
    const auto nm = al_string_downcase(al_str(t0));
    const auto sl = xal_last_slash_loop(nm, int64_t{0}, int64_t{-1});
    const auto modmap = al_at_c<6>(env);
    if (sl >= int64_t{0}) {
      const auto pfx = al_sub(nm, int64_t{0}, sl);
      const auto mem = al_sub(nm, al_fx_add(sl, int64_t{1}), al_len(nm));
      const auto aliases = al_at_c<5>(env);
      if ((al_len(pfx) > int64_t{0}) &&
        (al_len(mem) > int64_t{0}) &&
        (!al_is_null(aliases)) &&
        al_has(aliases, pfx)) {
        const auto arec = al_get(aliases, pfx);
        const auto tm = al_at_c<0>(arec);
        if (al_has(al_at_c<1>(arec), mem)) {
          return xal_mod_type_arity_in_mod(tm, mem, modmap);
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    } else {
      const auto tpset = al_at_c<7>(env);
      const auto typmap = al_at_c<2>(env);
      const auto unqual = al_at_c<4>(env);
      const auto toptypes = al_at_c<8>(env);
      if ((!al_is_null(tpset)) && al_has(tpset, nm)) {
        return int64_t{0};
      } else if ((!al_is_null(typmap)) && al_has(typmap, nm)) {
        return al_get(typmap, nm);
      } else if ((!al_is_null(unqual)) && al_has(unqual, nm)) {
        return xal_mod_type_arity_in_mod(al_head(al_get(unqual, nm)), nm, modmap);
      } else if ((!al_is_null(toptypes)) && al_has(toptypes, nm)) {
        return al_get(toptypes, nm);
      } else {
        return nullptr;
      }
    }
  }
}

/// Validates a list of type arguments against the module flattener's visibility environment.
[[nodiscard]] AlVal xal_mod_type_expr_list_p(auto xs, auto env, auto allow_bang) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && al_truthy(xal_mod_type_expr_p_with(al_head(xs), env, allow_bang, true))) {
    return xal_mod_type_expr_list_p(al_tail(xs), env, allow_bang);
  } else {
    return nullptr;
  }
}

/// Validates union `(or T1 T2 ...)` members in module-flattening visibility: forbids `!unique` and all-nil unions.
[[nodiscard]] AlVal xal_mod_or_member_list_p(auto xs, auto env, auto has_non_nil) {
  if (al_is_null(xs)) {
    return has_non_nil;
  } else if (!al_is_pair(xs)) {
    return nullptr;
  } else if (al_is_null(al_head(xs))) {
    return xal_mod_or_member_list_p(al_tail(xs), env, has_non_nil);
  } else if (al_truthy(xal_mod_type_expr_p_with(al_head(xs), env, nullptr, true))) {
    return xal_mod_or_member_list_p(al_tail(xs), env, true);
  } else {
    return nullptr;
  }
}

/// Validates positional type and effect arguments in module-flattening visibility against a declaration's param-kind list.
// local
[[nodiscard]] AlVal xal_mod_check_type_app_args_p(auto args, auto kinds, auto env) {
  if (al_is_null(args) && al_is_null(kinds)) {
    return true;
  } else if (al_is_null(args) || al_is_null(kinds) || (!al_is_pair(args)) || (!al_is_pair(kinds))) {
    return nullptr;
  } else if (al_eq(al_head(kinds), al_sym("eff"))) {
    if (al_truthy(xal_fn_eff_spec_shape_p(al_head(args)))) {
      return xal_mod_check_type_app_args_p(al_tail(args), al_tail(kinds), env);
    } else {
      return nullptr;
    }
  } else if (al_truthy(xal_mod_type_expr_p_with(al_head(args), env, nullptr, true))) {
    return xal_mod_check_type_app_args_p(al_tail(args), al_tail(kinds), env);
  } else {
    return nullptr;
  }
}

/// Recognizes built-in and module-visible user type expressions while enforcing `!` and type-arg placement rules.
[[nodiscard]] AlVal xal_mod_type_expr_p_with(auto expr, auto env, auto allow_bang, auto in_arg) {
  if (al_is_null(expr)) {
    return al_is_null(in_arg);
  } else if (al_is_sym(expr)) {
    if (al_eq(expr, true) || al_eq(expr, al_sym("_"))) {
      return al_is_null(in_arg);
    } else if (al_truthy(xal_sym_bang_p(expr))) {
      return al_and(allow_bang, [&]() -> AlVal { return xal_known_type_sym_p(expr); });
    } else {
      const auto ar = xal_mod_type_arity_sym(expr, env);
      return al_or(xal_known_type_sym_p(expr), [&]() -> AlVal { return xal_tmap_entry_is_zero_p(ar); });
    }
  } else if (al_is_pair(expr) &&
    al_truthy(xal_proper_list_p(expr)) &&
    al_is_sym(al_head(expr)) &&
    (!al_is_null(al_head(expr))) &&
    (!(al_truthy(xaln_tag_p(expr, true))))) {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    const auto has_bang = xal_sym_bang_p(hd);
    const auto s = xal_unbang_type_str(hd);
    const auto n = xal_proper_list_len(args);
    if (al_truthy(has_bang)) {
      return al_and(
        allow_bang,
        [&]() -> AlVal {
          return [&]() -> AlVal {
            if (al_equal(s, "vec")) {
              if (n == int64_t{1}) {
                return xal_mod_type_expr_p_with(al_head(args), env, nullptr, true);
              } else if (n == int64_t{2}) {
                return al_and(
                  xal_mod_type_expr_p_with(al_head(args), env, nullptr, true),
                  [&]() -> AlVal {
                    return xal_t21c_len_slot_k_p(al_head(al_tail(args)));
                  }
                );
              } else {
                return nullptr;
              }
            } else if (al_truthy(xal_packed_vec_base_p(s))) {
              return al_and((n == int64_t{1}), [&]() -> AlVal { return xal_t21c_len_slot_k_p(al_head(args)); });
            } else if (al_equal(s, "map")) {
              return al_and(
                (n == int64_t{2}),
                [&]() -> AlVal {
                  return xal_mod_type_expr_list_p(args, env, nullptr);
                }
              );
            } else {
              return nullptr;
            }
          }();
        }
      );
    } else if (al_equal(s, "vec")) {
      if (n == int64_t{1}) {
        return xal_mod_type_expr_p_with(al_head(args), env, nullptr, true);
      } else if (n == int64_t{2}) {
        return al_and(
          xal_mod_type_expr_p_with(al_head(args), env, nullptr, true),
          [&]() -> AlVal {
            return xal_t21c_len_slot_k_p(al_head(al_tail(args)));
          }
        );
      } else {
        return nullptr;
      }
    } else if (al_truthy(xal_packed_vec_base_p(s))) {
      return al_and((n == int64_t{1}), [&]() -> AlVal { return xal_t21c_len_slot_k_p(al_head(args)); });
    } else if (al_equal(s, "list") ||
      al_equal(s, "pvec") ||
      al_equal(s, "?") ||
      al_equal(s, "future") ||
      al_equal(s, "pid")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return xal_mod_type_expr_p_with(al_head(args), env, nullptr, true);
        }
      );
    } else if (al_equal(s, "or")) {
      return al_and(
        (n >= int64_t{2}),
        [&]() -> AlVal {
          return xal_mod_or_member_list_p(args, env, nullptr);
        }
      );
    } else if (al_equal(s, "map") || al_equal(s, "pair")) {
      return al_and(
        (n == int64_t{2}),
        [&]() -> AlVal {
          return xal_mod_type_expr_list_p(args, env, nullptr);
        }
      );
    } else if (al_equal(s, "tuple")) {
      return al_and(
        (n >= int64_t{1}),
        [&]() -> AlVal {
          return xal_mod_type_expr_list_p(args, env, nullptr);
        }
      );
    } else if (al_equal(s, "values")) {
      return al_and(
        al_is_null(in_arg),
        [&]() -> AlVal {
          return al_and(
            (n >= int64_t{1}),
            [&]() -> AlVal {
              return xal_mod_type_expr_list_p(args, env, nullptr);
            }
          );
        }
      );
    } else if (al_equal(s, "struct")) {
      return al_and(
        (n == int64_t{1}),
        [&]() -> AlVal {
          return al_and(
            al_is_sym(al_head(args)),
            [&]() -> AlVal {
              return al_and(
                (!al_is_null(al_head(args))),
                [&]() -> AlVal {
                  return al_and(
                    (!(al_eq(al_head(args), true))),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_truthy(xal_known_type_sym_p(al_head(args)))),
                        [&]() -> AlVal {
                          return xal_tmap_entry_is_zero_p(xal_mod_type_arity_sym(al_head(args), env));
                        }
                      );
                    }
                  );
                }
              );
            }
          );
        }
      );
    } else if (al_equal(s, "fn") || al_equal(s, "function")) {
      return al_and(
        ((n == int64_t{2}) || (n == int64_t{3})),
        [&]() -> AlVal {
          return al_and(
            xal_proper_list_p(al_head(args)),
            [&]() -> AlVal {
              return al_and(
                xal_mod_type_expr_list_p(al_head(args), env, nullptr),
                [&]() -> AlVal {
                  return al_and(
                    xal_mod_type_expr_p_with(al_head(al_tail(args)), env, nullptr, true),
                    [&]() -> AlVal {
                      return al_or(
                        (n == int64_t{2}),
                        [&]() -> AlVal {
                          return xal_fn_eff_spec_shape_p(al_nth(int64_t{2}, args));
                        }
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
      const auto ar = xal_mod_type_arity_sym(hd, env);
      return al_and(
        al_is_pair(ar),
        [&]() -> AlVal {
          return al_and(
            (n == xal_proper_list_len(ar)),
            [&]() -> AlVal {
              return xal_mod_check_type_app_args_p(args, ar, env);
            }
          );
        }
      );
    }
  } else {
    return nullptr;
  }
}

/// Tail-recursive type rewriter: returns (cons t new-type) or (cons nil err)
/// CPS helper initiating tail-recursive rewriting over a list of type-expression components.
[[nodiscard]] AlVal xal_mod_rw_type_list(auto xs, auto tpset, auto env, auto kstk) {
  if (al_is_null(xs)) {
    return xal_mod_rw_type_cont(al_cons(true, nullptr), tpset, env, kstk);
  } else {
    return xal_mod_rw_type_eval(
      al_head(xs),
      tpset,
      env,
      al_cons(std::vector<AlVal>{nullptr, al_tail(xs)}, kstk)
    );
  }
}

/// CPS evaluator rewriting type symbols in a type expression while leaving `!`-prefixed linear types intact.
[[nodiscard]] AlVal xal_mod_rw_type_eval(auto texpr, auto tpset, auto env, auto kstk) {
  if (al_is_sym(texpr)) {
    if (al_is_null(texpr) || al_eq(texpr, true)) {
      return xal_mod_rw_type_cont(al_cons(true, texpr), tpset, env, kstk);
    } else {
      const auto s = al_str(texpr);
      if (((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{33})) ||
        al_equal(al_string_downcase(s), "dyn") ||
        al_equal(s, "=")) {
        return xal_mod_rw_type_cont(al_cons(true, texpr), tpset, env, kstk);
      } else {
        return xal_mod_rw_type_cont(xal_mod_rw_sym(texpr, tpset, true, env), tpset, env, kstk);
      }
    }
  } else if (al_truthy(xal_t21_dyn_type_p(texpr))) {
    return xal_mod_rw_type_cont(xal_t21_rw_dyn_type(texpr, tpset, env), tpset, env, kstk);
  } else if (al_is_pair(texpr) && al_truthy(xal_proper_list_p(texpr))) {
    return xal_mod_rw_type_list(texpr, tpset, env, kstk);
  } else {
    return xal_mod_rw_type_cont(al_cons(true, texpr), tpset, env, kstk);
  }
}

/// CPS continuation reconstructing rewritten compound type lists without recursion depth limits.
[[nodiscard]] AlVal xal_mod_rw_type_cont(auto res, auto tpset, auto env, auto kstk) {
  if (al_is_null(al_head(res))) {
    return res;
  } else if (al_is_null(kstk)) {
    return res;
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto ndone = al_cons(al_tail(res), al_at_c<0>(fr));
    const auto todo = al_at_c<1>(fr);
    if (al_is_null(todo)) {
      return xal_mod_rw_type_cont(al_cons(true, al_reverse(ndone)), tpset, env, rem);
    } else {
      return xal_mod_rw_type_eval(
        al_head(todo),
        tpset,
        env,
        al_cons(std::vector<AlVal>{ndone, al_tail(todo)}, rem)
      );
    }
  }
}

/// Rewrites all module-local and imported type names inside a type expression into qualified `mod/type` symbols.
[[nodiscard]] AlVal xal_mod_rw_type(auto texpr, auto tpset, auto env) {
  const auto eff_tp = al_if(al_is_null(tpset), [&]() { return al_at_c<7>(env); }, [&]() { return tpset; });
  return xal_mod_rw_type_eval(texpr, eff_tp, env, nullptr);
}

/// Tail-recursive match-pattern rewriter: returns (cons t (cons new-pat pvars)) or (cons nil err)
[[nodiscard]] AlVal xal_mod_pat_eval(auto pat, auto headp, auto env, auto pvars, auto kstk) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return xal_mod_pat_cont(al_cons(true, pat), pvars, env, kstk);
  } else if (al_is_sym(pat)) {
    const auto sn = al_string_downcase(al_str(pat));
    if (al_equal(sn, "_")) {
      return xal_mod_pat_cont(al_cons(true, pat), pvars, env, kstk);
    } else if (al_truthy(headp)) {
      return xal_mod_pat_cont(xal_mod_rw_sym(pat, nullptr, nullptr, env), pvars, env, kstk);
    } else if ((xal_last_slash_loop(sn, int64_t{0}, int64_t{-1}) >= int64_t{0}) ||
      al_truthy(xal_mod_is_adt_ctor_p(sn, al_at_c<4>(env), env))) {
      return xal_mod_pat_cont(xal_mod_rw_sym(pat, nullptr, nullptr, env), pvars, env, kstk);
    } else {
      return xal_mod_pat_cont(al_cons(true, pat), al_put(pvars, sn, true), env, kstk);
    }
  } else if ((!al_is_pair(pat)) || (!al_truthy(xal_proper_list_p(pat)))) {
    return xal_mod_pat_cont(al_cons(true, pat), pvars, env, kstk);
  } else {
    const auto hd = al_head(pat);
    if ((!al_is_sym(hd)) || al_is_null(hd) || al_eq(hd, true)) {
      return xal_mod_pat_cont(al_cons(true, pat), pvars, env, kstk);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xal_mod_pat_cont(al_cons(true, pat), pvars, env, kstk);
      } else {
        return xal_let_ok(
          (hdr(al_if((al_equal(hn, "cons") || al_equal(hn, "vec") || al_equal(hn, "list") || al_equal(hn, "or")), [&]() { return al_cons(true, hd); }, [&]() { return xal_mod_rw_sym(hd, nullptr, nullptr, env); })))(),
          xal_mod_pat_list(
            al_tail(pat),
            env,
            pvars,
            al_cons(std::vector<AlVal>{int64_t{0}, hdr, nullptr}, kstk)
          )
        );
      }
    }
  }
}

/// CPS helper rewriting sub-patterns of a compound `match` pattern while collecting bound pattern vars.
[[nodiscard]] AlVal xal_mod_pat_list(auto xs, auto env, auto pvars, auto kstk) {
  if (al_is_null(xs)) {
    return xal_mod_pat_cont(al_cons(true, nullptr), pvars, env, kstk);
  } else {
    return xal_mod_pat_eval(
      al_head(xs),
      nullptr,
      env,
      pvars,
      al_cons(std::vector<AlVal>{int64_t{1}, nullptr, al_tail(xs)}, kstk)
    );
  }
}

/// CPS continuation reassembling rewritten `match` patterns and threading collected pattern variables.
[[nodiscard]] AlVal xal_mod_pat_cont(auto res, auto pvars, auto env, auto kstk) {
  if (al_is_null(al_head(res))) {
    return res;
  } else if (al_is_null(kstk)) {
    return al_cons(true, al_cons(al_tail(res), pvars));
  } else {
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto tag = al_at_c<0>(fr);
    if (tag == int64_t{0}) {
      return xal_mod_pat_cont(al_cons(true, al_cons(al_at_c<1>(fr), al_tail(res))), pvars, env, rem);
    } else {
      const auto ndone = al_cons(al_tail(res), al_at_c<1>(fr));
      const auto todo = al_at_c<2>(fr);
      if (al_is_null(todo)) {
        return xal_mod_pat_cont(al_cons(true, al_reverse(ndone)), pvars, env, rem);
      } else {
        return xal_mod_pat_eval(
          al_head(todo),
          nullptr,
          env,
          pvars,
          al_cons(std::vector<AlVal>{int64_t{1}, ndone, al_tail(todo)}, rem)
        );
      }
    }
  }
}

/// Rewrites type annotations on typed `bind`/`mv-let` binders `(x T)` while preserving bare variable symbols.
[[nodiscard]] AlVal xal_mod_rw_mv_binders(auto bnds, auto tpset, auto env, auto acc) {
  if (al_is_null(bnds)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto b = al_head(bnds);
    if (al_is_pair(b) &&
      al_truthy(xal_proper_list_p(b)) &&
      (xal_proper_list_len(b) == int64_t{2}) &&
      al_is_sym(al_head(b))) {
      return xal_let_ok(
        (tr(xal_mod_rw_type(al_head(al_tail(b)), tpset, env)))(),
        xal_mod_rw_mv_binders(al_tail(bnds), tpset, env, al_cons(al_list(al_head(b), tr), acc))
      );
    } else {
      return xal_mod_rw_mv_binders(al_tail(bnds), tpset, env, al_cons(b, acc));
    }
  }
}

/// Rewrites any type annotation on a `let`/`let*` binding LHS `(x ty)` without qualifying the bound variable name.
[[nodiscard]] AlVal xal_mod_rw_bnd_pair(auto b, auto tpset, auto env) {
  if (!al_is_pair(b)) {
    return al_cons(true, b);
  } else {
    const auto lhs = al_head(b);
    if (al_is_pair(lhs) &&
      al_truthy(xal_proper_list_p(lhs)) &&
      al_is_pair(al_tail(lhs)) &&
      al_is_null(al_tail(al_tail(lhs)))) {
      return xal_let_ok(
        (tr(xal_mod_rw_type(al_head(al_tail(lhs)), tpset, env)))(),
        al_cons(true, al_list(al_head(lhs), tr))
      );
    } else {
      return al_cons(true, lhs);
    }
  }
}

/// Extracts the lowercased bound variable name from a bare or typed `let` binding LHS.
[[nodiscard]] AlVal xal_mod_bnd_var_name(auto lhs) {
  const auto s = al_if(al_is_pair(lhs), [&]() { return al_head(lhs); }, [&]() { return lhs; });
  if (al_is_sym(s) && (!al_is_null(s)) && (!(al_eq(s, true)))) {
    return al_string_downcase(al_str(s));
  } else {
    return nullptr;
  }
}

/// Adds all variable names from a parallel `let` binding list into the lexical-shadowing map.
[[nodiscard]] AlVal xal_mod_add_bnds_lex(auto bnds, auto lex) {
  if (al_is_null(bnds)) {
    return lex;
  } else {
    const auto b = al_head(bnds);
    const auto vn = al_if(al_is_pair(b), [&]() { return xal_mod_bnd_var_name(al_head(b)); }, [&]() { return nullptr; });
    return xal_mod_add_bnds_lex(
      al_tail(bnds),
      al_if(al_is_null(vn), [&]() { return lex; }, [&]() { return al_put(lex, vn, true); })
    );
  }
}

/// Rewrites parameter type annotations and refinement predicates in a function or lambda parameter list.
[[nodiscard]] AlVal xal_mod_rw_params_loop(auto ps, auto lex, auto env, auto acc) {
  if (al_is_null(ps)) {
    return al_cons(true, al_cons(al_reverse(acc), lex));
  } else if (!al_is_pair(ps)) {
    return al_cons(nullptr, "Module error: malformed parameter list");
  } else {
    const auto p = al_head(ps);
    if (al_is_sym(p)) {
      return xal_mod_rw_params_loop(al_tail(ps), lex, env, al_cons(p, acc));
    } else if (al_is_pair(p) && al_truthy(xal_proper_list_p(p)) && (xal_proper_list_len(p) == int64_t{2})) {
      return xal_let_ok(
        (tr(xal_mod_rw_type(al_head(al_tail(p)), nullptr, env)))(),
        xal_mod_rw_params_loop(al_tail(ps), lex, env, al_cons(al_list(al_head(p), tr), acc))
      );
    } else if (al_is_pair(p) && al_truthy(xal_proper_list_p(p)) && (xal_proper_list_len(p) == int64_t{3})) {
      return xal_let_ok(
        (tr(xal_mod_rw_type(al_head(al_tail(p)), nullptr, env)))(pr(xal_mod_rw_expr_eval(al_nth(int64_t{2}, p), lex, env, nullptr))),
        xal_mod_rw_params_loop(al_tail(ps), lex, env, al_cons(al_list(al_head(p), tr, pr), acc))
      );
    } else {
      return xal_mod_rw_params_loop(al_tail(ps), lex, env, al_cons(p, acc));
    }
  }
}

/// Extends lexical scope with parameter names before rewriting their type annotations and refinement clauses.
[[nodiscard]] AlVal xal_mod_rw_params(auto ps, auto lex, auto env) {
  const auto nlex = [&]() -> AlVal {
    if (al_truthy(xal_proper_list_p(ps))) {
      return xal_mod_sym_list_to_str_map(
        ps,
        al_if(al_is_null(lex), [&]() { return AlMap{}; }, [&]() { return lex; })
      );
    } else if (al_is_null(lex)) {
      return AlMap{};
    } else {
      return lex;
    }
  }();
  return xal_mod_rw_params_loop(ps, nlex, env, nullptr);
}

/// Tail-recursive expression rewriter: returns (cons t new-expr) or (cons nil err)
/// CPS helper rewriting a list of expressions under a shared lexical environment.
[[nodiscard]] AlVal xal_mod_rw_expr_list(auto xs, auto lex, auto env, auto kstk) {
  if (al_is_null(xs)) {
    return xal_mod_rw_expr_cont(al_cons(true, nullptr), lex, env, kstk);
  } else {
    return xal_mod_rw_expr_eval(
      al_head(xs),
      lex,
      env,
      al_cons(std::vector<AlVal>{int64_t{0}, nullptr, al_tail(xs), lex}, kstk)
    );
  }
}

/// CPS helper rewriting each `cond` clause's test and body expressions in sequence.
[[nodiscard]] AlVal xal_mod_rw_cond_step(auto cls, auto ndone, auto lex, auto env, auto kstk) {
  if (al_is_null(cls)) {
    return xal_mod_rw_expr_cont(al_cons(true, al_reverse(ndone)), lex, env, kstk);
  } else {
    const auto cl0 = al_head(cls);
    if (al_is_pair(cl0) && al_truthy(xal_proper_list_p(cl0))) {
      return xal_mod_rw_expr_list(
        cl0,
        lex,
        env,
        al_cons(std::vector<AlVal>{int64_t{5}, ndone, al_tail(cls), lex}, kstk)
      );
    } else {
      return al_cons(nullptr, "Module error: malformed cond clause");
    }
  }
}

/// CPS helper rewriting `case` clause bodies while leaving quoted datum key lists untouched.
[[nodiscard]] AlVal xal_mod_rw_case_step(auto cls, auto ndone, auto lex, auto env, auto kstk) {
  if (al_is_null(cls)) {
    return xal_mod_rw_expr_cont(al_cons(true, al_reverse(ndone)), lex, env, kstk);
  } else {
    const auto cl0 = al_head(cls);
    if (al_is_pair(cl0) && al_truthy(xal_proper_list_p(cl0))) {
      return xal_mod_rw_expr_list(
        al_tail(cl0),
        lex,
        env,
        al_cons(std::vector<AlVal>{int64_t{7}, ndone, al_tail(cls), al_head(cl0), lex}, kstk)
      );
    } else {
      return al_cons(nullptr, "Module error: malformed case clause");
    }
  }
}

/// CPS helper rewriting `match` arm patterns, optional `:when` guards, and bodies under pattern-extended lexical scope.
[[nodiscard]] AlVal xal_mod_rw_match_step(auto cls, auto ndone, auto lex, auto env, auto kstk) {
  if (al_is_null(cls)) {
    return xal_mod_rw_expr_cont(al_cons(true, al_reverse(ndone)), lex, env, kstk);
  } else {
    const auto cl0 = al_head(cls);
    const auto sr = xal_split_match_clause(cl0);
    if (al_is_null(al_at_c<0>(sr))) {
      return al_cons(nullptr, "Module error: malformed match clause");
    } else {
      const auto pat = al_at_c<1>(sr);
      const auto hasg = al_at_c<2>(sr);
      const auto guard = al_at_c<3>(sr);
      const auto body = al_at_c<4>(sr);
      return xal_let_ok(
        (pr(
          xal_mod_pat_eval(
            pat,
            nullptr,
            env,
            al_if(al_is_null(lex), [&]() { return AlMap{}; }, [&]() { return lex; }),
            nullptr
          )
        ))(),
        [&]() -> AlVal {
          const auto npat = al_head(pr);
          const auto clex = al_tail(pr);
          if (al_truthy(hasg)) {
            return xal_mod_rw_expr_eval(
              guard,
              clex,
              env,
              al_cons(std::vector<AlVal>{int64_t{9}, ndone, al_tail(cls), npat, body, clex, lex}, kstk)
            );
          } else {
            return xal_mod_rw_expr_list(
              body,
              clex,
              env,
              al_cons(std::vector<AlVal>{int64_t{8}, ndone, al_tail(cls), npat, nullptr, nullptr, lex}, kstk)
            );
          }
        }()
      );
    }
  }
}

/// CPS expression rewriter qualifying module/imported references while respecting lexical shadowing and special forms.
[[nodiscard]] AlVal xal_mod_rw_expr_eval(auto expr, auto lex, auto env, auto kstk) {
  if (al_is_vec(expr)) {
    return xal_mod_rw_expr_cont(al_cons(true, expr), lex, env, kstk);
  } else if (!al_is_pair(expr)) {
    if (al_is_sym(expr)) {
      return xal_mod_rw_expr_cont(xal_mod_rw_sym(expr, lex, nullptr, env), lex, env, kstk);
    } else {
      return xal_mod_rw_expr_cont(al_cons(true, expr), lex, env, kstk);
    }
  } else if (!al_truthy(xal_proper_list_p(expr))) {
    return xal_mod_rw_expr_cont(al_cons(true, expr), lex, env, kstk);
  } else {
    const auto hd = al_head(expr);
    const auto args = al_tail(expr);
    if ((!al_is_sym(hd)) || al_is_null(hd) || al_eq(hd, true)) {
      return xal_mod_rw_expr_list(expr, lex, env, kstk);
    } else {
      const auto hn = al_string_downcase(al_str(hd));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return xal_mod_rw_expr_cont(al_cons(true, expr), lex, env, kstk);
      } else if (al_equal(hn, "module")) {
        return al_cons(nullptr, "Module error: module must be at top level");
      } else if (al_equal(hn, "let") || al_equal(hn, "par-let") || al_equal(hn, "let*")) {
        if ((!al_is_pair(args)) || (!al_truthy(xal_proper_list_p(al_head(args))))) {
          return xal_mod_rw_expr_cont(al_cons(true, expr), lex, env, kstk);
        } else {
          const auto bnds = al_head(args);
          const auto body = al_tail(args);
          if (al_is_null(bnds)) {
            return xal_mod_rw_expr_list(
              body,
              lex,
              env,
              al_cons(std::vector<AlVal>{int64_t{1}, al_list(hd, nullptr)}, kstk)
            );
          } else {
            const auto b0 = al_head(bnds);
            if (!(al_is_pair(b0) &&
              al_truthy(xal_proper_list_p(b0)) &&
              (xal_proper_list_len(b0) == int64_t{2}))) {
              return xal_mod_rw_expr_cont(al_cons(true, expr), lex, env, kstk);
            } else {
              return xal_let_ok(
                (lr(xal_mod_rw_bnd_pair(b0, nullptr, env)))(),
                xal_mod_rw_expr_eval(
                  al_head(al_tail(b0)),
                  lex,
                  env,
                  al_cons(std::vector<AlVal>{
                    int64_t{2},
                    hd,
                    nullptr,
                    al_tail(bnds),
                    body,
                    lr,
                    lex,
                    al_equal(hn, "let*"),
                    lex,
                  }, kstk)
                )
              );
            }
          }
        }
      } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
        if ((!al_is_pair(args)) ||
          (!al_is_pair(al_tail(args))) ||
          (!al_truthy(xal_proper_list_p(al_head(args))))) {
          return xal_mod_rw_expr_cont(al_cons(true, expr), lex, env, kstk);
        } else {
          return xal_let_ok(
            (nbnds(xal_mod_rw_mv_binders(al_head(args), nullptr, env, nullptr)))(),
            [&]() -> AlVal {
              const auto nlex = xal_mod_sym_list_to_str_map(
                nbnds,
                al_if(al_is_null(lex), [&]() { return AlMap{}; }, [&]() { return lex; })
              );
              return xal_mod_rw_expr_eval(
                al_head(al_tail(args)),
                lex,
                env,
                al_cons(std::vector<AlVal>{int64_t{3}, hd, nbnds, al_tail(al_tail(args)), nlex}, kstk)
              );
            }()
          );
        }
      } else if (al_equal(hn, "lambda")) {
        if (!al_is_pair(args)) {
          return xal_mod_rw_expr_cont(al_cons(true, expr), lex, env, kstk);
        } else {
          return xal_let_ok(
            (pr(xal_mod_rw_params(al_head(args), lex, env)))(),
            [&]() -> AlVal {
              const auto nparams = al_head(pr);
              const auto nlex = al_tail(pr);
              const auto rest = al_tail(args);
              if (al_is_pair(rest) &&
                al_truthy(xal_arrow_sym_p(al_head(rest))) &&
                al_is_pair(al_tail(rest)) &&
                al_is_pair(al_tail(al_tail(rest)))) {
                return xal_let_ok(
                  (rt(xal_mod_rw_type(al_head(al_tail(rest)), nullptr, env)))(),
                  xal_mod_rw_expr_list(
                    al_tail(al_tail(rest)),
                    nlex,
                    env,
                    al_cons(std::vector<AlVal>{int64_t{1}, al_list(hd, nparams, al_head(rest), rt)}, kstk)
                  )
                );
              } else {
                return xal_mod_rw_expr_list(
                  rest,
                  nlex,
                  env,
                  al_cons(std::vector<AlVal>{int64_t{1}, al_list(hd, nparams)}, kstk)
                );
              }
            }()
          );
        }
      } else if (al_equal(hn, "case")) {
        if (!al_is_pair(args)) {
          return xal_mod_rw_expr_cont(al_cons(true, expr), lex, env, kstk);
        } else {
          return xal_mod_rw_expr_eval(
            al_head(args),
            lex,
            env,
            al_cons(std::vector<AlVal>{int64_t{4}, hd, al_tail(args), lex}, kstk)
          );
        }
      } else if (al_equal(hn, "cond")) {
        return xal_mod_rw_cond_step(
          args,
          nullptr,
          lex,
          env,
          al_cons(std::vector<AlVal>{int64_t{1}, al_list(hd)}, kstk)
        );
      } else if (al_equal(hn, "match")) {
        if (!al_is_pair(args)) {
          return xal_mod_rw_expr_cont(al_cons(true, expr), lex, env, kstk);
        } else {
          return xal_mod_rw_expr_eval(
            al_head(args),
            lex,
            env,
            al_cons(std::vector<AlVal>{int64_t{6}, hd, al_tail(args), lex}, kstk)
          );
        }
      } else if (al_equal(hn, "pack-dyn") && (xal_proper_list_len(args) == int64_t{2})) {
        return xal_let_ok(
          (sp(xal_t21_rw_dyn_spec(al_head(args), nullptr, env)))(),
          xal_mod_rw_expr_list(
            al_tail(args),
            lex,
            env,
            al_cons(std::vector<AlVal>{int64_t{1}, al_list(hd, sp)}, kstk)
          )
        );
      } else if (al_equal(hn, "if") ||
        al_equal(hn, "and") ||
        al_equal(hn, "or") ||
        al_equal(hn, "progn") ||
        al_equal(hn, "while") ||
        al_equal(hn, "with-arena") ||
        al_equal(hn, "values") ||
        al_equal(hn, "future") ||
        al_equal(hn, "->>")) {
        return xal_mod_rw_expr_list(
          args,
          lex,
          env,
          al_cons(std::vector<AlVal>{int64_t{1}, al_list(hd)}, kstk)
        );
      } else if (al_equal(hn, "setq") || al_equal(hn, "defvar")) {
        if (!al_is_pair(args)) {
          return xal_mod_rw_expr_cont(al_cons(true, expr), lex, env, kstk);
        } else {
          return xal_let_ok(
            (vr(xal_mod_rw_sym(al_head(args), lex, nullptr, env)))(),
            xal_mod_rw_expr_list(
              al_tail(args),
              lex,
              env,
              al_cons(std::vector<AlVal>{int64_t{1}, al_list(hd, vr)}, kstk)
            )
          );
        }
      } else {
        return xal_let_ok(
          (hr(xal_mod_rw_sym(hd, lex, nullptr, env)))(),
          xal_mod_rw_expr_list(
            args,
            lex,
            env,
            al_cons(std::vector<AlVal>{int64_t{1}, al_list(hr)}, kstk)
          )
        );
      }
    }
  }
}

/// CPS continuation machine reassembling rewritten expressions across list, `let`/`let*`, `bind`, `case`, `cond`, and `match` frames.
[[nodiscard]] AlVal xal_mod_rw_expr_cont(auto res, auto lex, auto env, auto kstk) {
  if (al_is_null(al_head(res))) {
    return res;
  } else if (al_is_null(kstk)) {
    return res;
  } else {
    const auto val = al_tail(res);
    const auto fr = al_head(kstk);
    const auto rem = al_tail(kstk);
    const auto kind = al_at_c<0>(fr);
    const auto xar_case_k = kind;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          const auto ndone = al_cons(val, al_at_c<1>(fr));
          const auto todo = al_at_c<2>(fr);
          const auto clex = al_at_c<3>(fr);
          if (al_is_null(todo)) {
            return xal_mod_rw_expr_cont(al_cons(true, al_reverse(ndone)), lex, env, rem);
          } else {
            return xal_mod_rw_expr_eval(
              al_head(todo),
              clex,
              env,
              al_cons(std::vector<AlVal>{int64_t{0}, ndone, al_tail(todo), clex}, rem)
            );
          }
        }
        case int64_t{1}:
        {
          return xal_mod_rw_expr_cont(al_cons(true, xal_append_fast(al_at_c<1>(fr), val)), lex, env, rem);
        }
        case int64_t{2}:
        {
          const auto hd = al_at_c<1>(fr);
          const auto ndone = al_cons(al_list(al_at_c<5>(fr), val), al_at_c<2>(fr));
          const auto btodo = al_at_c<3>(fr);
          const auto body = al_at_c<4>(fr);
          const auto curlex = al_at_c<6>(fr);
          const auto isstar = al_at_c<7>(fr);
          const auto baselex = al_at_c<8>(fr);
          const auto vn = xal_mod_bnd_var_name(al_at_c<5>(fr));
          const auto nextlex = al_if((al_truthy(isstar) && (!al_is_null(vn))), [&]() { return al_put(al_if(al_is_null(curlex), [&]() { return AlMap{}; }, [&]() { return curlex; }), vn, true); }, [&]() { return curlex; });
          if (al_is_null(btodo)) {
            const auto rbnds = al_reverse(ndone);
            const auto flex = [&]() -> AlVal {
              if (al_truthy(isstar)) {
                return nextlex;
              } else {
                return xal_mod_add_bnds_lex(
                  rbnds,
                  al_if(al_is_null(baselex), [&]() { return AlMap{}; }, [&]() { return baselex; })
                );
              }
            }();
            return xal_mod_rw_expr_list(
              body,
              flex,
              env,
              al_cons(std::vector<AlVal>{int64_t{1}, al_list(hd, rbnds)}, rem)
            );
          } else {
            const auto bn = al_head(btodo);
            if (!(al_is_pair(bn) &&
              al_truthy(xal_proper_list_p(bn)) &&
              (xal_proper_list_len(bn) == int64_t{2}))) {
              return al_cons(nullptr, "Module error: malformed let/let* binding");
            } else {
              return xal_let_ok(
                (lr(xal_mod_rw_bnd_pair(bn, nullptr, env)))(),
                xal_mod_rw_expr_eval(
                  al_head(al_tail(bn)),
                  nextlex,
                  env,
                  al_cons(std::vector<AlVal>{
                    int64_t{2},
                    hd,
                    ndone,
                    al_tail(btodo),
                    body,
                    lr,
                    nextlex,
                    isstar,
                    baselex,
                  }, rem)
                )
              );
            }
          }
        }
        case int64_t{3}:
        {
          return xal_mod_rw_expr_list(
            al_at_c<3>(fr),
            al_at_c<4>(fr),
            env,
            al_cons(std::vector<AlVal>{int64_t{1}, al_list(al_at_c<1>(fr), al_at_c<2>(fr), val)}, rem)
          );
        }
        case int64_t{4}:
        {
          return xal_mod_rw_case_step(
            al_at_c<2>(fr),
            nullptr,
            al_at_c<3>(fr),
            env,
            al_cons(std::vector<AlVal>{int64_t{1}, al_list(al_at_c<1>(fr), val)}, rem)
          );
        }
        case int64_t{5}:
        {
          return xal_mod_rw_cond_step(
            al_at_c<2>(fr),
            al_cons(val, al_at_c<1>(fr)),
            al_at_c<3>(fr),
            env,
            rem
          );
        }
        case int64_t{6}:
        {
          return xal_mod_rw_match_step(
            al_at_c<2>(fr),
            nullptr,
            al_at_c<3>(fr),
            env,
            al_cons(std::vector<AlVal>{int64_t{1}, al_list(al_at_c<1>(fr), val)}, rem)
          );
        }
        case int64_t{7}:
        {
          const auto ncl = al_cons(al_at_c<3>(fr), val);
          return xal_mod_rw_case_step(
            al_at_c<2>(fr),
            al_cons(ncl, al_at_c<1>(fr)),
            al_at_c<4>(fr),
            env,
            rem
          );
        }
        case int64_t{8}:
        {
          const auto npat = al_at_c<3>(fr);
          const auto hasg = al_at_c<4>(fr);
          const auto gval = al_at_c<5>(fr);
          const auto ncl = al_if(al_truthy(hasg), [&]() { return al_cons(npat, al_cons(al_sym(":when"), al_cons(gval, val))); }, [&]() { return al_cons(npat, val); });
          return xal_mod_rw_match_step(
            al_at_c<2>(fr),
            al_cons(ncl, al_at_c<1>(fr)),
            al_at_c<6>(fr),
            env,
            rem
          );
        }
        case int64_t{9}:
        {
          return xal_mod_rw_expr_list(
            al_at_c<4>(fr),
            al_at_c<5>(fr),
            env,
            al_cons(std::vector<AlVal>{
              int64_t{8},
              al_at_c<1>(fr),
              al_at_c<2>(fr),
              al_at_c<3>(fr),
              true,
              val,
              al_at_c<6>(fr),
            }, rem)
          );
        }
        default: break;
      }
    }
    return xal_mod_rw_expr_cont(al_cons(true, al_vec_from_list(val)), lex, env, rem);
  }
}

/// Entry point rewriting all module-qualified and imported references inside a single expression.
[[nodiscard]] AlVal xal_mod_rw_expr(auto expr, auto lex, auto env) {
  return xal_mod_rw_expr_eval(expr, lex, env, nullptr);
}

/// Rewrites a list of top-level or contract expressions sequentially under a lexical environment.
[[nodiscard]] AlVal xal_mod_rw_exprs_loop(auto xs, auto lex, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xal_let_ok(
      (er(xal_mod_rw_expr(al_head(xs), lex, env)))(),
      xal_mod_rw_exprs_loop(al_tail(xs), lex, env, al_cons(er, acc))
    );
  }
}

/// Decides whether a 2-element module return spec `(t0 p0)` is a return refinement `(ty pred)` vs a compound type.
[[nodiscard]] AlVal xal_mod_ret_is_refinement_p(auto rawret, auto env) {
  const auto t0 = al_head(rawret);
  const auto p0 = al_head(al_tail(rawret));
  const auto tpset = al_at_c<7>(env);
  const auto res_is_tp = ((!al_is_null(tpset)) && al_has(tpset, "result"));
  if (al_eq(p0, al_sym("result")) &&
    (!al_truthy(res_is_tp)) &&
    (!(al_truthy(xal_mod_type_expr_p_with(p0, env, nullptr, true))))) {
    return true;
  } else if (!al_is_pair(p0)) {
    return nullptr;
  } else if (al_is_sym(t0)) {
    const auto ts = al_string_downcase(al_str(t0));
    const auto mres = al_and((!al_truthy(res_is_tp)), [&]() -> AlVal { return xal_ret_mentions_result_p(p0); });
    if (al_equal(ts, "values") ||
      al_equal(ts, "fn") ||
      al_equal(ts, "function") ||
      al_equal(ts, "struct") ||
      al_equal(ts, "?") ||
      al_equal(ts, "tuple") ||
      al_equal(ts, "or")) {
      return nullptr;
    } else if (al_equal(ts, "list") ||
      al_equal(ts, "vec") ||
      al_equal(ts, "pvec") ||
      al_equal(ts, "!vec") ||
      al_equal(ts, "map") ||
      al_equal(ts, "!map") ||
      al_equal(ts, "pair") ||
      al_equal(ts, "future") ||
      al_equal(ts, "pid")) {
      if ((!al_truthy(mres)) &&
        al_is_sym(al_head(p0)) &&
        al_equal(al_string_downcase(al_str(al_head(p0))), "or") &&
        al_truthy(xal_mod_type_expr_p_with(p0, env, nullptr, true))) {
        return nullptr;
      } else {
        return al_or(mres, [&]() -> AlVal { return xal_ret_pred_head_p(p0); });
      }
    } else {
      const auto ent = xal_mod_type_arity_sym(t0, env);
      const auto ar = xal_tmap_entry_arity(ent);
      if (ar > int64_t{0}) {
        if ((ar == int64_t{1}) &&
          (!al_truthy(mres)) &&
          al_is_pair(ent) &&
          al_truthy(al_if(al_eq(al_head(ent), al_sym("eff")), [&]() { return xal_fn_eff_spec_shape_p(p0); }, [&]() { return xal_mod_type_expr_p_with(p0, env, nullptr, true); }))) {
          return nullptr;
        } else if (al_truthy(mres)) {
          return true;
        } else {
          return nullptr;
        }
      } else {
        return true;
      }
    }
  } else {
    return true;
  }
}

/// Rewrites a function's return type and optional `(ty pred)` refinement predicate (with `result` in lexical scope).
[[nodiscard]] AlVal xal_mod_rw_ret_sig(auto rawret, auto lex, auto env) {
  if (al_is_pair(rawret) &&
    al_truthy(xal_proper_list_p(rawret)) &&
    (xal_proper_list_len(rawret) == int64_t{2}) &&
    al_truthy(xal_mod_ret_is_refinement_p(rawret, env))) {
    const auto t0 = al_head(rawret);
    const auto p0 = al_head(al_tail(rawret));
    return xal_let_ok(
      (tr(xal_mod_rw_type(t0, nullptr, env)))(),
      [&]() -> AlVal {
        const auto elex = al_put(al_if(al_is_null(lex), [&]() { return AlMap{}; }, [&]() { return lex; }), "result", true);
        return xal_let_ok((pr(xal_mod_rw_expr(p0, elex, env)))(), al_cons(true, al_list(tr, pr)));
      }()
    );
  } else {
    return xal_mod_rw_type(rawret, nullptr, env);
  }
}

/// Splits the tail of a `def`/`defun` after parameters into optional `-> ret`, optional `!cap`, and body forms.
[[nodiscard]] AlVal xal_mod_split_defun_sig(auto rest) {
  const auto hasret = al_and(
    al_is_pair(rest),
    [&]() -> AlVal {
      return al_and(
        xal_arrow_sym_p(al_head(rest)),
        [&]() -> AlVal {
          return (al_is_pair(al_tail(rest)) && al_is_pair(al_tail(al_tail(rest))));
        }
      );
    }
  );
  const auto rawret = al_if(al_truthy(hasret), [&]() { return al_head(al_tail(rest)); }, [&]() { return nullptr; });
  const auto afterret = al_if(al_truthy(hasret), [&]() { return al_tail(al_tail(rest)); }, [&]() { return rest; });
  const auto hascap = al_and(
    al_is_pair(afterret),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(afterret)),
        [&]() -> AlVal {
          return xal_cap_form_p(al_head(afterret));
        }
      );
    }
  );
  const auto rawcap = al_if(al_truthy(hascap), [&]() { return al_head(afterret); }, [&]() { return nullptr; });
  const auto bforms = al_if(al_truthy(hascap), [&]() { return al_tail(afterret); }, [&]() { return afterret; });
  return std::vector<AlVal>{hasret, rawret, hascap, rawcap, bforms};
}

/// Rewrites leading `requires`/`ensures`/`decreases` clauses (adding `result` for `ensures`) followed by body expressions.
[[nodiscard]] AlVal xal_mod_rw_contracts_body(auto xs, auto lex, auto env, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto f = al_head(xs);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "ensures")) {
        const auto elex = al_put(al_if(al_is_null(lex), [&]() { return AlMap{}; }, [&]() { return lex; }), "result", true);
        return xal_let_ok(
          (er(xal_mod_rw_exprs_loop(al_tail(f), elex, env, nullptr)))(),
          xal_mod_rw_contracts_body(al_tail(xs), lex, env, al_cons(al_cons(al_head(f), er), acc))
        );
      } else if (al_equal(hn, "requires") || al_equal(hn, "decreases")) {
        return xal_let_ok(
          (er(xal_mod_rw_exprs_loop(al_tail(f), lex, env, nullptr)))(),
          xal_mod_rw_contracts_body(al_tail(xs), lex, env, al_cons(al_cons(al_head(f), er), acc))
        );
      } else {
        return xal_let_ok(
          (er(xal_mod_rw_exprs_loop(xs, lex, env, nullptr)))(),
          al_cons(true, xal_append_fast(al_reverse(acc), er))
        );
      }
    } else {
      return xal_let_ok(
        (er(xal_mod_rw_exprs_loop(xs, lex, env, nullptr)))(),
        al_cons(true, xal_append_fast(al_reverse(acc), er))
      );
    }
  }
}

/// Rewrites field type annotations inside a `struct` or `data` variant definition under its generic type parameters.
[[nodiscard]] AlVal xal_mod_rw_struct_fields(auto fields, auto tpset, auto env, auto acc) {
  if (al_is_null(fields)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto sp = al_head(fields);
    if (al_is_pair(sp) && al_is_pair(al_tail(sp))) {
      return xal_let_ok(
        (tr(xal_mod_rw_type(al_head(al_tail(sp)), tpset, env)))(),
        xal_mod_rw_struct_fields(
          al_tail(fields),
          tpset,
          env,
          al_cons(al_list(al_head(sp), tr), acc)
        )
      );
    } else {
      return xal_mod_rw_struct_fields(al_tail(fields), tpset, env, al_cons(sp, acc));
    }
  }
}

/// Qualifies every variant constructor name of a module `data` declaration and rewrites its field types.
[[nodiscard]] AlVal xal_mod_rw_data_vars(auto vars, auto curmod, auto tpset, auto env, auto acc) {
  if (al_is_null(vars)) {
    return al_cons(true, al_reverse(acc));
  } else {
    const auto v = al_head(vars);
    if (al_is_sym(v)) {
      const auto nv = al_if(al_is_null(curmod), [&]() { return v; }, [&]() { return al_sym(al_cat(curmod, "/", al_string_downcase(al_str(v)))); });
      return xal_mod_rw_data_vars(al_tail(vars), curmod, tpset, env, al_cons(nv, acc));
    } else if (al_is_pair(v)) {
      const auto vn = al_string_downcase(al_str(al_head(v)));
      const auto nv = al_if(al_is_null(curmod), [&]() { return al_head(v); }, [&]() { return al_sym(al_cat(curmod, "/", vn)); });
      return xal_let_ok(
        (fr(xal_mod_rw_struct_fields(al_tail(v), tpset, env, nullptr)))(),
        xal_mod_rw_data_vars(al_tail(vars), curmod, tpset, env, al_cons(al_cons(nv, fr), acc))
      );
    } else {
      return xal_mod_rw_data_vars(al_tail(vars), curmod, tpset, env, al_cons(v, acc));
    }
  }
}

/// Qualifies a `struct` or `data` header type name with `curmod/` while preserving generic type parameters.
[[nodiscard]] AlVal xal_mod_rw_top_hdr(auto hdr, auto curmod) {
  if (al_is_null(curmod)) {
    return hdr;
  } else if (al_is_sym(hdr)) {
    return al_sym(al_cat(curmod, "/", al_string_downcase(al_str(hdr))));
  } else {
    return al_cons(al_sym(al_cat(curmod, "/", al_string_downcase(al_str(al_head(hdr))))), al_tail(hdr));
  }
}

/// Qualifies a module `def`/`defun` name (preserving explicit type parameters) and rewrites its parameters, return signature, contracts, and body.
[[nodiscard]] AlVal xal_mod_rw_def_form(auto f, auto env) {
  if ((!al_truthy(xal_proper_list_p(f))) || (xal_proper_list_len(f) < int64_t{4})) {
    return al_cons(true, f);
  } else {
    return xal_let_ok(
      hr(xal_parse_defun_header_checked(al_head(al_tail(f))))(),
      [&]() -> AlVal {
        const auto curmod = al_at_c<0>(env);
        const auto fnm = al_at_c<0>(hr);
        const auto tparams = al_at_c<1>(hr);
        const auto nfnm = al_if(al_is_null(curmod), [&]() { return fnm; }, [&]() { return al_sym(al_cat(curmod, "/", al_string_downcase(al_str(fnm)))); });
        const auto nhdr = al_if(al_is_sym(al_head(al_tail(f))), [&]() { return nfnm; }, [&]() { return al_cons(nfnm, al_tail(al_head(al_tail(f)))); });
        const auto tpset = al_if(al_is_null(tparams), [&]() { return nullptr; }, [&]() { return xal_mod_str_list_to_map(tparams, AlMap{}); });
        const auto env2 = [&]() -> AlVal {
          if (al_is_null(tpset)) {
            return env;
          } else {
            return std::vector<AlVal>{
              al_at_c<0>(env),
              al_at_c<1>(env),
              al_at_c<2>(env),
              al_at_c<3>(env),
              al_at_c<4>(env),
              al_at_c<5>(env),
              al_at_c<6>(env),
              tpset,
              al_at_c<8>(env),
            };
          }
        }();
        return xal_let_ok(
          (pr(xal_mod_rw_params(al_nth(int64_t{2}, f), nullptr, env2)))(),
          [&]() -> AlVal {
            const auto nparams = al_head(pr);
            const auto lex0 = al_tail(pr);
            const auto sig = xal_mod_split_defun_sig(al_tail(al_tail(al_tail(f))));
            const auto hasret = al_at_c<0>(sig);
            return xal_let_ok(
              (rr(al_if(al_truthy(hasret), [&]() { return xal_mod_rw_ret_sig(al_at_c<1>(sig), lex0, env2); }, [&]() { return al_cons(true, nullptr); })))(),
              [&]() -> AlVal {
                const auto hascap = al_at_c<2>(sig);
                const auto rawcap = al_at_c<3>(sig);
                return xal_let_ok(
                  (br(xal_mod_rw_contracts_body(al_at_c<4>(sig), lex0, env2, nullptr)))(),
                  [&]() -> AlVal {
                    const auto withcap = al_if(al_truthy(hascap), [&]() { return al_cons(rawcap, br); }, [&]() { return br; });
                    const auto nrest = al_if(al_truthy(hasret), [&]() { return al_cons(al_sym("->"), al_cons(rr, withcap)); }, [&]() { return withcap; });
                    return al_cons(true, al_cons(al_head(f), al_cons(nhdr, al_cons(nparams, nrest))));
                  }()
                );
              }()
            );
          }()
        );
      }()
    );
  }
}

/// Qualifies a module `law`/`bidi-law`/`verify-theorem` name and rewrites its LHS/RHS under its quantified vars.
[[nodiscard]] AlVal xal_mod_rw_law_form(auto f, auto env) {
  if (!al_truthy(xal_law_form_valid_p(f))) {
    return xal_malformed_law(f);
  } else {
    const auto curmod = al_at_c<0>(env);
    const auto lnm = al_head(al_tail(f));
    const auto nlnm = al_if(al_is_null(curmod), [&]() { return lnm; }, [&]() { return al_sym(al_cat(curmod, "/", al_string_downcase(al_str(lnm)))); });
    const auto vars = al_nth(int64_t{2}, f);
    const auto lex = xal_mod_sym_list_to_str_map(vars, AlMap{});
    return xal_let_ok(
      (lr(xal_mod_rw_expr(al_nth(int64_t{3}, f), lex, env)))(rr(xal_mod_rw_expr(al_nth(int64_t{4}, f), lex, env))),
      al_cons(true, al_list(al_head(f), nlnm, vars, lr, rr))
    );
  }
}

/// Qualifies a module-scoped trait or trait-method name with `curmod/`, leaving a top-level name untouched.
[[nodiscard]] AlVal xal_mod_qual_name(auto nm, auto curmod) {
  if (al_is_null(curmod)) {
    return nm;
  } else {
    return al_sym(al_cat(curmod, "/", al_string_downcase(al_str(nm))));
  }
}

/// Builds the module rewriting env with one trait or impl type-variable set in scope.
[[nodiscard]] AlVal xal_mod_env_with_tpset(auto env, auto tpset) {
  return std::vector<AlVal>{
    al_at_c<0>(env),
    al_at_c<1>(env),
    al_at_c<2>(env),
    al_at_c<3>(env),
    al_at_c<4>(env),
    al_at_c<5>(env),
    al_at_c<6>(env),
    tpset,
    al_at_c<8>(env),
  };
}

/// Recognizes the `:super` trait-header keyword in any ASCII case.
[[nodiscard]] AlVal xal_mod_super_kw_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), ":super"));
}

/// Resolves one supertrait reference `(Eq a)` or `Eq` to its qualified trait name under import visibility.
[[nodiscard]] AlVal xal_mod_rw_super_one(auto s, auto env) {
  if (al_is_pair(s) &&
    al_truthy(xal_proper_list_p(s)) &&
    al_is_sym(al_head(s)) &&
    (!al_is_null(al_head(s)))) {
    return xal_let_ok(
      (tr(xal_mod_rw_sym(al_head(s), nullptr, nullptr, env)))(),
      al_cons(true, al_cons(tr, al_tail(s)))
    );
  } else if (al_is_sym(s) && (!al_is_null(s))) {
    return xal_mod_rw_sym(s, nullptr, nullptr, env);
  } else {
    return al_cons(nullptr, "Trait error: malformed supertrait reference");
  }
}

/// Resolves every supertrait of a `:super ((Eq a) (Show a))` list.
[[nodiscard]] AlVal xal_mod_rw_super_many(auto ss, auto env, auto acc) {
  if (al_is_null(ss)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xal_let_ok(
      (sr(xal_mod_rw_super_one(al_head(ss), env)))(),
      xal_mod_rw_super_many(al_tail(ss), env, al_cons(sr, acc))
    );
  }
}

/// Resolves a `:super` argument, accepting one supertrait application or a list of them.
[[nodiscard]] AlVal xal_mod_rw_super_list(auto ss, auto env) {
  if (al_is_pair(ss) &&
    al_truthy(xal_proper_list_p(ss)) &&
    al_is_sym(al_head(ss)) &&
    (!al_is_null(al_head(ss)))) {
    return xal_mod_rw_super_one(ss, env);
  } else if (al_is_pair(ss) && al_truthy(xal_proper_list_p(ss))) {
    return xal_mod_rw_super_many(ss, env, nullptr);
  } else {
    return al_cons(nullptr, "Trait error: malformed :super supertrait list");
  }
}

/// Rejects a trait or trait-method name that another name already owns in this scope: the flattener rewrites
/// call sites by name, so a trait method shadowed by an unqualified import would be silently uncallable.
[[nodiscard]] AlVal xal_mod_check_trait_name(auto nm, auto curmod, auto env, auto what) {
  const auto want = xal_mod_qual_name(nm, curmod);
  return xal_let_ok(
    (got(xal_mod_rw_sym(nm, nullptr, nullptr, env)))(),
    al_if(al_eq(got, want), [&]() { return al_cons(true, want); }, [&]() { return al_cons(nullptr, al_cat("Trait error: ", what, " ", al_string_downcase(al_str(nm)), " collides with the imported name ", al_string_downcase(al_str(got)))); })
  );
}

/// Rewrites one bodyless trait method spec, qualifying its name and rewriting its types and contracts.
[[nodiscard]] AlVal xal_mod_rw_trait_spec(auto m, auto curmod, auto env2) {
  if (!(al_is_pair(m) &&
    al_truthy(xal_proper_list_p(m)) &&
    (xal_proper_list_len(m) >= int64_t{4}) &&
    al_is_sym(al_head(m)) &&
    (!al_is_null(al_head(m))) &&
    al_eq(al_nth(int64_t{2}, m), al_sym("->")))) {
    return al_cons(nullptr, "Trait error: malformed method spec in a module trait");
  } else {
    return xal_let_ok(
      (_n(xal_mod_check_no_slash_sym(al_head(m), "trait method")))(nnm(xal_mod_check_trait_name(al_head(m), curmod, env2, "trait method")), pr(xal_mod_rw_params(al_head(al_tail(m)), nullptr, env2))),
      [&]() -> AlVal {
        const auto lex0 = al_tail(pr);
        const auto tail0 = al_tail(al_tail(al_tail(al_tail(m))));
        const auto has_cap = al_and(
          al_is_pair(tail0),
          [&]() -> AlVal {
            return al_or(
              xal_sym_bang_p(al_head(tail0)),
              [&]() -> AlVal {
                return al_and(
                  al_is_pair(al_head(tail0)),
                  [&]() -> AlVal {
                    return xal_sym_bang_p(al_head(al_head(tail0)));
                  }
                );
              }
            );
          }
        );
        const auto tail1 = al_if(al_truthy(has_cap), [&]() { return al_tail(tail0); }, [&]() { return tail0; });
        return xal_let_ok(
          (rr(xal_mod_rw_ret_sig(al_nth(int64_t{3}, m), lex0, env2)))(cr(xal_mod_rw_contracts_body(tail1, lex0, env2, nullptr))),
          [&]() -> AlVal {
            const auto tail2 = al_if(al_truthy(has_cap), [&]() { return al_cons(al_head(tail0), cr); }, [&]() { return cr; });
            return al_cons(true, al_cons(nnm, al_cons(al_head(pr), al_cons(al_sym("->"), al_cons(rr, tail2)))));
          }()
        );
      }()
    );
  }
}

/// Rewrites a trait body: `:super` options, associated types, bodyless method specs and default-method `def` forms.
[[nodiscard]] AlVal xal_mod_rw_trait_body(auto xs, auto curmod, auto env2, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(xs)) {
    return al_cons(nullptr, "Trait error: malformed trait body");
  } else if (al_truthy(xal_mod_super_kw_p(al_head(xs)))) {
    if (!al_is_pair(al_tail(xs))) {
      return al_cons(nullptr, "Trait error: :super needs a supertrait list");
    } else {
      return xal_let_ok(
        (sr(xal_mod_rw_super_list(al_head(al_tail(xs)), env2)))(),
        xal_mod_rw_trait_body(
          al_tail(al_tail(xs)),
          curmod,
          env2,
          al_cons(sr, al_cons(al_head(xs), acc))
        )
      );
    }
  } else if (al_truthy(xal_mod_assoc_entry_p(al_head(xs)))) {
    return xal_let_ok(
      (ar(xal_mod_rw_assoc_decl(al_head(xs), curmod, env2)))(),
      xal_mod_rw_trait_body(al_tail(xs), curmod, env2, al_cons(ar, acc))
    );
  } else if (al_is_pair(al_head(xs)) &&
    al_truthy(xal_proper_list_p(al_head(xs))) &&
    al_is_sym(al_head(al_head(xs))) &&
    (!al_is_null(al_head(al_head(xs)))) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_string_downcase(al_str(al_head(al_head(xs))));
      return (al_equal(h, "def") || al_equal(h, "defun"));
    }())) {
    return xal_let_ok(
      hr(xal_parse_defun_header_checked(al_head(al_tail(al_head(xs)))))(_c(xal_mod_check_trait_name(al_at_c<0>(hr), curmod, env2, "trait default method")), dr(xal_mod_rw_def_form(al_head(xs), env2))),
      xal_mod_rw_trait_body(al_tail(xs), curmod, env2, al_cons(dr, acc))
    );
  } else {
    return xal_let_ok(
      (mr(xal_mod_rw_trait_spec(al_head(xs), curmod, env2)))(),
      xal_mod_rw_trait_body(al_tail(xs), curmod, env2, al_cons(mr, acc))
    );
  }
}

/// True when every entry of a trait header's parameter list is a non-nil symbol; distinctness, keywords and
/// reserved spellings are still checked by the trait passes after flattening, as for a top-level trait.
[[nodiscard]] AlVal xal_mod_tyvar_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (!(al_is_pair(xs) &&
    al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    (!(al_eq(al_head(xs), true))))) {
    return nullptr;
  } else {
    return xal_mod_tyvar_list_p(al_tail(xs));
  }
}

/// A Wave-T15 associated type entry `(:type Name ...)` of a trait or impl body.
[[nodiscard]] AlVal xal_mod_assoc_entry_p(auto e) {
  return (al_is_pair(e) &&
    al_is_sym(al_head(e)) &&
    (!al_is_null(al_head(e))) &&
    al_equal(al_string_downcase(al_str(al_head(e))), ":type"));
}

/// Records every associated type a module trait declares in the module typmap with the trait's arity, as the
/// compiler's module scan does, so `Elem` and `(Elem c)` resolve to `m/elem` in the module's type scope.
[[nodiscard]] AlVal xal_mod_assoc_typmap(auto xs, auto n, auto typmap) {
  if (!al_is_pair(xs)) {
    return typmap;
  } else if (al_truthy(xal_mod_assoc_entry_p(al_head(xs))) &&
    al_is_pair(al_tail(al_head(xs))) &&
    al_is_sym(al_head(al_tail(al_head(xs)))) &&
    (!al_is_null(al_head(al_tail(al_head(xs)))))) {
    return xal_mod_assoc_typmap(
      al_tail(xs),
      n,
      al_put(typmap, al_string_downcase(al_str(al_head(al_tail(al_head(xs))))), n)
    );
  } else {
    return xal_mod_assoc_typmap(al_tail(xs), n, typmap);
  }
}

/// Rewrites a trait's `(:type Name Bound ...)` declaration: the name becomes the member `m/name` (the spelling
/// the module's type scope resolves it to) and each bound resolves as a trait name.
[[nodiscard]] AlVal xal_mod_rw_assoc_decl(auto e, auto curmod, auto env) {
  if (!(al_truthy(xal_proper_list_p(e)) && al_is_pair(al_tail(e)))) {
    return al_cons(nullptr, "Trait error: malformed associated type declaration, expected (:type Name Bound ...)");
  } else {
    return xal_let_ok(
      (_n(xal_mod_check_no_slash_sym(al_head(al_tail(e)), "associated type")))(bs(xal_mod_rw_super_many(al_tail(al_tail(e)), env, nullptr))),
      al_cons(true, al_cons(al_head(e), al_cons(xal_mod_qual_name(al_head(al_tail(e)), curmod), bs)))
    );
  }
}

/// Rewrites an impl's `(:type Name T)` binding: the name resolves through the module's type scope and imports
/// to the trait's `m/name` member (an unresolvable one stays bare and the trait pass refuses it), `T` as a type.
[[nodiscard]] AlVal xal_mod_rw_assoc_bind(auto e, auto env, auto tpset) {
  if (!(al_truthy(xal_proper_list_p(e)) &&
    (xal_proper_list_len(e) == int64_t{3}) &&
    al_is_sym(al_head(al_tail(e))) &&
    (!al_is_null(al_head(al_tail(e)))))) {
    return al_cons(nullptr, "Trait error: malformed associated type binding, expected (:type Name T)");
  } else {
    return xal_let_ok(
      (nr(xal_mod_rw_sym(al_head(al_tail(e)), nullptr, true, env)))(tr(xal_mod_rw_type(al_nth(int64_t{2}, e), tpset, env))),
      al_cons(true, al_list(al_head(e), nr, tr))
    );
  }
}

/// Flattens one `(trait (Ord a ...) ...)` declaration, qualifying the trait and all of its method and associated
/// type names. A Wave-T15 trait may take several type parameters; all of them stay unqualified in its members.
[[nodiscard]] AlVal xal_mod_rw_trait_form(auto f, auto env) {
  const auto curmod = al_at_c<0>(env);
  const auto hdr = al_if((al_truthy(xal_proper_list_p(f)) && al_is_pair(al_tail(f))), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  if (!(al_is_pair(hdr) &&
    al_truthy(xal_proper_list_p(hdr)) &&
    (xal_proper_list_len(hdr) >= int64_t{2}) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    (!(al_eq(al_head(hdr), true))) &&
    al_truthy(xal_mod_tyvar_list_p(al_tail(hdr))))) {
    return al_cons(nullptr, "Trait error: malformed trait header, expected (TraitName tyvar ...)");
  } else {
    return xal_let_ok(
      (_n(xal_mod_check_no_slash_sym(al_head(hdr), "trait name")))(ntn(xal_mod_check_trait_name(al_head(hdr), curmod, env, "trait"))),
      [&]() -> AlVal {
        const auto tvs = al_tail(hdr);
        const auto tpset = xal_mod_str_list_to_map(tvs, AlMap{});
        const auto env2 = xal_mod_env_with_tpset(env, tpset);
        const auto nhdr = al_cons(ntn, tvs);
        return xal_let_ok(
          (mr(xal_mod_rw_trait_body(al_tail(al_tail(f)), curmod, env2, nullptr)))(),
          al_cons(true, al_cons(al_head(f), al_cons(nhdr, mr)))
        );
      }()
    );
  }
}

/// Rewrites one impl member `def`, renaming it to the trait method it implements (resolved through imports).
[[nodiscard]] AlVal xal_mod_rw_impl_member(auto f, auto env, auto tpfx) {
  if (!(al_is_pair(f) &&
    al_truthy(xal_proper_list_p(f)) &&
    (xal_proper_list_len(f) >= int64_t{4}) &&
    al_is_sym(al_head(f)) &&
    (!al_is_null(al_head(f))))) {
    return al_cons(nullptr, "Trait error: an impl member must be a (def name params -> type body) form");
  } else {
    const auto hn = al_string_downcase(al_str(al_head(f)));
    if (!(al_equal(hn, "def") || al_equal(hn, "defun"))) {
      return al_cons(nullptr, al_cat("Trait error: unsupported form (", hn, ") inside an impl block"));
    } else {
      return xal_let_ok(
        hr(xal_parse_defun_header_checked(al_head(al_tail(f))))(mn(xal_mod_check_no_slash_sym(al_at_c<0>(hr), "impl member")), dr(xal_mod_rw_def_form(f, env))),
        al_cons(true, al_cons(al_head(dr), al_cons(xal_sym_perm(al_cat(tpfx, mn)), al_tail(al_tail(dr)))))
      );
    }
  }
}

/// Rewrites every member of an impl block in source order under the trait's own module prefix; an associated
/// type binding resolves its name in the type scope instead.
[[nodiscard]] AlVal xal_mod_rw_impl_members(auto ms, auto env, auto tpfx, auto acc) {
  if (al_is_null(ms)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xal_let_ok(
      (mr(al_if(al_truthy(xal_mod_assoc_entry_p(al_head(ms))), [&]() { return xal_mod_rw_assoc_bind(al_head(ms), env, al_at_c<7>(env)); }, [&]() { return xal_mod_rw_impl_member(al_head(ms), env, tpfx); })))(),
      xal_mod_rw_impl_members(al_tail(ms), env, tpfx, al_cons(mr, acc))
    );
  }
}

/// Module prefix (`m/` or the empty string) of a resolved trait symbol, the prefix its methods carry.
[[nodiscard]] AlVal xal_mod_trait_prefix(auto tr) {
  return al_head(xal_mod_split_prefix(tr));
}

/// Rewrites an `(Ord T ...)` impl head: the trait name through import visibility, every type (one per
/// Wave-T15 trait parameter) as a type expression.
[[nodiscard]] AlVal xal_mod_rw_impl_head(auto hdr, auto env, auto tpset) {
  if (!(al_is_pair(hdr) &&
    al_truthy(xal_proper_list_p(hdr)) &&
    (xal_proper_list_len(hdr) >= int64_t{2}) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    (!(al_eq(al_head(hdr), true))))) {
    return al_cons(nullptr, "Trait error: malformed impl header, expected (TraitName ConcreteType ...)");
  } else {
    return xal_let_ok(
      (tr(xal_mod_rw_sym(al_head(hdr), nullptr, nullptr, env)))(tys(xal_mod_rw_type_all(al_tail(hdr), tpset, env, nullptr))),
      al_cons(true, al_cons(tr, tys))
    );
  }
}

/// Rewrites every type of a list as a type expression.
[[nodiscard]] AlVal xal_mod_rw_type_all(auto ts, auto tpset, auto env, auto acc) {
  if (al_is_null(ts)) {
    return al_cons(true, al_reverse(acc));
  } else {
    return xal_let_ok(
      (r(xal_mod_rw_type(al_head(ts), tpset, env)))(),
      xal_mod_rw_type_all(al_tail(ts), tpset, env, al_cons(r, acc))
    );
  }
}

/// Collects the type variables of a parameterized impl's `((a Ord) b !e :where ...)` parameter list.
[[nodiscard]] AlVal xal_mod_impl_cstr_tvs(auto cs, auto acc) {
  if (!al_is_pair(cs)) {
    return acc;
  } else if (al_eq(al_head(cs), al_sym(":where"))) {
    return acc;
  } else {
    return xal_mod_impl_cstr_tvs(
      al_tail(cs),
      [&]() -> AlVal {
        if (al_is_pair(al_head(cs)) && al_is_sym(al_head(al_head(cs)))) {
          return al_put(acc, al_string_downcase(al_str(al_head(al_head(cs)))), true);
        } else if (al_is_sym(al_head(cs)) &&
          (!al_is_null(al_head(cs))) &&
          (!al_truthy(xal_sym_bang_p(al_head(cs))))) {
          return al_put(acc, al_string_downcase(al_str(al_head(cs))), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Resolves the trait names inside a parameterized impl's parameter list `((a Ord) b !e :where ...)`.
[[nodiscard]] AlVal xal_mod_rw_impl_cstrs(auto cs, auto env, auto acc) {
  if (al_is_null(cs)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(cs)) {
    return al_cons(nullptr, "Trait error: malformed impl constraint list");
  } else if (al_eq(al_head(cs), al_sym(":where"))) {
    return xal_let_ok(
      (wr(xal_mod_rw_where_cons(al_tail(cs), env, nullptr)))(),
      al_cons(true, xal_mod_rev_onto(acc, al_cons(al_head(cs), wr)))
    );
  } else if (al_is_sym(al_head(cs)) && (!al_is_null(al_head(cs))) && (!(al_eq(al_head(cs), true)))) {
    return xal_mod_rw_impl_cstrs(al_tail(cs), env, al_cons(al_head(cs), acc));
  } else if (!(al_is_pair(al_head(cs)) &&
    al_truthy(xal_proper_list_p(al_head(cs))) &&
    (xal_proper_list_len(al_head(cs)) >= int64_t{2}))) {
    return al_cons(nullptr, "Trait error: malformed impl constraint, expected (tyvar Trait ...)");
  } else {
    return xal_let_ok(
      (br(xal_mod_rw_super_many(al_tail(al_head(cs)), env, nullptr)))(),
      xal_mod_rw_impl_cstrs(al_tail(cs), env, al_cons(al_cons(al_head(al_head(cs)), br), acc))
    );
  }
}

/// Flattens one `(impl ...)` block, plain or parameterized, qualifying its trait, types and member names.
[[nodiscard]] AlVal xal_mod_rw_impl_form(auto f, auto env) {
  if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) >= int64_t{2}))) {
    return al_cons(nullptr, "Trait error: malformed impl block");
  } else {
    const auto a1 = al_head(al_tail(f));
    if (al_truthy(xal_t15_pimpl_p(f))) {
      if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) >= int64_t{3}))) {
        return al_cons(nullptr, "Trait error: a parameterized impl needs a trait head after its constraints");
      } else {
        const auto tpset = xal_mod_impl_cstr_tvs(a1, AlMap{});
        const auto env2 = xal_mod_env_with_tpset(env, tpset);
        return xal_let_ok(
          (cr(xal_mod_rw_impl_cstrs(a1, env2, nullptr)))(hr(xal_mod_rw_impl_head(al_nth(int64_t{2}, f), env2, tpset))),
          xal_let_ok(
            (mr(
              xal_mod_rw_impl_members(
                al_tail(al_tail(al_tail(f))),
                env2,
                xal_mod_trait_prefix(al_head(hr)),
                nullptr
              )
            ))(),
            al_cons(true, al_cons(al_head(f), al_cons(cr, al_cons(hr, mr))))
          )
        );
      }
    } else {
      return xal_let_ok(
        (hr(xal_mod_rw_impl_head(a1, env, AlMap{})))(),
        xal_let_ok(
          (mr(
            xal_mod_rw_impl_members(
              al_tail(al_tail(f)),
              env,
              xal_mod_trait_prefix(al_head(hr)),
              nullptr
            )
          ))(),
          al_cons(true, al_cons(al_head(f), al_cons(hr, mr)))
        )
      );
    }
  }
}

/// Rewrites the type-parameter list of a module-scoped constrained generic, resolving every trait name through
/// import visibility; `!e` effect binders are carried through unchanged. In a Wave-T15 `:where` header (`wm`) a
/// bare type variable is allowed before `:where` and the constraint tail is rewritten by `xal-mod-rw-where-cons`.
[[nodiscard]] AlVal xal_mod_rw_gen_hdr(auto xs, auto env, auto wm, auto acc) {
  if (al_is_null(xs)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(xs)) {
    return al_cons(nullptr, "Trait error: malformed constrained generic header");
  } else if (al_truthy(wm) && al_eq(al_head(xs), al_sym(":where"))) {
    return xal_let_ok(
      (wr(xal_mod_rw_where_cons(al_tail(xs), env, nullptr)))(),
      al_cons(true, xal_mod_rev_onto(acc, al_cons(al_head(xs), wr)))
    );
  } else if (al_truthy(xal_sym_bang_p(al_head(xs)))) {
    return xal_mod_rw_gen_hdr(al_tail(xs), env, wm, al_cons(al_head(xs), acc));
  } else if (al_truthy(wm) && al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))) {
    return xal_mod_rw_gen_hdr(al_tail(xs), env, wm, al_cons(al_head(xs), acc));
  } else if (!(al_is_pair(al_head(xs)) &&
    al_truthy(xal_proper_list_p(al_head(xs))) &&
    (xal_proper_list_len(al_head(xs)) >= int64_t{2}) &&
    al_is_sym(al_head(al_head(xs))))) {
    return al_cons(nullptr, "Trait error: every type parameter of a constrained generic must be a (tyvar Trait ...) constraint");
  } else {
    return xal_let_ok(
      (br(xal_mod_rw_super_many(al_tail(al_head(xs)), env, nullptr)))(),
      xal_mod_rw_gen_hdr(
        al_tail(xs),
        env,
        wm,
        al_cons(al_cons(al_head(al_head(xs)), br), acc)
      )
    );
  }
}

/// Prepends the reverse of `acc` onto `tail`.
[[nodiscard]] AlVal xal_mod_rev_onto(auto acc, auto tail) {
  if (al_is_null(acc)) {
    return tail;
  } else {
    return xal_mod_rev_onto(al_tail(acc), al_cons(al_head(acc), tail));
  }
}

/// Rewrites the constraints of a Wave-T15 `:where` tail exactly as the compiler's module pass does: each trait
/// name resolves through import visibility, and every type argument and both sides of an `(= (m/Elem c) T)`
/// equality are rewritten as types with the header's type variables (in `env`'s type-parameter set) kept.
[[nodiscard]] AlVal xal_mod_rw_where_cons(auto cs, auto env, auto acc) {
  if (al_is_null(cs)) {
    return al_cons(true, al_reverse(acc));
  } else if (!al_is_pair(cs)) {
    return al_cons(nullptr, "Trait error: malformed :where constraint list");
  } else {
    const auto c = al_head(cs);
    if (al_is_pair(c) && al_truthy(xal_proper_list_p(c)) && al_eq(al_head(c), al_sym("="))) {
      return xal_let_ok(
        (r(xal_mod_rw_type_all(al_tail(c), al_at_c<7>(env), env, nullptr)))(),
        xal_mod_rw_where_cons(al_tail(cs), env, al_cons(al_cons(al_head(c), r), acc))
      );
    } else if (al_is_pair(c) &&
      al_truthy(xal_proper_list_p(c)) &&
      al_is_sym(al_head(c)) &&
      (!al_is_null(al_head(c))) &&
      (!(al_eq(al_head(c), true)))) {
      return xal_let_ok(
        (tn(xal_mod_rw_sym(al_head(c), nullptr, nullptr, env)))(r(xal_mod_rw_type_all(al_tail(c), al_at_c<7>(env), env, nullptr))),
        xal_mod_rw_where_cons(al_tail(cs), env, al_cons(al_cons(tn, r), acc))
      );
    } else {
      return xal_mod_rw_where_cons(al_tail(cs), env, al_cons(c, acc));
    }
  }
}

/// Collects the type variables bound by a constrained generic header (bare or `(tyvar Trait ...)`, up to a
/// `:where` tail) so its parameter types and constraints resolve locally.
[[nodiscard]] AlVal xal_mod_gen_tvs(auto xs, auto acc) {
  if (!al_is_pair(xs)) {
    return acc;
  } else if (al_eq(al_head(xs), al_sym(":where"))) {
    return acc;
  } else if (al_is_pair(al_head(xs)) && al_is_sym(al_head(al_head(xs)))) {
    return xal_mod_gen_tvs(
      al_tail(xs),
      al_put(acc, al_string_downcase(al_str(al_head(al_head(xs)))), true)
    );
  } else if (al_is_sym(al_head(xs)) &&
    (!al_is_null(al_head(xs))) &&
    (!al_truthy(xal_sym_bang_p(al_head(xs))))) {
    return xal_mod_gen_tvs(al_tail(xs), al_put(acc, al_string_downcase(al_str(al_head(xs))), true));
  } else {
    return xal_mod_gen_tvs(al_tail(xs), acc);
  }
}

/// Flattens a module-scoped constrained generic `(def (f (a Ord)) ...)` or Wave-T15 `(def (f a b :where ...) ...)`:
/// the function name is qualified and every trait bound and constraint is resolved, so the trait passes see an
/// ordinary top-level generic over `m/ord`.
[[nodiscard]] AlVal xal_mod_rw_generic_def(auto f, auto env) {
  const auto curmod = al_at_c<0>(env);
  const auto hdr = al_head(al_tail(f));
  const auto fnm = al_head(hdr);
  const auto wm = xal_mod_where_def_p(f);
  const auto env2 = xal_mod_env_with_tpset(env, xal_mod_gen_tvs(al_tail(hdr), AlMap{}));
  return xal_let_ok(
    (_n(xal_mod_check_no_slash_sym(fnm, "constrained generic")))(nf(xal_mod_check_trait_name(fnm, curmod, env, "constrained generic")), cr(xal_mod_rw_gen_hdr(al_tail(hdr), env2, wm, nullptr))),
    xal_let_ok(
      (pr(xal_mod_rw_params(al_nth(int64_t{2}, f), nullptr, env2)))(),
      [&]() -> AlVal {
        const auto lex0 = al_tail(pr);
        const auto sig = xal_mod_split_defun_sig(al_tail(al_tail(al_tail(f))));
        const auto hasret = al_at_c<0>(sig);
        return xal_let_ok(
          (rr(al_if(al_truthy(hasret), [&]() { return xal_mod_rw_ret_sig(al_at_c<1>(sig), lex0, env2); }, [&]() { return al_cons(true, nullptr); })))(br(xal_mod_rw_contracts_body(al_at_c<4>(sig), lex0, env2, nullptr))),
          [&]() -> AlVal {
            const auto withcap = al_if(al_truthy(al_at_c<2>(sig)), [&]() { return al_cons(al_at_c<3>(sig), br); }, [&]() { return br; });
            const auto nrest = al_if(al_truthy(hasret), [&]() { return al_cons(al_sym("->"), al_cons(rr, withcap)); }, [&]() { return withcap; });
            return al_cons(true, al_cons(al_head(f), al_cons(al_cons(nf, cr), al_cons(al_head(pr), nrest))));
          }()
        );
      }()
    )
  );
}

/// True for a `def` whose generic header carries a Wave-T15 `:where` constraint tail.
[[nodiscard]] AlVal xal_mod_where_def_p(auto f) {
  return al_and(
    xal_proper_list_p(f),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(f)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_head(al_tail(f))),
            [&]() -> AlVal {
              return al_and(
                xal_proper_list_p(al_head(al_tail(f))),
                [&]() -> AlVal {
                  return (al_is_sym(al_head(al_head(al_tail(f)))) &&
                    (!al_is_null(al_head(al_head(al_tail(f))))) &&
                    (!(al_is_null(al_member(al_sym(":where"), al_tail(al_head(al_tail(f))))))));
                }
              );
            }
          );
        }
      );
    }
  );
}

/// True for a `def` whose header carries a `(tyvar Trait ...)` trait constraint.
[[nodiscard]] AlVal xal_mod_constrained_def_p(auto f) {
  return al_and(
    xal_proper_list_p(f),
    [&]() -> AlVal {
      return al_and(
        al_is_pair(al_tail(f)),
        [&]() -> AlVal {
          return al_and(
            al_is_pair(al_head(al_tail(f))),
            [&]() -> AlVal {
              return al_and(
                xal_proper_list_p(al_head(al_tail(f))),
                [&]() -> AlVal {
                  return al_and(
                    al_is_sym(al_head(al_head(al_tail(f)))),
                    [&]() -> AlVal {
                      return al_and(
                        (!al_is_null(al_head(al_head(al_tail(f))))),
                        [&]() -> AlVal {
                          return xal_t9c_has_constraint_p(al_tail(al_head(al_tail(f))));
                        }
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

/// Flattens `(module ...)` blocks and `(import ...)` forms into qualified top-level forms matching compiler semantics.
[[nodiscard]] AlVal xal_mod_rw_top_list(auto forms, auto env, auto stk, auto acc) {
  if (al_is_null(forms)) {
    if (al_is_null(stk)) {
      return al_cons(true, al_reverse(acc));
    } else {
      const auto top = al_head(stk);
      return xal_mod_rw_top_list(al_tail(top), al_head(top), al_tail(stk), acc);
    }
  } else {
    const auto f = al_head(forms);
    const auto curmod = al_at_c<0>(env);
    if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
      const auto hn = al_string_downcase(al_str(al_head(f)));
      if (al_equal(hn, "module")) {
        const auto mname = al_string_downcase(al_str(al_head(al_tail(f))));
        const auto mrec = al_get(al_at_c<6>(env), mname);
        const auto menv = std::vector<AlVal>{
          mname,
          al_at_c<1>(mrec),
          al_at_c<2>(mrec),
          al_at_c<3>(mrec),
          AlMap{},
          AlMap{},
          al_at_c<6>(env),
          nullptr,
          al_at_c<8>(env),
        };
        return xal_mod_rw_top_list(
          al_tail(al_tail(f)),
          menv,
          al_cons(al_cons(env, al_tail(forms)), stk),
          acc
        );
      } else if (al_equal(hn, "import")) {
        return xal_let_ok(
          (ir(
            xal_mod_process_import(
              f,
              curmod,
              al_at_c<1>(env),
              al_at_c<4>(env),
              al_at_c<5>(env),
              al_at_c<6>(env)
            )
          ))(),
          [&]() -> AlVal {
            const auto nenv = std::vector<AlVal>{
              curmod,
              al_at_c<1>(env),
              al_at_c<2>(env),
              al_at_c<3>(env),
              al_head(ir),
              al_tail(ir),
              al_at_c<6>(env),
              nullptr,
              al_at_c<8>(env),
            };
            return xal_mod_rw_top_list(al_tail(forms), nenv, stk, acc);
          }()
        );
      } else if (al_equal(hn, "export")) {
        if (al_is_null(curmod)) {
          return xal_mod_rw_top_list(al_tail(forms), env, stk, al_cons(f, acc));
        } else {
          return xal_mod_rw_top_list(al_tail(forms), env, stk, acc);
        }
      } else if (al_equal(hn, "type")) {
        if (!(al_truthy(xal_proper_list_p(f)) && (xal_proper_list_len(f) == int64_t{3}))) {
          return al_cons(nullptr, "Type error: malformed type alias");
        } else {
          return xal_let_ok(
            hr(xal_parse_type_alias_header_checked(al_head(al_tail(f))))(),
            [&]() -> AlVal {
              const auto tpset = xal_mod_str_list_to_map(al_at_c<2>(hr), AlMap{});
              const auto nhdr = xal_mod_rw_top_hdr(al_head(al_tail(f)), curmod);
              return xal_let_ok(
                (tr(xal_mod_rw_type(al_nth(int64_t{2}, f), tpset, env)))(),
                xal_mod_rw_top_list(
                  al_tail(forms),
                  env,
                  stk,
                  al_cons(al_list(al_sym("type"), nhdr, tr), acc)
                )
              );
            }()
          );
        }
      } else if (al_equal(hn, "def") ||
        al_equal(hn, "def-") ||
        al_equal(hn, "defun") ||
        al_equal(hn, "defun-local")) {
        if (al_truthy(xal_mod_where_def_p(f)) || al_truthy(xal_mod_constrained_def_p(f))) {
          return xal_let_ok(
            (gr(xal_mod_rw_generic_def(f, env)))(),
            xal_mod_rw_top_list(al_tail(forms), env, stk, al_cons(gr, acc))
          );
        } else {
          return xal_let_ok(
            (dr(xal_mod_rw_def_form(f, env)))(),
            xal_mod_rw_top_list(al_tail(forms), env, stk, al_cons(dr, acc))
          );
        }
      } else if (al_equal(hn, "law") || al_equal(hn, "bidi-law") || al_equal(hn, "verify-theorem")) {
        return xal_let_ok(
          (lr(xal_mod_rw_law_form(f, env)))(),
          xal_mod_rw_top_list(al_tail(forms), env, stk, al_cons(lr, acc))
        );
      } else if (al_equal(hn, "trait")) {
        return xal_let_ok(
          (tr(xal_mod_rw_trait_form(f, env)))(),
          xal_mod_rw_top_list(al_tail(forms), env, stk, al_cons(tr, acc))
        );
      } else if (al_equal(hn, "impl")) {
        return xal_let_ok(
          (ir(xal_mod_rw_impl_form(f, env)))(),
          xal_mod_rw_top_list(al_tail(forms), env, stk, al_cons(ir, acc))
        );
      } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
        const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return xal_parse_type_header(al_head(al_tail(f))); }, [&]() { return nullptr; });
        if (al_is_null(hdr)) {
          return al_cons(nullptr, "Module error: invalid struct definition");
        } else {
          const auto tparams = al_at_c<2>(hdr);
          const auto tpset = xal_mod_str_list_to_map(tparams, AlMap{});
          const auto all_tm = xal_mod_all_types_env(env);
          const auto sym_tm = xal_mod_to_sym_tmap(al_map_keys(all_tm), all_tm, AlMap{});
          const auto fields = xal_defstruct_raw_fields_with(al_tail(al_tail(f)), sym_tm, tparams);
          const auto nhdr = xal_mod_rw_top_hdr(al_head(al_tail(f)), curmod);
          return xal_let_ok(
            (fr(xal_mod_rw_struct_fields(fields, tpset, env, nullptr)))(),
            xal_mod_rw_top_list(
              al_tail(forms),
              env,
              stk,
              al_cons(al_cons(al_head(f), al_cons(nhdr, fr)), acc)
            )
          );
        }
      } else if (al_equal(hn, "data")) {
        const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return xal_parse_type_header(al_head(al_tail(f))); }, [&]() { return nullptr; });
        if (al_is_null(hdr)) {
          return al_cons(nullptr, "Module error: invalid data definition");
        } else {
          const auto tpset = xal_mod_str_list_to_map(al_at_c<2>(hdr), AlMap{});
          const auto nhdr = xal_mod_rw_top_hdr(al_head(al_tail(f)), curmod);
          return xal_let_ok(
            (vr(xal_mod_rw_data_vars(al_tail(al_tail(f)), curmod, tpset, env, nullptr)))(),
            xal_mod_rw_top_list(
              al_tail(forms),
              env,
              stk,
              al_cons(al_cons(al_sym("data"), al_cons(nhdr, vr)), acc)
            )
          );
        }
      } else if (al_equal(hn, "defvar")) {
        if (!(xal_proper_list_len(f) == int64_t{3})) {
          return xal_mod_rw_top_list(al_tail(forms), env, stk, al_cons(f, acc));
        } else {
          const auto nv = al_if(al_is_null(curmod), [&]() { return al_head(al_tail(f)); }, [&]() { return al_sym(al_cat(curmod, "/", al_string_downcase(al_str(al_head(al_tail(f)))))); });
          return xal_let_ok(
            (rr(xal_mod_rw_expr(al_nth(int64_t{2}, f), nullptr, env)))(),
            xal_mod_rw_top_list(al_tail(forms), env, stk, al_cons(al_list(al_head(f), nv, rr), acc))
          );
        }
      } else {
        return xal_let_ok(
          (er(xal_mod_rw_expr(f, nullptr, env)))(),
          xal_mod_rw_top_list(al_tail(forms), env, stk, al_cons(er, acc))
        );
      }
    } else {
      return xal_let_ok(
        (er(xal_mod_rw_expr(f, nullptr, env)))(),
        xal_mod_rw_top_list(al_tail(forms), env, stk, al_cons(er, acc))
      );
    }
  }
}

/// Top-level module flattener: collects modules, checks import cycles, validates exports, and rewrites all forms.
[[nodiscard]] AlVal xal_expand_modules(auto forms) {
  if (!al_truthy(xal_mod_has_forms_p(forms))) {
    return al_cons(true, forms);
  } else {
    const auto top_sym_tmap = xal_mod_collect_body_tnames(forms, AlMap{});
    return xal_let_ok(
      (col(xal_mod_collect_loop(forms, top_sym_tmap, AlMap{}, nullptr, AlMap{}, AlMap{}, AlMap{})))(_cyc(xal_mod_check_cycles(al_at_c<1>(col), al_at_c<0>(col)))),
      [&]() -> AlVal {
        const auto env0 = std::vector<AlVal>{
          nullptr,
          al_at_c<2>(col),
          al_at_c<3>(col),
          al_at_c<4>(col),
          AlMap{},
          AlMap{},
          al_at_c<0>(col),
          nullptr,
          al_at_c<3>(col),
        };
        return xal_mod_rw_top_list(forms, env0, nullptr, nullptr);
      }()
    );
  }
}

/// True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows.
[[nodiscard]] bool xal_t18c_lean_bor_head_p(auto s) {
  return (al_is_str(s) &&
    (al_equal(s, "&vec") ||
      al_equal(s, "&map") ||
      al_equal(s, "&record") ||
      al_equal(s, "&strbuf") ||
      al_equal(s, "&i64-vec") ||
      al_equal(s, "&f64-vec") ||
      al_equal(s, "&f32-vec") ||
      al_equal(s, "&i32-vec") ||
      al_equal(s, "&u8-vec")));
}

/// The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged.
[[nodiscard]] AlVal xal_t18c_lean_erase_type(auto ty) {
  if (al_is_sym(ty) &&
    (!al_is_null(ty)) &&
    xal_t18c_lean_bor_head_p(al_string_downcase(al_str(ty)))) {
    return al_sym(al_sub(al_str(ty), int64_t{1}, al_len(al_str(ty))));
  } else if (al_is_pair(ty) &&
    al_is_sym(al_head(ty)) &&
    (!al_is_null(al_head(ty))) &&
    xal_t18c_lean_bor_head_p(al_string_downcase(al_str(al_head(ty))))) {
    return al_cons(al_sym(al_sub(al_str(al_head(ty)), int64_t{1}, al_len(al_str(al_head(ty))))), al_tail(ty));
  } else {
    return ty;
  }
}

/// Reverses `acc` in front of an (improper) tail.
[[nodiscard]] AlVal xal_t18c_lean_rev_tail(auto acc, auto tail) {
  if (al_is_null(acc)) {
    return tail;
  } else {
    return xal_t18c_lean_rev_tail(al_tail(acc), al_cons(al_head(acc), tail));
  }
}

/// A parameter list with the top-level type of every `(name Type ...)` parameter erased.
[[nodiscard]] AlVal xal_t18c_lean_erase_params(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return xal_t18c_lean_rev_tail(acc, ps);
  } else {
    const auto p = al_head(ps);
    return xal_t18c_lean_erase_params(
      al_tail(ps),
      al_cons(al_if((al_is_pair(p) && al_is_pair(al_tail(p))), [&]() { return al_cons(al_head(p), al_cons(xal_t18c_lean_erase_type(al_head(al_tail(p))), al_tail(al_tail(p)))); }, [&]() { return p; }), acc)
    );
  }
}

/// One top-level form with borrow parameter types erased (`def` / `def-` and long forms; `module` bodies).
[[nodiscard]] AlVal xal_t18c_lean_erase_form(auto f) {
  if (!(al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    (!al_is_null(al_head(f))) &&
    al_is_pair(al_tail(f)))) {
    return f;
  } else {
    const auto h = al_string_downcase(al_str(al_head(f)));
    if ((al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local")) &&
      al_is_pair(al_tail(al_tail(f)))) {
      return al_cons(al_head(f), al_cons(al_head(al_tail(f)), al_cons(xal_t18c_lean_erase_params(al_head(al_tail(al_tail(f))), nullptr), al_tail(al_tail(al_tail(f))))));
    } else if (al_equal(h, "module")) {
      return al_cons(al_head(f), al_cons(al_head(al_tail(f)), xal_t18c_lean_erase_forms(al_tail(al_tail(f)), nullptr)));
    } else {
      return f;
    }
  }
}

/// Every top-level form with borrow parameter types erased.
[[nodiscard]] AlVal xal_t18c_lean_erase_forms(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return xal_t18c_lean_rev_tail(acc, forms);
  } else {
    return xal_t18c_lean_erase_forms(
      al_tail(forms),
      al_cons(xal_t18c_lean_erase_form(al_head(forms)), acc)
    );
  }
}

/// Self-test source using `&` borrow parameters (`bor` t) or the same program with plain base types (`bor` nil).
[[nodiscard]] std::string xal_t18c_lean_st_src(bool bor) {
  return al_cat("(def rd ((v ", (bor ? "(&vec i64)" : "(vec i64)"), ") (m ", (bor ? "(&map str i64)" : "(map str i64)"), ")) -> i64\n", "  (+ (len v) (map-get-or m \"k\" 0)))\n", "(def- tot ((v ", (bor ? "(&vec i64)" : "(vec i64)"), ") (i i64) (acc i64)) -> i64\n", "  (if (>= i (len v)) acc (tot v (+ i 1) (+ acc 1))))\n");
}

/// Wave-T18 self-check: extracting a program with `&` borrow parameters gives byte-identical Lean to the same program
/// with plain base types (the erasure is exact), and a borrow type outside a parameter fails closed.
// effects: !io
[[nodiscard]] bool xal_st_t18c_lean_erasure() {
  const auto pb = xal_parse_lisp_guarded(xal_t18c_lean_st_src(true));
  const auto pp = xal_parse_lisp_guarded(xal_t18c_lean_st_src(false));
  const auto pf = xal_parse_lisp_guarded("(struct S (a (&vec i64)))\n(def f ((s S)) -> i64 1)\n");
  const auto ok = al_and(
    al_head(pb),
    [&]() -> AlVal {
      return al_and(
        al_head(pp),
        [&]() -> AlVal {
          return al_and(
            al_head(pf),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto [ok1, r1, _d1, _l1] = xal_translate_program_roots(
                  xal_t18c_lean_erase_forms(al_tail(pb), nullptr),
                  "T18c",
                  nullptr,
                  nullptr
                );
                const auto [ok2, r2, _d2, _l2] = xal_translate_program_roots(al_tail(pp), "T18c", nullptr, nullptr);
                const auto [ok3, _r3, _d3, _l3] = xal_translate_program_roots(
                  xal_t18c_lean_erase_forms(al_tail(pf), nullptr),
                  "T18c",
                  nullptr,
                  nullptr
                );
                return al_and(
                  ok1,
                  [&]() -> AlVal {
                    return al_and(ok2, [&]() -> AlVal { return (al_equal(r1, r2) && al_is_null(ok3)); });
                  }
                );
              }();
            }
          );
        }
      );
    }
  );
  (void)(al_print(al_cat((al_truthy(ok) ? "[PASS] " : "[FAIL] "), "Wave-T18 & borrow erasure: borrow program extracts byte-identically to its base-type twin; a borrow field fails closed")));
  return al_truthy(ok);
}

