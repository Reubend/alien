// [Alien pure view (cpp) | 26 fns, 0 structs | 3 effectful]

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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
  } else { (void)a; (void)b; return AlVal{}; }
}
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
template <typename A, typename B> inline auto al_fx_mul(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) * static_cast<uint64_t>(static_cast<int64_t>(b)));
  } else { return AlVal(a) * AlVal(b); }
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
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline AlVal al_parse_lisp(const std::string&) { return {}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }

[[nodiscard]] bool xav_elf_zero_p(std::string s, int64_t i, int64_t end);

/// Read a small unsigned ELF field after its enclosing header has been bounds checked.
// local
[[nodiscard]] int64_t xav_elf_le(std::string s, int64_t off, int64_t n, int64_t i, int64_t acc) {
  if (i == n) {
    return acc;
  } else {
    return xav_elf_le(
      s,
      off,
      n,
      al_fx_add(i, int64_t{1}),
      (acc | al_shl(al_at(s, al_fx_add(off, i)), al_fx_mul(int64_t{8}, i)))
    );
  }
}

/// Read an ELF64 address or size restricted to 32 bits, without truncating hostile high words.
// local
[[nodiscard]] int64_t xav_elf_small64(std::string s, int64_t off) {
  if (xav_elf_le(s, al_fx_add(off, int64_t{4}), int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{0}) {
    return xav_elf_le(s, off, int64_t{4}, int64_t{0}, int64_t{0});
  } else {
    return int64_t{-1};
  }
}

/// Check a canonical PT_LOAD at program header `ph` whose file part `filesz` is bounded by the actual file length and
/// whose memory image `memsz` (BSS included) is at least as large.
// local
[[nodiscard]] bool xav_elf_load2_p(std::string s, int64_t ph, int64_t flags, int64_t off, int64_t filesz, int64_t memsz) {
  const auto addr = al_fx_add(int64_t{4194304}, off);
  return ((off >= int64_t{0}) &&
    (filesz >= int64_t{0}) &&
    (memsz >= filesz) &&
    (off <= al_len(s)) &&
    (filesz <= al_fx_sub(al_len(s), off)) &&
    (xav_elf_le(s, ph, int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{1}) &&
    (xav_elf_le(s, al_fx_add(ph, int64_t{4}), int64_t{4}, int64_t{0}, int64_t{0}) == flags) &&
    (xav_elf_small64(s, al_fx_add(ph, int64_t{8})) == off) &&
    (xav_elf_small64(s, al_fx_add(ph, int64_t{16})) == addr) &&
    (xav_elf_small64(s, al_fx_add(ph, int64_t{24})) == addr) &&
    (xav_elf_small64(s, al_fx_add(ph, int64_t{32})) == filesz) &&
    (xav_elf_small64(s, al_fx_add(ph, int64_t{40})) == memsz) &&
    (xav_elf_small64(s, al_fx_add(ph, int64_t{48})) == int64_t{4096}));
}

/// Check a canonical fully file-backed PT_LOAD. Its end is bounded by the actual file length.
// local
[[nodiscard]] bool xav_elf_load_p(std::string s, int64_t ph, int64_t flags, int64_t off, int64_t size) {
  return xav_elf_load2_p(s, ph, flags, off, size, size);
}

/// True for the ELF identity of the packed and linked x86-64 writers (magic, class, data, version, ET_EXEC, x86-64,
/// `e_phoff = 64`, header sizes, two program headers, no section headers); `e_entry` is checked by the callers.
// local
[[nodiscard]] bool xav_elf_ident_p(std::string s) {
  return ((xav_elf_le(s, int64_t{0}, int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{1179403647}) &&
    (xav_elf_le(s, int64_t{4}, int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{65794}) &&
    (xav_elf_le(s, int64_t{16}, int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{4063234}) &&
    (xav_elf_le(s, int64_t{20}, int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{1}) &&
    (xav_elf_small64(s, int64_t{32}) == int64_t{64}) &&
    (xav_elf_small64(s, int64_t{40}) == int64_t{0}) &&
    (xav_elf_le(s, int64_t{48}, int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{0}) &&
    (xav_elf_le(s, int64_t{52}, int64_t{2}, int64_t{0}, int64_t{0}) == int64_t{64}) &&
    (xav_elf_le(s, int64_t{54}, int64_t{2}, int64_t{0}, int64_t{0}) == int64_t{56}) &&
    (xav_elf_le(s, int64_t{56}, int64_t{2}, int64_t{0}, int64_t{0}) == int64_t{2}) &&
    (xav_elf_le(s, int64_t{58}, int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{0}) &&
    (xav_elf_le(s, int64_t{62}, int64_t{2}, int64_t{0}, int64_t{0}) == int64_t{0}));
}

/// Layout `#(text-end data-off data-filesz data-memsz entry)` of a production-linked x86-64 executable (Section 8.2 of
/// the W13 design: RX load from offset 0, RW load at the next page with BSS, `e_entry` inside the code interval and
/// zero padding between the loads), or a zero tuple for any other layout. Used by the W13-D `--image` binding.
[[nodiscard]] std::vector<AlVal> xav_elf_image_layout(std::string s) {
  if (!((al_len(s) >= int64_t{192}) && (al_len(s) <= int64_t{16777216}) && xav_elf_ident_p(s))) {
    return std::vector<AlVal>{int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}};
  } else {
    const auto text_end = xav_elf_small64(s, int64_t{96});
    const auto data_off = (al_fx_add(text_end, int64_t{4095}) & int64_t{-4096});
    const auto data_filesz = al_fx_sub(al_len(s), data_off);
    const auto data_memsz = xav_elf_small64(s, int64_t{160});
    const auto entry = xav_elf_small64(s, int64_t{24});
    if ((text_end > int64_t{192}) &&
      (data_filesz >= int64_t{0}) &&
      (entry >= al_fx_add(int64_t{4194304}, int64_t{192})) &&
      (entry < al_fx_add(int64_t{4194304}, text_end)) &&
      xav_elf_load2_p(s, int64_t{64}, int64_t{5}, int64_t{0}, text_end, text_end) &&
      xav_elf_load2_p(s, int64_t{120}, int64_t{6}, data_off, data_filesz, data_memsz) &&
      xav_elf_zero_p(s, int64_t{8}, int64_t{16}) &&
      xav_elf_zero_p(s, int64_t{176}, int64_t{192}) &&
      xav_elf_zero_p(s, text_end, data_off)) {
      return std::vector<AlVal>{text_end, data_off, data_filesz, data_memsz, entry};
    } else {
      return std::vector<AlVal>{int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{0}};
    }
  }
}

/// True when bytes `[i, end)` of `s` are all zero (the writer's padding between the two loads).
// local
[[nodiscard]] bool xav_elf_zero_p(std::string s, int64_t i, int64_t end) {
  if (i >= end) {
    return true;
  } else if (al_at(s, i) == int64_t{0}) {
    return xav_elf_zero_p(s, al_fx_add(i, int64_t{1}), end);
  } else {
    return false;
  }
}

/// Find text end and table-data start by parsing PT_LOAD. A zero pair denotes an unsupported layout.
// local
[[nodiscard]] std::pair<int64_t, int64_t> xav_elf_packed_layout(std::string s) {
  if ((al_len(s) >= int64_t{4096}) &&
    (al_len(s) <= int64_t{16777216}) &&
    (xav_elf_le(s, int64_t{0}, int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{1179403647}) &&
    (xav_elf_le(s, int64_t{4}, int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{65794}) &&
    (xav_elf_le(s, int64_t{16}, int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{4063234}) &&
    (xav_elf_le(s, int64_t{20}, int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{1}) &&
    (xav_elf_small64(s, int64_t{24}) == int64_t{4194496}) &&
    (xav_elf_small64(s, int64_t{32}) == int64_t{64}) &&
    (xav_elf_small64(s, int64_t{40}) == int64_t{0}) &&
    (xav_elf_le(s, int64_t{48}, int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{0}) &&
    (xav_elf_le(s, int64_t{52}, int64_t{2}, int64_t{0}, int64_t{0}) == int64_t{64}) &&
    (xav_elf_le(s, int64_t{54}, int64_t{2}, int64_t{0}, int64_t{0}) == int64_t{56}) &&
    (xav_elf_le(s, int64_t{56}, int64_t{2}, int64_t{0}, int64_t{0}) == int64_t{2}) &&
    (xav_elf_le(s, int64_t{58}, int64_t{4}, int64_t{0}, int64_t{0}) == int64_t{0}) &&
    (xav_elf_le(s, int64_t{62}, int64_t{2}, int64_t{0}, int64_t{0}) == int64_t{0})) {
    const auto text_end = xav_elf_small64(s, int64_t{96});
    const auto data_off = (al_fx_add(text_end, int64_t{4095}) & int64_t{-4096});
    const auto data_size = al_fx_sub(al_len(s), data_off);
    if ((text_end > int64_t{192}) &&
      (data_size >= int64_t{0}) &&
      ((data_size & int64_t{7}) == int64_t{0}) &&
      xav_elf_load_p(s, int64_t{64}, int64_t{5}, int64_t{0}, text_end) &&
      xav_elf_load_p(s, int64_t{120}, int64_t{6}, data_off, data_size)) {
      return std::pair<int64_t, int64_t>{text_end, data_off};
    } else {
      return std::pair<int64_t, int64_t>{int64_t{0}, int64_t{0}};
    }
  } else {
    return std::pair<int64_t, int64_t>{int64_t{0}, int64_t{0}};
  }
}

/// Compare the exact mapped code and ordered table bytes, then reject changes in headers or padding too.
[[nodiscard]] std::string xav_elf_bind_bytes(std::string elf, std::string expected) {
  const auto layout = xav_elf_packed_layout(elf);
  const auto want = xav_elf_packed_layout(expected);
  if (al_head(layout) == int64_t{0}) {
    return "unsupported ELF layout (expected closed packed x86-64 ELF)";
  } else if (!(al_equal(layout, want))) {
    return "ELF load ranges do not match re-encoded MIR";
  } else if (!(al_equal(al_sub(elf, int64_t{192}, al_head(layout)), al_sub(expected, int64_t{192}, al_head(want))))) {
    return "ELF text differs from re-encoded MIR";
  } else if (!(al_equal(al_sub(elf, al_tail(layout), al_len(elf)), al_sub(expected, al_tail(want), al_len(expected))))) {
    return "ELF jump-table data differs from the MIR manifest";
  } else if (!(al_equal(elf, expected))) {
    return "ELF headers or padding differ from the canonical encoding";
  } else {
    return "";
  }
}

/// Restrict strings crossing the encoder subprocess boundary to printable ASCII (then escape quotes and backslashes).
// local
[[nodiscard]] bool xav_elf_printable_p(std::string s, int64_t i) {
  if (i == al_len(s)) {
    return true;
  } else {
    const auto c = al_at(s, i);
    return ((c >= int64_t{32}) &&
      (c <= int64_t{126}) &&
      xav_elf_printable_p(s, al_fx_add(i, int64_t{1})));
  }
}

/// Check operands before serializing verified instructions back into the native reader.
// local
[[nodiscard]] bool xav_elf_operands_p(std::vector<AlVal> xs) {
  if (al_list_empty(xs)) {
    return true;
  } else {
    return ((al_truthy(integerp(al_head(xs))) ||
        (al_is_str(al_head(xs)) && xav_elf_printable_p(al_head(xs), int64_t{0}))) &&
      xav_elf_operands_p(al_tail(xs)));
  }
}

/// Collect code in reverse order. The synthetic entry alias must never shadow a verified code label.
// local
[[nodiscard]] AlVal xav_elf_text_rev(std::vector<AlVal> insts, std::vector<AlVal> acc) {
  if (al_list_empty(insts)) {
    return acc;
  } else {
    const auto ins = al_head(insts);
    const auto op = al_head(ins);
    if (((op == int64_t{0}) && al_equal(xav_i1(ins), "_start")) ||
      ((op >= int64_t{46}) && (op <= int64_t{50})) ||
      (!xav_elf_operands_p(al_tail(ins)))) {
      return nullptr;
    } else {
      return xav_elf_text_rev(al_tail(insts), al_cons(ins, acc));
    }
  }
}

/// Emit absolute 64-bit relocations in manifest order, including duplicated targets if present.
// local
[[nodiscard]] std::vector<AlVal> xav_elf_slots_rev(std::vector<AlVal> slots, std::vector<AlVal> acc) {
  if (al_list_empty(slots)) {
    return acc;
  } else {
    return xav_elf_slots_rev(al_tail(slots), al_cons(al_list(int64_t{47}, al_head(slots)), acc));
  }
}

/// Emit only the validated table manifests, never take raw data instructions from the dump.
// local
[[nodiscard]] std::vector<AlVal> xav_elf_tables_rev(std::vector<AlVal> tables, std::vector<AlVal> acc) {
  if (al_list_empty(tables)) {
    return acc;
  } else {
    const auto jt = al_head(tables);
    return xav_elf_tables_rev(
      al_tail(tables),
      xav_elf_slots_rev(al_tail(jt), al_cons(al_list(int64_t{0}, al_head(jt)), acc))
    );
  }
}

/// Reject table names or targets that cannot round trip through the encoder's reader.
// local
[[nodiscard]] bool xav_elf_table_names_p(std::vector<AlVal> tables) {
  return (al_list_empty(tables) ||
    (xav_elf_operands_p(al_head(tables)) && xav_elf_table_names_p(al_tail(tables))));
}

/// Push a block's successors onto the reachability worklist, newest first.
// local
[[nodiscard]] std::vector<AlVal> xav_elf_push_blks(std::vector<AlVal> xs, std::vector<AlVal> wl) {
  if (al_list_empty(xs)) {
    return wl;
  } else {
    return xav_elf_push_blks(al_tail(xs), al_cons(al_head(xs), wl));
  }
}

/// Mark the blocks the entry reaches through the MIR verifier's own CFG (`cx` is
/// `(vec imap bmap nb l2b llist fn-name has-jtbl jtbl-map)`), so verified jump-table arms count as reached.
// local
[[nodiscard]] XaiIntSet xav_elf_reach(std::vector<AlVal> wl, std::vector<AlVal> cx, XaiIntSet seen) {
  if (al_list_empty(wl)) {
    return seen;
  } else {
    const auto b = al_head(wl);
    if ((b < int64_t{0}) || (b >= al_at_c<2>(cx)) || al_has(seen, b)) {
      return xav_elf_reach(al_tail(wl), cx, seen);
    } else {
      const auto [succs, _j, _e, _d] = xav_amir_block_succs(
        b,
        al_at_c<2>(cx),
        al_at_c<1>(cx),
        al_at_c<0>(cx),
        al_at_c<4>(cx),
        al_at_c<3>(cx),
        al_at_c<5>(cx),
        al_at_c<6>(cx),
        al_at_c<7>(cx)
      );
      return xav_elf_reach(xav_elf_push_blks(succs, al_tail(wl)), cx, al_put(seen, b, true));
    }
  }
}

/// Index of the first instruction of block `[s, e)` that emits bytes; a bare label emits none.
// local
[[nodiscard]] int64_t xav_elf_blk_code(XaiInstVec imap, int64_t s, int64_t e) {
  if (s >= e) {
    return int64_t{-1};
  } else if (al_head(al_at(imap, s)) == int64_t{0}) {
    return xav_elf_blk_code(imap, al_fx_add(s, int64_t{1}), e);
  } else {
    return s;
  }
}

/// Report the first unreached block that emits bytes. The dataflow pass visits reachable blocks only, so such
/// bytes (an unguarded indirect jump, an absolute store, a thread-context write) would enter the bound image
/// with no check beyond opcode and label bounds.
// local
[[nodiscard]] std::string xav_elf_dead_err(int64_t b, int64_t nb, XaiBlkVec bmap, XaiInstVec imap, XaiIntSet seen, std::string fname) {
  if (b >= nb) {
    return "";
  } else if (al_has(seen, b)) {
    return xav_elf_dead_err(al_fx_add(b, int64_t{1}), nb, bmap, imap, seen, fname);
  } else {
    const auto i = xav_elf_blk_code(imap, al_head(al_at(bmap, b)), al_tail(al_at(bmap, b)));
    if (i < int64_t{0}) {
      return xav_elf_dead_err(al_fx_add(b, int64_t{1}), nb, bmap, imap, seen, fname);
    } else {
      return al_cat(fname, "@", al_str(i), ": unreachable instruction in the closed packed profile", " (no dataflow check verifies its bytes)");
    }
  }
}

/// Resolve a function's jump-table manifest to target blocks exactly as the dispatch verifier does.
[[nodiscard]] XaiJtblMap xav_elf_jmap(auto jtbls, XaiStrIntMap l2b, std::string fname) {
  const auto [ok, _err, jm, _cl] = xav_amir_build_jtbl_map(jtbls, l2b, fname, AlMap{}, AlMap{});
  if (al_truthy(ok)) {
    return jm;
  } else {
    return AlMap{};
  }
}

/// Build one function's CFG and report its first unreachable instruction, or "" when every block is reached.
// local
[[nodiscard]] std::string xav_elf_fn_dead_err(auto fe) {
  const auto fname = al_str(al_nth(int64_t{0}, fe));
  const auto idx = xav_index_fn(al_nth(int64_t{4}, fe));
  const auto l2b = al_nth(int64_t{4}, idx);
  const auto has_j = (xav_list_len(fe) == int64_t{6});
  const auto jmap = al_if(al_truthy(has_j), [&]() { return xav_elf_jmap(al_nth(int64_t{5}, fe), l2b, fname); }, [&]() { return AlMap{}; });
  const auto cx = std::vector<AlVal>{
    al_nth(int64_t{1}, idx),
    al_nth(int64_t{2}, idx),
    al_nth(int64_t{3}, idx),
    l2b,
    al_nth(int64_t{5}, idx),
    fname,
    has_j,
    jmap,
  };
  return xav_elf_dead_err(
    int64_t{0},
    al_nth(int64_t{3}, idx),
    al_nth(int64_t{2}, idx),
    al_nth(int64_t{1}, idx),
    xav_elf_reach(std::vector<AlVal>{int64_t{0}}, cx, AlMap{}),
    fname
  );
}

/// Every emitted byte must belong to verified code, so one unreachable instruction rejects the whole image.
// local
[[nodiscard]] std::string xav_elf_dead_code_err(std::vector<AlVal> fns) {
  if (!al_is_pair(fns)) {
    return "";
  } else {
    const auto e = xav_elf_fn_dead_err(al_head(fns));
    if (al_equal(e, "")) {
      return xav_elf_dead_code_err(al_tail(fns));
    } else {
      return e;
    }
  }
}

/// Commit to the complete function list and every table; legacy entries lack a binding manifest.
// local
[[nodiscard]] std::tuple<bool, std::vector<AlVal>, std::vector<AlVal>> xav_elf_plan(std::vector<AlVal> fns, std::vector<AlVal> code_rev, std::vector<AlVal> data_rev) {
  if (al_list_empty(fns)) {
    return std::make_tuple(true, al_reverse(code_rev), al_reverse(data_rev));
  } else {
    const auto fe = al_head(fns);
    const auto code = xav_elf_text_rev(al_nth(int64_t{4}, fe), code_rev);
    if (al_is_null(code) ||
      (!(xav_list_len(fe) == int64_t{6})) ||
      (!(xav_elf_table_names_p(al_nth(int64_t{5}, fe))))) {
      return std::make_tuple(false, {}, {});
    } else {
      return xav_elf_plan(al_tail(fns), code, xav_elf_tables_rev(al_nth(int64_t{5}, fe), data_rev));
    }
  }
}

/// Invoke the same native encoder used by the exhaustive oracle check, without running the candidate ELF.
// effects: (!fs !exec)
[[nodiscard]] std::tuple<bool, std::string> xav_elf_encode(std::string comp, std::string td, std::vector<AlVal> code, std::vector<AlVal> data, std::string out) {
  const auto cp = xav_path_join(td, "elf-bind-code.aln");
  const auto dp = xav_path_join(td, "elf-bind-data.aln");
  (void)(al_write_file(cp, xav_fmt_ir_loop(code, nullptr)));
  (void)(al_write_file(dp, xav_fmt_ir_loop(data, nullptr)));
  return xav_run_cmd(
    al_list(
      comp,
      "--call",
      "xa-emit-elf-packed",
      "--aln-file-arg",
      cp,
      "--aln-file-arg",
      dp,
      "--args",
      "(0)",
      "--out-elf",
      out
    ),
    "re-encode MIR"
  );
}

/// Verify and re-encode the exact same parsed MIR, rejecting AIR-only dumps or unresolved external symbols.
// effects: (!fs !exec)
[[nodiscard]] std::string xav_elf_bind_form(std::string elf, auto form0, std::string comp, std::string td) {
  const auto ri = al_if(al_is_pair(form0), [&]() { return xav_mir_dump_root_info(al_head(form0)); }, [&]() { return nullptr; });
  if (!(al_is_pair(form0) &&
    al_is_pair(ri) &&
    al_truthy(xav_mir_dump_len_ok_p(ri, form0)) &&
    al_equal(al_nth(int64_t{0}, ri), "x64"))) {
    return "ELF binding requires a nonempty x86-64 MIR dump";
  } else if (xav_list_len(form0) == int64_t{6}) {
    return "rt-air-v1 requires linked-image verification, not packed ELF binding";
  } else if (al_head(xav_elf_packed_layout(elf)) == int64_t{0}) {
    return "unsupported ELF layout (expected closed packed x86-64 ELF)";
  } else if (!(al_is_pair(al_nth(int64_t{4}, form0)))) {
    return "ELF binding requires a nonempty x86-64 MIR dump";
  } else if (!(al_is_null(xav_mir_dump_ev_err(al_nth(int64_t{1}, ri), al_nth(int64_t{4}, form0))))) {
    return al_str(xav_mir_dump_ev_err(al_nth(int64_t{1}, ri), al_nth(int64_t{4}, form0)));
  } else {
    const auto form = al_list(
      al_sym("xa-air-mir-dump"),
      al_nth(int64_t{1}, form0),
      al_nth(int64_t{2}, form0),
      al_nth(int64_t{3}, form0),
      xav_mir_dump_strip_ev_fns(al_nth(int64_t{4}, form0))
    );
    const auto [ok, msg, _af, _mf, _mi] = xav_verify_air_form_rt(form, xav_make_rt_tables_opts(true));
    const auto dead = al_if(al_truthy(ok), [&]() { return xav_elf_dead_code_err(al_nth(int64_t{4}, form)); }, [&]() { return ""; });
    if (!al_truthy(ok)) {
      return msg;
    } else if (!(al_equal(dead, ""))) {
      return dead;
    } else {
      const auto [planned, code, data] = xav_elf_plan(
        al_nth(int64_t{4}, form),
        std::vector<AlVal>{sexp(int64_t{0}, "_start")},
        {}
      );
      if (!al_truthy(planned)) {
        return "MIR is not in the closed packed ELF profile";
      } else {
        const auto out = xav_path_join(td, "elf-bind-expected");
        const auto [encoded, why] = xav_elf_encode(comp, td, code, data, out);
        if (al_truthy(encoded)) {
          return xav_elf_bind_bytes(elf, al_read_file(out));
        } else {
          return why;
        }
      }
    }
  }
}

/// Parse a single dump snapshot and bind it to a single candidate snapshot; I/O or reader errors reject.
// effects: (!fs !exec !try)
[[nodiscard]] std::string xav_elf_bind_files(std::string elf_path, std::string mir_path, std::string comp, std::string td) {
  const auto r = al_try([=]() -> AlVal {
    const auto forms = al_parse_lisp(al_read_file(mir_path));
    if (al_is_pair(forms) && al_is_null(al_tail(forms))) {
      return xav_elf_bind_form(al_read_file(elf_path), al_head(forms), comp, td);
    } else {
      return "expected exactly one MIR dump form";
    }
  });
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    return al_at_c<1>(r);
  } else {
    return al_cat("ELF binding error: ", al_str(al_at_c<1>(r)));
  }
}

