// [Alien pure view (cpp) | 171 fns, 0 structs | 38 effectful]
// effects: sys-exec=9, io=2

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
template <typename A, typename B> inline auto al_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_floating_point_v<DA> && std::is_floating_point_v<DB>) {
    return static_cast<double>(a) / static_cast<double>(b);
  } else if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    const int64_t x = static_cast<int64_t>(a), y = static_cast<int64_t>(b);
    if (y == 0) throw std::runtime_error("division by zero");
    if (x == (-9223372036854775807LL - 1) && y == -1) return static_cast<int64_t>(-9223372036854775807LL - 1);
    const int64_t q = x / y, r = x % y;
    return (r != 0 && ((x < 0) != (y < 0))) ? (q - 1) : q;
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
inline AlVal al_quasiquote(AlVal x) { return x; }
inline AlVal al_unquote(AlVal x) { return x; }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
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
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline int64_t al_sys_unlink(const std::string&) { return 0; }

[[nodiscard]] AlVal xat_path_join(auto dir, auto name);
[[nodiscard]] AlVal xat_ms_since(auto t0);
[[nodiscard]] AlVal xat_check_objdump_elf_run(auto od, auto bin, auto label);
[[nodiscard]] AlVal xat_syms_nonempty_p(auto xs);
[[nodiscard]] std::tuple<AlVal, AlVal> xat_add_trait_methods_loop(auto sigs, auto arities, auto names);
[[nodiscard]] AlVal xat_proper_list_p(auto xs);
[[nodiscard]] AlVal xat_audit_trait_defaults(auto ms, auto arities, auto builtins, auto specials, auto issues);
[[nodiscard]] AlVal xat_audit_impl_clauses(auto cls, auto arities, auto builtins, auto specials, auto issues);
[[nodiscard]] AlVal xat_trait_sigs_ok_p(auto sigs);
[[nodiscard]] AlVal xat_trait_sigs_ok_loop(auto sigs);

/// Discovered pure test-assertion macros (via alien-fmt --discover-macros)
/// Invoke a compiled binary's `--call` entrypoint and assert exact trimmed stdout.
// macro
[[nodiscard]] AlVal xat_call_ok(auto bin, auto fn, auto exp_, auto msg) {
  return al_quasiquote(sexp(
    al_sym("xat-expect-ok-exact"),
    sexp(al_sym("list"), al_unquote(bin), "--call", al_unquote(fn)),
    al_unquote(exp_),
    al_unquote(msg)
  ));
}

/// Invoke a command with two leading flags plus `--call` and assert exact trimmed stdout.
// macro
[[nodiscard]] AlVal xat_cmd_call_ok(auto bin, auto arg1, auto arg2, auto fn, auto exp_, auto msg) {
  return al_quasiquote(sexp(
    al_sym("xat-expect-ok-exact"),
    sexp(
      al_sym("list"),
      al_unquote(bin),
      al_unquote(arg1),
      al_unquote(arg2),
      "--call",
      al_unquote(fn)
    ),
    al_unquote(exp_),
    al_unquote(msg)
  ));
}

/// Expand a table of subprocess assertions into one eager `xat-first-err` chain: `(:ok argv toks label)`, `(:fail ...)`,
/// `(:fail-out ...)` and `(:exact argv exp label)` rows splice into `(list ...)`, `(:lean ref row)` skips row without
/// lean (logged under the row label), and any other form passes through unchanged.
// macro
[[nodiscard]] AlVal xat_checks(const std::vector<AlVal>& rows) {
  const auto call = [=](auto fn, auto r, auto toks) -> AlVal {
    return al_list(fn, al_cons(al_sym("list"), al_nth(int64_t{1}, r)), toks, al_nth(int64_t{3}, r));
  };
  const auto toks = [=](auto r) -> AlVal {
    if (al_is_null(al_nth(int64_t{2}, r))) {
      return nullptr;
    } else {
      return al_cons(al_sym("list"), al_nth(int64_t{2}, r));
    }
  };
  const auto conv = [=](auto r) -> AlVal {
    const auto k = al_if(al_is_pair(r), [&]() { return al_head(r); }, [&]() { return nullptr; });
    if (al_eq(k, al_sym(":ok"))) {
      return call(al_sym("xat-expect-ok-tokens"), r, toks(r));
    } else if (al_eq(k, al_sym(":fail"))) {
      return call(al_sym("xat-expect-fail-tokens"), r, toks(r));
    } else if (al_eq(k, al_sym(":fail-out"))) {
      return call(al_sym("xat-expect-fail-stdout-tokens"), r, toks(r));
    } else if (al_eq(k, al_sym(":exact"))) {
      return call(al_sym("xat-expect-ok-exact"), r, al_nth(int64_t{2}, r));
    } else {
      return r;
    }
  };
  const auto lean = [=](auto r) -> AlVal {
    if (al_is_pair(r) && al_eq(al_head(r), al_sym(":lean"))) {
      return al_list(
        al_sym("if"),
        al_list(
          al_sym("xat-lean-skip"),
          al_nth(int64_t{3}, al_nth(int64_t{2}, r)),
          al_nth(int64_t{1}, r)
        ),
        nullptr,
        conv(al_nth(int64_t{2}, r))
      );
    } else {
      return conv(r);
    }
  };
  const auto go = [=](auto self, auto xs, auto acc) -> AlVal {
    if (al_is_null(xs)) {
      return al_reverse(acc);
    } else {
      return self(self, al_tail(xs), al_cons(lean(al_head(xs)), acc));
    }
  };
  return al_list(al_sym("xat-first-err"), al_cons(al_sym("list"), go(go, rows, nullptr)));
}

/// Bind a `(values ok out ...)` check result and short-circuit to the `out` diagnostic unless `ok`, else evaluate body.
// macro
[[nodiscard]] AlVal xat_bind_ok(auto vars, auto call, auto body) {
  return al_quasiquote(sexp(
    al_sym("bind"),
    al_unquote(vars),
    al_unquote(call),
    sexp(
      al_sym("if"),
      sexp(al_sym("null"), al_unquote(al_head(vars))),
      al_unquote(al_head(al_tail(vars))),
      al_unquote(body)
    )
  ));
}

/// Bind a `(values err ...)` result and short-circuit to `err` when it is non-nil, else evaluate body.
// macro
[[nodiscard]] AlVal xat_bind_err(auto vars, auto call, auto body) {
  return al_quasiquote(sexp(
    al_sym("bind"),
    al_unquote(vars),
    al_unquote(call),
    sexp(
      al_sym("if"),
      sexp(al_sym("not"), sexp(al_sym("null"), al_unquote(al_head(vars)))),
      al_unquote(al_head(vars)),
      al_unquote(body)
    )
  ));
}

/// Print a phase `[PASS]` banner with the milliseconds elapsed since `t0` and return nil to end an error chain.
// effects: !io
[[nodiscard]] AlVal xat_pass(auto t0, auto name, auto msg) {
  (void)(al_print(al_cat("  [PASS] ", name, " (", al_str(xat_ms_since(t0)), " ms): ", msg)));
  return nullptr;
}

/// Write fixture text to a file under a scratch directory and return its path, so one binding names and populates it.
// effects: !fs
[[nodiscard]] AlVal xat_put_file(auto dir, auto name, auto text) {
  const auto p = xat_path_join(dir, name);
  (void)(al_write_file(p, text));
  return p;
}

/// Test whether a substring appears anywhere inside a target string.
[[nodiscard]] AlVal xat_contains(auto hay, auto needle) {
  return (al_string_find(hay, needle, int64_t{0}) >= int64_t{0});
}

/// Test whether a string begins with a given prefix.
[[nodiscard]] AlVal xat_startswith(auto s, auto pfx) {
  return al_string_eq_at(s, int64_t{0}, pfx);
}

/// Test whether a string ends with a given suffix.
[[nodiscard]] AlVal xat_endswith(auto s, auto sfx) {
  const auto ls = al_len(s);
  const auto lf = al_len(sfx);
  if (ls < lf) {
    return nullptr;
  } else {
    return al_string_eq_at(s, al_fx_sub(ls, lf), sfx);
  }
}

/// Classify ASCII whitespace byte codes (space, tab, LF, CR).
[[nodiscard]] AlVal xat_is_ws_cc(auto cc) {
  return ((cc == int64_t{32}) || (cc == int64_t{9}) || (cc == int64_t{10}) || (cc == int64_t{13}));
}

/// Scan backward past trailing LF/CR bytes to normalize subprocess output.
[[nodiscard]] AlVal xat_rstrip_nl_loop(auto s, auto end) {
  if (end <= int64_t{0}) {
    return "";
  } else {
    const auto cc = al_at(s, al_fx_sub(end, int64_t{1}));
    if ((cc == int64_t{10}) || (cc == int64_t{13})) {
      return xat_rstrip_nl_loop(s, al_fx_sub(end, int64_t{1}));
    } else {
      return al_sub(s, int64_t{0}, end);
    }
  }
}

/// Strip trailing newline and carriage-return characters from command output.
[[nodiscard]] AlVal xat_rstrip_nl(auto s) {
  return xat_rstrip_nl_loop(s, al_len(s));
}

/// Advance past leading ASCII whitespace to find the first non-blank byte offset.
[[nodiscard]] AlVal xat_trim_left(auto s, auto idx, auto n) {
  if (idx >= n) {
    return n;
  } else if (al_truthy(xat_is_ws_cc(al_at(s, idx)))) {
    return xat_trim_left(s, al_fx_add(idx, int64_t{1}), n);
  } else {
    return idx;
  }
}

/// Retreat past trailing ASCII whitespace to find the end of trimmed text.
[[nodiscard]] AlVal xat_trim_right(auto s, auto end, auto lo) {
  if (end <= lo) {
    return lo;
  } else if (al_truthy(xat_is_ws_cc(al_at(s, al_fx_sub(end, int64_t{1}))))) {
    return xat_trim_right(s, al_fx_sub(end, int64_t{1}), lo);
  } else {
    return end;
  }
}

/// Remove leading and trailing ASCII whitespace for exact output comparisons.
[[nodiscard]] AlVal xat_trim(auto s) {
  const auto n = al_len(s);
  const auto lo = xat_trim_left(s, int64_t{0}, n);
  const auto hi = xat_trim_right(s, n, lo);
  if (lo >= hi) {
    return "";
  } else {
    return al_sub(s, lo, hi);
  }
}

/// Scan backward for the final `/` separator in a filesystem path.
[[nodiscard]] AlVal xat_last_slash_loop(auto s, auto idx) {
  if (idx < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, idx) == int64_t{47}) {
    return idx;
  } else {
    return xat_last_slash_loop(s, al_fx_sub(idx, int64_t{1}));
  }
}

/// Drop redundant trailing `/` characters from a non-root directory path.
[[nodiscard]] AlVal xat_strip_trailing_slash(auto s, auto end) {
  if ((end > int64_t{1}) && (al_at(s, al_fx_sub(end, int64_t{1})) == int64_t{47})) {
    return xat_strip_trailing_slash(s, al_fx_sub(end, int64_t{1}));
  } else {
    return end;
  }
}

/// Compute a path's parent directory (returning `..` when relative without a slash).
[[nodiscard]] AlVal xat_dirname(auto path) {
  const auto end = xat_strip_trailing_slash(path, al_len(path));
  const auto idx = xat_last_slash_loop(path, al_fx_sub(end, int64_t{1}));
  if (idx < int64_t{0}) {
    return "..";
  } else if (idx == int64_t{0}) {
    return "/";
  } else {
    return al_sub(path, int64_t{0}, idx);
  }
}

/// Join a directory prefix and child name with a single `/` separator.
[[nodiscard]] AlVal xat_path_join(auto dir, auto name) {
  const auto n = al_len(dir);
  if (n == int64_t{0}) {
    return name;
  } else if (al_at(dir, al_fx_sub(n, int64_t{1})) == int64_t{47}) {
    return al_cat(dir, name);
  } else {
    return al_cat(dir, "/", name);
  }
}

/// Advance past contiguous ASCII decimal digits when parsing telemetry counters.
[[nodiscard]] AlVal xat_scan_digits_end(auto s, auto idx, auto n) {
  if (idx >= n) {
    return idx;
  } else {
    const auto cc = al_at(s, idx);
    if ((cc >= int64_t{48}) && (cc <= int64_t{57})) {
      return xat_scan_digits_end(s, al_fx_add(idx, int64_t{1}), n);
    } else {
      return idx;
    }
  }
}

/// Extract the non-negative decimal integer immediately following a marker (e.g., `GC_COLLECTIONS=`), or -1.
[[nodiscard]] AlVal xat_extract_int_after(auto s, auto marker) {
  const auto pos = al_string_find(s, marker, int64_t{0});
  if (pos < int64_t{0}) {
    return int64_t{-1};
  } else {
    const auto st = al_fx_add(pos, al_len(marker));
    const auto en = xat_scan_digits_end(s, st, al_len(s));
    if (en <= st) {
      return int64_t{-1};
    } else {
      return al_int(al_sub(s, st, en));
    }
  }
}

/// Scan backward from the end of trimmed text to locate the start of its last line.
[[nodiscard]] AlVal xat_last_line_loop(auto s, auto idx) {
  if (idx < int64_t{0}) {
    return int64_t{0};
  } else if (al_at(s, idx) == int64_t{10}) {
    return al_fx_add(idx, int64_t{1});
  } else {
    return xat_last_line_loop(s, al_fx_sub(idx, int64_t{1}));
  }
}

/// Extract the final non-empty trimmed line of CLI stdout for result assertions.
[[nodiscard]] AlVal xat_last_nonempty_line(auto s) {
  const auto tr = xat_trim(s);
  const auto n = al_len(tr);
  if (n == int64_t{0}) {
    return "";
  } else {
    const auto st = xat_last_line_loop(tr, al_fx_sub(n, int64_t{1}));
    return xat_trim(al_sub(tr, st, n));
  }
}

/// Tail-recursive list length counter avoiding stack overflow and improper-list crashes on large form lists.
[[nodiscard]] AlVal xat_list_len_loop(auto xs, auto acc) {
  if (al_is_pair(xs)) {
    return xat_list_len_loop(al_tail(xs), al_fx_add(acc, int64_t{1}));
  } else {
    return acc;
  }
}

/// Compute proper list length for arity and count checks.
[[nodiscard]] AlVal xat_list_len(auto xs) {
  return xat_list_len_loop(xs, int64_t{0});
}

/// Prepend reversed elements onto a tail list in O(n) time.
[[nodiscard]] AlVal xat_rev_prepend(auto xs, auto tail) {
  if (al_is_null(xs)) {
    return tail;
  } else {
    return xat_rev_prepend(al_tail(xs), al_cons(al_head(xs), tail));
  }
}

/// Concatenate two lists tail-recursively without deep call stacks.
[[nodiscard]] AlVal xat_append_list(auto a, auto b) {
  return xat_rev_prepend(al_reverse(a), b);
}

/// Compute non-negative elapsed milliseconds since a `sys-time-ns` timestamp.
// effects: !io
[[nodiscard]] AlVal xat_ms_since(auto t0) {
  const auto dt = (al_sys_time_ns() - t0);
  if (dt < int64_t{0}) {
    return int64_t{0};
  } else {
    return al_div(dt, int64_t{1000000});
  }
}

/// Truncate long diagnostic strings so failure messages stay concise.
[[nodiscard]] AlVal xat_trunc(auto s, auto maxn) {
  if (al_len(s) <= maxn) {
    return s;
  } else {
    return al_sub(s, int64_t{0}, maxn);
  }
}

/// Generate space-separated `pfx0 pfx1 ...` parameter names for stress tests (e.g., 130-arg calls).
[[nodiscard]] AlVal xat_gen_prefixed_loop(auto pfx, auto cur, auto lim, auto acc) {
  if (cur >= lim) {
    return al_string_join(al_reverse(acc), " ");
  } else {
    return xat_gen_prefixed_loop(
      pfx,
      al_fx_add(cur, int64_t{1}),
      lim,
      al_cons(al_cat(pfx, al_str(cur)), acc)
    );
  }
}

/// Generate space-separated integer literals `cur..lim` for generated call sites.
[[nodiscard]] AlVal xat_gen_range_loop(auto cur, auto lim, auto acc) {
  if (cur > lim) {
    return al_string_join(al_reverse(acc), " ");
  } else {
    return xat_gen_range_loop(al_fx_add(cur, int64_t{1}), lim, al_cons(al_str(cur), acc));
  }
}

/// Verify every required substring appears in output, returning a diagnostic for the first missing token.
[[nodiscard]] AlVal xat_check_all_tokens(auto s, auto toks) {
  if (al_is_null(toks)) {
    return nullptr;
  } else if (al_truthy(xat_contains(s, al_head(toks)))) {
    return xat_check_all_tokens(s, al_tail(toks));
  } else {
    return al_cat("missing token: ", al_head(toks));
  }
}

/// Insert a list of string keys into a HAMT map as a membership set.
[[nodiscard]] AlVal xat_map_put_list(auto m, auto xs) {
  if (al_is_null(xs)) {
    return m;
  } else {
    return xat_map_put_list(al_put(m, al_head(xs), true), al_tail(xs));
  }
}

/// Check whether a filesystem path exists via `sys-stat`.
// effects: !fs-ro
[[nodiscard]] AlVal xat_stat_exists(auto path) {
  return (!al_is_null(al_sys_stat(path)));
}

/// Probe standard system directories for an executable regular file matching a bare tool name.
// effects: !fs-ro
[[nodiscard]] AlVal xat_which_loop(auto name, auto dirs) {
  if (al_is_null(dirs)) {
    return "";
  } else {
    const auto p = al_cat(al_head(dirs), "/", name);
    const auto st = al_sys_stat(p);
    if ((!al_is_null(st)) &&
      (!(al_truthy(al_nth(int64_t{3}, st)))) &&
      (!((al_nth(int64_t{2}, st) & int64_t{73}) == int64_t{0}))) {
      return p;
    } else {
      return xat_which_loop(name, al_tail(dirs));
    }
  }
}

/// Safely probe `$HOME/.local/bin` for an optional tool only when owned by uid and not group/world-writable.
// effects: !exec
[[nodiscard]] AlVal xat_which_local(auto name) {
  const auto sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ?\?\?\?\?\?\?\?w*) return 1;; ?\?\?\?\?w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac";
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", name), "");
  if (al_head(ex) == int64_t{0}) {
    return al_head(al_tail(ex));
  } else {
    return "";
  }
}

/// Resolve an optional host tool's absolute path in system dirs or safe `$HOME/.local/bin`, else `""`.
// effects: (!fs-ro !exec)
[[nodiscard]] AlVal xat_which(auto name) {
  const auto p = xat_which_loop(name, al_list("/usr/bin", "/bin", "/usr/local/bin"));
  if (al_equal(p, "")) {
    return xat_which_local(name);
  } else {
    return p;
  }
}

/// Recover the active `xa_self_test.*` scratch root from any temporary file path for skip logging.
[[nodiscard]] AlVal xat_td_of(auto path) {
  const auto pos = al_string_find(path, "xa_self_test.", int64_t{0});
  if (pos < int64_t{0}) {
    return "";
  } else {
    const auto sl = al_string_find(path, "/", pos);
    if (sl < int64_t{0}) {
      return path;
    } else {
      const auto nxt = al_fx_add(sl, int64_t{1});
      if (al_string_eq_at(path, nxt, "c_")) {
        const auto sl2 = al_string_find(path, "/", nxt);
        if (sl2 < int64_t{0}) {
          return path;
        } else {
          return al_sub(path, int64_t{0}, sl2);
        }
      } else {
        return al_sub(path, int64_t{0}, sl);
      }
    }
  }
}

/// Print a `[SKIP]` notice for a missing optional tool and record it in `skips.log` so it is never counted as PASS.
// effects: (!io !fs)
[[nodiscard]] AlVal xat_skip(auto tool, auto label, auto ref_path) {
  const auto td = xat_td_of(ref_path);
  (void)(al_print(al_cat("  [SKIP] ", label, al_if(al_equal(tool, "="), [&]() { return ""; }, [&]() { return al_cat(": ", tool, " not found"); }))));
  if (al_equal(td, "")) {
    (void)(nullptr);
  } else {
    const auto lp = al_cat(td, "/skips.log");
    const auto old = al_if(al_truthy(xat_stat_exists(lp)), [&]() { return al_read_file(lp); }, [&]() { return ""; });
    (void)(al_write_file(lp, al_cat(old, tool, "|", label, "\n")));
  }
  return nullptr;
}

/// Read the accumulated `skips.log` entries from a phase's temp directory.
// effects: !fs
[[nodiscard]] AlVal xat_read_skips(auto td) {
  const auto lp = al_cat(td, "/skips.log");
  if (al_truthy(xat_stat_exists(lp))) {
    return al_read_file(lp);
  } else {
    return "";
  }
}

/// Count newline-delimited entries in a string (used to tally logged skips).
[[nodiscard]] AlVal xat_count_lines_loop(auto s, auto idx, auto n, auto acc) {
  if (idx >= n) {
    return acc;
  } else {
    return xat_count_lines_loop(
      s,
      al_fx_add(idx, int64_t{1}),
      n,
      al_if((al_at(s, idx) == int64_t{10}), [&]() { return al_fx_add(acc, int64_t{1}); }, [&]() { return acc; })
    );
  }
}

/// Locate an executable `lean` binary in safe user install directories or PATH for `--verify` checks.
// effects: !exec
[[nodiscard]] AlVal xat_lean_path() {
  const auto sh_cmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ?\?\?\?\?\?\?\?w*) return 1;; ?\?\?\?\?w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac";
  const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd), "");
  return xat_trim(al_head(al_tail(ex)));
}

/// Returns t (after printing/logging a [SKIP]) when lean is missing, nil when present.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_lean_skip(auto label, auto ref_path) {
  if (al_truthy(xat_has_lean_p())) {
    return nullptr;
  } else {
    (void)(xat_skip("lean", label, ref_path));
    return true;
  }
}

/// Print the resolved path or `MISSING` status for one optional host dependency.
// effects: (!io !fs-ro !exec)
[[nodiscard]] AlVal xat_preflight_line(auto name) {
  const auto p = xat_which(name);
  return al_print(al_cat("  ", name, ": ", al_if(al_equal(p, ""), [&]() { return "MISSING (dependent checks will [SKIP])"; }, [&]() { return p; })));
}

/// Iterate over the optional host toolchain list and print each preflight line.
// effects: (!io !fs-ro !exec)
[[nodiscard]] AlVal xat_preflight_loop(auto names) {
  if (al_is_null(names)) {
    return nullptr;
  } else {
    (void)(xat_preflight_line(al_head(names)));
    return xat_preflight_loop(al_tail(names));
  }
}

/// Run the startup dependency preflight banner reporting which optional host tools are present.
// effects: (!io !fs-ro !exec)
[[nodiscard]] AlVal xat_preflight() {
  (void)(al_print("--- dependency preflight (kernel-only core; these tools are optional) ---"));
  (void)(xat_preflight_loop(al_list("as", "ld", "objdump", "ldd", "python3", "node", "gcc")));
  {
    const auto lp = xat_lean_path();
    (void)(al_print(al_cat("  lean: ", al_if(al_equal(lp, ""), [&]() { return "MISSING (dependent checks will [SKIP])"; }, [&]() { return lp; }))));
  }
  return al_print("--- end preflight ---");
}

/// Execute a subprocess and return `(t stdout stderr)` on rc=0 or `(nil diagnostic stdout)` on failure.
// effects: !exec
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_exec_check(auto argv, auto stdin_str, auto label) {
  const auto res = al_sys_exec(argv, stdin_str);
  const auto rc = al_head(res);
  const auto out = al_head(al_tail(res));
  const auto err = al_nth(int64_t{2}, res);
  if (rc == int64_t{0}) {
    return std::make_tuple(true, out, err);
  } else {
    return std::make_tuple(nullptr, al_cat(label, " exited rc=", al_str(rc), " stdout=", xat_trunc(out, int64_t{200}), " stderr=", xat_trunc(err, int64_t{200})), out);
  }
}

/// Assert via `ldd` (or `[SKIP]` if absent) that an emitted ELF binary is fully static with zero libc links.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_check_ldd_static(auto bin, auto label) {
  const auto ldd = xat_which("ldd");
  if (al_equal(ldd, "")) {
    return xat_skip("ldd", al_cat(label, " ldd static check"), bin);
  } else {
    const auto res = al_sys_exec(al_list(ldd, bin), "");
    const auto comb = al_string_downcase(al_cat(al_head(al_tail(res)), al_nth(int64_t{2}, res)));
    if (al_truthy(xat_contains(comb, "not a dynamic executable"))) {
      return nullptr;
    } else {
      return al_cat(label, " ldd not static: ", xat_trunc(comb, int64_t{200}));
    }
  }
}

/// objdump output sanity: a present-but-silent/garbage objdump is a FAILURE, never a pass.
/// Instruction lines look like "  401000:\t48 89 e5 \tmov ..."; require >= xat-min-objdump-insns of them.
/// Minimum disassembled instruction lines required to reject silent or broken `objdump` stubs.
[[nodiscard]] AlVal xat_min_objdump_insns() {
  return int64_t{4};
}

/// Count `objdump` instruction lines (marked by `:\t`) to confirm real disassembly occurred.
[[nodiscard]] AlVal xat_count_insn_lines_loop(auto s, auto pos, auto acc) {
  const auto i = al_string_find(s, ":\t", pos);
  if (i < int64_t{0}) {
    return acc;
  } else {
    return xat_count_insn_lines_loop(s, al_fx_add(i, int64_t{2}), al_fx_add(acc, int64_t{1}));
  }
}

/// "" when the disassembly looks sane, else the failure reason.
[[nodiscard]] AlVal xat_objdump_verdict(auto out, auto label) {
  if (al_truthy(xat_contains(out, "(bad)"))) {
    return al_cat(label, " objdump found (bad) opcode");
  } else if (xat_count_insn_lines_loop(out, int64_t{0}, int64_t{0}) < xat_min_objdump_insns()) {
    return al_cat(label, " objdump produced no usable disassembly (", al_str(xat_count_insn_lines_loop(out, int64_t{0}, int64_t{0})), " instruction lines, expected >= ", al_str(xat_min_objdump_insns()), "); tool present but unusable");
  } else {
    return "";
  }
}

/// Phase 0 self-check of the verdict logic (stands in for a silent/garbage stub objdump).
[[nodiscard]] AlVal xat_objdump_selfcheck() {
  const auto good = "x:\n  401000:\t48 89 e5\tmov %rsp,%rbp\n  401003:\t90\tnop\n  401004:\t90\tnop\n  401005:\tc3\tret\n";
  if (al_equal(xat_objdump_verdict("", "stub"), "")) {
    return "objdump verdict accepted EMPTY output";
  } else if (al_equal(xat_objdump_verdict("Disassembly of section .text:\n", "stub"), "")) {
    return "objdump verdict accepted header-only output";
  } else if (al_equal(xat_objdump_verdict(al_cat(good, "  401006:\t(bad)\n"), "stub"), "")) {
    return "objdump verdict accepted (bad) opcode";
  } else if (!(al_equal(xat_objdump_verdict(good, "stub"), ""))) {
    return "objdump verdict rejected plausible disassembly";
  } else {
    return nullptr;
  }
}

/// Honest PASS-line text: "objdump=0 bad" only when objdump actually ran.
// effects: (!fs-ro !exec)
[[nodiscard]] AlVal xat_objdump_note() {
  if (al_equal(xat_which("objdump"), "")) {
    return "objdump=SKIPPED";
  } else {
    return "objdump=0 bad";
  }
}

/// Disassemble a GAS-built binary with `objdump -d` and verify zero `(bad)` opcodes (or `[SKIP]` if missing).
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_check_objdump_gas(auto bin, auto label) {
  const auto od = xat_which("objdump");
  if (al_equal(od, "")) {
    return xat_skip("objdump", al_cat(label, " objdump -d"), bin);
  } else {
    const auto [ok, out, err] = xat_exec_check(al_list(od, "-d", bin), "", al_cat(label, " objdump -d"));
    const auto v = xat_objdump_verdict(out, al_cat(label, " -d"));
    if (al_is_null(ok)) {
      return out;
    } else if (al_equal(v, "")) {
      return nullptr;
    } else {
      return v;
    }
  }
}

/// Disassemble a direct-emitted ELF binary via `objdump` if installed, else log `[SKIP]`.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_check_objdump_elf(auto bin, auto label) {
  const auto od = xat_which("objdump");
  if (al_equal(od, "")) {
    return xat_skip("objdump", al_cat(label, " objdump ELF disassembly"), bin);
  } else {
    return xat_check_objdump_elf_run(od, bin, label);
  }
}

/// Read `p_filesz` from the ELF header and disassemble its `.text` slice as raw x86-64 Intel code.
// effects: (!fs-ro !exec)
[[nodiscard]] AlVal xat_check_objdump_elf_run(auto od, auto bin, auto label) {
  const auto raw = al_read_file(bin);
  const auto n = al_len(raw);
  if (n < int64_t{176}) {
    return al_cat(label, " ELF too small: ", al_str(n));
  } else {
    const auto p_filesz = bytes_u64_at(raw, int64_t{96});
    const auto stop_arg = al_cat("--stop-address=", al_str(p_filesz));
    const auto [ok, out, err] = xat_exec_check(
      al_list(
        od,
        "-D",
        "-b",
        "binary",
        "-m",
        "i386:x86-64",
        "-M",
        "intel",
        "--start-address=176",
        stop_arg,
        bin
      ),
      "",
      al_cat(label, " objdump binary")
    );
    const auto v = xat_objdump_verdict(out, label);
    if (al_is_null(ok)) {
      return out;
    } else if (al_equal(v, "")) {
      return nullptr;
    } else {
      return v;
    }
  }
}

/// Invoke the native Alien compiler to compile a `.aln` source file into a standalone ELF64 binary.
// effects: !exec
[[nodiscard]] AlVal xat_compile_elf(auto comp, auto entry, auto src_path, auto out_bin, auto label) {
  const auto [ok, out, err] = xat_exec_check(
    al_list(comp, "--call", entry, "--aln-file-arg", src_path, "--out-elf", out_bin),
    "",
    label
  );
  if (al_truthy(ok)) {
    return nullptr;
  } else {
    return out;
  }
}

/// Verify every byte of a daemon socket path is >= 0x20 so control characters cannot corrupt shell or RPC framing.
[[nodiscard]] AlVal xat_dm_path_safe_loop(auto s, auto i, auto n) {
  if (i >= n) {
    return true;
  } else if (al_at(s, i) < int64_t{32}) {
    return nullptr;
  } else {
    return xat_dm_path_safe_loop(s, al_fx_add(i, int64_t{1}), n);
  }
}

/// Check that a socket path is a non-empty string free of ASCII control bytes before launching a compiler daemon.
[[nodiscard]] AlVal xat_dm_path_safe_p(auto s) {
  return al_and(
    al_is_str(s),
    [&]() -> AlVal {
      return al_and(
        (al_len(s) > int64_t{0}),
        [&]() -> AlVal {
          return xat_dm_path_safe_loop(s, int64_t{0}, al_len(s));
        }
      );
    }
  );
}

/// Escape `"` and `\` bytes in a string in linear slices for S-expression daemon RPC requests.
[[nodiscard]] AlVal xat_dm_escape_loop(auto s, auto i, auto n, auto seg, auto acc) {
  if (i >= n) {
    const auto acc2 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
    return al_bytes_concat(al_reverse(acc2));
  } else {
    const auto c = al_at(s, i);
    if ((c == int64_t{34}) || (c == int64_t{92})) {
      const auto acc2 = al_if((i > seg), [&]() { return al_cons(al_sub(s, seg, i), acc); }, [&]() { return acc; });
      return xat_dm_escape_loop(
        s,
        al_fx_add(i, int64_t{1}),
        n,
        al_fx_add(i, int64_t{1}),
        al_cons(((c == int64_t{34}) ? "\\\"" : "\\\\"), acc2)
      );
    } else {
      return xat_dm_escape_loop(s, al_fx_add(i, int64_t{1}), n, seg, acc);
    }
  }
}

/// Escape quotes and backslashes in a path or argument for transmission over the compiler daemon line protocol.
[[nodiscard]] AlVal xat_dm_escape(auto s) {
  return xat_dm_escape_loop(s, int64_t{0}, al_len(s), int64_t{0}, nullptr);
}

/// Resolve a potentially relative path against the daemon's recorded working directory `cwd`.
[[nodiscard]] AlVal xat_dm_abs(auto p, auto cwd) {
  if ((al_len(p) > int64_t{0}) && (al_at_c<0>(p) == int64_t{47})) {
    return p;
  } else {
    return xat_path_join(cwd, p);
  }
}

/// Send one bounded RPC request over a Unix domain socket and read back a single response line within `timeout-ms`.
// effects: !net
[[nodiscard]] AlVal xat_dm_rpc(auto sock, auto req, auto timeout_ms) {
  const auto fd = unix_connect(sock);
  if (al_is_null(fd)) {
    return nullptr;
  } else {
    const auto wok = unix_write_bounded(fd, req, int64_t{5000});
    const auto line = al_if(al_truthy(wok), [&]() { return unix_read_line_bounded(fd, int64_t{65535}, timeout_ms); }, [&]() { return nullptr; });
    [[maybe_unused]] const auto _cl = unix_close(fd);
    return line;
  }
}

/// Gracefully terminate a compiler daemon process (`SIGTERM`, wait up to 500ms, then `SIGKILL`) and unlink its socket and PID files.
// effects: (!fs !exec)
[[nodiscard]] AlVal xat_dm_kill_pid(auto pid, auto sock, auto pidf) {
  if (al_is_str(pid) && (al_len(pid) > int64_t{0})) {
    (void)(al_sys_exec(al_list(
      "/bin/sh",
      "-c",
      "kill -TERM \"$1\" 2>/dev/null || true; i=0; while kill -0 \"$1\" 2>/dev/null && [ \"$i\" -lt 25 ]; do sleep 0.02; i=$((i+1)); done; kill -0 \"$1\" 2>/dev/null && kill -KILL \"$1\" 2>/dev/null || true",
      "_",
      pid
    ), ""));
  }
  if (al_is_str(sock) && (al_len(sock) > int64_t{0}) && al_truthy(xat_stat_exists(sock))) {
    (void)(al_sys_unlink(sock));
  }
  if (al_is_str(pidf) && (al_len(pidf) > int64_t{0}) && al_truthy(xat_stat_exists(pidf))) {
    (void)(al_sys_unlink(pidf));
  }
  return nullptr;
}

/// Spawn a persistent `xa-unix-daemon-serve-air` compiler daemon in `td`, wait for its Unix socket, verify `(ping)` -> `PONG`, and return its handle vector.
// effects: (!fs !net !exec)
[[nodiscard]] AlVal xat_dm_start(auto comp, auto td, auto tag) {
  const auto sock = xat_path_join(td, al_cat("dm_", tag, ".sock"));
  const auto pidf = xat_path_join(td, al_cat("dm_", tag, ".pid"));
  if ((al_len(sock) > int64_t{100}) || (!al_truthy(xat_dm_path_safe_p(sock)))) {
    return nullptr;
  } else {
    const auto sh_cmd = "set -eu; c=$(readlink -f -- \"$1\" 2>/dev/null || printf '%s' \"$1\"); fp=$(stat -Lc '%d:%i:%s:%Y' -- \"$c\" 2>/dev/null); cwd=$(pwd -P); \"$c\" --call xa-unix-daemon-serve-air --arg \"$2\" </dev/null >/dev/null 2>&1 & pid=$!; printf '%s\\n' \"$pid\" > \"$3\"; i=0; while [ ! -S \"$2\" ] && [ \"$i\" -lt 200 ]; do kill -0 \"$pid\" 2>/dev/null || { rm -f -- \"$3\"; exit 1; }; sleep 0.01; i=$((i+1)); done; if [ ! -S \"$2\" ]; then kill -TERM \"$pid\" 2>/dev/null || true; sleep 0.05; kill -KILL \"$pid\" 2>/dev/null || true; rm -f -- \"$2\" \"$3\"; exit 1; fi; printf '%s\\n%s\\n%s\\n' \"$pid\" \"$fp\" \"$cwd\"";
    const auto ex = al_sys_exec(al_list("/bin/sh", "-c", sh_cmd, "_", comp, sock, pidf), "");
    if (!(al_head(ex) == int64_t{0})) {
      return nullptr;
    } else {
      const auto lines = xat_split_lines_loop(
        al_head(al_tail(ex)),
        int64_t{0},
        al_len(al_head(al_tail(ex))),
        nullptr
      );
      const auto pid = al_if(al_is_pair(lines), [&]() { return xat_trim(al_nth(int64_t{0}, lines)); }, [&]() { return ""; });
      const auto fp = al_if((al_is_pair(lines) && al_is_pair(al_tail(lines))), [&]() { return xat_trim(al_nth(int64_t{1}, lines)); }, [&]() { return ""; });
      const auto cwd = al_if((al_is_pair(lines) && al_is_pair(al_tail(lines)) && al_is_pair(al_tail(al_tail(lines)))), [&]() { return xat_trim(al_nth(int64_t{2}, lines)); }, [&]() { return ""; });
      if (al_equal(pid, "") || al_equal(fp, "") || al_equal(cwd, "")) {
        (void)(xat_dm_kill_pid(pid, sock, pidf));
        return nullptr;
      } else {
        const auto pong = xat_dm_rpc(sock, "(ping)\n", int64_t{5000});
        if (al_is_str(pong) && al_equal(xat_trim(pong), "PONG")) {
          return std::vector<AlVal>{sock, pid, fp, cwd, pidf};
        } else {
          (void)(xat_dm_kill_pid(pid, sock, pidf));
          return nullptr;
        }
      }
    }
  }
}

/// Shut down a compiler daemon cleanly via `(quit)` and remove its socket/PID files, falling back to `xat-dm-kill-pid` on failure.
// effects: (!fs !net !exec)
[[nodiscard]] AlVal xat_dm_stop(auto dm) {
  if (al_is_null(dm)) {
    return nullptr;
  } else {
    const auto sock = al_at_c<0>(dm);
    const auto pid = al_at_c<1>(dm);
    const auto pidf = al_at_c<4>(dm);
    const auto bye = xat_dm_rpc(sock, "(quit)\n", int64_t{2000});
    if (al_is_str(bye) && al_equal(xat_trim(bye), "BYE")) {
      if (al_truthy(xat_stat_exists(sock))) {
        (void)(al_sys_unlink(sock));
      }
      if (al_truthy(xat_stat_exists(pidf))) {
        (void)(al_sys_unlink(pidf));
      }
      return nullptr;
    } else {
      return xat_dm_kill_pid(pid, sock, pidf);
    }
  }
}

/// Sweep and kill any orphaned compiler daemon PIDs recorded in `dm_*.pid` files under `td` during suite teardown.
// effects: !exec
[[nodiscard]] AlVal xat_dm_kill_leftovers(auto td) {
  (void)(al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "pids=''; for f in \"$1\"/dm_*.pid \"$1\"/c_*/dm_*.pid; do [ -f \"$f\" ] || continue; p=$(cat -- \"$f\" 2>/dev/null || true); case \"$p\" in ''|*[!0-9]*) ;; *) kill -TERM \"$p\" 2>/dev/null || true; pids=\"$pids $p\" ;; esac; rm -f -- \"$f\"; done; if [ -n \"$pids\" ]; then i=0; while [ \"$i\" -lt 25 ]; do alive=0; for p in $pids; do kill -0 \"$p\" 2>/dev/null && alive=1; done; [ \"$alive\" = 0 ] && break; sleep 0.02; i=$((i+1)); done; for p in $pids; do kill -0 \"$p\" 2>/dev/null && kill -KILL \"$p\" 2>/dev/null || true; done; fi",
    "_",
    td
  ), ""));
  return nullptr;
}

/// Invoke a standalone cold compiler subprocess (`-O1` packed or `-O2`) to compile `lp` to ELF `bp`, returning `(values ok combined-output)`.
// effects: !exec
[[nodiscard]] std::tuple<AlVal, AlVal> xat_dm_cold_compile(auto comp, auto lp, auto bp, auto o2) {
  const auto entry = (al_truthy(o2) ? "xa-compile-air-m4b-elf-o2" : "xa-compile-air-m4b-elf-packed");
  const auto r = al_sys_exec(al_list(comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp), "");
  return std::make_tuple((al_head(r) == int64_t{0}), al_cat(al_head(al_tail(r)), al_nth(int64_t{2}, r)));
}

/// Compile via warm daemon if live; returns (values ok msg dm-still-healthy).
/// On transport failure / 60s timeout, immediately stops the wedged daemon and returns dm-healthy=nil
/// so callers drop it and avoid cascading 60s stalls.
// effects: (!fs !net !exec)
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_dm_compile_ex(auto dm, auto comp, auto lp, auto bp, auto o2) {
  if (al_is_null(dm)) {
    const auto [ok, msg] = xat_dm_cold_compile(comp, lp, bp, o2);
    return std::make_tuple(ok, msg, nullptr);
  } else {
    const auto sock = al_at_c<0>(dm);
    const auto fp = al_at_c<2>(dm);
    const auto cwd = al_at_c<3>(dm);
    const auto alp = xat_dm_abs(lp, cwd);
    const auto abp = xat_dm_abs(bp, cwd);
    if (!(al_truthy(xat_dm_path_safe_p(alp)) &&
      al_truthy(xat_dm_path_safe_p(abp)) &&
      al_truthy(xat_dm_path_safe_p(cwd)))) {
      const auto [ok, msg] = xat_dm_cold_compile(comp, lp, bp, o2);
      return std::make_tuple(ok, msg, true);
    } else {
      const auto req = al_cat("(compile-v2 \"", xat_dm_escape(alp), "\" \"", xat_dm_escape(abp), "\" nil t t ", (al_truthy(o2) ? "t" : "nil"), " nil nil nil nil \"", fp, "\" \"", xat_dm_escape(cwd), "\")\n");
      const auto reply = xat_dm_rpc(sock, req, int64_t{60000});
      if (al_is_str(reply) && al_truthy(xat_startswith(reply, "OK "))) {
        return std::make_tuple(true, al_sub(reply, int64_t{3}, al_len(reply)), true);
      } else if (al_is_str(reply) && al_truthy(xat_startswith(reply, "ERR "))) {
        return std::make_tuple(nullptr, al_sub(reply, int64_t{4}, al_len(reply)), true);
      } else {
        (void)(xat_dm_stop(dm));
        const auto [ok, msg] = xat_dm_cold_compile(comp, lp, bp, o2);
        return std::make_tuple(ok, msg, nullptr);
      }
    }
  }
}

/// Compile `lp` to ELF `bp` through the daemon when available (falling back to cold compile) and return `(values ok message)`.
// effects: (!fs !net !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xat_dm_compile(auto dm, auto comp, auto lp, auto bp, auto o2) {
  const auto [ok, msg, _h] = xat_dm_compile_ex(dm, comp, lp, bp, o2);
  return std::make_tuple(ok, msg);
}

/// Compile `lp` to ELF `bp` and return `nil` on success or a labeled truncated error string on failure.
// effects: (!fs !net !exec)
[[nodiscard]] AlVal xat_dm_compile_elf(auto dm, auto comp, auto lp, auto bp, auto o2, auto label) {
  const auto [ok, out] = xat_dm_compile(dm, comp, lp, bp, o2);
  if (al_truthy(ok)) {
    return nullptr;
  } else {
    return al_cat(label, " failed: ", xat_trunc(out, int64_t{240}));
  }
}

/// Assert that compiling `lp` fails with all expected error substrings, re-verifying against a cold compile if daemon error formatting stripped a prefix.
// effects: (!fs !net !exec)
[[nodiscard]] AlVal xat_dm_expect_fail_tokens(auto dm, auto comp, auto lp, auto bp, auto o2, auto toks, auto label) {
  const auto [ok, comb, _h] = xat_dm_compile_ex(dm, comp, lp, bp, o2);
  if (al_truthy(ok)) {
    return al_cat(label, " expected non-zero rc, got 0 (out=", xat_trunc(comb, int64_t{180}), ")");
  } else {
    const auto miss = xat_check_all_tokens(comb, toks);
    if (al_is_null(miss)) {
      return nullptr;
    } else if (al_is_null(dm)) {
      return al_cat(label, " ", miss, " in: ", xat_trunc(comb, int64_t{200}));
    } else {
      const auto [ok2, comb2] = xat_dm_cold_compile(comp, lp, bp, o2);
      if (al_truthy(ok2)) {
        return al_cat(label, " expected non-zero rc, got 0 (out=", xat_trunc(comb2, int64_t{180}), ")");
      } else {
        const auto miss2 = xat_check_all_tokens(comb2, toks);
        if (al_is_null(miss2)) {
          return nullptr;
        } else {
          return al_cat(label, " ", miss2, " in: ", xat_trunc(comb2, int64_t{200}));
        }
      }
    }
  }
}

/// Unlink a non-empty file path only if it currently exists on disk.
// effects: !fs
[[nodiscard]] AlVal xat_safe_unlink(auto path) {
  if (al_is_str(path) && (al_len(path) > int64_t{0}) && al_truthy(xat_stat_exists(path))) {
    return al_sys_unlink(path);
  } else {
    return nullptr;
  }
}

/// Check whether both optional GNU `as` and `ld` tools are installed for GAS-backend parity checks.
// effects: (!fs-ro !exec)
[[nodiscard]] AlVal xat_gas_available() {
  return ((!(al_equal(xat_which("as"), ""))) && (!(al_equal(xat_which("ld"), ""))));
}

/// Cross-check compiled output against the reference `alien-eval` interpreter when present.
// effects: (!fs-ro !exec)
[[nodiscard]] AlVal xat_oracle_check(auto eval_bin, auto src_path, auto fn, auto args_str, auto got, auto label) {
  if (al_equal(eval_bin, "") || al_is_null(xat_stat_exists(eval_bin))) {
    return nullptr;
  } else {
    const auto argv = al_if(al_equal(args_str, ""), [&]() { return al_list(eval_bin, "--eval-file", src_path, "--call", fn); }, [&]() { return al_list(eval_bin, "--eval-file", src_path, "--call", fn, "--args", args_str); });
    const auto res = al_sys_exec(argv, "");
    const auto rc = al_head(res);
    const auto out = xat_rstrip_nl(al_head(al_tail(res)));
    const auto err = al_nth(int64_t{2}, res);
    if (!(rc == int64_t{0})) {
      return al_cat(label, " eval-oracle rc=", al_str(rc), " err=", xat_trunc(err, int64_t{200}));
    } else if (al_equal(out, got)) {
      return nullptr;
    } else {
      return al_cat(label, " eval-oracle mismatch got=", xat_trunc(got, int64_t{160}), " oracle=", xat_trunc(out, int64_t{160}));
    }
  }
}

/// Return the first non-nil error string from a list of check outcomes, or nil if all passed.
[[nodiscard]] AlVal xat_first_err(auto errs) {
  if (al_is_null(errs)) {
    return nullptr;
  } else if (al_is_null(al_head(errs))) {
    return xat_first_err(al_tail(errs));
  } else {
    return al_head(errs);
  }
}

/// Return the canonical compiler module concatenation order for assembling `src/xa_compiler_all.aln`.
[[nodiscard]] AlVal xat_compiler_modules() {
  return al_list(
    "xa_ir_asm",
    "xa_ir_asm_enc",
    "xa_obj_elf",
    "xa_obj_macho",
    "xa_obj_coff",
    "xa_obj_wasm",
    "xa_stdlib",
    "xa_stdlib_embed",
    "xa_air",
    "xa_air_fmt",
    "xa_air_verify",
    "xa_air_verify_term",
    "xa_air_selftest",
    "xa_air_lower",
    "xa_air_lower_plan",
    "xa_air_lower_expr",
    "xa_air_lower_mod",
    "xa_air_lower_dual",
    "xa_air_lower_h2l",
    "xa_air_lower_h2l_ops",
    "xa_air_lower_h2l_flow",
    "xa_air_lower_tvec",
    "xa_ffi_abi",
    "xa_air_rt",
    "xa_air_rt_expand",
    "xa_air_rt_core",
    "xa_air_rt_core_str",
    "xa_air_rt_link",
    "xa_air_rt_link_b",
    "xa_air_rt_pal",
    "xa_air_rt_pal_ffi",
    "xa_air_rt_pal_lib",
    "xa_air_rt_pal_win",
    "xa_air_rt_w1_num",
    "xa_air_rt_w1_num_big",
    "xa_air_rt_w1_data",
    "xa_air_rt_w1_data_hamt_a",
    "xa_air_rt_w1_data_hamt_b",
    "xa_air_rt_w1_data_str",
    "xa_air_rt_w1_data_pvec",
    "xa_air_rt_w1_data_bytes",
    "xa_air_rt_w1_data_poly",
    "xa_air_rt_w1_data_aead",
    "xa_air_rt_w1_data_blake2b",
    "xa_air_rt_w1_data_sha1",
    "xa_air_rt_w1_data_hmac",
    "xa_air_rt_w1_data_modexp",
    "xa_air_rt_w1_data_siv",
    "xa_air_rt_w1_sys",
    "xa_air_rt_w1_sys_gc",
    "xa_air_rt_w1_sys_gc_b",
    "xa_air_rt_w1_sys_io",
    "xa_air_rt_w1_fd",
    "xa_air_rt_w1_r5",
    "xa_air_rt_w1_uring",
    "xa_air_rt_w2_sb",
    "xa_air_rt_w2_sb_iso",
    "xa_air_rt_w2_par",
    "xa_air_rt_w2_par_lock",
    "xa_air_rt_w2_par_pool",
    "xa_air_rt_w2_par_tcp",
    "xa_air_rt_x64_tmpl",
    "xa_air_rt_x64_tmpl_core",
    "xa_air_rt_x64_tmpl_num",
    "xa_air_rt_x64_tmpl_data",
    "xa_air_rt_x64_tmpl_sys",
    "xa_air_rt_x64_tmpl_sb",
    "xa_air_rt_x64_tmpl_par",
    "xa_air_rt_x64_tmpl_pal",
    "xa_air_opt",
    "xa_air_opt_b",
    "xa_air_opt_airh",
    "xa_air_opt_sroa",
    "xa_air_opt_ipa",
    "xa_air_opt_ipa_ret",
    "xa_air_opt_airl_a",
    "xa_air_opt_airl_a2",
    "xa_air_opt_licm",
    "xa_air_opt_loop",
    "xa_air_opt_loop_vec",
    "xa_air_opt_loop_vec_u8",
    "xa_air_opt_loop_slp",
    "xa_air_opt_loop_bw",
    "xa_air_opt_kb",
    "xa_air_opt_airl_c",
    "xa_air_opt_airl_b",
    "xa_air_opt_pwf",
    "xa_air_opt_selftest",
    "xa_air_ra",
    "xa_air_ra_live",
    "xa_air_ra_alloc",
    "xa_air_ra_emit",
    "xa_be_x64",
    "xa_be_x64_isel_a",
    "xa_be_x64_isel_a2",
    "xa_be_x64_isel_b",
    "xa_be_x64_isel_c",
    "xa_be_x64_term",
    "xa_be_x64_peep",
    "xa_be_x64_peep_b",
    "xa_be_x64_opts_a",
    "xa_be_x64_opts_a2",
    "xa_be_x64_opts_b",
    "xa_be_x64_api",
    "xa_be_x64_api_b",
    "xa_be_x64_selftest_a",
    "xa_be_x64_selftest_b",
    "xa_be_x64_leaf",
    "xa_be_leaf_iv",
    "xa_be_leaf_rw",
    "xa_be_leaf_rw2",
    "xa_be_leaf_rw3",
    "xa_be_leaf_unify",
    "xa_be_leaf_splice",
    "xa_be_leaf_fixtures",
    "xa_be_leaf_tests",
    "xa_be_leaf_frame",
    "xa_be_leaf_mir",
    "xa_be_leaf_a64",
    "xa_be_leaf_unwind",
    "xa_be_leaf_meta",
    "xa_be_leaf_tests_b",
    "xa_be_leaf_tests_c",
    "xa_be_x64_media_leaf",
    "xa_be_x64_r5_leaf",
    "xa_be_a64",
    "xa_be_a64_asm_a",
    "xa_be_a64_asm_b",
    "xa_be_a64_elf",
    "xa_be_a64_abi",
    "xa_be_a64_isel_a",
    "xa_be_a64_isel_b",
    "xa_be_a64_term",
    "xa_be_a64_api_a",
    "xa_be_a64_api_b",
    "xa_be_a64_peep",
    "xa_be_a64_prog_a",
    "xa_be_a64_prog_b",
    "xa_be_a64_media_leaf",
    "xa_be_a64_r5_leaf",
    "xa_be_a64_selftest_a",
    "xa_be_a64_selftest_b",
    "xa_be_wasm",
    "xa_be_wasm_isel",
    "xa_be_wasm_isel_b",
    "xa_be_wasm_vec",
    "xa_be_wasm_vec_b",
    "xa_be_wasm_diet",
    "xa_be_wasm_cfg",
    "xa_be_wasm_media_leaf",
    "xa_be_wasm_r5_leaf",
    "xa_comp_mac",
    "xa_comp_mac_struct",
    "xa_comp_newtype",
    "xa_comp_mac_match",
    "xa_comp_mpat",
    "xa_comp_mac_expand",
    "xa_comp_mac_expand_b",
    "xa_comp_mac_hygiene",
    "xa_comp_mac_module",
    "xa_comp_traits",
    "xa_comp_traits_mono",
    "xa_comp_traits_prepass",
    "xa_comp_traits_mp",
    "xa_comp_traits_at",
    "xa_comp_traits_xu",
    "xa_comp_tref",
    "xa_comp_trdyn",
    "xa_comp_types",
    "xa_comp_types_unify",
    "xa_comp_types_join",
    "xa_comp_types_bipoly",
    "xa_comp_types_apply",
    "xa_comp_types_chk",
    "xa_comp_types_strict",
    "xa_comp_nt_erase",
    "xa_comp_o2",
    "xa_comp_o2_rewrite",
    "xa_comp_o2_fbip",
    "xa_air_opt_r2",
    "xa_air_opt_r3",
    "xa_air_opt_r4",
    "xa_air_opt_lsr",
    "xa_air_opt_r5",
    "xa_air_opt_r6",
    "xa_air_opt_r7",
    "xa_air_opt_r8",
    "xa_comp_o2_noalloc",
    "xa_comp_caps",
    "xa_comp_caps_check",
    "xa_comp_borrow",
    "xa_comp_effclaim",
    "xa_comp_sym",
    "xa_comp_vecn",
    "xa_comp_vecn_lin",
    "xa_comp_vecn_unify",
    "xa_comp_refine",
    "xa_comp_refine_ctr",
    "xa_comp_rec",
    "xa_comp_rec_ty",
    "xa_comp_mty",
    "xa_comp_mod",
    "xa_comp_mod_b",
    "xa_comp_mod_xao",
    "xa_comp_mod_iface",
    "xa_comp_mod_macro",
    "xa_comp_mod_mprelude",
    "xa_comp_mod_mir",
    "xa_comp_mod_tramp",
    "xa_comp_mod_m4b",
    "xa_comp_mod_m4b_b",
    "xa_comp_mod_obj",
    "xa_comp_mod_freestanding",
    "xa_comp_modscope",
    "xa_comp_word",
    "xa_comp_aead_x64",
    "xa_comp_aead_simd_x64",
    "xa_comp_aead_a64",
    "xa_dwarf_cfi",
    "xa_dwarf",
    "xa_dwarf_obj",
    "xa_dwarf_stmt",
    "xa_dwarf_a64",
    "xa_dwarf_loc",
    "xa_acr_driver",
    "xa_acr_x64_switch",
    "xa_acr_a64_switch",
    "xa_acr_links",
    "xa_acr_runtime",
    "xa_acr_runtime_core",
    "xa_acr_runtime_sched",
    "xa_acr_dirty_io",
    "xa_acr_dirty_io_pool",
    "xa_acr_reactor",
    "xa_acr_reactor_uring",
    "xa_acr_reactor_core",
    "xa_acr_reactor_net",
    "xa_acr_reactor_node",
    "xa_acr_reactor_tcp",
    "xa_acr_uring_pbuf",
    "xa_acr_par",
    "xa_acr_pass",
    "xa_acr_compile",
    "xa_acr_compile_a64"
  );
}

/// Concatenate all compiler module `.aln` sources in order to verify parity with `xa_compiler_all.aln`.
// effects: !fs-ro
[[nodiscard]] AlVal xat_read_mods_loop(auto dir, auto mods, auto acc) {
  if (al_is_null(mods)) {
    const auto joined = al_string_join(al_reverse(acc), "\n");
    const auto n = al_len(joined);
    if ((n > int64_t{0}) && (al_at(joined, al_fx_sub(n, int64_t{1})) == int64_t{10})) {
      return joined;
    } else {
      return al_cat(joined, "\n");
    }
  } else {
    const auto p = xat_path_join(dir, al_cat(al_head(mods), ".aln"));
    return xat_read_mods_loop(dir, al_tail(mods), al_cons(al_read_file(p), acc));
  }
}

/// Names the compiler source may call that tools/bootstrap/stage0_vm.c MUST provide: the cold Stage-0 VM evaluates
/// the compiler source, so a name missing from the VM only fails ~minutes into `make bootstrap`.
/// build/alien-runner (stage0-map-vs-vm) checks every name in this list is a key of the VM primitives table.
[[nodiscard]] AlVal xat_stage0_vm_names() {
  return al_list(
    "cons",
    "car",
    "cdr",
    "cadr",
    "cddr",
    "caar",
    "cdar",
    "list",
    "null",
    "not",
    "pairp",
    "symbolp",
    "stringp",
    "numberp",
    "functionp",
    "eq",
    "equal",
    "append",
    "reverse",
    "length",
    "nth",
    "elt",
    "assoc",
    "member",
    "+",
    "-",
    "*",
    "/",
    "mod",
    "<",
    ">",
    "<=",
    ">=",
    "=",
    "string-length",
    "string-ref",
    "substring",
    "string-append",
    "string-downcase",
    "char-code",
    "string-to-symbol",
    "symbol-to-string",
    "string-to-number",
    "number-to-string",
    "funcall",
    "apply",
    "read-file",
    "write-file",
    "read-line",
    "cli-args",
    "format-sexp",
    "format-program",
    "print",
    "print-err",
    "error",
    "vec",
    "vec-ref",
    "vec-set",
    "vec-len",
    "vecp",
    "make-map",
    "map-get",
    "map-put",
    "map-has",
    "map-del",
    "map-len",
    "map-keys",
    "map-merge",
    "map-fold",
    "mapp",
    "fx+",
    "fx-",
    "fx*",
    "fx/",
    "fxmod",
    "fx<",
    "fx>",
    "fx<=",
    "fx>=",
    "fx=",
    "fxand",
    "fxor",
    "fxxor",
    "fxshl",
    "fxshr",
    "char-code-at",
    "string-eq-at",
    "string-find",
    "string-join",
    "bytes-byte",
    "bytes-u32",
    "bytes-u64",
    "bytes-concat",
    "len",
    "at",
    "put",
    "str",
    "sym",
    "int",
    "cat",
    "sub",
    "byte",
    "get",
    "has",
    "del",
    "map",
    "i64-vec-make",
    "i64-vec-from-list",
    "i64-vec-len",
    "i64-vec-ref",
    "i64-vec-set",
    "i64-vec-sum",
    "i64-vecp",
    "f64-vec-len",
    "f64-vec-ref",
    "f64-vec-add",
    "f64-vec-mul",
    "f64-vec-scale",
    "f64-vec-sum",
    "f64-vec-axpy",
    "f64-vec-set",
    "f64",
    "f64->int",
    "f64->str",
    "f64p",
    "f64+",
    "f64-",
    "f64*",
    "f64/",
    "f64sqrt",
    "f64<",
    "f64>",
    "f64=",
    "mmap-file",
    "xa-try",
    "xa-jit-sandbox",
    "xa-jit-sandbox-stats",
    "bytes-byte",
    "bytes-u32",
    "bytes-u64",
    "bytes-concat",
    "pmap",
    "pmap-vec",
    "pfold",
    "force",
    "futurep"
  );
}

/// Natively provided, never evaluated by the Stage-0 VM (daemon / JIT / sockets / fs / binary XAO7); must NOT be in the VM list.
[[nodiscard]] AlVal xat_stage0_native_only_names() {
  return al_list(
    "xa-jit-sandbox-isolated",
    "xa-write-elf-raw",
    "unix-listen",
    "unix-accept",
    "unix-connect",
    "unix-read-line",
    "unix-read-line-bounded",
    "unix-write",
    "unix-write-bounded",
    "unix-close",
    "sys-argv",
    "sys-stat",
    "sys-lstat",
    "sys-readlink",
    "sys-getcwd",
    "sys-rename",
    "sys-unlink",
    "sys-exec",
    "sys-random-bytes",
    "proc-spawn",
    "proc-write",
    "proc-read-line",
    "proc-wait",
    "append-file",
    "write-stdout"
  );
}

/// Build the combined lookup set of Stage-0 VM primitives and native-only compiler builtins.
[[nodiscard]] AlVal xat_stage0_builtins_map() {
  return xat_map_put_list(
    xat_map_put_list(AlMap{}, xat_stage0_vm_names()),
    xat_stage0_native_only_names()
  );
}

/// Build the lookup set of special forms recognized by the Phase 0 static auditor.
[[nodiscard]] AlVal xat_specials_map() {
  return xat_map_put_list(
    AlMap{},
    al_list(
      "quote",
      "quasiquote",
      "unquote",
      "unquote-splicing",
      "if",
      "let",
      "let*",
      "and",
      "or",
      "cond",
      "case",
      "lambda",
      "progn",
      "catch-return",
      "return-val",
      "values",
      "mv-let",
      "bind",
      "par-let",
      "future",
      "->>"
    )
  );
}

/// Match top-level function definition heads (`defun`, `defun-local`, `def`, `def-`).
[[nodiscard]] AlVal xat_is_defun_head(auto hd) {
  return (al_eq(hd, al_sym("defun")) ||
    al_eq(hd, al_sym("defun-local")) ||
    al_eq(hd, al_sym("def")) ||
    al_eq(hd, al_sym("def-")));
}

/// Match the two definition heads a `(trait ...)` body may use for a default method. The private `def-` and
/// `defun-local` heads are not among them (`xa-tr-trait-def-head-p` in `src/xa_comp_traits.aln` is the
/// compiler's own answer), so a trait entry written with one is never audited here as a default method.
[[nodiscard]] AlVal xat_is_trait_def_head(auto hd) {
  return (al_eq(hd, al_sym("defun")) || al_eq(hd, al_sym("def")));
}

/// Match `struct` / `defstruct` definition heads during arity collection.
[[nodiscard]] AlVal xat_is_struct_head(auto hd) {
  return (al_eq(hd, al_sym("defstruct")) || al_eq(hd, al_sym("struct")));
}

/// Match top-level `type` alias declaration heads.
[[nodiscard]] AlVal xat_is_type_head(auto hd) {
  return al_eq(hd, al_sym("type"));
}

/// Validate that a `!`-prefixed effect parameter has a non-empty suffix not colliding with builtin caps or unique bases.
[[nodiscard]] AlVal xat_eff_param_valid_p(auto nm) {
  if ((al_len(nm) <= int64_t{1}) || (!(al_at_c<0>(nm) == int64_t{33}))) {
    return nullptr;
  } else {
    const auto suf = al_sub(nm, int64_t{1}, al_len(nm));
    return (!(al_equal(suf, "io") ||
      al_equal(suf, "fs") ||
      al_equal(suf, "fs-ro") ||
      al_equal(suf, "fs-rw") ||
      al_equal(suf, "net") ||
      al_equal(suf, "exec") ||
      al_equal(suf, "actors") ||
      al_equal(suf, "jit") ||
      al_equal(suf, "try") ||
      al_equal(suf, "dyn") ||
      al_equal(suf, "pure") ||
      al_equal(suf, "vec") ||
      al_equal(suf, "map") ||
      al_equal(suf, "i64-vec") ||
      al_equal(suf, "f64-vec") ||
      al_equal(suf, "f32-vec") ||
      al_equal(suf, "i32-vec") ||
      al_equal(suf, "u8-vec")));
  }
}

/// Validate that a generic header tail is a proper list of distinct non-reserved type (and optionally effect) parameters.
/// Validate a generic header's type-parameter list: plain names, `!eff` variables when enabled, and Wave-T9C
/// `(a Trait ...)` trait-constraint entries when `allow-con` is set (never on struct/data/type headers).
[[nodiscard]] AlVal xat_tparams_valid_p(auto tps, auto seen, auto allow_eff, auto allow_con) {
  if (al_is_null(tps)) {
    return true;
  } else if (al_is_pair(tps) && al_is_pair(al_head(tps)) && al_truthy(allow_con)) {
    const auto ent = al_head(tps);
    if (al_is_null(xat_proper_list_p(ent)) ||
      al_is_null(al_is_pair(al_tail(ent))) ||
      al_is_null(xat_syms_nonempty_p(ent))) {
      return nullptr;
    } else {
      const auto nm = al_string_downcase(al_str(al_head(ent)));
      if (al_equal(nm, "t") || al_has(seen, nm) || (al_at_c<0>(nm) == int64_t{33})) {
        return nullptr;
      } else {
        return xat_tparams_valid_p(al_tail(tps), al_put(seen, nm, true), allow_eff, allow_con);
      }
    }
  } else if (al_is_pair(tps) && (!al_is_null(al_head(tps))) && al_is_sym(al_head(tps))) {
    const auto nm = al_string_downcase(al_str(al_head(tps)));
    if (al_equal(nm, "t") || al_has(seen, nm)) {
      return nullptr;
    } else if ((al_len(nm) > int64_t{0}) && (al_at_c<0>(nm) == int64_t{33})) {
      if (al_truthy(allow_eff) && al_truthy(xat_eff_param_valid_p(nm))) {
        return xat_tparams_valid_p(al_tail(tps), al_put(seen, nm, true), allow_eff, allow_con);
      } else {
        return nullptr;
      }
    } else {
      return xat_tparams_valid_p(al_tail(tps), al_put(seen, nm, true), allow_eff, allow_con);
    }
  } else {
    return nullptr;
  }
}

/// Check that every element of a list is a non-nil symbol (a trait-constraint entry carries only names).
[[nodiscard]] AlVal xat_syms_nonempty_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) && (!al_is_null(al_head(xs))) && al_is_sym(al_head(xs))) {
    return xat_syms_nonempty_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Extract the defined symbol from a plain `name` or generic `(name tp1 ...)` header, allowing `!eff` vars and
/// trait constraints when enabled.
[[nodiscard]] AlVal xat_hdr_sym(auto hdr, auto allow_eff, auto allow_con) {
  if ((!al_is_null(hdr)) &&
    al_is_sym(hdr) &&
    (!(al_equal(al_string_downcase(al_str(hdr)), "t")))) {
    return hdr;
  } else if (al_is_pair(hdr) &&
    (!al_is_null(al_head(hdr))) &&
    al_is_sym(al_head(hdr)) &&
    (!(al_equal(al_string_downcase(al_str(al_head(hdr))), "t"))) &&
    al_is_pair(al_tail(hdr)) &&
    al_truthy(xat_tparams_valid_p(al_tail(hdr), AlMap{}, allow_eff, allow_con))) {
    return al_head(hdr);
  } else {
    return nullptr;
  }
}

/// Extract the defined symbol from a `def`/`defun` header, allowing valid `!`-prefixed effect parameters and
/// Wave-T9C `(a Trait ...)` constrained type parameters.
[[nodiscard]] AlVal xat_def_hdr_sym(auto hdr) {
  return xat_hdr_sym(hdr, true, true);
}

/// Extract the defined symbol from a `type`/`struct`/`data`/`trait` header, allowing Wave-T9B `!e` effect parameters
/// (concrete capability and uniqueness sigils stay rejected by xat-eff-param-valid-p; constraints are def-only).
[[nodiscard]] AlVal xat_type_hdr_sym(auto hdr) {
  return xat_hdr_sym(hdr, true, nullptr);
}

/// Collect type-parameter names from a generic `(name tp1 ...)` header into a lookup map for struct-field disambiguation.
[[nodiscard]] AlVal xat_hdr_tparams_map_loop(auto tps, auto acc) {
  if (al_is_null(al_is_pair(tps))) {
    return acc;
  } else {
    return xat_hdr_tparams_map_loop(
      al_tail(tps),
      [&]() -> AlVal {
        if ((!al_is_null(al_head(tps))) && al_is_sym(al_head(tps))) {
          return al_put(acc, al_string_downcase(al_str(al_head(tps))), true);
        } else if (al_is_pair(al_head(tps)) &&
          (!al_is_null(al_head(al_head(tps)))) &&
          al_is_sym(al_head(al_head(tps)))) {
          return al_put(acc, al_string_downcase(al_str(al_head(al_head(tps)))), true);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Build a lookup map of generic type parameters declared on a struct header, or an empty map for plain headers.
[[nodiscard]] AlVal xat_hdr_tparams_map(auto hdr) {
  if (al_is_pair(hdr)) {
    return xat_hdr_tparams_map_loop(al_tail(hdr), AlMap{});
  } else {
    return AlMap{};
  }
}

/// Recognize type annotations (builtins, generic params, declared aliases/structs, or compound forms) in struct field specs.
[[nodiscard]] AlVal xat_is_type_spec(auto t0, auto tpset, auto tdecls) {
  if (al_is_pair(t0)) {
    return true;
  } else if (al_is_sym(t0)) {
    const auto s = al_string_downcase(al_str(t0));
    return (al_equal(s, "i64") ||
      al_equal(s, "int") ||
      al_equal(s, "integer") ||
      al_equal(s, "fixnum") ||
      al_equal(s, "num") ||
      al_equal(s, "number") ||
      al_equal(s, "f64") ||
      al_equal(s, "float") ||
      al_equal(s, "str") ||
      al_equal(s, "string") ||
      al_equal(s, "sym") ||
      al_equal(s, "symbol") ||
      al_equal(s, "bool") ||
      al_equal(s, "boolean") ||
      al_equal(s, "any") ||
      al_equal(s, "list") ||
      al_equal(s, "pair") ||
      al_equal(s, "vec") ||
      al_equal(s, "vector") ||
      al_equal(s, "pvec") ||
      al_equal(s, "!vec") ||
      al_equal(s, "map") ||
      al_equal(s, "!map") ||
      al_equal(s, "slice") ||
      al_equal(s, "f64-vec") ||
      al_equal(s, "i64-vec") ||
      al_equal(s, "f32-vec") ||
      al_equal(s, "i32-vec") ||
      al_equal(s, "u8-vec") ||
      al_equal(s, "pid") ||
      al_equal(s, "bytes") ||
      al_equal(s, "fn") ||
      al_equal(s, "function") ||
      al_equal(s, "?") ||
      al_equal(s, "tuple") ||
      al_equal(s, "future") ||
      al_equal(s, "values") ||
      al_has(tpset, s) ||
      al_has(tdecls, s));
  } else {
    return nullptr;
  }
}

/// Normalize both parenthesized and flat `struct`/`defstruct` field declarations into a field list.
[[nodiscard]] AlVal xat_struct_fields(auto f, auto tpset, auto tdecls) {
  const auto r2 = al_tail(al_tail(f));
  if (al_is_null(r2)) {
    return nullptr;
  } else if (al_is_null(al_tail(r2))) {
    const auto f0 = al_head(r2);
    if (al_is_null(f0)) {
      return nullptr;
    } else if (al_is_pair(f0)) {
      if (al_is_sym(al_head(f0)) &&
        al_is_pair(al_tail(f0)) &&
        al_is_null(al_tail(al_tail(f0))) &&
        al_truthy(xat_is_type_spec(al_nth(int64_t{1}, f0), tpset, tdecls))) {
        return r2;
      } else {
        return f0;
      }
    } else {
      return r2;
    }
  } else {
    return r2;
  }
}

/// Register generated `struct-field` (arity 1) and `struct-with-field` (arity 2) helpers in the arity table.
[[nodiscard]] std::tuple<AlVal, AlVal> xat_add_struct_field_arities(auto nstr, auto fields, auto arities, auto names) {
  if (al_is_null(fields)) {
    return std::make_tuple(arities, names);
  } else {
    const auto sp = al_head(fields);
    const auto fsym = al_if(al_is_pair(sp), [&]() { return al_head(sp); }, [&]() { return sp; });
    if (al_is_sym(fsym)) {
      const auto fnm = al_string_downcase(al_str(fsym));
      const auto acc_nm = al_cat(nstr, "-", fnm);
      const auto upd_nm = al_cat(nstr, "-with-", fnm);
      const auto a1 = al_put(al_put(arities, acc_nm, int64_t{1}), upd_nm, int64_t{2});
      return xat_add_struct_field_arities(
        nstr,
        al_tail(fields),
        a1,
        al_cons(upd_nm, al_cons(acc_nm, names))
      );
    } else {
      return xat_add_struct_field_arities(nstr, al_tail(fields), arities, names);
    }
  }
}

/// Recognize the `&rest` marker introducing a function's rest parameter (never a bound variable, never counted in arity).
[[nodiscard]] AlVal xat_rest_marker_p(auto p) {
  return ((!al_is_null(p)) && al_is_sym(p) && al_equal(al_string_downcase(al_str(p)), "&rest"));
}

/// Count a parameter list's declared arity, skipping the `&rest` marker so `(a &rest (xs (list T)))` stays arity 2.
[[nodiscard]] AlVal xat_params_arity(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return acc;
  } else {
    return xat_params_arity(
      al_tail(ps),
      al_if(al_truthy(xat_rest_marker_p(al_head(ps))), [&]() { return acc; }, [&]() { return al_fx_add(acc, int64_t{1}); })
    );
  }
}

/// Count only the fixed leading parameters, stopping at `&rest`, and report whether the list declares
/// a variadic tail, so `(a &rest (xs (list T)))` is 1 fixed parameter plus any number of rest arguments.
[[nodiscard]] std::tuple<AlVal, AlVal> xat_params_fixed_arity(auto ps, auto acc) {
  if (al_is_null(al_is_pair(ps))) {
    return std::make_tuple(acc, nullptr);
  } else if (al_truthy(xat_rest_marker_p(al_head(ps)))) {
    return std::make_tuple(acc, true);
  } else {
    return xat_params_fixed_arity(al_tail(ps), al_fx_add(acc, int64_t{1}));
  }
}

/// Symbol-table key marking a collected function as variadic, kept out of the function namespace by
/// the embedded space (every auditable definition is a single `xa-` prefixed token).
[[nodiscard]] AlVal xat_varfn_key(auto nm) {
  return al_cat("&rest ", nm);
}

/// Check a call's argument count against the collected arity table: a variadic `&rest` callee accepts
/// its fixed leading parameters plus any number of rest arguments, a fixed callee an exact match.
[[nodiscard]] AlVal xat_arity_call_ok_p(auto nm, auto got, auto arities) {
  const auto exp_ = al_get(arities, nm);
  if (al_has(arities, xat_varfn_key(nm))) {
    return (got >= exp_);
  } else {
    return (got == exp_);
  }
}

/// Extract the parameter symbol from either a bare parameter or typed `(name Type [pred])` form, or nil if invalid.
[[nodiscard]] AlVal xat_param_sym(auto p) {
  if ((!al_is_null(p)) && al_is_sym(p)) {
    return p;
  } else if (al_is_pair(p) &&
    (!al_is_null(al_head(p))) &&
    al_is_sym(al_head(p)) &&
    al_is_pair(al_tail(p)) &&
    (al_is_null(al_tail(al_tail(p))) ||
      (al_is_pair(al_tail(al_tail(p))) && al_is_null(al_tail(al_tail(al_tail(p))))))) {
    return al_head(p);
  } else {
    return nullptr;
  }
}

/// Extract the bound variable symbol from a bare `x` or typed `(x Type)` let/let* binding LHS, or nil if invalid.
[[nodiscard]] AlVal xat_let_bind_sym(auto lhs) {
  if ((!al_is_null(lhs)) && al_is_sym(lhs)) {
    return lhs;
  } else if (al_is_pair(lhs) &&
    (!al_is_null(al_head(lhs))) &&
    al_is_sym(al_head(lhs)) &&
    al_is_pair(al_tail(lhs)) &&
    al_is_null(al_tail(al_tail(lhs)))) {
    return al_head(lhs);
  } else {
    return nullptr;
  }
}

/// Check whether a type annotation carries a `!` uniqueness prefix (symbol, string, or parameterized `(!vec T)`).
[[nodiscard]] AlVal xat_type_is_unique_p(auto typ) {
  if (al_is_sym(typ)) {
    const auto s = al_str(typ);
    return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{33}));
  } else if (al_is_str(typ)) {
    return ((al_len(typ) > int64_t{0}) && (al_at_c<0>(typ) == int64_t{33}));
  } else if (al_is_pair(typ)) {
    const auto hd = al_head(typ);
    if (al_is_sym(hd)) {
      const auto s = al_str(hd);
      return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{33}));
    } else if (al_is_str(hd)) {
      return ((al_len(hd) > int64_t{0}) && (al_at_c<0>(hd) == int64_t{33}));
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Extract the bound variable symbol from a bare `x` or typed `(x Type)` lambda/bind spec, rejecting `!` unique types.
[[nodiscard]] AlVal xat_lam_bind_sym(auto spec) {
  if ((!al_is_null(spec)) && al_is_sym(spec)) {
    return spec;
  } else if (al_is_pair(spec) &&
    (!al_is_null(al_head(spec))) &&
    al_is_sym(al_head(spec)) &&
    al_is_pair(al_tail(spec)) &&
    al_is_null(al_tail(al_tail(spec))) &&
    (!al_truthy(xat_type_is_unique_p(al_head(al_tail(spec)))))) {
    return al_head(spec);
  } else {
    return nullptr;
  }
}

/// Strip an optional `-> ReturnType` annotation from a `lambda` body form list.
[[nodiscard]] AlVal xat_lambda_body(auto rest) {
  if (al_is_pair(rest) &&
    al_is_sym(al_head(rest)) &&
    al_equal(al_str(al_head(rest)), "->") &&
    al_is_pair(al_tail(rest)) &&
    al_is_pair(al_tail(al_tail(rest)))) {
    return al_tail(al_tail(rest));
  } else {
    return rest;
  }
}

/// Strip leading `requires`/`ensures`/`decreases` clauses before auditing a function body.
[[nodiscard]] AlVal xat_strip_contracts(auto rest) {
  if (al_is_pair(rest) && al_is_pair(al_tail(rest))) {
    const auto f0 = al_head(rest);
    if (al_is_pair(f0) &&
      al_is_sym(al_head(f0)) &&
      al_truthy([&]() -> AlVal {
        const auto hn = al_string_downcase(al_str(al_head(f0)));
        return (al_equal(hn, "requires") || al_equal(hn, "ensures") || al_equal(hn, "decreases"));
      }())) {
      return xat_strip_contracts(al_tail(rest));
    } else {
      return rest;
    }
  } else {
    return rest;
  }
}

/// Verify every element of a parenthesized capability clause is a `!`-prefixed symbol in a proper list.
[[nodiscard]] AlVal xat_eff_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs) &&
    al_is_sym(al_head(xs)) &&
    al_truthy([&]() -> AlVal {
      const auto s = al_str(al_head(xs));
      return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{33}));
    }())) {
    return xat_eff_list_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Strip an optional `!cap` or `(!cap ...)` annotation before auditing a function body.
[[nodiscard]] AlVal xat_strip_cap(auto rest) {
  if (al_is_pair(rest) && al_is_pair(al_tail(rest))) {
    const auto c0 = al_head(rest);
    if (al_is_sym(c0) &&
      al_truthy([&]() -> AlVal {
        const auto s = al_str(c0);
        return ((al_len(s) > int64_t{0}) && (al_at_c<0>(s) == int64_t{33}));
      }())) {
      return al_tail(rest);
    } else if (al_is_pair(c0) && al_truthy(xat_eff_list_p(c0))) {
      return al_tail(rest);
    } else {
      return rest;
    }
  } else {
    return rest;
  }
}

/// Extract the executable body forms of a `def`/`defun` after optional `-> Type`, capabilities, and contracts.
[[nodiscard]] AlVal xat_defun_body(auto f) {
  const auto rest = al_tail(al_tail(al_tail(f)));
  const auto body0 = [&]() -> AlVal {
    if (al_is_pair(rest) &&
      al_is_sym(al_head(rest)) &&
      al_equal(al_str(al_head(rest)), "->") &&
      al_is_pair(al_tail(rest)) &&
      al_is_pair(al_tail(al_tail(rest)))) {
      return al_tail(al_tail(rest));
    } else {
      return rest;
    }
  }();
  return xat_strip_contracts(xat_strip_cap(body0));
}

/// Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
[[nodiscard]] AlVal xat_super_kw_p(auto x) {
  return (al_is_sym(x) && (!al_is_null(x)) && al_equal(al_string_downcase(al_str(x)), ":super"));
}

/// Trait body entries with every `:super <spec>` pair dropped, so method collection and shape checks never read
/// a supertrait specification as a method signature.
[[nodiscard]] AlVal xat_trait_members(auto ms, auto acc) {
  if (al_is_null(al_is_pair(ms))) {
    return al_reverse(acc);
  } else if (al_truthy(xat_super_kw_p(al_head(ms)))) {
    return xat_trait_members(
      al_if(al_is_pair(al_tail(ms)), [&]() { return al_tail(al_tail(ms)); }, [&]() { return nullptr; }),
      acc
    );
  } else {
    return xat_trait_members(al_tail(ms), al_cons(al_head(ms), acc));
  }
}

/// The `(Trait Type)` header of an `(impl ...)` form, skipping a Wave-T11 leading constraint list
/// `((a Ord))` whose first entry is itself a pair, or nil when the form carries no header.
[[nodiscard]] AlVal xat_impl_hdr(auto f) {
  if (al_is_null((al_is_pair(f) && al_is_pair(al_tail(f)) && al_is_pair(al_head(al_tail(f)))))) {
    return nullptr;
  } else if (al_is_pair(al_head(al_head(al_tail(f))))) {
    if (al_is_pair(al_tail(al_tail(f)))) {
      return al_nth(int64_t{2}, f);
    } else {
      return nullptr;
    }
  } else {
    return al_head(al_tail(f));
  }
}

/// The method clauses of an `(impl ...)` form, skipping its header and any Wave-T11 leading constraint list.
[[nodiscard]] AlVal xat_impl_clauses_of(auto f) {
  if (al_is_null((al_is_pair(f) && al_is_pair(al_tail(f)) && al_is_pair(al_head(al_tail(f)))))) {
    return nullptr;
  } else if (al_is_pair(al_head(al_head(al_tail(f))))) {
    if (al_is_pair(al_tail(al_tail(f)))) {
      return al_tail(al_tail(al_tail(f)));
    } else {
      return nullptr;
    }
  } else {
    return al_tail(al_tail(f));
  }
}

/// Register each Wave-T9C trait method signature `(m ((x a) ...) -> T)` as a callable name with its arity, so
/// calls that dispatch through the trait are neither unbound nor mis-arity in the static audit. A Wave-T11
/// default method `(def lt ((x a) ...) -> T body)` registers under its own name, never under `def`.
[[nodiscard]] AlVal xat_add_trait_methods(auto sigs, auto arities, auto names) {
  return xat_add_trait_methods_loop(xat_trait_members(sigs, nullptr), arities, names);
}

/// Fold trait body entries (already `:super`-filtered) into the arity and name tables.
[[nodiscard]] std::tuple<AlVal, AlVal> xat_add_trait_methods_loop(auto sigs, auto arities, auto names) {
  if (al_is_null(al_is_pair(sigs))) {
    return std::make_tuple(arities, names);
  } else {
    const auto sg0 = al_head(sigs);
    const auto defp = al_and(
      al_is_pair(sg0),
      [&]() -> AlVal {
        return al_and(
          al_is_sym(al_head(sg0)),
          [&]() -> AlVal {
            return al_and(
              (!al_is_null(al_head(sg0))),
              [&]() -> AlVal {
                return al_and(xat_is_defun_head(al_head(sg0)), [&]() -> AlVal { return al_is_pair(al_tail(sg0)); });
              }
            );
          }
        );
      }
    );
    const auto nm = [&]() -> AlVal {
      if (al_truthy(defp)) {
        return xat_def_hdr_sym(al_head(al_tail(sg0)));
      } else if (al_is_pair(sg0)) {
        return al_head(sg0);
      } else {
        return nullptr;
      }
    }();
    const auto ps = [&]() -> AlVal {
      if (al_truthy(defp)) {
        if (al_is_pair(al_tail(al_tail(sg0)))) {
          return al_nth(int64_t{2}, sg0);
        } else {
          return nullptr;
        }
      } else if (al_is_pair(al_tail(sg0))) {
        return al_head(al_tail(sg0));
      } else {
        return nullptr;
      }
    }();
    if ((!al_is_null(nm)) && al_is_sym(nm) && (!al_is_null(ps))) {
      const auto [ar, _var] = xat_params_fixed_arity(ps, int64_t{0});
      return xat_add_trait_methods_loop(
        al_tail(sigs),
        al_put(arities, al_str(nm), ar),
        al_cons(al_str(nm), names)
      );
    } else {
      return xat_add_trait_methods_loop(al_tail(sigs), arities, names);
    }
  }
}

/// Collect declared arities and symbol names for all top-level functions and structs in the compiler source.
[[nodiscard]] std::tuple<AlVal, AlVal> xat_collect_arities_loop(auto forms, auto arities, auto names, auto tdecls) {
  if (al_is_null(al_is_pair(forms))) {
    return std::make_tuple(arities, al_reverse(names));
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      if (al_truthy(xat_is_defun_head(al_head(f))) &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f)))) {
        const auto hsym = xat_def_hdr_sym(al_head(al_tail(f)));
        if (!al_is_null(hsym)) {
          const auto [ar, is_var] = xat_params_fixed_arity(al_nth(int64_t{2}, f), int64_t{0});
          const auto nm = al_str(hsym);
          const auto a1 = al_put(arities, nm, ar);
          const auto a2 = al_if(al_truthy(is_var), [&]() { return al_put(a1, xat_varfn_key(nm), true); }, [&]() { return a1; });
          return xat_collect_arities_loop(al_tail(forms), a2, al_cons(nm, names), tdecls);
        } else {
          return xat_collect_arities_loop(al_tail(forms), arities, names, tdecls);
        }
      } else if (al_eq(al_head(f), al_sym("trait")) &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f))) &&
        (!al_is_null(xat_type_hdr_sym(al_head(al_tail(f)))))) {
        const auto [a1, n1] = xat_add_trait_methods(al_tail(al_tail(f)), arities, names);
        return xat_collect_arities_loop(al_tail(forms), a1, n1, tdecls);
      } else if (al_truthy(xat_is_struct_head(al_head(f))) && al_is_pair(al_tail(f))) {
        const auto hsym = xat_type_hdr_sym(al_head(al_tail(f)));
        if (!al_is_null(hsym)) {
          const auto nstr = al_string_downcase(al_str(hsym));
          const auto tpset = xat_hdr_tparams_map(al_head(al_tail(f)));
          const auto fields = xat_struct_fields(f, tpset, tdecls);
          const auto mk_nm = al_cat("make-", nstr);
          const auto pr_nm = al_cat(nstr, "-p");
          const auto a0 = al_put(al_put(arities, mk_nm, xat_list_len(fields)), pr_nm, int64_t{1});
          const auto n0 = al_cons(pr_nm, al_cons(mk_nm, names));
          const auto [a1, n1] = xat_add_struct_field_arities(nstr, fields, a0, n0);
          return xat_collect_arities_loop(al_tail(forms), a1, n1, tdecls);
        } else {
          return xat_collect_arities_loop(al_tail(forms), arities, names, tdecls);
        }
      } else {
        return xat_collect_arities_loop(al_tail(forms), arities, names, tdecls);
      }
    } else {
      return xat_collect_arities_loop(al_tail(forms), arities, names, tdecls);
    }
  }
}

/// Collect top-level `type` and `struct`/`defstruct` declared type names for namespace, uniqueness, and field-type checks.
[[nodiscard]] AlVal xat_collect_type_names_loop(auto forms, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      if (al_truthy(xat_is_type_head(al_head(f))) &&
        al_is_pair(al_tail(f)) &&
        al_is_pair(al_tail(al_tail(f))) &&
        al_is_null(al_tail(al_tail(al_tail(f))))) {
        const auto hsym = xat_type_hdr_sym(al_head(al_tail(f)));
        if (!al_is_null(hsym)) {
          return xat_collect_type_names_loop(
            al_tail(forms),
            al_cons(al_string_downcase(al_str(hsym)), acc)
          );
        } else {
          return xat_collect_type_names_loop(al_tail(forms), acc);
        }
      } else if (al_truthy(xat_is_struct_head(al_head(f))) && al_is_pair(al_tail(f))) {
        const auto hsym = xat_type_hdr_sym(al_head(al_tail(f)));
        if (!al_is_null(hsym)) {
          return xat_collect_type_names_loop(
            al_tail(forms),
            al_cons(al_string_downcase(al_str(hsym)), acc)
          );
        } else {
          return xat_collect_type_names_loop(al_tail(forms), acc);
        }
      } else if (al_eq(al_head(f), al_sym("trait")) && al_is_pair(al_tail(f))) {
        const auto hsym = xat_type_hdr_sym(al_head(al_tail(f)));
        if (!al_is_null(hsym)) {
          return xat_collect_type_names_loop(
            al_tail(forms),
            al_cons(al_string_downcase(al_str(hsym)), acc)
          );
        } else {
          return xat_collect_type_names_loop(al_tail(forms), acc);
        }
      } else {
        return xat_collect_type_names_loop(al_tail(forms), acc);
      }
    } else {
      return xat_collect_type_names_loop(al_tail(forms), acc);
    }
  }
}

/// Collect duplicate names within a top-level definition list so Phase 0 catches accidental redefinitions.
[[nodiscard]] AlVal xat_find_dup_names_loop(auto names, auto seen, auto bad) {
  if (al_is_null(al_is_pair(names))) {
    return al_reverse(bad);
  } else {
    const auto nm = al_head(names);
    if (al_has(seen, nm)) {
      return xat_find_dup_names_loop(al_tail(names), seen, al_cons(nm, bad));
    } else {
      return xat_find_dup_names_loop(al_tail(names), al_put(seen, nm, true), bad);
    }
  }
}

/// Validate bare or typed parameter specs and bind their runtime variable names in the lexical scope map.
[[nodiscard]] std::tuple<AlVal, AlVal> xat_audit_params(auto params, auto bmap, auto fn, auto issues) {
  if (al_is_null(params)) {
    return std::make_tuple(bmap, issues);
  } else if (al_is_null(al_is_pair(params))) {
    return std::make_tuple(bmap, al_cons(al_cat(fn, ":bad_params"), issues));
  } else if (al_truthy(xat_rest_marker_p(al_head(params)))) {
    return xat_audit_params(al_tail(params), bmap, fn, issues);
  } else {
    const auto ps = xat_param_sym(al_head(params));
    if (al_is_null(ps)) {
      return xat_audit_params(al_tail(params), bmap, fn, al_cons(al_cat(fn, ":bad_param"), issues));
    } else {
      return xat_audit_params(al_tail(params), al_put(bmap, al_str(ps), true), fn, issues);
    }
  }
}

/// Push multiple sub-expressions paired with the same lexical bound map onto the static-audit work stack.
[[nodiscard]] AlVal xat_push_same_bound(auto exprs, auto bmap, auto stk) {
  if (al_is_null(al_is_pair(exprs))) {
    return stk;
  } else {
    return xat_push_same_bound(al_tail(exprs), bmap, al_cons(al_cons(al_head(exprs), bmap), stk));
  }
}

/// Validate parallel `let` binding pairs (bare or typed), scheduling RHSs under the outer scope while building the body scope.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_audit_let_binds(auto bnds, auto oldb, auto newb, auto fn, auto stk, auto issues) {
  if (al_is_null(bnds)) {
    return std::make_tuple(newb, stk, issues);
  } else if (al_is_null(al_is_pair(bnds))) {
    return std::make_tuple(newb, stk, al_cons(al_cat(fn, ":bad_let"), issues));
  } else {
    const auto b = al_head(bnds);
    const auto vsym = al_if((al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))), [&]() { return xat_let_bind_sym(al_head(b)); }, [&]() { return nullptr; });
    if (al_is_null(vsym)) {
      return xat_audit_let_binds(
        al_tail(bnds),
        oldb,
        newb,
        fn,
        stk,
        al_cons(al_cat(fn, ":bad_let"), issues)
      );
    } else {
      const auto vnm = al_str(vsym);
      const auto rhs = al_head(al_tail(b));
      return xat_audit_let_binds(
        al_tail(bnds),
        oldb,
        al_put(newb, vnm, true),
        fn,
        al_cons(al_cons(rhs, oldb), stk),
        issues
      );
    }
  }
}

/// Validate sequential `let*` binding pairs (bare or typed), extending scope incrementally for each subsequent RHS.
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_audit_letstar_binds(auto bnds, auto curb, auto fn, auto stk, auto issues) {
  if (al_is_null(bnds)) {
    return std::make_tuple(curb, stk, issues);
  } else if (al_is_null(al_is_pair(bnds))) {
    return std::make_tuple(curb, stk, al_cons(al_cat(fn, ":bad_let*"), issues));
  } else {
    const auto b = al_head(bnds);
    const auto vsym = al_if((al_is_pair(b) && al_is_pair(al_tail(b)) && al_is_null(al_tail(al_tail(b)))), [&]() { return xat_let_bind_sym(al_head(b)); }, [&]() { return nullptr; });
    if (al_is_null(vsym)) {
      return xat_audit_letstar_binds(
        al_tail(bnds),
        curb,
        fn,
        stk,
        al_cons(al_cat(fn, ":bad_let*"), issues)
      );
    } else {
      const auto vnm = al_str(vsym);
      const auto rhs = al_head(al_tail(b));
      return xat_audit_letstar_binds(
        al_tail(bnds),
        al_put(curb, vnm, true),
        fn,
        al_cons(al_cons(rhs, curb), stk),
        issues
      );
    }
  }
}

/// Push all test and body forms from `cond` clauses onto the static-audit stack.
[[nodiscard]] AlVal xat_audit_cond_push(auto cls, auto bmap, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      return xat_audit_cond_push(al_tail(cls), bmap, xat_push_same_bound(cl, bmap, stk));
    } else {
      return xat_audit_cond_push(al_tail(cls), bmap, stk);
    }
  }
}

/// Push only the body expressions of `case` clauses (skipping literal keys) onto the static-audit stack.
[[nodiscard]] AlVal xat_audit_case_push(auto cls, auto bmap, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_pair(cl)) {
      return xat_audit_case_push(al_tail(cls), bmap, xat_push_same_bound(al_tail(cl), bmap, stk));
    } else {
      return xat_audit_case_push(al_tail(cls), bmap, stk);
    }
  }
}

/// Validate bare or typed `(x Type)` lambda parameter specs (rejecting duplicates and `!` unique types) into scope,
/// passing over the `&rest` marker so only its trailing binder enters the lambda's lexical scope.
[[nodiscard]] std::tuple<AlVal, AlVal> xat_audit_lam_params(auto params, auto bmap, auto seen, auto fn, auto issues) {
  if (al_is_null(params)) {
    return std::make_tuple(bmap, issues);
  } else if (al_is_null(al_is_pair(params))) {
    return std::make_tuple(bmap, al_cons(al_cat(fn, ":bad_lambda"), issues));
  } else if (al_truthy(xat_rest_marker_p(al_head(params)))) {
    return xat_audit_lam_params(al_tail(params), bmap, seen, fn, issues);
  } else {
    const auto ps = xat_lam_bind_sym(al_head(params));
    if (al_is_null(ps)) {
      return xat_audit_lam_params(
        al_tail(params),
        bmap,
        seen,
        fn,
        al_cons(al_cat(fn, ":bad_lambda"), issues)
      );
    } else {
      const auto pnm = al_str(ps);
      if (al_has(seen, pnm)) {
        return xat_audit_lam_params(
          al_tail(params),
          bmap,
          seen,
          fn,
          al_cons(al_cat(fn, ":bad_lambda"), issues)
        );
      } else {
        return xat_audit_lam_params(
          al_tail(params),
          al_put(bmap, pnm, true),
          al_put(seen, pnm, true),
          fn,
          issues
        );
      }
    }
  }
}

/// Validate and bind bare or typed `(var Type)` target variable names of a `mv-let`/`bind` form.
[[nodiscard]] std::tuple<AlVal, AlVal> xat_audit_mv_vars(auto vars, auto bmap, auto seen, auto fn, auto issues) {
  if (al_is_null(vars)) {
    return std::make_tuple(bmap, issues);
  } else if (al_is_null(al_is_pair(vars))) {
    return std::make_tuple(bmap, al_cons(al_cat(fn, ":bad_mv_let"), issues));
  } else {
    const auto vs = xat_lam_bind_sym(al_head(vars));
    if (al_is_null(vs)) {
      return xat_audit_mv_vars(
        al_tail(vars),
        bmap,
        seen,
        fn,
        al_cons(al_cat(fn, ":bad_mv_let"), issues)
      );
    } else {
      const auto vnm = al_str(vs);
      if (al_has(seen, vnm)) {
        return xat_audit_mv_vars(
          al_tail(vars),
          bmap,
          seen,
          fn,
          al_cons(al_cat(fn, ":bad_mv_let"), issues)
        );
      } else {
        return xat_audit_mv_vars(
          al_tail(vars),
          al_put(bmap, vnm, true),
          al_put(seen, vnm, true),
          fn,
          issues
        );
      }
    }
  }
}

/// Reject special forms that cannot legally appear as `->>` thread steps during static auditing.
[[nodiscard]] AlVal xat_thread_bad_head_p(auto h) {
  return (al_equal(h, "quote") ||
    al_equal(h, "__xa_vec_lit") ||
    al_equal(h, "if") ||
    al_equal(h, "cond") ||
    al_equal(h, "case") ||
    al_equal(h, "match") ||
    al_equal(h, "recv-match") ||
    al_equal(h, "if-some") ||
    al_equal(h, "when-some") ||
    al_equal(h, "if-match") ||
    al_equal(h, "when-match") ||
    al_equal(h, "pack-dyn") ||
    al_equal(h, "let") ||
    al_equal(h, "let*") ||
    al_equal(h, "par-let") ||
    al_equal(h, "mv-let") ||
    al_equal(h, "bind") ||
    al_equal(h, "lambda") ||
    al_equal(h, "progn") ||
    al_equal(h, "and") ||
    al_equal(h, "or") ||
    al_equal(h, "def") ||
    al_equal(h, "defun") ||
    al_equal(h, "def-") ||
    al_equal(h, "defun-local") ||
    al_equal(h, "struct") ||
    al_equal(h, "defstruct") ||
    al_equal(h, "data") ||
    al_equal(h, "module") ||
    al_equal(h, "import") ||
    al_equal(h, "export") ||
    al_equal(h, "setq") ||
    al_equal(h, "defvar") ||
    al_equal(h, "while") ||
    al_equal(h, "with-arena") ||
    al_equal(h, "catch-return") ||
    al_equal(h, "return-val") ||
    al_equal(h, "values") ||
    al_equal(h, "future") ||
    al_equal(h, "map") ||
    al_equal(h, "->>") ||
    al_equal(h, "quasiquote") ||
    al_equal(h, "unquote") ||
    al_equal(h, "unquote-splicing") ||
    al_equal(h, "defmacro") ||
    al_equal(h, "newtype"));
}

/// Check that a list is nil-terminated rather than dotted.
[[nodiscard]] AlVal xat_proper_list_p(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    return xat_proper_list_p(al_tail(xs));
  } else {
    return nullptr;
  }
}

/// Audit each `->>` pipeline step for valid heads, no local shadowing, and exact arity (+1 threaded arg).
[[nodiscard]] std::tuple<AlVal, AlVal> xat_audit_thread_steps(auto fn, auto steps, auto bound, auto arities, auto builtins, auto stk, auto issues) {
  if (al_is_null(steps)) {
    return std::make_tuple(stk, issues);
  } else if (!al_is_pair(steps)) {
    return std::make_tuple(stk, al_cons(al_cat(fn, ":bad_thread"), issues));
  } else {
    const auto st = al_head(steps);
    if (al_is_sym(st)) {
      const auto sh = al_str(st);
      const auto iss1 = [&]() -> AlVal {
        if (al_is_null(st) || al_truthy(xat_thread_bad_head_p(sh))) {
          return al_cons(al_cat(fn, ":bad_thread:", sh), issues);
        } else if (al_has(bound, sh)) {
          return al_cons(al_cat(fn, ":call_local:", sh), issues);
        } else if (al_has(arities, sh)) {
          if (al_truthy(xat_arity_call_ok_p(sh, int64_t{1}, arities))) {
            return issues;
          } else {
            return al_cons(al_cat(fn, ":arity:", sh), issues);
          }
        } else if (al_has(builtins, sh)) {
          return issues;
        } else {
          return al_cons(al_cat(fn, ":unknown:", sh), issues);
        }
      }();
      return xat_audit_thread_steps(fn, al_tail(steps), bound, arities, builtins, stk, iss1);
    } else if (al_is_pair(st) && al_truthy(xat_proper_list_p(st))) {
      const auto shd = al_head(st);
      const auto sargs = al_tail(st);
      if (al_is_null(al_is_sym(shd))) {
        return xat_audit_thread_steps(
          fn,
          al_tail(steps),
          bound,
          arities,
          builtins,
          xat_push_same_bound(sargs, bound, stk),
          al_cons(al_cat(fn, ":non_sym_head"), issues)
        );
      } else {
        const auto sh = al_str(shd);
        const auto iss1 = [&]() -> AlVal {
          if (al_is_null(shd) || al_truthy(xat_thread_bad_head_p(sh))) {
            return al_cons(al_cat(fn, ":bad_thread:", sh), issues);
          } else if (al_has(bound, sh)) {
            return al_cons(al_cat(fn, ":call_local:", sh), issues);
          } else if (al_has(arities, sh)) {
            if (al_truthy(xat_arity_call_ok_p(sh, al_fx_add(xat_list_len(sargs), int64_t{1}), arities))) {
              return issues;
            } else {
              return al_cons(al_cat(fn, ":arity:", sh), issues);
            }
          } else if (al_has(builtins, sh)) {
            return issues;
          } else {
            return al_cons(al_cat(fn, ":unknown:", sh), issues);
          }
        }();
        return xat_audit_thread_steps(
          fn,
          al_tail(steps),
          bound,
          arities,
          builtins,
          xat_push_same_bound(sargs, bound, stk),
          iss1
        );
      }
    } else {
      return xat_audit_thread_steps(
        fn,
        al_tail(steps),
        bound,
        arities,
        builtins,
        stk,
        al_cons(al_cat(fn, ":bad_thread"), issues)
      );
    }
  }
}

/// Walk a quasiquoted template and push only depth-0 `unquote`/`unquote-splicing` expressions for auditing.
[[nodiscard]] AlVal xat_push_qq_unq(auto qstk, auto bound, auto out) {
  if (al_is_null(qstk)) {
    return out;
  } else {
    const auto it = al_head(qstk);
    const auto rem = al_tail(qstk);
    const auto e = al_head(it);
    const auto d = al_tail(it);
    if (al_is_null(al_is_pair(e))) {
      return xat_push_qq_unq(rem, bound, out);
    } else {
      const auto hd = al_head(e);
      const auto tl = al_tail(e);
      if (al_is_sym(hd) &&
        (al_equal(al_str(hd), "unquote") || al_equal(al_str(hd), "unquote-splicing")) &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        if (d == int64_t{0}) {
          return xat_push_qq_unq(rem, bound, al_cons(al_cons(al_head(tl), bound), out));
        } else {
          return xat_push_qq_unq(
            al_cons(al_cons(al_head(tl), al_fx_sub(d, int64_t{1})), rem),
            bound,
            out
          );
        }
      } else if (al_is_sym(hd) &&
        al_equal(al_str(hd), "quasiquote") &&
        al_is_pair(tl) &&
        al_is_null(al_tail(tl))) {
        return xat_push_qq_unq(
          al_cons(al_cons(al_head(tl), al_fx_add(d, int64_t{1})), rem),
          bound,
          out
        );
      } else {
        return xat_push_qq_unq(al_cons(al_cons(hd, d), al_cons(al_cons(tl, d), rem)), bound, out);
      }
    }
  }
}

/// Explicit-stack static auditor checking unbound vars, unknown calls, arity mismatches, and form syntax.
[[nodiscard]] AlVal xat_audit_walk(auto fn, auto stk, auto arities, auto builtins, auto specials, auto issues) {
  if (al_is_null(stk)) {
    return issues;
  } else {
    const auto job = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(job);
    const auto bound = al_tail(job);
    if (al_is_null(expr) || al_eq(expr, true) || al_is_int(expr) || al_is_str(expr)) {
      return xat_audit_walk(fn, rem, arities, builtins, specials, issues);
    } else if (al_is_sym(expr)) {
      const auto nm = al_str(expr);
      if (al_has(bound, nm) ||
        al_has(arities, nm) ||
        al_has(builtins, nm) ||
        al_equal(nm, "t") ||
        al_equal(nm, "nil")) {
        return xat_audit_walk(fn, rem, arities, builtins, specials, issues);
      } else {
        return xat_audit_walk(
          fn,
          rem,
          arities,
          builtins,
          specials,
          al_cons(al_cat(fn, ":unbound:", nm), issues)
        );
      }
    } else if (al_is_null(al_is_pair(expr))) {
      return xat_audit_walk(fn, rem, arities, builtins, specials, issues);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xat_audit_walk(
          fn,
          rem,
          arities,
          builtins,
          specials,
          al_cons(al_cat(fn, ":non_sym_head"), issues)
        );
      } else {
        const auto h = al_str(hd);
        if (al_equal(h, "quote")) {
          return xat_audit_walk(fn, rem, arities, builtins, specials, issues);
        } else if (al_equal(h, "quasiquote")) {
          const auto s1 = al_if(al_is_pair(args), [&]() { return xat_push_qq_unq(al_list(al_cons(al_head(args), int64_t{0})), bound, rem); }, [&]() { return rem; });
          return xat_audit_walk(fn, s1, arities, builtins, specials, issues);
        } else if (al_equal(h, "let") || al_equal(h, "par-let")) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            (!al_truthy(xat_proper_list_p(al_tail(args))))) {
            return xat_audit_walk(
              fn,
              rem,
              arities,
              builtins,
              specials,
              al_cons(al_cat(fn, ":bad_", h), issues)
            );
          } else {
            const auto [nb, stk1, iss1] = xat_audit_let_binds(al_head(args), bound, bound, fn, rem, issues);
            return xat_audit_walk(
              fn,
              xat_push_same_bound(al_tail(args), nb, stk1),
              arities,
              builtins,
              specials,
              iss1
            );
          }
        } else if (al_equal(h, "let*")) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            (!al_truthy(xat_proper_list_p(al_tail(args))))) {
            return xat_audit_walk(
              fn,
              rem,
              arities,
              builtins,
              specials,
              al_cons(al_cat(fn, ":bad_let*"), issues)
            );
          } else {
            const auto [nb, stk1, iss1] = xat_audit_letstar_binds(al_head(args), bound, fn, rem, issues);
            return xat_audit_walk(
              fn,
              xat_push_same_bound(al_tail(args), nb, stk1),
              arities,
              builtins,
              specials,
              iss1
            );
          }
        } else if (al_equal(h, "mv-let") || al_equal(h, "bind")) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            al_is_null(al_is_pair(al_tail(al_tail(args)))) ||
            (!al_truthy(xat_proper_list_p(al_tail(al_tail(args)))))) {
            return xat_audit_walk(
              fn,
              rem,
              arities,
              builtins,
              specials,
              al_cons(al_cat(fn, ":bad_mv_let"), issues)
            );
          } else {
            const auto [nb, iss1] = xat_audit_mv_vars(al_head(args), bound, AlMap{}, fn, issues);
            return xat_audit_walk(
              fn,
              al_cons(al_cons(al_head(al_tail(args)), bound), xat_push_same_bound(al_tail(al_tail(args)), nb, rem)),
              arities,
              builtins,
              specials,
              iss1
            );
          }
        } else if (al_equal(h, "lambda")) {
          if (al_is_null(al_is_pair(args)) ||
            al_is_null(al_is_pair(al_tail(args))) ||
            (!al_truthy(xat_proper_list_p(al_tail(args))))) {
            return xat_audit_walk(
              fn,
              rem,
              arities,
              builtins,
              specials,
              al_cons(al_cat(fn, ":bad_lambda"), issues)
            );
          } else {
            const auto [nb, iss1] = xat_audit_lam_params(al_head(args), bound, AlMap{}, fn, issues);
            const auto rest = al_tail(args);
            const auto has_arrow = (al_is_pair(rest) &&
              al_is_sym(al_head(rest)) &&
              al_equal(al_str(al_head(rest)), "->") &&
              al_is_pair(al_tail(rest)));
            if (al_truthy(has_arrow) &&
              (al_is_null(al_is_pair(al_tail(al_tail(rest)))) ||
                al_truthy(xat_type_is_unique_p(al_head(al_tail(rest)))))) {
              return xat_audit_walk(
                fn,
                rem,
                arities,
                builtins,
                specials,
                al_cons(al_cat(fn, ":bad_lambda"), iss1)
              );
            } else {
              return xat_audit_walk(
                fn,
                xat_push_same_bound(xat_lambda_body(rest), nb, rem),
                arities,
                builtins,
                specials,
                iss1
              );
            }
          }
        } else if (al_equal(h, "cond")) {
          return xat_audit_walk(
            fn,
            xat_audit_cond_push(args, bound, rem),
            arities,
            builtins,
            specials,
            issues
          );
        } else if (al_equal(h, "case")) {
          if (al_is_null(al_is_pair(args))) {
            return xat_audit_walk(
              fn,
              rem,
              arities,
              builtins,
              specials,
              al_cons(al_cat(fn, ":bad_case"), issues)
            );
          } else {
            return xat_audit_walk(
              fn,
              al_cons(al_cons(al_head(args), bound), xat_audit_case_push(al_tail(args), bound, rem)),
              arities,
              builtins,
              specials,
              issues
            );
          }
        } else if (al_equal(h, "->>")) {
          if (al_is_null(al_is_pair(args)) || (!al_truthy(xat_proper_list_p(args)))) {
            return xat_audit_walk(
              fn,
              rem,
              arities,
              builtins,
              specials,
              al_cons(al_cat(fn, ":bad_thread"), issues)
            );
          } else {
            const auto [stk1, iss1] = xat_audit_thread_steps(
              fn,
              al_tail(args),
              bound,
              arities,
              builtins,
              al_cons(al_cons(al_head(args), bound), rem),
              issues
            );
            return xat_audit_walk(fn, stk1, arities, builtins, specials, iss1);
          }
        } else if (al_has(specials, h)) {
          return xat_audit_walk(
            fn,
            xat_push_same_bound(args, bound, rem),
            arities,
            builtins,
            specials,
            issues
          );
        } else {
          const auto arity = al_get(arities, h);
          const auto iss1 = [&]() -> AlVal {
            if (al_has(bound, h)) {
              return al_cons(al_cat(fn, ":call_local:", h), issues);
            } else if (!al_is_null(arity)) {
              if (al_truthy(xat_arity_call_ok_p(h, xat_list_len(args), arities))) {
                return issues;
              } else {
                return al_cons(al_cat(fn, ":arity:", h), issues);
              }
            } else if (al_has(builtins, h)) {
              return issues;
            } else {
              return al_cons(al_cat(fn, ":unknown:", h), issues);
            }
          }();
          return xat_audit_walk(
            fn,
            xat_push_same_bound(args, bound, rem),
            arities,
            builtins,
            specials,
            iss1
          );
        }
      }
    }
  }
}

/// Run `xat-audit-walk` across every top-level function body in the assembled compiler source and validate `type` declarations.
[[nodiscard]] AlVal xat_static_audit_loop(auto forms, auto arities, auto builtins, auto specials, auto issues) {
  if (al_is_null(forms)) {
    return al_reverse(issues);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) && al_is_sym(al_head(f))) {
      if (al_truthy(xat_is_defun_head(al_head(f)))) {
        const auto hsym = [&]() -> AlVal {
          if (al_is_pair(al_tail(f)) &&
            al_is_pair(al_tail(al_tail(f))) &&
            al_is_pair(al_tail(al_tail(al_tail(f))))) {
            return xat_def_hdr_sym(al_head(al_tail(f)));
          } else {
            return nullptr;
          }
        }();
        if (al_is_null(hsym)) {
          return xat_static_audit_loop(
            al_tail(forms),
            arities,
            builtins,
            specials,
            al_cons("def:bad_hdr", issues)
          );
        } else {
          const auto fn = al_str(hsym);
          const auto [b0, iss0] = xat_audit_params(al_nth(int64_t{2}, f), AlMap{}, fn, issues);
          const auto body = xat_defun_body(f);
          const auto iss0b = al_if(al_truthy(xat_proper_list_p(body)), [&]() { return iss0; }, [&]() { return al_cons(al_cat(fn, ":bad_body"), iss0); });
          const auto stk = xat_push_same_bound(body, b0, nullptr);
          const auto iss1 = xat_audit_walk(fn, stk, arities, builtins, specials, iss0b);
          return xat_static_audit_loop(al_tail(forms), arities, builtins, specials, iss1);
        }
      } else if (al_truthy(xat_is_type_head(al_head(f)))) {
        if (al_is_pair(al_tail(f)) &&
          al_is_pair(al_tail(al_tail(f))) &&
          al_is_null(al_tail(al_tail(al_tail(f)))) &&
          (!al_is_null(xat_type_hdr_sym(al_head(al_tail(f)))))) {
          return xat_static_audit_loop(al_tail(forms), arities, builtins, specials, issues);
        } else {
          return xat_static_audit_loop(
            al_tail(forms),
            arities,
            builtins,
            specials,
            al_cons("type:bad_decl", issues)
          );
        }
      } else if (al_truthy(xat_is_struct_head(al_head(f)))) {
        if (al_is_pair(al_tail(f)) && (!al_is_null(xat_type_hdr_sym(al_head(al_tail(f)))))) {
          return xat_static_audit_loop(al_tail(forms), arities, builtins, specials, issues);
        } else {
          return xat_static_audit_loop(
            al_tail(forms),
            arities,
            builtins,
            specials,
            al_cons("struct:bad_hdr", issues)
          );
        }
      } else if (al_eq(al_head(f), al_sym("data"))) {
        if (al_is_pair(al_tail(f)) && (!al_is_null(xat_type_hdr_sym(al_head(al_tail(f)))))) {
          return xat_static_audit_loop(al_tail(forms), arities, builtins, specials, issues);
        } else {
          return xat_static_audit_loop(
            al_tail(forms),
            arities,
            builtins,
            specials,
            al_cons("data:bad_hdr", issues)
          );
        }
      } else if (al_eq(al_head(f), al_sym("trait"))) {
        if (al_is_pair(al_tail(f)) &&
          al_is_pair(al_head(al_tail(f))) &&
          (!al_is_null(xat_type_hdr_sym(al_head(al_tail(f))))) &&
          al_is_pair(al_tail(al_tail(f))) &&
          al_truthy(xat_trait_sigs_ok_p(al_tail(al_tail(f))))) {
          return xat_static_audit_loop(
            al_tail(forms),
            arities,
            builtins,
            specials,
            xat_audit_trait_defaults(
              xat_trait_members(al_tail(al_tail(f)), nullptr),
              arities,
              builtins,
              specials,
              issues
            )
          );
        } else {
          return xat_static_audit_loop(
            al_tail(forms),
            arities,
            builtins,
            specials,
            al_cons("trait:bad_hdr", issues)
          );
        }
      } else if (al_eq(al_head(f), al_sym("impl"))) {
        const auto ih = xat_impl_hdr(f);
        if (al_is_pair(ih) &&
          (xat_list_len(ih) == int64_t{2}) &&
          (!al_is_null(al_head(ih))) &&
          al_is_sym(al_head(ih)) &&
          (!al_is_null(al_head(al_tail(ih)))) &&
          (al_is_sym(al_head(al_tail(ih))) ||
            (al_is_pair(al_head(al_tail(ih))) &&
              al_is_sym(al_head(al_head(al_tail(ih)))) &&
              (!al_is_null(al_head(al_head(al_tail(ih))))))) &&
          al_is_pair(xat_impl_clauses_of(f))) {
          return xat_static_audit_loop(
            al_tail(forms),
            arities,
            builtins,
            specials,
            xat_audit_impl_clauses(xat_impl_clauses_of(f), arities, builtins, specials, issues)
          );
        } else {
          return xat_static_audit_loop(
            al_tail(forms),
            arities,
            builtins,
            specials,
            al_cons("impl:bad_hdr", issues)
          );
        }
      } else {
        return xat_static_audit_loop(al_tail(forms), arities, builtins, specials, issues);
      }
    } else {
      return xat_static_audit_loop(al_tail(forms), arities, builtins, specials, issues);
    }
  }
}

/// Audit the Wave-T11 default method bodies of a trait declaration exactly like impl methods, skipping the bare
/// method signatures beside them (a signature declares no body to audit).
[[nodiscard]] AlVal xat_audit_trait_defaults(auto ms, auto arities, auto builtins, auto specials, auto issues) {
  if (al_is_null(al_is_pair(ms))) {
    return issues;
  } else if (al_is_pair(al_head(ms)) &&
    al_is_sym(al_head(al_head(ms))) &&
    al_truthy(xat_is_trait_def_head(al_head(al_head(ms))))) {
    return xat_audit_trait_defaults(
      al_tail(ms),
      arities,
      builtins,
      specials,
      xat_audit_impl_clauses(al_list(al_head(ms)), arities, builtins, specials, issues)
    );
  } else {
    return xat_audit_trait_defaults(al_tail(ms), arities, builtins, specials, issues);
  }
}

/// Audit the method clauses of a Wave-T9C impl declaration exactly like top-level defs: typed parameters bind the
/// body scope, bodies must be proper lists, and every callee must be a known definition or builtin.
[[nodiscard]] AlVal xat_audit_impl_clauses(auto cls, auto arities, auto builtins, auto specials, auto issues) {
  if (al_is_null(al_is_pair(cls))) {
    return issues;
  } else {
    const auto f = al_head(cls);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_truthy(xat_is_defun_head(al_head(f))) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_tail(al_tail(f))) &&
      al_is_pair(al_tail(al_tail(al_tail(f)))) &&
      (!al_is_null(xat_def_hdr_sym(al_head(al_tail(f)))))) {
      const auto fn = al_str(xat_def_hdr_sym(al_head(al_tail(f))));
      const auto [b0, iss0] = xat_audit_params(al_nth(int64_t{2}, f), AlMap{}, fn, issues);
      const auto body = xat_defun_body(f);
      const auto iss0b = al_if(al_truthy(xat_proper_list_p(body)), [&]() { return iss0; }, [&]() { return al_cons(al_cat(fn, ":bad_body"), iss0); });
      const auto stk = xat_push_same_bound(body, b0, nullptr);
      return xat_audit_impl_clauses(
        al_tail(cls),
        arities,
        builtins,
        specials,
        xat_audit_walk(fn, stk, arities, builtins, specials, iss0b)
      );
    } else {
      return xat_audit_impl_clauses(
        al_tail(cls),
        arities,
        builtins,
        specials,
        al_cons("impl:bad_method", issues)
      );
    }
  }
}

/// Validate the `(m ((x a) ...) -> T [!eff])` shape of every trait method signature, accepting the Wave-T11
/// `:super <spec>` entries and default `(def m ((x a) ...) -> T body)` methods a trait body may carry.
[[nodiscard]] AlVal xat_trait_sigs_ok_p(auto sigs) {
  return xat_trait_sigs_ok_loop(xat_trait_members(sigs, nullptr));
}

/// Check the shape of every `:super`-filtered trait body entry.
[[nodiscard]] AlVal xat_trait_sigs_ok_loop(auto sigs) {
  if (al_is_null(sigs)) {
    return true;
  } else if (!al_is_pair(sigs)) {
    return nullptr;
  } else {
    const auto sg = al_head(sigs);
    return al_and(
      al_is_pair(sg),
      [&]() -> AlVal {
        return al_and(
          xat_proper_list_p(sg),
          [&]() -> AlVal {
            return al_and(
              (!al_is_null(al_head(sg))),
              [&]() -> AlVal {
                return al_and(
                  al_is_sym(al_head(sg)),
                  [&]() -> AlVal {
                    return al_and(
                      al_is_pair(al_tail(sg)),
                      [&]() -> AlVal {
                        return al_and(
                          [&]() -> AlVal {
                            if (al_truthy(xat_is_defun_head(al_head(sg)))) {
                              return al_and(
                                (!al_is_null(xat_def_hdr_sym(al_head(al_tail(sg))))),
                                [&]() -> AlVal {
                                  return al_and(
                                    al_is_pair(al_tail(al_tail(sg))),
                                    [&]() -> AlVal {
                                      return al_and(
                                        xat_proper_list_p(al_nth(int64_t{2}, sg)),
                                        [&]() -> AlVal {
                                          return (xat_list_len(sg) >= int64_t{4});
                                        }
                                      );
                                    }
                                  );
                                }
                              );
                            } else {
                              return al_and(
                                xat_proper_list_p(al_head(al_tail(sg))),
                                [&]() -> AlVal {
                                  return (al_is_pair(al_head(al_tail(sg))) && (xat_list_len(sg) >= int64_t{4}));
                                }
                              );
                            }
                          }(),
                          [&]() -> AlVal {
                            return xat_trait_sigs_ok_loop(al_tail(sigs));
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
}

/// Entry point for the Phase 0 static-analysis audit over all parsed compiler forms.
[[nodiscard]] AlVal xat_static_audit(auto forms, auto arities) {
  return xat_static_audit_loop(
    forms,
    arities,
    xat_stage0_builtins_map(),
    xat_specials_map(),
    nullptr
  );
}

/// Push only compound expressions: the tail auditor cannot find a direct call in an atom.
[[nodiscard]] AlVal xat_tr_push_all(auto xs, auto flag, auto stk) {
  if (al_is_null(al_is_pair(xs))) {
    return stk;
  } else {
    const auto expr = al_head(xs);
    return xat_tr_push_all(
      al_tail(xs),
      flag,
      al_if(al_is_pair(expr), [&]() { return al_cons(al_cons(expr, flag), stk); }, [&]() { return stk; })
    );
  }
}

/// Push a sequential body onto the tail-recursion stack with only the final form inheriting tail position.
[[nodiscard]] AlVal xat_tr_push_seq(auto xs, auto tail_flag, auto stk) {
  if (al_is_null(al_is_pair(xs))) {
    return stk;
  } else if (al_is_null(al_is_pair(al_tail(xs)))) {
    return al_cons(al_cons(al_head(xs), tail_flag), stk);
  } else {
    return xat_tr_push_seq(al_tail(xs), tail_flag, al_cons(al_cons(al_head(xs), nullptr), stk));
  }
}

/// Push `let`/`let*` binding RHSs onto the tail-recursion stack marked non-tail.
[[nodiscard]] AlVal xat_tr_push_let_rhss(auto bnds, auto stk) {
  if (al_is_null(al_is_pair(bnds))) {
    return stk;
  } else {
    const auto b = al_head(bnds);
    return xat_tr_push_let_rhss(
      al_tail(bnds),
      al_if((al_is_pair(b) && al_is_pair(al_tail(b))), [&]() { return al_cons(al_cons(al_head(al_tail(b)), nullptr), stk); }, [&]() { return stk; })
    );
  }
}

/// Push `cond` tests (non-tail) and clause bodies (inheriting tail status) onto the tail-recursion stack.
[[nodiscard]] AlVal xat_tr_push_cond(auto cls, auto tail_flag, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xat_tr_push_cond(al_tail(cls), tail_flag, stk);
    } else {
      [[maybe_unused]] const auto _x_th_1 = stk;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_cons(al_head(cl), nullptr), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xat_tr_push_seq(al_tail(cl), tail_flag, _x_th_2);
      return xat_tr_push_cond(al_tail(cls), tail_flag, _x_th_3);
    }
  }
}

/// Push `case` clause bodies onto the tail-recursion stack preserving tail status.
[[nodiscard]] AlVal xat_tr_push_case(auto cls, auto tail_flag, auto stk) {
  if (al_is_null(al_is_pair(cls))) {
    return stk;
  } else {
    const auto cl = al_head(cls);
    if (al_is_null(al_is_pair(cl))) {
      return xat_tr_push_case(al_tail(cls), tail_flag, stk);
    } else {
      return xat_tr_push_case(al_tail(cls), tail_flag, xat_tr_push_seq(al_tail(cl), tail_flag, stk));
    }
  }
}

/// Push `->>` steps onto the tail-recursion stack with only the final step inheriting tail position.
[[nodiscard]] AlVal xat_tr_push_thread_steps(auto steps, auto tail_flag, auto stk) {
  if (al_is_null(al_is_pair(steps))) {
    return stk;
  } else {
    const auto st = al_head(steps);
    const auto form = al_if(al_is_sym(st), [&]() { return al_list(st); }, [&]() { return st; });
    const auto tf = al_if(al_is_null(al_is_pair(al_tail(steps))), [&]() { return tail_flag; }, [&]() { return nullptr; });
    return xat_tr_push_thread_steps(al_tail(steps), tail_flag, al_cons(al_cons(form, tf), stk));
  }
}

/// Push the initial expression and steps of a `->>` pipeline onto the tail-recursion audit stack.
[[nodiscard]] AlVal xat_tr_push_thread(auto args, auto tail_flag, auto stk) {
  if (al_is_null(al_is_pair(args))) {
    return stk;
  } else if (al_is_null(al_is_pair(al_tail(args)))) {
    return al_cons(al_cons(al_head(args), tail_flag), stk);
  } else {
    return xat_tr_push_thread_steps(
      al_tail(args),
      tail_flag,
      al_cons(al_cons(al_head(args), nullptr), stk)
    );
  }
}

/// Explicit-stack check returning true if a function contains any direct self-call outside tail position.
[[nodiscard]] AlVal xat_tr_walk(auto fn, auto stk) {
  if (al_is_null(stk)) {
    return nullptr;
  } else {
    const auto job = al_head(stk);
    const auto rem = al_tail(stk);
    const auto expr = al_head(job);
    const auto in_tail = al_tail(job);
    if (al_is_null(al_is_pair(expr))) {
      return xat_tr_walk(fn, rem);
    } else {
      const auto hd = al_head(expr);
      const auto args = al_tail(expr);
      if (al_is_null(al_is_sym(hd))) {
        return xat_tr_walk(fn, xat_tr_push_all(expr, nullptr, rem));
      } else {
        const auto h = al_str(hd);
        if (al_equal(h, "quote")) {
          return xat_tr_walk(fn, rem);
        } else if (al_equal(h, "quasiquote")) {
          const auto s1 = al_if(al_is_pair(args), [&]() { return xat_push_qq_unq(al_list(al_cons(al_head(args), int64_t{0})), nullptr, rem); }, [&]() { return rem; });
          return xat_tr_walk(fn, s1);
        } else if (al_equal(h, "if")) {
          const auto s1 = al_cons(al_cons(al_head(args), nullptr), rem);
          const auto s2 = al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_cons(al_head(al_tail(args)), in_tail), s1); }, [&]() { return s1; });
          const auto s3 = al_if(al_is_pair(al_tail(al_tail(args))), [&]() { return al_cons(al_cons(al_nth(int64_t{2}, args), in_tail), s2); }, [&]() { return s2; });
          return xat_tr_walk(fn, s3);
        } else if (al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let")) {
          [[maybe_unused]] const auto _x_th_1 = rem;
          [[maybe_unused]] const auto _x_th_2 = xat_tr_push_let_rhss(al_head(args), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xat_tr_push_seq(al_tail(args), in_tail, _x_th_2);
          return xat_tr_walk(fn, _x_th_3);
        } else if (al_equal(h, "mv-let") || al_equal(h, "bind")) {
          const auto s1 = al_if(al_is_pair(al_tail(args)), [&]() { return al_cons(al_cons(al_head(al_tail(args)), nullptr), rem); }, [&]() { return rem; });
          const auto s2 = al_if(al_is_pair(al_tail(args)), [&]() { return xat_tr_push_seq(al_tail(al_tail(args)), in_tail, s1); }, [&]() { return s1; });
          return xat_tr_walk(fn, s2);
        } else if (al_equal(h, "progn") || al_equal(h, "and") || al_equal(h, "or")) {
          return xat_tr_walk(fn, xat_tr_push_seq(args, in_tail, rem));
        } else if (al_equal(h, "cond")) {
          return xat_tr_walk(fn, xat_tr_push_cond(args, in_tail, rem));
        } else if (al_equal(h, "case")) {
          const auto s1 = al_if(al_is_pair(args), [&]() { return al_cons(al_cons(al_head(args), nullptr), rem); }, [&]() { return rem; });
          const auto s2 = al_if(al_is_pair(args), [&]() { return xat_tr_push_case(al_tail(args), in_tail, s1); }, [&]() { return s1; });
          return xat_tr_walk(fn, s2);
        } else if (al_equal(h, "lambda")) {
          return xat_tr_walk(fn, xat_tr_push_all(xat_lambda_body(al_tail(args)), nullptr, rem));
        } else if (al_equal(h, "->>")) {
          return xat_tr_walk(fn, xat_tr_push_thread(args, in_tail, rem));
        } else if (al_equal(h, fn) && al_is_null(in_tail)) {
          return true;
        } else {
          return xat_tr_walk(fn, xat_tr_push_all(args, nullptr, rem));
        }
      }
    }
  }
}

/// Collect all compiler functions that violate the 100% self-tail-recursion Stage-0 invariant.
/// Audit the method clauses of an impl declaration for direct non-tail self-recursion, like any top-level def.
[[nodiscard]] AlVal xat_tr_impl_clauses(auto cls, auto bad) {
  if (al_is_null(al_is_pair(cls))) {
    return bad;
  } else {
    const auto f = al_head(cls);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_truthy(xat_is_defun_head(al_head(f))) &&
      al_is_pair(al_tail(f)) &&
      (!al_is_null(xat_def_hdr_sym(al_head(al_tail(f)))))) {
      const auto fn = al_str(xat_def_hdr_sym(al_head(al_tail(f))));
      const auto body = xat_defun_body(f);
      return xat_tr_impl_clauses(
        al_tail(cls),
        al_if(al_truthy(xat_tr_walk(fn, xat_tr_push_seq(body, true, nullptr))), [&]() { return al_cons(fn, bad); }, [&]() { return bad; })
      );
    } else {
      return xat_tr_impl_clauses(al_tail(cls), bad);
    }
  }
}

/// Collect all compiler functions that violate the 100% self-tail-recursion Stage-0 invariant, impl methods included.
[[nodiscard]] AlVal xat_audit_tail_rec_loop(auto forms, auto bad) {
  if (al_is_null(forms)) {
    return al_reverse(bad);
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_eq(al_head(f), al_sym("impl")) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_tail(al_tail(f)))) {
      return xat_audit_tail_rec_loop(
        al_tail(forms),
        xat_tr_impl_clauses(xat_impl_clauses_of(f), bad)
      );
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_eq(al_head(f), al_sym("trait")) &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_tail(al_tail(f)))) {
      return xat_audit_tail_rec_loop(
        al_tail(forms),
        xat_tr_impl_clauses(xat_trait_members(al_tail(al_tail(f)), nullptr), bad)
      );
    } else if (al_is_pair(f) &&
      al_is_sym(al_head(f)) &&
      al_truthy(xat_is_defun_head(al_head(f))) &&
      al_is_pair(al_tail(f))) {
      const auto hsym = xat_def_hdr_sym(al_head(al_tail(f)));
      if (al_is_null(hsym)) {
        return xat_audit_tail_rec_loop(al_tail(forms), bad);
      } else {
        const auto fn = al_str(hsym);
        const auto body = xat_defun_body(f);
        const auto stk = xat_tr_push_seq(body, true, nullptr);
        if (al_truthy(xat_tr_walk(fn, stk))) {
          return xat_audit_tail_rec_loop(al_tail(forms), al_cons(fn, bad));
        } else {
          return xat_audit_tail_rec_loop(al_tail(forms), bad);
        }
      }
    } else {
      return xat_audit_tail_rec_loop(al_tail(forms), bad);
    }
  }
}

/// Entry point verifying zero non-tail direct self-recursion across the compiler source.
[[nodiscard]] AlVal xat_audit_tail_rec(auto forms) {
  return xat_audit_tail_rec_loop(forms, nullptr);
}

/// Collect any compiler definition violating the strict `xa-` / `make-xa-` namespace prefix invariant.
[[nodiscard]] AlVal xat_check_ns_loop(auto names, auto bad) {
  if (al_is_null(al_is_pair(names))) {
    return al_reverse(bad);
  } else {
    const auto d = al_head(names);
    if (al_truthy(xat_startswith(d, "xa-")) || al_truthy(xat_startswith(d, "make-xa-"))) {
      return xat_check_ns_loop(al_tail(names), bad);
    } else {
      return xat_check_ns_loop(al_tail(names), al_cons(d, bad));
    }
  }
}

/// Collect any `type`/`struct` declaration name violating the strict `xa-` namespace prefix (disallowing `make-xa-`).
[[nodiscard]] AlVal xat_check_type_ns_loop(auto tnames, auto bad) {
  if (al_is_null(al_is_pair(tnames))) {
    return al_reverse(bad);
  } else {
    const auto d = al_head(tnames);
    if (al_truthy(xat_startswith(d, "xa-"))) {
      return xat_check_type_ns_loop(al_tail(tnames), bad);
    } else {
      return xat_check_type_ns_loop(al_tail(tnames), al_cons(d, bad));
    }
  }
}

/// Advance past ASCII spaces and tabs when scanning sibling tool files for top-level definitions.
[[nodiscard]] AlVal xat_skip_sp(auto s, auto idx, auto n) {
  if (idx >= n) {
    return idx;
  } else {
    const auto cc = al_at(s, idx);
    if ((cc == int64_t{32}) || (cc == int64_t{9})) {
      return xat_skip_sp(s, al_fx_add(idx, int64_t{1}), n);
    } else {
      return idx;
    }
  }
}

/// Scan to the end of a symbol token in raw source text for fast tool-defun harvesting.
[[nodiscard]] AlVal xat_scan_sym_end(auto s, auto idx, auto n) {
  if (idx >= n) {
    return idx;
  } else {
    const auto cc = al_at(s, idx);
    if ((cc == int64_t{32}) ||
      (cc == int64_t{9}) ||
      (cc == int64_t{10}) ||
      (cc == int64_t{13}) ||
      (cc == int64_t{40}) ||
      (cc == int64_t{41})) {
      return idx;
    } else {
      return xat_scan_sym_end(s, al_fx_add(idx, int64_t{1}), n);
    }
  }
}

/// Advance past whitespace and an optional `(` so generic `(def (name a) ...)` tool headers scan `name`.
[[nodiscard]] AlVal xat_scan_def_name_start(auto s, auto idx, auto n) {
  const auto i0 = xat_skip_sp(s, idx, n);
  if ((i0 < n) && (al_at(s, i0) == int64_t{40})) {
    return xat_skip_sp(s, al_fx_add(i0, int64_t{1}), n);
  } else {
    return i0;
  }
}

/// Record a definition at `(`, recognizing the same four literal heads in one scan.
[[nodiscard]] AlVal xat_scan_def_at(auto txt, auto pos, auto n, auto fname, auto sib_map) {
  const auto kw_len = [&]() -> AlVal {
    if (al_string_eq_at(txt, pos, "(def ")) {
      return int64_t{5};
    } else if (al_string_eq_at(txt, pos, "(defun ")) {
      return int64_t{7};
    } else if (al_string_eq_at(txt, pos, "(defun-local ")) {
      return int64_t{13};
    } else if (al_string_eq_at(txt, pos, "(def- ")) {
      return int64_t{6};
    } else {
      return int64_t{0};
    }
  }();
  if (kw_len == int64_t{0}) {
    return sib_map;
  } else {
    const auto st = xat_scan_def_name_start(txt, al_fx_add(pos, kw_len), n);
    const auto en = xat_scan_sym_end(txt, st, n);
    if (en > st) {
      const auto nm = al_string_downcase(al_sub(txt, st, en));
      if (al_has(sib_map, nm)) {
        return sib_map;
      } else {
        return al_put(sib_map, nm, fname);
      }
    } else {
      return sib_map;
    }
  }
}

/// Walk all newline-anchored definition candidates, preserving the first file for each name.
[[nodiscard]] AlVal xat_scan_def_lines(auto txt, auto pos, auto n, auto fname, auto sib_map) {
  const auto hit = al_string_find(txt, "\n(def", pos);
  if (hit < int64_t{0}) {
    return sib_map;
  } else {
    const auto start = al_fx_add(hit, int64_t{1});
    return xat_scan_def_lines(txt, start, n, fname, xat_scan_def_at(txt, start, n, fname, sib_map));
  }
}

/// Harvest definition names at byte zero and after newlines without rescanning for each head.
[[nodiscard]] AlVal xat_scan_file_defuns(auto txt, auto fname, auto sib_map) {
  const auto n = al_len(txt);
  return xat_scan_def_lines(
    txt,
    int64_t{0},
    n,
    fname,
    xat_scan_def_at(txt, int64_t{0}, n, fname, sib_map)
  );
}

/// Scan every `.aln` file of one tools directory into a map of tool defun names to detect collisions with `src/`.
// effects: !fs-ro
[[nodiscard]] std::tuple<AlVal, AlVal> xat_scan_siblings_loop(auto parent_dir, auto files, auto sib_map, auto fcnt) {
  if (al_is_null(files)) {
    return std::make_tuple(sib_map, fcnt);
  } else {
    const auto fn = al_head(files);
    if (al_truthy(xat_endswith(fn, ".aln"))) {
      const auto p = xat_path_join(parent_dir, fn);
      const auto st = al_sys_stat(p);
      if ((!al_is_null(st)) && al_is_null(al_nth(int64_t{3}, st))) {
        const auto m2 = xat_scan_file_defuns(al_read_file(p), fn, sib_map);
        return xat_scan_siblings_loop(parent_dir, al_tail(files), m2, al_fx_add(fcnt, int64_t{1}));
      } else {
        return xat_scan_siblings_loop(parent_dir, al_tail(files), sib_map, fcnt);
      }
    } else {
      return xat_scan_siblings_loop(parent_dir, al_tail(files), sib_map, fcnt);
    }
  }
}

/// Fold xat-scan-siblings-loop over every `tools/<subdir>` shard directory (tools/cli holds the macOS compiler
/// entrypoint and tools/scripts holds standalone scripts, so both are skipped), so future tool shards are collision-checked.
// effects: !fs-ro
[[nodiscard]] std::tuple<AlVal, AlVal> xat_scan_tool_subdirs_loop(auto tools_dir, auto entries, auto sib_map, auto fcnt) {
  if (al_is_null(entries)) {
    return std::make_tuple(sib_map, fcnt);
  } else {
    const auto e = al_head(entries);
    const auto p = xat_path_join(tools_dir, e);
    const auto st = al_if((al_equal(e, "cli") || al_equal(e, "scripts") || al_truthy(xat_startswith(e, "."))), [&]() { return nullptr; }, [&]() { return al_sys_stat(p); });
    if ((!al_is_null(st)) && al_truthy(al_nth(int64_t{3}, st))) {
      const auto [m2, c2] = xat_scan_siblings_loop(p, sys_readdir(p), sib_map, fcnt);
      return xat_scan_tool_subdirs_loop(tools_dir, al_tail(entries), m2, c2);
    } else {
      return xat_scan_tool_subdirs_loop(tools_dir, al_tail(entries), sib_map, fcnt);
    }
  }
}

/// Report any compiler `src/` definition name that collides with a `tools/*.aln` definition.
[[nodiscard]] AlVal xat_find_collisions_loop(auto names, auto sib_map, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto d = al_head(names);
    if (al_has(sib_map, d)) {
      return xat_find_collisions_loop(
        al_tail(names),
        sib_map,
        al_cons(al_cat(d, "@", al_get(sib_map, d)), acc)
      );
    } else {
      return xat_find_collisions_loop(al_tail(names), sib_map, acc);
    }
  }
}

/// Embedded-stdlib parity: the xa-std-* names defined by src/xa_stdlib.aln must equal
/// those of the backtick-encoded chunks in src/xa_stdlib_embed.aln (xa-prep-embed-std
/// rejects the compiler's own source otherwise).
/// Recursively collect all string literals inside a parsed `xa-std-*-chunks` definition form.
[[nodiscard]] AlVal xat_collect_strs(auto f, auto acc) {
  if (al_is_str(f)) {
    return al_cons(f, acc);
  } else if (al_is_pair(f)) {
    return xat_collect_strs(al_tail(f), xat_collect_strs(al_head(f), acc));
  } else {
    return acc;
  }
}

/// Collect, in source order, every top-level def form whose name starts with the given prefix (e.g. `xa-std-embedded-chunks`).
/// Lets `xa_stdlib_embed.aln` split its embedded chunks across multiple helper defs (`xa-std-embedded-chunks`,
/// `xa-std-embedded-chunks-a`, `xa-std-embedded-chunks-b`, etc.) without losing byte-parity in Phase 0.
[[nodiscard]] AlVal xat_find_def_forms_by_prefix(auto forms, auto prefix, auto acc) {
  if (al_is_null(al_is_pair(forms))) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(forms);
    const auto hsym = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_pair(al_tail(f)) &&
        al_is_sym(al_head(f)) &&
        al_truthy(xat_is_defun_head(al_head(f)))) {
        return xat_def_hdr_sym(al_nth(int64_t{1}, f));
      } else {
        return nullptr;
      }
    }();
    const auto hit = al_and((!al_is_null(hsym)), [&]() -> AlVal { return xat_startswith(al_str(hsym), prefix); });
    return xat_find_def_forms_by_prefix(
      al_tail(forms),
      prefix,
      al_if(al_truthy(hit), [&]() { return al_cons(f, acc); }, [&]() { return acc; })
    );
  }
}

/// Fold `xat-collect-strs` over a list of def forms, preserving source order of the collected string literals.
[[nodiscard]] AlVal xat_collect_strs_forms(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    return xat_collect_strs_forms(al_tail(forms), xat_collect_strs(al_head(forms), acc));
  }
}

/// Decode escaped parens in runs, allocating one substring per run rather than one per byte.
[[nodiscard]] AlVal xat_decode_emb(auto s, auto i, auto n, auto tick, auto dollar, auto acc) {
  const auto hit = [&]() -> AlVal {
    if (tick < int64_t{0}) {
      return dollar;
    } else if ((dollar < int64_t{0}) || (tick < dollar)) {
      return tick;
    } else {
      return dollar;
    }
  }();
  if (hit < int64_t{0}) {
    return al_bytes_concat(al_reverse(al_cons(al_sub(s, i, n), acc)));
  } else {
    const auto next = al_fx_add(hit, int64_t{1});
    const auto tick_p = (hit == tick);
    const auto acc2 = al_cons((al_truthy(tick_p) ? "(" : ")"), al_cons(al_sub(s, i, hit), acc));
    return xat_decode_emb(
      s,
      next,
      n,
      al_if(al_truthy(tick_p), [&]() { return al_bytes_find_byte(s, next, int64_t{96}); }, [&]() { return tick; }),
      al_if(al_truthy(tick_p), [&]() { return dollar; }, [&]() { return al_bytes_find_byte(s, next, int64_t{36}); }),
      acc2
    );
  }
}

/// Extract all `xa-std-*` definition names from parsed stdlib forms.
[[nodiscard]] AlVal xat_std_def_names(auto forms, auto acc) {
  if (al_is_null(forms)) {
    return acc;
  } else {
    const auto f = al_head(forms);
    if (al_is_pair(f) &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(f)) &&
      al_truthy(xat_is_defun_head(al_head(f)))) {
      const auto hsym = xat_def_hdr_sym(al_nth(int64_t{1}, f));
      if ((!al_is_null(hsym)) && al_truthy(xat_startswith(al_str(hsym), "xa-std-"))) {
        return xat_std_def_names(al_tail(forms), al_cons(al_str(hsym), acc));
      } else {
        return xat_std_def_names(al_tail(forms), acc);
      }
    } else {
      return xat_std_def_names(al_tail(forms), acc);
    }
  }
}

/// Find the first name absent from the indexed side of the embedded-stdlib parity check.
// local
[[nodiscard]] std::optional<std::string> xat_first_missing(std::vector<std::string> xs, std::unordered_map<std::string, bool> ys) {
  if (al_list_empty(xs)) {
    return std::nullopt;
  } else if (!(al_has(ys, al_head(xs)))) {
    return al_head(xs);
  } else {
    return xat_first_missing(al_tail(xs), ys);
  }
}

/// Verify `src/xa_stdlib.aln` and the decoded chunks in `src/xa_stdlib_embed.aln` define the exact same `xa-std-*` set.
/// Accepts a single-def layout (`xa-std-embedded-chunks` / `xa-std-pvec-chunks`) or a multi-def split where
/// the chunk strings are spread across any set of defs whose names start with those prefixes.
// effects: !fs-ro
[[nodiscard]] AlVal xat_check_std_embed_parity(auto dir) {
  const auto src_forms = xa_std_parse_lisp(al_read_file(xat_path_join(dir, "xa_stdlib.aln")));
  const auto emb_forms = xa_std_parse_lisp(al_read_file(xat_path_join(dir, "xa_stdlib_embed.aln")));
  const auto c1s = xat_find_def_forms_by_prefix(emb_forms, "xa-std-embedded-chunks", nullptr);
  const auto c2s = xat_find_def_forms_by_prefix(emb_forms, "xa-std-pvec-chunks", nullptr);
  if (al_is_null(c1s) || al_is_null(c2s)) {
    return "Phase 0 embedded-stdlib parity: chunk defs not found";
  } else {
    const auto raw = al_string_join(al_reverse(xat_collect_strs_forms(c2s, xat_collect_strs_forms(c1s, nullptr))), "");
    const auto dec = xat_decode_emb(
      raw,
      int64_t{0},
      al_len(raw),
      al_bytes_find_byte(raw, int64_t{0}, int64_t{96}),
      al_bytes_find_byte(raw, int64_t{0}, int64_t{36}),
      nullptr
    );
    const auto en = xat_std_def_names(xa_std_parse_lisp(dec), nullptr);
    const auto sn = xat_std_def_names(src_forms, nullptr);
    const auto m1 = xat_first_missing(en, xat_map_put_list(AlMap{}, sn));
    const auto m2 = al_if(al_is_null(m1), [&]() { return xat_first_missing(sn, xat_map_put_list(AlMap{}, en)); }, [&]() { return nullptr; });
    if (al_truthy(m1)) {
      return al_cat("Phase 0 embedded-stdlib parity: ", m1, " is in xa_stdlib_embed.aln but missing from xa_stdlib.aln");
    } else if (al_truthy(m2)) {
      return al_cat("Phase 0 embedded-stdlib parity: ", m2, " is in xa_stdlib.aln but missing from xa_stdlib_embed.aln");
    } else {
      return nullptr;
    }
  }
}

/// Check whether assembled compiler forms contain any `defmacro` requiring pre-expansion before auditing.
[[nodiscard]] AlVal xat_forms_has_defmacro(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(forms)))), "defmacro")) {
    return true;
  } else {
    return xat_forms_has_defmacro(al_tail(forms));
  }
}

/// Verify every `defmacro` in the compiler source obeys the `xa-` namespace prefix.
[[nodiscard]] AlVal xat_check_defmacro_ns(auto forms) {
  if (al_is_null(forms)) {
    return nullptr;
  } else if (al_is_pair(al_head(forms)) &&
    al_is_sym(al_head(al_head(forms))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(forms)))), "defmacro") &&
    al_is_pair(al_tail(al_head(forms))) &&
    al_is_sym(al_head(al_tail(al_head(forms))))) {
    const auto nm = al_string_downcase(al_str(al_head(al_tail(al_head(forms)))));
    if (al_truthy(xat_startswith(nm, "xa-"))) {
      return xat_check_defmacro_ns(al_tail(forms));
    } else {
      return nm;
    }
  } else {
    return xat_check_defmacro_ns(al_tail(forms));
  }
}

/// Report whether any expected audit finding is absent from an issue list, so a selfcheck can demand several at once.
// local
[[nodiscard]] AlVal xat_missing_any(auto xs, auto names) {
  if (al_is_null(names)) {
    return nullptr;
  } else if (al_is_null(al_member(al_head(names), xs))) {
    return true;
  } else {
    return xat_missing_any(xs, al_tail(names));
  }
}

/// Collect a selfcheck fixture's def names (arity table discarded) for namespace and duplicate-name audits.
// local
[[nodiscard]] AlVal xat_sc_names(auto forms) {
  const auto [_ar, names] = xat_collect_arities_loop(forms, AlMap{}, nullptr, AlMap{});
  return names;
}

/// Statically audit a selfcheck fixture against its own arity table and return the issue list.
// local
[[nodiscard]] AlVal xat_sc_audit(auto forms) {
  const auto [ar, _names] = xat_collect_arities_loop(forms, AlMap{}, nullptr, AlMap{});
  return xat_static_audit(forms, ar);
}

/// Parse a known-good auditor fixture and return `(values err arities names tnames)`, where err tags the first
/// false static, non-tail, or namespace finding (nil when the fixture audits clean).
// local
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal, AlVal> xat_sc_positive(auto tag, auto src) {
  const auto forms = xa_std_parse_lisp(src);
  const auto tnames = xat_collect_type_names_loop(forms, nullptr);
  const auto tdecls = xat_map_put_list(AlMap{}, tnames);
  const auto [ar, names] = xat_collect_arities_loop(forms, AlMap{}, nullptr, tdecls);
  const auto iss = xat_static_audit(forms, ar);
  const auto tr = xat_audit_tail_rec(forms);
  const auto ns = xat_append_list(
    xat_check_ns_loop(names, nullptr),
    xat_check_type_ns_loop(tnames, nullptr)
  );
  return std::make_tuple([&]() -> AlVal {
    if (!al_is_null(iss)) {
      return al_cat(tag, " static issues: ", al_string_join(iss, ", "));
    } else if (!al_is_null(tr)) {
      return al_cat(tag, " false non-tail: ", al_head(tr));
    } else if (!al_is_null(ns)) {
      return al_cat(tag, " false ns: ", al_head(ns));
    } else {
      return nullptr;
    }
  }(), ar, names, tnames);
}

/// Verify Phase 0 auditor handles Wave 1+2 syntax (generic defs, type aliases, generic structs, typed let/let*/lambda) while still catching real bugs.
[[nodiscard]] AlVal xat_phase0_wave12_selfcheck() {
  const auto ok_src = al_cat("(type xa-Score i64)\n", "(type (xa-Tbl v) (map str v))\n", "(struct (xa-box a) (val a))\n", "(struct xa-sbox (val xa-Score))\n", "(struct xa-ubox (v !vec))\n", "(def (xa-w2-id a) ((x a)) -> a x)\n", "(def- (xa-w2-swap a b) ((p (pair a b))) -> (pair b a) (cons (cdr p) (car p)))\n", "(def (xa-w2-mk a) ((x a)) -> (xa-box a) (make-xa-box x))\n", "(def xa-w2-use ((xs (vec i64)) (u !vec)) -> i64\n", "  (let (((v (!vec i64)) xs)\n", "        ((sb xa-sbox) (make-xa-sbox 1))\n", "        ((ub xa-ubox) (make-xa-ubox u))\n", "        ((f (fn (i64) i64)) (lambda ((k i64)) -> i64 (+ k 1))))\n", "    (let* (((n i64) (vec-len v))\n", "           ((m (!map str i64)) (put (map) \"n\" (funcall f n))))\n", "      (xa-w2-id (+ (xa-sbox-val sb) (+ (vec-len (xa-ubox-v ub)) (get m \"n\")))))))\n");
  const auto bad_ns_forms = xa_std_parse_lisp("(type BadAlias i64)\n(type (BadGen v) (map str v))\n(type make-xa-bad i64)\n(def (bad-fn a) ((x a)) -> a x)\n");
  const auto bad_imp_forms = xa_std_parse_lisp("(def xa-imp-p (x . y) x)\n(def xa-imp-l (x) (let ((a 1) . b) a))\n(def xa-imp-b (x) 1 . 2)\n");
  const auto btr = xat_audit_tail_rec(xa_std_parse_lisp("(def (xa-bad-rec a) ((x a)) -> a (+ 1 (xa-bad-rec x)))\n"));
  const auto bns = xat_append_list(
    xat_check_ns_loop(xat_sc_names(bad_ns_forms), nullptr),
    xat_check_type_ns_loop(xat_collect_type_names_loop(bad_ns_forms, nullptr), nullptr)
  );
  const auto bvar = xat_sc_audit(xa_std_parse_lisp("(type xa-Env (map str i64))\n(def (xa-bad-var a) ((x a)) -> a (xa-Env y))\n"));
  const auto blet = xat_sc_audit(xa_std_parse_lisp("(def xa-bad-let () (let (((123 i64) 1)) 1))\n(def xa-empty-let () (let))\n(def xa-nob-let () (let ((a 1))))\n"));
  const auto btp = xat_static_audit(
    xa_std_parse_lisp("(type (xa-dup-tp a a) (pair a a))\n(def (xa-bad-tp t) ((x i64)) x)\n"),
    AlMap{}
  );
  const auto bimp = xat_sc_audit(bad_imp_forms);
  const auto bimp_tr = xat_audit_tail_rec(bad_imp_forms);
  const auto bdup = xat_find_dup_names_loop(
    xat_sc_names(xa_std_parse_lisp("(def (xa-dup a) ((x a)) -> a x)\n(def xa-dup (x) x)\n")),
    AlMap{},
    nullptr
  );
  const auto bdupts = xat_find_dup_names_loop(
    xat_collect_type_names_loop(
      xa_std_parse_lisp("(type xa-ts i64)\n(struct xa-ts (a i64))\n"),
      nullptr
    ),
    AlMap{},
    nullptr
  );
  const auto tool_scan = xat_scan_file_defuns("(def (xa-coll a) ((x a)) -> a x)\n", "t.aln", AlMap{});
  const auto [ok_err, _ar, ok_names, ok_tnames] = xat_sc_positive("positive", ok_src);
  const auto ok_dup = xat_find_dup_names_loop(ok_names, AlMap{}, nullptr);
  const auto ok_tdup = xat_find_dup_names_loop(ok_tnames, AlMap{}, nullptr);
  if (al_truthy(ok_err)) {
    return ok_err;
  } else if (!al_is_null(ok_dup)) {
    return al_cat("positive false dup: ", al_head(ok_dup));
  } else if (!al_is_null(ok_tdup)) {
    return al_cat("positive false type dup: ", al_head(ok_tdup));
  } else if (al_is_null(al_member("xa-bad-rec", btr))) {
    return "missed non-tail self-rec in generic def";
  } else if (al_truthy(xat_missing_any(bns, al_list("bad-fn", "badalias", "badgen", "make-xa-bad")))) {
    return "missed namespace violation on generic def or type alias";
  } else if (al_truthy(xat_missing_any(bvar, al_list("xa-bad-var:unknown:xa-env", "xa-bad-var:unbound:y")))) {
    return "missed unknown type-alias call or unbound runtime var";
  } else if (al_truthy(xat_missing_any(
    blet,
    al_list("xa-bad-let:bad_let", "xa-empty-let:bad_let", "xa-nob-let:bad_let")
  ))) {
    return "missed malformed/empty let binding";
  } else if (al_truthy(xat_missing_any(btp, al_list("type:bad_decl", "def:bad_hdr")))) {
    return "missed duplicate/reserved type parameter";
  } else if (al_truthy(xat_missing_any(
      bimp,
      al_list("xa-imp-p:bad_params", "xa-imp-l:bad_let", "xa-imp-b:bad_body")
    )) ||
    (!al_is_null(bimp_tr))) {
    return "improper list audit mismatch";
  } else if (al_is_null(al_member("xa-dup", bdup))) {
    return "missed duplicate def across generic/plain headers";
  } else if (al_is_null(al_member("xa-ts", bdupts))) {
    return "missed type vs struct name collision";
  } else if (al_is_null(al_has(tool_scan, "xa-coll"))) {
    return "missed generic def in tools collision scanner";
  } else {
    return nullptr;
  }
}

