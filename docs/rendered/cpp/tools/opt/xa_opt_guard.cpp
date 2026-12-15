// [Alien pure view (cpp) | 42 fns, 0 structs | 8 effectful]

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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }

[[nodiscard]] std::pair<bool, AlVal> xao_parse_args_loop(XaoStrList args, XaoOptsMap opts);
[[nodiscard]] bool xao_str_has_slash_loop(std::string s, int64_t i);
[[nodiscard]] std::vector<AlVal> xao_mg_push_elems(auto l, std::vector<AlVal> stk);
[[nodiscard]] std::pair<bool, XaoSymSet> xao_mg_scan_toplevel(std::vector<AlVal> forms, bool strict, XaoSymSet m);

/// Print CLI usage and option descriptions for alien-opt.
// effects: !io
[[nodiscard]] AlVal xao_print_help() {
  (void)(al_print("Alien Proof-Carrying E-Graph AST Optimizer"));
  (void)(al_print(""));
  (void)(al_print("Usage: alien-opt [options]"));
  (void)(al_print("  --file <in.aln>                 Input Alien source file to optimize"));
  (void)(al_print("  --out <out.aln>                 Output optimized Alien path (default: stdout)"));
  (void)(al_print("  --lib-dir <dir>                 Module search root for (import ...) (repeatable)"));
  (void)(al_print("  --emit-lean-proof <out.lean>    Emit kernel-checkable Lean 4 optimization certificate"));
  (void)(al_print("  --laws <laws.aln>              Optional custom (law ...) / (bidi-law ...) file"));
  (void)(al_print("  --iters <N>                     Max e-graph saturation iterations (default: 4)"));
  (void)(al_print("  --node-cap <N>                  Max e-nodes per expression (default: 250)"));
  (void)(al_print("  --stats                         Print OPT stats line"));
  (void)(al_print("  --equiv-orig                    Output will be checked by alien-verify --equiv-orig: defer laws it does not model (literal map get)"));
  (void)(al_print("  --list-builtin-laws             List built-in rewrite law names (one per line)"));
  (void)(al_print("  --list-builtin-law-definitions  List exact built-in law definitions"));
  (void)(al_print("  --self-test                     Run built-in verification & parity test suite"));
  (void)(al_print("  --help, -h                      Show this help message"));
  return int64_t{0};
}

/// Serialize a compiled built-in law's patterns and guards for --list-builtin-law-definitions.
[[nodiscard]] AlVal xao_law_definition(auto law) {
  return al_list(
    xao_law_name(law),
    xao_law_bidi(law),
    xao_law_vars(law),
    xao_law_lhs(law),
    xao_law_rhs(law),
    xao_law_fwd_pure(law),
    xao_law_bwd_pure(law),
    xao_law_fwd_reqs(law),
    xao_law_bwd_reqs(law)
  );
}

/// Print each built-in rewrite law's name or full compiled definition.
// effects: !io
[[nodiscard]] AlVal xao_print_builtin_laws_loop(auto laws, auto definitions) {
  if (al_is_null(laws)) {
    return int64_t{0};
  } else {
    const auto law = al_head(laws);
    (void)(al_print(al_if(al_truthy(definitions), [&]() { return al_format_sexp(xao_law_definition(law)); }, [&]() { return al_str(xao_law_name(law)); })));
    return xao_print_builtin_laws_loop(al_tail(laws), definitions);
  }
}

/// Entrypoint for --list-builtin-laws and --list-builtin-law-definitions.
// effects: !io
[[nodiscard]] AlVal xao_list_builtin_laws(auto definitions) {
  return xao_print_builtin_laws_loop(xao_builtin_laws(), definitions);
}

/// Construct the default CLI options map (iters=4, node-cap=250, lib-dirs=nil).
[[nodiscard]] XaoOptsMap xao_default_opts() {
  return al_put(al_put(al_put(AlMap{}, "iters", int64_t{4}), "node-cap", int64_t{250}), "lib-dirs", nullptr);
}

/// Consume a required string option value during CLI argument parsing.
[[nodiscard]] std::pair<bool, AlVal> xao_take_str(std::string flag, XaoStrList rest, XaoOptsMap opts, std::string key) {
  if (al_is_null(rest)) {
    return std::pair<bool, AlVal>{nullptr, al_cat("missing value for ", flag)};
  } else {
    return xao_parse_args_loop(al_tail(rest), al_put(opts, key, al_head(rest)));
  }
}

/// Consume a repeatable --lib-dir option value, preserving CLI order after reversing on use.
[[nodiscard]] std::pair<bool, AlVal> xao_take_lib_dir(std::string flag, XaoStrList rest, XaoOptsMap opts) {
  if (al_is_null(rest)) {
    return std::pair<bool, AlVal>{nullptr, al_cat("missing value for ", flag)};
  } else {
    const auto prev = al_get(opts, "lib-dirs");
    return xao_parse_args_loop(
      al_tail(rest),
      al_put(opts, "lib-dirs", al_cons(al_head(rest), prev))
    );
  }
}

/// Consume, parse, and range-check a required non-negative integer option value (0..1000000) during CLI argument parsing.
[[nodiscard]] std::pair<bool, AlVal> xao_take_uint(std::string flag, XaoStrList rest, XaoOptsMap opts, std::string key) {
  if (al_is_null(rest)) {
    return std::pair<bool, AlVal>{nullptr, al_cat("missing integer value for ", flag)};
  } else {
    const auto val = xao_parse_uint(al_head(rest));
    if (al_is_null(val) || (val > int64_t{1000000})) {
      return std::pair<bool, AlVal>{nullptr, al_cat("invalid non-negative integer for ", flag, " (expected 0..1000000): ", al_head(rest))};
    } else {
      return xao_parse_args_loop(al_tail(rest), al_put(opts, key, val));
    }
  }
}

/// Parse alien-opt CLI flags and option arguments into an options map.
[[nodiscard]] std::pair<bool, AlVal> xao_parse_args_loop(XaoStrList args, XaoOptsMap opts) {
  if (al_is_null(args)) {
    return std::pair<bool, AlVal>{true, opts};
  } else {
    const auto a = al_head(args);
    const auto rest = al_tail(args);
    if (al_equal(a, "--help") || al_equal(a, "-h")) {
      return xao_parse_args_loop(rest, al_put(opts, "help", true));
    } else if (al_equal(a, "--file")) {
      return xao_take_str(a, rest, opts, "file");
    } else if (al_equal(a, "--out")) {
      return xao_take_str(a, rest, opts, "out");
    } else if (al_equal(a, "--lib-dir")) {
      return xao_take_lib_dir(a, rest, opts);
    } else if (al_equal(a, "--emit-lean-proof")) {
      return xao_take_str(a, rest, opts, "emit-lean-proof");
    } else if (al_equal(a, "--laws")) {
      return xao_take_str(a, rest, opts, "laws");
    } else if (al_equal(a, "--iters")) {
      return xao_take_uint(a, rest, opts, "iters");
    } else if (al_equal(a, "--node-cap")) {
      return xao_take_uint(a, rest, opts, "node-cap");
    } else if (al_equal(a, "--stats")) {
      return xao_parse_args_loop(rest, al_put(opts, "stats", true));
    } else if (al_equal(a, "--equiv-orig")) {
      return xao_parse_args_loop(rest, al_put(opts, "equiv-orig", true));
    } else if (al_equal(a, "--list-builtin-laws")) {
      return xao_parse_args_loop(rest, al_put(opts, "list-builtin-laws", true));
    } else if (al_equal(a, "--list-builtin-law-definitions")) {
      return xao_parse_args_loop(rest, al_put(opts, "list-builtin-law-definitions", true));
    } else if (al_equal(a, "--self-test-in")) {
      return xao_take_str(a, rest, opts, "self-test-in");
    } else if (al_equal(a, "--self-test")) {
      return xao_parse_args_loop(rest, al_put(opts, "self-test", true));
    } else if (al_equal(a, "--")) {
      if (al_is_null(rest)) {
        return std::pair<bool, AlVal>{true, opts};
      } else {
        return std::pair<bool, AlVal>{nullptr, al_cat("unexpected argument after --: ", al_head(rest))};
      }
    } else {
      return std::pair<bool, AlVal>{nullptr, al_cat("unknown argument: ", a)};
    }
  }
}

/// Record a macro name in unqualified, module-qualified, and alias-qualified forms for the macro-call guard.
[[nodiscard]] XaoSymSet xao_mg_add_macro(AlSym name, auto mname, auto alias, XaoSymSet m) {
  const auto m1 = al_put(m, name, true);
  const auto m2 = al_if(al_is_null(mname), [&]() { return m1; }, [&]() { return al_put(m1, al_sym(al_cat(mname, "/", al_str(name))), true); });
  if (al_is_null(alias)) {
    return m2;
  } else {
    return al_put(m2, al_sym(al_cat(alias, "/", al_str(name))), true);
  }
}

/// Collect all defmacro names defined directly or inside nested (module ...) forms.
[[nodiscard]] XaoSymSet xao_mg_collect(std::vector<AlVal> forms, auto mname, auto alias, XaoSymSet m) {
  if (al_list_empty(forms)) {
    return m;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("defmacro")) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f)))) {
      return xao_mg_collect(
        al_tail(forms),
        mname,
        alias,
        xao_mg_add_macro(al_head(al_tail(f)), mname, alias, m)
      );
    } else if (al_is_pair(f) && al_eq(al_head(f), al_sym("module")) && al_truthy(xao_proper_list_p(f))) {
      const auto subm = al_if((al_is_pair(al_tail(f)) && al_is_sym(al_head(al_tail(f)))), [&]() { return al_string_downcase(al_str(al_head(al_tail(f)))); }, [&]() { return mname; });
      const auto sub_al = al_if(((!al_is_null(mname)) && al_equal(subm, mname)), [&]() { return alias; }, [&]() { return nullptr; });
      return xao_mg_collect(
        al_tail(forms),
        mname,
        alias,
        xao_mg_collect(al_tail(al_tail(f)), subm, sub_al, m)
      );
    } else {
      return xao_mg_collect(al_tail(forms), mname, alias, m);
    }
  }
}

/// Collect defmacro names from an in-file `(module <target-mname> ...)` definition under both module and `:as` alias prefixes.
[[nodiscard]] XaoSymSet xao_mg_collect_in_file_mod(std::vector<AlVal> forms, std::string target_mname, auto alias, XaoSymSet m) {
  if (al_list_empty(forms)) {
    return m;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("module")) &&
      al_truthy(xao_proper_list_p(f)) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f)))) {
      const auto subm = al_string_downcase(al_str(al_head(al_tail(f))));
      const auto m1 = al_if(al_equal(subm, target_mname), [&]() { return xao_mg_collect(al_tail(al_tail(f)), target_mname, alias, m); }, [&]() { return xao_mg_collect_in_file_mod(al_tail(al_tail(f)), target_mname, alias, m); });
      return xao_mg_collect_in_file_mod(al_tail(forms), target_mname, alias, m1);
    } else {
      return xao_mg_collect_in_file_mod(al_tail(forms), target_mname, alias, m);
    }
  }
}

/// all (import ...) forms, recursing into (module ...) bodies
[[nodiscard]] std::vector<AlVal> xao_mg_imports(std::vector<AlVal> forms, std::vector<AlVal> acc) {
  if (al_list_empty(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("import"))) {
      return xao_mg_imports(al_tail(forms), al_cons(f, acc));
    } else if (al_is_pair(f) && al_eq(al_head(f), al_sym("module")) && al_truthy(xao_proper_list_p(f))) {
      return xao_mg_imports(al_tail(forms), xao_mg_imports(al_tail(al_tail(f)), acc));
    } else {
      return xao_mg_imports(al_tail(forms), acc);
    }
  }
}

/// Check whether an imported module name is already defined inside the current source file.
[[nodiscard]] bool xao_mg_in_file_module_p(std::vector<AlVal> forms, std::string mname) {
  if (al_list_empty(forms)) {
    return false;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("module")) &&
      al_truthy(xao_proper_list_p(f)) &&
      al_is_sym(al_head(al_tail(f)))) {
      return (al_equal(al_string_downcase(al_str(al_head(al_tail(f)))), mname) ||
        xao_mg_in_file_module_p(al_tail(al_tail(f)), mname) ||
        xao_mg_in_file_module_p(al_tail(forms), mname));
    } else {
      return xao_mg_in_file_module_p(al_tail(forms), mname);
    }
  }
}

/// Return true if a string contains a '/' separator byte.
[[nodiscard]] bool xao_str_has_slash(std::string s) {
  return xao_str_has_slash_loop(s, int64_t{0});
}

/// Byte-scan loop testing whether a string contains '/'.
[[nodiscard]] bool xao_str_has_slash_loop(std::string s, int64_t i) {
  if (i >= al_len(s)) {
    return false;
  } else if (al_at(s, i) == int64_t{47}) {
    return true;
  } else {
    return xao_str_has_slash_loop(s, al_fx_add(i, int64_t{1}));
  }
}

/// Probe candidate search roots in order for a validated module relative path, failing closed on stat I/O errors.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xao_mg_find_mod_in_roots(XaoStrList roots, std::string rel1, auto rel2) {
  if (al_is_null(roots)) {
    return nullptr;
  } else {
    const auto root = al_head(roots);
    const auto p1 = xao_path_join(root, rel1);
    const auto r1 = xao_mod_file_probe(p1);
    if (al_eq(r1, al_sym("err"))) {
      return al_sym("err");
    } else if (al_eq(r1, true)) {
      return p1;
    } else if (!al_is_null(rel2)) {
      const auto p2 = xao_path_join(root, rel2);
      const auto r2 = xao_mod_file_probe(p2);
      if (al_eq(r2, al_sym("err"))) {
        return al_sym("err");
      } else if (al_eq(r2, true)) {
        return p2;
      } else {
        return xao_mg_find_mod_in_roots(al_tail(roots), rel1, rel2);
      }
    } else {
      return xao_mg_find_mod_in_roots(al_tail(roots), rel1, rel2);
    }
  }
}

/// Locate an external module file across entry-dir and --lib-dir roots using dotted-to-path mapping.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xao_mg_find_mod_file(XaoStrList roots, std::string raw_name, std::string mname) {
  const auto rel1 = xao_mod_name_to_relpath(raw_name);
  const auto rel2 = al_if(al_equal(raw_name, mname), [&]() { return nullptr; }, [&]() { return xao_mod_name_to_relpath(mname); });
  return xao_mg_find_mod_in_roots(roots, rel1, rel2);
}

/// Collect exported type declarations from an external imported module file (wrapped or bare) into `mod-tdecls`, returning `(ok-p . updated-mod-tdecls)`.
// local
[[nodiscard]] AlVal xao_collect_ext_mod_tdecls(std::vector<AlVal> ext_forms, std::string mname, auto mod_tdecls) {
  const auto ar = xao_collect_and_validate_aliases_with(ext_forms, AlMap{}, mod_tdecls);
  if (al_is_null(al_at_c<0>(ar))) {
    return al_cons(nullptr, mod_tdecls);
  } else {
    const auto al = al_at_c<1>(ar);
    const auto mt1 = al_at_c<2>(ar);
    const auto seen = al_at_c<3>(ar);
    if (al_truthy(xao_has_top_module_p(ext_forms, mname))) {
      return al_cons(true, mt1);
    } else {
      const auto er = xao_collect_mod_body_exps(ext_forms, AlMap{}, nullptr);
      const auto exptm = xao_project_exported_tdecls_loop(
        al_map_keys(seen),
        al,
        al_head(er),
        al_tail(er),
        AlMap{}
      );
      return al_cons(true, al_put(mt1, mname, exptm));
    }
  }
}

/// Read and parse one imported module file, reusing a parse already made in this resolution (the same path is
/// imported by many modules and the result depends only on the file): returns (vec ok-p forms pcache).
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::vector<AlVal> xao_mg_read_module(std::string path, auto pcache) {
  const auto hit = al_map_get_or(pcache, path, nullptr);
  if (!al_is_null(hit)) {
    return std::vector<AlVal>{true, hit, pcache};
  } else {
    const auto rd = al_try([=]() -> AlVal {
      return al_read_file(path);
    });
    if (!(al_eq(al_at_c<0>(rd), al_sym("ok")))) {
      return std::vector<AlVal>{nullptr, nullptr, pcache};
    } else {
      const auto pr = xao_parse_program_raw(al_at_c<1>(rd));
      if (al_is_null(al_head(pr))) {
        return std::vector<AlVal>{nullptr, nullptr, pcache};
      } else {
        return std::vector<AlVal>{true, al_tail(pr), al_put(pcache, path, al_tail(pr))};
      }
    }
  }
}

/// Resolve (import ...) declarations recursively across entry-dir and --lib-dir roots, returning macros, unresolved flag, exports, leaked top shadows, external strict flag, visited paths, exported module type declarations, and the module parse cache.
// local
// effects: (!fs-ro !try)
[[nodiscard]] std::tuple<XaoSymSet, bool, XaoModExports, XaoShadowSet, bool, XaoStrSet, AlVal, AlVal> xao_mg_import_loop_t(std::vector<AlVal> imps, std::vector<AlVal> forms, XaoStrList search_roots, XaoSymSet m, bool unres, XaoModExports mod_exps, XaoShadowSet ext_top, bool ext_strict, XaoStrSet visited, auto mod_tdecls, auto pc) {
  if (al_list_empty(imps)) {
    return std::make_tuple(m, unres, mod_exps, ext_top, ext_strict, visited, mod_tdecls, pc);
  } else {
    const auto imp = al_head(imps);
    const auto raw_name = al_if((al_is_pair(al_tail(imp)) && al_is_sym(al_head(al_tail(imp)))), [&]() { return al_str(al_head(al_tail(imp))); }, [&]() { return nullptr; });
    const auto mname = al_if(al_is_null(raw_name), [&]() { return nullptr; }, [&]() { return al_string_downcase(raw_name); });
    const auto opts = al_if(((!al_is_null(raw_name)) && al_truthy(xao_proper_list_p(imp))), [&]() { return xao_parse_import_opts_strict(al_tail(al_tail(imp)), nullptr, nullptr, nullptr); }, [&]() { return std::vector<AlVal>{nullptr, nullptr, nullptr, nullptr}; });
    const auto opts_ok = al_at_c<0>(opts);
    const auto alias = al_at_c<1>(opts);
    if (al_is_null(raw_name) ||
      al_is_null(opts_ok) ||
      (!al_truthy(xao_valid_mod_name_p(raw_name)))) {
      return xao_mg_import_loop_t(
        al_tail(imps),
        forms,
        search_roots,
        m,
        true,
        mod_exps,
        ext_top,
        ext_strict,
        visited,
        mod_tdecls,
        pc
      );
    } else if (xao_mg_in_file_module_p(forms, mname)) {
      const auto m1 = xao_mg_collect_in_file_mod(forms, mname, alias, m);
      return xao_mg_import_loop_t(
        al_tail(imps),
        forms,
        search_roots,
        m1,
        unres,
        mod_exps,
        ext_top,
        ext_strict,
        visited,
        mod_tdecls,
        pc
      );
    } else {
      const auto path = xao_mg_find_mod_file(search_roots, raw_name, mname);
      if (al_is_null(path) || al_eq(path, al_sym("err"))) {
        return xao_mg_import_loop_t(
          al_tail(imps),
          forms,
          search_roots,
          m,
          true,
          mod_exps,
          ext_top,
          ext_strict,
          visited,
          mod_tdecls,
          pc
        );
      } else {
        const auto rm = xao_mg_read_module(path, pc);
        const auto pc1 = al_at_c<2>(rm);
        if (al_is_null(al_at_c<0>(rm))) {
          return xao_mg_import_loop_t(
            al_tail(imps),
            forms,
            search_roots,
            m,
            true,
            mod_exps,
            ext_top,
            ext_strict,
            visited,
            mod_tdecls,
            pc1
          );
        } else {
          const auto ext_forms = al_at_c<1>(rm);
          const auto m1 = xao_mg_collect(ext_forms, mname, alias, m);
          if (al_has(visited, path)) {
            return xao_mg_import_loop_t(
              al_tail(imps),
              forms,
              search_roots,
              m1,
              unres,
              mod_exps,
              ext_top,
              ext_strict,
              visited,
              mod_tdecls,
              pc1
            );
          } else if (al_len(visited) >= int64_t{256}) {
            return xao_mg_import_loop_t(
              al_tail(imps),
              forms,
              search_roots,
              m1,
              true,
              mod_exps,
              ext_top,
              ext_strict,
              visited,
              mod_tdecls,
              pc1
            );
          } else {
            const auto vis1 = al_put(visited, path, true);
            const auto sub_imps = xao_mg_imports(ext_forms, {});
            const auto [m2, unres2, me2, et2, es2, vis2, mt2, pc2] = xao_mg_import_loop_t(
              sub_imps,
              ext_forms,
              search_roots,
              m1,
              unres,
              mod_exps,
              ext_top,
              ext_strict,
              vis1,
              mod_tdecls,
              pc1
            );
            const auto me3 = xao_collect_ext_mod_exports(ext_forms, mname, me2);
            const auto sc_ext = xao_mg_scan_toplevel(ext_forms, al_truthy(es2), m2);
            const auto mtr = xao_collect_ext_mod_tdecls(ext_forms, mname, mt2);
            const auto es3 = al_or(al_head(sc_ext), [&]() -> AlVal { return al_is_null(al_head(mtr)); });
            const auto m3 = al_tail(sc_ext);
            const auto et_local = xao_apply_imports_in_body(ext_forms, me3, xao_collect_top_shadow(ext_forms, AlMap{}));
            const auto et3 = xao_shadow_merge_op_only(et2, et_local);
            return xao_mg_import_loop_t(
              al_tail(imps),
              forms,
              search_roots,
              m3,
              al_truthy(unres2),
              me3,
              et3,
              al_truthy(es3),
              vis2,
              al_tail(mtr),
              pc2
            );
          }
        }
      }
    }
  }
}

/// Stack-walk an expression to detect any list headed by a known macro name. Quoted data is walked too: `(quote ...)`
/// is also a case/cond/match clause or a binding named quote, and over-approximating only keeps more defs verbatim.
[[nodiscard]] bool xao_mg_walk(std::vector<AlVal> stk, AlVal macros) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto e = al_head(stk);
    if (!al_is_pair(e)) {
      return xao_mg_walk(al_tail(stk), macros);
    } else if (al_eq(al_head(e), al_sym("pack-dyn")) && al_is_pair(al_tail(e))) {
      return xao_mg_walk(xao_mg_push_elems(al_tail(al_tail(e)), al_tail(stk)), macros);
    } else if (al_is_sym(al_head(e)) && al_has(macros, al_head(e))) {
      return true;
    } else {
      return xao_mg_walk(xao_mg_push_elems(e, al_tail(stk)), macros);
    }
  }
}

/// Push proper list elements onto the macro-guard traversal stack.
[[nodiscard]] std::vector<AlVal> xao_mg_push_elems(auto l, std::vector<AlVal> stk) {
  if (al_is_pair(l)) {
    return xao_mg_push_elems(al_tail(l), al_cons(al_head(l), stk));
  } else {
    return stk;
  }
}

/// Module form shape the optimizer recurses into (shared by the optimizer, the protect pass and the restore pass).
[[nodiscard]] bool xao_opt_module_form_p(auto f) {
  return (al_is_pair(f) &&
    al_eq(al_head(f), al_sym("module")) &&
    (xao_proper_list_len(f) >= int64_t{2}) &&
    al_is_sym(al_head(al_tail(f))));
}

/// Trait declaration shape `(trait (TraitName tyvar ...) member-spec ...)` (Wave-T9C, and the Wave-T15 N-ary and
/// associated-type forms): recognized only so the form is kept verbatim and its method names shadow same-named
/// builtins. Any other `trait` form makes the guarded entry keep the whole program verbatim.
[[nodiscard]] bool xao_opt_trait_form_p(auto f) {
  return al_truthy(xao_t15_trait_form_p(f));
}

/// Concrete impl shape `(impl (TraitName T1 ... Tn) member ...)` the optimizer recurses into (shared by the optimizer,
/// defun counting, the protect pass and the restore pass); each implemented type may be any type name, builtins
/// included, or a container application such as `(list i64)`. The Wave-T15 shared rule keeps it apart from the
/// parameterized shape.
[[nodiscard]] bool xao_opt_impl_form_p(auto f) {
  return al_truthy(xao_t15_cimpl_form_p(f));
}

/// Recognize an implemented type in an impl header: a plain type name or a container application such as
/// `(list i64)` or `(pair a b)`, never an empty or non-symbol-headed form.
[[nodiscard]] bool xao_impl_type_expr_ok_p(auto ty) {
  return (al_truthy(xao_non_nil_sym_p(ty)) ||
    (al_is_pair(ty) &&
      al_truthy(xao_proper_list_p(ty)) &&
      al_is_pair(al_tail(ty)) &&
      al_truthy(xao_non_nil_sym_p(al_head(ty)))));
}

/// Parameterized impl shape `(impl (a (b Trait ...) ...) (TraitName P1 ... Pn) member ...)`: the variable list (bare
/// or trait-bounded) precedes the applied head. Recognized so its members optimize like a plain impl's while the
/// variable list and head are reprinted verbatim; the Wave-T15 shared rule keeps it apart from the concrete shape.
[[nodiscard]] bool xao_opt_param_impl_form_p(auto f) {
  return al_truthy(xao_t15_pimpl_form_p(f));
}

/// Member forms of a recognized impl block: a parameterized impl carries its constraint list and applied head type
/// before the members, a plain Wave-T9C impl only its `(Trait Type)` header.
[[nodiscard]] AlVal xao_impl_member_forms(auto f) {
  if (xao_opt_param_impl_form_p(f)) {
    return al_tail(al_tail(al_tail(f)));
  } else {
    return al_tail(al_tail(f));
  }
}

/// Defun form shape the per-defun optimizer accepts, shared by the top-level branch, impl members and defun counting.
[[nodiscard]] bool xao_opt_defun_form_p(auto f) {
  return (al_is_pair(f) &&
    al_truthy(xao_defun_head_p(al_head(f))) &&
    (xao_proper_list_len(f) >= int64_t{4}) &&
    al_truthy(xao_fn_hdr_valid_p(al_head(al_tail(f)))) &&
    al_truthy(xao_proper_list_p(al_nth(int64_t{2}, f))));
}

/// Def form the optimizer would rewrite whose tail mentions a known macro call, so it must be kept verbatim.
[[nodiscard]] bool xao_mg_guarded_def_p(auto f, AlVal macros) {
  return (al_is_pair(f) &&
    al_truthy(xao_defun_head_p(al_head(f))) &&
    (xao_proper_list_len(f) >= int64_t{4}) &&
    al_truthy(xao_fn_hdr_valid_p(al_head(al_tail(f)))) &&
    al_truthy(xao_proper_list_p(al_nth(int64_t{2}, f))) &&
    xao_mg_walk(al_tail(al_tail(al_tail(f))), macros));
}

/// Swap each guarded def for a same-header placeholder with an atom body (never rewritten, still shadows its name);
/// returns (values forms count). Nothing in-band marks it: the restore pass matches forms by position.
[[nodiscard]] std::tuple<std::vector<AlVal>, int64_t> xao_mg_protect_loop(std::vector<AlVal> forms, AlVal macros, std::vector<AlVal> acc, int64_t n) {
  if (al_list_empty(forms)) {
    return std::make_tuple(al_reverse(acc), n);
  } else {
    const auto f = al_head(forms);
    if (xao_opt_module_form_p(f)) {
      const auto [sub, n2] = xao_mg_protect_loop(al_tail(al_tail(f)), macros, {}, n);
      return xao_mg_protect_loop(
        al_tail(forms),
        macros,
        al_cons(al_cons(al_sym("module"), al_cons(al_head(al_tail(f)), sub)), acc),
        n2
      );
    } else if (xao_opt_impl_form_p(f)) {
      const auto [sub, n2] = xao_mg_protect_loop(al_tail(al_tail(f)), macros, {}, n);
      return xao_mg_protect_loop(
        al_tail(forms),
        macros,
        al_cons(al_cons(al_sym("impl"), al_cons(al_head(al_tail(f)), sub)), acc),
        n2
      );
    } else if (xao_opt_param_impl_form_p(f)) {
      const auto [sub, n2] = xao_mg_protect_loop(al_tail(al_tail(al_tail(f))), macros, {}, n);
      return xao_mg_protect_loop(
        al_tail(forms),
        macros,
        al_cons(al_cons(al_sym("impl"), al_cons(al_head(al_tail(f)), al_cons(al_nth(int64_t{2}, f), sub))), acc),
        n2
      );
    } else if (xao_mg_guarded_def_p(f, macros)) {
      return xao_mg_protect_loop(
        al_tail(forms),
        macros,
        al_cons(al_list(al_head(f), al_head(al_tail(f)), al_nth(int64_t{2}, f), nullptr), acc),
        al_fx_add(n, int64_t{1})
      );
    } else {
      return xao_mg_protect_loop(al_tail(forms), macros, al_cons(f, acc), n);
    }
  }
}

/// Walk original and optimized forms in lockstep (the optimizer keeps form count and order), putting every guarded
/// def back verbatim; returns (ok . forms), ok = nil on any shape mismatch so the caller can fail closed.
[[nodiscard]] std::pair<bool, AlVal> xao_mg_restore_loop(std::vector<AlVal> forms, std::vector<AlVal> oforms, AlVal macros, std::vector<AlVal> acc) {
  if (al_list_empty(forms)) {
    if (al_list_empty(oforms)) {
      return std::pair<bool, AlVal>{true, al_reverse(acc)};
    } else {
      return std::pair<bool, AlVal>{nullptr, nullptr};
    }
  } else if (!al_is_pair(oforms)) {
    return std::pair<bool, AlVal>{nullptr, nullptr};
  } else {
    const auto f = al_head(forms);
    const auto of = al_head(oforms);
    if (xao_opt_module_form_p(f)) {
      if (al_is_pair(of) &&
        al_eq(al_head(of), al_sym("module")) &&
        al_is_pair(al_tail(of)) &&
        al_equal(al_head(al_tail(of)), al_head(al_tail(f)))) {
        const auto sub = xao_mg_restore_loop(al_tail(al_tail(f)), al_tail(al_tail(of)), macros, {});
        if (al_truthy(al_head(sub))) {
          return xao_mg_restore_loop(
            al_tail(forms),
            al_tail(oforms),
            macros,
            al_cons(al_cons(al_sym("module"), al_cons(al_head(al_tail(f)), al_tail(sub))), acc)
          );
        } else {
          return sub;
        }
      } else {
        return std::pair<bool, AlVal>{nullptr, nullptr};
      }
    } else if (xao_opt_impl_form_p(f)) {
      if (al_is_pair(of) &&
        al_eq(al_head(of), al_sym("impl")) &&
        al_is_pair(al_tail(of)) &&
        al_equal(al_head(al_tail(of)), al_head(al_tail(f)))) {
        const auto sub = xao_mg_restore_loop(al_tail(al_tail(f)), al_tail(al_tail(of)), macros, {});
        if (al_truthy(al_head(sub))) {
          return xao_mg_restore_loop(
            al_tail(forms),
            al_tail(oforms),
            macros,
            al_cons(al_cons(al_sym("impl"), al_cons(al_head(al_tail(f)), al_tail(sub))), acc)
          );
        } else {
          return sub;
        }
      } else {
        return std::pair<bool, AlVal>{nullptr, nullptr};
      }
    } else if (xao_opt_param_impl_form_p(f)) {
      if (al_is_pair(of) &&
        al_eq(al_head(of), al_sym("impl")) &&
        (xao_proper_list_len(of) >= int64_t{3}) &&
        al_equal(al_head(al_tail(of)), al_head(al_tail(f))) &&
        al_equal(al_nth(int64_t{2}, of), al_nth(int64_t{2}, f))) {
        const auto sub = xao_mg_restore_loop(
          al_tail(al_tail(al_tail(f))),
          al_tail(al_tail(al_tail(of))),
          macros,
          {}
        );
        if (al_truthy(al_head(sub))) {
          return xao_mg_restore_loop(
            al_tail(forms),
            al_tail(oforms),
            macros,
            al_cons(al_cons(al_sym("impl"), al_cons(al_head(al_tail(f)), al_cons(al_nth(int64_t{2}, f), al_tail(sub)))), acc)
          );
        } else {
          return sub;
        }
      } else {
        return std::pair<bool, AlVal>{nullptr, nullptr};
      }
    } else if (xao_mg_guarded_def_p(f, macros)) {
      return xao_mg_restore_loop(al_tail(forms), al_tail(oforms), macros, al_cons(f, acc));
    } else {
      return xao_mg_restore_loop(al_tail(forms), al_tail(oforms), macros, al_cons(of, acc));
    }
  }
}

/// Top-level forms that can only define/declare something by themselves.  ANY other top-level form is a
/// macro call (or unknown form) that may itself generate defmacro/def forms alien-opt cannot see, so the whole file
/// then falls back to strict mode (every call head must be a core form/builtin or defined by a literal def here).
[[nodiscard]] bool xao_mg_decl_head_p(AlSym hd) {
  return (al_truthy(xao_defun_head_p(hd)) ||
    al_eq(hd, al_sym("defmacro")) ||
    al_eq(hd, al_sym("defstruct")) ||
    al_eq(hd, al_sym("struct")) ||
    al_eq(hd, al_sym("data")) ||
    al_eq(hd, al_sym("newtype")) ||
    al_eq(hd, al_sym("type")) ||
    al_eq(hd, al_sym("module")) ||
    al_eq(hd, al_sym("import")) ||
    al_eq(hd, al_sym("export")) ||
    al_eq(hd, al_sym("trait")) ||
    al_eq(hd, al_sym("impl")));
}

/// Test whether a form mentions a given symbol anywhere in its tree, vectors included (used to spot macro-generating
/// macros).
[[nodiscard]] bool xao_mg_mentions_p(std::vector<AlVal> stk, AlSym sym) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto e = al_head(stk);
    if (al_is_pair(e)) {
      return xao_mg_mentions_p(al_cons(al_head(e), al_cons(al_tail(e), al_tail(stk))), sym);
    } else if (al_is_vec(e)) {
      return xao_mg_mentions_p(
        xao_push_vec_elems(e, al_fx_sub(al_len(e), int64_t{1}), al_tail(stk)),
        sym
      );
    } else if (al_eq(e, sym)) {
      return true;
    } else {
      return xao_mg_mentions_p(al_tail(stk), sym);
    }
  }
}

/// Every symbol atom under the forms, vectors included (an unquote inside a quasiquoted #(...) is code), is a possible
/// generated macro name.
[[nodiscard]] XaoSymSet xao_mg_add_atoms(std::vector<AlVal> stk, XaoSymSet m) {
  if (al_list_empty(stk)) {
    return m;
  } else {
    const auto e = al_head(stk);
    if (al_is_pair(e)) {
      return xao_mg_add_atoms(al_cons(al_head(e), al_cons(al_tail(e), al_tail(stk))), m);
    } else if (al_is_vec(e)) {
      return xao_mg_add_atoms(
        xao_push_vec_elems(e, al_fx_sub(al_len(e), int64_t{1}), al_tail(stk)),
        m
      );
    } else if (al_is_sym(e) && (!al_is_null(e))) {
      return xao_mg_add_atoms(al_tail(stk), al_put(m, e, true));
    } else {
      return xao_mg_add_atoms(al_tail(stk), m);
    }
  }
}

/// Returns (cons strict-p macro-map). A form headed by a known macro is a macro call even when its name is a declaration
/// keyword the compiler does not reserve for macros (`type`), so it makes the file strict.
[[nodiscard]] std::pair<bool, XaoSymSet> xao_mg_scan_toplevel(std::vector<AlVal> forms, bool strict, XaoSymSet m) {
  if (al_list_empty(forms)) {
    return std::pair<bool, XaoSymSet>{strict, m};
  } else {
    const auto f = al_head(forms);
    if (!al_is_pair(f)) {
      return xao_mg_scan_toplevel(al_tail(forms), strict, m);
    } else if (al_is_sym(al_head(f)) &&
      al_eq(al_head(f), al_sym("module")) &&
      al_truthy(xao_proper_list_p(f))) {
      const auto r = xao_mg_scan_toplevel(al_tail(al_tail(f)), strict, m);
      return xao_mg_scan_toplevel(al_tail(forms), al_truthy(al_head(r)), al_tail(r));
    } else if (al_is_sym(al_head(f)) &&
      al_eq(al_head(f), al_sym("impl")) &&
      (!(al_has(m, al_head(f)))) &&
      al_truthy(xao_proper_list_p(f))) {
      const auto r = xao_mg_scan_toplevel(xao_t15_drop_assoc_bindings(xao_impl_member_forms(f)), strict, m);
      return xao_mg_scan_toplevel(al_tail(forms), al_truthy(al_head(r)), al_tail(r));
    } else if (al_is_sym(al_head(f)) && xao_mg_decl_head_p(al_head(f)) && (!(al_has(m, al_head(f))))) {
      return xao_mg_scan_toplevel(
        al_tail(forms),
        (strict ||
          (al_eq(al_head(f), al_sym("defmacro")) &&
            xao_mg_mentions_p(std::vector<AlVal>{al_tail(f)}, al_sym("defmacro")))),
        m
      );
    } else {
      return xao_mg_scan_toplevel(al_tail(forms), true, xao_mg_add_atoms(std::vector<AlVal>{f}, m));
    }
  }
}

/// Iterative O(1)-stack check whether `(module ...)` nesting exceeds max-depth (fail-closed guard against O(D^3) nested-module DoS).
// local
[[nodiscard]] bool xao_mod_depth_work(std::vector<std::pair<std::vector<AlVal>, int64_t>> stk, int64_t max_d) {
  if (al_list_empty(stk)) {
    return false;
  } else {
    const auto it = al_head(stk);
    const auto forms = al_head(it);
    const auto d = al_tail(it);
    const auto rest = al_tail(stk);
    if (!al_is_pair(forms)) {
      return xao_mod_depth_work(rest, max_d);
    } else {
      const auto f = al_head(forms);
      const auto tail = al_tail(forms);
      if (al_is_pair(f) &&
        al_eq(al_head(f), al_sym("module")) &&
        al_is_pair(al_tail(f)) &&
        al_truthy(xao_proper_list_p(f))) {
        if (d >= max_d) {
          return true;
        } else {
          return xao_mod_depth_work(
            al_cons(al_cons(al_tail(al_tail(f)), al_fx_add(d, int64_t{1})), al_if(al_is_pair(tail), [&]() { return al_cons(al_cons(tail, d), rest); }, [&]() { return rest; })),
            max_d
          );
        }
      } else {
        return xao_mod_depth_work(
          al_if(al_is_pair(tail), [&]() { return al_cons(al_cons(tail, d), rest); }, [&]() { return rest; }),
          max_d
        );
      }
    }
  }
}

/// True when any `(module ...)` chain in `forms` nests deeper than 16 levels.
[[nodiscard]] bool xao_mod_depth_exceeded_p(std::vector<AlVal> forms) {
  return xao_mod_depth_work(
    std::vector<std::pair<std::vector<AlVal>, int64_t>>{al_cons(forms, int64_t{0})},
    int64_t{16}
  );
}

/// Iterative O(1)-stack defun counter across top-level, module, and impl forms (avoids stack overflow on deep nesting).
// local
[[nodiscard]] int64_t xao_count_defuns_work(std::vector<std::vector<AlVal>> stk, int64_t acc) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto forms = al_head(stk);
    const auto rest = al_tail(stk);
    if (!al_is_pair(forms)) {
      return xao_count_defuns_work(rest, acc);
    } else {
      const auto f = al_head(forms);
      const auto tail = al_tail(forms);
      const auto r1 = al_if(al_is_pair(tail), [&]() { return al_cons(tail, rest); }, [&]() { return rest; });
      if (al_is_pair(f) &&
        al_eq(al_head(f), al_sym("module")) &&
        (xao_proper_list_len(f) >= int64_t{2}) &&
        al_is_sym(al_head(al_tail(f)))) {
        return xao_count_defuns_work(al_cons(al_tail(al_tail(f)), r1), acc);
      } else if (xao_opt_impl_form_p(f)) {
        return xao_count_defuns_work(al_cons(al_tail(al_tail(f)), r1), acc);
      } else if (xao_opt_param_impl_form_p(f)) {
        return xao_count_defuns_work(al_cons(al_tail(al_tail(al_tail(f))), r1), acc);
      } else if (xao_opt_defun_form_p(f)) {
        return xao_count_defuns_work(r1, al_fx_add(acc, int64_t{1}));
      } else {
        return xao_count_defuns_work(r1, acc);
      }
    }
  }
}

/// Count valid defun forms at top level and inside modules and impls, parameterized impls included (for fail-closed
/// stats when imports are unresolved).
[[nodiscard]] int64_t xao_count_defuns(std::vector<AlVal> forms, int64_t acc) {
  return xao_count_defuns_work(std::vector<std::vector<AlVal>>{forms}, acc);
}

/// Resolve imports across dir and repeatable lib-dirs once for the guard and the ->> check:
/// #(macros unresolved-p mod-exports ext-top-shadow ext-strict-p mod-tdecls).
/// Fails closed in O(N) time and O(1) stack if `(module ...)` nesting exceeds 16 levels.
// effects: (!fs-ro !try)
[[nodiscard]] std::vector<AlVal> xao_mg_resolve(std::vector<AlVal> forms, std::string dir, XaoStrList lib_dirs) {
  if (xao_mod_depth_exceeded_p(forms)) {
    return std::vector<AlVal>{AlMap{}, true, AlMap{}, AlMap{}, true, AlMap{}};
  } else {
    const auto m0 = xao_mg_collect(forms, nullptr, nullptr, AlMap{});
    const auto me0 = xao_collect_mod_exports_with_imps(forms, xao_collect_mod_exports(forms, AlMap{}));
    const auto [m1, unres, mod_exps, ext_top, ext_strict, _vis, mod_tdecls, _pc] = xao_mg_import_loop_t(
      xao_mg_imports(forms, {}),
      forms,
      al_cons(dir, lib_dirs),
      m0,
      false,
      me0,
      AlMap{},
      false,
      AlMap{},
      AlMap{},
      AlMap{}
    );
    return std::vector<AlVal>{m1, unres, mod_exps, ext_top, ext_strict, mod_tdecls};
  }
}

