// [Alien pure view (cpp) | 225 fns, 0 structs | 23 effectful]
// effects: sys-exec=1, io=4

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
template <typename A, typename B> inline auto al_fx_div(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(al_div(a, b)));
  } else { return al_div(a, b); }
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
template <typename T> inline double al_f64(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (std::is_arithmetic_v<D> && !std::is_same_v<D, bool>) return static_cast<double>(x);
  else if constexpr (std::is_same_v<D, AlVal>) return static_cast<double>(x);
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() ? al_f64(*x) : 0.0;
  else { (void)x; return 0.0; }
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
template <typename C, typename I> inline auto al_vec_ref(const C& c, const I& i) { return al_at(c, i); }
template <typename C, typename I, typename D> inline auto al_vec_get_or(const C& c, const I& idx, const D& d) {
  using DC = std::decay_t<C>;
  if constexpr (requires { c.size(); c[std::size_t{0}]; } && !std::is_same_v<DC, std::string>) {
    using E = typename DC::value_type;
    const int64_t n = static_cast<int64_t>(c.size()), raw = al_int(idx), k = raw < 0 ? raw + n : raw;
    return (k >= 0 && k < n) ? c[static_cast<std::size_t>(k)] : static_cast<E>(d);
  } else { (void)c; (void)idx; return AlVal(d); }
}
template <typename C> inline auto al_vec_from_list(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<D, std::string>) return xs;
  else { (void)xs; return std::vector<AlVal>{}; }
}
template <typename C> inline std::vector<int64_t> al_i64_vec_from_list(const C&) { return {}; }
template <typename C> inline std::vector<double> al_f64_vec_from_list(const C&) { return {}; }
template <typename C> inline std::vector<float> al_f32_vec_from_list(const C&) { return {}; }
template <typename C> inline std::vector<int32_t> al_i32_vec_from_list(const C&) { return {}; }
template <typename C> inline std::vector<uint8_t> al_u8_vec_from_list(const C&) { return {}; }
inline std::vector<int32_t> al_i32_vec_make(int64_t n, int64_t v) { return std::vector<int32_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<int32_t>(v)); }
inline std::vector<int64_t> al_i64_vec_make(int64_t n, int64_t v) { return std::vector<int64_t>(static_cast<std::size_t>(n > 0 ? n : 0), v); }
inline std::vector<float> al_f32_vec_make(int64_t n, double v) { return std::vector<float>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<float>(v)); }
inline std::vector<uint8_t> al_u8_vec_make(int64_t n, int64_t v) { return std::vector<uint8_t>(static_cast<std::size_t>(n > 0 ? n : 0), static_cast<uint8_t>(v)); }
template <typename C, typename I, typename V> inline C al_vec_set(C c, const I& idx, const V& v) {
  if constexpr (requires { c.size(); c[std::size_t{0}]; typename C::value_type; }) {
    using E = typename C::value_type;
    const int64_t k = al_int(idx);
    if (k >= 0 && k < static_cast<int64_t>(c.size())) {
      if constexpr (std::is_integral_v<E> && !std::is_same_v<E, bool>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_int(v));
      else if constexpr (std::is_floating_point_v<E>) c[static_cast<std::size_t>(k)] = static_cast<E>(al_f64(v));
      else c[static_cast<std::size_t>(k)] = static_cast<E>(v);
    }
  } else { (void)idx; (void)v; }
  return c;
}
template <typename C> inline int64_t al_u8_vec_find(const C& v, int64_t byte_val, int64_t start) {
  for (int64_t i = start < 0 ? 0 : start; i < static_cast<int64_t>(v.size()); ++i) {
    if (static_cast<int64_t>(v[static_cast<std::size_t>(i)]) == byte_val) return i;
  }
  return -1;
}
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
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
template <typename F> inline AlVal al_catch_return(F&& fn) { try { return fn(); } catch (const AlVal& v) { return v; } }
[[noreturn]] inline AlVal al_return_val(AlVal v) { throw v; }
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
inline int64_t al_bytes_find_byte(const std::string& s, int64_t start, int64_t b) {
  if (start < 0 || static_cast<std::size_t>(start) >= s.size()) return -1;
  const auto pos = s.find(static_cast<char>(b & 255), static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }

[[nodiscard]] AlVal xae_smv_decl_loop(auto forms, auto tbl);
[[nodiscard]] AlVal xae_smv_table_loop(auto forms, auto smap, auto tbl);
[[nodiscard]] AlVal xae_smv_table_form(auto f, auto smap, auto tbl);
[[nodiscard]] AlVal xae_smv_type_hdr(auto hdr);
[[nodiscard]] AlVal xae_smv_add_tps(auto tbl, auto tps);
[[nodiscard]] AlVal xae_smv_table_struct(auto f, auto hdr, auto smap, auto tbl);
[[nodiscard]] AlVal xae_smv_table_data(auto f, auto hdr, auto tbl);
[[nodiscard]] AlVal xae_smv_variants(auto vars, auto sub, auto tbl, auto acc);
[[nodiscard]] AlVal xae_smv_raw_ftypes(auto specs, auto sub, auto tbl, auto acc);
[[nodiscard]] AlVal xae_smv_put_vars(auto vs, auto tname, auto tbl);
[[nodiscard]] AlVal xae_smv_id_sub(auto tps, auto acc);
[[nodiscard]] AlVal xae_smv_expand_type(auto te, auto sub, auto tbl);
[[nodiscard]] AlVal xae_smv_ta(auto te, auto submap, auto vis, auto tbl, int64_t fuel);
[[nodiscard]] AlVal xae_smv_ta_list(auto xs, auto submap, auto vis, auto tbl, int64_t fuel);
[[nodiscard]] AlVal xae_smv_bind_sub(auto tps, auto vals, auto acc);
[[nodiscard]] AlVal xae_smv_dup_push_or(auto args, auto rem, auto seen, auto alts, int64_t brcnt);
[[nodiscard]] AlVal xae_smv_check_or_list(auto ors, auto allow_adt, auto tbl);
[[nodiscard]] AlVal xae_smv_check_or_alts(auto alts, auto ref, auto allow_adt, auto tbl);
[[nodiscard]] AlVal xae_smv_domains(auto raws, auto tps, auto targs);
[[nodiscard]] AlVal xae_smv_all_wild_p(auto row, auto tbl);
[[nodiscard]] AlVal xae_smv_expand_alts(auto row, int64_t c, auto alts, auto acc);
[[nodiscard]] AlVal xae_smv_col_nonwild_p(auto rows, int64_t c, auto tbl);
[[nodiscard]] AlVal xae_smv_pt_chk_list(auto xs, auto allow_adt, auto tbl);
[[nodiscard]] AlVal xae_smv_find_or_cont(auto val, auto ctx);
[[nodiscard]] AlVal xae_smv_plug_alts(auto alts, auto ctx, auto acc);
[[nodiscard]] AlVal xae_smv_plug(auto val, auto ctx);
[[nodiscard]] AlVal xae_smv_adt_pat_chk_list(auto pats, auto tbl);
[[nodiscard]] AlVal xae_smv_walk_list(auto xs, auto ctx);
[[nodiscard]] AlVal xae_smv_walk_cond(auto cls, auto ctx);
[[nodiscard]] AlVal xae_smv_walk_bodies(auto cls, auto ctx);
[[nodiscard]] AlVal xae_smv_walk_recv_bodies(auto pcls, auto ctx);
[[nodiscard]] AlVal xae_smv_walk_bnds(auto bnds, auto ctx);
[[nodiscard]] AlVal xae_smv_chk_bnds(auto bnds);
[[nodiscard]] AlVal xae_smv_walk_bnd_inits(auto bnds, auto ctx);
[[nodiscard]] AlVal xae_smv_walk_qq(auto e, int64_t depth, auto ctx);
[[nodiscard]] AlVal xae_smv_lambda_body(auto args);
[[nodiscard]] AlVal xae_smv_push_any(auto xs, auto stk);
[[nodiscard]] AlVal xae_smv_param_names(auto ps, auto acc);
[[nodiscard]] AlVal xae_smv_bnd_names(auto bnds, auto acc);
[[nodiscard]] AlVal xae_smv_cls_pat_syms(auto cls, auto acc);
[[nodiscard]] AlVal xae_smv_pat_syms(auto stk, auto acc);
[[nodiscard]] AlVal xae_smv_walk_param_preds(auto ps, auto ctx);
[[nodiscard]] std::string xae_top_head(auto f);
[[nodiscard]] AlVal xae_trait_entry_names(auto es, auto acc);
[[nodiscard]] std::tuple<AlVal, AlVal> xae_trait_topo_supers(auto sups, auto nmap, auto path, auto done, auto acc);
[[nodiscard]] AlVal xae_trait_topo(auto fs);
[[nodiscard]] bool xae_xat_chk_locals(auto stk);
[[nodiscard]] AlVal xae_trait_macro_hit_l(auto ms, std::string tlow, auto mset);
[[nodiscard]] AlVal xae_html_special_at(auto s, auto i, auto n);

/// Builds the struct/ADT table the compiler's xa-mac-collect-structs gives match expansion, from top-level forms only:
/// "s:<name>" -> struct field count, "v:<variant>" -> #(type nfields), "d:<type>" -> #(type variants tparams) with
/// variants #(name nfields field-types) in declaration order, " tp" -> every generic struct/data tparam, and for the
/// alias pass "n:<name>" -> struct/data tparam count, "t:<alias>" -> #(tparams target), " al" -> t when aliases exist.
[[nodiscard]] AlVal xae_smv_table(auto forms, auto smap) {
  return xae_smv_table_loop(
    forms,
    smap,
    xae_smv_decl_loop(forms, al_put(al_put(AlMap{}, " tp", AlMap{}), " smap", smap))
  );
}

/// Pass 1: records struct/data tparam counts and generic tparams, and top-level type aliases (xa-ta-collect-sd-loop,
/// xa-ta-collect-aliases); malformed declarations are skipped, their own validation reports them.
[[nodiscard]] AlVal xae_smv_decl_loop(auto forms, auto tbl) {
  if (al_is_pair(forms)) {
    const auto f = al_head(forms);
    const auto hn = [&]() -> AlVal {
      if (al_is_pair(f) &&
        al_is_sym(al_head(f)) &&
        al_is_pair(al_tail(f)) &&
        al_truthy(xae_proper_list_p(f))) {
        return al_string_downcase(al_str(al_head(f)));
      } else {
        return "";
      }
    }();
    const auto hdr = al_if(al_equal(hn, ""), [&]() { return nullptr; }, [&]() { return xae_smv_type_hdr(al_head(al_tail(f))); });
    return xae_smv_decl_loop(
      al_tail(forms),
      [&]() -> AlVal {
        if (al_is_null(hdr)) {
          return tbl;
        } else if (al_equal(hn, "struct") ||
          al_equal(hn, "defstruct") ||
          al_equal(hn, "data") ||
          al_equal(hn, "newtype")) {
          return xae_smv_add_tps(
            al_put(tbl, al_cat("n:", al_head(hdr)), xae_proper_list_len_loop(al_tail(hdr), int64_t{0})),
            al_tail(hdr)
          );
        } else if (al_equal(hn, "type") && (xae_proper_list_len_loop(f, int64_t{0}) == int64_t{3})) {
          return al_put(al_put(tbl, al_cat("t:", al_head(hdr)), std::vector<AlVal>{al_tail(hdr), al_nth(int64_t{2}, f)}), " al", true);
        } else {
          return tbl;
        }
      }()
    );
  } else {
    return tbl;
  }
}

/// Pass 2: folds xae-smv-table-form over the top-level forms.
[[nodiscard]] AlVal xae_smv_table_loop(auto forms, auto smap, auto tbl) {
  if (al_is_pair(forms)) {
    return xae_smv_table_loop(al_tail(forms), smap, xae_smv_table_form(al_head(forms), smap, tbl));
  } else {
    return tbl;
  }
}

/// Adds one top-level struct or data declaration; a malformed one is skipped (its own validation reports it) and the
/// first declaration of a name wins.
[[nodiscard]] AlVal xae_smv_table_form(auto f, auto smap, auto tbl) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_is_pair(al_tail(f)) &&
    al_truthy(xae_proper_list_p(f))) {
    const auto hn = al_string_downcase(al_str(al_head(f)));
    const auto hdr = xae_smv_type_hdr(al_head(al_tail(f)));
    if (al_is_null(hdr)) {
      return tbl;
    } else if (al_equal(hn, "struct") || al_equal(hn, "defstruct")) {
      return xae_smv_table_struct(f, hdr, smap, tbl);
    } else if (al_equal(hn, "data")) {
      return xae_smv_table_data(f, hdr, tbl);
    } else {
      return tbl;
    }
  } else {
    return tbl;
  }
}

/// Leniently parses a struct/data/alias header into (lowercase-name . lowercase-tparams), or nil when malformed.
[[nodiscard]] AlVal xae_smv_type_hdr(auto hdr) {
  if (al_is_sym(hdr) && (!al_is_null(hdr))) {
    return al_cons(al_string_downcase(al_str(hdr)), nullptr);
  } else if (al_is_pair(hdr) &&
    al_is_sym(al_head(hdr)) &&
    (!al_is_null(al_head(hdr))) &&
    al_is_pair(al_tail(hdr)) &&
    al_truthy(xae_proper_list_p(hdr))) {
    return al_cons(al_string_downcase(al_str(al_head(hdr))), al_reverse(xae_collect_sym_strs(al_tail(hdr), nullptr)));
  } else {
    return nullptr;
  }
}

/// Records every generic type parameter name in the table's " tp" set (the compiler's __all_tparams).
[[nodiscard]] AlVal xae_smv_add_tps(auto tbl, auto tps) {
  if (al_is_null(tps)) {
    return tbl;
  } else {
    return al_put(tbl, " tp", xae_tparam_set(tps, al_get(tbl, " tp")));
  }
}

/// Registers a struct's field count, using the evaluator's struct field-list reading (one `(f T)` spec vs a field list).
[[nodiscard]] AlVal xae_smv_table_struct(auto f, auto hdr, auto smap, auto tbl) {
  const auto key = al_cat("s:", al_head(hdr));
  const auto fields = xae_defstruct_raw_fields(
    al_tail(al_tail(f)),
    xae_tparam_set(al_tail(hdr), AlMap{}),
    smap
  );
  const auto nf = xae_proper_list_len_loop(fields, int64_t{0});
  if (al_has(tbl, key) || (nf < int64_t{0})) {
    return tbl;
  } else {
    return al_put(tbl, key, nf);
  }
}

/// Registers an ADT with its variants (field counts and alias-expanded field types); a declaration with a malformed
/// variant or field spec is skipped.
[[nodiscard]] AlVal xae_smv_table_data(auto f, auto hdr, auto tbl) {
  const auto tname = al_head(hdr);
  const auto vs = [&]() -> AlVal {
    if (al_has(tbl, al_cat("d:", tname))) {
      return al_sym("bad");
    } else {
      return xae_smv_variants(
        al_tail(al_tail(f)),
        xae_smv_id_sub(al_tail(hdr), AlMap{}),
        tbl,
        nullptr
      );
    }
  }();
  if (al_eq(vs, al_sym("bad"))) {
    return tbl;
  } else {
    return xae_smv_put_vars(
      vs,
      tname,
      al_put(tbl, al_cat("d:", tname), std::vector<AlVal>{tname, vs, al_tail(hdr)})
    );
  }
}

/// Parses the variant specs of a data declaration into #(name nfields field-types), or the symbol `bad`.
[[nodiscard]] AlVal xae_smv_variants(auto vars, auto sub, auto tbl, auto acc) {
  if (al_is_null(vars)) {
    return al_reverse(acc);
  } else if (!al_is_pair(vars)) {
    return al_sym("bad");
  } else {
    const auto v = al_head(vars);
    if (al_is_sym(v) && (!al_is_null(v))) {
      return xae_smv_variants(
        al_tail(vars),
        sub,
        tbl,
        al_cons(std::vector<AlVal>{al_string_downcase(al_str(v)), int64_t{0}, nullptr}, acc)
      );
    } else if (al_is_pair(v) &&
      al_is_sym(al_head(v)) &&
      (!al_is_null(al_head(v))) &&
      al_truthy(xae_proper_list_p(v))) {
      const auto raws = xae_smv_raw_ftypes(al_tail(v), sub, tbl, nullptr);
      if (al_eq(raws, al_sym("bad"))) {
        return al_sym("bad");
      } else {
        return xae_smv_variants(
          al_tail(vars),
          sub,
          tbl,
          al_cons(std::vector<AlVal>{
            al_string_downcase(al_str(al_head(v))),
            xae_proper_list_len_loop(raws, int64_t{0}),
            raws,
          }, acc)
        );
      }
    } else {
      return al_sym("bad");
    }
  }
}

/// True when bare variant field symbol `sp` auto-promotes to a typed field (0-arity declared type, in-scope value
/// generic parameter, or nullary builtin value type), matching `xae-rewrite-fields-type-promote` and the AOT compiler.
[[nodiscard]] bool xae_smv_bare_prom_p(auto sp, auto sub, auto tbl) {
  if (al_is_null(sp) || al_eq(sp, true)) {
    return false;
  } else {
    const auto low = al_string_downcase(al_str(sp));
    const auto nar = al_get(tbl, al_cat("n:", low));
    const auto tal = al_get(tbl, al_cat("t:", low));
    const auto sar = xae_lookup_tdecl_arity(low, al_get(tbl, " smap"));
    if (!al_is_null(nar)) {
      return (nar == int64_t{0});
    } else if (!al_is_null(tal)) {
      return al_is_null(al_at_c<0>(tal));
    } else if (!al_is_null(sar)) {
      return (sar == int64_t{0});
    } else if (al_has(sub, low) && (al_len(low) > int64_t{0}) && (!(al_at_c<0>(low) == int64_t{33}))) {
      return true;
    } else {
      return al_truthy(xae_promotable_builtin_p(sp));
    }
  }
}

/// Field types of a variant's field specs (0 for an untyped field, as xa-mac-struct-rawftypes) after bare-symbol
/// auto-promotion and the compiler's alias pass, or `bad` for a malformed spec.
[[nodiscard]] AlVal xae_smv_raw_ftypes(auto specs, auto sub, auto tbl, auto acc) {
  if (al_is_null(specs)) {
    return al_reverse(acc);
  } else {
    const auto sp = al_head(specs);
    if (al_is_sym(sp) && (!al_is_null(sp))) {
      return xae_smv_raw_ftypes(
        al_tail(specs),
        sub,
        tbl,
        al_cons(al_if(xae_smv_bare_prom_p(sp, sub, tbl), [&]() { return xae_smv_expand_type(sp, sub, tbl); }, [&]() { return int64_t{0}; }), acc)
      );
    } else if (al_is_pair(sp) &&
      al_is_sym(al_head(sp)) &&
      al_is_pair(al_tail(sp)) &&
      al_is_null(al_tail(al_tail(sp)))) {
      return xae_smv_raw_ftypes(
        al_tail(specs),
        sub,
        tbl,
        al_cons(xae_smv_expand_type(al_head(al_tail(sp)), sub, tbl), acc)
      );
    } else {
      return al_sym("bad");
    }
  }
}

/// Registers each variant name of an ADT as "v:<name>" -> #(type nfields), keeping the first owner of a name.
[[nodiscard]] AlVal xae_smv_put_vars(auto vs, auto tname, auto tbl) {
  if (al_is_null(vs)) {
    return tbl;
  } else {
    const auto key = al_cat("v:", al_at_c<0>(al_head(vs)));
    return xae_smv_put_vars(
      al_tail(vs),
      tname,
      al_if(al_has(tbl, key), [&]() { return tbl; }, [&]() { return al_put(tbl, key, std::vector<AlVal>{tname, al_at_c<1>(al_head(vs))}); })
    );
  }
}

/// Identity substitution of enclosing type parameters, which shadow aliases (xa-ta-tpset-submap).
[[nodiscard]] AlVal xae_smv_id_sub(auto tps, auto acc) {
  if (al_is_pair(tps)) {
    return xae_smv_id_sub(al_tail(tps), al_put(acc, al_head(tps), al_sym(al_head(tps))));
  } else {
    return acc;
  }
}

/// Applies the compiler's alias pass to a declared type when the program has aliases (it skips the pass otherwise).
[[nodiscard]] AlVal xae_smv_expand_type(auto te, auto sub, auto tbl) {
  if (al_truthy(al_get(tbl, " al"))) {
    return xae_smv_ta(te, sub, AlMap{}, tbl, int64_t{64});
  } else {
    return te;
  }
}

/// Mirrors the compiler's type-alias expansion (xa-ta-exp-eval), which rewrites declared types before match expansion:
/// aliases are substituted (`submap` binds shadowing type parameters and alias parameters) and, inside an alias body, a
/// bare non-generic struct/data name becomes `(struct Name)`, an opaque domain for exhaustiveness. Expansion errors
/// (arity, cycles) keep the type as written; the evaluator's alias validation reports them.
[[nodiscard]] AlVal xae_smv_ta(auto te, auto submap, auto vis, auto tbl, int64_t fuel) {
  if (fuel <= int64_t{0}) {
    return te;
  } else if (al_is_sym(te) && (!al_is_null(te))) {
    const auto low = al_string_downcase(al_str(te));
    const auto ent = al_get(tbl, al_cat("t:", low));
    if (al_has(submap, low)) {
      return al_get(submap, low);
    } else if (al_is_null(ent)) {
      if ((al_len(vis) > int64_t{0}) && al_equal(al_get(tbl, al_cat("n:", low)), int64_t{0})) {
        return al_list(al_sym("struct"), te);
      } else {
        return te;
      }
    } else if ((!al_is_null(al_at_c<0>(ent))) || al_has(vis, low)) {
      return te;
    } else {
      return xae_smv_ta(
        al_at_c<1>(ent),
        AlMap{},
        al_put(vis, low, true),
        tbl,
        al_fx_sub(fuel, int64_t{1})
      );
    }
  } else if (al_is_pair(te) &&
    al_is_sym(al_head(te)) &&
    (!al_is_null(al_head(te))) &&
    al_truthy(xae_proper_list_p(te))) {
    const auto hs = al_string_downcase(al_str(al_head(te)));
    const auto ent = al_get(tbl, al_cat("t:", hs));
    if (al_equal(hs, "struct") || al_equal(hs, "fn")) {
      return te;
    } else if (al_is_null(ent)) {
      if (al_is_null(al_tail(te))) {
        return te;
      } else {
        return al_cons(al_head(te), xae_smv_ta_list(al_tail(te), submap, vis, tbl, fuel));
      }
    } else if (al_has(vis, hs) ||
      (!(xae_proper_list_len_loop(al_at_c<0>(ent), int64_t{0}) == xae_proper_list_len_loop(al_tail(te), int64_t{0})))) {
      return te;
    } else {
      return xae_smv_ta(
        al_at_c<1>(ent),
        xae_smv_bind_sub(
          al_at_c<0>(ent),
          xae_smv_ta_list(al_tail(te), submap, vis, tbl, fuel),
          AlMap{}
        ),
        al_put(vis, hs, true),
        tbl,
        al_fx_sub(fuel, int64_t{1})
      );
    }
  } else {
    return te;
  }
}

/// Expands each type of a list (alias arguments or constructor arguments) under the current substitution.
[[nodiscard]] AlVal xae_smv_ta_list(auto xs, auto submap, auto vis, auto tbl, int64_t fuel) {
  if (al_is_pair(xs)) {
    return al_cons(xae_smv_ta(al_head(xs), submap, vis, tbl, fuel), xae_smv_ta_list(al_tail(xs), submap, vis, tbl, fuel));
  } else {
    return nullptr;
  }
}

/// Binds alias parameters to their expanded argument types (xa-ta-bind-submap).
[[nodiscard]] AlVal xae_smv_bind_sub(auto tps, auto vals, auto acc) {
  if (al_is_pair(tps) && al_is_pair(vals)) {
    return xae_smv_bind_sub(al_tail(tps), al_tail(vals), al_put(acc, al_head(tps), al_head(vals)));
  } else {
    return acc;
  }
}

/// Variant record #(type nfields) of a lowercase name, or nil.
[[nodiscard]] AlVal xae_smv_var(auto tbl, std::string nm) {
  return al_get(tbl, al_cat("v:", nm));
}

/// Mirrors xa-mac-pat-var-sym-p: a symbol other than `_`, `nil` and `t` binds a variable unless, in an ADT match, it
/// names a variant.
[[nodiscard]] bool xae_smv_pvar_p(auto p, auto allow_adt, auto tbl) {
  return (al_is_sym(p) &&
    al_truthy([&]() -> AlVal {
      const auto nm = al_string_downcase(al_str(p));
      return ((!(al_equal(nm, "_"))) &&
        (!(al_equal(nm, "nil"))) &&
        (!(al_equal(nm, "t"))) &&
        ((!al_truthy(allow_adt)) || al_is_null(xae_smv_var(tbl, nm))));
    }()));
}

/// Mirrors xa-mac-pat-dup-loop: no pattern binds a variable twice along any `or` path, within the compiler's limits
/// (65536 steps, 512 `or` patterns, 64 queued alternatives).
[[nodiscard]] AlVal xae_smv_dup_loop(auto stk, auto seen, auto alts, auto allow_adt, auto tbl, int64_t brcnt, int64_t orsteps, int64_t steps) {
  if (steps > int64_t{65536}) {
    return xae_raise("Match pattern complexity limit exceeded");
  } else {
    const auto nsteps = al_fx_add(steps, int64_t{1});
    if (al_is_null(stk)) {
      if (al_is_null(alts)) {
        return true;
      } else {
        return xae_smv_dup_loop(
          al_head(al_head(alts)),
          al_tail(al_head(alts)),
          al_tail(alts),
          allow_adt,
          tbl,
          brcnt,
          orsteps,
          nsteps
        );
      }
    } else if (xae_smv_pvar_p(al_head(stk), allow_adt, tbl)) {
      const auto low = al_string_downcase(al_str(al_head(stk)));
      if (al_has(seen, low)) {
        return xae_raise(al_cat("Match error: duplicate pattern variable ", al_str(al_head(stk))));
      } else {
        return xae_smv_dup_loop(
          al_tail(stk),
          al_put(seen, low, true),
          alts,
          allow_adt,
          tbl,
          brcnt,
          orsteps,
          nsteps
        );
      }
    } else if ((!al_is_pair(al_head(stk))) || (!al_is_sym(al_head(al_head(stk))))) {
      return xae_smv_dup_loop(al_tail(stk), seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps);
    } else {
      const auto p = al_head(stk);
      const auto rem = al_tail(stk);
      const auto hn = al_string_downcase(al_str(al_head(p)));
      if (!al_truthy(xae_proper_list_p(al_tail(p)))) {
        return xae_raise((al_equal(hn, "or") ? "match: invalid or pattern" : "match: invalid pattern list"));
      } else if (al_equal(hn, "quote")) {
        if (al_is_pair(al_tail(p)) && al_is_null(al_tail(al_tail(p)))) {
          return xae_smv_dup_loop(rem, seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps);
        } else {
          return xae_raise("Match error: quote pattern expects 1 argument");
        }
      } else if (al_equal(hn, "__xa_vec_lit")) {
        return xae_smv_dup_loop(rem, seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps);
      } else if (al_equal(hn, ":")) {
        const auto sub = al_if(al_is_pair(al_tail(p)), [&]() { return al_cons(al_head(al_tail(p)), rem); }, [&]() { return rem; });
        return xae_smv_dup_loop(sub, seen, alts, allow_adt, tbl, brcnt, orsteps, nsteps);
      } else if (al_equal(hn, "record")) {
        const auto it = xae_t18_rec_extract_items(al_tail(p), nullptr, nullptr);
        const auto ns = xae_t18_smv_add_binders_dup(al_head(it), seen);
        return xae_smv_dup_loop(
          xae_rev_onto(al_tail(it), rem),
          ns,
          alts,
          allow_adt,
          tbl,
          brcnt,
          orsteps,
          nsteps
        );
      } else if (al_equal(hn, "or")) {
        const auto nos = al_fx_add(orsteps, int64_t{1});
        if (nos > int64_t{512}) {
          return xae_raise("Match error: pattern or-expansion limit exceeded");
        } else if (al_is_null(al_tail(p))) {
          return xae_smv_dup_loop(rem, seen, alts, allow_adt, tbl, brcnt, nos, nsteps);
        } else {
          const auto pr = xae_smv_dup_push_or(al_tail(al_tail(p)), rem, seen, alts, brcnt);
          return xae_smv_dup_loop(
            al_cons(al_head(al_tail(p)), rem),
            seen,
            al_head(pr),
            allow_adt,
            tbl,
            al_tail(pr),
            nos,
            nsteps
          );
        }
      } else {
        return xae_smv_dup_loop(
          xae_rev_onto(al_tail(p), rem),
          seen,
          alts,
          allow_adt,
          tbl,
          brcnt,
          orsteps,
          nsteps
        );
      }
    }
  }
}

/// Mirrors xa-mac-pat-dup-push-or: queues the other `or` alternatives with the current binder set (64-branch cap).
[[nodiscard]] AlVal xae_smv_dup_push_or(auto args, auto rem, auto seen, auto alts, int64_t brcnt) {
  if (al_is_pair(args)) {
    const auto nb = al_fx_add(brcnt, int64_t{1});
    if (nb > int64_t{64}) {
      return xae_raise("Match error: pattern or-expansion limit exceeded");
    } else {
      return xae_smv_dup_push_or(
        al_tail(args),
        rem,
        seen,
        al_cons(al_cons(al_cons(al_head(args), rem), seen), alts),
        nb
      );
    }
  } else {
    return al_cons(alts, brcnt);
  }
}

/// Mirrors xa-mac-pat-flat-vars-loop: the set of variables a pattern binds (the first alternative of each `or`).
[[nodiscard]] AlVal xae_smv_flat_vars(auto stk, auto allow_adt, auto tbl, auto vset) {
  if (al_is_null(stk)) {
    return vset;
  } else if (xae_smv_pvar_p(al_head(stk), allow_adt, tbl)) {
    return xae_smv_flat_vars(
      al_tail(stk),
      allow_adt,
      tbl,
      al_put(vset, al_string_downcase(al_str(al_head(stk))), true)
    );
  } else if ((!al_is_pair(al_head(stk))) || (!al_is_sym(al_head(al_head(stk))))) {
    return xae_smv_flat_vars(al_tail(stk), allow_adt, tbl, vset);
  } else {
    const auto p = al_head(stk);
    const auto hn = al_string_downcase(al_str(al_head(p)));
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return xae_smv_flat_vars(al_tail(stk), allow_adt, tbl, vset);
    } else if (al_equal(hn, ":")) {
      return xae_smv_flat_vars(
        al_if(al_is_pair(al_tail(p)), [&]() { return al_cons(al_head(al_tail(p)), al_tail(stk)); }, [&]() { return al_tail(stk); }),
        allow_adt,
        tbl,
        vset
      );
    } else if (al_equal(hn, "record")) {
      const auto it = xae_t18_rec_extract_items(al_tail(p), nullptr, nullptr);
      return xae_smv_flat_vars(
        xae_rev_onto(al_tail(it), al_tail(stk)),
        allow_adt,
        tbl,
        xae_t18_add_binders_set(al_head(it), vset)
      );
    } else if (al_equal(hn, "or")) {
      return xae_smv_flat_vars(
        al_if(al_is_pair(al_tail(p)), [&]() { return al_cons(al_head(al_tail(p)), al_tail(stk)); }, [&]() { return al_tail(stk); }),
        allow_adt,
        tbl,
        vset
      );
    } else {
      return xae_smv_flat_vars(xae_rev_onto(al_tail(p), al_tail(stk)), allow_adt, tbl, vset);
    }
  }
}

/// Mirrors xa-mac-collect-ors-loop: the alternative lists of every `or` subpattern, nested ones included.
[[nodiscard]] AlVal xae_smv_collect_ors(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if ((!al_is_pair(al_head(stk))) || (!al_is_sym(al_head(al_head(stk))))) {
    return xae_smv_collect_ors(al_tail(stk), acc);
  } else {
    const auto p = al_head(stk);
    const auto hn = al_string_downcase(al_str(al_head(p)));
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return xae_smv_collect_ors(al_tail(stk), acc);
    } else if (al_equal(hn, ":")) {
      return xae_smv_collect_ors(
        al_if(al_is_pair(al_tail(p)), [&]() { return al_cons(al_head(al_tail(p)), al_tail(stk)); }, [&]() { return al_tail(stk); }),
        acc
      );
    } else if (al_equal(hn, "record")) {
      const auto it = xae_t18_rec_extract_items(al_tail(p), nullptr, nullptr);
      return xae_smv_collect_ors(xae_rev_onto(al_tail(it), al_tail(stk)), acc);
    } else {
      return xae_smv_collect_ors(
        xae_rev_onto(al_tail(p), al_tail(stk)),
        al_if(al_equal(hn, "or"), [&]() { return al_cons(al_tail(p), acc); }, [&]() { return acc; })
      );
    }
  }
}

/// Mirrors xa-mac-check-or-vars-pat: every `or` subpattern is a non-empty proper list whose alternatives all bind the
/// variables of its first alternative.
[[nodiscard]] AlVal xae_smv_check_or_vars(auto pat, auto allow_adt, auto tbl) {
  return xae_smv_check_or_list(xae_smv_collect_ors(al_list(pat), nullptr), allow_adt, tbl);
}

/// Checks each collected `or` alternative list in turn (xa-mac-check-one-or).
[[nodiscard]] AlVal xae_smv_check_or_list(auto ors, auto allow_adt, auto tbl) {
  if (al_is_null(ors)) {
    return true;
  } else if (al_is_null(al_head(ors)) || (!al_truthy(xae_proper_list_p(al_head(ors))))) {
    return xae_raise("Match error: invalid or-pattern");
  } else {
    const auto alts = al_head(ors);
    const auto ref = xae_smv_flat_vars(al_list(al_head(alts)), allow_adt, tbl, AlMap{});
    [[maybe_unused]] const auto _ok = xae_smv_check_or_alts(al_tail(alts), ref, allow_adt, tbl);
    return xae_smv_check_or_list(al_tail(ors), allow_adt, tbl);
  }
}

/// Rejects an `or` alternative whose binder set differs from the first alternative's (xa-mac-check-or-alts-loop).
[[nodiscard]] AlVal xae_smv_check_or_alts(auto alts, auto ref, auto allow_adt, auto tbl) {
  if (al_is_null(alts)) {
    return true;
  } else if (al_truthy([&]() -> AlVal {
    const auto vs = xae_smv_flat_vars(al_list(al_head(alts)), allow_adt, tbl, AlMap{});
    return al_and(
      (al_len(vs) == al_len(ref)),
      [&]() -> AlVal {
        return xae_var_keys_in_p(al_map_keys(vs), ref);
      }
    );
  }())) {
    return xae_smv_check_or_alts(al_tail(alts), ref, allow_adt, tbl);
  } else {
    return xae_raise("Match error: or-pattern alternatives must bind identical variables");
  }
}

/// Mirrors xa-mac-split-all-clauses: #(pat hasg guard body) per clause, with a bare top-level `else` read as `_`.
[[nodiscard]] AlVal xae_smv_split_all(auto cls, auto acc) {
  if (al_is_pair(cls)) {
    const auto sc = xae_split_match_clause(al_head(cls));
    return xae_smv_split_all(
      al_tail(cls),
      al_cons(std::vector<AlVal>{
        xae_norm_top_pat(al_at_c<0>(sc), nullptr),
        al_at_c<1>(sc),
        al_at_c<2>(sc),
        al_at_c<3>(sc),
      }, acc)
    );
  } else {
    return al_reverse(acc);
  }
}

/// Mirrors xa-mac-check-clause-dups: binder uniqueness then `or` consistency for every split clause, in order.
[[nodiscard]] AlVal xae_smv_check_dups(auto scls, auto allow_adt, auto tbl) {
  if (al_is_null(scls)) {
    return true;
  } else {
    const auto pat = al_at_c<0>(al_head(scls));
    [[maybe_unused]] const auto _d = xae_smv_dup_loop(
      al_list(pat),
      AlMap{},
      nullptr,
      allow_adt,
      tbl,
      int64_t{1},
      int64_t{0},
      int64_t{0}
    );
    [[maybe_unused]] const auto _o = xae_smv_check_or_vars(pat, allow_adt, tbl);
    return xae_smv_check_dups(al_tail(scls), allow_adt, tbl);
  }
}

/// Mirrors xa-mac-adt-detect-pat: the data record of the first variant a top-level pattern (or a top-level `or`
/// alternative) names, or nil.
[[nodiscard]] AlVal xae_smv_detect_pat(auto stk, auto tbl) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk)) && al_is_sym(al_head(al_head(stk)))) {
    const auto pat = al_head(stk);
    const auto hn = al_string_downcase(al_str(al_head(pat)));
    if (al_equal(hn, "or")) {
      return xae_smv_detect_pat(
        al_append(al_if(al_truthy(xae_proper_list_p(al_tail(pat))), [&]() { return al_tail(pat); }, [&]() { return nullptr; }), al_tail(stk)),
        tbl
      );
    } else {
      const auto v = xae_smv_var(tbl, hn);
      if (al_is_null(v)) {
        return xae_smv_detect_pat(al_tail(stk), tbl);
      } else {
        return al_get(tbl, al_cat("d:", al_at_c<0>(v)));
      }
    }
  } else if (al_is_sym(al_head(stk))) {
    const auto sn = al_string_downcase(al_str(al_head(stk)));
    if (al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t") || al_equal(sn, "nil")) {
      return xae_smv_detect_pat(al_tail(stk), tbl);
    } else {
      const auto v = xae_smv_var(tbl, sn);
      if (al_is_null(v)) {
        return xae_smv_detect_pat(al_tail(stk), tbl);
      } else {
        return al_get(tbl, al_cat("d:", al_at_c<0>(v)));
      }
    }
  } else {
    return xae_smv_detect_pat(al_tail(stk), tbl);
  }
}

/// Mirrors xa-mac-adt-detect: the data record of the first clause whose top-level pattern names a variant.
[[nodiscard]] AlVal xae_smv_detect(auto cls, auto tbl) {
  if (al_is_pair(cls)) {
    const auto hit = al_if(al_is_pair(al_head(cls)), [&]() { return xae_smv_detect_pat(al_list(al_head(al_head(cls))), tbl); }, [&]() { return nullptr; });
    if (al_is_null(hit)) {
      return xae_smv_detect(al_tail(cls), tbl);
    } else {
      return hit;
    }
  } else {
    return nullptr;
  }
}

/// Mirrors xa-mac-has-any-adt-pat: does a variant name appear at any depth of a pattern (outside quoted data)?
[[nodiscard]] AlVal xae_smv_any_adt_pat(auto stk, auto tbl) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if (al_is_pair(al_head(stk)) && al_is_sym(al_head(al_head(stk)))) {
    const auto pat = al_head(stk);
    const auto hn = al_string_downcase(al_str(al_head(pat)));
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return xae_smv_any_adt_pat(al_tail(stk), tbl);
    } else if (al_equal(hn, ":")) {
      return xae_smv_any_adt_pat(
        al_if(al_is_pair(al_tail(pat)), [&]() { return al_cons(al_head(al_tail(pat)), al_tail(stk)); }, [&]() { return al_tail(stk); }),
        tbl
      );
    } else if (al_equal(hn, "record")) {
      const auto it = xae_t18_rec_extract_items(al_tail(pat), nullptr, nullptr);
      return xae_smv_any_adt_pat(al_append(al_tail(it), al_tail(stk)), tbl);
    } else if (!(al_is_null(xae_smv_var(tbl, hn)))) {
      return true;
    } else {
      return xae_smv_any_adt_pat(
        al_append(al_if(al_truthy(xae_proper_list_p(al_tail(pat))), [&]() { return al_tail(pat); }, [&]() { return nullptr; }), al_tail(stk)),
        tbl
      );
    }
  } else if (al_is_sym(al_head(stk))) {
    const auto sn = al_string_downcase(al_str(al_head(stk)));
    if (al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t") || al_equal(sn, "nil")) {
      return xae_smv_any_adt_pat(al_tail(stk), tbl);
    } else if (!(al_is_null(xae_smv_var(tbl, sn)))) {
      return true;
    } else {
      return xae_smv_any_adt_pat(al_tail(stk), tbl);
    }
  } else {
    return xae_smv_any_adt_pat(al_tail(stk), tbl);
  }
}

/// Mirrors xa-mac-has-any-adt-p over raw match clauses.
[[nodiscard]] AlVal xae_smv_any_adt(auto cls, auto tbl) {
  if (!al_is_pair(cls)) {
    return nullptr;
  } else if (al_is_pair(al_head(cls)) &&
    al_truthy(xae_smv_any_adt_pat(al_list(al_head(al_head(cls))), tbl))) {
    return true;
  } else {
    return xae_smv_any_adt(al_tail(cls), tbl);
  }
}

/// Mirrors xa-mac-adt-simple-fields-p: every field pattern is a plain variable or `_` (no literal or variant).
[[nodiscard]] AlVal xae_smv_simple_fields_p(auto pats, auto tbl) {
  if (!al_is_pair(pats)) {
    return true;
  } else if (al_is_sym(al_head(pats))) {
    const auto nm = al_string_downcase(al_str(al_head(pats)));
    if (al_equal(nm, "nil") || al_equal(nm, "t") || (!(al_is_null(xae_smv_var(tbl, nm))))) {
      return nullptr;
    } else {
      return xae_smv_simple_fields_p(al_tail(pats), tbl);
    }
  } else {
    return nullptr;
  }
}

/// Structural membership (`equal`) of a pattern among earlier unguarded arm patterns (xa-mac-adt-pat-in-list-p).
[[nodiscard]] AlVal xae_smv_member_p(auto p, auto ps) {
  if (al_is_null(ps)) {
    return nullptr;
  } else if (al_equal(p, al_head(ps))) {
    return true;
  } else {
    return xae_smv_member_p(p, al_tail(ps));
  }
}

/// Field-count check shared by ADT arm validation: raises the compiler's "expects N fields" message on a mismatch.
[[nodiscard]] AlVal xae_smv_chk_arity(std::string hn, auto v, int64_t got) {
  if (got == al_at_c<1>(v)) {
    return true;
  } else {
    return xae_raise(al_cat("Match error: variant ", hn, " expects ", al_str(al_at_c<1>(v)), " fields, got ", al_str(got)));
  }
}

/// Mirrors xa-mac-adt-or-check2: validates the alternatives of a top-level ADT `or` arm (variant membership, field
/// counts, duplicates against earlier arms) and returns #(seen seenpats owild).
[[nodiscard]] AlVal xae_smv_or_check(auto stk, auto tname, auto tbl, auto hasg, auto preseen, auto seen, auto seenpats, auto owild) {
  if (al_is_null(stk)) {
    return std::vector<AlVal>{seen, seenpats, owild};
  } else {
    const auto p = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_null(p) || (al_is_sym(p) && al_equal(al_string_downcase(al_str(p)), "nil"))) {
      return xae_raise("Match error: invalid nil pattern in data match");
    } else if (al_is_pair(p) && al_is_sym(al_head(p))) {
      const auto hn = al_string_downcase(al_str(al_head(p)));
      const auto fargs = al_tail(p);
      if (!al_truthy(xae_proper_list_p(fargs))) {
        return xae_raise("Match error: invalid pattern list in data match");
      } else if (al_equal(hn, "or")) {
        if (al_is_null(fargs)) {
          return xae_raise("Match error: empty or-pattern in data match");
        } else {
          return xae_smv_or_check(
            al_append(fargs, rem),
            tname,
            tbl,
            hasg,
            preseen,
            seen,
            seenpats,
            owild
          );
        }
      } else {
        const auto v = xae_smv_var(tbl, hn);
        if (al_is_null(v)) {
          return xae_raise(al_cat("Match error: unknown variant ", hn));
        } else if (!(al_equal(al_at_c<0>(v), tname))) {
          return xae_raise(al_cat("Match error: variant ", hn, " does not belong to data type ", tname));
        } else if (!(al_truthy(xae_smv_chk_arity(hn, v, xae_proper_list_len_loop(fargs, int64_t{0}))))) {
          return nullptr;
        } else if (al_has(preseen, hn)) {
          return xae_raise(al_cat("Match error: duplicate pattern for variant ", hn));
        } else if ((!al_truthy(hasg)) && al_truthy(xae_smv_member_p(p, seenpats))) {
          return xae_raise(al_cat("Match error: duplicate pattern for variant ", hn));
        } else {
          return xae_smv_or_check(
            rem,
            tname,
            tbl,
            hasg,
            preseen,
            al_if(((!al_truthy(hasg)) && al_truthy(xae_smv_simple_fields_p(fargs, tbl))), [&]() { return al_put(seen, hn, true); }, [&]() { return seen; }),
            al_if(al_truthy(hasg), [&]() { return seenpats; }, [&]() { return al_cons(p, seenpats); }),
            owild
          );
        }
      }
    } else if (al_is_sym(p)) {
      const auto sn = al_string_downcase(al_str(p));
      const auto v = al_if(al_equal(sn, "t"), [&]() { return nullptr; }, [&]() { return xae_smv_var(tbl, sn); });
      if (al_equal(sn, "t")) {
        return xae_smv_or_check(rem, tname, tbl, hasg, preseen, seen, seenpats, owild);
      } else if (al_is_null(v)) {
        return xae_smv_or_check(rem, tname, tbl, hasg, preseen, seen, seenpats, true);
      } else if (!(al_equal(al_at_c<0>(v), tname))) {
        return xae_raise(al_cat("Match error: variant ", sn, " does not belong to data type ", tname));
      } else if (!(al_at_c<1>(v) == int64_t{0})) {
        return xae_raise(al_cat("Match error: variant ", sn, " expects ", al_str(al_at_c<1>(v)), " fields, got 0"));
      } else if (al_has(preseen, sn)) {
        return xae_raise(al_cat("Match error: duplicate pattern for variant ", sn));
      } else if ((!al_truthy(hasg)) && al_truthy(xae_smv_member_p(p, seenpats))) {
        return xae_raise(al_cat("Match error: duplicate pattern for variant ", sn));
      } else {
        return xae_smv_or_check(
          rem,
          tname,
          tbl,
          hasg,
          preseen,
          al_if(al_truthy(hasg), [&]() { return seen; }, [&]() { return al_put(seen, sn, true); }),
          al_if(al_truthy(hasg), [&]() { return seenpats; }, [&]() { return al_cons(p, seenpats); }),
          owild
        );
      }
    } else {
      return xae_raise("Match error: invalid pattern in data match");
    }
  }
}

/// Mirrors xa-mac-adt-validate-scls over clauses whose top-level `t`/`else` read as `_`: rejects `nil` patterns,
/// unknown or foreign variants, wrong field counts, duplicate variant arms and arms after an unguarded wildcard, and
/// returns #(seen haswild) for the exhaustiveness check.
[[nodiscard]] AlVal xae_smv_adt_validate(auto scls, auto tname, auto tbl, auto seen, auto seenpats, auto haswild) {
  if (al_is_null(scls)) {
    return std::vector<AlVal>{seen, haswild};
  } else if (al_truthy(haswild)) {
    return xae_raise("Match error: unreachable arm after wildcard");
  } else {
    const auto sc = al_head(scls);
    const auto pat = al_at_c<0>(sc);
    const auto hasg = al_at_c<1>(sc);
    if (al_is_null(pat) || (al_is_sym(pat) && al_equal(al_string_downcase(al_str(pat)), "nil"))) {
      return xae_raise("Match error: invalid nil pattern in data match");
    } else if (al_is_pair(pat) && al_is_sym(al_head(pat))) {
      const auto hn = al_string_downcase(al_str(al_head(pat)));
      const auto fargs = al_tail(pat);
      if (!al_truthy(xae_proper_list_p(fargs))) {
        return xae_raise("Match error: invalid pattern list in data match");
      } else if (al_equal(hn, "or")) {
        if (al_is_null(fargs)) {
          return xae_raise("Match error: empty or-pattern in data match");
        } else {
          const auto ores = xae_smv_or_check(fargs, tname, tbl, hasg, seen, seen, seenpats, nullptr);
          return xae_smv_adt_validate(
            al_tail(scls),
            tname,
            tbl,
            al_at_c<0>(ores),
            al_at_c<1>(ores),
            al_if(((!al_truthy(hasg)) && al_truthy(al_at_c<2>(ores))), [&]() { return true; }, [&]() { return haswild; })
          );
        }
      } else {
        const auto v = xae_smv_var(tbl, hn);
        if (al_is_null(v)) {
          return xae_raise(al_cat("Match error: unknown variant ", hn));
        } else if (!(al_equal(al_at_c<0>(v), tname))) {
          return xae_raise(al_cat("Match error: variant ", hn, " does not belong to data type ", tname));
        } else if (!(al_truthy(xae_smv_chk_arity(hn, v, xae_proper_list_len_loop(fargs, int64_t{0}))))) {
          return nullptr;
        } else if (al_has(seen, hn)) {
          return xae_raise(al_cat("Match error: duplicate pattern for variant ", hn));
        } else if ((!al_truthy(hasg)) && al_truthy(xae_smv_member_p(pat, seenpats))) {
          return xae_raise(al_cat("Match error: duplicate pattern for variant ", hn));
        } else {
          return xae_smv_adt_validate(
            al_tail(scls),
            tname,
            tbl,
            al_if(((!al_truthy(hasg)) && al_truthy(xae_smv_simple_fields_p(fargs, tbl))), [&]() { return al_put(seen, hn, true); }, [&]() { return seen; }),
            al_if(al_truthy(hasg), [&]() { return seenpats; }, [&]() { return al_cons(pat, seenpats); }),
            haswild
          );
        }
      }
    } else if (al_is_sym(pat)) {
      const auto sn = al_string_downcase(al_str(pat));
      const auto wild = (al_equal(sn, "_") || al_equal(sn, "else") || al_equal(sn, "t"));
      const auto v = al_if(al_truthy(wild), [&]() { return nullptr; }, [&]() { return xae_smv_var(tbl, sn); });
      if (al_is_null(v)) {
        return xae_smv_adt_validate(
          al_tail(scls),
          tname,
          tbl,
          seen,
          seenpats,
          al_if(al_truthy(hasg), [&]() { return haswild; }, [&]() { return true; })
        );
      } else if (!(al_equal(al_at_c<0>(v), tname))) {
        return xae_raise(al_cat("Match error: variant ", sn, " does not belong to data type ", tname));
      } else if (!(al_at_c<1>(v) == int64_t{0})) {
        return xae_raise(al_cat("Match error: variant ", sn, " expects ", al_str(al_at_c<1>(v)), " fields, got 0"));
      } else if (al_has(seen, sn)) {
        return xae_raise(al_cat("Match error: duplicate pattern for variant ", sn));
      } else if ((!al_truthy(hasg)) && al_truthy(xae_smv_member_p(pat, seenpats))) {
        return xae_raise(al_cat("Match error: duplicate pattern for variant ", sn));
      } else {
        return xae_smv_adt_validate(
          al_tail(scls),
          tname,
          tbl,
          al_if(al_truthy(hasg), [&]() { return seen; }, [&]() { return al_put(seen, sn, true); }),
          al_if(al_truthy(hasg), [&]() { return seenpats; }, [&]() { return al_cons(pat, seenpats); }),
          haswild
        );
      }
    } else {
      return xae_raise("Match error: invalid pattern in data match");
    }
  }
}

/// Mirrors xa-mac-adt-collect-sub-or for one variant: the field-pattern lists of the matching `or` alternatives.
[[nodiscard]] AlVal xae_smv_sub_or(auto alts, std::string vn, auto acc) {
  if (al_is_pair(alts)) {
    const auto p = al_head(alts);
    if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      al_equal(al_string_downcase(al_str(al_head(p))), "or")) {
      return xae_smv_sub_or(al_append(al_tail(p), al_tail(alts)), vn, acc);
    } else if (al_is_pair(p) &&
      al_is_sym(al_head(p)) &&
      al_equal(al_string_downcase(al_str(al_head(p))), vn)) {
      return xae_smv_sub_or(al_tail(alts), vn, al_cons(al_tail(p), acc));
    } else if (al_is_sym(p) && al_equal(al_string_downcase(al_str(p)), vn)) {
      return xae_smv_sub_or(al_tail(alts), vn, al_cons(nullptr, acc));
    } else {
      return xae_smv_sub_or(al_tail(alts), vn, acc);
    }
  } else {
    return acc;
  }
}

/// Mirrors xa-mac-adt-ung-vrows: the field-pattern rows of the unguarded arms naming variant `vn` (in any order).
[[nodiscard]] AlVal xae_smv_ung_rows(auto scls, std::string vn, auto acc) {
  if (al_is_null(scls)) {
    return acc;
  } else {
    const auto pat = al_at_c<0>(al_head(scls));
    return xae_smv_ung_rows(
      al_tail(scls),
      vn,
      [&]() -> AlVal {
        if (al_truthy(al_at_c<1>(al_head(scls)))) {
          return acc;
        } else if (al_is_pair(pat) && al_is_sym(al_head(pat))) {
          const auto hn = al_string_downcase(al_str(al_head(pat)));
          if (al_equal(hn, "or")) {
            return xae_smv_sub_or(al_tail(pat), vn, acc);
          } else if (al_equal(hn, vn)) {
            return al_cons(al_tail(pat), acc);
          } else {
            return acc;
          }
        } else if (al_is_sym(pat) && al_equal(al_string_downcase(al_str(pat)), vn)) {
          return al_cons(nullptr, acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Mirrors xa-mac-mat-targ-for: the type argument bound to ADT type parameter `s` (0 when unknown), else `rt`.
[[nodiscard]] AlVal xae_smv_targ_for(std::string s, auto rt, auto tps, auto targs) {
  if (!al_is_pair(tps)) {
    return rt;
  } else if (al_equal(s, al_head(tps))) {
    if (al_is_pair(targs)) {
      return al_head(targs);
    } else {
      return int64_t{0};
    }
  } else {
    return xae_smv_targ_for(
      s,
      rt,
      al_tail(tps),
      al_if(al_is_pair(targs), [&]() { return al_tail(targs); }, [&]() { return nullptr; })
    );
  }
}

/// Mirrors xa-mac-mat-subst-eval: substitutes an ADT's type parameters in a raw field type (heads are kept).
[[nodiscard]] AlVal xae_smv_subst(auto rt, auto tps, auto targs) {
  if (al_is_sym(rt) && (!al_is_null(rt))) {
    return xae_smv_targ_for(al_string_downcase(al_str(rt)), rt, tps, targs);
  } else if (al_is_pair(rt) && al_is_pair(al_tail(rt)) && al_truthy(xae_proper_list_p(rt))) {
    return al_cons(al_head(rt), xae_smv_domains(al_tail(rt), tps, targs));
  } else {
    return rt;
  }
}

/// Mirrors xa-mac-mat-field-domains for source declarations: raw field types instantiated with type arguments.
[[nodiscard]] AlVal xae_smv_domains(auto raws, auto tps, auto targs) {
  if (al_is_pair(raws)) {
    return al_cons(xae_smv_subst(al_head(raws), tps, targs), xae_smv_domains(al_tail(raws), tps, targs));
  } else {
    return nullptr;
  }
}

/// Mirrors xa-mac-mat-resolve: (data-record . type-args) for a column type naming a declared ADT; a type parameter
/// (the definition's own, or a generic struct/data tparam no declared nullary type of the same name shadows), a builtin,
/// a struct, an alias-wrapped `(struct Name)` or an unknown (0) type is an open domain (nil).
[[nodiscard]] AlVal xae_smv_resolve(auto rt, auto tbl, auto fntps) {
  if (al_is_null(rt)) {
    return nullptr;
  } else if (al_is_sym(rt)) {
    const auto s = al_string_downcase(al_str(rt));
    if ((al_has(al_get(tbl, " tp"), s) && (!(al_equal(al_get(tbl, al_cat("n:", s)), int64_t{0})))) ||
      al_has(fntps, s)) {
      return nullptr;
    } else {
      const auto d = al_get(tbl, al_cat("d:", s));
      if (al_is_null(d)) {
        return nullptr;
      } else {
        return al_cons(d, nullptr);
      }
    }
  } else if (al_is_pair(rt) &&
    al_is_sym(al_head(rt)) &&
    (!al_is_null(al_head(rt))) &&
    al_truthy(xae_proper_list_p(rt))) {
    const auto d = al_get(tbl, al_cat("d:", al_string_downcase(al_str(al_head(rt)))));
    if (al_is_null(d)) {
      return nullptr;
    } else {
      return al_cons(d, al_tail(rt));
    }
  } else {
    return nullptr;
  }
}

/// Mirrors xa-mac-mat-is-wild-p: `_` and binder symbols are wildcards; `nil`, `t`, literals and variants are not.
[[nodiscard]] bool xae_smv_wild_p(auto p, auto tbl) {
  if (al_is_sym(p)) {
    const auto sn = al_string_downcase(al_str(p));
    if (al_equal(sn, "_")) {
      return true;
    } else if (al_equal(sn, "nil") || al_equal(sn, "t")) {
      return false;
    } else {
      return al_is_null(xae_smv_var(tbl, sn));
    }
  } else {
    return false;
  }
}

/// Tests whether some matrix row holds only wildcards (xa-mac-mat-any-wild-row-p).
[[nodiscard]] AlVal xae_smv_wild_row_p(auto rows, auto tbl) {
  if (al_is_null(rows)) {
    return nullptr;
  } else if (al_truthy(xae_smv_all_wild_p(al_head(rows), tbl))) {
    return true;
  } else {
    return xae_smv_wild_row_p(al_tail(rows), tbl);
  }
}

/// Tests whether every cell of a matrix row is a wildcard (xa-mac-mat-row-wild-p).
[[nodiscard]] AlVal xae_smv_all_wild_p(auto row, auto tbl) {
  if (!al_is_pair(row)) {
    return true;
  } else if (xae_smv_wild_p(al_head(row), tbl)) {
    return xae_smv_all_wild_p(al_tail(row), tbl);
  } else {
    return nullptr;
  }
}

/// Builds `n` wildcard cells (xa-mac-mat-mk-wilds).
[[nodiscard]] AlVal xae_smv_wilds(int64_t n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xae_smv_wilds(al_fx_sub(n, int64_t{1}), al_cons(al_sym("_"), acc));
  }
}

/// Mirrors xa-mac-mat-replace-col: replaces column `c` of a row with the spliced list `sub`.
[[nodiscard]] AlVal xae_smv_replace_col(auto row, int64_t c, auto sub, auto acc) {
  if (!al_is_pair(row)) {
    return al_reverse(acc);
  } else if (c == int64_t{0}) {
    return xae_smv_replace_col(al_tail(row), al_fx_sub(c, int64_t{1}), sub, xae_rev_onto(sub, acc));
  } else {
    return xae_smv_replace_col(
      al_tail(row),
      al_fx_sub(c, int64_t{1}),
      sub,
      al_cons(al_head(row), acc)
    );
  }
}

/// Mirrors xa-mac-mat-flat-ors: nested `or` cells flattened into one alternative list.
[[nodiscard]] AlVal xae_smv_flat_ors(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(stk)) &&
    al_is_sym(al_head(al_head(stk))) &&
    al_equal(al_string_downcase(al_str(al_head(al_head(stk)))), "or")) {
    return xae_smv_flat_ors(al_append(al_tail(al_head(stk)), al_tail(stk)), acc);
  } else {
    return xae_smv_flat_ors(al_tail(stk), al_cons(al_head(stk), acc));
  }
}

/// Mirrors xa-mac-mat-expand-col-rows: one row per `or` alternative in column `c`.
[[nodiscard]] AlVal xae_smv_expand_rows(auto rows, int64_t c, auto acc) {
  if (al_is_null(rows)) {
    return al_reverse(acc);
  } else {
    const auto pc = al_nth(c, al_head(rows));
    if (al_is_pair(pc) &&
      al_is_sym(al_head(pc)) &&
      al_equal(al_string_downcase(al_str(al_head(pc))), "or")) {
      return xae_smv_expand_rows(
        al_tail(rows),
        c,
        xae_smv_expand_alts(al_head(rows), c, xae_smv_flat_ors(al_tail(pc), nullptr), acc)
      );
    } else {
      return xae_smv_expand_rows(al_tail(rows), c, al_cons(al_head(rows), acc));
    }
  }
}

/// Pushes one copy of `row` per alternative placed in column `c` (xa-mac-mat-expand-col-alts).
[[nodiscard]] AlVal xae_smv_expand_alts(auto row, int64_t c, auto alts, auto acc) {
  if (al_is_null(alts)) {
    return acc;
  } else {
    return xae_smv_expand_alts(
      row,
      c,
      al_tail(alts),
      al_cons(xae_smv_replace_col(row, c, al_list(al_head(alts)), nullptr), acc)
    );
  }
}

/// Mirrors xa-mac-mat-find-col: the leftmost column holding a non-wildcard cell, or -1.
[[nodiscard]] AlVal xae_smv_find_col(auto rows, int64_t c, int64_t ncols, auto tbl) {
  if (c >= ncols) {
    return int64_t{-1};
  } else if (al_truthy(xae_smv_col_nonwild_p(rows, c, tbl))) {
    return c;
  } else {
    return xae_smv_find_col(rows, al_fx_add(c, int64_t{1}), ncols, tbl);
  }
}

/// Tests whether column `c` holds a non-wildcard cell in some row (xa-mac-mat-col-has-nonwild-p).
[[nodiscard]] AlVal xae_smv_col_nonwild_p(auto rows, int64_t c, auto tbl) {
  if (al_is_null(rows)) {
    return nullptr;
  } else if (xae_smv_wild_p(al_nth(c, al_head(rows)), tbl)) {
    return xae_smv_col_nonwild_p(al_tail(rows), c, tbl);
  } else {
    return true;
  }
}

/// Mirrors xa-mac-mat-spec-rows: specializes column `c` on variant `vname` of arity `varity`; a nil `vname` keeps
/// only the wildcard rows (the default matrix of an open domain).
[[nodiscard]] AlVal xae_smv_spec_rows(auto rows, int64_t c, auto vname, int64_t varity, auto tbl, auto acc) {
  if (al_is_null(rows)) {
    return al_reverse(acc);
  } else {
    const auto row = al_head(rows);
    const auto pc = al_nth(c, row);
    if (xae_smv_wild_p(pc, tbl)) {
      return xae_smv_spec_rows(
        al_tail(rows),
        c,
        vname,
        varity,
        tbl,
        al_cons(xae_smv_replace_col(row, c, xae_smv_wilds(varity, nullptr), nullptr), acc)
      );
    } else if (al_truthy(vname) &&
      al_is_pair(pc) &&
      al_is_sym(al_head(pc)) &&
      al_equal(al_string_downcase(al_str(al_head(pc))), vname) &&
      (xae_proper_list_len_loop(al_tail(pc), int64_t{0}) == varity)) {
      return xae_smv_spec_rows(
        al_tail(rows),
        c,
        vname,
        varity,
        tbl,
        al_cons(xae_smv_replace_col(row, c, al_tail(pc), nullptr), acc)
      );
    } else if (al_truthy(vname) &&
      al_is_sym(pc) &&
      al_equal(al_string_downcase(al_str(pc)), vname) &&
      (varity == int64_t{0})) {
      return xae_smv_spec_rows(
        al_tail(rows),
        c,
        vname,
        varity,
        tbl,
        al_cons(xae_smv_replace_col(row, c, nullptr, nullptr), acc)
      );
    } else {
      return xae_smv_spec_rows(al_tail(rows), c, vname, varity, tbl, acc);
    }
  }
}

/// Mirrors xa-mac-mat-push-vmeta: one specialized sub-problem per constructor of the resolved column ADT.
[[nodiscard]] AlVal xae_smv_push_vars(auto vs, auto drec, auto targs, auto rows, auto types, int64_t c, auto tbl, auto work) {
  if (al_is_pair(vs)) {
    const auto fields = xae_smv_domains(al_at_c<2>(al_head(vs)), al_at_c<2>(drec), targs);
    const auto srows = xae_smv_spec_rows(
      rows,
      c,
      al_at_c<0>(al_head(vs)),
      xae_proper_list_len_loop(fields, int64_t{0}),
      tbl,
      nullptr
    );
    return xae_smv_push_vars(
      al_tail(vs),
      drec,
      targs,
      rows,
      types,
      c,
      tbl,
      al_cons(al_cons(srows, xae_smv_replace_col(types, c, fields, nullptr)), work)
    );
  } else {
    return work;
  }
}

/// Mirrors xa-mac-mat-exhaust-loop: proves coverage of declared field domains over a pattern-matrix worklist.
[[nodiscard]] AlVal xae_smv_exhaust(auto work, auto tbl, auto fntps) {
  if (al_is_null(work)) {
    return true;
  } else {
    const auto rows = al_head(al_head(work));
    const auto types = al_tail(al_head(work));
    const auto rem = al_tail(work);
    if (al_is_null(rows)) {
      return nullptr;
    } else if (al_truthy(xae_smv_wild_row_p(rows, tbl))) {
      return xae_smv_exhaust(rem, tbl, fntps);
    } else {
      const auto c = xae_smv_find_col(rows, int64_t{0}, xae_proper_list_len_loop(types, int64_t{0}), tbl);
      const auto erows = xae_smv_expand_rows(rows, c, nullptr);
      const auto dr = xae_smv_resolve(al_nth(c, types), tbl, fntps);
      if (al_truthy(dr)) {
        return xae_smv_exhaust(
          xae_smv_push_vars(
            al_at_c<1>(al_head(dr)),
            al_head(dr),
            al_tail(dr),
            erows,
            types,
            c,
            tbl,
            rem
          ),
          tbl,
          fntps
        );
      } else {
        return xae_smv_exhaust(
          al_cons(al_cons(xae_smv_spec_rows(erows, c, nullptr, int64_t{0}, tbl, nullptr), xae_smv_replace_col(types, c, nullptr, nullptr)), rem),
          tbl,
          fntps
        );
      }
    }
  }
}

/// Mirrors xa-mac-adt-check-exhaust: every variant of the matched ADT is covered by a simple unguarded arm or by a
/// matrix proof over its field domains instantiated with the scrutinee's type arguments.
[[nodiscard]] AlVal xae_smv_check_exhaust(auto vs, auto seen, std::string tname, auto scls, auto targs, auto drec, auto tbl, auto fntps) {
  if (!al_is_pair(vs)) {
    return true;
  } else if (al_has(seen, al_at_c<0>(al_head(vs)))) {
    return xae_smv_check_exhaust(al_tail(vs), seen, tname, scls, targs, drec, tbl, fntps);
  } else {
    const auto vn = al_at_c<0>(al_head(vs));
    const auto rows = xae_smv_ung_rows(scls, vn, nullptr);
    if ((!al_is_null(rows)) &&
      al_truthy(xae_smv_exhaust(
        al_list(al_cons(rows, xae_smv_domains(al_at_c<2>(al_head(vs)), al_at_c<2>(drec), targs))),
        tbl,
        fntps
      ))) {
      return xae_smv_check_exhaust(al_tail(vs), seen, tname, scls, targs, drec, tbl, fntps);
    } else {
      return xae_raise(al_cat("Non-exhaustive match on ", tname, ": missing variant ", vn));
    }
  }
}

/// Mirrors the error behavior of xa-mac-pt-eval: walks a pattern as the compiler lowers it, rejecting a non-symbol
/// head, a `cons` without exactly 2 parts, an unknown head and wrong struct or variant field counts.
[[nodiscard]] AlVal xae_smv_pt_chk(auto pat, auto allow_adt, auto tbl) {
  if (al_is_null(pat) || al_eq(pat, true) || al_is_int(pat) || al_is_str(pat)) {
    return true;
  } else if (al_is_sym(pat)) {
    const auto nm = al_string_downcase(al_str(pat));
    const auto v = al_if(((!al_truthy(allow_adt)) || al_equal(nm, "nil") || al_equal(nm, "t")), [&]() { return nullptr; }, [&]() { return xae_smv_var(tbl, nm); });
    if (al_is_null(v) || (al_at_c<1>(v) == int64_t{0})) {
      return true;
    } else {
      return xae_raise(al_cat("Match error: variant ", nm, " expects ", al_str(al_at_c<1>(v)), " fields, got 0"));
    }
  } else if (!al_is_pair(pat)) {
    return true;
  } else if (!al_is_sym(al_head(pat))) {
    return xae_raise("match: invalid pattern");
  } else {
    const auto hn = al_string_downcase(al_str(al_head(pat)));
    const auto args = al_tail(pat);
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return true;
    } else if (al_equal(hn, "record")) {
      return xae_t18_smv_pt_chk_rec(pat, allow_adt, tbl, nullptr);
    } else if (al_equal(hn, ":")) {
      return xae_t18_smv_pt_chk_ty(pat, allow_adt, tbl, nullptr);
    } else if (al_equal(hn, "list") || al_equal(hn, "vec")) {
      return xae_smv_pt_chk_list(args, allow_adt, tbl);
    } else if (al_equal(hn, "or")) {
      return xae_t18_smv_pt_chk_or_list(args, allow_adt, tbl, true);
    } else if (al_equal(hn, "cons")) {
      if (xae_proper_list_len_loop(args, int64_t{0}) == int64_t{2}) {
        return xae_smv_pt_chk_list(args, allow_adt, tbl);
      } else {
        return xae_raise("match: cons pattern expects 2 args");
      }
    } else if (!(al_is_null(al_get(tbl, al_cat("s:", hn))))) {
      if (xae_proper_list_len_loop(args, int64_t{0}) == al_get(tbl, al_cat("s:", hn))) {
        return xae_smv_pt_chk_list(args, allow_adt, tbl);
      } else {
        return xae_raise(al_cat("match: wrong arity for struct ", hn));
      }
    } else {
      const auto v = xae_smv_var(tbl, hn);
      if (al_is_null(v)) {
        return xae_raise(al_cat("match: unknown pattern head: ", hn));
      } else {
        (void)(xae_smv_chk_arity(hn, v, xae_proper_list_len_loop(args, int64_t{0})));
        return xae_smv_pt_chk_list(args, allow_adt, tbl);
      }
    }
  }
}

/// Applies xae-smv-pt-chk to each subpattern in order.
[[nodiscard]] AlVal xae_smv_pt_chk_list(auto xs, auto allow_adt, auto tbl) {
  if (al_is_pair(xs)) {
    (void)(xae_smv_pt_chk(al_head(xs), allow_adt, tbl));
    return xae_smv_pt_chk_list(al_tail(xs), allow_adt, tbl);
  } else {
    return true;
  }
}

/// Mirrors xa-mac-pat-has-or-vars-p: does some `or` subpattern bind variables (its arm then lowers per disjunct)?
[[nodiscard]] AlVal xae_smv_has_or_vars(auto stk, auto allow_adt, auto tbl) {
  if (al_is_null(stk)) {
    return nullptr;
  } else if ((!al_is_pair(al_head(stk))) || (!al_is_sym(al_head(al_head(stk))))) {
    return xae_smv_has_or_vars(al_tail(stk), allow_adt, tbl);
  } else {
    const auto p = al_head(stk);
    const auto hn = al_string_downcase(al_str(al_head(p)));
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return xae_smv_has_or_vars(al_tail(stk), allow_adt, tbl);
    } else if (al_equal(hn, ":")) {
      return xae_smv_has_or_vars(
        al_if(al_is_pair(al_tail(p)), [&]() { return al_cons(al_head(al_tail(p)), al_tail(stk)); }, [&]() { return al_tail(stk); }),
        allow_adt,
        tbl
      );
    } else if (al_equal(hn, "record")) {
      const auto it = xae_t18_rec_extract_items(al_tail(p), nullptr, nullptr);
      return xae_smv_has_or_vars(xae_rev_onto(al_tail(it), al_tail(stk)), allow_adt, tbl);
    } else if (al_equal(hn, "or")) {
      if (al_len(xae_smv_flat_vars(al_list(p), allow_adt, tbl, AlMap{})) > int64_t{0}) {
        return true;
      } else {
        return xae_smv_has_or_vars(al_tail(stk), allow_adt, tbl);
      }
    } else {
      return xae_smv_has_or_vars(xae_rev_onto(al_tail(p), al_tail(stk)), allow_adt, tbl);
    }
  }
}

/// Mirrors xa-mac-pat-find-or: the one-step expansion of the leftmost `or` subpattern (nil when there is none).
[[nodiscard]] AlVal xae_smv_find_or(auto cur, auto ctx) {
  if (al_is_pair(cur)) {
    const auto hd = al_head(cur);
    if (al_is_sym(hd) &&
      (al_equal(al_string_downcase(al_str(hd)), "quote") || al_equal(al_str(hd), "__xa_vec_lit"))) {
      return xae_smv_find_or_cont(cur, ctx);
    } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), ":")) {
      return xae_t18_smv_find_or_ty(cur, ctx);
    } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "record")) {
      return xae_t18_smv_find_or_rec(cur, ctx);
    } else if (al_is_sym(hd) && al_equal(al_string_downcase(al_str(hd)), "or")) {
      return xae_smv_plug_alts(al_tail(cur), ctx, nullptr);
    } else {
      return xae_smv_find_or(al_head(cur), al_cons(al_cons(nullptr, al_tail(cur)), ctx));
    }
  } else {
    return xae_smv_find_or_cont(cur, ctx);
  }
}

/// Continuation of xae-smv-find-or across sibling elements and enclosing zipper frames (xa-mac-pat-find-or-cont).
[[nodiscard]] AlVal xae_smv_find_or_cont(auto val, auto ctx) {
  if (al_is_null(ctx)) {
    return nullptr;
  } else {
    const auto ndone = al_cons(val, al_head(al_head(ctx)));
    const auto todo = al_tail(al_head(ctx));
    if (al_is_pair(todo)) {
      return xae_smv_find_or(al_head(todo), al_cons(al_cons(ndone, al_tail(todo)), al_tail(ctx)));
    } else {
      return xae_smv_find_or_cont(al_reverse(ndone), al_tail(ctx));
    }
  }
}

/// Plugs each `or` alternative back into its zipper context (xa-mac-pat-plug-or-alts).
[[nodiscard]] AlVal xae_smv_plug_alts(auto alts, auto ctx, auto acc) {
  if (al_is_pair(alts)) {
    return xae_smv_plug_alts(al_tail(alts), ctx, al_cons(xae_smv_plug(al_head(alts), ctx), acc));
  } else {
    return al_reverse(acc);
  }
}

/// Rebuilds a pattern around a replacement subpattern through its zipper frames (xa-mac-pat-plug-ctx).
[[nodiscard]] AlVal xae_smv_plug(auto val, auto ctx) {
  if (al_is_null(ctx)) {
    return val;
  } else {
    return xae_smv_plug(
      xae_rev_onto(al_head(al_head(ctx)), al_cons(val, al_tail(al_head(ctx)))),
      al_tail(ctx)
    );
  }
}

/// Mirrors xa-mac-pat-dist-ors: distributes nested `or` patterns into disjuncts, rejecting more than 128 branches.
[[nodiscard]] AlVal xae_smv_dist_ors(auto todo, auto done, int64_t cnt) {
  if (al_is_null(todo)) {
    return al_reverse(done);
  } else {
    const auto ex = xae_smv_find_or(al_head(todo), nullptr);
    if (al_is_null(ex)) {
      return xae_smv_dist_ors(al_tail(todo), al_cons(al_head(todo), done), cnt);
    } else {
      const auto nc = al_fx_add(cnt, xae_proper_list_len_loop(ex, int64_t{0}));
      if (nc > int64_t{128}) {
        return xae_raise("Match error: or-pattern expansion exceeds 128 branches");
      } else {
        return xae_smv_dist_ors(al_append(ex, al_tail(todo)), done, nc);
      }
    }
  }
}

/// Mirrors one arm's lowering (xa-mac-match-clause-one): an arm whose `or` subpatterns bind variables is distributed
/// into disjuncts lowered last-first, any other pattern is lowered as is.
[[nodiscard]] AlVal xae_smv_arm_chk(auto pat, auto allow_adt, auto tbl) {
  (void)(xae_t18_chk_no_dflt_in_or(pat, nullptr));
  if (al_truthy(xae_smv_has_or_vars(al_list(pat), allow_adt, tbl))) {
    return xae_smv_pt_chk_list(
      al_reverse(xae_smv_dist_ors(al_list(pat), nullptr, int64_t{0})),
      allow_adt,
      tbl
    );
  } else {
    return xae_smv_pt_chk(pat, allow_adt, tbl);
  }
}

/// Lowers the split arms in the compiler's order (xa-mac-match-scls-loop folds them from the last one).
[[nodiscard]] AlVal xae_smv_arms_chk(auto rscls, auto allow_adt, auto tbl) {
  if (al_is_null(rscls)) {
    return true;
  } else {
    (void)(xae_smv_arm_chk(al_at_c<0>(al_head(rscls)), allow_adt, tbl));
    return xae_smv_arms_chk(al_tail(rscls), allow_adt, tbl);
  }
}

/// Rewrites top-level `t`/`else` arm patterns of an ADT match to `_` (xa-mac-adt-norm-scls).
[[nodiscard]] AlVal xae_smv_norm_adt(auto scls, auto acc) {
  if (al_is_null(scls)) {
    return al_reverse(acc);
  } else {
    const auto sc = al_head(scls);
    const auto pat = al_at_c<0>(sc);
    const auto low = al_if(al_is_sym(pat), [&]() { return al_string_downcase(al_str(pat)); }, [&]() { return ""; });
    return xae_smv_norm_adt(
      al_tail(scls),
      al_cons(std::vector<AlVal>{
        al_if((al_equal(low, "t") || al_equal(low, "else")), [&]() { return al_sym("_"); }, [&]() { return pat; }),
        al_at_c<1>(sc),
        al_at_c<2>(sc),
        al_at_c<3>(sc),
      }, acc)
    );
  }
}

/// Mirrors xa-mac-scrut-targs: the declared type arguments of a scrutinee naming a typed, never-rebound parameter
/// whose (alias-pass) type is the matched ADT, else nil (type-parameter fields then stay open domains).
[[nodiscard]] AlVal xae_smv_scrut_targs(auto scrut, std::string tname, auto mtp) {
  if (al_is_sym(scrut) && (!al_is_null(scrut)) && (!al_is_null(mtp))) {
    const auto rt = al_get(mtp, al_string_downcase(al_str(scrut)));
    if (al_is_pair(rt) &&
      al_is_sym(al_head(rt)) &&
      (!al_is_null(al_head(rt))) &&
      al_equal(al_string_downcase(al_str(al_head(rt))), tname)) {
      return al_tail(rt);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Checks the subpatterns of a validated ADT match arm (variant heads are already validated against the ADT, not structs).
[[nodiscard]] AlVal xae_smv_adt_pat_chk(auto pat, auto tbl) {
  if (!al_is_pair(pat)) {
    return true;
  } else if (!al_is_sym(al_head(pat))) {
    return xae_raise("match: invalid pattern");
  } else if (al_equal(al_string_downcase(al_str(al_head(pat))), "or")) {
    return xae_smv_adt_pat_chk_list(al_tail(pat), tbl);
  } else {
    return xae_smv_pt_chk_list(al_tail(pat), true, tbl);
  }
}

/// Applies xae-smv-adt-pat-chk to every disjunct of a top-level ADT `or` pattern.
[[nodiscard]] AlVal xae_smv_adt_pat_chk_list(auto pats, auto tbl) {
  if (al_is_pair(pats)) {
    (void)(xae_smv_adt_pat_chk(al_head(pats), tbl));
    return xae_smv_adt_pat_chk_list(al_tail(pats), tbl);
  } else {
    return true;
  }
}

/// Lowers a single ADT match arm: distributes variable-binding `or` subpatterns then checks each variant's field subpatterns.
[[nodiscard]] AlVal xae_smv_adt_arm_chk(auto pat, auto tbl) {
  if (al_truthy(xae_smv_has_or_vars(al_list(pat), true, tbl))) {
    return xae_smv_adt_pat_chk_list(
      al_reverse(xae_smv_dist_ors(al_list(pat), nullptr, int64_t{0})),
      tbl
    );
  } else {
    return xae_smv_adt_pat_chk(pat, tbl);
  }
}

/// Lowers the validated arms of an ADT match in the compiler's last-first order without letting same-name structs shadow variants.
[[nodiscard]] AlVal xae_smv_adt_arms_chk(auto rscls, auto tbl) {
  if (al_is_null(rscls)) {
    return true;
  } else {
    (void)(xae_smv_adt_arm_chk(al_at_c<0>(al_head(rscls)), tbl));
    return xae_smv_adt_arms_chk(al_tail(rscls), tbl);
  }
}

/// Mirrors the checks of xa-mac-expand-match for one `match` (ctx #(table fn-tparams scoped-typed-params)): clause
/// shapes, binder rules, ADT arm validation and exhaustiveness (when no unguarded wildcard arm), then pattern lowering.
[[nodiscard]] AlVal xae_smv_match(auto scrut, auto cls, auto ctx) {
  const auto tbl = al_put(al_at_c<0>(ctx), " fntps", al_at_c<1>(ctx));
  const auto scls0 = xae_smv_split_all(cls, nullptr);
  const auto is_typed = xae_t18_smv_typed_match_p(scls0, tbl);
  const auto drec = al_if(al_truthy(is_typed), [&]() { return nullptr; }, [&]() { return xae_smv_detect(cls, tbl); });
  const auto allow_adt = al_or((!al_is_null(drec)), [&]() -> AlVal { return xae_smv_any_adt(cls, tbl); });
  [[maybe_unused]] const auto _d = xae_smv_check_dups(scls0, allow_adt, tbl);
  if (al_is_null(drec)) {
    return xae_smv_arms_chk(al_reverse(scls0), allow_adt, tbl);
  } else {
    const auto tname = al_at_c<0>(drec);
    const auto scls = xae_smv_norm_adt(scls0, nullptr);
    const auto vr = xae_smv_adt_validate(scls, tname, tbl, AlMap{}, nullptr, nullptr);
    [[maybe_unused]] const auto _e = [&]() -> AlVal {
      if (al_truthy(al_at_c<1>(vr))) {
        return true;
      } else {
        return xae_smv_check_exhaust(
          al_at_c<1>(drec),
          al_at_c<0>(vr),
          tname,
          scls,
          xae_smv_scrut_targs(scrut, tname, al_at_c<2>(ctx)),
          drec,
          tbl,
          al_at_c<1>(ctx)
        );
      }
    }();
    return xae_smv_adt_arms_chk(al_reverse(scls), tbl);
  }
}

/// Mirrors xa-mac-parse-recv-raw: #(clauses has-after after-spec) of a recv-match (clauses #(pat hasg guard body),
/// after-spec (timeout-expr . body)), raising its syntax errors.
[[nodiscard]] AlVal xae_smv_parse_recv(auto cls, auto seen_after, auto pcls, auto after) {
  if (al_is_null(cls)) {
    if (al_is_null(pcls) && (!al_truthy(seen_after))) {
      return xae_raise("recv-match: expected at least one clause");
    } else {
      return std::vector<AlVal>{al_reverse(pcls), seen_after, after};
    }
  } else if (!al_is_pair(cls)) {
    return xae_raise("Malformed recv-match: improper argument list");
  } else if ((!al_is_pair(al_head(cls))) || (!al_truthy(xae_proper_list_p(al_head(cls))))) {
    return xae_raise("recv-match: invalid clause");
  } else if (al_truthy(seen_after)) {
    return xae_raise("recv-match: :after clause must be last");
  } else {
    const auto cl = al_head(cls);
    const auto c0 = al_head(cl);
    const auto crest = al_tail(cl);
    if (al_is_sym(c0) && al_equal(al_string_downcase(al_str(c0)), ":after")) {
      return xae_raise("recv-match: :after clause must be ((:after timeout-ms) body...)");
    } else if (al_is_pair(c0) &&
      al_is_sym(al_head(c0)) &&
      al_equal(al_string_downcase(al_str(al_head(c0))), ":after")) {
      if ((!al_is_pair(al_tail(c0))) || (!al_is_null(al_tail(al_tail(c0))))) {
        return xae_raise("recv-match: :after expects 1 timeout expression");
      } else {
        return xae_smv_parse_recv(al_tail(cls), true, pcls, al_cons(al_head(al_tail(c0)), crest));
      }
    } else if (al_is_pair(crest) &&
      al_is_sym(al_head(crest)) &&
      al_equal(al_string_downcase(al_str(al_head(crest))), ":when")) {
      if (al_is_pair(al_tail(crest))) {
        return xae_smv_parse_recv(
          al_tail(cls),
          nullptr,
          al_cons(std::vector<AlVal>{
            xae_norm_top_pat(c0, nullptr),
            true,
            al_head(al_tail(crest)),
            al_tail(al_tail(crest)),
          }, pcls),
          after
        );
      } else {
        return xae_raise("recv-match: :when expects guard expression");
      }
    } else {
      return xae_smv_parse_recv(
        al_tail(cls),
        nullptr,
        al_cons(std::vector<AlVal>{xae_norm_top_pat(c0, nullptr), nullptr, true, crest}, pcls),
        after
      );
    }
  }
}

/// Mirrors xa-mac-adt-detect-recv: the ADT named by the first recv-match clause whose top-level pattern is a variant.
[[nodiscard]] AlVal xae_smv_detect_recv(auto pcls, auto tbl) {
  if (al_is_null(pcls)) {
    return nullptr;
  } else {
    const auto hit = xae_smv_detect_pat(al_list(al_at_c<0>(al_head(pcls))), tbl);
    if (al_is_null(hit)) {
      return xae_smv_detect_recv(al_tail(pcls), tbl);
    } else {
      return hit;
    }
  }
}

/// Mirrors xa-mac-has-any-adt-recv: checks whether any parsed recv-match clause mentions an ADT variant at any depth.
[[nodiscard]] AlVal xae_smv_any_adt_recv(auto pcls, auto tbl) {
  if (al_is_null(pcls)) {
    return nullptr;
  } else if (al_truthy(xae_smv_any_adt_pat(al_list(al_at_c<0>(al_head(pcls))), tbl))) {
    return true;
  } else {
    return xae_smv_any_adt_recv(al_tail(pcls), tbl);
  }
}

/// Mirrors the per-clause checks of xa-mac-expand-recv-match from the last clause: binder rules, then pattern lowering
/// (unmatched messages stay queued, so there is no exhaustiveness check).
[[nodiscard]] AlVal xae_smv_recv_loop(auto rcls, auto allow_adt, auto tbl) {
  if (al_is_null(rcls)) {
    return true;
  } else {
    const auto pat = al_at_c<0>(al_head(rcls));
    [[maybe_unused]] const auto _d = xae_smv_dup_loop(
      al_list(pat),
      AlMap{},
      nullptr,
      allow_adt,
      tbl,
      int64_t{1},
      int64_t{0},
      int64_t{0}
    );
    [[maybe_unused]] const auto _o = xae_smv_check_or_vars(pat, allow_adt, tbl);
    [[maybe_unused]] const auto _p = xae_smv_arm_chk(pat, allow_adt, tbl);
    return xae_smv_recv_loop(al_tail(rcls), allow_adt, tbl);
  }
}

/// Mirrors the shape check of xa-mac-rw-bnd-type-in: a typed let binder `(name T)` needs a symbol name and one type.
[[nodiscard]] AlVal xae_smv_chk_bnd(auto b) {
  if (al_is_pair(b) && al_is_pair(al_head(b))) {
    const auto lhs = al_head(b);
    if ((!al_is_sym(al_head(lhs))) ||
      (!al_is_pair(al_tail(lhs))) ||
      (!al_is_null(al_tail(al_tail(lhs))))) {
      return xae_raise("Invalid typed binding in let/let*");
    } else {
      return true;
    }
  } else {
    return true;
  }
}

/// Walks one expression in the compiler macro pass's order: every match/recv-match is validated after its scrutinee,
/// guards and bodies, typed let binders before their initializers; quoted data and quasiquote templates are skipped.
[[nodiscard]] AlVal xae_smv_walk(auto e, auto ctx) {
  if (!al_is_pair(e)) {
    return true;
  } else {
    const auto args = al_tail(e);
    if (!al_is_sym(al_head(e))) {
      return xae_smv_walk_list(e, ctx);
    } else {
      const auto hn = al_string_downcase(al_str(al_head(e)));
      if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
        return true;
      } else if (al_equal(hn, "pack-dyn")) {
        if (al_is_pair(args) && al_is_pair(al_tail(args))) {
          return xae_smv_walk(al_head(al_tail(args)), ctx);
        } else {
          return true;
        }
      } else if (al_equal(hn, "let") || al_equal(hn, "let*")) {
        if (al_is_pair(args)) {
          (void)(xae_smv_walk_bnds(al_head(args), ctx));
          return xae_smv_walk_list(al_tail(args), ctx);
        } else {
          return true;
        }
      } else if (al_equal(hn, "par-let")) {
        if (al_is_pair(args)) {
          (void)(xae_smv_chk_bnds(al_head(args)));
          (void)(xae_smv_walk_bnd_inits(al_head(args), ctx));
          return xae_smv_walk_list(al_tail(args), ctx);
        } else {
          return true;
        }
      } else if (al_equal(hn, "quasiquote")) {
        if (al_is_pair(args)) {
          return xae_smv_walk_qq(al_head(args), int64_t{0}, ctx);
        } else {
          return true;
        }
      } else if (al_equal(hn, "cond")) {
        return xae_smv_walk_cond(args, ctx);
      } else if (al_equal(hn, "lambda")) {
        return xae_smv_walk_list(xae_smv_lambda_body(args), ctx);
      } else if (al_equal(hn, "mv-let") || al_equal(hn, "bind") || al_equal(hn, "__xa_setq")) {
        if (al_is_pair(args)) {
          return xae_smv_walk_list(al_tail(args), ctx);
        } else {
          return true;
        }
      } else if (al_equal(hn, "case")) {
        if (al_is_pair(args)) {
          (void)(xae_smv_walk(al_head(args), ctx));
          return xae_smv_walk_bodies(al_tail(args), ctx);
        } else {
          return true;
        }
      } else if (al_equal(hn, "match")) {
        if (al_is_pair(args)) {
          (void)(xae_smv_walk(al_head(args), ctx));
          (void)(xae_t18_walk_cls_dflts(
            al_tail(args),
            [=](auto x) -> AlVal {
              return xae_smv_walk(x, ctx);
            }
          ));
          (void)(xae_smv_walk_bodies(al_tail(args), ctx));
          return xae_smv_match(al_head(args), al_tail(args), ctx);
        } else {
          return true;
        }
      } else if (al_equal(hn, "recv-match")) {
        const auto pr = xae_smv_parse_recv(args, nullptr, nullptr, nullptr);
        const auto rtbl = al_put(al_at_c<0>(ctx), " fntps", al_at_c<1>(ctx));
        (void)(xae_t18_walk_cls_dflts(
          args,
          [=](auto x) -> AlVal {
            return xae_smv_walk(x, ctx);
          }
        ));
        (void)(xae_smv_walk_recv_bodies(al_at_c<0>(pr), ctx));
        (void)(xae_smv_walk_list(al_at_c<2>(pr), ctx));
        return xae_smv_recv_loop(
          al_reverse(al_at_c<0>(pr)),
          al_or(
            (!(al_is_null(xae_smv_detect_recv(al_at_c<0>(pr), rtbl)))),
            [&]() -> AlVal {
              return xae_smv_any_adt_recv(al_at_c<0>(pr), rtbl);
            }
          ),
          rtbl
        );
      } else if (al_equal(hn, "if-some") || al_equal(hn, "when-some")) {
        return xae_t18_smv_walk_some(hn, args, ctx);
      } else if (al_equal(hn, "if-match") || al_equal(hn, "when-match")) {
        return xae_t18_smv_walk_ifmatch(hn, args, ctx);
      } else {
        return xae_smv_walk_list(args, ctx);
      }
    }
  }
}

/// Walks every element of a list as an expression.
[[nodiscard]] AlVal xae_smv_walk_list(auto xs, auto ctx) {
  if (al_is_pair(xs)) {
    (void)(xae_smv_walk(al_head(xs), ctx));
    return xae_smv_walk_list(al_tail(xs), ctx);
  } else {
    return true;
  }
}

/// Walks `cond` clauses, each clause's test and body being expressions (xa-mac-rw-cond).
[[nodiscard]] AlVal xae_smv_walk_cond(auto cls, auto ctx) {
  if (al_is_pair(cls)) {
    if (al_is_pair(al_head(cls))) {
      (void)(xae_smv_walk_list(al_head(cls), ctx));
    } else {
      (void)(xae_smv_walk(al_head(cls), ctx));
    }
    return xae_smv_walk_cond(al_tail(cls), ctx);
  } else {
    return true;
  }
}

/// Walks the bodies of case/match clauses (guards included), leaving keys and patterns alone (xa-mac-rw-clauses).
[[nodiscard]] AlVal xae_smv_walk_bodies(auto cls, auto ctx) {
  if (al_is_pair(cls)) {
    if (al_is_pair(al_head(cls))) {
      (void)(xae_smv_walk_list(al_tail(al_head(cls)), ctx));
    } else {
      (void)(true);
    }
    return xae_smv_walk_bodies(al_tail(cls), ctx);
  } else {
    return true;
  }
}

/// Walks the guards and bodies of parsed recv-match clauses.
[[nodiscard]] AlVal xae_smv_walk_recv_bodies(auto pcls, auto ctx) {
  if (al_is_null(pcls)) {
    return true;
  } else {
    (void)(xae_smv_walk(al_at_c<2>(al_head(pcls)), ctx));
    (void)(xae_smv_walk_list(al_at_c<3>(al_head(pcls)), ctx));
    return xae_smv_walk_recv_bodies(al_tail(pcls), ctx);
  }
}

/// Mirrors xa-mac-rw-let: checks each typed binder, then walks its initializer, binding by binding.
[[nodiscard]] AlVal xae_smv_walk_bnds(auto bnds, auto ctx) {
  if (al_is_pair(bnds)) {
    (void)(xae_smv_chk_bnd(al_head(bnds)));
    if (al_is_pair(al_head(bnds)) && al_is_pair(al_tail(al_head(bnds)))) {
      (void)(xae_smv_walk(al_head(al_tail(al_head(bnds))), ctx));
    } else {
      (void)(true);
    }
    return xae_smv_walk_bnds(al_tail(bnds), ctx);
  } else {
    return true;
  }
}

/// Checks every typed binder of a binding list (par-let validates all of them before its initializers).
[[nodiscard]] AlVal xae_smv_chk_bnds(auto bnds) {
  if (al_is_pair(bnds)) {
    (void)(xae_smv_chk_bnd(al_head(bnds)));
    return xae_smv_chk_bnds(al_tail(bnds));
  } else {
    return true;
  }
}

/// Walks the initializers of a binding list.
[[nodiscard]] AlVal xae_smv_walk_bnd_inits(auto bnds, auto ctx) {
  if (al_is_pair(bnds)) {
    if (al_is_pair(al_head(bnds)) && al_is_pair(al_tail(al_head(bnds)))) {
      (void)(xae_smv_walk(al_head(al_tail(al_head(bnds))), ctx));
    } else {
      (void)(true);
    }
    return xae_smv_walk_bnd_inits(al_tail(bnds), ctx);
  } else {
    return true;
  }
}

/// Walks elements of a quasiquoted vector literal `#(...)` to validate depth-0 unquote holes.
[[nodiscard]] AlVal xae_smv_walk_qq_vec(auto v, int64_t i, int64_t n, int64_t depth, auto ctx) {
  if (i >= n) {
    return true;
  } else {
    (void)(xae_smv_walk_qq(al_at(v, i), depth, ctx));
    return xae_smv_walk_qq_vec(v, al_fx_add(i, int64_t{1}), n, depth, ctx);
  }
}

/// Walks the depth-0 unquote holes of a quasiquote template (lists and vector literals; the template itself is data).
[[nodiscard]] AlVal xae_smv_walk_qq(auto e, int64_t depth, auto ctx) {
  if (al_is_vec(e)) {
    return xae_smv_walk_qq_vec(e, int64_t{0}, al_len(e), depth, ctx);
  } else if (!al_is_pair(e)) {
    return true;
  } else if (al_is_sym(al_head(e)) &&
    al_is_pair(al_tail(e)) &&
    al_is_null(al_tail(al_tail(e))) &&
    (al_equal(al_string_downcase(al_str(al_head(e))), "unquote") ||
      al_equal(al_string_downcase(al_str(al_head(e))), "unquote-splicing"))) {
    if (depth == int64_t{0}) {
      return xae_smv_walk(al_head(al_tail(e)), ctx);
    } else {
      return xae_smv_walk_qq(al_head(al_tail(e)), al_fx_sub(depth, int64_t{1}), ctx);
    }
  } else if (al_is_sym(al_head(e)) &&
    al_is_pair(al_tail(e)) &&
    al_is_null(al_tail(al_tail(e))) &&
    al_equal(al_string_downcase(al_str(al_head(e))), "quasiquote")) {
    return xae_smv_walk_qq(al_head(al_tail(e)), al_fx_add(depth, int64_t{1}), ctx);
  } else {
    (void)(xae_smv_walk_qq(al_head(e), depth, ctx));
    return xae_smv_walk_qq(al_tail(e), depth, ctx);
  }
}

/// The body of a `lambda` after its parameter list and optional `-> T` (xa-parse-lambda-hdr).
[[nodiscard]] AlVal xae_smv_lambda_body(auto args) {
  if (al_is_pair(args)) {
    const auto rest = al_tail(args);
    if (al_is_pair(rest) &&
      al_is_sym(al_head(rest)) &&
      al_equal(al_str(al_head(rest)), "->") &&
      al_is_pair(al_tail(rest)) &&
      al_is_pair(al_tail(al_tail(rest)))) {
      return al_tail(al_tail(rest));
    } else {
      return rest;
    }
  } else {
    return nullptr;
  }
}

/// Mirrors xa-mac-body-binders: every name a definition body may rebind (let/lambda/bind binders, nested definition
/// names and parameters, setq/defvar targets, and every symbol of a match/recv-match pattern).
[[nodiscard]] AlVal xae_smv_binders(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (!al_is_pair(al_head(stk))) {
    return xae_smv_binders(al_tail(stk), acc);
  } else {
    const auto e = al_head(stk);
    const auto args = al_tail(e);
    const auto hn = al_if((al_is_sym(al_head(e)) && (!al_is_null(al_head(e)))), [&]() { return al_string_downcase(al_str(al_head(e))); }, [&]() { return ""; });
    if (al_equal(hn, "quote") || al_equal(hn, "__xa_vec_lit")) {
      return xae_smv_binders(al_tail(stk), acc);
    } else {
      return xae_smv_binders(
        xae_smv_push_any(e, al_tail(stk)),
        [&]() -> AlVal {
          if (!al_is_pair(args)) {
            return acc;
          } else if (al_equal(hn, "let") || al_equal(hn, "let*") || al_equal(hn, "par-let")) {
            return xae_smv_bnd_names(al_head(args), acc);
          } else if (al_equal(hn, "lambda") || al_equal(hn, "mv-let") || al_equal(hn, "bind")) {
            return xae_smv_param_names(al_head(args), acc);
          } else if (al_equal(hn, "def") ||
            al_equal(hn, "defun") ||
            al_equal(hn, "def-") ||
            al_equal(hn, "defun-local") ||
            al_equal(hn, "defmacro")) {
            return xae_smv_param_names(
              al_if(al_is_pair(al_tail(args)), [&]() { return al_head(al_tail(args)); }, [&]() { return nullptr; }),
              xae_smv_param_names(al_list(al_head(args)), acc)
            );
          } else if (al_equal(hn, "setq") || al_equal(hn, "defvar")) {
            return xae_smv_param_names(al_list(al_head(args)), acc);
          } else if (al_equal(hn, "match")) {
            return xae_smv_cls_pat_syms(al_tail(args), acc);
          } else if (al_equal(hn, "recv-match")) {
            return xae_smv_cls_pat_syms(args, acc);
          } else if (al_equal(hn, "if-some") || al_equal(hn, "when-some")) {
            return xae_t18_smv_some_binders(args, acc);
          } else if (al_equal(hn, "if-match") || al_equal(hn, "when-match")) {
            return xae_smv_pat_syms(al_list(al_head(args)), acc);
          } else {
            return acc;
          }
        }()
      );
    }
  }
}

/// Pushes every element of a list, an improper tail included, onto a worklist (xa-mod-push-any).
[[nodiscard]] AlVal xae_smv_push_any(auto xs, auto stk) {
  if (al_is_null(xs)) {
    return stk;
  } else if (al_is_pair(xs)) {
    return xae_smv_push_any(al_tail(xs), al_cons(al_head(xs), stk));
  } else {
    return al_cons(xs, stk);
  }
}

/// Adds the names a parameter list binds (bare symbols, `(name T ...)` entries, a dotted rest name) to a set.
[[nodiscard]] AlVal xae_smv_param_names(auto ps, auto acc) {
  if (al_is_pair(ps)) {
    const auto p = al_head(ps);
    return xae_smv_param_names(
      al_tail(ps),
      [&]() -> AlVal {
        if (al_is_sym(p) && (!al_is_null(p))) {
          return al_put(acc, al_string_downcase(al_str(p)), true);
        } else if (al_is_pair(p) && al_is_sym(al_head(p)) && (!al_is_null(al_head(p)))) {
          return al_put(acc, al_string_downcase(al_str(al_head(p))), true);
        } else {
          return acc;
        }
      }()
    );
  } else if (al_is_sym(ps) && (!al_is_null(ps))) {
    return al_put(acc, al_string_downcase(al_str(ps)), true);
  } else {
    return acc;
  }
}

/// Adds the binder names of a let/let*/par-let binding list (plain or typed binders) to a set.
[[nodiscard]] AlVal xae_smv_bnd_names(auto bnds, auto acc) {
  if (al_is_pair(bnds)) {
    const auto b = al_head(bnds);
    const auto v = [&]() -> AlVal {
      if (al_is_sym(b)) {
        return b;
      } else if (al_is_pair(b)) {
        if (al_is_pair(al_head(b))) {
          return al_head(al_head(b));
        } else {
          return al_head(b);
        }
      } else {
        return nullptr;
      }
    }();
    return xae_smv_bnd_names(
      al_tail(bnds),
      al_if((al_is_sym(v) && (!al_is_null(v))), [&]() { return al_put(acc, al_string_downcase(al_str(v)), true); }, [&]() { return acc; })
    );
  } else {
    return acc;
  }
}

/// Adds every symbol of the patterns of match/recv-match clauses to a set (any of them may be a binder).
[[nodiscard]] AlVal xae_smv_cls_pat_syms(auto cls, auto acc) {
  if (!al_is_pair(cls)) {
    return acc;
  } else if (al_is_pair(al_head(cls))) {
    return xae_smv_cls_pat_syms(
      al_tail(cls),
      xae_smv_pat_syms(al_list(al_head(al_head(cls))), acc)
    );
  } else {
    return xae_smv_cls_pat_syms(al_tail(cls), acc);
  }
}

/// Adds every binder symbol of a pattern tree to a set (skipping types in `(: p T)` and keys/defaults in `(record ...)`).
[[nodiscard]] AlVal xae_smv_pat_syms(auto stk, auto acc) {
  if (al_is_null(stk)) {
    return acc;
  } else if (al_is_pair(al_head(stk))) {
    const auto p = al_head(stk);
    if (al_truthy(xae_t18_ty_pat_p(p))) {
      return xae_smv_pat_syms(
        al_if(al_is_pair(al_tail(p)), [&]() { return al_cons(al_head(al_tail(p)), al_tail(stk)); }, [&]() { return al_tail(stk); }),
        acc
      );
    } else if (al_truthy(xae_t18_rec_pat_p(p))) {
      const auto it = xae_t18_rec_extract_items(al_tail(p), nullptr, nullptr);
      return xae_smv_pat_syms(
        xae_rev_onto(al_tail(it), al_tail(stk)),
        xae_t18_add_binders_set(al_head(it), acc)
      );
    } else {
      return xae_smv_pat_syms(al_cons(al_head(p), al_cons(al_tail(p), al_tail(stk))), acc);
    }
  } else if (al_is_sym(al_head(stk)) && (!al_is_null(al_head(stk)))) {
    return xae_smv_pat_syms(
      al_tail(stk),
      al_put(acc, al_string_downcase(al_str(al_head(stk))), true)
    );
  } else {
    return xae_smv_pat_syms(al_tail(stk), acc);
  }
}

/// Mirrors xa-mac-typed-params: name -> alias-pass type of each `(name T ...)` parameter whose name is not in `rebound`.
[[nodiscard]] AlVal xae_smv_typed_params(auto params, auto rebound, auto acc, auto sub, auto tbl) {
  if (al_is_pair(params)) {
    const auto p = al_head(params);
    return xae_smv_typed_params(
      al_tail(params),
      rebound,
      [&]() -> AlVal {
        if (al_is_pair(p) &&
          al_is_sym(al_head(p)) &&
          (!al_is_null(al_head(p))) &&
          al_is_pair(al_tail(p)) &&
          (!(al_has(rebound, al_string_downcase(al_str(al_head(p))))))) {
          return al_put(acc, al_string_downcase(al_str(al_head(p))), xae_smv_expand_type(al_head(al_tail(p)), sub, tbl));
        } else {
          return acc;
        }
      }(),
      sub,
      tbl
    );
  } else {
    return acc;
  }
}

/// Mirrors xa-mac-def-scope-stbl: the typed parameters a definition body never rebinds (nil when none is typed, so
/// untyped definitions skip the binder scan); `sub` shadows aliases with the definition's own type parameters.
[[nodiscard]] AlVal xae_smv_scope(auto params, auto body, auto sub, auto tbl) {
  const auto typed = xae_smv_typed_params(params, AlMap{}, AlMap{}, sub, tbl);
  if (al_len(typed) == int64_t{0}) {
    return nullptr;
  } else {
    const auto rebound = xae_smv_binders(body, AlMap{});
    if (al_len(rebound) == int64_t{0}) {
      return typed;
    } else {
      return xae_smv_typed_params(params, rebound, AlMap{}, sub, tbl);
    }
  }
}

/// Walks a top-level definition like xa-mac-expand-top-counted: parameter refinement predicates and a return
/// refinement under the definition's type parameters, then the body with its never-rebound typed parameters.
[[nodiscard]] AlVal xae_smv_def(auto f, auto tbl) {
  if (al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_truthy(xae_proper_list_p(f))) {
    const auto hinfo = al_if(al_is_pair(al_head(al_tail(f))), [&]() { return xae_parse_fn_hdr(al_head(al_tail(f))); }, [&]() { return nullptr; });
    const auto fntps = al_if(al_is_null(hinfo), [&]() { return AlMap{}; }, [&]() { return al_at_c<2>(hinfo); });
    const auto params = al_nth(int64_t{2}, f);
    const auto after = al_tail(al_tail(al_tail(f)));
    const auto has_ret = (al_is_pair(after) &&
      al_is_sym(al_head(after)) &&
      al_equal(al_str(al_head(after)), "->") &&
      al_is_pair(al_tail(after)) &&
      al_is_pair(al_tail(al_tail(after))));
    const auto after1 = al_if(al_truthy(has_ret), [&]() { return al_tail(al_tail(after)); }, [&]() { return after; });
    const auto body = [&]() -> AlVal {
      if (al_is_pair(after1) &&
        al_is_pair(al_tail(after1)) &&
        al_truthy(xae_mac_cap_spec_p(al_head(after1)))) {
        return al_tail(after1);
      } else {
        return after1;
      }
    }();
    const auto pctx = std::vector<AlVal>{tbl, fntps, nullptr};
    [[maybe_unused]] const auto _p = xae_smv_walk_param_preds(params, pctx);
    [[maybe_unused]] const auto _r = al_if((al_truthy(has_ret) && al_truthy(xae_mac_ret_refinement_p(al_head(al_tail(after))))), [&]() { return xae_smv_walk(al_head(al_tail(al_head(al_tail(after)))), pctx); }, [&]() { return true; });
    return xae_smv_walk_list(
      body,
      std::vector<AlVal>{
        tbl,
        fntps,
        xae_smv_scope(
          params,
          body,
          xae_smv_id_sub(
            al_if(al_is_null(hinfo), [&]() { return nullptr; }, [&]() { return al_at_c<1>(hinfo); }),
            AlMap{}
          ),
          tbl
        ),
      }
    );
  } else {
    return xae_smv_walk_list(al_tail(f), std::vector<AlVal>{tbl, AlMap{}, nullptr});
  }
}

/// Walks the refinement predicate of every `(name T pred ...)` parameter (xa-mac-rw-param-preds).
[[nodiscard]] AlVal xae_smv_walk_param_preds(auto ps, auto ctx) {
  if (al_is_pair(ps)) {
    if (al_is_pair(al_head(ps)) &&
      al_is_pair(al_tail(al_head(ps))) &&
      al_is_pair(al_tail(al_tail(al_head(ps))))) {
      (void)(xae_smv_walk(al_nth(int64_t{2}, al_head(ps)), ctx));
    } else {
      (void)(true);
    }
    return xae_smv_walk_param_preds(al_tail(ps), ctx);
  } else {
    return true;
  }
}

/// Validates one top-level form as xa-mac-expand-top-counted dispatches it (declarations hold no code to check).
[[nodiscard]] AlVal xae_smv_top_form(auto f, auto tbl) {
  const auto hn = al_if((al_is_pair(f) && al_is_sym(al_head(f))), [&]() { return al_str(al_head(f)); }, [&]() { return ""; });
  if (al_equal(hn, "defstruct") ||
    al_equal(hn, "struct") ||
    al_equal(hn, "data") ||
    al_equal(hn, "export") ||
    al_equal(hn, "type") ||
    al_equal(hn, "extern-c") ||
    al_equal(hn, "export-c") ||
    al_equal(hn, "trait") ||
    al_equal(hn, "impl") ||
    al_equal(hn, "defmacro") ||
    al_equal(hn, "__xa_mod_priv_meta") ||
    al_equal(hn, "__xa_type_meta")) {
    return true;
  } else if (al_equal(hn, "__xa_mod_top")) {
    if (al_is_pair(al_tail(f)) && al_is_pair(al_tail(al_tail(f)))) {
      return xae_smv_walk(al_nth(int64_t{2}, f), std::vector<AlVal>{tbl, AlMap{}, nullptr});
    } else {
      return true;
    }
  } else if (al_equal(hn, "defun") ||
    al_equal(hn, "defun-local") ||
    al_equal(hn, "def") ||
    al_equal(hn, "def-")) {
    return xae_smv_def(f, tbl);
  } else {
    return xae_smv_walk(f, std::vector<AlVal>{tbl, AlMap{}, nullptr});
  }
}

/// Validates every top-level form in order.
[[nodiscard]] AlVal xae_smv_top(auto forms, auto tbl) {
  if (al_is_pair(forms)) {
    (void)(xae_smv_top_form(al_head(forms), tbl));
    return xae_smv_top(al_tail(forms), tbl);
  } else {
    return true;
  }
}

/// Entry point of the static macro-pass validation: builds the struct/ADT table from the expanded program and checks
/// every top-level form before anything is evaluated.
[[nodiscard]] AlVal xae_smv_program(auto forms, auto smap) {
  return xae_smv_top(forms, xae_smv_table(forms, smap));
}

/// A closed CLI program can only obtain a raw wrapper by constructing one, by receiving a wire value,
/// or by evaluating dynamically supplied code. Scan expanded code and its first-class builtin references;
/// any internal builtin alias is conservatively treated as a possible ingress.
// local
[[nodiscard]] bool xae_plain_map_program_p(std::vector<AlVal> stk) {
  if (al_list_empty(stk)) {
    return true;
  } else {
    const auto x = al_head(stk);
    const auto rest = al_tail(stk);
    if (al_is_pair(x)) {
      return xae_plain_map_program_p(al_cons(al_head(x), al_cons(al_tail(x), rest)));
    } else if (al_is_vec(x)) {
      return xae_plain_map_program_p(xae_push_vec_work(x, al_fx_sub(al_len(x), int64_t{1}), rest));
    } else if (al_is_sym(x)) {
      const auto xar_case_k = x;
      if (al_equal(xar_case_k, al_sym("struct")) || al_equal(xar_case_k, al_sym("defstruct")) || al_equal(xar_case_k, al_sym("recv")) || al_equal(xar_case_k, al_sym("recv-timeout")) || al_equal(xar_case_k, al_sym("recv-match")) || al_equal(xar_case_k, al_sym("xa-jit-call"))) {
        return false;
      } else {
        const auto name = al_str(x);
        return ((!((al_len(name) >= int64_t{2}) &&
            (al_at_c<0>(name) == int64_t{95}) &&
            (al_at_c<1>(name) == int64_t{95}))) &&
          xae_plain_map_program_p(rest));
      }
    } else {
      return xae_plain_map_program_p(rest);
    }
  }
}

/// Strips an internal `(__xa_mod_top mod form)` ownership wrapper when present, returning the inner form.
[[nodiscard]] AlVal xae_unwrap_mod_top(auto f) {
  if (al_is_pair(f) &&
    al_is_sym(al_head(f)) &&
    al_equal(al_string_downcase(al_str(al_head(f))), "__xa_mod_top") &&
    al_is_pair(al_tail(f)) &&
    al_is_pair(al_tail(al_tail(f))) &&
    al_is_null(al_tail(al_tail(al_tail(f))))) {
    return al_nth(int64_t{2}, f);
  } else {
    return f;
  }
}

/// Tests whether a program declares any trait or impl at its top level (or inside a `__xa_mod_top` wrapper).
[[nodiscard]] bool xae_has_trait_p(auto forms) {
  if (!al_is_pair(forms)) {
    return false;
  } else if (al_truthy([&]() -> AlVal {
    const auto h = xae_top_head(xae_unwrap_mod_top(al_head(forms)));
    return (al_equal(h, "trait") || al_equal(h, "impl"));
  }())) {
    return true;
  } else {
    return xae_has_trait_p(al_tail(forms));
  }
}

/// Lowercase head name of a top-level form, or "" when it is not a symbol-headed list.
[[nodiscard]] std::string xae_top_head(auto f) {
  if (al_is_pair(f) && al_is_sym(al_head(f)) && (!al_is_null(al_head(f)))) {
    return al_string_downcase(al_str(al_head(f)));
  } else {
    return "";
  }
}

/// Partitions top-level forms into type declarations, traits, and everything else, each kept in source order.
[[nodiscard]] AlVal xae_trait_order_loop(auto forms, auto decls, auto traits, auto rest) {
  if (!al_is_pair(forms)) {
    return al_append(al_reverse(decls), al_append(xae_trait_topo(al_reverse(traits)), al_reverse(rest)));
  } else {
    const auto f = al_head(forms);
    const auto h = xae_top_head(f);
    if (al_equal(h, "struct") ||
      al_equal(h, "defstruct") ||
      al_equal(h, "data") ||
      al_equal(h, "type")) {
      return xae_trait_order_loop(al_tail(forms), al_cons(f, decls), traits, rest);
    } else if (al_equal(h, "trait")) {
      return xae_trait_order_loop(al_tail(forms), decls, al_cons(f, traits), rest);
    } else {
      return xae_trait_order_loop(al_tail(forms), decls, traits, al_cons(f, rest));
    }
  }
}

/// Lowercase name a top-level trait form declares, or "" when its header is malformed (eval reports that).
[[nodiscard]] std::string xae_trait_form_name(auto f) {
  const auto hdr = al_if(al_is_pair(al_tail(f)), [&]() { return al_head(al_tail(f)); }, [&]() { return nullptr; });
  if (al_is_pair(hdr) && al_is_sym(al_head(hdr)) && (!al_is_null(al_head(hdr)))) {
    return al_string_downcase(al_str(al_head(hdr)));
  } else {
    return "";
  }
}

/// Lowercase direct supertrait names of a top-level trait form, read loosely (xae-eval-trait validates the clause).
[[nodiscard]] AlVal xae_trait_form_supers(auto f) {
  const auto body = al_if(al_is_pair(al_tail(f)), [&]() { return al_tail(al_tail(f)); }, [&]() { return nullptr; });
  if (al_is_pair(body) && al_truthy(xae_super_kw_p(al_head(body))) && al_is_pair(al_tail(body))) {
    return xae_trait_entry_names(xae_super_spec_entries(al_head(al_tail(body))), nullptr);
  } else {
    return nullptr;
  }
}

/// Lowercase head names of well-shaped `(Name a)` supertrait entries.
[[nodiscard]] AlVal xae_trait_entry_names(auto es, auto acc) {
  if (!al_is_pair(es)) {
    return al_reverse(acc);
  } else {
    return xae_trait_entry_names(
      al_tail(es),
      [&]() -> AlVal {
        if (al_is_pair(al_head(es)) &&
          al_is_sym(al_head(al_head(es))) &&
          (!al_is_null(al_head(al_head(es))))) {
          return al_cons(al_string_downcase(al_str(al_head(al_head(es)))), acc);
        } else {
          return acc;
        }
      }()
    );
  }
}

/// Maps each trait name to its first declaring form.
[[nodiscard]] AlVal xae_trait_name_map(auto fs, auto acc) {
  if (!al_is_pair(fs)) {
    return acc;
  } else {
    const auto nm = xae_trait_form_name(al_head(fs));
    return xae_trait_name_map(
      al_tail(fs),
      al_if((al_equal(nm, "") || al_has(acc, nm)), [&]() { return acc; }, [&]() { return al_put(acc, nm, al_head(fs)); })
    );
  }
}

/// Renders the supertrait cycle that closes on `nm` from the active visit path (most recent first).
[[nodiscard]] std::string xae_trait_cycle_str(auto path, std::string nm, std::string acc) {
  if (!al_is_pair(path)) {
    return acc;
  } else if (al_equal(al_head(path), nm)) {
    return al_cat(nm, " -> ", acc);
  } else {
    return xae_trait_cycle_str(al_tail(path), nm, al_cat(al_head(path), " -> ", acc));
  }
}

/// Depth-first visit of one trait name: its supertraits are emitted first, and meeting a name already on the visit
/// path is the cycle error. Returns (values done emitted-reversed).
[[nodiscard]] std::tuple<AlVal, AlVal> xae_trait_topo_visit(std::string nm, auto nmap, auto path, auto done, auto acc) {
  if (al_has(done, nm)) {
    return std::make_tuple(done, acc);
  } else if (al_truthy(xae_eff_member_p(nm, path))) {
    return xae_raise(al_cat("Trait error: supertrait cycle: ", xae_trait_cycle_str(path, nm, nm)));
  } else if (!(al_has(nmap, nm))) {
    return std::make_tuple(done, acc);
  } else {
    const auto f = al_get(nmap, nm);
    const auto [d2, a2] = xae_trait_topo_supers(xae_trait_form_supers(f), nmap, al_cons(nm, path), done, acc);
    return std::make_tuple(al_put(d2, nm, true), al_cons(f, a2));
  }
}

/// Visits every supertrait of one trait in declaration order.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_trait_topo_supers(auto sups, auto nmap, auto path, auto done, auto acc) {
  if (!al_is_pair(sups)) {
    return std::make_tuple(done, acc);
  } else {
    const auto [d2, a2] = xae_trait_topo_visit(al_head(sups), nmap, path, done, acc);
    return xae_trait_topo_supers(al_tail(sups), nmap, path, d2, a2);
  }
}

/// Walks the trait forms in source order; a malformed or duplicate declaration is kept in place for eval to reject.
[[nodiscard]] AlVal xae_trait_topo_loop(auto fs, auto nmap, auto done, auto acc) {
  if (!al_is_pair(fs)) {
    return al_reverse(acc);
  } else {
    const auto f = al_head(fs);
    const auto nm = xae_trait_form_name(f);
    if (al_equal(nm, "") || (!(al_eq(al_get(nmap, nm), f)))) {
      return xae_trait_topo_loop(al_tail(fs), nmap, done, al_cons(f, acc));
    } else {
      const auto [d2, a2] = xae_trait_topo_visit(nm, nmap, nullptr, done, acc);
      return xae_trait_topo_loop(al_tail(fs), nmap, d2, a2);
    }
  }
}

/// Orders trait declarations so every supertrait precedes the traits extending it (a stable topological sort that
/// keeps source order otherwise), rejecting a supertrait cycle of any length with the names on the cycle.
[[nodiscard]] AlVal xae_trait_topo(auto fs) {
  return xae_trait_topo_loop(fs, xae_trait_name_map(fs, AlMap{}), AlMap{}, nullptr);
}

/// Gives a trait program the compiler's whole-program view: every struct, ADT, alias and trait is declared before
/// any impl, definition or expression runs, so an impl may precede the trait or type it names, and a trait's
/// methods are checked against every struct and ADT helper. Local binders taking the reserved `__xat_` namespace
/// are refused first, as the compiler refuses them in a trait program. Programs without traits keep their order.
[[nodiscard]] AlVal xae_trait_order(auto forms) {
  if (xae_has_trait_p(forms)) {
    [[maybe_unused]] const auto _lb = xae_xat_chk_locals(forms);
    return xae_trait_order_loop(forms, nullptr, nullptr, nullptr);
  } else {
    return forms;
  }
}

/// Rejects one local binder taking the reserved `__xat_` namespace with the compiler's diagnostic: in the compiled
/// program such a binder would shadow the impl helper or specialization calls Pass B writes inside its scope.
[[nodiscard]] bool xae_xat_bind_chk(auto x) {
  if (al_is_sym(x) &&
    (!al_is_null(x)) &&
    (al_string_find(al_string_downcase(al_str(x)), "__xat_", int64_t{0}) >= int64_t{0})) {
    return al_truthy(xae_raise(al_cat("Trait error: forbidden internal compiler name ", al_string_downcase(al_str(x)), ": the __xat_ prefix is reserved for trait lowering")));
  } else {
    return true;
  }
}

/// Checks a parameter or binder list: plain symbols, `(name type ...)` entries, and a dotted or bare rest symbol.
[[nodiscard]] bool xae_xat_chk_params(auto ps) {
  if (al_is_sym(ps)) {
    return xae_xat_bind_chk(ps);
  } else if (!al_is_pair(ps)) {
    return true;
  } else {
    const auto p = al_head(ps);
    [[maybe_unused]] const auto _c = [&]() -> AlVal {
      if (al_is_sym(p)) {
        return xae_xat_bind_chk(p);
      } else if (al_is_pair(p) && al_is_sym(al_head(p))) {
        return xae_xat_bind_chk(al_head(p));
      } else {
        return true;
      }
    }();
    return xae_xat_chk_params(al_tail(ps));
  }
}

/// Checks `let`-style bindings: `name`, `(name init)` and `((name type) init)`.
[[nodiscard]] bool xae_xat_chk_bnds(auto bs) {
  if (!al_is_pair(bs)) {
    return true;
  } else {
    const auto b = al_head(bs);
    [[maybe_unused]] const auto _c = [&]() -> AlVal {
      if (al_is_sym(b)) {
        return xae_xat_bind_chk(b);
      } else if (al_is_pair(b) && al_is_sym(al_head(b))) {
        return xae_xat_bind_chk(al_head(b));
      } else if (al_is_pair(b) && al_is_pair(al_head(b)) && al_is_sym(al_head(al_head(b)))) {
        return xae_xat_bind_chk(al_head(al_head(b)));
      } else {
        return true;
      }
    }();
    return xae_xat_chk_bnds(al_tail(bs));
  }
}

/// Checks every symbol a `match` pattern binds (quoted literals excepted).
[[nodiscard]] bool xae_xat_chk_pat(auto stk) {
  if (!al_is_pair(stk)) {
    return true;
  } else {
    const auto p = al_head(stk);
    if (al_is_sym(p)) {
      (void)(xae_xat_bind_chk(p));
      return xae_xat_chk_pat(al_tail(stk));
    } else if (al_is_pair(p) &&
      al_truthy([&]() -> AlVal {
        const auto ph = xae_top_head(p);
        return (al_equal(ph, "quote") || al_equal(ph, "quasiquote"));
      }())) {
      return xae_xat_chk_pat(al_tail(stk));
    } else if (al_is_pair(p)) {
      return xae_xat_chk_pat(al_cons(al_head(p), al_cons(al_tail(p), al_tail(stk))));
    } else {
      return xae_xat_chk_pat(al_tail(stk));
    }
  }
}

/// Checks the pattern of every clause of a `match` / `recv-match`.
[[nodiscard]] bool xae_xat_chk_clauses(auto cls) {
  if (!al_is_pair(cls)) {
    return true;
  } else {
    [[maybe_unused]] const auto _p = (al_is_pair(al_head(cls)) ? xae_xat_chk_pat(al_list(al_head(al_head(cls)))) : true);
    return xae_xat_chk_clauses(al_tail(cls));
  }
}

/// Pushes the initializer expressions of `let`-style bindings onto a worklist.
[[nodiscard]] AlVal xae_xat_bnd_inits(auto bs, auto stk) {
  if (!al_is_pair(bs)) {
    return stk;
  } else if (al_is_pair(al_head(bs)) && al_is_pair(al_tail(al_head(bs)))) {
    return xae_xat_bnd_inits(al_tail(bs), al_append(al_tail(al_head(bs)), stk));
  } else {
    return xae_xat_bnd_inits(al_tail(bs), stk);
  }
}

/// Pushes the refinement predicates of `(x T pred)` parameters onto a worklist.
[[nodiscard]] AlVal xae_xat_push_param_preds(auto ps, auto stk) {
  if (!al_is_pair(ps)) {
    return stk;
  } else if (al_is_pair(al_head(ps)) &&
    al_is_pair(al_tail(al_head(ps))) &&
    al_is_pair(al_tail(al_tail(al_head(ps))))) {
    return xae_xat_push_param_preds(al_tail(ps), al_append(al_tail(al_tail(al_head(ps))), stk));
  } else {
    return xae_xat_push_param_preds(al_tail(ps), stk);
  }
}

/// Checks the binders of every `match` / `recv-match` clause pattern and pushes each clause's guard and body
/// expressions onto a worklist.
[[nodiscard]] AlVal xae_xat_cls_exprs(auto cls, auto stk) {
  if (!al_is_pair(cls)) {
    return stk;
  } else if (al_is_pair(al_head(cls))) {
    [[maybe_unused]] const auto _p = xae_xat_chk_pat(al_list(al_head(al_head(cls))));
    return xae_xat_cls_exprs(al_tail(cls), al_append(al_tail(al_head(cls)), stk));
  } else {
    return xae_xat_cls_exprs(al_tail(cls), stk);
  }
}

/// Walks a trait program (a worklist of forms) structurally, checking the binders of every `let`, `let*`,
/// `par-let`, `lambda`, `bind`, `mv-let`, definition parameter and `match` / `recv-match` pattern, and walking
/// initializers, refinements, guards and bodies as expressions; quoted data is skipped. Mirrors the binders the
/// compiler's Pass B checks.
[[nodiscard]] bool xae_xat_chk_locals(auto stk) {
  if (!al_is_pair(stk)) {
    return true;
  } else {
    const auto f = al_head(stk);
    const auto rem = al_tail(stk);
    if (!al_is_pair(f)) {
      return xae_xat_chk_locals(rem);
    } else {
      const auto h = xae_top_head(f);
      const auto args = al_if(al_truthy(xae_proper_list_p(f)), [&]() { return al_tail(f); }, [&]() { return nullptr; });
      if (al_equal(h, "quote") || al_equal(h, "quasiquote")) {
        return xae_xat_chk_locals(rem);
      } else if (al_equal(h, "let") || al_equal(h, "let*") || al_equal(h, "par-let")) {
        [[maybe_unused]] const auto _b = (al_is_pair(args) ? xae_xat_chk_bnds(al_head(args)) : true);
        return xae_xat_chk_locals(al_if(al_is_pair(args), [&]() { return xae_xat_bnd_inits(al_head(args), al_append(al_tail(args), rem)); }, [&]() { return rem; }));
      } else if (al_equal(h, "lambda") || al_equal(h, "bind") || al_equal(h, "mv-let")) {
        [[maybe_unused]] const auto _b = (al_is_pair(args) ? xae_xat_chk_params(al_head(args)) : true);
        return xae_xat_chk_locals(al_if(al_is_pair(args), [&]() { return xae_xat_push_param_preds(al_head(args), al_append(al_tail(args), rem)); }, [&]() { return rem; }));
      } else if (al_equal(h, "def") ||
        al_equal(h, "def-") ||
        al_equal(h, "defun") ||
        al_equal(h, "defun-local")) {
        if (al_is_pair(args) && al_is_pair(al_tail(args))) {
          [[maybe_unused]] const auto _b = xae_xat_chk_params(al_head(al_tail(args)));
          return xae_xat_chk_locals(xae_xat_push_param_preds(al_head(al_tail(args)), al_append(al_tail(al_tail(args)), rem)));
        } else {
          return xae_xat_chk_locals(rem);
        }
      } else if (al_equal(h, "match")) {
        return xae_xat_chk_locals(al_if(al_is_pair(args), [&]() { return al_cons(al_head(args), xae_xat_cls_exprs(al_tail(args), rem)); }, [&]() { return rem; }));
      } else if (al_equal(h, "recv-match")) {
        return xae_xat_chk_locals(xae_xat_cls_exprs(args, rem));
      } else {
        return xae_xat_chk_locals(al_append(al_if(al_truthy(xae_proper_list_p(f)), [&]() { return f; }, [&]() { return nullptr; }), rem));
      }
    }
  }
}

/// Lowercase names of the top-level `defmacro` forms of a program (unwrapping `__xa_mod_top`).
[[nodiscard]] AlVal xae_trait_macro_names(auto forms, auto acc) {
  if (!al_is_pair(forms)) {
    return acc;
  } else {
    const auto f = xae_unwrap_mod_top(al_head(forms));
    if (al_equal(xae_top_head(f), "defmacro") &&
      al_is_pair(al_tail(f)) &&
      al_is_sym(al_head(al_tail(f))) &&
      (!al_is_null(al_head(al_tail(f))))) {
      return xae_trait_macro_names(
        al_tail(forms),
        al_put(acc, al_string_downcase(al_str(al_head(al_tail(f)))), true)
      );
    } else {
      return xae_trait_macro_names(al_tail(forms), acc);
    }
  }
}

/// First method of one trait body (signatures and default methods, a `:super` clause skipped) named like a macro,
/// as `(method . trait)`, or nil.
[[nodiscard]] AlVal xae_trait_macro_hit_ms(auto ms0, std::string tlow, auto mset) {
  return xae_trait_macro_hit_l(xae_trait_body_items(ms0), tlow, mset);
}

/// Spine walk of xae-trait-macro-hit-ms over the method items.
[[nodiscard]] AlVal xae_trait_macro_hit_l(auto ms, std::string tlow, auto mset) {
  const auto h = al_if(al_is_pair(ms), [&]() { return xae_trait_item_head(al_head(ms)); }, [&]() { return nullptr; });
  if (!al_is_pair(ms)) {
    return nullptr;
  } else if (al_is_sym(h) && (!al_is_null(h)) && al_has(mset, al_string_downcase(al_str(h)))) {
    return al_cons(al_string_downcase(al_str(h)), tlow);
  } else {
    return xae_trait_macro_hit_l(al_tail(ms), tlow, mset);
  }
}

/// Rejects a trait method named like a user macro before the macros expand, with the compiler's diagnostic: the
/// macro would silently rewrite every call of the method into its expansion.
[[nodiscard]] bool xae_trait_chk_macros(auto forms, auto mset) {
  if (!al_is_pair(forms)) {
    return true;
  } else {
    const auto f = xae_unwrap_mod_top(al_head(forms));
    if (al_equal(xae_top_head(f), "trait") &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_head(al_tail(f))) &&
      al_is_sym(al_head(al_head(al_tail(f))))) {
      const auto hit = xae_trait_macro_hit_ms(
        al_tail(al_tail(f)),
        al_string_downcase(al_str(al_head(al_head(al_tail(f))))),
        mset
      );
      if (al_is_null(hit)) {
        return xae_trait_chk_macros(al_tail(forms), mset);
      } else {
        return al_truthy(xae_raise(al_cat("Trait error: method ", al_head(hit), " of trait ", al_tail(hit), " collides with the definition of ", al_head(hit), " in this unit")));
      }
    } else {
      return xae_trait_chk_macros(al_tail(forms), mset);
    }
  }
}

/// Rejects any top-level `trait` whose method name is bound by an unqualified top-level `(import ...)` in `unqual`.
[[nodiscard]] bool xae_trait_chk_unqual_imports(auto forms, auto unqual) {
  if ((!al_is_pair(forms)) || (al_len(unqual) == int64_t{0})) {
    return true;
  } else {
    const auto f = xae_unwrap_mod_top(al_head(forms));
    if (al_equal(xae_top_head(f), "trait") &&
      al_is_pair(al_tail(f)) &&
      al_is_pair(al_head(al_tail(f))) &&
      al_is_sym(al_head(al_head(al_tail(f))))) {
      const auto hit = xae_trait_macro_hit_ms(
        al_tail(al_tail(f)),
        al_string_downcase(al_str(al_head(al_head(al_tail(f))))),
        unqual
      );
      if (al_is_null(hit)) {
        return xae_trait_chk_unqual_imports(al_tail(forms), unqual);
      } else {
        const auto qn = al_tail(al_get(unqual, al_head(hit)));
        return al_truthy(xae_raise(al_cat("Trait error: method ", al_head(hit), " of trait ", al_tail(hit), " collides with imported ", qn, " in this unit")));
      }
    } else {
      return xae_trait_chk_unqual_imports(al_tail(forms), unqual);
    }
  }
}

/// Every lowercase symbol of a work list of forms (vectors included), as a set (the compiler's `xa-mpm-sym-set-loop`).
[[nodiscard]] XaeStrSet xae_sym_set_loop(std::vector<AlVal> stk, XaeStrSet acc) {
  if (al_list_empty(stk)) {
    return acc;
  } else {
    const auto x = al_head(stk);
    const auto rem = al_tail(stk);
    if (al_is_sym(x)) {
      return xae_sym_set_loop(
        rem,
        al_if(al_is_null(x), [&]() { return acc; }, [&]() { return al_put(acc, al_string_downcase(al_str(x)), true); })
      );
    } else if (al_is_pair(x)) {
      return xae_sym_set_loop(al_cons(al_head(x), al_cons(al_tail(x), rem)), acc);
    } else if (al_is_vec(x)) {
      return xae_sym_set_loop(xae_push_vec_work(x, al_fx_sub(al_len(x), int64_t{1}), rem), acc);
    } else {
      return xae_sym_set_loop(rem, acc);
    }
  }
}

/// Full program pipeline: normalize f64 lits, prevalidate, expand modules & macros, enforce privacy, prescan types, run the
/// compiler's static macro-pass checks (match/recv-match/typed binders, dead code included), and eval.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_eval_program(auto forms0, auto genv) {
  const auto forms0a = xae_t18c_erase_forms(xae_norm_f64_lits(forms0), nullptr);
  [[maybe_unused]] const auto _pgdm = xae_mac_chk_progn_defmacro(xae_mac_tag_forms(forms0a, nullptr, nullptr));
  [[maybe_unused]] const auto _nxam = al_if(al_truthy(xae_has_defmacro_p(forms0a)), [&]() { return xae_mac_chk_no_xam(forms0a); }, [&]() { return true; });
  const auto hasmac = xae_has_defmacro_p(forms0a);
  [[maybe_unused]] const auto _pv0 = al_if(al_truthy(hasmac), [&]() { return xae_pvi_forms(forms0a); }, [&]() { return xae_prevalidate(forms0a); });
  const auto forms = xae_t21a_desugar_forms(forms0a);
  const auto hasm = xae_mod_has_forms_p(forms);
  const auto mres = al_if(al_truthy(hasm), [&]() { return xae_expand_modules_with_privs_u(forms); }, [&]() { return std::vector<AlVal>{forms, AlMap{}, AlMap{}, AlMap{}, AlMap{}}; });
  const auto expanded0 = al_at_c<0>(mres);
  const auto privmap = al_at_c<1>(mres);
  const auto unqual = al_at_c<2>(mres);
  const auto authcounts = al_at_c<3>(mres);
  [[maybe_unused]] const auto _pchk0 = al_if((al_truthy(hasm) || (al_len(privmap) > int64_t{0})), [&]() { return xae_mod_chk_all_privs_pre(expanded0, privmap); }, [&]() { return true; });
  [[maybe_unused]] const auto _tic = (((al_len(unqual) > int64_t{0}) && xae_has_trait_p(expanded0)) ? xae_trait_chk_unqual_imports(expanded0, unqual) : true);
  const auto scope = al_if((al_truthy(hasm) && (al_len(al_at_c<4>(mres)) > int64_t{0})), [&]() { return xae_mod_scope_binds_all(forms, al_at_c<4>(mres), AlMap{}); }, [&]() { return AlMap{}; });
  [[maybe_unused]] const auto _msc = al_if(xae_has_trait_p(forms), [&]() { return xae_mod_chk_scope_binds(forms, scope); }, [&]() { return true; });
  [[maybe_unused]] const auto _tmac = ((al_truthy(hasmac) && xae_has_trait_p(expanded0)) ? xae_trait_chk_macros(expanded0, xae_trait_macro_names(expanded0, AlMap{})) : true);
  const auto [expanded1, authcounts2] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_truthy(xae_has_defmacro_p(expanded0))) {
      const auto [wout, wac] = xae_mac_run_waves_acc(
        expanded0,
        (xae_mac_max_mg(al_list(expanded0), int64_t{0}) + int64_t{1}),
        int64_t{0},
        AlMap{},
        unqual,
        privmap,
        hasm,
        authcounts
      );
      return std::make_tuple(xae_norm_f64_lits(wout), wac);
    } else {
      return std::make_tuple(expanded0, authcounts);
    }
  }();
  [[maybe_unused]] const auto _mscw = al_if((al_len(scope) > int64_t{0}), [&]() { return xae_mod_chk_scope_binds(expanded1, scope); }, [&]() { return true; });
  const auto stripped = al_if((al_truthy(hasm) || (al_len(privmap) > int64_t{0})), [&]() { return xae_mh_strip_loop(expanded1, nullptr); }, [&]() { return expanded1; });
  [[maybe_unused]] const auto _gcol = al_if((al_truthy(hasm) || (al_len(privmap) > int64_t{0})), [&]() { return xae_mod_chk_gen_collisions(stripped, AlMap{}); }, [&]() { return true; });
  [[maybe_unused]] const auto _tpd = xae_chk_top_progn_decls(stripped, xae_top_def_names(stripped, AlMap{}));
  const auto expanded_pre = al_if((al_truthy(hasm) || (al_len(privmap) > int64_t{0})), [&]() { return xae_mod_enforce_privs_loop(stripped, privmap, true, authcounts2, nullptr); }, [&]() { return expanded1; });
  [[maybe_unused]] const auto _pv1 = al_if(al_truthy(hasmac), [&]() { return xae_prevalidate(expanded_pre); }, [&]() { return true; });
  const auto expanded = al_if(al_truthy(hasmac), [&]() { return xae_t21a_desugar_forms(expanded_pre); }, [&]() { return expanded_pre; });
  const auto smap1 = xae_t15_prescan_assocs(
    expanded,
    xae_prescan_type_decls_loop(expanded, xae_genv_structs(genv))
  );
  [[maybe_unused]] const auto _smv = xae_smv_program(expanded, smap1);
  [[maybe_unused]] const auto _tchk = xae_validate_top_types(expanded, smap1);
  [[maybe_unused]] const auto _t21h = xae_t21a_chk_helper_redefs(expanded, smap1);
  [[maybe_unused]] const auto _t12 = xae_t12_static_program(expanded, smap1, privmap);
  const auto expanded_t15 = xae_t15_static_and_rewrite(expanded, smap1);
  const auto smap1d = xae_xat_prescan_defs(expanded_t15, smap1);
  const auto ntr = xae_t21n_rewrite(expanded_t15, smap1);
  const auto g1 = xae_genv_with_structs(
    genv,
    al_if(al_is_null(al_at_c<1>(ntr)), [&]() { return smap1d; }, [&]() { return al_put(smap1d, al_sym("__t21n_dflt"), al_at_c<1>(ntr)); })
  );
  const auto eval_forms = al_if(al_truthy(xae_genv_ctr(genv)), [&]() { return xae_t12e_wr_program(al_at_c<0>(ntr), smap1); }, [&]() { return al_at_c<0>(ntr); });
  const auto g2 = al_if(al_eq(al_at_c<17>(genv), al_sym("check-maps")), [&]() { return al_put(g1, int64_t{17}, al_sym("plain-maps")); }, [&]() { return g1; });
  const auto [v, ng] = xae_eval_forms_loop(xae_trait_order(eval_forms), g2, nullptr);
  const auto smap2 = xae_genv_structs(ng);
  (void)(xae_impl_chk_pending(
    al_reverse(al_map_get_or(smap2, al_sym("__xat_pending_sup"), nullptr)),
    smap2
  ));
  (void)(xae_t15_chk_pending(
    al_reverse(al_map_get_or(smap2, al_sym("__xat_t15_pending"), nullptr)),
    smap2
  ));
  if ((!(al_is_null(al_get(smap2, al_sym("__xat_any_gen"))))) ||
    (!(al_is_null(al_get(smap2, al_sym("__xat_any_trait")))))) {
    (void)(xae_xat_audit_program(expanded_t15, smap2));
  } else {
    (void)(true);
  }
  (void)(xae_t18b_audit_program(expanded_t15, smap2));
  return std::make_tuple(v, ng);
}

/// Builtin handler for xa-jit-call evaluating forms in a fresh isolated env and invoking only a newly defined user closure.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_b_xa_jit_call(auto args, auto genv) {
  (void)(xae_arity3(args, "xa-jit-call"));
  const auto forms = al_head(args);
  const auto fn_name = xae_expect_str(al_head(al_tail(args)), "xa-jit-call");
  const auto call_args = al_nth(int64_t{2}, args);
  (void)(xae_check_proper_list(forms, "xa-jit-call"));
  (void)(xae_check_proper_list(call_args, "xa-jit-call"));
  const auto jit_env0 = xae_genv_with_nest_try(
    xae_genv_with_try_depth(xae_make_env(), xae_genv_try_depth(genv)),
    xae_genv_nest_try(genv)
  );
  const auto fn_sym = al_sym(fn_name);
  const auto bm0 = xae_genv_bindings(jit_env0);
  const auto pre_val = al_map_get_or(bm0, fn_sym, xae_ok_sentinel);
  const auto [_res, jit_env1] = xae_eval_program(forms, jit_env0);
  const auto bm1 = xae_genv_bindings(jit_env1);
  if (!(al_has(bm1, fn_sym))) {
    return xae_raise(al_cat("Unknown user function in xa-jit-call: ", fn_name));
  } else {
    const auto fn = al_get(bm1, fn_sym);
    if (al_eq(fn, pre_val) ||
      (!al_truthy(functionp(fn))) ||
      (!(al_eq(al_at_c<0>(fn()), al_sym("xae-clo")) ||
        al_eq(al_at_c<0>(fn()), al_sym("xae-raw-ctor"))))) {
      return xae_raise(al_cat("Unknown user function in xa-jit-call: ", fn_name));
    } else {
      const auto [cres, _jit_env2] = xae_apply_tail(fn, call_args, jit_env1);
      return xae_single(cres);
    }
  }
}

[[maybe_unused]] static const int xar_init_135 = []() -> int {
  (void)(xae_def_b_cap(xae_b_sys_argv, "sys-argv", _bangio, sys_argv));
  return 0;
}();

[[maybe_unused]] static const int xar_init_136 = []() -> int {
  (void)(xae_def_b_cap(xae_b_sys_stat, "sys-stat", _bangfs_ro, sys_stat, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_137 = []() -> int {
  (void)(xae_def_b_cap(xae_b_sys_lstat, "sys-lstat", _bangfs_ro, sys_lstat, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_138 = []() -> int {
  (void)(xae_def_b_cap(xae_b_sys_readlink, "sys-readlink", _bangfs_ro, sys_readlink, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_139 = []() -> int {
  (void)(xae_def_b_cap(xae_b_sys_getcwd, "sys-getcwd", _bangfs_ro, sys_getcwd));
  return 0;
}();

[[maybe_unused]] static const int xar_init_140 = []() -> int {
  (void)(xae_def_b_cap(xae_b_sys_mkdir, "sys-mkdir", _bangfs, sys_mkdir, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_141 = []() -> int {
  (void)(xae_def_b_cap(xae_b_sys_rename, "sys-rename", _bangfs, sys_rename, str, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_142 = []() -> int {
  (void)(xae_def_b_cap(xae_b_sys_unlink, "sys-unlink", _bangfs, sys_unlink, str));
  return 0;
}();

[[maybe_unused]] static const int xar_init_143 = []() -> int {
  (void)(xae_def_b_cap(xae_b_sys_time_ns, "sys-time-ns", _bangio, sys_time_ns));
  return 0;
}();

[[maybe_unused]] static const int xar_init_144 = []() -> int {
  (void)(xae_def_b_cap(xae_b_sys_wall_seconds, "sys-wall-seconds", _bangio, sys_wall_seconds));
  return 0;
}();

[[maybe_unused]] static const int xar_init_145 = []() -> int {
  (void)(xae_def_b_cap(xae_b_sys_readdir, "sys-readdir", _bangfs_ro, sys_readdir, str));
  return 0;
}();

/// Builtin handler for sys-exec delegating stdin and argv validation to the host runtime so every error message
/// (Expected string, Expected pair, NUL byte, argv over 1048576 entries or 16 MiB) is byte-identical to the compiled
/// backends, which check stdin first; it also walks a long argv once instead of twice.
// effects: !exec
[[nodiscard]] AlVal xae_b_sys_exec(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "sys-exec"));
  return al_sys_exec(al_head(args), al_head(al_tail(args)));
}

/// Builtin handler for proc-spawn delegating argv validation to the host runtime so every error message (Expected pair,
/// Expected string, NUL byte, argv over 1048576 entries or 16 MiB) is byte-identical to the compiled backends.
// effects: !exec
[[nodiscard]] AlVal xae_b_proc_spawn(auto args, [[maybe_unused]] auto genv) {
  return proc_spawn(xae_arity1(args, "proc-spawn"));
}

/// Builtin handler for proc-write delegating to the host runtime, which validates the handle before the data argument
/// exactly like the compiled backends (binary-safe string write, or nil to close the child's stdin).
// effects: !exec
[[nodiscard]] AlVal xae_b_proc_write(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "proc-write"));
  return proc_write(al_head(args), al_head(al_tail(args)));
}

/// Builtin handler for proc-read-line reading one dynamic newline-delimited line from child stdout.
// effects: !exec
[[nodiscard]] AlVal xae_b_proc_read_line(auto args, [[maybe_unused]] auto genv) {
  const auto h = xae_arity1(args, "proc-read-line");
  return proc_read_line(h);
}

/// Builtin handler for proc-wait closing stdin, draining stdout to EOF, reaping the child, and returning normalized exit status.
// effects: !exec
[[nodiscard]] AlVal xae_b_proc_wait(auto args, [[maybe_unused]] auto genv) {
  const auto h = xae_arity1(args, "proc-wait");
  return proc_wait(h);
}

/// Sequentially evaluates pmap over a proper list under the non-tail task barrier, preserving compiled error parity.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_pmap_loop(auto fn, auto xs, auto genv, auto acc) {
  if (al_is_null(xs)) {
    return std::make_tuple(al_reverse(acc), genv);
  } else if (al_is_pair(xs)) {
    const auto [v, ng] = xae_apply_task_nt(fn, al_list(al_head(xs)), genv);
    return xae_pmap_loop(fn, al_tail(xs), ng, al_cons(v, acc));
  } else {
    return xae_raise("Expected pair");
  }
}

/// Builtin handler for pmap: rejects a non-callable (or future) function, then, like compiled code, raises "Expected pair"
/// for anything but a proper list before any element runs.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_b_pmap(auto args, auto genv) {
  (void)(xae_arity2(args, "pmap"));
  const auto fn = al_head(args);
  const auto xs = al_head(al_tail(args));
  if ((!al_truthy(functionp(fn))) || al_truthy(xae_futurep(fn))) {
    return xae_raise("Not callable");
  } else if (xae_proper_list_len_loop(xs, int64_t{0}) < int64_t{0}) {
    return xae_raise("Expected pair");
  } else {
    return xae_pmap_loop(fn, xs, genv, nullptr);
  }
}

/// Builtin handler for force evaluating a future thunk under the task barrier and memoizing the result by future id.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_b_force(auto args, auto genv) {
  const auto f = xae_arity1(args, "force");
  if (al_truthy(xae_futurep(f))) {
    const auto desc = f();
    const auto thunk = al_at_c<1>(desc);
    const auto fid = al_vec_get_or(desc, int64_t{2}, int64_t{-1});
    const auto fc = xae_genv_fcache(genv);
    const auto cmap = al_tail(fc);
    if ((fid >= int64_t{0}) && al_has(cmap, fid)) {
      return std::make_tuple(al_get(cmap, fid), genv);
    } else {
      const auto [v, ng] = xae_apply_task(thunk, nullptr, genv);
      const auto sv = xae_single(v);
      const auto fc2 = xae_genv_fcache(ng);
      const auto ng2 = al_if((fid >= int64_t{0}), [&]() { return xae_genv_with_fcache(ng, al_cons(al_head(fc2), al_put(al_tail(fc2), fid, sv))); }, [&]() { return ng; });
      return std::make_tuple(sv, ng2);
    }
  } else {
    return xae_raise(al_cat("force expects future, got ", xae_format_sexp(f)));
  }
}

[[maybe_unused]] static const int xar_init_154 = []() -> int {
  (void)(xae_def_b(xae_b_futurep, "futurep", xae_futurep, any));
  return 0;
}();

/// Maps a callable across vector elements under the task barrier, returning a new immutable vector. Each element call
/// is non-tail (`xae-apply-task-nt`, like `pmap`): a typed callee's `-> T` checks its own element result, never the
/// enclosing definition's pending typed tail return (that is the result vector).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_pmap_vec_loop(auto fn, auto v, auto i, auto n, auto genv, auto acc) {
  if (i >= n) {
    return std::make_tuple(al_vec_from_list(al_reverse(acc)), genv);
  } else {
    const auto [val, ng] = xae_apply_task_nt(fn, al_list(al_at(v, i)), genv);
    return xae_pmap_vec_loop(fn, v, al_fx_add(i, int64_t{1}), n, ng, al_cons(val, acc));
  }
}

/// Builtin handler for pmap-vec validating callable and boxed-vector arguments (rejecting raw structs for AOT parity) before task-isolated mapping.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_b_pmap_vec(auto args, auto genv) {
  (void)(xae_arity2(args, "pmap-vec"));
  const auto fn = al_head(args);
  const auto v = al_head(al_tail(args));
  if ((!al_truthy(functionp(fn))) || al_truthy(xae_futurep(fn))) {
    return xae_raise("Not callable");
  } else if (!al_truthy(xae_plain_vec_p(v))) {
    return xae_raise("Runtime type error");
  } else {
    return xae_pmap_vec_loop(fn, v, int64_t{0}, al_len(v), genv, nullptr);
  }
}

/// Evaluates one pfold element by applying fn then combine under the task barrier, both non-tail so a typed callee's
/// `-> T` checks its own result rather than joining the caller's pending typed tail return.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_pfold_step(auto fn, auto combine, auto el, auto acc, auto genv) {
  const auto [mapped, ng1] = xae_apply_task_nt(fn, al_list(el), genv);
  const auto [nacc, ng2] = xae_apply_task_nt(combine, al_list(acc, mapped), ng1);
  return std::make_tuple(nacc, ng2);
}

/// Folds a proper list left-to-right with xae-pfold-step under the task barrier.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_pfold_list_loop(auto fn, auto combine, auto xs, auto acc, auto genv) {
  if (al_is_null(xs)) {
    return std::make_tuple(acc, genv);
  } else if (al_is_pair(xs)) {
    const auto [nacc, ng] = xae_pfold_step(fn, combine, al_head(xs), acc, genv);
    return xae_pfold_list_loop(fn, combine, al_tail(xs), nacc, ng);
  } else {
    return xae_raise("pfold expects proper list");
  }
}

/// Reads element i from a generic or packed typed vector (vec, i64, f64, f32, i32, u8) for pfold.
[[nodiscard]] AlVal xae_pfold_elem(auto coll, auto kind, auto i) {
  const auto xar_case_k = kind;
  if (al_equal(xar_case_k, al_sym("vec"))) {
    return al_at(coll, i);
  } else if (al_equal(xar_case_k, al_sym("i64"))) {
    return al_vec_ref(coll, i);
  } else if (al_equal(xar_case_k, al_sym("f64"))) {
    return al_vec_ref(coll, i);
  } else if (al_equal(xar_case_k, al_sym("f32"))) {
    return al_vec_ref(coll, i);
  } else if (al_equal(xar_case_k, al_sym("i32"))) {
    return al_vec_ref(coll, i);
  } else {
    return al_vec_ref(coll, i);
  }
}

/// Folds a contiguous chunk [i, n) of an indexed collection using xae-pfold-step.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_pfold_idx_loop(auto fn, auto combine, auto coll, auto kind, auto i, auto n, auto acc, auto genv) {
  if (i >= n) {
    return std::make_tuple(acc, genv);
  } else {
    const auto [nacc, ng] = xae_pfold_step(fn, combine, xae_pfold_elem(coll, kind, i), acc, genv);
    return xae_pfold_idx_loop(fn, combine, coll, kind, al_fx_add(i, int64_t{1}), n, nacc, ng);
  }
}

/// Computes the chunk count floor(n/32) clamped to [1, 4096], matching the compiled runtime's pfold reduction tree.
[[nodiscard]] AlVal xae_pfold_k(auto n) {
  const auto k = al_div(n, int64_t{32});
  if (k < int64_t{1}) {
    return int64_t{1};
  } else if (k > int64_t{4096}) {
    return int64_t{4096};
  } else {
    return k;
  }
}

/// Reduces chunks independently from init and merges chunk totals with combine to mirror compiled pfold associativity.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_pfold_chunks(auto fn, auto combine, auto init, auto coll, auto kind, auto n, auto k, auto j, auto lo, auto total, auto genv) {
  if (j >= k) {
    return std::make_tuple(total, genv);
  } else {
    const auto hi = al_div(((j + int64_t{1}) * n), k);
    const auto [r, g1] = xae_pfold_idx_loop(fn, combine, coll, kind, lo, hi, init, genv);
    if (j == int64_t{0}) {
      return xae_pfold_chunks(fn, combine, init, coll, kind, n, k, (j + int64_t{1}), hi, r, g1);
    } else {
      const auto [nt, g2] = xae_apply_task_nt(combine, al_list(total, xae_single(r)), g1);
      return xae_pfold_chunks(fn, combine, init, coll, kind, n, k, (j + int64_t{1}), hi, nt, g2);
    }
  }
}

/// Dispatches chunked pfold reduction over an indexed collection, returning init directly when empty.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_pfold_run(auto fn, auto combine, auto init, auto coll, auto kind, auto n, auto genv) {
  if (n <= int64_t{0}) {
    return std::make_tuple(init, genv);
  } else {
    return xae_pfold_chunks(
      fn,
      combine,
      init,
      coll,
      kind,
      n,
      xae_pfold_k(n),
      int64_t{0},
      int64_t{0},
      nullptr,
      genv
    );
  }
}

/// Builtin handler for pfold validating callables and dispatching across vec, packed vectors, and proper lists; as in
/// compiled code an improper list raises "Expected pair" and any other collection "Runtime type error".
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_b_pfold(auto args, auto genv) {
  (void)(xae_arity4(args, "pfold"));
  const auto fn = al_head(args);
  const auto combine = al_head(al_tail(args));
  const auto init = al_nth(int64_t{2}, args);
  const auto coll = al_nth(int64_t{3}, args);
  if ((!al_truthy(functionp(fn))) || al_truthy(xae_futurep(fn))) {
    return xae_raise("Not callable");
  } else if ((!al_truthy(functionp(combine))) || al_truthy(xae_futurep(combine))) {
    return xae_raise("Not callable");
  } else if (al_truthy(xae_raw_struct_p(coll))) {
    return xae_raise("Runtime type error");
  } else if (al_truthy(xae_vecp(coll))) {
    return xae_pfold_run(fn, combine, init, coll, al_sym("vec"), al_len(coll), genv);
  } else if (al_is_vec(coll)) {
    return xae_pfold_run(fn, combine, init, coll, al_sym("i64"), al_len(coll), genv);
  } else if (al_is_vec(coll)) {
    return xae_pfold_run(fn, combine, init, coll, al_sym("f32"), al_len(coll), genv);
  } else if (al_is_vec(coll)) {
    return xae_pfold_run(fn, combine, init, coll, al_sym("i32"), al_len(coll), genv);
  } else if (al_is_vec(coll)) {
    return xae_pfold_run(fn, combine, init, coll, al_sym("u8"), al_len(coll), genv);
  } else if (al_is_vec(coll)) {
    return xae_pfold_run(fn, combine, init, coll, al_sym("f64"), al_len(coll), genv);
  } else if (al_is_null(coll) || al_is_pair(coll)) {
    if (xae_proper_list_len_loop(coll, int64_t{0}) < int64_t{0}) {
      return xae_raise("Expected pair");
    } else {
      return xae_pfold_run(
        fn,
        combine,
        init,
        al_vec_from_list(coll),
        al_sym("vec"),
        al_len(coll),
        genv
      );
    }
  } else {
    return xae_raise("Runtime type error");
  }
}

/// Scan only after native-style fixnum checks (scanner positions are clamped, not bounds-checked).
[[nodiscard]] AlVal xae_b_byte_scan(auto args, auto name, auto op) {
  (void)(xae_arity2(args, name));
  const auto s = xae_expect_str(al_head(args), name);
  const auto i = al_head(al_tail(args));
  if (al_is_int(i) && al_truthy(xae_fix61p(i))) {
    return op(s, i);
  } else {
    return xae_raise("Index out of bounds");
  }
}

/// Dispatch the ASCII-whitespace scanner with native offset errors.
[[nodiscard]] AlVal xae_b_bytes_skip_ws(auto args, [[maybe_unused]] auto genv) {
  return xae_b_byte_scan(args, "bytes-skip-ws", bytes_skip_ws);
}

/// Dispatch the atom-delimiter scanner with native offset errors.
[[nodiscard]] AlVal xae_b_bytes_scan_atom(auto args, [[maybe_unused]] auto genv) {
  return xae_b_byte_scan(args, "bytes-scan-atom", bytes_scan_atom);
}

/// Check both fixnum arguments before searching; a valid fixnum needle is masked to a byte.
[[nodiscard]] AlVal xae_b_bytes_find_byte(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity3(args, "bytes-find-byte"));
  const auto s = xae_expect_str(al_head(args), "bytes-find-byte");
  const auto i = al_head(al_tail(args));
  const auto b = al_nth(int64_t{2}, args);
  if (al_is_int(i) && al_truthy(xae_fix61p(i)) && al_is_int(b) && al_truthy(xae_fix61p(b))) {
    return al_bytes_find_byte(s, i, b);
  } else {
    return xae_raise("Index out of bounds");
  }
}

/// Native checks in native order (a string, then a fixnum start; a negative start scans from 0), then the reference
/// scan below rather than the native kernel, so alien-eval parity independently checks the SIMD paths.
[[nodiscard]] AlVal xae_b_bytes_find_html_special(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "bytes-find-html-special"));
  const auto s = xae_expect_str(al_head(args), "bytes-find-html-special");
  const auto i = al_head(al_tail(args));
  if (al_is_int(i) && al_truthy(xae_fix61p(i))) {
    return xae_html_special_at(
      s,
      al_if((i < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return i; }),
      al_len(s)
    );
  } else {
    return xae_raise("Index out of bounds");
  }
}

/// Reference HTML special scan: the first index >= i of `"` (34), `&` (38), `'` (39), `<` (60) or `>` (62), else -1.
[[nodiscard]] AlVal xae_html_special_at(auto s, auto i, auto n) {
  if (i >= n) {
    return int64_t{-1};
  } else {
    const auto b = al_at(s, i);
    if ((b == int64_t{34}) ||
      (b == int64_t{38}) ||
      (b == int64_t{39}) ||
      (b == int64_t{60}) ||
      (b == int64_t{62})) {
      return i;
    } else {
      return xae_html_special_at(s, al_fx_add(i, int64_t{1}), n);
    }
  }
}

/// Mirror the runtime's checked start offset and end-of-string sentinel.
[[nodiscard]] AlVal xae_b_bytes_find_non_ascii(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "bytes-find-non-ascii"));
  const auto s = xae_expect_str(al_head(args), "bytes-find-non-ascii");
  const auto i = xae_expect_cidx(al_head(al_tail(args)), "bytes-find-non-ascii");
  if ((i < int64_t{0}) || (i > al_len(s))) {
    return xae_raise("Index out of bounds");
  } else {
    return bytes_find_non_ascii(s, i);
  }
}

/// Dispatch bounded scans after checking offsets with native fixnum semantics.
[[nodiscard]] AlVal xae_b_bounded_scan(auto args, auto name, auto mode) {
  if (al_eq(mode, al_sym("find"))) {
    (void)(xae_arity4(args, name));
  } else {
    (void)(xae_arity3(args, name));
  }
  const auto b = al_if(al_eq(mode, al_sym("find")), [&]() { return xae_expect_cidx(al_nth(int64_t{3}, args), name); }, [&]() { return int64_t{0}; });
  const auto s = xae_expect_str(al_head(args), name);
  const auto i = xae_expect_cidx(al_head(al_tail(args)), name);
  const auto end = xae_expect_cidx(al_nth(int64_t{2}, args), name);
  if (al_eq(mode, al_sym("find"))) {
    return bytes_find_byte_in(s, i, end, b);
  } else if (al_eq(mode, al_sym("special"))) {
    return bytes_find_json_special(s, i, end);
  } else {
    return bytes_skip_json_ws(s, i, end);
  }
}

[[maybe_unused]] static const int xar_init_173 = []() -> int {
  (void)(xae_def_b_bytes_at(xae_b_bytes_i64_at, "bytes-i64-at", int64_t{8}, bytes_i64_at));
  return 0;
}();

/// Builtin handler for slice: fixnum start/end (else out of bounds), then a string/slice source, then 0 <= start <= end <= len,
/// in compiled code's order.
[[nodiscard]] AlVal xae_b_slice(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity3(args, "slice"));
  const auto src = al_head(args);
  const auto st = xae_expect_cidx(al_head(al_tail(args)), "slice");
  const auto en = xae_expect_cidx(al_nth(int64_t{2}, args), "slice");
  const auto n = [&]() -> AlVal {
    if (al_is_str(src)) {
      return al_len(src);
    } else if (al_truthy(slicep(src))) {
      return al_len(src);
    } else {
      return xae_raise("Expected string");
    }
  }();
  if ((st < int64_t{0}) || (st > en) || (en > n)) {
    return xae_raise("Index out of bounds");
  } else {
    return al_sub(src, st, en);
  }
}

[[maybe_unused]] static const int xar_init_175 = []() -> int {
  (void)(xae_def_b(xae_b_slicep, "slicep", slicep, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_176 = []() -> int {
  (void)(xae_def_b(xae_b_slice_len, "slice-len", len, slice));
  return 0;
}();

[[maybe_unused]] static const int xar_init_177 = []() -> int {
  (void)(xae_def_b_ref(xae_b_slice_ref, "slice-ref", slice, cidx, len, at));
  return 0;
}();

[[maybe_unused]] static const int xar_init_178 = []() -> int {
  (void)(xae_def_b(xae_b_slice_to_string, "slice-to-string", str, slice));
  return 0;
}();

[[maybe_unused]] static const int xar_init_179 = []() -> int {
  (void)(xae_def_b(xae_b_slice_to_symbol, "slice-to-symbol", sym, slice));
  return 0;
}();

/// Builtin handler for slice-eq comparing byte contents of any combination of strings and slices.
[[nodiscard]] AlVal xae_b_slice_eq(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "slice-eq"));
  const auto a = al_head(args);
  const auto b = al_head(al_tail(args));
  if ((al_is_str(a) || al_truthy(slicep(a))) && (al_is_str(b) || al_truthy(slicep(b)))) {
    return slice_eq(a, b);
  } else {
    return xae_raise("Expected string");
  }
}

/// Checks that every map-from-pairs element is a cons pair ("Expected pair"); like compiled code, a non-list tail ends the walk.
[[nodiscard]] AlVal xae_check_alist(auto xs) {
  if (!al_is_pair(xs)) {
    return true;
  } else if (al_is_pair(al_head(xs))) {
    return xae_check_alist(al_tail(xs));
  } else {
    return xae_raise("Expected pair");
  }
}

/// Inserts key-value pairs from a validated alist into acc with raw-struct and NaN key equivalence (stopping on any non-pair tail).
[[nodiscard]] AlVal xae_map_from_pairs_loop(auto ps, auto acc, bool plain) {
  if (!al_is_pair(ps)) {
    return acc;
  } else {
    const auto p = al_head(ps);
    return xae_map_from_pairs_loop(
      al_tail(ps),
      xae_map_put_eq(acc, al_head(p), al_tail(p), plain),
      plain
    );
  }
}

/// Builtin handler for map-from-pairs returning an empty map for non-list inputs and validating alists otherwise.
[[nodiscard]] AlVal xae_b_map_from_pairs(auto args, auto genv) {
  const auto ps = xae_arity1(args, "map-from-pairs");
  if (al_is_null(ps) || al_is_pair(ps)) {
    (void)(xae_check_alist(ps));
    return xae_map_from_pairs_loop(ps, AlMap{}, al_truthy(xae_genv_plain_maps_p(genv)));
  } else {
    return AlMap{};
  }
}

/// Merges entries of host map b over acc with raw-struct and NaN key equivalence.
[[nodiscard]] AlVal xae_map_merge_loop(AlMap b, std::vector<AlVal> ks, auto acc, bool plain) {
  if (al_list_empty(ks)) {
    return acc;
  } else {
    const auto k = al_head(ks);
    return xae_map_merge_loop(b, al_tail(ks), xae_map_put_eq(acc, k, al_get(b, k), plain), plain);
  }
}

/// Merges a list of (key . val) NaN-key entries into acc without host map get lookups.
[[nodiscard]] AlVal xae_map_merge_entries(std::vector<AlVal> entries, auto acc, bool plain) {
  if (al_list_empty(entries)) {
    return acc;
  } else {
    const auto e = al_head(entries);
    return xae_map_merge_entries(
      al_tail(entries),
      xae_map_put_eq(acc, al_head(e), al_tail(e), plain),
      plain
    );
  }
}

/// Builtin handler for map-merge overlaying b's entries (including NaN-key entries) onto a.
[[nodiscard]] AlVal xae_b_map_merge(auto args, auto genv) {
  (void)(xae_arity2(args, "map-merge"));
  const auto a = xae_expect_map(al_head(args), "map-merge");
  const auto b = xae_expect_map(al_head(al_tail(args)), "map-merge");
  const auto bbase = al_if(al_truthy(xae_nan_map_p(b)), [&]() { return xae_nan_map_base(b); }, [&]() { return b; });
  const auto plain = xae_genv_plain_maps_p(genv);
  const auto acc1 = xae_map_merge_loop(bbase, al_map_keys(bbase), a, al_truthy(plain));
  if (al_truthy(xae_nan_map_p(b))) {
    return xae_map_merge_entries(xae_nan_map_entries(b), acc1, al_truthy(plain));
  } else {
    return acc1;
  }
}

/// Folds host-map entries `(fn acc k v)` over keys ks, threading updated global env.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_map_fold_keys(auto fn, auto m, auto ks, auto acc, auto genv) {
  if (al_is_null(ks)) {
    return std::make_tuple(acc, genv);
  } else {
    const auto k = al_head(ks);
    const auto [nacc, ng] = xae_apply_nt(fn, al_list(acc, k, al_get(m, k)), genv);
    return xae_map_fold_keys(fn, m, al_tail(ks), xae_single(nacc), ng);
  }
}

/// Folds a list of NaN-key `(k . v)` entries `(fn acc k v)`, threading updated global env.
// local
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_map_fold_entries(auto fn, auto entries, auto acc, auto genv) {
  if (al_is_null(entries)) {
    return std::make_tuple(acc, genv);
  } else {
    const auto e = al_head(entries);
    const auto [nacc, ng] = xae_apply_nt(fn, al_list(acc, al_head(e), al_tail(e)), genv);
    return xae_map_fold_entries(fn, al_tail(entries), xae_single(nacc), ng);
  }
}

/// Builtin handler for unordered `(map-fold fn init m)` validating callable fn and map m, including NaN-key entries.
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] std::tuple<AlVal, AlVal> xae_b_map_fold(auto args, auto genv) {
  (void)(xae_arity3(args, "map-fold"));
  const auto fn = al_head(args);
  const auto init = al_head(al_tail(args));
  const auto m = al_nth(int64_t{2}, args);
  if ((!al_truthy(functionp(fn))) || al_truthy(xae_futurep(fn))) {
    return xae_raise("Not callable");
  } else {
    const auto mv = xae_expect_map(m, "map-fold");
    const auto mbase = al_if(al_truthy(xae_nan_map_p(mv)), [&]() { return xae_nan_map_base(mv); }, [&]() { return mv; });
    const auto [acc1, g1] = xae_map_fold_keys(fn, mbase, al_map_keys(mbase), init, genv);
    if (al_truthy(xae_nan_map_p(mv))) {
      return xae_map_fold_entries(fn, xae_nan_map_entries(mv), acc1, g1);
    } else {
      return std::make_tuple(acc1, g1);
    }
  }
}

/// Validates a proper list of f64 or integer values for f64-vec-from-list.
[[nodiscard]] AlVal xae_check_f64num_list(auto xs, auto who) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    (void)(xae_expect_f64num(al_head(xs), who));
    return xae_check_f64num_list(al_tail(xs), who);
  } else {
    return xae_raise("Expected pair");
  }
}

/// Validates that a builtin argument is a packed f64-vec.
[[nodiscard]] AlVal xae_expect_f64vec(auto v, [[maybe_unused]] auto name) {
  if (al_is_vec(v)) {
    return v;
  } else {
    return xae_raise(al_cat("f64-vec operation expects an f64-vec, got ", xae_type_name(v)));
  }
}

[[maybe_unused]] static const int xar_init_192 = []() -> int {
  (void)(xae_def_b(xae_b_f64_vecp, "f64-vecp", f64_vecp, any));
  return 0;
}();

/// Builtin handler for f64-vec-from-list checking numeric list elements before constructing a packed f64-vec.
[[nodiscard]] AlVal xae_b_f64_vec_from_list(auto args, [[maybe_unused]] auto genv) {
  const auto xs = xae_arity1(args, "f64-vec-from-list");
  (void)(xae_check_f64num_list(xs, "f64-vec-from-list"));
  return al_f64_vec_from_list(xs);
}

[[maybe_unused]] static const int xar_init_194 = []() -> int {
  (void)(xae_def_b(xae_b_f64_vec_len, "f64-vec-len", f64_vec_len, f64vec));
  return 0;
}();

[[maybe_unused]] static const int xar_init_195 = []() -> int {
  (void)(xae_def_b_ref(xae_b_f64_vec_ref, "f64-vec-ref", f64vec, cidx, f64_vec_len, f64_vec_ref));
  return 0;
}();

[[maybe_unused]] static const int xar_init_196 = []() -> int {
  (void)(xae_def_b_set(
    xae_b_f64_vec_set,
    "f64-vec-set",
    f64vec,
    f64num_f64,
    f64_vec_len,
    f64_vec_set
  ));
  return 0;
}();

[[maybe_unused]] static const int xar_init_197 = []() -> int {
  (void)(xae_def_b_veclen2(xae_b_f64_vec_dot, "f64-vec-dot", f64vec, f64_vec_len, f64_vec_dot));
  return 0;
}();

[[maybe_unused]] static const int xar_init_198 = []() -> int {
  (void)(xae_def_b_veclen2(xae_b_f64_vec_add, "f64-vec-add", f64vec, f64_vec_len, f64_vec_add));
  return 0;
}();

[[maybe_unused]] static const int xar_init_199 = []() -> int {
  (void)(xae_def_b_veclen2(xae_b_f64_vec_mul, "f64-vec-mul", f64vec, f64_vec_len, f64_vec_mul));
  return 0;
}();

[[maybe_unused]] static const int xar_init_200 = []() -> int {
  (void)(xae_def_b(xae_b_f64_vec_scale, "f64-vec-scale", f64_vec_scale, f64vec, f64));
  return 0;
}();

[[maybe_unused]] static const int xar_init_201 = []() -> int {
  (void)(xae_def_b(xae_b_f64_vec_sum, "f64-vec-sum", f64_vec_sum, f64vec));
  return 0;
}();

/// Builtin handler for f64-vec-axpy verifying scalar f64 and matching vector lengths before computing a*x + y.
[[nodiscard]] AlVal xae_b_f64_vec_axpy(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity3(args, "f64-vec-axpy"));
  const auto a = xae_expect_f64(al_head(args), "f64-vec-axpy");
  const auto x = xae_expect_f64vec(al_head(al_tail(args)), "f64-vec-axpy");
  const auto y = xae_expect_f64vec(al_head(al_tail(al_tail(args))), "f64-vec-axpy");
  if (!(al_len(x) == al_len(y))) {
    return xae_raise("Index out of bounds");
  } else {
    return f64_vec_axpy(a, x, y);
  }
}

/// Validates that a builtin argument is a packed i64-vec.
[[nodiscard]] AlVal xae_expect_i64vec(auto v, [[maybe_unused]] auto name) {
  if (al_is_vec(v)) {
    return v;
  } else {
    return xae_raise(al_cat("i64-vec operation expects an i64-vec, got ", xae_type_name(v)));
  }
}

/// Checks a packed i64 lane before calling the native builtin, preserving its integer error.
[[nodiscard]] AlVal xae_expect_i64_elem(auto v) {
  if (al_truthy(xae_fix64p(v))) {
    return v;
  } else {
    return xae_raise("Expected integer");
  }
}

/// Validates a proper list of signed 64-bit integers for i64-vec-from-list.
[[nodiscard]] AlVal xae_check_i64_list(auto xs) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    (void)(xae_expect_i64_elem(al_head(xs)));
    return xae_check_i64_list(al_tail(xs));
  } else {
    return xae_raise("Expected pair");
  }
}

[[maybe_unused]] static const int xar_init_206 = []() -> int {
  (void)(xae_def_b(xae_b_i64_vecp, "i64-vecp", i64_vecp, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_207 = []() -> int {
  (void)(xae_def_b(xae_b_i64_vec_len, "i64-vec-len", i64_vec_len, i64vec));
  return 0;
}();

/// Builtin handler for i64-vec-make enforcing size 0..33554432 and a signed 64-bit fill value.
[[nodiscard]] AlVal xae_b_i64_vec_make(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "i64-vec-make"));
  const auto n = xae_expect_idx(al_head(args), "i64-vec-make");
  if ((n < int64_t{0}) || (n > int64_t{33554432})) {
    return xae_raise("Vector size out of range (valid sizes are 0 to 33554432 elements)");
  } else {
    const auto fill = xae_expect_i64_elem(al_head(al_tail(args)));
    return al_i64_vec_make(n, fill);
  }
}

/// Builtin handler for i64-vec-from-list checking signed 64-bit elements before constructing a packed i64-vec.
[[nodiscard]] AlVal xae_b_i64_vec_from_list(auto args, [[maybe_unused]] auto genv) {
  const auto xs = xae_arity1(args, "i64-vec-from-list");
  (void)(xae_check_i64_list(xs));
  return al_i64_vec_from_list(xs);
}

[[maybe_unused]] static const int xar_init_210 = []() -> int {
  (void)(xae_def_b_ref(xae_b_i64_vec_ref, "i64-vec-ref", i64vec, cidx, i64_vec_len, i64_vec_ref));
  return 0;
}();

/// Builtin handler for i64-vec-set supporting negative fixnum indices and signed 64-bit elements.
[[nodiscard]] AlVal xae_b_i64_vec_set(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity3(args, "i64-vec-set"));
  const auto v = xae_expect_i64vec(al_head(args), "i64-vec-set");
  const auto idx = xae_expect_cidx(al_head(al_tail(args)), "i64-vec-set");
  const auto n = al_len(v);
  const auto ridx = al_if((idx < int64_t{0}), [&]() { return (idx + n); }, [&]() { return idx; });
  if ((ridx < int64_t{0}) || (ridx >= n)) {
    return xae_raise("Index out of bounds");
  } else {
    const auto val = xae_expect_i64_elem(al_nth(int64_t{2}, args));
    return al_vec_set(v, ridx, val);
  }
}

[[maybe_unused]] static const int xar_init_212 = []() -> int {
  (void)(xae_def_b(xae_b_i64_vec_sum, "i64-vec-sum", i64_vec_sum, i64vec));
  return 0;
}();

/// Validates that a builtin argument is a packed f32-vec.
[[nodiscard]] AlVal xae_expect_f32vec(auto v, [[maybe_unused]] auto name) {
  if (al_is_vec(v)) {
    return v;
  } else {
    return xae_raise(al_cat("f32-vec operation expects an f32-vec, got ", xae_type_name(v)));
  }
}

/// Validates that a builtin argument is a packed i32-vec.
[[nodiscard]] AlVal xae_expect_i32vec(auto v, [[maybe_unused]] auto name) {
  if (al_is_vec(v)) {
    return v;
  } else {
    return xae_raise(al_cat("i32-vec operation expects an i32-vec, got ", xae_type_name(v)));
  }
}

/// Validates that a builtin argument is a packed u8-vec.
[[nodiscard]] AlVal xae_expect_u8vec(auto v, [[maybe_unused]] auto name) {
  if (al_is_vec(v)) {
    return v;
  } else {
    return xae_raise(al_cat("u8-vec operation expects a u8-vec, got ", xae_type_name(v)));
  }
}

/// Validates that a value is an integer within signed 32-bit range (-2^31..2^31-1).
[[nodiscard]] AlVal xae_expect_i32(auto v, auto name) {
  const auto n = xae_expect_int(v, name);
  if ((n >= int64_t{-2147483648}) && (n <= int64_t{2147483647})) {
    return n;
  } else {
    return xae_raise("i32 element out of range (expected -2147483648..2147483647)");
  }
}

/// Validates that a value is an integer within unsigned byte range (0..255).
[[nodiscard]] AlVal xae_expect_u8(auto v, auto name) {
  const auto n = xae_expect_int(v, name);
  if ((n >= int64_t{0}) && (n <= int64_t{255})) {
    return n;
  } else {
    return xae_raise("u8 element out of range (expected 0..255)");
  }
}

/// Validates a proper list of i32 elements within the 134,217,724-element i32-vec cap.
[[nodiscard]] AlVal xae_check_i32_list(auto xs, auto who, auto cnt) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    if (cnt >= int64_t{134217724}) {
      return xae_raise(al_cat(who, ": list exceeds max i32-vec length"));
    } else {
      (void)(xae_expect_i32(al_head(xs), who));
      return xae_check_i32_list(al_tail(xs), who, (cnt + int64_t{1}));
    }
  } else {
    return xae_raise("Expected pair");
  }
}

/// Validates a proper list of u8 bytes within the 268,435,456-element u8-vec cap.
[[nodiscard]] AlVal xae_check_u8_list(auto xs, auto who, auto cnt) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    if (cnt >= int64_t{268435456}) {
      return xae_raise(al_cat(who, ": list exceeds max u8-vec length"));
    } else {
      (void)(xae_expect_u8(al_head(xs), who));
      return xae_check_u8_list(al_tail(xs), who, (cnt + int64_t{1}));
    }
  } else {
    return xae_raise("Expected pair");
  }
}

/// Validates a proper list of numeric f32 elements within the 134,217,724-element f32-vec cap.
[[nodiscard]] AlVal xae_check_f32_list(auto xs, auto who, auto cnt) {
  if (al_is_null(xs)) {
    return true;
  } else if (al_is_pair(xs)) {
    if (cnt >= int64_t{134217724}) {
      return xae_raise(al_cat(who, ": list exceeds max f32-vec length"));
    } else {
      (void)(xae_expect_f64num(al_head(xs), who));
      return xae_check_f32_list(al_tail(xs), who, (cnt + int64_t{1}));
    }
  } else {
    return xae_raise("Expected pair");
  }
}

[[maybe_unused]] static const int xar_init_221 = []() -> int {
  (void)(xae_def_b(xae_b_f32_vecp, "f32-vecp", f32_vecp, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_222 = []() -> int {
  (void)(xae_def_b(xae_b_f32_vec_len, "f32-vec-len", f32_vec_len, f32vec));
  return 0;
}();

/// Builtin handler for f32-vec-make enforcing size 0..134217724 and numeric fill value.
[[nodiscard]] AlVal xae_b_f32_vec_make(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "f32-vec-make"));
  const auto n = xae_expect_idx(al_head(args), "f32-vec-make");
  if ((n < int64_t{0}) || (n > int64_t{134217724})) {
    return xae_raise("Vector size out of range (valid sizes are 0 to 134217724 elements)");
  } else {
    const auto fill = xae_expect_f64num(al_head(al_tail(args)), "f32-vec-make");
    return al_f32_vec_make(n, fill);
  }
}

/// Builtin handler for f32-vec-from-list checking list length and element types before building an f32-vec.
[[nodiscard]] AlVal xae_b_f32_vec_from_list(auto args, [[maybe_unused]] auto genv) {
  const auto xs = xae_arity1(args, "f32-vec-from-list");
  (void)(xae_check_f32_list(xs, "f32-vec-from-list", int64_t{0}));
  return al_f32_vec_from_list(xs);
}

[[maybe_unused]] static const int xar_init_225 = []() -> int {
  (void)(xae_def_b_ref(xae_b_f32_vec_ref, "f32-vec-ref", f32vec, cidx, f32_vec_len, f32_vec_ref));
  return 0;
}();

[[maybe_unused]] static const int xar_init_226 = []() -> int {
  (void)(xae_def_b_set(
    xae_b_f32_vec_set,
    "f32-vec-set",
    f32vec,
    f64num,
    f32_vec_len,
    f32_vec_set
  ));
  return 0;
}();

[[maybe_unused]] static const int xar_init_227 = []() -> int {
  (void)(xae_def_b_veclen2(xae_b_f32_vec_dot, "f32-vec-dot", f32vec, f32_vec_len, f32_vec_dot));
  return 0;
}();

[[maybe_unused]] static const int xar_init_228 = []() -> int {
  (void)(xae_def_b_veclen2(xae_b_f32_vec_add, "f32-vec-add", f32vec, f32_vec_len, f32_vec_add));
  return 0;
}();

[[maybe_unused]] static const int xar_init_229 = []() -> int {
  (void)(xae_def_b(xae_b_f32_vec_scale, "f32-vec-scale", f32_vec_scale, f32vec, f64num));
  return 0;
}();

[[maybe_unused]] static const int xar_init_230 = []() -> int {
  (void)(xae_def_b(xae_b_f32_vec_sum, "f32-vec-sum", f32_vec_sum, f32vec));
  return 0;
}();

[[maybe_unused]] static const int xar_init_231 = []() -> int {
  (void)(xae_def_b(xae_b_i32_vecp, "i32-vecp", i32_vecp, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_232 = []() -> int {
  (void)(xae_def_b(xae_b_i32_vec_len, "i32-vec-len", i32_vec_len, i32vec));
  return 0;
}();

/// Builtin handler for i32-vec-make enforcing size 0..134217724 and signed 32-bit fill value.
[[nodiscard]] AlVal xae_b_i32_vec_make(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "i32-vec-make"));
  const auto n = xae_expect_idx(al_head(args), "i32-vec-make");
  if ((n < int64_t{0}) || (n > int64_t{134217724})) {
    return xae_raise("Vector size out of range (valid sizes are 0 to 134217724 elements)");
  } else {
    const auto fill = xae_expect_i32(al_head(al_tail(args)), "i32-vec-make");
    return al_i32_vec_make(n, fill);
  }
}

/// Builtin handler for i32-vec-from-list checking list length and i32 element range before building an i32-vec.
[[nodiscard]] AlVal xae_b_i32_vec_from_list(auto args, [[maybe_unused]] auto genv) {
  const auto xs = xae_arity1(args, "i32-vec-from-list");
  (void)(xae_check_i32_list(xs, "i32-vec-from-list", int64_t{0}));
  return al_i32_vec_from_list(xs);
}

[[maybe_unused]] static const int xar_init_235 = []() -> int {
  (void)(xae_def_b_ref(xae_b_i32_vec_ref, "i32-vec-ref", i32vec, cidx, i32_vec_len, i32_vec_ref));
  return 0;
}();

[[maybe_unused]] static const int xar_init_236 = []() -> int {
  (void)(xae_def_b_set(xae_b_i32_vec_set, "i32-vec-set", i32vec, i32, i32_vec_len, i32_vec_set));
  return 0;
}();

[[maybe_unused]] static const int xar_init_237 = []() -> int {
  (void)(xae_def_b_veclen2(xae_b_i32_vec_add, "i32-vec-add", i32vec, i32_vec_len, i32_vec_add));
  return 0;
}();

/// i32-vec-dot is exact (mathematical integer, BigInt when needed).
[[nodiscard]] AlVal xae_i32_dot_loop(auto a, auto b, auto i, auto n, auto acc) {
  if (i >= n) {
    return acc;
  } else {
    return xae_i32_dot_loop(
      a,
      b,
      al_fx_add(i, int64_t{1}),
      n,
      (acc + (al_vec_ref(a, i) * al_vec_ref(b, i)))
    );
  }
}

/// Builtin handler for i32-vec-dot checking equal lengths and computing an exact arbitrary-precision dot product.
[[nodiscard]] AlVal xae_b_i32_vec_dot(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "i32-vec-dot"));
  const auto a = xae_expect_i32vec(al_head(args), "i32-vec-dot");
  const auto b = xae_expect_i32vec(al_head(al_tail(args)), "i32-vec-dot");
  if (!(al_len(a) == al_len(b))) {
    return xae_raise("Index out of bounds");
  } else {
    return xae_i32_dot_loop(a, b, int64_t{0}, al_len(a), int64_t{0});
  }
}

[[maybe_unused]] static const int xar_init_240 = []() -> int {
  (void)(xae_def_b(xae_b_i32_vec_sum, "i32-vec-sum", i32_vec_sum, i32vec));
  return 0;
}();

[[maybe_unused]] static const int xar_init_241 = []() -> int {
  (void)(xae_def_b(xae_b_u8_vecp, "u8-vecp", u8_vecp, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_242 = []() -> int {
  (void)(xae_def_b(xae_b_u8_vec_len, "u8-vec-len", u8_vec_len, u8vec));
  return 0;
}();

/// Builtin handler for u8-vec-make enforcing size 0..268435456 and byte fill value in 0..255.
[[nodiscard]] AlVal xae_b_u8_vec_make(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "u8-vec-make"));
  const auto n = xae_expect_idx(al_head(args), "u8-vec-make");
  if ((n < int64_t{0}) || (n > int64_t{268435456})) {
    return xae_raise("Vector size out of range (valid sizes are 0 to 268435456 elements)");
  } else {
    const auto fill = xae_expect_u8(al_head(al_tail(args)), "u8-vec-make");
    return al_u8_vec_make(n, fill);
  }
}

/// Builtin handler for u8-vec-from-list checking list length and byte element range before building a u8-vec.
[[nodiscard]] AlVal xae_b_u8_vec_from_list(auto args, [[maybe_unused]] auto genv) {
  const auto xs = xae_arity1(args, "u8-vec-from-list");
  (void)(xae_check_u8_list(xs, "u8-vec-from-list", int64_t{0}));
  return al_u8_vec_from_list(xs);
}

[[maybe_unused]] static const int xar_init_245 = []() -> int {
  (void)(xae_def_b_ref(xae_b_u8_vec_ref, "u8-vec-ref", u8vec, cidx, u8_vec_len, u8_vec_ref));
  return 0;
}();

[[maybe_unused]] static const int xar_init_246 = []() -> int {
  (void)(xae_def_b_set(xae_b_u8_vec_set, "u8-vec-set", u8vec, u8, u8_vec_len, u8_vec_set));
  return 0;
}();

/// Copy string bytes with the same bounds and persistent semantics as compiled code.
[[nodiscard]] AlVal xae_b_u8_vec_copy_str(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity3(args, "u8-vec-copy-str"));
  const auto v = xae_expect_u8vec(al_head(args), "u8-vec-copy-str");
  const auto s = xae_expect_str(al_nth(int64_t{2}, args), "u8-vec-copy-str");
  const auto i = xae_expect_cidx(al_head(al_tail(args)), "u8-vec-copy-str");
  if ((i < int64_t{0}) || (i > (al_len(v) - al_len(s)))) {
    return xae_raise("Index out of bounds");
  } else {
    return u8_vec_copy_str(v, i, s);
  }
}

/// Enforces an exact argument count for the wide byte-buffer builtins, returning args.
[[nodiscard]] AlVal xae_arity_exact(auto args, int64_t n, [[maybe_unused]] auto name) {
  const auto got = xae_proper_list_len_loop(args, int64_t{0});
  if (got == n) {
    return args;
  } else {
    return xae_raise_arity("function", n, got);
  }
}

/// True when a 2D rectangle (rows rows of w bytes, row r at off + r * st) fits a len-byte vector, by the compiled
/// runtime's rule: off <= len always, and with rows > 0 and w > 0 also w <= len - off and, compared by division so
/// no product can overflow, (rows - 1) * st <= len - off - w. All arguments are non-negative fixnums.
[[nodiscard]] bool xae_span2d_ok(int64_t vlen, int64_t off, int64_t st, int64_t w, int64_t rows) {
  if (off > vlen) {
    return false;
  } else if ((rows == int64_t{0}) || (w == int64_t{0})) {
    return true;
  } else if (w > (vlen - off)) {
    return false;
  } else if ((rows == int64_t{1}) || (st == int64_t{0})) {
    return true;
  } else {
    return ((rows - int64_t{1}) <= al_fx_div(((vlen - off) - w), st));
  }
}

/// Copy a string into rows of a u8-vec with the compiled checks and error order (u8-vec, string, fixnum offset,
/// stride and row count, all non-negative, rectangle inside the vector), then the native copy.
[[nodiscard]] AlVal xae_b_u8_vec_copy_str_2d(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity_exact(args, int64_t{5}, "u8-vec-copy-str-2d"));
  const auto v = xae_expect_u8vec(al_head(args), "u8-vec-copy-str-2d");
  const auto s = xae_expect_str(al_nth(int64_t{4}, args), "u8-vec-copy-str-2d");
  const auto off = xae_expect_cidx(al_nth(int64_t{1}, args), "u8-vec-copy-str-2d");
  const auto st = xae_expect_cidx(al_nth(int64_t{2}, args), "u8-vec-copy-str-2d");
  const auto rows = xae_expect_cidx(al_nth(int64_t{3}, args), "u8-vec-copy-str-2d");
  if ((off < int64_t{0}) ||
    (st < int64_t{0}) ||
    (rows < int64_t{0}) ||
    (!(xae_span2d_ok(al_len(v), off, st, al_len(s), rows)))) {
    return xae_raise("Index out of bounds");
  } else {
    return u8_vec_copy_str_2d(v, off, st, rows, s);
  }
}

/// Blit a rectangle between u8-vecs with the compiled checks and error order (destination then source u8-vec, six
/// non-negative fixnum counts, both rectangles inside their vectors), then the native blit, which reads the source as
/// it was before the call even when it is the destination itself.
[[nodiscard]] AlVal xae_b_u8_vec_blit_2d(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity_exact(args, int64_t{8}, "u8-vec-blit-2d"));
  const auto d = xae_expect_u8vec(al_head(args), "u8-vec-blit-2d");
  const auto s = xae_expect_u8vec(al_nth(int64_t{3}, args), "u8-vec-blit-2d");
  const auto doff = xae_expect_cidx(al_nth(int64_t{1}, args), "u8-vec-blit-2d");
  const auto dst = xae_expect_cidx(al_nth(int64_t{2}, args), "u8-vec-blit-2d");
  const auto soff = xae_expect_cidx(al_nth(int64_t{4}, args), "u8-vec-blit-2d");
  const auto sst = xae_expect_cidx(al_nth(int64_t{5}, args), "u8-vec-blit-2d");
  const auto w = xae_expect_cidx(al_nth(int64_t{6}, args), "u8-vec-blit-2d");
  const auto rows = xae_expect_cidx(al_nth(int64_t{7}, args), "u8-vec-blit-2d");
  if ((doff < int64_t{0}) ||
    (dst < int64_t{0}) ||
    (soff < int64_t{0}) ||
    (sst < int64_t{0}) ||
    (w < int64_t{0}) ||
    (rows < int64_t{0}) ||
    (!(xae_span2d_ok(al_len(d), doff, dst, w, rows))) ||
    (!(xae_span2d_ok(al_len(s), soff, sst, w, rows)))) {
    return xae_raise("Index out of bounds");
  } else {
    return u8_vec_blit_2d(d, doff, dst, s, soff, sst, w, rows);
  }
}

/// Builtin handler for u8-vec-find checking target byte range and start offset in 0..len before scanning.
[[nodiscard]] AlVal xae_b_u8_vec_find(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity3(args, "u8-vec-find"));
  const auto v = xae_expect_u8vec(al_head(args), "u8-vec-find");
  const auto b = xae_expect_u8(al_head(al_tail(args)), "u8-vec-find");
  const auto st = xae_expect_cidx(al_nth(int64_t{2}, args), "u8-vec-find");
  const auto n = al_len(v);
  if ((st < int64_t{0}) || (st > n)) {
    return xae_raise("Index out of bounds");
  } else {
    return al_u8_vec_find(v, b, st);
  }
}

[[maybe_unused]] static const int xar_init_253 = []() -> int {
  (void)(xae_def_b(xae_b_u8_vec_sum, "u8-vec-sum", u8_vec_sum, u8vec));
  return 0;
}();

/// Builtin handler for f64 converting an integer, f64, or numeric string into an IEEE-754 f64.
[[nodiscard]] AlVal xae_b_f64(auto args, [[maybe_unused]] auto genv) {
  const auto v = xae_arity1(args, "f64");
  if (al_is_int(v) || al_is_f64(v) || al_is_str(v)) {
    return al_f64(v);
  } else {
    return xae_raise("Expected integer");
  }
}

[[maybe_unused]] static const int xar_init_255 = []() -> int {
  (void)(xae_def_b(xae_b_f64_to_int, "f64->int", f64_to_int, f64num));
  return 0;
}();

[[maybe_unused]] static const int xar_init_256 = []() -> int {
  (void)(xae_def_b(xae_b_f64_to_str, "f64->str", f64_to_str, f64num));
  return 0;
}();

[[maybe_unused]] static const int xar_init_257 = []() -> int {
  (void)(xae_def_b(xae_b_f64p, "f64p", f64p, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_258 = []() -> int {
  (void)(xae_def_b(xae_b_f64_add, "f64+", f64_plus_, f64num, f64num));
  return 0;
}();

[[maybe_unused]] static const int xar_init_259 = []() -> int {
  (void)(xae_def_b(xae_b_f64_sub, "f64-", f64_, f64num, f64num));
  return 0;
}();

[[maybe_unused]] static const int xar_init_260 = []() -> int {
  (void)(xae_def_b(xae_b_f64_mul, "f64*", f64_star_, f64num, f64num));
  return 0;
}();

[[maybe_unused]] static const int xar_init_261 = []() -> int {
  (void)(xae_def_b(xae_b_f64_div, "f64/", f64_div_, f64num, f64num));
  return 0;
}();

[[maybe_unused]] static const int xar_init_262 = []() -> int {
  (void)(xae_def_b(xae_b_f64sqrt, "f64sqrt", f64sqrt, f64num));
  return 0;
}();

[[maybe_unused]] static const int xar_init_263 = []() -> int {
  (void)(xae_def_b(xae_b_f64_lt, "f64<", f64_lt_, f64num, f64num));
  return 0;
}();

[[maybe_unused]] static const int xar_init_264 = []() -> int {
  (void)(xae_def_b(xae_b_f64_gt, "f64>", f64_gt_, f64num, f64num));
  return 0;
}();

[[maybe_unused]] static const int xar_init_265 = []() -> int {
  (void)(xae_def_b(xae_b_f64_eq, "f64=", f64_eq_, f64num, f64num));
  return 0;
}();

/// Validates that a builtin argument is a persistent vector (pvec), raising a nonl error matching AOT.
[[nodiscard]] AlVal xae_expect_pvec(auto v, auto name) {
  if (al_truthy(al_is_vec(v))) {
    return v;
  } else {
    return xae_raise_nonl(al_cat(name, ": expected pvec"));
  }
}

[[maybe_unused]] static const int xar_init_267 = []() -> int {
  (void)(xae_def_b(xae_b_pvec_empty, "pvec-empty", pvec_empty));
  return 0;
}();

[[maybe_unused]] static const int xar_init_268 = []() -> int {
  (void)(xae_def_b(xae_b_pvecp, "pvecp", pvecp, any));
  return 0;
}();

[[maybe_unused]] static const int xar_init_269 = []() -> int {
  (void)(xae_def_b(xae_b_pvec_len, "pvec-len", pvec_len, pvec));
  return 0;
}();

[[maybe_unused]] static const int xar_init_270 = []() -> int {
  (void)(xae_def_b_ref(xae_b_pvec_ref, "pvec-ref", pvec, idx, pvec_len, pvec_ref));
  return 0;
}();

[[maybe_unused]] static const int xar_init_271 = []() -> int {
  (void)(xae_def_b_set(xae_b_pvec_set, "pvec-set", pvec, any, pvec_len, pvec_set));
  return 0;
}();

[[maybe_unused]] static const int xar_init_272 = []() -> int {
  (void)(xae_def_b(xae_b_pvec_push, "pvec-push", pvec_push, pvec, any));
  return 0;
}();

/// Private stdlib twin of `pvecp` (reserved by the compiler; lib/result.aln calls it so user overrides cannot hijack it).
[[nodiscard]] AlVal xae_b_xa_pvec_ok_p(auto args, auto genv) {
  return xae_b_pvecp(args, genv);
}

/// Private stdlib twin of `pvec-len` used by lib/result.aln (same checks and messages as the public builtin).
[[nodiscard]] AlVal xae_b_xa_pvec_len(auto args, auto genv) {
  return xae_b_pvec_len(args, genv);
}

/// Private stdlib twin of `pvec-ref` used by lib/result.aln (same checks and messages as the public builtin).
[[nodiscard]] AlVal xae_b_xa_pvec_ref(auto args, auto genv) {
  return xae_b_pvec_ref(args, genv);
}

/// Builds a persistent map from flat alternating key/value arguments, raising on odd argument counts.
[[nodiscard]] AlVal xae_map_kv_loop(auto xs, auto acc, bool plain) {
  if (al_is_null(xs)) {
    return acc;
  } else if (al_is_null(al_tail(xs))) {
    return xae_raise("map expects even number of key/value arguments");
  } else {
    return xae_map_kv_loop(
      al_tail(al_tail(xs)),
      xae_map_put_eq(acc, al_head(xs), al_head(al_tail(xs)), plain),
      plain
    );
  }
}

/// Builtin handler for variadic (map k1 v1 ...) map construction.
[[nodiscard]] AlVal xae_b_map(auto args, auto genv) {
  return xae_map_kv_loop(args, AlMap{}, al_truthy(xae_genv_plain_maps_p(genv)));
}

/// Builtin handler for polymorphic len across nil, strings, vecs, packed vecs, maps, slices, pvecs, and lists.
[[nodiscard]] AlVal xae_b_len(auto args, [[maybe_unused]] auto genv) {
  const auto x = xae_arity1(args, "len");
  if (al_is_null(x)) {
    return int64_t{0};
  } else if (al_is_str(x)) {
    return al_len(x);
  } else if (al_truthy(xae_mapp(x))) {
    return xae_map_len_val(x);
  } else if (al_is_vec(x)) {
    return al_len(xae_vec_unwrap(x));
  } else if (al_is_vec(x)) {
    return al_len(x);
  } else if (al_is_vec(x)) {
    return al_len(x);
  } else if (al_is_vec(x)) {
    return al_len(x);
  } else if (al_is_vec(x)) {
    return al_len(x);
  } else if (al_is_vec(x)) {
    return al_len(x);
  } else if (al_truthy(slicep(x))) {
    return al_len(x);
  } else if (al_truthy(al_is_vec(x))) {
    return al_len(x);
  } else if (al_is_pair(x)) {
    return al_len(x);
  } else {
    return xae_raise(al_cat("len expects str, vec, map, slice, or list, got ", xae_type_name(x)));
  }
}

/// Builtin handler for polymorphic at dispatching indexed access across vecs, packed vecs, pvecs, slices, strings, and lists.
[[nodiscard]] AlVal xae_b_at(auto args, auto genv) {
  (void)(xae_arity2(args, "at"));
  const auto seq = al_head(args);
  if (al_truthy(xae_vecp(seq))) {
    return xae_b_vec_ref(args, genv);
  } else if (al_is_vec(seq)) {
    return xae_b_i64_vec_ref(args, genv);
  } else if (al_is_vec(seq)) {
    return xae_b_f64_vec_ref(args, genv);
  } else if (al_is_vec(seq)) {
    return xae_b_f32_vec_ref(args, genv);
  } else if (al_is_vec(seq)) {
    return xae_b_i32_vec_ref(args, genv);
  } else if (al_is_vec(seq)) {
    return xae_b_u8_vec_ref(args, genv);
  } else if (al_truthy(al_is_vec(seq))) {
    return xae_b_pvec_ref(args, genv);
  } else if (al_truthy(slicep(seq))) {
    return xae_b_slice_ref(args, genv);
  } else if (al_is_str(seq)) {
    return xae_b_char_code_at(args, genv);
  } else if (al_is_pair(seq) || al_is_null(seq)) {
    const auto idx = xae_expect_idx(al_head(al_tail(args)), "at");
    if (idx < int64_t{0}) {
      return nullptr;
    } else {
      return xae_nth_walk(idx, seq);
    }
  } else {
    return xae_raise(al_cat("at expects str, list, vec, typed vec, or slice, got ", xae_type_name(seq)));
  }
}

/// Builtin handler for polymorphic put dispatching functional update across maps, vecs, packed vecs, and pvecs.
[[nodiscard]] AlVal xae_b_put(auto args, auto genv) {
  (void)(xae_arity3(args, "put"));
  const auto col = al_head(args);
  if (al_truthy(xae_mapp(col))) {
    return xae_map_put_eq(
      col,
      al_head(al_tail(args)),
      al_nth(int64_t{2}, args),
      xae_genv_plain_maps_p(genv)
    );
  } else if (al_is_vec(col)) {
    return xae_b_vec_set(args, genv);
  } else if (al_is_vec(col)) {
    return xae_b_i64_vec_set(args, genv);
  } else if (al_is_vec(col)) {
    return xae_b_f32_vec_set(args, genv);
  } else if (al_is_vec(col)) {
    return xae_b_i32_vec_set(args, genv);
  } else if (al_is_vec(col)) {
    return xae_b_u8_vec_set(args, genv);
  } else if (al_truthy(al_is_vec(col))) {
    return xae_b_pvec_set(args, genv);
  } else if (al_is_vec(col)) {
    return xae_b_f64_vec_set(args, genv);
  } else {
    return xae_raise(al_cat("put expects vec, typed vec, f64-vec, or map, got ", xae_type_name(col)));
  }
}

/// Builtin handler for polymorphic str converting atoms directly and falling back to xae-format-sexp for containers.
[[nodiscard]] AlVal xae_b_str(auto args, [[maybe_unused]] auto genv) {
  const auto x = xae_arity1(args, "str");
  if (al_is_str(x)) {
    return x;
  } else if (al_is_null(x)) {
    return "nil";
  } else if (al_eq(x, true)) {
    return "t";
  } else if (al_is_sym(x)) {
    return al_str(x);
  } else if (al_is_int(x)) {
    return al_str(x);
  } else if (al_is_f64(x)) {
    return al_str(x);
  } else if (al_truthy(slicep(x))) {
    return al_str(x);
  } else {
    return xae_format_sexp(x);
  }
}

/// Builtin handler for sym interning a symbol from a symbol, string, or byte slice.
[[nodiscard]] AlVal xae_b_sym(auto args, [[maybe_unused]] auto genv) {
  const auto x = xae_arity1(args, "sym");
  if (al_is_sym(x)) {
    return x;
  } else if (al_is_str(x)) {
    return al_sym(x);
  } else if (al_truthy(slicep(x))) {
    return al_sym(x);
  } else {
    return xae_raise(al_cat("sym expects str, sym, or slice, got ", xae_type_name(x)));
  }
}

/// Builtin handler for int converting integers, f64s, or lenient decimal strings into integers.
[[nodiscard]] AlVal xae_b_int(auto args, [[maybe_unused]] auto genv) {
  const auto x = xae_arity1(args, "int");
  if (al_is_int(x)) {
    return x;
  } else if (al_is_f64(x)) {
    return al_int(x);
  } else if (al_is_str(x)) {
    return al_int(x);
  } else {
    return xae_raise(al_cat("int expects integer, str, or f64, got ", xae_type_name(x)));
  }
}

/// Builtin handler for byte aliasing 2-arg char-code-at string byte indexing.
[[nodiscard]] AlVal xae_b_byte(auto args, auto genv) {
  (void)(xae_arity2(args, "byte"));
  return xae_b_char_code_at(args, genv);
}

/// Builtin handler for 3-arg map-get-or / get-or returning the stored value (including nil) when present or default otherwise.
[[nodiscard]] AlVal xae_b_map_get_or(auto args, auto genv) {
  (void)(xae_arity3(args, "map-get-or"));
  const auto m = al_head(args);
  const auto k = al_head(al_tail(args));
  const auto default_ = al_nth(int64_t{2}, args);
  if (!al_truthy(xae_mapp(m))) {
    return xae_raise_nonl("map-get-or: expected map");
  } else {
    return xae_map_get_eq(m, k, default_, xae_genv_plain_maps_p(genv));
  }
}

/// Builtin handler for 3-arg vec-get-or supporting negative indices and returning default when out of bounds.
[[nodiscard]] AlVal xae_b_vec_get_or(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity3(args, "vec-get-or"));
  const auto v = al_head(args);
  const auto i = al_head(al_tail(args));
  const auto default_ = al_nth(int64_t{2}, args);
  if (!al_truthy(xae_vecp(v))) {
    return xae_raise_nonl("vec-get-or: expected vec");
  } else if (!al_is_int(i)) {
    return xae_raise_nonl("vec-get-or: expected integer index");
  } else {
    return al_vec_get_or(xae_vec_unwrap(v), i, default_);
  }
}

/// Builtin handler for 3-arg pvec-get-or supporting negative indices and returning default when out of bounds.
[[nodiscard]] AlVal xae_b_pvec_get_or(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity3(args, "pvec-get-or"));
  const auto v = al_head(args);
  const auto i = al_head(al_tail(args));
  const auto default_ = al_nth(int64_t{2}, args);
  if (!al_truthy(al_is_vec(v))) {
    return xae_raise_nonl("pvec-get-or: expected pvec");
  } else if (!al_is_int(i)) {
    return xae_raise_nonl("pvec-get-or: expected integer index");
  } else {
    return al_vec_get_or(v, i, default_);
  }
}

/// Builtin handler for 2-arg list-head-or returning car on pairs, default on nil, or raising on non-lists.
[[nodiscard]] AlVal xae_b_list_head_or(auto args, [[maybe_unused]] auto genv) {
  (void)(xae_arity2(args, "list-head-or"));
  const auto xs = al_head(args);
  const auto default_ = al_head(al_tail(args));
  if (al_is_pair(xs)) {
    return al_head(xs);
  } else if (al_is_null(xs)) {
    return default_;
  } else {
    return xae_raise_nonl("list-head-or: expected list");
  }
}

/// Probes once whether the host compiled runtime supports native nested xa-try (1 yes, -1 no).
// effects: !try
[[nodiscard]] AlVal xae_probe_native_nest_try() {
  const auto p = al_try([=]() -> AlVal {
    return al_try([=]() -> AlVal {
      return true;
    });
  });
  if (al_is_vec(p) &&
    al_eq(al_at_c<0>(p), al_sym("ok")) &&
    al_is_vec(al_at_c<1>(p)) &&
    al_eq(al_at_c<0>(al_at_c<1>(p)), al_sym("ok"))) {
    return int64_t{1};
  } else {
    return int64_t{-1};
  }
}

/// (xa-try thunk) -> #(ok v) | #(err msg); catches evaluator errors and native
/// runtime errors alike (used for batch differential testing). Nestable both
/// before and after native nestable xa-try lands.
/// Translates native xa-try + catch-return envelopes into #(ok v) or #(err msg) with AOT newline parity and state restoration.
[[nodiscard]] std::tuple<AlVal, AlVal> xae_try_unwrap(auto r, auto genv) {
  const auto d0 = xae_genv_depth(genv);
  const auto c0 = xae_genv_chk(genv);
  const auto b0 = xae_genv_barrier(genv);
  const auto td0 = xae_genv_try_depth(genv);
  if (al_eq(al_at_c<0>(r), al_sym("ok"))) {
    const auto res = al_at_c<1>(r);
    if (al_is_vec(res) && (al_len(res) == int64_t{3}) && al_eq(al_at_c<0>(res), xae_ok_sentinel)) {
      return std::make_tuple(std::vector<AlVal>{al_sym("ok"), al_at_c<1>(res)}, xae_genv_with_try_depth(
        xae_genv_with_barrier(
          xae_genv_with_chk(xae_genv_with_depth(al_at_c<2>(res), d0), c0),
          b0
        ),
        td0
      ));
    } else if (al_is_pair(res) && al_eq(al_head(res), xae_err_sentinel)) {
      return std::make_tuple(std::vector<AlVal>{
        al_sym("err"),
        al_if(al_is_vec(al_tail(res)), [&]() { return al_at_c<1>(al_tail(res)); }, [&]() { return al_cat(al_tail(res), "\n"); }),
      }, genv);
    } else if (al_is_vec(res) && (al_len(res) == int64_t{3}) && al_eq(al_at_c<0>(res), xae_ret_sentinel)) {
      return std::make_tuple(std::vector<AlVal>{al_sym("err"), "return-val outside catch-return\n"}, genv);
    } else {
      al_return_val(res);
    }
  } else {
    return std::make_tuple(r, genv);
  }
}

/// Builtin handler for nestable xa-try catching both evaluator-raised and native runtime errors into #(ok v) or #(err msg).
// effects: (!io !fs !net !exec !actors !jit !try)
[[nodiscard]] AlVal xae_b_xa_try(auto args, auto genv) {
  const auto f = xae_arity1(args, "xa-try");
  if ((!al_truthy(functionp(f))) || al_truthy(xae_futurep(f))) {
    return xae_raise("xa-try expects a 0-arg function");
  } else {
    const auto td = xae_genv_try_depth(genv);
    const auto nc0 = xae_genv_nest_try(genv);
    const auto nc = al_if(((td == int64_t{0}) && (nc0 == int64_t{0})), [&]() { return xae_probe_native_nest_try(); }, [&]() { return nc0; });
    const auto g0 = al_if((nc == nc0), [&]() { return genv; }, [&]() { return xae_genv_with_nest_try(genv, nc); });
    const auto igenv = xae_genv_with_try_depth(xae_genv_with_barrier(g0, nullptr), al_fx_add(td, int64_t{1}));
    if ((td > int64_t{0}) && (!(nc == int64_t{1}))) {
      return xae_try_unwrap(
        std::vector<AlVal>{
          al_sym("ok"),
          al_catch_return([&]() -> AlVal {
            const auto [v, ng] = xae_apply_nt(f, nullptr, igenv);
            return std::vector<AlVal>{xae_ok_sentinel, v, ng};
          }),
        },
        g0
      );
    } else {
      return xae_try_unwrap(
        al_try([=]() -> AlVal {
          return al_catch_return([&]() -> AlVal {
              const auto [v, ng] = xae_apply_nt(f, nullptr, igenv);
              return std::vector<AlVal>{xae_ok_sentinel, v, ng};
            });
        }),
        g0
      );
    }
  }
}

