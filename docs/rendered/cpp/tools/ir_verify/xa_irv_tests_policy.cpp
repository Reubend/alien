// [Alien pure view (cpp) | 84 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_mod(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("modulo by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return int64_t{0};
    const int64_t m = x % y;
    return (m != 0 && ((m < 0) != (y < 0))) ? (m + y) : m;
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
template <typename C1, typename C2> inline auto al_append(C1 a, const C2& b) {
  if constexpr (requires { a.insert(a.end(), b.begin(), b.end()); }) a.insert(a.end(), b.begin(), b.end());
  else { (void)b; }
  return a;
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] std::vector<AlVal> xav_fuzz_mk_slots(int64_t span, std::string albl, std::string dlbl, std::vector<AlVal> acc);
[[nodiscard]] std::vector<AlVal> xav_pol_nhr_shrink_pair(std::string nm, std::vector<AlVal> pre);
[[nodiscard]] std::vector<AlVal> xav_pol_nhr_guard_pair(std::string nm, std::vector<AlVal> pre, bool nozx);
[[nodiscard]] std::vector<AlVal> xav_pol_tsv_tc_pro(std::string nm, int64_t ngc, std::vector<AlVal> pro, int64_t off, std::vector<AlVal> insts, std::vector<AlVal> tail);

/// Build a 6-element MIR dump fixture with explicit jump-table metadata `jtbls`.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_jtbl_dump(std::string fname, int64_t ngc, std::vector<AlVal> insts, std::vector<AlVal> jtbls) {
  return std::vector<AlVal>{
    al_sym("xa-air-mir-dump"),
    "v1pol",
    nullptr,
    nullptr,
    al_list(al_list(fname, ngc, int64_t{80}, true, insts, jtbls)),
  };
}

/// Build a 5-element MIR dump fixture (no jump-table metadata).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_dump(std::string fname, int64_t ngc, std::vector<AlVal> insts) {
  return std::vector<AlVal>{
    al_sym("xa-air-mir-dump"),
    "v1pol",
    nullptr,
    nullptr,
    al_list(al_list(fname, ngc, int64_t{80}, true, insts)),
  };
}

/// Pin representative public ACR labels and their argument counts for both MIR backends.
// local
[[nodiscard]] std::vector<std::pair<std::string, int64_t>> xav_pol_acr_public() {
  return sexp(
    al_cons("rt_acr_io_fd_flock", int64_t{2}),
    al_cons("rt_acr_io_fd_fdatasync", int64_t{1}),
    al_cons("rt_acr_io_fd_fsync_dir", int64_t{1}),
    al_cons("rt_acr_udp_send_gso", int64_t{6}),
    al_cons("rt_acr_udp_recv_gro", int64_t{3}),
    al_cons("rt_acr_unix_read_line", int64_t{1}),
    al_cons("rt_acr_recv_deadline", int64_t{1}),
    al_cons("rt_acr_sys_time_ns", int64_t{0}),
    al_cons("rt_acr_sys_wall_seconds", int64_t{0})
  );
}

/// Cover the former wildcard families as well as other internal ACR namespaces.
// local
[[nodiscard]] std::vector<std::string> xav_pol_acr_internal() {
  return sexp(
    "rt_acr_udp_cqe",
    "rt_acr_udp_ring_dispose",
    "rt_acr_udp_reclaim",
    "rt_acr_udp_gro_split",
    "rt_acr_io_fake",
    "rt_acr_unix_fake",
    "rt_acr_zc_cqe",
    "rt_acr_upb_recycle_locked",
    "rt_acr_dio_flock_wait",
    "rt_acr_epoll_wait_fd"
  );
}

/// Initialize the fixture's declared argument registers. The direct table assertion below pins arity.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_acr_args(std::vector<int64_t> regs, int64_t n, std::vector<AlVal> acc) {
  if (n == int64_t{0}) {
    return al_reverse(acc);
  } else {
    return xav_pol_acr_args(
      al_tail(regs),
      al_fx_sub(n, int64_t{1}),
      al_cons(al_list(int64_t{4}, al_head(regs), int64_t{0}), acc)
    );
  }
}

/// Build a framed x86-64 call fixture after a call that clobbers the argument registers.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_acr_call(std::string tgt, int64_t arity) {
  return xav_pol_dump(
    "xfn_acr_policy",
    int64_t{0},
    al_append(sexp(
      sexp(int64_t{0}, "xfn_acr_policy"),
      sexp(int64_t{18}, int64_t{5}),
      sexp(int64_t{1}, int64_t{5}, int64_t{4}),
      sexp(int64_t{20}, int64_t{0}),
      sexp(int64_t{9}, "rt_acr_self")
    ), al_append(xav_pol_acr_args(
      sexp(int64_t{7}, int64_t{6}, int64_t{2}, int64_t{1}, int64_t{8}, int64_t{9}),
      arity,
      {}
    ), al_list(
      al_list(int64_t{9}, tgt),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )))
  );
}

/// Check public call admission and assert the arity table separately.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_acr_pos(std::vector<std::pair<std::string, int64_t>> specs, std::vector<AlVal> acc) {
  if (al_list_empty(specs)) {
    return acc;
  } else {
    const auto spec = al_head(specs);
    const auto tgt = al_head(spec);
    const auto arity = al_tail(spec);
    if (!(xav_amir_rt_arity_acr(tgt) == arity)) {
      throw std::runtime_error(al_str(al_cat("wrong public ACR arity: ", tgt)));
    } else {
      return xav_pol_acr_pos(
        al_tail(specs),
        al_cons(al_list(al_cat("acr-public-", tgt), nullptr, xav_pol_acr_call(tgt, arity)), acc)
      );
    }
  }
}

/// Reject every internal callee at the target policy, not due to malformed instructions.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_acr_neg(std::vector<std::string> targets, std::vector<AlVal> acc) {
  if (al_list_empty(targets)) {
    return acc;
  } else {
    const auto tgt = al_head(targets);
    return xav_pol_acr_neg(
      al_tail(targets),
      al_cons(al_list(
        al_cat("acr-internal-", tgt),
        nullptr,
        xav_pol_acr_call(tgt, int64_t{6}),
        al_cat("non-user-callable runtime routine: ", tgt)
      ), acc)
    );
  }
}

/// Positive Phase V1 policy fixtures: every case MUST pass Tier A (and those marked strict MUST pass Tier B too).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_cases() {
  return std::vector<AlVal>{
    al_list(
      "v1-pos-jtbl-cmp-jae",
      true,
      xav_pol_jtbl_dump(
        "xfn_v1p1",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1p1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{10}, int64_t{0}, int64_t{2}),
          al_list(int64_t{5}, "ae", "xjtd_v1p1"),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v1p1"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v1p1"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v1p1"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v1p1", "xjta_v1p1", "xjtd_v1p1"))
      )
    ),
    al_list(
      "v1-pos-jtbl-and-mask",
      true,
      xav_pol_jtbl_dump(
        "xfn_v1p2",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1p2"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{31}, int64_t{0}, int64_t{3}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v1p2"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v1p2"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v1p2"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v1p2", "xjta_v1p2", "xjtd_v1p2", "xjtd_v1p2", "xjtd_v1p2"))
      )
    ),
    al_list(
      "v1-pos-jtbl-shr-63",
      true,
      xav_pol_jtbl_dump(
        "xfn_v1p3",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1p3"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{35}, int64_t{0}, int64_t{63}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v1p3"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v1p3"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v1p3"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v1p3", "xjta_v1p3", "xjtd_v1p3"))
      )
    ),
    al_list(
      "v1-pos-staged-vec-window",
      true,
      xav_pol_dump(
        "xfn_v1p4",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1p4"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-24}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{2}),
          al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-24}),
          al_list(int64_t{9}, "rt_b_vec"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "v1-pos-strict-pure-clo",
      true,
      xav_pol_dump(
        "xfn_v1p5",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1p5"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{15}, int64_t{0}, "rt_clo_car"),
          al_list(int64_t{11}, int64_t{0}, int64_t{4}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "v1-pos-tierA-ffi",
      nullptr,
      xav_pol_dump(
        "xfn_v1p6",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1p6"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{0}),
          al_list(int64_t{4}, int64_t{6}, int64_t{0}),
          al_list(int64_t{9}, "rt_ffi_read_u8"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "v1-pos-strict-u64-helpers",
      true,
      xav_pol_dump(
        "xfn_v1p7",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1p7"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{9}, "rt_w1d_val_to_low_u64"),
          al_list(int64_t{1}, int64_t{7}, int64_t{0}),
          al_list(int64_t{9}, "rt_w1d_u64_to_val"),
          al_list(int64_t{15}, int64_t{0}, "rt_clo_u64_add"),
          al_list(int64_t{11}, int64_t{0}, int64_t{4}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
  };
}

/// Jump-table fixture (Opus R107): `pre` leaves the index in rax, then `cmp r11, 2; jae` bounds r11 and the table load
/// indexes with rax. The x86-64 peephole leaves this shape after forwarding a spilled switch scrutinee into
/// `mov rax, r11` (mat_hyper -O2): rax is bounded only while it is a same-block copy of r11.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_jtbl_copy_dump(std::string p, std::vector<AlVal> pre) {
  const auto f = al_cat("xfn_", p);
  const auto jt = al_cat("xjtbl_", p);
  const auto ja = al_cat("xjta_", p);
  const auto jd = al_cat("xjtd_", p);
  return xav_pol_jtbl_dump(
    f,
    int64_t{0},
    al_append(al_list(
      al_list(int64_t{0}, f),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0})
    ), al_append(pre, al_list(
      al_list(int64_t{10}, int64_t{11}, int64_t{2}),
      al_list(int64_t{5}, "ae", jd),
      al_list(int64_t{15}, int64_t{11}, jt),
      al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, ja),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, jd),
      al_list(int64_t{4}, int64_t{0}, int64_t{15}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ))),
    std::vector<AlVal>{al_list(jt, ja, jd)}
  );
}

/// Jump-table index copies (Opus R107): the bound of a compared register also covers its same-block copy.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_jtbl_copy_cases() {
  return std::vector<AlVal>{
    al_list(
      "v1-pos-jtbl-copy-of-compared",
      true,
      xav_pol_jtbl_copy_dump(
        "v1cp1",
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{11}, int64_t{0}),
          al_list(int64_t{36}, int64_t{11}, int64_t{3}),
          al_list(int64_t{1}, int64_t{0}, int64_t{11}),
        }
      )
    ),
    al_list(
      "v1-pos-jtbl-compared-is-copy",
      true,
      xav_pol_jtbl_copy_dump(
        "v1cp2",
        std::vector<AlVal>{
          al_list(int64_t{36}, int64_t{0}, int64_t{3}),
          al_list(int64_t{1}, int64_t{11}, int64_t{0}),
        }
      )
    ),
  };
}

/// Negative Phase V1.1 jump-table bounds fixtures: `(name strict-only-p dump expected-substr)`.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_jtbl_cases() {
  return std::vector<AlVal>{
    al_list(
      "v1-neg-jtbl-copy-index-rewritten",
      nullptr,
      xav_pol_jtbl_copy_dump(
        "v1cn1",
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{11}, int64_t{0}),
          al_list(int64_t{36}, int64_t{11}, int64_t{3}),
          al_list(int64_t{1}, int64_t{0}, int64_t{11}),
          al_list(int64_t{36}, int64_t{0}, int64_t{1}),
        }
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "v1-neg-jtbl-copy-source-rewritten",
      nullptr,
      xav_pol_jtbl_copy_dump(
        "v1cn2",
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{11}, int64_t{0}),
          al_list(int64_t{36}, int64_t{11}, int64_t{3}),
          al_list(int64_t{1}, int64_t{0}, int64_t{11}),
          al_list(int64_t{11}, int64_t{11}, int64_t{1}),
        }
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "v1-neg-jtbl-copy-before-join",
      nullptr,
      xav_pol_jtbl_copy_dump(
        "v1cn3",
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{11}, int64_t{0}),
          al_list(int64_t{36}, int64_t{11}, int64_t{3}),
          al_list(int64_t{10}, int64_t{0}, int64_t{0}),
          al_list(int64_t{5}, "ne", int64_t{7201}),
          al_list(int64_t{1}, int64_t{0}, int64_t{11}),
          al_list(int64_t{0}, int64_t{7201}),
        }
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "v1-neg-jtbl-test-ri",
      nullptr,
      xav_pol_jtbl_dump(
        "xfn_v1n1",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{13}, int64_t{0}, int64_t{1}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v1n1"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v1n1"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v1n1"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v1n1", "xjta_v1n1", "xjtd_v1n1"))
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "v1-neg-jtbl-sar-ri",
      nullptr,
      xav_pol_jtbl_dump(
        "xfn_v1n2",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n2"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{36}, int64_t{0}, int64_t{63}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v1n2"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v1n2"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v1n2"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v1n2", "xjta_v1n2", "xjtd_v1n2"))
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "v1-neg-jtbl-signed-jge",
      nullptr,
      xav_pol_jtbl_dump(
        "xfn_v1n3",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n3"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{10}, int64_t{0}, int64_t{2}),
          al_list(int64_t{5}, "ge", "xjtd_v1n3"),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v1n3"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v1n3"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v1n3"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v1n3", "xjta_v1n3", "xjtd_v1n3"))
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "v1-neg-jtbl-oob-span",
      nullptr,
      xav_pol_jtbl_dump(
        "xfn_v1n4",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n4"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{10}, int64_t{0}, int64_t{3}),
          al_list(int64_t{5}, "ae", "xjtd_v1n4"),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v1n4"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v1n4"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v1n4"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v1n4", "xjta_v1n4", "xjtd_v1n4"))
      ),
      "exceeds table span 2"
    ),
    al_list(
      "v1-neg-jtbl-nonadj-cmp",
      nullptr,
      xav_pol_jtbl_dump(
        "xfn_v1n5",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n5"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{10}, int64_t{0}, int64_t{2}),
          al_list(int64_t{1}, int64_t{0}, int64_t{3}),
          al_list(int64_t{5}, "ae", "xjtd_v1n5"),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v1n5"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v1n5"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v1n5"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v1n5", "xjta_v1n5", "xjtd_v1n5"))
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "v1-neg-jtbl-and-too-wide",
      nullptr,
      xav_pol_jtbl_dump(
        "xfn_v1n6",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n6"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{31}, int64_t{0}, int64_t{3}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v1n6"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v1n6"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v1n6"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v1n6", "xjta_v1n6", "xjtd_v1n6"))
      ),
      "exceeds table span 2"
    ),
    al_list(
      "v1-neg-jtbl-nometa-failclosed",
      nullptr,
      xav_pol_dump(
        "xfn_v1n7",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n7"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{0}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v1n7"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v1n7"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "missing jump-table metadata"
    ),
  };
}

/// Negative Phase V1.2 call.rt allowlist, --strict-unpriv, and argument provenance fixtures.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_call_cases() {
  return std::vector<AlVal>{
    al_list(
      "v1-neg-call-rt-pal-mprotect",
      nullptr,
      xav_pol_dump(
        "xfn_v1n8",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n8"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{0}),
          al_list(int64_t{4}, int64_t{6}, int64_t{4096}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{9}, "rt_pal_mprotect"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "non-user-callable runtime routine: rt_pal_mprotect"
    ),
    al_list(
      "v1-neg-call-rt-gc-run",
      nullptr,
      xav_pol_dump(
        "xfn_v1n9",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n9"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{9}, "rt_gc_run"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "non-user-callable runtime routine: rt_gc_run"
    ),
    al_list(
      "v1-neg-call-rt-acr-reactor",
      nullptr,
      xav_pol_dump(
        "xfn_v1n10",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n10"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{9}, "rt_acr_reactor_poll"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "non-user-callable runtime routine: rt_acr_reactor_poll"
    ),
    al_list(
      "v1-neg-strict-ffi",
      true,
      xav_pol_dump(
        "xfn_v1n11",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n11"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{0}),
          al_list(int64_t{4}, int64_t{6}, int64_t{0}),
          al_list(int64_t{9}, "rt_ffi_read_u8"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden effectful runtime routine under --strict-unpriv: rt_ffi_read_u8"
    ),
    al_list(
      "v1-neg-strict-write-file",
      true,
      xav_pol_dump(
        "xfn_v1n12",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n12"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_write_file"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden effectful runtime routine under --strict-unpriv: rt_b_write_file"
    ),
    al_list(
      "v1-neg-strict-clo-write-file",
      true,
      xav_pol_dump(
        "xfn_v1n13",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n13"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{15}, int64_t{0}, "rt_clo_write_file"),
          al_list(int64_t{11}, int64_t{0}, int64_t{4}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden lea-rip of effectful builtin closure under --strict-unpriv: rt_clo_write_file"
    ),
    al_list(
      "v1-neg-prov-tc-to-cons",
      nullptr,
      xav_pol_dump(
        "xfn_v1n14",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n14"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{70}, int64_t{7}, int64_t{0}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "thread-context pointer passed in rdi to rt_b_cons"
    ),
    al_list(
      "v1-neg-prov-frame-to-cons",
      nullptr,
      xav_pol_dump(
        "xfn_v1n15",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n15"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "frame pointer passed in rdi to rt_b_cons"
    ),
    al_list(
      "v1-neg-prov-staged-overrun",
      nullptr,
      xav_pol_dump(
        "xfn_v1n16",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n16"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{2}),
          al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{9}, "rt_b_vec"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "overlaps protected frame header for rt_b_vec"
    ),
    al_list(
      "v1-neg-prov-tc-callr",
      nullptr,
      xav_pol_dump(
        "xfn_v1n17",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n17"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{70}, int64_t{11}, int64_t{0}),
          al_list(int64_t{59}, int64_t{11}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden indirect transfer to thread-context pointer in r11"
    ),
    al_list(
      "v1-neg-prov-frame-callr",
      nullptr,
      xav_pol_dump(
        "xfn_v1n17b",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n17b"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{59}, int64_t{11}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden indirect transfer to frame pointer in r11"
    ),
    al_list(
      "v1-neg-prov-llbl-r10-callclo",
      nullptr,
      xav_pol_dump(
        "xfn_v1n18",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n18"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{0}),
          al_list(int64_t{4}, int64_t{2}, int64_t{0}),
          al_list(int64_t{15}, int64_t{10}, int64_t{12}),
          al_list(int64_t{9}, "rt_call_clo"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{12}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "local code label passed in r10 to rt_call_clo"
    ),
    al_list(
      "v1-neg-prov-staged-unbounded-cnt",
      nullptr,
      xav_pol_dump(
        "xfn_v1n19",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n19"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{2147483647}),
          al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{9}, "rt_b_vec"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "has no proven upper bound for rt_b_vec"
    ),
    al_list(
      "v1-neg-prov-staged-forged-base",
      nullptr,
      xav_pol_dump(
        "xfn_v1n20",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n20"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{4}),
          al_list(int64_t{4}, int64_t{6}, int64_t{4096}),
          al_list(int64_t{9}, "rt_b_vec"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "is not a counted frame pointer for rt_b_vec"
    ),
    al_list(
      "v1-neg-call-rt-arena-unwind",
      nullptr,
      xav_pol_dump(
        "xfn_v1n21",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n21"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{1}, int64_t{7}, int64_t{5}),
          al_list(int64_t{70}, int64_t{6}, int64_t{0}),
          al_list(int64_t{9}, "rt_arena_unwind_to"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden standalone call to rt_arena_unwind_to"
    ),
    al_list(
      "v1-neg-strict-par-run",
      true,
      xav_pol_dump(
        "xfn_v1n22",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n22"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_par_run"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden effectful runtime routine under --strict-unpriv: rt_b_par_run"
    ),
    al_list(
      "v1-neg-strict-cross-unit",
      true,
      xav_pol_dump(
        "xfn_v1n23",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n23"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{9}, "std_xfn:print_line"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden cross-unit call/jump under --strict-unpriv: std_xfn:print_line"
    ),
    al_list(
      "v1-neg-strict-cross-unit-quad",
      true,
      xav_pol_dump(
        "xfn_v1n24",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n24"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{47}, "xfn_other_unit"),
        }
      ),
      "quad-label data word names a non-entry code label or forbidden runtime label: xfn_other_unit"
    ),
    al_list(
      "v1-neg-ubnd-post-call",
      nullptr,
      xav_pol_jtbl_dump(
        "xfn_v1n25",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n25"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_car"),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v1n25"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v1n25"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v1n25"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v1n25", "xjta_v1n25", "xjtd_v1n25"))
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "v1-neg-escape-xchg-rbp",
      nullptr,
      xav_pol_dump(
        "xfn_v1n26",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v1n26"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{73}, int64_t{7}, int64_t{0}, int64_t{5}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "frame-derived address escapes through a memory store"
    ),
  };
}

/// Unit checks for 19-lane bit-packed rslots (slots 18, 19, 37, 38, 39, unknown tag overflow, ov-merge)
/// and standalone `xav-amir-step-inst` call ubnd clearing.
// local
[[nodiscard]] std::tuple<AlVal, AlVal> xav_run_rslots_ubnd_unit_tests(std::vector<AlVal> rt_a) {
  const auto a18 = xav_rs_put(int64_t{0}, int64_t{-160}, al_sym("alloc"));
  const auto a19 = xav_rs_put(int64_t{0}, int64_t{-168}, al_sym("alloc"));
  const auto f19 = xav_rs_put(int64_t{0}, int64_t{-168}, al_sym("fx"));
  const auto a37 = xav_rs_put(int64_t{0}, int64_t{-312}, al_sym("alloc"));
  const auto a38 = xav_rs_put(int64_t{0}, int64_t{-320}, al_sym("alloc"));
  const auto a39 = xav_rs_put(int64_t{0}, int64_t{-328}, al_sym("alloc"));
  const auto f39 = xav_rs_put(int64_t{0}, int64_t{-328}, al_sym("fx"));
  const auto c0 = xav_rs_put(int64_t{0}, int64_t{-16}, al_sym("custom"));
  const auto c39 = xav_rs_put(int64_t{0}, int64_t{-328}, al_sym("custom"));
  const auto d0 = xav_rs_put(int64_t{0}, int64_t{-16}, al_sym("adr"));
  const auto d19 = xav_rs_put(int64_t{0}, int64_t{-168}, al_sym("adr"));
  const auto d39 = xav_rs_put(int64_t{0}, int64_t{-328}, al_sym("adr"));
  const auto cl0 = xav_rs_put(int64_t{0}, int64_t{-16}, al_sym("clob"));
  const auto cl19 = xav_rs_put(int64_t{0}, int64_t{-168}, al_sym("clob"));
  const auto n0 = xav_rs_put(int64_t{0}, int64_t{-16}, al_sym("nfx-nil"));
  const auto n19 = xav_rs_put(int64_t{0}, int64_t{-168}, al_sym("nfx-nil"));
  const auto n39 = xav_rs_put(int64_t{0}, int64_t{-328}, al_sym("nfx-nil"));
  const auto t0 = xav_rs_put(int64_t{0}, int64_t{-16}, true);
  const auto t19 = xav_rs_put(int64_t{0}, int64_t{-168}, true);
  const auto st_pre = xav_amir_mk_st(
    int64_t{-16},
    int64_t{0},
    int64_t{3},
    int64_t{4096},
    int64_t{0},
    int64_t{1515543125},
    int64_t{0},
    nullptr,
    int64_t{0},
    int64_t{0},
    AlMap{},
    al_put(AlMap{}, int64_t{0}, int64_t{2}),
    int64_t{1},
    int64_t{0}
  );
  const auto [okc, st_post, _errc] = xav_amir_step_inst(
    al_list(int64_t{9}, "rt_b_car"),
    nullptr,
    int64_t{1515543125},
    int64_t{0},
    int64_t{0},
    st_pre,
    "u_call",
    int64_t{0},
    int64_t{0},
    nullptr,
    AlMap{},
    rt_a,
    AlMap{},
    int64_t{0}
  );
  if (!(al_eq(xav_rs_get(xav_rslots_merge(a18, int64_t{0}), int64_t{-160}), true) &&
    al_eq(xav_rs_get(xav_rslots_merge(a19, int64_t{0}), int64_t{-168}), true) &&
    al_eq(xav_rs_get(xav_rslots_merge(a19, f19), int64_t{-168}), true) &&
    al_eq(xav_rs_get(xav_rslots_merge(a19, a19), int64_t{-168}), al_sym("alloc")) &&
    al_eq(xav_rs_get(xav_rslots_merge(a37, int64_t{0}), int64_t{-312}), true) &&
    al_eq(xav_rs_get(xav_rslots_merge(a38, int64_t{0}), int64_t{-320}), true) &&
    al_eq(xav_rs_get(xav_rslots_merge(a39, int64_t{0}), int64_t{-328}), true) &&
    al_eq(xav_rs_get(xav_rslots_merge(a39, f39), int64_t{-328}), true) &&
    al_eq(xav_rs_get(xav_rslots_merge(a39, a39), int64_t{-328}), al_sym("alloc")))) {
    return std::make_tuple(nullptr, "rslots unit failed: slot 18/19/39 'alloc merge mismatch");
  } else if (!(al_is_int(d0) &&
    al_is_int(n0) &&
    al_is_int(cl0) &&
    al_eq(xav_rs_get(d0, int64_t{-16}), al_sym("adr")) &&
    al_eq(xav_rs_get(n0, int64_t{-16}), al_sym("nfx-nil")) &&
    al_eq(xav_rs_get(xav_rslots_merge(d0, t0), int64_t{-16}), al_sym("adr")) &&
    al_eq(xav_rs_get(xav_rslots_merge(d19, t19), int64_t{-168}), al_sym("adr")) &&
    al_eq(xav_rs_get(xav_rslots_merge(d0, cl0), int64_t{-16}), al_sym("clob")) &&
    al_eq(xav_rs_get(xav_rslots_merge(cl19, d19), int64_t{-168}), al_sym("clob")) &&
    al_eq(xav_rs_get(xav_rslots_merge(a19, d19), int64_t{-168}), al_sym("adr")) &&
    al_eq(xav_rs_get(xav_rslots_merge(d39, f39), int64_t{-328}), al_sym("adr")) &&
    al_eq(xav_rs_get(xav_rslots_merge(n0, int64_t{0}), int64_t{-16}), al_sym("nfx-nil")) &&
    al_eq(xav_rs_get(xav_rslots_merge(n19, f19), int64_t{-168}), al_sym("nfx-nil")) &&
    al_eq(xav_rs_get(xav_rslots_merge(n39, f39), int64_t{-328}), al_sym("nfx-nil")) &&
    al_truthy(xav_amir_rslots_has_gc_p(d0, true, true, int64_t{1})) &&
    al_truthy(xav_amir_rslots_has_gc_p(cl0, true, true, int64_t{1})) &&
    (!(al_truthy(xav_amir_rslots_has_gc_p(n0, true, true, int64_t{1})))))) {
    return std::make_tuple(nullptr, "rslots unit failed: packed 'clob/'adr/'nfx-nil lattice or GC-slot check mismatch");
  } else if (!(al_eq(xav_rs_get(c0, int64_t{-16}), al_sym("custom")) &&
    al_truthy(xav_amir_rslots_has_gc_p(c0, true, true, int64_t{1})) &&
    al_is_null(xav_rs_get(xav_rslots_merge(f39, c39), int64_t{-328})) &&
    al_is_null(xav_rs_get(xav_rslots_drop_fx(f19), int64_t{-168})))) {
    return std::make_tuple(nullptr, "rslots unit failed: unknown tag overflow or drop-fx mismatch");
  } else if (!(al_truthy(okc) &&
    (al_at_c<12>(st_post) == int64_t{0}) &&
    (al_len(al_at_c<11>(st_post)) == int64_t{0}))) {
    return std::make_tuple(nullptr, "ubnd unit failed: standalone xav-amir-step-inst did not clear rax ubnd on call");
  } else {
    return std::make_tuple(true, nullptr);
  }
}

/// Run all positive Phase V1 policy checks against Tier A and (where marked) Tier B tables.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_run_pol_pos_loop(std::vector<AlVal> cases, std::vector<AlVal> rt_a, std::vector<AlVal> rt_b, int64_t cnt) {
  if (al_list_empty(cases)) {
    return std::make_tuple(true, cnt, nullptr);
  } else {
    const auto c = al_head(cases);
    const auto nm = al_nth(int64_t{0}, c);
    const auto also_b = al_nth(int64_t{1}, c);
    const auto dump = al_nth(int64_t{2}, c);
    const auto [ok1, m1, _a1, _f1, _i1] = xav_verify_air_form_rt(dump, rt_a);
    if (al_is_null(ok1)) {
      return std::make_tuple(nullptr, cnt, al_cat("V1 policy positive failed (Tier A): ", nm, " -> ", m1));
    } else if (al_truthy(also_b)) {
      const auto [ok2, m2, _a2, _f2, _i2] = xav_verify_air_form_rt(dump, rt_b);
      if (al_is_null(ok2)) {
        return std::make_tuple(nullptr, cnt, al_cat("V1 policy positive failed (Tier B): ", nm, " -> ", m2));
      } else {
        return xav_run_pol_pos_loop(al_tail(cases), rt_a, rt_b, al_fx_add(cnt, int64_t{1}));
      }
    } else {
      return xav_run_pol_pos_loop(al_tail(cases), rt_a, rt_b, al_fx_add(cnt, int64_t{1}));
    }
  }
}

/// Run all negative Phase V1 policy checks, verifying every PoC fails with its pinned diagnostic substring.
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xav_run_pol_neg_loop(std::vector<AlVal> cases, std::vector<AlVal> rt_a, std::vector<AlVal> rt_b, int64_t cnt) {
  if (al_list_empty(cases)) {
    return std::make_tuple(true, cnt, nullptr);
  } else {
    const auto c = al_head(cases);
    const auto nm = al_nth(int64_t{0}, c);
    const auto strict_only = al_nth(int64_t{1}, c);
    const auto dump = al_nth(int64_t{2}, c);
    const auto want = al_nth(int64_t{3}, c);
    const auto tbls = (al_truthy(strict_only) ? rt_b : rt_a);
    const auto [ok, msg, _a, _f, _i] = xav_verify_air_form_rt(dump, tbls);
    if (al_truthy(ok)) {
      return std::make_tuple(nullptr, cnt, al_cat("V1 policy negative unexpectedly passed: ", nm));
    } else if (!(al_truthy(xav_str_contains_p(msg, want)))) {
      return std::make_tuple(nullptr, cnt, al_cat("V1 policy negative wrong reason: ", nm, " (want \"", want, "\", got \"", msg, "\")"));
    } else {
      return xav_run_pol_neg_loop(al_tail(cases), rt_a, rt_b, al_fx_add(cnt, int64_t{1}));
    }
  }
}

/// Build a multi-function MIR dump fixture from an explicit list of function entries.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_fns_dump(std::vector<AlVal> fents) {
  return std::vector<AlVal>{al_sym("xa-air-mir-dump"), "v1pol", nullptr, nullptr, fents};
}

/// Positive V2 hardening regression fixtures (must pass both Tier A and Tier B --strict-unpriv).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_v2_cases() {
  return std::vector<AlVal>{
    al_list(
      "v2-pos-setcc-movzx-clears-llbl",
      true,
      xav_pol_dump(
        "xfn_v2p7",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2p7"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{15}, int64_t{11}, "xstr_v2p7"),
          al_list(int64_t{10}, int64_t{7}, int64_t{7}),
          al_list(int64_t{140}, "e", int64_t{11}),
          al_list(int64_t{141}, int64_t{11}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "v2-pos-f64-to-str-raw-dead-rdi",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v2p8a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2p8a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{9}, "xfn_v2p8b"),
              al_list(int64_t{9}, "rt_f64_to_str_raw"),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v2p8b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2p8b"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "v2-pos-multi-jtbl-rebounded",
      true,
      xav_pol_jtbl_dump(
        "xfn_v2p9",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2p9"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{31}, int64_t{0}, int64_t{3}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v2p9a"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v2p9a"),
          al_list(int64_t{10}, int64_t{0}, int64_t{2}),
          al_list(int64_t{5}, "ae", "xjtd_v2p9b"),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v2p9b"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v2p9b"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v2p9b"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(
          sexp("xjtbl_v2p9a", "xjta_v2p9a", "xjta_v2p9a", "xjtd_v2p9b", "xjtd_v2p9b"),
          sexp("xjtbl_v2p9b", "xjta_v2p9b", "xjtd_v2p9b")
        )
      )
    ),
    al_list(
      "v2-pos-mv2-caller-reads-rdx",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v2p10a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2p10a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{9}, "xfn_v2p10b"),
              al_list(int64_t{1}, int64_t{0}, int64_t{2}),
              al_list(int64_t{150}, int64_t{224}, int64_t{0}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v2p10b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2p10b"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{8}),
              al_list(int64_t{4}, int64_t{2}, int64_t{16}),
              al_list(int64_t{4}, int64_t{11}, int64_t{2}),
              al_list(int64_t{71}, int64_t{216}, int64_t{11}),
              al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{16}),
              al_list(int64_t{71}, int64_t{224}, int64_t{11}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
  };
}

/// Negative V2 jump-table & bounds hardening regressions.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_v2_jtbl_cases() {
  return std::vector<AlVal>{
    al_list(
      "v2-neg-jtbl-clobber-ror64",
      nullptr,
      xav_pol_jtbl_dump(
        "xfn_v2n1",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{10}, int64_t{0}, int64_t{2}),
          al_list(int64_t{5}, "ae", "xjtd_v2n1"),
          al_list(int64_t{183}, int64_t{0}, int64_t{1}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v2n1"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v2n1"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v2n1"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v2n1", "xjta_v2n1", "xjtd_v2n1"))
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "v2-neg-jtbl-clobber-movsx",
      nullptr,
      xav_pol_jtbl_dump(
        "xfn_v2n2",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n2"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{31}, int64_t{0}, int64_t{1}),
          al_list(int64_t{145}, int64_t{8}, int64_t{0}, int64_t{0}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v2n2"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v2n2"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v2n2"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v2n2", "xjta_v2n2", "xjtd_v2n2"))
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "v2-neg-jtbl-cmp-rr",
      nullptr,
      xav_pol_jtbl_dump(
        "xfn_v2n3",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n3"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{1}, int64_t{2}),
          al_list(int64_t{22}, int64_t{0}, int64_t{1}),
          al_list(int64_t{5}, "ae", "xjtd_v2n3"),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v2n3"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v2n3"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v2n3"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v2n3", "xjta_v2n3", "xjtd_v2n3"))
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "v2-neg-jtbl-neg-cmp-imm",
      nullptr,
      xav_pol_jtbl_dump(
        "xfn_v2n4",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n4"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{10}, int64_t{0}, int64_t{-1}),
          al_list(int64_t{5}, "ae", "xjtd_v2n4"),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v2n4"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v2n4"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v2n4"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v2n4", "xjta_v2n4", "xjtd_v2n4"))
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "v2-neg-jtbl-loop-widen",
      nullptr,
      xav_pol_jtbl_dump(
        "xfn_v2n5",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n5"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{0}),
          al_list(int64_t{0}, int64_t{10}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v2n5"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v2n5"),
          al_list(int64_t{11}, int64_t{0}, int64_t{1}),
          al_list(int64_t{7}, int64_t{10}),
          al_list(int64_t{0}, "xjtd_v2n5"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_v2n5", "xjta_v2n5", "xjtd_v2n5"))
      ),
      "not proven in [0, 2)"
    ),
    al_list(
      "v2-neg-jtbl-multi-stale",
      nullptr,
      xav_pol_jtbl_dump(
        "xfn_v2n6",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n6"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{31}, int64_t{0}, int64_t{3}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v2n6a"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v2n6a"),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v2n6b"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_v2n6b"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_v2n6b"),
          al_list(int64_t{4}, int64_t{0}, int64_t{15}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        sexp(
          sexp("xjtbl_v2n6a", "xjta_v2n6a", "xjta_v2n6a", "xjtd_v2n6b", "xjtd_v2n6b"),
          sexp("xjtbl_v2n6b", "xjta_v2n6b", "xjtd_v2n6b")
        )
      ),
      "exceeds table span 2"
    ),
    al_list(
      "v2-neg-jtbl-oob-load-no-jmp",
      nullptr,
      xav_pol_dump(
        "xfn_v2n7",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n7"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_v2n7"),
          al_list(int64_t{44}, int64_t{0}, int64_t{11}, int64_t{7}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "missing jump-table metadata"
    ),
    al_list(
      "v2-neg-jtbl-quad-label",
      nullptr,
      xav_pol_dump(
        "xfn_v2n8",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n8"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{47}, "xjtbl_v2n8"),
        }
      ),
      "quad-label data word names a non-entry code label or forbidden runtime label"
    ),
    al_list(
      "v2-neg-float-imm-mov",
      nullptr,
      xav_pol_dump(
        "xfn_v2n9",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n9"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, 1.5),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "invalid mov-ri operand/imm64"
    ),
  };
}

/// Negative V2 Tier A/B allowlist, staged-array, NHR unwind, and inter-procedural provenance regressions.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_v2_policy_cases() {
  return std::vector<AlVal>{
    al_list(
      "v2-neg-strict-syscall",
      true,
      xav_pol_dump(
        "xfn_v2n10",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n10"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{39}),
          al_list(int64_t{53}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden raw syscall under --strict-unpriv"
    ),
    al_list(
      "v2-neg-strict-cross-xclo-lrip",
      true,
      xav_pol_dump(
        "xfn_v2n11",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n11"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{15}, int64_t{0}, "std_xclo:write_file"),
          al_list(int64_t{11}, int64_t{0}, int64_t{4}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden cross-unit lea-rip under --strict-unpriv: std_xclo:write_file"
    ),
    al_list(
      "v2-neg-strict-bare-xclo-lrip",
      true,
      xav_pol_dump(
        "xfn_v2n12",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n12"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{15}, int64_t{0}, "xclo:write_file"),
          al_list(int64_t{11}, int64_t{0}, int64_t{4}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden cross-unit lea-rip under --strict-unpriv: xclo:write_file"
    ),
    al_list(
      "v2-neg-strict-cross-xclo-quad",
      true,
      xav_pol_dump(
        "xfn_v2n13",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n13"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{47}, "std_xclo:write_file"),
        }
      ),
      "quad-label data word names a non-entry code label or forbidden runtime label: std_xclo:write_file"
    ),
    al_list(
      "v2-neg-strict-cross-rrip",
      true,
      xav_pol_dump(
        "xfn_v2n14",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n14"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{16}, int64_t{0}, "std_xq_1"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden cross-unit mov-rrip under --strict-unpriv: std_xq_1"
    ),
    al_list(
      "v2-neg-tierA-sha256-shani",
      nullptr,
      xav_pol_dump(
        "xfn_v2n15",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n15"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{4096}),
          al_list(int64_t{4}, int64_t{6}, int64_t{8192}),
          al_list(int64_t{4}, int64_t{2}, int64_t{1}),
          al_list(int64_t{9}, "rt_sha256_blocks_shani"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "non-user-callable runtime routine: rt_sha256_blocks_shani"
    ),
    al_list(
      "v2-neg-tierA-acr-tcp-read-core",
      nullptr,
      xav_pol_dump(
        "xfn_v2n16",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n16"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{4096}),
          al_list(int64_t{9}, "rt_acr_tcp_read_core"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "non-user-callable runtime routine: rt_acr_tcp_read_core"
    ),
    al_list(
      "v2-neg-tierA-ffi-memcpy-raw",
      nullptr,
      xav_pol_dump(
        "xfn_v2n17",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n17"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{4096}),
          al_list(int64_t{4}, int64_t{6}, int64_t{8192}),
          al_list(int64_t{4}, int64_t{2}, int64_t{8}),
          al_list(int64_t{9}, "rt_ffi_memcpy_raw"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "non-user-callable runtime routine: rt_ffi_memcpy_raw"
    ),
    al_list(
      "v2-neg-rt-b-error-staged",
      nullptr,
      xav_pol_dump(
        "xfn_v2n18",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n18"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{999999}),
          al_list(int64_t{70}, int64_t{6}, int64_t{0}),
          al_list(int64_t{9}, "rt_b_error"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "is not a counted frame pointer for rt_b_error"
    ),
    al_list(
      "v2-neg-staged-below-rsp",
      nullptr,
      xav_pol_dump(
        "xfn_v2n19",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n19"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1000}),
          al_list(int64_t{4}, int64_t{7}, int64_t{100}),
          al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-8000}),
          al_list(int64_t{9}, "rt_b_fx_sub_v"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "below allocated stack rsp for rt_b_fx_sub_v"
    ),
    al_list(
      "v2-neg-staged-raw-slot",
      nullptr,
      xav_pol_dump(
        "xfn_v2n20",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n20"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{4}, int64_t{0}, int64_t{1}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{1}),
          al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{9}, "rt_b_fx_sub_v"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "contains raw/uninit slot for rt_b_fx_sub_v"
    ),
    al_list(
      "v2-neg-staged-zero-cnt-frame",
      nullptr,
      xav_pol_dump(
        "xfn_v2n21",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n21"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{0}),
          al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{8}),
          al_list(int64_t{9}, "rt_b_vec"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "frame pointer passed in rsi to rt_b_vec"
    ),
    al_list(
      "v2-neg-nhr-catch-ret-r12",
      nullptr,
      xav_pol_dump(
        "xfn_v2n22",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n22"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1515870755}),
          al_list(int64_t{12}, int64_t{4}, int64_t{32}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
          al_list(int64_t{4}, int64_t{12}, int64_t{4096}),
          al_list(int64_t{4}, int64_t{13}, int64_t{8192}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{70}, int64_t{9}, int64_t{208}),
          al_list(int64_t{10}, int64_t{9}, int64_t{0}),
          al_list(int64_t{5}, "e", "rt_unwind_return"),
          al_list(int64_t{4}, int64_t{11}, int64_t{2}),
          al_list(int64_t{71}, int64_t{216}, int64_t{11}),
          al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{16}),
          al_list(int64_t{71}, int64_t{224}, int64_t{10}),
          al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{0}),
          al_list(int64_t{71}, int64_t{208}, int64_t{10}),
          al_list(int64_t{2}, int64_t{5}, int64_t{9}, int64_t{8}),
          al_list(int64_t{2}, int64_t{4}, int64_t{9}, int64_t{16}),
          al_list(int64_t{2}, int64_t{11}, int64_t{9}, int64_t{24}),
          al_list(int64_t{1}, int64_t{0}, int64_t{7}),
          al_list(int64_t{60}, int64_t{11}),
        }
      ),
      "xfn_v2n22@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
    ),
    al_list(
      "v2-neg-user-call-tc-launder",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v2n23a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2n23a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{70}, int64_t{7}, int64_t{0}),
              al_list(int64_t{9}, "xfn_v2n23b"),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v2n23b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2n23b"),
              al_list(int64_t{4}, int64_t{0}, int64_t{0}),
              al_list(int64_t{3}, int64_t{7}, int64_t{320}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "thread-context pointer passed in rdi to xfn_v2n23b"
    ),
    al_list(
      "v2-neg-user-call-frame-launder",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v2n24a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2n24a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{8}),
              al_list(int64_t{9}, "xfn_v2n24b"),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v2n24b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2n24b"),
              al_list(int64_t{4}, int64_t{0}, int64_t{0}),
              al_list(int64_t{3}, int64_t{7}, int64_t{0}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "frame pointer passed in rdi to xfn_v2n24b"
    ),
    al_list(
      "v2-neg-ret-tc-launder",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v2n25a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2n25a"),
              al_list(int64_t{70}, int64_t{0}, int64_t{0}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v2n25b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2n25b"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{9}, "xfn_v2n25a"),
              al_list(int64_t{4}, int64_t{6}, int64_t{0}),
              al_list(int64_t{3}, int64_t{0}, int64_t{320}, int64_t{6}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "thread-context pointer passed in rax to <return>"
    ),
    al_list(
      "v2-neg-ret-mv-tc-launder",
      nullptr,
      xav_pol_dump(
        "xfn_v2n26",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v2n26"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{70}, int64_t{2}, int64_t{0}),
          al_list(int64_t{4}, int64_t{11}, int64_t{2}),
          al_list(int64_t{71}, int64_t{216}, int64_t{11}),
          al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{16}),
          al_list(int64_t{71}, int64_t{224}, int64_t{11}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "thread-context pointer passed in rdx to <mv-return>"
    ),
    al_list(
      "v2-neg-clob-dead-rdx-deref",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v2n27a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2n27a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{9}, "xfn_v2n27b"),
              al_list(int64_t{4}, int64_t{6}, int64_t{0}),
              al_list(int64_t{3}, int64_t{2}, int64_t{320}, int64_t{6}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v2n27b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2n27b"),
              al_list(int64_t{70}, int64_t{2}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "memory access through call-clobbered register rdx"
    ),
    al_list(
      "v2-neg-clob-dead-spill-reload",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v2n28a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2n28a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{16}),
              al_list(int64_t{9}, "xfn_v2n28b"),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{6}),
              al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{4}, int64_t{7}, int64_t{0}),
              al_list(int64_t{3}, int64_t{10}, int64_t{320}, int64_t{7}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v2n28b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v2n28b"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "memory access through call-clobbered register r10"
    ),
  };
}

/// Build a chain of `n` functions `xfn_v3c<i>` (i = 0..n-1, caller first) where each calls the next and the last
/// reads rsi on entry, so rsi is live into `xfn_v3c0` only through n - 1 inter-procedural propagation steps.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_v3_chain(int64_t i, int64_t n, std::vector<AlVal> acc) {
  if (i < int64_t{0}) {
    return acc;
  } else {
    const auto nm = al_cat("xfn_v3c", al_str(i));
    return xav_pol_v3_chain(
      al_fx_sub(i, int64_t{1}),
      n,
      al_cons(al_list(
        nm,
        int64_t{0},
        int64_t{80},
        true,
        [&]() -> AlVal {
          if (i == al_fx_sub(n, int64_t{1})) {
            return al_list(
              al_list(int64_t{0}, nm),
              al_list(int64_t{1}, int64_t{0}, int64_t{6}),
              al_list(int64_t{21})
            );
          } else {
            return al_list(
              al_list(int64_t{0}, nm),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{9}, al_cat("xfn_v3c", al_str(al_fx_add(i, int64_t{1})))),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            );
          }
        }()
      ), acc)
    );
  }
}

/// Positive Opus review regressions: dead call-clobbered registers a tail callee never reads may be forwarded.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_v3_cases() {
  return std::vector<AlVal>{
    al_list(
      "v3-pos-tg-dead-unread",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3p1a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3p1a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_v3p1h"),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{15}, int64_t{11}, "xfn_v3p1g"),
              al_list(int64_t{7}, "rt_tail_guard")
            )
          ),
          al_list(
            "xfn_v3p1h",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3p1h"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3p1g",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3p1g"),
              al_list(int64_t{1}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "v3-pos-tailjmp-dead-unread",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3p2a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3p2a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_v3p2h"),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{7}, "xfn_v3p2g")
            )
          ),
          al_list(
            "xfn_v3p2h",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3p2h"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{70}, int64_t{1}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3p2g",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3p2g"),
              al_list(int64_t{1}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "v3-pos-clo-arity-guarded",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3p3a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3p3a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_v3p3h"),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_v3p3f"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3p3h",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3p3h"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3p3f",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3p3f"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{14}, int64_t{10}, int64_t{7}, int64_t{-4}),
              al_list(int64_t{13}, int64_t{10}, int64_t{7}),
              al_list(int64_t{5}, "ne", "rt_type_err"),
              al_list(int64_t{2}, int64_t{10}, int64_t{7}, int64_t{12}),
              al_list(int64_t{10}, int64_t{10}, int64_t{0}),
              al_list(int64_t{5}, "ne", "rt_type_err"),
              al_list(int64_t{1}, int64_t{10}, int64_t{7}),
              al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{4}),
              al_list(int64_t{59}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "v3-pos-ffi-allowlisted",
      nullptr,
      xav_pol_dump(
        "xfn_v3p4",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v3p4"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{9}, "rt_ffi_null_ptr"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "v3-pos-ffi-exact-arity-dead-unused",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3p5",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3p5"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_v3p5h"),
              al_list(int64_t{4}, int64_t{7}, int64_t{0}),
              al_list(int64_t{4}, int64_t{6}, int64_t{0}),
              al_list(int64_t{9}, "rt_ffi_read_u8"),
              al_list(int64_t{4}, int64_t{7}, int64_t{0}),
              al_list(int64_t{4}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{2}, int64_t{0}),
              al_list(int64_t{9}, "rt_ffi_write_u8"),
              al_list(int64_t{4}, int64_t{0}, int64_t{0}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3p5h",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3p5h"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{70}, int64_t{2}, int64_t{0}),
              al_list(int64_t{70}, int64_t{1}, int64_t{0}),
              al_list(int64_t{70}, int64_t{8}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "v3-pos-bitcast-exact-arity-dead-unused",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3p6",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3p6"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_v3p6h"),
              al_list(int64_t{4}, int64_t{7}, int64_t{0}),
              al_list(int64_t{9}, "rt_b_f64_to_bits"),
              al_list(int64_t{4}, int64_t{7}, int64_t{0}),
              al_list(int64_t{9}, "rt_b_bits_to_f64"),
              al_list(int64_t{4}, int64_t{0}, int64_t{0}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3p6h",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3p6h"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{70}, int64_t{2}, int64_t{0}),
              al_list(int64_t{70}, int64_t{1}, int64_t{0}),
              al_list(int64_t{70}, int64_t{8}, int64_t{0}),
              al_list(int64_t{70}, int64_t{9}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
  };
}

/// Negative Opus review regressions over the ported V2 soundness fixes (holes left open by the original port).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_v3_cases() {
  return std::vector<AlVal>{
    al_list(
      "v3-neg-arity-xxh64-rcx",
      nullptr,
      xav_pol_dump(
        "xfn_v3n1",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v3n1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{70}, int64_t{1}, int64_t{0}),
          al_list(int64_t{9}, "rt_b_bytes_xxh64"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "thread-context pointer passed in rcx to rt_b_bytes_xxh64"
    ),
    al_list(
      "v3-neg-trap-leaf-rsp-reload",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3n2a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n2a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{70}, int64_t{7}, int64_t{0}),
              al_list(int64_t{9}, "xfn_v3n2b"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3n2b",
            int64_t{1},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n2b"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1}),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
              al_list(int64_t{7}, ".Lv3n2"),
              al_list(int64_t{0}, ".Lv3n2"),
              al_list(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{0}),
              al_list(int64_t{3}, int64_t{0}, int64_t{0}, int64_t{0}),
              al_list(int64_t{9}, "rt_type_err")
            )
          ),
        }
      ),
      "thread-context pointer passed in rdi to xfn_v3n2b"
    ),
    al_list(
      "v3-neg-long-chain-liveness",
      nullptr,
      xav_pol_fns_dump(
        al_cons(al_list(
          "xfn_v3n3",
          int64_t{0},
          int64_t{80},
          true,
          al_list(
            al_list(int64_t{0}, "xfn_v3n3"),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{70}, int64_t{6}, int64_t{0}),
            al_list(int64_t{9}, "xfn_v3c0"),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21})
          )
        ), xav_pol_v3_chain(int64_t{19}, int64_t{20}, {}))
      ),
      "thread-context pointer passed in rsi to xfn_v3c0"
    ),
    al_list(
      "v3-neg-mvmin-indirect-tail",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3n4a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n4a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{0}),
              al_list(int64_t{9}, "xfn_v3n4b"),
              al_list(int64_t{1}, int64_t{0}, int64_t{2}),
              al_list(int64_t{150}, int64_t{224}, int64_t{0}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3n4b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n4b"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{10}, int64_t{7}, int64_t{0}),
              al_list(int64_t{5}, "e", ".Lv3n4"),
              al_list(int64_t{4}, int64_t{0}, int64_t{8}),
              al_list(int64_t{4}, int64_t{2}, int64_t{16}),
              al_list(int64_t{4}, int64_t{11}, int64_t{2}),
              al_list(int64_t{71}, int64_t{216}, int64_t{11}),
              al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{16}),
              al_list(int64_t{71}, int64_t{224}, int64_t{11}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21}),
              al_list(int64_t{0}, ".Lv3n4"),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{8}),
              al_list(int64_t{4}, int64_t{10}, int64_t{7}),
              al_list(int64_t{60}, int64_t{11})
            )
          ),
        }
      ),
      "call-clobbered register passed in rax to <return>"
    ),
    al_list(
      "v3-neg-mv-publish-then-call",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3n5a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n5a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{8}),
              al_list(int64_t{4}, int64_t{2}, int64_t{16}),
              al_list(int64_t{4}, int64_t{11}, int64_t{2}),
              al_list(int64_t{71}, int64_t{216}, int64_t{11}),
              al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{16}),
              al_list(int64_t{71}, int64_t{224}, int64_t{11}),
              al_list(int64_t{9}, "xfn_v3n5b"),
              al_list(int64_t{4}, int64_t{0}, int64_t{8}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3n5b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n5b"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "call-clobbered register returned via published MV return"
    ),
    al_list(
      "v3-neg-unwind-deliver-dead-rdi",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3n6a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n6a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{9}, "xfn_v3n6b"),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{7}, "rt_unwind_return")
            )
          ),
          al_list(
            "xfn_v3n6b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n6b"),
              al_list(int64_t{70}, int64_t{7}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "catch-return value rdi is a call-clobbered dead register"
    ),
    al_list(
      "v3-neg-handler-dead-rsi",
      nullptr,
      xav_pol_dump(
        "xfn_v3n7",
        int64_t{0},
        al_append(al_list(
          al_list(int64_t{0}, "xfn_v3n7"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0})
        ), al_append(xav_amir_catch_enter_seq(int64_t{12}, int64_t{9}, int64_t{11}), al_list(
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_type_err"),
          al_list(int64_t{0}, int64_t{12}),
          al_list(int64_t{2}, int64_t{0}, int64_t{6}, int64_t{0}),
          al_list(int64_t{9}, "rt_type_err")
        )))
      ),
      "memory access through call-clobbered register rsi"
    ),
    al_list(
      "v3-neg-tg-forward-dead",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3n8a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n8a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_v3n8h"),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{15}, int64_t{11}, "xfn_v3n8g"),
              al_list(int64_t{7}, "rt_tail_guard")
            )
          ),
          al_list(
            "xfn_v3n8h",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n8h"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3n8g",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n8g"),
              al_list(int64_t{1}, int64_t{0}, int64_t{6}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "call-clobbered register rsi forwarded through rt_tail_guard to xfn_v3n8g"
    ),
    al_list(
      "v3-neg-rep-movs-dead-rcx",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3n9a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n9a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{9}, "xfn_v3n9b"),
              al_list(int64_t{4}, int64_t{6}, int64_t{4096}),
              al_list(int64_t{4}, int64_t{7}, int64_t{8192}),
              al_list(int64_t{54}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3n9b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n9b"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "rep movs through call-clobbered rcx/rsi/rdi"
    ),
    al_list(
      "v3-neg-clob-partial-reload",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3n10a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n10a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{16}),
              al_list(int64_t{9}, "xfn_v3n10b"),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{6}),
              al_list(int64_t{38}, int64_t{0}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3n10b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n10b"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "partial, vector or atomic access to a call-clobbered spill slot"
    ),
    al_list(
      "v3-neg-clob-xchg-reload",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3n11a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n11a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{16}),
              al_list(int64_t{9}, "xfn_v3n11b"),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{6}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{73}, int64_t{5}, int64_t{-16}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3n11b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n11b"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "partial, vector or atomic access to a call-clobbered spill slot"
    ),
    al_list(
      "v3-neg-clo-arity-unguarded",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3n12a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n12a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{9}, "xfn_v3n12f"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3n12f",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n12f"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{2}, int64_t{10}, int64_t{7}, int64_t{12}),
              al_list(int64_t{10}, int64_t{10}, int64_t{0}),
              al_list(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{4}),
              al_list(int64_t{59}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "thread-context pointer passed in rsi to xfn_v3n12f"
    ),
    al_list(
      "v3-neg-mv-count-overwritten",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3n13a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n13a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{9}, "xfn_v3n13b"),
              al_list(int64_t{4}, int64_t{6}, int64_t{0}),
              al_list(int64_t{3}, int64_t{2}, int64_t{320}, int64_t{6}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3n13b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n13b"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{8}),
              al_list(int64_t{70}, int64_t{2}, int64_t{0}),
              al_list(int64_t{4}, int64_t{1}, int64_t{16}),
              al_list(int64_t{4}, int64_t{8}, int64_t{16}),
              al_list(int64_t{150}, int64_t{216}, int64_t{4}),
              al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{16}),
              al_list(int64_t{71}, int64_t{224}, int64_t{11}),
              al_list(int64_t{150}, int64_t{216}, int64_t{1}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "memory access through call-clobbered register rdx"
    ),
    al_list(
      "v3-neg-ffi-not-allowlisted",
      nullptr,
      xav_pol_dump(
        "xfn_v3n14",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_v3n14"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{9}, "rt_ffi_trap_msg"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "non-user-callable runtime routine: rt_ffi_trap_msg"
    ),
    al_list(
      "v3-neg-ffi-dead-live-arg",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3n15",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n15"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_v3n15h"),
              al_list(int64_t{4}, int64_t{7}, int64_t{0}),
              al_list(int64_t{9}, "rt_ffi_read_u8"),
              al_list(int64_t{4}, int64_t{0}, int64_t{0}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3n15h",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n15h"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "call-clobbered register passed in rsi to rt_ffi_read_u8"
    ),
    al_list(
      "v3-neg-arity-dot-sel-dead-rdx",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_v3n16",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n16"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_v3n16h"),
              al_list(int64_t{4}, int64_t{7}, int64_t{0}),
              al_list(int64_t{4}, int64_t{6}, int64_t{0}),
              al_list(int64_t{9}, "rt_b_f64_vec_dot_sel"),
              al_list(int64_t{4}, int64_t{0}, int64_t{0}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_v3n16h",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_v3n16h"),
              al_list(int64_t{70}, int64_t{2}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "call-clobbered register passed in rdx to rt_b_f64_vec_dot_sel"
    ),
  };
}

/// Advance deterministic 31-bit LCG state for reproducible adversarial MIR fuzz generation.
// local
[[nodiscard]] int64_t xav_fuzz_next(int64_t s) {
  return (al_fx_add(al_fx_mul(s, int64_t{1103515245}), int64_t{12345}) & int64_t{2147483647});
}

/// Pick an element from non-empty list `xs` indexed by `s mod (len xs)`.
// local
[[nodiscard]] AlVal xav_fuzz_pick(std::vector<AlVal> xs, int64_t s) {
  return al_nth(al_mod(s, xav_list_len(xs)), xs);
}

/// Family A generator: craft an unsound jump-table dispatch with randomized index reg, clobber op, or bad guard.
// local
[[nodiscard]] std::vector<AlVal> xav_fuzz_gen_jtbl_neg(int64_t i, int64_t s) {
  const auto s1 = xav_fuzz_next(s);
  const auto s2 = xav_fuzz_next(s1);
  const auto ireg = xav_fuzz_pick(
    std::vector<AlVal>{
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{9},
      int64_t{10},
    },
    s
  );
  const auto mode = al_mod(s1, int64_t{5});
  const auto fname = al_cat("xfn_fza_", al_str(i));
  const auto tlbl = al_cat("xjtbl_fza_", al_str(i));
  const auto albl = al_cat("xjta_fza_", al_str(i));
  const auto dlbl = al_cat("xjtd_fza_", al_str(i));
  const auto span = al_fx_add(int64_t{2}, al_mod(s2, int64_t{4}));
  const auto clob_ins = xav_fuzz_pick(
    std::vector<AlVal>{
      al_list(int64_t{183}, ireg, int64_t{1}),
      al_list(int64_t{145}, int64_t{8}, ireg, ireg),
      al_list(int64_t{145}, int64_t{32}, ireg, ireg),
      al_list(int64_t{140}, "e", ireg),
      al_list(int64_t{36}, ireg, int64_t{1}),
      al_list(int64_t{34}, ireg, int64_t{1}),
      al_list(int64_t{11}, ireg, int64_t{1}),
      al_list(int64_t{12}, ireg, int64_t{1}),
      al_list(int64_t{56}, ireg, ireg),
      al_list(int64_t{137}, ireg, int64_t{3}),
      al_list(int64_t{138}, ireg),
      al_list(int64_t{61}, ireg),
      al_list(int64_t{62}, ireg),
    },
    s2
  );
  const auto bad_cc = xav_fuzz_pick(std::vector<AlVal>{"g", "ge", "l", "le", "ne", "s", "ns", "o", "no"}, s2);
  const auto guard_seq = [&]() -> AlVal {
    const auto xar_case_k = mode;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return al_list(al_list(int64_t{10}, ireg, span), al_list(int64_t{5}, "ae", dlbl), clob_ins);
        }
        case int64_t{1}:
        {
          return al_list(al_list(int64_t{10}, ireg, span), al_list(int64_t{5}, bad_cc, dlbl));
        }
        case int64_t{2}:
        {
          return al_list(
            al_list(int64_t{10}, ireg, al_fx_add(span, int64_t{1})),
            al_list(int64_t{5}, "ae", dlbl)
          );
        }
        case int64_t{3}:
        {
          return al_list(al_list(int64_t{10}, ireg, int64_t{-1}), al_list(int64_t{5}, "ae", dlbl));
        }
        default: break;
      }
    }
    return al_list(al_list(int64_t{13}, ireg, al_fx_sub(span, int64_t{1})));
  }();
  const auto slots = xav_fuzz_mk_slots(span, albl, dlbl, {});
  return xav_pol_jtbl_dump(
    fname,
    int64_t{0},
    al_append(al_append(al_list(
      al_list(int64_t{0}, fname),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0})
    ), guard_seq), al_list(
      al_list(int64_t{15}, int64_t{11}, tlbl),
      al_list(int64_t{44}, int64_t{11}, int64_t{11}, ireg),
      al_list(int64_t{60}, int64_t{11}),
      al_list(int64_t{0}, albl),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
      al_list(int64_t{0}, dlbl),
      al_list(int64_t{4}, int64_t{0}, int64_t{15}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )),
    std::vector<AlVal>{al_cons(tlbl, slots)}
  );
}

/// Build a jump-table target list of length `span` alternating `albl` and `dlbl`.
// local
[[nodiscard]] std::vector<AlVal> xav_fuzz_mk_slots(int64_t span, std::string albl, std::string dlbl, std::vector<AlVal> acc) {
  if (span <= int64_t{0}) {
    return acc;
  } else {
    return xav_fuzz_mk_slots(
      al_fx_sub(span, int64_t{1}),
      albl,
      dlbl,
      al_cons(((span == int64_t{1}) ? dlbl : albl), acc)
    );
  }
}

/// Family B generator: craft a forbidden Tier A internal or Tier B --strict-unpriv transfer/data-word bypass.
// local
[[nodiscard]] std::pair<bool, std::vector<AlVal>> xav_fuzz_gen_sym_neg(int64_t i, int64_t s) {
  const auto s1 = xav_fuzz_next(s);
  const auto strict_only = (al_mod(s, int64_t{2}) == int64_t{1});
  const auto fname = al_cat("xfn_fzb_", al_str(i));
  const auto tier_a_bad = al_list(
    "rt_pal_mprotect",
    "rt_gc_run",
    "rt_sha256_blocks_shani",
    "rt_sha1_blocks_shani",
    "rt_crc32c_hw",
    "rt_cstr_to_num",
    "rt_acr_tcp_read_core",
    "rt_acr_node_write_frame",
    "rt_acr_recv_mbox_impl",
    "rt_ffi_memcpy_raw",
    "rt_ffi_cleanup_free_node",
    "rt_w1s_mmap_anon",
    "rt_w2s_install_jit"
  );
  const auto tier_b_bad = al_list(
    "rt_ffi_read_u8",
    "rt_b_write_file",
    "rt_b_sys_exec",
    "rt_b_par_run",
    "rt_acr_spawn",
    "std_xfn:print_line",
    "o9a_xfn_evil"
  );
  const auto tier_b_lrip = al_list(
    "rt_clo_write_file",
    "rt_clo_sys_exec",
    "std_xclo:write_file",
    "xclo:ext_io",
    "std_xfn:print_line",
    "std_xjtbl_1"
  );
  const auto op_mode = al_mod(s1, int64_t{4});
  if (al_truthy(strict_only)) {
    return std::pair<bool, std::vector<AlVal>>{true, xav_pol_dump(
      fname,
      int64_t{0},
      [&]() -> AlVal {
        const auto xar_case_k = op_mode;
        if (al_is_int(xar_case_k)) {
          switch (al_int(xar_case_k)) {
            case int64_t{0}:
            {
              return al_list(
                al_list(int64_t{0}, fname),
                al_list(int64_t{18}, int64_t{5}),
                al_list(int64_t{1}, int64_t{5}, int64_t{4}),
                al_list(int64_t{20}, int64_t{0}),
                al_list(int64_t{4}, int64_t{0}, int64_t{39}),
                al_list(int64_t{53}),
                al_list(int64_t{4}, int64_t{0}, int64_t{7}),
                al_list(int64_t{1}, int64_t{4}, int64_t{5}),
                al_list(int64_t{19}, int64_t{5}),
                al_list(int64_t{21})
              );
            }
            case int64_t{1}:
            {
              return al_list(
                al_list(int64_t{0}, fname),
                al_list(int64_t{18}, int64_t{5}),
                al_list(int64_t{1}, int64_t{5}, int64_t{4}),
                al_list(int64_t{20}, int64_t{0}),
                al_list(int64_t{9}, xav_fuzz_pick(tier_b_bad, s1)),
                al_list(int64_t{4}, int64_t{0}, int64_t{7}),
                al_list(int64_t{1}, int64_t{4}, int64_t{5}),
                al_list(int64_t{19}, int64_t{5}),
                al_list(int64_t{21})
              );
            }
            case int64_t{2}:
            {
              return al_list(
                al_list(int64_t{0}, fname),
                al_list(int64_t{18}, int64_t{5}),
                al_list(int64_t{1}, int64_t{5}, int64_t{4}),
                al_list(int64_t{20}, int64_t{0}),
                al_list(int64_t{15}, int64_t{0}, xav_fuzz_pick(tier_b_lrip, s1)),
                al_list(int64_t{11}, int64_t{0}, int64_t{4}),
                al_list(int64_t{1}, int64_t{4}, int64_t{5}),
                al_list(int64_t{19}, int64_t{5}),
                al_list(int64_t{21})
              );
            }
            default: break;
          }
        }
        return al_list(
          al_list(int64_t{0}, fname),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{47}, xav_fuzz_pick(tier_b_lrip, s1))
        );
      }()
    )};
  } else {
    return std::pair<bool, std::vector<AlVal>>{nullptr, xav_pol_dump(
      fname,
      int64_t{0},
      std::vector<AlVal>{
        al_list(int64_t{0}, fname),
        al_list(int64_t{18}, int64_t{5}),
        al_list(int64_t{1}, int64_t{5}, int64_t{4}),
        al_list(int64_t{20}, int64_t{0}),
        al_list(int64_t{9}, xav_fuzz_pick(tier_a_bad, s1)),
        al_list(int64_t{4}, int64_t{0}, int64_t{7}),
        al_list(int64_t{1}, int64_t{4}, int64_t{5}),
        al_list(int64_t{19}, int64_t{5}),
        al_list(int64_t{21}),
      }
    )};
  }
}

/// Family C generator: craft an unsound staged-array call violating count, alignment, rsp, header, or raw-slot bounds.
// local
[[nodiscard]] std::vector<AlVal> xav_fuzz_gen_staged_neg(int64_t i, int64_t s) {
  const auto s1 = xav_fuzz_next(s);
  const auto fname = al_cat("xfn_fzc_", al_str(i));
  const auto tgt = xav_fuzz_pick(
    std::vector<AlVal>{
      "rt_b_vec",
      "rt_b_list",
      "rt_b_add",
      "rt_b_apply",
      "rt_b_funcall",
      "rt_b_fx_sub_v",
      "rt_b_error",
      "rt_call_clo",
    },
    s
  );
  const auto is_clo = al_equal(tgt, "rt_call_clo");
  const auto creg = (al_truthy(is_clo) ? int64_t{6} : int64_t{7});
  const auto breg = (al_truthy(is_clo) ? int64_t{2} : int64_t{6});
  const auto mode = al_mod(s1, int64_t{6});
  const auto setup = [&]() -> AlVal {
    const auto xar_case_k = mode;
    if (al_is_int(xar_case_k)) {
      switch (al_int(xar_case_k)) {
        case int64_t{0}:
        {
          return al_list(
            al_list(int64_t{20}, int64_t{1}),
            al_list(int64_t{12}, int64_t{4}, int64_t{8}),
            al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
            al_list(int64_t{4}, creg, int64_t{2}),
            al_list(int64_t{14}, breg, int64_t{5}, int64_t{-16})
          );
        }
        case int64_t{1}:
        {
          return al_list(
            al_list(int64_t{20}, int64_t{1}),
            al_list(int64_t{12}, int64_t{4}, int64_t{8}),
            al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
            al_list(int64_t{4}, creg, int64_t{-1}),
            al_list(int64_t{14}, breg, int64_t{5}, int64_t{-16})
          );
        }
        case int64_t{2}:
        {
          return al_list(
            al_list(int64_t{20}, int64_t{1}),
            al_list(int64_t{12}, int64_t{4}, int64_t{8}),
            al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
            al_list(int64_t{4}, creg, int64_t{2147483647}),
            al_list(int64_t{14}, breg, int64_t{5}, int64_t{-16})
          );
        }
        case int64_t{3}:
        {
          return al_list(
            al_list(int64_t{20}, int64_t{2}),
            al_list(int64_t{12}, int64_t{4}, int64_t{16}),
            al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
            al_list(int64_t{142}, int64_t{5}, int64_t{-24}, int64_t{7}),
            al_list(int64_t{4}, creg, int64_t{1}),
            al_list(int64_t{14}, breg, int64_t{5}, int64_t{-20})
          );
        }
        case int64_t{4}:
        {
          return al_list(
            al_list(int64_t{20}, int64_t{1}),
            al_list(int64_t{12}, int64_t{4}, int64_t{8}),
            al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
            al_list(int64_t{4}, creg, int64_t{1}),
            al_list(int64_t{4}, breg, int64_t{4096})
          );
        }
        default: break;
      }
    }
    return al_list(
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{8}),
      al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{1}),
      al_list(int64_t{4}, creg, int64_t{1}),
      al_list(int64_t{14}, breg, int64_t{5}, int64_t{-16})
    );
  }();
  return xav_pol_dump(
    fname,
    int64_t{1},
    al_append(al_append(al_list(
      al_list(int64_t{0}, fname),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4})
    ), setup), al_list(
      al_list(int64_t{9}, tgt),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ))
  );
}

/// Family D generator: craft a 2-function provenance or call-clobber smuggling attack.
// local
[[nodiscard]] std::vector<AlVal> xav_fuzz_gen_prov_neg(int64_t i, int64_t s) {
  const auto s1 = xav_fuzz_next(s);
  const auto fa = al_cat("xfn_fzd_a_", al_str(i));
  const auto fb = al_cat("xfn_fzd_b_", al_str(i));
  const auto areg = xav_fuzz_pick(
    std::vector<AlVal>{
      int64_t{7},
      int64_t{6},
      int64_t{2},
      int64_t{1},
      int64_t{8},
      int64_t{9},
    },
    s
  );
  const auto mode = al_mod(s1, int64_t{4});
  const auto xar_case_k = mode;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        return xav_pol_fns_dump(
          std::vector<AlVal>{
            al_list(
              fa,
              int64_t{0},
              int64_t{80},
              true,
              al_list(
                al_list(int64_t{0}, fa),
                al_list(int64_t{18}, int64_t{5}),
                al_list(int64_t{1}, int64_t{5}, int64_t{4}),
                al_list(int64_t{20}, int64_t{0}),
                al_list(int64_t{70}, areg, int64_t{0}),
                al_list(int64_t{9}, fb),
                al_list(int64_t{4}, int64_t{0}, int64_t{7}),
                al_list(int64_t{1}, int64_t{4}, int64_t{5}),
                al_list(int64_t{19}, int64_t{5}),
                al_list(int64_t{21})
              )
            ),
            al_list(
              fb,
              int64_t{0},
              int64_t{80},
              true,
              al_list(
                al_list(int64_t{0}, fb),
                al_list(int64_t{4}, int64_t{0}, int64_t{0}),
                al_list(int64_t{3}, areg, int64_t{320}, int64_t{0}),
                al_list(int64_t{4}, int64_t{0}, int64_t{7}),
                al_list(int64_t{21})
              )
            ),
          }
        );
      }
      case int64_t{1}:
      {
        return xav_pol_fns_dump(
          std::vector<AlVal>{
            al_list(
              fa,
              int64_t{0},
              int64_t{80},
              true,
              al_list(
                al_list(int64_t{0}, fa),
                al_list(int64_t{18}, int64_t{5}),
                al_list(int64_t{1}, int64_t{5}, int64_t{4}),
                al_list(int64_t{20}, int64_t{0}),
                al_list(int64_t{14}, areg, int64_t{5}, int64_t{8}),
                al_list(int64_t{9}, fb),
                al_list(int64_t{4}, int64_t{0}, int64_t{7}),
                al_list(int64_t{1}, int64_t{4}, int64_t{5}),
                al_list(int64_t{19}, int64_t{5}),
                al_list(int64_t{21})
              )
            ),
            al_list(
              fb,
              int64_t{0},
              int64_t{80},
              true,
              al_list(
                al_list(int64_t{0}, fb),
                al_list(int64_t{4}, int64_t{0}, int64_t{0}),
                al_list(int64_t{3}, areg, int64_t{0}, int64_t{0}),
                al_list(int64_t{4}, int64_t{0}, int64_t{7}),
                al_list(int64_t{21})
              )
            ),
          }
        );
      }
      case int64_t{2}:
      {
        return xav_pol_fns_dump(
          std::vector<AlVal>{
            al_list(
              fa,
              int64_t{0},
              int64_t{80},
              true,
              al_list(
                al_list(int64_t{0}, fa),
                al_list(int64_t{70}, int64_t{0}, int64_t{0}),
                al_list(int64_t{21})
              )
            ),
            al_list(
              fb,
              int64_t{0},
              int64_t{80},
              true,
              al_list(
                al_list(int64_t{0}, fb),
                al_list(int64_t{18}, int64_t{5}),
                al_list(int64_t{1}, int64_t{5}, int64_t{4}),
                al_list(int64_t{20}, int64_t{0}),
                al_list(int64_t{9}, fa),
                al_list(int64_t{4}, int64_t{6}, int64_t{0}),
                al_list(int64_t{3}, int64_t{0}, int64_t{320}, int64_t{6}),
                al_list(int64_t{4}, int64_t{0}, int64_t{7}),
                al_list(int64_t{1}, int64_t{4}, int64_t{5}),
                al_list(int64_t{19}, int64_t{5}),
                al_list(int64_t{21})
              )
            ),
          }
        );
      }
      default: break;
    }
  }
  return xav_pol_fns_dump(
    std::vector<AlVal>{
      al_list(
        fa,
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, fa),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{9}, fb),
          al_list(int64_t{4}, int64_t{11}, int64_t{0}),
          al_list(int64_t{3}, areg, int64_t{320}, int64_t{11}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      al_list(
        fb,
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, fb),
          al_list(int64_t{70}, areg, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{21})
        )
      ),
    }
  );
}

/// Family E generator: craft a randomized VALID pure MIR function (must pass both Tier A and Tier B --strict-unpriv);
/// its input register is never r10, which a root entrypoint may not read (xav-env-ungrounded).
// local
[[nodiscard]] std::vector<AlVal> xav_fuzz_gen_valid_pos(int64_t i, int64_t s) {
  const auto s1 = xav_fuzz_next(s);
  const auto fname = al_cat("xfn_fze_", al_str(i));
  const auto tlbl = al_cat("xjtbl_fze_", al_str(i));
  const auto albl = al_cat("xjta_fze_", al_str(i));
  const auto dlbl = al_cat("xjtd_fze_", al_str(i));
  const auto ireg = xav_fuzz_pick(
    std::vector<AlVal>{
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{9},
    },
    s
  );
  const auto mode = al_mod(s1, int64_t{4});
  const auto xar_case_k = mode;
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{0}:
      {
        const auto span = al_fx_add(int64_t{2}, al_mod(s, int64_t{5}));
        return xav_pol_jtbl_dump(
          fname,
          int64_t{0},
          std::vector<AlVal>{
            al_list(int64_t{0}, fname),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{10}, ireg, span),
            al_list(int64_t{5}, "ae", dlbl),
            al_list(int64_t{15}, int64_t{11}, tlbl),
            al_list(int64_t{44}, int64_t{11}, int64_t{11}, ireg),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, albl),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21}),
            al_list(int64_t{0}, dlbl),
            al_list(int64_t{4}, int64_t{0}, int64_t{15}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21}),
          },
          std::vector<AlVal>{al_cons(tlbl, xav_fuzz_mk_slots(span, albl, dlbl, {}))}
        );
      }
      case int64_t{1}:
      {
        return xav_pol_jtbl_dump(
          fname,
          int64_t{0},
          std::vector<AlVal>{
            al_list(int64_t{0}, fname),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{0}),
            al_list(int64_t{31}, ireg, int64_t{3}),
            al_list(int64_t{15}, int64_t{11}, tlbl),
            al_list(int64_t{44}, int64_t{11}, int64_t{11}, ireg),
            al_list(int64_t{60}, int64_t{11}),
            al_list(int64_t{0}, albl),
            al_list(int64_t{4}, int64_t{0}, int64_t{7}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21}),
            al_list(int64_t{0}, dlbl),
            al_list(int64_t{4}, int64_t{0}, int64_t{15}),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21}),
          },
          std::vector<AlVal>{al_cons(tlbl, xav_fuzz_mk_slots(int64_t{4}, albl, dlbl, {}))}
        );
      }
      case int64_t{2}:
      {
        return xav_pol_dump(
          fname,
          int64_t{2},
          std::vector<AlVal>{
            al_list(int64_t{0}, fname),
            al_list(int64_t{18}, int64_t{5}),
            al_list(int64_t{1}, int64_t{5}, int64_t{4}),
            al_list(int64_t{20}, int64_t{2}),
            al_list(int64_t{12}, int64_t{4}, int64_t{16}),
            al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
            al_list(int64_t{142}, int64_t{5}, int64_t{-24}, int64_t{8}),
            al_list(int64_t{4}, int64_t{7}, int64_t{2}),
            al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-24}),
            al_list(int64_t{9}, "rt_b_vec"),
            al_list(int64_t{1}, int64_t{4}, int64_t{5}),
            al_list(int64_t{19}, int64_t{5}),
            al_list(int64_t{21}),
          }
        );
      }
      default: break;
    }
  }
  return xav_pol_dump(
    fname,
    int64_t{0},
    std::vector<AlVal>{
      al_list(int64_t{0}, fname),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{12}, int64_t{4}, int64_t{16}),
      al_list(int64_t{15}, int64_t{11}, "xstr_fze"),
      al_list(int64_t{10}, ireg, int64_t{7}),
      al_list(int64_t{140}, "e", int64_t{11}),
      al_list(int64_t{141}, int64_t{11}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{11}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21}),
    }
  );
}

/// Execute `n` deterministic fuzz seeds across Families A-E, failing closed on any unsound accept or false reject.
// local
[[nodiscard]] std::tuple<bool, int64_t, std::optional<std::string>> xav_pol_fuzz_loop(int64_t i, int64_t s, std::vector<AlVal> rt_a, std::vector<AlVal> rt_b) {
  if (i >= int64_t{160}) {
    return std::make_tuple(true, i, std::nullopt);
  } else {
    const auto s1 = xav_fuzz_next(s);
    if (i < int64_t{40}) {
      const auto [ok, _m, _a, _f, _i] = xav_verify_air_form_rt(xav_fuzz_gen_jtbl_neg(i, s), rt_a);
      if (al_truthy(ok)) {
        return std::make_tuple(false, i, al_cat("V2 fuzz Family A unexpectedly passed seed=", al_str(i)));
      } else {
        return xav_pol_fuzz_loop(al_fx_add(i, int64_t{1}), s1, rt_a, rt_b);
      }
    } else if (i < int64_t{80}) {
      const auto c = xav_fuzz_gen_sym_neg(i, s);
      const auto [ok, _m, _a, _f, _i] = xav_verify_air_form_rt(al_tail(c), (al_truthy(al_head(c)) ? rt_b : rt_a));
      if (al_truthy(ok)) {
        return std::make_tuple(false, i, al_cat("V2 fuzz Family B unexpectedly passed seed=", al_str(i)));
      } else {
        return xav_pol_fuzz_loop(al_fx_add(i, int64_t{1}), s1, rt_a, rt_b);
      }
    } else if (i < int64_t{110}) {
      const auto [ok, _m, _a, _f, _i] = xav_verify_air_form_rt(xav_fuzz_gen_staged_neg(i, s), rt_a);
      if (al_truthy(ok)) {
        return std::make_tuple(false, i, al_cat("V2 fuzz Family C unexpectedly passed seed=", al_str(i)));
      } else {
        return xav_pol_fuzz_loop(al_fx_add(i, int64_t{1}), s1, rt_a, rt_b);
      }
    } else if (i < int64_t{140}) {
      const auto [ok, _m, _a, _f, _i] = xav_verify_air_form_rt(xav_fuzz_gen_prov_neg(i, s), rt_a);
      if (al_truthy(ok)) {
        return std::make_tuple(false, i, al_cat("V2 fuzz Family D unexpectedly passed seed=", al_str(i)));
      } else {
        return xav_pol_fuzz_loop(al_fx_add(i, int64_t{1}), s1, rt_a, rt_b);
      }
    } else {
      const auto d = xav_fuzz_gen_valid_pos(i, s);
      const auto [ok1, m1, _a1, _f1, _i1] = xav_verify_air_form_rt(d, rt_a);
      if (al_is_null(ok1)) {
        return std::make_tuple(false, i, al_cat("V2 fuzz Family E failed Tier A seed=", al_str(i), " -> ", m1));
      } else {
        const auto [ok2, m2, _a2, _f2, _i2] = xav_verify_air_form_rt(d, rt_b);
        if (al_is_null(ok2)) {
          return std::make_tuple(false, i, al_cat("V2 fuzz Family E failed Tier B seed=", al_str(i), " -> ", m2));
        } else {
          return xav_pol_fuzz_loop(al_fx_add(i, int64_t{1}), s1, rt_a, rt_b);
        }
      }
    }
  }
}

/// Positive regressions for exact arity-1 runtime routines previously over-checked (f64_to_bits, bits_to_f64,
/// sys_random_bytes).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_arity_cases() {
  return std::vector<AlVal>{
    al_list(
      "arity-pos-f64-to-bits-1",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_artp1",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_artp1"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_artp1h"),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "rt_b_f64_to_bits"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_artp1h",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_artp1h"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "arity-pos-bits-to-f64-1",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_artp2",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_artp2"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_artp2h"),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "rt_b_bits_to_f64"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_artp2h",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_artp2h"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{70}, int64_t{8}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "arity-pos-sys-random-bytes-1",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_artp3",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_artp3"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_artp3h"),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "rt_b_sys_random_bytes"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_artp3h",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_artp3h"),
              al_list(int64_t{70}, int64_t{1}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
  };
}

/// Negative regressions for multi-arg runtime routines previously under-checked at arity 2 by broad prefix wildcards.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_arity_cases() {
  return std::vector<AlVal>{
    al_list(
      "arity-neg-strbuf-push-slice-arg4-frame",
      true,
      xav_pol_dump(
        "xfn_artn1",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_artn1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{14}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_strbuf_push_slice"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "frame pointer passed in rcx to rt_b_strbuf_push_slice"
    ),
    al_list(
      "arity-neg-f64-vec-dot-sel-arg3-dead",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_artn2",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_artn2"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_artn2h"),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{4}, int64_t{6}, int64_t{7}),
              al_list(int64_t{9}, "rt_b_f64_vec_dot_sel"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_artn2h",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_artn2h"),
              al_list(int64_t{70}, int64_t{2}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "call-clobbered register passed in rdx to rt_b_f64_vec_dot_sel"
    ),
    al_list(
      "arity-neg-i64-vec-hash-sum-arg4-dead",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_artn3",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_artn3"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_artn3h"),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{4}, int64_t{6}, int64_t{7}),
              al_list(int64_t{4}, int64_t{2}, int64_t{7}),
              al_list(int64_t{9}, "rt_b_i64_vec_hash_sum"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_artn3h",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_artn3h"),
              al_list(int64_t{70}, int64_t{1}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "call-clobbered register passed in rcx to rt_b_i64_vec_hash_sum"
    ),
  };
}

/// Closure-arity fixture: `<p>a` calls helper `<p>h`, sets the argument registers with `args`, then calls `<p>f`, so
/// every caller-saved argument register `args` does not set stays dead from the helper call and the dump passes
/// exactly when `<p>f`'s closure dispatch is proven to read only its arguments.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_clo_fixture_args(std::string p, int64_t ngc, std::vector<AlVal> args, std::vector<AlVal> body) {
  return xav_pol_fns_dump(
    std::vector<AlVal>{
      al_list(
        al_cat(p, "a"),
        int64_t{0},
        int64_t{80},
        true,
        al_append(al_list(
          al_list(int64_t{0}, al_cat(p, "a")),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, al_cat(p, "h"))
        ), al_append(args, al_list(
          al_list(int64_t{9}, al_cat(p, "f")),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )))
      ),
      al_list(
        al_cat(p, "h"),
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, al_cat(p, "h")),
          al_list(int64_t{70}, int64_t{6}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{21})
        )
      ),
      al_list(
        al_cat(p, "f"),
        ngc,
        int64_t{80},
        true,
        al_cons(al_list(int64_t{0}, al_cat(p, "f")), body)
      ),
    }
  );
}

/// xav-pol-clo-fixture-args with every caller-saved argument register but rdi left dead.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_clo_fixture(std::string p, int64_t ngc, std::vector<AlVal> body) {
  return xav_pol_clo_fixture_args(
    p,
    ngc,
    std::vector<AlVal>{al_list(int64_t{4}, int64_t{7}, int64_t{7})},
    body
  );
}

/// Opus-2 R83 CRIT-1 fixture: `<p>f` spills its closure rdi to the frame slot `[rbp + off]` (`spill`), proves arity 0
/// on a reload of that slot, then `clob` puts another word (rsi, its second argument, which may be any closure) in
/// the slot before the dispatch reloads it. The caller passes valid rdi and rsi and leaves rdx, rcx, r8 and r9 dead.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_clo_slot_clob(std::string p, int64_t ngc, std::vector<AlVal> spill, int64_t off, std::vector<AlVal> clob) {
  return xav_pol_clo_fixture_args(
    p,
    ngc,
    std::vector<AlVal>{
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
    },
    al_append(spill, al_append(al_list(
      al_list(int64_t{2}, int64_t{11}, int64_t{5}, off),
      al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{12}),
      al_list(int64_t{10}, int64_t{11}, int64_t{0}),
      al_list(int64_t{5}, "ne", "rt_type_err")
    ), al_append(clob, al_list(
      al_list(int64_t{2}, int64_t{10}, int64_t{5}, off),
      al_list(int64_t{1}, int64_t{11}, int64_t{10}),
      al_list(int64_t{31}, int64_t{11}, int64_t{7}),
      al_list(int64_t{10}, int64_t{11}, int64_t{4}),
      al_list(int64_t{5}, "ne", "rt_type_err"),
      al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{4}),
      al_list(int64_t{59}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ))))
  );
}

/// `push rdi` spills the closure to [rbp-16]; `pop r11; push rsi` rewrites that slot.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_clo_pop_push(std::string p) {
  return xav_pol_clo_slot_clob(
    p,
    int64_t{0},
    std::vector<AlVal>{
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{18}, int64_t{7}),
    },
    int64_t{-16},
    std::vector<AlVal>{al_list(int64_t{19}, int64_t{11}), al_list(int64_t{18}, int64_t{6})}
  );
}

/// A spill slot [rbp-32] below the GC slot [rbp-16]: `add rsp, 8; push rsi` rewrites it.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_clo_add_rsp_push(std::string p) {
  return xav_pol_clo_slot_clob(
    p,
    int64_t{1},
    std::vector<AlVal>{
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{12}, int64_t{4}, int64_t{24}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
      al_list(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{7}),
    },
    int64_t{-32},
    std::vector<AlVal>{
      al_list(int64_t{11}, int64_t{4}, int64_t{8}),
      al_list(int64_t{18}, int64_t{6}),
    }
  );
}

/// Label-crossing closure fixture (Opus R107): `<p>f` copies its closure rdi to r8, runs `pre` (whose paths reach the
/// numeric label `lbl`), then at `lbl` guards rdi (closure tag, exact arity 0) and dispatches through the copy r8. It
/// passes exactly when every path into `lbl` is the scanned one, so r8 still holds the guarded closure (-O2 untyped
/// higher-order calls copy the closure in the entry block, before the label of the call block).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_clo_cross(std::string p, std::vector<AlVal> pre, int64_t lbl) {
  return xav_pol_clo_fixture(
    p,
    int64_t{0},
    al_append(al_list(
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{0}),
      al_list(int64_t{1}, int64_t{8}, int64_t{7})
    ), al_append(pre, al_list(
      al_list(int64_t{0}, lbl),
      al_list(int64_t{14}, int64_t{10}, int64_t{7}, int64_t{-4}),
      al_list(int64_t{13}, int64_t{10}, int64_t{7}),
      al_list(int64_t{5}, "ne", "rt_type_err"),
      al_list(int64_t{2}, int64_t{10}, int64_t{7}, int64_t{12}),
      al_list(int64_t{10}, int64_t{10}, int64_t{0}),
      al_list(int64_t{5}, "ne", "rt_type_err"),
      al_list(int64_t{1}, int64_t{10}, int64_t{8}),
      al_list(int64_t{2}, int64_t{0}, int64_t{8}, int64_t{4}),
      al_list(int64_t{59}, int64_t{0}),
      al_list(int64_t{4}, int64_t{0}, int64_t{7}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )))
  );
}

/// Tag check of r8 as a closure (tag 4), so the forward closure CFI accepts a later dispatch through it.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_clo_tag_r8() {
  return std::vector<AlVal>{
    al_list(int64_t{14}, int64_t{11}, int64_t{8}, int64_t{-4}),
    al_list(int64_t{13}, int64_t{11}, int64_t{7}),
    al_list(int64_t{5}, "ne", "rt_type_err"),
  };
}

/// r8 := another closure (a word loaded through rdi), tag-checked.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_clo_other_r8() {
  return al_cons(al_list(int64_t{2}, int64_t{8}, int64_t{7}, int64_t{7}), xav_pol_clo_tag_r8());
}

/// xav-pol-clo-cross with the jump-table metadata `jtbls` on `<p>f`.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_clo_cross_jt(std::string p, std::vector<AlVal> pre, int64_t lbl, std::vector<AlVal> jtbls) {
  const auto d = xav_pol_clo_cross(p, pre, lbl);
  const auto fs = al_nth(int64_t{4}, d);
  return std::vector<AlVal>{
    al_nth(int64_t{0}, d),
    al_nth(int64_t{1}, d),
    al_nth(int64_t{2}, d),
    al_nth(int64_t{3}, d),
    al_list(
      al_nth(int64_t{0}, fs),
      al_nth(int64_t{1}, fs),
      al_append(al_nth(int64_t{2}, fs), al_list(jtbls))
    ),
  };
}

/// Positive closure-arity regressions (Opus-2 R82): compiled dispatches whose arity guard tests a copy of the closure
/// register, or a reload of the frame slot the dispatch reloads, take only their proven arguments.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_clo_cases() {
  return std::vector<AlVal>{
    al_list(
      "clo-pos-guard-before-copy-source",
      true,
      xav_pol_clo_fixture(
        "xfn_clop1",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{1}, int64_t{8}, int64_t{7}),
          al_list(int64_t{14}, int64_t{10}, int64_t{7}, int64_t{-4}),
          al_list(int64_t{13}, int64_t{10}, int64_t{7}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{2}, int64_t{10}, int64_t{7}, int64_t{12}),
          al_list(int64_t{10}, int64_t{10}, int64_t{0}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{2}, int64_t{7}, int64_t{8}, int64_t{7}),
          al_list(int64_t{1}, int64_t{10}, int64_t{8}),
          al_list(int64_t{2}, int64_t{0}, int64_t{8}, int64_t{4}),
          al_list(int64_t{59}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "clo-pos-guard-on-copy-target",
      true,
      xav_pol_clo_fixture(
        "xfn_clop2",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{14}, int64_t{10}, int64_t{7}, int64_t{-4}),
          al_list(int64_t{13}, int64_t{10}, int64_t{7}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{1}, int64_t{9}, int64_t{7}),
          al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{12}),
          al_list(int64_t{10}, int64_t{10}, int64_t{0}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{2}, int64_t{9}, int64_t{7}, int64_t{7}),
          al_list(int64_t{1}, int64_t{10}, int64_t{7}),
          al_list(int64_t{2}, int64_t{0}, int64_t{7}, int64_t{4}),
          al_list(int64_t{59}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "clo-pos-slot-reload-guard",
      true,
      xav_pol_clo_fixture(
        "xfn_clop3",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{31}, int64_t{11}, int64_t{7}),
          al_list(int64_t{10}, int64_t{11}, int64_t{4}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{12}),
          al_list(int64_t{10}, int64_t{11}, int64_t{1}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{4}, int64_t{7}, int64_t{8}),
          al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{4}),
          al_list(int64_t{59}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "clo-pos-label-single-jcc-pred",
      true,
      xav_pol_clo_cross(
        "xfn_clop4",
        std::vector<AlVal>{
          al_list(int64_t{10}, int64_t{7}, int64_t{7}),
          al_list(int64_t{5}, "ne", int64_t{7101}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        },
        int64_t{7101}
      )
    ),
    al_list(
      "clo-pos-label-fallthrough-only",
      true,
      xav_pol_clo_cross("xfn_clop5", {}, int64_t{7102})
    ),
    al_list(
      "clo-pos-slot-prespill-reg-guard",
      true,
      xav_pol_clo_fixture_args(
        "xfn_clop6",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
        },
        std::vector<AlVal>{
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
          al_list(int64_t{13}, int64_t{11}, int64_t{7}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{12}),
          al_list(int64_t{10}, int64_t{11}, int64_t{1}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{1}, int64_t{7}, int64_t{6}),
          al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{4}),
          al_list(int64_t{59}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
  };
}

/// Negative closure-arity regressions (Opus-2 R82): a guard that may test another object proves nothing, so the
/// dispatch may read all six argument registers.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_clo_cases() {
  return std::vector<AlVal>{
    al_list(
      "clo-neg-guard-source-rewritten",
      nullptr,
      xav_pol_clo_fixture(
        "xfn_clon1",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{14}, int64_t{10}, int64_t{7}, int64_t{-4}),
          al_list(int64_t{13}, int64_t{10}, int64_t{7}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{1}, int64_t{8}, int64_t{7}),
          al_list(int64_t{2}, int64_t{7}, int64_t{8}, int64_t{7}),
          al_list(int64_t{2}, int64_t{10}, int64_t{7}, int64_t{12}),
          al_list(int64_t{10}, int64_t{10}, int64_t{0}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{1}, int64_t{10}, int64_t{8}),
          al_list(int64_t{2}, int64_t{0}, int64_t{8}, int64_t{4}),
          al_list(int64_t{59}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "call-clobbered register passed in rcx to xfn_clon1f"
    ),
    al_list(
      "clo-neg-slot-overwritten",
      nullptr,
      xav_pol_clo_fixture(
        "xfn_clon2",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{12}),
          al_list(int64_t{10}, int64_t{11}, int64_t{1}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{2}, int64_t{9}, int64_t{7}, int64_t{7}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{9}),
          al_list(int64_t{4}, int64_t{7}, int64_t{8}),
          al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{4}),
          al_list(int64_t{59}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "call-clobbered register passed in rcx to xfn_clon2f"
    ),
    al_list(
      "clo-neg-slot-escaped-store",
      nullptr,
      xav_pol_clo_fixture(
        "xfn_clon3",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{2}, int64_t{11}, int64_t{11}, int64_t{12}),
          al_list(int64_t{10}, int64_t{11}, int64_t{1}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{14}, int64_t{2}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{2}, int64_t{9}, int64_t{7}, int64_t{7}),
          al_list(int64_t{3}, int64_t{2}, int64_t{0}, int64_t{9}),
          al_list(int64_t{4}, int64_t{7}, int64_t{8}),
          al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{4}),
          al_list(int64_t{59}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "call-clobbered register passed in rcx to xfn_clon3f"
    ),
    al_list(
      "clo-neg-slot-pop-push",
      nullptr,
      xav_pol_clo_pop_push("xfn_clon4"),
      "call-clobbered register passed in rcx to xfn_clon4f"
    ),
    al_list(
      "clo-neg-slot-pop-push-strict",
      true,
      xav_pol_clo_pop_push("xfn_clon5"),
      "call-clobbered register passed in rcx to xfn_clon5f"
    ),
    al_list(
      "clo-neg-slot-add-rsp-push",
      nullptr,
      xav_pol_clo_add_rsp_push("xfn_clon6"),
      "call-clobbered register passed in rcx to xfn_clon6f"
    ),
    al_list(
      "clo-neg-slot-add-rsp-push-strict",
      true,
      xav_pol_clo_add_rsp_push("xfn_clon7"),
      "call-clobbered register passed in rcx to xfn_clon7f"
    ),
    al_list(
      "clo-neg-slot-pop-push-imm",
      nullptr,
      xav_pol_clo_slot_clob(
        "xfn_clon8",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{18}, int64_t{7}),
        },
        int64_t{-16},
        std::vector<AlVal>{al_list(int64_t{19}, int64_t{11}), al_list(int64_t{20}, int64_t{4})}
      ),
      "call-clobbered register passed in rcx to xfn_clon8f"
    ),
    al_list(
      "clo-neg-slot-rbp-write",
      true,
      xav_pol_clo_slot_clob(
        "xfn_clon9",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{18}, int64_t{7}),
        },
        int64_t{-16},
        std::vector<AlVal>{al_list(int64_t{11}, int64_t{5}, int64_t{0})}
      ),
      "call-clobbered register passed in rcx to xfn_clon9f"
    ),
    al_list(
      "clo-neg-label-second-branch",
      nullptr,
      xav_pol_clo_cross(
        "xfn_clon10",
        al_append(al_list(
          al_list(int64_t{10}, int64_t{7}, int64_t{7}),
          al_list(int64_t{5}, "ne", int64_t{7110})
        ), al_append(xav_pol_clo_other_r8(), al_cons(al_list(int64_t{7}, int64_t{7103}), al_cons(al_list(int64_t{0}, int64_t{7110}), al_append(xav_pol_clo_tag_r8(), al_list(al_list(int64_t{7}, int64_t{7103}))))))),
        int64_t{7103}
      ),
      "call-clobbered register passed in rcx to xfn_clon10f"
    ),
    al_list(
      "clo-neg-label-branch-and-fallthrough",
      nullptr,
      xav_pol_clo_cross(
        "xfn_clon11",
        al_append(xav_pol_clo_tag_r8(), al_append(al_list(
          al_list(int64_t{10}, int64_t{7}, int64_t{7}),
          al_list(int64_t{5}, "ne", int64_t{7104})
        ), xav_pol_clo_other_r8())),
        int64_t{7104}
      ),
      "call-clobbered register passed in rcx to xfn_clon11f"
    ),
    al_list(
      "clo-neg-label-jtbl-arm",
      nullptr,
      xav_pol_clo_cross_jt(
        "xfn_clon13",
        al_append(xav_pol_clo_tag_r8(), al_append(al_list(
          al_list(int64_t{10}, int64_t{7}, int64_t{7}),
          al_list(int64_t{5}, "ne", int64_t{7106})
        ), al_append(xav_pol_clo_other_r8(), al_list(
          al_list(int64_t{4}, int64_t{0}, int64_t{1}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_clon13"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{0}),
          al_list(int64_t{60}, int64_t{11})
        )))),
        int64_t{7106},
        sexp(sexp("xjtbl_clon13", ".L#7106", ".L#7106"))
      ),
      "call-clobbered register passed in rcx to xfn_clon13f"
    ),
    al_list(
      "clo-neg-label-key-alias-branch",
      nullptr,
      xav_pol_clo_cross(
        "xfn_clon15",
        al_append(xav_pol_clo_tag_r8(), al_append(al_list(
          al_list(int64_t{10}, int64_t{7}, int64_t{7}),
          al_list(int64_t{5}, "ne", int64_t{7108})
        ), al_append(xav_pol_clo_other_r8(), al_list(al_list(int64_t{7}, ".L#7108"))))),
        int64_t{7108}
      ),
      "call-clobbered register passed in rcx to xfn_clon15f"
    ),
    al_list(
      "clo-neg-label-lea-rip",
      nullptr,
      xav_pol_clo_cross(
        "xfn_clon14",
        al_append(xav_pol_clo_tag_r8(), al_append(al_list(
          al_list(int64_t{10}, int64_t{7}, int64_t{7}),
          al_list(int64_t{5}, "ne", int64_t{7107})
        ), al_append(xav_pol_clo_other_r8(), al_list(
          al_list(int64_t{15}, int64_t{11}, int64_t{7107}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )))),
        int64_t{7107}
      ),
      "call-clobbered register passed in rcx to xfn_clon14f"
    ),
    al_list(
      "clo-neg-label-guard-taken-edge",
      nullptr,
      xav_pol_clo_fixture(
        "xfn_clon12",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{1}, int64_t{8}, int64_t{7}),
          al_list(int64_t{14}, int64_t{10}, int64_t{7}, int64_t{-4}),
          al_list(int64_t{13}, int64_t{10}, int64_t{7}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{2}, int64_t{10}, int64_t{7}, int64_t{12}),
          al_list(int64_t{10}, int64_t{10}, int64_t{0}),
          al_list(int64_t{5}, "ne", int64_t{7105}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{7105}),
          al_list(int64_t{1}, int64_t{10}, int64_t{8}),
          al_list(int64_t{2}, int64_t{0}, int64_t{8}, int64_t{4}),
          al_list(int64_t{59}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "call-clobbered register passed in rcx to xfn_clon12f"
    ),
    al_list(
      "clo-neg-slot-prespill-reg-clobber",
      nullptr,
      xav_pol_clo_fixture_args(
        "xfn_clon16",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
        },
        std::vector<AlVal>{
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{14}, int64_t{11}, int64_t{7}, int64_t{-4}),
          al_list(int64_t{13}, int64_t{11}, int64_t{7}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{1}, int64_t{7}, int64_t{6}),
          al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{12}),
          al_list(int64_t{10}, int64_t{11}, int64_t{1}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{4}),
          al_list(int64_t{59}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "call-clobbered register passed in rcx to xfn_clon16f"
    ),
    al_list(
      "clo-neg-slot-prespill-slot-overwrite",
      nullptr,
      xav_pol_clo_fixture_args(
        "xfn_clon17",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
        },
        std::vector<AlVal>{
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{14}, int64_t{11}, int64_t{6}, int64_t{-4}),
          al_list(int64_t{13}, int64_t{11}, int64_t{6}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{2}, int64_t{11}, int64_t{7}, int64_t{12}),
          al_list(int64_t{10}, int64_t{11}, int64_t{1}),
          al_list(int64_t{5}, "ne", "rt_type_err"),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{6}),
          al_list(int64_t{1}, int64_t{7}, int64_t{6}),
          al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{2}, int64_t{0}, int64_t{10}, int64_t{4}),
          al_list(int64_t{59}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "call-clobbered register passed in rcx to xfn_clon17f"
    ),
  };
}

/// Positive regressions for x86-64 compact callee-save frames, module-local no-alloc calls, and verifier IPRA.
/// Every fixture runs under both Tier A and Tier B (`--strict-unpriv`) via `xav-run-pol-pos-loop`.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_s1_cases() {
  const auto leaf_ok = al_list(
    "xfn_s1p_leaf",
    int64_t{0},
    int64_t{80},
    true,
    al_list(
      al_list(int64_t{0}, "xfn_s1p_leaf"),
      al_list(int64_t{1}, int64_t{0}, int64_t{7}),
      al_list(int64_t{11}, int64_t{0}, int64_t{1}),
      al_list(int64_t{21})
    )
  );
  return std::vector<AlVal>{
    al_list(
      "s1-pos-compact-cs-local-ipra-sib",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1p1",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1p1"),
              al_list(int64_t{1}, int64_t{10}, int64_t{7}),
              al_list(int64_t{28}, int64_t{6}, int64_t{6}),
              al_list(int64_t{5}, "e", int64_t{90}),
              al_list(int64_t{18}, int64_t{3}),
              al_list(int64_t{1}, int64_t{3}, int64_t{2}),
              al_list(int64_t{9}, "xfn_s1p_leaf"),
              al_list(int64_t{188}, int64_t{10}, int64_t{3}, int64_t{0}),
              al_list(int64_t{19}, int64_t{3}),
              al_list(int64_t{21}),
              al_list(int64_t{0}, int64_t{90}),
              al_list(int64_t{4}, int64_t{0}, int64_t{-1}),
              al_list(int64_t{21})
            )
          ),
          leaf_ok,
        }
      )
    ),
    al_list(
      "s1-pos-compact-4cs-r12-sub8",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1p2",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1p2"),
              al_list(int64_t{18}, int64_t{3}),
              al_list(int64_t{18}, int64_t{14}),
              al_list(int64_t{18}, int64_t{15}),
              al_list(int64_t{18}, int64_t{12}),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{3}, int64_t{7}),
              al_list(int64_t{1}, int64_t{14}, int64_t{6}),
              al_list(int64_t{1}, int64_t{15}, int64_t{2}),
              al_list(int64_t{1}, int64_t{12}, int64_t{1}),
              al_list(int64_t{9}, "xfn_s1p_leaf"),
              al_list(int64_t{23}, int64_t{0}, int64_t{12}),
              al_list(int64_t{23}, int64_t{0}, int64_t{3}),
              al_list(int64_t{23}, int64_t{0}, int64_t{14}),
              al_list(int64_t{23}, int64_t{0}, int64_t{15}),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{19}, int64_t{12}),
              al_list(int64_t{19}, int64_t{15}),
              al_list(int64_t{19}, int64_t{14}),
              al_list(int64_t{19}, int64_t{3}),
              al_list(int64_t{21})
            )
          ),
          leaf_ok,
        }
      )
    ),
    al_list(
      "s1-pos-unframed-sub8-local-call",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1p3",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1p3"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{9}, int64_t{6}),
              al_list(int64_t{9}, "xfn_s1p_leaf"),
              al_list(int64_t{23}, int64_t{0}, int64_t{9}),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{21})
            )
          ),
          leaf_ok,
        }
      )
    ),
    al_list(
      "s1-pos-framed-nhr-calls-compact-r12",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1p4",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1p4"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{4}, int64_t{12}, int64_t{40}),
              al_list(int64_t{4}, int64_t{13}, int64_t{8}),
              al_list(int64_t{9}, "xfn_s1p4_sub"),
              al_list(int64_t{23}, int64_t{0}, int64_t{12}),
              al_list(int64_t{23}, int64_t{0}, int64_t{13}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1p4_sub",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1p4_sub"),
              al_list(int64_t{18}, int64_t{12}),
              al_list(int64_t{1}, int64_t{12}, int64_t{7}),
              al_list(int64_t{1}, int64_t{0}, int64_t{12}),
              al_list(int64_t{19}, int64_t{12}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "s1-pos-guarded-framed-nhr-calls-guarded-framed-nhr",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1p4b",
            int64_t{0},
            int64_t{112},
            nullptr,
            al_list(
              al_list(int64_t{0}, "xfn_s1p4b"),
              al_list(int64_t{70}, int64_t{11}, int64_t{504}),
              al_list(int64_t{22}, int64_t{4}, int64_t{11}),
              al_list(int64_t{5}, "be", "rt_sb_stack_err"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870752}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{4}, int64_t{12}, int64_t{40}),
              al_list(int64_t{9}, "xfn_s1p4b_sub"),
              al_list(int64_t{23}, int64_t{0}, int64_t{12}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1p4b_sub",
            int64_t{0},
            int64_t{112},
            nullptr,
            al_list(
              al_list(int64_t{0}, "xfn_s1p4b_sub"),
              al_list(int64_t{70}, int64_t{11}, int64_t{504}),
              al_list(int64_t{22}, int64_t{4}, int64_t{11}),
              al_list(int64_t{5}, "be", "rt_sb_stack_err"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{4}, int64_t{12}, int64_t{1}),
              al_list(int64_t{4}, int64_t{13}, int64_t{2}),
              al_list(int64_t{1}, int64_t{0}, int64_t{12}),
              al_list(int64_t{23}, int64_t{0}, int64_t{13}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "s1-pos-guarded-framed-nhr-setcc-zext",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1p4c",
            int64_t{0},
            int64_t{112},
            nullptr,
            al_list(
              al_list(int64_t{0}, "xfn_s1p4c"),
              al_list(int64_t{70}, int64_t{11}, int64_t{504}),
              al_list(int64_t{22}, int64_t{4}, int64_t{11}),
              al_list(int64_t{5}, "be", "rt_sb_stack_err"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{28}, int64_t{7}, int64_t{7}),
              al_list(int64_t{140}, "e", int64_t{13}),
              al_list(int64_t{141}, int64_t{13}),
              al_list(int64_t{1}, int64_t{0}, int64_t{13}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "s1-pos-guarded-framed-nhr-join-both-write",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1p4d",
            int64_t{0},
            int64_t{112},
            nullptr,
            al_list(
              al_list(int64_t{0}, "xfn_s1p4d"),
              al_list(int64_t{70}, int64_t{11}, int64_t{504}),
              al_list(int64_t{22}, int64_t{4}, int64_t{11}),
              al_list(int64_t{5}, "be", "rt_sb_stack_err"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{28}, int64_t{7}, int64_t{7}),
              al_list(int64_t{5}, "e", int64_t{91}),
              al_list(int64_t{140}, "ne", int64_t{13}),
              al_list(int64_t{141}, int64_t{13}),
              al_list(int64_t{7}, int64_t{92}),
              al_list(int64_t{0}, int64_t{91}),
              al_list(int64_t{4}, int64_t{13}, int64_t{2}),
              al_list(int64_t{7}, int64_t{92}),
              al_list(int64_t{0}, int64_t{92}),
              al_list(int64_t{1}, int64_t{0}, int64_t{13}),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "s1-pos-ipra-clean-preserves-r8-load",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1p5",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1p5"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{8}, int64_t{7}),
              al_list(int64_t{9}, "xfn_s1p5_clean"),
              al_list(int64_t{2}, int64_t{0}, int64_t{8}, int64_t{0}),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1p5_clean",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1p5_clean"),
              al_list(int64_t{4}, int64_t{0}, int64_t{2}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "s1-pos-ipra-no-tc-leaf-preserves-r8",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1p6",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1p6"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{8}, int64_t{7}),
              al_list(int64_t{9}, "xfn_s1p6_leaf"),
              al_list(int64_t{2}, int64_t{0}, int64_t{8}, int64_t{0}),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1p6_leaf",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1p6_leaf"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "s1-pos-jtbl-ubnd-without-ipra-call",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1p7",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1p7"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{8}, int64_t{7}),
              al_list(int64_t{31}, int64_t{8}, int64_t{1}),
              al_list(int64_t{15}, int64_t{11}, "xjtbl_s1p7"),
              al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{8}),
              al_list(int64_t{60}, int64_t{11}),
              al_list(int64_t{0}, "xjta_s1p7"),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{4}, int64_t{0}, int64_t{1}),
              al_list(int64_t{21}),
              al_list(int64_t{0}, "xjtd_s1p7"),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{4}, int64_t{0}, int64_t{2}),
              al_list(int64_t{21})
            ),
            sexp(sexp("xjtbl_s1p7", "xjta_s1p7", "xjtd_s1p7"))
          ),
        }
      )
    ),
  };
}

/// Negative security regressions attacking compact callee-save frames and unframed local-call rules.
/// Field 2 (`t`) runs each case in Tier B (`--strict-unpriv`) to match the S1 positive controls (`S1-P1..S1-P7`).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_s1_frame_cases() {
  const auto leaf_ok = al_list(
    "xfn_s1nf_leaf",
    int64_t{0},
    int64_t{80},
    true,
    al_list(
      al_list(int64_t{0}, "xfn_s1nf_leaf"),
      al_list(int64_t{4}, int64_t{0}, int64_t{1}),
      al_list(int64_t{21})
    )
  );
  return std::vector<AlVal>{
    al_list(
      "s1-neg-compact-mismatched-pop-order",
      true,
      xav_pol_dump(
        "xfn_s1n1",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n1"),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{18}, int64_t{14}),
          al_list(int64_t{4}, int64_t{3}, int64_t{1}),
          al_list(int64_t{4}, int64_t{14}, int64_t{2}),
          al_list(int64_t{19}, int64_t{3}),
          al_list(int64_t{19}, int64_t{14}),
          al_list(int64_t{21}),
        }
      ),
      "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
    ),
    al_list(
      "s1-neg-compact-pop-wrong-reg",
      true,
      xav_pol_dump(
        "xfn_s1n2",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n2"),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{4}, int64_t{3}, int64_t{1}),
          al_list(int64_t{19}, int64_t{0}),
          al_list(int64_t{21}),
        }
      ),
      "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
    ),
    al_list(
      "s1-neg-compact-overwrite-save-slot",
      true,
      xav_pol_dump(
        "xfn_s1n3",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n3"),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{4}, int64_t{3}, int64_t{1}),
          al_list(int64_t{19}, int64_t{3}),
          al_list(int64_t{21}),
        }
      ),
      "R3/R4 write overwrites saved callee-saved register slot"
    ),
    al_list(
      "s1-neg-compact-add-rsp-skip-save",
      true,
      xav_pol_dump(
        "xfn_s1n4",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n4"),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{4}, int64_t{3}, int64_t{1}),
          al_list(int64_t{11}, int64_t{4}, int64_t{8}),
          al_list(int64_t{21}),
        }
      ),
      "invalid add rsp, 8"
    ),
    al_list(
      "s1-neg-compact-stack-underflow",
      true,
      xav_pol_dump(
        "xfn_s1n5",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n5"),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{19}, int64_t{3}),
          al_list(int64_t{19}, int64_t{0}),
          al_list(int64_t{21}),
        }
      ),
      "pop underflow (rsp > 0)"
    ),
    al_list(
      "s1-neg-compact-unpopped-ret",
      true,
      xav_pol_dump(
        "xfn_s1n6",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n6"),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{4}, int64_t{3}, int64_t{1}),
          al_list(int64_t{21}),
        }
      ),
      "R3 violation: ret with non-zero rsp=-8"
    ),
    al_list(
      "s1-neg-compact-write-after-pop",
      true,
      xav_pol_dump(
        "xfn_s1n7",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n7"),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{19}, int64_t{3}),
          al_list(int64_t{4}, int64_t{3}, int64_t{1}),
          al_list(int64_t{21}),
        }
      ),
      "R3/R4 violation: write to unsaved callee-saved reg rbx"
    ),
    al_list(
      "s1-neg-compact-merge-mismatch",
      true,
      xav_pol_dump(
        "xfn_s1n8",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n8"),
          al_list(int64_t{28}, int64_t{7}, int64_t{7}),
          al_list(int64_t{5}, "e", int64_t{80}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{7}, int64_t{81}),
          al_list(int64_t{0}, int64_t{80}),
          al_list(int64_t{18}, int64_t{0}),
          al_list(int64_t{0}, int64_t{81}),
          al_list(int64_t{19}, int64_t{0}),
          al_list(int64_t{21}),
        }
      ),
      "MIR frame state mismatch at merge"
    ),
    al_list(
      "s1-neg-compact-push-rbp-after-cs",
      true,
      xav_pol_dump(
        "xfn_s1n9",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n9"),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1515870755}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{19}, int64_t{3}),
          al_list(int64_t{21}),
        }
      ),
      "non-canonical push rbp"
    ),
    al_list(
      "s1-neg-compact-r12-alloc-before-dirty",
      true,
      xav_pol_dump(
        "xfn_s1n10",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n10"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{4}, int64_t{12}, int64_t{9}),
          al_list(int64_t{4}, int64_t{7}, int64_t{16}),
          al_list(int64_t{9}, "rt_alloc"),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21}),
        }
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ),
    al_list(
      "s1-neg-framed-nhr-alloc-before-dirty",
      true,
      xav_pol_dump(
        "xfn_s1n10b",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n10b"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1515870755}),
          al_list(int64_t{12}, int64_t{4}, int64_t{24}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
          al_list(int64_t{4}, int64_t{7}, int64_t{16}),
          al_list(int64_t{9}, "rt_alloc"),
          al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "xfn_s1n10b@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
    ),
    al_list(
      "s1-neg-compact-r12-nursery-bump-before-save",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n11",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n11"),
              al_list(int64_t{11}, int64_t{12}, int64_t{16}),
              al_list(int64_t{18}, int64_t{12}),
              al_list(int64_t{19}, int64_t{12}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "unauthorized write to nursery pointer r12"
    ),
    al_list(
      "s1-neg-unframed-unaligned-call-0",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n12",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n12"),
              al_list(int64_t{9}, "xfn_s1nf_leaf"),
              al_list(int64_t{21})
            )
          ),
          leaf_ok,
        }
      ),
      "unaligned rsp=0 at unframed call"
    ),
    al_list(
      "s1-neg-unframed-unaligned-call-16",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n13",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n13"),
              al_list(int64_t{18}, int64_t{3}),
              al_list(int64_t{18}, int64_t{14}),
              al_list(int64_t{9}, "xfn_s1nf_leaf"),
              al_list(int64_t{19}, int64_t{14}),
              al_list(int64_t{19}, int64_t{3}),
              al_list(int64_t{21})
            )
          ),
          leaf_ok,
        }
      ),
      "unaligned rsp=-16 at unframed call"
    ),
    al_list(
      "s1-neg-unframed-external-call-strict",
      true,
      xav_pol_dump(
        "xfn_s1n14",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n14"),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{9}, "xfn_s1n14_ext"),
          al_list(int64_t{11}, int64_t{4}, int64_t{8}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden cross-unit call/jump under --strict-unpriv: xfn_s1n14_ext"
    ),
    al_list(
      "s1-neg-unframed-alloc-local-call",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n15",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n15"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{9}, "xfn_s1n15_alloc"),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n15_alloc",
            int64_t{1},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n15_alloc"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1}),
              al_list(int64_t{20}, int64_t{7}),
              al_list(int64_t{4}, int64_t{7}, int64_t{24}),
              al_list(int64_t{9}, "rt_alloc"),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "R4 violation: GC-capable call xfn_s1n15_alloc without counted frame header"
    ),
  };
}

/// Negative security regressions attacking IPRA clobber summaries, SIB provenance, and call-clobber soundness.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_s1_ipra_cases() {
  return std::vector<AlVal>{
    al_list(
      "s1-neg-ipra-clobbered-ptr-deref",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n16",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n16"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{8}, int64_t{7}),
              al_list(int64_t{9}, "xfn_s1n16_leaf"),
              al_list(int64_t{2}, int64_t{0}, int64_t{8}, int64_t{0}),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n16_leaf",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n16_leaf"),
              al_list(int64_t{4}, int64_t{8}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{1}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "memory access through call-clobbered register r8"
    ),
    al_list(
      "s1-neg-ipra-transitive-clobber-sib",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n17",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n17"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{10}, int64_t{7}),
              al_list(int64_t{1}, int64_t{8}, int64_t{6}),
              al_list(int64_t{9}, "xfn_s1n17_a"),
              al_list(int64_t{188}, int64_t{10}, int64_t{8}, int64_t{0}),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n17_a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(al_list(int64_t{0}, "xfn_s1n17_a"), al_list(int64_t{7}, "xfn_s1n17_b"))
          ),
          al_list(
            "xfn_s1n17_b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n17_b"),
              al_list(int64_t{4}, int64_t{8}, int64_t{99}),
              al_list(int64_t{4}, int64_t{0}, int64_t{1}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "SIB store through call-clobbered register"
    ),
    al_list(
      "s1-neg-ipra-implicit-rdx-clobber-sib",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n18",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n18"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{10}, int64_t{7}),
              al_list(int64_t{1}, int64_t{2}, int64_t{6}),
              al_list(int64_t{9}, "xfn_s1n18_mul"),
              al_list(int64_t{187}, int64_t{0}, int64_t{10}, int64_t{2}),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n18_mul",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n18_mul"),
              al_list(int64_t{1}, int64_t{0}, int64_t{7}),
              al_list(int64_t{63}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "SIB load through call-clobbered register"
    ),
    al_list(
      "s1-neg-ipra-frame-ptr-sib-launder",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n19",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n19"),
              al_list(int64_t{18}, int64_t{3}),
              al_list(int64_t{1}, int64_t{3}, int64_t{7}),
              al_list(int64_t{1}, int64_t{10}, int64_t{4}),
              al_list(int64_t{9}, "xfn_s1n19_leaf"),
              al_list(int64_t{188}, int64_t{3}, int64_t{10}, int64_t{0}),
              al_list(int64_t{19}, int64_t{3}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n19_leaf",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n19_leaf"),
              al_list(int64_t{4}, int64_t{0}, int64_t{1}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "forbidden SIB store with frame-derived index"
    ),
    al_list(
      "s1-neg-ipra-dead-not-revived-by-leaf",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n20",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n20"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{8}, int64_t{7}),
              al_list(int64_t{9}, "xfn_s1n20_clob"),
              al_list(int64_t{9}, "xfn_s1n20_clean"),
              al_list(int64_t{2}, int64_t{0}, int64_t{8}, int64_t{0}),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n20_clob",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n20_clob"),
              al_list(int64_t{4}, int64_t{8}, int64_t{1}),
              al_list(int64_t{4}, int64_t{0}, int64_t{1}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n20_clean",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n20_clean"),
              al_list(int64_t{4}, int64_t{0}, int64_t{2}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "memory access through call-clobbered register r8"
    ),
    al_list(
      "s1-neg-ipra-noop-leaf-rax-frame-launder",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n21",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n21"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{0}, int64_t{4}),
              al_list(int64_t{9}, "xfn_s1n21_noop"),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n21_noop",
            int64_t{0},
            int64_t{80},
            true,
            al_list(al_list(int64_t{0}, "xfn_s1n21_noop"), al_list(int64_t{21}))
          ),
        }
      ),
      "frame pointer passed in rax to xfn_s1n21_noop"
    ),
    al_list(
      "s1-neg-ipra-tc-callee-no-narrow",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n22",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n22"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{8}, int64_t{7}),
              al_list(int64_t{9}, "xfn_s1n22_tc"),
              al_list(int64_t{2}, int64_t{0}, int64_t{8}, int64_t{0}),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n22_tc",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n22_tc"),
              al_list(int64_t{70}, int64_t{11}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "memory access through call-clobbered register r8"
    ),
    al_list(
      "s1-neg-ipra-vzeroupper-no-narrow",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n39",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n39"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{8}, int64_t{7}),
              al_list(int64_t{9}, "xfn_s1n39_vz"),
              al_list(int64_t{2}, int64_t{0}, int64_t{8}, int64_t{0}),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n39_vz",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n39_vz"),
              al_list(int64_t{105}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "memory access through call-clobbered register r8"
    ),
    al_list(
      "s1-neg-ipra-cross-block-jtbl",
      true,
      xav_pol_jtbl_dump(
        "xfn_s1n40",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n40"),
          al_list(int64_t{31}, int64_t{7}, int64_t{1}),
          al_list(int64_t{15}, int64_t{11}, "xjtbl_s1n40"),
          al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{7}),
          al_list(int64_t{0}, int64_t{90}),
          al_list(int64_t{60}, int64_t{11}),
          al_list(int64_t{0}, "xjta_s1n40"),
          al_list(int64_t{4}, int64_t{0}, int64_t{1}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, "xjtd_s1n40"),
          al_list(int64_t{4}, int64_t{0}, int64_t{2}),
          al_list(int64_t{21}),
        },
        sexp(sexp("xjtbl_s1n40", "xjta_s1n40", "xjtd_s1n40"))
      ),
      "forbidden indirect jmp-r to local code label"
    ),
    al_list(
      "s1-neg-ipra-ubnds-cleared-across-call",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n41",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n41"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{8}, int64_t{7}),
              al_list(int64_t{31}, int64_t{8}, int64_t{1}),
              al_list(int64_t{9}, "xfn_s1n41_leaf"),
              al_list(int64_t{15}, int64_t{11}, "xjtbl_s1n41"),
              al_list(int64_t{44}, int64_t{11}, int64_t{11}, int64_t{8}),
              al_list(int64_t{60}, int64_t{11}),
              al_list(int64_t{0}, "xjta_s1n41"),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{4}, int64_t{0}, int64_t{1}),
              al_list(int64_t{21}),
              al_list(int64_t{0}, "xjtd_s1n41"),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{4}, int64_t{0}, int64_t{2}),
              al_list(int64_t{21})
            ),
            sexp(sexp("xjtbl_s1n41", "xjta_s1n41", "xjtd_s1n41"))
          ),
          al_list(
            "xfn_s1n41_leaf",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n41_leaf"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "not proven in [0, 2)"
    ),
  };
}

/// R2 adversarial hardening negatives covering H-new-1 (compact tk=2 traps), C1 (push/pop/push and dead-block pop),
/// R2-H1 (compact calling rt-nhr-safe helpers directly/transitively), and R2-M1 (arbitrary framed spill & compact read).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_s1_r2_cases() {
  return std::vector<AlVal>{
    al_list(
      "s1-neg-r2-compact-direct-tk2-trap",
      true,
      xav_pol_dump(
        "xfn_s1n42",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n42"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{4}, int64_t{12}, int64_t{9}),
          al_list(int64_t{9}, "rt_type_err"),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21}),
        }
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ),
    al_list(
      "s1-neg-r2-compact-calls-tk2-sibling",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n42b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n42b"),
              al_list(int64_t{18}, int64_t{12}),
              al_list(int64_t{4}, int64_t{12}, int64_t{9}),
              al_list(int64_t{9}, "xfn_s1n42b_te"),
              al_list(int64_t{19}, int64_t{12}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n42b_te",
            int64_t{0},
            int64_t{80},
            true,
            al_list(al_list(int64_t{0}, "xfn_s1n42b_te"), al_list(int64_t{7}, "rt_type_err"))
          ),
        }
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ),
    al_list(
      "s1-neg-r3-b1-framed-calls-compact-tk2-pruned",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n42c_top",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n42c_top"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870755}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{13}),
              al_list(int64_t{4}, int64_t{12}, int64_t{1}),
              al_list(int64_t{9}, "xfn_s1n42c_mid"),
              al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{13}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n42c_mid",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n42c_mid"),
              al_list(int64_t{18}, int64_t{12}),
              al_list(int64_t{4}, int64_t{12}, int64_t{2}),
              al_list(int64_t{9}, "xfn_s1n42c_bot"),
              al_list(int64_t{19}, int64_t{12}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n42c_bot",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n42c_bot"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1515870752}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
              al_list(int64_t{7}, "rt_type_err")
            )
          ),
        }
      ),
      "xfn_s1n42c_top@3: R4 violation: no-heap-regs frame header push-i 1515870755 outside no-heap-regs function"
    ),
    al_list(
      "s1-neg-r2-compact-push-pop-push-r12",
      true,
      xav_pol_dump(
        "xfn_s1n43",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n43"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{4}, int64_t{12}, int64_t{1}),
          al_list(int64_t{19}, int64_t{0}),
          al_list(int64_t{21}),
        }
      ),
      "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
    ),
    al_list(
      "s1-neg-r2-compact-dead-block-pop-r12",
      true,
      xav_pol_dump(
        "xfn_s1n44",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n44"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{4}, int64_t{12}, int64_t{1}),
          al_list(int64_t{19}, int64_t{0}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{90}),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21}),
        }
      ),
      "R3/R4 violation: compact pop reg mismatch for saved callee-saved slot"
    ),
    al_list(
      "s1-neg-r2-compact-calls-rt-nhr-safe-sibling",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_s1n45",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n45"),
              al_list(int64_t{18}, int64_t{12}),
              al_list(int64_t{4}, int64_t{12}, int64_t{9}),
              al_list(int64_t{9}, "xfn_s1n45_car"),
              al_list(int64_t{19}, int64_t{12}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_s1n45_car",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_s1n45_car"),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{9}, "rt_b_car"),
              al_list(int64_t{11}, int64_t{4}, int64_t{8}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ),
    al_list(
      "s1-neg-r2-compact-direct-rt-nhr-safe",
      true,
      xav_pol_dump(
        "xfn_s1n45b",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n45b"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{4}, int64_t{12}, int64_t{9}),
          al_list(int64_t{9}, "rt_b_car"),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21}),
        }
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ),
    al_list(
      "s1-neg-r2-framed-arbitrary-r12-spill",
      true,
      xav_pol_dump(
        "xfn_s1n46",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n46"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1515870752}),
          al_list(int64_t{12}, int64_t{4}, int64_t{40}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{12}),
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-32}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "R4 violation: read of unsaved/uninitialized heap reg r12 in no-heap-regs function"
    ),
    al_list(
      "s1-neg-r2-compact-read-saved-r12-slot",
      true,
      xav_pol_dump(
        "xfn_s1n47",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n47"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{0}),
          al_list(int64_t{19}, int64_t{12}),
          al_list(int64_t{21}),
        }
      ),
      "R4 violation: unframed read of saved heap-register slot"
    ),
    al_list(
      "s1-neg-r3-compact-read-saved-r13-slot-off8",
      true,
      xav_pol_dump(
        "xfn_s1n47b",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n47b"),
          al_list(int64_t{18}, int64_t{13}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{2}, int64_t{0}, int64_t{4}, int64_t{8}),
          al_list(int64_t{19}, int64_t{3}),
          al_list(int64_t{19}, int64_t{13}),
          al_list(int64_t{21}),
        }
      ),
      "R4 violation: unframed read of saved heap-register slot"
    ),
    al_list(
      "s1-neg-r2-unframed-push-r12-pop-rax-leak",
      true,
      xav_pol_dump(
        "xfn_s1n48",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_s1n48"),
          al_list(int64_t{18}, int64_t{12}),
          al_list(int64_t{19}, int64_t{0}),
          al_list(int64_t{21}),
        }
      ),
      "R4 violation: unframed push of heap register r12 outside no-heap-regs function"
    ),
  };
}

/// Positive ISR callee-save exemption regressions: saving/reloading caller-saved GPRs (never rax, zero gs: ops) in
/// entry block / epilogue tail does not mark those registers live-on-entry for callers.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_isr_cases() {
  return std::vector<AlVal>{
    al_list(
      "isr-pos-save-reload-caller-saved",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_isrp1a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_isrp1a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{4}, int64_t{6}, int64_t{7}),
              al_list(int64_t{9}, "rt_b_cons"),
              al_list(int64_t{4}, int64_t{7}, int64_t{8}),
              al_list(int64_t{9}, "xfn_isrp1b"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_isrp1b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_isrp1b"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{24}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{1}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-32}, int64_t{10}),
              al_list(int64_t{1}, int64_t{0}, int64_t{7}),
              al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{-24}),
              al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-32}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
  };
}

/// Build one x86-64 negative case where caller passes `rsp` in exempt GPR `(reg . rname)` and callee tries to launder
/// the saved slot via `pop rcx` before epilogue reload.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_isr_pop_fp_cases(std::vector<AlVal> regs) {
  if (al_list_empty(regs)) {
    return {};
  } else {
    const auto r = al_head(al_head(regs));
    const auto rn = al_tail(al_head(regs));
    const auto fa = al_cat("xfn_isrfpa_", rn);
    const auto fb = al_cat("xfn_isrfpb_", rn);
    const auto pop_r = ((r == int64_t{1}) ? int64_t{2} : int64_t{1});
    return al_cons(al_list(
      al_cat("isr-neg-pop-fp-", rn),
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            fa,
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, fa),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, r, int64_t{4}),
              al_list(int64_t{9}, fb),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            fb,
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, fb),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{16}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, r),
              al_list(int64_t{19}, pop_r),
              al_list(int64_t{4}, int64_t{6}, int64_t{4919}),
              al_list(int64_t{3}, pop_r, int64_t{16}, int64_t{6}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{2}, r, int64_t{5}, int64_t{-16}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      al_if((r == int64_t{10}), [&]() { return al_cat("function ", fb, " reads r10 as its closure environment"); }, [&]() { return al_cat("frame pointer passed in ", rn, " to ", fb); })
    ), xav_pol_neg_isr_pop_fp_cases(al_tail(regs)));
  }
}

/// Negative ISR callee-save exemption regressions: rax, multi-value (gs:[216]), and pop laundering of r10 and frame
/// pointers across all 8 exempt GPRs must never bypass liveness checks.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_isr_cases() {
  return al_append(al_list(
    al_list(
      "isr-neg-save-reload-rax",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_isrn1a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_isrn1a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{0}, int64_t{4}),
              al_list(int64_t{9}, "xfn_isrn1b"),
              al_list(int64_t{1}, int64_t{7}, int64_t{0}),
              al_list(int64_t{1}, int64_t{6}, int64_t{0}),
              al_list(int64_t{9}, "rt_b_cons"),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_isrn1b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_isrn1b"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
              al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "frame pointer passed in rax to xfn_isrn1b"
    ),
    al_list(
      "isr-neg-save-reload-mv-rdx",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_isrn2a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_isrn2a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{2}, int64_t{4}),
              al_list(int64_t{9}, "xfn_isrn2b"),
              al_list(int64_t{1}, int64_t{7}, int64_t{0}),
              al_list(int64_t{1}, int64_t{6}, int64_t{2}),
              al_list(int64_t{9}, "rt_b_cons"),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_isrn2b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_isrn2b"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{2}),
              al_list(int64_t{4}, int64_t{2}, int64_t{8}),
              al_list(int64_t{4}, int64_t{0}, int64_t{8}),
              al_list(int64_t{4}, int64_t{11}, int64_t{2}),
              al_list(int64_t{71}, int64_t{216}, int64_t{11}),
              al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{16}),
              al_list(int64_t{71}, int64_t{224}, int64_t{11}),
              al_list(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "frame pointer passed in rdx to xfn_isrn2b"
    ),
    al_list(
      "isr-neg-pop-r10-clo",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_isrn3a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_isrn3a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{10}, int64_t{4096}),
              al_list(int64_t{9}, "xfn_isrn3b"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_isrn3b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_isrn3b"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{16}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{10}),
              al_list(int64_t{19}, int64_t{1}),
              al_list(int64_t{2}, int64_t{2}, int64_t{1}, int64_t{36}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "reads r10"
    )
  ), xav_pol_neg_isr_pop_fp_cases(
    sexp(
      al_cons(int64_t{1}, "rcx"),
      al_cons(int64_t{2}, "rdx"),
      al_cons(int64_t{6}, "rsi"),
      al_cons(int64_t{7}, "rdi"),
      al_cons(int64_t{8}, "r8"),
      al_cons(int64_t{9}, "r9"),
      al_cons(int64_t{10}, "r10"),
      al_cons(int64_t{11}, "r11")
    )
  ));
}

/// Positive regressions for the three sound IR-verifier refinements: (a) `and r, imm; je` zero-equality refinement,
/// (b) aligned 8-byte `movsd` store overwriting a `'clob` spill slot, and (c) signed `cmp r, imm; jcc` proving `r != 7`
/// clearing nil-only `nfx` (when `cd.ptr60` is clear).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_fp3_cases() {
  return std::vector<AlVal>{
    al_list(
      "fp3-pos-and-ri-je-zero",
      true,
      xav_pol_dump(
        "xfn_fp3p1",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3p1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{1}, int64_t{6}, int64_t{7}),
          al_list(int64_t{31}, int64_t{6}, int64_t{7}),
          al_list(int64_t{5}, "e", int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "fp3-pos-movsd-overwrite-clob",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_fp3p2a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_fp3p2a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{32}),
              al_list(int64_t{9}, "xfn_fp3p2b"),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{6}),
              al_list(int64_t{96}, int64_t{5}, int64_t{-16}, int64_t{0}),
              al_list(int64_t{95}, int64_t{1}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_fp3p2b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_fp3p2b"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "fp3-pos-nonnil-cmp-lea-extra-arg",
      true,
      xav_pol_dump(
        "xfn_fp3p3",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3p3"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{4}, int64_t{1}, int64_t{16}),
          al_list(int64_t{10}, int64_t{7}, int64_t{0}),
          al_list(int64_t{5}, "e", int64_t{8}),
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{0}, int64_t{8}),
          al_list(int64_t{10}, int64_t{1}, int64_t{8}),
          al_list(int64_t{5}, "l", int64_t{9}),
          al_list(int64_t{14}, int64_t{0}, int64_t{1}, int64_t{-8}),
          al_list(int64_t{71}, int64_t{512}, int64_t{0}),
          al_list(int64_t{150}, int64_t{200}, int64_t{1}),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "fp3-pos-nonnil-je7-fall",
      true,
      xav_pol_dump(
        "xfn_fp3p4",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3p4"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{4}, int64_t{1}, int64_t{16}),
          al_list(int64_t{10}, int64_t{7}, int64_t{0}),
          al_list(int64_t{5}, "e", int64_t{8}),
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{0}, int64_t{8}),
          al_list(int64_t{10}, int64_t{1}, int64_t{7}),
          al_list(int64_t{5}, "e", int64_t{10}),
          al_list(int64_t{14}, int64_t{0}, int64_t{1}, int64_t{-8}),
          al_list(int64_t{71}, int64_t{512}, int64_t{0}),
          al_list(int64_t{150}, int64_t{200}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{10}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "fp3-pos-nonnil-jg6-fall",
      true,
      xav_pol_dump(
        "xfn_fp3p5",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3p5"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{4}, int64_t{1}, int64_t{16}),
          al_list(int64_t{10}, int64_t{7}, int64_t{0}),
          al_list(int64_t{5}, "e", int64_t{8}),
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{0}, int64_t{8}),
          al_list(int64_t{10}, int64_t{1}, int64_t{6}),
          al_list(int64_t{5}, "g", int64_t{10}),
          al_list(int64_t{14}, int64_t{0}, int64_t{1}, int64_t{-8}),
          al_list(int64_t{71}, int64_t{512}, int64_t{0}),
          al_list(int64_t{150}, int64_t{200}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{10}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "fp3-pos-nonnil-je7-trap-target",
      true,
      xav_pol_dump(
        "xfn_fp3p6",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3p6"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{4}, int64_t{1}, int64_t{16}),
          al_list(int64_t{10}, int64_t{7}, int64_t{0}),
          al_list(int64_t{5}, "e", int64_t{8}),
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{0}, int64_t{8}),
          al_list(int64_t{10}, int64_t{1}, int64_t{7}),
          al_list(int64_t{5}, "e", "rt_fx_ovf"),
          al_list(int64_t{14}, int64_t{0}, int64_t{1}, int64_t{-8}),
          al_list(int64_t{71}, int64_t{512}, int64_t{0}),
          al_list(int64_t{150}, int64_t{200}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "fp3-pos-and-ri-jne-fall",
      true,
      xav_pol_dump(
        "xfn_fp3p7",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3p7"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{1}, int64_t{6}, int64_t{7}),
          al_list(int64_t{31}, int64_t{6}, int64_t{7}),
          al_list(int64_t{5}, "ne", int64_t{9}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "fp3-pos-and-ri-copy-fx7",
      true,
      xav_pol_dump(
        "xfn_fp3p8",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3p8"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{1}, int64_t{1}, int64_t{7}),
          al_list(int64_t{1}, int64_t{2}, int64_t{1}),
          al_list(int64_t{31}, int64_t{2}, int64_t{7}),
          al_list(int64_t{5}, "e", int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{23}, int64_t{1}, int64_t{1}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "fp3-pos-and-ri-setcc-movzx-jne",
      true,
      xav_pol_dump(
        "xfn_fp3p9",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3p9"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{1}, int64_t{1}, int64_t{7}),
          al_list(int64_t{1}, int64_t{2}, int64_t{1}),
          al_list(int64_t{31}, int64_t{2}, int64_t{7}),
          al_list(int64_t{140}, "e", int64_t{6}),
          al_list(int64_t{141}, int64_t{6}),
          al_list(int64_t{5}, "ne", int64_t{9}),
          al_list(int64_t{23}, int64_t{1}, int64_t{1}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "fp3-pos-fx-guard-slot-intervening-load",
      true,
      xav_pol_dump(
        "xfn_fp3p10",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3p10"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{6}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{7}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-56}),
          al_list(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{-48}),
          al_list(int64_t{13}, int64_t{1}, int64_t{7}),
          al_list(int64_t{5}, "ne", int64_t{9}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
          al_list(int64_t{12}, int64_t{0}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
  };
}

/// Companion negative cases for `and r, 7; setcc; movzx; jcc` copy-clobber and `xav-fx-guard-slot` intervening
/// store / register-clobber boundaries.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_fp3b_cases() {
  return std::vector<AlVal>{
    al_list(
      "fp3-neg-and-ri-setcc-clobbers-copy",
      true,
      xav_pol_dump(
        "xfn_fp3n3b",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n3b"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{1}, int64_t{1}, int64_t{7}),
          al_list(int64_t{1}, int64_t{2}, int64_t{1}),
          al_list(int64_t{31}, int64_t{2}, int64_t{7}),
          al_list(int64_t{140}, "e", int64_t{1}),
          al_list(int64_t{141}, int64_t{1}),
          al_list(int64_t{5}, "ne", int64_t{9}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "R1 violation"
    ),
    al_list(
      "fp3-neg-fx-guard-slot-intervening-store",
      true,
      xav_pol_dump(
        "xfn_fp3n3c",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n3c"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{7}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-56}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{6}),
          al_list(int64_t{13}, int64_t{1}, int64_t{7}),
          al_list(int64_t{5}, "ne", int64_t{9}),
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
          al_list(int64_t{12}, int64_t{0}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "R1 violation"
    ),
    al_list(
      "fp3-neg-fx-guard-slot-intervening-clobber-tr",
      true,
      xav_pol_dump(
        "xfn_fp3n3d",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n3d"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-56}, int64_t{6}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-64}, int64_t{7}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-56}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-64}),
          al_list(int64_t{13}, int64_t{1}, int64_t{7}),
          al_list(int64_t{5}, "ne", int64_t{9}),
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-56}),
          al_list(int64_t{12}, int64_t{0}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "R1 violation"
    ),
  };
}

/// Crafted adversarial negatives ensuring none of the three IR-verifier refinements (a/b/c) can be bypassed.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_fp3_cases() {
  return std::vector<AlVal>{
    al_list(
      "fp3-neg-and-ri-wrong-polarity",
      true,
      xav_pol_dump(
        "xfn_fp3n1",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{1}, int64_t{6}, int64_t{7}),
          al_list(int64_t{31}, int64_t{6}, int64_t{7}),
          al_list(int64_t{5}, "e", int64_t{9}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "R1 violation"
    ),
    al_list(
      "fp3-neg-and-ri-copy-not-refined",
      true,
      xav_pol_dump(
        "xfn_fp3n2",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n2"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{4}, int64_t{2}, int64_t{8}),
          al_list(int64_t{31}, int64_t{2}, int64_t{1}),
          al_list(int64_t{1}, int64_t{6}, int64_t{2}),
          al_list(int64_t{31}, int64_t{6}, int64_t{8}),
          al_list(int64_t{5}, "e", int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{2}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "R1 violation"
    ),
    al_list(
      "fp3-neg-and-ri-retaddr-adr",
      true,
      xav_pol_dump(
        "xfn_fp3n3",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n3"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
          al_list(int64_t{31}, int64_t{0}, int64_t{-8}),
          al_list(int64_t{5}, "e", int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "R1 violation"
    ),
    al_list(
      "fp3-neg-clob-movsd-load",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_fp3n4a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_fp3n4a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{32}),
              al_list(int64_t{9}, "xfn_fp3n4b"),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{6}),
              al_list(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_fp3n4b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_fp3n4b"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "partial, vector or atomic access to a call-clobbered spill slot"
    ),
    al_list(
      "fp3-neg-clob-movsd-unaligned",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_fp3n5a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_fp3n5a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{32}),
              al_list(int64_t{9}, "xfn_fp3n5b"),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
              al_list(int64_t{96}, int64_t{5}, int64_t{-20}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_fp3n5b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_fp3n5b"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "partial, vector or atomic access to a call-clobbered spill slot"
    ),
    al_list(
      "fp3-neg-clob-movsd-reload-gpr-root",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_fp3n6a",
            int64_t{2},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_fp3n6a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{2}),
              al_list(int64_t{18}, int64_t{3}),
              al_list(int64_t{20}, int64_t{7}),
              al_list(int64_t{12}, int64_t{4}, int64_t{64}),
              al_list(int64_t{9}, "xfn_fp3n6b"),
              al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{6}),
              al_list(int64_t{96}, int64_t{5}, int64_t{-40}, int64_t{0}),
              al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-40}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
              al_list(int64_t{9}, "rt_b_cons"),
              al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_fp3n6b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_fp3n6b"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "R1 violation"
    ),
    al_list(
      "fp3-neg-clob-movsd-k57-adr",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_fp3n7a",
            int64_t{2},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_fp3n7a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{2}),
              al_list(int64_t{18}, int64_t{3}),
              al_list(int64_t{20}, int64_t{7}),
              al_list(int64_t{12}, int64_t{4}, int64_t{64}),
              al_list(int64_t{9}, "xfn_fp3n7b"),
              al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{6}),
              al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{8}),
              al_list(int64_t{79}, int64_t{0}, int64_t{1}),
              al_list(int64_t{96}, int64_t{5}, int64_t{-40}, int64_t{0}),
              al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-40}),
              al_list(int64_t{35}, int64_t{0}, int64_t{3}),
              al_list(int64_t{34}, int64_t{0}, int64_t{3}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
              al_list(int64_t{9}, "rt_b_cons"),
              al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_fp3n7b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_fp3n7b"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      "R1 violation"
    ),
    al_list(
      "fp3-neg-nonnil-heap-ptr-cmp8",
      true,
      xav_pol_dump(
        "xfn_fp3n8",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n8"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{10}, int64_t{0}, int64_t{8}),
          al_list(int64_t{5}, "l", int64_t{9}),
          al_list(int64_t{14}, int64_t{1}, int64_t{0}, int64_t{-8}),
          al_list(int64_t{71}, int64_t{512}, int64_t{1}),
          al_list(int64_t{150}, int64_t{200}, int64_t{1}),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ),
    al_list(
      "fp3-neg-nonnil-sym-ptr-cmp8",
      true,
      xav_pol_dump(
        "xfn_fp3n9",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n9"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{16}, int64_t{0}, "xsym_1"),
          al_list(int64_t{10}, int64_t{0}, int64_t{8}),
          al_list(int64_t{5}, "l", int64_t{9}),
          al_list(int64_t{14}, int64_t{1}, int64_t{0}, int64_t{-8}),
          al_list(int64_t{71}, int64_t{512}, int64_t{1}),
          al_list(int64_t{150}, int64_t{200}, int64_t{1}),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ),
    al_list(
      "fp3-neg-nonnil-wrong-bound-cmp7",
      true,
      xav_pol_dump(
        "xfn_fp3n10",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n10"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{10}, int64_t{0}, int64_t{7}),
          al_list(int64_t{5}, "l", int64_t{9}),
          al_list(int64_t{14}, int64_t{1}, int64_t{0}, int64_t{-8}),
          al_list(int64_t{71}, int64_t{512}, int64_t{1}),
          al_list(int64_t{150}, int64_t{200}, int64_t{1}),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ),
    al_list(
      "fp3-neg-nonnil-wrong-polarity-jge",
      true,
      xav_pol_dump(
        "xfn_fp3n11",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n11"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{10}, int64_t{0}, int64_t{8}),
          al_list(int64_t{5}, "ge", int64_t{9}),
          al_list(int64_t{14}, int64_t{1}, int64_t{0}, int64_t{-8}),
          al_list(int64_t{71}, int64_t{512}, int64_t{1}),
          al_list(int64_t{150}, int64_t{200}, int64_t{1}),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ),
    al_list(
      "fp3-neg-nonnil-je7-target",
      true,
      xav_pol_dump(
        "xfn_fp3n12",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n12"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{4}, int64_t{1}, int64_t{16}),
          al_list(int64_t{10}, int64_t{7}, int64_t{0}),
          al_list(int64_t{5}, "e", int64_t{8}),
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{0}, int64_t{8}),
          al_list(int64_t{10}, int64_t{1}, int64_t{7}),
          al_list(int64_t{5}, "e", int64_t{10}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{10}),
          al_list(int64_t{14}, int64_t{0}, int64_t{1}, int64_t{-8}),
          al_list(int64_t{71}, int64_t{512}, int64_t{0}),
          al_list(int64_t{150}, int64_t{200}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ),
    al_list(
      "fp3-neg-nonnil-jle7-target",
      true,
      xav_pol_dump(
        "xfn_fp3n13",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n13"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{4}, int64_t{1}, int64_t{16}),
          al_list(int64_t{10}, int64_t{7}, int64_t{0}),
          al_list(int64_t{5}, "e", int64_t{8}),
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{0}, int64_t{8}),
          al_list(int64_t{10}, int64_t{1}, int64_t{7}),
          al_list(int64_t{5}, "le", int64_t{10}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{10}),
          al_list(int64_t{14}, int64_t{0}, int64_t{1}, int64_t{-8}),
          al_list(int64_t{71}, int64_t{512}, int64_t{0}),
          al_list(int64_t{150}, int64_t{200}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ),
    al_list(
      "fp3-neg-nonnil-jg7-fall",
      true,
      xav_pol_dump(
        "xfn_fp3n14",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n14"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{4}, int64_t{1}, int64_t{16}),
          al_list(int64_t{10}, int64_t{7}, int64_t{0}),
          al_list(int64_t{5}, "e", int64_t{8}),
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{0}, int64_t{8}),
          al_list(int64_t{10}, int64_t{1}, int64_t{7}),
          al_list(int64_t{5}, "g", int64_t{10}),
          al_list(int64_t{14}, int64_t{0}, int64_t{1}, int64_t{-8}),
          al_list(int64_t{71}, int64_t{512}, int64_t{0}),
          al_list(int64_t{150}, int64_t{200}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{10}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ),
    al_list(
      "fp3-neg-nonnil-jge7-target",
      true,
      xav_pol_dump(
        "xfn_fp3n15",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n15"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{4}, int64_t{1}, int64_t{16}),
          al_list(int64_t{10}, int64_t{7}, int64_t{0}),
          al_list(int64_t{5}, "e", int64_t{8}),
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{0}, int64_t{8}),
          al_list(int64_t{10}, int64_t{1}, int64_t{7}),
          al_list(int64_t{5}, "ge", int64_t{10}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{10}),
          al_list(int64_t{14}, int64_t{0}, int64_t{1}, int64_t{-8}),
          al_list(int64_t{71}, int64_t{512}, int64_t{0}),
          al_list(int64_t{150}, int64_t{200}, int64_t{1}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "raw word stored into the GC-scanned extra-args gs:[512..8704)"
    ),
    al_list(
      "fp3-neg-and-ri-jne-target",
      true,
      xav_pol_dump(
        "xfn_fp3n16",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_fp3n16"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{1}, int64_t{6}, int64_t{7}),
          al_list(int64_t{31}, int64_t{6}, int64_t{7}),
          al_list(int64_t{5}, "ne", int64_t{9}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{6}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "R1 violation"
    ),
  };
}

/// A caller passing `rdi` = fixnum 1 (and `pre`, extra setup before it) and directly calling `callee`, whose leaf body
/// `pair` computes a clz-style value into `d` from rdi (r11 = 127) and returns it tagged.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_bsx_dump(std::string caller, std::string callee, std::vector<AlVal> pre, std::vector<AlVal> pair, int64_t d) {
  return xav_pol_fns_dump(
    std::vector<AlVal>{
      al_list(
        caller,
        int64_t{0},
        int64_t{80},
        true,
        al_append(al_list(
          al_list(int64_t{0}, caller),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{16})
        ), al_append(pre, al_list(
          al_list(int64_t{4}, int64_t{7}, int64_t{8}),
          al_list(int64_t{9}, callee),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )))
      ),
      al_list(
        callee,
        int64_t{0},
        int64_t{80},
        true,
        al_append(al_list(al_list(int64_t{0}, callee), al_list(int64_t{4}, int64_t{11}, int64_t{127})), al_append(pair, al_list(
          al_list(int64_t{33}, d, int64_t{63}),
          al_list(int64_t{1}, int64_t{0}, d),
          al_list(int64_t{35}, int64_t{0}, int64_t{3}),
          al_list(int64_t{21})
        )))
      ),
    }
  );
}

/// Positives: `bsf`/`bsr d, s` + `cmove d, t` (the x86-64 clz/ctz lowering) fully defines `d`, so a destination r10 does
/// not make its function a closure-environment reader and a destination argument register is not passed by its callers.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_bsx_cases() {
  return std::vector<AlVal>{
    al_list(
      "bsx-pos-bsr-cmove-r10-direct-call",
      true,
      xav_pol_bsx_dump(
        "xfn_bsxp1a",
        "xfn_bsxp1b",
        {},
        std::vector<AlVal>{
          al_list(int64_t{139}, int64_t{10}, int64_t{7}),
          al_list(int64_t{76}, "e", int64_t{10}, int64_t{11}),
        },
        int64_t{10}
      )
    ),
    al_list(
      "bsx-pos-bsf-cmove-r10-direct-call",
      true,
      xav_pol_bsx_dump(
        "xfn_bsxp2a",
        "xfn_bsxp2b",
        {},
        std::vector<AlVal>{
          al_list(int64_t{78}, int64_t{10}, int64_t{7}),
          al_list(int64_t{76}, "e", int64_t{10}, int64_t{11}),
        },
        int64_t{10}
      )
    ),
    al_list(
      "bsx-pos-bsr-cmove-rsi-frame-ptr-not-passed",
      true,
      xav_pol_bsx_dump(
        "xfn_bsxp3a",
        "xfn_bsxp3b",
        std::vector<AlVal>{al_list(int64_t{1}, int64_t{6}, int64_t{5})},
        std::vector<AlVal>{
          al_list(int64_t{139}, int64_t{6}, int64_t{7}),
          al_list(int64_t{76}, "e", int64_t{6}, int64_t{11}),
        },
        int64_t{6}
      )
    ),
  };
}

/// Negatives: every variant of the pair that lets the old destination survive (or reads it) still reads it on entry.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_bsx_cases() {
  return std::vector<AlVal>{
    al_list(
      "bsx-neg-cmovne-keeps-r10",
      true,
      xav_pol_bsx_dump(
        "xfn_bsxn1a",
        "xfn_bsxn1b",
        {},
        std::vector<AlVal>{
          al_list(int64_t{139}, int64_t{10}, int64_t{7}),
          al_list(int64_t{76}, "ne", int64_t{10}, int64_t{11}),
        },
        int64_t{10}
      ),
      "xfn_bsxn1a@6: function xfn_bsxn1b reads r10 as its closure environment"
    ),
    al_list(
      "bsx-neg-src-is-dst",
      true,
      xav_pol_bsx_dump(
        "xfn_bsxn2a",
        "xfn_bsxn2b",
        {},
        std::vector<AlVal>{
          al_list(int64_t{139}, int64_t{10}, int64_t{10}),
          al_list(int64_t{76}, "e", int64_t{10}, int64_t{11}),
        },
        int64_t{10}
      ),
      "xfn_bsxn2a@6: function xfn_bsxn2b reads r10 as its closure environment"
    ),
    al_list(
      "bsx-neg-cmove-src-is-dst",
      true,
      xav_pol_bsx_dump(
        "xfn_bsxn3a",
        "xfn_bsxn3b",
        {},
        std::vector<AlVal>{
          al_list(int64_t{78}, int64_t{10}, int64_t{7}),
          al_list(int64_t{76}, "e", int64_t{10}, int64_t{10}),
        },
        int64_t{10}
      ),
      "xfn_bsxn3a@6: function xfn_bsxn3b reads r10 as its closure environment"
    ),
    al_list(
      "bsx-neg-flags-rewritten-between",
      true,
      xav_pol_bsx_dump(
        "xfn_bsxn4a",
        "xfn_bsxn4b",
        {},
        std::vector<AlVal>{
          al_list(int64_t{139}, int64_t{10}, int64_t{7}),
          al_list(int64_t{10}, int64_t{6}, int64_t{0}),
          al_list(int64_t{76}, "e", int64_t{10}, int64_t{11}),
        },
        int64_t{10}
      ),
      "xfn_bsxn4a@6: function xfn_bsxn4b reads r10 as its closure environment"
    ),
    al_list(
      "bsx-neg-cmove-first",
      true,
      xav_pol_bsx_dump(
        "xfn_bsxn5a",
        "xfn_bsxn5b",
        {},
        std::vector<AlVal>{
          al_list(int64_t{76}, "e", int64_t{10}, int64_t{11}),
          al_list(int64_t{139}, int64_t{10}, int64_t{7}),
        },
        int64_t{10}
      ),
      "xfn_bsxn5a@6: function xfn_bsxn5b reads r10 as its closure environment"
    ),
    al_list(
      "bsx-neg-cmove-other-dst",
      true,
      xav_pol_bsx_dump(
        "xfn_bsxn6a",
        "xfn_bsxn6b",
        {},
        std::vector<AlVal>{
          al_list(int64_t{78}, int64_t{10}, int64_t{7}),
          al_list(int64_t{76}, "e", int64_t{6}, int64_t{11}),
        },
        int64_t{10}
      ),
      "xfn_bsxn6a@6: function xfn_bsxn6b reads r10 as its closure environment"
    ),
    al_list(
      "bsx-neg-cmovne-frame-ptr-passed",
      true,
      xav_pol_bsx_dump(
        "xfn_bsxn7a",
        "xfn_bsxn7b",
        std::vector<AlVal>{al_list(int64_t{1}, int64_t{6}, int64_t{5})},
        std::vector<AlVal>{
          al_list(int64_t{139}, int64_t{6}, int64_t{7}),
          al_list(int64_t{76}, "ne", int64_t{6}, int64_t{11}),
        },
        int64_t{6}
      ),
      "xfn_bsxn7a@7: frame pointer passed in rsi to xfn_bsxn7b"
    ),
    al_list(
      "bsx-neg-src-reads-frame-ptr",
      true,
      xav_pol_bsx_dump(
        "xfn_bsxn8a",
        "xfn_bsxn8b",
        std::vector<AlVal>{al_list(int64_t{1}, int64_t{6}, int64_t{5})},
        std::vector<AlVal>{
          al_list(int64_t{139}, int64_t{0}, int64_t{6}),
          al_list(int64_t{76}, "e", int64_t{0}, int64_t{11}),
        },
        int64_t{0}
      ),
      "xfn_bsxn8a@7: frame pointer passed in rsi to xfn_bsxn8b"
    ),
    al_list(
      "bsx-neg-cmove-src-reads-frame-ptr",
      true,
      xav_pol_bsx_dump(
        "xfn_bsxn9a",
        "xfn_bsxn9b",
        std::vector<AlVal>{al_list(int64_t{1}, int64_t{6}, int64_t{5})},
        std::vector<AlVal>{
          al_list(int64_t{78}, int64_t{0}, int64_t{7}),
          al_list(int64_t{76}, "e", int64_t{0}, int64_t{6}),
        },
        int64_t{0}
      ),
      "xfn_bsxn9a@7: frame pointer passed in rsi to xfn_bsxn9b"
    ),
  };
}

/// Caller passing a dead rcx, clobbered by its call to the TC-reading (so not IPRA-clean) `xfn_tsv_clob`, to callee
/// `cb`, whose body `insts` runs inside a `push rbp; mov rbp, rsp; push 0; sub rsp, 24` frame after it parks rcx in
/// [rbp-16]; `xfn_tsv_leaf` reads no argument.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_tsv_pair(std::string ca, std::string cb, std::vector<AlVal> insts) {
  return xav_pol_fns_dump(
    std::vector<AlVal>{
      al_list(
        ca,
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, ca),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "xfn_tsv_clob"),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{9}, cb),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      al_list(
        cb,
        int64_t{0},
        int64_t{80},
        true,
        al_append(al_list(
          al_list(int64_t{0}, cb),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{24}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{1})
        ), al_append(insts, al_list(
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )))
      ),
      al_list(
        "xfn_tsv_clob",
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, "xfn_tsv_clob"),
          al_list(int64_t{70}, int64_t{6}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{21})
        )
      ),
      al_list(
        "xfn_tsv_leaf",
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, "xfn_tsv_leaf"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{21})
        )
      ),
    }
  );
}

/// Positive temporary-save regressions (xav-amir-tsv-save-p): a spill of a caller-saved register whose every reload
/// leaves it dead reads no argument, so a caller may pass that register dead, clobbered, or holding a frame pointer.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_tsv_cases() {
  return std::vector<AlVal>{
    al_list(
      "tsv-pos-park-around-temp",
      true,
      xav_pol_tsv_pair(
        "xfn_tsvp1a",
        "xfn_tsvp1b",
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{1}, int64_t{7}),
          al_list(int64_t{37}, int64_t{1}, int64_t{7}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{1}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
        }
      )
    ),
    al_list(
      "tsv-pos-guarded-loop-preheader",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_tsvp2a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_tsvp2a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{9}, "xfn_tsv_clob"),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{4}, int64_t{6}, int64_t{8}),
              al_list(int64_t{4}, int64_t{2}, int64_t{16}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{7}, "xfn_tsvp2b")
            )
          ),
          al_list(
            "xfn_tsv_clob",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_tsv_clob"),
              al_list(int64_t{70}, int64_t{6}, int64_t{0}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_tsvp2b",
            int64_t{1},
            int64_t{80},
            nullptr,
            al_list(
              al_list(int64_t{0}, "xfn_tsvp2b"),
              al_list(int64_t{70}, int64_t{11}, int64_t{504}),
              al_list(int64_t{22}, int64_t{4}, int64_t{11}),
              al_list(int64_t{5}, "be", "rt_sb_stack_err"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{1}),
              al_list(int64_t{12}, int64_t{4}, int64_t{40}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-48}, int64_t{1}),
              al_list(int64_t{1}, int64_t{1}, int64_t{6}),
              al_list(int64_t{37}, int64_t{1}, int64_t{6}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
              al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-48}),
              al_list(int64_t{4}, int64_t{2}, int64_t{16}),
              al_list(int64_t{7}, int64_t{9201}),
              al_list(int64_t{0}, int64_t{9200}),
              al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-40}),
              al_list(int64_t{11}, int64_t{1}, int64_t{8}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-40}, int64_t{1}),
              al_list(int64_t{11}, int64_t{2}, int64_t{-8}),
              al_list(int64_t{0}, int64_t{9201}),
              al_list(int64_t{10}, int64_t{2}, int64_t{8}),
              al_list(int64_t{5}, "g", int64_t{9200}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{4}, int64_t{6}, int64_t{7}),
              al_list(int64_t{9}, "rt_b_cons"),
              al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "tsv-pos-post-save-sub-rsp",
      true,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_isrn4a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_isrn4a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{1}, int64_t{2}, int64_t{4}),
              al_list(int64_t{9}, "xfn_isrn4b"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_isrn4b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_isrn4b"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{16}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{2}),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{2}, int64_t{2}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
        }
      )
    ),
    al_list(
      "nhr-pos-calls-guarded-framed-nhr",
      nullptr,
      xav_pol_nhr_guard_pair("xfn_nhrgp", {}, false)
    ),
    al_list(
      "nhr-pos-calls-shrink-wrapped-nhr",
      nullptr,
      xav_pol_nhr_shrink_pair(
        "xfn_nhrsp",
        std::vector<AlVal>{al_list(int64_t{22}, int64_t{6}, int64_t{2})}
      )
    ),
    al_list(
      "nhr-pos-guard-not-before-frame",
      nullptr,
      xav_pol_nhr_guard_pair(
        "xfn_nhrgp2",
        std::vector<AlVal>{al_list(int64_t{4}, int64_t{0}, int64_t{7})},
        false
      )
    ),
    al_list(
      "nhr-pos-shrink-prefix-moves-rsp",
      nullptr,
      xav_pol_nhr_shrink_pair(
        "xfn_nhrsp2",
        std::vector<AlVal>{
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{11}, int64_t{4}, int64_t{8}),
          al_list(int64_t{22}, int64_t{6}, int64_t{2}),
        }
      )
    ),
  };
}

/// Framed no-heap-regs caller borrowing r12 across a call to a callee that runs `pre`, then `jge` to a frameless
/// return, then the sunk stack guard and the frame of xav-pol-nhr-guard-pair's callee.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_nhr_shrink_pair(std::string nm, std::vector<AlVal> pre) {
  const auto ca = al_cat(nm, "_a");
  const auto cb = al_cat(nm, "_b");
  return xav_pol_fns_dump(
    std::vector<AlVal>{
      al_list(
        ca,
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, ca),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1515870752}),
          al_list(int64_t{12}, int64_t{4}, int64_t{24}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
          al_list(int64_t{4}, int64_t{12}, int64_t{40}),
          al_list(int64_t{4}, int64_t{7}, int64_t{8}),
          al_list(int64_t{4}, int64_t{6}, int64_t{16}),
          al_list(int64_t{9}, cb),
          al_list(int64_t{23}, int64_t{0}, int64_t{12}),
          al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      al_list(
        cb,
        int64_t{0},
        int64_t{80},
        nullptr,
        al_append(al_cons(al_list(int64_t{0}, cb), pre), al_list(
          al_list(int64_t{5}, "ge", int64_t{9400}),
          al_list(int64_t{70}, int64_t{11}, int64_t{504}),
          al_list(int64_t{22}, int64_t{4}, int64_t{11}),
          al_list(int64_t{5}, "be", "rt_sb_stack_err"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1515870752}),
          al_list(int64_t{12}, int64_t{4}, int64_t{24}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
          al_list(int64_t{22}, int64_t{7}, int64_t{6}),
          al_list(int64_t{140}, "l", int64_t{12}),
          al_list(int64_t{141}, int64_t{12}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
          al_list(int64_t{0}, int64_t{9400}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{21})
        ))
      ),
    }
  );
}

/// Framed no-heap-regs caller borrowing r12 across a call to a guarded framed no-heap-regs callee that parks r12 in
/// [rbp-16] (header 0x5A5A5A20) and computes `rdi < rsi` into r12; the instructions `pre` go between the guard and the
/// frame push, and `nozx` replaces the zero-extension with a full read of r12.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_nhr_guard_pair(std::string nm, std::vector<AlVal> pre, bool nozx) {
  const auto ca = al_cat(nm, "_a");
  const auto cb = al_cat(nm, "_b");
  return xav_pol_fns_dump(
    std::vector<AlVal>{
      al_list(
        ca,
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, ca),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1515870752}),
          al_list(int64_t{12}, int64_t{4}, int64_t{24}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
          al_list(int64_t{4}, int64_t{12}, int64_t{40}),
          al_list(int64_t{4}, int64_t{7}, int64_t{8}),
          al_list(int64_t{4}, int64_t{6}, int64_t{16}),
          al_list(int64_t{9}, cb),
          al_list(int64_t{23}, int64_t{0}, int64_t{12}),
          al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      al_list(
        cb,
        int64_t{0},
        int64_t{80},
        nullptr,
        al_append(al_list(
          al_list(int64_t{0}, cb),
          al_list(int64_t{70}, int64_t{11}, int64_t{504}),
          al_list(int64_t{22}, int64_t{4}, int64_t{11}),
          al_list(int64_t{5}, "be", "rt_sb_stack_err")
        ), al_append(pre, al_list(
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1515870752}),
          al_list(int64_t{12}, int64_t{4}, int64_t{24}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{12}),
          al_list(int64_t{22}, int64_t{7}, int64_t{6}),
          al_list(int64_t{140}, "l", int64_t{12}),
          al_if(nozx, [&]() { return al_list(int64_t{1}, int64_t{0}, int64_t{12}); }, [&]() { return al_list(int64_t{141}, int64_t{12}); }),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{12}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )))
      ),
    }
  );
}

/// Negative temporary-save regressions: each lets the parked rcx reach a use or the slot reach another reader, so the
/// spill reads rcx and the caller's clobbered rcx is rejected; plus guarded no-heap-regs prologue bypasses.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_tsv_cases() {
  const auto want = "call-clobbered register passed in rcx to xfn_tsvn";
  return std::vector<AlVal>{
    al_list(
      "tsv-neg-reload-read",
      nullptr,
      xav_pol_tsv_pair(
        "xfn_tsvn1a",
        "xfn_tsvn1b",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{0}, int64_t{1}),
        }
      ),
      al_cat(want, "1b")
    ),
    al_list(
      "tsv-neg-slot-other-reg",
      nullptr,
      xav_pol_tsv_pair(
        "xfn_tsvn2a",
        "xfn_tsvn2b",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-16}),
        }
      ),
      al_cat(want, "2b")
    ),
    al_list(
      "tsv-neg-slot-lea-escape",
      nullptr,
      xav_pol_tsv_pair(
        "xfn_tsvn3a",
        "xfn_tsvn3b",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
        }
      ),
      al_cat(want, "3b")
    ),
    al_list(
      "tsv-neg-pop-in-body",
      nullptr,
      xav_pol_tsv_pair(
        "xfn_tsvn4a",
        "xfn_tsvn4b",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{18}, int64_t{2}),
          al_list(int64_t{19}, int64_t{2}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
        }
      ),
      al_cat(want, "4b")
    ),
    al_list(
      "tsv-neg-rsp-based-load",
      nullptr,
      xav_pol_tsv_pair(
        "xfn_tsvn5a",
        "xfn_tsvn5b",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{3}, int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{6}, int64_t{4}, int64_t{0}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
        }
      ),
      al_cat(want, "5b")
    ),
    al_list(
      "tsv-neg-mv-count-reads-rcx",
      nullptr,
      xav_pol_tsv_pair(
        "xfn_tsvn6a",
        "xfn_tsvn6b",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{150}, int64_t{216}, int64_t{3}),
        }
      ),
      al_cat(want, "6b")
    ),
    al_list(
      "tsv-neg-user-call-after-reload",
      nullptr,
      xav_pol_tsv_pair(
        "xfn_tsvn7a",
        "xfn_tsvn7b",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{9}, "xfn_tsv_leaf"),
        }
      ),
      al_cat(want, "7b")
    ),
    al_list(
      "tsv-neg-loop-reads-after-reload",
      nullptr,
      xav_pol_tsv_pair(
        "xfn_tsvn8a",
        "xfn_tsvn8b",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{2}, int64_t{0}),
          al_list(int64_t{7}, int64_t{9301}),
          al_list(int64_t{0}, int64_t{9300}),
          al_list(int64_t{1}, int64_t{0}, int64_t{1}),
          al_list(int64_t{11}, int64_t{2}, int64_t{8}),
          al_list(int64_t{0}, int64_t{9301}),
          al_list(int64_t{10}, int64_t{2}, int64_t{24}),
          al_list(int64_t{5}, "l", int64_t{9300}),
        }
      ),
      al_cat(want, "8b")
    ),
    al_list(
      "tsv-neg-second-store",
      nullptr,
      xav_pol_tsv_pair(
        "xfn_tsvn9a",
        "xfn_tsvn9b",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{2}),
        }
      ),
      al_cat(want, "9b")
    ),
    al_list(
      "nhr-neg-setcc-without-zext",
      nullptr,
      xav_pol_nhr_guard_pair("xfn_nhrgn2", {}, true),
      "xfn_nhrgn2_b@11: R4 violation: read of unsaved/uninitialized heap reg r12"
    ),
    al_list(
      "nhr-neg-shrink-prefix-reads-r12",
      nullptr,
      xav_pol_nhr_shrink_pair(
        "xfn_nhrsn1",
        std::vector<AlVal>{al_list(int64_t{22}, int64_t{6}, int64_t{12})}
      ),
      "xfn_nhrsn1_b@1: R4 violation: read of unsaved/uninitialized heap reg r12"
    ),
    al_list(
      "nhr-neg-guard-pre-reads-r12",
      nullptr,
      xav_pol_nhr_guard_pair(
        "xfn_nhrgn3",
        std::vector<AlVal>{al_list(int64_t{22}, int64_t{6}, int64_t{12})},
        false
      ),
      "xfn_nhrgn3_b@4: R4 violation: read of unsaved/uninitialized heap reg r12"
    ),
  };
}

/// Caller passing the thread-context base in rcx to callee `cb`, whose frame (`ngc` declared GC slots, push-i `hdr`,
/// `sub rsp, 40`) parks rcx in `[rbp + off]` and then runs `insts` and `tail` (nil: return nil).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_tsv_tc_pair(std::string nm, int64_t ngc, int64_t hdr, int64_t off, std::vector<AlVal> insts, std::vector<AlVal> tail) {
  return xav_pol_tsv_tc_pro(
    nm,
    ngc,
    std::vector<AlVal>{
      al_list(int64_t{20}, hdr),
      al_list(int64_t{12}, int64_t{4}, int64_t{40}),
    },
    off,
    insts,
    tail
  );
}

/// xav-pol-tsv-tc-pair with the callee prologue after `push rbp; mov rbp, rsp` given as `pro`.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_tsv_tc_pro(std::string nm, int64_t ngc, std::vector<AlVal> pro, int64_t off, std::vector<AlVal> insts, std::vector<AlVal> tail) {
  const auto ca = al_cat(nm, "a");
  const auto cb = al_cat(nm, "b");
  return xav_pol_fns_dump(
    std::vector<AlVal>{
      al_list(
        ca,
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, ca),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{70}, int64_t{1}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{9}, cb),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      al_list(
        cb,
        ngc,
        int64_t{80},
        true,
        al_append(al_append(al_list(
          al_list(int64_t{0}, cb),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4})
        ), pro), al_cons(al_list(int64_t{3}, int64_t{5}, off, int64_t{1}), al_append(insts, [&]() -> AlVal {
          if (al_list_empty(tail)) {
            return al_list(
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            );
          } else {
            return tail;
          }
        }())))
      ),
    }
  );
}

/// Caller passing its frame pointer in r10 to callee `cb`, which parks r10 in [rbp-16], reloads it and tail-calls
/// itself through rt_tail_guard (guard code 1) with the reloaded r10 as the closure environment.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_tsv_tg_pair(std::string nm) {
  const auto ca = al_cat(nm, "a");
  const auto cb = al_cat(nm, "b");
  return xav_pol_fns_dump(
    std::vector<AlVal>{
      al_list(
        ca,
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, ca),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{1}, int64_t{10}, int64_t{4}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{9}, cb),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      al_list(
        cb,
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, cb),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{10}),
          al_list(int64_t{4}, int64_t{10}, int64_t{7}),
          al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{15}, int64_t{11}, cb),
          al_list(int64_t{4}, int64_t{0}, int64_t{1}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{7}, "rt_tail_guard")
        )
      ),
    }
  );
}

/// Positive temporary-save bounds: a park in the first frame word below the GC slots a collection scans, across that
/// collection, and a multi-value return whose count store follows a rewrite of the parked register.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_tsv_r2_cases() {
  return std::vector<AlVal>{
    al_list(
      "tsv-pos-slot-below-gc-window",
      true,
      xav_pol_tsv_tc_pair(
        "xfn_tsvq1",
        int64_t{1},
        int64_t{1},
        int64_t{-24},
        std::vector<AlVal>{
          al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-24}),
        },
        {}
      )
    ),
    al_list(
      "tsv-pos-mv-count-after-rewrite",
      true,
      xav_pol_tsv_tc_pair(
        "xfn_tsvq2",
        int64_t{0},
        int64_t{0},
        int64_t{-16},
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{150}, int64_t{216}, int64_t{3}),
        },
        {}
      )
    ),
    al_list(
      "tsv-pos-nil-init-push-no-header",
      true,
      xav_pol_tsv_tc_pro(
        "xfn_tsvq3",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{24}),
        },
        int64_t{-24},
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-24}),
        },
        {}
      )
    ),
  };
}

/// Negative temporary-save regressions found by the R131 review, each passing before the fix: a park in a GC root slot
/// across a collection (reloaded, never reloaded, or covered by a later running-count store), a park with no reload, a
/// reload a multi-value `ret` or rt_unwind_return delivers to the caller, and an r10 park rt_tail_guard forwards.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_tsv_r2_cases() {
  const auto want = "thread-context pointer passed in rcx to xfn_tsvg";
  return std::vector<AlVal>{
    al_list(
      "tsv-neg-gc-root-slot",
      nullptr,
      xav_pol_tsv_tc_pair(
        "xfn_tsvg1",
        int64_t{1},
        int64_t{1},
        int64_t{-16},
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
        },
        {}
      ),
      al_cat("xfn_tsvg1a@9: ", want, "1b")
    ),
    al_list(
      "tsv-neg-gc-root-slot-no-reload",
      nullptr,
      xav_pol_tsv_tc_pair(
        "xfn_tsvg2",
        int64_t{1},
        int64_t{1},
        int64_t{-16},
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
        },
        {}
      ),
      al_cat("xfn_tsvg2a@9: ", want, "2b")
    ),
    al_list(
      "tsv-neg-running-count-window",
      nullptr,
      xav_pol_tsv_tc_pair(
        "xfn_tsvg3",
        int64_t{1},
        int64_t{0},
        int64_t{-32},
        std::vector<AlVal>{
          al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-24}, int64_t{7}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-8}, int64_t{3}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-32}),
        },
        {}
      ),
      al_cat("xfn_tsvg3a@9: ", want, "3b")
    ),
    al_list(
      "tsv-neg-no-reload",
      nullptr,
      xav_pol_tsv_tc_pair(
        "xfn_tsvg4",
        int64_t{0},
        int64_t{0},
        int64_t{-16},
        std::vector<AlVal>{al_list(int64_t{4}, int64_t{1}, int64_t{7})},
        {}
      ),
      al_cat("xfn_tsvg4a@9: ", want, "4b")
    ),
    al_list(
      "tsv-neg-mv-ret-after-reload",
      nullptr,
      xav_pol_tsv_tc_pair(
        "xfn_tsvg5",
        int64_t{0},
        int64_t{0},
        int64_t{-16},
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{150}, int64_t{216}, int64_t{3}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
        },
        {}
      ),
      al_cat("xfn_tsvg5a@9: ", want, "5b")
    ),
    al_list(
      "tsv-neg-mv-unwind-return",
      nullptr,
      xav_pol_tsv_tc_pair(
        "xfn_tsvg6",
        int64_t{0},
        int64_t{0},
        int64_t{-16},
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{150}, int64_t{216}, int64_t{3}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
        },
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{7}, "rt_unwind_return"),
        }
      ),
      al_cat("xfn_tsvg6a@9: ", want, "6b")
    ),
    al_list(
      "tsv-neg-late-header-window",
      nullptr,
      xav_pol_tsv_tc_pro(
        "xfn_tsvg8",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{0}, int64_t{0}),
          al_list(int64_t{20}, int64_t{3}),
          al_list(int64_t{12}, int64_t{4}, int64_t{40}),
        },
        int64_t{-32},
        std::vector<AlVal>{
          al_list(int64_t{142}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-24}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-32}),
        },
        {}
      ),
      al_cat("xfn_tsvg8a@9: ", want, "8b")
    ),
    al_list(
      "tsv-neg-tail-guard-r10",
      nullptr,
      xav_pol_tsv_tg_pair("xfn_tsvg7"),
      "xfn_tsvg7a@9: function xfn_tsvg7b reads r10 as its closure environment but is entered with an r10 that is not a guarded closure"
    ),
  };
}

/// Caller passing the thread-context base in `reg` to callee `cb`, whose `push 0; sub rsp, 40` frame parks `reg` in
/// [rbp-16] and then runs `insts` and `tail` (nil: return nil).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_tsv_tcr_pair(std::string nm, int64_t reg, std::vector<AlVal> insts, std::vector<AlVal> tail) {
  const auto ca = al_cat(nm, "a");
  const auto cb = al_cat(nm, "b");
  return xav_pol_fns_dump(
    std::vector<AlVal>{
      al_list(
        ca,
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, ca),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{70}, reg, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{9}, cb),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      al_list(
        cb,
        int64_t{0},
        int64_t{80},
        true,
        al_append(al_list(
          al_list(int64_t{0}, cb),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{40}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, reg)
        ), al_append(insts, [&]() -> AlVal {
          if (al_list_empty(tail)) {
            return al_list(
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            );
          } else {
            return tail;
          }
        }()))
      ),
    }
  );
}

/// The R174 end-to-end launder: caller `a` calls 2-value callee `c` (count 2, marker = a's rsp), passes the TC base in
/// rcx to `b`, which parks rcx, raises the count to 3 through `[tcb+216]` and reloads rcx, then reads rcx through the
/// standard multi-value clamp (`cmp r11, 2; cmovle rcx, r9`) and returns it as a value.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_tsv_launder(std::string nm) {
  const auto ca = al_cat(nm, "a");
  const auto cb = al_cat(nm, "b");
  const auto cc = al_cat(nm, "c");
  return xav_pol_fns_dump(
    std::vector<AlVal>{
      al_list(
        ca,
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, ca),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{9}, cc),
          al_list(int64_t{70}, int64_t{1}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{9}, cb),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{70}, int64_t{10}, int64_t{224}),
          al_list(int64_t{22}, int64_t{10}, int64_t{4}),
          al_list(int64_t{5}, "ne", int64_t{9600}),
          al_list(int64_t{70}, int64_t{11}, int64_t{216}),
          al_list(int64_t{4}, int64_t{9}, int64_t{7}),
          al_list(int64_t{10}, int64_t{11}, int64_t{2}),
          al_list(int64_t{76}, "le", int64_t{1}, int64_t{9}),
          al_list(int64_t{1}, int64_t{0}, int64_t{1}),
          al_list(int64_t{0}, int64_t{9600}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      al_list(
        cc,
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, cc),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{8}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{4}, int64_t{2}, int64_t{7}),
          al_list(int64_t{4}, int64_t{11}, int64_t{2}),
          al_list(int64_t{71}, int64_t{216}, int64_t{11}),
          al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{16}),
          al_list(int64_t{71}, int64_t{224}, int64_t{11}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
      al_list(
        cb,
        int64_t{0},
        int64_t{80},
        true,
        al_list(
          al_list(int64_t{0}, cb),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{40}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{1}),
          al_list(int64_t{70}, int64_t{9}, int64_t{0}),
          al_list(int64_t{142}, int64_t{9}, int64_t{216}, int64_t{3}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21})
        )
      ),
    }
  );
}

/// Negative temporary-save regressions found by the R174 review, each passing before the fix: a multi-value count or
/// marker store through the TC base gs:[0] (immediate, register, XMM, offset-folded base or a base copy; before or after
/// the reload; rcx or r8) or at an unaligned direct gs:[220], the end-to-end launder through a stale multi-value
/// marker, and a reload that reads the caller's frame after the epilogue (directly or through a local jump) or on a path
/// that skips the frame setup.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_tsv_r3_cases() {
  const auto want = "thread-context pointer passed in rcx to xfn_tsvh";
  return std::vector<AlVal>{
    al_list(
      "tsv-neg-tcb-count-before-reload",
      nullptr,
      xav_pol_tsv_tcr_pair(
        "xfn_tsvh1",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{70}, int64_t{9}, int64_t{0}),
          al_list(int64_t{142}, int64_t{9}, int64_t{216}, int64_t{3}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
        },
        {}
      ),
      al_cat(want, "1b")
    ),
    al_list(
      "tsv-neg-tcb-count-after-reload",
      nullptr,
      xav_pol_tsv_tcr_pair(
        "xfn_tsvh2",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{70}, int64_t{9}, int64_t{0}),
          al_list(int64_t{142}, int64_t{9}, int64_t{216}, int64_t{3}),
        },
        {}
      ),
      al_cat(want, "2b")
    ),
    al_list(
      "tsv-neg-tcb-count-before-rt-tail",
      nullptr,
      xav_pol_tsv_tcr_pair(
        "xfn_tsvh12",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{70}, int64_t{9}, int64_t{0}),
          al_list(int64_t{142}, int64_t{9}, int64_t{216}, int64_t{3}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
        },
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{7}, "rt_b_cons"),
        }
      ),
      al_cat(want, "12b")
    ),
    al_list(
      "tsv-neg-tcb-count-reg-store",
      nullptr,
      xav_pol_tsv_tcr_pair(
        "xfn_tsvh3",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{70}, int64_t{9}, int64_t{0}),
          al_list(int64_t{4}, int64_t{11}, int64_t{3}),
          al_list(int64_t{3}, int64_t{9}, int64_t{216}, int64_t{11}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
        },
        {}
      ),
      al_cat(want, "3b")
    ),
    al_list(
      "tsv-neg-tcb-count-xmm-store",
      nullptr,
      xav_pol_tsv_tcr_pair(
        "xfn_tsvh4",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{70}, int64_t{9}, int64_t{0}),
          al_list(int64_t{96}, int64_t{9}, int64_t{216}, int64_t{0}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
        },
        {}
      ),
      al_cat(want, "4b")
    ),
    al_list(
      "tsv-neg-tcb-offset-folded-store",
      nullptr,
      xav_pol_tsv_tcr_pair(
        "xfn_tsvh5",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{70}, int64_t{9}, int64_t{0}),
          al_list(int64_t{11}, int64_t{9}, int64_t{216}),
          al_list(int64_t{142}, int64_t{9}, int64_t{0}, int64_t{3}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
        },
        {}
      ),
      al_cat(want, "5b")
    ),
    al_list(
      "tsv-neg-tcb-r8-marker-via-copy",
      nullptr,
      xav_pol_tsv_tcr_pair(
        "xfn_tsvh6",
        int64_t{8},
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{8}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{70}, int64_t{9}, int64_t{0}),
          al_list(int64_t{1}, int64_t{10}, int64_t{9}),
          al_list(int64_t{142}, int64_t{10}, int64_t{224}, int64_t{0}),
        },
        {}
      ),
      "xfn_tsvh6a@9: thread-context pointer passed in r8 to xfn_tsvh6b"
    ),
    al_list(
      "tsv-neg-tcb-launder-e2e",
      nullptr,
      xav_pol_tsv_launder("xfn_tsvh7"),
      "xfn_tsvh7a@10: thread-context pointer passed in rcx to xfn_tsvh7b"
    ),
    al_list(
      "tsv-neg-gs-unaligned-count",
      nullptr,
      xav_pol_tsv_tcr_pair(
        "xfn_tsvh8",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{11}, int64_t{1}),
          al_list(int64_t{71}, int64_t{220}, int64_t{11}),
        },
        {}
      ),
      al_cat(want, "8b")
    ),
    al_list(
      "tsv-neg-post-epilogue-reload",
      nullptr,
      xav_pol_tsv_tcr_pair(
        "xfn_tsvh9",
        int64_t{1},
        std::vector<AlVal>{al_list(int64_t{4}, int64_t{1}, int64_t{7})},
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{21}),
        }
      ),
      al_cat(want, "9b")
    ),
    al_list(
      "tsv-neg-epilogue-local-jump",
      nullptr,
      xav_pol_tsv_tcr_pair(
        "xfn_tsvh10",
        int64_t{1},
        std::vector<AlVal>{al_list(int64_t{4}, int64_t{1}, int64_t{7})},
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{7}, int64_t{9601}),
          al_list(int64_t{0}, int64_t{9601}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{21}),
        }
      ),
      al_cat(want, "10b")
    ),
    al_list(
      "tsv-neg-unframed-path-reload",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_tsvh11a",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_tsvh11a"),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{8}),
              al_list(int64_t{70}, int64_t{1}, int64_t{0}),
              al_list(int64_t{4}, int64_t{7}, int64_t{7}),
              al_list(int64_t{4}, int64_t{6}, int64_t{7}),
              al_list(int64_t{4}, int64_t{2}, int64_t{7}),
              al_list(int64_t{9}, "xfn_tsvh11b"),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21})
            )
          ),
          al_list(
            "xfn_tsvh11b",
            int64_t{0},
            int64_t{80},
            true,
            al_list(
              al_list(int64_t{0}, "xfn_tsvh11b"),
              al_list(int64_t{28}, int64_t{7}, int64_t{7}),
              al_list(int64_t{5}, "e", int64_t{9602}),
              al_list(int64_t{18}, int64_t{5}),
              al_list(int64_t{1}, int64_t{5}, int64_t{4}),
              al_list(int64_t{20}, int64_t{0}),
              al_list(int64_t{12}, int64_t{4}, int64_t{40}),
              al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{1}),
              al_list(int64_t{4}, int64_t{1}, int64_t{7}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{1}, int64_t{4}, int64_t{5}),
              al_list(int64_t{19}, int64_t{5}),
              al_list(int64_t{21}),
              al_list(int64_t{0}, int64_t{9602}),
              al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
              al_list(int64_t{4}, int64_t{1}, int64_t{7}),
              al_list(int64_t{4}, int64_t{0}, int64_t{7}),
              al_list(int64_t{21})
            )
          ),
        }
      ),
      al_cat(want, "11b")
    ),
  };
}

/// Positive R174 temporary-save bounds: a function that loads the TC base keeps the exemption when the parked register
/// is rewritten before every exit, and an epilogue may end in a runtime tail transfer that ignores the register.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_tsv_r3_cases() {
  return std::vector<AlVal>{
    al_list(
      "tsv-pos-tcb-load-reg-rewritten",
      true,
      xav_pol_tsv_tcr_pair(
        "xfn_tsvq4",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{70}, int64_t{9}, int64_t{0}),
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{1}, int64_t{7}),
        },
        {}
      )
    ),
    al_list(
      "tsv-pos-epilogue-rt-tail",
      true,
      xav_pol_tsv_tcr_pair(
        "xfn_tsvq5",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{1}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
        },
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{7}, "rt_b_cons"),
        }
      )
    ),
  };
}

/// Every positive temporary-save fixture group: the R131 shapes, the R154 bounds and the R174 bounds.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_tsv_all() {
  return al_append(xav_pol_pos_tsv_cases(), al_append(xav_pol_pos_tsv_r2_cases(), xav_pol_pos_tsv_r3_cases()));
}

/// Every negative temporary-save fixture group: the R131 shapes, the R154 bypasses and the R174 bypasses.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_tsv_all() {
  return al_append(xav_pol_neg_tsv_cases(), al_append(xav_pol_neg_tsv_r2_cases(), xav_pol_neg_tsv_r3_cases()));
}

/// Framed GC-capable fixture of the frame-link cases: `push rbp; mov rbp, rsp; push-i 1; push-i nil` (one counted GC slot,
/// rsp = -24, `body` from index 5), then a `rt_b_cons` safepoint and the epilogue.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_link_gc_dump(std::string fname, std::vector<AlVal> body) {
  return xav_pol_dump(
    fname,
    int64_t{1},
    al_append(al_list(
      al_list(int64_t{0}, fname),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{1}),
      al_list(int64_t{20}, int64_t{7})
    ), al_append(body, al_list(
      al_list(int64_t{4}, int64_t{7}, int64_t{7}),
      al_list(int64_t{4}, int64_t{6}, int64_t{7}),
      al_list(int64_t{9}, "rt_b_cons"),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    )))
  );
}

/// Frame-link taint, first half: a load that may read the saved rbp (through rbp, its rsp alias, any width, partial or
/// misaligned), a SIB frame base or index, or a caller-frame word through XMM is a frame address of unknown offset, so the
/// store through it into the caller's frame (its return address included) is refused, and its XMM load is refused outright.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_link_cases_a() {
  const auto st = "store through frame-derived address of unknown offset";
  const auto xm = "saved frame link escapes into an XMM register";
  return std::vector<AlVal>{
    al_list(
      "link-neg-saved-rbp-store-retaddr",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk01",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{4096}),
          al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnk01@7: ", st)
    ),
    al_list(
      "link-neg-saved-rbp-store-caller-slot",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk02",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{0}),
          al_list(int64_t{3}, int64_t{9}, int64_t{-16}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk02@6: ", st)
    ),
    al_list(
      "link-neg-saved-rbp-rsp-alias",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk03",
        std::vector<AlVal>{
          al_list(int64_t{12}, int64_t{4}, int64_t{16}),
          al_list(int64_t{2}, int64_t{9}, int64_t{4}, int64_t{32}),
          al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{7}),
          al_list(int64_t{11}, int64_t{4}, int64_t{16}),
        }
      ),
      al_cat("xfn_lnk03@7: ", st)
    ),
    al_list(
      "link-neg-saved-rbp-partial-halves",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk04",
        std::vector<AlVal>{
          al_list(int64_t{135}, int64_t{9}, int64_t{5}, int64_t{0}),
          al_list(int64_t{135}, int64_t{10}, int64_t{5}, int64_t{4}),
          al_list(int64_t{34}, int64_t{10}, int64_t{32}),
          al_list(int64_t{25}, int64_t{10}, int64_t{9}),
          al_list(int64_t{3}, int64_t{10}, int64_t{8}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk04@9: ", st)
    ),
    al_list(
      "link-neg-saved-rbp-movzx8",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk05",
        std::vector<AlVal>{
          al_list(int64_t{38}, int64_t{9}, int64_t{5}, int64_t{0}),
          al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk05@6: ", st)
    ),
    al_list(
      "link-neg-saved-rbp-movsx16",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk06",
        std::vector<AlVal>{
          al_list(int64_t{143}, int64_t{9}, int64_t{5}, int64_t{0}),
          al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk06@6: ", st)
    ),
    al_list(
      "link-neg-saved-rbp-misaligned",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk07",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{-4}),
          al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk07@6: ", st)
    ),
    al_list(
      "link-neg-sib-frame-base",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk08",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{10}, int64_t{0}),
          al_list(int64_t{44}, int64_t{9}, int64_t{5}, int64_t{10}),
          al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk08@7: ", st)
    ),
    al_list(
      "link-neg-sib-frame-index",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk09",
        std::vector<AlVal>{
          al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{0}),
          al_list(int64_t{4}, int64_t{10}, int64_t{0}),
          al_list(int64_t{44}, int64_t{9}, int64_t{10}, int64_t{11}),
          al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk09@8: ", st)
    ),
    al_list(
      "link-neg-sib32-frame-base",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk10",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{10}, int64_t{0}),
          al_list(int64_t{42}, int64_t{9}, int64_t{5}, int64_t{10}),
          al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk10@7: ", st)
    ),
    al_list(
      "link-neg-xmm-saved-rbp",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk11",
        std::vector<AlVal>{
          al_list(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{0}),
          al_list(int64_t{80}, int64_t{9}, int64_t{0}),
          al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk11@5: ", xm)
    ),
    al_list(
      "link-neg-ymm-span-saved-rbp",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk12",
        std::vector<AlVal>{al_list(int64_t{106}, int64_t{0}, int64_t{5}, int64_t{-8})}
      ),
      al_cat("xfn_lnk12@5: ", xm)
    ),
    al_list(
      "link-neg-xmm16-retaddr-caller-word",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk13",
        std::vector<AlVal>{al_list(int64_t{97}, int64_t{0}, int64_t{5}, int64_t{8})}
      ),
      al_cat("xfn_lnk13@5: ", xm)
    ),
    al_list(
      "link-neg-xmm-caller-word",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk14",
        std::vector<AlVal>{al_list(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{16})}
      ),
      al_cat("xfn_lnk14@5: ", xm)
    ),
  };
}

/// Frame-link taint, second half: caller-frame words read by an unframed function (through rsp or the caller's rbp,
/// directly or through a copy) or deep in the frame, two-hop, copy, lea and cmov chains stay frame addresses of unknown
/// offset, and the loaded link can be neither stored (xchg), returned, passed, pushed, moved into an XMM register nor used
/// by rep movs. The unframed cases tail-call rt_b_cons, so none is a no-heap-regs leaf with stack-read rules of its own.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_link_cases_b() {
  const auto st = "store through frame-derived address of unknown offset";
  return std::vector<AlVal>{
    al_list(
      "link-neg-unframed-caller-word",
      true,
      xav_pol_dump(
        "xfn_lnk15",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_lnk15"),
          al_list(int64_t{2}, int64_t{9}, int64_t{4}, int64_t{8}),
          al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{7}, "rt_b_cons"),
        }
      ),
      al_cat("xfn_lnk15@2: ", st)
    ),
    al_list(
      "link-neg-unframed-caller-rbp",
      true,
      xav_pol_dump(
        "xfn_lnk16",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_lnk16"),
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{0}),
          al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{7}, "rt_b_cons"),
        }
      ),
      al_cat("xfn_lnk16@2: ", st)
    ),
    al_list(
      "link-neg-unframed-rbp-copy",
      true,
      xav_pol_dump(
        "xfn_lnk17",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_lnk17"),
          al_list(int64_t{1}, int64_t{9}, int64_t{5}),
          al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{16}),
          al_list(int64_t{3}, int64_t{10}, int64_t{0}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{7}, "rt_b_cons"),
        }
      ),
      al_cat("xfn_lnk17@3: ", st)
    ),
    al_list(
      "link-neg-caller-frame-deep",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk18",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{64}),
          al_list(int64_t{3}, int64_t{9}, int64_t{0}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk18@6: ", st)
    ),
    al_list(
      "link-neg-two-hop",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk19",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{0}),
          al_list(int64_t{2}, int64_t{10}, int64_t{9}, int64_t{0}),
          al_list(int64_t{3}, int64_t{10}, int64_t{8}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk19@7: ", st)
    ),
    al_list(
      "link-neg-copy-add",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk20",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{0}),
          al_list(int64_t{1}, int64_t{10}, int64_t{9}),
          al_list(int64_t{11}, int64_t{10}, int64_t{8}),
          al_list(int64_t{3}, int64_t{10}, int64_t{0}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk20@8: ", st)
    ),
    al_list(
      "link-neg-lea-copy",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk21",
        std::vector<AlVal>{
          al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{8}),
          al_list(int64_t{2}, int64_t{9}, int64_t{11}, int64_t{-8}),
          al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk21@7: ", st)
    ),
    al_list(
      "link-neg-cmov-join",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk22",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{0}),
          al_list(int64_t{4}, int64_t{10}, int64_t{0}),
          al_list(int64_t{76}, "e", int64_t{10}, int64_t{9}),
          al_list(int64_t{3}, int64_t{10}, int64_t{8}, int64_t{7}),
        }
      ),
      al_cat("xfn_lnk22@8: ", st)
    ),
    al_list(
      "link-neg-xchg-escape",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk23",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{0}),
          al_list(int64_t{2}, int64_t{10}, int64_t{7}, int64_t{0}),
          al_list(int64_t{73}, int64_t{7}, int64_t{0}, int64_t{9}),
        }
      ),
      "xfn_lnk23@7: frame-derived address escapes through a memory store"
    ),
    al_list(
      "link-neg-return-saved-rbp",
      true,
      xav_pol_dump(
        "xfn_lnk24",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_lnk24"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{0}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "xfn_lnk24@11: frame pointer passed in rax to <return>"
    ),
    al_list(
      "link-neg-arg-saved-rbp",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk25",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{7}, int64_t{5}, int64_t{0}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_cons"),
        }
      ),
      "xfn_lnk25@7: frame pointer passed in rdi to rt_b_cons"
    ),
    al_list(
      "link-neg-push-saved-rbp",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk26",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{0}),
          al_list(int64_t{18}, int64_t{9}),
          al_list(int64_t{19}, int64_t{9}),
        }
      ),
      "xfn_lnk26@6: frame-derived address escapes through push"
    ),
    al_list(
      "link-neg-movq-saved-rbp",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk27",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{0}),
          al_list(int64_t{79}, int64_t{0}, int64_t{9}),
        }
      ),
      "xfn_lnk27@6: frame-derived address escapes into an XMM register"
    ),
    al_list(
      "link-neg-rep-movs-saved-rbp",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnk28",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{6}, int64_t{5}, int64_t{0}),
          al_list(int64_t{1}, int64_t{7}, int64_t{12}),
          al_list(int64_t{4}, int64_t{1}, int64_t{1}),
          al_list(int64_t{54}),
        }
      ),
      "xfn_lnk28@8: rep movs through a frame-derived rsi/rdi"
    ),
  };
}

/// R2-03 fixture of the frame-link companions (the rbx-saving frame of the R2-03 negatives: push-i 2, push rbx, push-i nil,
/// sub rsp 64; `body` from index 7), then a `rt_b_cons` safepoint (followed by the label 9 for the register-root cases,
/// `reg-p`) and the epilogue reloading rbx.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_link_r2_dump(std::string fname, bool reg_p, std::vector<AlVal> body) {
  return xav_pol_dump(
    fname,
    int64_t{2},
    al_append(al_list(
      al_list(int64_t{0}, fname),
      al_list(int64_t{18}, int64_t{5}),
      al_list(int64_t{1}, int64_t{5}, int64_t{4}),
      al_list(int64_t{20}, int64_t{2}),
      al_list(int64_t{18}, int64_t{3}),
      al_list(int64_t{20}, int64_t{7}),
      al_list(int64_t{12}, int64_t{4}, int64_t{64})
    ), al_append(body, al_append(al_if(reg_p, [&]() { return al_list(al_list(int64_t{9}, "rt_b_cons"), al_list(int64_t{0}, int64_t{9})); }, [&]() { return al_list(al_list(int64_t{9}, "rt_b_cons")); }), al_list(
      al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
      al_list(int64_t{1}, int64_t{4}, int64_t{5}),
      al_list(int64_t{19}, int64_t{5}),
      al_list(int64_t{21})
    ))))
  );
}

/// R2-03 twins of the 20 address-provenance negatives that the frame-link taint now refuses before their R1 check (the
/// saved rbp, a caller word, a SIB frame load and any load through a frame address of unknown offset are frame links):
/// each repeats its laundering route from a raw frame word that is no link (the return address, own frame bytes or the
/// push-i header), so the R1 slot and register-root rules stay covered.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_link_adr_cases() {
  const auto sl = "R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons";
  const auto rg = "R1 violation: raw unboxed value in callee-saved GC root reg at call rt_b_cons";
  return std::vector<AlVal>{
    al_list(
      "link-adr-hdr-mask-frame-bytes",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac28",
        false,
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{-17}),
          al_list(int64_t{35}, int64_t{0}, int64_t{8}),
          al_list(int64_t{12}, int64_t{0}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac28@11: ", sl)
    ),
    al_list(
      "link-adr-untag-frame-bytes",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac55",
        false,
        std::vector<AlVal>{
          al_list(int64_t{14}, int64_t{11}, int64_t{5}, int64_t{-17}),
          al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
          al_list(int64_t{35}, int64_t{0}, int64_t{8}),
          al_list(int64_t{12}, int64_t{0}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac55@12: ", sl)
    ),
    al_list(
      "link-adr-untag-frame-copy",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac58",
        false,
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{11}, int64_t{5}),
          al_list(int64_t{14}, int64_t{11}, int64_t{11}, int64_t{-17}),
          al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
          al_list(int64_t{35}, int64_t{0}, int64_t{8}),
          al_list(int64_t{12}, int64_t{0}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac58@13: ", sl)
    ),
    al_list(
      "link-adr-retaddr-header-launder",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac76",
        false,
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{11}, int64_t{5}, int64_t{8}),
          al_list(int64_t{14}, int64_t{11}, int64_t{11}, int64_t{-1}),
          al_list(int64_t{2}, int64_t{0}, int64_t{11}, int64_t{0}),
          al_list(int64_t{35}, int64_t{0}, int64_t{8}),
          al_list(int64_t{12}, int64_t{0}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac76@13: ", sl)
    ),
    al_list(
      "link-adr-chain-retaddr",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac105",
        false,
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{0}, int64_t{5}),
          al_list(int64_t{1}, int64_t{1}, int64_t{0}),
          al_list(int64_t{2}, int64_t{0}, int64_t{1}, int64_t{8}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac105@11: ", sl)
    ),
    al_list(
      "link-adr-sib-frame-retaddr-reg",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac81",
        true,
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{1}),
          al_list(int64_t{44}, int64_t{0}, int64_t{5}, int64_t{1}),
          al_list(int64_t{1}, int64_t{3}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac81@10: ", rg)
    ),
    al_list(
      "link-adr-cmov-copy-reg",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac106",
        true,
        std::vector<AlVal>{
          al_list(int64_t{13}, int64_t{7}, int64_t{7}),
          al_list(int64_t{76}, "e", int64_t{0}, int64_t{5}),
          al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{8}),
          al_list(int64_t{1}, int64_t{3}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac106@11: ", rg)
    ),
    al_list(
      "link-adr-add-rr-reg",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac107",
        true,
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{0}, int64_t{5}),
          al_list(int64_t{23}, int64_t{0}, int64_t{7}),
          al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
          al_list(int64_t{1}, int64_t{3}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac107@11: ", rg)
    ),
    al_list(
      "link-adr-and-raw-reg",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac108",
        true,
        std::vector<AlVal>{
          al_list(int64_t{1}, int64_t{0}, int64_t{5}),
          al_list(int64_t{31}, int64_t{0}, int64_t{-8}),
          al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
          al_list(int64_t{1}, int64_t{3}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac108@11: ", rg)
    ),
    al_list(
      "link-adr-lea-sib-reg",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac109",
        true,
        std::vector<AlVal>{
          al_list(int64_t{148}, int64_t{0}, int64_t{5}, int64_t{7}, int64_t{3}, int64_t{0}),
          al_list(int64_t{2}, int64_t{0}, int64_t{0}, int64_t{0}),
          al_list(int64_t{1}, int64_t{3}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac109@10: ", rg)
    ),
    al_list(
      "link-adr-sib-fp-idx-reg",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac440",
        true,
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{1}, int64_t{0}),
          al_list(int64_t{1}, int64_t{2}, int64_t{5}),
          al_list(int64_t{44}, int64_t{0}, int64_t{1}, int64_t{2}),
          al_list(int64_t{1}, int64_t{3}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac440@11: ", rg)
    ),
    al_list(
      "link-adr-unframed-retaddr-launder",
      true,
      xav_pol_dump(
        "xfn_lnac126",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_lnac126"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{2}, int64_t{10}, int64_t{4}, int64_t{8}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-24}, int64_t{10}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      al_cat("xfn_lnac126@9: ", sl)
    ),
    al_list(
      "link-adr-unframed-caller-word-reg",
      true,
      xav_pol_dump(
        "xfn_lnac135",
        int64_t{2},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_lnac135"),
          al_list(int64_t{2}, int64_t{10}, int64_t{4}, int64_t{8}),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{2}),
          al_list(int64_t{18}, int64_t{3}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{1}, int64_t{3}, int64_t{10}),
          al_list(int64_t{9}, "rt_b_cons"),
          al_list(int64_t{0}, int64_t{9}),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      al_cat("xfn_lnac135@9: ", rg)
    ),
    al_list(
      "link-adr-xmm95-retaddr-andrr",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac698",
        true,
        std::vector<AlVal>{
          al_list(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{8}),
          al_list(int64_t{80}, int64_t{0}, int64_t{0}),
          al_list(int64_t{4}, int64_t{2}, int64_t{-8}),
          al_list(int64_t{26}, int64_t{0}, int64_t{2}),
          al_list(int64_t{1}, int64_t{3}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac698@12: ", rg)
    ),
    al_list(
      "link-adr-xmm97-header-andrr",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac709",
        true,
        std::vector<AlVal>{
          al_list(int64_t{97}, int64_t{0}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{80}, int64_t{0}, int64_t{0}),
          al_list(int64_t{4}, int64_t{2}, int64_t{-8}),
          al_list(int64_t{26}, int64_t{0}, int64_t{2}),
          al_list(int64_t{1}, int64_t{3}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac709@12: ", rg)
    ),
    al_list(
      "link-adr-xmm114-retaddr-shl3",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac710",
        true,
        std::vector<AlVal>{
          al_list(int64_t{114}, int64_t{0}, int64_t{5}, int64_t{8}),
          al_list(int64_t{80}, int64_t{0}, int64_t{0}),
          al_list(int64_t{34}, int64_t{0}, int64_t{3}),
          al_list(int64_t{1}, int64_t{3}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac710@11: ", rg)
    ),
    al_list(
      "link-adr-cvt92-93-retaddr-andri",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac715",
        true,
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{0}, int64_t{5}, int64_t{8}),
          al_list(int64_t{92}, int64_t{1}, int64_t{0}),
          al_list(int64_t{93}, int64_t{0}, int64_t{1}),
          al_list(int64_t{31}, int64_t{0}, int64_t{-8}),
          al_list(int64_t{1}, int64_t{3}, int64_t{0}),
        }
      ),
      al_cat("xfn_lnac715@12: ", rg)
    ),
    al_list(
      "link-adr-ymm127-header-span-hi",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac721",
        true,
        std::vector<AlVal>{
          al_list(int64_t{127}, int64_t{0}, int64_t{5}, int64_t{-32}),
          al_list(int64_t{112}, int64_t{1}, int64_t{0}, int64_t{1}),
          al_list(int64_t{80}, int64_t{2}, int64_t{1}),
          al_list(int64_t{35}, int64_t{2}, int64_t{3}),
          al_list(int64_t{34}, int64_t{2}, int64_t{3}),
          al_list(int64_t{1}, int64_t{3}, int64_t{2}),
        }
      ),
      al_cat("xfn_lnac721@13: ", rg)
    ),
    al_list(
      "link-adr-ymm106-header-lane3",
      true,
      xav_pol_link_r2_dump(
        "xfn_lnac722",
        true,
        std::vector<AlVal>{
          al_list(int64_t{106}, int64_t{0}, int64_t{5}, int64_t{-32}),
          al_list(int64_t{112}, int64_t{1}, int64_t{0}, int64_t{1}),
          al_list(int64_t{153}, int64_t{1}, int64_t{1}),
          al_list(int64_t{80}, int64_t{2}, int64_t{1}),
          al_list(int64_t{35}, int64_t{2}, int64_t{3}),
          al_list(int64_t{34}, int64_t{2}, int64_t{3}),
          al_list(int64_t{1}, int64_t{3}, int64_t{2}),
        }
      ),
      al_cat("xfn_lnac722@14: ", rg)
    ),
  };
}

/// Positive twins of the frame-link negatives: the own return address word and push-i header, own slots (GPR and XMM),
/// heap loads (plain and SIB) and a saved rbp only compared with rbp (no store, pass, return or escape) still verify.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_link_cases() {
  return std::vector<AlVal>{
    al_list(
      "link-pos-own-retaddr-load",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnkp1",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{8}),
          al_list(int64_t{10}, int64_t{9}, int64_t{0}),
        }
      )
    ),
    al_list(
      "link-pos-own-slot-reload",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnkp2",
        std::vector<AlVal>{
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{1}, int64_t{7}, int64_t{9}),
        }
      )
    ),
    al_list(
      "link-pos-heap-load-store",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnkp3",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{7}, int64_t{0}),
          al_list(int64_t{3}, int64_t{9}, int64_t{8}, int64_t{7}),
        }
      )
    ),
    al_list(
      "link-pos-saved-rbp-compare-only",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnkp4",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{0}),
          al_list(int64_t{22}, int64_t{9}, int64_t{5}),
          al_list(int64_t{4}, int64_t{9}, int64_t{0}),
        }
      )
    ),
    al_list(
      "link-pos-header-word-load",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnkp5",
        std::vector<AlVal>{
          al_list(int64_t{2}, int64_t{9}, int64_t{5}, int64_t{-8}),
          al_list(int64_t{10}, int64_t{9}, int64_t{0}),
        }
      )
    ),
    al_list(
      "link-pos-unframed-retaddr-load",
      true,
      xav_pol_dump(
        "xfn_lnkp6",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_lnkp6"),
          al_list(int64_t{2}, int64_t{9}, int64_t{4}, int64_t{0}),
          al_list(int64_t{10}, int64_t{9}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "link-pos-sib-heap-load",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnkp7",
        std::vector<AlVal>{
          al_list(int64_t{4}, int64_t{10}, int64_t{2}),
          al_list(int64_t{44}, int64_t{9}, int64_t{7}, int64_t{10}),
          al_list(int64_t{1}, int64_t{7}, int64_t{9}),
        }
      )
    ),
    al_list(
      "link-pos-xmm-own-slot",
      true,
      xav_pol_link_gc_dump(
        "xfn_lnkp8",
        std::vector<AlVal>{
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{7}),
          al_list(int64_t{95}, int64_t{0}, int64_t{5}, int64_t{-16}),
        }
      )
    ),
  };
}

/// Positive cases for raw-pointer vector software helpers (`rt_fma_soft_v2f64`, `rt_fma_soft_v4f32`, `rt_f16_narrow_v`,
/// `rt_f16_widen_v`) and exact boxed FMA/FP16 arities (`rt_b_f32_to_f16_bits`, `rt_b_f16_bits_to_f32`).
// local
[[nodiscard]] std::vector<AlVal> xav_pol_pos_vscr_cases() {
  return std::vector<AlVal>{
    al_list(
      "vscr-pos-fma-v2f64",
      true,
      xav_pol_dump(
        "xfn_vscrp1",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrp1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-64}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{16}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{32}, int64_t{0}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "vscr-pos-fma-v4f32",
      true,
      xav_pol_dump(
        "xfn_vscrp2",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrp2"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-64}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{16}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{32}, int64_t{0}),
          al_list(int64_t{9}, "rt_fma_soft_v4f32"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "vscr-pos-f16-narrow",
      true,
      xav_pol_dump(
        "xfn_vscrp3",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrp3"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{48}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-48}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{16}, int64_t{0}),
          al_list(int64_t{9}, "rt_f16_narrow_v"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "vscr-pos-f16-widen-01",
      true,
      xav_pol_dump(
        "xfn_vscrp4",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrp4"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{32}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-32}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{163}, int64_t{6}, int64_t{6}),
          al_list(int64_t{9}, "rt_f16_widen_v"),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-32}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{4}, int64_t{8}, int64_t{1}),
          al_list(int64_t{1}, int64_t{6}, int64_t{8}),
          al_list(int64_t{9}, "rt_f16_widen_v"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "vscr-pos-rsp-base-fma",
      true,
      xav_pol_dump(
        "xfn_vscrp5",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrp5"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{48}),
          al_list(int64_t{14}, int64_t{7}, int64_t{4}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{16}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{32}, int64_t{0}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
    al_list(
      "vscr-pos-f32-to-f16-dead-rsi",
      true,
      xav_pol_dump(
        "xfn_vscrp6",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrp6"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{14}, int64_t{6}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{9}, "rt_b_f32_to_f16_bits"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      )
    ),
  };
}

/// Negative cases for raw-pointer vector helpers (forged ptr, retaddr/GC/soffs/rsp overlap, uninit/fx output, OOB/TC
/// half selector, unframed CFI taint), returning pseudo-trap `rt_err_i64_msg`, and 3-arg `rt_b_f64_fma`/`rt_b_f32_fma`.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_vscr_cases() {
  return std::vector<AlVal>{
    al_list(
      "vscr-neg-fma-forged-int",
      true,
      xav_pol_dump(
        "xfn_vscrn1",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{4096}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "is not a known-offset frame pointer for rt_fma_soft_v2f64"
    ),
    al_list(
      "vscr-neg-fma-retaddr",
      true,
      xav_pol_dump(
        "xfn_vscrn2",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn2"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{8}),
          al_list(int64_t{9}, "rt_fma_soft_v4f32"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "overlaps protected frame header for rt_fma_soft_v4f32"
    ),
    al_list(
      "vscr-neg-f16n-tc",
      true,
      xav_pol_dump(
        "xfn_vscrn3",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn3"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{70}, int64_t{7}, int64_t{0}),
          al_list(int64_t{9}, "rt_f16_narrow_v"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "thread-context pointer passed in rdi to rt_f16_narrow_v"
    ),
    al_list(
      "vscr-neg-f16w-half-oob",
      true,
      xav_pol_dump(
        "xfn_vscrn4",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn4"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{32}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-32}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{4}, int64_t{6}, int64_t{2}),
          al_list(int64_t{9}, "rt_f16_widen_v"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
    ),
    al_list(
      "vscr-neg-f16w-half-neg",
      true,
      xav_pol_dump(
        "xfn_vscrn5",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn5"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{32}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-32}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{4}, int64_t{6}, int64_t{-1}),
          al_list(int64_t{9}, "rt_f16_widen_v"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
    ),
    al_list(
      "vscr-neg-f16w-half-tc",
      true,
      xav_pol_dump(
        "xfn_vscrn6",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn6"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{32}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-32}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{70}, int64_t{6}, int64_t{0}),
          al_list(int64_t{9}, "rt_f16_widen_v"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "rt_f16_widen_v half selector in rsi is not proven in {0, 1}"
    ),
    al_list(
      "vscr-neg-fma-below-rsp",
      true,
      xav_pol_dump(
        "xfn_vscrn7",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn7"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{32}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-64}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "below allocated stack rsp for rt_fma_soft_v2f64"
    ),
    al_list(
      "vscr-neg-fma-gc-overlap",
      true,
      xav_pol_dump(
        "xfn_vscrn8",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn8"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{12}, int64_t{4}, int64_t{48}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-56}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "overlaps GC-root slots for rt_fma_soft_v2f64"
    ),
    al_list(
      "vscr-neg-fma-soffs-overlap",
      true,
      xav_pol_dump(
        "xfn_vscrn9",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn9"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{56}),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{3}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-56}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{2}, int64_t{3}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "overlaps saved callee-saved register slot for rt_fma_soft_v2f64"
    ),
    al_list(
      "vscr-neg-fma-uninit-out",
      true,
      xav_pol_dump(
        "xfn_vscrn10",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn10"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-64}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "is not pre-initialized raw scratch for rt_fma_soft_v2f64"
    ),
    al_list(
      "vscr-neg-fma-fx-out",
      true,
      xav_pol_dump(
        "xfn_vscrn11",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn11"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-64}, int64_t{8}),
          al_list(int64_t{142}, int64_t{5}, int64_t{-56}, int64_t{8}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-64}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "is not pre-initialized raw scratch for rt_fma_soft_v2f64"
    ),
    al_list(
      "vscr-neg-fma-cfi-reload",
      true,
      xav_pol_dump(
        "xfn_vscrn12",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn12"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{12}, int64_t{4}, int64_t{64}),
          al_list(int64_t{14}, int64_t{7}, int64_t{5}, int64_t{-64}),
          al_list(int64_t{98}, int64_t{7}, int64_t{0}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{16}, int64_t{0}),
          al_list(int64_t{98}, int64_t{7}, int64_t{32}, int64_t{0}),
          al_list(int64_t{9}, "rt_fma_soft_v2f64"),
          al_list(int64_t{2}, int64_t{10}, int64_t{5}, int64_t{-64}),
          al_list(int64_t{14}, int64_t{11}, int64_t{10}, int64_t{-4}),
          al_list(int64_t{13}, int64_t{11}, int64_t{7}),
          al_list(int64_t{5}, "ne", "rt_err_notfn"),
          al_list(int64_t{2}, int64_t{11}, int64_t{10}, int64_t{4}),
          al_list(int64_t{59}, int64_t{11}),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "unverified call-r target r11"
    ),
    al_list(
      "vscr-neg-err-i64-msg",
      true,
      xav_pol_dump(
        "xfn_vscrn13",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn13"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{0}),
          al_list(int64_t{9}, "rt_err_i64_msg"),
          al_list(int64_t{70}, int64_t{11}, int64_t{0}),
          al_list(int64_t{4}, int64_t{0}, int64_t{999999999}),
          al_list(int64_t{3}, int64_t{11}, int64_t{328}, int64_t{0}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "non-user-callable runtime routine: rt_err_i64_msg"
    ),
    al_list(
      "vscr-neg-f64-fma-rdx-tc",
      true,
      xav_pol_dump(
        "xfn_vscrn14",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn14"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{70}, int64_t{2}, int64_t{0}),
          al_list(int64_t{9}, "rt_b_f64_fma"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "thread-context pointer passed in rdx to rt_b_f64_fma"
    ),
    al_list(
      "vscr-neg-f32-fma-rdx-fp",
      true,
      xav_pol_dump(
        "xfn_vscrn15",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_vscrn15"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{14}, int64_t{2}, int64_t{5}, int64_t{-16}),
          al_list(int64_t{9}, "rt_b_f32_fma"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "frame pointer passed in rdx to rt_b_f32_fma"
    ),
  };
}

/// Negative soundness regressions for raw-return GC-root forgery, Tier A pal/lib wildcards, strict-unpriv
/// capability bypasses (`secret_slot_random`, `make_pid`, `rt_clo_pal_*`), and raw pointers into `rt_b_map_*_raw`.
// local
[[nodiscard]] std::vector<AlVal> xav_pol_neg_r360_cases() {
  return std::vector<AlVal>{
    al_list(
      "r360-neg-i64-bit-raw-gc-forge",
      nullptr,
      xav_pol_dump(
        "xfn_r360n1",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_r360n1"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{16}),
          al_list(int64_t{9}, "rt_b_i64_bit_raw"),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_str"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "r360-neg-cmp-gc-forge",
      nullptr,
      xav_pol_dump(
        "xfn_r360n2",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_r360n2"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{8}),
          al_list(int64_t{4}, int64_t{6}, int64_t{16}),
          al_list(int64_t{9}, "rt_cmp"),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_str"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "r360-neg-f64-unbox-gc-forge",
      nullptr,
      xav_pol_dump(
        "xfn_r360n3",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_r360n3"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{4}, int64_t{7}, int64_t{8}),
          al_list(int64_t{9}, "rt_f64_unbox"),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_str"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "r360-neg-arena-enter-gc-forge",
      nullptr,
      xav_pol_dump(
        "xfn_r360n4",
        int64_t{1},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_r360n4"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{1}),
          al_list(int64_t{20}, int64_t{7}),
          al_list(int64_t{9}, "rt_arena_enter"),
          al_list(int64_t{3}, int64_t{5}, int64_t{-16}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_str"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "R1 violation: raw/uninit value live in GC-root slot"
    ),
    al_list(
      "r360-neg-strict-secret-slot-random",
      true,
      xav_pol_dump(
        "xfn_r360n5",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_r360n5"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{256}),
          al_list(int64_t{9}, "rt_b_secret_slot_random"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden effectful runtime routine under --strict-unpriv: rt_b_secret_slot_random"
    ),
    al_list(
      "r360-neg-strict-make-pid",
      true,
      xav_pol_dump(
        "xfn_r360n6",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_r360n6"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{8}),
          al_list(int64_t{9}, "rt_b_make_pid"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden effectful runtime routine under --strict-unpriv: rt_b_make_pid"
    ),
    al_list(
      "r360-neg-strict-clo-pal-mmap",
      true,
      xav_pol_dump(
        "xfn_r360n7",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_r360n7"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{15}, int64_t{0}, "rt_clo_pal_mmap"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "forbidden lea-rip of effectful builtin closure under --strict-unpriv: rt_clo_pal_mmap"
    ),
    al_list(
      "r360-neg-tiera-fbip-lib",
      nullptr,
      xav_pol_dump(
        "xfn_r360n8",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_r360n8"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{0}),
          al_list(int64_t{9}, "rt_fbip_lib_init"),
          al_list(int64_t{4}, int64_t{0}, int64_t{7}),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "non-user-callable runtime routine: rt_fbip_lib_init"
    ),
    al_list(
      "r360-neg-raw-map-get-raw",
      nullptr,
      xav_pol_dump(
        "xfn_r360n9",
        int64_t{0},
        std::vector<AlVal>{
          al_list(int64_t{0}, "xfn_r360n9"),
          al_list(int64_t{18}, int64_t{5}),
          al_list(int64_t{1}, int64_t{5}, int64_t{4}),
          al_list(int64_t{20}, int64_t{0}),
          al_list(int64_t{4}, int64_t{7}, int64_t{4098}),
          al_list(int64_t{4}, int64_t{6}, int64_t{7}),
          al_list(int64_t{9}, "rt_b_map_get_raw"),
          al_list(int64_t{1}, int64_t{4}, int64_t{5}),
          al_list(int64_t{19}, int64_t{5}),
          al_list(int64_t{21}),
        }
      ),
      "raw/unboxed value passed in rdi to rt_b_map_get_raw"
    ),
    al_list(
      "r956-neg-bt-clob-dead-je",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_r956c",
            int64_t{0},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_r956c"),
              sexp(int64_t{4}, int64_t{2}, int64_t{99}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{21})
            )
          ),
          al_list(
            "xfn_r956a",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_r956a"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_r956c"),
              sexp(int64_t{4}, int64_t{7}, int64_t{15}),
              sexp(int64_t{4}, int64_t{6}, int64_t{3}),
              sexp(int64_t{263}, int64_t{7}, int64_t{6}),
              sexp(int64_t{4}, int64_t{2}, int64_t{0}),
              sexp(int64_t{5}, "e", ".Lb"),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21}),
              sexp(int64_t{0}, ".Lb"),
              sexp(int64_t{4}, int64_t{0}, int64_t{15}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
        }
      ),
      "condition code 'e' reads non-CF flag after bt-rr (op 263)"
    ),
    al_list(
      "r956-neg-bt-clob-dead-cmove",
      nullptr,
      xav_pol_fns_dump(
        std::vector<AlVal>{
          al_list(
            "xfn_r956c2",
            int64_t{0},
            int64_t{0},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_r956c2"),
              sexp(int64_t{4}, int64_t{2}, int64_t{99}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{21})
            )
          ),
          al_list(
            "xfn_r956b",
            int64_t{0},
            int64_t{80},
            true,
            sexp(
              sexp(int64_t{0}, "xfn_r956b"),
              sexp(int64_t{18}, int64_t{5}),
              sexp(int64_t{1}, int64_t{5}, int64_t{4}),
              sexp(int64_t{20}, int64_t{0}),
              sexp(int64_t{12}, int64_t{4}, int64_t{8}),
              sexp(int64_t{9}, "xfn_r956c2"),
              sexp(int64_t{4}, int64_t{7}, int64_t{15}),
              sexp(int64_t{4}, int64_t{6}, int64_t{3}),
              sexp(int64_t{263}, int64_t{7}, int64_t{6}),
              sexp(int64_t{4}, int64_t{2}, int64_t{0}),
              sexp(int64_t{76}, "e", int64_t{0}, int64_t{7}),
              sexp(int64_t{4}, int64_t{0}, int64_t{7}),
              sexp(int64_t{1}, int64_t{4}, int64_t{5}),
              sexp(int64_t{19}, int64_t{5}),
              sexp(int64_t{21})
            )
          ),
        }
      ),
      "condition code 'e' reads non-CF flag after bt-rr (op 263)"
    ),
  };
}

/// Execute the complete Phase V1/V2 MIR soundness policy self-test suite (rslots/ubnd units, positives, negatives and
/// the 160-seed adversarial fuzzer). Positive ACR cases use public entries; negative ACR cases use internal entries.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xav_run_v1_policy_tests(std::vector<AlVal> rt_a) {
  const auto rt_b = xav_make_rt_tables_opts(true);
  const auto poss = xav_pol_acr_pos(
    xav_pol_acr_public(),
    al_append(xav_pol_pos_cases(), al_append(xav_pol_pos_v2_cases(), al_append(xav_pol_pos_v3_cases(), al_append(xav_pol_pos_arity_cases(), al_append(xav_pol_pos_clo_cases(), al_append(al_append(xav_pol_pos_s1_cases(), al_append(xav_pol_pos_s1_nhr_slot_cases(), al_append(xav_pol_pos_s1_nhr_dead_cases(), al_append(xav_pol_pos_s1_nhr_scope_cases(), xav_pol_pos_s1_nhr_fphdr_cases())))), al_append(xav_pol_pos_jtbl_copy_cases(), al_append(xav_pol_pos_isr_cases(), al_append(al_append(xav_pol_pos_tsv_all(), xav_pol_pos_fp3_cases()), al_append(al_append(xav_pol_pos_bsx_cases(), xav_pol_pos_link_cases()), al_append(xav_pol_pos_vscr_cases(), xav_pol_pos_vscr_ext_cases())))))))))))
  );
  const auto negs = xav_pol_acr_neg(
    xav_pol_acr_internal(),
    al_append(xav_pol_neg_jtbl_cases(), al_append(xav_pol_neg_call_cases(), al_append(xav_pol_neg_v2_jtbl_cases(), al_append(xav_pol_neg_v2_policy_cases(), al_append(xav_pol_neg_v3_cases(), al_append(xav_pol_neg_arity_cases(), al_append(xav_pol_neg_clo_cases(), al_append(xav_pol_neg_s1_frame_cases(), al_append(al_append(xav_pol_neg_s1_nhr_cases(), al_append(xav_pol_neg_s1_nhr_join_cases(), al_append(xav_pol_neg_s1_nhr_slot_cases(), al_append(xav_pol_neg_s1_nhr_slot2_cases(), al_append(xav_pol_neg_s1_nhr_dead_cases(), al_append(xav_pol_neg_s1_nhr_dead2_cases(), al_append(xav_pol_neg_s1_nhr_scope_cases(), al_append(xav_pol_neg_s1_nhr_lane_slot_cases(), al_append(xav_pol_neg_s1_nhr_fphdr_cases(), xav_pol_neg_s1_nhr_cmp_cases()))))))))), al_append(xav_pol_neg_s1_ipra_cases(), al_append(xav_pol_neg_s1_r2_cases(), al_append(xav_pol_neg_isr_cases(), al_append(al_append(xav_pol_neg_tsv_all(), al_append(xav_pol_neg_fp3_cases(), xav_pol_neg_fp3b_cases())), al_append(xav_pol_neg_bsx_cases(), al_append(al_append(xav_pol_neg_link_cases_a(), xav_pol_neg_link_cases_b()), al_append(xav_pol_neg_link_adr_cases(), al_append(xav_pol_neg_vscr_cases(), al_append(xav_pol_neg_vscr_ext_cases(), al_append(xav_pol_neg_r191_low4_cases(), xav_pol_neg_r360_cases())))))))))))))))))))
  );
  const auto [oku, erru] = xav_run_rslots_ubnd_unit_tests(rt_a);
  if (al_is_null(oku)) {
    return std::make_tuple(nullptr, int64_t{0}, int64_t{0}, erru);
  } else {
    const auto [okv, errv] = xav_run_vscr_unit_tests();
    if (al_is_null(okv)) {
      return std::make_tuple(nullptr, int64_t{0}, int64_t{0}, errv);
    } else {
      const auto [okp, np, errp] = xav_run_pol_pos_loop(poss, rt_a, rt_b, int64_t{0});
      if (al_is_null(okp)) {
        return std::make_tuple(nullptr, int64_t{0}, int64_t{0}, errp);
      } else {
        const auto [okn, nn, errn] = xav_run_pol_neg_loop(negs, rt_a, rt_b, int64_t{0});
        if (al_is_null(okn)) {
          return std::make_tuple(nullptr, np, nn, errn);
        } else {
          const auto [okf, nf, errf] = xav_pol_fuzz_loop(int64_t{0}, int64_t{20261206}, rt_a, rt_b);
          if (al_is_null(okf)) {
            return std::make_tuple(nullptr, np, al_fx_add(nn, nf), errf);
          } else {
            return std::make_tuple(true, np, al_fx_add(nn, nf), nullptr);
          }
        }
      }
    }
  }
}

