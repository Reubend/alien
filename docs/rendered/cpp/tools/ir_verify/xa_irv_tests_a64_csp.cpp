// [Alien pure view (cpp) | 70 fns, 0 structs | 3 effectful]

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
template <typename C, typename I> inline auto al_nth(const C& c, const I& i) { return al_at(c, i); }
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline AlVal al_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }

[[nodiscard]] std::vector<AlVal> xav_a64_csp_subst_acc(std::vector<AlVal> xs, AlVal old, std::vector<AlVal> new_, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xav_a64_pos_r703_cases();
[[nodiscard]] std::vector<AlVal> xav_a64_csp_andbm_gap_dump(std::string fname, bool clob_src_p);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_r5ub_dump(std::string fname, bool fix_p, int64_t step, bool spill_gc_p);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_lit_i64_dump(std::string fname, int64_t w, bool reload_p);
[[nodiscard]] std::vector<AlVal> xav_a64_r14_phi_dump(std::string prefix, AlSym mode);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_pos_r1074_cases();
[[nodiscard]] std::vector<AlVal> xav_a64_csp_drop_n(std::vector<AlVal> xs, int64_t k);
[[nodiscard]] std::string xav_a64_csp_far_binds(int64_t i, std::vector<AlVal> acc);
[[nodiscard]] std::string xav_a64_csp_far_uses(int64_t i, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_set_nth(std::vector<AlVal> xs, int64_t i, auto x);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_set_nth_acc(std::vector<AlVal> xs, int64_t i, auto x, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_take_n(std::vector<AlVal> xs, int64_t k);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_upd_ent(std::vector<AlVal> form, int64_t e, std::function<std::vector<AlVal>(std::vector<AlVal>)> f);
[[nodiscard]] int64_t xav_a64_csp_find(std::vector<AlVal> v, int64_t i, int64_t step, std::function<bool(std::vector<AlVal>)> p);
[[nodiscard]] std::vector<AlVal> xav_a64_csp_lmap(std::function<AlVal(AlVal)> f, AlVal xs);
[[nodiscard]] int64_t xav_a64_csp_rnum(std::string s);
[[nodiscard]] AlVal xav_a64_csp_real_dump(std::string comp, std::string td, std::string nm, std::string src, bool o2);

/// Build a `-v2` AArch64 MIR dump of one entry `(fname ngc 80 t insts nil ev)` without AIR-L.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_v2(std::string fname, int64_t ngc, std::vector<AlVal> insts, AlVal ev) {
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump-v2"),
    "a64-test",
    nullptr,
    nullptr,
    al_list(al_list(fname, ngc, int64_t{80}, true, insts, nullptr, ev)),
  };
}

/// `(IDX ORIGIN SP)` records of every call of `v` from `i`, re-derived by xav-a64-csp-origin.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_t_calls(std::vector<AlVal> v, int64_t i, std::vector<AlVal> acc) {
  if (i >= al_len(v)) {
    return al_reverse(acc);
  } else if (al_truthy(al_member(al_head(al_at(v, i)), sexp(al_sym("bl"), al_sym("blr"))))) {
    const auto o = xav_a64_csp_origin(v, i, al_len(v));
    return xav_a64_csp_t_calls(
      v,
      al_fx_add(i, int64_t{1}),
      al_cons(al_list(i, al_head(al_parse_lisp(al_head(o))), al_tail(o)), acc)
    );
  } else {
    return xav_a64_csp_t_calls(v, al_fx_add(i, int64_t{1}), acc);
  }
}

/// Evidence element of machine-only `insts` re-derived with the verifier's own rules (empty binding, no site).
[[nodiscard]] std::vector<AlVal> xav_a64_csp_t_ev(std::vector<AlVal> insts) {
  const auto v = al_vec_from_list(insts);
  const auto fr = xav_a64_csp_frame(v);
  return std::vector<AlVal>{
    al_sym("ev"),
    int64_t{1},
    al_list(
      al_sym("csp-v1"),
      al_head(fr),
      al_tail(fr),
      sexp(al_sym("imap")),
      sexp(al_sym("def")),
      sexp(al_sym("use")),
      al_cons(al_sym("calls"), xav_a64_csp_t_calls(v, int64_t{0}, {}))
    ),
  };
}

/// `-v2` dump of `insts` with its derived evidence.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_t_dump(std::string fname, int64_t ngc, std::vector<AlVal> insts) {
  return xav_a64_csp_v2(fname, ngc, insts, xav_a64_csp_t_ev(insts));
}

/// `xs` with the first element equal to `old` replaced by the elements of `new` (none: deleted).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_subst(std::vector<AlVal> xs, AlVal old, std::vector<AlVal> new_) {
  return xav_a64_csp_subst_acc(xs, old, new_, {});
}

/// Tail loop of xav-a64-csp-subst with the passed prefix reversed on `acc`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_subst_acc(std::vector<AlVal> xs, AlVal old, std::vector<AlVal> new_, std::vector<AlVal> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(xs), old)) {
    return al_append(al_reverse(acc), al_append(new_, al_tail(xs)));
  } else {
    return xav_a64_csp_subst_acc(al_tail(xs), old, new_, al_cons(al_head(xs), acc));
  }
}

/// `ev` (an `(ev 1 (csp-v1 ...))` element) with its csp-v1 section transformed by `f`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_map_sec(std::vector<AlVal> ev, std::function<std::vector<AlVal>(std::vector<AlVal>)> f) {
  return std::vector<AlVal>{al_sym("ev"), int64_t{1}, f(al_nth(int64_t{2}, ev))};
}

/// `trap user` fixture: two staged arguments, `bl rt_b_error`, the stage scrub and the forwarding epilogue.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_f_trapu(std::string fname) {
  return al_append(al_list(al_list(al_sym("lbl"), fname)), sexp(
    sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    sexp(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    sexp(al_sym("bcond"), "ls", "rt_sb_stack_err"),
    sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{5}, int64_t{0}),
    sexp(al_sym("movz"), int64_t{17}, int64_t{7}, int64_t{0}),
    sexp(al_sym("stp-off"), int64_t{17}, int64_t{16}, int64_t{29}, int64_t{-2}),
    sexp(al_sym("stp-off"), int64_t{17}, int64_t{17}, int64_t{29}, int64_t{-4}),
    sexp(al_sym("stp-off"), int64_t{17}, int64_t{17}, int64_t{29}, int64_t{-6}),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    sexp(al_sym("bcond"), "le", int64_t{7}),
    sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    sexp(al_sym("ret")),
    sexp(al_sym("lbl"), int64_t{7}),
    sexp(al_sym("adr-lbl-add"), int64_t{2}, "xstr_9", int64_t{2}),
    sexp(al_sym("stp-off"), int64_t{2}, int64_t{0}, int64_t{29}, int64_t{-5}),
    sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
    sexp(al_sym("movz"), int64_t{0}, int64_t{3}, int64_t{0}),
    sexp(al_sym("sub-i"), int64_t{1}, int64_t{29}, int64_t{40}),
    sexp(al_sym("bl"), "rt_b_error"),
    sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    sexp(al_sym("stp-off"), int64_t{16}, int64_t{16}, int64_t{29}, int64_t{-4}),
    sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-40}),
    sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{224}),
    sexp(al_sym("cmp-r"), int64_t{16}, int64_t{29}),
    sexp(al_sym("bcond"), "ne", int64_t{10}),
    sexp(al_sym("ldr-x"), int64_t{16}, int64_t{29}, int64_t{0}),
    sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
    sexp(al_sym("lbl"), int64_t{10}),
    sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    sexp(al_sym("ret"))
  ));
}

/// Divide fixture: the hot `sdiv` / `msub` remainder with frameless `rt_div_zero` noreturn trap pads.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_f_div(std::string fname) {
  return al_append(al_list(al_list(al_sym("lbl"), fname)), sexp(
    sexp(al_sym("ldr-x"), int64_t{16}, int64_t{28}, int64_t{504}),
    sexp(al_sym("cmp-sp"), int64_t{31}, int64_t{16}),
    sexp(al_sym("bcond"), "ls", "rt_sb_stack_err"),
    sexp(al_sym("cbz"), int64_t{1}, int64_t{13}),
    sexp(al_sym("sbfm"), int64_t{0}, int64_t{0}, int64_t{3}, int64_t{63}),
    sexp(al_sym("sbfm"), int64_t{2}, int64_t{1}, int64_t{3}, int64_t{63}),
    sexp(al_sym("cbz"), int64_t{2}, int64_t{16}),
    sexp(al_sym("sdiv"), int64_t{3}, int64_t{0}, int64_t{2}),
    sexp(al_sym("msub"), int64_t{0}, int64_t{3}, int64_t{2}, int64_t{0}),
    sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{61}, int64_t{60}),
    sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}),
    sexp(al_sym("ret")),
    sexp(al_sym("lbl"), int64_t{13}),
    sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    sexp(al_sym("bl"), "rt_div_zero"),
    sexp(al_sym("brk"), int64_t{0}),
    sexp(al_sym("lbl"), int64_t{16}),
    sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    sexp(al_sym("bl"), "rt_div_zero"),
    sexp(al_sym("brk"), int64_t{0})
  ));
}

/// The trap-user fixture with `ins` inserted after its counted prologue (before `(cmp-i 0 0)`).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_f_body(std::string fname, std::vector<AlVal> ins) {
  return xav_a64_csp_subst(
    xav_a64_csp_f_trapu(fname),
    sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
    al_append(ins, sexp(sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0})))
  );
}

/// The trap-user fixture with an explicit, continuing `rt_b_error` call followed by `ins`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_f_call(std::string fname, std::vector<AlVal> ins) {
  return xav_a64_csp_subst(
    xav_a64_csp_f_trapu(fname),
    sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    al_append(ins, sexp(
      sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
      sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0})
    ))
  );
}

/// Positive machine-only csp-v1 fixtures.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_pos_cases() {
  return al_append(xav_a64_csp_pos_r1074_cases(), al_append(al_list(
    al_list(
      "a64-csp-pos-trap-user",
      nullptr,
      xav_a64_csp_t_dump("xfn_csp3", int64_t{5}, xav_a64_csp_f_trapu("xfn_csp3"))
    ),
    al_list(
      "a64-csp-pos-trap-user-far-scrub",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_csp3f",
        int64_t{5},
        xav_a64_csp_subst(
          xav_a64_csp_f_trapu("xfn_csp3f"),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-40}),
          sexp(
            sexp(al_sym("sub-i"), int64_t{17}, int64_t{29}, int64_t{40}),
            sexp(al_sym("str-x"), int64_t{16}, int64_t{17}, int64_t{0})
          )
        )
      )
    ),
    al_list(
      "a64-pos-x27-dyn-bounded-aligned",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_dyn_ok",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_dyn_ok"),
          sexp(al_sym("movz"), int64_t{16}, int64_t{8192}, int64_t{1}),
          sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
          sexp(al_sym("bcond"), "hi", ".Lslow"),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{0}),
          sexp(al_sym("bcond"), "gt", ".Lnz"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
          sexp(al_sym("lbl"), ".Lnz"),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{7}),
          sexp(al_sym("and-bm"), int64_t{0}, int64_t{0}, int64_t{61}, int64_t{60}),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Lslow"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Lslow"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-csp-pos-div-trap",
      nullptr,
      xav_a64_csp_t_dump("xfn_csp4", int64_t{0}, xav_a64_csp_f_div("xfn_csp4"))
    ),
    al_list(
      "a64-csp-pos-x16-across-lbl",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_csp7",
        int64_t{5},
        xav_a64_csp_f_body(
          "xfn_csp7",
          sexp(
            sexp(al_sym("movz"), int64_t{16}, int64_t{9}, int64_t{0}),
            sexp(al_sym("lbl"), int64_t{98}),
            sexp(al_sym("mov-rr"), int64_t{3}, int64_t{16})
          )
        )
      )
    ),
    al_list(
      "a64-csp-pos-frame-store",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_csp6",
        int64_t{5},
        xav_a64_csp_f_body(
          "xfn_csp6",
          sexp(
            sexp(al_sym("sub-i"), int64_t{8}, int64_t{29}, int64_t{24}),
            sexp(al_sym("stur-x"), int64_t{0}, int64_t{8}, int64_t{0})
          )
        )
      )
    ),
    al_list(
      "a64-csp-pos-air-rt-b-error",
      nullptr,
      xav_a64_csp_t_dump("xfn_csp5", int64_t{5}, xav_a64_csp_f_call("xfn_csp5", {}))
    ),
    al_list(
      "a64-r14-pos-counted-nil-root",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r14p1",
        int64_t{3},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14p1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{16}, int64_t{16}, int64_t{29}, int64_t{-4}),
          sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", ".Lskip"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("stur-x"), int64_t{19}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r14-pos-fixnum-guard-mul",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r14p2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14p2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", ".Lskip"),
          sexp(al_sym("movz"), int64_t{11}, int64_t{3}, int64_t{0}),
          sexp(al_sym("mul"), int64_t{19}, int64_t{0}, int64_t{11}),
          sexp(al_sym("stur-x"), int64_t{19}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r14-pos-neon-nil-fill",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r14p3",
        int64_t{5},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14p3"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{64}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{5}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{31}, int64_t{16}),
          sexp(al_sym("stp-q-off"), int64_t{31}, int64_t{31}, int64_t{29}, int64_t{-3}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-csp-pos-lit-i64",
      nullptr,
      xav_a64_csp_lit_i64_dump("xfn_liti64_ok", int64_t{40}, true)
    ),
    al_list(
      "a64-r14-pos-air-phi-fixret",
      nullptr,
      xav_a64_r14_phi_dump("xfn_phip", al_sym("ok"))
    ),
    al_list(
      "a64-r14-pos-ubfiz-shift3",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r525p1",
        int64_t{6},
        sexp(
          sexp(al_sym("lbl"), "xfn_r525p1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{64}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{6}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{16}, int64_t{16}, int64_t{29}, int64_t{-4}),
          sexp(al_sym("stp-off"), int64_t{16}, int64_t{16}, int64_t{29}, int64_t{-6}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-56}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{5}, int64_t{0}),
          sexp(al_sym("ubfm"), int64_t{1}, int64_t{1}, int64_t{61}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-56}),
          sexp(al_sym("bl"), "rt_fbip_i64_vec_ecc"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r14-pos-sbfm-keeps-gpr-tag",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r525p2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r525p2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("and-bm"), int64_t{10}, int64_t{2}, int64_t{0}, int64_t{2}),
          sexp(al_sym("sbfm"), int64_t{11}, int64_t{3}, int64_t{3}, int64_t{63}),
          sexp(al_sym("cbnz"), int64_t{10}, ".Lskip"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{2}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r14-pos-popcnt-fixret",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r525p3",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r525p3"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_i64_popcnt"),
          sexp(al_sym("add-r"), int64_t{19}, int64_t{0}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r14-pos-ccmp-fixnum-guard",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r581p1",
        int64_t{3},
        sexp(
          sexp(al_sym("lbl"), "xfn_r581p1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("stp-off"), int64_t{21}, int64_t{20}, int64_t{29}, int64_t{-4}),
          sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
          sexp(al_sym("tst-bm"), int64_t{19}, int64_t{0}, int64_t{2}),
          sexp(al_sym("ccmp-i"), int64_t{19}, int64_t{0}, int64_t{4}, "eq"),
          sexp(al_sym("bcond"), "le", ".Lskip"),
          sexp(al_sym("sbfm"), int64_t{1}, int64_t{19}, int64_t{3}, int64_t{63}),
          sexp(al_sym("mul"), int64_t{1}, int64_t{1}, int64_t{19}),
          sexp(al_sym("add-r-lsl"), int64_t{21}, int64_t{1}, int64_t{1}, int64_t{1}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldp-off"), int64_t{20}, int64_t{19}, int64_t{29}, int64_t{-3}),
          sexp(al_sym("ldur-x"), int64_t{21}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r14-pos-x25-copy-fixnum-guard",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r581p2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r581p2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("stur-x"), int64_t{25}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("mov-rr"), int64_t{25}, int64_t{2}),
          sexp(al_sym("tst-bm"), int64_t{2}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", ".Lskip"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{25}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("ldur-x"), int64_t{25}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r672-pos-tcb-store-keeps-slot-alias",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r672p1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r672p1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{200}),
          sexp(al_sym("tst-bm"), int64_t{1}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{2}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{2}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r672-pos-movz-csel-pfix",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r672p2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r672p2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
          sexp(al_sym("csel"), int64_t{0}, int64_t{0}, int64_t{2}, "eq"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r672-pos-orrbm-tag0-gcslot",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r672p3",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r672p3"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("orr-bm"), int64_t{16}, int64_t{31}, int64_t{61}, int64_t{51}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    )
  ), xav_a64_pos_r703_cases()));
}

/// Build an AIR-bound `-v2` dump with a verified all-fixnum quote vector `xq_r703` for R703 bounds-checked load fixtures.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r703_fxv_dump(std::string fname, std::vector<AlVal> tail) {
  const auto ins = al_append(al_append(al_list(
    al_list(al_sym("lbl"), fname),
    sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
    sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
    sexp(al_sym("adr-ldr-x"), int64_t{0}, "xq_r703")
  ), tail), sexp(
    sexp(al_sym("lbl"), ".Lskip"),
    sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
    sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    sexp(al_sym("ret"))
  ));
  const auto ni = xav_list_len(ins);
  const auto ci = xav_list_len(
    al_append(al_list(
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    ), tail)
  );
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump-v2"),
    "a64-r703fxv",
    nullptr,
    al_list(
      al_sym("air-module"),
      al_sym("m"),
      al_list(
        al_sym("data"),
        al_sym("v_r703"),
        al_sym("vec"),
        std::vector<AlVal>{int64_t{8}, int64_t{16}, int64_t{24}}
      ),
      al_list(
        al_sym("func"),
        al_sym(fname),
        sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("b"), al_sym("val"))),
          sexp(
            al_sym("="),
            sexp(al_sym("q"), al_sym("val")),
            sexp(al_sym("h.const"), sexp(al_sym("data"), al_sym("v_r703")))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("q"),
              al_sym("b")
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      )
    ),
    al_list(
      al_list(
        fname,
        int64_t{2},
        int64_t{48},
        true,
        ins,
        nullptr,
        al_list(
          al_sym("ev"),
          int64_t{1},
          al_list(
            al_sym("csp-v1"),
            int64_t{2},
            int64_t{7},
            al_list(
              al_sym("imap"),
              al_list(al_sym("fn"), fname),
              al_list(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{8}, int64_t{9}),
              al_list(int64_t{0}, int64_t{1}, al_sym("main"), int64_t{9}, ci),
              al_list(int64_t{0}, int64_t{2}, al_sym("main"), ci, ni)
            ),
            al_list(
              al_sym("def"),
              sexp("a", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x0"),
              sexp("b", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1"),
              sexp("q", sexp(sexp(al_sym("main"), int64_t{8}, int64_t{0})), "x0"),
              al_list(
                "r",
                al_list(al_list(al_sym("main"), al_fx_sub(ci, int64_t{1}), int64_t{0})),
                "x0"
              )
            ),
            sexp(al_sym("use")),
            al_list(
              al_sym("calls"),
              al_list(
                al_fx_sub(ci, int64_t{1}),
                sexp(al_sym("air"), int64_t{0}, int64_t{1}, al_sym("main")),
                int64_t{1}
              )
            )
          ),
          al_list(al_sym("air-fn"), fname),
          sexp(
            al_sym("tier2-v1"),
            sexp(
              al_sym("sig"),
              sexp(al_sym("params"), al_sym("val"), al_sym("val")),
              sexp(al_sym("rets"), al_sym("val")),
              al_sym("legacy")
            ),
            sexp(
              al_sym("layout"),
              sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
              sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
            ),
            int64_t{0},
            int64_t{0},
            sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
            sexp(al_sym("calls"))
          )
        )
      )
    ),
  };
}

/// Build an AIR-bound 2-fn `-v2` dump testing GFP `raw-mv` fixnum return propagation into A-CSP (`x23` across safepoint).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r703_rawmv_dump(std::string fname, bool nonfix_p) {
  const auto cnm = al_cat(fname, "_cal");
  const auto cins = al_list(
    al_list(al_sym("lbl"), cnm),
    sexp(al_sym("cbnz"), int64_t{1}, ".Lb1"),
    sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
    sexp(al_sym("movz"), int64_t{1}, int64_t{16}, int64_t{0}),
    sexp(al_sym("ret")),
    sexp(al_sym("lbl"), ".Lb1"),
    sexp(al_sym("movz"), int64_t{0}, int64_t{8}, int64_t{0}),
    al_if(nonfix_p, [&]() { return sexp(al_sym("mov-rr"), int64_t{1}, int64_t{0}); }, [&]() { return sexp(al_sym("movz"), int64_t{1}, int64_t{24}, int64_t{0}); }),
    sexp(al_sym("ret"))
  );
  const auto minss = al_list(
    al_list(al_sym("lbl"), fname),
    sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
    sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
    sexp(al_sym("stur-x"), int64_t{23}, int64_t{29}, int64_t{-40}),
    sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
    al_list(al_sym("bl"), cnm),
    sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
    sexp(al_sym("mov-rr"), int64_t{23}, int64_t{1}),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{19}),
    sexp(al_sym("mov-rr"), int64_t{1}, int64_t{19}),
    sexp(al_sym("bl"), "rt_b_cons"),
    sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{19}),
    sexp(al_sym("bl"), "rt_b_cons"),
    sexp(al_sym("add-i"), int64_t{0}, int64_t{23}, int64_t{8}),
    sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
    sexp(al_sym("ldur-x"), int64_t{23}, int64_t{29}, int64_t{-40}),
    sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    sexp(al_sym("ret"))
  );
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump-v2"),
    "a64-r703mv",
    nullptr,
    al_list(
      al_sym("air-module"),
      al_sym("m"),
      al_list(
        al_sym("func"),
        al_sym(cnm),
        sexp(sexp(al_sym("p"), al_sym("val")), sexp(al_sym("c"), al_sym("b1"))),
        al_sym("->"),
        sexp(al_sym("val"), al_sym("val")),
        sexp(al_sym("attrs"), al_sym("raw-mv")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("p"), al_sym("val")), sexp(al_sym("c"), al_sym("b1"))),
          sexp(al_sym("br"), al_sym("c"), al_sym("b1"), al_sym("b0"))
        ),
        sexp(
          al_sym("block"),
          al_sym("b0"),
          nullptr,
          sexp(
            al_sym("="),
            sexp(al_sym("a"), al_sym("val")),
            sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{1})),
            sexp(al_sym("facts"), al_sym("fix"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("b"), al_sym("val")),
            sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{2})),
            sexp(al_sym("facts"), al_sym("fix"))
          ),
          sexp(al_sym("ret"), al_sym("a"), al_sym("b"))
        ),
        [&]() -> AlVal {
          if (nonfix_p) {
            return sexp(
              al_sym("block"),
              al_sym("b1"),
              nullptr,
              sexp(
                al_sym("="),
                sexp(al_sym("a2"), al_sym("val")),
                sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{1})),
                sexp(al_sym("facts"), al_sym("fix"))
              ),
              sexp(al_sym("ret"), al_sym("a2"), al_sym("p"))
            );
          } else {
            return sexp(
              al_sym("block"),
              al_sym("b1"),
              nullptr,
              sexp(
                al_sym("="),
                sexp(al_sym("a2"), al_sym("val")),
                sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{1})),
                sexp(al_sym("facts"), al_sym("fix"))
              ),
              sexp(
                al_sym("="),
                sexp(al_sym("b2"), al_sym("val")),
                sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{3})),
                sexp(al_sym("facts"), al_sym("fix"))
              ),
              sexp(al_sym("ret"), al_sym("a2"), al_sym("b2"))
            );
          }
        }()
      ),
      al_list(
        al_sym("func"),
        al_sym(fname),
        sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("c"), al_sym("b1"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        al_list(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("c"), al_sym("b1"))),
          al_list(
            al_sym("="),
            sexp(sexp(al_sym("r0"), al_sym("val")), sexp(al_sym("r1"), al_sym("val"))),
            al_list(al_sym("call"), al_list(al_sym("sym"), al_sym(cnm)), al_sym("x"), al_sym("c")),
            sexp(al_sym("attr"), al_sym("mv-exact"), true),
            sexp(
              al_sym("attr"),
              al_sym("abi"),
              sexp(
                sexp(al_sym("raw-mv")),
                sexp(al_sym("params"), "val", "b1"),
                sexp(al_sym("rets"), "val", "val")
              )
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("b1"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("r1"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("k"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("x")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("k2"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("x"),
              al_sym("r1")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("b2"), al_sym("i64")),
            sexp(al_sym("l.add"), al_sym("b1"), sexp(al_sym("i"), int64_t{8}))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("v"), al_sym("val")),
            sexp(al_sym("l.fix.word"), al_sym("b2")),
            sexp(al_sym("attr"), al_sym("tag0"), true)
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    ),
    al_list(
      al_list(
        cnm,
        int64_t{0},
        int64_t{16},
        true,
        cins,
        nullptr,
        al_list(
          al_sym("ev"),
          int64_t{1},
          al_list(
            al_sym("csp-v1"),
            int64_t{0},
            int64_t{-1},
            al_append(al_list(
              al_sym("imap"),
              al_list(al_sym("fn"), cnm),
              sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{1}, int64_t{2}),
              sexp(int64_t{1}, int64_t{0}, al_sym("main"), int64_t{2}, int64_t{3}),
              sexp(int64_t{1}, int64_t{1}, al_sym("main"), int64_t{3}, int64_t{4}),
              sexp(int64_t{1}, int64_t{2}, al_sym("main"), int64_t{4}, int64_t{5}),
              sexp(int64_t{2}, int64_t{0}, al_sym("main"), int64_t{5}, int64_t{7})
            ), [&]() -> AlVal {
              if (nonfix_p) {
                return sexp(sexp(int64_t{2}, int64_t{1}, al_sym("main"), int64_t{7}, int64_t{9}));
              } else {
                return sexp(
                  sexp(int64_t{2}, int64_t{1}, al_sym("main"), int64_t{7}, int64_t{8}),
                  sexp(int64_t{2}, int64_t{2}, al_sym("main"), int64_t{8}, int64_t{9})
                );
              }
            }()),
            [&]() -> AlVal {
              if (nonfix_p) {
                return sexp(
                  al_sym("def"),
                  sexp("p", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x0"),
                  sexp("c", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1"),
                  sexp("a", sexp(sexp(al_sym("main"), int64_t{2}, int64_t{0})), "x0"),
                  sexp("b", sexp(sexp(al_sym("main"), int64_t{3}, int64_t{0})), "x1"),
                  sexp("a2", sexp(sexp(al_sym("main"), int64_t{6}, int64_t{0})), "x0")
                );
              } else {
                return sexp(
                  al_sym("def"),
                  sexp("p", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x0"),
                  sexp("c", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1"),
                  sexp("a", sexp(sexp(al_sym("main"), int64_t{2}, int64_t{0})), "x0"),
                  sexp("b", sexp(sexp(al_sym("main"), int64_t{3}, int64_t{0})), "x1"),
                  sexp("a2", sexp(sexp(al_sym("main"), int64_t{6}, int64_t{0})), "x0"),
                  sexp("b2", sexp(sexp(al_sym("main"), int64_t{7}, int64_t{0})), "x1")
                );
              }
            }(),
            sexp(al_sym("use")),
            sexp(al_sym("calls"))
          ),
          al_list(al_sym("air-fn"), cnm),
          sexp(
            al_sym("tier2-v1"),
            sexp(
              al_sym("sig"),
              sexp(al_sym("params"), al_sym("val"), al_sym("b1")),
              sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
              sexp(al_sym("raw-mv"))
            ),
            sexp(
              al_sym("layout"),
              sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
              sexp(int64_t{1}, al_sym("b1"), al_sym("gpr"), int64_t{1})
            ),
            int64_t{0},
            int64_t{0},
            sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
            sexp(al_sym("calls"))
          )
        )
      ),
      al_list(
        fname,
        int64_t{2},
        int64_t{64},
        true,
        minss,
        nullptr,
        al_list(
          al_sym("ev"),
          int64_t{1},
          al_list(
            al_sym("csp-v1"),
            int64_t{2},
            int64_t{7},
            al_list(
              al_sym("imap"),
              al_list(al_sym("fn"), fname),
              sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{9}, int64_t{12}),
              sexp(int64_t{0}, int64_t{1}, al_sym("main"), int64_t{12}, int64_t{13}),
              sexp(int64_t{0}, int64_t{2}, al_sym("main"), int64_t{13}, int64_t{16}),
              sexp(int64_t{0}, int64_t{3}, al_sym("main"), int64_t{16}, int64_t{19}),
              sexp(int64_t{0}, int64_t{4}, al_sym("main"), int64_t{19}, int64_t{20}),
              sexp(int64_t{0}, int64_t{5}, al_sym("main"), int64_t{20}, int64_t{20}),
              sexp(int64_t{0}, int64_t{6}, al_sym("main"), int64_t{20}, int64_t{25})
            ),
            sexp(
              al_sym("def"),
              sexp("x", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x19"),
              sexp("c", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1"),
              sexp("r0", sexp(sexp(al_sym("main"), int64_t{10}, int64_t{0})), "x0"),
              sexp("r1", sexp(sexp(al_sym("main"), int64_t{10}, int64_t{1})), "x1"),
              sexp("b1", sexp(sexp(al_sym("main"), int64_t{12}, int64_t{0})), "x23"),
              sexp("k", sexp(sexp(al_sym("main"), int64_t{15}, int64_t{0})), "x0"),
              sexp("k2", sexp(sexp(al_sym("main"), int64_t{18}, int64_t{0})), "x0"),
              sexp("b2", sexp(sexp(al_sym("main"), int64_t{19}, int64_t{0})), "x0"),
              sexp("v", sexp(sexp(al_sym("main"), int64_t{-1}, int64_t{0})), "=b2")
            ),
            sexp(al_sym("use")),
            sexp(
              al_sym("calls"),
              sexp(
                int64_t{10},
                sexp(al_sym("air"), int64_t{0}, int64_t{0}, al_sym("main")),
                int64_t{0}
              ),
              sexp(
                int64_t{15},
                sexp(al_sym("air"), int64_t{0}, int64_t{2}, al_sym("main")),
                int64_t{1}
              ),
              sexp(
                int64_t{18},
                sexp(al_sym("air"), int64_t{0}, int64_t{3}, al_sym("main")),
                int64_t{1}
              )
            )
          ),
          al_list(al_sym("air-fn"), fname),
          sexp(
            al_sym("tier2-v1"),
            sexp(
              al_sym("sig"),
              sexp(al_sym("params"), al_sym("val"), al_sym("b1")),
              sexp(al_sym("rets"), al_sym("val")),
              al_sym("legacy")
            ),
            sexp(
              al_sym("layout"),
              sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
              sexp(int64_t{1}, al_sym("b1"), al_sym("gpr"), int64_t{1})
            ),
            int64_t{0},
            int64_t{0},
            sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
            sexp(al_sym("calls"))
          )
        )
      )
    ),
  };
}

/// R703 positive fixtures for `N=0` bitmask `orr-bm0`/`and-bm0`, `SP`-adj preserving tag-tests, store between `orr-r`
/// and `tst-bm`, bounds-checked quote-fixvec indexed load, and GFP `raw-mv` fixnum return across safepoint.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_pos_r703_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-r703-pos-orrbm0-es32-gcslot",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r703p1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r703p1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("orr-bm0"), int64_t{16}, int64_t{31}, int64_t{29}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r703-pos-orrbm0-es4-gcslot",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r703p2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r703p2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("orr-bm0"), int64_t{16}, int64_t{31}, int64_t{1}, int64_t{56}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r703-pos-andbm0-es32-gcslot",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r703p3",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r703p3"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("and-bm0"), int64_t{16}, int64_t{0}, int64_t{29}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r703-pos-sp-adj-keeps-tagtest",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r703p4",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r703p4"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("and-bm"), int64_t{12}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("str-x"), int64_t{16}, int64_t{31}, int64_t{0}),
          sexp(al_sym("ldr-x"), int64_t{16}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("cbnz"), int64_t{12}, ".Lskip"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r703-pos-orr-store-tstbm-mul",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r703p5",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r703p5"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("orr-r"), int64_t{16}, int64_t{0}, int64_t{1}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-40}),
          sexp(al_sym("tst-bm"), int64_t{16}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", ".Lskip"),
          sexp(al_sym("mul"), int64_t{16}, int64_t{0}, int64_t{1}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r703-pos-fxv-bchk-ldur11",
      nullptr,
      xav_a64_r703_fxv_dump(
        "xfn_r703p6",
        sexp(
          sexp(al_sym("ldur-x"), int64_t{2}, int64_t{0}, int64_t{3}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{0}, int64_t{0}),
          sexp(al_sym("cmp-r-lsl"), int64_t{16}, int64_t{2}, int64_t{3}),
          sexp(al_sym("bcond"), "cs", ".Lskip"),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{0}, int64_t{16}),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{16}, int64_t{11}),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons")
        )
      )
    ),
    al_list(
      "a64-r703-pos-rawmv-gfp-x23",
      nullptr,
      xav_a64_r703_rawmv_dump("xfn_r703p7", false)
    ),
    al_list(
      "a64-csp-pos-r5ub-fix-step8",
      nullptr,
      xav_a64_csp_r5ub_dump("xfn_r5ub_p1", true, int64_t{8}, false)
    ),
    al_list(
      "a64-csp-pos-r5ub-fix-step1",
      nullptr,
      xav_a64_csp_r5ub_dump("xfn_r5ub_p2", true, int64_t{1}, false)
    ),
    al_list(
      "a64-r14-pos-andbm-merge-intp",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_intp_p1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_intp_p1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("and-bm"), int64_t{10}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cbz"), int64_t{10}, ".Ljoin"),
          sexp(al_sym("cmp-i"), int64_t{10}, int64_t{6}),
          sexp(al_sym("bcond"), "eq", ".Ljoin"),
          sexp(al_sym("b"), ".Lskip"),
          sexp(al_sym("lbl"), ".Ljoin"),
          sexp(al_sym("cbnz"), int64_t{10}, ".Lskip"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-r14-pos-cmpi-cmni-fixconst",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_fxc_p1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_fxc_p1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{64}),
          sexp(al_sym("bcond"), "eq", ".Lfx"),
          sexp(al_sym("cmn-i"), int64_t{0}, int64_t{32}),
          sexp(al_sym("bcond"), "ne", ".Lskip"),
          sexp(al_sym("lbl"), ".Lfx"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      )
    ),
    al_list(
      "a64-csp-pos-andbm-gap-raw-spill",
      nullptr,
      xav_a64_csp_andbm_gap_dump("xfn_abgap_p1", false)
    ),
  };
}

/// Build a `csp-v1` dump testing `and-bm r src 0 2` separated from `cbnz r` by unrelated instructions (`clob-src-p` nil)
/// vs a clobber of `src` (`clob-src-p` t), followed by a raw-slot spill of `src` across a safepoint and reload into `x17`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_andbm_gap_dump(std::string fname, bool clob_src_p) {
  const auto mid = al_if(clob_src_p, [&]() { return sexp(al_sym("mov-rr"), int64_t{1}, int64_t{0}); }, [&]() { return sexp(al_sym("sub-i"), int64_t{16}, int64_t{16}, int64_t{8}); });
  const auto insts = al_list(
    al_list(al_sym("lbl"), fname),
    sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
    sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
    sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
    sexp(al_sym("and-bm"), int64_t{10}, int64_t{1}, int64_t{0}, int64_t{2}),
    mid,
    sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-40}),
    sexp(al_sym("cbnz"), int64_t{10}, ".Ltrap"),
    sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-48}),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{19}),
    sexp(al_sym("mov-rr"), int64_t{1}, int64_t{19}),
    sexp(al_sym("bl"), "rt_b_cons"),
    sexp(al_sym("ldur-x"), int64_t{17}, int64_t{29}, int64_t{-48}),
    sexp(al_sym("add-i"), int64_t{0}, int64_t{17}, int64_t{8}),
    sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
    sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    sexp(al_sym("ret")),
    sexp(al_sym("lbl"), ".Ltrap"),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
    sexp(al_sym("bl"), "rt_err_i64_val"),
    sexp(al_sym("brk"), int64_t{0})
  );
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump-v2"),
    "a64-abgap",
    nullptr,
    al_list(
      al_sym("air-module"),
      al_sym("m"),
      al_list(
        al_sym("func"),
        al_sym(fname),
        sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("p"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("p"), al_sym("val"))),
          sexp(
            al_sym("="),
            sexp(al_sym("b0"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("p"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("t0"), al_sym("i64")),
            sexp(al_sym("l.and"), al_sym("b0"), sexp(al_sym("i"), int64_t{7}))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("c0"), al_sym("b1")),
            sexp(al_sym("l.eq"), al_sym("t0"), sexp(al_sym("i"), int64_t{0}))
          ),
          sexp(al_sym("br"), al_sym("c0"), al_sym("ok"), al_sym("bad"))
        ),
        sexp(
          al_sym("block"),
          al_sym("ok"),
          nullptr,
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("a"),
              al_sym("a")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("s0"), al_sym("i64")),
            sexp(al_sym("l.add"), al_sym("b0"), sexp(al_sym("i"), int64_t{8}))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("rv"), al_sym("val")),
            sexp(al_sym("l.fix.word"), al_sym("s0")),
            sexp(al_sym("attr"), al_sym("tag0"), true)
          ),
          sexp(al_sym("ret"), al_sym("rv"))
        ),
        sexp(
          al_sym("block"),
          al_sym("bad"),
          nullptr,
          sexp(al_sym("attrs"), al_sym("cold")),
          sexp(al_sym("trap"), sexp(al_sym("sym"), al_sym("i64")), al_sym("p"))
        )
      )
    ),
    al_list(
      al_list(
        fname,
        int64_t{2},
        int64_t{64},
        true,
        insts,
        nullptr,
        al_list(
          al_sym("ev"),
          int64_t{1},
          al_list(
            al_sym("csp-v1"),
            int64_t{2},
            int64_t{7},
            al_list(
              al_sym("imap"),
              al_list(al_sym("fn"), fname),
              sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{9}, int64_t{9}),
              sexp(int64_t{0}, int64_t{1}, al_sym("main"), int64_t{9}, int64_t{12}),
              sexp(int64_t{0}, int64_t{2}, al_sym("main"), int64_t{12}, int64_t{12}),
              sexp(int64_t{0}, int64_t{3}, al_sym("main"), int64_t{12}, int64_t{13}),
              sexp(int64_t{1}, int64_t{0}, al_sym("main"), int64_t{13}, int64_t{17}),
              sexp(int64_t{1}, int64_t{1}, al_sym("main"), int64_t{17}, int64_t{19}),
              sexp(int64_t{1}, int64_t{2}, al_sym("main"), int64_t{19}, int64_t{19}),
              sexp(int64_t{1}, int64_t{3}, al_sym("main"), int64_t{19}, int64_t{23}),
              sexp(int64_t{2}, int64_t{0}, al_sym("main"), int64_t{23}, int64_t{27})
            ),
            sexp(
              al_sym("def"),
              sexp("a", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x19"),
              sexp("p", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1"),
              sexp("b0", sexp(sexp(al_sym("main"), int64_t{-1}, int64_t{0})), "=p"),
              sexp("t0", sexp(sexp(al_sym("main"), int64_t{9}, int64_t{0})), "x10"),
              sexp("r", sexp(sexp(al_sym("main"), int64_t{16}, int64_t{0})), "x0"),
              sexp("s0", sexp(sexp(al_sym("main"), int64_t{18}, int64_t{0})), "x0"),
              sexp("rv", sexp(sexp(al_sym("main"), int64_t{-1}, int64_t{0})), "=s0")
            ),
            sexp(al_sym("use")),
            sexp(
              al_sym("calls"),
              sexp(
                int64_t{16},
                sexp(al_sym("air"), int64_t{1}, int64_t{0}, al_sym("main")),
                int64_t{1}
              ),
              sexp(int64_t{25}, sexp(al_sym("rt"), al_sym("trap")), int64_t{0})
            )
          ),
          al_list(al_sym("air-fn"), fname),
          sexp(
            al_sym("tier2-v1"),
            sexp(
              al_sym("sig"),
              sexp(al_sym("params"), al_sym("val"), al_sym("val")),
              sexp(al_sym("rets"), al_sym("val")),
              al_sym("legacy")
            ),
            sexp(
              al_sym("layout"),
              sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
              sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
            ),
            int64_t{0},
            int64_t{0},
            sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
            sexp(al_sym("calls"))
          )
        )
      )
    ),
  };
}

/// Build an AIR-bound `-v2` bottom-test loop dump exercising an R5-unboxed `l.val.bits` param (`fix-p`) carried in `x24`
/// across a safepoint call with step `step` and optional GC-slot store (`spill-gc-p`).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_r5ub_dump(std::string fname, bool fix_p, int64_t step, bool spill_gc_p) {
  const auto pp = [&]() -> AlVal {
    if (fix_p) {
      return sexp(
        al_sym("p"),
        al_sym("val"),
        sexp(sexp(al_sym("range"), int64_t{0}, int64_t{1000}), al_sym("fix"))
      );
    } else {
      return sexp(al_sym("p"), al_sym("val"));
    }
  }();
  const auto sp_ins = al_if(spill_gc_p, [&]() { return sexp(sexp(al_sym("stur-x"), int64_t{24}, int64_t{29}, int64_t{-24})); }, [&]() { return nullptr; });
  const auto ci = (spill_gc_p ? int64_t{16} : int64_t{15});
  const auto sub_i = al_fx_add(ci, int64_t{2});
  const auto hdr_i = al_fx_add(sub_i, int64_t{1});
  const auto done_i = al_fx_add(hdr_i, int64_t{2});
  const auto end_i = al_fx_add(done_i, int64_t{7});
  const auto insts = al_append(al_append(al_list(
    al_list(al_sym("lbl"), fname),
    sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
    sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
    sexp(al_sym("stur-x"), int64_t{24}, int64_t{29}, int64_t{-40}),
    sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
    sexp(al_sym("mov-rr"), int64_t{24}, int64_t{1}),
    sexp(al_sym("b"), ".Lhdr"),
    sexp(al_sym("lbl"), ".Lbody"),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{19}),
    sexp(al_sym("mov-rr"), int64_t{1}, int64_t{19})
  ), sp_ins), al_list(
    sexp(al_sym("bl"), "rt_b_cons"),
    sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
    al_list(al_sym("sub-i"), int64_t{24}, int64_t{24}, step),
    sexp(al_sym("lbl"), ".Lhdr"),
    sexp(al_sym("tbz"), int64_t{24}, int64_t{63}, ".Lbody"),
    sexp(al_sym("lbl"), ".Ldone"),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{19}),
    sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
    sexp(al_sym("ldur-x"), int64_t{24}, int64_t{29}, int64_t{-40}),
    sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    sexp(al_sym("ret"))
  ));
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump-v2"),
    "a64-r5ub",
    nullptr,
    al_list(
      al_sym("air-module"),
      al_sym("m"),
      al_list(
        al_sym("func"),
        al_sym(fname),
        al_list(sexp(al_sym("a"), al_sym("val")), pp),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        al_list(
          al_sym("block"),
          al_sym("pre"),
          al_list(sexp(al_sym("a"), al_sym("val")), pp),
          sexp(
            al_sym("="),
            sexp(al_sym("_r5ub_0"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("p"))
          ),
          sexp(al_sym("jump"), al_sym("entry"), al_sym("a"), al_sym("_r5ub_0"))
        ),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("a1"), al_sym("val")), sexp(al_sym("l_0"), al_sym("i64"))),
          sexp(
            al_sym("="),
            sexp(al_sym("c"), al_sym("b1")),
            sexp(al_sym("l.ge"), al_sym("l_0"), sexp(al_sym("i"), int64_t{0}))
          ),
          sexp(al_sym("br"), al_sym("c"), al_sym("body"), al_sym("done"))
        ),
        al_list(
          al_sym("block"),
          al_sym("body"),
          nullptr,
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("a1"),
              al_sym("a1")
            )
          ),
          al_list(
            al_sym("="),
            sexp(al_sym("l_next"), al_sym("i64")),
            al_list(al_sym("l.sub"), al_sym("l_0"), al_list(al_sym("i"), step))
          ),
          sexp(al_sym("jump"), al_sym("entry"), al_sym("r"), al_sym("l_next"))
        ),
        sexp(al_sym("block"), al_sym("done"), nullptr, sexp(al_sym("ret"), al_sym("a1")))
      )
    ),
    al_list(
      al_list(
        fname,
        int64_t{2},
        int64_t{64},
        true,
        insts,
        nullptr,
        al_list(
          al_sym("ev"),
          int64_t{1},
          al_list(
            al_sym("csp-v1"),
            int64_t{2},
            int64_t{7},
            al_list(
              al_sym("imap"),
              al_list(al_sym("fn"), fname),
              sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{10}, int64_t{11}),
              sexp(int64_t{0}, int64_t{1}, al_sym("main"), int64_t{11}, int64_t{11}),
              sexp(int64_t{1}, int64_t{0}, al_sym("main"), int64_t{11}, int64_t{11}),
              sexp(int64_t{1}, int64_t{1}, al_sym("main"), int64_t{11}, int64_t{12}),
              al_list(int64_t{2}, int64_t{0}, al_sym("main"), int64_t{12}, al_fx_add(ci, int64_t{2})),
              al_list(int64_t{2}, int64_t{1}, al_sym("main"), al_fx_add(ci, int64_t{2}), done_i),
              al_list(int64_t{2}, int64_t{2}, al_sym("main"), done_i, done_i),
              al_list(int64_t{3}, int64_t{0}, al_sym("main"), done_i, end_i)
            ),
            al_list(
              al_sym("def"),
              sexp("a", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x19"),
              sexp("p", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1"),
              sexp("a1", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x19"),
              sexp("l_0", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x24"),
              sexp("_r5ub_0", sexp(sexp(al_sym("main"), int64_t{10}, int64_t{0})), "x24"),
              al_list("r", al_list(al_list(al_sym("main"), ci, int64_t{0})), "x0"),
              al_list("l_next", al_list(al_list(al_sym("main"), sub_i, int64_t{0})), "x24")
            ),
            sexp(al_sym("use")),
            al_list(
              al_sym("calls"),
              al_list(ci, sexp(al_sym("air"), int64_t{2}, int64_t{0}, al_sym("main")), int64_t{1})
            )
          ),
          al_list(al_sym("air-fn"), fname),
          sexp(
            al_sym("tier2-v1"),
            sexp(
              al_sym("sig"),
              sexp(al_sym("params"), al_sym("val"), al_sym("val")),
              sexp(al_sym("rets"), al_sym("val")),
              al_sym("legacy")
            ),
            sexp(
              al_sym("layout"),
              sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
              sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
            ),
            int64_t{0},
            int64_t{0},
            sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
            sexp(al_sym("calls"))
          )
        )
      )
    ),
  };
}

/// Build an AIR-bound `-v2` dump passing a `gcok`-joined heap pointer in `x24` into a `(fix)` block parameter `tp` across
/// a safepoint call, verifying `c0` never upgrades `gcok` to `tag0`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_c0_gcok_dump(std::string fname) {
  const auto insts = al_list(
    al_list(al_sym("lbl"), fname),
    sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
    sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
    sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
    sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
    sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
    sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
    sexp(al_sym("stur-x"), int64_t{24}, int64_t{29}, int64_t{-40}),
    sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
    sexp(al_sym("cbnz"), int64_t{2}, ".Lb1"),
    sexp(al_sym("mov-rr"), int64_t{24}, int64_t{1}),
    sexp(al_sym("b"), ".Lj1"),
    sexp(al_sym("lbl"), ".Lb1"),
    sexp(al_sym("mov-rr"), int64_t{24}, int64_t{0}),
    sexp(al_sym("lbl"), ".Lj1"),
    sexp(al_sym("b"), ".Lj2"),
    sexp(al_sym("lbl"), ".Lj2"),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{19}),
    sexp(al_sym("mov-rr"), int64_t{1}, int64_t{19}),
    sexp(al_sym("bl"), "rt_b_cons"),
    sexp(al_sym("mov-rr"), int64_t{0}, int64_t{24}),
    sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
    sexp(al_sym("ldur-x"), int64_t{24}, int64_t{29}, int64_t{-40}),
    sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
    sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
    sexp(al_sym("ret"))
  );
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump-v2"),
    "a64-c0neg",
    nullptr,
    al_list(
      al_sym("air-module"),
      al_sym("m"),
      al_list(
        al_sym("func"),
        al_sym(fname),
        sexp(
          sexp(al_sym("a"), al_sym("val")),
          sexp(al_sym("b"), al_sym("val")),
          sexp(al_sym("c"), al_sym("b1"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(
            sexp(al_sym("a"), al_sym("val")),
            sexp(al_sym("b"), al_sym("val")),
            sexp(al_sym("c"), al_sym("b1"))
          ),
          sexp(al_sym("br"), al_sym("c"), al_sym("b1"), al_sym("b2"))
        ),
        sexp(
          al_sym("block"),
          al_sym("b1"),
          nullptr,
          sexp(al_sym("jump"), al_sym("j1"), al_sym("a"))
        ),
        sexp(
          al_sym("block"),
          al_sym("b2"),
          nullptr,
          sexp(al_sym("jump"), al_sym("j1"), al_sym("b"))
        ),
        sexp(
          al_sym("block"),
          al_sym("j1"),
          sexp(sexp(al_sym("m"), al_sym("val"))),
          sexp(al_sym("jump"), al_sym("j2"), al_sym("m"))
        ),
        sexp(
          al_sym("block"),
          al_sym("j2"),
          sexp(sexp(al_sym("tp"), al_sym("val"), sexp(al_sym("fix")))),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("a"),
              al_sym("a")
            )
          ),
          sexp(al_sym("ret"), al_sym("tp"))
        )
      )
    ),
    al_list(
      al_list(
        fname,
        int64_t{2},
        int64_t{64},
        true,
        insts,
        nullptr,
        al_list(
          al_sym("ev"),
          int64_t{1},
          al_list(
            al_sym("csp-v1"),
            int64_t{2},
            int64_t{7},
            al_list(
              al_sym("imap"),
              al_list(al_sym("fn"), fname),
              sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{10}, int64_t{11}),
              sexp(int64_t{2}, int64_t{0}, al_sym("main"), int64_t{11}, int64_t{13}),
              sexp(int64_t{1}, int64_t{0}, al_sym("main"), int64_t{13}, int64_t{15}),
              sexp(int64_t{3}, int64_t{0}, al_sym("main"), int64_t{15}, int64_t{17}),
              sexp(int64_t{4}, int64_t{0}, al_sym("main"), int64_t{17}, int64_t{21}),
              sexp(int64_t{4}, int64_t{1}, al_sym("main"), int64_t{21}, int64_t{27})
            ),
            sexp(
              al_sym("def"),
              sexp("a", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x19"),
              sexp("b", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1"),
              sexp("c", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x2"),
              sexp("m", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x24"),
              sexp("tp", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x24"),
              sexp("r", sexp(sexp(al_sym("main"), int64_t{20}, int64_t{0})), "x0")
            ),
            sexp(al_sym("use")),
            sexp(
              al_sym("calls"),
              sexp(
                int64_t{20},
                sexp(al_sym("air"), int64_t{4}, int64_t{0}, al_sym("main")),
                int64_t{1}
              )
            )
          ),
          al_list(al_sym("air-fn"), fname),
          sexp(
            al_sym("tier2-v1"),
            sexp(
              al_sym("sig"),
              sexp(al_sym("params"), al_sym("val"), al_sym("val"), al_sym("b1")),
              sexp(al_sym("rets"), al_sym("val")),
              al_sym("legacy")
            ),
            sexp(
              al_sym("layout"),
              sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
              sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1}),
              sexp(int64_t{2}, al_sym("b1"), al_sym("gpr"), int64_t{2})
            ),
            int64_t{0},
            int64_t{0},
            sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
            sexp(al_sym("calls"))
          )
        )
      )
    ),
  };
}

/// Build an AIR-bound AArch64 MIR dump testing two-predecessor `(jump join b)` vs `(jump join (i 40))` with optional reload.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_lit_i64_dump(std::string fname, int64_t w, bool reload_p) {
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump-v2"),
    "a64-liti64",
    nullptr,
    al_list(
      al_sym("air-module"),
      al_sym("m"),
      al_list(
        al_sym("func"),
        al_sym(fname),
        sexp(
          sexp(al_sym("a"), al_sym("val")),
          sexp(al_sym("b"), al_sym("i64")),
          sexp(al_sym("c"), al_sym("b1"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(
            sexp(al_sym("a"), al_sym("val")),
            sexp(al_sym("b"), al_sym("i64")),
            sexp(al_sym("c"), al_sym("b1"))
          ),
          sexp(al_sym("br"), al_sym("c"), al_sym("b1"), al_sym("b2"))
        ),
        sexp(
          al_sym("block"),
          al_sym("b1"),
          nullptr,
          sexp(al_sym("jump"), al_sym("join"), al_sym("b"))
        ),
        sexp(
          al_sym("block"),
          al_sym("b2"),
          nullptr,
          sexp(al_sym("jump"), al_sym("join"), sexp(al_sym("i"), int64_t{40}))
        ),
        sexp(
          al_sym("block"),
          al_sym("join"),
          sexp(sexp(al_sym("p"), al_sym("i64"))),
          sexp(al_sym("attrs"), al_sym("cold")),
          sexp(
            al_sym("="),
            sexp(al_sym("v"), al_sym("val")),
            sexp(al_sym("l.fix.word"), al_sym("p")),
            sexp(al_sym("attr"), al_sym("tag0"), true)
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("a"),
              al_sym("a")
            )
          ),
          sexp(al_sym("ret"), al_sym("v"))
        )
      )
    ),
    al_list(
      al_list(
        fname,
        int64_t{2},
        int64_t{32},
        true,
        al_list(
          al_list(al_sym("lbl"), fname),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("cbnz"), int64_t{2}, ".Lb1"),
          sexp(al_sym("lbl"), ".Lb2"),
          al_list(al_sym("movz"), int64_t{3}, w, int64_t{0}),
          sexp(al_sym("b"), ".Ljoin"),
          sexp(al_sym("lbl"), ".Lb1"),
          sexp(al_sym("mov-rr"), int64_t{3}, int64_t{1}),
          sexp(al_sym("lbl"), ".Ljoin"),
          sexp(al_sym("stur-x"), int64_t{3}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          al_if(reload_p, [&]() { return sexp(al_sym("ldur-x"), int64_t{3}, int64_t{29}, int64_t{-24}); }, [&]() { return sexp(al_sym("movz"), int64_t{3}, int64_t{0}, int64_t{0}); }),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{3}),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        ),
        nullptr,
        al_list(
          al_sym("ev"),
          int64_t{1},
          al_list(
            al_sym("csp-v1"),
            int64_t{2},
            int64_t{7},
            al_list(
              al_sym("imap"),
              al_list(al_sym("fn"), fname),
              sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{8}, int64_t{9}),
              sexp(int64_t{2}, int64_t{0}, al_sym("main"), int64_t{9}, int64_t{12}),
              sexp(int64_t{1}, int64_t{0}, al_sym("main"), int64_t{12}, int64_t{14}),
              sexp(int64_t{3}, int64_t{0}, al_sym("main"), int64_t{14}, int64_t{14}),
              sexp(int64_t{3}, int64_t{1}, al_sym("main"), int64_t{14}, int64_t{21}),
              sexp(int64_t{3}, int64_t{2}, al_sym("main"), int64_t{21}, int64_t{26})
            ),
            sexp(
              al_sym("def"),
              sexp("a", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x0"),
              sexp("b", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1"),
              sexp("c", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x2"),
              sexp("p", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x3"),
              sexp("v", sexp(sexp(al_sym("main"), int64_t{-1}, int64_t{0})), "=p"),
              sexp("r", sexp(sexp(al_sym("main"), int64_t{17}, int64_t{0})), "x0")
            ),
            sexp(al_sym("use")),
            sexp(
              al_sym("calls"),
              sexp(
                int64_t{17},
                sexp(al_sym("air"), int64_t{3}, int64_t{1}, al_sym("main")),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("site"),
              int64_t{17},
              sexp(al_sym("plan"), sexp("x3", al_sym("val"), int64_t{-24}))
            )
          ),
          al_list(al_sym("air-fn"), fname),
          sexp(
            al_sym("tier2-v1"),
            sexp(
              al_sym("sig"),
              sexp(al_sym("params"), al_sym("val"), al_sym("i64"), al_sym("b1")),
              sexp(al_sym("rets"), al_sym("val")),
              al_sym("legacy")
            ),
            sexp(
              al_sym("layout"),
              sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
              sexp(int64_t{1}, al_sym("i64"), al_sym("gpr"), int64_t{1}),
              sexp(int64_t{2}, al_sym("b1"), al_sym("gpr"), int64_t{2})
            ),
            int64_t{0},
            int64_t{0},
            sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
            sexp(al_sym("calls"))
          )
        )
      )
    ),
  };
}

/// Build a 2-function AArch64 R1-R4 dump where caller adds 8 to `h`'s return and stores into a GC slot.
/// `mode`: `'ok` (fixnum join), `'nonfix` (mixed edge), `'handler` (`(attrs handler)`), `'entry` (entry backedge), `'switch`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r14_phi_dump(std::string prefix, AlSym mode) {
  const auto hnm = al_cat(prefix, "_h");
  const auto cnm = al_cat(prefix, "_c");
  const auto hsym = al_sym(hnm);
  const auto h_air = [&]() -> AlVal {
    if (al_eq(mode, al_sym("entry"))) {
      return al_list(
        al_sym("func"),
        hsym,
        sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("c"), al_sym("b1"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("c"), al_sym("b1"))),
          sexp(
            al_sym("="),
            sexp(al_sym("z"), al_sym("val")),
            sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{0}))
          ),
          sexp(
            al_sym("br"),
            al_sym("c"),
            sexp(al_sym("done")),
            sexp(al_sym("entry"), al_sym("z"), al_sym("c"))
          )
        ),
        sexp(al_sym("block"), al_sym("done"), nullptr, sexp(al_sym("ret"), al_sym("x")))
      );
    } else if (al_eq(mode, al_sym("switch"))) {
      return al_list(
        al_sym("func"),
        hsym,
        sexp(
          sexp(al_sym("x"), al_sym("val"), sexp(al_sym("fix"))),
          sexp(al_sym("y"), al_sym("val")),
          sexp(al_sym("k"), al_sym("i64")),
          sexp(al_sym("c"), al_sym("b1"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(
            sexp(al_sym("x"), al_sym("val"), sexp(al_sym("fix"))),
            sexp(al_sym("y"), al_sym("val")),
            sexp(al_sym("k"), al_sym("i64")),
            sexp(al_sym("c"), al_sym("b1"))
          ),
          sexp(al_sym("br"), al_sym("c"), sexp(al_sym("join"), al_sym("x")), al_sym("swb"))
        ),
        sexp(
          al_sym("block"),
          al_sym("swb"),
          nullptr,
          sexp(
            al_sym("switch"),
            al_sym("k"),
            sexp(sexp(sexp(al_sym("i"), int64_t{1}), sexp(al_sym("join"), al_sym("y")))),
            sexp(al_sym("default"), sexp(al_sym("join"), al_sym("x")))
          )
        ),
        sexp(
          al_sym("block"),
          al_sym("join"),
          sexp(sexp(al_sym("p"), al_sym("val"))),
          sexp(al_sym("ret"), al_sym("p"))
        )
      );
    } else {
      return al_list(
        al_sym("func"),
        hsym,
        [&]() -> AlVal {
          if (al_eq(mode, al_sym("nonfix"))) {
            return sexp(
              sexp(al_sym("x"), al_sym("val"), sexp(al_sym("fix"))),
              sexp(al_sym("y"), al_sym("val")),
              sexp(al_sym("c"), al_sym("b1"))
            );
          } else {
            return sexp(
              sexp(al_sym("x"), al_sym("val"), sexp(al_sym("fix"))),
              sexp(al_sym("y"), al_sym("val"), sexp(al_sym("fix"))),
              sexp(al_sym("c"), al_sym("b1"))
            );
          }
        }(),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(
            sexp(al_sym("x"), al_sym("val")),
            sexp(al_sym("y"), al_sym("val")),
            sexp(al_sym("c"), al_sym("b1"))
          ),
          sexp(
            al_sym("br"),
            al_sym("c"),
            sexp(al_sym("join"), al_sym("x")),
            sexp(al_sym("join"), al_sym("y"))
          )
        ),
        [&]() -> AlVal {
          if (al_eq(mode, al_sym("handler"))) {
            return sexp(
              al_sym("block"),
              al_sym("join"),
              sexp(sexp(al_sym("p"), al_sym("val"))),
              sexp(al_sym("attrs"), al_sym("handler")),
              sexp(al_sym("ret"), al_sym("p"))
            );
          } else {
            return sexp(
              al_sym("block"),
              al_sym("join"),
              sexp(sexp(al_sym("p"), al_sym("val"))),
              sexp(al_sym("ret"), al_sym("p"))
            );
          }
        }()
      );
    }
  }();
  const auto c_air = [&]() -> AlVal {
    if (al_eq(mode, al_sym("entry"))) {
      return al_list(
        al_sym("func"),
        al_sym(cnm),
        sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("c"), al_sym("b1"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        al_list(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("c"), al_sym("b1"))),
          al_list(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            al_list(al_sym("call"), al_list(al_sym("sym"), hsym), al_sym("x"), al_sym("c"))
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      );
    } else if (al_eq(mode, al_sym("switch"))) {
      return al_list(
        al_sym("func"),
        al_sym(cnm),
        sexp(
          sexp(al_sym("x"), al_sym("val"), sexp(al_sym("fix"))),
          sexp(al_sym("y"), al_sym("val")),
          sexp(al_sym("k"), al_sym("i64")),
          sexp(al_sym("c"), al_sym("b1"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        al_list(
          al_sym("block"),
          al_sym("entry"),
          sexp(
            sexp(al_sym("x"), al_sym("val"), sexp(al_sym("fix"))),
            sexp(al_sym("y"), al_sym("val")),
            sexp(al_sym("k"), al_sym("i64")),
            sexp(al_sym("c"), al_sym("b1"))
          ),
          al_list(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            al_list(
              al_sym("call"),
              al_list(al_sym("sym"), hsym),
              al_sym("x"),
              al_sym("y"),
              al_sym("k"),
              al_sym("c")
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      );
    } else {
      return al_list(
        al_sym("func"),
        al_sym(cnm),
        sexp(
          sexp(al_sym("x"), al_sym("val"), sexp(al_sym("fix"))),
          sexp(al_sym("y"), al_sym("val")),
          sexp(al_sym("c"), al_sym("b1"))
        ),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        al_list(
          al_sym("block"),
          al_sym("entry"),
          sexp(
            sexp(al_sym("x"), al_sym("val"), sexp(al_sym("fix"))),
            sexp(al_sym("y"), al_sym("val")),
            sexp(al_sym("c"), al_sym("b1"))
          ),
          al_list(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            al_list(
              al_sym("call"),
              al_list(al_sym("sym"), hsym),
              al_sym("x"),
              al_sym("y"),
              al_sym("c")
            )
          ),
          sexp(al_sym("ret"), al_sym("r"))
        )
      );
    }
  }();
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump"),
    "a64-r14-phi",
    nullptr,
    al_list(al_sym("air-module"), al_sym("m"), h_air, c_air),
    al_list(
      al_list(
        hnm,
        int64_t{0},
        int64_t{16},
        true,
        al_list(al_list(al_sym("lbl"), hnm), sexp(al_sym("ret"))),
        nullptr
      ),
      al_list(
        cnm,
        int64_t{2},
        int64_t{32},
        true,
        al_list(
          al_list(al_sym("lbl"), cnm),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          al_list(al_sym("bl"), hnm),
          sexp(al_sym("add-i"), int64_t{1}, int64_t{0}, int64_t{8}),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        ),
        nullptr
      )
    ),
  };
}

/// Machine-fault negative with re-derived evidence (`want` the rejecting rule's message).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_mfault(std::string nm, int64_t ngc, std::vector<AlVal> insts, std::string want) {
  return std::vector<AlVal>{nm, nullptr, xav_a64_csp_t_dump("xfn_cspm", ngc, insts), want};
}

/// Negative machine-only fixtures: evidence shape, frame and prologue footprint stores (A-CSP-4).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_csp_cases_a() {
  const auto f = xav_a64_csp_f_trapu("xfn_cspn");
  const auto ev = xav_a64_csp_t_ev(f);
  const auto fm = xav_a64_csp_f_trapu("xfn_cspm");
  const auto pro = [=](std::vector<AlVal> ins) -> std::vector<AlVal> {
    return xav_a64_csp_subst(
      fm,
      sexp(al_sym("stp-off"), int64_t{17}, int64_t{17}, int64_t{29}, int64_t{-6}),
      al_cons(sexp(al_sym("stp-off"), int64_t{17}, int64_t{17}, int64_t{29}, int64_t{-6}), ins)
    );
  };
  return std::vector<AlVal>{
    al_list(
      "a64-csp-neg-no-ev",
      nullptr,
      al_list(
        al_sym("xa-air-a64-mir-dump-v2"),
        "a64-test",
        nullptr,
        nullptr,
        al_list(al_list("xfn_cspn", int64_t{5}, int64_t{80}, true, f, nullptr))
      ),
      "lacks its (ev 1"
    ),
    al_list(
      "a64-csp-neg-no-csp-sec",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspn",
        int64_t{5},
        f,
        sexp(al_sym("ev"), int64_t{1}, sexp(al_sym("tier2-v1")))
      ),
      "lacks its (csp-v1"
    ),
    al_list(
      "a64-csp-neg-unknown-sec",
      nullptr,
      xav_a64_csp_v2("xfn_cspn", int64_t{5}, f, al_append(ev, sexp(sexp(al_sym("bogus-v9"))))),
      "unknown evidence section"
    ),
    al_list(
      "a64-csp-neg-imap-claim",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspn",
        int64_t{5},
        f,
        xav_a64_csp_map_sec(
          ev,
          [=](std::vector<AlVal> s) -> std::vector<AlVal> {
            return xav_a64_csp_subst(
              s,
              sexp(al_sym("imap")),
              sexp(
                sexp(
                  al_sym("imap"),
                  sexp(al_sym("fn"), "f"),
                  sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{0}, int64_t{1})
                )
              )
            );
          }
        )
      ),
      "bindings in a dump without AIR-L"
    ),
    al_list(
      "a64-csp-neg-site-no-air",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspn",
        int64_t{5},
        f,
        xav_a64_csp_map_sec(
          ev,
          [=](std::vector<AlVal> s) -> std::vector<AlVal> {
            return al_append(s, sexp(sexp(al_sym("site"), int64_t{24}, sexp(al_sym("plan")))));
          }
        )
      ),
      "site record on a noreturn trap call"
    ),
    al_list(
      "a64-csp-neg-use-claim",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspn",
        int64_t{5},
        f,
        xav_a64_csp_map_sec(
          ev,
          [=](std::vector<AlVal> s) -> std::vector<AlVal> {
            return xav_a64_csp_subst(s, sexp(al_sym("use")), sexp(sexp(al_sym("use"), sexp(al_sym("x")))));
          }
        )
      ),
      "malformed (csp-v1"
    ),
    al_list(
      "a64-csp-neg-delete-call",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspn",
        int64_t{5},
        f,
        xav_a64_csp_map_sec(
          ev,
          [=](std::vector<AlVal> s) -> std::vector<AlVal> {
            return xav_a64_csp_subst(s, al_nth(int64_t{6}, s), sexp(sexp(al_sym("calls"))));
          }
        )
      ),
      "has no call record"
    ),
    al_list(
      "a64-csp-neg-pend",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspn",
        int64_t{5},
        f,
        xav_a64_csp_map_sec(
          ev,
          [=](std::vector<AlVal> s) -> std::vector<AlVal> {
            return al_cons(al_nth(int64_t{0}, s), al_cons(al_nth(int64_t{1}, s), al_cons(int64_t{3}, xav_a64_csp_drop_n(s, int64_t{3}))));
          }
        )
      ),
      "differs from the prologue"
    ),
    al_list(
      "a64-csp-neg-ngc",
      nullptr,
      xav_a64_csp_v2("xfn_cspn", int64_t{4}, f, ev),
      "differs from the entry's counted slots"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-pro-stur-d",
      int64_t{5},
      pro(sexp(sexp(al_sym("stur-d"), int64_t{8}, int64_t{29}, int64_t{-24}))),
      "raw, FP or non-root word"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-pro-stp-d",
      int64_t{5},
      pro(sexp(sexp(al_sym("stp-d-off"), int64_t{8}, int64_t{9}, int64_t{29}, int64_t{-4}))),
      "raw, FP or non-root word"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-pro-x23",
      int64_t{5},
      pro(sexp(sexp(al_sym("stur-x"), int64_t{23}, int64_t{29}, int64_t{-24}))),
      "raw, FP or non-root word"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-pro-xzr",
      int64_t{5},
      pro(sexp(sexp(al_sym("stur-x"), int64_t{31}, int64_t{29}, int64_t{-48}))),
      "raw, FP or non-root word"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-prologue-count",
      int64_t{5},
      xav_a64_csp_subst(
        fm,
        sexp(al_sym("movz"), int64_t{16}, int64_t{5}, int64_t{0}),
        sexp(sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}))
      ),
      "differs from the entry's counted slots"
    ),
  };
}

/// Negative machine-only fixtures: body stores through x29-derived registers, the count header, raw words in GC slots
/// and clobbered scratch reads (A-CSP-4/6).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_csp_cases_b() {
  const auto bd = [=](std::vector<AlVal> ins) -> std::vector<AlVal> {
    return xav_a64_csp_f_body("xfn_cspm", ins);
  };
  return std::vector<AlVal>{
    xav_a64_csp_mfault(
      "a64-csp-neg-str-d-top",
      int64_t{5},
      bd(sexp(sexp(al_sym("stur-d"), int64_t{0}, int64_t{29}, int64_t{-16}))),
      "into the GC slot footprint"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-str-d-bottom",
      int64_t{5},
      bd(sexp(sexp(al_sym("stur-d"), int64_t{0}, int64_t{29}, int64_t{-48}))),
      "into the GC slot footprint"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-str-w-slot",
      int64_t{5},
      bd(sexp(sexp(al_sym("stur-w"), int64_t{3}, int64_t{29}, int64_t{-40}))),
      "into the GC slot footprint"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-hdr-store",
      int64_t{5},
      bd(sexp(sexp(al_sym("stur-x"), int64_t{2}, int64_t{29}, int64_t{-8}))),
      "store to the count header"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-mov-x29-d",
      int64_t{5},
      bd(sexp(
        sexp(al_sym("mov-rr"), int64_t{8}, int64_t{29}),
        sexp(al_sym("stur-d"), int64_t{0}, int64_t{8}, int64_t{-16})
      )),
      "into the GC slot footprint"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-sub-i-x29-d",
      int64_t{5},
      bd(sexp(
        sexp(al_sym("sub-i"), int64_t{8}, int64_t{29}, int64_t{16}),
        sexp(al_sym("stur-d"), int64_t{0}, int64_t{8}, int64_t{0})
      )),
      "into the GC slot footprint"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-sub-r-hdr",
      int64_t{5},
      bd(sexp(
        sexp(al_sym("movz"), int64_t{17}, int64_t{8}, int64_t{0}),
        sexp(al_sym("sub-r"), int64_t{17}, int64_t{29}, int64_t{17}),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{17}, int64_t{0})
      )),
      "store to the count header"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-sub-i12-slot",
      int64_t{5},
      bd(sexp(
        sexp(al_sym("sub-i12"), int64_t{17}, int64_t{29}, int64_t{1}),
        sexp(al_sym("add-i"), int64_t{17}, int64_t{17}, int64_t{4080}),
        sexp(al_sym("stur-d"), int64_t{0}, int64_t{17}, int64_t{0})
      )),
      "into the GC slot footprint"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-sub-r-unknown",
      int64_t{5},
      bd(sexp(
        sexp(al_sym("sub-r"), int64_t{17}, int64_t{29}, int64_t{9}),
        sexp(al_sym("stur-x"), int64_t{0}, int64_t{17}, int64_t{0})
      )),
      "unknown-offset"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-clob-into-slot",
      int64_t{5},
      xav_a64_csp_f_call(
        "xfn_cspm",
        sexp(sexp(al_sym("stur-x"), int64_t{9}, int64_t{29}, int64_t{-24}))
      ),
      "a clobbered register"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-x16-after-call",
      int64_t{5},
      xav_a64_csp_f_call("xfn_cspm", sexp(sexp(al_sym("mov-rr"), int64_t{3}, int64_t{16}))),
      "x16 read after a call"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-x16-fallthrough-lbl",
      int64_t{5},
      xav_a64_csp_f_call(
        "xfn_cspm",
        sexp(sexp(al_sym("lbl"), int64_t{99}), sexp(al_sym("mov-rr"), int64_t{3}, int64_t{16}))
      ),
      "x16 read after a call"
    ),
    xav_a64_csp_mfault(
      "a64-csp-neg-x9-after-call",
      int64_t{5},
      xav_a64_csp_f_call("xfn_cspm", sexp(sexp(al_sym("mov-rr"), int64_t{3}, int64_t{9}))),
      "x9 read after a call"
    ),
  };
}

/// Negatives over the trap fixtures: forwarding-trap and noreturn-trap origins must match their machine shapes.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_csp_cases_c() {
  const auto tu = xav_a64_csp_f_trapu("xfn_cspt");
  const auto dv = xav_a64_csp_f_div("xfn_cspt");
  const auto ev_tu = xav_a64_csp_t_ev(tu);
  const auto ev_dv = xav_a64_csp_t_ev(dv);
  const auto ab = xav_a64_csp_f_call("xfn_cspt", {});
  const auto cs = [=](std::vector<AlVal> ev, std::vector<AlVal> c) -> std::vector<AlVal> {
    return xav_a64_csp_map_sec(
      ev,
      [=](std::vector<AlVal> s) -> std::vector<AlVal> {
        return xav_a64_csp_subst(s, al_nth(int64_t{6}, s), c);
      }
    );
  };
  return std::vector<AlVal>{
    al_list(
      "a64-csp-neg-trap-user-as-trap",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspt",
        int64_t{5},
        tu,
        cs(ev_tu, sexp(sexp(al_sym("calls"), sexp(int64_t{24}, sexp(al_sym("rt"), al_sym("trap")), int64_t{0}))))
      ),
      "does not match its machine shape"
    ),
    al_list(
      "a64-csp-neg-trap-user-brk",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspt",
        int64_t{5},
        xav_a64_csp_subst(
          tu,
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(
            sexp(al_sym("brk"), int64_t{0}),
            sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0})
          )
        ),
        ev_tu
      ),
      "does not match its machine shape"
    ),
    al_list(
      "a64-csp-neg-trap-user-no-ret",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspt",
        int64_t{5},
        xav_a64_csp_subst(
          tu,
          sexp(al_sym("lbl"), int64_t{10}),
          sexp(sexp(al_sym("lbl"), int64_t{10}), sexp(al_sym("b"), int64_t{10}))
        ),
        ev_tu
      ),
      "does not match its machine shape"
    ),
    al_list(
      "a64-csp-neg-trap-user-bne-target",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspt",
        int64_t{5},
        xav_a64_csp_subst(
          xav_a64_csp_subst(
            tu,
            sexp(al_sym("bcond"), "ne", int64_t{10}),
            sexp(sexp(al_sym("bcond"), "ne", int64_t{11}))
          ),
          sexp(al_sym("lbl"), int64_t{10}),
          sexp(sexp(al_sym("lbl"), int64_t{10}), sexp(al_sym("lbl"), int64_t{11}))
        ),
        ev_tu
      ),
      "does not match its machine shape"
    ),
    al_list(
      "a64-csp-neg-trap-user-no-forward",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspt",
        int64_t{5},
        xav_a64_csp_subst(
          tu,
          sexp(al_sym("str-x"), int64_t{16}, int64_t{28}, int64_t{224}),
          sexp(sexp(al_sym("nop")))
        ),
        ev_tu
      ),
      "does not match its machine shape"
    ),
    al_list(
      "a64-csp-neg-air-rt-b-error-as-trap-user",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspt",
        int64_t{5},
        ab,
        cs(xav_a64_csp_t_ev(ab), sexp(
          sexp(
            al_sym("calls"),
            sexp(int64_t{24}, sexp(al_sym("rt"), al_sym("trap-user")), int64_t{0})
          )
        ))
      ),
      "does not match its machine shape"
    ),
    al_list(
      "a64-csp-neg-div-trap-as-call",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspt",
        int64_t{0},
        dv,
        cs(ev_dv, sexp(
          sexp(
            al_sym("calls"),
            sexp(int64_t{16}, sexp(al_sym("call"), "rt_div_zero"), int64_t{1}),
            sexp(int64_t{21}, sexp(al_sym("rt"), al_sym("trap")), int64_t{0})
          )
        ))
      ),
      "does not match its machine shape"
    ),
    al_list(
      "a64-csp-neg-div-trap-as-trap-user",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspt",
        int64_t{0},
        dv,
        cs(ev_dv, sexp(
          sexp(
            al_sym("calls"),
            sexp(int64_t{16}, sexp(al_sym("rt"), al_sym("trap-user")), int64_t{0}),
            sexp(int64_t{21}, sexp(al_sym("rt"), al_sym("trap")), int64_t{0})
          )
        ))
      ),
      "does not match its machine shape"
    ),
    al_list(
      "a64-csp-neg-sp-bit",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspt",
        int64_t{5},
        ab,
        cs(xav_a64_csp_t_ev(ab), sexp(sexp(al_sym("calls"), sexp(int64_t{24}, sexp(al_sym("call"), "rt_b_error"), int64_t{0}))))
      ),
      "recorded safepoint bit"
    ),
    al_list(
      "a64-csp-neg-dup-call",
      nullptr,
      xav_a64_csp_v2(
        "xfn_cspt",
        int64_t{5},
        ab,
        cs(xav_a64_csp_t_ev(ab), sexp(
          sexp(
            al_sym("calls"),
            sexp(int64_t{24}, sexp(al_sym("call"), "rt_b_error"), int64_t{1}),
            sexp(int64_t{24}, sexp(al_sym("call"), "rt_b_error"), int64_t{1})
          )
        ))
      ),
      "duplicate call record"
    ),
  };
}

/// Build an unprivileged AIR-bound AArch64 MIR dump with one function `fname` and instruction list `insts`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_l2_air_dump(std::string fname, std::vector<AlVal> insts) {
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump-v2"),
    "l2-neg",
    nullptr,
    al_list(
      al_sym("air-module"),
      al_sym("m"),
      al_list(
        al_sym("func"),
        al_sym(fname),
        sexp(sexp(al_sym("a"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("b0"),
          sexp(sexp(al_sym("a"), al_sym("val"))),
          sexp(al_sym("ret"), al_sym("a"))
        )
      )
    ),
    al_list(
      al_list(
        fname,
        int64_t{0},
        int64_t{16},
        true,
        insts,
        nullptr,
        sexp(al_sym("ev"), int64_t{1})
      )
    ),
  };
}

/// L2-Opus (privileged D4a/system opcodes in unprivileged AArch64 AIR-bound MIR) and L1-Opus (large rt_alloc > 32768 B).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_l2_cases() {
  return std::vector<AlVal>{
    al_list(
      "l2-neg-a64-unpriv-air-msr",
      nullptr,
      xav_a64_l2_air_dump(
        "xfn_a64l2_1",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64l2_1"),
          sexp(al_sym("msr-sysreg"), int64_t{0}, int64_t{24345}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_a64l2_1@1: forbidden privileged/system instruction in unprivileged AIR-bound MIR: msr-sysreg"
    ),
    al_list(
      "l2-neg-a64-unpriv-air-dc-ivac",
      nullptr,
      xav_a64_l2_air_dump(
        "xfn_a64l2_2",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64l2_2"),
          sexp(al_sym("dc-ivac"), int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_a64l2_2@1: forbidden privileged/system instruction in unprivileged AIR-bound MIR: dc-ivac"
    ),
    al_list(
      "l2-neg-a64-unpriv-air-wfi-dead",
      nullptr,
      xav_a64_l2_air_dump(
        "xfn_a64l2_3",
        sexp(
          sexp(al_sym("lbl"), "xfn_a64l2_3"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("wfi"))
        )
      ),
      "xfn_a64l2_3@3: forbidden privileged/system instruction in unprivileged AIR-bound MIR: wfi"
    ),
    al_list(
      "l1-neg-a64-x27-large-rt-alloc",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_a64l1_1",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_a64l1_1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{16}, int64_t{1}),
          sexp(al_sym("bl"), "rt_alloc"),
          sexp(al_sym("add-i"), int64_t{27}, int64_t{0}, int64_t{8}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_a64l1_1@6: unaligned or unchecked batch bump on x27 after rt_alloc"
    ),
    al_list(
      "a64-neg-x27-unbounded-add-r",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_n1",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_n1"),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Lslow"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Lslow"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_n1@4: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-neg-const-add-r",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_n2",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_n2"),
          sexp(al_sym("movn"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{1}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Lslow"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Lslow"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_n2@5: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-unaligned-add-i",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_n3",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_n3"),
          sexp(al_sym("add-i"), int64_t{16}, int64_t{27}, int64_t{3}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Lslow"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Lslow"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_n3@4: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-bounded-unaligned-add-r",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_n4",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_n4"),
          sexp(al_sym("movz"), int64_t{16}, int64_t{8192}, int64_t{1}),
          sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
          sexp(al_sym("bcond"), "hi", ".Lslow"),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Lslow"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Lslow"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_n4@7: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-stale-hp-pre-across-call",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_n6",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_n6"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{16}, int64_t{0}),
          sexp(al_sym("bl"), "rt_alloc"),
          sexp(al_sym("cmp-r"), int64_t{19}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{19}),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_n6@10: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-stale-dyn-hp-pre-across-call",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_n7",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_n7"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{64}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("and-bm"), int64_t{0}, int64_t{0}, int64_t{61}, int64_t{60}),
          sexp(al_sym("add-r"), int64_t{19}, int64_t{27}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{16}, int64_t{0}),
          sexp(al_sym("bl"), "rt_alloc"),
          sexp(al_sym("cmp-r"), int64_t{19}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{19}),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_n7@14: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-stale-hp-cand-across-call",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_n8",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_n8"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{27}, int64_t{16}),
          sexp(al_sym("cmp-r"), int64_t{19}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{16}, int64_t{0}),
          sexp(al_sym("bl"), "rt_alloc"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{19}),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("ldp-off"), int64_t{19}, int64_t{20}, int64_t{31}, int64_t{0}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_n8@10: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-aligned-unbounded-add-r",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_n5",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_n5"),
          sexp(al_sym("and-bm"), int64_t{0}, int64_t{0}, int64_t{61}, int64_t{60}),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Lslow"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Lslow"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_n5@5: corrupted heap pointer x27"
    ),
    al_list(
      "t2-neg-a64-raw-mv-stur-tc216",
      nullptr,
      al_list(
        al_sym("xa-air-a64-mir-dump-v2"),
        "a64-t2",
        nullptr,
        sexp(
          al_sym("air-module"),
          "m",
          sexp(
            al_sym("func"),
            "f_rmv",
            sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), sexp(al_sym("conv"), al_sym("raw-mv"))),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
              sexp(al_sym("ret"), al_sym("x"), al_sym("y"))
            )
          )
        ),
        al_list(
          al_list(
            "xfn_f_rmv",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_f_rmv"),
              sexp(al_sym("stur-x"), int64_t{31}, int64_t{28}, int64_t{216}),
              sexp(al_sym("ret"))
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(
                al_sym("csp-v1"),
                int64_t{0},
                int64_t{-1},
                sexp(
                  al_sym("imap"),
                  sexp(al_sym("fn"), "f_rmv"),
                  sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{1}, int64_t{3})
                ),
                sexp(
                  al_sym("def"),
                  sexp("x", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x0"),
                  sexp("y", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1")
                ),
                sexp(al_sym("use")),
                sexp(al_sym("calls"))
              ),
              sexp(al_sym("air-fn"), "f_rmv"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      ),
      "xfn_f_rmv@1: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)"
    ),
  };
}

/// Pin fixtures for AArch64 x27 bump bounds/alignment/merge, raw-mv TC with call, and non-x28 TC copy stores.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_x27_pin_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-neg-x27-cmp-r-signed-gt",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_c04",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_c04"),
          sexp(al_sym("movz"), int64_t{16}, int64_t{64}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
          sexp(al_sym("bcond"), "gt", ".Ls"),
          sexp(al_sym("and-bm"), int64_t{0}, int64_t{0}, int64_t{61}, int64_t{60}),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_c04@8: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-cmp-r-1g-hi",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_h02",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_h02"),
          sexp(al_sym("movz"), int64_t{16}, int64_t{16384}, int64_t{1}),
          sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("and-bm"), int64_t{0}, int64_t{0}, int64_t{61}, int64_t{60}),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_h02@8: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-cmp-r-flag-collision",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_c02",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_c02"),
          sexp(al_sym("movz"), int64_t{16}, int64_t{4}, int64_t{0}),
          sexp(al_sym("movk"), int64_t{16}, int64_t{32768}, int64_t{1}),
          sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("and-bm"), int64_t{0}, int64_t{0}, int64_t{61}, int64_t{60}),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_c02@9: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-const-unaligned-add-r",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_h04",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_h04"),
          sexp(al_sym("movz"), int64_t{1}, int64_t{12}, int64_t{0}),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{1}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_h04@5: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-chain-unaligned-step",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_h10",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_h10"),
          sexp(al_sym("add-i"), int64_t{16}, int64_t{27}, int64_t{8}),
          sexp(al_sym("add-i"), int64_t{17}, int64_t{16}, int64_t{7}),
          sexp(al_sym("cmp-r"), int64_t{17}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{17}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_h10@5: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-aligned-plus-add-i4",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_h12",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_h12"),
          sexp(al_sym("movz"), int64_t{16}, int64_t{64}, int64_t{0}),
          sexp(al_sym("and-bm"), int64_t{0}, int64_t{0}, int64_t{61}, int64_t{60}),
          sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{4}),
          sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_h12@9: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-ubfm-lsl2",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_h14",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_h14"),
          sexp(al_sym("movz"), int64_t{16}, int64_t{64}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("ubfm"), int64_t{0}, int64_t{0}, int64_t{62}, int64_t{61}),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_h14@8: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-movrr-unaligned",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_h15",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_h15"),
          sexp(al_sym("add-i"), int64_t{17}, int64_t{27}, int64_t{8}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{64}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{1}, int64_t{16}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{1}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_h15@9: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-andbm-lowmask",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_h16",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_h16"),
          sexp(al_sym("add-i"), int64_t{17}, int64_t{27}, int64_t{8}),
          sexp(al_sym("and-bm"), int64_t{0}, int64_t{0}, int64_t{0}, int64_t{5}),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_h16@6: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-aligned-then-ldrb",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_h17",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_h17"),
          sexp(al_sym("add-i"), int64_t{17}, int64_t{27}, int64_t{8}),
          sexp(al_sym("and-bm"), int64_t{0}, int64_t{0}, int64_t{61}, int64_t{60}),
          sexp(al_sym("ldr-b"), int64_t{0}, int64_t{1}, int64_t{0}),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_h17@7: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-merge-nonempty-align",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_h18",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_h18"),
          sexp(al_sym("add-i"), int64_t{17}, int64_t{27}, int64_t{8}),
          sexp(al_sym("and-bm"), int64_t{1}, int64_t{1}, int64_t{61}, int64_t{60}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{64}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{0}, int64_t{16}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("cbz"), int64_t{2}, ".Lj"),
          sexp(al_sym("and-bm"), int64_t{0}, int64_t{0}, int64_t{61}, int64_t{60}),
          sexp(al_sym("lbl"), ".Lj"),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{27}, int64_t{0}),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_h18@12: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-merge-left-delta",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_h19",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_h19"),
          sexp(al_sym("cbz"), int64_t{2}, ".La"),
          sexp(al_sym("add-i"), int64_t{16}, int64_t{27}, int64_t{8}),
          sexp(al_sym("b"), ".Lj"),
          sexp(al_sym("lbl"), ".La"),
          sexp(al_sym("add-i"), int64_t{17}, int64_t{27}, int64_t{8}),
          sexp(al_sym("sub-i"), int64_t{16}, int64_t{27}, int64_t{64}),
          sexp(al_sym("lbl"), ".Lj"),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_h19@10: corrupted heap pointer x27"
    ),
    al_list(
      "a64-neg-x27-merge-right-delta",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_x27_h19b",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_x27_h19b"),
          sexp(al_sym("cbz"), int64_t{2}, ".La"),
          sexp(al_sym("add-i"), int64_t{17}, int64_t{27}, int64_t{8}),
          sexp(al_sym("sub-i"), int64_t{16}, int64_t{27}, int64_t{64}),
          sexp(al_sym("b"), ".Lj"),
          sexp(al_sym("lbl"), ".La"),
          sexp(al_sym("add-i"), int64_t{16}, int64_t{27}, int64_t{8}),
          sexp(al_sym("lbl"), ".Lj"),
          sexp(al_sym("cmp-r"), int64_t{16}, int64_t{26}),
          sexp(al_sym("bcond"), "hi", ".Ls"),
          sexp(al_sym("mov-rr"), int64_t{27}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ls"),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("ret"))
        )
      ),
      "xfn_x27_h19b@10: corrupted heap pointer x27"
    ),
    al_list(
      "t2-neg-a64-raw-mv-xzr216-with-call",
      nullptr,
      al_list(
        al_sym("xa-air-a64-mir-dump-v2"),
        "a64-t2",
        nullptr,
        sexp(
          al_sym("air-module"),
          "m",
          sexp(
            al_sym("func"),
            "f_rmv2",
            sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), sexp(al_sym("conv"), al_sym("raw-mv"))),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
              sexp(al_sym("ret"), al_sym("x"), al_sym("y"))
            )
          )
        ),
        al_list(
          al_list(
            "xfn_f_rmv2",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_f_rmv2"),
              sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
              sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
              sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("stur-x"), int64_t{31}, int64_t{28}, int64_t{216}),
              sexp(al_sym("movz"), int64_t{0}, int64_t{16}, int64_t{0}),
              sexp(al_sym("bl"), "rt_alloc"),
              sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
              sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
              sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
              sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
              sexp(al_sym("ret"))
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(
                al_sym("csp-v1"),
                int64_t{0},
                int64_t{-1},
                sexp(
                  al_sym("imap"),
                  sexp(al_sym("fn"), "f_rmv2"),
                  sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{1}, int64_t{12})
                ),
                sexp(
                  al_sym("def"),
                  sexp("x", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x0"),
                  sexp("y", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1")
                ),
                sexp(al_sym("use")),
                sexp(al_sym("calls"), sexp(int64_t{6}, sexp(al_sym("rt"), al_sym("alloc")), int64_t{1}))
              ),
              sexp(al_sym("air-fn"), "f_rmv2"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      ),
      "xfn_f_rmv2@4: raw-mv function must not write TC mv-count/mv-marker/mv-roots (216..263)"
    ),
    al_list(
      "t2-neg-a64-raw-mv-tc232-copy",
      nullptr,
      al_list(
        al_sym("xa-air-a64-mir-dump-v2"),
        "a64-t2",
        nullptr,
        sexp(
          al_sym("air-module"),
          "m",
          sexp(
            al_sym("func"),
            "f_rmv3",
            sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), sexp(al_sym("conv"), al_sym("raw-mv"))),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
              sexp(al_sym("ret"), al_sym("x"), al_sym("y"))
            )
          )
        ),
        al_list(
          al_list(
            "xfn_f_rmv3",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_f_rmv3"),
              sexp(al_sym("add-i"), int64_t{5}, int64_t{28}, int64_t{232}),
              sexp(al_sym("stur-x"), int64_t{31}, int64_t{5}, int64_t{0}),
              sexp(al_sym("ret"))
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(
                al_sym("csp-v1"),
                int64_t{0},
                int64_t{-1},
                sexp(
                  al_sym("imap"),
                  sexp(al_sym("fn"), "f_rmv3"),
                  sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{1}, int64_t{4})
                ),
                sexp(
                  al_sym("def"),
                  sexp("x", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x0"),
                  sexp("y", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1")
                ),
                sexp(al_sym("use")),
                sexp(al_sym("calls"))
              ),
              sexp(al_sym("air-fn"), "f_rmv3"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      ),
      "xfn_f_rmv3@2: raw-mv function must not write TC mv-count/mv-marker/mv-roots through non-x28 TC copy [x28 + 232]"
    ),
    al_list(
      "t2-neg-a64-raw-mv-tc240-strx-copy",
      nullptr,
      al_list(
        al_sym("xa-air-a64-mir-dump-v2"),
        "a64-t2",
        nullptr,
        sexp(
          al_sym("air-module"),
          "m",
          sexp(
            al_sym("func"),
            "f_rmv4",
            sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
            al_sym("->"),
            sexp(al_sym("val"), al_sym("val")),
            sexp(al_sym("attrs"), sexp(al_sym("conv"), al_sym("raw-mv"))),
            sexp(
              al_sym("block"),
              al_sym("entry"),
              sexp(sexp(al_sym("x"), al_sym("val")), sexp(al_sym("y"), al_sym("val"))),
              sexp(al_sym("ret"), al_sym("x"), al_sym("y"))
            )
          )
        ),
        al_list(
          al_list(
            "xfn_f_rmv4",
            int64_t{0},
            int64_t{16},
            nullptr,
            sexp(
              sexp(al_sym("lbl"), "xfn_f_rmv4"),
              sexp(al_sym("add-i"), int64_t{5}, int64_t{28}, int64_t{8}),
              sexp(al_sym("str-x"), int64_t{0}, int64_t{5}, int64_t{240}),
              sexp(al_sym("ret"))
            ),
            nullptr,
            sexp(
              al_sym("ev"),
              int64_t{1},
              sexp(
                al_sym("csp-v1"),
                int64_t{0},
                int64_t{-1},
                sexp(
                  al_sym("imap"),
                  sexp(al_sym("fn"), "f_rmv4"),
                  sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{1}, int64_t{4})
                ),
                sexp(
                  al_sym("def"),
                  sexp("x", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x0"),
                  sexp("y", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1")
                ),
                sexp(al_sym("use")),
                sexp(al_sym("calls"))
              ),
              sexp(al_sym("air-fn"), "f_rmv4"),
              sexp(
                al_sym("tier2-v1"),
                sexp(
                  al_sym("sig"),
                  sexp(al_sym("params"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("rets"), al_sym("val"), al_sym("val")),
                  sexp(al_sym("raw-mv"))
                ),
                sexp(
                  al_sym("layout"),
                  sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
                  sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
                ),
                int64_t{0},
                int64_t{0},
                sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
                sexp(al_sym("calls"))
              )
            )
          )
        )
      ),
      "xfn_f_rmv4@2: raw-mv function must not write TC mv-count/mv-marker/mv-roots through non-x28 TC copy [x28 + 248]"
    ),
  };
}

/// Helper building a `-v1` AArch64 MIR dump with explicit `ngc` so `xav-a64-gc-r14-verify-mod` is exercised directly.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_r14_v1(std::string fname, int64_t ngc, std::vector<AlVal> insts) {
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump"),
    "a64-test",
    nullptr,
    nullptr,
    al_list(al_list(fname, ngc, int64_t{64}, true, insts)),
  };
}

/// P9-2 AArch64 GC-root value-kind R1-R4 negative fault-injection fixtures (13 cases covering R1, R2, R3, R4).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_gc_r14_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-r14-neg-r1-uninit-slot",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r14n1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r1-raw-alu-slot",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r14n2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("add-i"), int64_t{1}, int64_t{0}, int64_t{1}),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r1-raw-x19",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r14n3",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n3"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("sbfm"), int64_t{19}, int64_t{0}, int64_t{3}, int64_t{63}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r14-neg-r1-fmov-x20",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r14n4",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n4"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{20}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("fmov-xd"), int64_t{20}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{20}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x20"
    ),
    al_list(
      "a64-r14-neg-r1-raw-stack-smuggle",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r14n5",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n5"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("add-i"), int64_t{1}, int64_t{0}, int64_t{1}),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("ldur-x"), int64_t{2}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("stur-x"), int64_t{2}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r3-post-call-scratch",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r14n6",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n6"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{7}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r2-fp-in-gc-slot",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n7",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n7"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("str-d"), int64_t{0}, int64_t{31}, int64_t{8}),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R2 violation: unboxed float/narrow write"
    ),
    al_list(
      "a64-r14-neg-r2-simd-in-gc-slot",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n8",
        int64_t{3},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n8"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{16}, int64_t{16}, int64_t{29}, int64_t{-4}),
          sexp(al_sym("str-q"), int64_t{0}, int64_t{31}, int64_t{16}),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R2 violation: unboxed SIMD write"
    ),
    al_list(
      "a64-r14-neg-r2-narrow-in-gc-slot",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n9",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n9"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("str-w"), int64_t{0}, int64_t{31}, int64_t{8}),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R2 violation: unboxed float/narrow write"
    ),
    al_list(
      "a64-r14-neg-r3-corrupt-hdr",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n10",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n10"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("str-x"), int64_t{0}, int64_t{31}, int64_t{24}),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R3/R4 violation: non-constant or invalid GC frame header"
    ),
    al_list(
      "a64-r14-neg-r4-missing-hdr",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n11",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n11"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R4 violation: GC-capable call rt_b_cons without counted frame header"
    ),
    al_list(
      "a64-r14-neg-r4-hdr-too-small",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n12",
        int64_t{3},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n12"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{1}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R4 violation: GC frame header count N=1 < required 3"
    ),
    al_list(
      "a64-r14-neg-r4-csroot-in-raw",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n13",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n13"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-8}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{16}, int64_t{16}, int64_t{29}, int64_t{-3}),
          sexp(al_sym("stur-x"), int64_t{19}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R4 violation: modified callee-saved GC root reg x19 not saved in counted GC slot"
    ),
    al_list(
      "a64-r14-neg-r1-unguarded-param-add",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n14",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n14"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("add-r"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r1-unrelated-cbz-tst",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n15",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n15"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{8}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}),
          sexp(al_sym("tst-bm"), int64_t{8}, int64_t{0}, int64_t{2}),
          sexp(al_sym("cbz"), int64_t{1}, ".Ltaken"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret")),
          sexp(al_sym("lbl"), ".Ltaken"),
          sexp(al_sym("stur-x"), int64_t{8}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r2-unaligned-stur-gc",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n16",
        int64_t{3},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n16"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{3}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{16}, int64_t{16}, int64_t{29}, int64_t{-4}),
          sexp(al_sym("movz"), int64_t{8}, int64_t{1}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{8}, int64_t{29}, int64_t{-31}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R2/R3 violation: unaligned store (stur-x) overlaps GC-root or header slots"
    ),
    al_list(
      "a64-r14-neg-r4-uncounted-csroot",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n17",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n17"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("stur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R4 violation: modified callee-saved GC root reg x19 not saved in counted GC slot"
    ),
    al_list(
      "a64-r14-neg-r2-movrr-fp-alias",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n18",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n18"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("mov-rr"), int64_t{8}, int64_t{29}),
          sexp(al_sym("stur-d"), int64_t{0}, int64_t{8}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R2 violation: unboxed float/narrow write"
    ),
  };
}

/// Extra P9-2 R1-R4 negative fixtures pinning strict pfix closure on ubfm/lslv/madd/and-r-lsl & killed mod-8 aliases.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_gc_r14_cases_b() {
  return std::vector<AlVal>{
    al_list(
      "a64-r14-neg-r1-copied-fp-alias-kill",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r14n5b",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n5b"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ldur-x"), int64_t{10}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("mov-rr"), int64_t{11}, int64_t{29}),
          sexp(al_sym("movz"), int64_t{12}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{12}, int64_t{11}, int64_t{-24}),
          sexp(al_sym("tst-bm"), int64_t{10}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", int64_t{1}),
          sexp(al_sym("ldur-x"), int64_t{13}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ubfm"), int64_t{13}, int64_t{13}, int64_t{63}, int64_t{62}),
          sexp(al_sym("stur-x"), int64_t{13}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), int64_t{1}),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r1-cmprlsl-clobbers-tst",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r14n5c",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n5c"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ldur-x"), int64_t{10}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("tst-bm"), int64_t{10}, int64_t{0}, int64_t{2}),
          sexp(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}),
          sexp(al_sym("cmp-r-lsl"), int64_t{11}, int64_t{11}, int64_t{1}),
          sexp(al_sym("bcond"), "ne", int64_t{1}),
          sexp(al_sym("ldur-x"), int64_t{13}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ubfm"), int64_t{13}, int64_t{13}, int64_t{63}, int64_t{62}),
          sexp(al_sym("stur-x"), int64_t{13}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), int64_t{1}),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r1-ubfm-lsl1-raw",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n17",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n17"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{8}, int64_t{1}, int64_t{0}),
          sexp(al_sym("ubfm"), int64_t{8}, int64_t{8}, int64_t{63}, int64_t{62}),
          sexp(al_sym("stur-x"), int64_t{8}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r1-lslv-raw",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n18",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n18"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{8}, int64_t{1}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{3}, int64_t{0}),
          sexp(al_sym("lslv"), int64_t{8}, int64_t{8}, int64_t{1}),
          sexp(al_sym("stur-x"), int64_t{8}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r1-madd-raw-acc",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n19",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n19"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{8}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{2}, int64_t{3}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{8}, int64_t{1}, int64_t{0}),
          sexp(al_sym("madd"), int64_t{8}, int64_t{1}, int64_t{2}, int64_t{8}),
          sexp(al_sym("stur-x"), int64_t{8}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r1-and-r-lsl-raw",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n20",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n20"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{8}, int64_t{5}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{1}, int64_t{0}),
          sexp(al_sym("and-r-lsl"), int64_t{8}, int64_t{8}, int64_t{1}, int64_t{2}),
          sexp(al_sym("stur-x"), int64_t{8}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r1-mod8-alias-killed",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r14n21",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r14n21"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("add-i"), int64_t{3}, int64_t{0}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
          sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", ".Ltrap"),
          sexp(al_sym("stur-x"), int64_t{3}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Ltrap"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-csp-neg-lit-i64-drop-reload",
      nullptr,
      xav_a64_csp_lit_i64_dump("xfn_liti64_bad", int64_t{40}, false),
      "differs from the machine saves"
    ),
    al_list(
      "a64-r14-neg-air-phi-nonfix",
      nullptr,
      xav_a64_r14_phi_dump("xfn_phin1", al_sym("nonfix")),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-air-phi-handler",
      nullptr,
      xav_a64_r14_phi_dump("xfn_phin2", al_sym("handler")),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-air-entry-backedge",
      nullptr,
      xav_a64_r14_phi_dump("xfn_phin3", al_sym("entry")),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-air-switch-nonfix",
      nullptr,
      xav_a64_r14_phi_dump("xfn_phin4", al_sym("switch")),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r1-ubfiz-shift2-raw",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r525n1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r525n1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{8}, int64_t{1}, int64_t{0}),
          sexp(al_sym("ubfm"), int64_t{8}, int64_t{8}, int64_t{62}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{8}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r1-ubfx-61-61-raw",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r525n2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r525n2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{8}, int64_t{1}, int64_t{0}),
          sexp(al_sym("ubfm"), int64_t{8}, int64_t{8}, int64_t{61}, int64_t{61}),
          sexp(al_sym("stur-x"), int64_t{8}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r14-neg-r1-sbfm-clobbers-tag",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r525n3",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r525n3"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("and-bm"), int64_t{10}, int64_t{2}, int64_t{0}, int64_t{2}),
          sexp(al_sym("sbfm"), int64_t{10}, int64_t{3}, int64_t{3}, int64_t{63}),
          sexp(al_sym("cbnz"), int64_t{10}, ".Lskip"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{2}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r14-neg-r1-csel-unverified-mv",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r525n4",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r525n4"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{8}, int64_t{0}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("csel"), int64_t{5}, int64_t{5}, int64_t{16}, "gt"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{5}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r14-neg-r1-ccmp-wrong-nzcv",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r581n1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r581n1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
          sexp(al_sym("tst-bm"), int64_t{19}, int64_t{0}, int64_t{2}),
          sexp(al_sym("ccmp-i"), int64_t{19}, int64_t{0}, int64_t{0}, "eq"),
          sexp(al_sym("bcond"), "le", ".Lskip"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{19}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r14-neg-r1-ccmp-wrong-cond",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r581n2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r581n2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("mov-rr"), int64_t{19}, int64_t{0}),
          sexp(al_sym("tst-bm"), int64_t{19}, int64_t{0}, int64_t{2}),
          sexp(al_sym("ccmp-i"), int64_t{19}, int64_t{0}, int64_t{4}, "ne"),
          sexp(al_sym("bcond"), "le", ".Lskip"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{19}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r14-neg-r1-x30-lr-fixnum-guard",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r581n3",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r581n3"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("tst-bm"), int64_t{30}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", ".Lskip"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{30}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
  };
}

/// Negative R1-R4 GC-root fixtures for `csinc`/`csinv`: reject invalid-tag constants (8+1=9, ~8=-9), non-constant r2,
/// and treating a `nil|1` `csinc` result as a fixnum (`pfix`).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_gc_csop_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-r14-neg-r1-csinc-bad-tag",
      nullptr,
      xav_a64_r14_v1(
        "xfn_csopn1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_csopn1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{8}, int64_t{0}),
          sexp(al_sym("csinc"), int64_t{19}, int64_t{5}, int64_t{5}, "eq"),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r14-neg-r1-csinv-bad-tag",
      nullptr,
      xav_a64_r14_v1(
        "xfn_csopn2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_csopn2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{8}, int64_t{0}),
          sexp(al_sym("csinv"), int64_t{19}, int64_t{5}, int64_t{5}, "eq"),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r14-neg-r1-csinc-nonconst",
      nullptr,
      xav_a64_r14_v1(
        "xfn_csopn3",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_csopn3"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("csinc"), int64_t{19}, int64_t{0}, int64_t{0}, "eq"),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r14-neg-r1-csinc-nil-not-pfix",
      nullptr,
      xav_a64_r14_v1(
        "xfn_csopn4",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_csopn4"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("csinc"), int64_t{5}, int64_t{5}, int64_t{5}, "eq"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{5}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
  };
}

/// R672 negative soundness pins for stack-alias kill, wrong `csel` cc after `tst-bm`, and non-tag0 `orr-bm` in GC slot.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r672_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-r672-neg-stk-store-kills-slot-alias",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r672n1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r672n1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("stur-x"), int64_t{0}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{5}, int64_t{5}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("tst-bm"), int64_t{1}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", ".Lskip"),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r672-neg-csel-wrong-cc-raw",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r672n2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r672n2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}),
          sexp(al_sym("csel"), int64_t{0}, int64_t{0}, int64_t{2}, "ne"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r672-neg-orrbm-tag7-gcslot",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r672n3",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r672n3"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("orr-bm"), int64_t{16}, int64_t{31}, int64_t{0}, int64_t{51}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "stur-x stores the raw constant 4503599627370495 into a GC slot"
    ),
    al_list(
      "a64-r14-neg-andbm-src-clobber",
      nullptr,
      xav_a64_r14_v1(
        "xfn_intp_n1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_intp_n1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("and-bm"), int64_t{10}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
          sexp(al_sym("cbnz"), int64_t{10}, ".Lskip"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r14-neg-cmpi-nonfixconst",
      nullptr,
      xav_a64_r14_v1(
        "xfn_fxc_n1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_fxc_n1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{7}),
          sexp(al_sym("bcond"), "ne", ".Lskip"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r14-neg-cmpi-fixconst-wrong-pol",
      nullptr,
      xav_a64_r14_v1(
        "xfn_fxc_n2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_fxc_n2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("cmp-i"), int64_t{0}, int64_t{64}),
          sexp(al_sym("bcond"), "eq", ".Lskip"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
  };
}

/// Negative AArch64 GC-root & indirect-call fixtures for `orr-bm0`, fixnum-guarded `csel`, and static-closure `adr-lbl-add`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_gc_bm0_csel_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-r14-neg-r1-orrbm0-bad-tag",
      nullptr,
      xav_a64_r14_v1(
        "xfn_bm0n1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_bm0n1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("orr-bm0"), int64_t{19}, int64_t{31}, int64_t{0}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r14-neg-r1-csel-wrong-cc",
      nullptr,
      xav_a64_r14_v1(
        "xfn_csfxn1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_csfxn1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("csel"), int64_t{1}, int64_t{31}, int64_t{0}, "eq"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{1}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r14-neg-r1-csel-untested-reg",
      nullptr,
      xav_a64_r14_v1(
        "xfn_csfxn2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_csfxn2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("tst-bm"), int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("csel"), int64_t{1}, int64_t{31}, int64_t{2}, "ne"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{1}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-neg-adr-lbl-add-nonclo-blr",
      nullptr,
      xav_a64_r14_v1(
        "xfn_adrcn1",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_adrcn1"),
          sexp(al_sym("adr-lbl-add"), int64_t{9}, "xstr_1", int64_t{4}),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
          sexp(al_sym("blr"), int64_t{16}),
          sexp(al_sym("ret"))
        )
      ),
      "unvalidated indirect call blr x16"
    ),
    al_list(
      "a64-neg-adr-lbl-add-wrong-tag-blr",
      nullptr,
      xav_a64_r14_v1(
        "xfn_adrcn2",
        int64_t{0},
        sexp(
          sexp(al_sym("lbl"), "xfn_adrcn2"),
          sexp(al_sym("adr-lbl-add"), int64_t{9}, "xclo_lam_1", int64_t{2}),
          sexp(al_sym("ldur-x"), int64_t{16}, int64_t{9}, int64_t{4}),
          sexp(al_sym("blr"), int64_t{16}),
          sexp(al_sym("ret"))
        )
      ),
      "unvalidated indirect call blr x16"
    ),
  };
}

/// R703 hostile negative soundness pins for N=0 bitmask masks, SP-adj tag-test clobber, store-skipping clobber,
/// quote-fixvec bounds/offset/cc/clobber attacks, and non-fixnum `raw-mv` lane across safepoint.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_r703_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-r703-neg-orrbm0-tag4-gcslot",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r703n1",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r703n1"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("orr-bm0"), int64_t{16}, int64_t{31}, int64_t{30}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r703-neg-orrbm0-es4-s1-gcslot",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r703n2",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r703n2"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("orr-bm0"), int64_t{16}, int64_t{31}, int64_t{1}, int64_t{57}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r703-neg-orrbm0-es2-gcslot",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r703n3",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r703n3"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("orr-bm0"), int64_t{16}, int64_t{31}, int64_t{1}, int64_t{60}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r703-neg-orrbm0-nonfix-src",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r703n4",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r703n4"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("orr-bm0"), int64_t{16}, int64_t{0}, int64_t{29}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r703-neg-sp-adj-clob-src",
      nullptr,
      xav_a64_r14_v1(
        "xfn_r703n5",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r703n5"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("and-bm"), int64_t{12}, int64_t{0}, int64_t{0}, int64_t{2}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("movz"), int64_t{0}, int64_t{5}, int64_t{0}),
          sexp(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{16}),
          sexp(al_sym("cbnz"), int64_t{12}, ".Lskip"),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r703-neg-orr-movz-tstbm-mul",
      nullptr,
      xav_a64_csp_t_dump(
        "xfn_r703n6",
        int64_t{2},
        sexp(
          sexp(al_sym("lbl"), "xfn_r703n6"),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("orr-r"), int64_t{16}, int64_t{0}, int64_t{1}),
          sexp(al_sym("movz"), int64_t{1}, int64_t{5}, int64_t{0}),
          sexp(al_sym("tst-bm"), int64_t{16}, int64_t{0}, int64_t{2}),
          sexp(al_sym("bcond"), "ne", ".Lskip"),
          sexp(al_sym("mul"), int64_t{16}, int64_t{0}, int64_t{1}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("lbl"), ".Lskip"),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        )
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "a64-r703-neg-fxv-unchecked-add",
      nullptr,
      xav_a64_r703_fxv_dump(
        "xfn_r703n7",
        sexp(
          sexp(al_sym("movn"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{0}, int64_t{16}),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{16}, int64_t{11}),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons")
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r703-neg-fxv-wrong-cc",
      nullptr,
      xav_a64_r703_fxv_dump(
        "xfn_r703n8",
        sexp(
          sexp(al_sym("ldur-x"), int64_t{2}, int64_t{0}, int64_t{3}),
          sexp(al_sym("movn"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("cmp-r-lsl"), int64_t{16}, int64_t{2}, int64_t{3}),
          sexp(al_sym("bcond"), "cc", ".Lskip"),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{0}, int64_t{16}),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{16}, int64_t{11}),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons")
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r703-neg-fxv-wrong-off19",
      nullptr,
      xav_a64_r703_fxv_dump(
        "xfn_r703n9",
        sexp(
          sexp(al_sym("ldur-x"), int64_t{2}, int64_t{0}, int64_t{3}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{0}, int64_t{0}),
          sexp(al_sym("cmp-r-lsl"), int64_t{16}, int64_t{2}, int64_t{3}),
          sexp(al_sym("bcond"), "cs", ".Lskip"),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{0}, int64_t{16}),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{16}, int64_t{19}),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons")
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r703-neg-fxv-movrr-kills-rv",
      nullptr,
      xav_a64_r703_fxv_dump(
        "xfn_r703n10",
        sexp(
          sexp(al_sym("ldur-x"), int64_t{2}, int64_t{0}, int64_t{3}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{0}, int64_t{0}),
          sexp(al_sym("cmp-r-lsl"), int64_t{16}, int64_t{0}, int64_t{3}),
          sexp(al_sym("bcond"), "cs", ".Lskip"),
          sexp(al_sym("add-r"), int64_t{16}, int64_t{0}, int64_t{16}),
          sexp(al_sym("ldur-x"), int64_t{0}, int64_t{16}, int64_t{11}),
          sexp(al_sym("add-i"), int64_t{19}, int64_t{0}, int64_t{8}),
          sexp(al_sym("bl"), "rt_b_cons")
        )
      ),
      "R1 violation: raw unboxed value in callee-saved GC root reg x19"
    ),
    al_list(
      "a64-r703-neg-rawmv-nonfix-x23",
      nullptr,
      xav_a64_r703_rawmv_dump("xfn_r703n11", true),
      "x23 read after a safepoint left it stale"
    ),
    al_list(
      "a64-csp-neg-r5ub-nonfix-stale",
      nullptr,
      xav_a64_csp_r5ub_dump("xfn_r5ub_n1", false, int64_t{8}, false),
      "x24 read after a safepoint left it stale"
    ),
    al_list(
      "a64-csp-neg-r5ub-step1-gcslot",
      nullptr,
      xav_a64_csp_r5ub_dump("xfn_r5ub_n2", true, int64_t{1}, true),
      "stores a word of unproven type"
    ),
    al_list(
      "a64-csp-neg-c0-gcok-tag0-param",
      nullptr,
      xav_a64_csp_c0_gcok_dump("xfn_r5ub_n3"),
      "x24 read after a safepoint left it stale"
    ),
    al_list(
      "a64-csp-neg-andbm-gap-src-clob",
      nullptr,
      xav_a64_csp_andbm_gap_dump("xfn_abgap_n1", true),
      "x17 read after a safepoint left it stale"
    ),
  };
}

/// Build an A-CSP dump testing slot-scoped constant edge-rename: `x1` holds raw `i64` `l_1` refined to `(k . 7)` while
/// `x5` carries `h.const 7` for `val` param `mr`; when `bad-p`, `x5` omits `7` and only `x1` holds `7`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_r1074_const_ren_dump(std::string fname, bool bad_p) {
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump-v2"),
    "a64-r1074-cren",
    nullptr,
    al_list(
      al_sym("air-module"),
      al_sym("m"),
      al_list(
        al_sym("func"),
        al_sym(fname),
        sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("x"), al_sym("i64"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("x"), al_sym("i64"))),
          sexp(
            al_sym("="),
            sexp(al_sym("c"), al_sym("b1")),
            sexp(al_sym("l.eq"), al_sym("x"), sexp(al_sym("i"), int64_t{7}))
          ),
          sexp(al_sym("br"), al_sym("c"), al_sym("b1"), al_sym("b2"))
        ),
        sexp(
          al_sym("block"),
          al_sym("b1"),
          nullptr,
          sexp(
            al_sym("="),
            sexp(al_sym("k"), al_sym("val")),
            sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{7}))
          ),
          sexp(al_sym("jump"), al_sym("j1"), al_sym("k"))
        ),
        sexp(
          al_sym("block"),
          al_sym("b2"),
          nullptr,
          sexp(al_sym("jump"), al_sym("j1"), al_sym("a"))
        ),
        sexp(
          al_sym("block"),
          al_sym("j1"),
          sexp(sexp(al_sym("mr"), al_sym("val"))),
          sexp(al_sym("attrs"), al_sym("cold")),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("a"),
              al_sym("a")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("sh"), al_sym("i64")),
            sexp(al_sym("l.shl"), al_sym("x"), sexp(al_sym("i"), int64_t{3}))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("fv"), al_sym("val")),
            sexp(al_sym("l.fix.word"), al_sym("sh")),
            sexp(al_sym("attr"), al_sym("tag0"), true)
          ),
          sexp(al_sym("ret"), al_sym("fv"))
        )
      )
    ),
    al_list(
      al_list(
        fname,
        int64_t{2},
        int64_t{48},
        true,
        al_list(
          al_list(al_sym("lbl"), fname),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("cmp-i"), int64_t{1}, int64_t{7}),
          sexp(al_sym("bcond"), "eq", ".Lb1"),
          sexp(al_sym("mov-rr"), int64_t{5}, int64_t{0}),
          sexp(al_sym("b"), ".Lj1"),
          sexp(al_sym("lbl"), ".Lb1"),
          al_if(bad_p, [&]() { return sexp(al_sym("movz"), int64_t{5}, int64_t{0}, int64_t{0}); }, [&]() { return sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}); }),
          sexp(al_sym("lbl"), ".Lj1"),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("ldur-x"), int64_t{5}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("ubfm"), int64_t{0}, int64_t{1}, int64_t{61}, int64_t{60}),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        ),
        nullptr,
        al_list(
          al_sym("ev"),
          int64_t{1},
          al_list(
            al_sym("csp-v1"),
            int64_t{2},
            int64_t{7},
            al_list(
              al_sym("imap"),
              al_list(al_sym("fn"), fname),
              sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{8}, int64_t{8}),
              sexp(int64_t{0}, int64_t{1}, al_sym("main"), int64_t{8}, int64_t{10}),
              sexp(int64_t{2}, int64_t{0}, al_sym("main"), int64_t{10}, int64_t{12}),
              sexp(int64_t{1}, int64_t{0}, al_sym("main"), int64_t{12}, int64_t{14}),
              sexp(int64_t{1}, int64_t{1}, al_sym("main"), int64_t{14}, int64_t{14}),
              sexp(int64_t{3}, int64_t{0}, al_sym("main"), int64_t{14}, int64_t{23}),
              sexp(int64_t{3}, int64_t{1}, al_sym("main"), int64_t{23}, int64_t{24}),
              sexp(int64_t{3}, int64_t{2}, al_sym("main"), int64_t{24}, int64_t{24}),
              sexp(int64_t{3}, int64_t{3}, al_sym("main"), int64_t{24}, int64_t{28})
            ),
            sexp(
              al_sym("def"),
              sexp("a", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x0"),
              sexp("x", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1"),
              sexp("mr", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x5"),
              sexp("k", sexp(sexp(al_sym("main"), int64_t{13}, int64_t{0})), "x5"),
              sexp("r", sexp(sexp(al_sym("main"), int64_t{18}, int64_t{0})), "x0"),
              sexp("sh", sexp(sexp(al_sym("main"), int64_t{23}, int64_t{0})), "x0"),
              sexp("fv", sexp(sexp(al_sym("main"), int64_t{-1}, int64_t{0})), "=sh")
            ),
            sexp(al_sym("use")),
            sexp(
              al_sym("calls"),
              sexp(
                int64_t{18},
                sexp(al_sym("air"), int64_t{3}, int64_t{0}, al_sym("main")),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("site"),
              int64_t{18},
              sexp(
                al_sym("plan"),
                sexp("x1", al_sym("raw"), int64_t{-32}),
                sexp("x5", al_sym("val"), int64_t{-24})
              )
            )
          ),
          al_list(al_sym("air-fn"), fname),
          sexp(
            al_sym("tier2-v1"),
            sexp(
              al_sym("sig"),
              sexp(al_sym("params"), al_sym("val"), al_sym("i64")),
              sexp(al_sym("rets"), al_sym("val")),
              al_sym("legacy")
            ),
            sexp(
              al_sym("layout"),
              sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
              sexp(int64_t{1}, al_sym("i64"), al_sym("gpr"), int64_t{1})
            ),
            int64_t{0},
            int64_t{0},
            sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
            sexp(al_sym("calls"))
          )
        )
      )
    ),
  };
}

/// Build an A-CSP dump testing empty-range `tj`-clamped watch: `bl rt_b_cons` followed by fused `cbnz 0 ".Lret"` inside
/// block 1's call range before merge label `.Lm` (also reached from block 0 skipping the call); `clob-p` clobbers `x0`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_r1074_tj_clamp_dump(std::string fname, bool clob_p) {
  const auto body = [&]() -> AlVal {
    if (clob_p) {
      return al_list(
        al_list(al_sym("lbl"), fname),
        sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
        sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
        sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
        sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
        sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
        sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
        sexp(al_sym("cbnz"), int64_t{1}, ".Lm"),
        sexp(al_sym("mov-rr"), int64_t{1}, int64_t{0}),
        sexp(al_sym("bl"), "rt_b_cons"),
        sexp(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}),
        sexp(al_sym("cbnz"), int64_t{0}, ".Lret"),
        sexp(al_sym("lbl"), ".Lm"),
        sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
        sexp(al_sym("lbl"), ".Lret"),
        sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
        sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
        sexp(al_sym("ret"))
      );
    } else {
      return al_list(
        al_list(al_sym("lbl"), fname),
        sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
        sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
        sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}),
        sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
        sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
        sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
        sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
        sexp(al_sym("cbnz"), int64_t{1}, ".Lm"),
        sexp(al_sym("mov-rr"), int64_t{1}, int64_t{0}),
        sexp(al_sym("bl"), "rt_b_cons"),
        sexp(al_sym("cbnz"), int64_t{0}, ".Lret"),
        sexp(al_sym("lbl"), ".Lm"),
        sexp(al_sym("movz"), int64_t{0}, int64_t{7}, int64_t{0}),
        sexp(al_sym("lbl"), ".Lret"),
        sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
        sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
        sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
        sexp(al_sym("ret"))
      );
    }
  }();
  const auto me = (clob_p ? int64_t{13} : int64_t{12});
  const auto ee = (clob_p ? int64_t{20} : int64_t{19});
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump-v2"),
    "a64-r1074-tj",
    nullptr,
    al_list(
      al_sym("air-module"),
      al_sym("m"),
      al_list(
        al_sym("func"),
        al_sym(fname),
        sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("c"), al_sym("b1"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("c"), al_sym("b1"))),
          sexp(al_sym("br"), al_sym("c"), al_sym("bm"), al_sym("b1"))
        ),
        sexp(
          al_sym("block"),
          al_sym("b1"),
          nullptr,
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("a"),
              al_sym("a")
            )
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("rb"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("r"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("rz"), al_sym("b1")),
            sexp(al_sym("l.eq"), al_sym("rb"), sexp(al_sym("i"), int64_t{0}))
          ),
          sexp(al_sym("br"), al_sym("rz"), al_sym("bm"), al_sym("bret"))
        ),
        sexp(al_sym("block"), al_sym("bret"), nullptr, sexp(al_sym("ret"), al_sym("r"))),
        sexp(
          al_sym("block"),
          al_sym("bm"),
          nullptr,
          sexp(
            al_sym("="),
            sexp(al_sym("z"), al_sym("val")),
            sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{7}))
          ),
          sexp(al_sym("ret"), al_sym("z"))
        )
      )
    ),
    al_list(
      al_list(
        fname,
        int64_t{2},
        int64_t{32},
        true,
        body,
        nullptr,
        al_list(
          al_sym("ev"),
          int64_t{1},
          al_list(
            al_sym("csp-v1"),
            int64_t{2},
            int64_t{7},
            al_list(
              al_sym("imap"),
              al_list(al_sym("fn"), fname),
              sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{8}, int64_t{9}),
              al_list(int64_t{1}, int64_t{0}, al_sym("main"), int64_t{9}, me),
              al_list(int64_t{1}, int64_t{1}, al_sym("main"), me, me),
              al_list(int64_t{1}, int64_t{2}, al_sym("main"), me, me),
              al_list(int64_t{1}, int64_t{3}, al_sym("main"), me, me),
              al_list(int64_t{3}, int64_t{0}, al_sym("main"), me, al_fx_add(me, int64_t{2})),
              al_list(int64_t{3}, int64_t{1}, al_sym("main"), al_fx_add(me, int64_t{2}), ee),
              al_list(int64_t{2}, int64_t{0}, al_sym("main"), ee, ee)
            ),
            al_list(
              al_sym("def"),
              sexp("a", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x0"),
              sexp("c", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1"),
              sexp("r", sexp(sexp(al_sym("main"), int64_t{10}, int64_t{0})), "x0"),
              sexp("rb", sexp(sexp(al_sym("main"), int64_t{-1}, int64_t{0})), "=r"),
              al_list(
                "z",
                al_list(al_list(al_sym("main"), al_fx_add(me, int64_t{1}), int64_t{0})),
                "x0"
              )
            ),
            sexp(al_sym("use")),
            sexp(
              al_sym("calls"),
              sexp(
                int64_t{10},
                sexp(al_sym("air"), int64_t{1}, int64_t{0}, al_sym("main")),
                int64_t{1}
              )
            )
          ),
          al_list(al_sym("air-fn"), fname),
          sexp(
            al_sym("tier2-v1"),
            sexp(
              al_sym("sig"),
              sexp(al_sym("params"), al_sym("val"), al_sym("b1")),
              sexp(al_sym("rets"), al_sym("val")),
              al_sym("legacy")
            ),
            sexp(
              al_sym("layout"),
              sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
              sexp(int64_t{1}, al_sym("b1"), al_sym("gpr"), int64_t{1})
            ),
            int64_t{0},
            int64_t{0},
            sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
            sexp(al_sym("calls"))
          )
        )
      )
    ),
  };
}

/// Build an A-CSP negative twin of `xav-a64-csp-r1074-const-ren-dump`: when `x` is a `val` (not `i64`) saved in raw
/// slot `[x29-32]` across `bl rt_b_cons`, reading `x1` after the safepoint MUST still be rejected as stale.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_r1074_const_val_neg(std::string fname) {
  return std::vector<AlVal>{
    al_sym("xa-air-a64-mir-dump-v2"),
    "a64-r1074-cvaln",
    nullptr,
    al_list(
      al_sym("air-module"),
      al_sym("m"),
      al_list(
        al_sym("func"),
        al_sym(fname),
        sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
        al_sym("->"),
        sexp(al_sym("val")),
        sexp(al_sym("attrs")),
        sexp(
          al_sym("block"),
          al_sym("entry"),
          sexp(sexp(al_sym("a"), al_sym("val")), sexp(al_sym("x"), al_sym("val"))),
          sexp(
            al_sym("="),
            sexp(al_sym("xb"), al_sym("i64")),
            sexp(al_sym("l.val.bits"), al_sym("x"))
          ),
          sexp(
            al_sym("="),
            sexp(al_sym("c"), al_sym("b1")),
            sexp(al_sym("l.eq"), al_sym("xb"), sexp(al_sym("i"), int64_t{7}))
          ),
          sexp(al_sym("br"), al_sym("c"), al_sym("b1"), al_sym("b2"))
        ),
        sexp(
          al_sym("block"),
          al_sym("b1"),
          nullptr,
          sexp(
            al_sym("="),
            sexp(al_sym("k"), al_sym("val")),
            sexp(al_sym("h.const"), sexp(al_sym("i"), int64_t{7}))
          ),
          sexp(al_sym("jump"), al_sym("j1"), al_sym("k"))
        ),
        sexp(
          al_sym("block"),
          al_sym("b2"),
          nullptr,
          sexp(al_sym("jump"), al_sym("j1"), al_sym("a"))
        ),
        sexp(
          al_sym("block"),
          al_sym("j1"),
          sexp(sexp(al_sym("mr"), al_sym("val"))),
          sexp(al_sym("attrs"), al_sym("cold")),
          sexp(
            al_sym("="),
            sexp(al_sym("r"), al_sym("val")),
            sexp(
              al_sym("call.rt"),
              sexp(al_sym("sym"), al_sym("rt_b_cons")),
              al_sym("a"),
              al_sym("a")
            )
          ),
          sexp(al_sym("ret"), al_sym("x"))
        )
      )
    ),
    al_list(
      al_list(
        fname,
        int64_t{2},
        int64_t{48},
        true,
        al_list(
          al_list(al_sym("lbl"), fname),
          sexp(al_sym("stp-pre"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{-2}),
          sexp(al_sym("mov-rr"), int64_t{29}, int64_t{31}),
          sexp(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{48}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{2}, int64_t{0}),
          sexp(al_sym("stp-off"), int64_t{19}, int64_t{16}, int64_t{29}, int64_t{-2}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("cmp-i"), int64_t{1}, int64_t{7}),
          sexp(al_sym("bcond"), "eq", ".Lb1"),
          sexp(al_sym("mov-rr"), int64_t{5}, int64_t{0}),
          sexp(al_sym("b"), ".Lj1"),
          sexp(al_sym("lbl"), ".Lb1"),
          sexp(al_sym("movz"), int64_t{5}, int64_t{7}, int64_t{0}),
          sexp(al_sym("lbl"), ".Lj1"),
          sexp(al_sym("stur-x"), int64_t{1}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("stur-x"), int64_t{5}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("mov-rr"), int64_t{1}, int64_t{0}),
          sexp(al_sym("bl"), "rt_b_cons"),
          sexp(al_sym("ldur-x"), int64_t{1}, int64_t{29}, int64_t{-32}),
          sexp(al_sym("ldur-x"), int64_t{5}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("movz"), int64_t{16}, int64_t{7}, int64_t{0}),
          sexp(al_sym("stur-x"), int64_t{16}, int64_t{29}, int64_t{-24}),
          sexp(al_sym("mov-rr"), int64_t{0}, int64_t{1}),
          sexp(al_sym("ldur-x"), int64_t{19}, int64_t{29}, int64_t{-16}),
          sexp(al_sym("mov-rr"), int64_t{31}, int64_t{29}),
          sexp(al_sym("ldp-post"), int64_t{29}, int64_t{30}, int64_t{31}, int64_t{2}),
          sexp(al_sym("ret"))
        ),
        nullptr,
        al_list(
          al_sym("ev"),
          int64_t{1},
          al_list(
            al_sym("csp-v1"),
            int64_t{2},
            int64_t{7},
            al_list(
              al_sym("imap"),
              al_list(al_sym("fn"), fname),
              sexp(int64_t{0}, int64_t{0}, al_sym("main"), int64_t{8}, int64_t{8}),
              sexp(int64_t{0}, int64_t{1}, al_sym("main"), int64_t{8}, int64_t{8}),
              sexp(int64_t{0}, int64_t{2}, al_sym("main"), int64_t{8}, int64_t{10}),
              sexp(int64_t{2}, int64_t{0}, al_sym("main"), int64_t{10}, int64_t{12}),
              sexp(int64_t{1}, int64_t{0}, al_sym("main"), int64_t{12}, int64_t{14}),
              sexp(int64_t{1}, int64_t{1}, al_sym("main"), int64_t{14}, int64_t{14}),
              sexp(int64_t{3}, int64_t{0}, al_sym("main"), int64_t{14}, int64_t{23}),
              sexp(int64_t{3}, int64_t{1}, al_sym("main"), int64_t{23}, int64_t{28})
            ),
            sexp(
              al_sym("def"),
              sexp("a", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x0"),
              sexp("x", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x1"),
              sexp("xb", sexp(sexp(al_sym("main"), int64_t{-1}, int64_t{0})), "=x"),
              sexp("mr", sexp(sexp(al_sym("main"), int64_t{-2}, int64_t{0})), "x5"),
              sexp("k", sexp(sexp(al_sym("main"), int64_t{13}, int64_t{0})), "x5"),
              sexp("r", sexp(sexp(al_sym("main"), int64_t{18}, int64_t{0})), "x0")
            ),
            sexp(al_sym("use")),
            sexp(
              al_sym("calls"),
              sexp(
                int64_t{18},
                sexp(al_sym("air"), int64_t{3}, int64_t{0}, al_sym("main")),
                int64_t{1}
              )
            ),
            sexp(
              al_sym("site"),
              int64_t{18},
              sexp(
                al_sym("plan"),
                sexp("x1", al_sym("raw"), int64_t{-32}),
                sexp("x5", al_sym("val"), int64_t{-24})
              )
            )
          ),
          al_list(al_sym("air-fn"), fname),
          sexp(
            al_sym("tier2-v1"),
            sexp(
              al_sym("sig"),
              sexp(al_sym("params"), al_sym("val"), al_sym("val")),
              sexp(al_sym("rets"), al_sym("val")),
              al_sym("legacy")
            ),
            sexp(
              al_sym("layout"),
              sexp(int64_t{0}, al_sym("val"), al_sym("gpr"), int64_t{0}),
              sexp(int64_t{1}, al_sym("val"), al_sym("gpr"), int64_t{1})
            ),
            int64_t{0},
            int64_t{0},
            sexp(al_sym("entry-copy"), int64_t{0}, int64_t{0}),
            sexp(al_sym("calls"))
          )
        )
      )
    ),
  };
}

/// Positive A-CSP fixtures for R1074 (slot-scoped constant edge-rename and empty-range `tj`-clamped watches).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_pos_r1074_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-csp-pos-r1074-const-ren-scoped",
      nullptr,
      xav_a64_csp_r1074_const_ren_dump("xfn_r1074crp", false)
    ),
    al_list(
      "a64-csp-pos-r1074-empty-use-tj-clamp",
      nullptr,
      xav_a64_csp_r1074_tj_clamp_dump("xfn_r1074tjp", false)
    ),
  };
}

/// Negative A-CSP fixtures for R1074 (val-in-raw-slot still stale and clobbered value before `tj`-clamped watch).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_neg_r1074_cases() {
  return std::vector<AlVal>{
    al_list(
      "a64-csp-neg-r1074-const-ren-val-stale",
      nullptr,
      xav_a64_csp_r1074_const_val_neg("xfn_r1074crn"),
      "val x live across a cold safepoint is in no root register or GC slot"
    ),
    al_list(
      "a64-csp-neg-r1074-empty-use-clob-tj",
      nullptr,
      xav_a64_csp_r1074_tj_clamp_dump("xfn_r1074tjn", true),
      "no longer held anywhere"
    ),
  };
}

/// All machine-only csp-v1, P9-2 R1-R4 GC-root, and L2-Opus AIR-bound negative fixtures.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_neg_csp_cases() {
  return al_append(xav_a64_neg_csp_cases_a(), al_append(xav_a64_neg_csp_cases_b(), al_append(xav_a64_neg_csp_cases_c(), al_append(xav_a64_neg_gc_r14_cases(), al_append(xav_a64_neg_gc_r14_cases_b(), al_append(xav_a64_neg_gc_csop_cases(), al_append(xav_a64_neg_r672_cases(), al_append(xav_a64_neg_gc_bm0_csel_cases(), al_append(xav_a64_neg_r703_cases(), al_append(xav_a64_neg_l2_cases(), al_append(xav_a64_csp_neg_r1074_cases(), xav_a64_neg_x27_pin_cases())))))))))));
}

/// `xs` without its first `k` elements.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_drop_n(std::vector<AlVal> xs, int64_t k) {
  if ((k <= int64_t{0}) || al_list_empty(xs)) {
    return xs;
  } else {
    return xav_a64_csp_drop_n(al_tail(xs), al_fx_sub(k, int64_t{1}));
  }
}

/// Cold-call kernel compiled for the real-dump csp fixtures: `val` values live across cold `call.rt` slow paths.
// local
[[nodiscard]] std::string xav_a64_csp_real_src() {
  return al_cat("(def walk (xs k acc big)\n", "  (if (null xs) (list acc big k)\n", "    (let* ((s (car xs)) (b2 (+ big (* big 3))) (k2 (+ k (len s))))\n", "      (walk (cdr xs) k2 (+ acc (len s)) (if (> b2 100000000000000000000000000000) 7 b2)))))\n", "(def main () !io (print (walk (list \"a\" \"bb\") 0 0 4611686018427387000)) 0)\n(main)\n");
}

/// Far-offset kernel: 48 `val` values live across a cold `rt_mul2` call, so its save slots lie below `x29 - 256`; `usemv`
/// keeps two `val`s across the cold slow path of an argument and receives eight results of a branching `values` call.
// local
[[nodiscard]] std::string xav_a64_csp_far_src() {
  return al_cat("(def big (a b) (let* (", xav_a64_csp_far_binds(int64_t{0}, {}), " (s (+ b (* b 3)))) (list ", xav_a64_csp_far_uses(int64_t{0}, {}), " s)))\n", "(def mv8 (a) (if (> a 5) (values a 1 2 3 4 5 6 7) (values 7 6 5 4 3 2 1 a)))\n", "(def usemv (a b) (let* ((x (cons a b)) (y (cons b a)))\n", "  (bind (p0 p1 p2 p3 p4 p5 p6 p7) (mv8 (+ a (* b 4611686018427387000))) (list x y p0 p7))))\n", "(def main () !io (print (len (big 1 4611686018427387000))) (print (usemv 3 4)) 0)\n(main)\n");
}

/// Binding text `(v0 (cons a 0)) ...` of the far-offset kernel from `i` to 47.
// local
[[nodiscard]] std::string xav_a64_csp_far_binds(int64_t i, std::vector<AlVal> acc) {
  if (i >= int64_t{48}) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xav_a64_csp_far_binds(
      al_fx_add(i, int64_t{1}),
      al_cons(al_cat(" (v", al_str(i), " (cons a ", al_str(i), "))"), acc)
    );
  }
}

/// Use text `v0 v1 ...` of the far-offset kernel from `i` to 47.
// local
[[nodiscard]] std::string xav_a64_csp_far_uses(int64_t i, std::vector<AlVal> acc) {
  if (i >= int64_t{48}) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xav_a64_csp_far_uses(al_fx_add(i, int64_t{1}), al_cons(al_cat(" v", al_str(i)), acc));
  }
}

/// `(e k (REG CLASS OFF))` of the first site of `fents` with a plan entry below `x29 - 256`, or nil.
// local
[[nodiscard]] AlVal xav_a64_csp_pick_far(std::vector<AlVal> fents, int64_t e) {
  if (al_list_empty(fents)) {
    return nullptr;
  } else {
    const auto hit = xav_list_fold(
      [=](auto acc, auto st) -> AlVal {
        if (!al_is_null(acc)) {
          return acc;
        } else {
          const auto p = xav_list_fold(
            [=](auto a, auto q) -> AlVal {
              if (al_is_null(a) && (al_nth(int64_t{2}, q) < int64_t{-256})) {
                return q;
              } else {
                return a;
              }
            },
            nullptr,
            al_tail(al_nth(int64_t{2}, st))
          );
          if (al_is_null(p)) {
            return nullptr;
          } else {
            return al_list(e, al_nth(int64_t{1}, st), p);
          }
        }
      },
      nullptr,
      xav_a64_csp_drop_n(al_nth(int64_t{2}, al_nth(int64_t{6}, al_head(fents))), int64_t{7})
    );
    if (al_is_null(hit)) {
      return xav_a64_csp_pick_far(al_tail(fents), al_fx_add(e, int64_t{1}));
    } else {
      return hit;
    }
  }
}

/// Far-offset real-dump cases of dump `form`: `(pos negs)`; the negatives drop the far nil scrub of one save slot and
/// reload one saved register from the neighbouring slot.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_far_muts(std::vector<AlVal> form, std::vector<AlVal> pick) {
  const auto e = al_nth(int64_t{0}, pick);
  const auto k = al_nth(int64_t{1}, pick);
  const auto ent = al_nth(int64_t{2}, pick);
  const auto v = al_vec_from_list(al_nth(int64_t{4}, al_nth(e, al_nth(int64_t{4}, form))));
  const auto r = xav_a64_csp_rnum(al_nth(int64_t{0}, ent));
  const auto no = al_fx_sub(int64_t{0}, al_nth(int64_t{2}, ent));
  const auto ri = xav_a64_csp_find(
    v,
    al_fx_add(k, int64_t{1}),
    int64_t{1},
    [=](std::vector<AlVal> x) -> bool {
      return al_equal(x, al_list(al_sym("sub-i"), r, int64_t{29}, no));
    }
  );
  const auto sc = xav_a64_csp_find(
    v,
    al_fx_add(k, int64_t{1}),
    int64_t{1},
    [=](std::vector<AlVal> x) -> bool {
      return al_equal(x, al_list(al_sym("sub-i"), int64_t{17}, int64_t{29}, no));
    }
  );
  const auto ins_f = [=](std::function<std::vector<AlVal>(std::vector<AlVal>)> g) -> std::vector<AlVal> {
    return xav_a64_csp_upd_ent(
      form,
      e,
      [=](std::vector<AlVal> x) -> std::vector<AlVal> {
        return xav_a64_csp_set_nth(x, int64_t{4}, g(al_nth(int64_t{4}, x)));
      }
    );
  };
  return std::vector<AlVal>{
    al_list(al_list("a64-csp-real-pos-far", nullptr, form)),
    [&]() -> AlVal {
      if ((ri < int64_t{0}) || (sc < int64_t{0})) {
        return al_list(
          al_list(
            "a64-csp-real-far-shape",
            nullptr,
            "far-offset kernel lacks its reload or scrub"
          )
        );
      } else {
        return al_list(
          al_list(
            "a64-csp-real-neg-far-drop-scrub",
            ins_f([=](std::vector<AlVal> xs) -> std::vector<AlVal> {
              return xav_a64_csp_set_nth(
                xav_a64_csp_set_nth(xs, sc, sexp(al_sym("nop"))),
                al_fx_add(sc, int64_t{1}),
                sexp(al_sym("nop"))
              );
            }),
            "without a nil scrub"
          ),
          al_list(
            "a64-csp-real-neg-far-wrong-reload",
            ins_f([=](std::vector<AlVal> xs) -> std::vector<AlVal> {
              return xav_a64_csp_set_nth(
                xs,
                ri,
                al_list(al_sym("sub-i"), r, int64_t{29}, al_fx_add(no, int64_t{8}))
              );
            }),
            "differs from the machine saves"
          )
        );
      }
    }(),
  };
}

/// `xs` with element `i` replaced by `x`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_set_nth(std::vector<AlVal> xs, int64_t i, auto x) {
  return xav_a64_csp_set_nth_acc(xs, i, x, {});
}

/// Tail loop of xav-a64-csp-set-nth.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_set_nth_acc(std::vector<AlVal> xs, int64_t i, auto x, std::vector<AlVal> acc) {
  if (al_list_empty(xs)) {
    return al_reverse(acc);
  } else if (i == int64_t{0}) {
    return al_append(al_reverse(acc), al_cons(x, al_tail(xs)));
  } else {
    return xav_a64_csp_set_nth_acc(
      al_tail(xs),
      al_fx_sub(i, int64_t{1}),
      x,
      al_cons(al_head(xs), acc)
    );
  }
}

/// `xs` with `x` inserted before element `i`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_ins_nth(std::vector<AlVal> xs, int64_t i, auto x) {
  return al_append(xav_a64_csp_take_n(xs, i), al_cons(x, xav_a64_csp_drop_n(xs, i)));
}

/// The first `k` elements of `xs`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_take_n(std::vector<AlVal> xs, int64_t k) {
  if ((k <= int64_t{0}) || al_list_empty(xs)) {
    return {};
  } else {
    return al_cons(al_head(xs), xav_a64_csp_take_n(al_tail(xs), al_fx_sub(k, int64_t{1})));
  }
}

/// Dump `form` with entry `e` transformed by `f`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_upd_ent(std::vector<AlVal> form, int64_t e, std::function<std::vector<AlVal>(std::vector<AlVal>)> f) {
  return xav_a64_csp_set_nth(
    form,
    int64_t{4},
    xav_a64_csp_set_nth(al_nth(int64_t{4}, form), e, f(al_nth(e, al_nth(int64_t{4}, form))))
  );
}

/// Entry `fe` with its csp-v1 section transformed by `f`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_upd_sec(std::vector<AlVal> fe, std::function<std::vector<AlVal>(std::vector<AlVal>)> f) {
  const auto ev = al_nth(int64_t{6}, fe);
  return xav_a64_csp_set_nth(
    fe,
    int64_t{6},
    xav_a64_csp_set_nth(ev, int64_t{2}, f(al_nth(int64_t{2}, ev)))
  );
}

/// Index `x` shifted for an instruction inserted before index `j`.
// local
[[nodiscard]] AlVal xav_a64_csp_sh(AlVal x, int64_t j) {
  if (al_truthy(fixnump(x)) && (x >= j)) {
    return al_fx_add(x, int64_t{1});
  } else {
    return x;
  }
}

/// csp-v1 section `s` with every machine index shifted for an instruction inserted before `j`.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_shift_sec(std::vector<AlVal> s, int64_t j) {
  const auto im = al_nth(int64_t{3}, s);
  return al_append(al_list(
    al_nth(int64_t{0}, s),
    al_nth(int64_t{1}, s),
    al_nth(int64_t{2}, s),
    al_cons(al_sym("imap"), al_cons(al_nth(int64_t{1}, im), xav_a64_csp_lmap(
      [=](auto r) -> AlVal {
        return al_list(
          al_nth(int64_t{0}, r),
          al_nth(int64_t{1}, r),
          al_nth(int64_t{2}, r),
          al_if((al_nth(int64_t{3}, r) > j), [&]() { return al_fx_add(al_nth(int64_t{3}, r), int64_t{1}); }, [&]() { return al_nth(int64_t{3}, r); }),
          al_if((al_nth(int64_t{4}, r) > j), [&]() { return al_fx_add(al_nth(int64_t{4}, r), int64_t{1}); }, [&]() { return al_nth(int64_t{4}, r); })
        );
      },
      al_tail(al_tail(im))
    ))),
    al_cons(al_sym("def"), xav_a64_csp_lmap(
      [=](auto d) -> AlVal {
        return al_list(
          al_nth(int64_t{0}, d),
          xav_a64_csp_lmap(
            [=](auto a) -> AlVal {
              return al_list(
                al_nth(int64_t{0}, a),
                xav_a64_csp_sh(al_nth(int64_t{1}, a), j),
                al_nth(int64_t{2}, a)
              );
            },
            al_nth(int64_t{1}, d)
          ),
          al_nth(int64_t{2}, d)
        );
      },
      al_tail(al_nth(int64_t{4}, s))
    )),
    al_nth(int64_t{5}, s),
    al_cons(al_sym("calls"), xav_a64_csp_lmap(
      [=](auto r) -> AlVal {
        return al_cons(xav_a64_csp_sh(al_nth(int64_t{0}, r), j), al_tail(r));
      },
      al_tail(al_nth(int64_t{6}, s))
    ))
  ), xav_a64_csp_lmap(
    [=](auto x) -> AlVal {
      return al_list(al_sym("site"), xav_a64_csp_sh(al_nth(int64_t{1}, x), j), al_nth(int64_t{2}, x));
    },
    xav_a64_csp_drop_n(s, int64_t{7})
  ));
}

/// Entry `fe` with `ins` inserted before instruction `j` and its evidence shifted.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_insert(std::vector<AlVal> fe, int64_t j, std::vector<AlVal> ins) {
  return xav_a64_csp_upd_sec(
    xav_a64_csp_set_nth(fe, int64_t{4}, xav_a64_csp_ins_nth(al_nth(int64_t{4}, fe), j, ins)),
    [=](std::vector<AlVal> s) -> std::vector<AlVal> {
      return xav_a64_csp_shift_sec(s, j);
    }
  );
}

/// `(e k ent)` of the first entry with a site on an AIR-origin call whose plan holds the one `val` entry `ent` (a
/// single-register save, reload and scrub), or nil.
// local
[[nodiscard]] AlVal xav_a64_csp_pick_site(std::vector<AlVal> fents, int64_t e) {
  if (al_list_empty(fents)) {
    return nullptr;
  } else {
    const auto s = al_nth(int64_t{2}, al_nth(int64_t{6}, al_head(fents)));
    const auto calls = al_tail(al_nth(int64_t{6}, s));
    const auto hit = xav_list_fold(
      [=](auto acc, auto st) -> AlVal {
        if ((!al_is_null(acc)) ||
          al_is_null(al_tail(al_nth(int64_t{2}, st))) ||
          al_is_pair(al_tail(al_tail(al_nth(int64_t{2}, st))))) {
          return acc;
        } else {
          const auto rec = xav_list_fold(
            [=](auto a, auto r) -> AlVal {
              if (al_equal(al_nth(int64_t{0}, r), al_nth(int64_t{1}, st))) {
                return r;
              } else {
                return a;
              }
            },
            nullptr,
            calls
          );
          if (al_is_pair(rec) && al_equal(xav_a64_csp_head(al_nth(int64_t{1}, rec)), "air")) {
            return al_list(e, al_nth(int64_t{1}, st), al_head(al_tail(al_nth(int64_t{2}, st))));
          } else {
            return nullptr;
          }
        }
      },
      nullptr,
      xav_a64_csp_drop_n(s, int64_t{7})
    );
    if (al_is_null(hit)) {
      return xav_a64_csp_pick_site(al_tail(fents), al_fx_add(e, int64_t{1}));
    } else {
      return hit;
    }
  }
}

/// Index of the first instruction of `insts` from `i` satisfying `p`, or -1 (scanning toward `step`).
// local
[[nodiscard]] int64_t xav_a64_csp_find(std::vector<AlVal> v, int64_t i, int64_t step, std::function<bool(std::vector<AlVal>)> p) {
  if ((i < int64_t{0}) || (i >= al_len(v))) {
    return int64_t{-1};
  } else if (al_truthy(p(al_at(v, i)))) {
    return i;
  } else {
    return xav_a64_csp_find(v, al_fx_add(i, step), step, p);
  }
}

/// `f` applied to every element of `xs`, in order.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_lmap(std::function<AlVal(AlVal)> f, AlVal xs) {
  return al_reverse(xav_list_fold(
    [=](std::vector<AlVal> acc, auto x) -> std::vector<AlVal> {
      return al_cons(f(x), acc);
    },
    nullptr,
    al_if(al_is_pair(xs), [&]() { return xs; }, [&]() { return nullptr; })
  ));
}

/// Register number of a plan register name ("x3" -> 3).
// local
[[nodiscard]] int64_t xav_a64_csp_rnum(std::string s) {
  return al_int(al_sub(s, int64_t{1}, al_len(s)));
}

/// Real-dump mutations around the site `(e k (REG CLASS OFF))` of dump `form`: `(name dump want)` cases (nil when the
/// machine shape a mutation needs is absent).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_site_muts(std::vector<AlVal> form, std::vector<AlVal> pick) {
  const auto e = al_nth(int64_t{0}, pick);
  const auto k = al_nth(int64_t{1}, pick);
  const auto ent = al_nth(int64_t{2}, pick);
  const auto fe = al_nth(e, al_nth(int64_t{4}, form));
  const auto v = al_vec_from_list(al_nth(int64_t{4}, fe));
  const auto r = xav_a64_csp_rnum(al_nth(int64_t{0}, ent));
  const auto off = al_nth(int64_t{2}, ent);
  const auto si = xav_a64_csp_find(
    v,
    al_fx_sub(k, int64_t{1}),
    int64_t{-1},
    [=](std::vector<AlVal> x) -> bool {
      return al_equal(al_tail(x), al_list(r, int64_t{29}, off));
    }
  );
  const auto ri = xav_a64_csp_find(
    v,
    al_fx_add(k, int64_t{1}),
    int64_t{1},
    [=](std::vector<AlVal> x) -> bool {
      return (al_truthy(al_member(al_head(x), sexp(al_sym("ldur-x"), al_sym("ldr-x")))) &&
        al_equal(al_tail(x), al_list(r, int64_t{29}, off)));
    }
  );
  const auto sc = [&]() -> AlVal {
    if (ri < int64_t{0}) {
      return int64_t{-1};
    } else {
      return xav_a64_csp_find(
        v,
        al_fx_add(ri, int64_t{1}),
        int64_t{1},
        [=](std::vector<AlVal> x) -> bool {
          return al_equal(al_tail(x), al_list(int64_t{16}, int64_t{29}, off));
        }
      );
    }
  }();
  const auto sec_f = [=](std::function<std::vector<AlVal>(std::vector<AlVal>)> f) -> std::vector<AlVal> {
    return xav_a64_csp_upd_ent(
      form,
      e,
      [=](std::vector<AlVal> x) -> std::vector<AlVal> {
        return xav_a64_csp_upd_sec(x, f);
      }
    );
  };
  const auto ins_f = [=](std::function<std::vector<AlVal>(std::vector<AlVal>)> g) -> std::vector<AlVal> {
    return xav_a64_csp_upd_ent(
      form,
      e,
      [=](std::vector<AlVal> x) -> std::vector<AlVal> {
        return xav_a64_csp_set_nth(x, int64_t{4}, g(al_nth(int64_t{4}, x)));
      }
    );
  };
  const auto nop3 = [=](std::vector<AlVal> xs) -> std::vector<AlVal> {
    return xav_a64_csp_set_nth(
      xav_a64_csp_set_nth(
        xav_a64_csp_set_nth(xs, si, sexp(al_sym("nop"))),
        ri,
        sexp(al_sym("nop"))
      ),
      sc,
      sexp(al_sym("nop"))
    );
  };
  const auto no_site = [=](std::vector<AlVal> s) -> std::vector<AlVal> {
    return xav_list_fold(
      [=](std::vector<AlVal> a, auto x) -> std::vector<AlVal> {
        if (al_is_pair(x) &&
          al_equal(xav_a64_csp_head(x), "site") &&
          al_equal(al_nth(int64_t{1}, x), k)) {
          return a;
        } else {
          return al_append(a, al_list(x));
        }
      },
      nullptr,
      s
    );
  };
  return al_append(al_list(
    al_list("a64-csp-real-neg-delete-site", sec_f(no_site), "has no site record"),
    al_list(
      "a64-csp-real-neg-sp-bit",
      sec_f([=](std::vector<AlVal> s) -> std::vector<AlVal> {
        return xav_a64_csp_set_nth(
          s,
          int64_t{6},
          al_cons(al_sym("calls"), xav_a64_csp_lmap(
            [=](auto c) -> AlVal {
              if (al_equal(al_nth(int64_t{0}, c), k)) {
                return al_list(k, al_nth(int64_t{1}, c), int64_t{0});
              } else {
                return c;
              }
            },
            al_tail(al_nth(int64_t{6}, s))
          ))
        );
      }),
      "recorded safepoint bit"
    ),
    al_list(
      "a64-csp-real-neg-relabel",
      sec_f([=](std::vector<AlVal> s) -> std::vector<AlVal> {
        return xav_a64_csp_set_nth(
          s,
          int64_t{6},
          al_cons(al_sym("calls"), xav_a64_csp_lmap(
            [=](auto c) -> AlVal {
              if (al_equal(al_nth(int64_t{0}, c), k)) {
                return al_list(k, al_list(al_sym("call"), al_nth(int64_t{1}, al_at(v, k))), int64_t{1});
              } else {
                return c;
              }
            },
            al_tail(al_nth(int64_t{6}, s))
          ))
        );
      }),
      "carries the backend origin"
    ),
    al_list(
      "a64-csp-real-neg-plan-class",
      sec_f([=](std::vector<AlVal> s) -> std::vector<AlVal> {
        return xav_a64_csp_lmap(
          [=](auto x) -> AlVal {
            if (al_is_pair(x) &&
              al_equal(xav_a64_csp_head(x), "site") &&
              al_equal(al_nth(int64_t{1}, x), k)) {
              return al_list(
                al_sym("site"),
                k,
                al_cons(al_sym("plan"), xav_a64_csp_lmap(
                  [=](auto p) -> AlVal {
                    if (al_equal(p, ent)) {
                      return al_list(al_nth(int64_t{0}, p), al_sym("raw"), al_nth(int64_t{2}, p));
                    } else {
                      return p;
                    }
                  },
                  al_tail(al_nth(int64_t{2}, x))
                ))
              );
            } else {
              return x;
            }
          },
          s
        );
      }),
      "differs from the machine saves"
    ),
    al_list(
      "a64-csp-real-neg-plan-delete",
      sec_f([=](std::vector<AlVal> s) -> std::vector<AlVal> {
        return xav_a64_csp_lmap(
          [=](auto x) -> AlVal {
            if (al_is_pair(x) &&
              al_equal(xav_a64_csp_head(x), "site") &&
              al_equal(al_nth(int64_t{1}, x), k)) {
              return al_list(
                al_sym("site"),
                k,
                al_cons(al_sym("plan"), xav_list_fold(
                  [=](std::vector<AlVal> a, auto p) -> std::vector<AlVal> {
                    if (al_equal(p, ent)) {
                      return a;
                    } else {
                      return al_append(a, al_list(p));
                    }
                  },
                  nullptr,
                  al_tail(al_nth(int64_t{2}, x))
                ))
              );
            } else {
              return x;
            }
          },
          s
        );
      }),
      "differs from the machine saves"
    )
  ), [&]() -> AlVal {
    if ((si < int64_t{0}) || (ri < int64_t{0}) || (sc < int64_t{0})) {
      return nullptr;
    } else {
      return al_list(
        al_list(
          "a64-csp-real-neg-clob-into-slot",
          xav_a64_csp_upd_ent(
            form,
            e,
            [=](std::vector<AlVal> x) -> std::vector<AlVal> {
              return xav_a64_csp_insert(
                x,
                al_fx_add(sc, int64_t{1}),
                std::vector<AlVal>{al_sym("stur-x"), int64_t{9}, int64_t{29}, off}
              );
            }
          ),
          "a clobbered register"
        ),
        al_list(
          "a64-csp-real-neg-x16-across-lbl",
          xav_a64_csp_upd_ent(
            form,
            e,
            [=](std::vector<AlVal> x) -> std::vector<AlVal> {
              const auto li = xav_a64_csp_find(
                v,
                al_fx_add(sc, int64_t{1}),
                int64_t{1},
                [=](std::vector<AlVal> y) -> bool {
                  return al_eq(al_head(y), al_sym("lbl"));
                }
              );
              return xav_a64_csp_insert(
                xav_a64_csp_insert(
                  x,
                  al_fx_add(li, int64_t{1}),
                  sexp(al_sym("mov-rr"), int64_t{16}, int64_t{16})
                ),
                li,
                sexp(al_sym("movz"), int64_t{16}, int64_t{9}, int64_t{0})
              );
            }
          ),
          "x16 read after a call clobbered it (live across the call or a label)"
        ),
        al_list(
          "a64-csp-real-neg-drop-scrub",
          ins_f([=](std::vector<AlVal> xs) -> std::vector<AlVal> {
            return xav_a64_csp_set_nth(xs, sc, sexp(al_sym("nop")));
          }),
          "without a nil scrub"
        ),
        al_list(
          "a64-csp-real-neg-delete-site-and-saves",
          xav_a64_csp_upd_ent(
            sec_f(no_site),
            e,
            [=](std::vector<AlVal> x) -> std::vector<AlVal> {
              return xav_a64_csp_set_nth(x, int64_t{4}, nop3(al_nth(int64_t{4}, x)));
            }
          ),
          "has no site record"
        ),
        al_list(
          "a64-csp-real-neg-wrong-reload-slot",
          ins_f([=](std::vector<AlVal> xs) -> std::vector<AlVal> {
            return xav_a64_csp_set_nth(
              xs,
              ri,
              al_list(al_head(al_at(v, ri)), r, int64_t{29}, al_fx_sub(off, int64_t{8}))
            );
          }),
          "differs from the machine saves"
        ),
        al_list(
          "a64-csp-real-neg-saved-reg-clobbered",
          xav_a64_csp_upd_ent(
            sec_f([=](std::vector<AlVal> s) -> std::vector<AlVal> {
              return xav_a64_csp_lmap(
                [=](auto x) -> AlVal {
                  if (al_is_pair(x) &&
                    al_equal(xav_a64_csp_head(x), "site") &&
                    al_equal(al_nth(int64_t{1}, x), k)) {
                    return al_list(
                      al_sym("site"),
                      k,
                      al_cons(al_sym("plan"), xav_a64_csp_lmap(
                        [=](auto p) -> AlVal {
                          if (al_equal(p, ent)) {
                            return al_list("x9", al_nth(int64_t{1}, p), al_nth(int64_t{2}, p));
                          } else {
                            return p;
                          }
                        },
                        al_tail(al_nth(int64_t{2}, x))
                      ))
                    );
                  } else {
                    return x;
                  }
                },
                s
              );
            }),
            e,
            [=](std::vector<AlVal> x) -> std::vector<AlVal> {
              return xav_a64_csp_insert(
                xav_a64_csp_set_nth(
                  x,
                  int64_t{4},
                  xav_a64_csp_set_nth(
                    xav_a64_csp_set_nth(
                      al_nth(int64_t{4}, x),
                      si,
                      al_list(al_head(al_at(v, si)), int64_t{9}, int64_t{29}, off)
                    ),
                    ri,
                    al_list(al_head(al_at(v, ri)), int64_t{9}, int64_t{29}, off)
                  )
                ),
                al_fx_add(k, int64_t{1}),
                sexp(al_sym("movz"), int64_t{9}, int64_t{0}, int64_t{0})
              );
            }
          ),
          "written between the call and its reload"
        )
      );
    }
  }());
}

/// The reload-before-capture mutation of the site `(e k ...)`: when `x0` is saved and the call's result is captured by
/// `mov Xd, x0` before the `x0` reload, the reload and the capture swap places (the result token is lost).
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_capture_mut(std::vector<AlVal> form, std::vector<AlVal> pick) {
  const auto e = al_nth(int64_t{0}, pick);
  const auto k = al_nth(int64_t{1}, pick);
  const auto fe = al_nth(e, al_nth(int64_t{4}, form));
  const auto v = al_vec_from_list(al_nth(int64_t{4}, fe));
  const auto site = xav_list_fold(
    [=](auto a, auto x) -> AlVal {
      if (al_is_pair(x) &&
        al_equal(xav_a64_csp_head(x), "site") &&
        al_equal(al_nth(int64_t{1}, x), k)) {
        return x;
      } else {
        return a;
      }
    },
    nullptr,
    xav_a64_csp_drop_n(al_nth(int64_t{2}, al_nth(int64_t{6}, fe)), int64_t{7})
  );
  const auto x0 = xav_list_fold(
    [=](auto a, auto p) -> AlVal {
      if (al_equal(al_nth(int64_t{0}, p), "x0")) {
        return p;
      } else {
        return a;
      }
    },
    nullptr,
    al_tail(al_nth(int64_t{2}, site))
  );
  const auto ri = [&]() -> AlVal {
    if (al_is_null(x0)) {
      return int64_t{-1};
    } else {
      return xav_a64_csp_find(
        v,
        al_fx_add(k, int64_t{1}),
        int64_t{1},
        [=](std::vector<AlVal> x) -> bool {
          return (al_truthy(al_member(al_head(x), sexp(al_sym("ldur-x"), al_sym("ldr-x")))) &&
            al_equal(al_tail(x), al_list(int64_t{0}, int64_t{29}, al_nth(int64_t{2}, x0))));
        }
      );
    }
  }();
  const auto ci = [&]() -> AlVal {
    if (ri < int64_t{0}) {
      return int64_t{-1};
    } else {
      return xav_a64_csp_find(
        v,
        al_fx_add(k, int64_t{1}),
        int64_t{1},
        [=](std::vector<AlVal> x) -> bool {
          return (al_eq(al_head(x), al_sym("mov-rr")) && al_equal(al_nth(int64_t{2}, x), int64_t{0}));
        }
      );
    }
  }();
  if ((ci < int64_t{0}) || (ci > ri)) {
    return {};
  } else {
    return std::vector<AlVal>{
      al_list(
        "a64-csp-real-neg-reload-before-capture",
        xav_a64_csp_upd_ent(
          form,
          e,
          [=](std::vector<AlVal> x) -> std::vector<AlVal> {
            return xav_a64_csp_set_nth(
              x,
              int64_t{4},
              xav_a64_csp_set_nth(
                xav_a64_csp_set_nth(al_nth(int64_t{4}, x), ci, al_at(v, ri)),
                ri,
                al_at(v, ci)
              )
            );
          }
        ),
        "no longer held anywhere"
      ),
    };
  }
}

/// Binding mutations of entry `e` of dump `form`: a deleted or shifted imap range, a def bound outside its range, an
/// unknown AIR function, a moved call origin.
// local
[[nodiscard]] std::vector<AlVal> xav_a64_csp_bind_muts(std::vector<AlVal> form, int64_t e) {
  const auto fe = al_nth(e, al_nth(int64_t{4}, form));
  const auto s = al_nth(int64_t{2}, al_nth(int64_t{6}, fe));
  const auto rs = al_tail(al_tail(al_nth(int64_t{3}, s)));
  const auto sec_f = [=](std::function<std::vector<AlVal>(std::vector<AlVal>)> f) -> std::vector<AlVal> {
    return xav_a64_csp_upd_ent(
      form,
      e,
      [=](std::vector<AlVal> x) -> std::vector<AlVal> {
        return xav_a64_csp_upd_sec(x, f);
      }
    );
  };
  const auto ds = al_tail(al_nth(int64_t{4}, s));
  const auto d0 = xav_list_fold(
    [=](auto a, auto d) -> AlVal {
      if (al_is_null(a) && (!(al_truthy(xav_str_starts_with_p(al_nth(int64_t{2}, d), "="))))) {
        return d;
      } else {
        return a;
      }
    },
    nullptr,
    ds
  );
  const auto ds_2 = xav_list_fold(
    [=](std::vector<AlVal> a, auto d) -> std::vector<AlVal> {
      if (al_equal(d, d0)) {
        return a;
      } else {
        return al_append(a, al_list(d));
      }
    },
    nullptr,
    ds
  );
  const auto far = xav_list_fold(
    [=](auto a, auto r) -> AlVal {
      if (al_is_null(a) && (al_nth(int64_t{4}, r) < al_nth(int64_t{3}, al_head(rs)))) {
        return r;
      } else {
        return a;
      }
    },
    nullptr,
    al_reverse(rs)
  );
  return std::vector<AlVal>{
    al_list(
      "a64-csp-real-neg-imap-delete",
      sec_f([=](std::vector<AlVal> x) -> std::vector<AlVal> {
        return xav_a64_csp_set_nth(
          x,
          int64_t{3},
          al_cons(al_sym("imap"), al_cons(al_nth(int64_t{1}, al_nth(int64_t{3}, x)), al_tail(rs)))
        );
      }),
      "imap"
    ),
    al_list(
      "a64-csp-real-neg-imap-shift",
      sec_f([=](std::vector<AlVal> x) -> std::vector<AlVal> {
        const auto r0 = al_head(rs);
        return xav_a64_csp_set_nth(
          x,
          int64_t{3},
          al_cons(al_sym("imap"), al_cons(al_nth(int64_t{1}, al_nth(int64_t{3}, x)), al_cons(al_list(
            al_nth(int64_t{0}, r0),
            al_nth(int64_t{1}, r0),
            al_nth(int64_t{2}, r0),
            al_nth(int64_t{3}, r0),
            al_fx_add(al_nth(int64_t{4}, r0), int64_t{1})
          ), al_tail(rs))))
        );
      }),
      "imap"
    ),
    al_list(
      "a64-csp-real-neg-imap-fn",
      sec_f([=](std::vector<AlVal> x) -> std::vector<AlVal> {
        return xav_a64_csp_set_nth(
          x,
          int64_t{3},
          al_cons(al_sym("imap"), al_cons(sexp(al_sym("fn"), "no_such_fn"), rs))
        );
      }),
      "names no AIR-L function"
    ),
    al_list(
      "a64-csp-real-neg-def-anchor",
      sec_f([=](std::vector<AlVal> x) -> std::vector<AlVal> {
        return xav_a64_csp_set_nth(
          x,
          int64_t{4},
          al_cons(al_sym("def"), al_cons(al_list(
            al_nth(int64_t{0}, d0),
            al_list(
              al_list(
                al_sym("main"),
                al_fx_add(al_nth(int64_t{1}, al_head(al_nth(int64_t{1}, d0))), int64_t{1}),
                int64_t{0}
              )
            ),
            al_nth(int64_t{2}, d0)
          ), al_tail(ds_2)))
        );
      }),
      "def"
    ),
  };
}

/// Kernel exercising -O2 PTW cold range traps (`rt_err_i32_rng`, `rt_err_u8_rng`) and nogc `u8-vec-u16-at` under [A-CSP].
// local
[[nodiscard]] std::string xav_a64_csp_ptw_rng_src() {
  return al_cat("(def noinl-id ((x i64)) -> i64 (if (fx= x 999999999) (fx+ x 1) x))\n", "(def i32-fill ((v !i32-vec) (i i64) (n i64) (b i64)) -> !i32-vec\n", "  (if (fx>= i n) v (i32-fill (i32-vec-set v i (fx- b (fx* i 17))) (fx+ i 1) n b)))\n", "(def u8-fill ((v !u8-vec) (i i64) (n i64) (b i64)) -> !u8-vec\n", "  (if (fx>= i n) v (u8-fill (u8-vec-set v i (fx+ b i)) (fx+ i 1) n b)))\n", "(def main () -> i64\n", "  (let ((a (i32-fill (i32-vec-make 8 0) 0 8 (noinl-id 77)))\n", "        (u (u8-fill (u8-vec-make 8 0) 0 8 (noinl-id 7))))\n", "    (fx+ (i32-vec-ref a 0) (u8-vec-u16-at u 0))))\n", "(main)\n");
}

/// Kernel exercising -O2 R5-unboxed `(fix)` loop IV (`_r5ub_0` in `x24`) across a cold `rt_fbip_i32_vec_set` safepoint.
// local
[[nodiscard]] std::string xav_a64_csp_r5ub_shift_src() {
  return al_cat("(def- shift-loop ((a !i32-vec) (ub i64) (j i64) (key i64) (ks i64)) -> !i32-vec\n", "  (if (and (fx>= j 0) (fx> (i32-vec-ref a (fx+ ub j)) ks))\n", "    (let ((uj (i32-vec-ref a (fx+ ub j))))\n", "      (shift-loop (i32-vec-set a (fx+ ub (fx+ j 1)) uj) ub (fx- j 1) key ks))\n", "    (i32-vec-set a (fx+ ub (fx+ j 1)) key)))\n", "(def main () -> i64\n", "  (let* (((a !i32-vec) (i32-vec-make 16 5))\n", "         ((b !i32-vec) (shift-loop a 0 10 1 2)))\n", "    (i32-vec-ref b 0)))\n", "(main)\n");
}

/// Kernel exercising back-to-back fused `l.<cmp>` + `l.select` chains reusing `x0` under [A-CSP] (`xa-be-a64-ev-anchor`).
// local
[[nodiscard]] std::string xav_a64_csp_fused_sel_chain_src() {
  return al_cat("(def sink (ok a b) (if ok (len a) (len b)))\n", "(def probe ((s str) (n i64)) -> i64 (if (fx= n 999999999) 0 (fx+ (len s) n)))\n", "(def check-chain ((s str) b0 b1 b2)\n", "  (let* ((m (if (fx>= (len s) 4) (probe s (fx- (len s) 4)) -1))\n", "         (a8 (and (fx>= m 0) (fx= (fxand m 7) 0))))\n", "    (sink (and b0 b1 b2 a8) (cat \"x=\" (str m)) (cat (str b0) (str b1) (str b2) (str m)))))\n", "(def main () (check-chain \"0123456789\" t t t))\n", "(main)\n");
}

/// Kernel exercising an SLP-vectorized function (`has-simd = t`, `ldur-q` + `v-dup-d`) whose `f64` call result is saved
/// into a callee-saved FPR via `v-mov` across a second call and used afterwards under [A-CSP].
// local
[[nodiscard]] std::string xav_a64_csp_simd_vmov_src() {
  return al_cat("(struct Pose (x f64) (y f64) (th f64))\n", "(def fcos-w (x)\n", "  (if (f64> x 100.0) (fcos-w (f64- x 1.0)) (f64- 1.0 (f64* 0.5 (f64* x x)))))\n", "(def fsin-w (x)\n", "  (if (f64> x 100.0) (fsin-w (f64- x 1.0)) (f64- x (f64* 0.16666666666666666 (f64* x (f64* x x))))))\n", "(def- wrap ((x f64)) -> f64 (if (f64> x 3.14) (wrap (f64- x 6.28)) x))\n", "(def- compose ((a Pose) (b Pose)) -> Pose\n", "  (let* ((u (wrap (Pose-th a))) (v (wrap (Pose-th b)))\n", "         (c (fcos-w u)) (s (fsin-w u)) (x (Pose-x b)) (y (Pose-y b)))\n", "    (make-Pose (f64+ (Pose-x a) (f64- (f64* c x) (f64* s y)))\n", "               (f64+ (Pose-y a) (f64+ (f64* s x) (f64* c y))) (wrap (f64+ u v)))))\n", "(def se2-compose ((a Pose) (b Pose)) -> Pose (compose a b))\n", "(def main () -> i64\n", "  (let* ((r1 (se2-compose (make-Pose 1.5 -2.0 0.25) (make-Pose 3.0 4.0 0.5)))\n", "         (r2 (se2-compose r1 (make-Pose -1.0 2.5 -0.3))))\n", "    (if (f64> (Pose-x r2) 0.0) 1 0)))\n", "(main)\n");
}

/// Real-dump csp fixtures: `(pos negs strict-negs)` built from compiled `-v2` dumps, or a diagnostic string.
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xav_a64_csp_real_cases(std::string comp, std::string td) {
  const auto fa = xav_a64_csp_real_dump(comp, td, "a64_csp_real", xav_a64_csp_real_src(), false);
  const auto fb = xav_a64_csp_real_dump(comp, td, "a64_csp_far", xav_a64_csp_far_src(), false);
  const auto fc = xav_a64_csp_real_dump(comp, td, "a64_csp_ptw_rng", xav_a64_csp_ptw_rng_src(), true);
  const auto fd = xav_a64_csp_real_dump(
    comp,
    td,
    "a64_csp_r5ub_shift",
    xav_a64_csp_r5ub_shift_src(),
    true
  );
  const auto fe = xav_a64_csp_real_dump(
    comp,
    td,
    "a64_csp_fused_sel",
    xav_a64_csp_fused_sel_chain_src(),
    true
  );
  const auto ff = xav_a64_csp_real_dump(comp, td, "a64_csp_simd_vmov", xav_a64_csp_simd_vmov_src(), true);
  if (al_is_str(fa)) {
    return fa;
  } else if (al_is_str(fb)) {
    return fb;
  } else if (al_is_str(fc)) {
    return fc;
  } else if (al_is_str(fd)) {
    return fd;
  } else if (al_is_str(fe)) {
    return fe;
  } else if (al_is_str(ff)) {
    return ff;
  } else {
    const auto pick = xav_a64_csp_pick_site(al_nth(int64_t{4}, fa), int64_t{0});
    const auto pfar = xav_a64_csp_pick_far(al_nth(int64_t{4}, fb), int64_t{0});
    if (al_is_null(pick)) {
      return "real csp dump has no val cold-safepoint site";
    } else if (al_is_null(pfar)) {
      return "far-offset csp dump has no save slot below x29 - 256";
    } else {
      const auto far = xav_a64_csp_far_muts(fb, pfar);
      return al_list(
        al_cons(al_list("a64-csp-real-pos", nullptr, fa), al_cons(al_list("a64-csp-real-ptw-rng-o2", nullptr, fc), al_cons(al_list("a64-csp-real-r5ub-shift-o2", nullptr, fd), al_cons(al_list("a64-csp-real-fused-sel-chain-o2", nullptr, fe), al_cons(al_list("a64-csp-real-simd-vmov-o2", nullptr, ff), al_nth(int64_t{0}, far)))))),
        al_append(xav_a64_csp_site_muts(fa, pick), al_append(xav_a64_csp_capture_mut(fa, pick), al_append(xav_a64_csp_bind_muts(fa, al_nth(int64_t{0}, pick)), al_nth(int64_t{1}, far)))),
        al_list(
          al_list(
            "a64-csp-real-neg-v1-root",
            al_cons(al_sym("xa-air-a64-mir-dump"), al_tail(xav_a64_csp_take_n(fa, int64_t{5}))),
            "requires --legacy-dump"
          )
        )
      );
    }
  }
}

/// Parsed `-v2` dump form of the kernel `src` compiled under the name `nm` in `td` (`o2` selects `-O2`), or a diagnostic.
// local
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xav_a64_csp_real_dump(std::string comp, std::string td, std::string nm, std::string src, bool o2) {
  const auto sp = xav_path_join(td, al_cat(nm, ".aln"));
  const auto dp = xav_path_join(td, al_cat(nm, ".a64dump"));
  [[maybe_unused]] const auto _w = al_write_file(sp, src);
  const auto fn = (o2 ? "xa-dump-air-a64-mir-o2-to" : "xa-dump-air-a64-mir-to");
  const auto [ok, msg] = xav_run_cmd(
    al_list(comp, "--call", fn, "--aln-file-arg", sp, "--arg", dp),
    al_cat("dump-a64 ", nm)
  );
  if (!al_truthy(ok)) {
    return msg;
  } else {
    return al_head(al_parse_lisp(al_read_file(dp)));
  }
}

/// Run the real-dump csp fixtures (xav-a64-csp-real-cases) under Tier A with `--strict-binding` and without
/// `--legacy-dump` (the -v1 root case): the number of cases, or the first failure.
// local
// effects: (!fs !exec !try)
[[nodiscard]] AlVal xav_a64_csp_run_real(std::string comp, std::string td, std::vector<AlVal> rt_a) {
  const auto rc = xav_a64_csp_real_cases(comp, td);
  if (al_is_str(rc)) {
    return al_cat("A64 csp real-dump fixtures: ", rc);
  } else {
    const auto [okp, np, errp] = xav_a64_run_pos_loop(
      al_nth(int64_t{0}, rc),
      xav_a64_csp_strict_tbls(rt_a),
      rt_a,
      int64_t{0}
    );
    if (al_is_null(okp)) {
      return errp;
    } else {
      const auto [okn, nn, errn] = xav_a64_run_neg_loop(
        xav_a64_csp_lmap(
          [=](auto c) -> AlVal {
            return al_list(al_nth(int64_t{0}, c), nullptr, al_nth(int64_t{1}, c), al_nth(int64_t{2}, c));
          },
          al_append(al_nth(int64_t{1}, rc), al_nth(int64_t{2}, rc))
        ),
        xav_a64_csp_strict_tbls(rt_a),
        rt_a,
        int64_t{0}
      );
      if (al_is_null(okn)) {
        return errn;
      } else {
        return al_fx_add(np, nn);
      }
    }
  }
}

