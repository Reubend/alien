// [Alien pure view (cpp) | 81 fns, 0 structs | 0 effectful]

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
template <typename T> inline bool al_is_map(const T& x) {
  if constexpr (requires { typename std::decay_t<T>::mapped_type; }) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_map(*x);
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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}

[[nodiscard]] int64_t xao_t15_rec_depth_list(auto xs, int64_t d, int64_t best);
[[nodiscard]] AlVal xao_t15_scoped(auto tys, auto al, auto acc);
[[nodiscard]] AlVal xao_t15_subst_vals_loop(auto ks, auto subst, auto acc);
[[nodiscard]] bool xao_t15_any_shadowed_p(auto ns, auto shadow);
[[nodiscard]] AlVal xao_t15_litmap_pairs(auto xs, auto acc);
[[nodiscard]] AlVal xao_t15_add_type_syms(auto vs, auto shadow);
[[nodiscard]] AlVal xao_t15_let_names(auto bs, auto acc);
[[nodiscard]] AlVal xao_t15_param_names(auto ps, auto acc);
[[nodiscard]] AlVal xao_t15_take(auto xs, int64_t n);
[[nodiscard]] AlVal xao_t15_drop(auto xs, int64_t n);
[[nodiscard]] AlVal xao_t15_lg_expr_d(auto e, auto shadow, auto int_vars, auto impure_fns, int64_t depth);
[[nodiscard]] bool xao_t15_lg_opaque_head_p(auto h);

/// Wave-T15 reserves every declared name that starts with a space: Alien `|...|` symbols can begin with one, and the
/// checker's record encoding uses space-led names, so no user declaration may ever spell one.
[[nodiscard]] bool xao_t15_space_name_p(std::string s) {
  return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{32}));
}

/// Keyword symbols (`:where`, `:type`, `:opt`, `:host`) are never type parameters, trait names or type names.
[[nodiscard]] bool xao_t15_kw_sym_p(auto x) {
  return (al_truthy(xao_non_nil_sym_p(x)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_str(x);
      return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{58}));
    }()));
}

/// Case-folded name test used for the reserved Wave-T15 heads and keywords.
// local
[[nodiscard]] bool xao_t15_sym_is_p(auto x, std::string name) {
  return (al_truthy(xao_non_nil_sym_p(x)) && al_equal(al_string_downcase(al_str(x)), name));
}

/// Recognize the `record` / `!record` type heads of a structural record type.
[[nodiscard]] bool xao_t15_rec_head_p(auto x) {
  return (xao_t15_sym_is_p(x, "record") || xao_t15_sym_is_p(x, "!record"));
}

/// Shared Wave-T15 parameterized-impl rule (design 2.2): `(impl X Y ...)` is parameterized iff Y is a proper list whose
/// head is a symbol that is neither a def-family head nor a keyword, so `(impl (Seq str) (:type Elem i64) ...)` and
/// `(impl (T i64) (def- ...))` stay concrete while `(impl (a) (Seq (list a)) ...)` is parameterized.
[[nodiscard]] bool xao_t15_pimpl_shape_p(auto f) {
  return (al_is_pair(f) &&
    al_truthy(xao_proper_list_p(f)) &&
    (xao_proper_list_len(f) >= int64_t{3}) &&
    al_truthy([&]() -> AlVal {
      const auto y = al_nth(int64_t{2}, f);
      return al_and(
        al_is_pair(y),
        [&]() -> AlVal {
          return al_and(
            xao_proper_list_p(y),
            [&]() -> AlVal {
              return al_and(
                xao_non_nil_sym_p(al_head(y)),
                [&]() -> AlVal {
                  return ((!al_truthy(xao_defun_head_p(al_head(y)))) && (!xao_t15_kw_sym_p(al_head(y))));
                }
              );
            }
          );
        }
      );
    }()));
}

/// A trait, impl-variable or type-parameter symbol: a trait name that is also not a keyword.
[[nodiscard]] bool xao_t15_tvar_p(auto x) {
  return (al_truthy(xao_trait_name_p(x)) && (!xao_t15_kw_sym_p(x)));
}

/// Validate a list of distinct type variables, at least `min` long.
// local
[[nodiscard]] bool xao_t15_tvars_ok_p(auto xs, XaoStrSet seen, int64_t n, int64_t min) {
  if (al_is_null(xs)) {
    return (n >= min);
  } else if (!al_is_pair(xs)) {
    return false;
  } else if (!xao_t15_tvar_p(al_head(xs))) {
    return false;
  } else {
    const auto low = al_string_downcase(al_str(al_head(xs)));
    if (al_has(seen, low)) {
      return false;
    } else {
      return xao_t15_tvars_ok_p(al_tail(xs), al_put(seen, low, true), al_fx_add(n, int64_t{1}), min);
    }
  }
}

/// An impl target position: a non-keyword, non-space-led type name or a symbol-headed type application.
// local
[[nodiscard]] bool xao_t15_impl_target_ok_p(auto ty) {
  if (al_truthy(xao_non_nil_sym_p(ty))) {
    return ((!xao_t15_kw_sym_p(ty)) && (!xao_t15_space_name_p(al_str(ty))));
  } else {
    return (al_truthy(xao_impl_type_expr_ok_p(ty)) &&
      xao_t15_impl_target_ok_p(al_head(ty)) &&
      (!xao_t15_rec_head_p(al_head(ty))));
  }
}

/// Validate every impl target position of an N-ary `(Trait T1 ... Tn)` head.
// local
[[nodiscard]] bool xao_t15_impl_targets_ok_p(auto ts, int64_t n) {
  if (al_is_null(ts)) {
    return (n >= int64_t{1});
  } else if (!al_is_pair(ts)) {
    return false;
  } else if (al_truthy(xao_t18b_eff_arg_p(al_head(ts)))) {
    return ((n >= int64_t{1}) && al_truthy(xao_t18b_eff_tail_p(ts)));
  } else if (xao_t15_impl_target_ok_p(al_head(ts))) {
    return xao_t15_impl_targets_ok_p(al_tail(ts), al_fx_add(n, int64_t{1}));
  } else {
    return false;
  }
}

/// An N-ary impl head `(Trait T1 ... Tn)` with N >= 1 well-formed target positions.
[[nodiscard]] bool xao_t15_impl_head_ok_p(auto h) {
  return (al_is_pair(h) &&
    al_truthy(xao_proper_list_p(h)) &&
    xao_t15_tvar_p(al_head(h)) &&
    xao_t15_impl_targets_ok_p(al_tail(h), int64_t{0}));
}

/// Validate a parameterized impl's variable declarations: bare `a` or `(a Trait ...)`, pairwise distinct, at least one.
// local
[[nodiscard]] bool xao_t15_pimpl_decls_ok_p(auto ds, XaoStrSet seen, int64_t n) {
  if (al_is_null(ds)) {
    return (n > int64_t{0});
  } else if (!al_is_pair(ds)) {
    return false;
  } else {
    const auto d = al_head(ds);
    const auto v = al_if(al_is_pair(d), [&]() { return al_head(d); }, [&]() { return d; });
    if ((!xao_t15_tvar_p(v)) ||
      (al_is_pair(d) && (!al_truthy(xao_fn_hdr_constraint_p(d)))) ||
      al_has(seen, al_string_downcase(al_str(v)))) {
      return false;
    } else {
      return xao_t15_pimpl_decls_ok_p(
        al_tail(ds),
        al_put(seen, al_string_downcase(al_str(v)), true),
        al_fx_add(n, int64_t{1})
      );
    }
  }
}

/// Wave-T15 parameterized impl `(impl (tpdecl ...) (Trait P1 ... Pn) member ...)`.
[[nodiscard]] bool xao_t15_pimpl_form_p(auto f) {
  return (al_is_pair(f) &&
    al_eq(al_head(f), al_sym("impl")) &&
    xao_t15_pimpl_shape_p(f) &&
    (xao_t15_pimpl_decls_ok_p(al_head(al_tail(f)), AlMap{}, int64_t{0}) ||
      al_truthy(xao_fn_hdr_valid_p(al_cons(al_sym("impl"), al_head(al_tail(f)))))) &&
    xao_t15_impl_head_ok_p(al_nth(int64_t{2}, f)));
}

/// Wave-T15 concrete impl `(impl (Trait T1 ... Tn) member ...)`, N >= 1, never the parameterized shape.
[[nodiscard]] bool xao_t15_cimpl_form_p(auto f) {
  return (al_is_pair(f) &&
    al_eq(al_head(f), al_sym("impl")) &&
    al_truthy(xao_proper_list_p(f)) &&
    (xao_proper_list_len(f) >= int64_t{2}) &&
    (!xao_t15_pimpl_shape_p(f)) &&
    xao_t15_impl_head_ok_p(al_head(al_tail(f))));
}

/// One `(:type Name Bound ...)` associated type declaration of a trait body, with a non-reserved member name.
[[nodiscard]] bool xao_t15_assoc_decl_p(auto m) {
  return (al_is_pair(m) &&
    al_truthy(xao_proper_list_p(m)) &&
    xao_t15_sym_is_p(al_head(m), ":type") &&
    al_is_pair(al_tail(m)) &&
    xao_t15_tvar_p(al_head(al_tail(m))) &&
    xao_t15_tvars_ok_p(al_tail(al_tail(m)), AlMap{}, int64_t{0}, int64_t{0}));
}

/// Every keyword-headed trait body entry must be a well-formed associated type declaration; `:super` options and
/// method specs are left to the existing member walkers.
// local
[[nodiscard]] bool xao_t15_trait_body_ok_p(auto ms) {
  if (al_is_null(ms)) {
    return true;
  } else if (!al_is_pair(ms)) {
    return false;
  } else if (al_truthy(xao_trait_super_kw_p(al_head(ms)))) {
    return xao_t15_trait_body_ok_p(al_if(al_is_pair(al_tail(ms)), [&]() { return al_tail(al_tail(ms)); }, [&]() { return nullptr; }));
  } else if (al_is_pair(al_head(ms)) && xao_t15_kw_sym_p(al_head(al_head(ms)))) {
    return (xao_t15_assoc_decl_p(al_head(ms)) && xao_t15_trait_body_ok_p(al_tail(ms)));
  } else {
    return xao_t15_trait_body_ok_p(al_tail(ms));
  }
}

/// Wave-T15 trait declaration `(trait (Name tp1 ... tpN) entry ...)`, N >= 1 distinct type parameters.
[[nodiscard]] bool xao_t15_trait_form_p(auto f) {
  return (al_is_pair(f) &&
    al_eq(al_head(f), al_sym("trait")) &&
    al_truthy(xao_proper_list_p(f)) &&
    (xao_proper_list_len(f) >= int64_t{2}) &&
    al_is_pair(al_head(al_tail(f))) &&
    al_truthy(xao_proper_list_p(al_head(al_tail(f)))) &&
    xao_t15_tvar_p(al_head(al_head(al_tail(f)))) &&
    al_truthy(xao_t18b_trait_params_ok_p(al_tail(al_head(al_tail(f))), AlMap{}, nullptr)) &&
    xao_t15_trait_body_ok_p(al_tail(al_tail(f))));
}

/// Header entries before `:where` (the type, constrained and effect parameters).
[[nodiscard]] std::vector<AlVal> xao_t15_hdr_pre(std::vector<AlVal> xs) {
  if (!al_is_pair(xs)) {
    return {};
  } else if (xao_t15_sym_is_p(al_head(xs), ":where")) {
    return {};
  } else {
    return al_cons(al_head(xs), xao_t15_hdr_pre(al_tail(xs)));
  }
}

/// Header entries after `:where`, or nil when the header has no `:where` tail.
[[nodiscard]] std::vector<AlVal> xao_t15_hdr_where(std::vector<AlVal> xs) {
  if (!al_is_pair(xs)) {
    return {};
  } else if (xao_t15_sym_is_p(al_head(xs), ":where")) {
    if (al_is_pair(al_tail(xs))) {
      return al_tail(xs);
    } else {
      return std::vector<AlVal>{al_sym(":where")};
    }
  } else {
    return xao_t15_hdr_where(al_tail(xs));
  }
}

/// True when a header tail contains a `:where` marker.
[[nodiscard]] bool xao_t15_hdr_has_where_p(std::vector<AlVal> xs) {
  if (!al_is_pair(xs)) {
    return false;
  } else if (xao_t15_sym_is_p(al_head(xs), ":where")) {
    return true;
  } else {
    return xao_t15_hdr_has_where_p(al_tail(xs));
  }
}

/// A type argument of a `:where` constraint: a non-keyword, non-space-led symbol or a symbol-headed type form.
// local
[[nodiscard]] bool xao_t15_ctype_ok_p(auto ty) {
  if (al_truthy(xao_non_nil_sym_p(ty))) {
    return ((!xao_t15_kw_sym_p(ty)) && (!xao_t15_space_name_p(al_str(ty))));
  } else if (al_is_pair(ty) &&
    al_truthy(xao_proper_list_p(ty)) &&
    al_truthy(xao_non_nil_sym_p(al_head(ty)))) {
    return (!xao_t15_kw_sym_p(al_head(ty)));
  } else {
    return false;
  }
}

/// Validate every argument of a constraint.
// local
[[nodiscard]] bool xao_t15_ctypes_ok_p(auto ts, int64_t n) {
  if (al_is_null(ts)) {
    return (n >= int64_t{1});
  } else if (!al_is_pair(ts)) {
    return false;
  } else if (xao_t15_ctype_ok_p(al_head(ts))) {
    return xao_t15_ctypes_ok_p(al_tail(ts), al_fx_add(n, int64_t{1}));
  } else {
    return false;
  }
}

/// Trait or associated type name of a constraint head: a plain name or a module-qualified `M/Name` (design 2.8).
// local
[[nodiscard]] bool xao_t15_chead_p(auto x) {
  return (al_truthy(xao_non_nil_sym_p(x)) &&
    (!(al_eq(x, true))) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_str(x);
      return ((al_len(s) > int64_t{0}) &&
        (!(al_at_c<0>(s) == int64_t{32})) &&
        (!(al_at_c<0>(s) == int64_t{58})) &&
        (!(al_at_c<0>(s) == int64_t{33})));
    }()));
}

/// One `:where` constraint: `(Trait T1 ... Tn)` or an equality `(= (Assoc T ...) T)`.
[[nodiscard]] bool xao_t15_constraint_ok_p(auto c) {
  return (al_is_pair(c) &&
    al_truthy(xao_proper_list_p(c)) &&
    al_truthy([&]() -> AlVal {
      if (xao_t15_sym_is_p(al_head(c), "=")) {
        return al_and(
          xao_list_len_eq(c, int64_t{3}),
          [&]() -> AlVal {
            return al_and(
              al_is_pair(al_head(al_tail(c))),
              [&]() -> AlVal {
                return al_and(
                  xao_proper_list_p(al_head(al_tail(c))),
                  [&]() -> AlVal {
                    return (xao_t15_chead_p(al_head(al_head(al_tail(c)))) &&
                      xao_t15_ctypes_ok_p(al_tail(al_head(al_tail(c))), int64_t{0}) &&
                      xao_t15_ctype_ok_p(al_nth(int64_t{2}, c)));
                  }
                );
              }
            );
          }
        );
      } else {
        return al_and(
          xao_t15_chead_p(al_head(c)),
          [&]() -> AlVal {
            return xao_t18b_trait_args_ok_p(al_tail(c), xao_t15_ctype_ok_p, nullptr);
          }
        );
      }
    }()));
}

/// Validate a non-empty `:where` tail (an empty one, or any non-constraint entry, is rejected).
// local
[[nodiscard]] bool xao_t15_constraints_ok_p(auto cs, int64_t n) {
  if (al_is_null(cs)) {
    return (n > int64_t{0});
  } else if (!al_is_pair(cs)) {
    return false;
  } else if (xao_t15_constraint_ok_p(al_head(cs))) {
    return xao_t15_constraints_ok_p(al_tail(cs), al_fx_add(n, int64_t{1}));
  } else {
    return false;
  }
}

/// Validate the `:where` part of a header tail: absent, or present with at least one constraint and at least one
/// header type parameter before it.
[[nodiscard]] bool xao_t15_hdr_where_ok_p(std::vector<AlVal> xs) {
  if (!xao_t15_hdr_has_where_p(xs)) {
    return true;
  } else {
    return (al_is_pair(xao_t15_hdr_pre(xs)) &&
      xao_t15_constraints_ok_p(xao_t15_hdr_where(xs), int64_t{0}));
  }
}

/// Most record types one annotation may nest before it is rejected (design 4.1).
[[nodiscard]] AlVal xao_t15_max_rec_depth() {
  return int64_t{16};
}

/// Record nesting depth of a type form, counted through every subform and capped one past the limit.
[[nodiscard]] int64_t xao_t15_rec_depth(auto ty, int64_t d) {
  if (d > xao_t15_max_rec_depth()) {
    return d;
  } else if (!al_is_pair(ty)) {
    return d;
  } else {
    const auto d1 = al_if(xao_t15_rec_head_p(al_head(ty)), [&]() { return al_fx_add(d, int64_t{1}); }, [&]() { return d; });
    return xao_t15_rec_depth_list(al_tail(ty), d1, d1);
  }
}

/// Maximum nesting depth over a list of subforms.
// local
[[nodiscard]] int64_t xao_t15_rec_depth_list(auto xs, int64_t d, int64_t best) {
  if (!al_is_pair(xs)) {
    return best;
  } else {
    const auto dx = xao_t15_rec_depth(al_head(xs), d);
    return xao_t15_rec_depth_list(
      al_tail(xs),
      d,
      al_if((dx > best), [&]() { return dx; }, [&]() { return best; })
    );
  }
}

/// A record key: a keyword symbol with at least one byte after the colon.
[[nodiscard]] bool xao_t15_rec_key_p(auto k) {
  return (xao_t15_kw_sym_p(k) &&
    (al_len(al_str(k)) > int64_t{1}) &&
    (!(xao_t15_sym_is_p(k, ":opt"))));
}

/// Split and validate the entries of `(record field ... [&open [r]])` into the list of field types, or `'bad`.
/// Keys are distinct after case folding, `&open` comes last with at most one row variable, which must be a header
/// type parameter in `tpset`.
[[nodiscard]] AlVal xao_t15_rec_field_types(std::vector<AlVal> fs, XaoStrSet seen, auto tpset, std::vector<AlVal> acc) {
  if (al_list_empty(fs)) {
    return al_reverse(acc);
  } else if (!al_is_pair(fs)) {
    return al_sym("bad");
  } else if (xao_t15_sym_is_p(al_head(fs), "&open")) {
    if (al_list_empty(al_tail(fs))) {
      return al_reverse(acc);
    } else if (al_is_pair(al_tail(fs)) &&
      al_list_empty(al_tail(al_tail(fs))) &&
      xao_t15_tvar_p(al_head(al_tail(fs))) &&
      (!al_is_null(tpset)) &&
      al_has(tpset, al_string_downcase(al_str(al_head(al_tail(fs)))))) {
      return al_reverse(acc);
    } else {
      return al_sym("bad");
    }
  } else {
    const auto f = al_head(fs);
    const auto ok_shape = al_and(
      al_is_pair(f),
      [&]() -> AlVal {
        return al_and(
          xao_proper_list_p(f),
          [&]() -> AlVal {
            return al_and(
              xao_t15_rec_key_p(al_head(f)),
              [&]() -> AlVal {
                return al_or(
                  al_and(
                    xao_list_len_eq(f, int64_t{2}),
                    [&]() -> AlVal {
                      return (!xao_t15_kw_sym_p(al_head(al_tail(f))));
                    }
                  ),
                  [&]() -> AlVal {
                    return al_and(
                      xao_list_len_eq(f, int64_t{3}),
                      [&]() -> AlVal {
                        return (xao_t15_sym_is_p(al_head(al_tail(f)), ":opt") &&
                          (!(xao_t15_kw_sym_p(al_nth(int64_t{2}, f)))));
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
    const auto low = al_if(al_truthy(ok_shape), [&]() { return al_string_downcase(al_str(al_head(f))); }, [&]() { return ""; });
    if ((!al_truthy(ok_shape)) || al_has(seen, low)) {
      return al_sym("bad");
    } else {
      return xao_t15_rec_field_types(
        al_tail(fs),
        al_put(seen, low, true),
        tpset,
        al_cons(al_if(al_truthy(xao_list_len_eq(f, int64_t{2})), [&]() { return al_head(al_tail(f)); }, [&]() { return al_nth(int64_t{2}, f); }), acc)
      );
    }
  }
}

/// Validate a record application for xao-type-expr-app-step: returns the field types to push (possibly nil) or
/// `'bad`. `!record` is a top-level-only uniqueness form, exactly like `!map`.
[[nodiscard]] AlVal xao_t15_rec_app_fields(auto expr, auto intarg, auto tpset) {
  if (xao_t15_sym_is_p(al_head(expr), "!record") && (!al_is_null(intarg))) {
    return al_sym("bad");
  } else if (xao_t15_rec_depth(expr, int64_t{0}) > xao_t15_max_rec_depth()) {
    return al_sym("bad");
  } else {
    return xao_t15_rec_field_types(al_tail(expr), AlMap{}, tpset, {});
  }
}

/// Most type nodes one taint scan visits before it gives up and taints (fail closed).
// local
[[nodiscard]] AlVal xao_t15_taint_budget() {
  return int64_t{4096};
}

/// The alias-map key under which a declared associated type name is registered for taint purposes. Space-led keys
/// can never collide with a declared type (those names are rejected).
[[nodiscard]] std::string xao_t15_assoc_key(std::string s) {
  return al_cat(" assoc:", s);
}

/// Last `/`-separated segment of a lowercased name, so `m/elem` and an import alias `q/elem` resolve like `elem`.
// local
[[nodiscard]] std::string xao_t15_name_tail(std::string s, int64_t i, int64_t start) {
  if (i >= al_len(s)) {
    return al_sub(s, start, al_len(s));
  } else if (al_at(s, i) == int64_t{47}) {
    return xao_t15_name_tail(s, al_fx_add(i, int64_t{1}), al_fx_add(i, int64_t{1}));
  } else {
    return xao_t15_name_tail(s, al_fx_add(i, int64_t{1}), start);
  }
}

/// True when a type head or bare type name is a declared associated type, so the type is a projection.
[[nodiscard]] bool xao_t15_assoc_name_p(auto x, auto aliases) {
  return (al_truthy(xao_non_nil_sym_p(x)) &&
    (!al_is_null(aliases)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_string_downcase(al_str(x));
      return (al_has(aliases, xao_t15_assoc_key(s)) ||
        al_has(aliases, xao_t15_assoc_key(xao_t15_name_tail(s, int64_t{0}, int64_t{0}))));
    }()));
}

/// Explicit-stack scan over `(type . alias-scope)` pairs. Mode `'taint`: does a type mention `int`/`num` or an
/// associated type (anywhere, so `(? (Elem c))` and `(list Elem)` count)? Mode `'rec`: does it reach a structural
/// record? Mode `'assoc`: does it mention an associated type anywhere? Aliases are followed in their defining module's scope and struct/data definitions through their field
/// specs (so a generic `(Box num)` whose field is `(record (:v a))` is seen). Exhausting the budget answers t, so a
/// pathological annotation can only block rewrites.
// local
[[nodiscard]] bool xao_t15_scan(std::vector<AlVal> stk, AlSym mode, XaoStrSet visiting, int64_t budget) {
  if (al_list_empty(stk)) {
    return false;
  } else if (budget <= int64_t{0}) {
    return true;
  } else {
    const auto e = al_head(al_head(stk));
    const auto al = al_tail(al_head(stk));
    const auto rem = al_tail(stk);
    if (al_is_pair(e)) {
      if (al_eq(mode, al_sym("rec")) && xao_t15_rec_head_p(al_head(e))) {
        return true;
      } else if (al_truthy(al_member(mode, sexp(al_sym("taint"), al_sym("assoc")))) &&
        xao_t15_assoc_name_p(al_head(e), al)) {
        return true;
      } else {
        return xao_t15_scan(
          al_cons(al_cons(al_head(e), al), al_cons(al_cons(al_tail(e), al), rem)),
          mode,
          visiting,
          al_fx_sub(budget, int64_t{1})
        );
      }
    } else if (al_truthy(xao_non_nil_sym_p(e))) {
      const auto s = al_string_downcase(al_str(e));
      if (al_eq(mode, al_sym("taint")) &&
        (al_equal(s, "int") ||
          al_equal(s, "integer") ||
          al_equal(s, "num") ||
          al_equal(s, "number"))) {
        return true;
      } else if (al_truthy(al_member(mode, sexp(al_sym("taint"), al_sym("assoc")))) &&
        xao_t15_assoc_name_p(e, al)) {
        return true;
      } else if ((!al_is_null(al)) && al_has(al, s) && (!(al_has(visiting, s)))) {
        const auto entry = al_get(al, s);
        const auto eal = [&]() -> AlVal {
          if ((al_len(entry) > int64_t{3}) &&
            al_is_vec(entry) &&
            (!al_is_sym(al_at_c<3>(entry))) &&
            (!al_is_null(al_at_c<3>(entry)))) {
            return al_at_c<3>(entry);
          } else {
            return al;
          }
        }();
        return xao_t15_scan(
          al_cons(al_cons(al_at_c<2>(entry), eal), rem),
          mode,
          al_put(visiting, s, true),
          al_fx_sub(budget, int64_t{1})
        );
      } else {
        return xao_t15_scan(rem, mode, visiting, al_fx_sub(budget, int64_t{1}));
      }
    } else {
      return xao_t15_scan(rem, mode, visiting, al_fx_sub(budget, int64_t{1}));
    }
  }
}

/// Taint scan of a list of types under one alias map (see xao-t15-scan).
// local
[[nodiscard]] bool xao_t15_taint_scan(std::vector<AlVal> tys, auto aliases, XaoStrSet visiting, int64_t budget) {
  return xao_t15_scan(xao_t15_scoped(tys, aliases, nullptr), al_sym("taint"), visiting, budget);
}

/// Record-reachability scan of a list of types under one alias map (see xao-t15-scan).
// local
[[nodiscard]] bool xao_t15_has_rec_scan(std::vector<AlVal> tys, auto aliases, XaoStrSet visiting, int64_t budget) {
  return xao_t15_scan(xao_t15_scoped(tys, aliases, nullptr), al_sym("rec"), visiting, budget);
}

/// Pair every type with an alias scope.
// local
[[nodiscard]] AlVal xao_t15_scoped(auto tys, auto al, auto acc) {
  if (!al_is_pair(tys)) {
    return al_reverse(acc);
  } else {
    return xao_t15_scoped(al_tail(tys), al, al_cons(al_cons(al_head(tys), al), acc));
  }
}

/// Collect the bound types of a generic alias substitution, so a record body reached through `(Box int)` also sees
/// the `int` bound to its parameter.
// local
[[nodiscard]] std::vector<AlVal> xao_t15_subst_vals(auto subst) {
  if (al_is_null(subst) || (!al_is_map(subst))) {
    return {};
  } else {
    return xao_t15_subst_vals_loop(al_map_keys(subst), subst, nullptr);
  }
}

/// Loop of xao-t15-subst-vals.
// local
[[nodiscard]] AlVal xao_t15_subst_vals_loop(auto ks, auto subst, auto acc) {
  if (al_is_null(ks)) {
    return acc;
  } else {
    return xao_t15_subst_vals_loop(al_tail(ks), subst, al_cons(al_get(subst, al_head(ks)), acc));
  }
}

/// Wave-T15 kind of a declared annotation: `'num` when it is an associated type projection (or a bare associated type
/// name) or when it reaches a record whose fields may hold an `int`/`num`, else nil. Field reads (`get` of a record)
/// carry no type of their own in the optimizer, so the whole binder fails closed instead.
[[nodiscard]] AlVal xao_t15_decl_kind(auto ty, auto subst, auto aliases) {
  if (xao_t15_assoc_name_p(
    al_if(al_is_pair(ty), [&]() { return al_head(ty); }, [&]() { return ty; }),
    aliases
  )) {
    return al_sym("num");
  } else if (xao_t15_scan(
    std::vector<AlVal>{al_cons(ty, aliases)},
    al_sym("assoc"),
    AlMap{},
    xao_t15_taint_budget()
  )) {
    return al_sym("num");
  } else if (!(xao_t15_has_rec_scan(std::vector<AlVal>{ty}, aliases, AlMap{}, xao_t15_taint_budget()))) {
    return nullptr;
  } else if (xao_t15_taint_scan(
    al_cons(ty, xao_t15_subst_vals(subst)),
    aliases,
    AlMap{},
    xao_t15_taint_budget()
  )) {
    return al_sym("num");
  } else {
    return nullptr;
  }
}

/// Register the associated type names of one trait body (bare and module-qualified) in an alias map.
// local
[[nodiscard]] AlVal xao_t15_reg_assoc_members(auto ms, std::string mpfx, auto aliases) {
  if (!al_is_pair(ms)) {
    return aliases;
  } else if (xao_t15_assoc_decl_p(al_head(ms))) {
    const auto s = al_string_downcase(al_str(al_head(al_tail(al_head(ms)))));
    const auto a1 = al_put(aliases, xao_t15_assoc_key(s), std::vector<AlVal>{al_sym("alias"), nullptr, al_sym("num")});
    const auto a2 = al_if(al_equal(mpfx, ""), [&]() { return a1; }, [&]() { return al_put(a1, xao_t15_assoc_key(al_cat(mpfx, "/", s)), std::vector<AlVal>{al_sym("alias"), nullptr, al_sym("num")}); });
    return xao_t15_reg_assoc_members(al_tail(ms), mpfx, a2);
  } else {
    return xao_t15_reg_assoc_members(al_tail(ms), mpfx, aliases);
  }
}

/// Register every associated type declared by any trait of a program, module bodies included, so a projection
/// anywhere (bare, qualified or imported) is recognized and tainted.
[[nodiscard]] AlVal xao_t15_reg_assoc(auto forms, std::string mpfx, auto aliases) {
  if (!al_is_pair(forms)) {
    return aliases;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_eq(al_head(f), al_sym("trait")) && al_truthy(xao_proper_list_p(f))) {
      return xao_t15_reg_assoc(
        al_tail(forms),
        mpfx,
        xao_t15_reg_assoc_members(al_tail(al_tail(f)), mpfx, aliases)
      );
    } else if (al_is_pair(f) &&
      al_eq(al_head(f), al_sym("module")) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f))) &&
      al_truthy(xao_proper_list_p(f))) {
      return xao_t15_reg_assoc(
        al_tail(forms),
        mpfx,
        xao_t15_reg_assoc(
          al_tail(al_tail(f)),
          al_string_downcase(al_str(al_head(al_tail(f)))),
          aliases
        )
      );
    } else {
      return xao_t15_reg_assoc(al_tail(forms), mpfx, aliases);
    }
  }
}

/// A declaration head whose name is space-led (struct, data, type, defstruct).
// local
[[nodiscard]] bool xao_t15_space_decl_p(auto f) {
  return (al_is_pair(f) &&
    al_truthy(al_member(al_head(f), sexp(
      al_sym("struct"),
      al_sym("defstruct"),
      al_sym("data"),
      al_sym("type"),
      al_sym("newtype")
    ))) &&
    al_is_pair(al_tail(f)) &&
    al_truthy([&]() -> AlVal {
      const auto h = al_if(al_is_pair(al_head(al_tail(f))), [&]() { return al_head(al_head(al_tail(f))); }, [&]() { return al_head(al_tail(f)); });
      return al_and(xao_non_nil_sym_p(h), [&]() -> AlVal { return xao_t15_space_name_p(al_str(h)); });
    }()));
}

/// True when a program holds a trait or impl the optimizer cannot read (its method names would then fail to shadow
/// same-named builtins) or a reserved space-led declaration: the guarded entry keeps such a program verbatim.
[[nodiscard]] bool xao_t15_unsafe_forms_p(auto forms) {
  if (!al_is_pair(forms)) {
    return false;
  } else {
    const auto f = al_head(forms);
    if (!al_is_pair(f)) {
      return xao_t15_unsafe_forms_p(al_tail(forms));
    } else if (al_eq(al_head(f), al_sym("trait")) && (!al_truthy(xao_opt_trait_form_p(f)))) {
      return true;
    } else if (al_eq(al_head(f), al_sym("impl")) &&
      (!al_truthy(xao_opt_impl_form_p(f))) &&
      (!al_truthy(xao_opt_param_impl_form_p(f)))) {
      return true;
    } else if (xao_t15_space_decl_p(f)) {
      return true;
    } else if (al_eq(al_head(f), al_sym("module")) &&
      al_is_pair(al_tail(f)) &&
      al_truthy(xao_proper_list_p(f)) &&
      xao_t15_unsafe_forms_p(al_tail(al_tail(f)))) {
      return true;
    } else {
      return xao_t15_unsafe_forms_p(al_tail(forms));
    }
  }
}

/// Builtin names the law relies on; any lexical or top-level shadowing of one disables the law at that point.
[[nodiscard]] AlVal xao_t15_litget_names() {
  return sexp(
    al_sym("get"),
    al_sym("map-get"),
    al_sym("map"),
    al_sym("make-map"),
    al_sym("map-put"),
    al_sym("put"),
    al_sym("quote")
  );
}

/// True when any law builtin is shadowed in `shadow`.
// local
[[nodiscard]] bool xao_t15_litget_shadowed_p(auto shadow) {
  return xao_t15_any_shadowed_p(xao_t15_litget_names(), shadow);
}

/// Loop of xao-t15-litget-shadowed-p.
// local
[[nodiscard]] bool xao_t15_any_shadowed_p(auto ns, auto shadow) {
  if (al_is_null(ns)) {
    return false;
  } else if (al_has(shadow, al_head(ns))) {
    return true;
  } else {
    return xao_t15_any_shadowed_p(al_tail(ns), shadow);
  }
}

/// A literal key: `(quote s)` of a non-nil, non-t symbol; its runtime identity is the case-folded name.
[[nodiscard]] bool xao_t15_lit_key_p(auto k) {
  return (al_is_pair(k) &&
    al_eq(al_head(k), al_sym("quote")) &&
    al_truthy(xao_list_len_eq(k, int64_t{2})) &&
    al_truthy(xao_non_nil_sym_p(al_head(al_tail(k)))) &&
    (!(al_eq(al_head(al_tail(k)), true))));
}

/// Runtime identity of a literal key: the reader interns symbols case-folded, so `':A` and `':a` are one key.
[[nodiscard]] std::string xao_t15_lit_key_name(auto k) {
  return al_string_downcase(al_str(al_head(al_tail(k))));
}

/// Flatten a literal map construction into an ordered `((key . value) ...)` list, or `'bad`: `(map 'k v ...)` with
/// an even argument count, `(make-map)`, `(map)`, and `map-put` / `put` chains over one of those.
[[nodiscard]] AlVal xao_t15_litmap_entries(auto m) {
  if (!(al_is_pair(m) && al_truthy(xao_proper_list_p(m)))) {
    return al_sym("bad");
  } else if (al_truthy(al_member(al_head(m), sexp(al_sym("make-map"), al_sym("map")))) &&
    al_is_null(al_tail(m))) {
    return nullptr;
  } else if (al_eq(al_head(m), al_sym("map"))) {
    return xao_t15_litmap_pairs(al_tail(m), nullptr);
  } else if (al_truthy(al_member(al_head(m), sexp(al_sym("map-put"), al_sym("put")))) &&
    al_truthy(xao_list_len_eq(m, int64_t{4})) &&
    xao_t15_lit_key_p(al_nth(int64_t{2}, m))) {
    const auto base = xao_t15_litmap_entries(al_head(al_tail(m)));
    if (al_eq(base, al_sym("bad"))) {
      return al_sym("bad");
    } else {
      return xao_append_fast(base, al_list(al_cons(al_nth(int64_t{2}, m), al_nth(int64_t{3}, m))));
    }
  } else {
    return al_sym("bad");
  }
}

/// Pair up the arguments of a `map` literal, every key a literal key.
// local
[[nodiscard]] AlVal xao_t15_litmap_pairs(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(xs) && al_is_pair(al_tail(xs)) && xao_t15_lit_key_p(al_head(xs))) {
    return xao_t15_litmap_pairs(
      al_tail(al_tail(xs)),
      al_cons(al_cons(al_head(xs), al_head(al_tail(xs))), acc)
    );
  } else {
    return al_sym("bad");
  }
}

/// True when no two entries share a runtime key.
// local
[[nodiscard]] bool xao_t15_keys_distinct_p(auto es, XaoStrSet seen) {
  if (al_is_null(es)) {
    return true;
  } else if (al_has(seen, xao_t15_lit_key_name(al_head(al_head(es))))) {
    return false;
  } else {
    return xao_t15_keys_distinct_p(
      al_tail(es),
      al_put(seen, xao_t15_lit_key_name(al_head(al_head(es))), true)
    );
  }
}

/// True when every value other than the selected key's is pure and total, so dropping it is unobservable.
// local
[[nodiscard]] bool xao_t15_others_droppable_p(auto es, std::string kn, auto shadow, auto int_vars, auto impure_fns) {
  if (al_is_null(es)) {
    return true;
  } else if (al_equal(xao_t15_lit_key_name(al_head(al_head(es))), kn)) {
    return xao_t15_others_droppable_p(al_tail(es), kn, shadow, int_vars, impure_fns);
  } else if (al_truthy(xao_pure_expr_sh_p(al_tail(al_head(es)), shadow, impure_fns)) &&
    al_truthy(xao_total_expr_p(al_tail(al_head(es)), shadow, int_vars))) {
    return xao_t15_others_droppable_p(al_tail(es), kn, shadow, int_vars, impure_fns);
  } else {
    return false;
  }
}

/// Value stored under a runtime key name, or `'absent`.
// local
[[nodiscard]] AlVal xao_t15_entry_for(auto es, std::string kn) {
  if (al_is_null(es)) {
    return al_sym("absent");
  } else if (al_equal(xao_t15_lit_key_name(al_head(al_head(es))), kn)) {
    return al_tail(al_head(es));
  } else {
    return xao_t15_entry_for(al_tail(es), kn);
  }
}

/// Rewrite one candidate redex `(get M 'k)` / `(map-get M 'k)`: the selected value when every law condition holds,
/// else `'none`. Absent keys are never folded.
[[nodiscard]] AlVal xao_t15_litget_step(auto e, auto shadow, auto int_vars, auto impure_fns) {
  if (!(al_is_pair(e) &&
    al_truthy(al_member(al_head(e), sexp(al_sym("get"), al_sym("map-get")))) &&
    al_truthy(xao_list_len_eq(e, int64_t{3})) &&
    xao_t15_lit_key_p(al_nth(int64_t{2}, e)) &&
    (!xao_t15_litget_shadowed_p(shadow)))) {
    return al_sym("none");
  } else {
    const auto es = xao_t15_litmap_entries(al_head(al_tail(e)));
    const auto kn = xao_t15_lit_key_name(al_nth(int64_t{2}, e));
    if (al_eq(es, al_sym("bad"))) {
      return al_sym("none");
    } else if (!(xao_t15_keys_distinct_p(es, AlMap{}))) {
      return al_sym("none");
    } else if (al_eq(xao_t15_entry_for(es, kn), al_sym("absent"))) {
      return al_sym("none");
    } else if (!(xao_t15_others_droppable_p(es, kn, shadow, int_vars, impure_fns))) {
      return al_sym("none");
    } else {
      return xao_t15_entry_for(es, kn);
    }
  }
}

/// Binder symbols of a `let`/`let*`/`par-let` binding list.
// local
[[nodiscard]] AlVal xao_t15_let_binders(auto bs, auto shadow) {
  if (!al_is_pair(bs)) {
    return shadow;
  } else {
    const auto s = xao_bind_var_sym(al_head(bs));
    return xao_t15_let_binders(
      al_tail(bs),
      al_if(al_truthy(xao_non_nil_sym_p(s)), [&]() { return al_put(shadow, s, true); }, [&]() { return shadow; })
    );
  }
}

/// Every symbol bound by a `match` pattern (including record puns and default binders), entered as `'type`:
/// it shadows a builtin of that name without trusting it as a value.
// local
[[nodiscard]] AlVal xao_t15_pat_syms(auto p, auto shadow) {
  return xao_t15_add_type_syms(xao_collect_match_pat_vars(p, nullptr), shadow);
}

/// Marks a list of bound symbols as `'type` in `shadow` for the literal-get pass.
// local
[[nodiscard]] AlVal xao_t15_add_type_syms(auto vs, auto shadow) {
  if (al_is_null(vs)) {
    return shadow;
  } else {
    return xao_t15_add_type_syms(al_tail(vs), al_put(shadow, al_head(vs), al_sym("type")));
  }
}

/// Marks bound pattern symbols across all clauses of a `match` as `'type` in `shadow`.
// local
[[nodiscard]] AlVal xao_t15_cls_pat_syms(auto cls, auto shadow) {
  if (!al_is_pair(cls)) {
    return shadow;
  } else {
    const auto cl = al_head(cls);
    return xao_t15_cls_pat_syms(
      al_tail(cls),
      al_if(al_is_pair(cl), [&]() { return xao_t15_pat_syms(al_head(cl), shadow); }, [&]() { return shadow; })
    );
  }
}

/// Names a binding form introduces for its body (let binders, lambda / bind / mv-let parameters, match pattern
/// symbols), or nil for any other form.
[[nodiscard]] AlVal xao_t15_binder_names(auto e) {
  if (!(al_is_pair(e) && al_is_pair(al_tail(e)))) {
    return nullptr;
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("let"), al_sym("let*"), al_sym("par-let"))))) {
    return xao_t15_let_names(al_head(al_tail(e)), nullptr);
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("lambda"), al_sym("bind"), al_sym("mv-let"))))) {
    return xao_t15_param_names(al_head(al_tail(e)), nullptr);
  } else if (al_eq(al_head(e), al_sym("match"))) {
    return al_map_keys(xao_t15_cls_pat_syms(al_tail(al_tail(e)), AlMap{}));
  } else {
    return nullptr;
  }
}

/// Binder names of a let binding list.
// local
[[nodiscard]] AlVal xao_t15_let_names(auto bs, auto acc) {
  if (!al_is_pair(bs)) {
    return acc;
  } else {
    const auto s = xao_bind_var_sym(al_head(bs));
    return xao_t15_let_names(
      al_tail(bs),
      al_if(al_truthy(xao_non_nil_sym_p(s)), [&]() { return al_cons(s, acc); }, [&]() { return acc; })
    );
  }
}

/// Parameter names of a lambda / bind parameter list (type annotations are not names).
// local
[[nodiscard]] AlVal xao_t15_param_names(auto ps, auto acc) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    const auto s = xao_param_sym(al_head(ps));
    return xao_t15_param_names(
      al_tail(ps),
      al_if(al_truthy(xao_non_nil_sym_p(s)), [&]() { return al_cons(s, acc); }, [&]() { return acc; })
    );
  }
}

/// Integer facts in force inside a binding form's body: a rebound name loses its outer i64 fact.
[[nodiscard]] AlVal xao_t15_form_iv(auto e, auto int_vars) {
  return xao_intvars_del_syms(xao_t15_binder_names(e), int_vars);
}

/// Rewrite the forms of a list iteratively (O(1) stack across wide calls) under one shadow map and depth cap.
// local
[[nodiscard]] AlVal xao_t15_lg_list_loop(auto xs, auto orig, auto shadow, auto int_vars, auto impure_fns, int64_t depth, auto acc, int64_t cnt) {
  if (!al_is_pair(xs)) {
    return al_cons(al_if((cnt == int64_t{0}), [&]() { return orig; }, [&]() { return al_reverse(acc); }), cnt);
  } else {
    const auto a = xao_t15_lg_expr_d(al_head(xs), shadow, int_vars, impure_fns, depth);
    return xao_t15_lg_list_loop(
      al_tail(xs),
      orig,
      shadow,
      int_vars,
      impure_fns,
      depth,
      al_cons(al_head(a), acc),
      al_fx_add(cnt, al_tail(a))
    );
  }
}

/// Rewrite the forms of a list under one shadow map, returning `(new-list . count)`.
// local
[[nodiscard]] AlVal xao_t15_lg_list(auto xs, auto shadow, auto int_vars, auto impure_fns, int64_t depth) {
  return xao_t15_lg_list_loop(xs, xs, shadow, int_vars, impure_fns, depth, nullptr, int64_t{0});
}

/// Rewrite the bodies of `match` clauses iteratively (O(1) stack across wide match forms), each under its pattern's binders.
// local
[[nodiscard]] AlVal xao_t15_lg_clauses_loop(auto cls, auto orig, auto shadow, auto int_vars, auto impure_fns, int64_t depth, auto acc, int64_t cnt) {
  if (!al_is_pair(cls)) {
    return al_cons(al_if((cnt == int64_t{0}), [&]() { return orig; }, [&]() { return al_reverse(acc); }), cnt);
  } else {
    const auto cl = al_head(cls);
    const auto a = [&]() -> AlVal {
      if (al_is_pair(cl) && al_truthy(xao_proper_list_p(cl))) {
        const auto r = xao_t15_lg_list(
          al_tail(cl),
          xao_t15_pat_syms(al_head(cl), shadow),
          xao_intvars_del_syms(al_map_keys(xao_t15_pat_syms(al_head(cl), AlMap{})), int_vars),
          impure_fns,
          depth
        );
        return al_cons(al_if((al_tail(r) == int64_t{0}), [&]() { return cl; }, [&]() { return al_cons(al_head(cl), al_head(r)); }), al_tail(r));
      } else {
        return al_cons(cl, int64_t{0});
      }
    }();
    return xao_t15_lg_clauses_loop(
      al_tail(cls),
      orig,
      shadow,
      int_vars,
      impure_fns,
      depth,
      al_cons(al_head(a), acc),
      al_fx_add(cnt, al_tail(a))
    );
  }
}

/// Rewrite the bodies of `match` clauses, each under its pattern's binders.
// local
[[nodiscard]] AlVal xao_t15_lg_clauses(auto cls, auto shadow, auto int_vars, auto impure_fns, int64_t depth) {
  return xao_t15_lg_clauses_loop(
    cls,
    cls,
    shadow,
    int_vars,
    impure_fns,
    depth,
    nullptr,
    int64_t{0}
  );
}

/// Rewrite a binding form whose binders (in `binder-part`) shadow names for the remaining subforms.
// local
[[nodiscard]] AlVal xao_t15_lg_binding(auto e, int64_t nskip, auto sh2, [[maybe_unused]] auto shadow, auto int_vars, auto impure_fns, int64_t depth) {
  const auto head = xao_t15_take(e, nskip);
  const auto tailf = xao_t15_drop(e, nskip);
  const auto r = xao_t15_lg_list(tailf, sh2, int_vars, impure_fns, depth);
  if (al_tail(r) == int64_t{0}) {
    return al_cons(e, int64_t{0});
  } else {
    return al_cons(xao_append_fast(head, al_head(r)), al_tail(r));
  }
}

/// First `n` elements of a list.
// local
[[nodiscard]] AlVal xao_t15_take(auto xs, int64_t n) {
  if ((n <= int64_t{0}) || (!al_is_pair(xs))) {
    return nullptr;
  } else {
    return al_cons(al_head(xs), xao_t15_take(al_tail(xs), al_fx_sub(n, int64_t{1})));
  }
}

/// The list after its first `n` elements.
// local
[[nodiscard]] AlVal xao_t15_drop(auto xs, int64_t n) {
  if ((n <= int64_t{0}) || (!al_is_pair(xs))) {
    return xs;
  } else {
    return xao_t15_drop(al_tail(xs), al_fx_sub(n, int64_t{1}));
  }
}

/// Depth-bounded literal-get rewriter (capped at depth 512 so hostile deep ASTs stay untouched without stack overflow).
[[nodiscard]] AlVal xao_t15_lg_expr_d(auto e, auto shadow, auto int_vars, auto impure_fns, int64_t depth) {
  if (depth >= int64_t{512}) {
    return al_cons(e, int64_t{0});
  } else if (!(al_is_pair(e) && al_truthy(xao_proper_list_p(e)))) {
    return al_cons(e, int64_t{0});
  } else if (!al_is_sym(al_head(e))) {
    return xao_t15_lg_list(e, shadow, int_vars, impure_fns, al_fx_add(depth, int64_t{1}));
  } else if (al_eq(al_head(e), al_sym("pack-dyn"))) {
    return xao_t18b_litget_pack_d(e, shadow, int_vars, impure_fns, al_fx_add(depth, int64_t{1}));
  } else if (xao_t15_lg_opaque_head_p(al_head(e))) {
    return al_cons(e, int64_t{0});
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("let"), al_sym("let*"), al_sym("par-let"))))) {
    if (al_is_pair(al_tail(e))) {
      return xao_t15_lg_binding(
        e,
        int64_t{2},
        xao_t15_let_binders(al_head(al_tail(e)), shadow),
        shadow,
        xao_t15_form_iv(e, int_vars),
        impure_fns,
        al_fx_add(depth, int64_t{1})
      );
    } else {
      return al_cons(e, int64_t{0});
    }
  } else if (al_eq(al_head(e), al_sym("lambda"))) {
    if (al_is_pair(al_tail(e)) && al_truthy(xao_proper_list_p(al_head(al_tail(e))))) {
      return xao_t15_lg_binding(
        e,
        int64_t{2},
        xao_shadow_add_params(al_head(al_tail(e)), shadow),
        shadow,
        xao_t15_form_iv(e, int_vars),
        impure_fns,
        al_fx_add(depth, int64_t{1})
      );
    } else {
      return al_cons(e, int64_t{0});
    }
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("bind"), al_sym("mv-let"))))) {
    if (al_is_pair(al_tail(e)) &&
      al_is_pair(al_tail(al_tail(e))) &&
      al_truthy(xao_proper_list_p(al_head(al_tail(e))))) {
      return xao_t15_lg_binding(
        e,
        int64_t{3},
        xao_shadow_add_params(al_head(al_tail(e)), shadow),
        shadow,
        xao_t15_form_iv(e, int_vars),
        impure_fns,
        al_fx_add(depth, int64_t{1})
      );
    } else {
      return al_cons(e, int64_t{0});
    }
  } else if (al_eq(al_head(e), al_sym("match"))) {
    if (al_is_pair(al_tail(e))) {
      const auto s = xao_t15_lg_expr_d(
        al_head(al_tail(e)),
        shadow,
        int_vars,
        impure_fns,
        al_fx_add(depth, int64_t{1})
      );
      const auto c = xao_t15_lg_clauses(
        al_tail(al_tail(e)),
        shadow,
        int_vars,
        impure_fns,
        al_fx_add(depth, int64_t{1})
      );
      if ((al_tail(s) == int64_t{0}) && (al_tail(c) == int64_t{0})) {
        return al_cons(e, int64_t{0});
      } else {
        return al_cons(al_cons(al_sym("match"), al_cons(al_head(s), al_head(c))), al_fx_add(al_tail(s), al_tail(c)));
      }
    } else {
      return al_cons(e, int64_t{0});
    }
  } else if (al_has(shadow, al_head(e))) {
    const auto r = xao_t15_lg_list(al_tail(e), shadow, int_vars, impure_fns, al_fx_add(depth, int64_t{1}));
    if (al_tail(r) == int64_t{0}) {
      return al_cons(e, int64_t{0});
    } else {
      return al_cons(al_cons(al_head(e), al_head(r)), al_tail(r));
    }
  } else {
    const auto v = xao_t15_litget_step(e, shadow, int_vars, impure_fns);
    if (al_eq(v, al_sym("none"))) {
      const auto r = xao_t15_lg_list(al_tail(e), shadow, int_vars, impure_fns, al_fx_add(depth, int64_t{1}));
      if (al_tail(r) == int64_t{0}) {
        return al_cons(e, int64_t{0});
      } else {
        return al_cons(al_cons(al_head(e), al_head(r)), al_tail(r));
      }
    } else {
      const auto r = xao_t15_lg_expr_d(v, shadow, int_vars, impure_fns, al_fx_add(depth, int64_t{1}));
      return al_cons(al_head(r), al_fx_add(al_tail(r), int64_t{1}));
    }
  }
}

/// Rewrite literal-get redexes bottom-up inside one expression, tracking the binders of `let`, `let*`, `par-let`,
/// `lambda`, `bind`, `mv-let` and `match`; quoted data and the forms the optimizer never enters are left alone.
/// Returns `(new-expr . count)`.
[[nodiscard]] AlVal xao_t15_lg_expr(auto e, auto shadow, auto int_vars, auto impure_fns) {
  return xao_t15_lg_expr_d(e, shadow, int_vars, impure_fns, int64_t{0});
}

/// Shadow map in force for the subforms of `e`: the outer map extended by every binder `e` introduces when it is a
/// binding form. The verifier uses it for all subforms; the rewriter never rewrites the subforms outside a binder's
/// scope (initializers, producers), so a verified rewrite always lies inside the scope this map describes.
[[nodiscard]] AlVal xao_t15_form_shadow(auto e, auto shadow) {
  if (!(al_is_pair(e) && al_is_pair(al_tail(e)))) {
    return shadow;
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("let"), al_sym("let*"), al_sym("par-let"))))) {
    return xao_t15_let_binders(al_head(al_tail(e)), shadow);
  } else if (al_truthy(al_member(al_head(e), sexp(al_sym("lambda"), al_sym("bind"), al_sym("mv-let"))))) {
    if (al_truthy(xao_proper_list_p(al_head(al_tail(e))))) {
      return xao_shadow_add_params(al_head(al_tail(e)), shadow);
    } else {
      return shadow;
    }
  } else if (al_eq(al_head(e), al_sym("match"))) {
    return xao_t15_cls_pat_syms(al_tail(al_tail(e)), shadow);
  } else {
    return shadow;
  }
}

/// Heads whose subforms the literal-get rewriter never enters.
[[nodiscard]] bool xao_t15_lg_opaque_head_p(auto h) {
  return (al_is_sym(h) &&
    (!(al_is_null(al_member(h, sexp(
      al_sym("quote"),
      al_sym("quasiquote"),
      al_sym("unquote"),
      al_sym("unquote-splicing"),
      al_sym("->>"),
      al_sym("module"),
      al_sym("import"),
      al_sym("defvar"),
      al_sym("defmacro"),
      al_sym("recv-match"),
      al_sym("if-some"),
      al_sym("when-some"),
      al_sym("if-match"),
      al_sym("when-match")
    ))))));
}

/// Apply the literal-get law to a def body (a list of forms), returning `(new-body . count)`. The law is disabled
/// outright when any law builtin is shadowed at the def's scope (a parameter or a top-level definition).
[[nodiscard]] AlVal xao_t15_litget_body(auto body, auto shadow, auto int_vars, auto impure_fns) {
  if (xao_t15_litget_shadowed_p(shadow)) {
    return al_cons(body, int64_t{0});
  } else {
    return xao_t15_lg_list(body, shadow, int_vars, impure_fns, int64_t{0});
  }
}

/// Sentinel entry in the builtin-law name map that enables the literal-get law. Its space-led name can never be a
/// law name (custom law names that start with a space are rejected), and it is added only outside both certifying
/// paths (`--emit-lean-proof` and `--equiv-orig`).
[[nodiscard]] AlVal xao_t15_litget_flag() {
  return al_sym(" litget");
}

/// True when the literal-get law may run for a def: never under the Lean-certificate mode and only when enabled.
[[nodiscard]] bool xao_t15_litget_on_p(bool require_lean_cert, auto bmap) {
  return ((!require_lean_cert) && (!al_is_null(bmap)) && al_has(bmap, xao_t15_litget_flag()));
}

/// One `(:type Name T)` associated type binding of an impl body.
[[nodiscard]] bool xao_t15_assoc_binding_p(auto m) {
  return (al_is_pair(m) &&
    al_truthy(xao_proper_list_p(m)) &&
    al_truthy(xao_list_len_eq(m, int64_t{3})) &&
    xao_t15_sym_is_p(al_head(m), ":type") &&
    xao_t15_tvar_p(al_head(al_tail(m))));
}

/// Impl members without their associated type bindings, which are declarations rather than calls (so the macro
/// guard must not read them as top-level macro invocations).
[[nodiscard]] AlVal xao_t15_drop_assoc_bindings(auto ms) {
  if (!al_is_pair(ms)) {
    return nullptr;
  } else if (xao_t15_assoc_binding_p(al_head(ms))) {
    return xao_t15_drop_assoc_bindings(al_tail(ms));
  } else {
    return al_cons(al_head(ms), xao_t15_drop_assoc_bindings(al_tail(ms)));
  }
}

