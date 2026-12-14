// [Alien pure view (cpp) | 52 fns, 0 structs | 2 effectful]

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
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline std::vector<AlVal> al_try_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }

[[nodiscard]] std::vector<AlVal> xal_vec_onto(std::vector<AlVal> v, int64_t i, std::vector<AlVal> rem);
[[nodiscard]] AlVal xal_bind_name(auto b);
[[nodiscard]] XalStrset xal_bind_one(auto nm, XalStrset bnd);
[[nodiscard]] AlVal xal_pat_vars(auto p);
[[nodiscard]] std::vector<AlVal> xal_uses_let(auto x, std::string hn, XalStrset bnd, std::vector<AlVal> rem);
[[nodiscard]] std::vector<AlVal> xal_uses_let_inits(auto bs, bool seq, XalStrset bnd, std::vector<AlVal> stk);
[[nodiscard]] std::vector<AlVal> xal_uses_unquotes(std::vector<AlVal> stk, XalStrset bnd, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xal_uses_steps(auto xs, XalStrset bnd, std::vector<AlVal> stk);
[[nodiscard]] std::vector<AlVal> xal_uses_cond_clauses(auto cs, XalStrset bnd, std::vector<AlVal> stk);
[[nodiscard]] bool xal_eff_form_p(auto x);
[[nodiscard]] bool xal_bang_name_p(std::string s);
[[nodiscard]] std::vector<AlVal> xal_uses_specs(auto ps, XalStrset bnd, std::vector<AlVal> stk);
[[nodiscard]] std::vector<AlVal> xal_uses_variant_specs(auto vs, std::vector<AlVal> stk);
[[nodiscard]] XalStrset xal_trait_uses(auto ms, XalStrset acc);
[[nodiscard]] XalStrset xal_impl_uses(auto ms, XalStrset acc);
[[nodiscard]] std::vector<AlVal> xal_spec_heads(auto ms, bool skip, std::vector<AlVal> acc);
[[nodiscard]] AlVal xal_trait_elem_name(auto x);
[[nodiscard]] bool xal_kw_name_p(std::string s);
[[nodiscard]] std::string xal_decl_name(auto hdr);
[[nodiscard]] AlVal xal_decl_sym(auto hdr);
[[nodiscard]] std::vector<AlVal> xal_named_def(auto s, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xal_struct_names(std::string nm, auto fields, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xal_field_names(std::string nm, auto fields, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xal_data_names(std::string nm, auto vars, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xal_variant_names(auto vars, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xal_variant_fields(std::string nm, auto fields, std::vector<AlVal> acc);
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_unit_scope_owners(std::vector<AlVal> forms, std::unordered_map<std::string, XalStrlist> mod_exps, int64_t i, std::unordered_map<std::string, AlVal> acc);
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_put_scope_owners(std::vector<AlVal> binds, XalStrset uses, XalStrset own, std::string mname, int64_t i, std::unordered_map<std::string, AlVal> acc);
[[nodiscard]] std::unordered_map<std::string, int64_t> xal_put_owner(XalStrlist names, int64_t i, std::unordered_map<std::string, int64_t> acc);

/// Lowercase symbols of a work list of forms (vectors included) added to `acc`.
[[nodiscard]] XalStrset xal_sym_set_loop(std::vector<AlVal> stk, XalStrset acc) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      return xal_sym_set_loop(
        rem,
        al_if(al_is_null(x), [&]() { return acc; }, [&]() { return al_put(acc, al_string_downcase(al_str(x)), true); })
      );
    } else if (al_is_pair(x)) {
      return xal_sym_set_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), acc);
    } else if (al_is_vec(x)) {
      return xal_sym_set_loop(xal_vec_onto(x, al_fx_sub(al_len(x), int64_t{1}), rem), acc);
    } else {
      return xal_sym_set_loop(rem, acc);
    }
  }
}

/// Elements `0..i` of vector `v` prepended in order onto `rem`.
[[nodiscard]] std::vector<AlVal> xal_vec_onto(std::vector<AlVal> v, int64_t i, std::vector<AlVal> rem) {
  if (i < int64_t{0}) {
    return rem;
  } else {
    return xal_vec_onto(v, al_fx_sub(i, int64_t{1}), al_cons(al_at(v, i), rem));
  }
}

/// Lowercase head name of a symbol-headed form, or "".
[[nodiscard]] std::string xal_form_head(auto f) {
  if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
    return al_string_downcase(al_str(al_head(f)));
  } else {
    return "";
  }
}

/// True when `hn` is one of the two names.
[[nodiscard]] bool xal_head2_p(std::string hn, std::string a, std::string b) {
  return (al_equal(hn, a) || al_equal(hn, b));
}

/// Tail of `x` after `n` elements, or nil when the structure runs out (improper lists included).
[[nodiscard]] AlVal xal_list_tail(auto x, int64_t n) {
  if (!al_is_pair(x)) {
    return nullptr;
  } else if (n <= int64_t{0}) {
    return x;
  } else {
    return xal_list_tail(al_tail(x), al_fx_sub(n, int64_t{1}));
  }
}

/// Element `n` of `x`, or nil when `x` is shorter or improper.
[[nodiscard]] AlVal xal_list_nth(auto x, int64_t n) {
  const auto tl = xal_list_tail(x, n);
  if (al_is_pair(tl)) {
    return al_head(tl);
  } else {
    return nullptr;
  }
}

/// Adds the lowercase names a `let`-style binding list binds to `bnd`, typed binders `((name T) init)` included.
[[nodiscard]] XalStrset xal_bind_names(auto bs, XalStrset bnd) {
  if (!al_is_pair(bs)) {
    return bnd;
  } else {
    return xal_bind_names(al_tail(bs), xal_bind_one(xal_bind_name(al_head(bs)), bnd));
  }
}

/// The name one binding pair binds, plain `(name init)` or typed `((name T) init)`, or nil.
[[nodiscard]] AlVal xal_bind_name(auto b) {
  if (!al_is_pair(b)) {
    return nullptr;
  } else {
    const auto h = al_head(b);
    if (al_is_sym(h) && (!al_is_null(h))) {
      return h;
    } else if (al_is_pair(h) && al_is_sym(al_head(h)) && (!al_is_null(al_head(h)))) {
      return al_head(h);
    } else {
      return nullptr;
    }
  }
}

/// Adds one binder name to `bnd`.
[[nodiscard]] XalStrset xal_bind_one(auto nm, XalStrset bnd) {
  if (al_is_null(nm)) {
    return bnd;
  } else {
    return al_put(bnd, al_string_downcase(al_str(nm)), true);
  }
}

/// Pushes each element of `xs` onto the call-head work stack under binder set `bnd`.
[[nodiscard]] std::vector<AlVal> xal_uses_push(auto xs, XalStrset bnd, std::vector<AlVal> stk) {
  if (!al_is_pair(xs)) {
    return stk;
  } else {
    return xal_uses_push(al_tail(xs), bnd, al_cons(al_cons(al_head(xs), bnd), stk));
  }
}

/// Pushes each clause body of a `match` (`patp`: under the pattern's variables, never its constructor head) or of a
/// `case` (its keys are data, and bind nothing).
[[nodiscard]] std::vector<AlVal> xal_uses_clauses(auto cs, XalStrset bnd, bool patp, std::vector<AlVal> stk) {
  if (!al_is_pair(cs)) {
    return stk;
  } else {
    return xal_uses_clauses(
      al_tail(cs),
      bnd,
      patp,
      [&]() -> AlVal {
        const auto c = al_head(cs);
        if (!al_is_pair(c)) {
          return stk;
        } else {
          return xal_uses_push(
            xal_list_tail(c, int64_t{1}),
            al_if(patp, [&]() { return xal_sym_set_loop(xal_pat_vars(al_head(c)), bnd); }, [&]() { return bnd; }),
            stk
          );
        }
      }()
    );
  }
}

/// The variable positions of a match pattern: every element but a constructor head, which names a data variant.
[[nodiscard]] AlVal xal_pat_vars(auto p) {
  if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
    return xal_list_tail(p, int64_t{1});
  } else {
    return al_list(p);
  }
}

/// Lowercase names called in head position, as the compiler's `xa-mod-uses-loop` collects them: lexically bound names
/// (parameters, `let` / `bind` / `lambda` / `match` binders) and quoted data never count, while threading steps and
/// the unquoted parts of a quasiquote template do.
[[nodiscard]] XalStrset xal_uses_loop(std::vector<AlVal> stk, XalStrset acc) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto it = al_head(stk);
    const auto x = al_head(it);
    const auto bnd = al_tail(it);
    const auto rem = al_tail(stk);
    const auto hn = al_if(al_is_pair(x), [&]() { return xal_form_head(x); }, [&]() { return ""; });
    if (!al_is_pair(x)) {
      return xal_uses_loop(rem, acc);
    } else if (xal_head2_p(hn, "quote", "__xa_vec_lit")) {
      return xal_uses_loop(rem, acc);
    } else if (al_equal(hn, "quasiquote")) {
      return xal_uses_loop(
        xal_uses_unquotes(
          std::vector<AlVal>{al_cons(xal_list_nth(x, int64_t{1}), int64_t{0})},
          bnd,
          rem
        ),
        acc
      );
    } else if (xal_head2_p(hn, "let", "let*") || al_equal(hn, "par-let")) {
      return xal_uses_loop(xal_uses_let(x, hn, bnd, rem), acc);
    } else if (xal_head2_p(hn, "lambda", "bind") || al_equal(hn, "mv-let")) {
      return xal_uses_loop(
        xal_uses_push(
          xal_list_tail(x, (al_equal(hn, "lambda") ? int64_t{2} : int64_t{3})),
          xal_sym_set_loop(std::vector<AlVal>{xal_list_nth(x, int64_t{1})}, bnd),
          al_if(al_equal(hn, "lambda"), [&]() { return rem; }, [&]() { return xal_uses_push(al_list(xal_list_nth(x, int64_t{2})), bnd, rem); })
        ),
        acc
      );
    } else if (xal_head2_p(hn, "match", "recv-match")) {
      return xal_uses_loop(
        xal_uses_clauses(
          xal_list_tail(x, int64_t{2}),
          bnd,
          true,
          xal_uses_push(al_list(xal_list_nth(x, int64_t{1})), bnd, rem)
        ),
        acc
      );
    } else if (al_equal(hn, "case")) {
      return xal_uses_loop(
        xal_uses_clauses(
          xal_list_tail(x, int64_t{2}),
          bnd,
          false,
          xal_uses_push(al_list(xal_list_nth(x, int64_t{1})), bnd, rem)
        ),
        acc
      );
    } else if (al_equal(hn, "cond")) {
      return xal_uses_loop(xal_uses_cond_clauses(xal_list_tail(x, int64_t{1}), bnd, rem), acc);
    } else if (xal_head2_p(hn, "->>", "->")) {
      return xal_uses_loop(xal_uses_steps(xal_list_tail(x, int64_t{1}), bnd, rem), acc);
    } else {
      const auto h = al_head(x);
      const auto nm = al_if((al_is_sym(h) && (!al_is_null(h))), [&]() { return al_string_downcase(al_str(h)); }, [&]() { return nullptr; });
      const auto acc2 = al_if((al_is_null(nm) || al_has(bnd, nm)), [&]() { return acc; }, [&]() { return al_put(acc, nm, true); });
      return xal_uses_loop(
        xal_uses_push(
          al_if(al_is_pair(h), [&]() { return x; }, [&]() { return xal_list_tail(x, int64_t{1}); }),
          bnd,
          rem
        ),
        acc2
      );
    }
  }
}

/// Pushes a `let` family form: the body sees every binder, while a `let*` initializer sees only the binders before
/// it and a `let` or `par-let` initializer only the outer ones.
[[nodiscard]] std::vector<AlVal> xal_uses_let(auto x, std::string hn, XalStrset bnd, std::vector<AlVal> rem) {
  const auto bs = xal_list_nth(x, int64_t{1});
  const auto nb = xal_bind_names(bs, bnd);
  return xal_uses_let_inits(
    bs,
    al_equal(hn, "let*"),
    bnd,
    xal_uses_push(xal_list_tail(x, int64_t{2}), nb, rem)
  );
}

/// Pushes each initializer of a binding list under the binders in scope for it.
[[nodiscard]] std::vector<AlVal> xal_uses_let_inits(auto bs, bool seq, XalStrset bnd, std::vector<AlVal> stk) {
  if (!al_is_pair(bs)) {
    return stk;
  } else {
    return xal_uses_let_inits(
      al_tail(bs),
      seq,
      al_if(seq, [&]() { return xal_bind_one(xal_bind_name(al_head(bs)), bnd); }, [&]() { return bnd; }),
      xal_uses_push(xal_list_tail(al_head(bs), int64_t{1}), bnd, stk)
    );
  }
}

/// Pushes vector template elements at the current quote depth rather than interpreting their list spine as syntax.
[[nodiscard]] std::vector<AlVal> xal_uses_qq_elems(auto xs, int64_t depth, std::vector<AlVal> stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xal_uses_qq_elems(al_tail(xs), depth, al_cons(al_cons(al_head(xs), depth), stk));
  } else {
    return al_cons(al_cons(xs, depth), stk);
  }
}

/// Pushes only live, depth-zero unquotes onto the call-head stack under the surrounding lexical bindings.
[[nodiscard]] std::vector<AlVal> xal_uses_unquotes(std::vector<AlVal> stk, XalStrset bnd, std::vector<AlVal> acc) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto it = al_head(stk);
    const auto x = al_head(it);
    const auto depth = al_tail(it);
    const auto rem = al_tail(stk);
    if (al_is_vec(x)) {
      return xal_uses_unquotes(
        xal_uses_qq_elems(xal_vec_onto(x, al_fx_sub(al_len(x), int64_t{1}), {}), depth, rem),
        bnd,
        acc
      );
    } else if (!al_is_pair(x)) {
      return xal_uses_unquotes(rem, bnd, acc);
    } else {
      const auto hn = xal_form_head(x);
      const auto args = al_tail(x);
      const auto unary = (al_is_pair(args) && al_is_null(al_tail(args)));
      if (al_equal(hn, "__xa_vec_lit")) {
        return xal_uses_unquotes(xal_uses_qq_elems(args, depth, rem), bnd, acc);
      } else if (al_truthy(unary) && al_equal(hn, "quasiquote")) {
        return xal_uses_unquotes(
          al_cons(al_cons(al_head(args), al_fx_add(depth, int64_t{1})), rem),
          bnd,
          acc
        );
      } else if (al_truthy(unary) && xal_head2_p(hn, "unquote", "unquote-splicing")) {
        if (depth == int64_t{0}) {
          return xal_uses_unquotes(rem, bnd, al_cons(al_cons(al_head(args), bnd), acc));
        } else {
          return xal_uses_unquotes(
            al_cons(al_cons(al_head(args), al_fx_sub(depth, int64_t{1})), rem),
            bnd,
            acc
          );
        }
      } else {
        return xal_uses_unquotes(
          al_cons(al_cons(al_head(x), depth), al_cons(al_cons(args, depth), rem)),
          bnd,
          acc
        );
      }
    }
  }
}

/// Pushes the steps of a `->>` / `->` chain: a bare symbol step names the function the chain calls.
[[nodiscard]] std::vector<AlVal> xal_uses_steps(auto xs, XalStrset bnd, std::vector<AlVal> stk) {
  if (!al_is_pair(xs)) {
    return stk;
  } else {
    return xal_uses_steps(
      al_tail(xs),
      bnd,
      al_if((al_is_sym(al_head(xs)) && (!al_is_null(al_head(xs)))), [&]() { return al_cons(al_cons(al_list(al_head(xs)), bnd), stk); }, [&]() { return al_cons(al_cons(al_head(xs), bnd), stk); })
    );
  }
}

/// Pushes every element of each `cond` clause: a clause is a test plus body forms, never a call.
[[nodiscard]] std::vector<AlVal> xal_uses_cond_clauses(auto cs, XalStrset bnd, std::vector<AlVal> stk) {
  if (!al_is_pair(cs)) {
    return stk;
  } else {
    return xal_uses_cond_clauses(
      al_tail(cs),
      bnd,
      al_if(al_is_pair(al_head(cs)), [&]() { return xal_uses_push(al_head(cs), bnd, stk); }, [&]() { return stk; })
    );
  }
}

/// Body forms of a definition: the `-> <type>` return annotation and the effect tags after it name types and effects,
/// not calls, so the scanner starts after them.
[[nodiscard]] AlVal xal_def_body(auto rest) {
  if (!al_is_pair(rest)) {
    return nullptr;
  } else if (al_is_sym(al_head(rest)) && al_equal(al_str(al_head(rest)), "->")) {
    return xal_def_body(xal_list_tail(rest, int64_t{2}));
  } else if (xal_eff_form_p(al_head(rest))) {
    return xal_def_body(al_tail(rest));
  } else {
    return rest;
  }
}

/// Whether a form is an effect tag (`!io`) or a list of them.
[[nodiscard]] bool xal_eff_form_p(auto x) {
  if (al_is_sym(x) && (!al_is_null(x))) {
    return xal_bang_name_p(al_str(x));
  } else if (al_is_pair(x) && al_is_sym(al_head(x)) && (!al_is_null(al_head(x)))) {
    return xal_bang_name_p(al_str(al_head(x)));
  } else {
    return false;
  }
}

/// Whether a symbol name starts with `!`.
[[nodiscard]] bool xal_bang_name_p(std::string s) {
  return ((al_len(s) > int64_t{1}) && al_equal(al_sub(s, int64_t{0}, int64_t{1}), "!"));
}

/// Adds the lowercase parameter names of a definition header's parameter list to `bnd`.
[[nodiscard]] XalStrset xal_param_names(auto ps, XalStrset bnd) {
  if (!al_is_pair(ps)) {
    return bnd;
  } else {
    return xal_param_names(
      al_tail(ps),
      [&]() -> AlVal {
        const auto p = al_head(ps);
        if (al_is_sym(p) && (!al_is_null(p))) {
          return al_put(bnd, al_string_downcase(al_str(p)), true);
        } else if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
          return al_put(bnd, al_string_downcase(al_str(al_head(p))), true);
        } else {
          return bnd;
        }
      }()
    );
  }
}

/// Call heads of one module-body form (see the compiler's `xa-mod-form-uses`): a definition's body under its
/// parameter names, an impl block's methods, a `defmacro` body raw, or a top-level expression.
[[nodiscard]] XalStrset xal_form_uses(auto f, XalStrset acc) {
  const auto hn = xal_form_head(f);
  if (xal_head2_p(hn, "import", "export") || al_equal(hn, "type")) {
    return acc;
  } else if (xal_head2_p(hn, "struct", "defstruct")) {
    return xal_uses_loop(xal_uses_specs(xal_list_tail(f, int64_t{2}), AlMap{}, {}), acc);
  } else if (al_equal(hn, "data")) {
    return xal_uses_loop(xal_uses_variant_specs(xal_list_tail(f, int64_t{2}), {}), acc);
  } else if (al_equal(hn, "trait")) {
    return xal_trait_uses(xal_list_tail(f, int64_t{2}), acc);
  } else if (al_equal(hn, "defmacro") && al_is_pair(al_tail(f))) {
    return xal_sym_set_loop(std::vector<AlVal>{xal_list_tail(f, int64_t{2})}, acc);
  } else if ((xal_head2_p(hn, "def", "def-") || xal_head2_p(hn, "defun", "defun-local")) &&
    al_is_pair(al_tail(f))) {
    const auto bnd = xal_param_names(xal_list_nth(f, int64_t{2}), AlMap{});
    return xal_uses_loop(
      xal_uses_push(
        xal_def_body(xal_list_tail(f, int64_t{3})),
        bnd,
        xal_uses_specs(xal_list_nth(f, int64_t{2}), bnd, {})
      ),
      acc
    );
  } else if (al_equal(hn, "impl") && al_is_pair(al_tail(f))) {
    return xal_impl_uses(xal_list_tail(f, int64_t{2}), acc);
  } else {
    return xal_uses_loop(std::vector<AlVal>{al_cons(f, AlMap{})}, acc);
  }
}

/// Pushes the refinement predicate of each `(name type pred ...)` spec: a predicate is code, a type is not.
[[nodiscard]] std::vector<AlVal> xal_uses_specs(auto ps, XalStrset bnd, std::vector<AlVal> stk) {
  if (!al_is_pair(ps)) {
    return stk;
  } else {
    return xal_uses_specs(
      al_tail(ps),
      bnd,
      al_if(al_is_pair(al_head(ps)), [&]() { return xal_uses_push(xal_list_tail(al_head(ps), int64_t{2}), bnd, stk); }, [&]() { return stk; })
    );
  }
}

/// Pushes the refinement predicates of every variant's fields in a `data` declaration.
[[nodiscard]] std::vector<AlVal> xal_uses_variant_specs(auto vs, std::vector<AlVal> stk) {
  if (!al_is_pair(vs)) {
    return stk;
  } else {
    return xal_uses_variant_specs(
      al_tail(vs),
      al_if(al_is_pair(al_head(vs)), [&]() { return xal_uses_specs(xal_list_tail(al_head(vs), int64_t{1}), AlMap{}, stk); }, [&]() { return stk; })
    );
  }
}

/// Call heads of the default method bodies a trait declaration carries; its signatures declare no calls.
[[nodiscard]] XalStrset xal_trait_uses(auto ms, XalStrset acc) {
  if (!al_is_pair(ms)) {
    return acc;
  } else {
    return xal_trait_uses(
      al_tail(ms),
      [&]() -> AlVal {
        if (al_is_pair(al_head(ms)) &&
          al_is_sym(al_head(al_head(ms))) &&
          al_truthy([&]() -> AlVal {
            const auto h = al_string_downcase(al_str(al_head(al_head(ms))));
            return (xal_head2_p(h, "def", "def-") || xal_head2_p(h, "defun", "defun-local"));
          }())) {
          return xal_form_uses(al_head(ms), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Call heads of an impl block's method definitions.
[[nodiscard]] XalStrset xal_impl_uses(auto ms, XalStrset acc) {
  if (!al_is_pair(ms)) {
    return acc;
  } else {
    return xal_impl_uses(
      al_tail(ms),
      al_if(al_is_pair(al_head(ms)), [&]() { return xal_form_uses(al_head(ms), acc); }, [&]() { return acc; })
    );
  }
}

/// Call heads of a whole module body.
[[nodiscard]] XalStrset xal_mod_body_uses(auto body, XalStrset acc) {
  if (!al_is_pair(body)) {
    return acc;
  } else {
    return xal_mod_body_uses(al_tail(body), xal_form_uses(al_head(body), acc));
  }
}

/// Lowercase method names of the `(trait ...)` forms of a module body.
[[nodiscard]] XalStrset xal_mod_own_methods(auto body, XalStrset acc) {
  if (!al_is_pair(body)) {
    return acc;
  } else {
    return xal_mod_own_methods(
      al_tail(body),
      [&]() -> AlVal {
        if (al_equal(xal_form_head(al_head(body)), "trait")) {
          return xal_sym_set_loop(
            xal_spec_heads(xal_list_tail(al_head(body), int64_t{2}), false, {}),
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Method names a trait body declares: a signature names itself by its head, a default method by the name after
/// `def`, while a `:super` keyword and the supertrait spec that follows it name no method at all.
[[nodiscard]] std::vector<AlVal> xal_spec_heads(auto ms, bool skip, std::vector<AlVal> acc) {
  if (!al_is_pair(ms)) {
    return acc;
  } else {
    const auto x = al_head(ms);
    const auto kw = (al_is_sym(x) && (!al_is_null(x)) && xal_kw_name_p(al_str(x)));
    const auto nm = al_if((skip || al_truthy(kw)), [&]() { return nullptr; }, [&]() { return xal_trait_elem_name(x); });
    return xal_spec_heads(
      al_tail(ms),
      al_truthy(kw),
      al_if(al_is_null(nm), [&]() { return acc; }, [&]() { return al_cons(nm, acc); })
    );
  }
}

/// Method name of one trait body element, or nil when it declares none.
[[nodiscard]] AlVal xal_trait_elem_name(auto x) {
  if (!al_is_pair(x)) {
    return nullptr;
  } else if (!al_is_sym(al_head(x))) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto h = al_string_downcase(al_str(al_head(x)));
    return (xal_head2_p(h, "def", "def-") || xal_head2_p(h, "defun", "defun-local"));
  }())) {
    const auto hdr = xal_list_nth(x, int64_t{1});
    if (al_is_pair(hdr)) {
      return al_head(hdr);
    } else {
      return hdr;
    }
  } else if (al_string_find(al_str(al_head(x)), "/", int64_t{0}) >= int64_t{0}) {
    return nullptr;
  } else {
    return al_head(x);
  }
}

/// Whether a symbol name is a keyword (`:super`).
[[nodiscard]] bool xal_kw_name_p(std::string s) {
  return ((al_len(s) > int64_t{1}) && al_equal(al_sub(s, int64_t{0}, int64_t{1}), ":"));
}

/// `(name . description)` of each definition, macro, struct, data or type a module body declares, generated struct
/// and ADT helpers included (`make-<s>`, `<s>-p`, `<s>-<field>`, `<s>-with-<field>`, variant constructors and their
/// accessors), matching the compiler's `xa-mod-scan-body` names.
[[nodiscard]] std::vector<AlVal> xal_mod_local_names(auto body, std::vector<AlVal> acc) {
  if (!al_is_pair(body)) {
    return acc;
  } else {
    const auto f = al_head(body);
    const auto hn = xal_form_head(f);
    return xal_mod_local_names(
      al_tail(body),
      [&]() -> AlVal {
        if ((xal_head2_p(hn, "def", "def-") ||
            xal_head2_p(hn, "defun", "defun-local") ||
            al_equal(hn, "defmacro")) &&
          al_is_pair(al_tail(f))) {
          return xal_named_def(
            al_if(al_is_pair(al_head(al_tail(f))), [&]() { return al_head(al_head(al_tail(f))); }, [&]() { return al_head(al_tail(f)); }),
            acc
          );
        } else if (xal_head2_p(hn, "struct", "defstruct") && al_is_pair(al_tail(f))) {
          return xal_struct_names(xal_decl_name(al_head(al_tail(f))), xal_list_tail(f, int64_t{2}), acc);
        } else if (al_equal(hn, "data") && al_is_pair(al_tail(f))) {
          return xal_data_names(xal_decl_name(al_head(al_tail(f))), xal_list_tail(f, int64_t{2}), acc);
        } else if (al_equal(hn, "type") && al_is_pair(al_tail(f))) {
          return xal_named_def(xal_decl_sym(al_head(al_tail(f))), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Lowercase name of a `struct` / `data` / `type` header, which may carry type parameters.
[[nodiscard]] std::string xal_decl_name(auto hdr) {
  const auto s = xal_decl_sym(hdr);
  if (al_is_sym(s)) {
    return al_string_downcase(al_str(s));
  } else {
    return "";
  }
}

/// Head symbol of a declaration header, plain or parameterized.
[[nodiscard]] AlVal xal_decl_sym(auto hdr) {
  if (al_is_pair(hdr) && al_is_sym(al_head(hdr))) {
    return al_head(hdr);
  } else {
    return hdr;
  }
}

/// Records one declared name with its description, skipping anything that is not a symbol.
[[nodiscard]] std::vector<AlVal> xal_named_def(auto s, std::vector<AlVal> acc) {
  if ((!al_is_sym(s)) || al_is_null(s)) {
    return acc;
  } else {
    const auto nm = al_string_downcase(al_str(s));
    return al_cons(al_cons(nm, al_cat("the definition of ", nm)), acc);
  }
}

/// Records a struct's own name plus every helper its expansion generates.
[[nodiscard]] std::vector<AlVal> xal_struct_names(std::string nm, auto fields, std::vector<AlVal> acc) {
  if (al_len(nm) == int64_t{0}) {
    return acc;
  } else {
    return xal_field_names(
      nm,
      fields,
      al_cons(al_cons(nm, al_cat("the definition of ", nm)), al_cons(al_cons(al_cat("make-", nm), al_cat("the definition of make-", nm)), al_cons(al_cons(al_cat(nm, "-p"), al_cat("the definition of ", al_cat(nm, "-p"))), acc)))
    );
  }
}

/// Records the accessor and updater of each struct field.
[[nodiscard]] std::vector<AlVal> xal_field_names(std::string nm, auto fields, std::vector<AlVal> acc) {
  if (!al_is_pair(fields)) {
    return acc;
  } else {
    return xal_field_names(
      nm,
      al_tail(fields),
      [&]() -> AlVal {
        const auto fn = xal_decl_name(al_head(fields));
        if (al_len(fn) == int64_t{0}) {
          return acc;
        } else {
          return al_cons(al_cons(al_cat(nm, al_cat("-", fn)), al_cat("the definition of ", al_cat(nm, al_cat("-", fn)))), al_cons(al_cons(al_cat(nm, al_cat("-with-", fn)), al_cat("the definition of ", al_cat(nm, al_cat("-with-", fn)))), acc));
        }
      }()
    );
  }
}

/// Records an ADT's own name, its predicate and every variant constructor, predicate and field accessor.
[[nodiscard]] std::vector<AlVal> xal_data_names(std::string nm, auto vars, std::vector<AlVal> acc) {
  if (al_len(nm) == int64_t{0}) {
    return acc;
  } else {
    return xal_variant_names(
      vars,
      al_cons(al_cons(nm, al_cat("the definition of ", nm)), al_cons(al_cons(al_cat(nm, "-p"), al_cat("the definition of ", al_cat(nm, "-p"))), acc))
    );
  }
}

/// Records one ADT variant's constructor, predicate and field accessors.
[[nodiscard]] std::vector<AlVal> xal_variant_names(auto vars, std::vector<AlVal> acc) {
  if (!al_is_pair(vars)) {
    return acc;
  } else {
    return xal_variant_names(
      al_tail(vars),
      [&]() -> AlVal {
        const auto vn = al_if(al_is_pair(al_head(vars)), [&]() { return xal_decl_name(al_head(al_head(vars))); }, [&]() { return xal_decl_name(al_head(vars)); });
        if (al_len(vn) == int64_t{0}) {
          return acc;
        } else {
          return xal_variant_fields(
            vn,
            xal_list_tail(al_head(vars), int64_t{1}),
            al_cons(al_cons(vn, al_cat("the definition of ", vn)), al_cons(al_cons(al_cat(vn, "-p"), al_cat("the definition of ", al_cat(vn, "-p"))), acc))
          );
        }
      }()
    );
  }
}

/// Records the accessor of each ADT variant field; a variant has no `-with-` updater, unlike a struct field.
[[nodiscard]] std::vector<AlVal> xal_variant_fields(std::string nm, auto fields, std::vector<AlVal> acc) {
  if (!al_is_pair(fields)) {
    return acc;
  } else {
    return xal_variant_fields(
      nm,
      al_tail(fields),
      [&]() -> AlVal {
        const auto fn = xal_decl_name(al_head(fields));
        if (al_len(fn) == int64_t{0}) {
          return acc;
        } else {
          return al_cons(al_cons(al_cat(nm, al_cat("-", fn)), al_cat("the definition of ", al_cat(nm, al_cat("-", fn)))), acc);
        }
      }()
    );
  }
}

/// Owner map of module-scope captures across all unit sources: each name a `(module ...)` body binds unqualified (an
/// import, a definition or a macro, not its own trait methods) and also uses, as `name -> (unit . description)`, so a
/// top-level trait method of any unit named like it is rejected as the compiler's `xa-mod-chk-scope-traits` rejects it
/// within one unit. Read only when some unit declares a trait.
// effects: !fs-ro
[[nodiscard]] AlVal xal_scope_owner_map(XalStrlist paths, std::unordered_map<std::string, XalStrlist> mod_exps, int64_t i, std::unordered_map<std::string, AlVal> acc) {
  if (al_is_null(paths)) {
    return acc;
  } else {
    const auto src = al_read_file(al_head(paths));
    const auto n = (al_is_str(src) ? al_len(src) : int64_t{0});
    const auto r = [&]() -> AlVal {
      if ((n > int64_t{0}) &&
        (al_string_find(al_string_downcase(src), "module", int64_t{0}) >= int64_t{0})) {
        return al_try_parse_lisp(al_sub(src, xal_skip_shebang(src, n), n));
      } else {
        return nullptr;
      }
    }();
    return xal_scope_owner_map(
      al_tail(paths),
      mod_exps,
      al_fx_add(i, int64_t{1}),
      al_if(((!al_is_null(r)) && al_eq(al_at_c<0>(r), al_sym("ok"))), [&]() { return xal_unit_scope_owners(al_at_c<1>(r), mod_exps, i, acc); }, [&]() { return acc; })
    );
  }
}

/// Adds the module-scope bindings of each `(module ...)` form of one parsed unit to `acc` (see `xal-scope-owner-map`).
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_unit_scope_owners(std::vector<AlVal> forms, std::unordered_map<std::string, XalStrlist> mod_exps, int64_t i, std::unordered_map<std::string, AlVal> acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    return xal_unit_scope_owners(
      al_tail(forms),
      mod_exps,
      i,
      [&]() -> AlVal {
        if (al_equal(xal_form_head(f), "module") &&
          al_is_pair(al_tail(f)) &&
          al_is_sym(al_head(al_tail(f))) &&
          (!al_is_null(al_head(al_tail(f))))) {
          const auto body = al_tail(al_tail(f));
          return xal_put_scope_owners(
            xal_mod_import_names(body, mod_exps, xal_mod_local_names(body, {})),
            xal_mod_body_uses(body, AlMap{}),
            xal_mod_own_methods(body, AlMap{}),
            al_string_downcase(al_str(al_head(al_tail(f)))),
            i,
            acc
          );
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Records `name -> (unit . "<description> in module <m>")` for every binding of `binds` the module body uses and
/// that is not one of its own trait methods.
[[nodiscard]] std::unordered_map<std::string, AlVal> xal_put_scope_owners(std::vector<AlVal> binds, XalStrset uses, XalStrset own, std::string mname, int64_t i, std::unordered_map<std::string, AlVal> acc) {
  if (al_list_empty(binds)) {
    return acc;
  } else {
    return xal_put_scope_owners(
      al_tail(binds),
      uses,
      own,
      mname,
      i,
      [&]() -> AlVal {
        const auto nm = al_head(al_head(binds));
        if (al_has(uses, nm) && (!(al_has(own, nm)))) {
          return al_put(acc, nm, al_cons(i, al_cat(al_tail(al_head(binds)), " in module ", mname)));
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Collects unqualified names bound by top-level `(import ...)` forms using `mod-exps`.
[[nodiscard]] XalStrlist xal_import_names_loop(std::vector<AlVal> forms, std::unordered_map<std::string, XalStrlist> mod_exps, XalStrlist acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      (!al_is_null(al_head(f))) &&
      al_equal(al_string_downcase(al_str(al_head(f))), "import") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f))) &&
      (!al_is_null(al_head(al_tail(f))))) {
      const auto tname = al_string_downcase(al_str(al_head(al_tail(f))));
      const auto op = xal_import_opts(al_tail(al_tail(f)), nullptr, nullptr, nullptr);
      const auto has_as = al_head(op);
      const auto has_only = al_head(al_tail(op));
      const auto only_syms = al_tail(al_tail(op));
      if (al_truthy(has_as)) {
        return xal_import_names_loop(al_tail(forms), mod_exps, acc);
      } else if (al_truthy(has_only)) {
        return xal_import_names_loop(al_tail(forms), mod_exps, xal_sym_names_lower(only_syms, acc));
      } else {
        return xal_import_names_loop(
          al_tail(forms),
          mod_exps,
          xal_str_prepend(al_map_get_or(mod_exps, tname, nullptr), acc)
        );
      }
    } else {
      return xal_import_names_loop(al_tail(forms), mod_exps, acc);
    }
  }
}

/// Unqualified imported names of one unit source (handles uppercase `IMPORT` and `|...|`-escaped spellings).
[[nodiscard]] XalStrlist xal_src_unqual_import_names(std::string src, std::unordered_map<std::string, XalStrlist> mod_exps) {
  if (!((al_bytes_find_byte(src, int64_t{0}, int64_t{124}) >= int64_t{0}) ||
    (al_string_find(al_string_downcase(src), "import", int64_t{0}) >= int64_t{0}))) {
    return nullptr;
  } else {
    const auto n = al_len(src);
    const auto r = al_try_parse_lisp(al_sub(src, xal_skip_shebang(src, n), n));
    if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
      return xal_import_names_loop(al_at_c<1>(r), mod_exps, nullptr);
    } else {
      return {};
    }
  }
}

/// Owner map of unqualified top-level imported names across all unit sources. Read only when some unit declares a trait.
// effects: !fs-ro
[[nodiscard]] AlVal xal_import_owner_map(XalStrlist paths, std::unordered_map<std::string, XalStrlist> mod_exps, int64_t i, std::unordered_map<std::string, int64_t> acc) {
  if (al_is_null(paths)) {
    return acc;
  } else {
    const auto src = al_read_file(al_head(paths));
    return xal_import_owner_map(
      al_tail(paths),
      mod_exps,
      al_fx_add(i, int64_t{1}),
      al_if(al_is_str(src), [&]() { return xal_put_owner(xal_src_unqual_import_names(src, mod_exps), i, acc); }, [&]() { return acc; })
    );
  }
}

/// Records unit `i` as the owner of every name in `names`.
[[nodiscard]] std::unordered_map<std::string, int64_t> xal_put_owner(XalStrlist names, int64_t i, std::unordered_map<std::string, int64_t> acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xal_put_owner(al_tail(names), i, al_put(acc, al_head(names), i));
  }
}

/// Whether a unit's effective source is an authenticated `.xme` macro expansion rather than a user source file: only
/// those carry the compiler's module privacy record, and only their compile and interface entry points read one.
[[nodiscard]] bool xal_xme_source_p(std::string path) {
  const auto n = al_len(path);
  return ((n > int64_t{4}) && al_string_eq_at(path, al_fx_sub(n, int64_t{4}), ".xme"));
}

/// The `-xme` entry name for an authenticated macro expansion, or `fn` unchanged for a user source file.
[[nodiscard]] std::string xal_xme_call_fn(std::string fn, std::string path) {
  if (xal_xme_source_p(path)) {
    return al_cat(fn, "-xme");
  } else {
    return fn;
  }
}

/// Copies `(name -> unit-idx)` entries for `ks` from `src` into `dst`.
[[nodiscard]] std::unordered_map<std::string, int64_t> xal_merge_owner_keys(XalStrlist ks, std::unordered_map<std::string, int64_t> src, std::unordered_map<std::string, int64_t> dst) {
  if (al_is_null(ks)) {
    return dst;
  } else {
    return xal_merge_owner_keys(
      al_tail(ks),
      src,
      al_put(dst, al_head(ks), al_get(src, al_head(ks)))
    );
  }
}

