// [Alien pure view (cpp) | 276 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);
  } else { (void)a; (void)b; return AlVal{}; }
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_aead_zround(auto acc, auto r, auto nr);
[[nodiscard]] AlVal xa_aead_zwipe_frame(auto acc, auto off, auto n);
[[nodiscard]] AlVal xa_aead_cc8_ld(auto acc);
[[nodiscard]] AlVal xa_aead_cc8_fin(auto acc, auto ks);
[[nodiscard]] AlVal xa_aead_cc8_aad(auto acc, auto p);
[[nodiscard]] AlVal xa_aead_cc8_io(auto acc);

/// Emit raw x86-64 instruction bytes onto an xa-asm accumulator.
// local
[[nodiscard]] AlVal xa_aead_emit_bytes(auto acc, auto bs) {
  return xa_asm(acc, ascii(xa_md_bytes_loop(bs, nullptr)));
}

/// Store a list of 32-bit little-endian words to `[rsp + off]` using scratch GPR `tmp`.
// local
[[nodiscard]] AlVal xa_aead_store_u32s(auto acc, auto tmp, auto off, auto ws) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    return xa_aead_store_u32s(
      xa_asm(acc, mov_ri(tmp, al_head(ws)), mov_mr32(int64_t{4}, off, tmp)),
      tmp,
      (off + int64_t{4}),
      al_tail(ws)
    );
  }
}

/// Materialize a 128-bit constant via instructions into `[rsp + off]` and load into `xmm` (clobbers `tmp`).
// local
[[nodiscard]] AlVal xa_aead_load_xmm128(auto acc, auto xmm, auto tmp, auto off, auto ws) {
  return xa_asm(xa_aead_store_u32s(acc, tmp, off, ws), movdqu_xm(xmm, int64_t{4}, off));
}

/// Emit `66 [REX] 0F opc2 ModRM` (e.g., pand=0xDB, por=0xEB).
// local
[[nodiscard]] AlVal xa_aead_sse2(auto acc, auto opc2, auto dst, auto src) {
  const auto rex = xa_md_rex(dst, src);
  const auto m = xa_md_modrm(dst, src);
  return xa_aead_emit_bytes(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, opc2, m); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, opc2, m); })
  );
}

/// Emit `66 [REX] 0F 38 opc3 ModRM` (aesenc=0xDC, aesenclast=0xDD).
// local
[[nodiscard]] AlVal xa_aead_sse38(auto acc, auto opc3, auto dst, auto src) {
  const auto rex = xa_md_rex(dst, src);
  const auto m = xa_md_modrm(dst, src);
  return xa_aead_emit_bytes(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, int64_t{56}, opc3, m); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, int64_t{56}, opc3, m); })
  );
}

/// Emit `66 [REX] 0F 3A opc3 ModRM imm8` (aeskeygenassist=0xDF, pclmulqdq=0x44).
// local
[[nodiscard]] AlVal xa_aead_sse3a_imm(auto acc, auto opc3, auto dst, auto src, auto imm) {
  const auto rex = xa_md_rex(dst, src);
  const auto m = xa_md_modrm(dst, src);
  return xa_aead_emit_bytes(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, int64_t{58}, opc3, m, imm); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, int64_t{58}, opc3, m, imm); })
  );
}

/// Emit `66 [REX.B] 0F opc /ext dst, imm8` (pslldq/psrldq/psllq/psrlq/psrad).
// local
[[nodiscard]] AlVal xa_aead_sse_shift(auto acc, auto opc, auto ext, auto dst, auto imm) {
  const auto rex = xa_md_rex(int64_t{0}, dst);
  const auto m = xa_md_modrm(ext, dst);
  return xa_aead_emit_bytes(
    acc,
    al_if((rex == int64_t{0}), [&]() { return al_list(int64_t{102}, int64_t{15}, opc, m, imm); }, [&]() { return al_list(int64_t{102}, rex, int64_t{15}, opc, m, imm); })
  );
}

/// Emit 3-byte VEX (L=1, pp=66, W=0) instruction with optional trailing imm8 (imm < 0 omits imm8).
// local
[[nodiscard]] AlVal xa_aead_vex256(auto acc, auto mmmmm, auto vvvv, auto opc, auto reg, auto rm, auto imm) {
  const auto r_inv = ((reg >= int64_t{8}) ? int64_t{0} : int64_t{128});
  const auto b_inv = ((rm >= int64_t{8}) ? int64_t{0} : int64_t{32});
  const auto b1 = (r_inv + int64_t{64} + b_inv + mmmmm);
  const auto b2 = (((int64_t{15} - vvvv) * int64_t{8}) + int64_t{5});
  const auto m = xa_md_modrm(reg, rm);
  return xa_aead_emit_bytes(
    acc,
    al_if((imm < int64_t{0}), [&]() { return al_list(int64_t{196}, b1, b2, opc, m); }, [&]() { return al_list(int64_t{196}, b1, b2, opc, m, imm); })
  );
}

/// Emit `aesenc dst, src`.
// local
[[nodiscard]] AlVal xa_aead_aesenc(auto acc, auto dst, auto src) {
  return xa_aead_sse38(acc, int64_t{220}, dst, src);
}

/// Emit `aesenclast dst, src`.
// local
[[nodiscard]] AlVal xa_aead_aesenclast(auto acc, auto dst, auto src) {
  return xa_aead_sse38(acc, int64_t{221}, dst, src);
}

/// Emit `aeskeygenassist dst, src, imm8`.
// local
[[nodiscard]] AlVal xa_aead_aeskeygen(auto acc, auto dst, auto src, auto imm) {
  return xa_aead_sse3a_imm(acc, int64_t{223}, dst, src, imm);
}

/// Emit `pclmulqdq dst, src, imm8`.
// local
[[nodiscard]] AlVal xa_aead_pclmul(auto acc, auto dst, auto src, auto imm) {
  return xa_aead_sse3a_imm(acc, int64_t{68}, dst, src, imm);
}

/// Emit `pslldq dst, imm8` (byte shift left).
// local
[[nodiscard]] AlVal xa_aead_pslldq(auto acc, auto dst, auto imm) {
  return xa_aead_sse_shift(acc, int64_t{115}, int64_t{7}, dst, imm);
}

/// Emit `psrldq dst, imm8` (byte shift right).
// local
[[nodiscard]] AlVal xa_aead_psrldq(auto acc, auto dst, auto imm) {
  return xa_aead_sse_shift(acc, int64_t{115}, int64_t{3}, dst, imm);
}

/// Emit `psllq dst, imm8` (64-bit lane shift left).
// local
[[nodiscard]] AlVal xa_aead_psllq(auto acc, auto dst, auto imm) {
  return xa_aead_sse_shift(acc, int64_t{115}, int64_t{6}, dst, imm);
}

/// Emit `psrlq dst, imm8` (64-bit lane shift right).
// local
[[nodiscard]] AlVal xa_aead_psrlq(auto acc, auto dst, auto imm) {
  return xa_aead_sse_shift(acc, int64_t{115}, int64_t{2}, dst, imm);
}

/// Emit `psrad dst, imm8` (32-bit lane arithmetic shift right).
// local
[[nodiscard]] AlVal xa_aead_psrad(auto acc, auto dst, auto imm) {
  return xa_aead_sse_shift(acc, int64_t{114}, int64_t{4}, dst, imm);
}

/// Emit `pand dst, src`.
// local
[[nodiscard]] AlVal xa_aead_pand(auto acc, auto dst, auto src) {
  return xa_aead_sse2(acc, int64_t{219}, dst, src);
}

/// Emit `por dst, src`.
// local
[[nodiscard]] AlVal xa_aead_por(auto acc, auto dst, auto src) {
  return xa_aead_sse2(acc, int64_t{235}, dst, src);
}

/// Emit `vpshufd dst, src, imm8` (256-bit AVX2).
// local
[[nodiscard]] AlVal xa_aead_vpshufd(auto acc, auto dst, auto src, auto imm) {
  return xa_aead_vex256(acc, int64_t{1}, int64_t{0}, int64_t{112}, dst, src, imm);
}

/// Emit `vpslld dst, src, imm8` (256-bit AVX2).
// local
[[nodiscard]] AlVal xa_aead_vpslld(auto acc, auto dst, auto src, auto imm) {
  return xa_aead_vex256(acc, int64_t{1}, dst, int64_t{114}, int64_t{6}, src, imm);
}

/// Emit `vpsrld dst, src, imm8` (256-bit AVX2).
// local
[[nodiscard]] AlVal xa_aead_vpsrld(auto acc, auto dst, auto src, auto imm) {
  return xa_aead_vex256(acc, int64_t{1}, dst, int64_t{114}, int64_t{2}, src, imm);
}

/// Emit `vpor dst, src1, src2` (256-bit AVX2).
// local
[[nodiscard]] AlVal xa_aead_vpor(auto acc, auto dst, auto src1, auto src2) {
  return xa_aead_vex256(acc, int64_t{1}, src1, int64_t{235}, dst, src2, int64_t{-1});
}

/// Emit `vinserti128 dst, src1, xmm_src2, imm8`.
// local
[[nodiscard]] AlVal xa_aead_vinserti128(auto acc, auto dst, auto src1, auto src2, auto imm) {
  return xa_aead_vex256(acc, int64_t{3}, src1, int64_t{56}, dst, src2, imm);
}

/// Emit `vextracti128 xmm_dst, ymm_src, imm8`.
// local
[[nodiscard]] AlVal xa_aead_vextracti128(auto acc, auto dst, auto src, auto imm) {
  return xa_aead_vex256(acc, int64_t{3}, int64_t{0}, int64_t{57}, src, dst, imm);
}

/// Little-endian bytes of the displacement `v` as disp8 (`n` = 1) or disp32 (`n` = 4).
// local
[[nodiscard]] AlVal xa_aead_le(auto v, auto n) {
  if (n == int64_t{1}) {
    return al_list((v & int64_t{255}));
  } else {
    return al_list(
      (v & int64_t{255}),
      (al_shr(v, int64_t{8}) & int64_t{255}),
      (al_shr(v, int64_t{16}) & int64_t{255}),
      (al_shr(v, int64_t{24}) & int64_t{255})
    );
  }
}

/// ModRM [+ SIB] + displacement bytes for `[base + disp]` with ModRM.reg = `reg` (disp8 = disp / `sc` when that is
/// exact and fits, else disp32; `sc` is the EVEX disp8*N scale, 1 otherwise; an rsp/r12 base takes the SIB byte 0x24,
/// and rbp/r13 never use the displacement-free mod 00 form).
// local
[[nodiscard]] AlVal xa_aead_memopn(auto reg, auto base, auto disp, auto sc) {
  const auto rm = al_mod(base, int64_t{8});
  const auto q = al_div(disp, sc);
  const auto n = ((((q * sc) == disp) && (q >= int64_t{-128}) && (q <= int64_t{127})) ? int64_t{1} : int64_t{4});
  const auto m = (((n == int64_t{1}) ? int64_t{64} : int64_t{128}) + (al_mod(reg, int64_t{8}) * int64_t{8}) + rm);
  const auto d = al_if((n == int64_t{1}), [&]() { return xa_aead_le(q, int64_t{1}); }, [&]() { return xa_aead_le(disp, int64_t{4}); });
  return al_cons(m, al_if((rm == int64_t{4}), [&]() { return al_cons(int64_t{36}, d); }, [&]() { return d; }));
}

/// ModRM [+ SIB] + displacement bytes for `[base + disp]` (legacy, VEX and GPR forms: unscaled disp8).
// local
[[nodiscard]] AlVal xa_aead_memop(auto reg, auto base, auto disp) {
  return xa_aead_memopn(reg, base, disp, int64_t{1});
}

/// Emit a REX.W general-purpose instruction with opcode bytes `opcs`, ModRM.reg `reg`, a `[base + disp]` operand
/// and trailing bytes `tail` (an imm8 or nil).
// local
[[nodiscard]] AlVal xa_aead_gm(auto acc, auto opcs, auto reg, auto base, auto disp, auto tail) {
  return xa_aead_emit_bytes(
    acc,
    al_cons((int64_t{72} + ((reg >= int64_t{8}) ? int64_t{4} : int64_t{0}) + ((base >= int64_t{8}) ? int64_t{1} : int64_t{0})), al_append(opcs, al_append(xa_aead_memop(reg, base, disp), tail)))
  );
}

/// Emit `mov r64, [base + disp]`.
// local
[[nodiscard]] AlVal xa_aead_ldq(auto acc, auto r, auto base, auto disp) {
  return xa_aead_gm(acc, sexp(int64_t{139}), r, base, disp, nullptr);
}

/// Emit `mov [base + disp], r64`.
// local
[[nodiscard]] AlVal xa_aead_stq(auto acc, auto base, auto disp, auto r) {
  return xa_aead_gm(acc, sexp(int64_t{137}), r, base, disp, nullptr);
}

/// Emit `add r64, [base + disp]`.
// local
[[nodiscard]] AlVal xa_aead_addq_m(auto acc, auto r, auto base, auto disp) {
  return xa_aead_gm(acc, sexp(int64_t{3}), r, base, disp, nullptr);
}

/// Emit `adc r64, [base + disp]`.
// local
[[nodiscard]] AlVal xa_aead_adcq_m(auto acc, auto r, auto base, auto disp) {
  return xa_aead_gm(acc, sexp(int64_t{19}), r, base, disp, nullptr);
}

/// Emit `xor r64, [base + disp]`.
// local
[[nodiscard]] AlVal xa_aead_xorq_m(auto acc, auto r, auto base, auto disp) {
  return xa_aead_gm(acc, sexp(int64_t{51}), r, base, disp, nullptr);
}

/// Emit `imul r64, [base + disp]` (low 64 bits of the product).
// local
[[nodiscard]] AlVal xa_aead_imulq_m(auto acc, auto r, auto base, auto disp) {
  return xa_aead_gm(acc, sexp(int64_t{15}, int64_t{175}), r, base, disp, nullptr);
}

/// Emit `adc r64, imm8` (sign-extended imm8).
// local
[[nodiscard]] AlVal xa_aead_adc_ri8(auto acc, auto r, auto imm) {
  return xa_aead_emit_bytes(
    acc,
    al_list(
      (int64_t{72} + ((r >= int64_t{8}) ? int64_t{1} : int64_t{0})),
      int64_t{131},
      (int64_t{208} + al_mod(r, int64_t{8})),
      (imm & int64_t{255})
    )
  );
}

/// Emit a 3-byte VEX instruction: `l` = 0 (xmm) or 1 (ymm), `pp` (1 = 66, 2 = F3), map `mm` (1 = 0F, 2 = 0F38,
/// 3 = 0F3A), second source `v` (register 0 when unused), ModRM.reg `reg` and register `rm`; `imm` < 0 omits imm8.
// local
[[nodiscard]] AlVal xa_aead_vx(auto acc, auto l, auto pp, auto mm, auto v, auto opc, auto reg, auto rm, auto imm) {
  const auto b1 = (((reg >= int64_t{8}) ? int64_t{0} : int64_t{128}) + int64_t{64} + ((rm >= int64_t{8}) ? int64_t{0} : int64_t{32}) + mm);
  const auto b2 = (((int64_t{15} - v) * int64_t{8}) + (l * int64_t{4}) + pp);
  const auto m = xa_md_modrm(reg, rm);
  return xa_aead_emit_bytes(
    acc,
    al_if((imm < int64_t{0}), [&]() { return al_list(int64_t{196}, b1, b2, opc, m); }, [&]() { return al_list(int64_t{196}, b1, b2, opc, m, imm); })
  );
}

/// As `xa-aead-vx` with a `[base + disp]` memory operand in place of the register `rm`.
// local
[[nodiscard]] AlVal xa_aead_vxm(auto acc, auto l, auto pp, auto mm, auto v, auto opc, auto reg, auto base, auto disp, auto imm) {
  const auto b1 = (((reg >= int64_t{8}) ? int64_t{0} : int64_t{128}) + int64_t{64} + ((base >= int64_t{8}) ? int64_t{0} : int64_t{32}) + mm);
  const auto b2 = (((int64_t{15} - v) * int64_t{8}) + (l * int64_t{4}) + pp);
  return xa_aead_emit_bytes(
    acc,
    al_cons(int64_t{196}, al_cons(b1, al_cons(b2, al_cons(opc, al_append(xa_aead_memop(reg, base, disp), al_if((imm < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(imm); }))))))
  );
}

/// Emit `vmovdqu ymm, [base + disp]`.
// local
[[nodiscard]] AlVal xa_aead_yld(auto acc, auto y, auto base, auto disp) {
  return xa_aead_vxm(
    acc,
    int64_t{1},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{111},
    y,
    base,
    disp,
    int64_t{-1}
  );
}

/// Emit `vmovdqu [base + disp], ymm`.
// local
[[nodiscard]] AlVal xa_aead_yst(auto acc, auto base, auto disp, auto y) {
  return xa_aead_vxm(
    acc,
    int64_t{1},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{127},
    y,
    base,
    disp,
    int64_t{-1}
  );
}

/// Emit `vpaddd ymm_dst, ymm_src, [base + disp]`.
// local
[[nodiscard]] AlVal xa_aead_ypaddd_m(auto acc, auto dst, auto src, auto base, auto disp) {
  return xa_aead_vxm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    src,
    int64_t{254},
    dst,
    base,
    disp,
    int64_t{-1}
  );
}

/// Emit `vpxor ymm_dst, ymm_src, [base + disp]`.
// local
[[nodiscard]] AlVal xa_aead_ypxor_m(auto acc, auto dst, auto src, auto base, auto disp) {
  return xa_aead_vxm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{1},
    src,
    int64_t{239},
    dst,
    base,
    disp,
    int64_t{-1}
  );
}

/// Emit `vpshufb ymm_dst, ymm_src, [base + disp]`.
// local
[[nodiscard]] AlVal xa_aead_ypshufb_m(auto acc, auto dst, auto src, auto base, auto disp) {
  return xa_aead_vxm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{2},
    src,
    int64_t{0},
    dst,
    base,
    disp,
    int64_t{-1}
  );
}

/// Emit `vbroadcasti128 ymm, [base + disp]`.
// local
[[nodiscard]] AlVal xa_aead_ybcast_m(auto acc, auto y, auto base, auto disp) {
  return xa_aead_vxm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{90},
    y,
    base,
    disp,
    int64_t{-1}
  );
}

/// Emit `vperm2i128 ymm_dst, ymm_src1, ymm_src2, imm8`.
// local
[[nodiscard]] AlVal xa_aead_vperm2i128(auto acc, auto dst, auto src1, auto src2, auto imm) {
  return xa_aead_vx(acc, int64_t{1}, int64_t{1}, int64_t{3}, src1, int64_t{70}, dst, src2, imm);
}

/// Emit EVEX `vprold ymm_dst, ymm_src, imm8` (AVX-512VL rotate left within 32-bit lanes; registers 0..15).
// local
[[nodiscard]] AlVal xa_aead_vprold(auto acc, auto dst, auto src, auto imm) {
  return xa_aead_emit_bytes(
    acc,
    al_list(
      int64_t{98},
      (int64_t{209} + ((src >= int64_t{8}) ? int64_t{0} : int64_t{32})),
      (((int64_t{15} - dst) * int64_t{8}) + int64_t{5}),
      int64_t{40},
      int64_t{114},
      (int64_t{200} + al_mod(src, int64_t{8})),
      imm
    )
  );
}

/// EVEX prefix bytes (62 P0 P1 P2, unmasked, no broadcast) for vector length `ll` (0 xmm, 1 ymm, 2 zmm), `pp`, map
/// `mm`, W bit `w`, second source `v` and ModRM.reg `reg` (registers 0..31); `rm` is a register, or a base GPR when
/// `mem` (EVEX.X stays set).
[[nodiscard]] AlVal xa_aead_evp(auto ll, auto pp, auto mm, auto w, auto v, auto reg, auto rm, auto mem) {
  return al_list(
    int64_t{98},
    ((((reg & int64_t{8}) == int64_t{0}) ? int64_t{128} : int64_t{0}) + ((al_truthy(mem) || (rm < int64_t{16})) ? int64_t{64} : int64_t{0}) + (((rm & int64_t{8}) == int64_t{0}) ? int64_t{32} : int64_t{0}) + ((reg < int64_t{16}) ? int64_t{16} : int64_t{0}) + mm),
    ((w * int64_t{128}) + ((int64_t{15} - (v & int64_t{15})) * int64_t{8}) + int64_t{4} + pp),
    ((ll * int64_t{32}) + ((v < int64_t{16}) ? int64_t{8} : int64_t{0}))
  );
}

/// Emit an EVEX register-form instruction (fields as in `xa-aead-evp`); `imm` < 0 omits imm8.
// local
[[nodiscard]] AlVal xa_aead_ev(auto acc, auto ll, auto pp, auto mm, auto w, auto v, auto opc, auto reg, auto rm, auto imm) {
  return xa_aead_emit_bytes(
    acc,
    al_append(xa_aead_evp(ll, pp, mm, w, v, reg, rm, nullptr), al_cons(opc, al_cons(xa_md_modrm(reg, rm), al_if((imm < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(imm); }))))
  );
}

/// As `xa-aead-ev` with a `[base + disp]` operand whose disp8 is compressed by the memory operand size `n`.
// local
[[nodiscard]] AlVal xa_aead_evm(auto acc, auto ll, auto pp, auto mm, auto w, auto v, auto opc, auto reg, auto base, auto disp, auto n, auto imm) {
  return xa_aead_emit_bytes(
    acc,
    al_append(xa_aead_evp(ll, pp, mm, w, v, reg, base, true), al_cons(opc, al_append(xa_aead_memopn(reg, base, disp, n), al_if((imm < int64_t{0}), [&]() { return nullptr; }, [&]() { return al_list(imm); }))))
  );
}

/// Emit a 512-bit EVEX.66 register-form `dst <- a op b` in map `mm` with W bit `w` (vpxord, vpaddd, vpshufb, vaesenc,
/// vpclmulqdq, vpternlogq, vshufi64x2).
// local
[[nodiscard]] AlVal xa_aead_z3(auto acc, auto mm, auto w, auto opc, auto dst, auto a, auto b, auto imm) {
  return xa_aead_ev(acc, int64_t{2}, int64_t{1}, mm, w, a, opc, dst, b, imm);
}

/// Emit `vmovdqu64 zmm, [base + disp]`.
// local
[[nodiscard]] AlVal xa_aead_zld(auto acc, auto z, auto base, auto disp) {
  return xa_aead_evm(
    acc,
    int64_t{2},
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{111},
    z,
    base,
    disp,
    int64_t{64},
    int64_t{-1}
  );
}

/// Emit `vmovdqu64 [base + disp], zmm`.
// local
[[nodiscard]] AlVal xa_aead_zst(auto acc, auto base, auto disp, auto z) {
  return xa_aead_evm(
    acc,
    int64_t{2},
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{127},
    z,
    base,
    disp,
    int64_t{64},
    int64_t{-1}
  );
}

/// Emit `vpxord zmm_dst, zmm_a, zmm_b`.
// local
[[nodiscard]] AlVal xa_aead_zxor(auto acc, auto dst, auto a, auto b) {
  return xa_aead_z3(acc, int64_t{1}, int64_t{0}, int64_t{239}, dst, a, b, int64_t{-1});
}

/// Emit `vbroadcasti32x4 zmm, [rsp + off]` (the 16 bytes into all 4 lanes).
// local
[[nodiscard]] AlVal xa_aead_zbcast(auto acc, auto z, auto off) {
  return xa_aead_evm(
    acc,
    int64_t{2},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{90},
    z,
    int64_t{4},
    off,
    int64_t{16},
    int64_t{-1}
  );
}

/// Emit BMI2 `mulx hi, lo, src` (hi:lo = rdx * src, flags untouched).
// local
[[nodiscard]] AlVal xa_aead_mulx(auto acc, auto hi, auto lo, auto src) {
  return xa_aead_emit_bytes(
    acc,
    al_list(
      int64_t{196},
      (((hi >= int64_t{8}) ? int64_t{0} : int64_t{128}) + int64_t{64} + ((src >= int64_t{8}) ? int64_t{0} : int64_t{32}) + int64_t{2}),
      (int64_t{128} + ((int64_t{15} - lo) * int64_t{8}) + int64_t{3}),
      int64_t{246},
      xa_md_modrm(hi, src)
    )
  );
}

/// Emit BMI2 `mulx hi, lo, [base + disp]`.
// local
[[nodiscard]] AlVal xa_aead_mulx_m(auto acc, auto hi, auto lo, auto base, auto disp) {
  return xa_aead_emit_bytes(
    acc,
    al_cons(int64_t{196}, al_cons((((hi >= int64_t{8}) ? int64_t{0} : int64_t{128}) + int64_t{64} + ((base >= int64_t{8}) ? int64_t{0} : int64_t{32}) + int64_t{2}), al_cons((int64_t{128} + ((int64_t{15} - lo) * int64_t{8}) + int64_t{3}), al_cons(int64_t{246}, xa_aead_memop(hi, base, disp)))))
  );
}

/// Emit `vzeroall` (clears every ymm register, including key and keystream material).
// local
[[nodiscard]] AlVal xa_aead_vzeroall(auto acc) {
  return xa_aead_emit_bytes(acc, sexp(int64_t{197}, int64_t{252}, int64_t{119}));
}

/// Store `n` zero 16-byte words (xmm1 must be zero) from `[rsp + off]` with legacy SSE stores.
// local
[[nodiscard]] AlVal xa_aead_wipe16(auto acc, auto off, auto n) {
  if (n == int64_t{0}) {
    return acc;
  } else {
    return xa_aead_wipe16(
      xa_asm(acc, movdqu_mx(int64_t{4}, off, int64_t{1})),
      (off + int64_t{16}),
      (n - int64_t{1})
    );
  }
}

/// Zero xmm`i`..xmm15 with legacy `pxor` (no AVX requirement).
// local
[[nodiscard]] AlVal xa_aead_zero_xmms(auto acc, auto i) {
  if (i > int64_t{15}) {
    return acc;
  } else {
    return xa_aead_zero_xmms(xa_asm(acc, pxor_xx(i, i)), (i + int64_t{1}));
  }
}

/// Store `n` zero ymm words (ymm0 must be zero) from `[rsp + off]`, wiping a stack frame region.
// local
[[nodiscard]] AlVal xa_aead_wipe_frame(auto acc, auto off, auto n) {
  if (n == int64_t{0}) {
    return acc;
  } else {
    return xa_aead_wipe_frame(
      xa_aead_yst(acc, int64_t{4}, off, int64_t{0}),
      (off + int64_t{32}),
      (n - int64_t{1})
    );
  }
}

/// Emit `rt_aead_hw_probe(rdi=dummy) -> rax=flags` (bit layout above; 1 = portable only).
/// `ALIEN_NO_HW_AEAD=1` forces 1, `=2` clears bits 3, 4, 6 and 7 (4-block AES-NI / AVX2 leaves), `=3` clears bits
/// 6 and 7 (no 512-bit VAES/IFMA loops), and `=4` clears only bit 7 (AVX-512 vpmuludq instead of IFMA).
// local
[[nodiscard]] AlVal xa_rt_aead_probe_onto(auto acc) {
  return xa_asm(
    acc,
    label("rt_aead_hw_probe"),
    mov_ri(int64_t{7}, int64_t{-1}),
    mov_rrip(int64_t{8}, "rt_cli_envp"),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", ".Laead_probe_cpuid"),
    sub_ri(int64_t{4}, int64_t{24}),
    mov_ri(int64_t{0}, int64_t{1162431553}),
    mov_mr32(int64_t{4}, int64_t{0}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1330536270}),
    mov_mr32(int64_t{4}, int64_t{4}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1599555679}),
    mov_mr32(int64_t{4}, int64_t{8}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1145128257}),
    mov_mr32(int64_t{4}, int64_t{12}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{61}),
    mov_mr8(int64_t{4}, int64_t{16}, int64_t{0}),
    label(".Laead_env_lp"),
    mov_rm(int64_t{9}, int64_t{8}, int64_t{0}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", ".Laead_env_none"),
    add_ri(int64_t{8}, int64_t{8}),
    mov_rr(int64_t{10}, int64_t{4}),
    mov_ri(int64_t{11}, int64_t{17}),
    label(".Laead_env_cmp"),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", ".Laead_env_hit"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    movzx_rm8(int64_t{2}, int64_t{10}, int64_t{0}),
    cmp_rr(int64_t{0}, int64_t{2}),
    jcc("ne", ".Laead_env_lp"),
    add_ri(int64_t{9}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    sub_ri(int64_t{11}, int64_t{1}),
    jmp(".Laead_env_cmp"),
    label(".Laead_env_hit"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Laead_env_lp"),
    movzx_rm8(int64_t{10}, int64_t{9}, int64_t{1}),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("ne", ".Laead_env_lp"),
    cmp_ri(int64_t{0}, int64_t{49}),
    jcc("e", ".Laead_env_sw"),
    mov_ri(int64_t{7}, int64_t{-193}),
    cmp_ri(int64_t{0}, int64_t{51}),
    jcc("e", ".Laead_env_none"),
    mov_ri(int64_t{7}, int64_t{-129}),
    cmp_ri(int64_t{0}, int64_t{52}),
    jcc("e", ".Laead_env_none"),
    mov_ri(int64_t{7}, int64_t{-1}),
    cmp_ri(int64_t{0}, int64_t{50}),
    jcc("ne", ".Laead_env_lp"),
    mov_ri(int64_t{7}, int64_t{-217}),
    jmp(".Laead_env_none"),
    label(".Laead_env_sw"),
    add_ri(int64_t{4}, int64_t{24}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret(),
    label(".Laead_env_none"),
    add_ri(int64_t{4}, int64_t{24}),
    label(".Laead_probe_cpuid"),
    push(int64_t{3}),
    mov_ri(int64_t{8}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{1}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    mov_rr(int64_t{9}, int64_t{1}),
    mov_rr(int64_t{10}, int64_t{9}),
    and_ri(int64_t{10}, int64_t{33554946}),
    cmp_ri(int64_t{10}, int64_t{33554946}),
    jcc("ne", ".Laead_probe_chk_avx2"),
    or_ri(int64_t{8}, int64_t{2}),
    label(".Laead_probe_chk_avx2"),
    mov_rr(int64_t{10}, int64_t{9}),
    and_ri(int64_t{10}, int64_t{402653184}),
    cmp_ri(int64_t{10}, int64_t{402653184}),
    jcc("ne", ".Laead_probe_done"),
    xor_rr(int64_t{1}, int64_t{1}),
    xgetbv(),
    mov_rr(int64_t{11}, int64_t{0}),
    and_ri(int64_t{0}, int64_t{6}),
    cmp_ri(int64_t{0}, int64_t{6}),
    jcc("ne", ".Laead_probe_done"),
    xor_rr(int64_t{0}, int64_t{0}),
    cpuid(),
    cmp_ri(int64_t{0}, int64_t{7}),
    jcc("b", ".Laead_probe_done"),
    mov_ri(int64_t{0}, int64_t{7}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    test_ri(int64_t{3}, int64_t{32}),
    jcc("e", ".Laead_probe_done"),
    or_ri(int64_t{8}, int64_t{4}),
    mov_rr(int64_t{10}, int64_t{1}),
    and_ri(int64_t{10}, int64_t{1536}),
    cmp_ri(int64_t{10}, int64_t{1536}),
    jcc("ne", ".Laead_probe_avx512"),
    test_ri(int64_t{8}, int64_t{2}),
    jcc("e", ".Laead_probe_avx512"),
    or_ri(int64_t{8}, int64_t{8}),
    label(".Laead_probe_avx512"),
    mov_ri(int64_t{9}, int64_t{2147549440LL}),
    mov_rr(int64_t{10}, int64_t{3}),
    and_rr(int64_t{10}, int64_t{9}),
    cmp_rr(int64_t{10}, int64_t{9}),
    jcc("ne", ".Laead_probe_done"),
    and_ri(int64_t{11}, int64_t{230}),
    cmp_ri(int64_t{11}, int64_t{230}),
    jcc("ne", ".Laead_probe_done"),
    or_ri(int64_t{8}, int64_t{16}),
    test_ri(int64_t{3}, int64_t{2097152}),
    jcc("e", ".Laead_probe_bw"),
    or_ri(int64_t{8}, int64_t{128}),
    label(".Laead_probe_bw"),
    test_ri(int64_t{3}, int64_t{1073741824}),
    jcc("e", ".Laead_probe_done"),
    test_ri(int64_t{8}, int64_t{8}),
    jcc("e", ".Laead_probe_done"),
    or_ri(int64_t{8}, int64_t{64}),
    label(".Laead_probe_done"),
    and_rr(int64_t{8}, int64_t{7}),
    xor_rr(int64_t{11}, int64_t{11}),
    pop(int64_t{3}),
    mov_rr(int64_t{0}, int64_t{8}),
    ret()
  );
}

/// Expand one AES round key into xmm `dst` from lane `shuf` of aeskeygenassist(`src`, rcon) and store it to
/// `[rsp + off]` (clobbers xmm1, xmm2). AES-128 uses dst = src = xmm0 with lane 0xFF.
// local
[[nodiscard]] AlVal xa_aead_rk_step(auto acc, auto dst, auto src, auto rcon, auto shuf, auto off) {
  const auto a1 = xa_aead_aeskeygen(acc, int64_t{1}, src, rcon);
  const auto a2 = xa_asm(a1, pshufd_xxi(int64_t{1}, int64_t{1}, shuf), movdqa_xx(int64_t{2}, dst));
  const auto a3 = xa_aead_pslldq(a2, int64_t{2}, int64_t{4});
  const auto a4 = xa_asm(a3, pxor_xx(dst, int64_t{2}));
  const auto a5 = xa_aead_pslldq(a4, int64_t{2}, int64_t{4});
  const auto a6 = xa_asm(a5, pxor_xx(dst, int64_t{2}));
  const auto a7 = xa_aead_pslldq(a6, int64_t{2}, int64_t{4});
  return xa_asm(
    a7,
    pxor_xx(dst, int64_t{2}),
    pxor_xx(dst, int64_t{1}),
    movdqu_mx(int64_t{4}, off, dst)
  );
}

/// Expand AES-128 round keys 1..10 from `xmm0` (key) into `[rsp + 16..175]`.
// local
[[nodiscard]] AlVal xa_aead_aes128_expand_loop(auto acc, auto rcons, auto off) {
  if (al_is_null(rcons)) {
    return acc;
  } else {
    return xa_aead_aes128_expand_loop(
      xa_aead_rk_step(acc, int64_t{0}, int64_t{0}, al_head(rcons), int64_t{255}, off),
      al_tail(rcons),
      (off + int64_t{16})
    );
  }
}

/// Emit AES-128 key expansion from `[rdi]` (key_ptr) into `[rsp + 0..175]`.
// local
[[nodiscard]] AlVal xa_aead_aes128_expand_onto(auto acc) {
  return xa_aead_aes128_expand_loop(
    xa_asm(
      acc,
      movdqu_xm(int64_t{0}, int64_t{7}, int64_t{0}),
      movdqu_mx(int64_t{4}, int64_t{0}, int64_t{0})
    ),
    sexp(
      int64_t{1},
      int64_t{2},
      int64_t{4},
      int64_t{8},
      int64_t{16},
      int64_t{32},
      int64_t{64},
      int64_t{128},
      int64_t{27},
      int64_t{54}
    ),
    int64_t{16}
  );
}

/// Expand AES-256 round-key pairs into `[rsp + off]`: even keys take SubWord(RotWord) + rcon of xmm3's last word,
/// odd keys take SubWord of xmm0's last word (FIPS 197 section 5.2, Nk = 8).
// local
[[nodiscard]] AlVal xa_aead_aes256_expand_loop(auto acc, auto rcons, auto off) {
  const auto a1 = xa_aead_rk_step(acc, int64_t{0}, int64_t{3}, al_head(rcons), int64_t{255}, off);
  if (al_is_null(al_tail(rcons))) {
    return a1;
  } else {
    return xa_aead_aes256_expand_loop(
      xa_aead_rk_step(
        a1,
        int64_t{3},
        int64_t{0},
        int64_t{0},
        int64_t{170},
        (off + int64_t{16})
      ),
      al_tail(rcons),
      (off + int64_t{32})
    );
  }
}

/// Emit AES-256 key expansion from `[rdi]` (32-byte key_ptr) into `[rsp + 0..239]`.
// local
[[nodiscard]] AlVal xa_aead_aes256_expand_onto(auto acc) {
  return xa_aead_aes256_expand_loop(
    xa_asm(
      acc,
      movdqu_xm(int64_t{0}, int64_t{7}, int64_t{0}),
      movdqu_xm(int64_t{3}, int64_t{7}, int64_t{16}),
      movdqu_mx(int64_t{4}, int64_t{0}, int64_t{0}),
      movdqu_mx(int64_t{4}, int64_t{16}, int64_t{3})
    ),
    sexp(
      int64_t{1},
      int64_t{2},
      int64_t{4},
      int64_t{8},
      int64_t{16},
      int64_t{32},
      int64_t{64}
    ),
    int64_t{32}
  );
}

/// Emit the AES-128 (`nr` = 10) or AES-256 (`nr` = 14) key schedule from `[rdi]` into `[rsp + 0 .. 16 * nr + 15]`.
// local
[[nodiscard]] AlVal xa_aead_expand_onto(auto acc, auto nr) {
  if (nr == int64_t{14}) {
    return xa_aead_aes256_expand_onto(acc);
  } else {
    return xa_aead_aes128_expand_onto(acc);
  }
}

/// Apply the remaining AES rounds to `xmm_blk` using round keys at `[rsp + rk-off .. last]` (clobbers xmm15).
// local
[[nodiscard]] AlVal xa_aead_enc1_loop(auto acc, auto blk, auto rk_off, auto last) {
  if (rk_off == last) {
    return xa_aead_aesenclast(
      xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, last)),
      blk,
      int64_t{15}
    );
  } else {
    return xa_aead_enc1_loop(
      xa_aead_aesenc(
        xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, rk_off)),
        blk,
        int64_t{15}
      ),
      blk,
      (rk_off + int64_t{16}),
      last
    );
  }
}

/// Encrypt 1 block in `xmm_blk` with `nr` rounds using round keys at `[rsp + 0..]`.
// local
[[nodiscard]] AlVal xa_aead_enc1(auto acc, auto blk, auto nr) {
  return xa_aead_enc1_loop(
    xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, int64_t{0}), pxor_xx(blk, int64_t{15})),
    blk,
    int64_t{16},
    (nr * int64_t{16})
  );
}

/// Apply the remaining AES rounds to 4 independent blocks in `xmm0..xmm3` (4 aesenc chains in flight, clobbers xmm15).
// local
[[nodiscard]] AlVal xa_aead_enc4_loop(auto acc, auto rk_off, auto last) {
  if (rk_off == last) {
    const auto a0 = xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, last));
    const auto a1 = xa_aead_aesenclast(a0, int64_t{0}, int64_t{15});
    const auto a2 = xa_aead_aesenclast(a1, int64_t{1}, int64_t{15});
    const auto a3 = xa_aead_aesenclast(a2, int64_t{2}, int64_t{15});
    return xa_aead_aesenclast(a3, int64_t{3}, int64_t{15});
  } else {
    const auto a0 = xa_asm(acc, movdqu_xm(int64_t{15}, int64_t{4}, rk_off));
    const auto a1 = xa_aead_aesenc(a0, int64_t{0}, int64_t{15});
    const auto a2 = xa_aead_aesenc(a1, int64_t{1}, int64_t{15});
    const auto a3 = xa_aead_aesenc(a2, int64_t{2}, int64_t{15});
    const auto a4 = xa_aead_aesenc(a3, int64_t{3}, int64_t{15});
    return xa_aead_enc4_loop(a4, (rk_off + int64_t{16}), last);
  }
}

/// Encrypt 4 blocks in `xmm0..xmm3` with `nr` rounds using round keys at `[rsp + 0..]`.
// local
[[nodiscard]] AlVal xa_aead_enc4(auto acc, auto nr) {
  return xa_aead_enc4_loop(
    xa_asm(
      acc,
      movdqu_xm(int64_t{15}, int64_t{4}, int64_t{0}),
      pxor_xx(int64_t{0}, int64_t{15}),
      pxor_xx(int64_t{1}, int64_t{15}),
      pxor_xx(int64_t{2}, int64_t{15}),
      pxor_xx(int64_t{3}, int64_t{15})
    ),
    int64_t{16},
    (nr * int64_t{16})
  );
}

/// Encrypt 1 block in `xmm_blk` with AES-128 round keys at `[base + off..last]` (clobbers xmm15).
// local
[[nodiscard]] AlVal xa_aead_enc1_base_loop(auto acc, auto base, auto blk, auto off, auto last) {
  const auto a0 = xa_asm(acc, movdqu_xm(int64_t{15}, base, off));
  const auto a1 = al_if((off == last), [&]() { return xa_aead_aesenclast(a0, blk, int64_t{15}); }, [&]() { return xa_aead_aesenc(a0, blk, int64_t{15}); });
  if (off == last) {
    return a1;
  } else {
    return xa_aead_enc1_base_loop(a1, base, blk, (off + int64_t{16}), last);
  }
}

/// Emit `rt_aead_aes128_ecb_hw(rdi=ctx) -> 0`: ctx = {key_ptr, in_ptr, out_ptr, cache_ptr, cache_mode}.
/// On cache HIT (cache_mode == 2), encrypts directly from `[cache_ptr + 64..224]` with zero stack frame or key expansion.
// local
[[nodiscard]] AlVal xa_rt_aead_ecb_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_aead_aes128_ecb_hw"),
    mov_rr(int64_t{8}, int64_t{7}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{32}),
    cmp_ri(int64_t{0}, int64_t{2}),
    jcc("ne", ".Lecb_slow"),
    mov_rm(int64_t{10}, int64_t{8}, int64_t{24}),
    mov_rm(int64_t{6}, int64_t{8}, int64_t{8}),
    mov_rm(int64_t{2}, int64_t{8}, int64_t{16}),
    movdqu_xm(int64_t{3}, int64_t{6}, int64_t{0}),
    movdqu_xm(int64_t{15}, int64_t{10}, int64_t{64}),
    pxor_xx(int64_t{3}, int64_t{15})
  );
  const auto a1 = xa_asm(
    xa_aead_enc1_base_loop(a0, int64_t{10}, int64_t{3}, int64_t{80}, int64_t{224}),
    movdqu_mx(int64_t{2}, int64_t{0}, int64_t{3}),
    pxor_xx(int64_t{3}, int64_t{3}),
    pxor_xx(int64_t{15}, int64_t{15}),
    xor_rr(int64_t{0}, int64_t{0}),
    ret(),
    label(".Lecb_slow"),
    sub_ri(int64_t{4}, int64_t{184}),
    mov_rm(int64_t{7}, int64_t{8}, int64_t{0})
  );
  const auto a2 = xa_asm(
    xa_aead_aes128_expand_onto(a1),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{32}),
    cmp_ri(int64_t{0}, int64_t{1}),
    jcc("ne", ".Lecb_enc"),
    mov_rm(int64_t{10}, int64_t{8}, int64_t{24})
  );
  const auto a3 = xa_asm(
    xa_aead_gcm_copy16(a2, int64_t{10}, int64_t{64}, int64_t{4}, int64_t{0}, int64_t{11}),
    label(".Lecb_enc"),
    mov_rm(int64_t{6}, int64_t{8}, int64_t{8}),
    movdqu_xm(int64_t{3}, int64_t{6}, int64_t{0})
  );
  const auto a4 = xa_aead_enc1(a3, int64_t{3}, int64_t{10});
  return xa_asm(
    xa_aead_zero_xmms(
      xa_aead_wipe16(
        xa_asm(
          a4,
          mov_rm(int64_t{2}, int64_t{8}, int64_t{16}),
          movdqu_mx(int64_t{2}, int64_t{0}, int64_t{3}),
          pxor_xx(int64_t{1}, int64_t{1})
        ),
        int64_t{0},
        int64_t{11}
      ),
      int64_t{0}
    ),
    add_ri(int64_t{4}, int64_t{184}),
    xor_rr(int64_t{0}, int64_t{0}),
    ret()
  );
}

/// Reduce the 256-bit product [xmm13 : xmm12] modulo the reflected GCM polynomial (xmm7) into xmm10
/// with two PCLMULQDQ folds (clobbers xmm12, xmm14).
// local
[[nodiscard]] AlVal xa_aead_ghash_reduce(auto acc) {
  const auto a8 = xa_asm(acc, movdqa_xx(int64_t{14}, int64_t{12}));
  const auto a9 = xa_aead_pclmul(a8, int64_t{14}, int64_t{7}, int64_t{0});
  const auto a10 = xa_asm(
    a9,
    pshufd_xxi(int64_t{12}, int64_t{12}, int64_t{78}),
    pxor_xx(int64_t{12}, int64_t{14}),
    movdqa_xx(int64_t{14}, int64_t{12})
  );
  const auto a11 = xa_aead_pclmul(a10, int64_t{14}, int64_t{7}, int64_t{0});
  return xa_asm(
    a11,
    pshufd_xxi(int64_t{12}, int64_t{12}, int64_t{78}),
    pxor_xx(int64_t{12}, int64_t{14}),
    movdqa_xx(int64_t{10}, int64_t{13}),
    pxor_xx(int64_t{10}, int64_t{12})
  );
}

/// Fold the accumulated Karatsuba middle (xmm14, before the lo/hi correction) into [xmm13 : xmm12], then reduce
/// into xmm10 (clobbers xmm12..xmm15). Reduction is linear, so 4 accumulated products need only one fold.
// local
[[nodiscard]] AlVal xa_aead_ghash_fold(auto acc) {
  const auto a4 = xa_asm(
    acc,
    pxor_xx(int64_t{14}, int64_t{12}),
    pxor_xx(int64_t{14}, int64_t{13}),
    movdqa_xx(int64_t{15}, int64_t{14})
  );
  const auto a5 = xa_aead_pslldq(a4, int64_t{15}, int64_t{8});
  const auto a6 = xa_aead_psrldq(a5, int64_t{14}, int64_t{8});
  return xa_aead_ghash_reduce(xa_asm(a6, pxor_xx(int64_t{12}, int64_t{15}), pxor_xx(int64_t{13}, int64_t{14})));
}

/// Emit reflected GF(2^128) multiply-reduce: xmm10 = GHASH_mul(xmm10, xmm8=H1, xmm9=H_mid, xmm7=poly).
/// Clobbers xmm12, xmm13, xmm14, xmm15.
// local
[[nodiscard]] AlVal xa_aead_ghash_mul(auto acc) {
  const auto a0 = xa_asm(
    acc,
    movdqa_xx(int64_t{12}, int64_t{10}),
    movdqa_xx(int64_t{13}, int64_t{10}),
    pshufd_xxi(int64_t{14}, int64_t{10}, int64_t{78}),
    pxor_xx(int64_t{14}, int64_t{10})
  );
  const auto a1 = xa_aead_pclmul(a0, int64_t{12}, int64_t{8}, int64_t{0});
  const auto a2 = xa_aead_pclmul(a1, int64_t{13}, int64_t{8}, int64_t{17});
  const auto a3 = xa_aead_pclmul(a2, int64_t{14}, int64_t{9}, int64_t{0});
  return xa_aead_ghash_fold(a3);
}

/// Emit `H1 = (H_ref << 1) mod P_r` from `xmm8 = H_ref`, and `xmm9 = pshufd(H1, 0x4E) ^ H1`.
/// Clobbers xmm12, xmm13, xmm14 and the `[rsp + 256]` scratch.
// local
[[nodiscard]] AlVal xa_aead_ghash_init_h(auto acc) {
  const auto a0 = xa_asm(acc, pshufd_xxi(int64_t{12}, int64_t{8}, int64_t{255}));
  const auto a1 = xa_aead_psrad(a0, int64_t{12}, int64_t{31});
  const auto a2 = xa_asm(a1, movdqa_xx(int64_t{13}, int64_t{8}), movdqa_xx(int64_t{14}, int64_t{8}));
  const auto a3 = xa_aead_psllq(a2, int64_t{13}, int64_t{1});
  const auto a4 = xa_aead_psrlq(a3, int64_t{14}, int64_t{63});
  const auto a5 = xa_aead_pslldq(a4, int64_t{14}, int64_t{8});
  const auto a6 = xa_aead_por(a5, int64_t{13}, int64_t{14});
  const auto a7 = xa_aead_load_xmm128(
    a6,
    int64_t{14},
    int64_t{0},
    int64_t{256},
    sexp(int64_t{1}, int64_t{0}, int64_t{0}, int64_t{3254779904LL})
  );
  const auto a8 = xa_aead_pand(a7, int64_t{12}, int64_t{14});
  return xa_asm(
    a8,
    movdqa_xx(int64_t{8}, int64_t{13}),
    pxor_xx(int64_t{8}, int64_t{12}),
    pshufd_xxi(int64_t{9}, int64_t{8}, int64_t{78}),
    pxor_xx(int64_t{9}, int64_t{8})
  );
}

/// Store xmm10 as H^k' at `[rsp + hoff]` and its Karatsuba middle at `[rsp + hoff + 64]` (clobbers xmm12).
// local
[[nodiscard]] AlVal xa_aead_store_hpow(auto acc, auto hoff) {
  return xa_asm(
    acc,
    movdqu_mx(int64_t{4}, hoff, int64_t{10}),
    pshufd_xxi(int64_t{12}, int64_t{10}, int64_t{78}),
    pxor_xx(int64_t{12}, int64_t{10}),
    movdqu_mx(int64_t{4}, (hoff + int64_t{64}), int64_t{12})
  );
}

/// Precompute H^1'..H^4' (H^(k+1)' = GHASH_mul(H^k', H)) and their Karatsuba middles into `[rsp + 320..447]`.
// local
[[nodiscard]] AlVal xa_aead_gcm_hpowers_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    movdqu_mx(int64_t{4}, int64_t{320}, int64_t{8}),
    movdqu_mx(int64_t{4}, int64_t{384}, int64_t{9}),
    movdqa_xx(int64_t{10}, int64_t{8})
  );
  const auto a1 = xa_aead_store_hpow(xa_aead_ghash_mul(a0), int64_t{336});
  const auto a2 = xa_aead_store_hpow(xa_aead_ghash_mul(a1), int64_t{352});
  return xa_aead_store_hpow(xa_aead_ghash_mul(a2), int64_t{368});
}

/// Emit GHASH feed of a single 16-byte big-endian block in `xmm_blk` into `xmm10` (clobbers xmm_blk, xmm12..15).
// local
[[nodiscard]] AlVal xa_aead_ghash_block(auto acc, auto blk) {
  return xa_aead_ghash_mul(xa_asm(acc, pshufb_xx(blk, int64_t{6}), pxor_xx(int64_t{10}, blk)));
}

/// Accumulate the Karatsuba partial products of byte-swapped `xmm_blk` times H^k' (`[rsp + hoff]`, middle at
/// `[rsp + moff]`) into lo/hi/mid xmm12/xmm13/xmm14; `first` initializes them (clobbers xmm_blk, xmm4, xmm5, xmm15).
// local
[[nodiscard]] AlVal xa_aead_ghash_acc(auto acc, auto blk, auto hoff, auto moff, auto first) {
  const auto a0 = xa_asm(
    acc,
    movdqu_xm(int64_t{15}, int64_t{4}, hoff),
    movdqa_xx(int64_t{4}, blk),
    movdqa_xx(int64_t{5}, blk)
  );
  const auto a1 = xa_aead_pclmul(
    xa_aead_pclmul(a0, int64_t{4}, int64_t{15}, int64_t{0}),
    int64_t{5},
    int64_t{15},
    int64_t{17}
  );
  const auto a2 = xa_asm(
    a1,
    pshufd_xxi(int64_t{15}, blk, int64_t{78}),
    pxor_xx(int64_t{15}, blk),
    movdqu_xm(blk, int64_t{4}, moff)
  );
  const auto a3 = xa_aead_pclmul(a2, int64_t{15}, blk, int64_t{0});
  if (al_truthy(first)) {
    return xa_asm(
      a3,
      movdqa_xx(int64_t{12}, int64_t{4}),
      movdqa_xx(int64_t{13}, int64_t{5}),
      movdqa_xx(int64_t{14}, int64_t{15})
    );
  } else {
    return xa_asm(
      a3,
      pxor_xx(int64_t{12}, int64_t{4}),
      pxor_xx(int64_t{13}, int64_t{5}),
      pxor_xx(int64_t{14}, int64_t{15})
    );
  }
}

/// Emit aggregated 4-block GHASH of big-endian blocks in `xmm0..xmm3`:
/// X = (X ^ C0) * H^4 ^ C1 * H^3 ^ C2 * H^2 ^ C3 * H with a single reduction (clobbers xmm0..xmm5, xmm12..xmm15).
// local
[[nodiscard]] AlVal xa_aead_ghash4(auto acc) {
  const auto a0 = xa_asm(
    acc,
    pshufb_xx(int64_t{0}, int64_t{6}),
    pshufb_xx(int64_t{1}, int64_t{6}),
    pshufb_xx(int64_t{2}, int64_t{6}),
    pshufb_xx(int64_t{3}, int64_t{6}),
    pxor_xx(int64_t{0}, int64_t{10})
  );
  const auto a1 = xa_aead_ghash_acc(a0, int64_t{0}, int64_t{368}, int64_t{432}, true);
  const auto a2 = xa_aead_ghash_acc(a1, int64_t{1}, int64_t{352}, int64_t{416}, nullptr);
  const auto a3 = xa_aead_ghash_acc(a2, int64_t{2}, int64_t{336}, int64_t{400}, nullptr);
  const auto a4 = xa_aead_ghash_acc(a3, int64_t{3}, int64_t{320}, int64_t{384}, nullptr);
  return xa_aead_ghash_fold(a4);
}

/// GHASH a zero-padded remainder (rsi=src, rcx=1..15). Exact 5/12-byte AAD loads pack in registers and may clobber xmm1.
/// The generic path uses `[rsp+256..271]`. Callers must not rely on the input cursor advancing.
// local
[[nodiscard]] AlVal xa_aead_ghash_partial(auto acc, auto lbl_pfx, auto fast_aad_p) {
  const auto a0 = [&]() -> AlVal {
    if (al_truthy(fast_aad_p)) {
      return xa_asm(
        acc,
        cmp_ri(int64_t{1}, int64_t{12}),
        jcc("e", al_cat(lbl_pfx, "_12")),
        cmp_ri(int64_t{1}, int64_t{5}),
        jcc("ne", al_cat(lbl_pfx, "_cp")),
        mov_rm32(int64_t{0}, int64_t{6}, int64_t{0}),
        movzx_rm8(int64_t{2}, int64_t{6}, int64_t{4}),
        shl_ri(int64_t{2}, int64_t{32}),
        or_rr(int64_t{0}, int64_t{2}),
        movq_xr(int64_t{0}, int64_t{0}),
        jmp(al_cat(lbl_pfx, "_gh")),
        label(al_cat(lbl_pfx, "_cp"))
      );
    } else {
      return acc;
    }
  }();
  const auto a1 = xa_asm(
    a0,
    pxor_xx(int64_t{0}, int64_t{0}),
    movdqu_mx(int64_t{4}, int64_t{256}, int64_t{0}),
    xor_rr(int64_t{2}, int64_t{2}),
    label(al_cat(lbl_pfx, "_cpl")),
    movzx_rm8(int64_t{0}, int64_t{6}, int64_t{0}),
    mov_rr(int64_t{10}, int64_t{4}),
    add_ri(int64_t{10}, int64_t{256}),
    add_rr(int64_t{10}, int64_t{2}),
    mov_mr8(int64_t{10}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{1}),
    add_ri(int64_t{2}, int64_t{1}),
    cmp_rr(int64_t{2}, int64_t{1}),
    jcc("b", al_cat(lbl_pfx, "_cpl")),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{256})
  );
  const auto a2 = [&]() -> AlVal {
    if (al_truthy(fast_aad_p)) {
      return xa_asm(
        xa_aead_sse2(
          xa_aead_emit_bytes(
            xa_asm(a1, jmp(al_cat(lbl_pfx, "_gh")), label(al_cat(lbl_pfx, "_12"))),
            sexp(
              int64_t{243},
              int64_t{15},
              int64_t{126},
              int64_t{6},
              int64_t{102},
              int64_t{15},
              int64_t{110},
              int64_t{78},
              int64_t{8}
            )
          ),
          int64_t{108},
          int64_t{0},
          int64_t{1}
        ),
        label(al_cat(lbl_pfx, "_gh"))
      );
    } else {
      return a1;
    }
  }();
  return xa_aead_ghash_block(a2, int64_t{0});
}

/// Emit `vaesenc ymm, ymm, [rsp + off]` (`last` selects vaesenclast).
// local
[[nodiscard]] AlVal xa_aead_yaes_m(auto acc, auto y, auto off, auto last) {
  return xa_aead_vxm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{2},
    y,
    (al_truthy(last) ? int64_t{221} : int64_t{220}),
    y,
    int64_t{4},
    off,
    int64_t{-1}
  );
}

/// Emit `vpclmulqdq ymm_dst, ymm_src, [rsp + off], imm8`.
// local
[[nodiscard]] AlVal xa_aead_yclmul_m(auto acc, auto dst, auto src, auto off, auto imm) {
  return xa_aead_vxm(
    acc,
    int64_t{1},
    int64_t{1},
    int64_t{3},
    src,
    int64_t{68},
    dst,
    int64_t{4},
    off,
    imm
  );
}

/// Emit a VEX.128 `vpxor xmm_dst, xmm_a, xmm_b` (zeroes the upper lane of the destination).
// local
[[nodiscard]] AlVal xa_aead_xvpxor(auto acc, auto dst, auto a, auto b) {
  return xa_aead_vx(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{239},
    dst,
    b,
    int64_t{-1}
  );
}

/// Apply AES rounds r..nr to ymm0..ymm3 with the broadcast round keys at `[rsp + 448 + 32 r]`.
// local
[[nodiscard]] AlVal xa_aead_yenc4_loop(auto acc, auto r, auto nr) {
  const auto off = (int64_t{448} + (int64_t{32} * r));
  const auto lst = (r == nr);
  const auto a0 = xa_aead_yaes_m(
    xa_aead_yaes_m(
      xa_aead_yaes_m(xa_aead_yaes_m(acc, int64_t{0}, off, lst), int64_t{1}, off, lst),
      int64_t{2},
      off,
      lst
    ),
    int64_t{3},
    off,
    lst
  );
  if (al_truthy(lst)) {
    return a0;
  } else {
    return xa_aead_yenc4_loop(a0, (r + int64_t{1}), nr);
  }
}

/// Encrypt the 8 counter blocks in ymm0..ymm3 with `nr` rounds (round 0 is the key whitening XOR).
// local
[[nodiscard]] AlVal xa_aead_yenc4(auto acc, auto nr) {
  return xa_aead_yenc4_loop(
    xa_aead_ypxor_m(
      xa_aead_ypxor_m(
        xa_aead_ypxor_m(
          xa_aead_ypxor_m(acc, int64_t{0}, int64_t{0}, int64_t{4}, int64_t{448}),
          int64_t{1},
          int64_t{1},
          int64_t{4},
          int64_t{448}
        ),
        int64_t{2},
        int64_t{2},
        int64_t{4},
        int64_t{448}
      ),
      int64_t{3},
      int64_t{3},
      int64_t{4},
      int64_t{448}
    ),
    int64_t{1},
    nr
  );
}

/// Accumulate the 4 carry-less products of block pair ymm `c` by H pair slot `j` into lo ymm12, hi ymm13 and middle
/// ymm14 (`first` initializes them; temporary ymm15, and `c` is consumed).
// local
[[nodiscard]] AlVal xa_aead_yghash_acc(auto acc, auto c, auto j, auto first) {
  const auto off = (int64_t{928} + (int64_t{32} * j));
  if (al_truthy(first)) {
    return xa_asm(
      xa_aead_yclmul_m(
        xa_aead_yclmul_m(
          xa_aead_yclmul_m(
            xa_aead_yclmul_m(acc, int64_t{12}, c, off, int64_t{0}),
            int64_t{13},
            c,
            off,
            int64_t{17}
          ),
          int64_t{14},
          c,
          off,
          int64_t{1}
        ),
        int64_t{15},
        c,
        off,
        int64_t{16}
      ),
      vpxor_yyy(int64_t{14}, int64_t{14}, int64_t{15})
    );
  } else {
    const auto a0 = xa_asm(
      xa_aead_yclmul_m(acc, int64_t{15}, c, off, int64_t{0}),
      vpxor_yyy(int64_t{12}, int64_t{12}, int64_t{15})
    );
    const auto a1 = xa_asm(
      xa_aead_yclmul_m(a0, int64_t{15}, c, off, int64_t{17}),
      vpxor_yyy(int64_t{13}, int64_t{13}, int64_t{15})
    );
    const auto a2 = xa_asm(
      xa_aead_yclmul_m(a1, int64_t{15}, c, off, int64_t{1}),
      vpxor_yyy(int64_t{14}, int64_t{14}, int64_t{15})
    );
    return xa_asm(
      xa_aead_yclmul_m(a2, c, c, off, int64_t{16}),
      vpxor_yyy(int64_t{14}, int64_t{14}, c)
    );
  }
}

/// Fold the two 128-bit lanes of ymm `r` into xmm `r` (VEX.128, temporary xmm15).
// local
[[nodiscard]] AlVal xa_aead_yfold_lanes(auto acc, auto r) {
  return xa_aead_xvpxor(xa_aead_vextracti128(acc, int64_t{15}, r, int64_t{1}), r, r, int64_t{15});
}

/// Emit the aggregated 8-block GHASH of the big-endian block pairs in ymm `c0`..`c3` (memory order) into xmm10:
/// X = (X ^ C0) * H^8 ^ C1 * H^7 ^ ... ^ C7 * H. The block products do not depend on X; X * H^8 is added after the
/// lane fold, so the loop-carried chain is one 128-bit multiply plus the reduction. VEX-encoded throughout.
// local
[[nodiscard]] AlVal xa_aead_yghash8(auto acc, auto c0, auto c1, auto c2, auto c3) {
  const auto a0 = xa_aead_ypshufb_m(
    xa_aead_ypshufb_m(
      xa_aead_ypshufb_m(
        xa_aead_ypshufb_m(acc, c0, c0, int64_t{4}, int64_t{1216}),
        c1,
        c1,
        int64_t{4},
        int64_t{1216}
      ),
      c2,
      c2,
      int64_t{4},
      int64_t{1216}
    ),
    c3,
    c3,
    int64_t{4},
    int64_t{1216}
  );
  const auto a1 = xa_aead_yghash_acc(
    xa_aead_yghash_acc(a0, c0, int64_t{0}, true),
    c1,
    int64_t{1},
    nullptr
  );
  const auto a2 = xa_aead_yghash_acc(
    xa_aead_yghash_acc(a1, c2, int64_t{2}, nullptr),
    c3,
    int64_t{3},
    nullptr
  );
  const auto a3 = xa_aead_yfold_lanes(
    xa_aead_yfold_lanes(xa_aead_yfold_lanes(a2, int64_t{12}), int64_t{13}),
    int64_t{14}
  );
  const auto a4 = xa_aead_xvpxor(
    xa_aead_vxm(
      a3,
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{10},
      int64_t{68},
      int64_t{15},
      int64_t{4},
      int64_t{928},
      int64_t{0}
    ),
    int64_t{12},
    int64_t{12},
    int64_t{15}
  );
  const auto a5 = xa_aead_xvpxor(
    xa_aead_vxm(
      a4,
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{10},
      int64_t{68},
      int64_t{15},
      int64_t{4},
      int64_t{928},
      int64_t{17}
    ),
    int64_t{13},
    int64_t{13},
    int64_t{15}
  );
  const auto a6 = xa_aead_xvpxor(
    xa_aead_vxm(
      a5,
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{10},
      int64_t{68},
      int64_t{15},
      int64_t{4},
      int64_t{928},
      int64_t{1}
    ),
    int64_t{14},
    int64_t{14},
    int64_t{15}
  );
  const auto a7 = xa_aead_xvpxor(
    xa_aead_vxm(
      a6,
      int64_t{0},
      int64_t{1},
      int64_t{3},
      int64_t{10},
      int64_t{68},
      int64_t{15},
      int64_t{4},
      int64_t{928},
      int64_t{16}
    ),
    int64_t{14},
    int64_t{14},
    int64_t{15}
  );
  const auto a8 = xa_aead_xvpxor(
    xa_aead_xvpxor(
      xa_aead_vx(
        xa_aead_vx(
          a7,
          int64_t{0},
          int64_t{1},
          int64_t{1},
          int64_t{15},
          int64_t{115},
          int64_t{7},
          int64_t{14},
          int64_t{8}
        ),
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{14},
        int64_t{115},
        int64_t{3},
        int64_t{14},
        int64_t{8}
      ),
      int64_t{12},
      int64_t{12},
      int64_t{15}
    ),
    int64_t{13},
    int64_t{13},
    int64_t{14}
  );
  const auto a9 = xa_aead_xvpxor(
    xa_aead_vx(
      xa_aead_vx(
        a8,
        int64_t{0},
        int64_t{1},
        int64_t{3},
        int64_t{12},
        int64_t{68},
        int64_t{14},
        int64_t{7},
        int64_t{0}
      ),
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{112},
      int64_t{12},
      int64_t{12},
      int64_t{78}
    ),
    int64_t{12},
    int64_t{12},
    int64_t{14}
  );
  const auto a10 = xa_aead_xvpxor(
    xa_aead_vx(
      xa_aead_vx(
        a9,
        int64_t{0},
        int64_t{1},
        int64_t{3},
        int64_t{12},
        int64_t{68},
        int64_t{14},
        int64_t{7},
        int64_t{0}
      ),
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{112},
      int64_t{12},
      int64_t{12},
      int64_t{78}
    ),
    int64_t{12},
    int64_t{12},
    int64_t{14}
  );
  return xa_aead_xvpxor(a10, int64_t{10}, int64_t{13}, int64_t{12});
}

/// Move up to `k` instructions from the forward list `xs` onto the reverse accumulator `acc`; returns (acc . rest).
[[nodiscard]] AlVal xa_aead_push_n(auto acc, auto xs, auto k) {
  if ((k == int64_t{0}) || al_is_null(xs)) {
    return al_cons(acc, xs);
  } else {
    return xa_aead_push_n(al_cons(al_head(xs), acc), al_tail(xs), (k - int64_t{1}));
  }
}

/// Emit AES round group `r` (0 = whitening XOR, `nr` = vaesenclast) on ymm0..ymm3.
// local
[[nodiscard]] AlVal xa_aead_yround(auto acc, auto r, auto nr) {
  if (r == int64_t{0}) {
    return xa_aead_ypxor_m(
      xa_aead_ypxor_m(
        xa_aead_ypxor_m(
          xa_aead_ypxor_m(acc, int64_t{0}, int64_t{0}, int64_t{4}, int64_t{448}),
          int64_t{1},
          int64_t{1},
          int64_t{4},
          int64_t{448}
        ),
        int64_t{2},
        int64_t{2},
        int64_t{4},
        int64_t{448}
      ),
      int64_t{3},
      int64_t{3},
      int64_t{4},
      int64_t{448}
    );
  } else {
    const auto off = (int64_t{448} + (int64_t{32} * r));
    const auto lst = (r == nr);
    return xa_aead_yaes_m(
      xa_aead_yaes_m(
        xa_aead_yaes_m(xa_aead_yaes_m(acc, int64_t{0}, off, lst), int64_t{1}, off, lst),
        int64_t{2},
        off,
        lst
      ),
      int64_t{3},
      off,
      lst
    );
  }
}

/// Emit AES rounds r..nr on ymm0..ymm3 (zmm0..zmm3 when `z`), each followed by the next `k` instructions of the
/// forward list `g` (the stitched GHASH), so the AES and carry-less multiply pipes overlap; any leftover instructions
/// follow the last round.
// local
[[nodiscard]] AlVal xa_aead_ystitch(auto acc, auto r, auto nr, auto g, auto k, auto z) {
  const auto pr = xa_aead_push_n(
    al_if(al_truthy(z), [&]() { return xa_aead_zround(acc, r, nr); }, [&]() { return xa_aead_yround(acc, r, nr); }),
    g,
    k
  );
  if (r == nr) {
    return al_head(xa_aead_push_n(al_head(pr), al_tail(pr), int64_t{1000000}));
  } else {
    return xa_aead_ystitch(al_head(pr), (r + int64_t{1}), nr, al_tail(pr), k, z);
  }
}

/// Emit 8 AES-CTR blocks with `nr` rounds stitched with the 8-block GHASH of ymm4, ymm5, ymm8, ymm9.
// local
[[nodiscard]] AlVal xa_aead_yenc_ghash(auto acc, auto nr) {
  const auto g = al_reverse(xa_aead_yghash8(nullptr, int64_t{4}, int64_t{5}, int64_t{8}, int64_t{9}));
  const auto k = al_div((al_len(g) + nr), (nr + int64_t{1}));
  return xa_aead_ystitch(acc, int64_t{0}, nr, g, k, nullptr);
}

/// Emit the 4 next counter-block pairs into ymm0..ymm3 (byte-swapped to big-endian) and advance ymm11 by 8.
// local
[[nodiscard]] AlVal xa_aead_yctr(auto acc) {
  const auto a0 = xa_aead_ypaddd_m(
    xa_aead_ypaddd_m(
      xa_aead_ypaddd_m(
        xa_aead_ypaddd_m(acc, int64_t{0}, int64_t{11}, int64_t{4}, int64_t{1056}),
        int64_t{1},
        int64_t{11},
        int64_t{4},
        int64_t{1088}
      ),
      int64_t{2},
      int64_t{11},
      int64_t{4},
      int64_t{1120}
    ),
    int64_t{3},
    int64_t{11},
    int64_t{4},
    int64_t{1152}
  );
  return xa_aead_ypshufb_m(
    xa_aead_ypshufb_m(
      xa_aead_ypshufb_m(
        xa_aead_ypshufb_m(
          xa_aead_ypaddd_m(a0, int64_t{11}, int64_t{11}, int64_t{4}, int64_t{1184}),
          int64_t{0},
          int64_t{0},
          int64_t{4},
          int64_t{1216}
        ),
        int64_t{1},
        int64_t{1},
        int64_t{4},
        int64_t{1216}
      ),
      int64_t{2},
      int64_t{2},
      int64_t{4},
      int64_t{1216}
    ),
    int64_t{3},
    int64_t{3},
    int64_t{4},
    int64_t{1216}
  );
}

/// Emit `ymm(d_i) = ymm_i ^ [rsi + 32 i]; [rdx + 32 i] = ymm(d_i)` for the 4 keystream pairs into registers `ds`.
// local
[[nodiscard]] AlVal xa_aead_yxor_out(auto acc, auto ds, auto i) {
  if (al_is_null(ds)) {
    return acc;
  } else {
    return xa_aead_yxor_out(
      xa_aead_yst(
        xa_aead_vxm(
          acc,
          int64_t{1},
          int64_t{1},
          int64_t{1},
          i,
          int64_t{239},
          al_head(ds),
          int64_t{6},
          (int64_t{32} * i),
          int64_t{-1}
        ),
        int64_t{2},
        (int64_t{32} * i),
        al_head(ds)
      ),
      al_tail(ds),
      (i + int64_t{1})
    );
  }
}

/// Emit `rsi += 128; rdx += 128; rcx -= 128`.
// local
[[nodiscard]] AlVal xa_aead_yadvance(auto acc) {
  return xa_asm(
    acc,
    add_ri(int64_t{6}, int64_t{128}),
    add_ri(int64_t{2}, int64_t{128}),
    sub_ri(int64_t{1}, int64_t{128})
  );
}

/// Duplicate the 128-bit value at `[rsp + src]` into both lanes of the 32-byte slot at `[rsp + dst]` (clobbers xmm15).
// local
[[nodiscard]] AlVal xa_aead_dup_slot(auto acc, auto src, auto dst) {
  return xa_asm(
    acc,
    movdqu_xm(int64_t{15}, int64_t{4}, src),
    movdqu_mx(int64_t{4}, dst, int64_t{15}),
    movdqu_mx(int64_t{4}, (dst + int64_t{16}), int64_t{15})
  );
}

/// Copy round keys rk[r..nr] into their broadcast slots.
// local
[[nodiscard]] AlVal xa_aead_yrk_loop(auto acc, auto r, auto nr) {
  if (r > nr) {
    return acc;
  } else {
    return xa_aead_yrk_loop(
      xa_aead_dup_slot(acc, (int64_t{16} * r), (int64_t{448} + (int64_t{32} * r))),
      (r + int64_t{1}),
      nr
    );
  }
}

/// Store the H^k' values at `[rsp + lo-src]` and `[rsp + hi-src]` as one 32-byte pair slot at `[rsp + dst]`.
// local
[[nodiscard]] AlVal xa_aead_hpair(auto acc, auto lo_src, auto hi_src, auto dst) {
  return xa_asm(
    acc,
    movdqu_xm(int64_t{15}, int64_t{4}, lo_src),
    movdqu_mx(int64_t{4}, dst, int64_t{15}),
    movdqu_xm(int64_t{15}, int64_t{4}, hi_src),
    movdqu_mx(int64_t{4}, (dst + int64_t{16}), int64_t{15})
  );
}

/// Fill the VAES broadcast round keys, counter steps, and byte-swap mask in `[rsp + 448..1247]`.
// local
[[nodiscard]] AlVal xa_aead_vaes_frame_tail(auto acc, auto nr) {
  const auto a6 = xa_aead_store_u32s(
    xa_aead_store_u32s(
      xa_aead_yrk_loop(acc, int64_t{0}, nr),
      int64_t{0},
      int64_t{1056},
      sexp(
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{3},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{4},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    int64_t{0},
    int64_t{1120},
    sexp(
      int64_t{5},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{6},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{7},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{8},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    )
  );
  const auto a7 = xa_aead_store_u32s(
    a6,
    int64_t{0},
    int64_t{1184},
    sexp(
      int64_t{8},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{8},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    )
  );
  return xa_aead_store_u32s(
    a7,
    int64_t{0},
    int64_t{1216},
    sexp(
      int64_t{202182159},
      int64_t{134810123},
      int64_t{67438087},
      int64_t{66051},
      int64_t{202182159},
      int64_t{134810123},
      int64_t{67438087},
      int64_t{66051}
    )
  );
}

/// With flags bit 3 (r8 = ctx, xmm10 = H^4'), compute H^5'..H^8' and fill the VAES frame: broadcast round keys,
/// H pairs, counter steps and the ymm byte-swap mask (label prefix `p`).
// local
[[nodiscard]] AlVal xa_aead_vaes_setup(auto acc, auto nr, auto p) {
  const auto a0 = xa_asm(
    acc,
    mov_rm(int64_t{0}, int64_t{8}, int64_t{72}),
    and_ri(int64_t{0}, int64_t{72}),
    cmp_ri(int64_t{0}, int64_t{8}),
    jcc("ne", al_cat(p, "_novaes"))
  );
  const auto a1 = xa_asm(xa_aead_ghash_mul(a0), movdqu_mx(int64_t{4}, int64_t{1248}, int64_t{10}));
  const auto a2 = xa_asm(xa_aead_ghash_mul(a1), movdqu_mx(int64_t{4}, int64_t{1264}, int64_t{10}));
  const auto a3 = xa_asm(xa_aead_ghash_mul(a2), movdqu_mx(int64_t{4}, int64_t{1280}, int64_t{10}));
  const auto a4 = xa_asm(xa_aead_ghash_mul(a3), movdqu_mx(int64_t{4}, int64_t{1296}, int64_t{10}));
  const auto a5 = xa_aead_hpair(
    xa_aead_hpair(
      xa_aead_hpair(
        xa_aead_hpair(a4, int64_t{1296}, int64_t{1280}, int64_t{928}),
        int64_t{1264},
        int64_t{1248},
        int64_t{960}
      ),
      int64_t{368},
      int64_t{352},
      int64_t{992}
    ),
    int64_t{336},
    int64_t{320},
    int64_t{1024}
  );
  return xa_asm(xa_aead_vaes_frame_tail(a5, nr), label(al_cat(p, "_novaes")));
}

/// Emit the VAES CTR loops (128 bytes per iteration), entered with rsi = in, rdx = out, rcx = remaining,
/// r9 = is_decrypt, r8 = ctx; both fall through to the 4-block loop with fewer than 128 bytes left. Seal hashes the
/// previous iteration's ciphertext (kept in ymm4, ymm5, ymm8, ymm9) while encrypting the next 8 blocks; open hashes the
/// 8 ciphertext blocks it is decrypting.
// local
[[nodiscard]] AlVal xa_aead_vaes_ctr(auto acc, auto nr, auto p) {
  const auto a0 = xa_asm(
    xa_aead_vinserti128(
      xa_asm(
        acc,
        mov_rm(int64_t{0}, int64_t{8}, int64_t{72}),
        and_ri(int64_t{0}, int64_t{72}),
        cmp_ri(int64_t{0}, int64_t{8}),
        jcc("ne", al_cat(p, "_bulk4")),
        cmp_ri(int64_t{1}, int64_t{128}),
        jcc("b", al_cat(p, "_bulk4")),
        vzeroupper()
      ),
      int64_t{11},
      int64_t{11},
      int64_t{11},
      int64_t{1}
    ),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("ne", al_cat(p, "_v8o"))
  );
  const auto a1 = xa_aead_yadvance(
    xa_aead_yxor_out(
      xa_aead_yenc4(xa_aead_yctr(a0), nr),
      sexp(int64_t{4}, int64_t{5}, int64_t{8}, int64_t{9}),
      int64_t{0}
    )
  );
  const auto a2 = xa_asm(
    a1,
    label(al_cat(p, "_v8s")),
    cmp_ri(int64_t{1}, int64_t{128}),
    jcc("b", al_cat(p, "_v8s_end"))
  );
  const auto a3 = xa_aead_yadvance(
    xa_aead_yxor_out(
      xa_aead_yenc_ghash(xa_aead_yctr(a2), nr),
      sexp(int64_t{4}, int64_t{5}, int64_t{8}, int64_t{9}),
      int64_t{0}
    )
  );
  const auto a4 = xa_aead_yghash8(
    xa_asm(a3, jmp(al_cat(p, "_v8s")), label(al_cat(p, "_v8s_end"))),
    int64_t{4},
    int64_t{5},
    int64_t{8},
    int64_t{9}
  );
  const auto a5 = xa_asm(
    a4,
    jmp(al_cat(p, "_v8_end")),
    label(al_cat(p, "_v8o")),
    cmp_ri(int64_t{1}, int64_t{128}),
    jcc("b", al_cat(p, "_v8_end"))
  );
  const auto a6 = xa_aead_yctr(
    xa_aead_yld(
      xa_aead_yld(
        xa_aead_yld(
          xa_aead_yld(a5, int64_t{4}, int64_t{6}, int64_t{0}),
          int64_t{5},
          int64_t{6},
          int64_t{32}
        ),
        int64_t{8},
        int64_t{6},
        int64_t{64}
      ),
      int64_t{9},
      int64_t{6},
      int64_t{96}
    )
  );
  const auto a7 = xa_aead_yadvance(
    xa_aead_yxor_out(
      xa_aead_yenc_ghash(a6, nr),
      sexp(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3}),
      int64_t{0}
    )
  );
  return xa_asm(
    a7,
    jmp(al_cat(p, "_v8o")),
    label(al_cat(p, "_v8_end")),
    vzeroupper(),
    movdqu_xm(int64_t{8}, int64_t{4}, int64_t{320}),
    movdqu_xm(int64_t{9}, int64_t{4}, int64_t{384})
  );
}

/// Fold the middle zmm `mid` into zmm `lo` / `hi` and reduce every 128-bit lane into `hi` with the constant at
/// `[rsp + 1472]` (two folds, as in `xa-aead-ghash-reduce`; temporary `t`).
// local
[[nodiscard]] AlVal xa_aead_zreduce(auto acc, auto lo, auto hi, auto mid, auto t) {
  const auto a0 = xa_aead_ev(
    xa_aead_ev(
      acc,
      int64_t{2},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      t,
      int64_t{115},
      int64_t{7},
      mid,
      int64_t{8}
    ),
    int64_t{2},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    mid,
    int64_t{115},
    int64_t{3},
    mid,
    int64_t{8}
  );
  const auto a1 = xa_aead_evm(
    xa_aead_zxor(xa_aead_zxor(a0, lo, lo, t), hi, hi, mid),
    int64_t{2},
    int64_t{1},
    int64_t{3},
    int64_t{0},
    lo,
    int64_t{68},
    t,
    int64_t{4},
    int64_t{1472},
    int64_t{64},
    int64_t{0}
  );
  const auto a2 = xa_aead_evm(
    xa_aead_zxor(
      xa_aead_ev(
        a1,
        int64_t{2},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{112},
        lo,
        lo,
        int64_t{78}
      ),
      lo,
      lo,
      t
    ),
    int64_t{2},
    int64_t{1},
    int64_t{3},
    int64_t{0},
    lo,
    int64_t{68},
    t,
    int64_t{4},
    int64_t{1472},
    int64_t{64},
    int64_t{0}
  );
  return xa_aead_z3(
    xa_aead_ev(
      a2,
      int64_t{2},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{112},
      lo,
      lo,
      int64_t{78}
    ),
    int64_t{3},
    int64_t{1},
    int64_t{37},
    hi,
    lo,
    t,
    int64_t{150}
  );
}

/// Emit one 16-block paired Karatsuba GHASH part over big-endian block quads zmm4..zmm7 with H quads at `[r10 + q]`
/// and Karatsuba middles at `[r10 + qk]`: `init` starts new lo / hi / mid_k sums, `xin` folds X into the first block,
/// and `red` finishes `mid = mid_k ^ lo ^ hi`, reduces, and folds the 4 lanes into xmm10 (X).
// local
[[nodiscard]] AlVal xa_aead_zghash_part(auto acc, auto nr, auto q, auto qk, auto xin, auto init, auto red) {
  const auto a0 = xa_aead_gcm_zghash_k_pair(
    xa_aead_gcm_zghash_k_pair(acc, int64_t{0}, init, nr, q, qk, xin),
    int64_t{2},
    nullptr,
    nr,
    q,
    qk,
    xin
  );
  if (al_truthy(red)) {
    return xa_aead_xvpxor(
      xa_aead_vextracti128(
        xa_aead_vx(
          xa_aead_ev(
            xa_aead_zreduce(
              xa_aead_z3(
                a0,
                int64_t{3},
                int64_t{1},
                int64_t{37},
                int64_t{14},
                int64_t{8},
                int64_t{9},
                int64_t{150}
              ),
              int64_t{8},
              int64_t{9},
              int64_t{14},
              int64_t{12}
            ),
            int64_t{2},
            int64_t{1},
            int64_t{3},
            int64_t{1},
            int64_t{0},
            int64_t{59},
            int64_t{9},
            int64_t{12},
            int64_t{1}
          ),
          int64_t{1},
          int64_t{1},
          int64_t{1},
          int64_t{9},
          int64_t{239},
          int64_t{9},
          int64_t{12},
          int64_t{-1}
        ),
        int64_t{12},
        int64_t{9},
        int64_t{1}
      ),
      int64_t{10},
      int64_t{9},
      int64_t{12}
    );
  } else {
    return a0;
  }
}

/// Emit AES round group `r` (0 = whitening XOR, `nr` = vaesenclast) on zmm0..zmm3 with round key zmm(16 + r).
// local
[[nodiscard]] AlVal xa_aead_zround(auto acc, auto r, auto nr) {
  const auto k = (int64_t{16} + r);
  const auto o = [&]() -> AlVal {
    if (r == int64_t{0}) {
      return int64_t{239};
    } else if (r == nr) {
      return int64_t{221};
    } else {
      return int64_t{220};
    }
  }();
  const auto m = ((r == int64_t{0}) ? int64_t{1} : int64_t{2});
  return xa_aead_z3(
    xa_aead_z3(
      xa_aead_z3(
        xa_aead_z3(acc, m, int64_t{0}, o, int64_t{0}, int64_t{0}, k, int64_t{-1}),
        m,
        int64_t{0},
        o,
        int64_t{1},
        int64_t{1},
        k,
        int64_t{-1}
      ),
      m,
      int64_t{0},
      o,
      int64_t{2},
      int64_t{2},
      k,
      int64_t{-1}
    ),
    m,
    int64_t{0},
    o,
    int64_t{3},
    int64_t{3},
    k,
    int64_t{-1}
  );
}

/// Emit the next 16 byte-swapped counter blocks into zmm0..zmm3 and advance zmm13 by 16.
// local
[[nodiscard]] AlVal xa_aead_zctr(auto acc) {
  const auto a0 = xa_aead_z3(
    xa_aead_z3(
      acc,
      int64_t{1},
      int64_t{0},
      int64_t{254},
      int64_t{1},
      int64_t{13},
      int64_t{15},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{0},
    int64_t{13},
    int64_t{31},
    int64_t{-1}
  );
  const auto a1 = xa_aead_z3(
    xa_aead_z3(
      a0,
      int64_t{1},
      int64_t{0},
      int64_t{254},
      int64_t{2},
      int64_t{1},
      int64_t{15},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{31},
    int64_t{-1}
  );
  const auto a2 = xa_aead_z3(
    xa_aead_z3(
      a1,
      int64_t{1},
      int64_t{0},
      int64_t{254},
      int64_t{3},
      int64_t{2},
      int64_t{15},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{2},
    int64_t{2},
    int64_t{31},
    int64_t{-1}
  );
  return xa_aead_z3(
    xa_aead_z3(
      a2,
      int64_t{1},
      int64_t{0},
      int64_t{254},
      int64_t{13},
      int64_t{3},
      int64_t{15},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{0},
    int64_t{0},
    int64_t{3},
    int64_t{3},
    int64_t{31},
    int64_t{-1}
  );
}

/// Emit `zmm(d_i) = zmm_i ^ [rsi + 64 i]; [rdx + 64 i] = zmm(d_i)` for the 4 keystream quads into registers `ds`,
/// then `rsi += 256; rdx += 256; rcx -= 256` once `ds` is exhausted.
// local
[[nodiscard]] AlVal xa_aead_zxor_out(auto acc, auto ds, auto i) {
  if (al_is_null(ds)) {
    return xa_asm(
      acc,
      add_ri(int64_t{6}, int64_t{256}),
      add_ri(int64_t{2}, int64_t{256}),
      sub_ri(int64_t{1}, int64_t{256})
    );
  } else {
    return xa_aead_zxor_out(
      xa_aead_zst(
        xa_aead_evm(
          acc,
          int64_t{2},
          int64_t{1},
          int64_t{1},
          int64_t{0},
          i,
          int64_t{239},
          al_head(ds),
          int64_t{6},
          (int64_t{64} * i),
          int64_t{64},
          int64_t{-1}
        ),
        int64_t{2},
        (int64_t{64} * i),
        al_head(ds)
      ),
      al_tail(ds),
      (i + int64_t{1})
    );
  }
}

/// Emit one 256-byte iteration: the next 16 counter blocks, `nr` AES rounds stitched with the reverse instruction
/// list `g` (a GHASH part, or nil), and the output XOR into registers `ds`.
// local
[[nodiscard]] AlVal xa_aead_zstep(auto acc, auto nr, auto g, auto ds) {
  const auto gl = al_reverse(g);
  return xa_aead_zxor_out(
    xa_aead_ystitch(
      xa_aead_zctr(acc),
      int64_t{0},
      nr,
      gl,
      al_div((al_len(gl) + nr), (nr + int64_t{1})),
      true
    ),
    ds,
    int64_t{0}
  );
}

/// Load the 4 ciphertext quads at `[rsi]` into zmm4..zmm7.
// local
[[nodiscard]] AlVal xa_aead_zld4(auto acc) {
  return xa_aead_zld(
    xa_aead_zld(
      xa_aead_zld(
        xa_aead_zld(acc, int64_t{4}, int64_t{6}, int64_t{0}),
        int64_t{5},
        int64_t{6},
        int64_t{64}
      ),
      int64_t{6},
      int64_t{6},
      int64_t{128}
    ),
    int64_t{7},
    int64_t{6},
    int64_t{192}
  );
}

/// Broadcast round keys rk[r..nr] from `[base + off0 + 16*r]` into zmm(16 + r).
// local
[[nodiscard]] AlVal xa_aead_zrk_loop(auto acc, auto base, auto off0, auto r, auto nr) {
  if (r > nr) {
    return acc;
  } else {
    return xa_aead_zrk_loop(
      xa_aead_evm(
        acc,
        int64_t{2},
        int64_t{1},
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{90},
        (int64_t{16} + r),
        base,
        (off0 + (int64_t{16} * r)),
        int64_t{16},
        int64_t{-1}
      ),
      base,
      off0,
      (r + int64_t{1}),
      nr
    );
  }
}

/// Fill the zmm state: counters xmm11 + 1..4 in zmm13, byte-swap mask, reduction constant, counter step (zmm15),
/// round keys (directly from cache on cached calls to avoid store-to-load stalls), and base pointer r10.
// local
[[nodiscard]] AlVal xa_aead_zsetup(auto acc, auto nr, auto p) {
  const auto a0 = xa_aead_vxm(
    xa_aead_vxm(
      xa_aead_vxm(
        xa_aead_vxm(
          acc,
          int64_t{0},
          int64_t{1},
          int64_t{1},
          int64_t{11},
          int64_t{254},
          int64_t{0},
          int64_t{4},
          int64_t{304},
          int64_t{-1}
        ),
        int64_t{0},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{254},
        int64_t{1},
        int64_t{4},
        int64_t{304},
        int64_t{-1}
      ),
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{254},
      int64_t{2},
      int64_t{4},
      int64_t{304},
      int64_t{-1}
    ),
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{2},
    int64_t{254},
    int64_t{3},
    int64_t{4},
    int64_t{304},
    int64_t{-1}
  );
  const auto a1 = xa_aead_ev(
    xa_aead_ev(
      xa_aead_ev(
        a0,
        int64_t{2},
        int64_t{1},
        int64_t{3},
        int64_t{0},
        int64_t{0},
        int64_t{56},
        int64_t{13},
        int64_t{1},
        int64_t{1}
      ),
      int64_t{2},
      int64_t{1},
      int64_t{3},
      int64_t{0},
      int64_t{13},
      int64_t{56},
      int64_t{13},
      int64_t{2},
      int64_t{2}
    ),
    int64_t{2},
    int64_t{1},
    int64_t{3},
    int64_t{0},
    int64_t{13},
    int64_t{56},
    int64_t{13},
    int64_t{3},
    int64_t{3}
  );
  const auto a2 = xa_aead_zbcast(
    xa_asm(a1, movdqu_mx(int64_t{4}, int64_t{1536}, int64_t{6})),
    int64_t{31},
    int64_t{1536}
  );
  const auto a3 = xa_aead_zst(
    xa_aead_zbcast(
      xa_asm(a2, movdqu_mx(int64_t{4}, int64_t{256}, int64_t{7})),
      int64_t{12},
      int64_t{256}
    ),
    int64_t{4},
    int64_t{1472},
    int64_t{12}
  );
  const auto a4 = xa_asm(
    a3,
    mov_rm(int64_t{0}, int64_t{8}, int64_t{96}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", al_cat(p, "_z_ch"))
  );
  const auto a5 = xa_aead_gcm_zhpow_to(
    xa_aead_zrk_loop(a4, int64_t{4}, int64_t{0}, int64_t{0}, nr),
    int64_t{4}
  );
  const auto a6 = [&]() -> AlVal {
    if (nr == int64_t{10}) {
      return xa_aead_ev(
        xa_aead_ev(
          xa_aead_ev(
            xa_aead_ev(
              a5,
              int64_t{2},
              int64_t{1},
              int64_t{1},
              int64_t{1},
              int64_t{0},
              int64_t{111},
              int64_t{27},
              int64_t{8},
              int64_t{-1}
            ),
            int64_t{2},
            int64_t{1},
            int64_t{1},
            int64_t{1},
            int64_t{0},
            int64_t{111},
            int64_t{28},
            int64_t{4},
            int64_t{-1}
          ),
          int64_t{2},
          int64_t{1},
          int64_t{1},
          int64_t{1},
          int64_t{0},
          int64_t{111},
          int64_t{29},
          int64_t{2},
          int64_t{-1}
        ),
        int64_t{2},
        int64_t{1},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{111},
        int64_t{30},
        int64_t{0},
        int64_t{-1}
      );
    } else {
      return a5;
    }
  }();
  const auto a7 = xa_aead_zrk_loop(
    xa_asm(
      a6,
      mov_rr(int64_t{10}, int64_t{4}),
      jmp(al_cat(p, "_z_hd")),
      label(al_cat(p, "_z_ch")),
      mov_rm(int64_t{10}, int64_t{8}, int64_t{88})
    ),
    int64_t{10},
    int64_t{64},
    int64_t{0},
    nr
  );
  const auto a8 = [&]() -> AlVal {
    if (nr == int64_t{10}) {
      return xa_aead_zld(
        xa_aead_zld(
          xa_aead_zld(
            xa_aead_zld(a7, int64_t{27}, int64_t{10}, int64_t{960}),
            int64_t{28},
            int64_t{10},
            int64_t{1024}
          ),
          int64_t{29},
          int64_t{10},
          int64_t{1088}
        ),
        int64_t{30},
        int64_t{10},
        int64_t{1152}
      );
    } else {
      return a7;
    }
  }();
  return xa_aead_zbcast(
    xa_aead_store_u32s(
      xa_asm(a8, label(al_cat(p, "_z_hd"))),
      int64_t{0},
      int64_t{256},
      sexp(int64_t{4}, int64_t{0}, int64_t{0}, int64_t{0})
    ),
    int64_t{15},
    int64_t{256}
  );
}

/// Zero zmm`i`..zmm31 (vzeroupper does not reach them).
// local
[[nodiscard]] AlVal xa_aead_zwipe_regs(auto acc, auto i) {
  if (i > int64_t{31}) {
    return acc;
  } else {
    return xa_aead_zwipe_regs(xa_aead_zxor(acc, i, i, i), (i + int64_t{1}));
  }
}

/// Leave the zmm path: last used counter into xmm11, clear the upper register state, reload the xmm constants
/// (mask, reduction constant, H^1' and its middle) and wipe zmm16..zmm31 (frame slots are wiped in xa-aead-gcm-wipe-any).
// local
[[nodiscard]] AlVal xa_aead_zexit(auto acc) {
  const auto a0 = xa_aead_vxm(
    xa_aead_ev(
      acc,
      int64_t{2},
      int64_t{1},
      int64_t{3},
      int64_t{0},
      int64_t{0},
      int64_t{57},
      int64_t{13},
      int64_t{11},
      int64_t{0}
    ),
    int64_t{0},
    int64_t{1},
    int64_t{1},
    int64_t{11},
    int64_t{250},
    int64_t{11},
    int64_t{4},
    int64_t{304},
    int64_t{-1}
  );
  const auto a1 = xa_asm(
    a0,
    vzeroupper(),
    movdqu_xm(int64_t{6}, int64_t{4}, int64_t{1536}),
    movdqu_xm(int64_t{7}, int64_t{4}, int64_t{1472}),
    movdqu_xm(int64_t{8}, int64_t{4}, int64_t{320}),
    movdqu_xm(int64_t{9}, int64_t{4}, int64_t{384})
  );
  return xa_aead_zwipe_regs(xa_aead_zxor(a1, int64_t{16}, int64_t{16}, int64_t{16}), int64_t{17});
}

/// Emit the 16-block CTR loops for flags bit 6 with at least 256 bytes, entered like `xa-aead-vaes-ctr` and leaving
/// fewer than 64 bytes (draining 64..255 B remainders via `xa-aead-gcm-ztail`). Seal hashes each iteration's ciphertext
/// (zmm4..zmm7) during the next one: the first 16 blocks of each 32-block group by Q4..Q7, the second by Q0..Q3 with
/// the reduction; a pending group half is flushed after the loop. Open hashes 32 blocks per two iterations, last 16 by Q0..Q3.
// local
[[nodiscard]] AlVal xa_aead_zaes_ctr(auto acc, auto nr, auto p) {
  const auto a0 = xa_asm(
    acc,
    mov_rm(int64_t{0}, int64_t{8}, int64_t{72}),
    test_ri(int64_t{0}, int64_t{64}),
    jcc("e", al_cat(p, "_z_skip")),
    cmp_ri(int64_t{1}, int64_t{256}),
    jcc("b", al_cat(p, "_z_skip")),
    vzeroupper()
  );
  const auto a1 = xa_asm(
    xa_aead_zstep(
      xa_asm(
        xa_aead_zsetup(a0, nr, p),
        cmp_ri(int64_t{9}, int64_t{0}),
        jcc("ne", al_cat(p, "_zo"))
      ),
      nr,
      nullptr,
      sexp(int64_t{4}, int64_t{5}, int64_t{6}, int64_t{7})
    ),
    label(al_cat(p, "_zs1")),
    cmp_ri(int64_t{1}, int64_t{256}),
    jcc("b", al_cat(p, "_zf1"))
  );
  const auto a2 = xa_asm(
    xa_aead_zstep(
      a1,
      nr,
      xa_aead_zghash_part(nullptr, nr, int64_t{1216}, int64_t{704}, true, true, nullptr),
      sexp(int64_t{4}, int64_t{5}, int64_t{6}, int64_t{7})
    ),
    cmp_ri(int64_t{1}, int64_t{256}),
    jcc("b", al_cat(p, "_zf2"))
  );
  const auto a3 = xa_asm(
    xa_aead_zstep(
      a2,
      nr,
      xa_aead_zghash_part(nullptr, nr, int64_t{960}, int64_t{448}, nullptr, nullptr, true),
      sexp(int64_t{4}, int64_t{5}, int64_t{6}, int64_t{7})
    ),
    jmp(al_cat(p, "_zs1")),
    label(al_cat(p, "_zf1"))
  );
  const auto a4 = xa_asm(
    xa_aead_zghash_part(a3, nr, int64_t{960}, int64_t{448}, true, true, true),
    jmp(al_cat(p, "_zx")),
    label(al_cat(p, "_zf2")),
    cmp_ri(int64_t{1}, int64_t{176}),
    jcc("b", al_cat(p, "_zf2p"))
  );
  const auto a4b = xa_asm(
    xa_aead_gcm_ztail11_stitched(
      a4,
      nr,
      p,
      xa_aead_zghash_part(nullptr, nr, int64_t{960}, int64_t{448}, nullptr, nullptr, true)
    ),
    label(al_cat(p, "_zf2p"))
  );
  const auto a5 = xa_asm(
    xa_aead_zghash_part(a4b, nr, int64_t{960}, int64_t{448}, nullptr, nullptr, true),
    jmp(al_cat(p, "_zx")),
    label(al_cat(p, "_zo")),
    cmp_ri(int64_t{1}, int64_t{512}),
    jcc("b", al_cat(p, "_zo1"))
  );
  const auto a6 = xa_aead_zstep(
    xa_aead_zld4(a5),
    nr,
    xa_aead_zghash_part(nullptr, nr, int64_t{1216}, int64_t{704}, true, true, nullptr),
    sexp(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3})
  );
  const auto a7 = xa_asm(
    xa_aead_zstep(
      xa_aead_zld4(a6),
      nr,
      xa_aead_zghash_part(nullptr, nr, int64_t{960}, int64_t{448}, nullptr, nullptr, true),
      sexp(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3})
    ),
    jmp(al_cat(p, "_zo")),
    label(al_cat(p, "_zo1")),
    cmp_ri(int64_t{1}, int64_t{256}),
    jcc("b", al_cat(p, "_zx"))
  );
  const auto a8 = xa_aead_zstep(
    xa_aead_zld4(a7),
    nr,
    xa_aead_zghash_part(nullptr, nr, int64_t{960}, int64_t{448}, true, true, true),
    sexp(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3})
  );
  return xa_asm(
    xa_aead_zexit(xa_aead_gcm_ztail(xa_asm(a8, label(al_cat(p, "_zx"))), nr, p)),
    label(al_cat(p, "_z_skip"))
  );
}

/// Emit the 4-block (64 B per iteration) AES-CTR + aggregated GHASH bulk loop with `nr` rounds and label prefix `p`.
/// On entry: rsi=in_ptr, rdx=out_ptr, rcx=rem_len, r9=is_decrypt.
// local
[[nodiscard]] AlVal xa_aead_gcm_bulk4_onto(auto acc, auto nr, auto p) {
  const auto a0 = xa_asm(
    acc,
    label(al_cat(p, "_bulk4")),
    cmp_ri(int64_t{1}, int64_t{64}),
    jcc("b", al_cat(p, "_bulk1")),
    movdqu_xm(int64_t{12}, int64_t{4}, int64_t{304}),
    paddd_xx(int64_t{11}, int64_t{12}),
    movdqa_xx(int64_t{0}, int64_t{11}),
    pshufb_xx(int64_t{0}, int64_t{6}),
    paddd_xx(int64_t{11}, int64_t{12}),
    movdqa_xx(int64_t{1}, int64_t{11}),
    pshufb_xx(int64_t{1}, int64_t{6}),
    paddd_xx(int64_t{11}, int64_t{12}),
    movdqa_xx(int64_t{2}, int64_t{11}),
    pshufb_xx(int64_t{2}, int64_t{6}),
    paddd_xx(int64_t{11}, int64_t{12}),
    movdqa_xx(int64_t{3}, int64_t{11}),
    pshufb_xx(int64_t{3}, int64_t{6})
  );
  const auto a1 = xa_aead_enc4(a0, nr);
  const auto a2 = xa_asm(
    a1,
    movdqu_xm(int64_t{4}, int64_t{6}, int64_t{0}),
    movdqu_xm(int64_t{5}, int64_t{6}, int64_t{16}),
    pxor_xx(int64_t{0}, int64_t{4}),
    pxor_xx(int64_t{1}, int64_t{5}),
    movdqu_mx(int64_t{2}, int64_t{0}, int64_t{0}),
    movdqu_mx(int64_t{2}, int64_t{16}, int64_t{1}),
    movdqu_xm(int64_t{12}, int64_t{6}, int64_t{32}),
    movdqu_xm(int64_t{13}, int64_t{6}, int64_t{48}),
    pxor_xx(int64_t{2}, int64_t{12}),
    pxor_xx(int64_t{3}, int64_t{13}),
    movdqu_mx(int64_t{2}, int64_t{32}, int64_t{2}),
    movdqu_mx(int64_t{2}, int64_t{48}, int64_t{3}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", al_cat(p, "_bulk4_h")),
    movdqa_xx(int64_t{0}, int64_t{4}),
    movdqa_xx(int64_t{1}, int64_t{5}),
    movdqa_xx(int64_t{2}, int64_t{12}),
    movdqa_xx(int64_t{3}, int64_t{13}),
    label(al_cat(p, "_bulk4_h"))
  );
  const auto a3 = xa_aead_ghash4(a2);
  return xa_asm(
    a3,
    add_ri(int64_t{6}, int64_t{64}),
    add_ri(int64_t{2}, int64_t{64}),
    sub_ri(int64_t{1}, int64_t{64}),
    jmp(al_cat(p, "_bulk4"))
  );
}

/// Emit the 1-block + partial-tail AES-CTR + GHASH epilogue with `nr` rounds and label prefix `p` (seal hashes the
/// ciphertext it writes, open the ciphertext it reads).
// local
[[nodiscard]] AlVal xa_aead_gcm_tail_onto(auto acc, auto nr, auto p) {
  const auto a0 = xa_asm(
    acc,
    label(al_cat(p, "_bulk1")),
    cmp_ri(int64_t{1}, int64_t{16}),
    jcc("b", al_cat(p, "_rem")),
    movdqu_xm(int64_t{12}, int64_t{4}, int64_t{304}),
    paddd_xx(int64_t{11}, int64_t{12}),
    movdqa_xx(int64_t{0}, int64_t{11}),
    pshufb_xx(int64_t{0}, int64_t{6})
  );
  const auto a1 = xa_aead_enc1(a0, int64_t{0}, nr);
  const auto a2 = xa_asm(
    a1,
    movdqu_xm(int64_t{4}, int64_t{6}, int64_t{0}),
    pxor_xx(int64_t{0}, int64_t{4}),
    movdqu_mx(int64_t{2}, int64_t{0}, int64_t{0}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", al_cat(p, "_bulk1_h")),
    movdqa_xx(int64_t{0}, int64_t{4}),
    label(al_cat(p, "_bulk1_h"))
  );
  const auto a3 = xa_aead_ghash_block(a2, int64_t{0});
  const auto a4 = xa_asm(
    a3,
    add_ri(int64_t{6}, int64_t{16}),
    add_ri(int64_t{2}, int64_t{16}),
    sub_ri(int64_t{1}, int64_t{16}),
    jmp(al_cat(p, "_bulk1")),
    label(al_cat(p, "_rem")),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{272}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{104}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("ne", al_cat(p, "_rem_go")),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("ne", al_cat(p, "_payload_done")),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", al_cat(p, "_payload_done")),
    label(al_cat(p, "_rem_go")),
    movdqu_xm(int64_t{12}, int64_t{4}, int64_t{304}),
    paddd_xx(int64_t{11}, int64_t{12}),
    movdqa_xx(int64_t{0}, int64_t{11}),
    pshufb_xx(int64_t{0}, int64_t{6})
  );
  const auto a5 = xa_aead_enc1(a4, int64_t{0}, nr);
  const auto a6 = xa_asm(
    a5,
    movdqu_mx(int64_t{4}, int64_t{256}, int64_t{0}),
    pxor_xx(int64_t{1}, int64_t{1}),
    movdqu_mx(int64_t{4}, int64_t{288}, int64_t{1}),
    xor_rr(int64_t{10}, int64_t{10}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", al_cat(p, "_rem_tail")),
    label(al_cat(p, "_rem_lp")),
    movzx_rm8(int64_t{0}, int64_t{6}, int64_t{0}),
    mov_rr(int64_t{11}, int64_t{4}),
    add_ri(int64_t{11}, int64_t{256}),
    add_rr(int64_t{11}, int64_t{10}),
    movzx_rm8(int64_t{8}, int64_t{11}, int64_t{0}),
    xor_rr(int64_t{8}, int64_t{0}),
    mov_mr8(int64_t{2}, int64_t{0}, int64_t{8}),
    cmp_ri(int64_t{9}, int64_t{0}),
    cmovcc("ne", int64_t{8}, int64_t{0}),
    mov_rr(int64_t{11}, int64_t{4}),
    add_ri(int64_t{11}, int64_t{288}),
    add_rr(int64_t{11}, int64_t{10}),
    mov_mr8(int64_t{11}, int64_t{0}, int64_t{8}),
    add_ri(int64_t{6}, int64_t{1}),
    add_ri(int64_t{2}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    cmp_rr(int64_t{10}, int64_t{1}),
    jcc("b", al_cat(p, "_rem_lp")),
    label(al_cat(p, "_rem_tail")),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("ne", al_cat(p, "_rem_gh")),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{272}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{104}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", al_cat(p, "_rem_gh")),
    and_ri(int64_t{0}, int64_t{255}),
    mov_rr(int64_t{11}, int64_t{4}),
    add_ri(int64_t{11}, int64_t{256}),
    add_rr(int64_t{11}, int64_t{10}),
    movzx_rm8(int64_t{8}, int64_t{11}, int64_t{0}),
    xor_rr(int64_t{8}, int64_t{0}),
    mov_mr8(int64_t{2}, int64_t{0}, int64_t{8}),
    mov_rr(int64_t{11}, int64_t{4}),
    add_ri(int64_t{11}, int64_t{288}),
    add_rr(int64_t{11}, int64_t{10}),
    mov_mr8(int64_t{11}, int64_t{0}, int64_t{8}),
    label(al_cat(p, "_rem_gh")),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{288})
  );
  return xa_aead_ghash_block(a6, int64_t{0});
}

/// Build J0 in big-endian byte order into xmm11 (clobbers rax, rcx, rdx, rsi, r10, xmm0, xmm10, xmm12..15; keeps r8 = ctx).
/// Fast path when ctx[80] == 12: J0 = nonce(12) || 0x00000001; else NIST SP 800-38D §7.1 GHASH(H, iv || pad || len).
// local
[[nodiscard]] AlVal xa_aead_gcm_j0_onto(auto acc, auto p) {
  const auto a0 = xa_asm(
    acc,
    mov_rm(int64_t{6}, int64_t{8}, int64_t{8}),
    mov_rm(int64_t{1}, int64_t{8}, int64_t{80}),
    cmp_ri(int64_t{1}, int64_t{12}),
    jcc("ne", al_cat(p, "_j0_iv")),
    mov_rm(int64_t{0}, int64_t{6}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{256}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{8}),
    mov_mr32(int64_t{4}, int64_t{264}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{16777216}),
    mov_mr32(int64_t{4}, int64_t{268}, int64_t{0}),
    movdqu_xm(int64_t{11}, int64_t{4}, int64_t{256}),
    jmp(al_cat(p, "_j0_done")),
    label(al_cat(p, "_j0_iv")),
    pxor_xx(int64_t{10}, int64_t{10}),
    label(al_cat(p, "_iv_lp")),
    cmp_ri(int64_t{1}, int64_t{16}),
    jcc("b", al_cat(p, "_iv_rem")),
    movdqu_xm(int64_t{0}, int64_t{6}, int64_t{0})
  );
  const auto a1 = xa_aead_ghash_block(a0, int64_t{0});
  const auto a2 = xa_asm(
    a1,
    add_ri(int64_t{6}, int64_t{16}),
    sub_ri(int64_t{1}, int64_t{16}),
    jmp(al_cat(p, "_iv_lp")),
    label(al_cat(p, "_iv_rem")),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", al_cat(p, "_iv_len"))
  );
  const auto a3 = xa_asm(
    xa_aead_ghash_partial(a2, al_cat(p, "_iv"), nullptr),
    label(al_cat(p, "_iv_len")),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{80}),
    shl_ri(int64_t{0}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{256}, int64_t{0}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_mr(int64_t{4}, int64_t{264}, int64_t{0}),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{256}),
    pxor_xx(int64_t{10}, int64_t{0})
  );
  const auto a4 = xa_aead_ghash_mul(a3);
  return xa_asm(
    a4,
    movdqa_xx(int64_t{11}, int64_t{10}),
    pshufb_xx(int64_t{11}, int64_t{6}),
    label(al_cat(p, "_j0_done"))
  );
}

/// Emit GCM key-schedule + H-power setup with optional pre-expanded cache (ctx[88]=cache_ptr, ctx[96]=0 uncached /
/// 1 MISS populate / 2 HIT reuse). Leaves r8 = ctx, xmm6 = bswap, xmm7 = poly, xmm8 = H^1', xmm9 = H^1'_k.
// local
[[nodiscard]] AlVal xa_aead_gcm_key_setup(auto acc, auto nr, auto p) {
  const auto a0 = xa_aead_load_xmm128(
    xa_aead_load_xmm128(
      xa_aead_store_u32s(
        acc,
        int64_t{0},
        int64_t{304},
        sexp(int64_t{1}, int64_t{0}, int64_t{0}, int64_t{0})
      ),
      int64_t{6},
      int64_t{0},
      int64_t{256},
      sexp(int64_t{202182159}, int64_t{134810123}, int64_t{67438087}, int64_t{66051})
    ),
    int64_t{7},
    int64_t{0},
    int64_t{256},
    sexp(int64_t{0}, int64_t{3254779904LL}, int64_t{0}, int64_t{0})
  );
  const auto a1 = xa_asm(
    a0,
    mov_rm(int64_t{8}, int64_t{4}, int64_t{272}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{96}),
    cmp_ri(int64_t{0}, int64_t{2}),
    jcc("e", al_cat(p, "_chit")),
    mov_rm(int64_t{7}, int64_t{8}, int64_t{0})
  );
  const auto a2 = xa_aead_enc1(
    xa_asm(xa_aead_expand_onto(a1, nr), pxor_xx(int64_t{8}, int64_t{8})),
    int64_t{8},
    nr
  );
  const auto a3 = xa_aead_vaes_setup(
    xa_asm(
      xa_aead_gcm_hpowers_onto(xa_aead_ghash_init_h(xa_asm(a2, pshufb_xx(int64_t{8}, int64_t{6})))),
      mov_rm(int64_t{8}, int64_t{4}, int64_t{272})
    ),
    nr,
    p
  );
  const auto a4 = xa_asm(
    a3,
    mov_rm(int64_t{0}, int64_t{8}, int64_t{96}),
    cmp_ri(int64_t{0}, int64_t{1}),
    jcc("ne", al_cat(p, "_sj0")),
    mov_rm(int64_t{10}, int64_t{8}, int64_t{88})
  );
  const auto a5 = xa_aead_gcm_copy16(
    xa_aead_gcm_copy16(
      a4,
      int64_t{10},
      int64_t{64},
      int64_t{4},
      int64_t{0},
      (nr + int64_t{1})
    ),
    int64_t{10},
    int64_t{320},
    int64_t{4},
    int64_t{320},
    int64_t{8}
  );
  const auto a6 = xa_asm(
    a5,
    mov_rm(int64_t{0}, int64_t{8}, int64_t{72}),
    test_ri(int64_t{0}, int64_t{64}),
    jcc("ne", al_cat(p, "_cmz")),
    and_ri(int64_t{0}, int64_t{72}),
    cmp_ri(int64_t{0}, int64_t{8}),
    jcc("ne", al_cat(p, "_sj0"))
  );
  const auto a7 = xa_asm(
    xa_aead_gcm_copy16(a6, int64_t{10}, int64_t{1472}, int64_t{4}, int64_t{928}, int64_t{8}),
    jmp(al_cat(p, "_sj0")),
    label(al_cat(p, "_cmz")),
    vzeroupper(),
    movdqu_mx(int64_t{4}, int64_t{1536}, int64_t{6}),
    movdqu_mx(int64_t{4}, int64_t{256}, int64_t{7})
  );
  const auto a8 = xa_aead_gcm_zhpow_to(
    xa_aead_zst(
      xa_aead_zbcast(a7, int64_t{12}, int64_t{256}),
      int64_t{4},
      int64_t{1472},
      int64_t{12}
    ),
    int64_t{10}
  );
  const auto a9 = xa_asm(
    a8,
    vzeroupper(),
    movdqu_xm(int64_t{6}, int64_t{4}, int64_t{1536}),
    movdqu_xm(int64_t{7}, int64_t{4}, int64_t{1472}),
    movdqu_xm(int64_t{8}, int64_t{4}, int64_t{320}),
    movdqu_xm(int64_t{9}, int64_t{4}, int64_t{384}),
    jmp(al_cat(p, "_sj0")),
    label(al_cat(p, "_chit")),
    mov_rm(int64_t{10}, int64_t{8}, int64_t{88})
  );
  const auto a10 = xa_asm(
    xa_aead_gcm_copy16(
      a9,
      int64_t{4},
      int64_t{0},
      int64_t{10},
      int64_t{64},
      (nr + int64_t{1})
    ),
    movdqu_xm(int64_t{8}, int64_t{10}, int64_t{320}),
    movdqu_xm(int64_t{9}, int64_t{10}, int64_t{384}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{72}),
    test_ri(int64_t{0}, int64_t{64}),
    jcc("e", al_cat(p, "_ch4")),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{40}),
    cmp_ri(int64_t{0}, int64_t{256}),
    jcc("b", al_cat(p, "_ch4")),
    movdqu_mx(int64_t{4}, int64_t{320}, int64_t{8}),
    movdqu_mx(int64_t{4}, int64_t{384}, int64_t{9}),
    jmp(al_cat(p, "_sj0")),
    label(al_cat(p, "_ch4"))
  );
  const auto a11 = xa_asm(
    xa_aead_gcm_copy16(a10, int64_t{4}, int64_t{320}, int64_t{10}, int64_t{320}, int64_t{8}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{72}),
    and_ri(int64_t{0}, int64_t{72}),
    cmp_ri(int64_t{0}, int64_t{8}),
    jcc("ne", al_cat(p, "_sj0"))
  );
  return xa_asm(
    xa_aead_vaes_frame_tail(
      xa_aead_gcm_copy16(
        a11,
        int64_t{4},
        int64_t{928},
        int64_t{10},
        int64_t{1472},
        int64_t{8}
      ),
      nr
    ),
    label(al_cat(p, "_sj0"))
  );
}

/// Emit GCM setup for `nr` rounds: key schedule / cache load, constants, H^1..H^4, VAES setup, J0 and E(K, J0), zero X,
/// then GHASH AAD. Leaves r8 = ctx.
// local
[[nodiscard]] AlVal xa_aead_gcm_setup_onto(auto acc, auto nr, auto p) {
  const auto a5 = xa_asm(
    xa_aead_gcm_j0_onto(xa_aead_gcm_key_setup(acc, nr, p), p),
    movdqa_xx(int64_t{0}, int64_t{11})
  );
  const auto a6 = xa_aead_enc1(a5, int64_t{0}, nr);
  const auto a7 = xa_asm(
    a6,
    movdqu_mx(int64_t{4}, int64_t{240}, int64_t{0}),
    pshufb_xx(int64_t{11}, int64_t{6}),
    pxor_xx(int64_t{10}, int64_t{10}),
    mov_rm(int64_t{6}, int64_t{8}, int64_t{16}),
    mov_rm(int64_t{1}, int64_t{8}, int64_t{24}),
    label(al_cat(p, "_aad_lp")),
    cmp_ri(int64_t{1}, int64_t{16}),
    jcc("b", al_cat(p, "_aad_rem")),
    movdqu_xm(int64_t{0}, int64_t{6}, int64_t{0})
  );
  const auto a8 = xa_aead_ghash_block(a7, int64_t{0});
  const auto a9 = xa_asm(
    a8,
    add_ri(int64_t{6}, int64_t{16}),
    sub_ri(int64_t{1}, int64_t{16}),
    jmp(al_cat(p, "_aad_lp")),
    label(al_cat(p, "_aad_rem")),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", al_cat(p, "_aad_done"))
  );
  return xa_asm(
    xa_aead_ghash_partial(a9, al_cat(p, "_aad"), true),
    label(al_cat(p, "_aad_done")),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{272})
  );
}

/// Zero the first 1472 bytes of the GCM frame (round keys, H powers, Q/Qk, keystream and tag scratch) and xmm0..xmm15
/// before return (legacy SSE only, so the AES-NI path never needs AVX; the VAES loops already ran vzeroupper and the
/// zmm loop wiped zmm16..zmm31).
// local
[[nodiscard]] AlVal xa_aead_gcm_wipe(auto acc) {
  return xa_aead_zero_xmms(
    xa_aead_wipe16(xa_asm(acc, pxor_xx(int64_t{1}, int64_t{1})), int64_t{0}, int64_t{92}),
    int64_t{0}
  );
}

/// Zero the first 1472 frame bytes with 23 512-bit stores, then every zmm0..zmm15 (`vzeroall`), when flags bit 6 is set
/// (r8 = ctx), else run `xa-aead-gcm-wipe`; label prefix `p`.
// local
[[nodiscard]] AlVal xa_aead_gcm_wipe_any(auto acc, auto p) {
  const auto a0 = xa_asm(
    acc,
    mov_rm(int64_t{9}, int64_t{8}, int64_t{72}),
    test_ri(int64_t{9}, int64_t{64}),
    jcc("e", al_cat(p, "_wsse"))
  );
  return xa_asm(
    xa_aead_gcm_wipe(
      xa_asm(
        xa_aead_vzeroall(
          xa_aead_zwipe_frame(
            xa_aead_zxor(a0, int64_t{0}, int64_t{0}, int64_t{0}),
            int64_t{0},
            int64_t{23}
          )
        ),
        jmp(al_cat(p, "_wdone")),
        label(al_cat(p, "_wsse"))
      )
    ),
    label(al_cat(p, "_wdone"))
  );
}

/// Store `n` zero zmm words (zmm0 must be zero) from `[rsp + off]`.
// local
[[nodiscard]] AlVal xa_aead_zwipe_frame(auto acc, auto off, auto n) {
  if (n == int64_t{0}) {
    return acc;
  } else {
    return xa_aead_zwipe_frame(
      xa_aead_zst(acc, int64_t{4}, off, int64_t{0}),
      (off + int64_t{64}),
      (n - int64_t{1})
    );
  }
}

/// Emit AES-NI/PCLMULQDQ GCM `name` with `nr` rounds and local label prefix `p`, one pass over the payload. Seal
/// writes the tag; open hashes the ciphertext while decrypting, compares the tag in constant time and wipes the output
/// on mismatch. Return 1 on success, 0 on tag mismatch.
// local
[[nodiscard]] AlVal xa_rt_aead_gcm_onto(auto acc, auto nr, auto name, auto p) {
  const auto a0 = xa_asm(
    acc,
    label(name),
    sub_ri(int64_t{4}, int64_t{1600}),
    mov_mr(int64_t{4}, int64_t{272}, int64_t{7})
  );
  const auto a11 = xa_asm(
    xa_aead_gcm_setup_onto(a0, nr, p),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{272}),
    mov_rm(int64_t{6}, int64_t{8}, int64_t{32}),
    mov_rm(int64_t{1}, int64_t{8}, int64_t{40}),
    mov_rm(int64_t{2}, int64_t{8}, int64_t{48}),
    mov_rm(int64_t{9}, int64_t{8}, int64_t{64})
  );
  const auto a13 = xa_aead_gcm_tail_onto(
    xa_aead_gcm_bulk4_onto(xa_aead_vaes_ctr(xa_aead_zaes_ctr(a11, nr, p), nr, p), nr, p),
    nr,
    p
  );
  const auto a14 = xa_asm(
    a13,
    label(al_cat(p, "_payload_done")),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{272}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{40}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("ne", al_cat(p, "_len_nt")),
    mov_rm(int64_t{10}, int64_t{8}, int64_t{104}),
    cmp_ri(int64_t{10}, int64_t{0}),
    jcc("e", al_cat(p, "_len_nt")),
    add_ri(int64_t{0}, int64_t{1}),
    label(al_cat(p, "_len_nt")),
    shl_ri(int64_t{0}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{256}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{8}, int64_t{24}),
    shl_ri(int64_t{0}, int64_t{3}),
    mov_mr(int64_t{4}, int64_t{264}, int64_t{0}),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{256}),
    pxor_xx(int64_t{10}, int64_t{0})
  );
  const auto a15 = xa_aead_ghash_mul(a14);
  const auto a16 = xa_asm(
    a15,
    pshufb_xx(int64_t{10}, int64_t{6}),
    movdqu_xm(int64_t{0}, int64_t{4}, int64_t{240}),
    pxor_xx(int64_t{10}, int64_t{0}),
    mov_rm(int64_t{2}, int64_t{8}, int64_t{56}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", al_cat(p, "_store_tag")),
    movdqu_xm(int64_t{0}, int64_t{2}, int64_t{0}),
    pxor_xx(int64_t{10}, int64_t{0}),
    movdqu_mx(int64_t{4}, int64_t{256}, int64_t{10}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{256}),
    mov_rm(int64_t{2}, int64_t{4}, int64_t{264}),
    or_rr(int64_t{0}, int64_t{2}),
    jcc("e", al_cat(p, "_success")),
    mov_rm(int64_t{1}, int64_t{8}, int64_t{40}),
    mov_rm(int64_t{7}, int64_t{8}, int64_t{48}),
    xor_rr(int64_t{0}, int64_t{0}),
    ascii(xa_md_bytes_loop(sexp(int64_t{243}, int64_t{170}), nullptr)),
    xor_rr(int64_t{0}, int64_t{0}),
    jmp(al_cat(p, "_exit")),
    label(al_cat(p, "_store_tag")),
    movdqu_mx(int64_t{2}, int64_t{0}, int64_t{10}),
    label(al_cat(p, "_success")),
    mov_ri(int64_t{0}, int64_t{1}),
    label(al_cat(p, "_exit")),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{272})
  );
  return xa_asm(xa_aead_gcm_wipe_any(a16, p), add_ri(int64_t{4}, int64_t{1600}), ret());
}

/// Emit the AES-128-GCM leaf `rt_aead_aes128_gcm_hw` (10 rounds).
// local
[[nodiscard]] AlVal xa_rt_aead_gcm128_onto(auto acc) {
  return xa_rt_aead_gcm_onto(acc, int64_t{10}, "rt_aead_aes128_gcm_hw", ".Lgcm");
}

/// Emit the AES-256-GCM leaf `rt_aead_aes256_gcm_hw` (14 rounds).
// local
[[nodiscard]] AlVal xa_rt_aead_gcm256_onto(auto acc) {
  return xa_rt_aead_gcm_onto(acc, int64_t{14}, "rt_aead_aes256_gcm_hw", ".Lg256");
}

/// Emit the Poly1305 multiply head for `h + m + 2^128` (m = 16 bytes at `[base + disp]`): with `bmi2` via mulx,
/// else via mul. Leaves d0 = r8:r14 = h0*r0 + h1*s1 and r10:r9 = h0*r1 + h1*r0 (clobbers rax, rdx).
// local
[[nodiscard]] AlVal xa_aead_poly_head(auto acc, auto base, auto disp, auto bmi2) {
  const auto a0 = xa_aead_adc_ri8(
    xa_aead_adcq_m(
      xa_aead_addq_m(acc, int64_t{14}, base, disp),
      int64_t{3},
      base,
      (disp + int64_t{8})
    ),
    int64_t{5},
    int64_t{1}
  );
  if (al_truthy(bmi2)) {
    const auto a1 = xa_aead_mulx_m(
      xa_aead_mulx(
        xa_asm(a0, mov_rr(int64_t{2}, int64_t{14})),
        int64_t{8},
        int64_t{14},
        int64_t{11}
      ),
      int64_t{10},
      int64_t{9},
      int64_t{4},
      int64_t{920}
    );
    const auto a2 = xa_aead_mulx_m(
      xa_asm(a1, mov_rr(int64_t{2}, int64_t{3})),
      int64_t{3},
      int64_t{0},
      int64_t{4},
      int64_t{928}
    );
    return xa_asm(
      xa_aead_mulx(
        xa_asm(a2, add_rr(int64_t{14}, int64_t{0}), adc_rr(int64_t{8}, int64_t{3})),
        int64_t{3},
        int64_t{0},
        int64_t{11}
      ),
      add_rr(int64_t{9}, int64_t{0}),
      adc_rr(int64_t{10}, int64_t{3})
    );
  } else {
    const auto a1 = xa_asm(
      xa_aead_ldq(a0, int64_t{0}, int64_t{4}, int64_t{920}),
      mul_r(int64_t{14}),
      mov_rr(int64_t{9}, int64_t{0}),
      mov_rr(int64_t{10}, int64_t{2}),
      mov_rr(int64_t{0}, int64_t{11}),
      mul_r(int64_t{14}),
      mov_rr(int64_t{14}, int64_t{0}),
      mov_rr(int64_t{8}, int64_t{2}),
      mov_rr(int64_t{0}, int64_t{11}),
      mul_r(int64_t{3}),
      add_rr(int64_t{9}, int64_t{0}),
      adc_rr(int64_t{10}, int64_t{2})
    );
    return xa_asm(
      xa_aead_ldq(a1, int64_t{0}, int64_t{4}, int64_t{928}),
      mul_r(int64_t{3}),
      add_rr(int64_t{14}, int64_t{0}),
      adc_rr(int64_t{8}, int64_t{2})
    );
  }
}

/// Emit one Poly1305 block `h = (h + m + 2^128) * r mod 2^130 - 5` (partially reduced, h2 <= 4) for the 16 bytes at
/// `[base + disp]` (clobbers rax, rdx, r8..r10).
// local
[[nodiscard]] AlVal xa_aead_poly_blk(auto acc, auto base, auto disp, auto bmi2) {
  const auto a0 = xa_aead_adc_ri8(
    xa_asm(
      xa_aead_imulq_m(
        xa_asm(xa_aead_poly_head(acc, base, disp, bmi2), mov_rr(int64_t{3}, int64_t{5})),
        int64_t{3},
        int64_t{4},
        int64_t{928}
      ),
      add_rr(int64_t{9}, int64_t{3}),
      mov_rr(int64_t{3}, int64_t{8})
    ),
    int64_t{10},
    int64_t{0}
  );
  return xa_aead_adc_ri8(
    xa_aead_adc_ri8(
      xa_asm(
        a0,
        imul_rr(int64_t{5}, int64_t{11}),
        add_rr(int64_t{3}, int64_t{9}),
        mov_ri(int64_t{0}, int64_t{-4}),
        adc_rr(int64_t{10}, int64_t{5}),
        and_rr(int64_t{0}, int64_t{10}),
        mov_rr(int64_t{5}, int64_t{10}),
        shr_ri(int64_t{10}, int64_t{2}),
        and_ri(int64_t{5}, int64_t{3}),
        add_rr(int64_t{0}, int64_t{10}),
        add_rr(int64_t{14}, int64_t{0})
      ),
      int64_t{3},
      int64_t{0}
    ),
    int64_t{5},
    int64_t{0}
  );
}

/// Emit a padded Poly1305 pass over `rsi` bytes at `rcx` (16-byte blocks, then a zero-padded final block built at
/// `[rsp + 896]` through the up-counting index rdi < rsi, so every stack store has a provable 16-byte bound);
/// label prefix `p` (advances rcx, clobbers rsi, rdi, rax, rdx, r8..r10).
// local
[[nodiscard]] AlVal xa_aead_poly_buf(auto acc, auto p) {
  const auto a0 = xa_asm(
    acc,
    label(al_cat(p, "_16")),
    cmp_ri(int64_t{6}, int64_t{16}),
    jcc("b", al_cat(p, "_rem"))
  );
  const auto a1 = xa_asm(
    xa_aead_poly_blk(a0, int64_t{1}, int64_t{0}, nullptr),
    add_ri(int64_t{1}, int64_t{16}),
    sub_ri(int64_t{6}, int64_t{16}),
    jmp(al_cat(p, "_16")),
    label(al_cat(p, "_rem")),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", al_cat(p, "_done")),
    xor_rr(int64_t{0}, int64_t{0})
  );
  const auto a2 = xa_asm(
    xa_aead_stq(
      xa_aead_stq(a1, int64_t{4}, int64_t{896}, int64_t{0}),
      int64_t{4},
      int64_t{904},
      int64_t{0}
    ),
    xor_rr(int64_t{7}, int64_t{7}),
    label(al_cat(p, "_cp")),
    movzx_rm8(int64_t{0}, int64_t{1}, int64_t{0}),
    mov_rr(int64_t{8}, int64_t{4}),
    add_ri(int64_t{8}, int64_t{896}),
    add_rr(int64_t{8}, int64_t{7}),
    mov_mr8(int64_t{8}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{1}, int64_t{1}),
    add_ri(int64_t{7}, int64_t{1}),
    cmp_rr(int64_t{7}, int64_t{6}),
    jcc("b", al_cat(p, "_cp"))
  );
  return xa_asm(
    xa_aead_poly_blk(a2, int64_t{4}, int64_t{896}, nullptr),
    label(al_cat(p, "_done"))
  );
}

/// Emit `ymm_b <<<= n` within 32-bit lanes: one AVX-512VL vprold when `v512`, else shifts through `tmp`.
// local
[[nodiscard]] AlVal xa_aead_yrot(auto acc, auto b, auto tmp, auto n, auto v512) {
  if (al_truthy(v512)) {
    return xa_aead_vprold(acc, b, b, n);
  } else {
    return xa_aead_vpor(
      xa_aead_vpslld(xa_aead_vpsrld(acc, tmp, b, (int64_t{32} - n)), b, b, n),
      b,
      b,
      tmp
    );
  }
}

/// Emit `a += b; d ^= a; d <<<= (16 or 8)` for all 4 groups: vprold when `v512`, else the vpshufb byte-rotate mask
/// at `[rsp + moff]` (224 for 16, 256 for 8).
// local
[[nodiscard]] AlVal xa_aead_cc8_ad(auto acc, auto moff, auto v512) {
  const auto a0 = xa_asm(
    acc,
    vpaddd_yyy(int64_t{0}, int64_t{0}, int64_t{1}),
    vpaddd_yyy(int64_t{4}, int64_t{4}, int64_t{5}),
    vpaddd_yyy(int64_t{8}, int64_t{8}, int64_t{9}),
    vpaddd_yyy(int64_t{12}, int64_t{12}, int64_t{13}),
    vpxor_yyy(int64_t{3}, int64_t{3}, int64_t{0}),
    vpxor_yyy(int64_t{7}, int64_t{7}, int64_t{4}),
    vpxor_yyy(int64_t{11}, int64_t{11}, int64_t{8}),
    vpxor_yyy(int64_t{15}, int64_t{15}, int64_t{12})
  );
  const auto n = ((moff == int64_t{224}) ? int64_t{16} : int64_t{8});
  if (al_truthy(v512)) {
    return xa_aead_vprold(
      xa_aead_vprold(
        xa_aead_vprold(xa_aead_vprold(a0, int64_t{3}, int64_t{3}, n), int64_t{7}, int64_t{7}, n),
        int64_t{11},
        int64_t{11},
        n
      ),
      int64_t{15},
      int64_t{15},
      n
    );
  } else {
    return xa_aead_ypshufb_m(
      xa_aead_ypshufb_m(
        xa_aead_ypshufb_m(
          xa_aead_ypshufb_m(a0, int64_t{3}, int64_t{3}, int64_t{4}, moff),
          int64_t{7},
          int64_t{7},
          int64_t{4},
          moff
        ),
        int64_t{11},
        int64_t{11},
        int64_t{4},
        moff
      ),
      int64_t{15},
      int64_t{15},
      int64_t{4},
      moff
    );
  }
}

/// Emit `c += d; b ^= c; b <<<= n` for all 4 groups; without `v512`, ymm11/ymm15 are spilled and borrowed as
/// rotate temporaries.
// local
[[nodiscard]] AlVal xa_aead_cc8_cb(auto acc, auto n, auto v512) {
  const auto a0 = xa_asm(
    acc,
    vpaddd_yyy(int64_t{2}, int64_t{2}, int64_t{3}),
    vpaddd_yyy(int64_t{6}, int64_t{6}, int64_t{7}),
    vpaddd_yyy(int64_t{10}, int64_t{10}, int64_t{11}),
    vpaddd_yyy(int64_t{14}, int64_t{14}, int64_t{15}),
    vpxor_yyy(int64_t{1}, int64_t{1}, int64_t{2}),
    vpxor_yyy(int64_t{5}, int64_t{5}, int64_t{6}),
    vpxor_yyy(int64_t{9}, int64_t{9}, int64_t{10}),
    vpxor_yyy(int64_t{13}, int64_t{13}, int64_t{14})
  );
  if (al_truthy(v512)) {
    return xa_aead_yrot(
      xa_aead_yrot(
        xa_aead_yrot(
          xa_aead_yrot(a0, int64_t{1}, int64_t{0}, n, true),
          int64_t{5},
          int64_t{0},
          n,
          true
        ),
        int64_t{9},
        int64_t{0},
        n,
        true
      ),
      int64_t{13},
      int64_t{0},
      n,
      true
    );
  } else {
    const auto a1 = xa_aead_yst(
      xa_aead_yst(a0, int64_t{4}, int64_t{320}, int64_t{11}),
      int64_t{4},
      int64_t{352},
      int64_t{15}
    );
    const auto a2 = xa_aead_yrot(
      xa_aead_yrot(
        xa_aead_yrot(
          xa_aead_yrot(a1, int64_t{1}, int64_t{11}, n, nullptr),
          int64_t{5},
          int64_t{15},
          n,
          nullptr
        ),
        int64_t{9},
        int64_t{11},
        n,
        nullptr
      ),
      int64_t{13},
      int64_t{15},
      n,
      nullptr
    );
    return xa_aead_yld(
      xa_aead_yld(a2, int64_t{11}, int64_t{4}, int64_t{320}),
      int64_t{15},
      int64_t{4},
      int64_t{352}
    );
  }
}

/// Emit `vpshufd` lane rotations `ib`, `ic`, `id` of rows b, c, d in all 4 groups (diagonalize / undiagonalize).
// local
[[nodiscard]] AlVal xa_aead_cc8_shuf(auto acc, auto ib, auto ic, auto id) {
  const auto a0 = xa_aead_vpshufd(
    xa_aead_vpshufd(
      xa_aead_vpshufd(
        xa_aead_vpshufd(acc, int64_t{1}, int64_t{1}, ib),
        int64_t{5},
        int64_t{5},
        ib
      ),
      int64_t{9},
      int64_t{9},
      ib
    ),
    int64_t{13},
    int64_t{13},
    ib
  );
  const auto a1 = xa_aead_vpshufd(
    xa_aead_vpshufd(
      xa_aead_vpshufd(
        xa_aead_vpshufd(a0, int64_t{2}, int64_t{2}, ic),
        int64_t{6},
        int64_t{6},
        ic
      ),
      int64_t{10},
      int64_t{10},
      ic
    ),
    int64_t{14},
    int64_t{14},
    ic
  );
  return xa_aead_vpshufd(
    xa_aead_vpshufd(
      xa_aead_vpshufd(
        xa_aead_vpshufd(a1, int64_t{3}, int64_t{3}, id),
        int64_t{7},
        int64_t{7},
        id
      ),
      int64_t{11},
      int64_t{11},
      id
    ),
    int64_t{15},
    int64_t{15},
    id
  );
}

/// Emit one Poly1305 block at `[rcx + disp]` when `poly` is true (interleaved with the vector rounds; mulx with
/// `fast`).
// local
[[nodiscard]] AlVal xa_aead_cc8_maybe_poly(auto acc, auto poly, auto disp, auto fast) {
  if (al_truthy(poly)) {
    return xa_aead_poly_blk(acc, int64_t{1}, disp, fast);
  } else {
    return acc;
  }
}

/// Emit one ChaCha20 double round on all 8 blocks; with `poly`, also hash 3 ciphertext blocks at `[rcx + 0..47]`.
/// `fast` selects the AVX-512VL rotates and the BMI2 multiplies.
// local
[[nodiscard]] AlVal xa_aead_cc8_dround(auto acc, auto poly, auto fast) {
  const auto a0 = xa_aead_cc8_maybe_poly(
    xa_aead_cc8_cb(xa_aead_cc8_ad(acc, int64_t{224}, fast), int64_t{12}, fast),
    poly,
    int64_t{0},
    fast
  );
  const auto a1 = xa_aead_cc8_maybe_poly(
    xa_aead_cc8_cb(xa_aead_cc8_ad(a0, int64_t{256}, fast), int64_t{7}, fast),
    poly,
    int64_t{16},
    fast
  );
  const auto a2 = xa_aead_cc8_cb(
    xa_aead_cc8_ad(
      xa_aead_cc8_shuf(a1, int64_t{57}, int64_t{78}, int64_t{147}),
      int64_t{224},
      fast
    ),
    int64_t{12},
    fast
  );
  const auto a3 = xa_aead_cc8_cb(
    xa_aead_cc8_ad(xa_aead_cc8_maybe_poly(a2, poly, int64_t{32}, fast), int64_t{256}, fast),
    int64_t{7},
    fast
  );
  return xa_aead_cc8_shuf(a3, int64_t{147}, int64_t{78}, int64_t{57});
}

/// Emit the feed-forward and output of group `g` using the temporary `t`: XOR with `[rsi]` into `[rdi]` (`ks` nil)
/// or store the raw keystream to `[rsp + 384]` (`ks` true). Block 2g lands at offset 128g, block 2g + 1 at 128g + 64.
// local
[[nodiscard]] AlVal xa_aead_cc8_out(auto acc, auto g, auto t, auto ks) {
  const auto a = (int64_t{4} * g);
  const auto b = (a + int64_t{1});
  const auto c = (a + int64_t{2});
  const auto d = (a + int64_t{3});
  const auto off = (int64_t{128} * g);
  const auto a0 = xa_aead_ypaddd_m(
    xa_aead_ypaddd_m(
      xa_aead_ypaddd_m(
        xa_aead_ypaddd_m(acc, a, a, int64_t{4}, int64_t{0}),
        b,
        b,
        int64_t{4},
        int64_t{32}
      ),
      c,
      c,
      int64_t{4},
      int64_t{64}
    ),
    d,
    d,
    int64_t{4},
    (int64_t{96} + (int64_t{32} * g))
  );
  const auto a1 = xa_aead_vperm2i128(
    xa_aead_vperm2i128(
      xa_aead_vperm2i128(xa_aead_vperm2i128(a0, t, a, b, int64_t{32}), a, a, b, int64_t{49}),
      b,
      c,
      d,
      int64_t{32}
    ),
    c,
    c,
    d,
    int64_t{49}
  );
  if (al_truthy(ks)) {
    return xa_aead_yst(
      xa_aead_yst(
        xa_aead_yst(
          xa_aead_yst(a1, int64_t{4}, (int64_t{384} + off), t),
          int64_t{4},
          (int64_t{416} + off),
          b
        ),
        int64_t{4},
        (int64_t{448} + off),
        a
      ),
      int64_t{4},
      (int64_t{480} + off),
      c
    );
  } else {
    const auto x0 = xa_aead_yst(xa_aead_ypxor_m(a1, t, t, int64_t{6}, off), int64_t{7}, off, t);
    const auto x1 = xa_aead_yst(
      xa_aead_ypxor_m(x0, b, b, int64_t{6}, (off + int64_t{32})),
      int64_t{7},
      (off + int64_t{32}),
      b
    );
    const auto x2 = xa_aead_yst(
      xa_aead_ypxor_m(x1, a, a, int64_t{6}, (off + int64_t{64})),
      int64_t{7},
      (off + int64_t{64}),
      a
    );
    return xa_aead_yst(
      xa_aead_ypxor_m(x2, c, c, int64_t{6}, (off + int64_t{96})),
      int64_t{7},
      (off + int64_t{96}),
      c
    );
  }
}

/// Emit `[rsp + off] += 8 blocks` for the 4 row-3 counter words at `[rsp + 96..223]` (clobbers ymm0).
// local
[[nodiscard]] AlVal xa_aead_cc8_step_ctrs(auto acc, auto off) {
  if (off > int64_t{192}) {
    return acc;
  } else {
    return xa_aead_cc8_step_ctrs(
      xa_aead_yst(
        xa_aead_ypaddd_m(
          xa_aead_yld(acc, int64_t{0}, int64_t{4}, off),
          int64_t{0},
          int64_t{0},
          int64_t{4},
          int64_t{288}
        ),
        int64_t{4},
        off,
        int64_t{0}
      ),
      (off + int64_t{32})
    );
  }
}

/// Emit one 512-byte ChaCha20 batch with label prefix `p`: 10 double rounds (hashing the 32 ciphertext blocks at
/// `[rcx]` when `poly`, advancing rcx by 512), output per `ks`, and the 4 row-3 counters advanced by 8 blocks.
// local
[[nodiscard]] AlVal xa_aead_cc8_batch(auto acc, auto p, auto poly, auto ks, auto fast) {
  const auto a4 = xa_aead_cc8_dround(
    xa_asm(
      xa_aead_stq(
        xa_asm(xa_aead_cc8_ld(acc), mov_ri(int64_t{0}, int64_t{10})),
        int64_t{4},
        int64_t{960},
        int64_t{0}
      ),
      label(al_cat(p, "_rnd"))
    ),
    poly,
    fast
  );
  const auto a5 = xa_aead_stq(
    xa_asm(
      xa_aead_ldq(
        al_if(al_truthy(poly), [&]() { return xa_asm(a4, add_ri(int64_t{1}, int64_t{48})); }, [&]() { return a4; }),
        int64_t{0},
        int64_t{4},
        int64_t{960}
      ),
      sub_ri(int64_t{0}, int64_t{1})
    ),
    int64_t{4},
    int64_t{960},
    int64_t{0}
  );
  const auto a6 = xa_asm(a5, jcc("ne", al_cat(p, "_rnd")));
  return xa_aead_cc8_fin(
    [&]() -> AlVal {
      if (al_truthy(poly)) {
        return xa_asm(
          xa_aead_poly_blk(
            xa_aead_poly_blk(a6, int64_t{1}, int64_t{0}, fast),
            int64_t{1},
            int64_t{16},
            fast
          ),
          add_ri(int64_t{1}, int64_t{32})
        );
      } else {
        return a6;
      }
    }(),
    ks
  );
}

/// Emit the batch state load (rows 0..2 shared, row 3 per group) into ymm0..15.
// local
[[nodiscard]] AlVal xa_aead_cc8_ld(auto acc) {
  const auto a0 = xa_aead_yld(
    xa_aead_yld(
      xa_aead_yld(
        xa_aead_yld(acc, int64_t{0}, int64_t{4}, int64_t{0}),
        int64_t{1},
        int64_t{4},
        int64_t{32}
      ),
      int64_t{2},
      int64_t{4},
      int64_t{64}
    ),
    int64_t{3},
    int64_t{4},
    int64_t{96}
  );
  const auto a1 = xa_aead_yld(
    xa_aead_yld(
      xa_aead_yld(
        xa_aead_yld(a0, int64_t{4}, int64_t{4}, int64_t{0}),
        int64_t{5},
        int64_t{4},
        int64_t{32}
      ),
      int64_t{6},
      int64_t{4},
      int64_t{64}
    ),
    int64_t{7},
    int64_t{4},
    int64_t{128}
  );
  const auto a2 = xa_aead_yld(
    xa_aead_yld(
      xa_aead_yld(
        xa_aead_yld(a1, int64_t{8}, int64_t{4}, int64_t{0}),
        int64_t{9},
        int64_t{4},
        int64_t{32}
      ),
      int64_t{10},
      int64_t{4},
      int64_t{64}
    ),
    int64_t{11},
    int64_t{4},
    int64_t{160}
  );
  return xa_aead_yld(
    xa_aead_yld(
      xa_aead_yld(
        xa_aead_yld(a2, int64_t{12}, int64_t{4}, int64_t{0}),
        int64_t{13},
        int64_t{4},
        int64_t{32}
      ),
      int64_t{14},
      int64_t{4},
      int64_t{64}
    ),
    int64_t{15},
    int64_t{4},
    int64_t{192}
  );
}

/// Emit the feed-forward and output of all 4 groups (per `ks`) and step the counters by 8 blocks.
// local
[[nodiscard]] AlVal xa_aead_cc8_fin(auto acc, auto ks) {
  const auto a8 = xa_aead_cc8_out(
    xa_aead_cc8_out(
      xa_aead_cc8_out(
        xa_aead_yst(acc, int64_t{4}, int64_t{320}, int64_t{15}),
        int64_t{0},
        int64_t{15},
        ks
      ),
      int64_t{1},
      int64_t{15},
      ks
    ),
    int64_t{2},
    int64_t{15},
    ks
  );
  return xa_aead_cc8_step_ctrs(
    xa_aead_cc8_out(
      xa_aead_yld(a8, int64_t{15}, int64_t{4}, int64_t{320}),
      int64_t{3},
      int64_t{0},
      ks
    ),
    int64_t{96}
  );
}

/// Emit the Poly1305 key setup from the OTK r || s at `[rsp + off]`: clamped r0 in r11, r1 and s1 at `[rsp + 920/928]`,
/// pad s at `[rsp + 936..951]`, and h = 0.
// local
[[nodiscard]] AlVal xa_aead_cc8_poly_key(auto acc, auto off) {
  const auto a0 = xa_aead_ldq(acc, int64_t{11}, int64_t{4}, off);
  const auto a1 = xa_aead_ldq(
    xa_asm(
      a0,
      mov_ri(int64_t{8}, int64_t{1152921487695413247LL}),
      and_rr(int64_t{11}, int64_t{8})
    ),
    int64_t{9},
    int64_t{4},
    (off + int64_t{8})
  );
  const auto a2 = xa_aead_stq(
    xa_asm(
      a1,
      mov_ri(int64_t{8}, int64_t{1152921487695413244LL}),
      and_rr(int64_t{9}, int64_t{8})
    ),
    int64_t{4},
    int64_t{920},
    int64_t{9}
  );
  const auto a3 = xa_aead_stq(
    xa_asm(
      a2,
      mov_rr(int64_t{10}, int64_t{9}),
      shr_ri(int64_t{10}, int64_t{2}),
      add_rr(int64_t{10}, int64_t{9})
    ),
    int64_t{4},
    int64_t{928},
    int64_t{10}
  );
  const auto a4 = xa_aead_stq(
    xa_aead_ldq(
      xa_aead_stq(
        xa_aead_ldq(a3, int64_t{8}, int64_t{4}, (off + int64_t{16})),
        int64_t{4},
        int64_t{936},
        int64_t{8}
      ),
      int64_t{8},
      int64_t{4},
      (off + int64_t{24})
    ),
    int64_t{4},
    int64_t{944},
    int64_t{8}
  );
  return xa_asm(
    a4,
    xor_rr(int64_t{14}, int64_t{14}),
    xor_rr(int64_t{3}, int64_t{3}),
    xor_rr(int64_t{5}, int64_t{5})
  );
}

/// Emit the leaf prologue: callee-saved pushes, frame, ChaCha20 rows, counters and masks; then in_len <= 448 branches to
/// `.Lcc_small`, in_len >= 512 to `.Lcc_vg` (block 0 stitched into batch 0; an open goes on to `.Lcc_mb`), and 449..511
/// falls through (`.Lcc_mb`).
// local
[[nodiscard]] AlVal xa_aead_cc8_setup(auto acc) {
  const auto a0 = xa_aead_stq(
    xa_asm(
      acc,
      label("rt_aead_chacha20_avx2"),
      push(int64_t{3}),
      push(int64_t{5}),
      push(int64_t{14}),
      sub_ri(int64_t{4}, int64_t{2272})
    ),
    int64_t{4},
    int64_t{912},
    int64_t{7}
  );
  const auto a1 = xa_aead_store_u32s(
    a0,
    int64_t{0},
    int64_t{0},
    sexp(
      int64_t{1634760805},
      int64_t{857760878},
      int64_t{2036477234},
      int64_t{1797285236},
      int64_t{1634760805},
      int64_t{857760878},
      int64_t{2036477234},
      int64_t{1797285236}
    )
  );
  const auto a2 = xa_aead_ybcast_m(
    xa_aead_ldq(a1, int64_t{0}, int64_t{7}, int64_t{0}),
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
  const auto a3 = xa_aead_yst(
    xa_aead_ybcast_m(
      xa_aead_yst(a2, int64_t{4}, int64_t{32}, int64_t{0}),
      int64_t{0},
      int64_t{0},
      int64_t{16}
    ),
    int64_t{4},
    int64_t{64},
    int64_t{0}
  );
  const auto a4 = xa_asm(
    xa_aead_ldq(a3, int64_t{6}, int64_t{7}, int64_t{8}),
    mov_ri(int64_t{0}, int64_t{1}),
    mov_mr32(int64_t{4}, int64_t{896}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{0}),
    mov_mr32(int64_t{4}, int64_t{900}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{4}),
    mov_mr32(int64_t{4}, int64_t{904}, int64_t{0}),
    mov_rm32(int64_t{0}, int64_t{6}, int64_t{8}),
    mov_mr32(int64_t{4}, int64_t{908}, int64_t{0})
  );
  const auto a5 = xa_aead_ypaddd_m(
    xa_aead_store_u32s(
      xa_aead_ybcast_m(a4, int64_t{0}, int64_t{4}, int64_t{896}),
      int64_t{0},
      int64_t{320},
      sexp(
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0}
      )
    ),
    int64_t{0},
    int64_t{0},
    int64_t{4},
    int64_t{320}
  );
  const auto a6 = xa_aead_store_u32s(
    xa_aead_yst(a5, int64_t{4}, int64_t{96}, int64_t{0}),
    int64_t{0},
    int64_t{320},
    sexp(
      int64_t{2},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{2},
      int64_t{0},
      int64_t{0},
      int64_t{0}
    )
  );
  const auto a7 = xa_aead_yst(
    xa_aead_ypaddd_m(
      xa_aead_yst(
        xa_aead_ypaddd_m(a6, int64_t{0}, int64_t{0}, int64_t{4}, int64_t{320}),
        int64_t{4},
        int64_t{128},
        int64_t{0}
      ),
      int64_t{0},
      int64_t{0},
      int64_t{4},
      int64_t{320}
    ),
    int64_t{4},
    int64_t{160},
    int64_t{0}
  );
  const auto a8 = xa_aead_yst(
    xa_aead_ypaddd_m(a7, int64_t{0}, int64_t{0}, int64_t{4}, int64_t{320}),
    int64_t{4},
    int64_t{192},
    int64_t{0}
  );
  const auto a9 = xa_aead_store_u32s(
    a8,
    int64_t{0},
    int64_t{224},
    sexp(
      int64_t{16777986},
      int64_t{84150022},
      int64_t{151522058},
      int64_t{218894094},
      int64_t{16777986},
      int64_t{84150022},
      int64_t{151522058},
      int64_t{218894094}
    )
  );
  const auto a10 = xa_aead_store_u32s(
    a9,
    int64_t{0},
    int64_t{256},
    sexp(
      int64_t{33619971},
      int64_t{100992007},
      int64_t{168364043},
      int64_t{235736079},
      int64_t{33619971},
      int64_t{100992007},
      int64_t{168364043},
      int64_t{235736079}
    )
  );
  return xa_asm(
    xa_aead_ldq(
      xa_aead_store_u32s(
        a10,
        int64_t{0},
        int64_t{288},
        sexp(
          int64_t{8},
          int64_t{0},
          int64_t{0},
          int64_t{0},
          int64_t{8},
          int64_t{0},
          int64_t{0},
          int64_t{0}
        )
      ),
      int64_t{8},
      int64_t{7},
      int64_t{40}
    ),
    cmp_ri(int64_t{8}, int64_t{448}),
    jcc("be", ".Lcc_small"),
    cmp_ri(int64_t{8}, int64_t{512}),
    jcc("ae", ".Lcc_vg")
  );
}

/// in_len <= 448: block 7's counter 8 -> 0, so one keystream batch gives blocks 1..7 at `[rsp + 384..831]` and block 0
/// (the OTK) at `[rsp + 832]`; then the AAD pass and the shared tail XOR (zero scalar block-0 call).
// local
[[nodiscard]] AlVal xa_aead_cc8_small(auto acc) {
  const auto a0 = xa_aead_cc8_batch(
    xa_asm(
      acc,
      label(".Lcc_small"),
      mov_ri(int64_t{0}, int64_t{0}),
      mov_mr32(int64_t{4}, int64_t{208}, int64_t{0})
    ),
    ".Lcc_bs",
    nullptr,
    true,
    nullptr
  );
  return xa_asm(
    xa_aead_ldq(
      xa_aead_cc8_aad(xa_aead_cc8_poly_key(a0, int64_t{832}), ".Lcc_saad"),
      int64_t{0},
      int64_t{4},
      int64_t{952}
    ),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lcc_hrest"),
    jmp(".Lcc_tgo")
  );
}

/// Emit the AAD pass (label prefix `p`) and the CTR state: rsi = in, rdi = out, rcx = ciphertext base (in for open,
/// out for seal), remaining length at `[rsp + 952]`, ciphertext base at `[rsp + 968]`.
// local
[[nodiscard]] AlVal xa_aead_cc8_aad(auto acc, auto p) {
  return xa_aead_cc8_io(
    xa_aead_poly_buf(
      xa_aead_ldq(
        xa_aead_ldq(
          xa_aead_ldq(acc, int64_t{7}, int64_t{4}, int64_t{912}),
          int64_t{1},
          int64_t{7},
          int64_t{16}
        ),
        int64_t{6},
        int64_t{7},
        int64_t{24}
      ),
      p
    )
  );
}

/// Emit the CTR state only (rsi, rdi, rcx, `[rsp + 952]`, `[rsp + 968]` as above).
// local
[[nodiscard]] AlVal xa_aead_cc8_io(auto acc) {
  const auto a2 = xa_aead_ldq(
    xa_aead_ldq(
      xa_aead_ldq(
        xa_aead_ldq(acc, int64_t{0}, int64_t{4}, int64_t{912}),
        int64_t{6},
        int64_t{0},
        int64_t{32}
      ),
      int64_t{7},
      int64_t{0},
      int64_t{48}
    ),
    int64_t{8},
    int64_t{0},
    int64_t{40}
  );
  const auto a3 = xa_aead_ldq(
    xa_asm(
      xa_aead_stq(a2, int64_t{4}, int64_t{952}, int64_t{8}),
      mov_rr(int64_t{1}, int64_t{7})
    ),
    int64_t{8},
    int64_t{0},
    int64_t{64}
  );
  return xa_aead_stq(
    xa_asm(a3, test_rr(int64_t{8}, int64_t{8}), cmovcc("ne", int64_t{1}, int64_t{6})),
    int64_t{4},
    int64_t{968},
    int64_t{1}
  );
}

/// Emit `rsi += 512; rdi += 512; [rsp + 952] -= 512`.
// local
[[nodiscard]] AlVal xa_aead_cc8_advance(auto acc) {
  return xa_aead_stq(
    xa_asm(
      xa_aead_ldq(
        xa_asm(acc, add_ri(int64_t{6}, int64_t{512}), add_ri(int64_t{7}, int64_t{512})),
        int64_t{0},
        int64_t{4},
        int64_t{952}
      ),
      sub_ri(int64_t{0}, int64_t{512})
    ),
    int64_t{4},
    int64_t{952},
    int64_t{0}
  );
}

/// Emit a batch loop with label prefix `p` (`fast` = AVX-512VL + BMI2), entered after the stitched first batch
/// (`.Lcc_vg`): each batch hashes the previous batch's ciphertext; exits to `.Lcc_tail` with fewer than 512 bytes left.
// local
[[nodiscard]] AlVal xa_aead_cc8_bulk(auto acc, auto p, auto fast) {
  const auto a2 = xa_asm(
    xa_aead_ldq(
      xa_asm(acc, label(al_cat(p, "_loop"))),
      int64_t{0},
      int64_t{4},
      int64_t{952}
    ),
    cmp_ri(int64_t{0}, int64_t{512}),
    jcc("b", ".Lcc_tail")
  );
  return xa_asm(
    xa_aead_cc8_advance(xa_aead_cc8_batch(a2, al_cat(p, "_b1"), true, nullptr, fast)),
    jmp(al_cat(p, "_loop"))
  );
}

/// Emit the 1..511-byte tail (one keystream batch into `[rsp + 384]`, XOR 8 then 1 bytes at a time), the remaining
/// ciphertext hash from rcx to the end, and the length block.
// local
[[nodiscard]] AlVal xa_aead_cc8_tail(auto acc) {
  const auto a0 = xa_asm(
    xa_aead_ldq(xa_asm(acc, label(".Lcc_tail")), int64_t{0}, int64_t{4}, int64_t{952}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Lcc_hrest")
  );
  const auto a2 = xa_simd_ks_tail(
    xa_aead_cc8_batch(a0, ".Lcc_bt", nullptr, true, nullptr),
    ".Lcc_txor",
    int64_t{952},
    int64_t{384},
    ".Lcc_hrest"
  );
  const auto a3 = xa_aead_ldq(
    xa_aead_addq_m(
      xa_aead_ldq(
        xa_aead_ldq(a2, int64_t{0}, int64_t{4}, int64_t{912}),
        int64_t{6},
        int64_t{0},
        int64_t{40}
      ),
      int64_t{6},
      int64_t{4},
      int64_t{968}
    ),
    int64_t{0},
    int64_t{4},
    int64_t{912}
  );
  const auto a4 = xa_aead_poly_buf(xa_asm(a3, sub_rr(int64_t{6}, int64_t{1})), ".Lcc_ct");
  const auto a5 = xa_aead_ldq(
    xa_aead_stq(
      xa_aead_ldq(
        xa_aead_ldq(a4, int64_t{0}, int64_t{4}, int64_t{912}),
        int64_t{8},
        int64_t{0},
        int64_t{24}
      ),
      int64_t{4},
      int64_t{896},
      int64_t{8}
    ),
    int64_t{8},
    int64_t{0},
    int64_t{40}
  );
  return xa_aead_poly_blk(
    xa_aead_stq(a5, int64_t{4}, int64_t{904}, int64_t{8}),
    int64_t{4},
    int64_t{896},
    nullptr
  );
}

/// Emit the final reduction, tag store (seal) or constant-time compare (open: a match decrypts at `.Lcc_dec` and comes
/// back with r8 = 1, a mismatch returns 0 with the output untouched), frame wipe, `vzeroall`, GPR clears, epilogue.
// local
[[nodiscard]] AlVal xa_aead_cc8_final(auto acc) {
  const auto a0 = xa_aead_adc_ri8(
    xa_asm(
      acc,
      mov_rr(int64_t{8}, int64_t{14}),
      add_ri(int64_t{8}, int64_t{5}),
      mov_rr(int64_t{9}, int64_t{3})
    ),
    int64_t{9},
    int64_t{0}
  );
  const auto a1 = xa_asm(
    xa_aead_adc_ri8(a0, int64_t{5}, int64_t{0}),
    shr_ri(int64_t{5}, int64_t{2}),
    cmovcc("ne", int64_t{14}, int64_t{8}),
    cmovcc("ne", int64_t{3}, int64_t{9})
  );
  const auto a2 = xa_aead_adcq_m(
    xa_aead_addq_m(a1, int64_t{14}, int64_t{4}, int64_t{936}),
    int64_t{3},
    int64_t{4},
    int64_t{944}
  );
  const auto a3 = xa_aead_ldq(
    xa_aead_ldq(
      xa_aead_ldq(a2, int64_t{0}, int64_t{4}, int64_t{912}),
      int64_t{2},
      int64_t{0},
      int64_t{56}
    ),
    int64_t{8},
    int64_t{0},
    int64_t{64}
  );
  const auto a4 = xa_asm(
    xa_aead_stq(
      xa_aead_stq(
        xa_asm(a3, test_rr(int64_t{8}, int64_t{8}), jcc("ne", ".Lcc_chk")),
        int64_t{2},
        int64_t{0},
        int64_t{14}
      ),
      int64_t{2},
      int64_t{8},
      int64_t{3}
    ),
    mov_ri(int64_t{8}, int64_t{1}),
    jmp(".Lcc_exit"),
    label(".Lcc_chk")
  );
  const auto a5 = xa_asm(
    xa_aead_xorq_m(
      xa_aead_xorq_m(a4, int64_t{14}, int64_t{2}, int64_t{0}),
      int64_t{3},
      int64_t{2},
      int64_t{8}
    ),
    xor_rr(int64_t{8}, int64_t{8}),
    or_rr(int64_t{14}, int64_t{3}),
    jcc("e", ".Lcc_dec")
  );
  const auto a7 = xa_aead_wipe_frame(
    xa_asm(a5, label(".Lcc_exit"), vpxor_yyy(int64_t{0}, int64_t{0}, int64_t{0})),
    int64_t{0},
    int64_t{31}
  );
  return xa_asm(
    xa_aead_vzeroall(a7),
    mov_rr(int64_t{0}, int64_t{8}),
    xor_rr(int64_t{11}, int64_t{11}),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{1}, int64_t{1}),
    xor_rr(int64_t{6}, int64_t{6}),
    xor_rr(int64_t{7}, int64_t{7}),
    add_ri(int64_t{4}, int64_t{2272}),
    pop(int64_t{14}),
    pop(int64_t{5}),
    pop(int64_t{3}),
    ret()
  );
}

/// Emit the fused ChaCha20-Poly1305 leaf `rt_aead_chacha20_avx2(rdi = ctx) -> rax = 1 ok / 0 tag mismatch`.
// local
[[nodiscard]] AlVal xa_rt_aead_chacha20_onto(auto acc) {
  const auto a0 = xa_simd_cc8_mid(xa_aead_cc8_setup(acc));
  return xa_simd_cc8_dec(xa_simd_cc8_vg(xa_aead_cc8_small(xa_aead_cc8_final(xa_aead_cc8_tail(xa_aead_cc8_bulk(xa_aead_cc8_bulk(a0, ".Lcz", true), ".Lcc", nullptr))))));
}

/// Emit BMI2 `rorx dst, src, imm8` (64-bit rotate right without flags).
// local
[[nodiscard]] AlVal xa_aead_rorx(auto acc, auto dst, auto src, auto imm) {
  return xa_aead_emit_bytes(
    acc,
    al_list(
      int64_t{196},
      (((dst >= int64_t{8}) ? int64_t{0} : int64_t{128}) + int64_t{64} + ((src >= int64_t{8}) ? int64_t{0} : int64_t{32}) + int64_t{3}),
      int64_t{251},
      int64_t{240},
      xa_md_modrm(dst, src),
      imm
    )
  );
}

/// Emit BMI1 `andn dst, a, b` (dst = ~a & b).
// local
[[nodiscard]] AlVal xa_aead_andn(auto acc, auto dst, auto a, auto b) {
  return xa_aead_emit_bytes(
    acc,
    al_list(
      int64_t{196},
      (((dst >= int64_t{8}) ? int64_t{0} : int64_t{128}) + int64_t{64} + ((b >= int64_t{8}) ? int64_t{0} : int64_t{32}) + int64_t{2}),
      (int64_t{128} + ((int64_t{15} - a) * int64_t{8})),
      int64_t{242},
      xa_md_modrm(dst, b)
    )
  );
}

/// Emit VEX.128 `vpsrlq` (`ext` 2) or `vpsllq` (`ext` 6) `xmm_dst, xmm_src, imm8`.
// local
[[nodiscard]] AlVal xa_aead_xshq(auto acc, auto ext, auto dst, auto src, auto imm) {
  return xa_aead_vx(acc, int64_t{0}, int64_t{1}, int64_t{1}, dst, int64_t{115}, ext, src, imm);
}

/// Emit VEX.128 `vpaddq xmm_dst, xmm_a, xmm_b`.
// local
[[nodiscard]] AlVal xa_aead_xpaddq(auto acc, auto dst, auto a, auto b) {
  return xa_aead_vx(
    acc,
    int64_t{0},
    int64_t{1},
    int64_t{1},
    a,
    int64_t{212},
    dst,
    b,
    int64_t{-1}
  );
}

/// Emit `t ^= rotr(x, r)` on both 64-bit lanes of xmm `x` (temporary `u`).
// local
[[nodiscard]] AlVal xa_aead_xrotr_acc(auto acc, auto t, auto u, auto x, auto r) {
  return xa_aead_xvpxor(
    xa_aead_xvpxor(
      xa_aead_xshq(
        xa_aead_xshq(acc, int64_t{2}, u, x, r),
        int64_t{6},
        int64_t{12},
        x,
        (int64_t{64} - r)
      ),
      t,
      t,
      u
    ),
    t,
    t,
    int64_t{12}
  );
}

/// Emit `t = rotr(x, r1) ^ rotr(x, r2) ^ (x >> s)` on both lanes of xmm `x` (temporaries `u`, xmm12): s0 or s1.
// local
[[nodiscard]] AlVal xa_aead_xsigma(auto acc, auto t, auto u, auto x, auto r1, auto r2, auto s) {
  return xa_aead_xrotr_acc(
    xa_aead_xrotr_acc(xa_aead_xshq(acc, int64_t{2}, t, x, s), t, u, x, r1),
    t,
    u,
    x,
    r2
  );
}

/// Emit schedule step `s` (0..31) for words 2s + 16 and 2s + 17 into the ring register xmm(s mod 8), then store
/// W + K for them at [rsp + 128 + 16 s] (K from its frame copy at [rsp + 704]).
// local
[[nodiscard]] AlVal xa_aead_sha512_xsched(auto acc, auto s) {
  const auto j = al_mod(s, int64_t{8});
  const auto x0 = j;
  const auto x1 = al_mod((j + int64_t{1}), int64_t{8});
  const auto x4 = al_mod((j + int64_t{4}), int64_t{8});
  const auto x5 = al_mod((j + int64_t{5}), int64_t{8});
  const auto x7 = al_mod((j + int64_t{7}), int64_t{8});
  const auto a0 = xa_aead_vx(
    xa_aead_vx(
      acc,
      int64_t{0},
      int64_t{1},
      int64_t{3},
      x1,
      int64_t{15},
      int64_t{8},
      x0,
      int64_t{8}
    ),
    int64_t{0},
    int64_t{1},
    int64_t{3},
    x5,
    int64_t{15},
    int64_t{9},
    x4,
    int64_t{8}
  );
  const auto a1 = xa_aead_xsigma(
    xa_aead_xsigma(
      a0,
      int64_t{10},
      int64_t{11},
      int64_t{8},
      int64_t{1},
      int64_t{8},
      int64_t{7}
    ),
    int64_t{8},
    int64_t{11},
    x7,
    int64_t{19},
    int64_t{61},
    int64_t{6}
  );
  const auto a2 = xa_aead_xpaddq(
    xa_aead_xpaddq(xa_aead_xpaddq(a1, x0, x0, int64_t{10}), x0, x0, int64_t{9}),
    x0,
    x0,
    int64_t{8}
  );
  return xa_aead_vxm(
    xa_aead_vxm(
      a2,
      int64_t{0},
      int64_t{1},
      int64_t{1},
      x0,
      int64_t{212},
      int64_t{9},
      int64_t{4},
      (int64_t{832} + (int64_t{16} * s)),
      int64_t{-1}
    ),
    int64_t{0},
    int64_t{2},
    int64_t{1},
    int64_t{0},
    int64_t{127},
    int64_t{9},
    int64_t{4},
    (int64_t{128} + (int64_t{16} * s)),
    int64_t{-1}
  );
}

/// Emit the 16 big-endian message words of the block at rsi into xmm0..xmm7 and W + K into [rsp + 0..127].
// local
[[nodiscard]] AlVal xa_aead_sha512_xload(auto acc, auto i) {
  if (i > int64_t{7}) {
    return acc;
  } else {
    const auto a0 = xa_aead_vxm(
      xa_aead_vxm(
        acc,
        int64_t{0},
        int64_t{2},
        int64_t{1},
        int64_t{0},
        int64_t{111},
        i,
        int64_t{6},
        (int64_t{16} * i),
        int64_t{-1}
      ),
      int64_t{0},
      int64_t{1},
      int64_t{2},
      i,
      int64_t{0},
      i,
      int64_t{4},
      int64_t{640},
      int64_t{-1}
    );
    const auto a1 = xa_aead_vxm(
      xa_aead_vxm(
        a0,
        int64_t{0},
        int64_t{1},
        int64_t{1},
        i,
        int64_t{212},
        int64_t{9},
        int64_t{4},
        (int64_t{704} + (int64_t{16} * i)),
        int64_t{-1}
      ),
      int64_t{0},
      int64_t{2},
      int64_t{1},
      int64_t{0},
      int64_t{127},
      int64_t{9},
      int64_t{4},
      (int64_t{16} * i),
      int64_t{-1}
    );
    return xa_aead_sha512_xload(a1, (i + int64_t{1}));
  }
}

/// Emit round `t` on state registers `sv` = (a b c d e f g h); `bc` holds b ^ c and receives a ^ b for the next round
/// in `ab` (the two alternate), temporaries r10, r11.
// local
[[nodiscard]] AlVal xa_aead_sha512_round(auto acc, auto t, auto sv, auto bc, auto ab) {
  const auto a = al_nth(int64_t{0}, sv);
  const auto b = al_nth(int64_t{1}, sv);
  const auto c = al_nth(int64_t{2}, sv);
  const auto d = al_nth(int64_t{3}, sv);
  const auto e = al_nth(int64_t{4}, sv);
  const auto f = al_nth(int64_t{5}, sv);
  const auto g = al_nth(int64_t{6}, sv);
  const auto h = al_nth(int64_t{7}, sv);
  const auto a0 = xa_aead_addq_m(
    xa_aead_rorx(
      xa_aead_rorx(acc, int64_t{10}, e, int64_t{14}),
      int64_t{11},
      e,
      int64_t{18}
    ),
    h,
    int64_t{4},
    (int64_t{8} * t)
  );
  const auto a1 = xa_aead_andn(
    xa_asm(
      xa_aead_rorx(xa_asm(a0, xor_rr(int64_t{10}, int64_t{11})), int64_t{11}, e, int64_t{41}),
      xor_rr(int64_t{10}, int64_t{11})
    ),
    int64_t{11},
    e,
    g
  );
  const auto a2 = xa_asm(
    a1,
    add_rr(int64_t{10}, int64_t{11}),
    mov_rr(int64_t{11}, e),
    and_rr(int64_t{11}, f),
    add_rr(int64_t{10}, int64_t{11}),
    add_rr(h, int64_t{10}),
    add_rr(d, h)
  );
  const auto a3 = xa_asm(
    xa_aead_rorx(
      xa_asm(
        xa_aead_rorx(xa_aead_rorx(a2, int64_t{10}, a, int64_t{28}), int64_t{11}, a, int64_t{34}),
        xor_rr(int64_t{10}, int64_t{11})
      ),
      int64_t{11},
      a,
      int64_t{39}
    ),
    xor_rr(int64_t{10}, int64_t{11})
  );
  return xa_asm(
    a3,
    add_rr(h, int64_t{10}),
    mov_rr(ab, a),
    xor_rr(ab, b),
    and_rr(bc, ab),
    xor_rr(bc, b),
    add_rr(h, bc)
  );
}

/// Move items alternately from the forward lists `r` (2 at a time) and `v` (1 at a time) onto the reverse
/// accumulator until both are empty.
// local
[[nodiscard]] AlVal xa_aead_interleave(auto acc, auto r, auto v) {
  if (al_is_null(r) && al_is_null(v)) {
    return acc;
  } else {
    const auto pr = xa_aead_push_n(acc, r, int64_t{2});
    const auto pv = xa_aead_push_n(al_head(pr), v, int64_t{1});
    return xa_aead_interleave(al_head(pv), al_tail(pr), al_tail(pv));
  }
}

/// State register names after one round: (h a b c d e f g).
[[nodiscard]] AlVal xa_aead_sha512_rot(auto sv) {
  return al_list(
    al_nth(int64_t{7}, sv),
    al_nth(int64_t{0}, sv),
    al_nth(int64_t{1}, sv),
    al_nth(int64_t{2}, sv),
    al_nth(int64_t{3}, sv),
    al_nth(int64_t{4}, sv),
    al_nth(int64_t{5}, sv),
    al_nth(int64_t{6}, sv)
  );
}

/// Emit rounds t..79 two at a time; while t < 64 each pair is interleaved with schedule step t / 2.
// local
[[nodiscard]] AlVal xa_aead_sha512_rounds(auto acc, auto t, auto sv, auto bc, auto ab) {
  if (t > int64_t{79}) {
    return acc;
  } else {
    const auto r = al_reverse(xa_aead_sha512_round(
      xa_aead_sha512_round(nullptr, t, sv, bc, ab),
      (t + int64_t{1}),
      xa_aead_sha512_rot(sv),
      ab,
      bc
    ));
    const auto v = al_if((t < int64_t{64}), [&]() { return al_reverse(xa_aead_sha512_xsched(nullptr, al_div(t, int64_t{2}))); }, [&]() { return nullptr; });
    return xa_aead_sha512_rounds(
      xa_aead_interleave(acc, r, v),
      (t + int64_t{2}),
      xa_aead_sha512_rot(xa_aead_sha512_rot(sv)),
      bc,
      ab
    );
  }
}

/// Emit `[r14 + 8 i] += reg` for the state registers `regs` from word i (r14 = st).
// local
[[nodiscard]] AlVal xa_aead_sha512_addback(auto acc, auto regs, auto i) {
  if (al_is_null(regs)) {
    return acc;
  } else {
    return xa_aead_sha512_addback(
      xa_aead_gm(acc, sexp(int64_t{1}), al_head(regs), int64_t{14}, (int64_t{8} * i), nullptr),
      al_tail(regs),
      (i + int64_t{1})
    );
  }
}

/// Emit `reg = [r14 + 8 i]` for the state registers `regs` from word i.
// local
[[nodiscard]] AlVal xa_aead_sha512_loadst(auto acc, auto regs, auto i) {
  if (al_is_null(regs)) {
    return acc;
  } else {
    return xa_aead_sha512_loadst(
      xa_aead_ldq(acc, al_head(regs), int64_t{14}, (int64_t{8} * i)),
      al_tail(regs),
      (i + int64_t{1})
    );
  }
}

/// Copy the 640-byte K table at rcx into [rsp + 704..1343] (16 bytes at a time through xmm8), so the interleaved
/// schedule addresses it from rsp while every other GPR holds round state.
// local
[[nodiscard]] AlVal xa_aead_sha512_kcopy(auto acc, auto i) {
  if (i > int64_t{39}) {
    return acc;
  } else {
    return xa_aead_sha512_kcopy(
      xa_asm(
        acc,
        movdqu_xm(int64_t{8}, int64_t{1}, (int64_t{16} * i)),
        movdqu_mx(int64_t{4}, (int64_t{704} + (int64_t{16} * i)), int64_t{8})
      ),
      (i + int64_t{1})
    );
  }
}

/// Zero the 1344-byte SHA-512 frame (W + K, mask, saved pointers and K copy; xmm1 = 0) and then xmm0..xmm15.
// local
[[nodiscard]] AlVal xa_aead_sha512_wipe(auto acc) {
  return xa_aead_zero_xmms(xa_aead_wipe16(acc, int64_t{0}, int64_t{84}), int64_t{0});
}

/// Emit `rt_sha512_blocks_hw` (state a..h in rax, rbx, rcx, rdx, rsi, rdi, r8, r9; after 80 rounds the names have
/// rotated back to the start, since 80 is a multiple of 8). The frame and every xmm register are zeroed before return.
// local
[[nodiscard]] AlVal xa_rt_sha512_blocks_onto(auto acc) {
  const auto sv = sexp(
    int64_t{0},
    int64_t{3},
    int64_t{1},
    int64_t{2},
    int64_t{6},
    int64_t{7},
    int64_t{8},
    int64_t{9}
  );
  const auto a0 = xa_aead_sha512_kcopy(
    xa_asm(
      acc,
      label("rt_sha512_blocks_hw"),
      push(int64_t{3}),
      push(int64_t{5}),
      push(int64_t{14}),
      sub_ri(int64_t{4}, int64_t{1344})
    ),
    int64_t{0}
  );
  const auto a1 = xa_aead_stq(
    xa_aead_stq(
      xa_aead_stq(
        xa_aead_stq(a0, int64_t{4}, int64_t{656}, int64_t{7}),
        int64_t{4},
        int64_t{664},
        int64_t{6}
      ),
      int64_t{4},
      int64_t{672},
      int64_t{2}
    ),
    int64_t{4},
    int64_t{680},
    int64_t{1}
  );
  const auto a2 = xa_aead_store_u32s(
    a1,
    int64_t{0},
    int64_t{640},
    sexp(int64_t{67438087}, int64_t{66051}, int64_t{202182159}, int64_t{134810123})
  );
  const auto a3 = xa_asm(a2, label(".Lsha512_blk"), mov_rm(int64_t{6}, int64_t{4}, int64_t{664}));
  const auto a4 = xa_aead_sha512_loadst(
    xa_asm(
      xa_aead_sha512_xload(a3, int64_t{0}),
      mov_rm(int64_t{14}, int64_t{4}, int64_t{656})
    ),
    sv,
    int64_t{0}
  );
  const auto a5 = xa_aead_sha512_rounds(
    xa_asm(a4, mov_rr(int64_t{5}, int64_t{3}), xor_rr(int64_t{5}, int64_t{1})),
    int64_t{0},
    sv,
    int64_t{5},
    int64_t{14}
  );
  const auto a6 = xa_aead_sha512_addback(
    xa_asm(a5, mov_rm(int64_t{14}, int64_t{4}, int64_t{656})),
    sv,
    int64_t{0}
  );
  return xa_asm(
    a6,
    mov_rm(int64_t{0}, int64_t{4}, int64_t{664}),
    add_ri(int64_t{0}, int64_t{128}),
    mov_mr(int64_t{4}, int64_t{664}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{672}),
    sub_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{672}, int64_t{0}),
    jcc("ne", ".Lsha512_blk"),
    pxor_xx(int64_t{1}, int64_t{1}),
    xa_aead_sha512_wipe,
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{11}, int64_t{11}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{7}, int64_t{7}),
    xor_rr(int64_t{6}, int64_t{6}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{1}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{1}),
    add_ri(int64_t{4}, int64_t{1344}),
    pop(int64_t{14}),
    pop(int64_t{5}),
    pop(int64_t{3}),
    ret()
  );
}

/// Emit `rt_sha512_hw_probe(rdi) -> rax`: 3 when AVX is usable, CPUID.7.0:EBX has BMI1 (bit 3) and BMI2 (bit 8) and
/// the environment has no `ALIEN_NO_HW_SHA=1`, else 1 (portable).
// local
[[nodiscard]] AlVal xa_rt_sha512_probe_onto(auto acc) {
  return xa_asm(
    acc,
    label("rt_sha512_hw_probe"),
    xor_rr(int64_t{11}, int64_t{11}),
    mov_rrip(int64_t{8}, "rt_cli_envp"),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", ".Lshap_cpuid"),
    sub_ri(int64_t{4}, int64_t{24}),
    mov_ri(int64_t{0}, int64_t{1162431553}),
    mov_mr32(int64_t{4}, int64_t{0}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1330536270}),
    mov_mr32(int64_t{4}, int64_t{4}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1599555679}),
    mov_mr32(int64_t{4}, int64_t{8}, int64_t{0}),
    mov_ri(int64_t{0}, int64_t{1027688531}),
    mov_mr32(int64_t{4}, int64_t{12}, int64_t{0}),
    label(".Lshap_env_lp"),
    mov_rm(int64_t{9}, int64_t{8}, int64_t{0}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", ".Lshap_env_none"),
    add_ri(int64_t{8}, int64_t{8}),
    mov_rr(int64_t{10}, int64_t{4}),
    mov_ri(int64_t{11}, int64_t{16}),
    label(".Lshap_env_cmp"),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", ".Lshap_env_hit"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    movzx_rm8(int64_t{2}, int64_t{10}, int64_t{0}),
    cmp_rr(int64_t{0}, int64_t{2}),
    jcc("ne", ".Lshap_env_lp"),
    add_ri(int64_t{9}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    sub_ri(int64_t{11}, int64_t{1}),
    jmp(".Lshap_env_cmp"),
    label(".Lshap_env_hit"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{49}),
    jcc("ne", ".Lshap_env_chk2"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lshap_env_lp"),
    add_ri(int64_t{4}, int64_t{24}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret(),
    label(".Lshap_env_chk2"),
    cmp_ri(int64_t{0}, int64_t{50}),
    jcc("ne", ".Lshap_env_lp"),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Lshap_env_lp"),
    mov_ri(int64_t{11}, int64_t{1}),
    jmp(".Lshap_env_done"),
    label(".Lshap_env_none"),
    xor_rr(int64_t{11}, int64_t{11}),
    label(".Lshap_env_done"),
    add_ri(int64_t{4}, int64_t{24}),
    label(".Lshap_cpuid"),
    push(int64_t{3}),
    mov_ri(int64_t{8}, int64_t{1}),
    mov_ri(int64_t{0}, int64_t{1}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    and_ri(int64_t{1}, int64_t{402653184}),
    cmp_ri(int64_t{1}, int64_t{402653184}),
    jcc("ne", ".Lshap_done"),
    xor_rr(int64_t{1}, int64_t{1}),
    xgetbv(),
    mov_rr(int64_t{10}, int64_t{0}),
    and_ri(int64_t{0}, int64_t{6}),
    cmp_ri(int64_t{0}, int64_t{6}),
    jcc("ne", ".Lshap_done"),
    xor_rr(int64_t{0}, int64_t{0}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    cmp_ri(int64_t{0}, int64_t{7}),
    jcc("b", ".Lshap_done"),
    mov_ri(int64_t{0}, int64_t{7}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    mov_rr(int64_t{9}, int64_t{3}),
    and_ri(int64_t{3}, int64_t{264}),
    cmp_ri(int64_t{3}, int64_t{264}),
    jcc("ne", ".Lshap_done"),
    mov_ri(int64_t{8}, int64_t{3}),
    test_rr(int64_t{11}, int64_t{11}),
    jcc("ne", ".Lshap_done"),
    and_ri(int64_t{10}, int64_t{230}),
    cmp_ri(int64_t{10}, int64_t{230}),
    jcc("ne", ".Lshap_done"),
    mov_ri(int64_t{0}, int64_t{3221291040LL}),
    and_rr(int64_t{9}, int64_t{0}),
    cmp_rr(int64_t{9}, int64_t{0}),
    jcc("ne", ".Lshap_done"),
    mov_ri(int64_t{8}, int64_t{7}),
    label(".Lshap_done"),
    pop(int64_t{3}),
    mov_rr(int64_t{0}, int64_t{8}),
    ret()
  );
}

/// Emit a VEX.256.66 register-form instruction `opc` in map mm (1 = 0F, 2 = 0F38, 3 = 0F3A): dst <- src1 op src2.
// local
[[nodiscard]] AlVal xa_pq_v3(auto acc, auto mm, auto opc, auto dst, auto src1, auto src2, auto imm) {
  return xa_aead_vx(acc, int64_t{1}, int64_t{1}, mm, src1, opc, dst, src2, imm);
}

/// Emit a VEX.256.66.0F shift-by-immediate (opc 0x72 dword / 0x73 qword, ModRM.reg = ext) of src into dst.
// local
[[nodiscard]] AlVal xa_pq_vsh(auto acc, auto opc, auto ext, auto dst, auto src, auto imm) {
  return xa_aead_vx(acc, int64_t{1}, int64_t{1}, int64_t{1}, dst, opc, ext, src, imm);
}

/// Broadcast the 32-bit constant k into every dword of ymm y through eax (`vmovd` + `vpbroadcastd`).
// local
[[nodiscard]] AlVal xa_pq_bcast(auto acc, auto y, auto k) {
  return xa_aead_vx(
    xa_aead_vx(
      xa_asm(acc, mov_ri(int64_t{0}, k)),
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{110},
      y,
      int64_t{0},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{88},
    y,
    y,
    int64_t{-1}
  );
}

/// Keccak rho rotation offset of lane i = x + 5y.
[[nodiscard]] AlVal xa_pq_kk_rho(auto i) {
  return al_nth(i, sexp(
    int64_t{0},
    int64_t{1},
    int64_t{62},
    int64_t{28},
    int64_t{27},
    int64_t{36},
    int64_t{44},
    int64_t{6},
    int64_t{55},
    int64_t{20},
    int64_t{3},
    int64_t{10},
    int64_t{43},
    int64_t{25},
    int64_t{39},
    int64_t{41},
    int64_t{45},
    int64_t{15},
    int64_t{21},
    int64_t{8},
    int64_t{18},
    int64_t{2},
    int64_t{61},
    int64_t{56},
    int64_t{14}
  ));
}

/// Theta column parities C[x] into ymm x (x..4) from the state at base register s.
// local
[[nodiscard]] AlVal xa_pq_kk_cols(auto acc, auto s, auto x) {
  if (x > int64_t{4}) {
    return acc;
  } else {
    return xa_pq_kk_cols(
      xa_aead_ypxor_m(
        xa_aead_ypxor_m(
          xa_aead_ypxor_m(
            xa_aead_ypxor_m(
              xa_aead_yld(acc, x, s, (int64_t{32} * x)),
              x,
              x,
              s,
              (int64_t{32} * (x + int64_t{5}))
            ),
            x,
            x,
            s,
            (int64_t{32} * (x + int64_t{10}))
          ),
          x,
          x,
          s,
          (int64_t{32} * (x + int64_t{15}))
        ),
        x,
        x,
        s,
        (int64_t{32} * (x + int64_t{20}))
      ),
      s,
      (x + int64_t{1})
    );
  }
}

/// Theta D[x] = C[x - 1] ^ rotl(C[x + 1], 1) into ymm(5 + x) for x..4 (ymm10, ymm11 scratch).
// local
[[nodiscard]] AlVal xa_pq_kk_ds(auto acc, auto x) {
  if (x > int64_t{4}) {
    return acc;
  } else {
    const auto c1 = al_mod((x + int64_t{1}), int64_t{5});
    const auto c4 = al_mod((x + int64_t{4}), int64_t{5});
    return xa_pq_kk_ds(
      xa_pq_v3(
        xa_pq_v3(
          xa_pq_v3(
            xa_pq_vsh(acc, int64_t{115}, int64_t{2}, int64_t{10}, c1, int64_t{63}),
            int64_t{1},
            int64_t{212},
            int64_t{11},
            c1,
            c1,
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{235},
          int64_t{10},
          int64_t{10},
          int64_t{11},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{239},
        (int64_t{5} + x),
        int64_t{10},
        c4,
        int64_t{-1}
      ),
      (x + int64_t{1})
    );
  }
}

/// B[xo] into ymm xo for output row yo: source lane i = x + 5 xo with x = (3 yo + xo) mod 5 (the pi inverse),
/// theta-applied from memory and rotated by rho[i] (ymm10 scratch).
// local
[[nodiscard]] AlVal xa_pq_kk_bload(auto acc, auto s, auto yo, auto xo) {
  const auto xs = al_mod(((int64_t{3} * yo) + xo), int64_t{5});
  const auto i = (xs + (int64_t{5} * xo));
  const auto r = xa_pq_kk_rho(i);
  const auto a1 = xa_aead_ypxor_m(acc, xo, (int64_t{5} + xs), s, (int64_t{32} * i));
  if (r == int64_t{0}) {
    return a1;
  } else {
    return xa_pq_v3(
      xa_pq_vsh(
        xa_pq_vsh(a1, int64_t{115}, int64_t{6}, int64_t{10}, xo, r),
        int64_t{115},
        int64_t{2},
        xo,
        xo,
        (int64_t{64} - r)
      ),
      int64_t{1},
      int64_t{235},
      xo,
      xo,
      int64_t{10},
      int64_t{-1}
    );
  }
}

/// Load B[xo..4] of output row yo.
// local
[[nodiscard]] AlVal xa_pq_kk_bloads(auto acc, auto s, auto yo, auto xo) {
  if (xo > int64_t{4}) {
    return acc;
  } else {
    return xa_pq_kk_bloads(xa_pq_kk_bload(acc, s, yo, xo), s, yo, (xo + int64_t{1}));
  }
}

/// Chi outputs B[x] ^ (~B[x + 1] & B[x + 2]) of row yo for x = xo..4 to base register d, iota (ymm12) on lane 0.
// local
[[nodiscard]] AlVal xa_pq_kk_chi(auto acc, auto d, auto yo, auto xo) {
  if (xo > int64_t{4}) {
    return acc;
  } else {
    const auto a1 = xa_pq_v3(
      xa_pq_v3(
        acc,
        int64_t{1},
        int64_t{223},
        int64_t{10},
        al_mod((xo + int64_t{1}), int64_t{5}),
        al_mod((xo + int64_t{2}), int64_t{5}),
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{239},
      int64_t{10},
      int64_t{10},
      xo,
      int64_t{-1}
    );
    const auto a2 = [&]() -> AlVal {
      if ((yo == int64_t{0}) && (xo == int64_t{0})) {
        return xa_pq_v3(
          a1,
          int64_t{1},
          int64_t{239},
          int64_t{10},
          int64_t{10},
          int64_t{12},
          int64_t{-1}
        );
      } else {
        return a1;
      }
    }();
    return xa_pq_kk_chi(
      xa_aead_yst(a2, d, (int64_t{32} * (xo + (int64_t{5} * yo))), int64_t{10}),
      d,
      yo,
      (xo + int64_t{1})
    );
  }
}

/// Rho, pi, chi and iota for output rows yo..4.
// local
[[nodiscard]] AlVal xa_pq_kk_rows(auto acc, auto s, auto d, auto yo) {
  if (yo > int64_t{4}) {
    return acc;
  } else {
    return xa_pq_kk_rows(
      xa_pq_kk_chi(xa_pq_kk_bloads(acc, s, yo, int64_t{0}), d, yo, int64_t{0}),
      s,
      d,
      (yo + int64_t{1})
    );
  }
}

/// One Keccak-f[1600] round on all four states, from base register s to base register d; rsi advances one constant.
// local
[[nodiscard]] AlVal xa_pq_kk_round(auto acc, auto s, auto d) {
  const auto a1 = xa_pq_kk_ds(xa_pq_kk_cols(acc, s, int64_t{0}), int64_t{0});
  return xa_pq_kk_rows(
    xa_asm(
      xa_aead_vxm(
        a1,
        int64_t{1},
        int64_t{1},
        int64_t{2},
        int64_t{0},
        int64_t{89},
        int64_t{12},
        int64_t{6},
        int64_t{0},
        int64_t{-1}
      ),
      add_ri(int64_t{6}, int64_t{8})
    ),
    s,
    d,
    int64_t{0}
  );
}

/// Emit `rt_keccak4x_hw`: 12 iterations of two rounds (rdi -> frame -> rdi), then wipe the frame and every ymm.
// local
[[nodiscard]] AlVal xa_rt_keccak4x_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_keccak4x_hw"),
    sub_ri(int64_t{4}, int64_t{800}),
    mov_ri(int64_t{1}, int64_t{12}),
    label(".Lk4_loop")
  );
  const auto a1 = xa_pq_kk_round(xa_pq_kk_round(a0, int64_t{7}, int64_t{4}), int64_t{4}, int64_t{7});
  const auto a2 = xa_asm(a1, sub_ri(int64_t{1}, int64_t{1}), jcc("ne", ".Lk4_loop"));
  const auto a3 = xa_aead_wipe_frame(
    xa_pq_v3(a2, int64_t{1}, int64_t{239}, int64_t{0}, int64_t{0}, int64_t{0}, int64_t{-1}),
    int64_t{0},
    int64_t{25}
  );
  return xa_asm(
    xa_aead_vzeroall(a3),
    add_ri(int64_t{4}, int64_t{800}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

/// Scalar Keccak register of lane column x: B / C lanes in rax, rbx, rcx, rdx, rbp; D lanes in r8..r12.
// local
[[nodiscard]] AlVal xa_pq_sk_b(auto x) {
  return al_nth(x, sexp(int64_t{0}, int64_t{3}, int64_t{1}, int64_t{2}, int64_t{5}));
}

/// Theta column parities C[x..4] into the B registers from the state at base register s.
// local
[[nodiscard]] AlVal xa_pq_sk_cols(auto acc, auto s, auto x) {
  if (x > int64_t{4}) {
    return acc;
  } else {
    const auto c = xa_pq_sk_b(x);
    return xa_pq_sk_cols(
      xa_aead_xorq_m(
        xa_aead_xorq_m(
          xa_aead_xorq_m(
            xa_aead_xorq_m(
              xa_aead_ldq(acc, c, s, (int64_t{8} * x)),
              c,
              s,
              (int64_t{8} * (x + int64_t{5}))
            ),
            c,
            s,
            (int64_t{8} * (x + int64_t{10}))
          ),
          c,
          s,
          (int64_t{8} * (x + int64_t{15}))
        ),
        c,
        s,
        (int64_t{8} * (x + int64_t{20}))
      ),
      s,
      (x + int64_t{1})
    );
  }
}

/// Theta D[x] = C[x - 1] ^ rotl(C[x + 1], 1) into r(8 + x) for x..4.
// local
[[nodiscard]] AlVal xa_pq_sk_ds(auto acc, auto x) {
  if (x > int64_t{4}) {
    return acc;
  } else {
    const auto d = (int64_t{8} + x);
    return xa_pq_sk_ds(
      xa_asm(
        acc,
        mov_rr(d, xa_pq_sk_b(al_mod((x + int64_t{1}), int64_t{5}))),
        ror_ri64(d, int64_t{63}),
        xor_rr(d, xa_pq_sk_b(al_mod((x + int64_t{4}), int64_t{5})))
      ),
      (x + int64_t{1})
    );
  }
}

/// B[xo..4] of output row yo into the B registers: the pi-inverse source lane, theta-applied and rho-rotated.
// local
[[nodiscard]] AlVal xa_pq_sk_bloads(auto acc, auto s, auto yo, auto xo) {
  if (xo > int64_t{4}) {
    return acc;
  } else {
    const auto xs = al_mod(((int64_t{3} * yo) + xo), int64_t{5});
    const auto i = (xs + (int64_t{5} * xo));
    const auto r = xa_pq_kk_rho(i);
    const auto b = xa_pq_sk_b(xo);
    const auto a1 = xa_asm(xa_aead_ldq(acc, b, s, (int64_t{8} * i)), xor_rr(b, (int64_t{8} + xs)));
    return xa_pq_sk_bloads(
      al_if((r == int64_t{0}), [&]() { return a1; }, [&]() { return xa_asm(a1, ror_ri64(b, (int64_t{64} - r))); }),
      s,
      yo,
      (xo + int64_t{1})
    );
  }
}

/// Chi outputs of row yo for x = xo..4 to base register d through r13, iota from [rsi] on lane 0.
// local
[[nodiscard]] AlVal xa_pq_sk_chi(auto acc, auto d, auto yo, auto xo) {
  if (xo > int64_t{4}) {
    return acc;
  } else {
    const auto a1 = xa_asm(
      acc,
      mov_rr(int64_t{13}, xa_pq_sk_b(al_mod((xo + int64_t{1}), int64_t{5}))),
      not_r(int64_t{13}),
      and_rr(int64_t{13}, xa_pq_sk_b(al_mod((xo + int64_t{2}), int64_t{5}))),
      xor_rr(int64_t{13}, xa_pq_sk_b(xo))
    );
    const auto a2 = al_if(((yo == int64_t{0}) && (xo == int64_t{0})), [&]() { return xa_aead_xorq_m(a1, int64_t{13}, int64_t{6}, int64_t{0}); }, [&]() { return a1; });
    return xa_pq_sk_chi(
      xa_aead_stq(a2, d, (int64_t{8} * (xo + (int64_t{5} * yo))), int64_t{13}),
      d,
      yo,
      (xo + int64_t{1})
    );
  }
}

/// Rho, pi, chi and iota for output rows yo..4.
// local
[[nodiscard]] AlVal xa_pq_sk_rows(auto acc, auto s, auto d, auto yo) {
  if (yo > int64_t{4}) {
    return acc;
  } else {
    return xa_pq_sk_rows(
      xa_pq_sk_chi(xa_pq_sk_bloads(acc, s, yo, int64_t{0}), d, yo, int64_t{0}),
      s,
      d,
      (yo + int64_t{1})
    );
  }
}

/// One scalar Keccak-f[1600] round from base register s to base register d; rsi advances one constant.
// local
[[nodiscard]] AlVal xa_pq_sk_round(auto acc, auto s, auto d) {
  return xa_asm(
    xa_pq_sk_rows(
      xa_pq_sk_ds(xa_pq_sk_cols(acc, s, int64_t{0}), int64_t{0}),
      s,
      d,
      int64_t{0}
    ),
    add_ri(int64_t{6}, int64_t{8})
  );
}

/// Store rax (zero) over the 25 frame lanes i..24.
// local
[[nodiscard]] AlVal xa_pq_sk_wipe(auto acc, auto i) {
  if (i > int64_t{24}) {
    return acc;
  } else {
    return xa_pq_sk_wipe(
      xa_aead_stq(acc, int64_t{4}, (int64_t{8} * i), int64_t{0}),
      (i + int64_t{1})
    );
  }
}

/// Emit `rt_keccak1x_hw(rdi = 25-lane state, rsi = iota table) -> rax = 1`: scalar Keccak-f[1600] in 12 iterations of
/// two rounds (rdi -> 200-byte frame -> rdi); the frame and every scratch register are cleared before return.
// local
[[nodiscard]] AlVal xa_rt_keccak1x_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_keccak1x_hw"),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{200}),
    mov_ri(int64_t{15}, int64_t{12}),
    label(".Lk1_loop")
  );
  const auto a1 = xa_pq_sk_round(xa_pq_sk_round(a0, int64_t{7}, int64_t{4}), int64_t{4}, int64_t{7});
  const auto a2 = xa_pq_sk_wipe(
    xa_asm(
      a1,
      sub_ri(int64_t{15}, int64_t{1}),
      jcc("ne", ".Lk1_loop"),
      xor_rr(int64_t{0}, int64_t{0})
    ),
    int64_t{0}
  );
  return xa_asm(
    a2,
    xor_rr(int64_t{1}, int64_t{1}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{11}, int64_t{11}),
    add_ri(int64_t{4}, int64_t{200}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{5}),
    pop(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

/// ML-DSA Montgomery reduction of the 64-bit products in ymm r: low dword of r = (x - t q) >> 32 (scratch t).
// local
[[nodiscard]] AlVal xa_pq_dmont(auto acc, auto r, auto t) {
  return xa_pq_vsh(
    xa_pq_v3(
      xa_pq_v3(
        xa_pq_v3(acc, int64_t{2}, int64_t{40}, t, r, int64_t{14}, int64_t{-1}),
        int64_t{2},
        int64_t{40},
        t,
        t,
        int64_t{15},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{251},
      r,
      r,
      t,
      int64_t{-1}
    ),
    int64_t{115},
    int64_t{2},
    r,
    r,
    int64_t{32}
  );
}

/// ML-DSA reduce32 of the dwords of ymm r: r - ((r + 2^22) >> 23) q (scratch t).
// local
[[nodiscard]] AlVal xa_pq_dred(auto acc, auto r, auto t) {
  return xa_pq_v3(
    xa_pq_v3(
      xa_pq_vsh(
        xa_pq_v3(acc, int64_t{1}, int64_t{254}, t, r, int64_t{13}, int64_t{-1}),
        int64_t{114},
        int64_t{4},
        t,
        t,
        int64_t{23}
      ),
      int64_t{2},
      int64_t{64},
      t,
      t,
      int64_t{15},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{250},
    r,
    r,
    t,
    int64_t{-1}
  );
}

/// ML-KEM Montgomery reduction of the dword products in ymm r: (x - sext16(x q^-1) q) >> 16 (scratch t).
// local
[[nodiscard]] AlVal xa_pq_kmont(auto acc, auto r, auto t) {
  return xa_pq_vsh(
    xa_pq_v3(
      xa_pq_v3(
        xa_pq_vsh(
          xa_pq_vsh(
            xa_pq_v3(acc, int64_t{2}, int64_t{64}, t, r, int64_t{14}, int64_t{-1}),
            int64_t{114},
            int64_t{6},
            t,
            t,
            int64_t{16}
          ),
          int64_t{114},
          int64_t{4},
          t,
          t,
          int64_t{16}
        ),
        int64_t{2},
        int64_t{64},
        t,
        t,
        int64_t{15},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{250},
      r,
      r,
      t,
      int64_t{-1}
    ),
    int64_t{114},
    int64_t{4},
    r,
    r,
    int64_t{16}
  );
}

/// ML-KEM Barrett reduction of the dwords of ymm r: r - ((20159 r + 2^25) >> 26) q (scratch t).
// local
[[nodiscard]] AlVal xa_pq_kbarrett(auto acc, auto r, auto t) {
  return xa_pq_v3(
    xa_pq_v3(
      xa_pq_vsh(
        xa_pq_v3(
          xa_pq_v3(acc, int64_t{2}, int64_t{64}, t, r, int64_t{12}, int64_t{-1}),
          int64_t{1},
          int64_t{254},
          t,
          t,
          int64_t{13},
          int64_t{-1}
        ),
        int64_t{114},
        int64_t{4},
        t,
        t,
        int64_t{26}
      ),
      int64_t{2},
      int64_t{64},
      t,
      t,
      int64_t{15},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{250},
    r,
    r,
    t,
    int64_t{-1}
  );
}

/// Sign-extend the low dword of every qword of ymm r (scratch t).
// local
[[nodiscard]] AlVal xa_pq_fix(auto acc, auto r, auto t) {
  return xa_pq_v3(
    xa_aead_vx(
      xa_pq_vsh(acc, int64_t{114}, int64_t{4}, t, r, int64_t{31}),
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{112},
      t,
      t,
      int64_t{160}
    ),
    int64_t{3},
    int64_t{2},
    r,
    r,
    t,
    int64_t{170}
  );
}

/// One vector butterfly on A = ymm0, B = ymm1 into top ymm3 and bottom ymm4 (ymm2, ymm5 scratch, twiddles ymm11):
/// bf 0 = ML-DSA forward, 1 = ML-DSA inverse, 2 = ML-KEM forward, 3 = ML-KEM inverse, 4 = ML-KEM inverse with
/// Barrett on the sum.
// local
[[nodiscard]] AlVal xa_pq_bf(auto acc, auto bf) {
  if (bf == int64_t{0}) {
    return xa_pq_dred(
      xa_pq_dred(
        xa_pq_v3(
          xa_pq_v3(
            xa_pq_dmont(
              xa_pq_v3(acc, int64_t{2}, int64_t{40}, int64_t{1}, int64_t{11}, int64_t{1}, int64_t{-1}),
              int64_t{1},
              int64_t{2}
            ),
            int64_t{1},
            int64_t{254},
            int64_t{3},
            int64_t{0},
            int64_t{1},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{250},
          int64_t{4},
          int64_t{0},
          int64_t{1},
          int64_t{-1}
        ),
        int64_t{3},
        int64_t{2}
      ),
      int64_t{4},
      int64_t{5}
    );
  } else if (bf == int64_t{1}) {
    return xa_pq_dmont(
      xa_pq_v3(
        xa_pq_v3(
          xa_pq_dred(
            xa_pq_v3(acc, int64_t{1}, int64_t{254}, int64_t{3}, int64_t{0}, int64_t{1}, int64_t{-1}),
            int64_t{3},
            int64_t{2}
          ),
          int64_t{1},
          int64_t{250},
          int64_t{4},
          int64_t{0},
          int64_t{1},
          int64_t{-1}
        ),
        int64_t{2},
        int64_t{40},
        int64_t{4},
        int64_t{11},
        int64_t{4},
        int64_t{-1}
      ),
      int64_t{4},
      int64_t{5}
    );
  } else if (bf == int64_t{2}) {
    return xa_pq_v3(
      xa_pq_v3(
        xa_pq_kmont(
          xa_pq_v3(acc, int64_t{2}, int64_t{64}, int64_t{1}, int64_t{11}, int64_t{1}, int64_t{-1}),
          int64_t{1},
          int64_t{2}
        ),
        int64_t{1},
        int64_t{254},
        int64_t{3},
        int64_t{0},
        int64_t{1},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{250},
      int64_t{4},
      int64_t{0},
      int64_t{1},
      int64_t{-1}
    );
  } else {
    const auto a1 = xa_pq_v3(acc, int64_t{1}, int64_t{254}, int64_t{3}, int64_t{0}, int64_t{1}, int64_t{-1});
    return xa_pq_kmont(
      xa_pq_v3(
        xa_pq_v3(
          al_if((bf == int64_t{4}), [&]() { return xa_pq_kbarrett(a1, int64_t{3}, int64_t{2}); }, [&]() { return a1; }),
          int64_t{1},
          int64_t{250},
          int64_t{4},
          int64_t{1},
          int64_t{0},
          int64_t{-1}
        ),
        int64_t{2},
        int64_t{64},
        int64_t{4},
        int64_t{11},
        int64_t{4},
        int64_t{-1}
      ),
      int64_t{4},
      int64_t{5}
    );
  }
}

/// Advance the twiddle pointer r9 by dz bytes (+4 forward, -4 inverse).
// local
[[nodiscard]] AlVal xa_pq_zstep(auto acc, auto dz) {
  if (dz < int64_t{0}) {
    return xa_asm(acc, sub_ri(int64_t{9}, (int64_t{0} - dz)));
  } else {
    return xa_asm(acc, add_ri(int64_t{9}, dz));
  }
}

/// One layer with step s >= 4 coefficients: 128 / s blocks, each broadcasting its twiddle from [r9] (negated from
/// ymm10 = 0 when neg) and running s / 4 memory butterflies bf at distance 8 s bytes.
// local
[[nodiscard]] AlVal xa_pq_ntt_layer(auto acc, auto lbl, auto s, auto dz, auto neg, auto bf) {
  const auto a0 = xa_asm(
    acc,
    mov_rr(int64_t{8}, int64_t{7}),
    mov_ri(int64_t{10}, al_div(int64_t{128}, s)),
    label(al_cat(lbl, "b"))
  );
  const auto a1 = xa_aead_vxm(
    a0,
    int64_t{1},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{88},
    int64_t{11},
    int64_t{9},
    int64_t{0},
    int64_t{-1}
  );
  const auto a2 = xa_pq_zstep(
    [&]() -> AlVal {
      if (al_truthy(neg)) {
        return xa_pq_v3(
          a1,
          int64_t{1},
          int64_t{250},
          int64_t{11},
          int64_t{10},
          int64_t{11},
          int64_t{-1}
        );
      } else {
        return a1;
      }
    }(),
    dz
  );
  const auto a3 = xa_asm(
    a2,
    mov_rr(int64_t{0}, int64_t{8}),
    mov_ri(int64_t{11}, al_div(s, int64_t{4})),
    label(al_cat(lbl, "i"))
  );
  const auto a4 = xa_pq_bf(
    xa_aead_yld(
      xa_aead_yld(a3, int64_t{0}, int64_t{0}, int64_t{0}),
      int64_t{1},
      int64_t{0},
      (int64_t{8} * s)
    ),
    bf
  );
  const auto a5 = xa_aead_yst(
    xa_aead_yst(a4, int64_t{0}, int64_t{0}, int64_t{3}),
    int64_t{0},
    (int64_t{8} * s),
    int64_t{4}
  );
  return xa_asm(
    a5,
    add_ri(int64_t{0}, int64_t{32}),
    sub_ri(int64_t{11}, int64_t{1}),
    jcc("ne", al_cat(lbl, "i")),
    add_ri(int64_t{8}, (int64_t{16} * s)),
    sub_ri(int64_t{10}, int64_t{1}),
    jcc("ne", al_cat(lbl, "b"))
  );
}

/// Regroup X = ymm5, Y = ymm6 into butterfly inputs ymm0 / ymm1 (kind 2: step 2 halves, kind 1: step 1 qwords).
// local
[[nodiscard]] AlVal xa_pq_split(auto acc, auto kind) {
  if (kind == int64_t{2}) {
    return xa_aead_vperm2i128(
      xa_aead_vperm2i128(acc, int64_t{0}, int64_t{5}, int64_t{6}, int64_t{32}),
      int64_t{1},
      int64_t{5},
      int64_t{6},
      int64_t{49}
    );
  } else {
    return xa_pq_v3(
      xa_pq_v3(acc, int64_t{1}, int64_t{108}, int64_t{0}, int64_t{5}, int64_t{6}, int64_t{-1}),
      int64_t{1},
      int64_t{109},
      int64_t{1},
      int64_t{5},
      int64_t{6},
      int64_t{-1}
    );
  }
}

/// Inverse of xa-pq-split from the butterfly outputs ymm3 / ymm4 back into X = ymm5, Y = ymm6.
// local
[[nodiscard]] AlVal xa_pq_join(auto acc, auto kind) {
  if (kind == int64_t{2}) {
    return xa_aead_vperm2i128(
      xa_aead_vperm2i128(acc, int64_t{5}, int64_t{3}, int64_t{4}, int64_t{32}),
      int64_t{6},
      int64_t{3},
      int64_t{4},
      int64_t{49}
    );
  } else {
    return xa_pq_v3(
      xa_pq_v3(acc, int64_t{1}, int64_t{108}, int64_t{5}, int64_t{3}, int64_t{4}, int64_t{-1}),
      int64_t{1},
      int64_t{109},
      int64_t{6},
      int64_t{3},
      int64_t{4},
      int64_t{-1}
    );
  }
}

/// One small-step layer (kind 2 = step 2, kind 1 = step 1) over 32 vector pairs with per-lane twiddles read
/// (vpmovsxdq) from the small-step table at rcx + aoff.
// local
[[nodiscard]] AlVal xa_pq_ntt_small(auto acc, auto lbl, auto kind, auto aoff, auto bf) {
  const auto a0 = xa_asm(
    acc,
    mov_rr(int64_t{0}, int64_t{7}),
    mov_rr(int64_t{8}, int64_t{1}),
    add_ri(int64_t{8}, aoff),
    mov_ri(int64_t{10}, int64_t{32}),
    label(lbl)
  );
  const auto a1 = xa_pq_split(
    xa_aead_yld(
      xa_aead_yld(a0, int64_t{5}, int64_t{0}, int64_t{0}),
      int64_t{6},
      int64_t{0},
      int64_t{32}
    ),
    kind
  );
  const auto a2 = xa_pq_join(
    xa_pq_bf(
      xa_aead_vxm(
        a1,
        int64_t{1},
        int64_t{1},
        int64_t{2},
        int64_t{0},
        int64_t{37},
        int64_t{11},
        int64_t{8},
        int64_t{0},
        int64_t{-1}
      ),
      bf
    ),
    kind
  );
  const auto a3 = xa_aead_yst(
    xa_aead_yst(a2, int64_t{0}, int64_t{0}, int64_t{5}),
    int64_t{0},
    int64_t{32},
    int64_t{6}
  );
  return xa_asm(
    a3,
    add_ri(int64_t{0}, int64_t{64}),
    add_ri(int64_t{8}, int64_t{16}),
    sub_ri(int64_t{10}, int64_t{1}),
    jcc("ne", lbl)
  );
}

/// Final pass over all 64 vectors: fin 0 = sign-extend only (ML-DSA forward), 1 = Montgomery scale by ymm11 (ML-DSA
/// inverse), 2 = Barrett (ML-KEM forward), each followed by the sign extension.
// local
[[nodiscard]] AlVal xa_pq_ntt_final(auto acc, auto lbl, auto fin) {
  const auto a0 = xa_aead_yld(
    xa_asm(
      acc,
      mov_rr(int64_t{0}, int64_t{7}),
      mov_ri(int64_t{10}, int64_t{64}),
      label(lbl)
    ),
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
  const auto a1 = [&]() -> AlVal {
    if (fin == int64_t{0}) {
      return a0;
    } else if (fin == int64_t{2}) {
      return xa_pq_kbarrett(a0, int64_t{0}, int64_t{2});
    } else {
      return xa_pq_dmont(
        xa_pq_v3(a0, int64_t{2}, int64_t{40}, int64_t{0}, int64_t{0}, int64_t{11}, int64_t{-1}),
        int64_t{0},
        int64_t{2}
      );
    }
  }();
  const auto a2 = xa_aead_yst(xa_pq_fix(a1, int64_t{0}, int64_t{2}), int64_t{0}, int64_t{0}, int64_t{0});
  return xa_asm(
    a2,
    add_ri(int64_t{0}, int64_t{32}),
    sub_ri(int64_t{10}, int64_t{1}),
    jcc("ne", lbl)
  );
}

/// ML-KEM inverse layer 128 fused with the scale: a' = mont(1441 (a + b)), b' = mont(1397 (b - a)), sign-extended.
// local
[[nodiscard]] AlVal xa_pq_ntt_kem_last(auto acc, auto lbl) {
  const auto a0 = xa_asm(
    xa_pq_bcast(xa_pq_bcast(acc, int64_t{11}, int64_t{1441}), int64_t{10}, int64_t{1397}),
    mov_rr(int64_t{0}, int64_t{7}),
    mov_ri(int64_t{10}, int64_t{32}),
    label(lbl)
  );
  const auto a1 = xa_pq_v3(
    xa_pq_v3(
      xa_aead_yld(
        xa_aead_yld(a0, int64_t{0}, int64_t{0}, int64_t{0}),
        int64_t{1},
        int64_t{0},
        int64_t{1024}
      ),
      int64_t{1},
      int64_t{254},
      int64_t{3},
      int64_t{0},
      int64_t{1},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{64},
    int64_t{3},
    int64_t{3},
    int64_t{11},
    int64_t{-1}
  );
  const auto a2 = xa_pq_v3(
    xa_pq_v3(
      xa_pq_kmont(a1, int64_t{3}, int64_t{2}),
      int64_t{1},
      int64_t{250},
      int64_t{4},
      int64_t{1},
      int64_t{0},
      int64_t{-1}
    ),
    int64_t{2},
    int64_t{64},
    int64_t{4},
    int64_t{4},
    int64_t{10},
    int64_t{-1}
  );
  const auto a3 = xa_pq_fix(
    xa_pq_fix(xa_pq_kmont(a2, int64_t{4}, int64_t{5}), int64_t{3}, int64_t{2}),
    int64_t{4},
    int64_t{5}
  );
  const auto a4 = xa_aead_yst(
    xa_aead_yst(a3, int64_t{0}, int64_t{0}, int64_t{3}),
    int64_t{0},
    int64_t{1024},
    int64_t{4}
  );
  return xa_asm(
    a4,
    add_ri(int64_t{0}, int64_t{32}),
    sub_ri(int64_t{10}, int64_t{1}),
    jcc("ne", lbl)
  );
}

/// Load the ML-DSA (dsa) or ML-KEM modulus constants into ymm12..15.
// local
[[nodiscard]] AlVal xa_pq_ntt_consts(auto acc, auto dsa) {
  if (al_truthy(dsa)) {
    return xa_pq_bcast(
      xa_pq_bcast(
        xa_pq_bcast(acc, int64_t{15}, int64_t{8380417}),
        int64_t{14},
        int64_t{58728449}
      ),
      int64_t{13},
      int64_t{4194304}
    );
  } else {
    return xa_pq_bcast(
      xa_pq_bcast(
        xa_pq_bcast(xa_pq_bcast(acc, int64_t{15}, int64_t{3329}), int64_t{14}, int64_t{62209}),
        int64_t{13},
        int64_t{33554432}
      ),
      int64_t{12},
      int64_t{20159}
    );
  }
}

/// Forward large-step layers s..4 (steps halving), twiddles from r9 = rdx + 4 onwards.
// local
[[nodiscard]] AlVal xa_pq_ntt_fwd_layers(auto acc, auto pfx, auto s, auto bf) {
  if (s < int64_t{4}) {
    return acc;
  } else {
    return xa_pq_ntt_fwd_layers(
      xa_pq_ntt_layer(acc, al_cat(pfx, al_str(s)), s, int64_t{4}, nullptr, bf),
      pfx,
      al_div(s, int64_t{2}),
      bf
    );
  }
}

/// Inverse large-step layers s..top (steps doubling), each starting at twiddle 256 / s - 1 and walking down; bf 3
/// layers of step 8 and 32 add the Barrett reduction (bf 4).
// local
[[nodiscard]] AlVal xa_pq_ntt_inv_layers(auto acc, auto pfx, auto s, auto top, auto neg, auto bf) {
  if (s > top) {
    return acc;
  } else {
    return xa_pq_ntt_inv_layers(
      xa_pq_ntt_layer(
        xa_asm(
          acc,
          mov_rr(int64_t{9}, int64_t{2}),
          add_ri(int64_t{9}, (int64_t{4} * (al_div(int64_t{256}, s) - int64_t{1})))
        ),
        al_cat(pfx, al_str(s)),
        s,
        int64_t{-4},
        neg,
        al_if(((bf == int64_t{3}) && ((s == int64_t{8}) || (s == int64_t{32}))), [&]() { return int64_t{4}; }, [&]() { return bf; })
      ),
      pfx,
      (s * int64_t{2}),
      top,
      neg,
      bf
    );
  }
}

/// The four transform programs of `rt_ntt_avx2` (labels .Lntt_m0 .. .Lntt_m3), each ending with a jump to the exit.
// local
[[nodiscard]] AlVal xa_pq_ntt_modes(auto acc) {
  const auto m0 = xa_pq_ntt_final(
    xa_pq_ntt_small(
      xa_pq_ntt_small(
        xa_pq_ntt_fwd_layers(
          xa_asm(
            xa_pq_ntt_consts(xa_asm(acc, label(".Lntt_m0")), true),
            mov_rr(int64_t{9}, int64_t{2}),
            add_ri(int64_t{9}, int64_t{4})
          ),
          ".Lntt0_",
          int64_t{128},
          int64_t{0}
        ),
        ".Lntt0_s2",
        int64_t{2},
        int64_t{0},
        int64_t{0}
      ),
      ".Lntt0_s1",
      int64_t{1},
      int64_t{512},
      int64_t{0}
    ),
    ".Lntt0_f",
    int64_t{0}
  );
  const auto m1a = xa_pq_ntt_small(
    xa_pq_ntt_small(
      xa_pq_v3(
        xa_pq_ntt_consts(xa_asm(m0, jmp(".Lntt_done"), label(".Lntt_m1")), true),
        int64_t{1},
        int64_t{239},
        int64_t{10},
        int64_t{10},
        int64_t{10},
        int64_t{-1}
      ),
      ".Lntt1_s1",
      int64_t{1},
      int64_t{1024},
      int64_t{1}
    ),
    ".Lntt1_s2",
    int64_t{2},
    int64_t{1536},
    int64_t{1}
  );
  const auto m1 = xa_pq_ntt_final(
    xa_pq_bcast(
      xa_pq_ntt_inv_layers(m1a, ".Lntt1_", int64_t{4}, int64_t{128}, true, int64_t{1}),
      int64_t{11},
      int64_t{41978}
    ),
    ".Lntt1_f",
    int64_t{1}
  );
  const auto m2 = xa_pq_ntt_final(
    xa_pq_ntt_small(
      xa_pq_ntt_fwd_layers(
        xa_asm(
          xa_pq_ntt_consts(xa_asm(m1, jmp(".Lntt_done"), label(".Lntt_m2")), nullptr),
          mov_rr(int64_t{9}, int64_t{2}),
          add_ri(int64_t{9}, int64_t{4})
        ),
        ".Lntt2_",
        int64_t{128},
        int64_t{2}
      ),
      ".Lntt2_s2",
      int64_t{2},
      int64_t{2048},
      int64_t{2}
    ),
    ".Lntt2_f",
    int64_t{2}
  );
  const auto m3 = xa_pq_ntt_inv_layers(
    xa_pq_ntt_small(
      xa_pq_ntt_consts(xa_asm(m2, jmp(".Lntt_done"), label(".Lntt_m3")), nullptr),
      ".Lntt3_s2",
      int64_t{2},
      int64_t{2560},
      int64_t{3}
    ),
    ".Lntt3_",
    int64_t{4},
    int64_t{64},
    nullptr,
    int64_t{3}
  );
  return xa_pq_ntt_kem_last(m3, ".Lntt3_last");
}

/// Emit `vmovq xmm x, rax` (VEX.128.66.0F.W1 6E; x in 0..7).
// local
[[nodiscard]] AlVal xa_pq_vmovq_rax(auto acc, auto x) {
  return xa_aead_emit_bytes(
    acc,
    al_list(
      int64_t{196},
      int64_t{225},
      int64_t{249},
      int64_t{110},
      (int64_t{192} + (int64_t{8} * x))
    )
  );
}

/// Range gate for mode label pfx: unless every lane x of the polynomial at rdi has -2^b <= x < 2^b, i.e. the logical
/// (x + 2^b) >> (b + 1) is zero (OR-accumulated in ymm8, one branch on the aggregate), jump to .Lntt_skip.
// local
[[nodiscard]] AlVal xa_pq_ntt_gate(auto acc, auto pfx, auto b) {
  const auto a0 = xa_aead_vx(
    xa_pq_vmovq_rax(
      xa_asm(acc, mov_ri(int64_t{0}, int64_t{1}), shl_ri(int64_t{0}, b)),
      int64_t{1}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{89},
    int64_t{9},
    int64_t{1},
    int64_t{-1}
  );
  const auto a1 = xa_asm(
    xa_pq_v3(a0, int64_t{1}, int64_t{239}, int64_t{8}, int64_t{8}, int64_t{8}, int64_t{-1}),
    mov_rr(int64_t{0}, int64_t{7}),
    mov_ri(int64_t{10}, int64_t{64}),
    label(al_cat(pfx, "g"))
  );
  const auto a2 = xa_pq_v3(
    xa_pq_vsh(
      xa_pq_v3(
        xa_aead_yld(a1, int64_t{0}, int64_t{0}, int64_t{0}),
        int64_t{1},
        int64_t{212},
        int64_t{0},
        int64_t{0},
        int64_t{9},
        int64_t{-1}
      ),
      int64_t{115},
      int64_t{2},
      int64_t{0},
      int64_t{0},
      (b + int64_t{1})
    ),
    int64_t{1},
    int64_t{235},
    int64_t{8},
    int64_t{8},
    int64_t{0},
    int64_t{-1}
  );
  return xa_asm(
    xa_aead_vx(
      xa_asm(
        a2,
        add_ri(int64_t{0}, int64_t{32}),
        sub_ri(int64_t{10}, int64_t{1}),
        jcc("ne", al_cat(pfx, "g"))
      ),
      int64_t{1},
      int64_t{1},
      int64_t{2},
      int64_t{0},
      int64_t{23},
      int64_t{8},
      int64_t{8},
      int64_t{-1}
    ),
    jcc("ne", ".Lntt_skip")
  );
}

/// Emit `rt_ntt_avx2`: dispatch on the mode in rsi, gate the input range, run the program, clear every ymm and
/// return 1; an unknown mode or an out-of-range lane returns 0 with the polynomial untouched.
// local
[[nodiscard]] AlVal xa_rt_ntt_avx2_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_ntt_avx2"),
    cmp_ri(int64_t{6}, int64_t{0}),
    jcc("e", ".Lntt_g0"),
    cmp_ri(int64_t{6}, int64_t{1}),
    jcc("e", ".Lntt_g1"),
    cmp_ri(int64_t{6}, int64_t{2}),
    jcc("e", ".Lntt_g2"),
    cmp_ri(int64_t{6}, int64_t{3}),
    jcc("e", ".Lntt_g3"),
    xor_rr(int64_t{0}, int64_t{0}),
    ret()
  );
  const auto g0 = xa_asm(
    xa_pq_ntt_gate(xa_asm(a0, label(".Lntt_g0")), ".Lntt_g0", int64_t{30}),
    jmp(".Lntt_m0")
  );
  const auto g1 = xa_asm(
    xa_pq_ntt_gate(xa_asm(g0, label(".Lntt_g1")), ".Lntt_g1", int64_t{29}),
    jmp(".Lntt_m1")
  );
  const auto g2 = xa_asm(
    xa_pq_ntt_gate(xa_asm(g1, label(".Lntt_g2")), ".Lntt_g2", int64_t{15}),
    jmp(".Lntt_m2")
  );
  const auto g3 = xa_asm(
    xa_pq_ntt_gate(xa_asm(g2, label(".Lntt_g3")), ".Lntt_g3", int64_t{13}),
    jmp(".Lntt_m3")
  );
  const auto sk = xa_asm(
    xa_aead_vzeroall(xa_asm(g3, label(".Lntt_skip"))),
    xor_rr(int64_t{0}, int64_t{0}),
    ret()
  );
  return xa_asm(
    xa_aead_vzeroall(xa_asm(xa_pq_ntt_modes(sk), label(".Lntt_done"))),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

/// Range gate over the n vectors at base register base (rax and r10 scratch): OR-accumulate (x + 2^b) >> (b + 1)
/// per qword into ymm8 (ymm9 = 2^b broadcast); the caller tests ymm8 once after every gated operand.
// local
[[nodiscard]] AlVal xa_pq_gate_loop(auto acc, auto pfx, auto base, auto n, auto b) {
  const auto a1 = xa_asm(acc, mov_rr(int64_t{0}, base), mov_ri(int64_t{10}, n), label(pfx));
  return xa_asm(
    xa_pq_v3(
      xa_pq_vsh(
        xa_pq_v3(
          xa_aead_yld(a1, int64_t{0}, int64_t{0}, int64_t{0}),
          int64_t{1},
          int64_t{212},
          int64_t{0},
          int64_t{0},
          int64_t{9},
          int64_t{-1}
        ),
        int64_t{115},
        int64_t{2},
        int64_t{0},
        int64_t{0},
        (b + int64_t{1})
      ),
      int64_t{1},
      int64_t{235},
      int64_t{8},
      int64_t{8},
      int64_t{0},
      int64_t{-1}
    ),
    add_ri(int64_t{0}, int64_t{32}),
    sub_ri(int64_t{10}, int64_t{1}),
    jcc("ne", pfx)
  );
}

/// Set ymm9 = 2^b in every qword and clear the ymm8 accumulator.
// local
[[nodiscard]] AlVal xa_pq_gate_init(auto acc, auto b) {
  return xa_pq_v3(
    xa_aead_vx(
      xa_pq_vmovq_rax(
        xa_asm(acc, mov_ri(int64_t{0}, int64_t{1}), shl_ri(int64_t{0}, b)),
        int64_t{1}
      ),
      int64_t{1},
      int64_t{1},
      int64_t{2},
      int64_t{0},
      int64_t{89},
      int64_t{9},
      int64_t{1},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{239},
    int64_t{8},
    int64_t{8},
    int64_t{8},
    int64_t{-1}
  );
}

/// ML-DSA pointwise products over 64 vectors: d = mont(a b), or reduce32(mont(a b) + d) when acc (ymm13..15 hold
/// 2^22, q^-1 and q), each sign-extended into its qword.
// local
[[nodiscard]] AlVal xa_pq_mul_dsa(auto acc, auto lbl, auto accp) {
  const auto a0 = xa_asm(acc, mov_ri(int64_t{10}, int64_t{64}), label(lbl));
  const auto a1 = xa_pq_dmont(
    xa_pq_v3(
      xa_aead_yld(
        xa_aead_yld(a0, int64_t{0}, int64_t{6}, int64_t{0}),
        int64_t{1},
        int64_t{2},
        int64_t{0}
      ),
      int64_t{2},
      int64_t{40},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{-1}
    ),
    int64_t{0},
    int64_t{2}
  );
  const auto a2 = [&]() -> AlVal {
    if (al_truthy(accp)) {
      return xa_pq_dred(
        xa_pq_v3(
          xa_aead_yld(a1, int64_t{1}, int64_t{7}, int64_t{0}),
          int64_t{1},
          int64_t{254},
          int64_t{0},
          int64_t{0},
          int64_t{1},
          int64_t{-1}
        ),
        int64_t{0},
        int64_t{2}
      );
    } else {
      return a1;
    }
  }();
  const auto a3 = xa_aead_yst(xa_pq_fix(a2, int64_t{0}, int64_t{2}), int64_t{7}, int64_t{0}, int64_t{0});
  return xa_asm(
    a3,
    add_ri(int64_t{6}, int64_t{32}),
    add_ri(int64_t{2}, int64_t{32}),
    add_ri(int64_t{7}, int64_t{32}),
    sub_ri(int64_t{10}, int64_t{1}),
    jcc("ne", lbl)
  );
}

/// One ML-KEM BaseCaseMultiply term for the vector at rsi + r11 and rdx + r11 (two coefficient pairs): ymm3 += a b
/// (diagonal products) and ymm4 += a swap(b) (cross products), 64-bit lanes.
// local
[[nodiscard]] AlVal xa_pq_kem_term(auto acc) {
  const auto a0 = xa_aead_yld(
    xa_aead_yld(acc, int64_t{0}, int64_t{0}, int64_t{0}),
    int64_t{1},
    int64_t{10},
    int64_t{0}
  );
  const auto a1 = xa_pq_v3(
    xa_pq_v3(a0, int64_t{2}, int64_t{40}, int64_t{2}, int64_t{0}, int64_t{1}, int64_t{-1}),
    int64_t{1},
    int64_t{212},
    int64_t{3},
    int64_t{3},
    int64_t{2},
    int64_t{-1}
  );
  return xa_pq_v3(
    xa_pq_v3(
      xa_aead_vx(
        a1,
        int64_t{1},
        int64_t{1},
        int64_t{1},
        int64_t{0},
        int64_t{112},
        int64_t{1},
        int64_t{1},
        int64_t{78}
      ),
      int64_t{2},
      int64_t{40},
      int64_t{2},
      int64_t{0},
      int64_t{1},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{212},
    int64_t{4},
    int64_t{4},
    int64_t{2},
    int64_t{-1}
  );
}

/// ML-KEM Montgomery reduction of the 64-bit sums in ymm r: low dword of r = (x - sext16(x q^-1) q) >> 16 (scratch t);
/// the 16 low bits of the difference are zero, so a logical qword shift keeps the exact low dword.
// local
[[nodiscard]] AlVal xa_pq_kmont64(auto acc, auto r, auto t) {
  return xa_pq_vsh(
    xa_pq_v3(
      xa_pq_v3(
        xa_pq_vsh(
          xa_pq_vsh(
            xa_pq_v3(acc, int64_t{2}, int64_t{64}, t, r, int64_t{14}, int64_t{-1}),
            int64_t{114},
            int64_t{6},
            t,
            t,
            int64_t{16}
          ),
          int64_t{114},
          int64_t{4},
          t,
          t,
          int64_t{16}
        ),
        int64_t{2},
        int64_t{40},
        t,
        t,
        int64_t{15},
        int64_t{-1}
      ),
      int64_t{1},
      int64_t{251},
      r,
      r,
      t,
      int64_t{-1}
    ),
    int64_t{115},
    int64_t{2},
    r,
    r,
    int64_t{16}
  );
}

/// ML-KEM BaseCaseMultiply over 64 vectors with k terms (rbx), a term stride r8 bytes, b term stride 2048 bytes and
/// per-vector twiddles [z 0 -z 0] read (vpmovsxdq) from the table at r9: r0 = mont(S00 + mont(S11) z) in the even lanes
/// and r1 = mont(S01) in the odd lanes.
// local
[[nodiscard]] AlVal xa_pq_mul_kem(auto acc, auto lbl) {
  const auto a0 = xa_asm(
    acc,
    mov_ri(int64_t{11}, int64_t{64}),
    label(lbl),
    mov_rr(int64_t{0}, int64_t{6}),
    mov_rr(int64_t{10}, int64_t{2}),
    mov_rr(int64_t{1}, int64_t{3})
  );
  const auto a1 = xa_pq_v3(
    xa_pq_v3(a0, int64_t{1}, int64_t{239}, int64_t{3}, int64_t{3}, int64_t{3}, int64_t{-1}),
    int64_t{1},
    int64_t{239},
    int64_t{4},
    int64_t{4},
    int64_t{4},
    int64_t{-1}
  );
  const auto a2 = xa_asm(
    xa_pq_kem_term(xa_asm(a1, label(al_cat(lbl, "t")))),
    add_rr(int64_t{0}, int64_t{8}),
    add_ri(int64_t{10}, int64_t{2048}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", al_cat(lbl, "t"))
  );
  const auto a3 = xa_pq_v3(
    xa_aead_vx(
      a2,
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{112},
      int64_t{5},
      int64_t{4},
      int64_t{78}
    ),
    int64_t{1},
    int64_t{212},
    int64_t{4},
    int64_t{4},
    int64_t{5},
    int64_t{-1}
  );
  const auto a4 = xa_aead_vx(
    xa_pq_kmont64(
      xa_pq_v3(a3, int64_t{1}, int64_t{235}, int64_t{5}, int64_t{3}, int64_t{3}, int64_t{-1}),
      int64_t{5},
      int64_t{2}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{0},
    int64_t{112},
    int64_t{5},
    int64_t{5},
    int64_t{78}
  );
  const auto a5 = xa_pq_v3(
    xa_pq_v3(
      xa_aead_vxm(
        a4,
        int64_t{1},
        int64_t{1},
        int64_t{2},
        int64_t{0},
        int64_t{37},
        int64_t{6},
        int64_t{9},
        int64_t{0},
        int64_t{-1}
      ),
      int64_t{2},
      int64_t{40},
      int64_t{5},
      int64_t{5},
      int64_t{6},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{212},
    int64_t{5},
    int64_t{5},
    int64_t{3},
    int64_t{-1}
  );
  const auto a6 = xa_pq_kmont64(xa_pq_kmont64(a5, int64_t{5}, int64_t{2}), int64_t{4}, int64_t{2});
  const auto a7 = xa_aead_yst(
    xa_pq_fix(
      xa_pq_v3(a6, int64_t{3}, int64_t{2}, int64_t{5}, int64_t{5}, int64_t{4}, int64_t{204}),
      int64_t{5},
      int64_t{2}
    ),
    int64_t{7},
    int64_t{0},
    int64_t{5}
  );
  return xa_asm(
    a7,
    add_ri(int64_t{6}, int64_t{32}),
    add_ri(int64_t{2}, int64_t{32}),
    add_ri(int64_t{7}, int64_t{32}),
    add_ri(int64_t{9}, int64_t{16}),
    sub_ri(int64_t{11}, int64_t{1}),
    jcc("ne", lbl)
  );
}

/// ML-KEM range gate over the k a terms (stride r8 from rsi) and the k b terms (2048-byte stride from rdx), k in rbx;
/// rax, rcx, r10 and r11 are scratch.
// local
[[nodiscard]] AlVal xa_pq_kem_gate(auto acc) {
  const auto a1 = xa_asm(
    acc,
    mov_rr(int64_t{1}, int64_t{6}),
    mov_rr(int64_t{11}, int64_t{3}),
    label(".Lpm_kga2")
  );
  const auto a2 = xa_asm(
    xa_pq_gate_loop(a1, ".Lpm_kga", int64_t{1}, int64_t{64}, int64_t{15}),
    add_rr(int64_t{1}, int64_t{8}),
    sub_ri(int64_t{11}, int64_t{1}),
    jcc("ne", ".Lpm_kga2"),
    mov_rr(int64_t{1}, int64_t{2}),
    mov_rr(int64_t{11}, int64_t{3}),
    label(".Lpm_kgb2")
  );
  return xa_asm(
    xa_pq_gate_loop(a2, ".Lpm_kgb", int64_t{1}, int64_t{64}, int64_t{15}),
    add_ri(int64_t{1}, int64_t{2048}),
    sub_ri(int64_t{11}, int64_t{1}),
    jcc("ne", ".Lpm_kgb2")
  );
}

/// Emit `rt_pqmul_avx2(rdi = d lanes, rsi = a lanes, rdx = b lanes, rcx = mode | k << 2, r8 = a term stride in bytes,
/// r9 = ML-KEM pair twiddle table) -> rax`: 1 after the product (the `i64-vec-pqmul` modes 0..2), or 0 with d untouched
/// when an operand lane is outside the exact range (|x| < 2^29 for ML-DSA a, b and, when accumulating, d; |x| < 2^15 for
/// every ML-KEM term); every ymm is cleared and rbx restored before return.
// local
[[nodiscard]] AlVal xa_rt_pqmul_avx2_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_pqmul_avx2"),
    push(int64_t{3}),
    mov_rr(int64_t{3}, int64_t{1}),
    shr_ri(int64_t{3}, int64_t{2}),
    cmp_ri(int64_t{1}, int64_t{2}),
    jcc("ae", ".Lpm_kem")
  );
  const auto g0 = xa_pq_gate_loop(
    xa_pq_gate_loop(
      xa_pq_gate_init(a0, int64_t{29}),
      ".Lpm_ga",
      int64_t{6},
      int64_t{64},
      int64_t{29}
    ),
    ".Lpm_gb",
    int64_t{2},
    int64_t{64},
    int64_t{29}
  );
  const auto g1 = xa_asm(g0, cmp_ri(int64_t{1}, int64_t{0}), jcc("e", ".Lpm_gd"));
  const auto g2 = xa_asm(
    xa_pq_gate_loop(g1, ".Lpm_gc", int64_t{7}, int64_t{64}, int64_t{29}),
    label(".Lpm_gd")
  );
  const auto g3 = xa_asm(
    xa_aead_vx(
      g2,
      int64_t{1},
      int64_t{1},
      int64_t{2},
      int64_t{0},
      int64_t{23},
      int64_t{8},
      int64_t{8},
      int64_t{-1}
    ),
    jcc("ne", ".Lpm_skip")
  );
  const auto d0 = xa_pq_bcast(
    xa_pq_bcast(
      xa_pq_bcast(g3, int64_t{15}, int64_t{8380417}),
      int64_t{14},
      int64_t{58728449}
    ),
    int64_t{13},
    int64_t{4194304}
  );
  const auto d1 = xa_asm(d0, cmp_ri(int64_t{1}, int64_t{0}), jcc("ne", ".Lpm_dacc"));
  const auto d2 = xa_asm(xa_pq_mul_dsa(d1, ".Lpm_d0", nullptr), jmp(".Lpm_done"), label(".Lpm_dacc"));
  const auto d3 = xa_asm(xa_pq_mul_dsa(d2, ".Lpm_d1", true), jmp(".Lpm_done"), label(".Lpm_kem"));
  const auto k1 = xa_pq_kem_gate(xa_pq_gate_init(d3, int64_t{15}));
  const auto k2 = xa_asm(
    xa_aead_vx(
      k1,
      int64_t{1},
      int64_t{1},
      int64_t{2},
      int64_t{0},
      int64_t{23},
      int64_t{8},
      int64_t{8},
      int64_t{-1}
    ),
    jcc("ne", ".Lpm_skip")
  );
  const auto k3 = xa_pq_mul_kem(
    xa_pq_bcast(xa_pq_bcast(k2, int64_t{15}, int64_t{3329}), int64_t{14}, int64_t{62209}),
    ".Lpm_k"
  );
  const auto sk = xa_asm(
    xa_aead_vzeroall(xa_asm(k3, jmp(".Lpm_done"), label(".Lpm_skip"))),
    pop(int64_t{3}),
    xor_rr(int64_t{0}, int64_t{0}),
    ret()
  );
  return xa_asm(
    xa_aead_vzeroall(xa_asm(sk, label(".Lpm_done"))),
    pop(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

/// Emit an environment + CPUID capability probe at label lbl (local labels prefixed pfx): returns 1 (portable) when
/// the 16-byte variable name with the four little-endian words envw is set to "1", fail-val when AVX state
/// (CPUID.1:ECX OSXSAVE + AVX, XCR0 bits 1-2) or any CPUID.7.0:EBX bit of ebx-mask is missing, ok-val otherwise,
/// and upgrades to zval when zmask > 0, the env var is not "2", XCR0 has bits 1,2,5,6,7 (0xE6) and EBX has zmask.
// local
[[nodiscard]] AlVal xa_rt_env_cpuid_probe_onto(auto acc, auto lbl, auto pfx, auto envw, auto ebx_mask, auto fail_val, auto ok_val, auto zmask, auto zval) {
  const auto a0 = xa_asm(
    acc,
    label(lbl),
    xor_rr(int64_t{11}, int64_t{11}),
    mov_rrip(int64_t{8}, "rt_cli_envp"),
    cmp_ri(int64_t{8}, int64_t{0}),
    jcc("e", al_cat(pfx, "cpuid")),
    sub_ri(int64_t{4}, int64_t{24}),
    mov_ri(int64_t{0}, al_nth(int64_t{0}, envw)),
    mov_mr32(int64_t{4}, int64_t{0}, int64_t{0}),
    mov_ri(int64_t{0}, al_nth(int64_t{1}, envw)),
    mov_mr32(int64_t{4}, int64_t{4}, int64_t{0}),
    mov_ri(int64_t{0}, al_nth(int64_t{2}, envw)),
    mov_mr32(int64_t{4}, int64_t{8}, int64_t{0}),
    mov_ri(int64_t{0}, al_nth(int64_t{3}, envw)),
    mov_mr32(int64_t{4}, int64_t{12}, int64_t{0}),
    label(al_cat(pfx, "env_lp")),
    mov_rm(int64_t{9}, int64_t{8}, int64_t{0}),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", al_cat(pfx, "env_none")),
    add_ri(int64_t{8}, int64_t{8}),
    mov_rr(int64_t{10}, int64_t{4}),
    mov_ri(int64_t{11}, int64_t{16}),
    label(al_cat(pfx, "env_cmp")),
    cmp_ri(int64_t{11}, int64_t{0}),
    jcc("e", al_cat(pfx, "env_hit")),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    movzx_rm8(int64_t{2}, int64_t{10}, int64_t{0}),
    cmp_rr(int64_t{0}, int64_t{2}),
    jcc("ne", al_cat(pfx, "env_lp")),
    add_ri(int64_t{9}, int64_t{1}),
    add_ri(int64_t{10}, int64_t{1}),
    sub_ri(int64_t{11}, int64_t{1}),
    jmp(al_cat(pfx, "env_cmp")),
    label(al_cat(pfx, "env_hit")),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{0}),
    cmp_ri(int64_t{0}, int64_t{49}),
    jcc(
      "ne",
      al_if((zmask > int64_t{0}), [&]() { return al_cat(pfx, "env_c2"); }, [&]() { return al_cat(pfx, "env_lp"); })
    ),
    movzx_rm8(int64_t{0}, int64_t{9}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", al_cat(pfx, "env_lp")),
    add_ri(int64_t{4}, int64_t{24}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
  const auto a1 = [&]() -> AlVal {
    if (zmask > int64_t{0}) {
      return xa_asm(
        a0,
        label(al_cat(pfx, "env_c2")),
        cmp_ri(int64_t{0}, int64_t{50}),
        jcc("ne", al_cat(pfx, "env_lp")),
        movzx_rm8(int64_t{0}, int64_t{9}, int64_t{1}),
        cmp_ri(int64_t{0}, int64_t{0}),
        jcc("ne", al_cat(pfx, "env_lp")),
        mov_ri(int64_t{11}, int64_t{1}),
        jmp(al_cat(pfx, "env_done")),
        label(al_cat(pfx, "env_none")),
        xor_rr(int64_t{11}, int64_t{11}),
        label(al_cat(pfx, "env_done")),
        add_ri(int64_t{4}, int64_t{24})
      );
    } else {
      return xa_asm(a0, label(al_cat(pfx, "env_none")), add_ri(int64_t{4}, int64_t{24}));
    }
  }();
  const auto a2 = xa_asm(
    a1,
    label(al_cat(pfx, "cpuid")),
    push(int64_t{3}),
    mov_ri(int64_t{8}, fail_val),
    mov_ri(int64_t{0}, int64_t{1}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    and_ri(int64_t{1}, int64_t{402653184}),
    cmp_ri(int64_t{1}, int64_t{402653184}),
    jcc("ne", al_cat(pfx, "done")),
    xor_rr(int64_t{1}, int64_t{1}),
    xgetbv(),
    mov_rr(int64_t{10}, int64_t{0}),
    and_ri(int64_t{0}, int64_t{6}),
    cmp_ri(int64_t{0}, int64_t{6}),
    jcc("ne", al_cat(pfx, "done")),
    xor_rr(int64_t{0}, int64_t{0}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    cmp_ri(int64_t{0}, int64_t{7}),
    jcc("b", al_cat(pfx, "done")),
    mov_ri(int64_t{0}, int64_t{7}),
    xor_rr(int64_t{1}, int64_t{1}),
    cpuid(),
    mov_rr(int64_t{9}, int64_t{3}),
    and_ri(int64_t{3}, ebx_mask),
    cmp_ri(int64_t{3}, ebx_mask),
    jcc("ne", al_cat(pfx, "done")),
    mov_ri(int64_t{8}, ok_val)
  );
  const auto a3 = [&]() -> AlVal {
    if (zmask > int64_t{0}) {
      return xa_asm(
        a2,
        test_rr(int64_t{11}, int64_t{11}),
        jcc("ne", al_cat(pfx, "done")),
        and_ri(int64_t{10}, int64_t{230}),
        cmp_ri(int64_t{10}, int64_t{230}),
        jcc("ne", al_cat(pfx, "done")),
        mov_ri(int64_t{0}, zmask),
        and_rr(int64_t{9}, int64_t{0}),
        cmp_rr(int64_t{9}, int64_t{0}),
        jcc("ne", al_cat(pfx, "done")),
        mov_ri(int64_t{8}, zval)
      );
    } else {
      return a2;
    }
  }();
  return xa_asm(
    a3,
    label(al_cat(pfx, "done")),
    pop(int64_t{3}),
    mov_rr(int64_t{0}, int64_t{8}),
    ret()
  );
}

/// Emit `rt_pqc_hw_probe(rdi) -> rax`: 1 (portable Keccak and NTT) when `ALIEN_NO_HW_PQC=1`, else bit 2 (scalar
/// Keccak leaf) plus bit 1 when AVX2 (EBX bit 5) is usable, plus bit 3 (AVX-512VL Keccak) when AVX512F+AVX512VL
/// (EBX bits 16,31) and XCR0 0xE6 are usable and `ALIEN_NO_HW_PQC` is not "2": 15, 7 or 5.
// local
[[nodiscard]] AlVal xa_rt_pqc_probe_onto(auto acc) {
  return xa_rt_env_cpuid_probe_onto(
    acc,
    "rt_pqc_hw_probe",
    ".Lpqp_",
    sexp(int64_t{1162431553}, int64_t{1330536270}, int64_t{1599555679}, int64_t{1027821904}),
    int64_t{32},
    int64_t{5},
    int64_t{7},
    int64_t{2147549184LL},
    int64_t{15}
  );
}

/// True when any AEAD runtime entry is present in the shaken runtime routine set `rt-names`.
[[nodiscard]] AlVal xa_rt_aead_needed_p(auto rt_names) {
  return al_or(
    (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes128_ecb_block", rt_names)))),
    [&]() -> AlVal {
      return al_or(
        (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes128_gcm_seal", rt_names)))),
        [&]() -> AlVal {
          return al_or(
            (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes128_gcm_open", rt_names)))),
            [&]() -> AlVal {
              return al_or(
                (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes256_gcm_seal", rt_names)))),
                [&]() -> AlVal {
                  return al_or(
                    (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes256_gcm_open", rt_names)))),
                    [&]() -> AlVal {
                      return al_or(
                        (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes128_gcm_seal_iv", rt_names)))),
                        [&]() -> AlVal {
                          return al_or(
                            (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes128_gcm_open_iv", rt_names)))),
                            [&]() -> AlVal {
                              return al_or(
                                (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes256_gcm_seal_iv", rt_names)))),
                                [&]() -> AlVal {
                                  return al_or(
                                    (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes256_gcm_open_iv", rt_names)))),
                                    [&]() -> AlVal {
                                      return al_or(
                                        (!(al_is_null(xa_sb_has_p("rt_b_bytes_chacha20_poly1305_seal", rt_names)))),
                                        [&]() -> AlVal {
                                          return al_or(
                                            (!(al_is_null(xa_sb_has_p("rt_b_bytes_chacha20_poly1305_open", rt_names)))),
                                            [&]() -> AlVal {
                                              return al_or(
                                                (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes256_gcm_siv_seal", rt_names)))),
                                                [&]() -> AlVal {
                                                  return al_or(
                                                    (!(al_is_null(xa_sb_has_p("rt_b_bytes_aes256_gcm_siv_open", rt_names)))),
                                                    [&]() -> AlVal {
                                                      return al_or(
                                                        (!(al_is_null(xa_sb_has_p("rt_b_secret_slot_aead_seal", rt_names)))),
                                                        [&]() -> AlVal {
                                                          return al_or(
                                                            (!(al_is_null(xa_sb_has_p("rt_b_secret_slot_aead_open", rt_names)))),
                                                            [&]() -> AlVal {
                                                              return al_or(
                                                                (!(al_is_null(xa_sb_has_p("rt_b_secret_slot_aead_seal_into", rt_names)))),
                                                                [&]() -> AlVal {
                                                                  return al_or(
                                                                    (!(al_is_null(xa_sb_has_p("rt_fbip_secret_slot_aead_seal_into", rt_names)))),
                                                                    [&]() -> AlVal {
                                                                      return al_or(
                                                                        (!(al_is_null(xa_sb_has_p("rt_b_secret_slot_aead_open_into", rt_names)))),
                                                                        [&]() -> AlVal {
                                                                          return al_or(
                                                                            (!(al_is_null(xa_sb_has_p("rt_fbip_secret_slot_aead_open_into", rt_names)))),
                                                                            [&]() -> AlVal {
                                                                              return al_or(
                                                                                (!(al_is_null(xa_sb_has_p("rt_b_secret_slot_tls13_seal", rt_names)))),
                                                                                [&]() -> AlVal {
                                                                                  return al_or(
                                                                                    (!(al_is_null(xa_sb_has_p("rt_b_secret_slot_tls13_open", rt_names)))),
                                                                                    [&]() -> AlVal {
                                                                                      return al_or(
                                                                                        (!(al_is_null(xa_sb_has_p("rt_b_secret_slot_quic_1rtt_seal_into", rt_names)))),
                                                                                        [&]() -> AlVal {
                                                                                          return al_or(
                                                                                            (!(al_is_null(xa_sb_has_p("rt_fbip_secret_slot_quic_1rtt_seal_into", rt_names)))),
                                                                                            [&]() -> AlVal {
                                                                                              return al_or(
                                                                                                (!(al_is_null(xa_sb_has_p("rt_b_secret_slot_quic_1rtt_open_into", rt_names)))),
                                                                                                [&]() -> AlVal {
                                                                                                  return al_or(
                                                                                                    (!(al_is_null(xa_sb_has_p("rt_fbip_secret_slot_quic_1rtt_open_into", rt_names)))),
                                                                                                    [&]() -> AlVal {
                                                                                                      return al_or(
                                                                                                        (!(al_is_null(xa_sb_has_p("rt_b_secret_slot_aes128_ecb", rt_names)))),
                                                                                                        [&]() -> AlVal {
                                                                                                          return al_or(
                                                                                                            (!(al_is_null(xa_sb_has_p("rt_b_secret_slot_hmac_into", rt_names)))),
                                                                                                            [&]() -> AlVal {
                                                                                                              return al_or(
                                                                                                                (!(al_is_null(xa_sb_has_p("rt_b_secret_slot_hkdf_expand", rt_names)))),
                                                                                                                [&]() -> AlVal {
                                                                                                                  return al_or(
                                                                                                                    (!(al_is_null(xa_sb_has_p("rt_b_bytes_sha512", rt_names)))),
                                                                                                                    [&]() -> AlVal {
                                                                                                                      return al_or(
                                                                                                                        (!(al_is_null(xa_sb_has_p("rt_b_bytes_sha384", rt_names)))),
                                                                                                                        [&]() -> AlVal {
                                                                                                                          return al_or(
                                                                                                                            (!(al_is_null(xa_sb_has_p("rt_b_i32_vec_argon2_fill_block", rt_names)))),
                                                                                                                            [&]() -> AlVal {
                                                                                                                              return al_or(
                                                                                                                                (!(al_is_null(xa_sb_has_p("rt_fbip_i32_vec_argon2_fill_block", rt_names)))),
                                                                                                                                [&]() -> AlVal {
                                                                                                                                  return al_or(
                                                                                                                                    (!(al_is_null(xa_sb_has_p("rt_w1d_aead_hw_flags", rt_names)))),
                                                                                                                                    [&]() -> AlVal {
                                                                                                                                      return al_or(
                                                                                                                                        (!(al_is_null(xa_sb_has_p("rt_w1d_pqc_hw_flags", rt_names)))),
                                                                                                                                        [&]() -> AlVal {
                                                                                                                                          return xa_rt_aead_simd_needed_p(rt_names);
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
              );
            }
          );
        }
      );
    }
  );
}

/// Emit all x86-64 hardware AEAD leaves as an xa-asm IR list (constants materialized via instructions).
[[nodiscard]] AlVal xa_rt_aead_x64_ir() {
  return xa_append_fast(
    al_reverse([&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = nullptr;
      [[maybe_unused]] const auto _x_th_2 = xa_rt_aead_probe_onto(_x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_rt_aead_ecb_onto(_x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_rt_aead_gcm128_onto(_x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_rt_aead_gcm256_onto(_x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_rt_aead_chacha20_onto(_x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_rt_sha512_probe_onto(_x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_rt_sha512_blocks_onto(_x_th_7);
      [[maybe_unused]] const auto _x_th_9 = xa_rt_pqc_probe_onto(_x_th_8);
      [[maybe_unused]] const auto _x_th_10 = xa_rt_keccak1x_onto(_x_th_9);
      [[maybe_unused]] const auto _x_th_11 = xa_rt_keccak4x_onto(_x_th_10);
      [[maybe_unused]] const auto _x_th_12 = xa_rt_ntt_avx2_onto(_x_th_11);
      return xa_rt_pqmul_avx2_onto(_x_th_12);
    }()),
    xa_rt_aead_simd_x64_ir()
  );
}

/// Emit `adcx` (pfx 102) or `adox` (pfx 243) `r64 dst, r64 src`.
// local
[[nodiscard]] AlVal xa_ecc_adx(auto acc, auto pfx, auto dst, auto src) {
  return xa_aead_emit_bytes(
    acc,
    al_list(
      pfx,
      (int64_t{72} + ((dst >= int64_t{8}) ? int64_t{4} : int64_t{0}) + ((src >= int64_t{8}) ? int64_t{1} : int64_t{0})),
      int64_t{15},
      int64_t{56},
      int64_t{246},
      xa_md_modrm(dst, src)
    )
  );
}

/// Emit a REX.W group-1 `op r64, imm8` (ext 5 = sub, 3 = sbb; imm sign-extended).
// local
[[nodiscard]] AlVal xa_ecc_grp1_i8(auto acc, auto ext, auto r, auto imm) {
  return xa_aead_emit_bytes(
    acc,
    al_list(
      (int64_t{72} + ((r >= int64_t{8}) ? int64_t{1} : int64_t{0})),
      int64_t{131},
      (int64_t{192} + (ext * int64_t{8}) + al_mod(r, int64_t{8})),
      (imm & int64_t{255})
    )
  );
}

/// Emit `cmovc r64 dst, r64 src`.
// local
[[nodiscard]] AlVal xa_ecc_cmovc(auto acc, auto dst, auto src) {
  return xa_aead_emit_bytes(
    acc,
    al_list(
      (int64_t{72} + ((dst >= int64_t{8}) ? int64_t{4} : int64_t{0}) + ((src >= int64_t{8}) ? int64_t{1} : int64_t{0})),
      int64_t{15},
      int64_t{66},
      xa_md_modrm(dst, src)
    )
  );
}

/// One product row i >= 1: t[i..i+4) += a * b_i with t[i+4] fresh (rcx, rbp scratch, rax zeroed with the flags).
// local
[[nodiscard]] AlVal xa_ecc_row(auto acc, auto i, auto bb) {
  const auto t = (int64_t{8} + i);
  const auto a0 = xa_asm(
    xa_aead_ldq(acc, int64_t{2}, bb, (int64_t{8} * i)),
    xor_rr(int64_t{0}, int64_t{0})
  );
  const auto a1 = xa_ecc_adx(
    xa_ecc_adx(
      xa_aead_mulx_m(a0, int64_t{5}, int64_t{1}, int64_t{6}, int64_t{0}),
      int64_t{102},
      t,
      int64_t{1}
    ),
    int64_t{243},
    (t + int64_t{1}),
    int64_t{5}
  );
  const auto a2 = xa_ecc_adx(
    xa_ecc_adx(
      xa_aead_mulx_m(a1, int64_t{5}, int64_t{1}, int64_t{6}, int64_t{8}),
      int64_t{102},
      (t + int64_t{1}),
      int64_t{1}
    ),
    int64_t{243},
    (t + int64_t{2}),
    int64_t{5}
  );
  const auto a3 = xa_ecc_adx(
    xa_ecc_adx(
      xa_aead_mulx_m(a2, int64_t{5}, int64_t{1}, int64_t{6}, int64_t{16}),
      int64_t{102},
      (t + int64_t{2}),
      int64_t{1}
    ),
    int64_t{243},
    (t + int64_t{3}),
    int64_t{5}
  );
  return xa_ecc_adx(
    xa_ecc_adx(
      xa_ecc_adx(
        xa_aead_mulx_m(a3, (t + int64_t{4}), int64_t{1}, int64_t{6}, int64_t{24}),
        int64_t{102},
        (t + int64_t{3}),
        int64_t{1}
      ),
      int64_t{243},
      (t + int64_t{4}),
      int64_t{0}
    ),
    int64_t{102},
    (t + int64_t{4}),
    int64_t{0}
  );
}

/// t[0..8) in r8..r15 = [rsi] * [bb] (bb = rbx for a product, rsi for a square).
// local
[[nodiscard]] AlVal xa_ecc_prod(auto acc, auto bb) {
  const auto a0 = xa_aead_mulx_m(
    xa_aead_ldq(acc, int64_t{2}, bb, int64_t{0}),
    int64_t{9},
    int64_t{8},
    int64_t{6},
    int64_t{0}
  );
  const auto a1 = xa_asm(
    xa_aead_mulx_m(a0, int64_t{10}, int64_t{1}, int64_t{6}, int64_t{8}),
    add_rr(int64_t{9}, int64_t{1})
  );
  const auto a2 = xa_asm(
    xa_aead_mulx_m(a1, int64_t{11}, int64_t{1}, int64_t{6}, int64_t{16}),
    adc_rr(int64_t{10}, int64_t{1})
  );
  const auto a3 = xa_aead_adc_ri8(
    xa_asm(
      xa_aead_mulx_m(a2, int64_t{12}, int64_t{1}, int64_t{6}, int64_t{24}),
      adc_rr(int64_t{11}, int64_t{1})
    ),
    int64_t{12},
    int64_t{0}
  );
  return xa_ecc_row(xa_ecc_row(xa_ecc_row(a3, int64_t{1}, bb), int64_t{2}, bb), int64_t{3}, bb);
}

/// t[0..8) in r8..r15 = [rsi]^2: the six cross products on the adcx / adox chains, doubled, plus the four squares
/// (rcx, rbp, rbx scratch).
// local
[[nodiscard]] AlVal xa_ecc_sqr(auto acc) {
  const auto a0 = xa_aead_mulx_m(
    xa_aead_mulx_m(
      xa_aead_ldq(acc, int64_t{2}, int64_t{6}, int64_t{0}),
      int64_t{10},
      int64_t{9},
      int64_t{6},
      int64_t{8}
    ),
    int64_t{11},
    int64_t{1},
    int64_t{6},
    int64_t{16}
  );
  const auto a1 = xa_asm(
    xa_aead_mulx_m(
      xa_asm(a0, xor_rr(int64_t{0}, int64_t{0}), adc_rr(int64_t{10}, int64_t{1})),
      int64_t{12},
      int64_t{5},
      int64_t{6},
      int64_t{24}
    ),
    mov_rm(int64_t{2}, int64_t{6}, int64_t{8}),
    adc_rr(int64_t{11}, int64_t{5})
  );
  const auto a2 = xa_ecc_adx(
    xa_ecc_adx(
      xa_aead_mulx_m(
        xa_asm(xa_aead_adc_ri8(a1, int64_t{12}, int64_t{0}), xor_rr(int64_t{13}, int64_t{13})),
        int64_t{5},
        int64_t{1},
        int64_t{6},
        int64_t{16}
      ),
      int64_t{102},
      int64_t{11},
      int64_t{1}
    ),
    int64_t{243},
    int64_t{12},
    int64_t{5}
  );
  const auto a3 = xa_ecc_adx(
    xa_ecc_adx(
      xa_asm(
        xa_aead_mulx_m(a2, int64_t{5}, int64_t{1}, int64_t{6}, int64_t{24}),
        mov_rm(int64_t{2}, int64_t{6}, int64_t{16})
      ),
      int64_t{102},
      int64_t{12},
      int64_t{1}
    ),
    int64_t{243},
    int64_t{13},
    int64_t{5}
  );
  const auto a4 = xa_asm(
    xa_aead_mulx_m(
      xa_aead_adc_ri8(a3, int64_t{13}, int64_t{0}),
      int64_t{14},
      int64_t{1},
      int64_t{6},
      int64_t{24}
    ),
    mov_rm(int64_t{2}, int64_t{6}, int64_t{0}),
    xor_rr(int64_t{15}, int64_t{15})
  );
  const auto a5 = xa_ecc_adx(
    xa_ecc_adx(
      xa_ecc_adx(
        xa_ecc_adx(a4, int64_t{102}, int64_t{9}, int64_t{9}),
        int64_t{243},
        int64_t{13},
        int64_t{1}
      ),
      int64_t{102},
      int64_t{10},
      int64_t{10}
    ),
    int64_t{243},
    int64_t{14},
    int64_t{15}
  );
  const auto a6 = xa_ecc_adx(
    xa_ecc_adx(
      xa_ecc_adx(
        xa_asm(
          xa_aead_mulx(a5, int64_t{5}, int64_t{8}, int64_t{2}),
          mov_rm(int64_t{2}, int64_t{6}, int64_t{8})
        ),
        int64_t{102},
        int64_t{11},
        int64_t{11}
      ),
      int64_t{243},
      int64_t{9},
      int64_t{5}
    ),
    int64_t{102},
    int64_t{12},
    int64_t{12}
  );
  const auto a7 = xa_ecc_adx(
    xa_ecc_adx(
      xa_ecc_adx(
        xa_asm(
          xa_aead_mulx(a6, int64_t{3}, int64_t{1}, int64_t{2}),
          mov_rm(int64_t{2}, int64_t{6}, int64_t{16})
        ),
        int64_t{102},
        int64_t{13},
        int64_t{13}
      ),
      int64_t{243},
      int64_t{10},
      int64_t{1}
    ),
    int64_t{102},
    int64_t{14},
    int64_t{14}
  );
  const auto a8 = xa_ecc_adx(
    xa_ecc_adx(
      xa_ecc_adx(
        xa_ecc_adx(
          xa_asm(
            xa_aead_mulx(a7, int64_t{5}, int64_t{1}, int64_t{2}),
            mov_rm(int64_t{2}, int64_t{6}, int64_t{24})
          ),
          int64_t{243},
          int64_t{11},
          int64_t{3}
        ),
        int64_t{102},
        int64_t{15},
        int64_t{15}
      ),
      int64_t{243},
      int64_t{12},
      int64_t{1}
    ),
    int64_t{243},
    int64_t{13},
    int64_t{5}
  );
  return xa_ecc_adx(
    xa_ecc_adx(
      xa_aead_mulx(a8, int64_t{3}, int64_t{1}, int64_t{2}),
      int64_t{243},
      int64_t{14},
      int64_t{1}
    ),
    int64_t{243},
    int64_t{15},
    int64_t{3}
  );
}

/// Store r(base)..r(base + 3) to [rdi].
// local
[[nodiscard]] AlVal xa_ecc_store4(auto acc, auto base) {
  return xa_aead_stq(
    xa_aead_stq(
      xa_aead_stq(
        xa_aead_stq(acc, int64_t{7}, int64_t{0}, base),
        int64_t{7},
        int64_t{8},
        (base + int64_t{1})
      ),
      int64_t{7},
      int64_t{16},
      (base + int64_t{2})
    ),
    int64_t{7},
    int64_t{24},
    (base + int64_t{3})
  );
}

/// [rdi] = r8..r11 + 38 r12..r15, folded below 2^256.
// local
[[nodiscard]] AlVal xa_ecc_red25519(auto acc) {
  const auto a0 = xa_asm(acc, mov_ri(int64_t{2}, int64_t{38}), xor_rr(int64_t{0}, int64_t{0}));
  const auto a1 = xa_ecc_adx(
    xa_ecc_adx(
      xa_aead_mulx(a0, int64_t{5}, int64_t{1}, int64_t{12}),
      int64_t{102},
      int64_t{8},
      int64_t{1}
    ),
    int64_t{243},
    int64_t{9},
    int64_t{5}
  );
  const auto a2 = xa_ecc_adx(
    xa_ecc_adx(
      xa_aead_mulx(a1, int64_t{5}, int64_t{1}, int64_t{13}),
      int64_t{102},
      int64_t{9},
      int64_t{1}
    ),
    int64_t{243},
    int64_t{10},
    int64_t{5}
  );
  const auto a3 = xa_ecc_adx(
    xa_ecc_adx(
      xa_aead_mulx(a2, int64_t{5}, int64_t{1}, int64_t{14}),
      int64_t{102},
      int64_t{10},
      int64_t{1}
    ),
    int64_t{243},
    int64_t{11},
    int64_t{5}
  );
  const auto a4 = xa_ecc_adx(
    xa_ecc_adx(
      xa_ecc_adx(
        xa_aead_mulx(a3, int64_t{12}, int64_t{1}, int64_t{15}),
        int64_t{102},
        int64_t{11},
        int64_t{1}
      ),
      int64_t{243},
      int64_t{12},
      int64_t{0}
    ),
    int64_t{102},
    int64_t{12},
    int64_t{0}
  );
  const auto a5 = xa_asm(
    xa_aead_mulx(a4, int64_t{5}, int64_t{1}, int64_t{12}),
    add_rr(int64_t{8}, int64_t{1}),
    adc_rr(int64_t{9}, int64_t{0}),
    adc_rr(int64_t{10}, int64_t{0}),
    adc_rr(int64_t{11}, int64_t{0}),
    sbb_rr(int64_t{1}, int64_t{1}),
    and_ri(int64_t{1}, int64_t{38}),
    add_rr(int64_t{8}, int64_t{1})
  );
  return xa_ecc_store4(a5, int64_t{8});
}

/// One Montgomery step on t[i] = m: t += m p 2^(64 i) (p = 2^256 - 2^224 + 2^192 + 2^96 - 1, rsi = p[3]),
/// deferring the carry out of t[i+4] into dead register r(8+i) (for i < 3) or rbx (i = 3) — zero adc0 tail.
// local
[[nodiscard]] AlVal xa_ecc_pstep(auto acc, auto i) {
  const auto t = (int64_t{8} + i);
  const auto c = al_if((i == int64_t{3}), [&]() { return int64_t{3}; }, [&]() { return t; });
  const auto a0 = xa_asm(
    xa_aead_mulx(xa_asm(acc, mov_rr(int64_t{2}, t)), int64_t{5}, int64_t{1}, int64_t{6}),
    mov_rr(int64_t{0}, t),
    shl_ri(int64_t{0}, int64_t{32}),
    shr_ri(int64_t{2}, int64_t{32})
  );
  const auto a1 = al_if((i == int64_t{3}), [&]() { return a0; }, [&]() { return xa_asm(a0, xor_rr(t, t)); });
  return xa_aead_adc_ri8(
    xa_asm(
      a1,
      add_rr((t + int64_t{1}), int64_t{0}),
      adc_rr((t + int64_t{2}), int64_t{2}),
      adc_rr((t + int64_t{3}), int64_t{1}),
      adc_rr((t + int64_t{4}), int64_t{5})
    ),
    c,
    int64_t{0}
  );
}

/// Reduce `r8..r15 * 2^-256 mod p` into canonical `r12..r15` (four deferred-carry steps, 4-op fold, cmovc sub p).
// local
[[nodiscard]] AlVal xa_ecc_redp256_reg(auto acc) {
  const auto a0 = xa_asm(acc, mov_ri(int64_t{6}, int64_t{-4294967295LL}), xor_rr(int64_t{3}, int64_t{3}));
  const auto a1 = xa_ecc_pstep(
    xa_ecc_pstep(xa_ecc_pstep(xa_ecc_pstep(a0, int64_t{0}), int64_t{1}), int64_t{2}),
    int64_t{3}
  );
  const auto a2 = xa_asm(
    xa_aead_adc_ri8(
      xa_asm(
        a1,
        add_rr(int64_t{13}, int64_t{8}),
        adc_rr(int64_t{14}, int64_t{9}),
        adc_rr(int64_t{15}, int64_t{10})
      ),
      int64_t{3},
      int64_t{0}
    ),
    mov_rr(int64_t{8}, int64_t{12}),
    mov_rr(int64_t{9}, int64_t{13}),
    mov_rr(int64_t{10}, int64_t{14}),
    mov_rr(int64_t{11}, int64_t{15}),
    mov_ri(int64_t{0}, int64_t{4294967295LL})
  );
  const auto a3 = xa_ecc_grp1_i8(
    xa_asm(
      xa_ecc_grp1_i8(a2, int64_t{5}, int64_t{12}, int64_t{-1}),
      sbb_rr(int64_t{13}, int64_t{0})
    ),
    int64_t{3},
    int64_t{14},
    int64_t{0}
  );
  const auto a4 = xa_ecc_grp1_i8(
    xa_asm(a3, sbb_rr(int64_t{15}, int64_t{6})),
    int64_t{3},
    int64_t{3},
    int64_t{0}
  );
  return xa_ecc_cmovc(
    xa_ecc_cmovc(
      xa_ecc_cmovc(xa_ecc_cmovc(a4, int64_t{12}, int64_t{8}), int64_t{13}, int64_t{9}),
      int64_t{14},
      int64_t{10}
    ),
    int64_t{15},
    int64_t{11}
  );
}

/// [rdi] = r8..r15 * 2^-256 mod p, canonical.
// local
[[nodiscard]] AlVal xa_ecc_redp256(auto acc) {
  return xa_ecc_store4(xa_ecc_redp256_reg(acc), int64_t{12});
}

/// Reduction for field f (0 = 2^255 - 19, 1 = P-256).
// local
[[nodiscard]] AlVal xa_ecc_red(auto acc, auto f) {
  if (f == int64_t{0}) {
    return xa_ecc_red25519(acc);
  } else {
    return xa_ecc_redp256(acc);
  }
}

/// Zero the scratch GPRs, restore rbx, rbp, r12..r15 and return 1.
// local
[[nodiscard]] AlVal xa_ecc_exit(auto acc) {
  return xa_asm(
    acc,
    xor_rr(int64_t{1}, int64_t{1}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{6}, int64_t{6}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{11}, int64_t{11}),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{5}),
    pop(int64_t{3}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

/// Emit `lbl(rdi = d, rsi = a, rdx = b)`: d = a * b in field f.
// local
[[nodiscard]] AlVal xa_rt_ecc_mul_onto(auto acc, auto lbl, auto f) {
  const auto a0 = xa_asm(
    acc,
    label(lbl),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    mov_rr(int64_t{3}, int64_t{2})
  );
  return xa_ecc_exit(xa_ecc_red(xa_ecc_prod(a0, int64_t{3}), f));
}

/// Emit `lbl(rdi = d, rsi = a, rdx = n)`: d = a^(2^n) in field f (n >= 1 squarings; the public count lives at [rsp]).
// local
[[nodiscard]] AlVal xa_rt_ecc_sq_onto(auto acc, auto lbl, auto f) {
  const auto lp = al_cat(".L", lbl, "_lp");
  const auto a0 = xa_asm(
    acc,
    label(lbl),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    push(int64_t{2}),
    label(lp)
  );
  const auto a1 = xa_ecc_red(xa_ecc_sqr(a0), f);
  return xa_ecc_exit(
    xa_asm(
      a1,
      mov_rr(int64_t{6}, int64_t{7}),
      mov_rm(int64_t{0}, int64_t{4}, int64_t{0}),
      sub_ri(int64_t{0}, int64_t{1}),
      mov_mr(int64_t{4}, int64_t{0}, int64_t{0}),
      jcc("ne", lp),
      pop(int64_t{0}),
      xor_rr(int64_t{0}, int64_t{0})
    )
  );
}

/// Load [rsi] into r8..r11 and add (sub-p nil) or subtract [rdx] with the carry chain.
// local
[[nodiscard]] AlVal xa_ecc_load_op(auto acc, auto sub_p) {
  const auto a0 = xa_aead_ldq(
    xa_aead_ldq(
      xa_aead_ldq(
        xa_aead_ldq(acc, int64_t{8}, int64_t{6}, int64_t{0}),
        int64_t{9},
        int64_t{6},
        int64_t{8}
      ),
      int64_t{10},
      int64_t{6},
      int64_t{16}
    ),
    int64_t{11},
    int64_t{6},
    int64_t{24}
  );
  return xa_aead_gm(
    xa_aead_gm(
      xa_aead_gm(
        xa_aead_gm(
          a0,
          al_if(al_truthy(sub_p), [&]() { return sexp(int64_t{43}); }, [&]() { return sexp(int64_t{3}); }),
          int64_t{8},
          int64_t{2},
          int64_t{0},
          nullptr
        ),
        al_if(al_truthy(sub_p), [&]() { return sexp(int64_t{27}); }, [&]() { return sexp(int64_t{19}); }),
        int64_t{9},
        int64_t{2},
        int64_t{8},
        nullptr
      ),
      al_if(al_truthy(sub_p), [&]() { return sexp(int64_t{27}); }, [&]() { return sexp(int64_t{19}); }),
      int64_t{10},
      int64_t{2},
      int64_t{16},
      nullptr
    ),
    al_if(al_truthy(sub_p), [&]() { return sexp(int64_t{27}); }, [&]() { return sexp(int64_t{19}); }),
    int64_t{11},
    int64_t{2},
    int64_t{24},
    nullptr
  );
}

/// Fold the carry (add) or borrow (sub) of r8..r11 twice as +-38 (GF(2^255 - 19), result below 2^256).
// local
[[nodiscard]] AlVal xa_ecc_fold38(auto acc, auto sub_p) {
  const auto e = (al_truthy(sub_p) ? int64_t{3} : int64_t{2});
  const auto a0 = xa_asm(acc, sbb_rr(int64_t{0}, int64_t{0}), and_ri(int64_t{0}, int64_t{38}));
  const auto a1 = al_if(al_truthy(sub_p), [&]() { return xa_asm(a0, sub_rr(int64_t{8}, int64_t{0})); }, [&]() { return xa_asm(a0, add_rr(int64_t{8}, int64_t{0})); });
  const auto a2 = xa_ecc_grp1_i8(
    xa_ecc_grp1_i8(
      xa_ecc_grp1_i8(a1, e, int64_t{9}, int64_t{0}),
      e,
      int64_t{10},
      int64_t{0}
    ),
    e,
    int64_t{11},
    int64_t{0}
  );
  const auto a3 = xa_asm(a2, sbb_rr(int64_t{0}, int64_t{0}), and_ri(int64_t{0}, int64_t{38}));
  if (al_truthy(sub_p)) {
    return xa_asm(a3, sub_rr(int64_t{8}, int64_t{0}));
  } else {
    return xa_asm(a3, add_rr(int64_t{8}, int64_t{0}));
  }
}

/// With rax = 0 (keep) or -1 (add p): r8..r11 += p & rax (rcx, rdx clobbered).
// local
[[nodiscard]] AlVal xa_ecc_addp_mask(auto acc) {
  return xa_asm(
    acc,
    mov_ri(int64_t{1}, int64_t{4294967295LL}),
    mov_ri(int64_t{2}, int64_t{-4294967295LL}),
    and_rr(int64_t{1}, int64_t{0}),
    and_rr(int64_t{2}, int64_t{0}),
    add_rr(int64_t{8}, int64_t{0}),
    adc_rr(int64_t{9}, int64_t{1}),
    adc_rr(int64_t{10}, int64_t{6}),
    adc_rr(int64_t{11}, int64_t{2})
  );
}

/// Core add / sub body on `[rsi]` and `[rdx]` into `[rdi]` in field f (clobbers rax, rcx, rdx, rsi, r8..r11).
// local
[[nodiscard]] AlVal xa_ecc_addsub_body(auto acc, auto f, auto sub_p) {
  const auto a0 = xa_asm(acc, xor_rr(int64_t{0}, int64_t{0}));
  const auto a1 = xa_ecc_load_op(a0, sub_p);
  const auto a2 = [&]() -> AlVal {
    if (f == int64_t{0}) {
      return xa_ecc_fold38(a1, sub_p);
    } else if (al_truthy(sub_p)) {
      return xa_ecc_addp_mask(xa_asm(a1, sbb_rr(int64_t{0}, int64_t{0}), xor_rr(int64_t{6}, int64_t{6})));
    } else {
      return xa_ecc_addp_mask(
        xa_ecc_grp1_i8(
          xa_asm(
            xa_ecc_grp1_i8(
              xa_asm(
                a1,
                adc_rr(int64_t{0}, int64_t{0}),
                mov_ri(int64_t{1}, int64_t{4294967295LL}),
                mov_ri(int64_t{2}, int64_t{-4294967295LL}),
                xor_rr(int64_t{6}, int64_t{6})
              ),
              int64_t{5},
              int64_t{8},
              int64_t{-1}
            ),
            sbb_rr(int64_t{9}, int64_t{1}),
            sbb_rr(int64_t{10}, int64_t{6}),
            sbb_rr(int64_t{11}, int64_t{2})
          ),
          int64_t{3},
          int64_t{0},
          int64_t{0}
        )
      );
    }
  }();
  return xa_ecc_store4(a2, int64_t{8});
}

/// Emit `lbl(rdi = d, rsi = a, rdx = b)`: d = a + b (sub-p nil) or a - b in field f; caller-saved registers only.
// local
[[nodiscard]] AlVal xa_rt_ecc_addsub_onto(auto acc, auto lbl, auto f, auto sub_p) {
  return xa_asm(
    xa_ecc_addsub_body(xa_asm(acc, label(lbl)), f, sub_p),
    xor_rr(int64_t{1}, int64_t{1}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{6}, int64_t{6}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{11}, int64_t{11}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

/// Emit `vmovq xmm_dst, r64_src` (VEX.66.0F.W1 6E /r).
// local
[[nodiscard]] AlVal xa_ecc_vmovq(auto acc, auto xmm, auto gpr) {
  return xa_aead_emit_bytes(
    acc,
    al_list(
      int64_t{196},
      (((xmm >= int64_t{8}) ? int64_t{0} : int64_t{128}) + int64_t{64} + ((gpr >= int64_t{8}) ? int64_t{0} : int64_t{32}) + int64_t{1}),
      int64_t{249},
      int64_t{110},
      xa_md_modrm(xmm, gpr)
    )
  );
}

/// Load the address of operand `op` (int = rsp+op, (p . off) = [rsp+po]+off, (q . off) = [rsp+qo]+off) into `reg`.
// local
[[nodiscard]] AlVal xa_ecc_addr(auto acc, auto reg, auto op, auto po, auto qo) {
  if (!al_is_pair(op)) {
    return xa_asm(acc, lea_rm(reg, int64_t{4}, op));
  } else {
    const auto so = al_if(al_eq(al_head(op), al_sym("p")), [&]() { return po; }, [&]() { return qo; });
    const auto d = al_tail(op);
    const auto a0 = xa_asm(acc, mov_rm(reg, int64_t{4}, so));
    if (d == int64_t{0}) {
      return a0;
    } else {
      return xa_asm(a0, add_ri(reg, d));
    }
  }
}

/// Conditional subtract P-256 from `(rax : r8..r11)` after an addition (clobbers rax, rcx, rdx, rsi).
// local
[[nodiscard]] AlVal xa_ecc_p256_csub(auto acc) {
  return xa_ecc_addp_mask(
    xa_ecc_grp1_i8(
      xa_asm(
        xa_ecc_grp1_i8(
          xa_asm(
            acc,
            adc_rr(int64_t{0}, int64_t{0}),
            mov_ri(int64_t{1}, int64_t{4294967295LL}),
            mov_ri(int64_t{2}, int64_t{-4294967295LL}),
            xor_rr(int64_t{6}, int64_t{6})
          ),
          int64_t{5},
          int64_t{8},
          int64_t{-1}
        ),
        sbb_rr(int64_t{9}, int64_t{1}),
        sbb_rr(int64_t{10}, int64_t{6}),
        sbb_rr(int64_t{11}, int64_t{2})
      ),
      int64_t{3},
      int64_t{0},
      int64_t{0}
    )
  );
}

/// Double `r8..r11` modulo P-256 in registers (zero memory traffic; preserves r12..r15).
// local
[[nodiscard]] AlVal xa_ecc_p256_dbl_reg(auto acc) {
  return xa_ecc_p256_csub(
    xa_asm(
      acc,
      xor_rr(int64_t{0}, int64_t{0}),
      add_rr(int64_t{8}, int64_t{8}),
      adc_rr(int64_t{9}, int64_t{9}),
      adc_rr(int64_t{10}, int64_t{10}),
      adc_rr(int64_t{11}, int64_t{11})
    )
  );
}

/// Copy `r12..r15` into `r8..r11` (zero-latency mov-elimination on Zen 4).
// local
[[nodiscard]] AlVal xa_ecc_mv12_8(auto acc) {
  return xa_asm(
    acc,
    mov_rr(int64_t{8}, int64_t{12}),
    mov_rr(int64_t{9}, int64_t{13}),
    mov_rr(int64_t{10}, int64_t{14}),
    mov_rr(int64_t{11}, int64_t{15})
  );
}

/// Emit one fused field operation (mul / sqr / add / sub / copy / dbl / mul-dbl / sqr-dbl3 / mul-dbl48 / mul-mul3).
// local
[[nodiscard]] AlVal xa_ecc_emit_op(auto acc, auto f, auto po, auto qo, auto ins) {
  const auto k = al_head(ins);
  const auto d = al_nth(int64_t{1}, ins);
  const auto a = al_nth(int64_t{2}, ins);
  if (al_eq(k, al_sym("mul"))) {
    const auto a0 = xa_ecc_addr(
      xa_ecc_addr(xa_ecc_addr(acc, int64_t{7}, d, po, qo), int64_t{6}, a, po, qo),
      int64_t{3},
      al_nth(int64_t{3}, ins),
      po,
      qo
    );
    return xa_ecc_red(xa_ecc_prod(a0, int64_t{3}), f);
  } else if (al_eq(k, al_sym("sqr"))) {
    const auto a0 = xa_ecc_addr(xa_ecc_addr(acc, int64_t{7}, d, po, qo), int64_t{6}, a, po, qo);
    return xa_ecc_red(xa_ecc_sqr(a0), f);
  } else if (al_eq(k, al_sym("copy"))) {
    const auto a0 = xa_ecc_addr(xa_ecc_addr(acc, int64_t{7}, d, po, qo), int64_t{6}, a, po, qo);
    return xa_ecc_store4(
      xa_aead_ldq(
        xa_aead_ldq(
          xa_aead_ldq(
            xa_aead_ldq(a0, int64_t{8}, int64_t{6}, int64_t{0}),
            int64_t{9},
            int64_t{6},
            int64_t{8}
          ),
          int64_t{10},
          int64_t{6},
          int64_t{16}
        ),
        int64_t{11},
        int64_t{6},
        int64_t{24}
      ),
      int64_t{8}
    );
  } else if (al_eq(k, al_sym("dbl"))) {
    const auto a0 = xa_ecc_addr(xa_ecc_addr(acc, int64_t{7}, d, po, qo), int64_t{6}, a, po, qo);
    const auto a1 = xa_aead_ldq(
      xa_aead_ldq(
        xa_aead_ldq(
          xa_aead_ldq(a0, int64_t{8}, int64_t{6}, int64_t{0}),
          int64_t{9},
          int64_t{6},
          int64_t{8}
        ),
        int64_t{10},
        int64_t{6},
        int64_t{16}
      ),
      int64_t{11},
      int64_t{6},
      int64_t{24}
    );
    return xa_ecc_store4(xa_ecc_p256_dbl_reg(a1), int64_t{8});
  } else if (al_eq(k, al_sym("mul-dbl"))) {
    const auto a0 = xa_ecc_addr(
      xa_ecc_addr(xa_ecc_addr(acc, int64_t{7}, d, po, qo), int64_t{6}, a, po, qo),
      int64_t{3},
      al_nth(int64_t{3}, ins),
      po,
      qo
    );
    const auto a1 = xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_prod(a0, int64_t{3})));
    return xa_ecc_store4(xa_ecc_p256_dbl_reg(a1), int64_t{8});
  } else if (al_eq(k, al_sym("sqr-dbl3"))) {
    const auto a0 = xa_ecc_addr(xa_ecc_addr(acc, int64_t{7}, d, po, qo), int64_t{6}, a, po, qo);
    const auto a1 = xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_sqr(a0)));
    return xa_ecc_store4(
      xa_ecc_p256_dbl_reg(xa_ecc_p256_dbl_reg(xa_ecc_p256_dbl_reg(a1))),
      int64_t{8}
    );
  } else if (al_eq(k, al_sym("mul-dbl48"))) {
    const auto a0 = xa_ecc_addr(
      xa_ecc_addr(xa_ecc_addr(acc, int64_t{7}, d, po, qo), int64_t{6}, a, po, qo),
      int64_t{3},
      al_nth(int64_t{3}, ins),
      po,
      qo
    );
    const auto a1 = xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_prod(a0, int64_t{3})));
    const auto a2 = xa_ecc_store4(xa_ecc_p256_dbl_reg(xa_ecc_p256_dbl_reg(a1)), int64_t{8});
    return xa_ecc_store4(
      xa_ecc_addr(xa_ecc_p256_dbl_reg(a2), int64_t{7}, al_nth(int64_t{4}, ins), po, qo),
      int64_t{8}
    );
  } else if (al_eq(k, al_sym("mul-mul3"))) {
    const auto a0 = xa_ecc_addr(
      xa_ecc_addr(xa_ecc_addr(acc, int64_t{7}, d, po, qo), int64_t{6}, a, po, qo),
      int64_t{3},
      al_nth(int64_t{3}, ins),
      po,
      qo
    );
    const auto a1 = xa_ecc_p256_dbl_reg(xa_ecc_mv12_8(xa_ecc_redp256_reg(xa_ecc_prod(a0, int64_t{3}))));
    const auto a2 = xa_ecc_p256_csub(
      xa_asm(
        a1,
        xor_rr(int64_t{0}, int64_t{0}),
        add_rr(int64_t{8}, int64_t{12}),
        adc_rr(int64_t{9}, int64_t{13}),
        adc_rr(int64_t{10}, int64_t{14}),
        adc_rr(int64_t{11}, int64_t{15})
      )
    );
    return xa_ecc_store4(a2, int64_t{8});
  } else {
    const auto a0 = xa_ecc_addr(
      xa_ecc_addr(xa_ecc_addr(acc, int64_t{7}, d, po, qo), int64_t{6}, a, po, qo),
      int64_t{2},
      al_nth(int64_t{3}, ins),
      po,
      qo
    );
    return xa_ecc_addsub_body(a0, f, al_eq(k, al_sym("sub")));
  }
}

/// Emit a sequence of fused field operations in field `f`.
// local
[[nodiscard]] AlVal xa_ecc_run_seq(auto acc, auto f, auto po, auto qo, auto ops) {
  if (al_is_null(ops)) {
    return acc;
  } else {
    return xa_ecc_run_seq(xa_ecc_emit_op(acc, f, po, qo, al_head(ops)), f, po, qo, al_tail(ops));
  }
}

/// Constant-time scalar swap of four 64-bit lanes between `[rsp + oa]` and `[rsp + ob]` masked by `rax`.
// local
[[nodiscard]] AlVal xa_ecc_cswap4(auto acc, auto oa, auto ob, auto k) {
  if (k == int64_t{32}) {
    return acc;
  } else {
    return xa_ecc_cswap4(
      xa_aead_stq(
        xa_aead_stq(
          xa_asm(
            xa_aead_ldq(
              xa_aead_ldq(acc, int64_t{8}, int64_t{4}, (oa + k)),
              int64_t{9},
              int64_t{4},
              (ob + k)
            ),
            mov_rr(int64_t{10}, int64_t{8}),
            xor_rr(int64_t{10}, int64_t{9}),
            and_rr(int64_t{10}, int64_t{0}),
            xor_rr(int64_t{8}, int64_t{10}),
            xor_rr(int64_t{9}, int64_t{10})
          ),
          int64_t{4},
          (oa + k),
          int64_t{8}
        ),
        int64_t{4},
        (ob + k),
        int64_t{9}
      ),
      oa,
      ob,
      (k + int64_t{8})
    );
  }
}

/// Constant-time scalar swap of 32-byte stack slots `[rsp + oa]` and `[rsp + ob]` when `bit-off` low bit is 1.
// local
[[nodiscard]] AlVal xa_ecc_cswap_stk(auto acc, auto oa, auto ob, auto bit_off) {
  return xa_ecc_cswap4(
    xa_asm(
      acc,
      mov_rm(int64_t{0}, int64_t{4}, bit_off),
      and_ri(int64_t{0}, int64_t{1}),
      neg_r(int64_t{0})
    ),
    oa,
    ob,
    int64_t{0}
  );
}

/// Fused leaf epilogue: wipe `ny` 32-byte stack slots via legacy SSE2 (zero AVX transition penalty), release `fsz`
/// bytes, zero scratch GPRs and return 1.
// local
[[nodiscard]] AlVal xa_ecc_fused_exit(auto acc, auto fsz, auto ny) {
  return xa_ecc_exit(
    xa_asm(
      xa_aead_wipe16(
        xa_asm(acc, pxor_xx(int64_t{1}, int64_t{1})),
        int64_t{0},
        (ny * int64_t{2})
      ),
      add_ri(int64_t{4}, fsz)
    )
  );
}

/// Emit `rt_p256_dbl_hw(rdi = P, rsi = count)`: `count >= 1` Jacobian a = -3 doublings of P = (x, y, z).
// local
[[nodiscard]] AlVal xa_rt_p256_dbl_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_p256_dbl_hw"),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{256}),
    mov_mr(int64_t{4}, int64_t{224}, int64_t{7}),
    mov_mr(int64_t{4}, int64_t{232}, int64_t{6}),
    label(".Lpdbl_lp")
  );
  const auto ops = sexp(
    sexp(al_sym("sqr"), int64_t{0}, al_cons(al_sym("p"), int64_t{64})),
    sexp(al_sym("sqr"), int64_t{32}, al_cons(al_sym("p"), int64_t{32})),
    sexp(
      al_sym("mul-dbl48"),
      int64_t{128},
      al_cons(al_sym("p"), int64_t{0}),
      int64_t{32},
      int64_t{160}
    ),
    sexp(al_sym("sub"), int64_t{96}, al_cons(al_sym("p"), int64_t{0}), int64_t{0}),
    sexp(al_sym("add"), int64_t{64}, al_cons(al_sym("p"), int64_t{0}), int64_t{0}),
    sexp(al_sym("mul-mul3"), int64_t{96}, int64_t{96}, int64_t{64}),
    sexp(al_sym("sqr"), int64_t{192}, int64_t{96}),
    sexp(al_sym("sub"), al_cons(al_sym("p"), int64_t{0}), int64_t{192}, int64_t{160}),
    sexp(
      al_sym("mul-dbl"),
      al_cons(al_sym("p"), int64_t{64}),
      al_cons(al_sym("p"), int64_t{32}),
      al_cons(al_sym("p"), int64_t{64})
    ),
    sexp(al_sym("sub"), int64_t{160}, int64_t{128}, al_cons(al_sym("p"), int64_t{0})),
    sexp(al_sym("mul"), int64_t{160}, int64_t{96}, int64_t{160}),
    sexp(al_sym("sqr-dbl3"), int64_t{192}, int64_t{32}),
    sexp(al_sym("sub"), al_cons(al_sym("p"), int64_t{32}), int64_t{160}, int64_t{192})
  );
  const auto a1 = xa_ecc_run_seq(a0, int64_t{1}, int64_t{224}, int64_t{224}, ops);
  return xa_ecc_fused_exit(
    xa_asm(
      a1,
      mov_rm(int64_t{0}, int64_t{4}, int64_t{232}),
      sub_ri(int64_t{0}, int64_t{1}),
      mov_mr(int64_t{4}, int64_t{232}, int64_t{0}),
      jcc("ne", ".Lpdbl_lp")
    ),
    int64_t{256},
    int64_t{8}
  );
}

/// Emit `rt_p256_madd_hw(rdi = P, rsi = Q, rdx = neg, rcx = out_st)`: incomplete Jacobian mixed add P += +-Q,
/// storing fixnum status `(z==0) | ((R==0) << 1)` at `[out_st]` (constant-time conditional negate, zero secret branches).
// local
[[nodiscard]] AlVal xa_rt_p256_madd_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_p256_madd_hw"),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{320}),
    mov_mr(int64_t{4}, int64_t{256}, int64_t{7}),
    mov_mr(int64_t{4}, int64_t{264}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{272}, int64_t{1}),
    mov_rr(int64_t{5}, int64_t{2})
  );
  const auto a1 = xa_ecc_addp_mask(
    xa_asm(
      xa_aead_ldq(
        xa_aead_ldq(
          xa_aead_ldq(
            xa_aead_ldq(a0, int64_t{12}, int64_t{6}, int64_t{32}),
            int64_t{13},
            int64_t{6},
            int64_t{40}
          ),
          int64_t{14},
          int64_t{6},
          int64_t{48}
        ),
        int64_t{15},
        int64_t{6},
        int64_t{56}
      ),
      xor_rr(int64_t{8}, int64_t{8}),
      xor_rr(int64_t{9}, int64_t{9}),
      xor_rr(int64_t{10}, int64_t{10}),
      xor_rr(int64_t{11}, int64_t{11}),
      sub_rr(int64_t{8}, int64_t{12}),
      sbb_rr(int64_t{9}, int64_t{13}),
      sbb_rr(int64_t{10}, int64_t{14}),
      sbb_rr(int64_t{11}, int64_t{15}),
      sbb_rr(int64_t{0}, int64_t{0}),
      xor_rr(int64_t{6}, int64_t{6})
    )
  );
  const auto a2 = xa_ecc_store4(
    xa_asm(
      xa_ecc_cmovc(
        xa_ecc_cmovc(
          xa_ecc_cmovc(
            xa_ecc_cmovc(xa_asm(a1, shr_ri(int64_t{5}, int64_t{1})), int64_t{12}, int64_t{8}),
            int64_t{13},
            int64_t{9}
          ),
          int64_t{14},
          int64_t{10}
        ),
        int64_t{15},
        int64_t{11}
      ),
      lea_rm(int64_t{7}, int64_t{4}, int64_t{224})
    ),
    int64_t{12}
  );
  const auto a3 = xa_asm(
    xa_ecc_run_seq(
      a2,
      int64_t{1},
      int64_t{256},
      int64_t{264},
      sexp(
        sexp(al_sym("sqr"), int64_t{0}, al_cons(al_sym("p"), int64_t{64})),
        sexp(al_sym("mul"), int64_t{32}, al_cons(al_sym("q"), int64_t{0}), int64_t{0}),
        sexp(al_sym("mul"), int64_t{64}, al_cons(al_sym("p"), int64_t{64}), int64_t{0}),
        sexp(al_sym("sub"), int64_t{0}, int64_t{32}, al_cons(al_sym("p"), int64_t{0})),
        sexp(al_sym("mul"), int64_t{64}, int64_t{224}, int64_t{64}),
        sexp(al_sym("sqr"), int64_t{128}, int64_t{0}),
        sexp(al_sym("sub"), int64_t{32}, int64_t{64}, al_cons(al_sym("p"), int64_t{32}))
      )
    ),
    or_rr(int64_t{8}, int64_t{9}),
    or_rr(int64_t{10}, int64_t{11}),
    or_rr(int64_t{8}, int64_t{10}),
    mov_mr(int64_t{4}, int64_t{288}, int64_t{8})
  );
  const auto a4 = xa_asm(
    xa_ecc_run_seq(
      a3,
      int64_t{1},
      int64_t{256},
      int64_t{264},
      sexp(
        sexp(al_sym("mul"), int64_t{96}, int64_t{0}, int64_t{128}),
        sexp(al_sym("sqr"), int64_t{160}, int64_t{32}),
        sexp(al_sym("mul"), int64_t{64}, al_cons(al_sym("p"), int64_t{0}), int64_t{128}),
        sexp(al_sym("sub"), int64_t{160}, int64_t{160}, int64_t{96}),
        sexp(al_sym("dbl"), int64_t{192}, int64_t{64}),
        sexp(al_sym("mul"), int64_t{128}, al_cons(al_sym("p"), int64_t{32}), int64_t{96}),
        sexp(al_sym("sub"), al_cons(al_sym("p"), int64_t{0}), int64_t{160}, int64_t{192}),
        sexp(al_sym("sub"), int64_t{160}, int64_t{64}, al_cons(al_sym("p"), int64_t{0})),
        sexp(
          al_sym("mul"),
          al_cons(al_sym("p"), int64_t{64}),
          al_cons(al_sym("p"), int64_t{64}),
          int64_t{0}
        )
      )
    ),
    or_rr(int64_t{12}, int64_t{13}),
    or_rr(int64_t{14}, int64_t{15}),
    or_rr(int64_t{12}, int64_t{14}),
    mov_mr(int64_t{4}, int64_t{280}, int64_t{12})
  );
  const auto a5 = xa_asm(
    xa_ecc_run_seq(
      a4,
      int64_t{1},
      int64_t{256},
      int64_t{264},
      sexp(
        sexp(al_sym("mul"), int64_t{160}, int64_t{32}, int64_t{160}),
        sexp(al_sym("sub"), al_cons(al_sym("p"), int64_t{32}), int64_t{160}, int64_t{128})
      )
    ),
    mov_rm(int64_t{8}, int64_t{4}, int64_t{280}),
    mov_rr(int64_t{9}, int64_t{8}),
    neg_r(int64_t{9}),
    or_rr(int64_t{8}, int64_t{9}),
    shr_ri(int64_t{8}, int64_t{63}),
    xor_ri(int64_t{8}, int64_t{1}),
    mov_rm(int64_t{10}, int64_t{4}, int64_t{288}),
    mov_rr(int64_t{11}, int64_t{10}),
    neg_r(int64_t{11}),
    or_rr(int64_t{10}, int64_t{11}),
    shr_ri(int64_t{10}, int64_t{63}),
    xor_ri(int64_t{10}, int64_t{1}),
    shl_ri(int64_t{10}, int64_t{1}),
    or_rr(int64_t{8}, int64_t{10}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{272}),
    mov_mr(int64_t{7}, int64_t{0}, int64_t{8})
  );
  return xa_ecc_fused_exit(a5, int64_t{320}, int64_t{10});
}

/// Emit `rt_fe25519_ed_dbl_hw(rdi = P, rsi = count, rdx = want_t)`: `count >= 1` extended Edwards doublings of P,
/// computing T = E * H after the final iteration when public `want_t != 0`.
// local
[[nodiscard]] AlVal xa_rt_ed_dbl_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_fe25519_ed_dbl_hw"),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{256}),
    mov_mr(int64_t{4}, int64_t{224}, int64_t{7}),
    mov_mr(int64_t{4}, int64_t{232}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{240}, int64_t{2}),
    label(".Ledbl_lp")
  );
  const auto ops = sexp(
    sexp(al_sym("sqr"), int64_t{0}, al_cons(al_sym("p"), int64_t{0})),
    sexp(al_sym("sqr"), int64_t{32}, al_cons(al_sym("p"), int64_t{32})),
    sexp(al_sym("sqr"), int64_t{64}, al_cons(al_sym("p"), int64_t{64})),
    sexp(al_sym("add"), int64_t{64}, int64_t{64}, int64_t{64}),
    sexp(al_sym("add"), int64_t{192}, int64_t{0}, int64_t{32}),
    sexp(
      al_sym("add"),
      int64_t{96},
      al_cons(al_sym("p"), int64_t{0}),
      al_cons(al_sym("p"), int64_t{32})
    ),
    sexp(al_sym("sqr"), int64_t{96}, int64_t{96}),
    sexp(al_sym("sub"), int64_t{96}, int64_t{192}, int64_t{96}),
    sexp(al_sym("sub"), int64_t{160}, int64_t{0}, int64_t{32}),
    sexp(al_sym("add"), int64_t{128}, int64_t{64}, int64_t{160}),
    sexp(al_sym("mul"), al_cons(al_sym("p"), int64_t{0}), int64_t{96}, int64_t{128}),
    sexp(al_sym("mul"), al_cons(al_sym("p"), int64_t{32}), int64_t{160}, int64_t{192}),
    sexp(al_sym("mul"), al_cons(al_sym("p"), int64_t{64}), int64_t{128}, int64_t{160})
  );
  const auto a1 = xa_asm(
    xa_ecc_run_seq(a0, int64_t{0}, int64_t{224}, int64_t{224}, ops),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{232}),
    sub_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{232}, int64_t{0}),
    jcc("ne", ".Ledbl_lp"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{240}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Ledbl_dn")
  );
  const auto a2 = xa_ecc_run_seq(
    a1,
    int64_t{0},
    int64_t{224},
    int64_t{224},
    sexp(sexp(al_sym("mul"), al_cons(al_sym("p"), int64_t{96}), int64_t{96}, int64_t{192}))
  );
  return xa_ecc_fused_exit(xa_asm(a2, label(".Ledbl_dn")), int64_t{256}, int64_t{8});
}

/// Emit `rt_fe25519_ed_add_hw(rdi = P, rsi = Q, rdx = neg, rcx = flags)`: extended Edwards addition P += +-Q
/// (`flags` bit 0 = want_t, bit 1 = cached 4-slot Q vs Niels 3-slot Q; constant-time masked swap for `neg`).
// local
[[nodiscard]] AlVal xa_rt_ed_add_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_fe25519_ed_add_hw"),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{352}),
    mov_mr(int64_t{4}, int64_t{320}, int64_t{7}),
    mov_mr(int64_t{4}, int64_t{328}, int64_t{6}),
    mov_mr(int64_t{4}, int64_t{336}, int64_t{2}),
    mov_mr(int64_t{4}, int64_t{344}, int64_t{1})
  );
  const auto a1 = xa_ecc_cswap_stk(
    xa_ecc_run_seq(
      a0,
      int64_t{0},
      int64_t{320},
      int64_t{328},
      sexp(
        sexp(al_sym("copy"), int64_t{256}, al_cons(al_sym("q"), int64_t{0})),
        sexp(al_sym("copy"), int64_t{288}, al_cons(al_sym("q"), int64_t{32}))
      )
    ),
    int64_t{256},
    int64_t{288},
    int64_t{336}
  );
  const auto a2 = xa_asm(
    xa_ecc_run_seq(
      a1,
      int64_t{0},
      int64_t{320},
      int64_t{328},
      sexp(
        sexp(
          al_sym("sub"),
          int64_t{0},
          al_cons(al_sym("p"), int64_t{32}),
          al_cons(al_sym("p"), int64_t{0})
        ),
        sexp(
          al_sym("add"),
          int64_t{32},
          al_cons(al_sym("p"), int64_t{32}),
          al_cons(al_sym("p"), int64_t{0})
        ),
        sexp(al_sym("mul"), int64_t{0}, int64_t{0}, int64_t{288}),
        sexp(al_sym("mul"), int64_t{32}, int64_t{32}, int64_t{256})
      )
    ),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{344}),
    and_ri(int64_t{0}, int64_t{2}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("ne", ".Leda_c")
  );
  const auto a3 = xa_asm(
    xa_ecc_run_seq(
      a2,
      int64_t{0},
      int64_t{320},
      int64_t{328},
      sexp(
        sexp(
          al_sym("mul"),
          int64_t{64},
          al_cons(al_sym("p"), int64_t{96}),
          al_cons(al_sym("q"), int64_t{64})
        ),
        sexp(
          al_sym("add"),
          int64_t{96},
          al_cons(al_sym("p"), int64_t{64}),
          al_cons(al_sym("p"), int64_t{64})
        )
      )
    ),
    jmp(".Leda_t"),
    label(".Leda_c")
  );
  const auto a4 = xa_ecc_run_seq(
    a3,
    int64_t{0},
    int64_t{320},
    int64_t{328},
    sexp(
      sexp(
        al_sym("mul"),
        int64_t{64},
        al_cons(al_sym("p"), int64_t{96}),
        al_cons(al_sym("q"), int64_t{96})
      ),
      sexp(
        al_sym("mul"),
        int64_t{96},
        al_cons(al_sym("p"), int64_t{64}),
        al_cons(al_sym("q"), int64_t{64})
      )
    )
  );
  const auto a5 = xa_ecc_cswap_stk(
    xa_ecc_run_seq(
      xa_asm(a4, label(".Leda_t")),
      int64_t{0},
      int64_t{320},
      int64_t{328},
      sexp(
        sexp(al_sym("sub"), int64_t{128}, int64_t{32}, int64_t{0}),
        sexp(al_sym("add"), int64_t{224}, int64_t{32}, int64_t{0}),
        sexp(al_sym("sub"), int64_t{160}, int64_t{96}, int64_t{64}),
        sexp(al_sym("add"), int64_t{192}, int64_t{96}, int64_t{64})
      )
    ),
    int64_t{160},
    int64_t{192},
    int64_t{336}
  );
  const auto a6 = xa_asm(
    xa_ecc_run_seq(
      a5,
      int64_t{0},
      int64_t{320},
      int64_t{328},
      sexp(
        sexp(al_sym("mul"), al_cons(al_sym("p"), int64_t{0}), int64_t{128}, int64_t{160}),
        sexp(al_sym("mul"), al_cons(al_sym("p"), int64_t{32}), int64_t{192}, int64_t{224}),
        sexp(al_sym("mul"), al_cons(al_sym("p"), int64_t{64}), int64_t{160}, int64_t{192})
      )
    ),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{344}),
    and_ri(int64_t{0}, int64_t{1}),
    cmp_ri(int64_t{0}, int64_t{0}),
    jcc("e", ".Leda_d")
  );
  const auto a7 = xa_ecc_run_seq(
    a6,
    int64_t{0},
    int64_t{320},
    int64_t{328},
    sexp(sexp(al_sym("mul"), al_cons(al_sym("p"), int64_t{96}), int64_t{128}, int64_t{224}))
  );
  return xa_ecc_fused_exit(xa_asm(a7, label(".Leda_d")), int64_t{352}, int64_t{11});
}

/// One AVX2 masked-scan loop body for `c` 32-byte slots (2 or 3): masks `[rsi + 32*s]` by `ymm3` into `ymm(s)`.
// local
[[nodiscard]] AlVal xa_ecc_lkp_body(auto acc, auto c, auto lp) {
  const auto a0 = xa_asm(
    acc,
    label(lp),
    mov_rr(int64_t{10}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{8}),
    mov_rr(int64_t{11}, int64_t{10}),
    neg_r(int64_t{11}),
    or_rr(int64_t{10}, int64_t{11}),
    sar_ri(int64_t{10}, int64_t{63}),
    not_r(int64_t{10})
  );
  const auto a1 = xa_aead_vx(
    xa_ecc_vmovq(a0, int64_t{3}, int64_t{10}),
    int64_t{1},
    int64_t{1},
    int64_t{2},
    int64_t{0},
    int64_t{89},
    int64_t{3},
    int64_t{3},
    int64_t{-1}
  );
  const auto a2 = xa_aead_vpor(
    xa_aead_vxm(
      a1,
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{3},
      int64_t{219},
      int64_t{4},
      int64_t{6},
      int64_t{0},
      int64_t{-1}
    ),
    int64_t{0},
    int64_t{0},
    int64_t{4}
  );
  const auto a3 = xa_aead_vpor(
    xa_aead_vxm(
      a2,
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{3},
      int64_t{219},
      int64_t{4},
      int64_t{6},
      int64_t{32},
      int64_t{-1}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{4}
  );
  const auto a4 = [&]() -> AlVal {
    if (c == int64_t{3}) {
      return xa_aead_vpor(
        xa_aead_vxm(
          a3,
          int64_t{1},
          int64_t{1},
          int64_t{1},
          int64_t{3},
          int64_t{219},
          int64_t{4},
          int64_t{6},
          int64_t{64},
          int64_t{-1}
        ),
        int64_t{2},
        int64_t{2},
        int64_t{4}
      );
    } else {
      return a3;
    }
  }();
  return xa_asm(
    a4,
    add_ri(int64_t{6}, (c * int64_t{32})),
    add_ri(int64_t{9}, int64_t{1}),
    cmp_rr(int64_t{9}, int64_t{1}),
    jcc("b", lp)
  );
}

/// Shared secret-wiping epilogue for `rt_ecc_lookup_hw`: clears all YMMs and scratch GPRs/flags and returns 1.
// local
[[nodiscard]] AlVal xa_ecc_lkp_exit(auto acc) {
  return xa_asm(
    xa_aead_vzeroall(acc),
    xor_rr(int64_t{1}, int64_t{1}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{6}, int64_t{6}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{11}, int64_t{11}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

/// Emit `rt_ecc_lookup_hw(rdi = dp, rsi = tp, rdx = c, rcx = e, r8 = k)`: constant-time AVX2 masked table lookup
/// for `c = 2` (P-256) or `c = 3` (Ed25519) 32-byte slots across `e` entries; caller-saved registers only.
// local
[[nodiscard]] AlVal xa_rt_ecc_lookup_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_ecc_lookup_hw"),
    cmp_ri(int64_t{2}, int64_t{3}),
    jcc("e", ".Llkp_c3"),
    cmp_ri(int64_t{1}, int64_t{8}),
    jcc("ne", ".Llkp_c2"),
    mov_ri(int64_t{10}, int64_t{8}),
    cmp_ri(int64_t{8}, int64_t{8}),
    cmovcc("b", int64_t{10}, int64_t{8})
  );
  const auto a1 = xa_aead_vx(
    xa_aead_vpsrld(
      xa_aead_vx(
        xa_aead_vx(
          xa_aead_vx(
            xa_ecc_vmovq(a0, int64_t{7}, int64_t{10}),
            int64_t{1},
            int64_t{1},
            int64_t{2},
            int64_t{0},
            int64_t{88},
            int64_t{7},
            int64_t{7},
            int64_t{-1}
          ),
          int64_t{1},
          int64_t{1},
          int64_t{1},
          int64_t{8},
          int64_t{239},
          int64_t{8},
          int64_t{8},
          int64_t{-1}
        ),
        int64_t{1},
        int64_t{1},
        int64_t{1},
        int64_t{8},
        int64_t{118},
        int64_t{9},
        int64_t{8},
        int64_t{-1}
      ),
      int64_t{9},
      int64_t{9},
      int64_t{31}
    ),
    int64_t{1},
    int64_t{1},
    int64_t{1},
    int64_t{9},
    int64_t{254},
    int64_t{6},
    int64_t{9},
    int64_t{-1}
  );
  const auto a2 = xa_asm(
    xa_aead_vzeroall(xa_asm(xa_ecc_lkp_exit(xa_ecc_lkp_c2e8(a1, int64_t{0})), label(".Llkp_c2"))),
    xor_rr(int64_t{9}, int64_t{9}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", ".Llkp_st")
  );
  const auto a3 = xa_asm(
    xa_aead_vzeroall(xa_asm(xa_ecc_lkp_body(a2, int64_t{2}, ".Llkp_2"), jmp(".Llkp_st"), label(".Llkp_c3"))),
    xor_rr(int64_t{9}, int64_t{9}),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", ".Llkp_st")
  );
  const auto a4 = xa_asm(xa_ecc_lkp_body(a3, int64_t{3}, ".Llkp_3"), label(".Llkp_st"));
  const auto a5 = xa_asm(
    xa_aead_yst(
      xa_aead_yst(a4, int64_t{7}, int64_t{0}, int64_t{0}),
      int64_t{7},
      int64_t{32},
      int64_t{1}
    ),
    cmp_ri(int64_t{2}, int64_t{3}),
    jcc("ne", ".Llkp_dn")
  );
  return xa_ecc_lkp_exit(xa_asm(xa_aead_yst(a5, int64_t{7}, int64_t{64}, int64_t{2}), label(".Llkp_dn")));
}

/// Emit `rt_ecc_hw_probe(rdi) -> rax`: 1 (portable) when `ALIEN_NO_HW_ECC=1`, else 3 when AVX2 (bit 5), BMI2 (bit 8)
/// and ADX (bit 19) of CPUID.7.0:EBX are present (with OSXSAVE + AVX state), else 1.
// local
[[nodiscard]] AlVal xa_rt_ecc_probe_onto(auto acc) {
  return xa_rt_env_cpuid_probe_onto(
    acc,
    "rt_ecc_hw_probe",
    ".Lecp_",
    sexp(int64_t{1162431553}, int64_t{1330536270}, int64_t{1599555679}, int64_t{1027818309}),
    int64_t{524576},
    int64_t{1},
    int64_t{3},
    int64_t{0},
    int64_t{0}
  );
}

/// True when the field VM is present in the shaken runtime routine set `rt-names`.
[[nodiscard]] AlVal xa_rt_ecc_needed_p(auto rt_names) {
  return (!(al_is_null(xa_sb_has_p("rt_w1d_ecc_hw_flags", rt_names))));
}

/// Emit the ECC probe, eight field arithmetic leaves, four fused point-op leaves, the AVX2 lookup leaf, and the P-384 leaves.
[[nodiscard]] AlVal xa_rt_ecc_x64_ir() {
  return xa_append_fast(
    al_reverse(xa_rt_ecc_lookup_onto(
      xa_rt_ed_add_onto(
        xa_rt_ed_dbl_onto(
          xa_rt_p256_madd_onto(
            xa_rt_p256_dbl_onto(
              xa_rt_ecc_addsub_onto(
                xa_rt_ecc_addsub_onto(
                  xa_rt_ecc_addsub_onto(
                    xa_rt_ecc_addsub_onto(
                      xa_rt_ecc_sq_onto(
                        xa_rt_ecc_mul_onto(
                          xa_rt_ecc_sq_onto(
                            xa_rt_ecc_mul_onto(xa_rt_ecc_probe_onto(nullptr), "rt_fe25519_mul_hw", int64_t{0}),
                            "rt_fe25519_sq_hw",
                            int64_t{0}
                          ),
                          "rt_p256_mont_mul_hw",
                          int64_t{1}
                        ),
                        "rt_p256_mont_sq_hw",
                        int64_t{1}
                      ),
                      "rt_fe25519_add_hw",
                      int64_t{0},
                      nullptr
                    ),
                    "rt_fe25519_sub_hw",
                    int64_t{0},
                    true
                  ),
                  "rt_p256_add_hw",
                  int64_t{1},
                  nullptr
                ),
                "rt_p256_sub_hw",
                int64_t{1},
                true
              )
            )
          )
        )
      )
    )),
    xa_rt_p384_x64_ir()
  );
}

/// Emit `adcx` (pfx 102) or `adox` (pfx 243) `r64 dst, [base + disp]`.
// local
[[nodiscard]] AlVal xa_modexp_adx_m(auto acc, auto pfx, auto dst, auto base, auto disp) {
  return xa_aead_emit_bytes(
    acc,
    al_cons(pfx, al_cons((int64_t{72} + ((dst >= int64_t{8}) ? int64_t{4} : int64_t{0}) + ((base >= int64_t{8}) ? int64_t{1} : int64_t{0})), al_cons(int64_t{15}, al_cons(int64_t{56}, al_cons(int64_t{246}, xa_aead_memop(dst, base, disp))))))
  );
}

/// Emit `sbb r64, [base + disp]`.
// local
[[nodiscard]] AlVal xa_modexp_sbbq_m(auto acc, auto dst, auto base, auto disp) {
  return xa_aead_gm(acc, sexp(int64_t{27}), dst, base, disp, nullptr);
}

/// Emit one limb of a 4x-unrolled multiply-add loop (`[rdi + o] += [rsi + o] * rdx`) using `lo` and alternating `hi`.
// local
[[nodiscard]] AlVal xa_modexp_limb(auto acc, auto k, auto lo, auto hi_dst, auto hi_prev) {
  const auto o = (k * int64_t{8});
  const auto a0 = xa_aead_mulx_m(acc, hi_dst, lo, int64_t{6}, o);
  const auto a1 = xa_modexp_adx_m(a0, int64_t{102}, lo, int64_t{7}, o);
  const auto a2 = xa_ecc_adx(a1, int64_t{243}, lo, hi_prev);
  return xa_aead_stq(a2, int64_t{7}, o, lo);
}

/// Emit 4 limbs `k0..k0+3` of a multiply-add loop (`[rdi + o] += [rsi + o] * rdx`).
// local
[[nodiscard]] AlVal xa_modexp_limb4(auto acc, auto k0) {
  return xa_modexp_limb(
    xa_modexp_limb(
      xa_modexp_limb(
        xa_modexp_limb(acc, k0, int64_t{0}, int64_t{11}, int64_t{10}),
        (k0 + int64_t{1}),
        int64_t{9},
        int64_t{10},
        int64_t{11}
      ),
      (k0 + int64_t{2}),
      int64_t{0},
      int64_t{11},
      int64_t{10}
    ),
    (k0 + int64_t{3}),
    int64_t{9},
    int64_t{10},
    int64_t{11}
  );
}

/// Emit a 16x+8x+4x-unrolled multiply-add loop (`[rdi] += [rsi] * rdx`) over `rcx` limbs (`r8 == 0`, carry in `r10`).
// local
[[nodiscard]] AlVal xa_modexp_madd_loop(auto acc, auto lp8, auto lp4, auto lp1c, auto lp1, auto lpd) {
  const auto lp16 = al_cat(lp8, "x");
  const auto a0 = xa_asm(
    acc,
    cmp_ri(int64_t{1}, int64_t{16}),
    jcc("b", al_cat(lp8, "c")),
    label(lp16),
    xor_rr(int64_t{0}, int64_t{0})
  );
  const auto a1 = xa_modexp_limb4(
    xa_modexp_limb4(
      xa_modexp_limb4(xa_modexp_limb4(a0, int64_t{0}), int64_t{4}),
      int64_t{8}
    ),
    int64_t{12}
  );
  const auto a2 = xa_asm(
    xa_ecc_adx(
      xa_ecc_adx(a1, int64_t{102}, int64_t{10}, int64_t{8}),
      int64_t{243},
      int64_t{10},
      int64_t{8}
    ),
    add_ri(int64_t{6}, int64_t{128}),
    add_ri(int64_t{7}, int64_t{128}),
    sub_ri(int64_t{1}, int64_t{16}),
    cmp_ri(int64_t{1}, int64_t{16}),
    jcc("ae", lp16),
    label(al_cat(lp8, "c")),
    cmp_ri(int64_t{1}, int64_t{8}),
    jcc("b", al_cat(lp4, "c")),
    label(lp8),
    xor_rr(int64_t{0}, int64_t{0})
  );
  const auto a3 = xa_modexp_limb4(xa_modexp_limb4(a2, int64_t{0}), int64_t{4});
  const auto a4 = xa_asm(
    xa_ecc_adx(
      xa_ecc_adx(a3, int64_t{102}, int64_t{10}, int64_t{8}),
      int64_t{243},
      int64_t{10},
      int64_t{8}
    ),
    add_ri(int64_t{6}, int64_t{64}),
    add_ri(int64_t{7}, int64_t{64}),
    sub_ri(int64_t{1}, int64_t{8}),
    label(al_cat(lp4, "c")),
    cmp_ri(int64_t{1}, int64_t{4}),
    jcc("b", lp1c),
    label(lp4),
    xor_rr(int64_t{0}, int64_t{0})
  );
  const auto a5 = xa_modexp_limb4(a4, int64_t{0});
  const auto a6 = xa_asm(
    xa_ecc_adx(
      xa_ecc_adx(a5, int64_t{102}, int64_t{10}, int64_t{8}),
      int64_t{243},
      int64_t{10},
      int64_t{8}
    ),
    add_ri(int64_t{6}, int64_t{32}),
    add_ri(int64_t{7}, int64_t{32}),
    sub_ri(int64_t{1}, int64_t{4}),
    label(lp1c),
    cmp_ri(int64_t{1}, int64_t{0}),
    jcc("e", lpd),
    label(lp1),
    xor_rr(int64_t{0}, int64_t{0})
  );
  const auto a7 = xa_modexp_limb(a6, int64_t{0}, int64_t{0}, int64_t{11}, int64_t{10});
  return xa_asm(
    xa_ecc_adx(
      xa_ecc_adx(
        xa_asm(a7, mov_rr(int64_t{10}, int64_t{11})),
        int64_t{102},
        int64_t{10},
        int64_t{8}
      ),
      int64_t{243},
      int64_t{10},
      int64_t{8}
    ),
    add_ri(int64_t{6}, int64_t{8}),
    add_ri(int64_t{7}, int64_t{8}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", lp1),
    label(lpd)
  );
}

/// Emit SOS Montgomery reduction (`t[0..2n-1]` -> canonical `dst[0..n-1]`) with `n0_inv` at `[r14 + 1040]`,
/// `[rsp+0] = dst`, `r13 = mod`, `r14 = tbuf`, `r15 = nlimbs`, `rbx = 8 * nlimbs`, local labels prefixed `pfx`.
// local
[[nodiscard]] AlVal xa_modexp_sos_reduce(auto acc, auto pfx) {
  const auto a0 = xa_asm(
    acc,
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{12}, int64_t{12}),
    mov_rr(int64_t{5}, int64_t{15}),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{14}),
    label(al_cat(pfx, "ro")),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{8})
  );
  const auto a1 = xa_aead_imulq_m(
    xa_aead_ldq(a0, int64_t{2}, int64_t{7}, int64_t{0}),
    int64_t{2},
    int64_t{14},
    int64_t{1040}
  );
  const auto a2 = xa_asm(
    a1,
    mov_rr(int64_t{6}, int64_t{13}),
    mov_rr(int64_t{1}, int64_t{15}),
    xor_rr(int64_t{10}, int64_t{10})
  );
  const auto a3 = xa_modexp_madd_loop(
    a2,
    al_cat(pfx, "r8"),
    al_cat(pfx, "r4"),
    al_cat(pfx, "r1c"),
    al_cat(pfx, "r1"),
    al_cat(pfx, "rd")
  );
  const auto a4 = xa_aead_stq(
    xa_asm(
      xa_aead_ldq(a3, int64_t{0}, int64_t{7}, int64_t{0}),
      add_rr(int64_t{0}, int64_t{10}),
      mov_rr(int64_t{9}, int64_t{8}),
      adc_rr(int64_t{9}, int64_t{8}),
      add_rr(int64_t{0}, int64_t{12}),
      adc_rr(int64_t{9}, int64_t{8})
    ),
    int64_t{7},
    int64_t{0},
    int64_t{0}
  );
  const auto a5 = xa_asm(
    a4,
    mov_rr(int64_t{12}, int64_t{9}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{8}),
    add_ri(int64_t{0}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{0}),
    sub_ri(int64_t{5}, int64_t{1}),
    jcc("ne", al_cat(pfx, "ro")),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{0}),
    mov_rr(int64_t{6}, int64_t{14}),
    add_rr(int64_t{6}, int64_t{3}),
    mov_rr(int64_t{8}, int64_t{13}),
    mov_rr(int64_t{1}, int64_t{15}),
    xor_rr(int64_t{9}, int64_t{9}),
    label(al_cat(pfx, "sb"))
  );
  const auto a6 = xa_aead_stq(
    xa_asm(
      xa_modexp_sbbq_m(
        xa_asm(
          xa_aead_ldq(a5, int64_t{0}, int64_t{6}, int64_t{0}),
          add_rr(int64_t{9}, int64_t{9})
        ),
        int64_t{0},
        int64_t{8},
        int64_t{0}
      ),
      sbb_rr(int64_t{9}, int64_t{9})
    ),
    int64_t{7},
    int64_t{0},
    int64_t{0}
  );
  const auto a7 = xa_asm(
    a6,
    add_ri(int64_t{6}, int64_t{8}),
    add_ri(int64_t{8}, int64_t{8}),
    add_ri(int64_t{7}, int64_t{8}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", al_cat(pfx, "sb")),
    mov_rr(int64_t{0}, int64_t{12}),
    add_rr(int64_t{9}, int64_t{9})
  );
  const auto a8 = xa_asm(
    xa_ecc_grp1_i8(a7, int64_t{3}, int64_t{0}, int64_t{0}),
    sbb_rr(int64_t{9}, int64_t{9}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{0}),
    mov_rr(int64_t{6}, int64_t{14}),
    add_rr(int64_t{6}, int64_t{3}),
    mov_rr(int64_t{1}, int64_t{15}),
    label(al_cat(pfx, "sl"))
  );
  const auto a9 = xa_asm(
    xa_aead_ldq(
      xa_aead_ldq(a8, int64_t{0}, int64_t{7}, int64_t{0}),
      int64_t{2},
      int64_t{6},
      int64_t{0}
    ),
    xor_rr(int64_t{2}, int64_t{0}),
    and_rr(int64_t{2}, int64_t{9}),
    xor_rr(int64_t{0}, int64_t{2})
  );
  return xa_asm(
    xa_aead_stq(a9, int64_t{7}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{8}),
    add_ri(int64_t{6}, int64_t{8}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", al_cat(pfx, "sl"))
  );
}

/// Shared epilogue for `rt_mont_mul_hw` and `rt_mont_sqr_hw`: free `fsz` public stack bytes, restore callee-saved, scrub.
// local
[[nodiscard]] AlVal xa_modexp_leaf_exit(auto acc, auto fsz) {
  return xa_asm(
    acc,
    add_ri(int64_t{4}, fsz),
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{5}),
    pop(int64_t{3}),
    xor_rr(int64_t{1}, int64_t{1}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{6}, int64_t{6}),
    xor_rr(int64_t{7}, int64_t{7}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{11}, int64_t{11}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

/// Emit `rt_mont_mul_hw(rdi = dst, rsi = a, rdx = b, rcx = mod, r8 = tbuf, r9 = nlimbs) -> 1`:
/// 4x-unrolled BMI2+ADX SOS Montgomery multiply; reads `n0_inv` at `[tbuf+1040]`, zero stack secrets, full GPR scrub.
// local
[[nodiscard]] AlVal xa_rt_mont_mul_hw_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_mont_mul_hw"),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{24}),
    mov_mr(int64_t{4}, int64_t{0}, int64_t{7}),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{2}),
    mov_rr(int64_t{12}, int64_t{6}),
    mov_rr(int64_t{13}, int64_t{1}),
    mov_rr(int64_t{14}, int64_t{8}),
    mov_rr(int64_t{15}, int64_t{9}),
    mov_rr(int64_t{3}, int64_t{9}),
    shl_ri(int64_t{3}, int64_t{3}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rr(int64_t{7}, int64_t{14}),
    mov_rr(int64_t{1}, int64_t{15}),
    shl_ri(int64_t{1}, int64_t{1}),
    label(".Lmm_z")
  );
  const auto a1 = xa_asm(
    xa_aead_stq(a0, int64_t{7}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{8}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", ".Lmm_z"),
    mov_rr(int64_t{5}, int64_t{15}),
    xor_rr(int64_t{8}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{16}, int64_t{14}),
    label(".Lmm_out"),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{8})
  );
  const auto a2 = xa_asm(
    xa_aead_ldq(a1, int64_t{2}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{0}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{8}, int64_t{0}),
    mov_rr(int64_t{6}, int64_t{12}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{16}),
    mov_rr(int64_t{1}, int64_t{15}),
    xor_rr(int64_t{10}, int64_t{10})
  );
  const auto a3 = xa_modexp_madd_loop(a2, ".Lmm_m8", ".Lmm_m4", ".Lmm_m1c", ".Lmm_m1", ".Lmm_md");
  const auto a4 = xa_asm(
    xa_aead_stq(a3, int64_t{7}, int64_t{0}, int64_t{10}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{16}),
    add_ri(int64_t{0}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{16}, int64_t{0}),
    sub_ri(int64_t{5}, int64_t{1}),
    jcc("ne", ".Lmm_out")
  );
  return xa_modexp_leaf_exit(xa_modexp_sos_reduce(a4, ".Lmm_"), int64_t{24});
}

/// Emit `rt_mont_sqr_hw(rdi = dst, rsi = a, rdx = mod, rcx = tbuf, r8 = nlimbs, r9 = count) -> 1`:
/// Runs `count >= 1` consecutive BMI2+ADX SOS Montgomery squarings (triangular product + fused double/diag + SOS reduce).
// local
[[nodiscard]] AlVal xa_rt_mont_sqr_hw_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_mont_sqr_hw"),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    sub_ri(int64_t{4}, int64_t{40}),
    mov_mr(int64_t{4}, int64_t{0}, int64_t{7}),
    mov_mr(int64_t{4}, int64_t{16}, int64_t{9}),
    mov_rr(int64_t{12}, int64_t{6}),
    mov_rr(int64_t{13}, int64_t{2}),
    mov_rr(int64_t{14}, int64_t{1}),
    mov_rr(int64_t{15}, int64_t{8}),
    mov_rr(int64_t{3}, int64_t{8}),
    shl_ri(int64_t{3}, int64_t{3}),
    label(".Lms_cnt"),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rr(int64_t{7}, int64_t{14}),
    mov_rr(int64_t{1}, int64_t{15}),
    shl_ri(int64_t{1}, int64_t{1}),
    label(".Lms_z")
  );
  const auto a1 = xa_asm(
    xa_aead_stq(a0, int64_t{7}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{8}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", ".Lms_z"),
    cmp_ri(int64_t{15}, int64_t{1}),
    jcc("be", ".Lms_dg0"),
    xor_rr(int64_t{8}, int64_t{8}),
    mov_rr(int64_t{5}, int64_t{15}),
    sub_ri(int64_t{5}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{24}, int64_t{12}),
    mov_rr(int64_t{0}, int64_t{14}),
    add_ri(int64_t{0}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{32}, int64_t{0}),
    label(".Lms_tri"),
    mov_rm(int64_t{6}, int64_t{4}, int64_t{24})
  );
  const auto a2 = xa_asm(
    xa_aead_ldq(a1, int64_t{2}, int64_t{6}, int64_t{0}),
    add_ri(int64_t{6}, int64_t{8}),
    mov_mr(int64_t{4}, int64_t{24}, int64_t{6}),
    mov_rm(int64_t{7}, int64_t{4}, int64_t{32}),
    mov_rr(int64_t{1}, int64_t{5}),
    xor_rr(int64_t{10}, int64_t{10})
  );
  const auto a3 = xa_modexp_madd_loop(a2, ".Lms_t8", ".Lms_t4", ".Lms_t1c", ".Lms_t1", ".Lms_td");
  const auto a4 = xa_asm(
    xa_aead_stq(a3, int64_t{7}, int64_t{0}, int64_t{10}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{32}),
    add_ri(int64_t{0}, int64_t{16}),
    mov_mr(int64_t{4}, int64_t{32}, int64_t{0}),
    sub_ri(int64_t{5}, int64_t{1}),
    jcc("ne", ".Lms_tri"),
    label(".Lms_dg0"),
    mov_rr(int64_t{6}, int64_t{12}),
    mov_rr(int64_t{7}, int64_t{14}),
    mov_rr(int64_t{1}, int64_t{15}),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{11}, int64_t{11}),
    label(".Lms_dg")
  );
  const auto a5 = xa_aead_ldq(
    xa_aead_ldq(
      xa_aead_mulx(
        xa_aead_ldq(a4, int64_t{2}, int64_t{6}, int64_t{0}),
        int64_t{9},
        int64_t{0},
        int64_t{2}
      ),
      int64_t{8},
      int64_t{7},
      int64_t{0}
    ),
    int64_t{5},
    int64_t{7},
    int64_t{8}
  );
  const auto a6 = xa_asm(
    a5,
    add_rr(int64_t{8}, int64_t{8}),
    adc_rr(int64_t{5}, int64_t{5}),
    sbb_rr(int64_t{2}, int64_t{2}),
    neg_r(int64_t{2}),
    or_rr(int64_t{8}, int64_t{10}),
    mov_rr(int64_t{10}, int64_t{2}),
    add_rr(int64_t{11}, int64_t{11}),
    adc_rr(int64_t{8}, int64_t{0}),
    adc_rr(int64_t{5}, int64_t{9}),
    sbb_rr(int64_t{11}, int64_t{11})
  );
  const auto a7 = xa_asm(
    xa_aead_stq(
      xa_aead_stq(a6, int64_t{7}, int64_t{0}, int64_t{8}),
      int64_t{7},
      int64_t{8},
      int64_t{5}
    ),
    add_ri(int64_t{6}, int64_t{8}),
    add_ri(int64_t{7}, int64_t{16}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", ".Lms_dg")
  );
  const auto a8 = xa_asm(
    xa_modexp_sos_reduce(a7, ".Lms_"),
    mov_rm(int64_t{12}, int64_t{4}, int64_t{0}),
    mov_rm(int64_t{0}, int64_t{4}, int64_t{16}),
    sub_ri(int64_t{0}, int64_t{1}),
    mov_mr(int64_t{4}, int64_t{16}, int64_t{0}),
    jcc("ne", ".Lms_cnt")
  );
  return xa_modexp_leaf_exit(a8, int64_t{40});
}

/// Emit `rt_mont_gather_hw(rdi = dst, rsi = tbl, rdx = idx, rcx = nlimbs) -> 1`:
/// Constant-time AVX2 linear masked gather over all 16 table entries (`idx` secret, `vzeroall` + GPR scrub).
// local
[[nodiscard]] AlVal xa_rt_mont_gather_hw_onto(auto acc) {
  const auto a0 = xa_asm(
    xa_aead_vzeroall(xa_asm(acc, label("rt_mont_gather_hw"), push(int64_t{3}))),
    shl_ri(int64_t{1}, int64_t{3}),
    mov_rr(int64_t{8}, int64_t{7}),
    mov_rr(int64_t{9}, int64_t{1}),
    xor_rr(int64_t{0}, int64_t{0}),
    label(".Lmg_z")
  );
  const auto a1 = xa_asm(
    xa_aead_stq(a0, int64_t{8}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{8}, int64_t{8}),
    sub_ri(int64_t{9}, int64_t{8}),
    jcc("ne", ".Lmg_z"),
    xor_rr(int64_t{8}, int64_t{8}),
    label(".Lmg_out"),
    mov_rr(int64_t{10}, int64_t{8}),
    xor_rr(int64_t{10}, int64_t{2}),
    mov_rr(int64_t{11}, int64_t{10}),
    neg_r(int64_t{11}),
    or_rr(int64_t{10}, int64_t{11}),
    sar_ri(int64_t{10}, int64_t{63}),
    not_r(int64_t{10})
  );
  const auto a2 = xa_asm(
    xa_aead_vx(
      xa_ecc_vmovq(a1, int64_t{3}, int64_t{10}),
      int64_t{1},
      int64_t{1},
      int64_t{2},
      int64_t{0},
      int64_t{89},
      int64_t{3},
      int64_t{3},
      int64_t{-1}
    ),
    mov_rr(int64_t{0}, int64_t{7}),
    mov_rr(int64_t{9}, int64_t{1}),
    cmp_ri(int64_t{9}, int64_t{32}),
    jcc("b", ".Lmg_1c"),
    label(".Lmg_4")
  );
  const auto a3 = xa_aead_yst(
    xa_aead_vpor(
      xa_aead_vxm(
        xa_aead_yld(a2, int64_t{0}, int64_t{0}, int64_t{0}),
        int64_t{1},
        int64_t{1},
        int64_t{1},
        int64_t{3},
        int64_t{219},
        int64_t{1},
        int64_t{6},
        int64_t{0},
        int64_t{-1}
      ),
      int64_t{0},
      int64_t{0},
      int64_t{1}
    ),
    int64_t{0},
    int64_t{0},
    int64_t{0}
  );
  const auto a4 = xa_asm(
    a3,
    add_ri(int64_t{0}, int64_t{32}),
    add_ri(int64_t{6}, int64_t{32}),
    sub_ri(int64_t{9}, int64_t{32}),
    cmp_ri(int64_t{9}, int64_t{32}),
    jcc("ae", ".Lmg_4"),
    label(".Lmg_1c"),
    cmp_ri(int64_t{9}, int64_t{0}),
    jcc("e", ".Lmg_nx"),
    label(".Lmg_1")
  );
  const auto a5 = xa_aead_stq(
    xa_asm(
      xa_aead_ldq(
        xa_aead_ldq(a4, int64_t{11}, int64_t{6}, int64_t{0}),
        int64_t{3},
        int64_t{0},
        int64_t{0}
      ),
      and_rr(int64_t{11}, int64_t{10}),
      or_rr(int64_t{3}, int64_t{11})
    ),
    int64_t{0},
    int64_t{0},
    int64_t{3}
  );
  const auto a6 = xa_asm(
    a5,
    add_ri(int64_t{0}, int64_t{8}),
    add_ri(int64_t{6}, int64_t{8}),
    sub_ri(int64_t{9}, int64_t{8}),
    jcc("ne", ".Lmg_1"),
    label(".Lmg_nx"),
    add_ri(int64_t{8}, int64_t{1}),
    cmp_ri(int64_t{8}, int64_t{16}),
    jcc("b", ".Lmg_out")
  );
  return xa_asm(
    xa_aead_vzeroall(a6),
    pop(int64_t{3}),
    xor_rr(int64_t{1}, int64_t{1}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{6}, int64_t{6}),
    xor_rr(int64_t{7}, int64_t{7}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{11}, int64_t{11}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

/// Emit `rt_mont_rmodn_hw(rdi = dst, rsi = mod, rdx = tmp, rcx = nlimbs) -> 1`:
/// Constant-time computation of `R mod N = 2^(64*nlimbs) mod N` via `64*nlimbs` fused x86-64 modular doublings.
// local
[[nodiscard]] AlVal xa_rt_mont_rmodn_hw_onto(auto acc) {
  const auto a0 = xa_asm(
    acc,
    label("rt_mont_rmodn_hw"),
    push(int64_t{3}),
    push(int64_t{5}),
    push(int64_t{12}),
    push(int64_t{13}),
    push(int64_t{14}),
    push(int64_t{15}),
    mov_rr(int64_t{12}, int64_t{7}),
    mov_rr(int64_t{13}, int64_t{6}),
    mov_rr(int64_t{14}, int64_t{2}),
    mov_rr(int64_t{15}, int64_t{1}),
    xor_rr(int64_t{0}, int64_t{0}),
    mov_rr(int64_t{7}, int64_t{12}),
    mov_rr(int64_t{1}, int64_t{15}),
    label(".Lmr_z")
  );
  const auto a1 = xa_asm(
    xa_aead_stq(a0, int64_t{7}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{8}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", ".Lmr_z"),
    mov_ri(int64_t{0}, int64_t{1})
  );
  const auto a2 = xa_asm(
    xa_aead_stq(a1, int64_t{12}, int64_t{0}, int64_t{0}),
    mov_rr(int64_t{5}, int64_t{15}),
    shl_ri(int64_t{5}, int64_t{6}),
    label(".Lmr_bit"),
    mov_rr(int64_t{7}, int64_t{12}),
    mov_rr(int64_t{6}, int64_t{13}),
    mov_rr(int64_t{3}, int64_t{14}),
    mov_rr(int64_t{1}, int64_t{15}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{9}, int64_t{9}),
    label(".Lmr_p1")
  );
  const auto a3 = xa_asm(
    xa_aead_ldq(a2, int64_t{0}, int64_t{7}, int64_t{0}),
    mov_rr(int64_t{10}, int64_t{0}),
    shl_ri(int64_t{10}, int64_t{1}),
    or_rr(int64_t{10}, int64_t{8}),
    shr_ri(int64_t{0}, int64_t{63}),
    mov_rr(int64_t{8}, int64_t{0})
  );
  const auto a4 = xa_aead_stq(
    xa_asm(
      xa_modexp_sbbq_m(
        xa_asm(
          xa_aead_stq(a3, int64_t{7}, int64_t{0}, int64_t{10}),
          add_rr(int64_t{9}, int64_t{9})
        ),
        int64_t{10},
        int64_t{6},
        int64_t{0}
      ),
      sbb_rr(int64_t{9}, int64_t{9})
    ),
    int64_t{3},
    int64_t{0},
    int64_t{10}
  );
  const auto a5 = xa_asm(
    a4,
    add_ri(int64_t{7}, int64_t{8}),
    add_ri(int64_t{6}, int64_t{8}),
    add_ri(int64_t{3}, int64_t{8}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", ".Lmr_p1"),
    mov_rr(int64_t{0}, int64_t{8}),
    add_rr(int64_t{9}, int64_t{9})
  );
  const auto a6 = xa_asm(
    xa_ecc_grp1_i8(a5, int64_t{3}, int64_t{0}, int64_t{0}),
    sbb_rr(int64_t{9}, int64_t{9}),
    mov_rr(int64_t{7}, int64_t{12}),
    mov_rr(int64_t{3}, int64_t{14}),
    mov_rr(int64_t{1}, int64_t{15}),
    label(".Lmr_p2")
  );
  const auto a7 = xa_asm(
    xa_aead_ldq(
      xa_aead_ldq(a6, int64_t{0}, int64_t{3}, int64_t{0}),
      int64_t{2},
      int64_t{7},
      int64_t{0}
    ),
    xor_rr(int64_t{2}, int64_t{0}),
    and_rr(int64_t{2}, int64_t{9}),
    xor_rr(int64_t{0}, int64_t{2})
  );
  const auto a8 = xa_asm(
    xa_aead_stq(a7, int64_t{7}, int64_t{0}, int64_t{0}),
    add_ri(int64_t{7}, int64_t{8}),
    add_ri(int64_t{3}, int64_t{8}),
    sub_ri(int64_t{1}, int64_t{1}),
    jcc("ne", ".Lmr_p2"),
    sub_ri(int64_t{5}, int64_t{1}),
    jcc("ne", ".Lmr_bit")
  );
  return xa_asm(
    a8,
    pop(int64_t{15}),
    pop(int64_t{14}),
    pop(int64_t{13}),
    pop(int64_t{12}),
    pop(int64_t{5}),
    pop(int64_t{3}),
    xor_rr(int64_t{1}, int64_t{1}),
    xor_rr(int64_t{2}, int64_t{2}),
    xor_rr(int64_t{6}, int64_t{6}),
    xor_rr(int64_t{7}, int64_t{7}),
    xor_rr(int64_t{8}, int64_t{8}),
    xor_rr(int64_t{9}, int64_t{9}),
    xor_rr(int64_t{10}, int64_t{10}),
    xor_rr(int64_t{11}, int64_t{11}),
    mov_ri(int64_t{0}, int64_t{1}),
    ret()
  );
}

/// Emit `rt_modexp_hw_probe(rdi) -> rax`: 1 (portable) when `ALIEN_NO_HW_MOD=1`, else 3 when AVX2 (bit 5), BMI2 (bit 8)
/// and ADX (bit 19) of CPUID.7.0:EBX are present (with OSXSAVE + AVX state), else 1.
// local
[[nodiscard]] AlVal xa_rt_modexp_probe_onto(auto acc) {
  return xa_rt_env_cpuid_probe_onto(
    acc,
    "rt_modexp_hw_probe",
    ".Lmep_",
    sexp(int64_t{1162431553}, int64_t{1330536270}, int64_t{1599555679}, int64_t{1027886925}),
    int64_t{524576},
    int64_t{1},
    int64_t{3},
    int64_t{0},
    int64_t{0}
  );
}

/// True when `bytes-modexp-ct` is present in the shaken runtime routine set `rt-names`.
[[nodiscard]] AlVal xa_rt_modexp_needed_p(auto rt_names) {
  return (!(al_is_null(xa_sb_has_p("rt_w1d_modexp_hw_flags", rt_names))));
}

/// Emit the modexp CPUID probe, BMI2+ADX SOS multiply/squaring leaves, R mod N leaf, and AVX2 constant-time gather leaf.
[[nodiscard]] AlVal xa_rt_modexp_x64_ir() {
  return al_reverse(xa_rt_mont_rmodn_hw_onto(xa_rt_mont_gather_hw_onto(xa_rt_mont_sqr_hw_onto(xa_rt_mont_mul_hw_onto(xa_rt_modexp_probe_onto(nullptr))))));
}

