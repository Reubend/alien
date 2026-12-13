// [Alien pure view (cpp) | 107 fns, 0 structs | 0 effectful]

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

[[nodiscard]] AlVal xa_a64ae_wipe_all_vregs(auto acc);
[[nodiscard]] AlVal xa_a64ae_wipe_gcm_frame(auto acc);
[[nodiscard]] AlVal xa_a64ae_wipe_frame(auto acc, auto off, auto n);
[[nodiscard]] AlVal xa_a64ae_zero_vregs(auto acc, auto regs);

/// Emit `dst = SubWord(src)` for a 32-bit word: broadcast it to all four columns so ShiftRows is the identity, then
/// AESE against the zero key in v6 (clobbers v7).
// local
[[nodiscard]] AlVal xa_a64ae_subword(auto acc, auto dst, auto src) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-dup-gpr"), al_sym("s4"), int64_t{7}, src), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-aese"), int64_t{7}, int64_t{6}), _x_th_2);
  return al_cons(al_list(al_sym("v-umov-s"), dst, int64_t{7}, int64_t{0}), _x_th_3);
}

/// Store 32-bit words from registers `regs` to consecutive `[sp + off]` slots.
// local
[[nodiscard]] AlVal xa_a64ae_store_words(auto acc, auto regs, auto off) {
  if (al_is_null(regs)) {
    return acc;
  } else {
    return xa_a64ae_store_words(
      al_cons(al_list(al_sym("str-w"), al_head(regs), int64_t{31}, off), acc),
      al_tail(regs),
      (off + int64_t{4})
    );
  }
}

/// Load 32-bit words from `[base + off]` into registers `regs`.
// local
[[nodiscard]] AlVal xa_a64ae_load_words(auto acc, auto regs, auto base, auto off) {
  if (al_is_null(regs)) {
    return acc;
  } else {
    return xa_a64ae_load_words(
      al_cons(al_list(al_sym("ldr-w"), al_head(regs), base, off), acc),
      al_tail(regs),
      base,
      (off + int64_t{4})
    );
  }
}

/// Apply the FIPS 197 prefix chain `w[0] ^= t; w[i] ^= w[i-1]` over registers `regs`.
// local
[[nodiscard]] AlVal xa_a64ae_chain(auto acc, auto prev, auto regs) {
  if (al_is_null(regs)) {
    return acc;
  } else {
    return xa_a64ae_chain(
      al_cons(al_list(al_sym("eor-r"), al_head(regs), al_head(regs), prev), acc),
      al_head(regs),
      al_tail(regs)
    );
  }
}

/// Emit one expansion step: `t` = SubWord(`src`) (rotated with rcon when `rcon` > 0), chain over `regs`, store at
/// `[sp + off]` (uses x9, x10).
// local
[[nodiscard]] AlVal xa_a64ae_exp_step(auto acc, auto src, auto rcon, auto regs, auto off) {
  const auto a0 = xa_a64ae_subword(acc, int64_t{9}, src);
  const auto a1 = [&]() -> AlVal {
    if (rcon > int64_t{0}) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ror-i32"), int64_t{9}, int64_t{9}, int64_t{8}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("movz"), int64_t{10}, rcon, int64_t{0}), _x_th_2);
      return al_cons(al_list(al_sym("eor-r"), int64_t{9}, int64_t{9}, int64_t{10}), _x_th_3);
    } else {
      return a0;
    }
  }();
  return xa_a64ae_store_words(xa_a64ae_chain(a1, int64_t{9}, regs), regs, off);
}

/// AES-128 schedule rounds from words x1..x4 into `[sp + off]`.
// local
[[nodiscard]] AlVal xa_a64ae_exp128_loop(auto acc, auto rcons, auto off) {
  if (al_is_null(rcons)) {
    return acc;
  } else {
    return xa_a64ae_exp128_loop(
      xa_a64ae_exp_step(
        acc,
        int64_t{4},
        al_head(rcons),
        sexp(int64_t{1}, int64_t{2}, int64_t{3}, int64_t{4}),
        off
      ),
      al_tail(rcons),
      (off + int64_t{16})
    );
  }
}

/// AES-256 schedule rounds from words x1..x8: even keys from SubWord(RotWord(w7)) + rcon, odd keys from SubWord(w3).
// local
[[nodiscard]] AlVal xa_a64ae_exp256_loop(auto acc, auto rcons, auto off) {
  const auto a1 = xa_a64ae_exp_step(
    acc,
    int64_t{8},
    al_head(rcons),
    sexp(int64_t{1}, int64_t{2}, int64_t{3}, int64_t{4}),
    off
  );
  if (al_is_null(al_tail(rcons))) {
    return a1;
  } else {
    return xa_a64ae_exp256_loop(
      xa_a64ae_exp_step(
        a1,
        int64_t{4},
        int64_t{0},
        sexp(int64_t{5}, int64_t{6}, int64_t{7}, int64_t{8}),
        (off + int64_t{16})
      ),
      al_tail(rcons),
      (off + int64_t{32})
    );
  }
}

/// Load round keys rk[i..nr] from `[sp + 16 * i]` into v(16 + i).
// local
[[nodiscard]] AlVal xa_a64ae_load_keys(auto acc, auto i, auto nr) {
  if (i > nr) {
    return acc;
  } else {
    return xa_a64ae_load_keys(
      al_cons(al_list(al_sym("ldr-q"), (int64_t{16} + i), int64_t{31}, (int64_t{16} * i)), acc),
      (i + int64_t{1}),
      nr
    );
  }
}

/// Expand the AES key at `[x11]` (`nr` = 10: 16 bytes, 14: 32 bytes) into `[sp + 0..]` and v16..v(16 + nr).
/// Clobbers x1..x10, v6 and v7.
// local
[[nodiscard]] AlVal xa_a64ae_expand(auto acc, auto nr) {
  const auto a0 = al_cons(al_list(al_sym("v-movi0"), int64_t{6}), acc);
  return xa_a64ae_load_keys(
    [&]() -> AlVal {
      if (nr == int64_t{14}) {
        return xa_a64ae_exp256_loop(
          xa_a64ae_store_words(
            xa_a64ae_load_words(
              a0,
              sexp(
                int64_t{1},
                int64_t{2},
                int64_t{3},
                int64_t{4},
                int64_t{5},
                int64_t{6},
                int64_t{7},
                int64_t{8}
              ),
              int64_t{11},
              int64_t{0}
            ),
            sexp(
              int64_t{1},
              int64_t{2},
              int64_t{3},
              int64_t{4},
              int64_t{5},
              int64_t{6},
              int64_t{7},
              int64_t{8}
            ),
            int64_t{0}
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
      } else {
        return xa_a64ae_exp128_loop(
          xa_a64ae_store_words(
            xa_a64ae_load_words(
              a0,
              sexp(int64_t{1}, int64_t{2}, int64_t{3}, int64_t{4}),
              int64_t{11},
              int64_t{0}
            ),
            sexp(int64_t{1}, int64_t{2}, int64_t{3}, int64_t{4}),
            int64_t{0}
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
    }(),
    int64_t{0},
    nr
  );
}

/// Apply AES rounds r..nr to block register `b` (AESE + AESMC pairs, final AESE + EOR with rk[nr]).
// local
[[nodiscard]] AlVal xa_a64ae_enc1_loop(auto acc, auto b, auto r, auto nr) {
  if (r == (nr - int64_t{1})) {
    return al_cons(al_list(al_sym("v-eor"), b, b, (int64_t{16} + nr)), al_cons(al_list(al_sym("v-aese"), b, (int64_t{16} + r)), acc));
  } else {
    return xa_a64ae_enc1_loop(
      al_cons(al_list(al_sym("v-aesmc"), b, b), al_cons(al_list(al_sym("v-aese"), b, (int64_t{16} + r)), acc)),
      b,
      (r + int64_t{1}),
      nr
    );
  }
}

/// Encrypt block register `b` in place with `nr` rounds.
// local
[[nodiscard]] AlVal xa_a64ae_enc1(auto acc, auto b, auto nr) {
  return xa_a64ae_enc1_loop(acc, b, int64_t{0}, nr);
}

/// Emit one round across v0..v3, keeping each AESE/AESMC pair adjacent except in the final round.
// local
[[nodiscard]] AlVal xa_a64ae_round4(auto acc, auto r, auto nr, auto b) {
  if (b == int64_t{4}) {
    return acc;
  } else {
    return xa_a64ae_round4(
      al_cons(al_if((r == (nr - int64_t{1})), [&]() { return al_list(al_sym("v-eor"), b, b, (int64_t{16} + nr)); }, [&]() { return al_list(al_sym("v-aesmc"), b, b); }), al_cons(al_list(al_sym("v-aese"), b, (int64_t{16} + r)), acc)),
      r,
      nr,
      (b + int64_t{1})
    );
  }
}

/// Emit rounds in [r, end) of the four independent counter blocks.
// local
[[nodiscard]] AlVal xa_a64ae_enc4(auto acc, auto r, auto end, auto nr) {
  if (r == end) {
    return acc;
  } else {
    return xa_a64ae_enc4(xa_a64ae_round4(acc, r, nr, int64_t{0}), (r + int64_t{1}), end, nr);
  }
}

/// Emit one carry-less product, initializing or XORing into its accumulator. v31 is the temporary for accumulation.
// local
[[nodiscard]] AlVal xa_a64ae_product(auto acc, auto op, auto dst, auto a, auto h, auto first) {
  if (al_truthy(first)) {
    return al_cons(al_list(op, dst, a, h), acc);
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(op, int64_t{31}, a, h), _x_th_1);
    return al_cons(al_list(al_sym("v-eor"), dst, dst, int64_t{31}), _x_th_2);
  }
}

/// Accumulate a Karatsuba product in v4/v5/v6. The cross term is reconstructed once after all products are summed.
/// Clobbers `a` and v31; PMULL reduces four half-products to three using (a.lo ^ a.hi) * (h.lo ^ h.hi).
// local
[[nodiscard]] AlVal xa_a64ae_mul(auto acc, auto a, auto h, auto first) {
  const auto a0 = xa_a64ae_product(acc, al_sym("v-pmull"), int64_t{4}, a, h, first);
  const auto a1 = xa_a64ae_product(a0, al_sym("v-pmull2"), int64_t{5}, a, h, first);
  return xa_a64ae_product(
    [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a1;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-ext"), int64_t{31}, a, a, int64_t{8}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-eor"), a, a, int64_t{31}), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("v-ext"), int64_t{31}, h, h, int64_t{8}), _x_th_3);
      return al_cons(al_list(al_sym("v-eor"), int64_t{31}, int64_t{31}, h), _x_th_4);
    }(),
    al_sym("v-pmull"),
    int64_t{6},
    a,
    int64_t{31},
    first
  );
}

/// Recover the middle term and fold word 3 then word 2 by 0x87 (v15) to reduce to 128 bits.
// local
[[nodiscard]] AlVal xa_a64ae_reduce(auto acc, auto out) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-eor"), int64_t{6}, int64_t{6}, int64_t{4}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-eor"), int64_t{6}, int64_t{6}, int64_t{5}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("v-ext"), int64_t{7}, int64_t{4}, int64_t{5}, int64_t{8}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("v-eor"), int64_t{6}, int64_t{6}, int64_t{7}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("v-pmull2"), int64_t{7}, int64_t{5}, int64_t{15}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("v-eor"), int64_t{6}, int64_t{6}, int64_t{7}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("v-pmull2"), int64_t{7}, int64_t{6}, int64_t{15}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("v-zip1-d"), out, int64_t{4}, int64_t{6}), _x_th_8);
  return al_cons(al_list(al_sym("v-eor"), out, out, int64_t{7}), _x_th_9);
}

/// GHASH one raw block in v0 into X (v8): X = (X ^ rbit(v0)) * H.
// local
[[nodiscard]] AlVal xa_a64ae_hash1(auto acc) {
  return xa_a64ae_reduce(
    xa_a64ae_mul(
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-rbit"), int64_t{0}, int64_t{0}), _x_th_1);
        return al_cons(al_list(al_sym("v-eor"), int64_t{0}, int64_t{0}, int64_t{8}), _x_th_2);
      }(),
      int64_t{0},
      int64_t{11},
      true
    ),
    int64_t{8}
  );
}

/// GHASH four blocks at [ptr]: (X ^ C0) * H^4 ^ C1 * H^3 ^ C2 * H^2 ^ C3 * H, followed by one reduction.
/// In the stitched seal loop, emit an AES round before each product and before the reduction of the previous batch.
// local
[[nodiscard]] AlVal xa_a64ae_hash4(auto acc, auto ptr, auto i, auto nr) {
  const auto a0 = al_if((nr > int64_t{0}), [&]() { return xa_a64ae_round4(acc, i, nr, int64_t{0}); }, [&]() { return acc; });
  if (i == int64_t{4}) {
    return xa_a64ae_reduce(a0, int64_t{8});
  } else {
    const auto a1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-q"), int64_t{7}, ptr, (int64_t{16} * i)), _x_th_1);
      return al_cons(al_list(al_sym("v-rbit"), int64_t{7}, int64_t{7}), _x_th_2);
    }();
    const auto a2 = al_if((i == int64_t{0}), [&]() { return al_cons(al_list(al_sym("v-eor"), int64_t{7}, int64_t{7}, int64_t{8}), a1); }, [&]() { return a1; });
    return xa_a64ae_hash4(
      xa_a64ae_mul(a2, int64_t{7}, (int64_t{14} - i), (i == int64_t{0})),
      ptr,
      (i + int64_t{1}),
      nr
    );
  }
}

/// Copy `cnt` (1..15) bytes from `[src]` into the zeroed `[sp + 240]` block and load it into v0. The up-counting
/// frame index x16 = 240 + i < 240 + cnt bounds every stack store to the block (clobbers `src`, `cnt`, x16, x17).
// local
[[nodiscard]] AlVal xa_a64ae_partial(auto acc, auto lbl, auto src, auto cnt) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{240}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{248}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("movz"), int64_t{16}, int64_t{240}, int64_t{0}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("sub-i"), src, src, int64_t{240}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("add-i"), cnt, cnt, int64_t{240}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("lbl"), lbl), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("ldr-rb"), int64_t{17}, src, int64_t{16}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("str-rb"), int64_t{17}, int64_t{31}, int64_t{16}, int64_t{0}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("add-i"), int64_t{16}, int64_t{16}, int64_t{1}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("cmp-r"), int64_t{16}, cnt), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("bcond"), "lo", lbl), _x_th_11);
  return al_cons(al_list(al_sym("ldr-q"), int64_t{0}, int64_t{31}, int64_t{240}), _x_th_12);
}

/// GHASH `len` bytes at `[ptr]` (4-block aggregated, then 1-block, then zero-padded partial) into X; label prefix
/// `p` must be unique per call site. Clobbers `ptr` and `len` (the partial-block copy leaves them biased, not at
/// the buffer end), so callers reload them before reuse.
// local
[[nodiscard]] AlVal xa_a64ae_hash_buf(auto acc, auto p, auto ptr, auto len) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), al_cat(p, "4")), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("cmp-i"), len, int64_t{64}), _x_th_2);
    return al_cons(al_list(al_sym("bcond"), "lo", al_cat(p, "1")), _x_th_3);
  }();
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_hash4(a0, ptr, int64_t{0}, int64_t{0});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("add-i"), ptr, ptr, int64_t{64}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("sub-i"), len, len, int64_t{64}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("b"), al_cat(p, "4")), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("lbl"), al_cat(p, "1")), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("cmp-i"), len, int64_t{16}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("bcond"), "lo", al_cat(p, "r")), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("ldr-q"), int64_t{0}, ptr, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("add-i"), ptr, ptr, int64_t{16}), _x_th_8);
    return al_cons(al_list(al_sym("sub-i"), len, len, int64_t{16}), _x_th_9);
  }();
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_hash1(a1);
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("b"), al_cat(p, "1")), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("lbl"), al_cat(p, "r")), _x_th_2);
    return al_cons(al_list(al_sym("cbz"), len, al_cat(p, "d")), _x_th_3);
  }();
  return al_cons(al_list(al_sym("lbl"), al_cat(p, "d")), xa_a64ae_hash1(xa_a64ae_partial(a2, al_cat(p, "c"), ptr, len)));
}

/// Advance the CTR state and write the next big-endian counter block into `b`.
// local
[[nodiscard]] AlVal xa_a64ae_ctr_next(auto acc, auto b) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-add"), al_sym("s4"), int64_t{9}, int64_t{9}, int64_t{10}), _x_th_1);
  return al_cons(al_list(al_sym("v-rev32"), b, int64_t{9}), _x_th_2);
}

/// Load round keys rk[i..nr] from `[base + off + 16*i]` into v(16 + i).
// local
[[nodiscard]] AlVal xa_a64ae_load_keys_base(auto acc, auto base, auto off, auto i, auto nr) {
  if (i > nr) {
    return acc;
  } else {
    return xa_a64ae_load_keys_base(
      al_cons(al_list(al_sym("ldr-q"), (int64_t{16} + i), base, (off + (int64_t{16} * i))), acc),
      base,
      off,
      (i + int64_t{1}),
      nr
    );
  }
}

/// Store round keys v(16 + i)..v(16 + nr) into `[base + off + 16*i]`.
// local
[[nodiscard]] AlVal xa_a64ae_store_keys_base(auto acc, auto base, auto off, auto i, auto nr) {
  if (i > nr) {
    return acc;
  } else {
    return xa_a64ae_store_keys_base(
      al_cons(al_list(al_sym("str-q"), (int64_t{16} + i), base, (off + (int64_t{16} * i))), acc),
      base,
      off,
      (i + int64_t{1}),
      nr
    );
  }
}

/// Emit the leaf prologue: frame, d8..d15 saves, ctx in x15.
/// Supports expanded schedule cache via ctx[88]=cep, ctx[96]=cmode (2=HIT: load rk[0..nr] & H^1..H^4 from cep;
/// 1=FILL: expand rk[0..nr] & H^1..H^4 and save into [cep+64] / [cep+304]; 0=uncached).
// local
[[nodiscard]] AlVal xa_a64ae_gcm_prologue(auto acc, auto nr, auto p) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{352}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("stp-d-off"), int64_t{8}, int64_t{9}, int64_t{31}, int64_t{36}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("stp-d-off"), int64_t{10}, int64_t{11}, int64_t{31}, int64_t{38}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("stp-d-off"), int64_t{12}, int64_t{13}, int64_t{31}, int64_t{40}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("stp-d-off"), int64_t{14}, int64_t{15}, int64_t{31}, int64_t{42}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("mov-rr"), int64_t{15}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("movz"), int64_t{9}, int64_t{135}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{15}, int64_t{9}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("ldr-x"), int64_t{11}, int64_t{15}, int64_t{88}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("ldr-x"), int64_t{12}, int64_t{15}, int64_t{96}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("cmp-i"), int64_t{12}, int64_t{2}), _x_th_11);
    return al_cons(al_list(al_sym("bcond"), "ne", al_cat(p, "_kexp")), _x_th_12);
  }();
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_load_keys_base(a0, int64_t{11}, int64_t{64}, int64_t{0}, nr);
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-q"), int64_t{11}, int64_t{11}, int64_t{304}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-q"), int64_t{12}, int64_t{11}, int64_t{320}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-q"), int64_t{13}, int64_t{11}, int64_t{336}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("ldr-q"), int64_t{14}, int64_t{11}, int64_t{352}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("b"), al_cat(p, "_kdone")), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_kexp")), _x_th_6);
    return al_cons(al_list(al_sym("ldr-x"), int64_t{11}, int64_t{15}, int64_t{0}), _x_th_7);
  }();
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_enc1(
      al_cons(al_list(al_sym("v-movi0"), int64_t{0}), xa_a64ae_expand(a1, nr)),
      int64_t{0},
      nr
    );
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-rbit"), int64_t{11}, int64_t{0}), _x_th_1);
    return al_cons(al_list(al_sym("v-mov"), int64_t{0}, int64_t{11}), _x_th_2);
  }();
  const auto a3 = xa_a64ae_reduce(xa_a64ae_mul(a2, int64_t{0}, int64_t{11}, true), int64_t{12});
  const auto a4 = xa_a64ae_reduce(
    xa_a64ae_mul(
      al_cons(al_list(al_sym("v-mov"), int64_t{0}, int64_t{12}), a3),
      int64_t{0},
      int64_t{11},
      true
    ),
    int64_t{13}
  );
  const auto a5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_reduce(
      xa_a64ae_mul(
        al_cons(al_list(al_sym("v-mov"), int64_t{0}, int64_t{13}), a4),
        int64_t{0},
        int64_t{11},
        true
      ),
      int64_t{14}
    );
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-x"), int64_t{11}, int64_t{15}, int64_t{88}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-x"), int64_t{12}, int64_t{15}, int64_t{96}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("cmp-i"), int64_t{12}, int64_t{1}), _x_th_3);
    return al_cons(al_list(al_sym("bcond"), "ne", al_cat(p, "_kdone")), _x_th_4);
  }();
  const auto a6 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_store_keys_base(a5, int64_t{11}, int64_t{64}, int64_t{0}, nr);
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("str-q"), int64_t{11}, int64_t{11}, int64_t{304}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("str-q"), int64_t{12}, int64_t{11}, int64_t{320}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("str-q"), int64_t{13}, int64_t{11}, int64_t{336}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("str-q"), int64_t{14}, int64_t{11}, int64_t{352}), _x_th_4);
    return al_cons(al_list(al_sym("lbl"), al_cat(p, "_kdone")), _x_th_5);
  }();
  return a6;
}

/// Compute J0 in big-endian byte order into v9 (12-byte fast path or SP 800-38D §7.1 GHASH over arbitrary IV).
/// Keeps x15 = ctx and v11..v15 intact; uses [sp + 240..255] scratch.
// local
[[nodiscard]] AlVal xa_a64ae_gcm_j0(auto acc, auto p) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-x"), int64_t{2}, int64_t{15}, int64_t{8}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-x"), int64_t{3}, int64_t{15}, int64_t{80}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("cmp-i"), int64_t{3}, int64_t{12}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("bcond"), "ne", al_cat(p, "_j0_iv")), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("ldr-x"), int64_t{10}, int64_t{2}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("ldr-w"), int64_t{11}, int64_t{2}, int64_t{8}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("str-x"), int64_t{10}, int64_t{31}, int64_t{240}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("str-w"), int64_t{11}, int64_t{31}, int64_t{248}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("movz"), int64_t{12}, int64_t{256}, int64_t{1}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("str-w"), int64_t{12}, int64_t{31}, int64_t{252}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("ldr-q"), int64_t{9}, int64_t{31}, int64_t{240}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("b"), al_cat(p, "_j0_done")), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_j0_iv")), _x_th_13);
    return al_cons(al_list(al_sym("v-movi0"), int64_t{8}), _x_th_14);
  }();
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_hash_buf(a0, al_cat(p, "_iv"), int64_t{2}, int64_t{3});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{240}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-x"), int64_t{14}, int64_t{15}, int64_t{80}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ubfm"), int64_t{14}, int64_t{14}, int64_t{61}, int64_t{60}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("rev"), int64_t{14}, int64_t{14}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("str-x"), int64_t{14}, int64_t{31}, int64_t{248}), _x_th_5);
    return al_cons(al_list(al_sym("ldr-q"), int64_t{0}, int64_t{31}, int64_t{240}), _x_th_6);
  }();
  [[maybe_unused]] const auto _x_th_1 = xa_a64ae_hash1(a1);
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-rbit"), int64_t{9}, int64_t{8}), _x_th_1);
  return al_cons(al_list(al_sym("lbl"), al_cat(p, "_j0_done")), _x_th_2);
}

/// Emit GCM setup: J0, E(K, J0) at `[sp + 256]`, CTR state, increment, zero X, ctx fields in x3..x9.
/// Round keys v16..v(16+nr), H^1..H^4 (v11..v14), and G (v15) are already populated by xa-a64ae-gcm-prologue.
// local
[[nodiscard]] AlVal xa_a64ae_gcm_setup(auto acc, auto nr, auto p) {
  const auto a4 = al_cons(al_list(al_sym("v-mov"), int64_t{0}, int64_t{9}), xa_a64ae_gcm_j0(acc, p));
  [[maybe_unused]] const auto _x_th_1 = xa_a64ae_enc1(a4, int64_t{0}, nr);
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{31}, int64_t{256}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-rev32"), int64_t{9}, int64_t{9}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("v-movi0"), int64_t{10}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("movz"), int64_t{12}, int64_t{1}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("v-ins-s"), int64_t{10}, int64_t{12}, int64_t{3}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("v-movi0"), int64_t{8}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("ldr-x"), int64_t{3}, int64_t{15}, int64_t{16}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("ldr-x"), int64_t{4}, int64_t{15}, int64_t{24}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("ldr-x"), int64_t{5}, int64_t{15}, int64_t{32}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("ldr-x"), int64_t{6}, int64_t{15}, int64_t{40}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("ldr-x"), int64_t{7}, int64_t{15}, int64_t{48}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("ldr-x"), int64_t{8}, int64_t{15}, int64_t{56}), _x_th_12);
  return al_cons(al_list(al_sym("ldr-x"), int64_t{9}, int64_t{15}, int64_t{64}), _x_th_13);
}

/// Emit the next batch of CTR blocks in v0..v3, then load all input before storing any output.
// local
[[nodiscard]] AlVal xa_a64ae_ctr4_blocks(auto acc, auto b) {
  if (b == int64_t{4}) {
    return acc;
  } else {
    return xa_a64ae_ctr4_blocks(xa_a64ae_ctr_next(acc, b), (b + int64_t{1}));
  }
}

/// XOR the four input blocks against the just-encrypted counters and store the resulting batch.
// local
[[nodiscard]] AlVal xa_a64ae_ctr4_store(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-q"), int64_t{4}, int64_t{10}, int64_t{0}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-q"), int64_t{5}, int64_t{10}, int64_t{16}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-q"), int64_t{6}, int64_t{10}, int64_t{32}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("ldr-q"), int64_t{7}, int64_t{10}, int64_t{48}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("v-eor"), int64_t{0}, int64_t{0}, int64_t{4}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("v-eor"), int64_t{1}, int64_t{1}, int64_t{5}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("v-eor"), int64_t{2}, int64_t{2}, int64_t{6}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("v-eor"), int64_t{3}, int64_t{3}, int64_t{7}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{12}, int64_t{0}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("str-q"), int64_t{1}, int64_t{12}, int64_t{16}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("str-q"), int64_t{2}, int64_t{12}, int64_t{32}), _x_th_11);
  return al_cons(al_list(al_sym("str-q"), int64_t{3}, int64_t{12}, int64_t{48}), _x_th_12);
}

/// Pipeline AES for the next batch with GHASH of the preceding batch (seal only). x13 is the pending output
/// pointer, or zero for the first batch and for every open batch, since open authenticates before this loop.
// local
[[nodiscard]] AlVal xa_a64ae_gcm_ctr4(auto acc, auto nr, auto p) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_ctr")), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("mov-rr"), int64_t{10}, int64_t{5}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("mov-rr"), int64_t{11}, int64_t{6}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("mov-rr"), int64_t{12}, int64_t{7}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("movz"), int64_t{13}, int64_t{0}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_b4")), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("cmp-i"), int64_t{11}, int64_t{64}), _x_th_7);
    return al_cons(al_list(al_sym("bcond"), "lo", al_cat(p, "_drain")), _x_th_8);
  }();
  const auto a1 = al_cons(al_list(al_sym("cbnz"), int64_t{13}, al_cat(p, "_stitched")), xa_a64ae_ctr4_blocks(a0, int64_t{0}));
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_enc4(a1, int64_t{0}, int64_t{5}, nr);
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("b"), al_cat(p, "_aes_rest")), _x_th_1);
    return al_cons(al_list(al_sym("lbl"), al_cat(p, "_stitched")), _x_th_2);
  }();
  const auto a3 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_aes_rest")), xa_a64ae_hash4(a2, int64_t{13}, int64_t{0}, nr));
  const auto a4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_ctr4_store(xa_a64ae_enc4(a3, int64_t{5}, nr, nr));
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("cbnz"), int64_t{9}, al_cat(p, "_next4")), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("mov-rr"), int64_t{13}, int64_t{12}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_next4")), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{64}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("add-i"), int64_t{12}, int64_t{12}, int64_t{64}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("sub-i"), int64_t{11}, int64_t{11}, int64_t{64}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("b"), al_cat(p, "_b4")), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_drain")), _x_th_8);
    return al_cons(al_list(al_sym("cbz"), int64_t{13}, al_cat(p, "_b1")), _x_th_9);
  }();
  return xa_a64ae_hash4(a4, int64_t{13}, int64_t{0}, int64_t{0});
}

/// Hash any remaining complete ciphertext blocks on seal; on open only XOR the keystream.
// local
[[nodiscard]] AlVal xa_a64ae_gcm_ctr_bulk(auto acc, auto nr, auto p) {
  const auto a3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_gcm_ctr4(acc, nr, p);
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_b1")), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("cmp-i"), int64_t{11}, int64_t{16}), _x_th_2);
    return al_cons(al_list(al_sym("bcond"), "lo", al_cat(p, "_rem")), _x_th_3);
  }();
  const auto a4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_enc1(xa_a64ae_ctr_next(a3, int64_t{0}), int64_t{0}, nr);
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-q"), int64_t{4}, int64_t{10}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-eor"), int64_t{0}, int64_t{0}, int64_t{4}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{12}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{16}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("add-i"), int64_t{12}, int64_t{12}, int64_t{16}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("sub-i"), int64_t{11}, int64_t{11}, int64_t{16}), _x_th_6);
    return al_cons(al_list(al_sym("cbnz"), int64_t{9}, al_cat(p, "_b1")), _x_th_7);
  }();
  return al_cons(al_list(al_sym("b"), al_cat(p, "_b1")), xa_a64ae_hash1(a4));
}

/// Emit the 0..15 byte CTR tail plus optional zero-copy 1-byte TLS 1.3 trailer (`ctx[104] = 256 | ict`, seal only).
/// Keystream lives at `[sp + 240]` and zero-padded ciphertext copy at `[sp + 272]`. Up-counting index
/// x16 = 240 + i (x17 = x16 + 32) keeps every stack access strictly inside `[sp + 240..287]`.
// local
[[nodiscard]] AlVal xa_a64ae_gcm_ctr_tail(auto acc, auto nr, auto p) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_rem")), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("cbnz"), int64_t{11}, al_cat(p, "_hasrem")), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("cbnz"), int64_t{9}, al_cat(p, "_pdone")), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("ldr-x"), int64_t{13}, int64_t{15}, int64_t{104}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("cbz"), int64_t{13}, al_cat(p, "_pdone")), _x_th_5);
    return al_cons(al_list(al_sym("lbl"), al_cat(p, "_hasrem")), _x_th_6);
  }();
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_enc1(xa_a64ae_ctr_next(a0, int64_t{0}), int64_t{0}, nr);
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{31}, int64_t{240}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{272}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{280}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("movz"), int64_t{16}, int64_t{240}, int64_t{0}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("sub-i"), int64_t{10}, int64_t{10}, int64_t{240}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("sub-i"), int64_t{12}, int64_t{12}, int64_t{240}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{240}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{11}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("bcond"), "hs", al_cat(p, "_rtrl")), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_rlp")), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("ldr-rb"), int64_t{13}, int64_t{10}, int64_t{16}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("ldr-rb"), int64_t{14}, int64_t{31}, int64_t{16}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("eor-r"), int64_t{13}, int64_t{13}, int64_t{14}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("str-rb"), int64_t{13}, int64_t{12}, int64_t{16}, int64_t{0}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("add-i"), int64_t{17}, int64_t{16}, int64_t{32}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("str-rb"), int64_t{13}, int64_t{31}, int64_t{17}, int64_t{0}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("add-i"), int64_t{16}, int64_t{16}, int64_t{1}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{11}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(al_sym("bcond"), "lo", al_cat(p, "_rlp")), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_rtrl")), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("cbnz"), int64_t{9}, al_cat(p, "_ok")), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(al_sym("ldr-x"), int64_t{13}, int64_t{15}, int64_t{104}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(al_sym("cbz"), int64_t{13}, al_cat(p, "_rhash")), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("ubfm"), int64_t{13}, int64_t{13}, int64_t{0}, int64_t{7}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(al_sym("ldr-rb"), int64_t{14}, int64_t{31}, int64_t{16}, int64_t{0}), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(al_sym("eor-r"), int64_t{13}, int64_t{13}, int64_t{14}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(al_sym("str-rb"), int64_t{13}, int64_t{12}, int64_t{16}, int64_t{0}), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(al_sym("add-i"), int64_t{17}, int64_t{16}, int64_t{32}), _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(al_sym("str-rb"), int64_t{13}, int64_t{31}, int64_t{17}, int64_t{0}), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_rhash")), _x_th_30);
    return al_cons(al_list(al_sym("ldr-q"), int64_t{0}, int64_t{31}, int64_t{272}), _x_th_31);
  }();
  [[maybe_unused]] const auto _x_th_1 = xa_a64ae_hash1(a1);
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_pdone")), _x_th_1);
  return al_cons(al_list(al_sym("cbnz"), int64_t{9}, al_cat(p, "_ok")), _x_th_2);
}

/// Emit tag computation, seal store / open constant-time compare, and the common epilogue. Erase all 32 vector
/// registers before restoring only the AAPCS64-preserved D halves, then erase the entire frame.
// local
[[nodiscard]] AlVal xa_a64ae_gcm_final(auto acc, auto p) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_len")), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-x"), int64_t{13}, int64_t{15}, int64_t{24}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-x"), int64_t{14}, int64_t{15}, int64_t{40}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("cbnz"), int64_t{9}, al_cat(p, "_len_nt")), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("ldr-x"), int64_t{16}, int64_t{15}, int64_t{104}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("cbz"), int64_t{16}, al_cat(p, "_len_nt")), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("add-i"), int64_t{14}, int64_t{14}, int64_t{1}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_len_nt")), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("ubfm"), int64_t{13}, int64_t{13}, int64_t{61}, int64_t{60}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("ubfm"), int64_t{14}, int64_t{14}, int64_t{61}, int64_t{60}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("rev"), int64_t{13}, int64_t{13}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("rev"), int64_t{14}, int64_t{14}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("str-x"), int64_t{13}, int64_t{31}, int64_t{240}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("str-x"), int64_t{14}, int64_t{31}, int64_t{248}), _x_th_14);
    return al_cons(al_list(al_sym("ldr-q"), int64_t{0}, int64_t{31}, int64_t{240}), _x_th_15);
  }();
  [[maybe_unused]] const auto _x_th_1 = xa_a64ae_hash1(a0);
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-rbit"), int64_t{0}, int64_t{8}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-q"), int64_t{1}, int64_t{31}, int64_t{256}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("v-eor"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("cbz"), int64_t{9}, al_cat(p, "_st")), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("ldr-q"), int64_t{1}, int64_t{8}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("v-eor"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("v-umov-d"), int64_t{13}, int64_t{0}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("v-umov-d"), int64_t{14}, int64_t{0}, int64_t{1}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("orr-r"), int64_t{13}, int64_t{13}, int64_t{14}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("cbz"), int64_t{13}, al_cat(p, "_ctr")), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("b"), al_cat(p, "_ret")), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_st")), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{8}, int64_t{0}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_ok")), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("lbl"), al_cat(p, "_ret")), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = xa_a64ae_wipe_all_vregs(_x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(al_sym("ldp-d-off"), int64_t{8}, int64_t{9}, int64_t{31}, int64_t{36}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(al_sym("ldp-d-off"), int64_t{10}, int64_t{11}, int64_t{31}, int64_t{38}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("ldp-d-off"), int64_t{12}, int64_t{13}, int64_t{31}, int64_t{40}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(al_sym("ldp-d-off"), int64_t{14}, int64_t{15}, int64_t{31}, int64_t{42}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = xa_a64ae_wipe_gcm_frame(_x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("movz"), int64_t{1}, int64_t{0}, int64_t{0}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(al_sym("movz"), int64_t{13}, int64_t{0}, int64_t{0}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(al_sym("movz"), int64_t{14}, int64_t{0}, int64_t{0}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(al_sym("movz"), int64_t{17}, int64_t{0}, int64_t{0}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{352}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_29);
  return al_cons(al_list(al_sym("ret")), _x_th_30);
}

/// Emit a complete AES-GCM leaf at label `lbl` for `nr` rounds with local label prefix `p`.
/// Flow: AAD hash; open hashes the ciphertext, verifies, then runs CTR; seal runs CTR + hash, then the tag.
// local
[[nodiscard]] AlVal xa_a64ae_gcm_ir(auto lbl, auto nr, auto p) {
  const auto a0 = xa_a64ae_gcm_setup(
    xa_a64ae_gcm_prologue(al_list(al_list(al_sym("lbl"), lbl)), nr, p),
    nr,
    p
  );
  const auto a1 = al_cons(al_list(al_sym("cbz"), int64_t{9}, al_cat(p, "_ctr")), xa_a64ae_hash_buf(a0, al_cat(p, "_aad"), int64_t{3}, int64_t{4}));
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("mov-rr"), int64_t{10}, int64_t{5}), _x_th_1);
    return al_cons(al_list(al_sym("mov-rr"), int64_t{11}, int64_t{6}), _x_th_2);
  }();
  const auto a3 = al_cons(al_list(al_sym("b"), al_cat(p, "_len")), xa_a64ae_hash_buf(a2, al_cat(p, "_auth"), int64_t{10}, int64_t{11}));
  const auto a4 = xa_a64ae_gcm_ctr_tail(xa_a64ae_gcm_ctr_bulk(a3, nr, p), nr, p);
  return al_reverse(xa_a64ae_gcm_final(a4, p));
}

/// Zero v0..v7 and v16..v31, then store v0 over the frame `[sp + 0, n)` (round keys and scratch blocks), so no key
/// schedule, keystream or GHASH state survives a leaf's return.
// local
[[nodiscard]] AlVal xa_a64ae_wipe_tail(auto n, auto acc) {
  return xa_a64ae_wipe_frame(
    xa_a64ae_zero_vregs(
      acc,
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{3},
        int64_t{4},
        int64_t{5},
        int64_t{6},
        int64_t{7},
        int64_t{16},
        int64_t{17},
        int64_t{18},
        int64_t{19},
        int64_t{20},
        int64_t{21},
        int64_t{22},
        int64_t{23},
        int64_t{24},
        int64_t{25},
        int64_t{26},
        int64_t{27},
        int64_t{28},
        int64_t{29},
        int64_t{30},
        int64_t{31}
      )
    ),
    int64_t{0},
    n
  );
}

/// Wipe all vector registers, before restoring the eight callee-saved D halves.
// local
[[nodiscard]] AlVal xa_a64ae_wipe_all_vregs(auto acc) {
  return xa_a64ae_zero_vregs(
    acc,
    sexp(
      int64_t{0},
      int64_t{1},
      int64_t{2},
      int64_t{3},
      int64_t{4},
      int64_t{5},
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{15},
      int64_t{16},
      int64_t{17},
      int64_t{18},
      int64_t{19},
      int64_t{20},
      int64_t{21},
      int64_t{22},
      int64_t{23},
      int64_t{24},
      int64_t{25},
      int64_t{26},
      int64_t{27},
      int64_t{28},
      int64_t{29},
      int64_t{30},
      int64_t{31}
    )
  );
}

/// Erase the entire GCM frame, including the now-restored saved D register pairs.
// local
[[nodiscard]] AlVal xa_a64ae_wipe_gcm_frame(auto acc) {
  return xa_a64ae_wipe_frame(acc, int64_t{0}, int64_t{352});
}

/// Emit zero stores of v0 over `[sp + off, n)` in 16-byte steps.
// local
[[nodiscard]] AlVal xa_a64ae_wipe_frame(auto acc, auto off, auto n) {
  if (off >= n) {
    return acc;
  } else {
    return xa_a64ae_wipe_frame(
      al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{31}, off), acc),
      (off + int64_t{16}),
      n
    );
  }
}

/// Clear scalar registers that held key schedule words, limbs, or tag differences.
// local
[[nodiscard]] AlVal xa_a64ae_zero_gprs(auto regs, auto acc) {
  if (al_is_null(regs)) {
    return acc;
  } else {
    return xa_a64ae_zero_gprs(
      al_tail(regs),
      al_cons(al_list(al_sym("movz"), al_head(regs), int64_t{0}, int64_t{0}), acc)
    );
  }
}

/// Apply ARMv8 AES decryption rounds r down to 1 on block register `b` (forward round keys in v16..v(16+nr), scratch v7).
// local
[[nodiscard]] AlVal xa_a64ae_dec1_loop(auto acc, auto b, auto r) {
  if (r == int64_t{1}) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-aesimc"), int64_t{7}, int64_t{17}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-aesd"), b, int64_t{7}), _x_th_2);
    return al_cons(al_list(al_sym("v-eor"), b, b, int64_t{16}), _x_th_3);
  } else {
    return xa_a64ae_dec1_loop(
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-aesimc"), int64_t{7}, (int64_t{16} + r)), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-aesd"), b, int64_t{7}), _x_th_2);
        return al_cons(al_list(al_sym("v-aesimc"), b, b), _x_th_3);
      }(),
      b,
      (r - int64_t{1})
    );
  }
}

/// Decrypt block register `b` in place with `nr` rounds (10 or 14) from forward round keys in v16..v(16+nr).
// local
[[nodiscard]] AlVal xa_a64ae_dec1(auto acc, auto b, auto nr) {
  return xa_a64ae_dec1_loop(
    [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-aesd"), b, (int64_t{16} + nr)), _x_th_1);
      return al_cons(al_list(al_sym("v-aesimc"), b, b), _x_th_2);
    }(),
    b,
    (nr - int64_t{1})
  );
}

/// Emit `rt_aead_aes_ecb_hw(x0 = ctx {key, in, out, nr, is_dec}) -> 0` (AES-128/256 ECB enc/dec, full wipe).
// local
[[nodiscard]] AlVal xa_a64ae_ecb_gen_ir(auto lbl) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{240}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("mov-rr"), int64_t{15}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-x"), int64_t{11}, int64_t{15}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("ldr-x"), int64_t{14}, int64_t{15}, int64_t{24}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("cmp-i"), int64_t{14}, int64_t{14}), _x_th_5);
    return al_cons(al_list(al_sym("bcond"), "eq", ".La_aecb_256"), _x_th_6);
  }();
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_expand(a0, int64_t{10});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-x"), int64_t{12}, int64_t{15}, int64_t{8}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-q"), int64_t{0}, int64_t{12}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-x"), int64_t{14}, int64_t{15}, int64_t{32}), _x_th_3);
    return al_cons(al_list(al_sym("cbnz"), int64_t{14}, ".La_aecb_128d"), _x_th_4);
  }();
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_enc1(a1, int64_t{0}, int64_t{10});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("b"), ".La_aecb_st"), _x_th_1);
    return al_cons(al_list(al_sym("lbl"), ".La_aecb_128d"), _x_th_2);
  }();
  const auto a3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_dec1(a2, int64_t{0}, int64_t{10});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("b"), ".La_aecb_st"), _x_th_1);
    return al_cons(al_list(al_sym("lbl"), ".La_aecb_256"), _x_th_2);
  }();
  const auto a4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_expand(a3, int64_t{14});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-x"), int64_t{12}, int64_t{15}, int64_t{8}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-q"), int64_t{0}, int64_t{12}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-x"), int64_t{14}, int64_t{15}, int64_t{32}), _x_th_3);
    return al_cons(al_list(al_sym("cbnz"), int64_t{14}, ".La_aecb_256d"), _x_th_4);
  }();
  const auto a5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_enc1(a4, int64_t{0}, int64_t{14});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("b"), ".La_aecb_st"), _x_th_1);
    return al_cons(al_list(al_sym("lbl"), ".La_aecb_256d"), _x_th_2);
  }();
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_dec1(a5, int64_t{0}, int64_t{14});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), ".La_aecb_st"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-x"), int64_t{13}, int64_t{15}, int64_t{16}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{13}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_a64ae_wipe_tail(int64_t{240}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_a64ae_zero_gprs(
      sexp(
        int64_t{1},
        int64_t{2},
        int64_t{3},
        int64_t{4},
        int64_t{5},
        int64_t{6},
        int64_t{7},
        int64_t{8},
        int64_t{9}
      ),
      _x_th_5
    );
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{240}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_8);
    return al_cons(al_list(al_sym("ret")), _x_th_9);
  }());
}

/// Emit `rt_aead_aes128_cbcmac_hw(x0 = ctx {key, iv, in, nblocks, out}) -> 0` (1 key expansion, full wipe).
// local
[[nodiscard]] AlVal xa_a64ae_cbcmac_ir(auto lbl) {
  const auto a0 = xa_a64ae_expand(
    [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{176}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("mov-rr"), int64_t{15}, int64_t{0}), _x_th_2);
      return al_cons(al_list(al_sym("ldr-x"), int64_t{11}, int64_t{15}, int64_t{0}), _x_th_3);
    }(),
    int64_t{10}
  );
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-x"), int64_t{12}, int64_t{15}, int64_t{8}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-q"), int64_t{0}, int64_t{12}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-x"), int64_t{12}, int64_t{15}, int64_t{16}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("ldr-x"), int64_t{13}, int64_t{15}, int64_t{24}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("lbl"), ".La_cm_lp"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("cbz"), int64_t{13}, ".La_cm_dn"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("ldr-q"), int64_t{1}, int64_t{12}, int64_t{0}), _x_th_7);
    return al_cons(al_list(al_sym("v-eor"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_8);
  }();
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_enc1(a1, int64_t{0}, int64_t{10});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("add-i"), int64_t{12}, int64_t{12}, int64_t{16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("sub-i"), int64_t{13}, int64_t{13}, int64_t{1}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("b"), ".La_cm_lp"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("lbl"), ".La_cm_dn"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("ldr-x"), int64_t{13}, int64_t{15}, int64_t{32}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{13}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_a64ae_wipe_tail(int64_t{176}, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_a64ae_zero_gprs(
      sexp(int64_t{1}, int64_t{2}, int64_t{3}, int64_t{4}, int64_t{9}),
      _x_th_8
    );
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{176}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_11);
    return al_cons(al_list(al_sym("ret")), _x_th_12);
  }());
}

/// Emit `rt_aead_aes128_ctr_hw(x0 = ctx {key, iv, in, in_len, out}) -> 0` (4-block CTR32BE, full wipe).
// local
[[nodiscard]] AlVal xa_a64ae_ctr_ir(auto lbl) {
  const auto a0 = xa_a64ae_expand(
    [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{192}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("mov-rr"), int64_t{15}, int64_t{0}), _x_th_2);
      return al_cons(al_list(al_sym("ldr-x"), int64_t{11}, int64_t{15}, int64_t{0}), _x_th_3);
    }(),
    int64_t{10}
  );
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-x"), int64_t{12}, int64_t{15}, int64_t{8}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-q"), int64_t{27}, int64_t{12}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("v-rev32"), int64_t{27}, int64_t{27}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("v-movi0"), int64_t{28}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("movz"), int64_t{12}, int64_t{1}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("v-ins-s"), int64_t{28}, int64_t{12}, int64_t{3}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("ldr-x"), int64_t{10}, int64_t{15}, int64_t{16}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("ldr-x"), int64_t{11}, int64_t{15}, int64_t{24}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("ldr-x"), int64_t{12}, int64_t{15}, int64_t{32}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("lbl"), ".La_ctr_b4"), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("cmp-i"), int64_t{11}, int64_t{64}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("bcond"), "lo", ".La_ctr_b1"), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("v-rev32"), int64_t{0}, int64_t{27}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("v-add"), al_sym("s4"), int64_t{27}, int64_t{27}, int64_t{28}), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("v-rev32"), int64_t{1}, int64_t{27}), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("v-add"), al_sym("s4"), int64_t{27}, int64_t{27}, int64_t{28}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("v-rev32"), int64_t{2}, int64_t{27}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("v-add"), al_sym("s4"), int64_t{27}, int64_t{27}, int64_t{28}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(al_sym("v-rev32"), int64_t{3}, int64_t{27}), _x_th_19);
    return al_cons(al_list(al_sym("v-add"), al_sym("s4"), int64_t{27}, int64_t{27}, int64_t{28}), _x_th_20);
  }();
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_ctr4_store(xa_a64ae_enc4(a1, int64_t{0}, int64_t{10}, int64_t{10}));
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{64}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("add-i"), int64_t{12}, int64_t{12}, int64_t{64}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("sub-i"), int64_t{11}, int64_t{11}, int64_t{64}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("b"), ".La_ctr_b4"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("lbl"), ".La_ctr_b1"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("cmp-i"), int64_t{11}, int64_t{16}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("bcond"), "lo", ".La_ctr_rem"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("v-rev32"), int64_t{0}, int64_t{27}), _x_th_8);
    return al_cons(al_list(al_sym("v-add"), al_sym("s4"), int64_t{27}, int64_t{27}, int64_t{28}), _x_th_9);
  }();
  const auto a3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_enc1(a2, int64_t{0}, int64_t{10});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-q"), int64_t{4}, int64_t{10}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-eor"), int64_t{0}, int64_t{0}, int64_t{4}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{12}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{16}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("add-i"), int64_t{12}, int64_t{12}, int64_t{16}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("sub-i"), int64_t{11}, int64_t{11}, int64_t{16}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("b"), ".La_ctr_b1"), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("lbl"), ".La_ctr_rem"), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("cbz"), int64_t{11}, ".La_ctr_dn"), _x_th_9);
    return al_cons(al_list(al_sym("v-rev32"), int64_t{0}, int64_t{27}), _x_th_10);
  }();
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_enc1(a3, int64_t{0}, int64_t{10});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{31}, int64_t{176}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("movz"), int64_t{16}, int64_t{176}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("sub-i"), int64_t{10}, int64_t{10}, int64_t{176}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("sub-i"), int64_t{12}, int64_t{12}, int64_t{176}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{176}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("lbl"), ".La_ctr_rlp"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("ldr-rb"), int64_t{13}, int64_t{10}, int64_t{16}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("ldr-rb"), int64_t{14}, int64_t{31}, int64_t{16}, int64_t{0}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("eor-r"), int64_t{13}, int64_t{13}, int64_t{14}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("str-rb"), int64_t{13}, int64_t{12}, int64_t{16}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("add-i"), int64_t{16}, int64_t{16}, int64_t{1}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{11}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("bcond"), "lo", ".La_ctr_rlp"), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("lbl"), ".La_ctr_dn"), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = xa_a64ae_wipe_tail(int64_t{192}, _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = xa_a64ae_zero_gprs(
      sexp(
        int64_t{1},
        int64_t{2},
        int64_t{3},
        int64_t{4},
        int64_t{9},
        int64_t{13},
        int64_t{14}
      ),
      _x_th_16
    );
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{192}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_19);
    return al_cons(al_list(al_sym("ret")), _x_th_20);
  }());
}

/// Emit `rt_aead_aes128_ecb_hw(x0 = ctx {key, in, out}) -> 0`, wiping the scalar and vector schedule and its frame.
// local
[[nodiscard]] AlVal xa_a64ae_ecb_ir(auto lbl) {
  const auto a0 = xa_a64ae_expand(
    [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{176}), _x_th_1);
      return al_cons(al_list(al_sym("ldr-x"), int64_t{11}, int64_t{0}, int64_t{0}), _x_th_2);
    }(),
    int64_t{10}
  );
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_enc1(
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = a0;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-x"), int64_t{12}, int64_t{0}, int64_t{8}), _x_th_1);
        return al_cons(al_list(al_sym("ldr-q"), int64_t{0}, int64_t{12}, int64_t{0}), _x_th_2);
      }(),
      int64_t{0},
      int64_t{10}
    );
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-x"), int64_t{13}, int64_t{0}, int64_t{16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{13}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_a64ae_wipe_tail(int64_t{176}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_a64ae_zero_gprs(
      sexp(int64_t{1}, int64_t{2}, int64_t{3}, int64_t{4}, int64_t{9}),
      _x_th_4
    );
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{176}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_7);
    return al_cons(al_list(al_sym("ret")), _x_th_8);
  }());
}

/// Little-endian 32-bit word of the bytes of `s` at `off..off+3`, zero past the end.
// local
[[nodiscard]] AlVal xa_a64ae_str_u32(auto s, auto off) {
  const auto b0 = al_if((off < al_len(s)), [&]() { return al_at(s, off); }, [&]() { return int64_t{0}; });
  const auto b1 = al_if(((off + int64_t{1}) < al_len(s)), [&]() { return al_at(s, (off + int64_t{1})); }, [&]() { return int64_t{0}; });
  const auto b2 = al_if(((off + int64_t{2}) < al_len(s)), [&]() { return al_at(s, (off + int64_t{2})); }, [&]() { return int64_t{0}; });
  const auto b3 = al_if(((off + int64_t{3}) < al_len(s)), [&]() { return al_at(s, (off + int64_t{3})); }, [&]() { return int64_t{0}; });
  return (b0 + (int64_t{256} * (b1 + (int64_t{256} * (b2 + (int64_t{256} * b3))))));
}

/// Materialize the NUL-terminated string `s` at `[sp + off..]` with movz/movk + str-w (uses x12).
// local
[[nodiscard]] AlVal xa_a64ae_stack_str(auto acc, auto s, auto off) {
  if (off > al_len(s)) {
    return acc;
  } else {
    return xa_a64ae_stack_str(
      al_cons(al_list(al_sym("str-w"), int64_t{12}, int64_t{31}, off), xa_be_a64_emit_imm64_onto(int64_t{12}, xa_a64ae_str_u32(s, off), acc)),
      s,
      (off + int64_t{4})
    );
  }
}

/// Emit `x = rotl(x, n)` on 4 lanes through the temporary `t` (rotate by 16 is one REV32 on halfwords).
// local
[[nodiscard]] AlVal xa_a64cc_rot(auto acc, auto x, auto t, auto n) {
  if (n == int64_t{16}) {
    return al_cons(al_list(al_sym("v-rev32-h"), x, x), acc);
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-shl-s4"), t, x, n), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-sri-s4"), t, x, (int64_t{32} - n)), _x_th_2);
    return al_cons(al_list(al_sym("v-mov"), x, t), _x_th_3);
  }
}

/// Emit `w[x] += w[y]` (4 lanes) for every quarter round in `qs`.
// local
[[nodiscard]] AlVal xa_a64cc_adds(auto acc, auto qs, auto x, auto y) {
  if (al_is_null(qs)) {
    return acc;
  } else {
    return xa_a64cc_adds(
      al_cons(al_list(
        al_sym("v-add"),
        al_sym("s4"),
        al_nth(x, al_head(qs)),
        al_nth(x, al_head(qs)),
        al_nth(y, al_head(qs))
      ), acc),
      al_tail(qs),
      x,
      y
    );
  }
}

/// Emit `w[z] ^= w[x]` for every quarter round in `qs`.
// local
[[nodiscard]] AlVal xa_a64cc_eors(auto acc, auto qs, auto z, auto x) {
  if (al_is_null(qs)) {
    return acc;
  } else {
    return xa_a64cc_eors(
      al_cons(al_list(
        al_sym("v-eor"),
        al_nth(z, al_head(qs)),
        al_nth(z, al_head(qs)),
        al_nth(x, al_head(qs))
      ), acc),
      al_tail(qs),
      z,
      x
    );
  }
}

/// Rotate word `z` of every quarter round in `qs` by `n`, each through its own temporary from v`t`.
// local
[[nodiscard]] AlVal xa_a64cc_rots(auto acc, auto qs, auto z, auto n, auto t) {
  if (al_is_null(qs)) {
    return acc;
  } else {
    return xa_a64cc_rots(
      xa_a64cc_rot(acc, al_nth(z, al_head(qs)), t, n),
      al_tail(qs),
      z,
      n,
      (t + int64_t{1})
    );
  }
}

/// Emit one ChaCha20 step `w[x] += w[y]; w[z] ^= w[x]; w[z] <<<= n` for every quarter round in `qs` (temporaries
/// v16..v19).
// local
[[nodiscard]] AlVal xa_a64cc_step(auto acc, auto qs, auto x, auto y, auto z, auto n) {
  return xa_a64cc_rots(
    xa_a64cc_eors(xa_a64cc_adds(acc, qs, x, y), qs, z, x),
    qs,
    z,
    n,
    int64_t{16}
  );
}

/// Emit the 4 quarter rounds `qs` (each (a b c d) word registers) interleaved step by step.
// local
[[nodiscard]] AlVal xa_a64cc_qr4(auto acc, auto qs) {
  const auto a0 = xa_a64cc_step(acc, qs, int64_t{0}, int64_t{1}, int64_t{3}, int64_t{16});
  const auto a1 = xa_a64cc_step(a0, qs, int64_t{2}, int64_t{3}, int64_t{1}, int64_t{12});
  const auto a2 = xa_a64cc_step(a1, qs, int64_t{0}, int64_t{1}, int64_t{3}, int64_t{8});
  return xa_a64cc_step(a2, qs, int64_t{2}, int64_t{3}, int64_t{1}, int64_t{7});
}

/// Emit one double round: 4 column quarter rounds, then 4 diagonal ones.
// local
[[nodiscard]] AlVal xa_a64cc_dround(auto acc) {
  return xa_a64cc_qr4(
    xa_a64cc_qr4(
      acc,
      sexp(
        sexp(int64_t{0}, int64_t{4}, int64_t{8}, int64_t{12}),
        sexp(int64_t{1}, int64_t{5}, int64_t{9}, int64_t{13}),
        sexp(int64_t{2}, int64_t{6}, int64_t{10}, int64_t{14}),
        sexp(int64_t{3}, int64_t{7}, int64_t{11}, int64_t{15})
      )
    ),
    sexp(
      sexp(int64_t{0}, int64_t{5}, int64_t{10}, int64_t{15}),
      sexp(int64_t{1}, int64_t{6}, int64_t{11}, int64_t{12}),
      sexp(int64_t{2}, int64_t{7}, int64_t{8}, int64_t{13}),
      sexp(int64_t{3}, int64_t{4}, int64_t{9}, int64_t{14})
    )
  );
}

/// Emit `[sp + off] = splat(w9)` through v16.
// local
[[nodiscard]] AlVal xa_a64cc_splat(auto acc, auto off) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-dup-gpr"), al_sym("s4"), int64_t{16}, int64_t{9}), _x_th_1);
  return al_cons(al_list(al_sym("str-q"), int64_t{16}, int64_t{31}, off), _x_th_2);
}

/// Emit the splats of the 32-bit words at `[base + 4 i]`, i = 0.., into frame slots from `off`.
// local
[[nodiscard]] AlVal xa_a64cc_splat_words(auto acc, auto base, auto i, auto n, auto off) {
  if (i >= n) {
    return acc;
  } else {
    return xa_a64cc_splat_words(
      xa_a64cc_splat(
        al_cons(al_list(al_sym("ldr-w"), int64_t{9}, base, (int64_t{4} * i)), acc),
        (off + (int64_t{16} * i))
      ),
      base,
      (i + int64_t{1}),
      n,
      off
    );
  }
}

/// Emit the sigma constant splats into frame slots 0..3.
// local
[[nodiscard]] AlVal xa_a64cc_sigma(auto acc, auto ws, auto i) {
  if (al_is_null(ws)) {
    return acc;
  } else {
    return xa_a64cc_sigma(
      xa_a64cc_splat(
        xa_be_a64_emit_imm64_onto(int64_t{9}, al_head(ws), acc),
        (int64_t{16} * i)
      ),
      al_tail(ws),
      (i + int64_t{1})
    );
  }
}

/// Emit the initial state splats, with block counters 0..3 (x15 = ctx).
// local
[[nodiscard]] AlVal xa_a64cc_setup(auto acc) {
  const auto a0 = xa_a64cc_sigma(
    acc,
    sexp(int64_t{1634760805}, int64_t{857760878}, int64_t{2036477234}, int64_t{1797285236}),
    int64_t{0}
  );
  const auto a1 = xa_a64cc_splat_words(
    al_cons(al_list(al_sym("ldr-x"), int64_t{10}, int64_t{15}, int64_t{0}), a0),
    int64_t{10},
    int64_t{0},
    int64_t{8},
    int64_t{64}
  );
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), int64_t{9}, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-dup-gpr"), al_sym("s4"), int64_t{16}, int64_t{9}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("movz"), int64_t{10}, int64_t{1}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("v-ins-s"), int64_t{16}, int64_t{10}, int64_t{1}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("movz"), int64_t{10}, int64_t{2}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("v-ins-s"), int64_t{16}, int64_t{10}, int64_t{2}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("movz"), int64_t{10}, int64_t{3}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("v-ins-s"), int64_t{16}, int64_t{10}, int64_t{3}), _x_th_8);
    return al_cons(al_list(al_sym("str-q"), int64_t{16}, int64_t{31}, int64_t{192}), _x_th_9);
  }();
  return xa_a64cc_splat_words(
    al_cons(al_list(al_sym("ldr-x"), int64_t{10}, int64_t{15}, int64_t{8}), a2),
    int64_t{10},
    int64_t{0},
    int64_t{3},
    int64_t{208}
  );
}

/// Load two starting words at a time, or add them back to the corresponding round results.
// local
[[nodiscard]] AlVal xa_a64cc_words(auto acc, auto i, auto add) {
  if (i >= int64_t{16}) {
    return acc;
  } else {
    return xa_a64cc_words(
      [&]() -> AlVal {
        if (al_truthy(add)) {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldp-q-off"), int64_t{16}, int64_t{17}, int64_t{31}, i), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-add"), al_sym("s4"), i, i, int64_t{16}), _x_th_2);
          return al_cons(al_list(al_sym("v-add"), al_sym("s4"), (i + int64_t{1}), (i + int64_t{1}), int64_t{17}), _x_th_3);
        } else {
          return al_cons(al_list(al_sym("ldp-q-off"), i, (i + int64_t{1}), int64_t{31}, i), acc);
        }
      }(),
      (i + int64_t{2}),
      add
    );
  }
}

/// Transpose words 4g..4g+3 into group g of each of the four consecutive keystream blocks.
// local
[[nodiscard]] AlVal xa_a64cc_out_group(auto acc, auto g) {
  const auto w = (int64_t{4} * g);
  const auto off = (int64_t{256} + (int64_t{16} * g));
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-zip1-s4"), int64_t{16}, w, (w + int64_t{1})), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-zip2-s4"), int64_t{17}, w, (w + int64_t{1})), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("v-zip1-s4"), int64_t{18}, (w + int64_t{2}), (w + int64_t{3})), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("v-zip2-s4"), int64_t{19}, (w + int64_t{2}), (w + int64_t{3})), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("v-zip1-d"), int64_t{20}, int64_t{16}, int64_t{18}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("v-zip2-d"), int64_t{21}, int64_t{16}, int64_t{18}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("v-zip1-d"), int64_t{22}, int64_t{17}, int64_t{19}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("v-zip2-d"), int64_t{23}, int64_t{17}, int64_t{19}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("str-q"), int64_t{20}, int64_t{31}, off), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("str-q"), int64_t{21}, int64_t{31}, (off + int64_t{64})), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("str-q"), int64_t{22}, int64_t{31}, (off + int64_t{128})), _x_th_11);
  return al_cons(al_list(al_sym("str-q"), int64_t{23}, int64_t{31}, (off + int64_t{192})), _x_th_12);
}

/// Generate one four-block keystream batch (label prefix `p`) and continue with the pending payload chunk: `.La_cc`
/// returns to `.La_cc_chunk` (x4 = 3: the first batch, back to `.La_cc_otk`), `.La_cd` to the open decrypt loop.
// local
[[nodiscard]] AlVal xa_a64cc_batch(auto acc, auto p) {
  const auto a0 = xa_a64cc_words(
    al_cons(al_list(al_sym("lbl"), al_cat(p, "_batch")), acc),
    int64_t{0},
    nullptr
  );
  const auto a1 = xa_a64cc_dround(
    [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), int64_t{14}, int64_t{10}, int64_t{0}), _x_th_1);
      return al_cons(al_list(al_sym("lbl"), al_cat(p, "_round")), _x_th_2);
    }()
  );
  const auto a2 = xa_a64cc_words(
    [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a1;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sub-i"), int64_t{14}, int64_t{14}, int64_t{1}), _x_th_1);
      return al_cons(al_list(al_sym("cbnz"), int64_t{14}, al_cat(p, "_round")), _x_th_2);
    }(),
    int64_t{0},
    true
  );
  const auto a3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64cc_out_group(
      xa_a64cc_out_group(
        xa_a64cc_out_group(xa_a64cc_out_group(a2, int64_t{0}), int64_t{1}),
        int64_t{2}
      ),
      int64_t{3}
    );
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), int64_t{14}, int64_t{4}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-dup-gpr"), al_sym("s4"), int64_t{16}, int64_t{14}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-q"), int64_t{17}, int64_t{31}, int64_t{192}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("v-add"), al_sym("s4"), int64_t{17}, int64_t{17}, int64_t{16}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("str-q"), int64_t{17}, int64_t{31}, int64_t{192}), _x_th_5);
    return al_cons(al_list(al_sym("movz"), int64_t{3}, int64_t{256}, int64_t{0}), _x_th_6);
  }();
  if (al_equal(p, ".La_cd")) {
    return al_cons(al_list(al_sym("b"), ".La_cd_chunk"), a3);
  } else {
    [[maybe_unused]] const auto _x_th_1 = a3;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("cmp-i"), int64_t{4}, int64_t{3}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("bcond"), "eq", ".La_cc_otk"), _x_th_2);
    return al_cons(al_list(al_sym("b"), ".La_cc_chunk"), _x_th_3);
  }
}

/// Clamp the one-time r from keystream block 0, save the pad s at [sp + 528], and zero the Poly1305 accumulator.
// local
[[nodiscard]] AlVal xa_a64cc_poly_key(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), ".La_cc_otk"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{272}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{280}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("str-x"), int64_t{6}, int64_t{31}, int64_t{528}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("str-x"), int64_t{7}, int64_t{31}, int64_t{536}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_be_a64_emit_imm64_onto(int64_t{16}, int64_t{1152921487695413247LL}, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("ldr-x"), int64_t{11}, int64_t{31}, int64_t{256}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("ldr-x"), int64_t{12}, int64_t{31}, int64_t{264}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("and-r"), int64_t{11}, int64_t{11}, int64_t{16}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("and-r"), int64_t{12}, int64_t{12}, int64_t{16}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("and-bm"), int64_t{12}, int64_t{12}, int64_t{62}, int64_t{61}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("add-r-lsr"), int64_t{13}, int64_t{12}, int64_t{12}, int64_t{2}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("movz"), int64_t{8}, int64_t{0}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("movz"), int64_t{9}, int64_t{0}, int64_t{0}), _x_th_14);
  return al_cons(al_list(al_sym("movz"), int64_t{10}, int64_t{0}, int64_t{0}), _x_th_15);
}

/// Add block x7:x6 and its implicit 2^128 bit, then multiply by r and fold bits above 130 back with factor 5.
/// r1 is a multiple of four, hence terms crossing bit 128 use s1 = 5*r1/4. As on x86-64, the reduced high limb
/// is at most 4, so before multiplication h2 <= 6 and h2*r0, h2*s1 and the top product word fit in 64 bits.
// local
[[nodiscard]] AlVal xa_a64cc_poly_block(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), ".La_cc_poly"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("adds-r"), int64_t{8}, int64_t{8}, int64_t{6}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("adcs"), int64_t{9}, int64_t{9}, int64_t{7}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("adc"), int64_t{10}, int64_t{10}, int64_t{31}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{1}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("mul"), int64_t{14}, int64_t{8}, int64_t{11}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("umulh"), int64_t{16}, int64_t{8}, int64_t{11}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("mul"), int64_t{7}, int64_t{9}, int64_t{13}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("umulh"), int64_t{6}, int64_t{9}, int64_t{13}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("adds-r"), int64_t{14}, int64_t{14}, int64_t{7}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("adc"), int64_t{16}, int64_t{16}, int64_t{6}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("mul"), int64_t{7}, int64_t{8}, int64_t{12}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("umulh"), int64_t{17}, int64_t{8}, int64_t{12}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("mul"), int64_t{6}, int64_t{9}, int64_t{11}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("umulh"), int64_t{9}, int64_t{9}, int64_t{11}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("adds-r"), int64_t{7}, int64_t{7}, int64_t{6}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("adc"), int64_t{17}, int64_t{17}, int64_t{9}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("mul"), int64_t{6}, int64_t{10}, int64_t{13}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(al_sym("adds-r"), int64_t{7}, int64_t{7}, int64_t{6}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(al_sym("adc"), int64_t{17}, int64_t{17}, int64_t{31}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("mul"), int64_t{6}, int64_t{10}, int64_t{11}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(al_sym("adds-r"), int64_t{9}, int64_t{16}, int64_t{7}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(al_sym("adc"), int64_t{17}, int64_t{17}, int64_t{6}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("ubfm"), int64_t{6}, int64_t{17}, int64_t{2}, int64_t{63}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(al_sym("and-bm"), int64_t{10}, int64_t{17}, int64_t{0}, int64_t{1}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(al_sym("add-r-lsl"), int64_t{6}, int64_t{6}, int64_t{6}, int64_t{2}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(al_sym("adds-r"), int64_t{8}, int64_t{14}, int64_t{6}), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(al_sym("adcs"), int64_t{9}, int64_t{9}, int64_t{31}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(al_sym("adc"), int64_t{10}, int64_t{10}, int64_t{31}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(al_list(al_sym("cmp-i"), int64_t{4}, int64_t{2}), _x_th_30);
  return al_cons(al_list(al_sym("bcond"), "ne", ".La_cc_next"), _x_th_31);
}

/// Read a whole AAD or payload chunk: phase 0 (AAD, or the open ciphertext pass) only authenticates it, the seal
/// payload (phase 1) is transformed and the output authenticated.
// local
[[nodiscard]] AlVal xa_a64cc_chunks(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), ".La_cc_next"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("cbz"), int64_t{2}, ".La_cc_phase"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("cbz"), int64_t{4}, ".La_cc_chunk"), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("cmp-i"), int64_t{3}, int64_t{512}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("bcond"), "hs", ".La_cc_batch"), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("lbl"), ".La_cc_chunk"), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("cmp-i"), int64_t{2}, int64_t{16}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("bcond"), "lo", ".La_cc_tail"), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("ldr-q"), int64_t{24}, int64_t{0}, int64_t{0}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{16}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{16}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("cbz"), int64_t{4}, ".La_cc_auth"), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("ubfm"), int64_t{17}, int64_t{3}, int64_t{0}, int64_t{8}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("ldr-rq"), int64_t{25}, int64_t{31}, int64_t{17}, int64_t{0}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("v-eor"), int64_t{25}, int64_t{25}, int64_t{24}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("str-q"), int64_t{25}, int64_t{1}, int64_t{0}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{16}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("add-i"), int64_t{3}, int64_t{3}, int64_t{16}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(al_sym("v-mov"), int64_t{24}, int64_t{25}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(al_sym("lbl"), ".La_cc_auth"), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("v-umov-d"), int64_t{6}, int64_t{24}, int64_t{0}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(al_sym("v-umov-d"), int64_t{7}, int64_t{24}, int64_t{1}), _x_th_22);
  return al_cons(al_list(al_sym("b"), ".La_cc_poly"), _x_th_23);
}

/// Transform the last 1..15 bytes without accessing past either buffer, and zero-pad the authentication block.
// local
[[nodiscard]] AlVal xa_a64cc_tail(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), ".La_cc_tail"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{512}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{31}, int64_t{520}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("movz"), int64_t{16}, int64_t{0}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("lbl"), ".La_cc_tail_byte"), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("ldr-rb"), int64_t{6}, int64_t{0}, int64_t{16}, int64_t{0}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("cbz"), int64_t{4}, ".La_cc_tail_auth"), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("add-r"), int64_t{17}, int64_t{3}, int64_t{16}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("ubfm"), int64_t{17}, int64_t{17}, int64_t{0}, int64_t{8}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("ldr-rb"), int64_t{7}, int64_t{31}, int64_t{17}, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("eor-r"), int64_t{7}, int64_t{7}, int64_t{6}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("str-rb"), int64_t{7}, int64_t{1}, int64_t{16}, int64_t{0}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("cmp-i"), int64_t{5}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("csel"), int64_t{6}, int64_t{7}, int64_t{6}, "eq"), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("lbl"), ".La_cc_tail_auth"), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("add-i"), int64_t{14}, int64_t{16}, int64_t{512}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("str-rb"), int64_t{6}, int64_t{31}, int64_t{14}, int64_t{0}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("add-i"), int64_t{16}, int64_t{16}, int64_t{1}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(al_sym("cmp-i"), int64_t{16}, int64_t{15}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(al_sym("bcond"), "hs", ".La_cc_tail_done"), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{2}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(al_sym("bcond"), "lo", ".La_cc_tail_byte"), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(al_sym("lbl"), ".La_cc_tail_done"), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("movz"), int64_t{2}, int64_t{0}, int64_t{0}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{512}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{520}), _x_th_26);
  return al_cons(al_list(al_sym("b"), ".La_cc_poly"), _x_th_27);
}

/// End a phase: after the AAD, seal starts its payload and open hashes the input ciphertext first (x4 = 0, x3 = 1);
/// then authenticate the original lengths as a final full block.
// local
[[nodiscard]] AlVal xa_a64cc_phase(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), ".La_cc_phase"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("cbnz"), int64_t{4}, ".La_cc_lengths"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("cmp-i"), int64_t{3}, int64_t{1}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("bcond"), "eq", ".La_cc_lengths"), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("ldr-x"), int64_t{0}, int64_t{15}, int64_t{32}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("ldr-x"), int64_t{2}, int64_t{15}, int64_t{40}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("movz"), int64_t{3}, int64_t{1}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("cbnz"), int64_t{5}, ".La_cc_next"), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("movz"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("ldr-x"), int64_t{1}, int64_t{15}, int64_t{48}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("movz"), int64_t{3}, int64_t{320}, int64_t{0}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("b"), ".La_cc_next"), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("lbl"), ".La_cc_lengths"), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("movz"), int64_t{4}, int64_t{2}, int64_t{0}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("ldr-x"), int64_t{6}, int64_t{15}, int64_t{24}), _x_th_15);
  return al_cons(al_list(al_sym("ldr-x"), int64_t{7}, int64_t{15}, int64_t{40}), _x_th_16);
}

/// Freeze h modulo 2^130-5 and add the pad modulo 2^128. The open verdict follows both tag-word comparisons.
// local
[[nodiscard]] AlVal xa_a64cc_tag(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), int64_t{14}, int64_t{5}, int64_t{0}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("adds-r"), int64_t{6}, int64_t{8}, int64_t{14}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("adcs"), int64_t{7}, int64_t{9}, int64_t{31}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("adc"), int64_t{10}, int64_t{10}, int64_t{31}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("cmp-i"), int64_t{10}, int64_t{4}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("csel"), int64_t{8}, int64_t{6}, int64_t{8}, "hs"), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("csel"), int64_t{9}, int64_t{7}, int64_t{9}, "hs"), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("ldr-x"), int64_t{6}, int64_t{31}, int64_t{528}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("ldr-x"), int64_t{7}, int64_t{31}, int64_t{536}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("adds-r"), int64_t{8}, int64_t{8}, int64_t{6}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("adc"), int64_t{9}, int64_t{9}, int64_t{7}), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("cbnz"), int64_t{5}, ".La_cc_verify"), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("ldr-x"), int64_t{14}, int64_t{15}, int64_t{56}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("str-x"), int64_t{8}, int64_t{14}, int64_t{0}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("str-x"), int64_t{9}, int64_t{14}, int64_t{8}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("b"), ".La_cc_exit"), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("lbl"), ".La_cc_verify"), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(al_sym("ldr-x"), int64_t{14}, int64_t{15}, int64_t{56}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(al_sym("ldr-x"), int64_t{6}, int64_t{14}, int64_t{0}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("ldr-x"), int64_t{7}, int64_t{14}, int64_t{8}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(al_sym("eor-r"), int64_t{8}, int64_t{8}, int64_t{6}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(al_sym("eor-r"), int64_t{9}, int64_t{9}, int64_t{7}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("orr-r"), int64_t{8}, int64_t{8}, int64_t{9}), _x_th_24);
  return al_cons(al_list(al_sym("cbz"), int64_t{8}, ".La_cc_decrypt"), _x_th_25);
}

/// A mismatch returns 0 with the output untouched (open has written nothing). A match decrypts the input into the
/// output in a keystream-only loop of its own (from the kept first batch at offset 320, then `.La_cd_batch`), which
/// never reaches the hashing or verdict code again, and returns 1.
// local
[[nodiscard]] AlVal xa_a64cc_open_end(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("b"), ".La_cc_exit"), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("lbl"), ".La_cc_decrypt"), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("ldr-x"), int64_t{0}, int64_t{15}, int64_t{32}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("ldr-x"), int64_t{2}, int64_t{15}, int64_t{40}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("ldr-x"), int64_t{1}, int64_t{15}, int64_t{48}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("movz"), int64_t{3}, int64_t{320}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("lbl"), ".La_cd_next"), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("cbz"), int64_t{2}, ".La_cd_done"), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("cmp-i"), int64_t{3}, int64_t{512}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("bcond"), "hs", ".La_cd_batch"), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("lbl"), ".La_cd_chunk"), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("cmp-i"), int64_t{2}, int64_t{16}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("bcond"), "lo", ".La_cd_tail"), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("ldr-q"), int64_t{24}, int64_t{0}, int64_t{0}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{16}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{16}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("ubfm"), int64_t{17}, int64_t{3}, int64_t{0}, int64_t{8}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(al_sym("ldr-rq"), int64_t{25}, int64_t{31}, int64_t{17}, int64_t{0}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(al_sym("v-eor"), int64_t{25}, int64_t{25}, int64_t{24}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("str-q"), int64_t{25}, int64_t{1}, int64_t{0}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{16}), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(al_sym("add-i"), int64_t{3}, int64_t{3}, int64_t{16}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("b"), ".La_cd_next"), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(al_sym("lbl"), ".La_cd_tail"), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(al_sym("movz"), int64_t{16}, int64_t{0}, int64_t{0}), _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(al_sym("lbl"), ".La_cd_byte"), _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(al_list(al_sym("ldr-rb"), int64_t{6}, int64_t{0}, int64_t{16}, int64_t{0}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(al_sym("add-r"), int64_t{17}, int64_t{3}, int64_t{16}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(al_list(al_sym("ubfm"), int64_t{17}, int64_t{17}, int64_t{0}, int64_t{8}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = al_cons(al_list(al_sym("ldr-rb"), int64_t{7}, int64_t{31}, int64_t{17}, int64_t{0}), _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = al_cons(al_list(al_sym("eor-r"), int64_t{7}, int64_t{7}, int64_t{6}), _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(al_list(al_sym("str-rb"), int64_t{7}, int64_t{1}, int64_t{16}, int64_t{0}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(al_list(al_sym("add-i"), int64_t{16}, int64_t{16}, int64_t{1}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(al_list(al_sym("cmp-r"), int64_t{16}, int64_t{2}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(al_list(al_sym("bcond"), "lo", ".La_cd_byte"), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(al_list(al_sym("lbl"), ".La_cd_done"), _x_th_37);
  return al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_38);
}

/// Wipe starting words and keystream two vectors at a time with zero in v0.
// local
[[nodiscard]] AlVal xa_a64cc_wipe_pairs(auto acc, auto i) {
  if (i >= int64_t{32}) {
    return al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{31}, int64_t{528}), al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{31}, int64_t{512}), acc));
  } else {
    return xa_a64cc_wipe_pairs(
      al_cons(al_list(al_sym("stp-q-off"), int64_t{0}, int64_t{0}, int64_t{31}, i), acc),
      (i + int64_t{2})
    );
  }
}

/// Emit the fused leaf with one NEON round loop, one Poly1305 block body and a shared wipe epilogue.
// local
[[nodiscard]] AlVal xa_a64cc_ir(auto lbl) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{64}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("stp-d-off"), int64_t{8}, int64_t{9}, int64_t{31}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("stp-d-off"), int64_t{10}, int64_t{11}, int64_t{31}, int64_t{2}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("stp-d-off"), int64_t{12}, int64_t{13}, int64_t{31}, int64_t{4}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("stp-d-off"), int64_t{14}, int64_t{15}, int64_t{31}, int64_t{6}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{544}), _x_th_6);
    return al_cons(al_list(al_sym("mov-rr"), int64_t{15}, int64_t{0}), _x_th_7);
  }();
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64cc_poly_key(
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = xa_a64cc_setup(a0);
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), int64_t{4}, int64_t{3}, int64_t{0}), _x_th_1);
        return al_cons(al_list(al_sym("b"), ".La_cc_batch"), _x_th_2);
      }()
    );
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-x"), int64_t{0}, int64_t{15}, int64_t{16}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-x"), int64_t{2}, int64_t{15}, int64_t{24}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-x"), int64_t{5}, int64_t{15}, int64_t{64}), _x_th_3);
    return al_cons(al_list(al_sym("movz"), int64_t{4}, int64_t{0}, int64_t{0}), _x_th_4);
  }();
  const auto a2 = xa_a64cc_phase(xa_a64cc_tail(xa_a64cc_chunks(a1)));
  const auto a3 = xa_a64cc_open_end(xa_a64cc_tag(xa_a64cc_poly_block(a2)));
  const auto wiped = xa_a64cc_wipe_pairs(
    xa_a64ae_wipe_all_vregs(al_cons(al_list(al_sym("lbl"), ".La_cc_exit"), a3)),
    int64_t{0}
  );
  const auto a4 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = wiped;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{544}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldp-d-off"), int64_t{8}, int64_t{9}, int64_t{31}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldp-d-off"), int64_t{10}, int64_t{11}, int64_t{31}, int64_t{2}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("ldp-d-off"), int64_t{12}, int64_t{13}, int64_t{31}, int64_t{4}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("ldp-d-off"), int64_t{14}, int64_t{15}, int64_t{31}, int64_t{6}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("stp-q-off"), int64_t{0}, int64_t{0}, int64_t{31}, int64_t{0}), _x_th_6);
    return al_cons(al_list(al_sym("stp-q-off"), int64_t{0}, int64_t{0}, int64_t{31}, int64_t{2}), _x_th_7);
  }();
  const auto a5 = xa_a64ae_zero_gprs(
    sexp(
      int64_t{6},
      int64_t{7},
      int64_t{8},
      int64_t{9},
      int64_t{10},
      int64_t{11},
      int64_t{12},
      int64_t{13},
      int64_t{14},
      int64_t{16},
      int64_t{17}
    ),
    a4
  );
  return al_reverse(xa_a64cc_batch(
    xa_a64cc_batch(
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = a5;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("cmp-i"), int64_t{0}, int64_t{0}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{64}), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_3);
        return al_cons(al_list(al_sym("ret")), _x_th_4);
      }(),
      ".La_cc"
    ),
    ".La_cd"
  ));
}

/// Rotating working-state register roles (i0 i1 i2 i3 i4) of double round `d` (period 5).
// local
[[nodiscard]] AlVal xa_a64ae_sha512_roles(auto d) {
  return al_nth(al_mod(d, int64_t{5}), sexp(
    sexp(int64_t{0}, int64_t{1}, int64_t{2}, int64_t{3}, int64_t{4}),
    sexp(int64_t{3}, int64_t{0}, int64_t{4}, int64_t{2}, int64_t{1}),
    sexp(int64_t{2}, int64_t{3}, int64_t{1}, int64_t{4}, int64_t{0}),
    sexp(int64_t{4}, int64_t{2}, int64_t{0}, int64_t{1}, int64_t{3}),
    sexp(int64_t{1}, int64_t{4}, int64_t{3}, int64_t{0}, int64_t{2})
  ));
}

/// Message register holding words 2(d + k) and 2(d + k) + 1.
// local
[[nodiscard]] AlVal xa_a64ae_sha512_wreg(auto d, auto k) {
  return (int64_t{24} + al_mod((d + k), int64_t{8}));
}

/// Emit double round `d` (rounds 2d, 2d + 1): add K + W, SHA512H / SHA512H2, and for d < 32 the SHA512SU0 / SHA512SU1
/// expansion of the message pair used 8 double rounds later (K table base in x4).
// local
[[nodiscard]] AlVal xa_a64ae_sha512_dround(auto acc, auto d) {
  const auto r = xa_a64ae_sha512_roles(d);
  const auto i0 = al_nth(int64_t{0}, r);
  const auto i1 = al_nth(int64_t{1}, r);
  const auto i2 = al_nth(int64_t{2}, r);
  const auto i3 = al_nth(int64_t{3}, r);
  const auto i4 = al_nth(int64_t{4}, r);
  const auto w0 = xa_a64ae_sha512_wreg(d, int64_t{0});
  const auto w1 = xa_a64ae_sha512_wreg(d, int64_t{1});
  const auto w2 = xa_a64ae_sha512_wreg(d, int64_t{7});
  const auto w3 = xa_a64ae_sha512_wreg(d, int64_t{4});
  const auto w4 = xa_a64ae_sha512_wreg(d, int64_t{5});
  const auto su = (d < int64_t{32});
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-q"), int64_t{16}, int64_t{4}, (int64_t{16} * d)), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-add"), al_sym("d2"), int64_t{5}, int64_t{16}, w0), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("v-ext"), int64_t{6}, i2, i3, int64_t{8}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("v-ext"), int64_t{5}, int64_t{5}, int64_t{5}, int64_t{8}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("v-ext"), int64_t{7}, i1, i2, int64_t{8}), _x_th_5);
    return al_cons(al_list(al_sym("v-add"), al_sym("d2"), i3, i3, int64_t{5}), _x_th_6);
  }();
  const auto a1 = [&]() -> AlVal {
    if (al_truthy(su)) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-ext"), int64_t{5}, w3, w4, int64_t{8}), _x_th_1);
      return al_cons(al_list(al_sym("v-sha512su0"), w0, w1), _x_th_2);
    } else {
      return a0;
    }
  }();
  const auto a2 = al_cons(al_list(al_sym("v-sha512h"), i3, int64_t{6}, int64_t{7}), a1);
  const auto a3 = al_if(al_truthy(su), [&]() { return al_cons(al_list(al_sym("v-sha512su1"), w0, w2, int64_t{5}), a2); }, [&]() { return a2; });
  [[maybe_unused]] const auto _x_th_1 = a3;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-add"), al_sym("d2"), i4, i1, i3), _x_th_1);
  return al_cons(al_list(al_sym("v-sha512h2"), i3, i1, i0), _x_th_2);
}

/// Emit double rounds d..39.
// local
[[nodiscard]] AlVal xa_a64ae_sha512_drounds(auto acc, auto d) {
  if (d > int64_t{39}) {
    return acc;
  } else {
    return xa_a64ae_sha512_drounds(xa_a64ae_sha512_dround(acc, d), (d + int64_t{1}));
  }
}

/// Load message pair i..7 from `[x1 + 16 i]` into v(24 + i) and byte-reverse each 64-bit word.
// local
[[nodiscard]] AlVal xa_a64ae_load_wq(auto acc, auto i) {
  if (i > int64_t{7}) {
    return acc;
  } else {
    return xa_a64ae_load_wq(
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-q"), (int64_t{24} + i), int64_t{1}, (int64_t{16} * i)), _x_th_1);
        return al_cons(al_list(al_sym("v-rev64"), (int64_t{24} + i), (int64_t{24} + i)), _x_th_2);
      }(),
      (i + int64_t{1})
    );
  }
}

/// Emit `movi vN.2d, #0` for each register in `regs`.
// local
[[nodiscard]] AlVal xa_a64ae_zero_vregs(auto acc, auto regs) {
  if (al_is_null(regs)) {
    return acc;
  } else {
    return xa_a64ae_zero_vregs(
      al_cons(al_list(al_sym("v-movi0"), al_head(regs)), acc),
      al_tail(regs)
    );
  }
}

/// Emit `rt_sha512_blocks_hw` at label `lbl`; the scratch vector registers are zeroed before return.
// local
[[nodiscard]] AlVal xa_a64ae_sha512_ir(auto lbl) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-q"), int64_t{20}, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-q"), int64_t{21}, int64_t{0}, int64_t{16}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-q"), int64_t{22}, int64_t{0}, int64_t{32}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("ldr-q"), int64_t{23}, int64_t{0}, int64_t{48}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("mov-rr"), int64_t{4}, int64_t{3}), _x_th_5);
    return al_cons(al_list(al_sym("lbl"), ".La_sha512_blk"), _x_th_6);
  }();
  const auto a1 = xa_a64ae_load_wq(a0, int64_t{0});
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{128}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-mov"), int64_t{0}, int64_t{20}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("v-mov"), int64_t{1}, int64_t{21}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("v-mov"), int64_t{2}, int64_t{22}), _x_th_4);
    return al_cons(al_list(al_sym("v-mov"), int64_t{3}, int64_t{23}), _x_th_5);
  }();
  const auto a3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_sha512_drounds(a2, int64_t{0});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-add"), al_sym("d2"), int64_t{20}, int64_t{20}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-add"), al_sym("d2"), int64_t{21}, int64_t{21}, int64_t{1}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("v-add"), al_sym("d2"), int64_t{22}, int64_t{22}, int64_t{2}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("v-add"), al_sym("d2"), int64_t{23}, int64_t{23}, int64_t{3}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("cbnz"), int64_t{2}, ".La_sha512_blk"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("str-q"), int64_t{20}, int64_t{0}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("str-q"), int64_t{21}, int64_t{0}, int64_t{16}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("str-q"), int64_t{22}, int64_t{0}, int64_t{32}), _x_th_9);
    return al_cons(al_list(al_sym("str-q"), int64_t{23}, int64_t{0}, int64_t{48}), _x_th_10);
  }();
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_zero_vregs(
      a3,
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{3},
        int64_t{4},
        int64_t{5},
        int64_t{6},
        int64_t{7},
        int64_t{16},
        int64_t{20},
        int64_t{21},
        int64_t{22},
        int64_t{23},
        int64_t{24},
        int64_t{25},
        int64_t{26},
        int64_t{27},
        int64_t{28},
        int64_t{29},
        int64_t{30},
        int64_t{31}
      )
    );
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_2);
    return al_cons(al_list(al_sym("ret")), _x_th_3);
  }());
}

/// Add flags for each required AT_HWCAP bit, stopping at the first missing bit.
// local
[[nodiscard]] AlVal xa_a64ae_cap_flags(auto caps, auto ret_lbl, auto acc) {
  if (al_is_null(caps)) {
    return acc;
  } else {
    return xa_a64ae_cap_flags(
      al_tail(caps),
      ret_lbl,
      al_cons(al_list(al_sym("movz"), int64_t{0}, al_nth(int64_t{1}, al_head(caps)), int64_t{0}), al_cons(al_list(al_sym("tbz"), int64_t{11}, al_head(al_head(caps)), ret_lbl), acc))
    );
  }
}

/// Emit a Linux feature probe with an exact environment override. An embedding without saved envp stays portable.
// local
[[nodiscard]] AlVal xa_a64ae_cap_probe(auto lbl, auto env, auto caps) {
  const auto a0 = xa_a64ae_stack_str(
    al_cons(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{32}), al_list(al_list(al_sym("lbl"), lbl))),
    env,
    int64_t{0}
  );
  const auto p = al_cat(".La_", lbl);
  const auto env_lbl = al_cat(p, "_env");
  const auto cmp_lbl = al_cat(p, "_cmp");
  const auto aux_lbl = al_cat(p, "_aux");
  const auto ret_lbl = al_cat(p, "_ret");
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("adr-lbl"), int64_t{9}, "rt_cli_envp"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-x"), int64_t{9}, int64_t{9}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("cbz"), int64_t{9}, ret_lbl), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("lbl"), env_lbl), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("ldr-x"), int64_t{10}, int64_t{9}, int64_t{0}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{8}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("cbz"), int64_t{10}, aux_lbl), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("movz"), int64_t{11}, int64_t{0}, int64_t{0}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("lbl"), cmp_lbl), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("ldr-b"), int64_t{12}, int64_t{10}, int64_t{0}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("ldr-rb"), int64_t{13}, int64_t{31}, int64_t{11}, int64_t{0}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("cmp-r"), int64_t{12}, int64_t{13}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("bcond"), "ne", env_lbl), _x_th_14);
    [[maybe_unused]] const auto _x_th_16 = al_cons(al_list(al_sym("cbz"), int64_t{13}, ret_lbl), _x_th_15);
    [[maybe_unused]] const auto _x_th_17 = al_cons(al_list(al_sym("add-i"), int64_t{10}, int64_t{10}, int64_t{1}), _x_th_16);
    [[maybe_unused]] const auto _x_th_18 = al_cons(al_list(al_sym("add-i"), int64_t{11}, int64_t{11}, int64_t{1}), _x_th_17);
    [[maybe_unused]] const auto _x_th_19 = al_cons(al_list(al_sym("cmp-i"), int64_t{11}, (int64_t{1} + al_len(env))), _x_th_18);
    [[maybe_unused]] const auto _x_th_20 = al_cons(al_list(al_sym("bcond"), "lo", cmp_lbl), _x_th_19);
    [[maybe_unused]] const auto _x_th_21 = al_cons(al_list(al_sym("b"), ret_lbl), _x_th_20);
    [[maybe_unused]] const auto _x_th_22 = al_cons(al_list(al_sym("lbl"), aux_lbl), _x_th_21);
    [[maybe_unused]] const auto _x_th_23 = al_cons(al_list(al_sym("ldr-x"), int64_t{10}, int64_t{9}, int64_t{0}), _x_th_22);
    [[maybe_unused]] const auto _x_th_24 = al_cons(al_list(al_sym("ldr-x"), int64_t{11}, int64_t{9}, int64_t{8}), _x_th_23);
    [[maybe_unused]] const auto _x_th_25 = al_cons(al_list(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{16}), _x_th_24);
    [[maybe_unused]] const auto _x_th_26 = al_cons(al_list(al_sym("cbz"), int64_t{10}, ret_lbl), _x_th_25);
    [[maybe_unused]] const auto _x_th_27 = al_cons(al_list(al_sym("cmp-i"), int64_t{10}, int64_t{16}), _x_th_26);
    [[maybe_unused]] const auto _x_th_28 = al_cons(al_list(al_sym("bcond"), "ne", aux_lbl), _x_th_27);
    [[maybe_unused]] const auto _x_th_29 = xa_a64ae_cap_flags(caps, ret_lbl, _x_th_28);
    [[maybe_unused]] const auto _x_th_30 = al_cons(al_list(al_sym("lbl"), ret_lbl), _x_th_29);
    [[maybe_unused]] const auto _x_th_31 = al_cons(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{32}), _x_th_30);
    [[maybe_unused]] const auto _x_th_32 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_31);
    return al_cons(al_list(al_sym("ret")), _x_th_32);
  }());
}

/// Load or store the 25 lanes as individual 64-bit words, without reaching past the 200-byte state.
// local
[[nodiscard]] AlVal xa_a64kk_lanes(auto acc, auto op, auto i) {
  if (i == int64_t{25}) {
    return acc;
  } else {
    return xa_a64kk_lanes(
      al_cons(al_list(op, i, int64_t{0}, (int64_t{8} * i)), acc),
      op,
      (i + int64_t{1})
    );
  }
}

/// Compute all five original column parities before changing any state lane.
// local
[[nodiscard]] AlVal xa_a64kk_parity(auto acc, auto x) {
  if (x == int64_t{5}) {
    return acc;
  } else {
    const auto c = (int64_t{25} + x);
    return xa_a64kk_parity(
      [&]() -> AlVal {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-eor3"), c, x, (x + int64_t{5}), (x + int64_t{10})), _x_th_1);
        return al_cons(al_list(al_sym("v-eor3"), c, c, (x + int64_t{15}), (x + int64_t{20})), _x_th_2);
      }(),
      (x + int64_t{1})
    );
  }
}

/// XOR theta's column adjustment into each of the five lanes of the column.
// local
[[nodiscard]] AlVal xa_a64kk_xor_column(auto acc, auto i) {
  if (i >= int64_t{25}) {
    return acc;
  } else {
    return xa_a64kk_xor_column(
      al_cons(al_list(al_sym("v-eor"), i, i, int64_t{30}), acc),
      (i + int64_t{5})
    );
  }
}

/// Apply theta to each column with D[x] = C[x-1] ^ rotl(C[x+1], 1).
// local
[[nodiscard]] AlVal xa_a64kk_theta(auto acc, auto x) {
  if (x == int64_t{5}) {
    return acc;
  } else {
    const auto a0 = al_cons(al_list(
      al_sym("v-rax1"),
      int64_t{30},
      (int64_t{25} + al_mod((x + int64_t{4}), int64_t{5})),
      (int64_t{25} + al_mod((x + int64_t{1}), int64_t{5}))
    ), acc);
    return xa_a64kk_theta(xa_a64kk_xor_column(a0, x), (x + int64_t{1}));
  }
}

/// Walk the single 24-lane pi cycle backwards, so the source still holds its original value. Lane 0 is fixed;
/// lane 1 was saved in v30 before it was overwritten on the first iteration.
// local
[[nodiscard]] AlVal xa_a64kk_rhopi(auto acc, auto dst, auto rho) {
  const auto y = al_mod(dst, int64_t{5});
  const auto x = al_mod((int64_t{75} + (int64_t{3} * (al_fx_div((dst - y), int64_t{5}) - (int64_t{3} * y)))), int64_t{5});
  const auto src = (x + (int64_t{5} * y));
  const auto a0 = al_cons(al_list(
    al_sym("v-xar"),
    dst,
    al_if((src == int64_t{1}), [&]() { return int64_t{30}; }, [&]() { return src; }),
    int64_t{31},
    (int64_t{64} - al_nth(src, rho))
  ), acc);
  if (src == int64_t{1}) {
    return a0;
  } else {
    return xa_a64kk_rhopi(a0, src, rho);
  }
}

/// Update chi one row at a time, saving its first two lanes for the wraparound operands.
// local
[[nodiscard]] AlVal xa_a64kk_chi(auto acc, auto i) {
  if (i == int64_t{25}) {
    return acc;
  } else {
    const auto x = al_mod(i, int64_t{5});
    const auto a0 = [&]() -> AlVal {
      if (x == int64_t{0}) {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-mov"), int64_t{25}, i), _x_th_1);
        return al_cons(al_list(al_sym("v-mov"), int64_t{26}, (i + int64_t{1})), _x_th_2);
      } else {
        return acc;
      }
    }();
    const auto b1 = al_if((x == int64_t{4}), [&]() { return int64_t{25}; }, [&]() { return (i + int64_t{1}); });
    const auto b2 = [&]() -> AlVal {
      if (x == int64_t{3}) {
        return int64_t{25};
      } else if (x == int64_t{4}) {
        return int64_t{26};
      } else {
        return (i + int64_t{2});
      }
    }();
    return xa_a64kk_chi(al_cons(al_list(al_sym("v-bcax"), i, i, b2, b1), a0), (i + int64_t{1}));
  }
}

/// Emit a constant-time 24-round Keccak permutation for rt_keccak1x_hw(stp, round-constants).
// local
[[nodiscard]] AlVal xa_a64kk_ir(auto lbl) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("sub-i"), int64_t{31}, int64_t{31}, int64_t{64}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("stp-d-off"), int64_t{8}, int64_t{9}, int64_t{31}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("stp-d-off"), int64_t{10}, int64_t{11}, int64_t{31}, int64_t{2}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("stp-d-off"), int64_t{12}, int64_t{13}, int64_t{31}, int64_t{4}), _x_th_4);
    return al_cons(al_list(al_sym("stp-d-off"), int64_t{14}, int64_t{15}, int64_t{31}, int64_t{6}), _x_th_5);
  }();
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64kk_lanes(a0, al_sym("ldr-d"), int64_t{0});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), int64_t{2}, int64_t{24}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-movi0"), int64_t{31}), _x_th_2);
    return al_cons(al_list(al_sym("lbl"), ".La_keccak_round"), _x_th_3);
  }();
  const auto a2 = al_cons(al_list(al_sym("v-mov"), int64_t{30}, int64_t{1}), xa_a64kk_theta(xa_a64kk_parity(a1, int64_t{0}), int64_t{0}));
  const auto a3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64kk_chi(xa_a64kk_rhopi(a2, int64_t{1}, xa_air_rt_w1d_kk_rho()), int64_t{0});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldr-d"), int64_t{30}, int64_t{1}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-eor"), int64_t{0}, int64_t{0}, int64_t{30}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{8}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("sub-i"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_4);
    return al_cons(al_list(al_sym("cbnz"), int64_t{2}, ".La_keccak_round"), _x_th_5);
  }();
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_wipe_all_vregs(xa_a64kk_lanes(a3, al_sym("str-d"), int64_t{0}));
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("ldp-d-off"), int64_t{8}, int64_t{9}, int64_t{31}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldp-d-off"), int64_t{10}, int64_t{11}, int64_t{31}, int64_t{2}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldp-d-off"), int64_t{12}, int64_t{13}, int64_t{31}, int64_t{4}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("ldp-d-off"), int64_t{14}, int64_t{15}, int64_t{31}, int64_t{6}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{31}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{31}, int64_t{16}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{31}, int64_t{32}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{31}, int64_t{48}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("add-i"), int64_t{31}, int64_t{31}, int64_t{64}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_11);
    return al_cons(al_list(al_sym("ret")), _x_th_12);
  }());
}

/// Form the low 64 bits of each product from the low product and the two cross products.
// local
[[nodiscard]] AlVal xa_a64pq_mul(auto d, auto a, auto b, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-rev64-s4"), int64_t{16}, b), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-mul"), al_sym("s4"), int64_t{16}, a, int64_t{16}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("v-addp-s4"), int64_t{16}, int64_t{16}, int64_t{16}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("v-uzp1-s4"), int64_t{17}, a, a), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("v-uzp1-s4"), int64_t{18}, b, b), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("v-umull-s2"), d, int64_t{17}, int64_t{18}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("v-shll-s2"), int64_t{16}, int64_t{16}), _x_th_7);
  return al_cons(al_list(al_sym("v-add"), al_sym("d2"), d, d, int64_t{16}), _x_th_8);
}

/// Emit a signed right shift, optionally wrapping its input to a signed 61-bit fixnum first.
// local
[[nodiscard]] AlVal xa_a64pq_shift(auto d, auto src, auto sh, auto wrap, auto acc) {
  if (al_truthy(wrap)) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-shl-d2"), d, src, int64_t{3}), _x_th_1);
    return al_cons(al_list(al_sym("v-sshr"), al_sym("d2"), d, d, (sh + int64_t{3})), _x_th_2);
  } else {
    return al_cons(al_list(al_sym("v-sshr"), al_sym("d2"), d, src, sh), acc);
  }
}

/// Emit Montgomery reduction using q in v21.2s and the low-word inverse in v22.2s.
// local
[[nodiscard]] AlVal xa_a64pq_mont(auto d, auto src, auto kem, auto wrap, auto acc) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-uzp1-s4"), int64_t{16}, src, src), _x_th_1);
    return al_cons(sexp(al_sym("v-mul"), al_sym("s2"), int64_t{16}, int64_t{16}, int64_t{22}), _x_th_2);
  }();
  const auto a1 = [&]() -> AlVal {
    if (al_truthy(kem)) {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("v-shl-s2"), int64_t{16}, int64_t{16}, int64_t{16}), _x_th_1);
      return al_cons(sexp(al_sym("v-sshr"), al_sym("s2"), int64_t{16}, int64_t{16}, int64_t{16}), _x_th_2);
    } else {
      return a0;
    }
  }();
  return xa_a64pq_shift(
    d,
    d,
    (al_truthy(kem) ? int64_t{16} : int64_t{32}),
    wrap,
    [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a1;
      [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("v-smull-s2"), int64_t{16}, int64_t{16}, int64_t{21}), _x_th_1);
      return al_cons(al_list(al_sym("v-sub"), al_sym("d2"), d, src, int64_t{16}), _x_th_2);
    }()
  );
}

/// Broadcast a nonnegative 32-bit constant through x12.
// local
[[nodiscard]] AlVal xa_a64pq_const(auto arr, auto vd, auto n, auto acc) {
  const auto a0 = al_cons(al_list(al_sym("movz"), int64_t{12}, (n & int64_t{65535}), int64_t{0}), acc);
  return al_cons(al_list(al_sym("v-dup-gpr"), arr, vd, int64_t{12}), al_if((n > int64_t{65535}), [&]() { return al_cons(al_list(al_sym("movk"), int64_t{12}, al_shr(n, int64_t{16}), int64_t{1}), a0); }, [&]() { return a0; }));
}

/// Set up the modulus, Montgomery inverse and rounded reduction constants.
// local
[[nodiscard]] AlVal xa_a64pq_constants(auto kem, auto acc) {
  const auto q = (al_truthy(kem) ? int64_t{3329} : int64_t{8380417});
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_a64pq_const(al_sym("d2"), int64_t{20}, q, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("v-dup-gpr"), al_sym("s2"), int64_t{21}, int64_t{12}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_a64pq_const(
    al_sym("s2"),
    int64_t{22},
    (al_truthy(kem) ? int64_t{62209} : int64_t{58728449}),
    _x_th_3
  );
  return xa_a64pq_const(
    al_sym("d2"),
    int64_t{23},
    (al_truthy(kem) ? int64_t{33554432} : int64_t{4194304}),
    _x_th_4
  );
}

/// Emit ML-DSA reduce32 or ML-KEM Barrett on d. Wrapped reduce32 is used by pqmul.
// local
[[nodiscard]] AlVal xa_a64pq_reduce(auto d, auto kem, auto wrap, auto acc) {
  const auto a0 = al_if(al_truthy(kem), [&]() { return xa_a64pq_mul(int64_t{19}, d, int64_t{24}, acc); }, [&]() { return al_cons(al_list(al_sym("v-mov"), int64_t{19}, d), acc); });
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("v-add"), al_sym("d2"), int64_t{19}, int64_t{19}, int64_t{23}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_a64pq_shift(
      int64_t{19},
      int64_t{19},
      (al_truthy(kem) ? int64_t{26} : int64_t{23}),
      wrap,
      _x_th_2
    );
    [[maybe_unused]] const auto _x_th_4 = xa_a64pq_mul(int64_t{19}, int64_t{19}, int64_t{20}, _x_th_3);
    return al_cons(al_list(al_sym("v-sub"), al_sym("d2"), d, d, int64_t{19}), _x_th_4);
  }();
  if (al_truthy(wrap)) {
    return xa_a64pq_shift(d, d, int64_t{0}, true, a1);
  } else {
    return a1;
  }
}

/// Emit one butterfly on v0, v1 using the broadcast twiddle in v25.
/// The two ML-KEM inverse layers that reduce their sum are selected by public step.
// local
[[nodiscard]] AlVal xa_a64pq_butterfly(auto p, auto kem, auto inv, auto acc) {
  if (al_truthy(inv)) {
    const auto a0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("v-add"), al_sym("d2"), int64_t{2}, int64_t{0}, int64_t{1}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_if(al_truthy(kem), [&]() { return sexp(al_sym("v-sub"), al_sym("d2"), int64_t{1}, int64_t{1}, int64_t{0}); }, [&]() { return sexp(al_sym("v-sub"), al_sym("d2"), int64_t{1}, int64_t{0}, int64_t{1}); }), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_a64pq_mul(int64_t{1}, int64_t{1}, int64_t{25}, _x_th_3);
      return xa_a64pq_mont(int64_t{1}, int64_t{1}, kem, nullptr, _x_th_4);
    }();
    const auto a1 = [&]() -> AlVal {
      if (al_truthy(kem)) {
        [[maybe_unused]] const auto _x_th_1 = a0;
        [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{64}), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("bcond"), "eq", al_cat(p, "red")), _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{256}), _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("bcond"), "ne", al_cat(p, "sum")), _x_th_4);
        return al_cons(al_list(al_sym("lbl"), al_cat(p, "red")), _x_th_5);
      } else {
        return a0;
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = xa_a64pq_reduce(int64_t{2}, kem, nullptr, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("lbl"), al_cat(p, "sum")), _x_th_2);
    return al_cons(sexp(al_sym("v-mov"), int64_t{0}, int64_t{2}), _x_th_3);
  } else {
    const auto a0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_a64pq_mul(int64_t{1}, int64_t{1}, int64_t{25}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_a64pq_mont(int64_t{1}, int64_t{1}, kem, nullptr, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("v-sub"), al_sym("d2"), int64_t{2}, int64_t{0}, int64_t{1}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("v-add"), al_sym("d2"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_4);
      return al_cons(sexp(al_sym("v-mov"), int64_t{1}, int64_t{2}), _x_th_5);
    }();
    if (al_truthy(kem)) {
      return a0;
    } else {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = xa_a64pq_reduce(int64_t{0}, nullptr, nullptr, _x_th_1);
      return xa_a64pq_reduce(int64_t{1}, nullptr, nullptr, _x_th_2);
    }
  }
}

/// Load or store the two butterfly sides. ML-DSA's step 1 uses one lane from each side.
// local
[[nodiscard]] AlVal xa_a64pq_ntt_io(auto p, auto kem, auto store, auto acc) {
  const auto qop = (al_truthy(store) ? al_sym("str-q") : al_sym("ldr-q"));
  const auto dop = (al_truthy(store) ? al_sym("str-d") : al_sym("ldr-d"));
  const auto wide = al_cat(p, (al_truthy(store) ? "storeq" : "loadq"));
  const auto end = al_cat(p, (al_truthy(store) ? "stored" : "loadd"));
  const auto a0 = [&]() -> AlVal {
    if (al_truthy(kem)) {
      return acc;
    } else {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{8}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("bcond"), "ne", wide), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(dop, int64_t{0}, int64_t{4}, int64_t{0}), _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(dop, int64_t{1}, int64_t{5}, int64_t{0}), _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("b"), end), _x_th_5);
      return al_cons(al_list(al_sym("lbl"), wide), _x_th_6);
    }
  }();
  [[maybe_unused]] const auto _x_th_1 = a0;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(qop, int64_t{0}, int64_t{4}, int64_t{0}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(qop, int64_t{1}, int64_t{5}, int64_t{0}), _x_th_2);
  return al_cons(al_list(al_sym("lbl"), end), _x_th_3);
}

/// Emit the public layer, block and butterfly loops for one transform.
/// x3 is step in bytes, x4/x5 walk each block, x6 is the lower half's end and x9 walks zetas.
// local
[[nodiscard]] AlVal xa_a64pq_ntt_layers(auto p, auto kem, auto inv, auto acc) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("add-i"), int64_t{7}, int64_t{0}, int64_t{2048}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(
      al_sym("movz"),
      int64_t{3},
      [&]() -> AlVal {
        if (al_truthy(inv)) {
          if (al_truthy(kem)) {
            return int64_t{16};
          } else {
            return int64_t{8};
          }
        } else {
          return int64_t{1024};
        }
      }(),
      int64_t{0}
    ), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons([&]() -> AlVal {
      if (al_truthy(inv)) {
        return al_list(
          al_sym("movz"),
          int64_t{10},
          (al_truthy(kem) ? int64_t{127} : int64_t{255}),
          int64_t{0}
        );
      } else {
        return sexp(al_sym("add-i"), int64_t{9}, int64_t{2}, int64_t{4});
      }
    }(), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("lbl"), al_cat(p, "layer")), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("mov-rr"), int64_t{4}, int64_t{0}), _x_th_5);
    return al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{16}, int64_t{0}), _x_th_6);
  }();
  const auto a1 = [&]() -> AlVal {
    if (al_truthy(kem)) {
      return a0;
    } else {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{8}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("bcond"), "ne", al_cat(p, "stride")), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("movz"), int64_t{11}, int64_t{8}, int64_t{0}), _x_th_3);
      return al_cons(al_list(al_sym("lbl"), al_cat(p, "stride")), _x_th_4);
    }
  }();
  const auto a2 = al_if(al_truthy(inv), [&]() { return al_cons(sexp(al_sym("add-r-lsl"), int64_t{9}, int64_t{2}, int64_t{10}, int64_t{2}), a1); }, [&]() { return a1; });
  const auto a3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a2;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), al_cat(p, "block")), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-r"), int64_t{5}, int64_t{4}, int64_t{3}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("mov-rr"), int64_t{6}, int64_t{5}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ldrsw-x"), int64_t{12}, int64_t{9}, int64_t{0}), _x_th_4);
    return al_cons(al_if(al_truthy(inv), [&]() { return sexp(al_sym("sub-i"), int64_t{9}, int64_t{9}, int64_t{4}); }, [&]() { return sexp(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{4}); }), _x_th_5);
  }();
  const auto a4 = al_if((al_truthy(inv) && (!al_truthy(kem))), [&]() { return al_cons(sexp(al_sym("neg-r"), int64_t{12}, int64_t{12}), a3); }, [&]() { return a3; });
  const auto a5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a4;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{25}, int64_t{12}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("lbl"), al_cat(p, "pair")), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_a64pq_ntt_io(p, kem, nullptr, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_a64pq_butterfly(p, kem, inv, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_a64pq_ntt_io(p, kem, true, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("add-r"), int64_t{4}, int64_t{4}, int64_t{11}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("add-r"), int64_t{5}, int64_t{5}, int64_t{11}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("cmp-r"), int64_t{4}, int64_t{6}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("bcond"), "ne", al_cat(p, "pair")), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("mov-rr"), int64_t{4}, int64_t{5}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("cmp-r"), int64_t{4}, int64_t{7}), _x_th_11);
    return al_cons(al_list(al_sym("bcond"), "ne", al_cat(p, "block")), _x_th_12);
  }();
  if (al_truthy(inv)) {
    [[maybe_unused]] const auto _x_th_1 = a5;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{10}, int64_t{10}, int64_t{1}, int64_t{63}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-r"), int64_t{3}, int64_t{3}, int64_t{3}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("cmp-i"), int64_t{3}, (al_truthy(kem) ? int64_t{1024} : int64_t{2048})), _x_th_3);
    return al_cons(al_list(al_sym("bcond"), "ne", al_cat(p, "layer")), _x_th_4);
  } else {
    [[maybe_unused]] const auto _x_th_1 = a5;
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("ubfm"), int64_t{3}, int64_t{3}, int64_t{1}, int64_t{63}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("cmp-i"), int64_t{3}, (al_truthy(kem) ? int64_t{16} : int64_t{8})), _x_th_2);
    return al_cons(al_list(al_sym("bcond"), "hs", al_cat(p, "layer")), _x_th_3);
  }
}

/// Finish the ML-KEM inverse with layer 128 fused with its two Montgomery scales.
// local
[[nodiscard]] AlVal xa_a64pq_kem_inv_final(auto acc, auto p) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_a64pq_const(al_sym("d2"), int64_t{25}, int64_t{1441}, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_a64pq_const(al_sym("d2"), int64_t{26}, int64_t{1397}, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("mov-rr"), int64_t{4}, int64_t{0}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("add-i"), int64_t{5}, int64_t{0}, int64_t{1024}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("mov-rr"), int64_t{6}, int64_t{5}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("lbl"), al_cat(p, "scale")), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("ldr-q"), int64_t{0}, int64_t{4}, int64_t{0}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("ldr-q"), int64_t{1}, int64_t{5}, int64_t{0}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("v-add"), al_sym("d2"), int64_t{2}, int64_t{0}, int64_t{1}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("v-sub"), al_sym("d2"), int64_t{1}, int64_t{1}, int64_t{0}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_a64pq_mul(int64_t{0}, int64_t{2}, int64_t{25}, _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = xa_a64pq_mul(int64_t{1}, int64_t{1}, int64_t{26}, _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = xa_a64pq_mont(int64_t{0}, int64_t{0}, true, nullptr, _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_a64pq_mont(int64_t{1}, int64_t{1}, true, nullptr, _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{4}, int64_t{0}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("str-q"), int64_t{1}, int64_t{5}, int64_t{0}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("add-i"), int64_t{4}, int64_t{4}, int64_t{16}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("add-i"), int64_t{5}, int64_t{5}, int64_t{16}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("cmp-r"), int64_t{4}, int64_t{6}), _x_th_19);
  return al_cons(al_list(al_sym("bcond"), "ne", al_cat(p, "scale")), _x_th_20);
}

/// Finish the remaining modes with the scalar routine's last reduction/scale and fixnum normalization.
// local
[[nodiscard]] AlVal xa_a64pq_ntt_final(auto p, auto kem, auto inv, auto acc) {
  if (al_truthy(kem) && al_truthy(inv)) {
    return xa_a64pq_kem_inv_final(acc, p);
  } else {
    const auto a0 = al_if(al_truthy(inv), [&]() { return xa_a64pq_const(al_sym("d2"), int64_t{25}, int64_t{41978}, acc); }, [&]() { return acc; });
    const auto a1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("mov-rr"), int64_t{4}, int64_t{0}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("lbl"), al_cat(p, "scale")), _x_th_2);
      return al_cons(sexp(al_sym("ldr-q"), int64_t{0}, int64_t{4}, int64_t{0}), _x_th_3);
    }();
    const auto a2 = [&]() -> AlVal {
      if (al_truthy(inv)) {
        [[maybe_unused]] const auto _x_th_1 = a1;
        [[maybe_unused]] const auto _x_th_2 = xa_a64pq_mul(int64_t{0}, int64_t{0}, int64_t{25}, _x_th_1);
        return xa_a64pq_mont(int64_t{0}, int64_t{0}, nullptr, nullptr, _x_th_2);
      } else if (al_truthy(kem)) {
        return xa_a64pq_reduce(int64_t{0}, true, nullptr, a1);
      } else {
        return a1;
      }
    }();
    [[maybe_unused]] const auto _x_th_1 = a2;
    [[maybe_unused]] const auto _x_th_2 = xa_a64pq_shift(int64_t{0}, int64_t{0}, int64_t{0}, true, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{4}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("add-i"), int64_t{4}, int64_t{4}, int64_t{16}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-r"), int64_t{4}, int64_t{7}), _x_th_4);
    return al_cons(al_list(al_sym("bcond"), "ne", al_cat(p, "scale")), _x_th_5);
  }
}

/// Emit one NTT mode and share register clearing and return across all four modes.
// local
[[nodiscard]] AlVal xa_a64pq_ntt_mode(auto p, auto kem, auto inv, auto acc) {
  const auto a0 = xa_a64pq_constants(kem, al_cons(al_list(al_sym("lbl"), p), acc));
  const auto a1 = al_if(al_truthy(kem), [&]() { return xa_a64pq_const(al_sym("d2"), int64_t{24}, int64_t{20159}, a0); }, [&]() { return a0; });
  [[maybe_unused]] const auto _x_th_1 = a1;
  [[maybe_unused]] const auto _x_th_2 = xa_a64pq_ntt_layers(p, kem, inv, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_a64pq_ntt_final(p, kem, inv, _x_th_2);
  return al_cons(sexp(al_sym("b"), ".La_pqn_done"), _x_th_3);
}

/// Clear the vector registers that held polynomial data before returning.
// local
[[nodiscard]] AlVal xa_a64pq_clear(auto regs, auto acc) {
  return xa_a64ae_zero_vregs(acc, regs);
}

/// Emit rt_ntt_avx2 (vp, mode, zetas, x86_aux) -> 1 for a validated mode 0..3.
// local
[[nodiscard]] AlVal xa_a64pq_ntt_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cbz"), int64_t{1}, ".La_pqn_df"), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("cmp-i"), int64_t{1}, int64_t{1}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("bcond"), "eq", ".La_pqn_di"), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("cmp-i"), int64_t{1}, int64_t{2}), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("bcond"), "eq", ".La_pqn_kf"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("b"), ".La_pqn_ki"), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_a64pq_ntt_mode(".La_pqn_df", nullptr, nullptr, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_a64pq_ntt_mode(".La_pqn_di", nullptr, true, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_a64pq_ntt_mode(".La_pqn_kf", true, nullptr, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_a64pq_ntt_mode(".La_pqn_ki", true, true, _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("lbl"), ".La_pqn_done"), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = xa_a64pq_clear(
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{16},
        int64_t{17},
        int64_t{18},
        int64_t{19},
        int64_t{25}
      ),
      _x_th_12
    );
    [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_14);
    return al_cons(sexp(al_sym("ret")), _x_th_15);
  }());
}

/// Emit ML-DSA pointwise multiplication, optionally accumulating with reduce32.
/// Offsets are traversed in increasing order as in the portable runtime.
// local
[[nodiscard]] AlVal xa_a64pq_mul_dsa(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_a64pq_constants(nullptr, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{0}, int64_t{2048}), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("lbl"), ".La_pqm_dsa"), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("ldr-q"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("ldr-q"), int64_t{1}, int64_t{2}, int64_t{0}), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_a64pq_mul(int64_t{0}, int64_t{0}, int64_t{1}, _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_a64pq_mont(int64_t{0}, int64_t{0}, nullptr, true, _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("cbz"), int64_t{3}, ".La_pqm_store"), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("ldr-q"), int64_t{1}, int64_t{0}, int64_t{0}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("v-add"), al_sym("d2"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = xa_a64pq_reduce(int64_t{0}, nullptr, true, _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("lbl"), ".La_pqm_store"), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{16}), _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{16}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{16}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = al_cons(sexp(al_sym("cmp-r"), int64_t{0}, int64_t{6}), _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("bcond"), "ne", ".La_pqm_dsa"), _x_th_18);
  return al_cons(sexp(al_sym("b"), ".La_pqm_done"), _x_th_19);
}

/// Emit one ML-KEM coefficient pair at a time, summing products over the public term count first.
/// v4 holds S00/S11; v5 holds the two halves of S01 until their horizontal sum.
// local
[[nodiscard]] AlVal xa_a64pq_mul_kem(auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("lbl"), ".La_pqm_kem"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_a64pq_constants(true, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = al_cons(sexp(al_sym("ubfm"), int64_t{3}, int64_t{3}, int64_t{2}, int64_t{63}), _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = al_cons(sexp(al_sym("add-i"), int64_t{6}, int64_t{0}, int64_t{2048}), _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("lbl"), ".La_pqm_pair"), _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = al_cons(sexp(al_sym("mov-rr"), int64_t{7}, int64_t{1}), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("mov-rr"), int64_t{9}, int64_t{2}), _x_th_7);
  [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("mov-rr"), int64_t{10}, int64_t{3}), _x_th_8);
  [[maybe_unused]] const auto _x_th_10 = al_cons(sexp(al_sym("v-movi0"), int64_t{4}), _x_th_9);
  [[maybe_unused]] const auto _x_th_11 = al_cons(sexp(al_sym("v-movi0"), int64_t{5}), _x_th_10);
  [[maybe_unused]] const auto _x_th_12 = al_cons(sexp(al_sym("lbl"), ".La_pqm_term"), _x_th_11);
  [[maybe_unused]] const auto _x_th_13 = al_cons(sexp(al_sym("ldr-q"), int64_t{0}, int64_t{7}, int64_t{0}), _x_th_12);
  [[maybe_unused]] const auto _x_th_14 = al_cons(sexp(al_sym("ldr-q"), int64_t{1}, int64_t{9}, int64_t{0}), _x_th_13);
  [[maybe_unused]] const auto _x_th_15 = xa_a64pq_mul(int64_t{2}, int64_t{0}, int64_t{1}, _x_th_14);
  [[maybe_unused]] const auto _x_th_16 = al_cons(sexp(al_sym("v-add"), al_sym("d2"), int64_t{4}, int64_t{4}, int64_t{2}), _x_th_15);
  [[maybe_unused]] const auto _x_th_17 = al_cons(sexp(al_sym("v-ext"), int64_t{1}, int64_t{1}, int64_t{1}, int64_t{8}), _x_th_16);
  [[maybe_unused]] const auto _x_th_18 = xa_a64pq_mul(int64_t{2}, int64_t{0}, int64_t{1}, _x_th_17);
  [[maybe_unused]] const auto _x_th_19 = al_cons(sexp(al_sym("v-add"), al_sym("d2"), int64_t{5}, int64_t{5}, int64_t{2}), _x_th_18);
  [[maybe_unused]] const auto _x_th_20 = al_cons(sexp(al_sym("add-r"), int64_t{7}, int64_t{7}, int64_t{4}), _x_th_19);
  [[maybe_unused]] const auto _x_th_21 = al_cons(sexp(al_sym("add-i"), int64_t{9}, int64_t{9}, int64_t{2048}), _x_th_20);
  [[maybe_unused]] const auto _x_th_22 = al_cons(sexp(al_sym("sub-i"), int64_t{10}, int64_t{10}, int64_t{1}), _x_th_21);
  [[maybe_unused]] const auto _x_th_23 = al_cons(sexp(al_sym("cbnz"), int64_t{10}, ".La_pqm_term"), _x_th_22);
  [[maybe_unused]] const auto _x_th_24 = al_cons(sexp(al_sym("ldrsw-x"), int64_t{12}, int64_t{5}, int64_t{0}), _x_th_23);
  [[maybe_unused]] const auto _x_th_25 = al_cons(sexp(al_sym("v-dup-gpr"), al_sym("d2"), int64_t{25}, int64_t{12}), _x_th_24);
  [[maybe_unused]] const auto _x_th_26 = al_cons(sexp(al_sym("v-dup-elt"), al_sym("d2"), int64_t{0}, int64_t{4}, int64_t{1}), _x_th_25);
  [[maybe_unused]] const auto _x_th_27 = xa_a64pq_mont(int64_t{0}, int64_t{0}, true, true, _x_th_26);
  [[maybe_unused]] const auto _x_th_28 = xa_a64pq_mul(int64_t{0}, int64_t{0}, int64_t{25}, _x_th_27);
  [[maybe_unused]] const auto _x_th_29 = al_cons(sexp(al_sym("v-add"), al_sym("d2"), int64_t{0}, int64_t{0}, int64_t{4}), _x_th_28);
  [[maybe_unused]] const auto _x_th_30 = al_cons(sexp(al_sym("v-ext"), int64_t{1}, int64_t{5}, int64_t{5}, int64_t{8}), _x_th_29);
  [[maybe_unused]] const auto _x_th_31 = al_cons(sexp(al_sym("v-add"), al_sym("d2"), int64_t{1}, int64_t{1}, int64_t{5}), _x_th_30);
  [[maybe_unused]] const auto _x_th_32 = xa_a64pq_mont(int64_t{0}, int64_t{0}, true, true, _x_th_31);
  [[maybe_unused]] const auto _x_th_33 = xa_a64pq_mont(int64_t{1}, int64_t{1}, true, true, _x_th_32);
  [[maybe_unused]] const auto _x_th_34 = al_cons(sexp(al_sym("v-zip1-d"), int64_t{0}, int64_t{0}, int64_t{1}), _x_th_33);
  [[maybe_unused]] const auto _x_th_35 = al_cons(sexp(al_sym("str-q"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_34);
  [[maybe_unused]] const auto _x_th_36 = al_cons(sexp(al_sym("add-i"), int64_t{0}, int64_t{0}, int64_t{16}), _x_th_35);
  [[maybe_unused]] const auto _x_th_37 = al_cons(sexp(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{16}), _x_th_36);
  [[maybe_unused]] const auto _x_th_38 = al_cons(sexp(al_sym("add-i"), int64_t{2}, int64_t{2}, int64_t{16}), _x_th_37);
  [[maybe_unused]] const auto _x_th_39 = al_cons(sexp(al_sym("add-i"), int64_t{5}, int64_t{5}, int64_t{8}), _x_th_38);
  [[maybe_unused]] const auto _x_th_40 = al_cons(sexp(al_sym("cmp-r"), int64_t{0}, int64_t{6}), _x_th_39);
  return al_cons(sexp(al_sym("bcond"), "ne", ".La_pqm_pair"), _x_th_40);
}

/// Emit rt_pqmul_avx2 (d, a, b, ctl, a_stride, signed_zetas) -> 1 for the validated spec.
// local
[[nodiscard]] AlVal xa_a64pq_mul_ir(auto lbl) {
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(sexp(al_sym("cmp-i"), int64_t{3}, int64_t{2}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(sexp(al_sym("bcond"), "hs", ".La_pqm_kem"), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_a64pq_mul_dsa(_x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_a64pq_mul_kem(_x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(sexp(al_sym("lbl"), ".La_pqm_done"), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_a64pq_clear(
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{4},
        int64_t{5},
        int64_t{16},
        int64_t{17},
        int64_t{18},
        int64_t{19},
        int64_t{25}
      ),
      _x_th_6
    );
    [[maybe_unused]] const auto _x_th_8 = al_cons(sexp(al_sym("movz"), int64_t{0}, int64_t{1}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(sexp(al_sym("str-x"), int64_t{31}, int64_t{28}, int64_t{224}), _x_th_8);
    return al_cons(sexp(al_sym("ret")), _x_th_9);
  }());
}

/// Hand-written AArch64 IR for the `a64-aead-hw` runtime stub `fname`, labelled `lbl`; raises for unknown names.
[[nodiscard]] AlVal xa_a64_aead_leaf_ir(auto fname, auto lbl) {
  if (al_equal(fname, "rt_aead_hw_probe")) {
    return xa_a64ae_cap_probe(
      lbl,
      "ALIEN_NO_HW_AEAD=1",
      sexp(
        sexp(int64_t{1}, int64_t{65}),
        sexp(int64_t{3}, int64_t{65}),
        sexp(int64_t{4}, int64_t{67})
      )
    );
  } else if (al_equal(fname, "rt_aead_aes128_ecb_hw")) {
    return xa_a64ae_ecb_ir(lbl);
  } else if (al_equal(fname, "rt_aead_aes_ecb_hw")) {
    return xa_a64ae_ecb_gen_ir(lbl);
  } else if (al_equal(fname, "rt_aead_aes128_cbcmac_hw")) {
    return xa_a64ae_cbcmac_ir(lbl);
  } else if (al_equal(fname, "rt_aead_aes128_ctr_hw")) {
    return xa_a64ae_ctr_ir(lbl);
  } else if (al_equal(fname, "rt_aead_aes128_gcm_hw")) {
    return xa_a64ae_gcm_ir(lbl, int64_t{10}, ".La_g128");
  } else if (al_equal(fname, "rt_aead_aes256_gcm_hw")) {
    return xa_a64ae_gcm_ir(lbl, int64_t{14}, ".La_g256");
  } else if (al_equal(fname, "rt_aead_chacha20_avx2")) {
    return xa_a64cc_ir(lbl);
  } else if (al_equal(fname, "rt_sha512_hw_probe")) {
    return xa_a64ae_cap_probe(lbl, "ALIEN_NO_HW_SHA=1", sexp(sexp(int64_t{21}, int64_t{3})));
  } else if (al_equal(fname, "rt_pqc_hw_probe")) {
    return xa_a64ae_cap_probe(
      lbl,
      "ALIEN_NO_HW_PQC=1",
      sexp(sexp(int64_t{1}, int64_t{3}), sexp(int64_t{17}, int64_t{7}))
    );
  } else if (al_equal(fname, "rt_keccak1x_hw")) {
    return xa_a64kk_ir(lbl);
  } else if (al_equal(fname, "rt_ntt_avx2")) {
    return al_cons(sexp(al_sym("lbl"), "rt_ntt_a64"), xa_a64pq_ntt_ir(lbl));
  } else if (al_equal(fname, "rt_pqmul_avx2")) {
    return al_cons(sexp(al_sym("lbl"), "rt_pqmul_a64"), xa_a64pq_mul_ir(lbl));
  } else if (al_equal(fname, "rt_sha512_blocks_hw")) {
    return xa_a64ae_sha512_ir(lbl);
  } else {
    throw std::runtime_error(al_str(al_cat("xa-a64-aead-leaf-ir: unknown AEAD leaf ", fname)));
  }
}

/// Materialize a 32-bit SHA-1 round constant (`lo` | `hi << 16`) broadcast across all 4S lanes of `vreg`.
// local
[[nodiscard]] AlVal xa_a64_sha1_k(auto acc, auto vreg, auto lo, auto hi) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), int64_t{3}, lo, int64_t{0}), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("movk"), int64_t{3}, hi, int64_t{1}), _x_th_2);
  return al_cons(al_list(al_sym("v-dup-gpr"), al_sym("s4"), vreg, int64_t{3}), _x_th_3);
}

/// Emit one 4-round ARMv8 SHA-1 group g (0..19) with inline SHA1SU0/SHA1SU1 schedule update onto reversed acc.
// local
[[nodiscard]] AlVal xa_a64_sha1_group(auto acc, auto g) {
  const auto m0 = (int64_t{4} + (g & int64_t{3}));
  const auto m1 = (int64_t{4} + ((g + int64_t{1}) & int64_t{3}));
  const auto m2 = (int64_t{4} + ((g + int64_t{2}) & int64_t{3}));
  const auto m3 = (int64_t{4} + ((g + int64_t{3}) & int64_t{3}));
  const auto kreg = (int64_t{16} + al_div(g, int64_t{5}));
  const auto e_cur = (((g & int64_t{1}) == int64_t{0}) ? int64_t{1} : int64_t{2});
  const auto e_nxt = (((g & int64_t{1}) == int64_t{0}) ? int64_t{2} : int64_t{1});
  const auto op = [&]() -> AlVal {
    if (g < int64_t{5}) {
      return al_sym("v-sha1c");
    } else if (g < int64_t{10}) {
      return al_sym("v-sha1p");
    } else if (g < int64_t{15}) {
      return al_sym("v-sha1m");
    } else {
      return al_sym("v-sha1p");
    }
  }();
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-add"), al_sym("s4"), int64_t{3}, m0, kreg), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-sha1h"), e_nxt, int64_t{0}), _x_th_2);
    return al_cons(al_list(op, int64_t{0}, e_cur, int64_t{3}), _x_th_3);
  }();
  if (g < int64_t{16}) {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-sha1su0"), m0, m1, m2), _x_th_1);
    return al_cons(al_list(al_sym("v-sha1su1"), m0, m3), _x_th_2);
  } else {
    return a1;
  }
}

/// Tail-recursively emit all 20 4-round ARMv8 SHA-1 groups (rounds 0..79).
// local
[[nodiscard]] AlVal xa_a64_sha1_groups(auto acc, auto g) {
  if (g >= int64_t{20}) {
    return acc;
  } else {
    return xa_a64_sha1_groups(xa_a64_sha1_group(acc, g), (g + int64_t{1}));
  }
}

/// Emit the frameless ARMv8.0-Crypto multi-block SHA-1 leaf at label `lbl`; zeroes scratch vector regs before ret.
[[nodiscard]] AlVal xa_a64_sha1_hw_ir(auto lbl) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_list(al_list(al_sym("lbl"), lbl));
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("cmp-i"), int64_t{2}, int64_t{0}), _x_th_1);
    return al_cons(al_list(al_sym("bcond"), "le", ".La_sha1_done"), _x_th_2);
  }();
  const auto a1 = xa_a64_sha1_k(
    xa_a64_sha1_k(
      xa_a64_sha1_k(
        xa_a64_sha1_k(a0, int64_t{16}, int64_t{31129}, int64_t{23170}),
        int64_t{17},
        int64_t{60321},
        int64_t{28377}
      ),
      int64_t{18},
      int64_t{48348},
      int64_t{36635}
    ),
    int64_t{19},
    int64_t{49622},
    int64_t{51810}
  );
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a1;
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("movz"), int64_t{3}, int64_t{0}, int64_t{0}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("ldr-q"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("ldr-s"), int64_t{1}, int64_t{0}, int64_t{16}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("lbl"), ".La_sha1_blk"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("v-mov"), int64_t{20}, int64_t{0}), _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = al_cons(al_list(al_sym("v-mov"), int64_t{21}, int64_t{1}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = al_cons(al_list(al_sym("ldr-q"), int64_t{4}, int64_t{1}, int64_t{0}), _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = al_cons(al_list(al_sym("v-rev32"), int64_t{4}, int64_t{4}), _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = al_cons(al_list(al_sym("ldr-q"), int64_t{5}, int64_t{1}, int64_t{16}), _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = al_cons(al_list(al_sym("v-rev32"), int64_t{5}, int64_t{5}), _x_th_10);
    [[maybe_unused]] const auto _x_th_12 = al_cons(al_list(al_sym("ldr-q"), int64_t{6}, int64_t{1}, int64_t{32}), _x_th_11);
    [[maybe_unused]] const auto _x_th_13 = al_cons(al_list(al_sym("v-rev32"), int64_t{6}, int64_t{6}), _x_th_12);
    [[maybe_unused]] const auto _x_th_14 = al_cons(al_list(al_sym("ldr-q"), int64_t{7}, int64_t{1}, int64_t{48}), _x_th_13);
    [[maybe_unused]] const auto _x_th_15 = al_cons(al_list(al_sym("v-rev32"), int64_t{7}, int64_t{7}), _x_th_14);
    return al_cons(al_list(al_sym("add-i"), int64_t{1}, int64_t{1}, int64_t{64}), _x_th_15);
  }();
  const auto a3 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64_sha1_groups(a2, int64_t{0});
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("v-add"), al_sym("s4"), int64_t{0}, int64_t{0}, int64_t{20}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("v-add"), al_sym("s4"), int64_t{1}, int64_t{1}, int64_t{21}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = al_cons(al_list(al_sym("subs-i"), int64_t{2}, int64_t{2}, int64_t{1}), _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = al_cons(al_list(al_sym("bcond"), "ne", ".La_sha1_blk"), _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = al_cons(al_list(al_sym("str-q"), int64_t{0}, int64_t{0}, int64_t{0}), _x_th_5);
    return al_cons(al_list(al_sym("str-s"), int64_t{1}, int64_t{0}, int64_t{16}), _x_th_6);
  }();
  return al_reverse([&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = xa_a64ae_zero_vregs(
      a3,
      sexp(
        int64_t{0},
        int64_t{1},
        int64_t{2},
        int64_t{3},
        int64_t{4},
        int64_t{5},
        int64_t{6},
        int64_t{7},
        int64_t{16},
        int64_t{17},
        int64_t{18},
        int64_t{19},
        int64_t{20},
        int64_t{21}
      )
    );
    [[maybe_unused]] const auto _x_th_2 = al_cons(al_list(al_sym("lbl"), ".La_sha1_done"), _x_th_1);
    return al_cons(al_list(al_sym("ret")), _x_th_2);
  }());
}

