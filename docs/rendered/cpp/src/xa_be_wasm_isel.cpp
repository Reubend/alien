// [Alien pure view (cpp) | 172 fns, 0 structs | 0 effectful]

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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
}
template <typename M> inline auto al_map_keys(const M& m) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; }) {
    std::vector<typename DM::key_type> out; out.reserve(m.size());
    for (const auto& kv : m) out.push_back(kv.first);
    return out;
  } else { (void)m; return std::vector<AlVal>{}; }
}
[[noreturn]] inline AlVal al_error(const AlVal& msg) { throw std::runtime_error(al_str(msg)); }
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}
inline std::string al_string_downcase(std::string s) {
  for (char& c : s) { if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); }
  return s;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }

[[nodiscard]] AlVal xa_be_wasm_bytes_to_str(auto xs, auto acc);
[[nodiscard]] AlVal xa_be_wasm_chk_limit(auto nb, auto lim, auto acc);
[[nodiscard]] AlVal xa_be_wasm_oob_br(auto acc);
[[nodiscard]] AlVal xa_be_wasm_chk_span(auto nb, auto acc);
[[nodiscard]] AlVal xa_be_wasm_load_ty_o(auto ty, auto mo, auto acc);
[[nodiscard]] AlVal xa_be_wasm_store_ty_o(auto ty, auto mo, auto acc);
[[nodiscard]] AlVal xa_be_wasm_fn_info(auto name, auto mc);
[[nodiscard]] AlVal xa_be_wasm_any_local_val_loop(auto names, auto srm);
[[nodiscard]] AlVal xa_be_wasm_ssync_drop(auto xs, auto sk, auto acc);
[[nodiscard]] AlVal xa_be_wasm_recv_extra(auto dsts, auto k, auto fixed_n, auto fx, auto acc);
[[nodiscard]] AlVal xa_be_wasm_info_rvts(auto info);
[[nodiscard]] AlVal xa_be_wasm_tys_to_vts(auto tys, auto acc);
[[nodiscard]] AlVal xa_be_wasm_clo_argv(auto tail_p, auto fx, auto acc);
[[nodiscard]] AlVal xa_be_wasm_clo_fill(auto envs, auto i, auto fx, auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_sdiv_m1_fix(auto kind, auto acc);
[[nodiscard]] AlVal xa_be_wasm_take_pad(auto xs, auto n, auto acc);
[[nodiscard]] AlVal xa_be_wasm_slot_ids(auto names, auto fx, auto acc);
[[nodiscard]] AlVal xa_be_wasm_scrub_loop(auto k, auto n, auto keep, auto fx, auto acc);
[[nodiscard]] AlVal xa_be_wasm_scrub_keep_stage(auto live, auto n, auto fx);
[[nodiscard]] AlVal xa_be_wasm_keep_range(auto base, auto n, auto m);
[[nodiscard]] AlVal xa_be_wasm_unstage(auto dsts, auto j, auto fx, auto acc);
[[nodiscard]] AlVal xa_be_wasm_emit_call_ext(auto ins, auto bi, auto ii, auto fx, auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_ext_args(auto ops, auto vts, auto fx, auto mc, auto acc);
[[nodiscard]] AlVal xa_be_wasm_host_enter(auto fx, auto mc, auto acc);

/// Local index of an SSA value in the current function (error when unknown).
[[nodiscard]] AlVal xa_be_wasm_loc(auto name, auto fx) {
  const auto i = al_get(al_get(fx, "loc"), name);
  if (al_is_null(i)) {
    throw std::runtime_error(al_str(al_cat("xa-be-wasm: unknown SSA value ", al_str(name), " in ", al_str(al_get(fx, "name")))));
  } else {
    return i;
  }
}

/// Tagged word of SSA value name when it is a rematerialized constant (xa-be-wasm-kconst-map), else nil.
[[nodiscard]] AlVal xa_be_wasm_kconst_of(auto name, auto fx) {
  const auto km = al_get(fx, "kconst");
  if (al_is_null(km)) {
    return nullptr;
  } else {
    return al_get(km, name);
  }
}

/// Wasm valtype of an SSA value's local.
[[nodiscard]] AlVal xa_be_wasm_lvt(auto name, auto fx) {
  const auto v = al_get(al_get(fx, "lvt"), name);
  if (al_is_null(v)) {
    return int64_t{126};
  } else {
    return v;
  }
}

/// Convert the value on the wasm stack from valtype `from` to valtype `to` (bit-preserving moves).
[[nodiscard]] AlVal xa_be_wasm_conv(auto from, auto to, auto acc) {
  if (from == to) {
    return acc;
  } else if ((from == int64_t{127}) && (to == int64_t{126})) {
    return al_cons(int64_t{173}, acc);
  } else if ((from == int64_t{126}) && (to == int64_t{127})) {
    return al_cons(int64_t{167}, acc);
  } else if ((from == int64_t{126}) && (to == int64_t{124})) {
    return al_cons(int64_t{191}, acc);
  } else if ((from == int64_t{124}) && (to == int64_t{126})) {
    return al_cons(int64_t{189}, acc);
  } else if ((from == int64_t{126}) && (to == int64_t{125})) {
    return al_cons(int64_t{190}, al_cons(int64_t{167}, acc));
  } else if ((from == int64_t{125}) && (to == int64_t{126})) {
    return al_cons(int64_t{172}, al_cons(int64_t{188}, acc));
  } else if ((from == int64_t{127}) && (to == int64_t{125})) {
    return al_cons(int64_t{190}, acc);
  } else if ((from == int64_t{125}) && (to == int64_t{127})) {
    return al_cons(int64_t{188}, acc);
  } else if ((from == int64_t{124}) && (to == int64_t{125})) {
    return al_cons(int64_t{182}, acc);
  } else if ((from == int64_t{125}) && (to == int64_t{124})) {
    return al_cons(int64_t{187}, acc);
  } else if ((from == int64_t{127}) && (to == int64_t{124})) {
    return al_cons(int64_t{191}, al_cons(int64_t{173}, acc));
  } else if ((from == int64_t{124}) && (to == int64_t{127})) {
    return al_cons(int64_t{167}, al_cons(int64_t{189}, acc));
  } else {
    throw std::runtime_error(al_str(al_cat("xa-be-wasm: unsupported value conversion ", al_str(from), " -> ", al_str(to))));
  }
}

/// Load an 8-byte cell at a data label (`i32.const addr; i64.load`).
[[nodiscard]] AlVal xa_be_wasm_load_cell(auto lbl, auto acc) {
  return xa_obj_wasm_mem(
    int64_t{41},
    int64_t{3},
    int64_t{0},
    xa_be_wasm_addr32(lbl, int64_t{0}, acc)
  );
}

/// Decode an imm-f payload string into its IEEE-754 64-bit pattern.
[[nodiscard]] AlVal xa_be_wasm_fbits(auto a1) {
  const auto sp = xa_be_a64_float_special_bits(a1);
  if (!al_is_null(sp)) {
    return sp;
  } else if (al_truthy(xa_air_hex_imm_p(a1))) {
    return xa_be_a64_parse_hex_i64(a1);
  } else {
    return xa_be_a64_f64_to_bits(al_f64(a1));
  }
}

/// Allocate a fresh data label with prefix through the cmod id counter, returning (lbl . mc).
[[nodiscard]] AlVal xa_be_wasm_new_lbl(auto pfx, auto mc) {
  const auto lp = xa_cmod_next_id(al_get(mc, "cmod"));
  const auto cm = al_tail(lp);
  return al_cons(xa_obj_sym(pfx, al_head(lp), cm), al_put(mc, "cmod", cm));
}

/// Append one data IR record to the cmod data section held in mc.
[[nodiscard]] AlVal xa_be_wasm_emit_data(auto rec, auto mc) {
  return al_put(mc, "cmod", xa_cmod_emit_data(rec, al_get(mc, "cmod")));
}

/// Push a boxed f64 constant (static 16-byte box object, tag 5) as an i64 val, deduplicated by raw bits.
[[nodiscard]] AlVal xa_be_wasm_static_f64_box(auto bits, auto mc, auto acc) {
  const auto fmap = al_get(mc, "f64-lbls");
  const auto hit = al_if(al_is_null(fmap), [&]() { return nullptr; }, [&]() { return al_get(fmap, bits); });
  if (!al_is_null(hit)) {
    return al_cons(xa_be_wasm_addr64(hit, int64_t{5}, acc), mc);
  } else {
    const auto lp = xa_be_wasm_new_lbl("xbw_df64_", mc);
    const auto lbl = al_head(lp);
    const auto mc1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_tail(lp);
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_emit_data(al_list(int64_t{50}), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_emit_data(al_list(int64_t{0}, lbl), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_emit_data(al_list(int64_t{46}, int64_t{4312}), _x_th_3);
      return xa_be_wasm_emit_data(al_list(int64_t{46}, bits), _x_th_4);
    }();
    const auto mc2 = al_if(al_is_null(fmap), [&]() { return mc1; }, [&]() { return al_put(mc1, "f64-lbls", al_put(fmap, bits, lbl)); });
    return al_cons(xa_be_wasm_addr64(lbl, int64_t{5}, acc), mc2);
  }
}

/// Push a static string object pointer (tag 2), using the empty-string singleton for "".
[[nodiscard]] AlVal xa_be_wasm_str_const(auto s, auto mc, auto acc) {
  if (al_len(s) == int64_t{0}) {
    return al_cons(xa_be_wasm_load_cell("rt_val_empty_str", acc), mc);
  } else {
    const auto pr = xa_cmod_intern_str(s, al_get(mc, "cmod"));
    const auto cm = al_tail(pr);
    const auto lbl = xa_obj_sym("xstr_", al_head(pr), cm);
    return al_cons(xa_be_wasm_addr64(lbl, int64_t{2}, acc), al_put(mc, "cmod", cm));
  }
}

/// Push an interned symbol value (loaded from its startup-initialized xsym_ slot, or rt_val_t for t).
[[nodiscard]] AlVal xa_be_wasm_sym_const(auto s, auto mc, auto acc) {
  const auto low = al_string_downcase(s);
  if (al_equal(low, "t")) {
    return al_cons(xa_be_wasm_load_cell("rt_val_t", acc), mc);
  } else {
    const auto pr = xa_cmod_intern_sym(low, al_get(mc, "cmod"));
    const auto cm = al_tail(pr);
    const auto lbl = xa_obj_sym("xsym_", al_head(pr), cm);
    return al_cons(xa_be_wasm_load_cell(lbl, acc), al_put(mc, "cmod", cm));
  }
}

/// Push an integer as a tagged val: inline fixnum or a startup-parsed BigInt slot.
[[nodiscard]] AlVal xa_be_wasm_int_val(auto n, auto mc, auto acc) {
  if (al_truthy(xa_be_a64_fixnum_fits(n))) {
    return al_cons(xa_obj_wasm_i64_const((n * int64_t{8}), acc), mc);
  } else {
    const auto pr = xa_cmod_intern_big(al_str(n), al_get(mc, "cmod"));
    const auto cm = al_tail(pr);
    const auto lbl = xa_obj_sym("xbig_", al_head(pr), cm);
    return al_cons(xa_be_wasm_load_cell(lbl, acc), al_put(mc, "cmod", cm));
  }
}

/// Push a static typed-vector object (u8/i32/i64) built from payload as a tagged val.
[[nodiscard]] AlVal xa_be_wasm_tvec_const(auto kind, auto payload, auto mc, auto acc) {
  const auto lp = xa_be_wasm_new_lbl("xbw_dtv_", mc);
  const auto lbl = al_head(lp);
  const auto xs = al_if(al_is_null(payload), [&]() { return nullptr; }, [&]() { return xa_be_a64_vec_to_list(payload); });
  const auto n = xa_list_len(xs);
  const auto knum = [&]() -> AlVal {
    if (al_equal(kind, "u8-vec")) {
      return int64_t{248};
    } else if (al_equal(kind, "i32-vec")) {
      return int64_t{184};
    } else {
      return int64_t{136};
    }
  }();
  const auto eb = [&]() -> AlVal {
    if (al_equal(kind, "u8-vec")) {
      return int64_t{1};
    } else if (al_equal(kind, "i32-vec")) {
      return int64_t{4};
    } else {
      return int64_t{8};
    }
  }();
  const auto aligned = xa_be_a64_align_up((int64_t{16} + (n * eb)), int64_t{8});
  const auto hdr = (knum + (aligned * int64_t{256}));
  const auto mc1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_tail(lp);
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_emit_data(al_list(int64_t{50}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_emit_data(al_list(int64_t{0}, lbl), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_emit_data(al_list(int64_t{46}, hdr), _x_th_3);
    return xa_be_wasm_emit_data(al_list(int64_t{46}, n), _x_th_4);
  }();
  const auto cm = al_get(mc1, "cmod");
  const auto cm2 = [&]() -> AlVal {
    if (al_equal(kind, "u8-vec")) {
      return xa_be_a64_emit_byte_list_data(xs, cm);
    } else if (al_equal(kind, "i32-vec")) {
      return xa_be_a64_emit_i32_list_data(xs, cm);
    } else {
      return xa_be_a64_emit_i64_list_data(xs, cm);
    }
  }();
  return al_cons(xa_be_wasm_addr64(lbl, int64_t{5}, acc), al_put(mc1, "cmod", cm2));
}

/// Push the value of a (data LABEL) operand according to its data-map kind (port of the AArch64 kit's rules).
[[nodiscard]] AlVal xa_be_wasm_data_const(auto lbl, auto boxed, auto fx, auto mc, auto acc) {
  const auto dm = al_get(fx, "dm");
  const auto entry = al_if(al_is_null(dm), [&]() { return nullptr; }, [&]() { return al_get(dm, lbl); });
  if (al_is_null(entry)) {
    throw std::runtime_error(al_str(al_cat("unsupported on wasm32: unresolved AIR data label ", al_str(lbl))));
  } else {
    const auto kind = al_nth(int64_t{0}, entry);
    const auto payload = al_nth(int64_t{1}, entry);
    if (al_equal(kind, "string")) {
      return xa_be_wasm_str_const(payload, mc, acc);
    } else if (al_equal(kind, "bytes")) {
      if (al_is_str(payload)) {
        return xa_be_wasm_str_const(payload, mc, acc);
      } else {
        return xa_be_wasm_str_const(
          xa_be_wasm_bytes_to_str(xa_be_a64_vec_to_list(payload), nullptr),
          mc,
          acc
        );
      }
    } else if (al_equal(kind, "raw")) {
      if (al_is_int(payload)) {
        return al_cons(xa_obj_wasm_i64_const(payload, acc), mc);
      } else if (al_is_str(payload) || al_is_pair(payload) || al_is_vec(payload)) {
        const auto rmap = al_get(mc, "raw-lbls");
        const auto rkey = al_if(al_is_null(rmap), [&]() { return nullptr; }, [&]() { return al_cat((al_truthy(al_get(fx, "rt-p")) ? "r:" : "u:"), al_str(lbl)); });
        const auto hit = al_if(al_is_null(rkey), [&]() { return nullptr; }, [&]() { return al_get(rmap, rkey); });
        if (!al_is_null(hit)) {
          if (al_equal(al_head(hit), payload)) {
            return al_cons(xa_be_wasm_addr64(al_tail(hit), int64_t{0}, acc), mc);
          } else {
            throw std::runtime_error(al_str(al_cat("xa-be-wasm: conflicting raw data payload for label ", rkey)));
          }
        } else {
          const auto lp = xa_be_wasm_new_lbl("xbw_dr_", mc);
          const auto l2 = al_head(lp);
          const auto mc1 = al_tail(lp);
          const auto mc2 = [&]() -> AlVal {
            if (al_is_str(payload)) {
              return al_put(mc1, "cmod", xa_be_a64_emit_raw_str_data(l2, payload, al_get(mc1, "cmod")));
            } else {
              const auto m1 = [&]() -> AlVal {
                [[maybe_unused]] const auto _x_th_1 = mc1;
                [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_emit_data(al_list(int64_t{50}), _x_th_1);
                return xa_be_wasm_emit_data(al_list(int64_t{0}, l2), _x_th_2);
              }();
              const auto cm = xa_be_a64_emit_byte_list_data(xa_be_a64_vec_to_list(payload), al_get(m1, "cmod"));
              return al_put(m1, "cmod", cm);
            }
          }();
          const auto mc3 = al_if(al_is_null(rkey), [&]() { return mc2; }, [&]() { return al_put(mc2, "raw-lbls", al_put(rmap, rkey, al_cons(payload, l2))); });
          return al_cons(xa_be_wasm_addr64(l2, int64_t{0}, acc), mc3);
        }
      } else {
        return al_cons(xa_obj_wasm_i64_const(int64_t{0}, acc), mc);
      }
    } else if (al_equal(kind, "symbol")) {
      return xa_be_wasm_sym_const(al_str(payload), mc, acc);
    } else if (al_equal(kind, "bigint")) {
      const auto dec = al_if(al_is_str(payload), [&]() { return payload; }, [&]() { return al_str(payload); });
      const auto pr = xa_cmod_intern_big(dec, al_get(mc, "cmod"));
      const auto cm = al_tail(pr);
      return al_cons(xa_be_wasm_load_cell(xa_obj_sym("xbig_", al_head(pr), cm), acc), al_put(mc, "cmod", cm));
    } else if (al_equal(kind, "f64")) {
      const auto bits = xa_be_wasm_fbits(al_if(al_is_f64(payload), [&]() { return al_str(payload); }, [&]() { return al_str(payload); }));
      if (al_truthy(boxed)) {
        return xa_be_wasm_static_f64_box(bits, mc, acc);
      } else {
        return al_cons(xa_obj_wasm_i64_const(bits, acc), mc);
      }
    } else if (al_equal(kind, "u8-vec") || al_equal(kind, "i32-vec") || al_equal(kind, "i64-vec")) {
      return xa_be_wasm_tvec_const(kind, payload, mc, acc);
    } else if (al_equal(kind, "pair") || al_equal(kind, "vec") || al_equal(kind, "map")) {
      const auto pr = xa_be_a64_data_quote(kind, lbl, payload, al_get(mc, "cmod"));
      const auto cm = al_tail(pr);
      return al_cons(xa_be_wasm_load_cell(xa_obj_sym("xq_", al_head(pr), cm), acc), al_put(mc, "cmod", cm));
    } else {
      return al_cons(xa_obj_wasm_i64_const(int64_t{7}, acc), mc);
    }
  }
}

/// Convert a list of byte integers into a byte string.
[[nodiscard]] AlVal xa_be_wasm_bytes_to_str(auto xs, auto acc) {
  if (al_is_null(xs)) {
    return al_bytes_concat(al_reverse(acc));
  } else {
    return xa_be_wasm_bytes_to_str(al_tail(xs), al_cons(al_bytes_byte(al_head(xs)), acc));
  }
}

/// Push operand `op` converted to valtype `want` (126/127/124/125/123); `boxed` selects val immediates
/// (fixnum ints, boxed floats) as for h.const. Returns (acc . mc).
[[nodiscard]] AlVal xa_be_wasm_op(auto op, auto want, auto boxed, auto fx, auto mc, auto acc) {
  const auto tag = xa_air_v_op_tag(op);
  const auto a1 = xa_air_v_op_arg1(op);
  if (al_eq(tag, al_sym("var"))) {
    const auto tr = xa_be_wasm_tree_of(a1, fx);
    if (!al_is_null(tr)) {
      return xa_be_wasm_emit_tree(tr, want, fx, mc, acc);
    } else {
      const auto kw = xa_be_wasm_kconst_of(a1, fx);
      if (!al_is_null(kw)) {
        return al_cons(xa_be_wasm_conv(int64_t{126}, want, xa_obj_wasm_i64_const(kw, acc)), mc);
      } else {
        const auto srm = al_get(fx, "slot-res");
        const auto sk = al_if(al_is_null(srm), [&]() { return nullptr; }, [&]() { return al_get(srm, a1); });
        if (!al_is_null(sk)) {
          const auto rm = al_get(fx, "rslot-m");
          const auto rf = al_if(al_is_null(rm), [&]() { return nullptr; }, [&]() { return al_get(rm, sk); });
          return al_cons(xa_be_wasm_conv(
            int64_t{126},
            want,
            [&]() -> AlVal {
              if (!al_is_null(rf)) {
                return xa_obj_wasm_call(rf, acc);
              } else {
                return xa_obj_wasm_mem(
                  int64_t{41},
                  int64_t{3},
                  al_fx_mul(int64_t{8}, sk),
                  xa_obj_wasm_local_get(al_get(fx, "tsb"), acc)
                );
              }
            }()
          ), mc);
        } else {
          return al_cons(xa_be_wasm_conv(
            xa_be_wasm_lvt(a1, fx),
            want,
            xa_obj_wasm_local_get(xa_be_wasm_loc(a1, fx), acc)
          ), mc);
        }
      }
    }
  } else if (al_eq(tag, al_sym("imm-i"))) {
    if (al_truthy(boxed)) {
      const auto r = xa_be_wasm_int_val(a1, mc, acc);
      return al_cons(xa_be_wasm_conv(int64_t{126}, want, al_head(r)), al_tail(r));
    } else if (want == int64_t{127}) {
      return al_cons(xa_obj_wasm_i32_const(a1, acc), mc);
    } else if (want == int64_t{124}) {
      return al_cons(xa_obj_wasm_f64_const_bits(xa_be_a64_f64_to_bits(al_f64(a1)), acc), mc);
    } else if (want == int64_t{125}) {
      return al_cons(al_cons(int64_t{182}, xa_obj_wasm_f64_const_bits(xa_be_a64_f64_to_bits(al_f64(a1)), acc)), mc);
    } else {
      return al_cons(xa_obj_wasm_i64_const(a1, acc), mc);
    }
  } else if (al_eq(tag, al_sym("imm-f"))) {
    const auto bits = xa_be_wasm_fbits(a1);
    if (al_truthy(boxed)) {
      const auto r = xa_be_wasm_static_f64_box(bits, mc, acc);
      return al_cons(xa_be_wasm_conv(int64_t{126}, want, al_head(r)), al_tail(r));
    } else if (want == int64_t{124}) {
      return al_cons(xa_obj_wasm_f64_const_bits(bits, acc), mc);
    } else if (want == int64_t{125}) {
      const auto fb = xa_be_wasm_f32_exact_bits(bits);
      return al_cons(al_if(al_is_null(fb), [&]() { return al_cons(int64_t{182}, xa_obj_wasm_f64_const_bits(bits, acc)); }, [&]() { return xa_obj_wasm_f32_const_bits(fb, acc); }), mc);
    } else if (want == int64_t{127}) {
      return al_cons(xa_obj_wasm_i32_const(al_mod(bits, int64_t{4294967296LL}), acc), mc);
    } else {
      return al_cons(xa_obj_wasm_i64_const(bits, acc), mc);
    }
  } else if (al_eq(tag, al_sym("imm-nil"))) {
    return al_cons(xa_be_wasm_conv(int64_t{126}, want, xa_obj_wasm_i64_const(int64_t{7}, acc)), mc);
  } else if (al_eq(tag, al_sym("imm-t"))) {
    return al_cons(xa_be_wasm_conv(int64_t{126}, want, xa_be_wasm_load_cell("rt_val_t", acc)), mc);
  } else if (al_eq(tag, al_sym("imm-sym"))) {
    const auto r = xa_be_wasm_sym_const(al_str(a1), mc, acc);
    return al_cons(xa_be_wasm_conv(int64_t{126}, want, al_head(r)), al_tail(r));
  } else if (al_eq(tag, al_sym("imm-str"))) {
    const auto r = xa_be_wasm_str_const(a1, mc, acc);
    return al_cons(xa_be_wasm_conv(int64_t{126}, want, al_head(r)), al_tail(r));
  } else if (al_eq(tag, al_sym("imm-data"))) {
    const auto r = xa_be_wasm_data_const(a1, boxed, fx, mc, acc);
    return al_cons(xa_be_wasm_conv(int64_t{126}, want, al_head(r)), al_tail(r));
  } else {
    throw std::runtime_error(al_str(al_cat("xa-be-wasm: unsupported operand ", al_str(op))));
  }
}

/// Push a list of operands converted to the given valtype list (raw immediates).
[[nodiscard]] AlVal xa_be_wasm_ops(auto ops, auto wants, auto fx, auto mc, auto acc) {
  if (al_is_null(ops)) {
    return al_cons(acc, mc);
  } else if (al_is_null(wants)) {
    throw std::runtime_error(al_str(al_cat("xa-be-wasm: too many call arguments in ", al_str(al_get(fx, "name")))));
  } else {
    const auto r = xa_be_wasm_op(al_head(ops), al_head(wants), nullptr, fx, mc, acc);
    return xa_be_wasm_ops(al_tail(ops), al_tail(wants), fx, al_tail(r), al_head(r));
  }
}

/// Store the i64/f64/... value on the stack (valtype `from`) into SSA destination `name` (or its shadow slot when slot-resident).
[[nodiscard]] AlVal xa_be_wasm_set(auto name, auto from, auto fx, auto acc) {
  const auto srm = al_get(fx, "slot-res");
  const auto sk = al_if(al_is_null(srm), [&]() { return nullptr; }, [&]() { return al_get(srm, name); });
  if (!al_is_null(sk)) {
    const auto wm = al_get(fx, "wslot-m");
    const auto wf = al_if(al_is_null(wm), [&]() { return nullptr; }, [&]() { return al_get(wm, sk); });
    const auto a0 = xa_be_wasm_conv(from, int64_t{126}, acc);
    if (!al_is_null(wf)) {
      return xa_obj_wasm_call(wf, a0);
    } else {
      const auto ta = al_get(fx, "ta");
      [[maybe_unused]] const auto _x_th_1 = a0;
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_set(ta, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_local_get(al_get(fx, "tsb"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_local_get(ta, _x_th_3);
      return xa_obj_wasm_mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, sk), _x_th_4);
    }
  } else {
    return xa_obj_wasm_local_set(
      xa_be_wasm_loc(name, fx),
      xa_be_wasm_conv(from, xa_be_wasm_lvt(name, fx), acc)
    );
  }
}

/// Sign-extend the i64 on the stack to the canonical form of a narrow integer type (no-op for 64-bit types).
[[nodiscard]] AlVal xa_be_wasm_wrap(auto ty, auto acc) {
  if (al_equal(ty, "i8")) {
    return al_cons(int64_t{194}, acc);
  } else if (al_equal(ty, "i16")) {
    return al_cons(int64_t{195}, acc);
  } else if (al_equal(ty, "i32")) {
    return al_cons(int64_t{196}, acc);
  } else {
    return acc;
  }
}

/// Byte mask for zero-extending a narrow source type (nil for 64-bit types).
[[nodiscard]] AlVal xa_be_wasm_zmask(auto ty) {
  if (al_equal(ty, "i8")) {
    return int64_t{255};
  } else if (al_equal(ty, "i16")) {
    return int64_t{65535};
  } else if (al_equal(ty, "i32")) {
    return int64_t{4294967295LL};
  } else {
    return nullptr;
  }
}

/// Byte span of one load or store of AIR memory type ty (i8/b1 1, i16 2, i32/f32 4, vec 16, else 8).
[[nodiscard]] AlVal xa_be_wasm_mem_width(auto ty) {
  if (al_equal(ty, "i8") || al_equal(ty, "b1")) {
    return int64_t{1};
  } else if (al_equal(ty, "i16")) {
    return int64_t{2};
  } else if (al_equal(ty, "i32") || al_equal(ty, "f32")) {
    return int64_t{4};
  } else if (al_equal(ty, "vec")) {
    return int64_t{16};
  } else {
    return int64_t{8};
  }
}

/// Name of the outlined bounds-check helper for access width nb, or nil.
[[nodiscard]] AlVal xa_be_wasm_chk_stub(auto nb) {
  if (nb == int64_t{1}) {
    return "__wasm_chk1";
  } else if (nb == int64_t{2}) {
    return "__wasm_chk2";
  } else if (nb == int64_t{4}) {
    return "__wasm_chk4";
  } else if (nb == int64_t{8}) {
    return "__wasm_chk8";
  } else if (nb == int64_t{16}) {
    return "__wasm_chk16";
  } else {
    return nullptr;
  }
}

/// Turn the i64 address on the stack into a bounds-checked i32 address for an access of nb bytes. Calls the low-index
/// outlined `__wasm_chkN` helper when present, falling back to inline checking for custom widths or unit fixtures.
[[nodiscard]] AlVal xa_be_wasm_chk_addr(auto nb, auto fx, auto mc, auto acc) {
  const auto snm = xa_be_wasm_chk_stub(nb);
  const auto info = al_if(al_is_null(snm), [&]() { return nullptr; }, [&]() { return xa_be_wasm_fn_info(snm, mc); });
  if (!al_is_null(info)) {
    return xa_obj_wasm_call(al_nth(int64_t{0}, info), acc);
  } else {
    const auto ta = al_get(fx, "ta");
    const auto lim = xa_be_wasm_g_lim(nb);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_tee(ta, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const(int64_t{4096}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{125}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_chk_limit(nb, lim, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_oob_br(_x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_local_get(ta, _x_th_6);
    return xa_obj_wasm_op(int64_t{167}, _x_th_7);
  }
}

/// Biased form of xa-be-wasm-chk-addr: the i64 on the stack is already addr - 4096, and the checked i32 it leaves
/// is that biased value, so the access adds 4096 back through its memarg offset (xa-be-wasm-moff).
[[nodiscard]] AlVal xa_be_wasm_chk_addr_b(auto nb, auto fx, [[maybe_unused]] auto mc, auto acc) {
  const auto ta = al_get(fx, "ta");
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_tee(ta, _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_chk_limit(nb, xa_be_wasm_g_lim(nb), _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_oob_br(_x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_local_get(ta, _x_th_4);
  return xa_obj_wasm_op(int64_t{167}, _x_th_5);
}

/// Does a load or store with offset operand off use the biased address form? Only a nonzero immediate offset folds
/// the -4096 bias into its own constant for free; the access then carries memarg offset 4096.
[[nodiscard]] AlVal xa_be_wasm_bias_p(auto off) {
  return (al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) && (!(xa_air_v_op_arg1(off) == int64_t{0})));
}

/// Memarg offset of a load or store addressed by xa-be-wasm-addr-b / xa-be-wasm-addrx-b with offset operand off.
[[nodiscard]] AlVal xa_be_wasm_moff(auto off) {
  if (al_truthy(xa_be_wasm_bias_p(off))) {
    return int64_t{4096};
  } else {
    return int64_t{0};
  }
}

/// Compare addr - 4096 (on the stack) against the nb-byte access limit, from global lim when present.
[[nodiscard]] AlVal xa_be_wasm_chk_limit(auto nb, auto lim, auto acc) {
  if (al_is_null(lim)) {
    return xa_be_wasm_chk_span(nb, xa_obj_wasm_global_get(xa_be_wasm_g_memlim(), acc));
  } else {
    return xa_obj_wasm_op(int64_t{86}, xa_obj_wasm_global_get(lim, acc));
  }
}

/// Branch to the function's shared memory-fault trap block (rt_wasm_oob_trap) when the i32 on the stack is nonzero:
/// a `(tbr)` placeholder that xa-obj-wasm-pp-body turns into `br_if` once the body's nesting depth is known.
[[nodiscard]] AlVal xa_be_wasm_oob_br(auto acc) {
  return al_cons(al_list(al_sym("tbr")), acc);
}

/// Finish the bounds compare of xa-be-wasm-chk-addr ($memlim4k is on the stack above addr - 4096): a one-byte access
/// traps on (addr - 4096) >=u $memlim4k, a wider one on (addr - 4096) >u ($memlim4k - nb).
[[nodiscard]] AlVal xa_be_wasm_chk_span(auto nb, auto acc) {
  if (nb <= int64_t{1}) {
    return xa_obj_wasm_op(int64_t{90}, acc);
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const(nb, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_op(int64_t{125}, _x_th_2);
    return xa_obj_wasm_op(int64_t{86}, _x_th_3);
  }
}

/// Raise the memory-fault error unless [ta, ta + n) stays inside linear memory, given that xa-be-wasm-chk-addr has just
/// accepted ta and the i64 local n holds a count already known to be <= $memlim4k (so the sum cannot wrap).
[[nodiscard]] AlVal xa_be_wasm_chk_range(auto n, auto fx, [[maybe_unused]] auto mc, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_get(al_get(fx, "ta"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const(int64_t{4096}, _x_th_2);
  [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{125}, _x_th_3);
  [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_local_get(n, _x_th_4);
  [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_op(int64_t{124}, _x_th_5);
  [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_global_get(xa_be_wasm_g_memlim(), _x_th_6);
  [[maybe_unused]] const auto _x_th_8 = xa_obj_wasm_op(int64_t{86}, _x_th_7);
  return xa_be_wasm_oob_br(_x_th_8);
}

/// Push the i32 address base + off (both operands, off typically immediate), checked for an nb-byte access.
[[nodiscard]] AlVal xa_be_wasm_addr(auto base, auto off, auto nb, auto fx, auto mc, auto acc) {
  const auto r0 = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
  const auto r1 = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) && (xa_air_v_op_arg1(off) == int64_t{0})) {
      return r0;
    } else {
      const auto r = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
      return al_cons(al_cons(int64_t{124}, al_head(r)), al_tail(r));
    }
  }();
  return al_cons(xa_be_wasm_chk_addr(nb, fx, al_tail(r1), al_head(r1)), al_tail(r1));
}

/// Fold 1..4096 into a SIMD memarg: a passing biased check proves base did not wrap and fits wasm32.
[[nodiscard]] AlVal xa_be_wasm_vmem_addr(auto base, auto off, auto fx, auto mc, auto acc) {
  const auto k = al_if(al_eq(xa_air_v_op_tag(off), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(off); }, [&]() { return int64_t{0}; });
  const auto info = xa_be_wasm_fn_info("__wasm_chk16_off", mc);
  if ((!al_is_null(info)) && (int64_t{1} <= k) && (k <= int64_t{4096})) {
    const auto r = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
    return al_list(
      xa_obj_wasm_call(
        al_nth(int64_t{0}, info),
        xa_obj_wasm_i64_const((int64_t{4096} - k), al_head(r))
      ),
      al_tail(r),
      k
    );
  } else {
    const auto r = xa_be_wasm_addr(base, off, int64_t{16}, fx, mc, acc);
    return al_list(al_head(r), al_tail(r), int64_t{0});
  }
}

/// Load/store addressing: like xa-be-wasm-addr, but a nonzero immediate offset k is pushed as k - 4096 and checked
/// biased (xa-be-wasm-chk-addr-b), saving the separate bias subtraction; pair with memarg offset xa-be-wasm-moff.
[[nodiscard]] AlVal xa_be_wasm_addr_b(auto base, auto off, auto nb, auto fx, auto mc, auto acc) {
  if (al_truthy(xa_be_wasm_bias_p(off))) {
    const auto r0 = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
    return al_cons(xa_be_wasm_chk_addr_b(
      nb,
      fx,
      al_tail(r0),
      al_cons(int64_t{124}, xa_obj_wasm_i64_const((xa_air_v_op_arg1(off) - int64_t{4096}), al_head(r0)))
    ), al_tail(r0));
  } else {
    return xa_be_wasm_addr(base, off, nb, fx, mc, acc);
  }
}

/// Indexed form of xa-be-wasm-addr-b: base + idx*scale + off (a zero immediate offset adds nothing).
[[nodiscard]] AlVal xa_be_wasm_addrx_b(auto base, auto idx, auto scale, auto off, auto nb, auto fx, auto mc, auto acc) {
  const auto r0 = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
  const auto r1 = xa_be_wasm_op(idx, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
  const auto r2 = xa_be_wasm_op(scale, int64_t{126}, nullptr, fx, al_tail(r1), al_head(r1));
  const auto a2 = al_cons(int64_t{124}, al_cons(int64_t{126}, al_head(r2)));
  if (al_truthy(xa_be_wasm_bias_p(off))) {
    return al_cons(xa_be_wasm_chk_addr_b(
      nb,
      fx,
      al_tail(r2),
      al_cons(int64_t{124}, xa_obj_wasm_i64_const((xa_air_v_op_arg1(off) - int64_t{4096}), a2))
    ), al_tail(r2));
  } else if (al_eq(xa_air_v_op_tag(off), al_sym("imm-i"))) {
    return al_cons(xa_be_wasm_chk_addr(nb, fx, al_tail(r2), a2), al_tail(r2));
  } else {
    const auto r3 = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r2), a2);
    return al_cons(xa_be_wasm_chk_addr(nb, fx, al_tail(r3), al_cons(int64_t{124}, al_head(r3))), al_tail(r3));
  }
}

/// Push the i32 address base + idx*scale + off, checked for an nb-byte access (skips `* 1` and `+ 0`).
[[nodiscard]] AlVal xa_be_wasm_addrx(auto base, auto idx, auto scale, auto off, auto nb, auto fx, auto mc, auto acc) {
  const auto r0 = xa_be_wasm_op(base, int64_t{126}, nullptr, fx, mc, acc);
  const auto r1 = xa_be_wasm_op(idx, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
  const auto sk = al_if(al_eq(xa_air_v_op_tag(scale), al_sym("imm-i")), [&]() { return xa_air_v_op_arg1(scale); }, [&]() { return int64_t{0}; });
  const auto r2 = [&]() -> AlVal {
    if (sk == int64_t{1}) {
      return r1;
    } else if (sk == int64_t{2}) {
      return al_cons(al_cons(int64_t{134}, xa_obj_wasm_i64_const(int64_t{1}, al_head(r1))), al_tail(r1));
    } else if (sk == int64_t{4}) {
      return al_cons(al_cons(int64_t{134}, xa_obj_wasm_i64_const(int64_t{2}, al_head(r1))), al_tail(r1));
    } else if (sk == int64_t{8}) {
      return al_cons(al_cons(int64_t{134}, xa_obj_wasm_i64_const(int64_t{3}, al_head(r1))), al_tail(r1));
    } else {
      const auto rs = xa_be_wasm_op(scale, int64_t{126}, nullptr, fx, al_tail(r1), al_head(r1));
      return al_cons(al_cons(int64_t{126}, al_head(rs)), al_tail(rs));
    }
  }();
  const auto a2 = al_cons(int64_t{124}, al_head(r2));
  const auto r3 = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) && (xa_air_v_op_arg1(off) == int64_t{0})) {
      return al_cons(a2, al_tail(r2));
    } else {
      const auto ro = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r2), a2);
      return al_cons(al_cons(int64_t{124}, al_head(ro)), al_tail(ro));
    }
  }();
  return al_cons(xa_be_wasm_chk_addr(nb, fx, al_tail(r3), al_head(r3)), al_tail(r3));
}

/// Emit a typed load from the i32 address on the stack, leaving the value in its natural valtype.
[[nodiscard]] AlVal xa_be_wasm_load_ty(auto ty, auto acc) {
  return xa_be_wasm_load_ty_o(ty, int64_t{0}, acc);
}

/// xa-be-wasm-load-ty with static memarg offset mo.
[[nodiscard]] AlVal xa_be_wasm_load_ty_o(auto ty, auto mo, auto acc) {
  if (al_equal(ty, "f64")) {
    return xa_obj_wasm_mem(int64_t{43}, int64_t{3}, mo, acc);
  } else if (al_equal(ty, "f32")) {
    return xa_obj_wasm_mem(int64_t{42}, int64_t{2}, mo, acc);
  } else if (al_equal(ty, "i32")) {
    return xa_obj_wasm_mem(int64_t{52}, int64_t{2}, mo, acc);
  } else if (al_equal(ty, "i16")) {
    return xa_obj_wasm_mem(int64_t{50}, int64_t{1}, mo, acc);
  } else if (al_equal(ty, "i8")) {
    return xa_obj_wasm_mem(int64_t{48}, int64_t{0}, mo, acc);
  } else if (al_equal(ty, "b1")) {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_mem(int64_t{45}, int64_t{0}, mo, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i32_const(int64_t{0}, _x_th_2);
    return xa_obj_wasm_op(int64_t{71}, _x_th_3);
  } else if (al_equal(ty, "vec")) {
    return xa_obj_wasm_uleb(
      mo,
      xa_obj_wasm_uleb(int64_t{4}, xa_obj_wasm_uleb(int64_t{0}, al_cons(int64_t{253}, acc)))
    );
  } else {
    return xa_obj_wasm_mem(int64_t{41}, int64_t{3}, mo, acc);
  }
}

/// Emit a typed store of (i32 address, value) on the stack.
[[nodiscard]] AlVal xa_be_wasm_store_ty(auto ty, auto acc) {
  return xa_be_wasm_store_ty_o(ty, int64_t{0}, acc);
}

/// xa-be-wasm-store-ty with static memarg offset mo.
[[nodiscard]] AlVal xa_be_wasm_store_ty_o(auto ty, auto mo, auto acc) {
  if (al_equal(ty, "f64")) {
    return xa_obj_wasm_mem(int64_t{57}, int64_t{3}, mo, acc);
  } else if (al_equal(ty, "f32")) {
    return xa_obj_wasm_mem(int64_t{56}, int64_t{2}, mo, acc);
  } else if (al_equal(ty, "i32")) {
    return xa_obj_wasm_mem(int64_t{62}, int64_t{2}, mo, acc);
  } else if (al_equal(ty, "i16")) {
    return xa_obj_wasm_mem(int64_t{61}, int64_t{1}, mo, acc);
  } else if (al_equal(ty, "i8")) {
    return xa_obj_wasm_mem(int64_t{60}, int64_t{0}, mo, acc);
  } else if (al_equal(ty, "b1")) {
    return xa_obj_wasm_mem(int64_t{58}, int64_t{0}, mo, acc);
  } else if (al_equal(ty, "vec")) {
    return xa_obj_wasm_uleb(
      mo,
      xa_obj_wasm_uleb(int64_t{4}, xa_obj_wasm_uleb(int64_t{11}, al_cons(int64_t{253}, acc)))
    );
  } else {
    return xa_obj_wasm_mem(int64_t{55}, int64_t{3}, mo, acc);
  }
}

/// Valtype produced by xa-be-wasm-load-ty for an AIR memory type.
[[nodiscard]] AlVal xa_be_wasm_mem_vt(auto ty) {
  if (al_equal(ty, "f64")) {
    return int64_t{124};
  } else if (al_equal(ty, "f32")) {
    return int64_t{125};
  } else if (al_equal(ty, "b1")) {
    return int64_t{127};
  } else if (al_equal(ty, "vec")) {
    return int64_t{123};
  } else {
    return int64_t{126};
  }
}

/// Extract the AIR type name of an (imm-type T) first operand, or nil.
[[nodiscard]] AlVal xa_be_wasm_imm_type(auto args) {
  if (al_is_pair(args) && al_eq(xa_air_v_op_tag(al_head(args)), al_sym("imm-type"))) {
    return xa_be_wasm_tyname(xa_air_v_op_arg1(al_head(args)));
  } else {
    return nullptr;
  }
}

/// Look up a callable function's record (idx param-air-types ret-air-types var-results-p) by AIR name.
[[nodiscard]] AlVal xa_be_wasm_fn_info(auto name, auto mc) {
  return al_get(al_get(mc, "fns"), name);
}

/// Allocate (or reuse) the table slot of the closure thunk for function `name`, returning (slot . mc).
[[nodiscard]] AlVal xa_be_wasm_thunk_slot(auto name, auto mc) {
  const auto hit = al_get(al_get(mc, "thunks"), name);
  if (!al_is_null(hit)) {
    return al_cons(hit, mc);
  } else if (al_is_null(xa_be_wasm_fn_info(name, mc))) {
    throw std::runtime_error(al_str(al_cat("xa-be-wasm: address of unknown function ", al_str(name))));
  } else {
    const auto k = al_fx_add(al_get(mc, "nthunk"), int64_t{1});
    return al_cons(k, [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = mc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_mput("nthunk", k, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_mput("thunks", al_put(al_get(mc, "thunks"), name, k), _x_th_2);
      return xa_be_wasm_mput("thunk-ord", al_cons(name, al_get(mc, "thunk-ord")), _x_th_3);
    }());
  }
}

/// Resolve a code label (xfn_N / runtime routine label) to its AIR function name, or nil for data labels.
[[nodiscard]] AlVal xa_be_wasm_code_lbl_name(auto lbl, auto mc) {
  const auto nm = al_get(al_get(mc, "lbl2name"), lbl);
  if (!al_is_null(nm)) {
    return nm;
  } else if (!(al_is_null(xa_be_wasm_fn_info(lbl, mc)))) {
    return lbl;
  } else {
    return nullptr;
  }
}

/// Spill the given val names to their shadow slots (skipping slot-resident vals, already written on definition).
[[nodiscard]] AlVal xa_be_wasm_spill(auto names, auto fx, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto nm = al_head(names);
    const auto srm = al_get(fx, "slot-res");
    if ((!al_is_null(srm)) && (!(al_is_null(al_get(srm, nm))))) {
      return xa_be_wasm_spill(al_tail(names), fx, acc);
    } else {
      const auto k = al_get(al_get(fx, "slots"), nm);
      const auto wm = al_get(fx, "wslot-m");
      const auto wf = al_if(al_is_null(wm), [&]() { return nullptr; }, [&]() { return al_get(wm, k); });
      return xa_be_wasm_spill(
        al_tail(names),
        fx,
        [&]() -> AlVal {
          if (!al_is_null(wf)) {
            return xa_obj_wasm_call(wf, xa_obj_wasm_local_get(xa_be_wasm_loc(nm, fx), acc));
          } else {
            [[maybe_unused]] const auto _x_th_1 = acc;
            [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_get(al_get(fx, "tsb"), _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_local_get(xa_be_wasm_loc(nm, fx), _x_th_2);
            return xa_obj_wasm_mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, k), _x_th_3);
          }
        }()
      );
    }
  }
}

/// Reload the given val names from their shadow slots (skipping slot-resident vals, always read directly from their slot).
[[nodiscard]] AlVal xa_be_wasm_reload(auto names, auto fx, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    const auto nm = al_head(names);
    const auto srm = al_get(fx, "slot-res");
    if ((!al_is_null(srm)) && (!(al_is_null(al_get(srm, nm))))) {
      return xa_be_wasm_reload(al_tail(names), fx, acc);
    } else {
      const auto k = al_get(al_get(fx, "slots"), nm);
      const auto rm = al_get(fx, "rslot-m");
      const auto rf = al_if(al_is_null(rm), [&]() { return nullptr; }, [&]() { return al_get(rm, k); });
      return xa_be_wasm_reload(
        al_tail(names),
        fx,
        [&]() -> AlVal {
          if (!al_is_null(rf)) {
            return xa_obj_wasm_local_set(xa_be_wasm_loc(nm, fx), xa_obj_wasm_call(rf, acc));
          } else {
            [[maybe_unused]] const auto _x_th_1 = acc;
            [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_get(al_get(fx, "tsb"), _x_th_1);
            [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_mem(int64_t{41}, int64_t{3}, al_fx_mul(int64_t{8}, k), _x_th_2);
            return xa_obj_wasm_local_set(xa_be_wasm_loc(nm, fx), _x_th_3);
          }
        }()
      );
    }
  }
}

/// Reload non-skipped, non-slot-resident val names live across safepoint `(bi, ii)` from their shadow slots.
[[nodiscard]] AlVal xa_be_wasm_reload_at(auto bi, auto ii, auto names, auto fx, auto acc) {
  const auto rs = al_get(fx, "rskip");
  const auto sk = al_if(al_is_null(rs), [&]() { return nullptr; }, [&]() { return al_get(rs, al_fx_add(al_fx_mul(bi, int64_t{100000}), ii)); });
  return xa_be_wasm_reload(
    al_if(al_is_null(sk), [&]() { return names; }, [&]() { return xa_be_wasm_ssync_drop(names, sk, nullptr); }),
    fx,
    acc
  );
}

/// True when at least one name in `names` is NOT slot-resident (needs local spill/reload around a safepoint).
[[nodiscard]] AlVal xa_be_wasm_any_local_val_p(auto names, auto fx) {
  const auto srm = al_get(fx, "slot-res");
  return xa_be_wasm_any_local_val_loop(names, srm);
}

/// Tail-recursive check of xa-be-wasm-any-local-val-p.
[[nodiscard]] AlVal xa_be_wasm_any_local_val_loop(auto names, auto srm) {
  if (al_is_null(names)) {
    return nullptr;
  } else if (al_is_null(srm) || al_is_null(al_get(srm, al_head(names)))) {
    return true;
  } else {
    return xa_be_wasm_any_local_val_loop(al_tail(names), srm);
  }
}

/// Val names live across the safepoint at (bi, ii).
[[nodiscard]] AlVal xa_be_wasm_across(auto bi, auto ii, auto fx) {
  return al_get(al_get(fx, "across"), al_fx_add(al_fx_mul(bi, int64_t{100000}), ii));
}

/// The names of xs to spill at safepoint (bi, ii): those whose slot does not already hold their current local value
/// on every path there (xa-be-wasm-ssync-skip), in order.
[[nodiscard]] AlVal xa_be_wasm_unsynced(auto bi, auto ii, auto xs, auto fx) {
  const auto sk = al_get(al_get(fx, "ssync"), al_fx_add(al_fx_mul(bi, int64_t{100000}), ii));
  if (al_is_null(sk)) {
    return xs;
  } else {
    return xa_be_wasm_ssync_drop(xs, sk, nullptr);
  }
}

/// Names of xs that set map sk does not hold, in order.
[[nodiscard]] AlVal xa_be_wasm_ssync_drop(auto xs, auto sk, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_get(sk, al_head(xs)))) {
    return xa_be_wasm_ssync_drop(al_tail(xs), sk, al_cons(al_head(xs), acc));
  } else {
    return xa_be_wasm_ssync_drop(al_tail(xs), sk, acc);
  }
}

/// Store each operand (as an i64 word) into consecutive stage slots starting at frame slot K.
[[nodiscard]] AlVal xa_be_wasm_stage(auto args, auto j, auto fx, auto mc, auto acc) {
  if (al_is_null(args)) {
    return al_cons(acc, mc);
  } else {
    const auto a0 = xa_obj_wasm_local_get(al_get(fx, "tsb"), acc);
    const auto r = xa_be_wasm_op(al_head(args), int64_t{126}, nullptr, fx, mc, a0);
    const auto a1 = xa_obj_wasm_mem(
      int64_t{55},
      int64_t{3},
      al_fx_mul(int64_t{8}, al_fx_add(al_get(fx, "K"), j)),
      al_head(r)
    );
    return xa_be_wasm_stage(al_tail(args), al_fx_add(j, int64_t{1}), fx, al_tail(r), a1);
  }
}

/// Push the i32 argv pointer of the stage area.
[[nodiscard]] AlVal xa_be_wasm_argv32(auto fx, auto acc) {
  [[maybe_unused]] const auto _x_th_1 = acc;
  [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_get(al_get(fx, "tsb"), _x_th_1);
  [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i32_const(al_fx_mul(int64_t{8}, al_get(fx, "K")), _x_th_2);
  return xa_obj_wasm_op(int64_t{106}, _x_th_3);
}

/// Clear expired stage roots after their consumer returns, without disturbing the primary result.
[[nodiscard]] AlVal xa_be_wasm_clear_stage(auto n, auto fx, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_argv32(fx, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i32_const(int64_t{0}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_i32_const(al_fx_mul(n, int64_t{8}), _x_th_3);
    return xa_obj_wasm_memory_fill(_x_th_4);
  }
}

/// Store received results: primary (valtype pvt, or none) into dst 0, extras from $mv globals.
[[nodiscard]] AlVal xa_be_wasm_recv(auto dsts, auto pvt, auto fixed_n, auto fx, auto acc) {
  if (al_is_null(dsts)) {
    if (al_is_null(pvt)) {
      return acc;
    } else {
      return xa_obj_wasm_drop(acc);
    }
  } else {
    const auto a0 = [&]() -> AlVal {
      if (al_is_null(pvt)) {
        return xa_be_wasm_set(
          xa_air_v_dst_name(al_head(dsts)),
          int64_t{126},
          fx,
          xa_obj_wasm_i64_const(int64_t{7}, acc)
        );
      } else {
        return xa_be_wasm_set(xa_air_v_dst_name(al_head(dsts)), pvt, fx, acc);
      }
    }();
    return xa_be_wasm_recv_extra(al_tail(dsts), int64_t{1}, fixed_n, fx, a0);
  }
}

/// Receive extra results k.. from $mv_k (guarded by $mvn unless the callee has a fixed result count > k).
[[nodiscard]] AlVal xa_be_wasm_recv_extra(auto dsts, auto k, auto fixed_n, auto fx, auto acc) {
  if (al_is_null(dsts) || (k > int64_t{7})) {
    return acc;
  } else {
    const auto nm = xa_air_v_dst_name(al_head(dsts));
    const auto a1 = [&]() -> AlVal {
      if ((!al_is_null(fixed_n)) && (fixed_n > k)) {
        return xa_obj_wasm_global_get(xa_be_wasm_g_mv(k), acc);
      } else {
        [[maybe_unused]] const auto _x_th_1 = acc;
        [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_global_get(xa_be_wasm_g_mvn(), _x_th_1);
        [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i32_const(k, _x_th_2);
        [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{74}, _x_th_3);
        [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_if(int64_t{126}, _x_th_4);
        [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_global_get(xa_be_wasm_g_mv(k), _x_th_5);
        [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_else(_x_th_6);
        [[maybe_unused]] const auto _x_th_8 = xa_obj_wasm_i64_const(int64_t{7}, _x_th_7);
        return xa_obj_wasm_end(_x_th_8);
      }
    }();
    return xa_be_wasm_recv_extra(
      al_tail(dsts),
      al_fx_add(k, int64_t{1}),
      fixed_n,
      fx,
      xa_be_wasm_set(nm, int64_t{126}, fx, a1)
    );
  }
}

/// Require explicit, fixed-arity returns; tail forwarding still uses the legacy result ABI.
[[nodiscard]] AlVal xa_be_wasm_native_rets_p(auto blks, auto i, auto n) {
  if (i >= xa_air_v_nblks(blks)) {
    return true;
  } else {
    const auto tm = xa_air_blk_term(xa_air_v_blk_at(blks, i));
    const auto op = al_str(xa_air_term_op(tm));
    return al_and(
      [&]() -> AlVal {
        if (al_equal(op, "ret")) {
          return (n == xa_list_len(xa_air_term_args(tm)));
        } else {
          return (al_equal(op, "br") ||
            al_equal(op, "jump") ||
            al_equal(op, "switch") ||
            al_equal(op, "trap") ||
            al_equal(op, "unreachable"));
        }
      }(),
      [&]() -> AlVal {
        return xa_be_wasm_native_rets_p(blks, al_fx_add(i, int64_t{1}), n);
      }
    );
  }
}

/// Plan stack pops in reverse order; also collect destinations that need nil padding.
[[nodiscard]] AlVal xa_be_wasm_native_pops(auto vts, auto ds, auto acc) {
  if (al_is_null(vts)) {
    return al_cons(acc, ds);
  } else {
    return xa_be_wasm_native_pops(
      al_tail(vts),
      al_if(al_is_null(ds), [&]() { return nullptr; }, [&]() { return al_tail(ds); }),
      al_cons(al_list(
        al_head(vts),
        al_if(al_is_null(ds), [&]() { return nullptr; }, [&]() { return xa_air_v_dst_name(al_head(ds)); })
      ), acc)
    );
  }
}

/// Consume native results before any safepoint, rooting tagged results exactly as for single-result calls.
[[nodiscard]] AlVal xa_be_wasm_native_recv(auto pops, auto fx, auto acc) {
  if (al_is_null(pops)) {
    return acc;
  } else {
    const auto p = al_head(pops);
    return xa_be_wasm_native_recv(
      al_tail(pops),
      fx,
      al_if(al_is_null(al_nth(int64_t{1}, p)), [&]() { return xa_obj_wasm_drop(acc); }, [&]() { return xa_be_wasm_set(al_nth(int64_t{1}, p), al_head(p), fx, acc); })
    );
  }
}

/// Pad missing fixed results without reading or mutating the legacy multiple-value state.
[[nodiscard]] AlVal xa_be_wasm_native_pad(auto ds, auto k, auto fx, auto acc) {
  if (al_is_null(ds) || (k > int64_t{7})) {
    return acc;
  } else {
    return xa_be_wasm_native_pad(
      al_tail(ds),
      al_fx_add(k, int64_t{1}),
      fx,
      xa_be_wasm_set(
        xa_air_v_dst_name(al_head(ds)),
        int64_t{126},
        fx,
        xa_obj_wasm_i64_const(int64_t{7}, acc)
      )
    );
  }
}

/// Stash typed extra results into the legacy globals, leaving the primary result on the stack.
[[nodiscard]] AlVal xa_be_wasm_native_to_mv(auto vts, auto k, auto acc) {
  if (k <= int64_t{0}) {
    return acc;
  } else {
    return xa_be_wasm_native_to_mv(
      al_tail(vts),
      al_fx_sub(k, int64_t{1}),
      xa_obj_wasm_global_set(
        xa_be_wasm_g_mv(k),
        xa_be_wasm_conv(al_head(vts), int64_t{126}, acc)
      )
    );
  }
}

/// Bridge native results at legacy tail calls, closure thunks, and generated entry points.
[[nodiscard]] AlVal xa_be_wasm_call_legacy(auto info, auto acc) {
  if (!(al_truthy(al_nth(int64_t{4}, info)))) {
    return acc;
  } else {
    const auto vts = xa_be_wasm_info_rvts(info);
    const auto n = xa_list_len(vts);
    [[maybe_unused]] const auto _x_th_1 = acc;
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_native_to_mv(al_reverse(vts), al_fx_sub(n, int64_t{1}), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i32_const(n, _x_th_2);
    return xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), _x_th_3);
  }
}

/// Actual Wasm result vector of a callable, including all fixed native results when enabled.
[[nodiscard]] AlVal xa_be_wasm_info_rvts(auto info) {
  if (al_truthy(al_nth(int64_t{4}, info))) {
    return xa_be_wasm_tys_to_vts(al_nth(int64_t{2}, info), nullptr);
  } else {
    return xa_be_wasm_res_vts(al_nth(int64_t{2}, info));
  }
}

/// Wasm param valtypes of a callable record.
[[nodiscard]] AlVal xa_be_wasm_info_pvts(auto info) {
  return xa_be_wasm_tys_to_vts(al_nth(int64_t{1}, info), nullptr);
}

/// Map a list of AIR types to valtypes.
[[nodiscard]] AlVal xa_be_wasm_tys_to_vts(auto tys, auto acc) {
  if (al_is_null(tys)) {
    return al_reverse(acc);
  } else {
    return xa_be_wasm_tys_to_vts(al_tail(tys), al_cons(xa_be_wasm_vt(al_head(tys)), acc));
  }
}

/// Wasm primary result valtype of a callable record (nil when void).
[[nodiscard]] AlVal xa_be_wasm_info_rvt(auto info) {
  const auto rs = al_nth(int64_t{2}, info);
  if (al_is_null(rs)) {
    return nullptr;
  } else {
    return xa_be_wasm_vt(al_head(rs));
  }
}

/// Fixed result count of a callable record (nil when var-results).
[[nodiscard]] AlVal xa_be_wasm_info_nres(auto info) {
  if (al_truthy(al_nth(int64_t{3}, info))) {
    return nullptr;
  } else {
    return xa_list_len(al_nth(int64_t{2}, info));
  }
}

/// Is runtime routine `nm` called with the variadic (argc, argv) ABI?
[[nodiscard]] AlVal xa_be_wasm_variadic_p(auto nm, auto mc) {
  const auto info = xa_be_wasm_fn_info(nm, mc);
  return al_and(
    (!al_is_null(info)),
    [&]() -> AlVal {
      return al_and(
        xa_be_a64_rt_variadic_p(nm),
        [&]() -> AlVal {
          return (xa_list_len(al_nth(int64_t{1}, info)) == int64_t{2});
        }
      );
    }
  );
}

/// Emit a non-tail call to callable `nm` with operands `cargs` (variadic runtime ABI staged in frame slots).
/// Leaves the primary result on the stack; returns (acc mc pvt info).
[[nodiscard]] AlVal xa_be_wasm_emit_call_core(auto nm, auto cargs, auto fx, auto mc, auto acc) {
  const auto info = xa_be_wasm_fn_info(nm, mc);
  if (al_is_null(info)) {
    throw std::runtime_error(al_str(al_cat("unsupported on wasm32: call to unknown function ", al_str(nm))));
  } else if (al_truthy(xa_be_wasm_variadic_p(nm, mc))) {
    const auto r = xa_be_wasm_stage(cargs, int64_t{0}, fx, mc, acc);
    const auto a1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r);
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const(xa_list_len(cargs), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_argv32(fx, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_op(int64_t{173}, _x_th_3);
      return xa_obj_wasm_call(al_nth(int64_t{0}, info), _x_th_4);
    }();
    return al_list(
      xa_be_wasm_clear_stage(xa_list_len(cargs), fx, a1),
      al_tail(r),
      xa_be_wasm_info_rvt(info),
      info
    );
  } else {
    const auto pv = xa_be_wasm_info_pvts(info);
    (void)([&]() -> AlVal {
      if (!(xa_list_len(pv) == xa_list_len(cargs))) {
        throw std::runtime_error(al_str(al_cat("xa-be-wasm: arity mismatch calling ", al_cat(al_str(nm), al_cat(" from ", al_str(al_get(fx, "name")))))));
      } else {
        return true;
      }
    }());
    const auto r = xa_be_wasm_ops(cargs, pv, fx, mc, acc);
    return al_list(
      xa_obj_wasm_call(al_nth(int64_t{0}, info), al_head(r)),
      al_tail(r),
      xa_be_wasm_info_rvt(info),
      info
    );
  }
}

/// Lower call / call.u / call.rt: inline hot writable/nursery probes when eligible, else spill, call, receive, reload.
[[nodiscard]] AlVal xa_be_wasm_emit_call(auto ins, auto bi, auto ii, auto fx, auto mc, auto acc) {
  const auto inl = xa_be_wasm_emit_call_inline(ins, bi, fx, mc, acc);
  if (!al_is_null(inl)) {
    return inl;
  } else {
    const auto args = xa_air_inst_args(ins);
    const auto nm = xa_air_v_callee_name(args);
    const auto sp = xa_be_wasm_safepoint_p(ins, al_get(mc, "nogc"));
    const auto xs = al_if(al_truthy(sp), [&]() { return xa_be_wasm_across(bi, ii, fx); }, [&]() { return nullptr; });
    const auto a0 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc);
    const auto ds = xa_air_inst_dsts(ins);
    const auto info0 = xa_be_wasm_fn_info(nm, mc);
    const auto dsk = [&]() -> AlVal {
      if ((!al_is_null(info0)) &&
        (!(al_truthy(al_nth(int64_t{4}, info0)))) &&
        (!al_is_null(xa_be_wasm_info_rvt(info0))) &&
        al_is_pair(ds) &&
        al_is_null(al_tail(ds))) {
        return xa_be_wasm_slot_of(xa_air_v_dst_name(al_head(ds)), fx);
      } else {
        return nullptr;
      }
    }();
    const auto cr = xa_be_wasm_emit_call_core(nm, al_tail(args), fx, mc, xa_be_wasm_slot_pre(dsk, fx, a0));
    const auto info = al_nth(int64_t{3}, cr);
    const auto a1 = [&]() -> AlVal {
      if (!al_is_null(dsk)) {
        return xa_be_wasm_set_pre(
          xa_air_v_dst_name(al_head(ds)),
          dsk,
          al_nth(int64_t{2}, cr),
          fx,
          al_nth(int64_t{0}, cr)
        );
      } else if (al_truthy(al_nth(int64_t{4}, info))) {
        const auto p = xa_be_wasm_native_pops(xa_be_wasm_info_rvts(info), ds, nullptr);
        return xa_be_wasm_native_pad(
          al_tail(p),
          xa_be_wasm_info_nres(info),
          fx,
          xa_be_wasm_native_recv(al_head(p), fx, al_nth(int64_t{0}, cr))
        );
      } else {
        return xa_be_wasm_recv(ds, al_nth(int64_t{2}, cr), nullptr, fx, al_nth(int64_t{0}, cr));
      }
    }();
    return al_cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a1), al_nth(int64_t{1}, cr));
  }
}

/// Push the closure-call operands (env, argv, argc, table index) for closure operand `clo` with staged args.
[[nodiscard]] AlVal xa_be_wasm_clo_callee(auto clo, auto argc, auto tail_p, auto fx, auto mc, auto acc) {
  const auto r = xa_be_wasm_op(clo, int64_t{126}, nullptr, fx, mc, acc);
  const auto ta = al_get(fx, "ta");
  const auto a1 = xa_be_wasm_asm(
    al_head(r),
    ltee(ta),
    i64(int64_t{7}),
    op(int64_t{131}),
    i64(int64_t{4}),
    op(int64_t{82}),
    if_(int64_t{64}),
    call(al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_err_notfn", mc))),
    unreach(),
    end(),
    lget(ta),
    xa_be_wasm_clo_argv(tail_p, fx),
    i32(argc),
    xa_be_wasm_load_clo_index(ta, fx, mc)
  );
  return al_cons(a1, al_tail(r));
}

/// Tail calls use a dedicated handoff buffer; ordinary calls retain their counted shadow frame.
[[nodiscard]] AlVal xa_be_wasm_clo_argv(auto tail_p, auto fx, auto acc) {
  if (al_truthy(tail_p)) {
    return xa_be_wasm_addr32("rt_wasm_tail_argv", int64_t{0}, acc);
  } else {
    return xa_be_wasm_argv32(fx, acc);
  }
}

/// Lower call.clo / h.mv.call through the uniform closure signature.
[[nodiscard]] AlVal xa_be_wasm_emit_call_clo(auto ins, auto bi, auto ii, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto cargs = al_tail(args);
  const auto ds = xa_air_inst_dsts(ins);
  const auto dsk = al_if((al_is_pair(ds) && al_is_null(al_tail(ds))), [&]() { return xa_be_wasm_slot_of(xa_air_v_dst_name(al_head(ds)), fx); }, [&]() { return nullptr; });
  const auto xs = xa_be_wasm_across(bi, ii, fx);
  const auto a0 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc);
  const auto r1 = xa_be_wasm_stage(cargs, int64_t{0}, fx, mc, a0);
  const auto r2 = xa_be_wasm_clo_callee(
    al_head(args),
    xa_list_len(cargs),
    nullptr,
    fx,
    al_tail(r1),
    xa_be_wasm_slot_pre(dsk, fx, al_head(r1))
  );
  const auto a3 = xa_be_wasm_clear_stage(
    xa_list_len(cargs),
    fx,
    xa_obj_wasm_call_indirect(xa_be_wasm_clo_type(), al_head(r2))
  );
  const auto a4 = al_if((!al_is_null(dsk)), [&]() { return xa_be_wasm_set_pre(xa_air_v_dst_name(al_head(ds)), dsk, int64_t{126}, fx, a3); }, [&]() { return xa_be_wasm_recv(ds, int64_t{126}, nullptr, fx, a3); });
  return al_cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a4), al_tail(r2));
}

/// Lower l.alloc: outlined bump fast path via `__wasm_alloc_hdr` (empty live-set) or `__wasm_try_alloc`, storing hdr.
/// Writes directly to `dn`'s i64 local when non-slot-resident to avoid redundant `tb -> dn` copies.
[[nodiscard]] AlVal xa_be_wasm_emit_alloc(auto ins, auto bi, auto ii, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto op_n = al_nth(int64_t{0}, args);
  const auto op_h = al_nth(int64_t{1}, args);
  const auto dn = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
  const auto xs = xa_be_wasm_across(bi, ii, fx);
  const auto ta = al_get(fx, "ta");
  const auto tb = al_get(fx, "tb");
  const auto sk = xa_be_wasm_slot_of(dn, fx);
  const auto direct_p = (al_is_null(sk) && (xa_be_wasm_lvt(dn, fx) == int64_t{126}));
  const auto dl = al_if(al_truthy(direct_p), [&]() { return al_get(al_get(fx, "loc"), dn); }, [&]() { return tb; });
  const auto imm_p = xa_be_wasm_alloc_imm_p(op_n);
  const auto try_info = xa_be_wasm_fn_info("__wasm_try_alloc", mc);
  const auto hdr_info = xa_be_wasm_fn_info("__wasm_alloc_hdr", mc);
  const auto slow_idx = al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_alloc_slow", mc));
  if (al_truthy(imm_p) &&
    al_eq(xa_air_v_op_tag(op_h), al_sym("imm-i")) &&
    (!(al_truthy(xa_be_wasm_any_local_val_p(xs, fx)))) &&
    (!al_is_null(hdr_info))) {
    const auto sz = xa_be_wasm_align(xa_air_v_op_arg1(op_n), int64_t{8});
    const auto r1 = xa_be_wasm_op(
      op_h,
      int64_t{126},
      nullptr,
      fx,
      mc,
      xa_obj_wasm_i64_const(sz, xa_be_wasm_slot_pre(sk, fx, acc))
    );
    return al_cons(xa_be_wasm_set_pre(
      dn,
      sk,
      int64_t{126},
      fx,
      xa_obj_wasm_call(al_nth(int64_t{0}, hdr_info), al_head(r1))
    ), al_tail(r1));
  } else {
    const auto r0 = [&]() -> AlVal {
      if (al_truthy(imm_p)) {
        const auto sz = xa_be_wasm_align(xa_air_v_op_arg1(op_n), int64_t{8});
        if (!al_is_null(try_info)) {
          return al_cons(xa_be_wasm_asm(
            acc,
            i64(sz),
            call(al_nth(int64_t{0}, try_info)),
            ltee(dl),
            op(int64_t{80}),
            if_(int64_t{64}),
            xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx),
            i64(sz),
            call(slow_idx),
            lset(dl),
            xa_be_wasm_reload_at(bi, ii, xs, fx),
            end(),
            lget(dl),
            op(int64_t{167})
          ), mc);
        } else {
          return al_cons(xa_be_wasm_asm(
            acc,
            gget(xa_be_wasm_g_hp()),
            i64(sz),
            op(int64_t{124}),
            ltee(ta),
            gget(xa_be_wasm_g_hl()),
            op(int64_t{88}),
            gget(xa_be_wasm_g_gc_stress()),
            op(int64_t{69}),
            op(int64_t{113}),
            if_(int64_t{126}),
            gget(xa_be_wasm_g_hp()),
            lget(ta),
            gset(xa_be_wasm_g_hp()),
            else_(),
            xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx),
            i64(sz),
            call(slow_idx),
            xa_be_wasm_reload_at(bi, ii, xs, fx),
            end(),
            ltee(dl),
            op(int64_t{167})
          ), mc);
        }
      } else {
        const auto a1 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc);
        const auto r = xa_be_wasm_op(op_n, int64_t{126}, nullptr, fx, mc, a1);
        return al_cons(xa_be_wasm_asm(
          xa_be_wasm_reload_at(
            bi,
            ii,
            xs,
            fx,
            xa_obj_wasm_call(al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_alloc", mc)), al_head(r))
          ),
          ltee(dl),
          op(int64_t{167})
        ), al_tail(r));
      }
    }();
    const auto r3 = xa_be_wasm_op(op_h, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
    const auto a4 = xa_obj_wasm_mem(int64_t{55}, int64_t{3}, int64_t{0}, al_head(r3));
    return al_cons(al_if(al_truthy(direct_p), [&]() { return a4; }, [&]() { return xa_be_wasm_set_from_local(dn, dl, fx, a4); }), al_tail(r3));
  }
}

/// Lower l.alloc.fill N HDR v: allocate through rt_alloc, store the header, then fill and barrier via rt_wasm_alloc_fill.
[[nodiscard]] AlVal xa_be_wasm_emit_alloc_fill(auto ins, auto bi, auto ii, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto op_n = al_nth(int64_t{0}, args);
  const auto op_h = al_nth(int64_t{1}, args);
  const auto op_v = al_nth(int64_t{2}, args);
  const auto xs = xa_be_wasm_across(bi, ii, fx);
  const auto tb = al_get(fx, "tb");
  const auto vfill = al_and(
    al_eq(xa_air_v_op_tag(op_v), al_sym("var")),
    [&]() -> AlVal {
      return xa_be_wasm_val_p(xa_air_v_op_arg1(op_v), al_get(fx, "lvtbl"));
    }
  );
  const auto wbs = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(op_h), al_sym("imm-i")) &&
      (al_mod(xa_air_v_op_arg1(op_h), int64_t{256}) == int64_t{104})) {
      return int64_t{16};
    } else {
      return int64_t{8};
    }
  }();
  const auto a1 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc);
  const auto r1 = xa_be_wasm_op(op_n, int64_t{126}, nullptr, fx, mc, a1);
  const auto a2 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_head(r1);
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_call(al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_alloc", mc)), _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_reload_at(bi, ii, xs, fx, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_local_tee(tb, _x_th_3);
    return xa_obj_wasm_op(int64_t{167}, _x_th_4);
  }();
  const auto r2 = xa_be_wasm_op(op_h, int64_t{126}, nullptr, fx, al_tail(r1), a2);
  const auto a3 = xa_obj_wasm_local_get(
    tb,
    xa_obj_wasm_mem(int64_t{55}, int64_t{3}, int64_t{0}, al_head(r2))
  );
  const auto r3 = xa_be_wasm_op(op_n, int64_t{126}, nullptr, fx, al_tail(r2), a3);
  const auto r4 = xa_be_wasm_op(op_v, int64_t{126}, vfill, fx, al_tail(r3), al_head(r3));
  const auto a5 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = al_head(r4);
    [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_i64_const(wbs, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const((al_truthy(vfill) ? int64_t{1} : int64_t{0}), _x_th_2);
    return xa_obj_wasm_call(
      al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_wasm_alloc_fill", al_tail(r4))),
      _x_th_3
    );
  }();
  return al_cons(xa_be_wasm_set_from_local(xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins))), tb, fx, a5), al_tail(r4));
}

/// Lower h.clo.new: static closure for capture-free functions, else rt_alloc_clo + capture stores with barriers.
[[nodiscard]] AlVal xa_be_wasm_emit_clo_new(auto ins, auto bi, auto ii, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto fname = xa_air_v_callee_name(args);
  const auto envs = al_tail(args);
  const auto dname = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
  if (al_is_null(envs)) {
    const auto clbl = xa_be_a64_clo_lbl(fname, al_get(fx, "flm"));
    if (al_is_null(clbl)) {
      throw std::runtime_error(al_str(al_cat("unsupported on wasm32: unknown builtin closure ", al_str(fname))));
    } else {
      const auto sk = xa_be_wasm_slot_of(dname, fx);
      return al_cons(xa_be_wasm_set_pre(
        dname,
        sk,
        int64_t{126},
        fx,
        xa_be_wasm_addr64(clbl, int64_t{4}, xa_be_wasm_slot_pre(sk, fx, acc))
      ), mc);
    }
  } else {
    const auto nenv = xa_list_len(envs);
    const auto h = al_get(al_get(fx, "flm"), fname);
    const auto arity = al_if(al_is_null(h), [&]() { return int64_t{0}; }, [&]() { return al_nth(int64_t{2}, h); });
    const auto tnm = al_if(((!(al_is_null(xa_be_wasm_fn_info(fname, mc)))) || al_is_null(h)), [&]() { return fname; }, [&]() { return xa_be_wasm_code_lbl_name(al_nth(int64_t{0}, h), mc); });
    const auto tfnm = al_if(al_is_null(tnm), [&]() { return fname; }, [&]() { return tnm; });
    const auto xs = xa_be_wasm_across(bi, ii, fx);
    const auto tb = al_get(fx, "tb");
    const auto a1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = al_cons(al_list(al_sym("tslot"), tfnm), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_i64_const(arity, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_i64_const(nenv, _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_obj_wasm_i64_const(int64_t{7}, _x_th_5);
      [[maybe_unused]] const auto _x_th_7 = xa_obj_wasm_call(al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_alloc_clo", mc)), _x_th_6);
      [[maybe_unused]] const auto _x_th_8 = xa_be_wasm_reload_at(bi, ii, xs, fx, _x_th_7);
      return xa_obj_wasm_local_set(tb, _x_th_8);
    }();
    const auto r = xa_be_wasm_clo_fill(envs, int64_t{0}, fx, mc, a1);
    return al_cons(xa_be_wasm_set_from_local(dname, tb, fx, al_head(r)), al_tail(r));
  }
}

/// Store closure captures at tagged offset 36+8i through `rt_rem_slot` (which stores and records 2-gen/arena barriers).
[[nodiscard]] AlVal xa_be_wasm_clo_fill(auto envs, auto i, auto fx, auto mc, auto acc) {
  if (al_is_null(envs)) {
    return al_cons(acc, mc);
  } else {
    const auto tb = al_get(fx, "tb");
    const auto off = al_fx_add(int64_t{36}, al_fx_mul(int64_t{8}, i));
    const auto a0 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = acc;
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_get(tb, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const(off, _x_th_2);
      return xa_obj_wasm_op(int64_t{124}, _x_th_3);
    }();
    const auto r = xa_be_wasm_op(al_head(envs), int64_t{126}, nullptr, fx, mc, a0);
    const auto a2 = xa_obj_wasm_call(al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_rem_slot", mc)), al_head(r));
    return xa_be_wasm_clo_fill(al_tail(envs), al_fx_add(i, int64_t{1}), fx, al_tail(r), a2);
  }
}

/// Push both operands of a binary op converted to valtype vt.
[[nodiscard]] AlVal xa_be_wasm_op2(auto args, auto vt, auto fx, auto mc, auto acc) {
  const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, args), vt, nullptr, fx, mc, acc);
  return xa_be_wasm_op(al_nth(int64_t{1}, args), vt, nullptr, fx, al_tail(r0), al_head(r0));
}

/// Lower a two-operand integer ALU op (delegates to `xa-be-wasm-push-alu` for `& 0xffffffff` and `+/- 0` peepholes).
[[nodiscard]] AlVal xa_be_wasm_alu(auto ins, auto op64, auto op32, auto fx, auto mc, auto acc) {
  const auto dn = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
  const auto sk = xa_be_wasm_slot_of(dn, fx);
  const auto r = xa_be_wasm_push_alu(ins, op64, op32, fx, mc, xa_be_wasm_slot_pre(sk, fx, acc));
  return al_cons(xa_be_wasm_set_pre(dn, sk, al_nth(int64_t{2}, r), fx, al_nth(int64_t{0}, r)), al_nth(int64_t{1}, r));
}

/// Operand valtype used for an integer compare (i32 when an operand is a b1 value).
[[nodiscard]] AlVal xa_be_wasm_cmp_vt(auto args, auto fx) {
  const auto a = al_nth(int64_t{0}, args);
  const auto b = al_nth(int64_t{1}, args);
  if ((al_eq(xa_air_v_op_tag(a), al_sym("var")) &&
      (xa_be_wasm_lvt(xa_air_v_op_arg1(a), fx) == int64_t{127})) ||
    (al_eq(xa_air_v_op_tag(b), al_sym("var")) &&
      (xa_be_wasm_lvt(xa_air_v_op_arg1(b), fx) == int64_t{127}))) {
    return int64_t{127};
  } else {
    return int64_t{126};
  }
}

/// Lower an integer compare producing b1 (uses `xa-be-wasm-push-cmp` for 1-byte `i64.eqz`/`i32.eqz`).
[[nodiscard]] AlVal xa_be_wasm_cmp(auto ins, [[maybe_unused]] auto op64, [[maybe_unused]] auto op32, auto fx, auto mc, auto acc) {
  const auto r = xa_be_wasm_push_cmp(
    al_str(xa_air_inst_op(ins)),
    xa_air_inst_args(ins),
    nullptr,
    fx,
    mc,
    acc
  );
  const auto dn = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
  return al_cons(xa_be_wasm_set(dn, int64_t{127}, fx, al_head(r)), al_tail(r));
}

/// Lower l.shl/l.shr/l.sar with the AArch64 kit's narrow-type semantics (pre-extend for right shifts, re-wrap).
[[nodiscard]] AlVal xa_be_wasm_shift(auto ins, auto kind, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dn = xa_air_v_dst_name(d);
  const auto sk = xa_be_wasm_slot_of(dn, fx);
  const auto dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
  const auto r0 = xa_be_wasm_op(
    al_nth(int64_t{0}, args),
    int64_t{126},
    nullptr,
    fx,
    mc,
    xa_be_wasm_slot_pre(sk, fx, acc)
  );
  const auto zm = xa_be_wasm_zmask(dt);
  const auto a1 = [&]() -> AlVal {
    if (al_equal(kind, "shr") && (!al_is_null(zm))) {
      return al_cons(int64_t{131}, xa_obj_wasm_i64_const(zm, al_head(r0)));
    } else if (al_equal(kind, "sar") && (!al_is_null(zm))) {
      return xa_be_wasm_wrap(dt, al_head(r0));
    } else {
      return al_head(r0);
    }
  }();
  const auto r1 = xa_be_wasm_op(al_nth(int64_t{1}, args), int64_t{126}, nullptr, fx, al_tail(r0), a1);
  const auto opc = [&]() -> AlVal {
    if (al_equal(kind, "shl")) {
      return int64_t{134};
    } else if (al_equal(kind, "shr")) {
      return int64_t{136};
    } else {
      return int64_t{135};
    }
  }();
  return al_cons(xa_be_wasm_set_pre(
    dn,
    sk,
    int64_t{126},
    fx,
    xa_be_wasm_wrap(dt, al_cons(opc, al_head(r1)))
  ), al_tail(r1));
}

/// Lower l.mul.ovf through fast constant-range, power-of-two, and squaring overflow paths.
[[nodiscard]] AlVal xa_be_wasm_mul_ovf(auto ins, auto fx, auto mc, auto acc) {
  return xa_be_wasm_mul_ovf_fast(ins, fx, mc, acc);
}

/// Lower overflow-checked and carry ops producing (result, flag) via constant-RHS and zero-temp fast paths.
[[nodiscard]] AlVal xa_be_wasm_ovf(auto ins, auto kind, auto fx, auto mc, auto acc) {
  return xa_be_wasm_ovf_fast(ins, kind, fx, mc, acc);
}

/// Lower l.sdiv/l.udiv/l.srem/l.urem via compact constant-divisor fast path or outlined stubs.
[[nodiscard]] AlVal xa_be_wasm_divrem(auto ins, auto kind, auto fx, auto mc, auto acc) {
  return xa_be_wasm_divrem_diet(ins, kind, fx, mc, acc);
}

/// Inline fallback for l.sdiv/l.udiv/l.srem/l.urem when outlined stubs are absent (unit fixtures).
[[nodiscard]] AlVal xa_be_wasm_divrem_fallback(auto ins, auto kind, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
  const auto zm = xa_be_wasm_zmask(dt);
  const auto unsigned_ = (al_equal(kind, "udiv") || al_equal(kind, "urem"));
  const auto ta = al_get(fx, "ta");
  const auto tb = al_get(fx, "tb");
  const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, args), int64_t{126}, nullptr, fx, mc, acc);
  const auto a0 = xa_obj_wasm_local_set(ta, xa_be_wasm_divrem_norm(unsigned_, dt, zm, al_head(r0)));
  const auto r1 = xa_be_wasm_op(al_nth(int64_t{1}, args), int64_t{126}, nullptr, fx, al_tail(r0), a0);
  const auto a1 = xa_obj_wasm_local_set(tb, xa_be_wasm_divrem_norm(unsigned_, dt, zm, al_head(r1)));
  const auto a2 = xa_be_wasm_asm(
    a1,
    lget(tb),
    op(int64_t{80}),
    if_(int64_t{64}),
    call(al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_div_zero", mc))),
    unreach(),
    end()
  );
  const auto a3 = xa_be_wasm_str_case(
    kind,
    "udiv"(xa_be_wasm_asm(a2, lget(ta), lget(tb), op(int64_t{128}))),
    "urem"(xa_be_wasm_asm(a2, lget(ta), lget(tb), op(int64_t{130}))),
    else_(
      xa_be_wasm_asm(
        a2,
        lget(tb),
        i64(int64_t{-1}),
        op(int64_t{81}),
        if_(int64_t{126}),
        i64(int64_t{0}),
        lget(ta),
        op(int64_t{125}),
        xa_be_wasm_sdiv_m1_fix(kind),
        else_(),
        lget(ta),
        lget(tb),
        op((al_equal(kind, "sdiv") ? int64_t{127} : int64_t{129})),
        end()
      )
    )
  );
  return al_cons(xa_be_wasm_set(xa_air_v_dst_name(d), int64_t{126}, fx, xa_be_wasm_wrap(dt, a3)), al_tail(r1));
}

/// For srem by -1 the result is 0: replace the negation result with 0 (sdiv keeps 0 - a, wrapping MIN).
[[nodiscard]] AlVal xa_be_wasm_sdiv_m1_fix(auto kind, auto acc) {
  if (al_equal(kind, "srem")) {
    return xa_obj_wasm_i64_const(int64_t{0}, xa_obj_wasm_drop(acc));
  } else {
    return acc;
  }
}

/// Lower a float binary op on f64 or f32 by destination type.
[[nodiscard]] AlVal xa_be_wasm_fbin(auto ins, auto o64, auto o32, auto fx, auto mc, auto acc) {
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto f32p = al_equal(xa_be_wasm_tyname(xa_air_v_dst_type(d)), "f32");
  const auto vt = (al_truthy(f32p) ? int64_t{125} : int64_t{124});
  const auto r = xa_be_wasm_op2(xa_air_inst_args(ins), vt, fx, mc, acc);
  return al_cons(xa_be_wasm_set(
    xa_air_v_dst_name(d),
    vt,
    fx,
    al_cons(al_if(al_truthy(f32p), [&]() { return o32; }, [&]() { return o64; }), al_head(r))
  ), al_tail(r));
}

/// Lower l.fmin / l.fmax (exact `(a < b) ? a : b` / `(a > b) ? a : b`) as `select a b (f64.lt|f64.gt a b)`: the
/// ordered compare is false on NaN, so NaN and equal (signed-zero) operands pick `b` as on x86-64 and AArch64 (never
/// the NaN-propagating, zero-ordering `f64.min` / `f64.max`).
[[nodiscard]] AlVal xa_be_wasm_fminmax(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto tf = al_get(fx, "tf");
  const auto tf2 = al_get(fx, "tf2");
  const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, args), int64_t{124}, nullptr, fx, mc, acc);
  const auto a0 = xa_obj_wasm_local_set(tf, al_head(r0));
  const auto r1 = xa_be_wasm_op(al_nth(int64_t{1}, args), int64_t{124}, nullptr, fx, al_tail(r0), a0);
  const auto a1 = xa_obj_wasm_local_set(tf2, al_head(r1));
  const auto ab = xa_obj_wasm_local_get(tf2, xa_obj_wasm_local_get(tf, a1));
  const auto cmp = al_cons((al_equal(al_str(xa_air_inst_op(ins)), "l.fmin") ? int64_t{99} : int64_t{100}), xa_obj_wasm_local_get(tf2, xa_obj_wasm_local_get(tf, ab)));
  return al_cons(xa_be_wasm_set(xa_air_v_dst_name(d), int64_t{124}, fx, xa_obj_wasm_select(cmp)), al_tail(r1));
}

/// Lower l.fcmp (pred a b) producing b1 (delegates to stack-direct `xa-be-wasm-fcmp-diet`).
[[nodiscard]] AlVal xa_be_wasm_fcmp(auto ins, auto fx, auto mc, auto acc) {
  return xa_be_wasm_fcmp_diet(ins, fx, mc, acc);
}

/// AIR type name of an operand (vars from the value table, immediates by tag).
[[nodiscard]] AlVal xa_be_wasm_opty(auto op, auto fx) {
  if (al_eq(xa_air_v_op_tag(op), al_sym("var"))) {
    return xa_be_wasm_vty(xa_air_v_op_arg1(op), al_get(fx, "valtbl"));
  } else {
    return xa_be_wasm_tyname(xa_air_v_op_type(op, nullptr));
  }
}

/// Lower a plain move-like op (val.bits, ptr<->i64, refine, fix.word with tag0) into the destination.
[[nodiscard]] AlVal xa_be_wasm_move(auto ins, auto fx, auto mc, auto acc) {
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dn = xa_air_v_dst_name(d);
  const auto sk = xa_be_wasm_slot_of(dn, fx);
  const auto vt = xa_be_wasm_lvt(dn, fx);
  const auto r = xa_be_wasm_op(
    al_head(xa_air_inst_args(ins)),
    vt,
    nullptr,
    fx,
    mc,
    xa_be_wasm_slot_pre(sk, fx, acc)
  );
  return al_cons(xa_be_wasm_set_pre(dn, sk, vt, fx, al_head(r)), al_tail(r));
}

/// Name of the specialized 1-arg 64-bit load helper for constant offset `k`, or nil.
[[nodiscard]] AlVal xa_be_wasm_ld64_off_stub(auto k) {
  if (k == int64_t{0}) {
    return "__wasm_ld64";
  } else if (k == int64_t{-5}) {
    return "__wasm_ld64_m5";
  } else if (k == int64_t{3}) {
    return "__wasm_ld64_3";
  } else if (k == int64_t{6}) {
    return "__wasm_ld64_6";
  } else if (k == int64_t{7}) {
    return "__wasm_ld64_7";
  } else if (k == int64_t{8}) {
    return "__wasm_ld64_8";
  } else if (k == int64_t{11}) {
    return "__wasm_ld64_11";
  } else if (k == int64_t{14}) {
    return "__wasm_ld64_14";
  } else if (k == int64_t{15}) {
    return "__wasm_ld64_15";
  } else if (k == int64_t{16}) {
    return "__wasm_ld64_16";
  } else if (k == int64_t{19}) {
    return "__wasm_ld64_19";
  } else if (k == int64_t{24}) {
    return "__wasm_ld64_24";
  } else if (k == int64_t{27}) {
    return "__wasm_ld64_27";
  } else {
    return nullptr;
  }
}

/// Name of the specialized 2-arg 64-bit store helper for constant offset `k`, or nil.
[[nodiscard]] AlVal xa_be_wasm_st64_off_stub(auto k) {
  if (k == int64_t{0}) {
    return "__wasm_st64";
  } else if (k == int64_t{8}) {
    return "__wasm_st64_8";
  } else if (k == int64_t{16}) {
    return "__wasm_st64_16";
  } else if (k == int64_t{24}) {
    return "__wasm_st64_24";
  } else if (k == int64_t{32}) {
    return "__wasm_st64_32";
  } else {
    return nullptr;
  }
}

/// Lower l.load family: (type T) base off. Outlines 64-bit and i8 loads to low-index helpers.
[[nodiscard]] AlVal xa_be_wasm_emit_load(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ty = xa_be_wasm_imm_type(args);
  const auto rest = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dn = xa_air_v_dst_name(d);
  const auto sk = xa_be_wasm_slot_of(dn, fx);
  const auto a0 = xa_be_wasm_slot_pre(sk, fx, acc);
  const auto mty = al_if(al_is_null(ty), [&]() { return xa_be_wasm_tyname(xa_air_v_dst_type(d)); }, [&]() { return ty; });
  const auto off = al_if(al_is_pair(al_tail(rest)), [&]() { return al_nth(int64_t{1}, rest); }, [&]() { return al_list(al_sym("imm-i"), int64_t{0}); });
  const auto ld_info = xa_be_wasm_fn_info("__wasm_ld64_o", mc);
  const auto ld8_info = xa_be_wasm_fn_info("__wasm_ld8_o", mc);
  const auto chk_p = (!(al_is_null(xa_be_wasm_fn_info("__wasm_chk8", mc))));
  if ((!al_is_null(ld_info)) &&
    (xa_be_wasm_mem_vt(mty) == int64_t{126}) &&
    (xa_be_wasm_mem_width(mty) == int64_t{8})) {
    const auto spec = al_if(al_eq(xa_air_v_op_tag(off), al_sym("imm-i")), [&]() { return xa_be_wasm_ld64_off_stub(xa_air_v_op_arg1(off)); }, [&]() { return nullptr; });
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, rest), int64_t{126}, nullptr, fx, mc, a0);
    if (!al_is_null(spec)) {
      return al_cons(xa_be_wasm_set_pre(
        dn,
        sk,
        int64_t{126},
        fx,
        xa_obj_wasm_call(xa_be_wasm_fidx(spec, al_tail(r0)), al_head(r0))
      ), al_tail(r0));
    } else {
      const auto r1 = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
      return al_cons(xa_be_wasm_set_pre(
        dn,
        sk,
        int64_t{126},
        fx,
        xa_obj_wasm_call(al_nth(int64_t{0}, ld_info), al_head(r1))
      ), al_tail(r1));
    }
  } else if ((!al_is_null(ld8_info)) && al_equal(mty, "i8")) {
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, rest), int64_t{126}, nullptr, fx, mc, a0);
    if (al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) && (xa_air_v_op_arg1(off) == int64_t{0})) {
      return al_cons(xa_be_wasm_set_pre(
        dn,
        sk,
        int64_t{126},
        fx,
        xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_ld8", al_tail(r0)), al_head(r0))
      ), al_tail(r0));
    } else {
      const auto r1 = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
      return al_cons(xa_be_wasm_set_pre(
        dn,
        sk,
        int64_t{126},
        fx,
        xa_obj_wasm_call(al_nth(int64_t{0}, ld8_info), al_head(r1))
      ), al_tail(r1));
    }
  } else if ((!(al_is_null(xa_be_wasm_fn_info("__wasm_ld32_o", mc)))) && al_equal(mty, "i32")) {
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, rest), int64_t{126}, nullptr, fx, mc, a0);
    if (al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) && (xa_air_v_op_arg1(off) == int64_t{0})) {
      return al_cons(xa_be_wasm_set_pre(
        dn,
        sk,
        int64_t{126},
        fx,
        xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_ld32", al_tail(r0)), al_head(r0))
      ), al_tail(r0));
    } else {
      const auto r1 = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
      return al_cons(xa_be_wasm_set_pre(
        dn,
        sk,
        int64_t{126},
        fx,
        xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_ld32_o", al_tail(r1)), al_head(r1))
      ), al_tail(r1));
    }
  } else if (al_truthy(chk_p)) {
    const auto r = xa_be_wasm_addr(al_nth(int64_t{0}, rest), off, xa_be_wasm_mem_width(mty), fx, mc, a0);
    return al_cons(xa_be_wasm_set_pre(
      dn,
      sk,
      xa_be_wasm_mem_vt(mty),
      fx,
      xa_be_wasm_load_ty(mty, al_head(r))
    ), al_tail(r));
  } else {
    const auto r = xa_be_wasm_addr_b(al_nth(int64_t{0}, rest), off, xa_be_wasm_mem_width(mty), fx, mc, a0);
    return al_cons(xa_be_wasm_set_pre(
      dn,
      sk,
      xa_be_wasm_mem_vt(mty),
      fx,
      xa_be_wasm_load_ty_o(mty, xa_be_wasm_moff(off), al_head(r))
    ), al_tail(r));
  }
}

/// Lower l.store family: (type T) base off val. Outlines 64-bit and i8 stores to low-index helpers.
[[nodiscard]] AlVal xa_be_wasm_emit_store(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ty = xa_be_wasm_imm_type(args);
  const auto rest = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
  const auto off = al_nth(int64_t{1}, rest);
  const auto vop = al_nth(int64_t{2}, rest);
  const auto mty = al_if(al_is_null(ty), [&]() { return xa_be_wasm_opty(vop, fx); }, [&]() { return ty; });
  const auto st_info = xa_be_wasm_fn_info("__wasm_st64_o", mc);
  const auto st8_info = xa_be_wasm_fn_info("__wasm_st8_o", mc);
  const auto chk_p = (!(al_is_null(xa_be_wasm_fn_info("__wasm_chk8", mc))));
  if ((!al_is_null(st_info)) &&
    (xa_be_wasm_mem_vt(mty) == int64_t{126}) &&
    (xa_be_wasm_mem_width(mty) == int64_t{8})) {
    const auto spec = al_if(al_eq(xa_air_v_op_tag(off), al_sym("imm-i")), [&]() { return xa_be_wasm_st64_off_stub(xa_air_v_op_arg1(off)); }, [&]() { return nullptr; });
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, rest), int64_t{126}, nullptr, fx, mc, acc);
    if (!al_is_null(spec)) {
      const auto r1 = xa_be_wasm_op(vop, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
      return al_cons(xa_obj_wasm_call(xa_be_wasm_fidx(spec, al_tail(r1)), al_head(r1)), al_tail(r1));
    } else {
      const auto r1 = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
      const auto r2 = xa_be_wasm_op(vop, int64_t{126}, nullptr, fx, al_tail(r1), al_head(r1));
      return al_cons(xa_obj_wasm_call(al_nth(int64_t{0}, st_info), al_head(r2)), al_tail(r2));
    }
  } else if ((!al_is_null(st8_info)) && al_equal(mty, "i8")) {
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, rest), int64_t{126}, nullptr, fx, mc, acc);
    if (al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) && (xa_air_v_op_arg1(off) == int64_t{0})) {
      const auto r1 = xa_be_wasm_op(vop, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
      return al_cons(xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_st8", al_tail(r1)), al_head(r1)), al_tail(r1));
    } else {
      const auto r1 = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
      const auto r2 = xa_be_wasm_op(vop, int64_t{126}, nullptr, fx, al_tail(r1), al_head(r1));
      return al_cons(xa_obj_wasm_call(al_nth(int64_t{0}, st8_info), al_head(r2)), al_tail(r2));
    }
  } else if ((!(al_is_null(xa_be_wasm_fn_info("__wasm_st32_o", mc)))) && al_equal(mty, "i32")) {
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, rest), int64_t{126}, nullptr, fx, mc, acc);
    if (al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) && (xa_air_v_op_arg1(off) == int64_t{0})) {
      const auto r1 = xa_be_wasm_op(vop, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
      return al_cons(xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_st32", al_tail(r1)), al_head(r1)), al_tail(r1));
    } else {
      const auto r1 = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
      const auto r2 = xa_be_wasm_op(vop, int64_t{126}, nullptr, fx, al_tail(r1), al_head(r1));
      return al_cons(xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_st32_o", al_tail(r2)), al_head(r2)), al_tail(r2));
    }
  } else if (al_truthy(chk_p)) {
    const auto r0 = xa_be_wasm_addr(al_nth(int64_t{0}, rest), off, xa_be_wasm_mem_width(mty), fx, mc, acc);
    const auto r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), nullptr, fx, al_tail(r0), al_head(r0));
    return al_cons(xa_be_wasm_store_ty(mty, al_head(r1)), al_tail(r1));
  } else {
    const auto r0 = xa_be_wasm_addr_b(al_nth(int64_t{0}, rest), off, xa_be_wasm_mem_width(mty), fx, mc, acc);
    const auto r1 = xa_be_wasm_op(vop, xa_be_wasm_mem_vt(mty), nullptr, fx, al_tail(r0), al_head(r0));
    return al_cons(xa_be_wasm_store_ty_o(mty, xa_be_wasm_moff(off), al_head(r1)), al_tail(r1));
  }
}

/// Lower l.loadx: (type T) base idx scale off (delegates to outlined `x8`/`x4` stubs when available).
[[nodiscard]] AlVal xa_be_wasm_emit_loadx(auto ins, auto fx, auto mc, auto acc) {
  return xa_be_wasm_emit_loadx_diet(ins, fx, mc, acc);
}

/// Lower l.storex: (type T) base idx scale off val (delegates to outlined `x8`/`x4` stubs when available).
[[nodiscard]] AlVal xa_be_wasm_emit_storex(auto ins, auto fx, auto mc, auto acc) {
  return xa_be_wasm_emit_storex_diet(ins, fx, mc, acc);
}

/// Lower l.store.wb obj off v: single `rt_rem_slot` call (performs the store and records 2-gen/arena barriers).
[[nodiscard]] AlVal xa_be_wasm_emit_store_wb(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto obj = al_nth(int64_t{0}, args);
  const auto off = al_nth(int64_t{1}, args);
  const auto v = al_nth(int64_t{2}, args);
  const auto r0 = xa_be_wasm_op(obj, int64_t{126}, nullptr, fx, mc, acc);
  const auto r1 = [&]() -> AlVal {
    if (al_eq(xa_air_v_op_tag(off), al_sym("imm-i")) && (xa_air_v_op_arg1(off) == int64_t{0})) {
      return r0;
    } else {
      const auto ro = xa_be_wasm_op(off, int64_t{126}, nullptr, fx, al_tail(r0), al_head(r0));
      return al_cons(al_cons(int64_t{124}, al_head(ro)), al_tail(ro));
    }
  }();
  const auto r2 = xa_be_wasm_op(v, int64_t{126}, nullptr, fx, al_tail(r1), al_head(r1));
  return al_cons(xa_obj_wasm_call(
    al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_rem_slot", al_tail(r2))),
    al_head(r2)
  ), al_tail(r2));
}

/// Push the i32 address of a TC slot (+ optional index*8, bounds-checked when dynamic).
[[nodiscard]] AlVal xa_be_wasm_tc_addr(auto sname, auto idx, auto fx, auto mc, auto acc) {
  const auto sinfo = xa_air_tc_slot_info(sname);
  (void)([&]() -> AlVal {
    if (al_is_null(sinfo)) {
      throw std::runtime_error(al_str(al_cat("unsupported on wasm32: unknown TC slot ", al_str(sname))));
    } else {
      return true;
    }
  }());
  const auto off = (xa_be_wasm_tc_base() + al_nth(int64_t{0}, sinfo));
  if (al_is_null(idx)) {
    return al_cons(xa_obj_wasm_i32_const(off, acc), mc);
  } else if (al_eq(xa_air_v_op_tag(idx), al_sym("imm-i"))) {
    return al_cons(xa_obj_wasm_i32_const((off + (int64_t{8} * xa_air_v_op_arg1(idx))), acc), mc);
  } else {
    const auto r = xa_be_wasm_op(idx, int64_t{126}, nullptr, fx, mc, xa_obj_wasm_i64_const(off, acc));
    return al_cons(xa_be_wasm_chk_addr(
      int64_t{8},
      fx,
      al_tail(r),
      al_cons(int64_t{124}, al_cons(int64_t{134}, xa_obj_wasm_i64_const(int64_t{3}, al_head(r))))
    ), al_tail(r));
  }
}

/// Lower l.tc.load: [(type T)] slot [idx] (folds fixed `base` = 4096 and Wasm32 `sandbox` = 0).
[[nodiscard]] AlVal xa_be_wasm_emit_tc_load(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ty = xa_be_wasm_imm_type(args);
  const auto rem = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto sn = xa_air_v_tc_slot_name(al_head(rem));
  const auto has_idx = al_is_pair(al_tail(rem));
  const auto mty = (al_truthy(xa_air_v_float_type_p(xa_air_v_dst_type(d))) ? "f64" : "i64");
  if ((!al_truthy(has_idx)) && al_equal(sn, "base")) {
    return al_cons(xa_be_wasm_set(
      xa_air_v_dst_name(d),
      int64_t{126},
      fx,
      xa_obj_wasm_i64_const(xa_be_wasm_tc_base(), acc)
    ), mc);
  } else if ((!al_truthy(has_idx)) && al_equal(sn, "sandbox")) {
    return al_cons(xa_be_wasm_set(
      xa_air_v_dst_name(d),
      int64_t{126},
      fx,
      xa_obj_wasm_i64_const(int64_t{0}, acc)
    ), mc);
  } else {
    const auto r = xa_be_wasm_tc_addr(
      sn,
      al_if(al_truthy(has_idx), [&]() { return al_nth(int64_t{1}, rem); }, [&]() { return nullptr; }),
      fx,
      mc,
      acc
    );
    return al_cons(xa_be_wasm_set(
      xa_air_v_dst_name(d),
      xa_be_wasm_mem_vt(mty),
      fx,
      xa_be_wasm_load_ty(mty, al_head(r))
    ), al_tail(r));
  }
}

/// Lower l.tc.store: [(type T)] slot [idx] value.
[[nodiscard]] AlVal xa_be_wasm_emit_tc_store(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ty = xa_be_wasm_imm_type(args);
  const auto rem = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
  const auto n = xa_list_len(rem);
  const auto mty0 = al_if(al_is_null(ty), [&]() { return "i64"; }, [&]() { return ty; });
  const auto mty = (al_equal(mty0, "f64") ? "f64" : "i64");
  const auto r0 = xa_be_wasm_tc_addr(
    xa_air_v_tc_slot_name(al_head(rem)),
    al_if((n == int64_t{3}), [&]() { return al_nth(int64_t{1}, rem); }, [&]() { return nullptr; }),
    fx,
    mc,
    acc
  );
  const auto r1 = xa_be_wasm_op(
    al_nth(al_fx_sub(n, int64_t{1}), rem),
    xa_be_wasm_mem_vt(mty),
    nullptr,
    fx,
    al_tail(r0),
    al_head(r0)
  );
  return al_cons(xa_be_wasm_store_ty(mty, al_head(r1)), al_tail(r1));
}

/// Lower l.memcpy dst src n / l.memset dst byte n: calls outlined `__wasm_memcpy`/`__wasm_memset` when present.
[[nodiscard]] AlVal xa_be_wasm_emit_mem_bulk(auto ins, auto copy_p, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto sinfo = xa_be_wasm_fn_info((al_truthy(copy_p) ? "__wasm_memcpy" : "__wasm_memset"), mc);
  if (!al_is_null(sinfo)) {
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, args), int64_t{126}, nullptr, fx, mc, acc);
    const auto r1 = xa_be_wasm_op(
      al_nth(int64_t{1}, args),
      (al_truthy(copy_p) ? int64_t{126} : int64_t{127}),
      nullptr,
      fx,
      al_tail(r0),
      al_head(r0)
    );
    const auto r2 = xa_be_wasm_op(
      al_nth(int64_t{2}, args),
      int64_t{126},
      nullptr,
      fx,
      al_tail(r1),
      al_head(r1)
    );
    return al_cons(xa_obj_wasm_call(al_nth(int64_t{0}, sinfo), al_head(r2)), al_tail(r2));
  } else {
    const auto tc = al_get(fx, "tc");
    const auto r0 = xa_be_wasm_op(al_nth(int64_t{2}, args), int64_t{126}, nullptr, fx, mc, acc);
    const auto a0 = xa_be_wasm_asm(
      al_head(r0),
      ltee(tc),
      i64(int64_t{0}),
      op(int64_t{85}),
      if_(int64_t{64}),
      lget(tc),
      gget(xa_be_wasm_g_memlim()),
      op(int64_t{86}),
      xa_be_wasm_oob_br()
    );
    const auto r1 = xa_be_wasm_op(al_nth(int64_t{0}, args), int64_t{126}, nullptr, fx, al_tail(r0), a0);
    const auto a1 = xa_be_wasm_chk_range(
      tc,
      fx,
      al_tail(r1),
      xa_be_wasm_chk_addr(
        int64_t{1},
        fx,
        al_tail(r1),
        xa_obj_wasm_local_tee(al_get(fx, "ta"), al_head(r1))
      )
    );
    const auto r2 = [&]() -> AlVal {
      if (al_truthy(copy_p)) {
        const auto r = xa_be_wasm_op(al_nth(int64_t{1}, args), int64_t{126}, nullptr, fx, al_tail(r1), a1);
        return al_cons(xa_be_wasm_chk_range(
          tc,
          fx,
          al_tail(r),
          xa_be_wasm_chk_addr(
            int64_t{1},
            fx,
            al_tail(r),
            xa_obj_wasm_local_tee(al_get(fx, "ta"), al_head(r))
          )
        ), al_tail(r));
      } else {
        return xa_be_wasm_op(al_nth(int64_t{1}, args), int64_t{127}, nullptr, fx, al_tail(r1), a1);
      }
    }();
    const auto a3 = xa_be_wasm_asm(al_head(r2), lget(tc), op(int64_t{167}));
    const auto a4 = al_if(al_truthy(copy_p), [&]() { return xa_obj_wasm_memory_copy(a3); }, [&]() { return xa_obj_wasm_memory_fill(a3); });
    return al_cons(xa_obj_wasm_end(a4), al_tail(r2));
  }
}

/// Lower l.cas / l.xadd / l.xchg as plain read-modify-write (wasm32 modules are single-threaded).
[[nodiscard]] AlVal xa_be_wasm_emit_atomic(auto ins, auto kind, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ty = xa_be_wasm_imm_type(args);
  const auto rem = al_if(al_is_null(ty), [&]() { return args; }, [&]() { return al_tail(args); });
  const auto dsts = xa_air_inst_dsts(ins);
  const auto mty = al_if(al_is_null(ty), [&]() { return xa_be_wasm_tyname(xa_air_v_dst_type(al_head(dsts))); }, [&]() { return ty; });
  const auto mvt = xa_be_wasm_mem_vt(mty);
  const auto ta = al_get(fx, "ta");
  const auto ti = al_get(fx, "ti");
  const auto tb = al_get(fx, "tb");
  const auto r0 = xa_be_wasm_addr(
    al_nth(int64_t{0}, rem),
    al_nth(int64_t{1}, rem),
    xa_be_wasm_mem_width(mty),
    fx,
    mc,
    acc
  );
  const auto a0 = xa_obj_wasm_local_set(ti, al_head(r0));
  const auto old_a = xa_be_wasm_load_ty(mty, xa_obj_wasm_local_get(ti, a0));
  const auto a1 = xa_obj_wasm_local_set(tb, xa_be_wasm_conv(mvt, int64_t{126}, old_a));
  if (al_equal(kind, "cas")) {
    const auto r1 = xa_be_wasm_op(
      al_nth(int64_t{2}, rem),
      int64_t{126},
      nullptr,
      fx,
      al_tail(r0),
      xa_obj_wasm_local_get(tb, a1)
    );
    const auto a2 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = xa_be_wasm_wrap(mty, al_head(r1));
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_op(int64_t{81}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_local_tee(al_get(fx, "ti2"), _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_if(int64_t{64}, _x_th_3);
      return xa_obj_wasm_local_get(ti, _x_th_4);
    }();
    const auto r2 = xa_be_wasm_op(al_nth(int64_t{3}, rem), mvt, nullptr, fx, al_tail(r1), a2);
    const auto a3 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r2);
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_store_ty(mty, _x_th_1);
      return xa_obj_wasm_end(_x_th_2);
    }();
    const auto a4 = [&]() -> AlVal {
      if (al_is_pair(dsts)) {
        return xa_be_wasm_set(
          xa_air_v_dst_name(al_head(dsts)),
          int64_t{126},
          fx,
          xa_obj_wasm_local_get(tb, a3)
        );
      } else {
        return a3;
      }
    }();
    const auto a5 = [&]() -> AlVal {
      if (xa_list_len(dsts) >= int64_t{2}) {
        return xa_be_wasm_set(
          xa_air_v_dst_name(al_nth(int64_t{1}, dsts)),
          int64_t{127},
          fx,
          xa_obj_wasm_local_get(al_get(fx, "ti2"), a4)
        );
      } else {
        return a4;
      }
    }();
    return al_cons(a5, al_tail(r2));
  } else {
    const auto a2 = xa_obj_wasm_local_get(ti, a1);
    const auto r1 = xa_be_wasm_op(
      al_nth(int64_t{2}, rem),
      int64_t{126},
      nullptr,
      fx,
      al_tail(r0),
      al_if(al_equal(kind, "xadd"), [&]() { return xa_obj_wasm_local_get(tb, a2); }, [&]() { return a2; })
    );
    const auto a3 = al_if(al_equal(kind, "xadd"), [&]() { return al_cons(int64_t{124}, al_head(r1)); }, [&]() { return al_head(r1); });
    const auto a4 = xa_be_wasm_store_ty(mty, xa_be_wasm_conv(int64_t{126}, mvt, a3));
    const auto a5 = [&]() -> AlVal {
      if (al_is_pair(dsts)) {
        return xa_be_wasm_set(
          xa_air_v_dst_name(al_head(dsts)),
          int64_t{126},
          fx,
          xa_obj_wasm_local_get(tb, a4)
        );
      } else {
        return a4;
      }
    }();
    return al_cons(a5, al_tail(r1));
  }
}

/// Syscall names emulated by `rt_wasm_sys_<name>` routines.
[[nodiscard]] AlVal xa_be_wasm_sys_routine_p(auto nm) {
  return (al_equal(nm, "mmap") ||
    al_equal(nm, "munmap") ||
    al_equal(nm, "write") ||
    al_equal(nm, "read") ||
    al_equal(nm, "exit_group") ||
    al_equal(nm, "exit") ||
    al_equal(nm, "clock_gettime"));
}

/// Model the few portable runtime probes with defined single-instance behavior.
[[nodiscard]] AlVal xa_be_wasm_sys_const(auto nm) {
  return xa_be_wasm_str_case(
    nm,
    ("futex"("sched_yield", "nanosleep", "madvise", "mprotect", "rt_sigaction", "rt_sigprocmask", "sigaltstack", "close", "fsync", "membarrier", "set_robust_list", "munlock", "mlock", "getuid", "geteuid", "getgid", "getegid"))(int64_t{0}),
    ("getpid"("gettid", "getppid"))(int64_t{1}),
    else_(nullptr)
  );
}

/// Format a user-facing diagnostic for an unsupported syscall on wasm32.
[[nodiscard]] AlVal xa_be_wasm_unsup_sys_msg(auto nm, auto wasi) {
  if (al_equal(nm, "openat") ||
    al_equal(nm, "open") ||
    al_equal(nm, "statx") ||
    al_equal(nm, "newfstatat") ||
    al_equal(nm, "fstat") ||
    al_equal(nm, "stat") ||
    al_equal(nm, "lstat") ||
    al_equal(nm, "unlinkat") ||
    al_equal(nm, "unlink") ||
    al_equal(nm, "mkdirat") ||
    al_equal(nm, "mkdir") ||
    al_equal(nm, "renameat") ||
    al_equal(nm, "rename") ||
    al_equal(nm, "getdents64") ||
    al_equal(nm, "readlinkat") ||
    al_equal(nm, "getcwd") ||
    al_equal(nm, "ftruncate") ||
    al_equal(nm, "fallocate") ||
    al_equal(nm, "lseek")) {
    return al_cat("unsupported on ", (al_truthy(wasi) ? "wasm32-wasi" : "wasm32"), ": filesystem access (", [&]() -> AlVal {
      if (al_equal(nm, "openat")) {
        return "open";
      } else if (al_equal(nm, "statx")) {
        return "stat";
      } else {
        return nm;
      }
    }(), ")");
  } else {
    return al_cat("unsupported on wasm32: syscall ", nm);
  }
}

/// Lower a supported syscall to emulation or a documented probe result.
[[nodiscard]] AlVal xa_be_wasm_emit_sys(auto ins, [[maybe_unused]] auto bi, [[maybe_unused]] auto ii, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto nm = al_string_downcase(al_str(xa_air_v_op_arg1(al_head(args))));
  const auto dsts = xa_air_inst_dsts(ins);
  const auto rnm = al_cat("rt_wasm_sys_", nm);
  if (al_truthy(xa_be_wasm_sys_routine_p(nm)) && (!(al_is_null(xa_be_wasm_fn_info(rnm, mc))))) {
    const auto info = xa_be_wasm_fn_info(rnm, mc);
    const auto np = xa_list_len(al_nth(int64_t{1}, info));
    const auto cargs = xa_be_wasm_take_pad(al_tail(args), np, nullptr);
    const auto r = xa_be_wasm_ops(cargs, xa_be_wasm_info_pvts(info), fx, mc, acc);
    const auto a1 = xa_obj_wasm_call(al_nth(int64_t{0}, info), al_head(r));
    return al_cons(al_if(al_is_pair(dsts), [&]() { return xa_be_wasm_set(xa_air_v_dst_name(al_head(dsts)), int64_t{126}, fx, a1); }, [&]() { return xa_obj_wasm_drop(a1); }), al_tail(r));
  } else {
    const auto v = xa_be_wasm_sys_const(nm);
    if (al_is_null(v)) {
      throw std::runtime_error(al_str(xa_be_wasm_unsup_sys_msg(nm, al_get(mc, "wasi"))));
    } else {
      return al_cons([&]() -> AlVal {
        if (al_is_pair(dsts)) {
          return xa_be_wasm_set(
            xa_air_v_dst_name(al_head(dsts)),
            int64_t{126},
            fx,
            xa_obj_wasm_i64_const(v, acc)
          );
        } else {
          return acc;
        }
      }(), mc);
    }
  }
}

/// Take exactly n operands, padding with (imm-i 0).
[[nodiscard]] AlVal xa_be_wasm_take_pad(auto xs, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return al_reverse(acc);
  } else if (al_is_null(xs)) {
    return xa_be_wasm_take_pad(
      nullptr,
      al_fx_sub(n, int64_t{1}),
      al_cons(al_list(al_sym("imm-i"), int64_t{0}), acc)
    );
  } else {
    return xa_be_wasm_take_pad(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), acc));
  }
}

/// Store nil into every shadow slot not holding a value live across safepoint (bi, ii) (arena-exit scrub).
[[nodiscard]] AlVal xa_be_wasm_scrub(auto live, auto fx, auto acc) {
  return xa_be_wasm_scrub_loop(
    int64_t{0},
    al_get(fx, "N"),
    xa_be_wasm_set_add_list(xa_be_wasm_slot_ids(live, fx, nullptr), AlMap{}),
    fx,
    acc
  );
}

/// Map live names to their slot indices.
[[nodiscard]] AlVal xa_be_wasm_slot_ids(auto names, auto fx, auto acc) {
  if (al_is_null(names)) {
    return acc;
  } else {
    return xa_be_wasm_slot_ids(
      al_tail(names),
      fx,
      al_cons(al_get(al_get(fx, "slots"), al_head(names)), acc)
    );
  }
}

/// Scrub loop over slot indices.
[[nodiscard]] AlVal xa_be_wasm_scrub_loop(auto k, auto n, auto keep, auto fx, auto acc) {
  if (k >= n) {
    return acc;
  } else {
    return xa_be_wasm_scrub_loop(
      al_fx_add(k, int64_t{1}),
      n,
      keep,
      fx,
      [&]() -> AlVal {
        if (!(al_is_null(al_get(keep, k)))) {
          return acc;
        } else {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_get(al_get(fx, "tsb"), _x_th_1);
          [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_i64_const(int64_t{7}, _x_th_2);
          return xa_obj_wasm_mem(int64_t{55}, int64_t{3}, al_fx_mul(int64_t{8}, k), _x_th_3);
        }
      }()
    );
  }
}

/// Lower h.arena.exit: scrub dead slots, then rt_arena_exit (one value) or rt_arena_exit_mv (staged values).
[[nodiscard]] AlVal xa_be_wasm_emit_arena_exit(auto ins, auto bi, auto ii, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  const auto xs = xa_be_wasm_across(bi, ii, fx);
  const auto a0 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc);
  if (xa_list_len(dsts) <= int64_t{1}) {
    const auto r = al_if(al_is_pair(args), [&]() { return xa_be_wasm_op(al_head(args), int64_t{126}, nullptr, fx, mc, a0); }, [&]() { return al_cons(xa_obj_wasm_i64_const(int64_t{7}, a0), mc); });
    const auto a1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r);
      [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_set(al_get(fx, "ta"), _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_scrub(xs, fx, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_local_get(al_get(fx, "ta"), _x_th_3);
      return xa_obj_wasm_call(al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_arena_exit", mc)), _x_th_4);
    }();
    const auto a2 = al_if(al_is_pair(dsts), [&]() { return xa_be_wasm_set(xa_air_v_dst_name(al_head(dsts)), int64_t{126}, fx, a1); }, [&]() { return xa_obj_wasm_drop(a1); });
    return al_cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a2), al_tail(r));
  } else {
    const auto r = xa_be_wasm_stage(args, int64_t{0}, fx, mc, a0);
    const auto keep = xa_be_wasm_scrub_keep_stage(xs, xa_list_len(args), fx);
    const auto a1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_scrub_loop(int64_t{0}, al_get(fx, "N"), keep, fx, _x_th_1);
      return xa_obj_wasm_call(
        al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_arena_exit_mv", mc)),
        _x_th_2
      );
    }();
    const auto a2 = xa_be_wasm_clear_stage(
      xa_list_len(args),
      fx,
      xa_be_wasm_unstage(dsts, int64_t{0}, fx, a1)
    );
    return al_cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a2), al_tail(r));
  }
}

/// Keep-set for multi-value arena exit: live slots plus the staged result slots.
[[nodiscard]] AlVal xa_be_wasm_scrub_keep_stage(auto live, auto n, auto fx) {
  return xa_be_wasm_keep_range(
    al_get(fx, "K"),
    n,
    xa_be_wasm_set_add_list(xa_be_wasm_slot_ids(live, fx, nullptr), AlMap{})
  );
}

/// Add slot indices base..base+n-1 to a keep set.
[[nodiscard]] AlVal xa_be_wasm_keep_range(auto base, auto n, auto m) {
  if (n <= int64_t{0}) {
    return m;
  } else {
    return xa_be_wasm_keep_range(
      al_fx_add(base, int64_t{1}),
      al_fx_sub(n, int64_t{1}),
      al_put(m, base, true)
    );
  }
}

/// Move staged stage-slot values back into destinations.
[[nodiscard]] AlVal xa_be_wasm_unstage(auto dsts, auto j, auto fx, auto acc) {
  if (al_is_null(dsts)) {
    return acc;
  } else {
    return xa_be_wasm_unstage(
      al_tail(dsts),
      al_fx_add(j, int64_t{1}),
      fx,
      xa_be_wasm_set(
        xa_air_v_dst_name(al_head(dsts)),
        int64_t{126},
        fx,
        [&]() -> AlVal {
          [[maybe_unused]] const auto _x_th_1 = acc;
          [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_get(al_get(fx, "tsb"), _x_th_1);
          return xa_obj_wasm_mem(
            int64_t{41},
            int64_t{3},
            al_fx_mul(int64_t{8}, al_fx_add(al_get(fx, "K"), j)),
            _x_th_2
          );
        }()
      )
    );
  }
}

/// Lower conversion/bit ops with a single operand.
[[nodiscard]] AlVal xa_be_wasm_emit_unary(auto ins, auto op, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto ty = xa_be_wasm_imm_type(args);
  const auto src = al_if(al_is_null(ty), [&]() { return al_head(args); }, [&]() { return al_nth(int64_t{1}, args); });
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dn = xa_air_v_dst_name(d);
  const auto dt = xa_be_wasm_tyname(xa_air_v_dst_type(d));
  const auto sty = xa_be_wasm_opty(src, fx);
  return xa_be_wasm_str_case(
    op,
    "l.zext"([&]() -> AlVal {
      if (al_equal(sty, "b1")) {
        const auto r = xa_be_wasm_op(src, int64_t{127}, nullptr, fx, mc, acc);
        return al_cons(xa_be_wasm_set(dn, int64_t{126}, fx, al_cons(int64_t{173}, al_head(r))), al_tail(r));
      } else {
        const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
        const auto zm = xa_be_wasm_zmask(sty);
        return al_cons(xa_be_wasm_set(
          dn,
          int64_t{126},
          fx,
          [&]() -> AlVal {
            if (al_is_null(zm)) {
              return al_head(r);
            } else if (zm == int64_t{4294967295LL}) {
              return al_cons(int64_t{173}, al_cons(int64_t{167}, al_head(r)));
            } else {
              return al_cons(int64_t{131}, xa_obj_wasm_i64_const(zm, al_head(r)));
            }
          }()
        ), al_tail(r));
      }
    }()),
    "l.sext"([&]() -> AlVal {
      if (al_equal(sty, "b1")) {
        const auto r = xa_be_wasm_op(
          src,
          int64_t{127},
          nullptr,
          fx,
          mc,
          xa_obj_wasm_i64_const(int64_t{0}, acc)
        );
        return al_cons(xa_be_wasm_set(
          dn,
          int64_t{126},
          fx,
          al_cons(int64_t{125}, al_cons(int64_t{173}, al_head(r)))
        ), al_tail(r));
      } else {
        const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
        return al_cons(xa_be_wasm_set(
          dn,
          int64_t{126},
          fx,
          xa_be_wasm_wrap(dt, xa_be_wasm_wrap(sty, al_head(r)))
        ), al_tail(r));
      }
    }()),
    "l.trunc"([&]() -> AlVal {
      if (al_equal(dt, "b1")) {
        const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
        return al_cons(xa_be_wasm_set(
          dn,
          int64_t{127},
          fx,
          al_cons(int64_t{113}, xa_obj_wasm_i32_const(int64_t{1}, al_cons(int64_t{167}, al_head(r))))
        ), al_tail(r));
      } else {
        const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
        return al_cons(xa_be_wasm_set(dn, int64_t{126}, fx, xa_be_wasm_wrap(dt, al_head(r))), al_tail(r));
      }
    }()),
    "l.bitcast"([&]() -> AlVal {
      const auto svt = xa_be_wasm_vt(sty);
      const auto dvt = xa_be_wasm_vt(dt);
      if (al_eq(xa_air_v_op_tag(src), al_sym("imm-i")) && (dvt == int64_t{124})) {
        return al_cons(xa_be_wasm_set(
          dn,
          int64_t{124},
          fx,
          xa_obj_wasm_f64_const_bits(xa_air_v_op_arg1(src), acc)
        ), mc);
      } else if (al_eq(xa_air_v_op_tag(src), al_sym("imm-i")) && (dvt == int64_t{125})) {
        return al_cons(xa_be_wasm_set(
          dn,
          int64_t{125},
          fx,
          xa_obj_wasm_f32_const_bits(xa_air_v_op_arg1(src), acc)
        ), mc);
      } else {
        const auto r = xa_be_wasm_op(src, svt, nullptr, fx, mc, acc);
        const auto a1 = [&]() -> AlVal {
          if ((svt == int64_t{125}) && (dvt == int64_t{126})) {
            return al_cons(int64_t{172}, al_cons(int64_t{188}, al_head(r)));
          } else if ((svt == int64_t{126}) && (dvt == int64_t{125})) {
            return al_cons(int64_t{190}, al_cons(int64_t{167}, al_head(r)));
          } else {
            return xa_be_wasm_conv(svt, dvt, al_head(r));
          }
        }();
        const auto a2 = al_if(((dvt == int64_t{126}) && al_equal(dt, "i32") && (!(svt == int64_t{125}))), [&]() { return al_cons(int64_t{196}, a1); }, [&]() { return a1; });
        return al_cons(xa_be_wasm_set(dn, dvt, fx, a2), al_tail(r));
      }
    }()),
    "l.not"([&]() -> AlVal {
      if (al_equal(dt, "b1")) {
        const auto r = xa_be_wasm_op(src, int64_t{127}, nullptr, fx, mc, acc);
        return al_cons(xa_be_wasm_set(dn, int64_t{127}, fx, al_cons(int64_t{69}, al_head(r))), al_tail(r));
      } else {
        const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
        return al_cons(xa_be_wasm_set(
          dn,
          int64_t{126},
          fx,
          xa_be_wasm_wrap(
            dt,
            al_cons(int64_t{133}, xa_obj_wasm_i64_const(int64_t{-1}, al_head(r)))
          )
        ), al_tail(r));
      }
    }()),
    "l.neg"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(
        src,
        int64_t{126},
        nullptr,
        fx,
        mc,
        xa_obj_wasm_i64_const(int64_t{0}, acc)
      );
      return al_cons(xa_be_wasm_set(
        dn,
        int64_t{126},
        fx,
        xa_be_wasm_wrap(dt, al_cons(int64_t{125}, al_head(r)))
      ), al_tail(r));
    }()),
    "l.clz"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
      return al_cons(xa_be_wasm_set(dn, int64_t{126}, fx, al_cons(int64_t{121}, al_head(r))), al_tail(r));
    }()),
    "l.ctz"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
      return al_cons(xa_be_wasm_set(dn, int64_t{126}, fx, al_cons(int64_t{122}, al_head(r))), al_tail(r));
    }()),
    "l.popcnt"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
      const auto zm = xa_be_wasm_zmask(dt);
      const auto a1 = al_if(al_is_null(zm), [&]() { return al_head(r); }, [&]() { return al_cons(int64_t{131}, xa_obj_wasm_i64_const(zm, al_head(r))); });
      return al_cons(xa_be_wasm_set(dn, int64_t{126}, fx, al_cons(int64_t{123}, a1)), al_tail(r));
    }()),
    "l.bswap"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
      const auto a1 = xa_obj_wasm_call(
        al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_wasm_bswap64", mc)),
        al_head(r)
      );
      const auto a2 = xa_be_wasm_str_case(
        dt,
        "i8"(al_cons(int64_t{194}, al_head(r))),
        "i16"(al_cons(int64_t{195}, al_cons(int64_t{135}, xa_obj_wasm_i64_const(int64_t{48}, a1)))),
        "i32"(al_cons(int64_t{196}, al_cons(int64_t{135}, xa_obj_wasm_i64_const(int64_t{32}, a1)))),
        else_(a1)
      );
      return al_cons(xa_be_wasm_set(dn, int64_t{126}, fx, a2), al_tail(r));
    }()),
    "l.fsqrt"([&]() -> AlVal {
      const auto f32p = al_equal(dt, "f32");
      const auto r = xa_be_wasm_op(
        src,
        (al_truthy(f32p) ? int64_t{125} : int64_t{124}),
        nullptr,
        fx,
        mc,
        acc
      );
      return al_cons(xa_be_wasm_set(
        dn,
        (al_truthy(f32p) ? int64_t{125} : int64_t{124}),
        fx,
        al_cons((al_truthy(f32p) ? int64_t{145} : int64_t{159}), al_head(r))
      ), al_tail(r));
    }()),
    ("l.ffloor"("l.fceil", "l.ftrunc"))([&]() -> AlVal {
      const auto r = xa_be_wasm_op(src, int64_t{124}, nullptr, fx, mc, acc);
      const auto wop = [&]() -> AlVal {
        if (al_equal(op, "l.fceil")) {
          return int64_t{155};
        } else if (al_equal(op, "l.ffloor")) {
          return int64_t{156};
        } else {
          return int64_t{157};
        }
      }();
      return al_cons(xa_be_wasm_set(dn, int64_t{124}, fx, al_cons(wop, al_head(r))), al_tail(r));
    }()),
    "l.cvt.i64.f64"([&]() -> AlVal {
      const auto sinfo = xa_be_wasm_fn_info("__wasm_f64_to_i64", mc);
      const auto r = xa_be_wasm_op(src, int64_t{124}, nullptr, fx, mc, acc);
      if (!al_is_null(sinfo)) {
        return al_cons(xa_be_wasm_set(
          dn,
          int64_t{126},
          fx,
          xa_obj_wasm_call(al_nth(int64_t{0}, sinfo), al_head(r))
        ), al_tail(r));
      } else {
        const auto tf = al_get(fx, "tf");
        const auto a1 = xa_be_wasm_asm(
          al_head(r),
          ltee(tf),
          lget(tf),
          op(int64_t{97}),
          lget(tf),
          f64b(int64_t{-4332462841530417152LL}),
          op(int64_t{102}),
          op(int64_t{113}),
          lget(tf),
          f64b(int64_t{4890909195324358656LL}),
          op(int64_t{99}),
          op(int64_t{113}),
          if_(int64_t{126}),
          lget(tf),
          op(int64_t{176}),
          else_(),
          i64(int64_t{-9223372036854775807LL-1}),
          end()
        );
        return al_cons(xa_be_wasm_set(dn, int64_t{126}, fx, a1), al_tail(r));
      }
    }()),
    "l.cvt.f64.i64"([&]() -> AlVal {
      const auto f32p = al_equal(dt, "f32");
      const auto r = xa_be_wasm_op(src, int64_t{126}, nullptr, fx, mc, acc);
      return al_cons(xa_be_wasm_set(
        dn,
        (al_truthy(f32p) ? int64_t{125} : int64_t{124}),
        fx,
        al_cons((al_truthy(f32p) ? int64_t{180} : int64_t{185}), al_head(r))
      ), al_tail(r));
    }()),
    "l.cvt.f32.f64"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(src, int64_t{124}, nullptr, fx, mc, acc);
      return al_cons(xa_be_wasm_set(dn, int64_t{125}, fx, al_cons(int64_t{182}, al_head(r))), al_tail(r));
    }()),
    "l.cvt.f64.f32"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(src, int64_t{125}, nullptr, fx, mc, acc);
      return al_cons(xa_be_wasm_set(dn, int64_t{124}, fx, al_cons(int64_t{187}, al_head(r))), al_tail(r));
    }()),
    else_(al_error(al_cat("unsupported on wasm32: ", op)))
  );
}

/// Lower l.rotr32 x k (32-bit rotate; sign-extended for i32 destinations, zero-extended otherwise).
[[nodiscard]] AlVal xa_be_wasm_emit_rotr32(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto r0 = xa_be_wasm_op(al_nth(int64_t{0}, args), int64_t{127}, nullptr, fx, mc, acc);
  const auto r1 = xa_be_wasm_op(
    al_nth(int64_t{1}, args),
    int64_t{127},
    nullptr,
    fx,
    al_tail(r0),
    al_head(r0)
  );
  const auto a2 = al_cons((al_equal(xa_be_wasm_tyname(xa_air_v_dst_type(d)), "i32") ? int64_t{172} : int64_t{173}), al_cons(int64_t{120}, al_head(r1)));
  return al_cons(xa_be_wasm_set(xa_air_v_dst_name(d), int64_t{126}, fx, a2), al_tail(r1));
}

/// Lower l.select c a b with numeric wasm `select`.
[[nodiscard]] AlVal xa_be_wasm_emit_select(auto ins, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto d = al_head(xa_air_inst_dsts(ins));
  const auto dn = xa_air_v_dst_name(d);
  const auto sk = xa_be_wasm_slot_of(dn, fx);
  const auto vt = xa_be_wasm_lvt(dn, fx);
  const auto r0 = xa_be_wasm_op(
    al_nth(int64_t{1}, args),
    vt,
    nullptr,
    fx,
    mc,
    xa_be_wasm_slot_pre(sk, fx, acc)
  );
  const auto r1 = xa_be_wasm_op(al_nth(int64_t{2}, args), vt, nullptr, fx, al_tail(r0), al_head(r0));
  const auto r2 = xa_be_wasm_op(
    al_nth(int64_t{0}, args),
    int64_t{127},
    nullptr,
    fx,
    al_tail(r1),
    al_head(r1)
  );
  return al_cons(xa_be_wasm_set_pre(dn, sk, vt, fx, xa_obj_wasm_select(al_head(r2))), al_tail(r2));
}

/// Lower l.sym.addr: function symbols become closure-thunk table slots, data symbols their linear address.
[[nodiscard]] AlVal xa_be_wasm_emit_sym_addr(auto ins, auto fx, auto mc, auto acc) {
  const auto lbl = al_str(xa_air_v_op_arg1(al_head(xa_air_inst_args(ins))));
  const auto dn = xa_air_v_dst_name(al_head(xa_air_inst_dsts(ins)));
  const auto fnm = xa_be_wasm_code_lbl_name(lbl, mc);
  if (al_is_null(fnm)) {
    return al_cons(xa_be_wasm_set(dn, int64_t{126}, fx, xa_be_wasm_addr64(lbl, int64_t{0}, acc)), mc);
  } else {
    return al_cons(xa_be_wasm_set(dn, int64_t{126}, fx, al_cons(al_list(al_sym("tslot"), fnm), acc)), mc);
  }
}

/// Lower a call to the named intrinsic with no operands, storing an i64 result into the first destination.
[[nodiscard]] AlVal xa_be_wasm_emit_nullary_call(auto ins, auto nm, auto pre, auto fx, auto mc, auto acc) {
  const auto a1 = xa_obj_wasm_call(
    al_nth(int64_t{0}, xa_be_wasm_fn_info(nm, mc)),
    xa_be_wasm_acc_append(pre, acc)
  );
  const auto dsts = xa_air_inst_dsts(ins);
  return al_cons(al_if(al_is_pair(dsts), [&]() { return xa_be_wasm_set(xa_air_v_dst_name(al_head(dsts)), int64_t{126}, fx, a1); }, [&]() { return xa_obj_wasm_drop(a1); }), mc);
}

/// Main per-instruction AIR-L -> wasm lowering dispatcher (every opcode lowered or rejected explicitly).
[[nodiscard]] AlVal xa_be_wasm_lower_inst(auto ins, auto bi, auto ii, auto fx, auto mc, auto acc) {
  const auto op = al_str(xa_air_inst_op(ins));
  const auto args = xa_air_inst_args(ins);
  const auto dsts = xa_air_inst_dsts(ins);
  const auto d0 = al_if(al_is_pair(dsts), [&]() { return xa_air_v_dst_name(al_head(dsts)); }, [&]() { return nullptr; });
  return xa_be_wasm_str_case(
    op,
    ("h.const"("l.fix.word", "l.tag", "l.addr"))(xa_be_wasm_emit_slot_op(ins, op, d0, fx, mc, acc)),
    "l.add"("l.ptr.add")(xa_be_wasm_alu(ins, int64_t{124}, int64_t{106}, fx, mc, acc)),
    "l.sub"(xa_be_wasm_alu(ins, int64_t{125}, int64_t{107}, fx, mc, acc)),
    "l.mul"(xa_be_wasm_alu(ins, int64_t{126}, int64_t{108}, fx, mc, acc)),
    "l.and"(xa_be_wasm_alu(ins, int64_t{131}, int64_t{113}, fx, mc, acc)),
    "l.or"(xa_be_wasm_alu(ins, int64_t{132}, int64_t{114}, fx, mc, acc)),
    "l.xor"(xa_be_wasm_alu(ins, int64_t{133}, int64_t{115}, fx, mc, acc)),
    "l.eq"(xa_be_wasm_cmp(ins, int64_t{81}, int64_t{70}, fx, mc, acc)),
    "l.ne"(xa_be_wasm_cmp(ins, int64_t{82}, int64_t{71}, fx, mc, acc)),
    "l.lt"(xa_be_wasm_cmp(ins, int64_t{83}, int64_t{72}, fx, mc, acc)),
    "l.le"(xa_be_wasm_cmp(ins, int64_t{87}, int64_t{76}, fx, mc, acc)),
    "l.gt"(xa_be_wasm_cmp(ins, int64_t{85}, int64_t{74}, fx, mc, acc)),
    "l.ge"(xa_be_wasm_cmp(ins, int64_t{89}, int64_t{78}, fx, mc, acc)),
    "l.ult"(xa_be_wasm_cmp(ins, int64_t{84}, int64_t{73}, fx, mc, acc)),
    "l.ule"(xa_be_wasm_cmp(ins, int64_t{88}, int64_t{77}, fx, mc, acc)),
    "l.ugt"(xa_be_wasm_cmp(ins, int64_t{86}, int64_t{75}, fx, mc, acc)),
    "l.uge"(xa_be_wasm_cmp(ins, int64_t{90}, int64_t{79}, fx, mc, acc)),
    "l.shl"(xa_be_wasm_shift(ins, "shl", fx, mc, acc)),
    "l.shr"(xa_be_wasm_shift(ins, "shr", fx, mc, acc)),
    "l.sar"(xa_be_wasm_shift(ins, "sar", fx, mc, acc)),
    "l.add.ovf"(xa_be_wasm_ovf(ins, "add", fx, mc, acc)),
    "l.sub.ovf"(xa_be_wasm_ovf(ins, "sub", fx, mc, acc)),
    "l.mul.ovf"(xa_be_wasm_mul_ovf(ins, fx, mc, acc)),
    "l.add.c"(xa_be_wasm_ovf(ins, "addc", fx, mc, acc)),
    "l.sub.c"(xa_be_wasm_ovf(ins, "subc", fx, mc, acc)),
    "l.sdiv"(xa_be_wasm_divrem(ins, "sdiv", fx, mc, acc)),
    "l.udiv"(xa_be_wasm_divrem(ins, "udiv", fx, mc, acc)),
    "l.srem"(xa_be_wasm_divrem(ins, "srem", fx, mc, acc)),
    "l.urem"(xa_be_wasm_divrem(ins, "urem", fx, mc, acc)),
    "l.mulh"("l.umulh")([&]() -> AlVal {
      const auto r = xa_be_wasm_op2(args, int64_t{126}, fx, mc, acc);
      return al_cons(xa_be_wasm_set(
        d0,
        int64_t{126},
        fx,
        xa_obj_wasm_call(
          al_nth(int64_t{0}, xa_be_wasm_fn_info((al_equal(op, "l.mulh") ? "rt_wasm_mulh" : "rt_wasm_umulh"), mc)),
          al_head(r)
        )
      ), al_tail(r));
    }()),
    "l.select"(xa_be_wasm_emit_select(ins, fx, mc, acc)),
    ("l.val.bits"("l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine"))(xa_be_wasm_move(ins, fx, mc, acc)),
    ("l.load"("l.load.imm", "l.load.acq", "l.load.sc"))(xa_be_wasm_emit_load_opt(ins, bi, ii, fx, mc, acc)),
    ("l.store"("l.store.rel", "l.store.sc"))(xa_be_wasm_emit_store_opt(ins, bi, ii, fx, mc, acc)),
    "l.loadx"(xa_be_wasm_emit_loadx_opt(ins, bi, ii, fx, mc, acc)),
    "l.storex"(xa_be_wasm_emit_storex_opt(ins, bi, ii, fx, mc, acc)),
    "l.store.wb"(xa_be_wasm_emit_store_wb(ins, fx, mc, acc)),
    "l.alloc"(xa_be_wasm_emit_alloc(ins, bi, ii, fx, mc, acc)),
    "l.alloc.fill"(xa_be_wasm_emit_alloc_fill(ins, bi, ii, fx, mc, acc)),
    "l.alloca"([&]() -> AlVal {
      const auto off = al_get(al_get(fx, "alloca"), d0);
      return al_cons(xa_be_wasm_set(
        d0,
        int64_t{126},
        fx,
        [&]() -> AlVal {
          if (off == int64_t{0}) {
            return xa_be_wasm_asm(acc, lget(al_get(fx, "tlow")), op(int64_t{173}));
          } else {
            return xa_be_wasm_asm(
              acc,
              lget(al_get(fx, "tlow")),
              op(int64_t{173}),
              i64(off),
              op(int64_t{124})
            );
          }
        }()
      ), mc);
    }()),
    "l.hp.get"(al_cons(xa_be_wasm_set(d0, int64_t{126}, fx, xa_obj_wasm_global_get(xa_be_wasm_g_hp(), acc)), mc)),
    "l.hl.get"(al_cons(xa_be_wasm_set(d0, int64_t{126}, fx, xa_obj_wasm_global_get(xa_be_wasm_g_hl(), acc)), mc)),
    "l.fp.get"(al_cons(xa_be_wasm_set(d0, int64_t{126}, fx, xa_obj_wasm_global_get(xa_be_wasm_g_fp(), acc)), mc)),
    "l.clo.self"(al_cons(xa_be_wasm_set(d0, int64_t{126}, fx, xa_obj_wasm_global_get(xa_be_wasm_g_clo(), acc)), mc)),
    "l.hp.set"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(al_head(args), int64_t{126}, nullptr, fx, mc, acc);
      return al_cons(xa_obj_wasm_global_set(xa_be_wasm_g_hp(), al_head(r)), al_tail(r));
    }()),
    "l.hl.set"([&]() -> AlVal {
      const auto r = xa_be_wasm_op(al_head(args), int64_t{126}, nullptr, fx, mc, acc);
      return al_cons(xa_obj_wasm_global_set(xa_be_wasm_g_hl(), al_head(r)), al_tail(r));
    }()),
    "l.sym.addr"(xa_be_wasm_emit_sym_addr(ins, fx, mc, acc)),
    "l.tc.load"(xa_be_wasm_emit_tc_load(ins, fx, mc, acc)),
    "l.tc.store"(xa_be_wasm_emit_tc_store(ins, fx, mc, acc)),
    "l.memcpy"(xa_be_wasm_emit_mem_bulk(ins, true, fx, mc, acc)),
    "l.memset"(xa_be_wasm_emit_mem_bulk(ins, nullptr, fx, mc, acc)),
    "l.cas"(xa_be_wasm_emit_atomic(ins, "cas", fx, mc, acc)),
    "l.xadd"(xa_be_wasm_emit_atomic(ins, "xadd", fx, mc, acc)),
    "l.xchg"(xa_be_wasm_emit_atomic(ins, "xchg", fx, mc, acc)),
    "l.fadd"(xa_be_wasm_fbin(ins, int64_t{160}, int64_t{146}, fx, mc, acc)),
    "l.fsub"(xa_be_wasm_fbin(ins, int64_t{161}, int64_t{147}, fx, mc, acc)),
    "l.fmul"(xa_be_wasm_fbin(ins, int64_t{162}, int64_t{148}, fx, mc, acc)),
    "l.fdiv"(xa_be_wasm_fbin(ins, int64_t{163}, int64_t{149}, fx, mc, acc)),
    "l.fma"(xa_be_wasm_emit_fma(ins, nullptr, fx, mc, acc)),
    "l.fmsub"(xa_be_wasm_emit_fma(ins, true, fx, mc, acc)),
    "l.f16.widen"(xa_be_wasm_emit_f16(ins, true, fx, mc, acc)),
    "l.f16.narrow"(xa_be_wasm_emit_f16(ins, nullptr, fx, mc, acc)),
    "l.fcmp"(xa_be_wasm_fcmp(ins, fx, mc, acc)),
    "l.fmin"("l.fmax")(xa_be_wasm_fminmax(ins, fx, mc, acc)),
    ("l.zext"("l.sext", "l.trunc", "l.bitcast", "l.not", "l.neg", "l.clz", "l.ctz", "l.popcnt", "l.bswap", "l.fsqrt", "l.ffloor", "l.fceil", "l.ftrunc", "l.cvt.i64.f64", "l.cvt.f64.i64", "l.cvt.f32.f64", "l.cvt.f64.f32"))(xa_be_wasm_emit_unary(ins, op, fx, mc, acc)),
    "l.rotr32"(xa_be_wasm_emit_rotr32(ins, fx, mc, acc)),
    "l.cycles"(xa_be_wasm_emit_nullary_call(
      ins,
      "rt_wasm_clock_ns",
      xa_obj_wasm_i64_const(int64_t{1}, nullptr),
      fx,
      mc,
      acc
    )),
    "l.cpu.has"(al_cons(xa_be_wasm_set(d0, int64_t{126}, fx, xa_obj_wasm_i64_const(int64_t{0}, acc)), mc)),
    "l.fence"([&]() -> AlVal {
      if (al_truthy(xa_air_v_io_fence_ord(args, xa_air_inst_attrs(ins)))) {
        throw std::runtime_error(al_str("unsupported on wasm32: native hardware I/O fence"));
      } else {
        return al_cons(acc, mc);
      }
    }()),
    ("l.spin-hint"("l.icache.flush", "v.zeroupper"))(al_cons(acc, mc)),
    "l.sys"(xa_be_wasm_emit_sys(ins, bi, ii, fx, mc, acc)),
    ("call"("call.u", "call.rt"))(xa_be_wasm_emit_call(ins, bi, ii, fx, mc, acc)),
    "call.clo"("h.mv.call")(xa_be_wasm_emit_call_clo(ins, bi, ii, fx, mc, acc)),
    "call.ext"("call.ext.raw")(xa_be_wasm_emit_call_ext(ins, bi, ii, fx, mc, acc)),
    "h.clo.new"(xa_be_wasm_emit_clo_new(ins, bi, ii, fx, mc, acc)),
    "h.arena.enter"([&]() -> AlVal {
      const auto xs = xa_be_wasm_across(bi, ii, fx);
      return al_cons(xa_be_wasm_asm(
        acc,
        xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx),
        call(al_nth(int64_t{0}, xa_be_wasm_fn_info("rt_arena_enter", mc))),
        xa_be_wasm_reload_at(bi, ii, xs, fx)
      ), mc);
    }()),
    "h.arena.exit"(xa_be_wasm_emit_arena_exit(ins, bi, ii, fx, mc, acc)),
    ("v.add"("v.sub", "v.mul", "v.div", "v.min", "v.max", "v.and", "v.or", "v.xor", "v.cmpeq", "v.cmpgt"))(xa_be_wasm_emit_vbin(ins, op, fx, mc, acc)),
    "v.sqrt"(xa_be_wasm_emit_vsqrt(ins, fx, mc, acc)),
    "v.fma"(xa_be_wasm_emit_vfma(ins, fx, mc, acc)),
    "v.f16.widen"(xa_be_wasm_emit_vf16(ins, true, fx, mc, acc)),
    "v.f16.narrow"(xa_be_wasm_emit_vf16(ins, nullptr, fx, mc, acc)),
    "v.sdot"(xa_be_wasm_emit_vsdot(ins, fx, mc, acc)),
    "v.pack"("v.packh")(xa_be_wasm_emit_vpack(ins, fx, mc, acc)),
    "v.broadcast"(xa_be_wasm_emit_vbcast(ins, fx, mc, acc)),
    "v.extract"(xa_be_wasm_emit_vextract(ins, fx, mc, acc)),
    "v.movemask"(xa_be_wasm_emit_vmovemask(ins, fx, mc, acc)),
    "v.widen"(xa_be_wasm_emit_vwiden(ins, fx, mc, acc)),
    "v.reduce"(xa_be_wasm_emit_vreduce(ins, fx, mc, acc)),
    "v.load"(xa_be_wasm_emit_vmem(ins, bi, ii, nullptr, fx, mc, acc)),
    "v.store"(xa_be_wasm_emit_vmem(ins, bi, ii, true, fx, mc, acc)),
    else_(al_error(al_cat("unsupported on wasm32: AIR-L op ", op)))
  );
}

/// Wasm valtype of an FFI scalar type at the host boundary (i64/u64/int -> i64, f64, f32, else i32).
[[nodiscard]] AlVal xa_be_wasm_ffi_vt(auto ty) {
  const auto s = al_str(ty);
  if (al_equal(s, "i64") || al_equal(s, "u64") || al_equal(s, "int")) {
    return int64_t{126};
  } else if (al_equal(s, "f64")) {
    return int64_t{124};
  } else if (al_equal(s, "f32")) {
    return int64_t{125};
  } else {
    return int64_t{127};
  }
}

/// Lower call.ext / call.ext.raw to a declared extern-c host import (fail closed for any other symbol). The import runs
/// inside a host import record, so an export the host re-enters can roll back to this call site and the caller resumes
/// on its own shadow frame and arena state even if the host caught a trap of a nested export.
[[nodiscard]] AlVal xa_be_wasm_emit_call_ext(auto ins, auto bi, auto ii, auto fx, auto mc, auto acc) {
  const auto args = xa_air_inst_args(ins);
  const auto sym = al_str(xa_air_v_op_arg1(al_head(args)));
  const auto imp = al_get(al_get(mc, "imports"), sym);
  if (al_is_null(imp)) {
    throw std::runtime_error(al_str(al_cat("unsupported on wasm32: call.ext ", sym, " (only declared extern-c host imports are callable)")));
  } else {
    const auto cargs = al_tail(al_tail(args));
    const auto pvts = al_nth(int64_t{1}, imp);
    const auto xs = xa_be_wasm_across(bi, ii, fx);
    const auto a0 = xa_be_wasm_spill(xa_be_wasm_unsynced(bi, ii, xs, fx), fx, acc);
    const auto r = xa_be_wasm_ext_args(cargs, pvts, fx, mc, a0);
    const auto a1 = [&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = al_head(r);
      [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_host_enter(fx, mc, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_call(al_nth(int64_t{0}, imp), _x_th_2);
      return xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_host_return", mc), _x_th_3);
    }();
    const auto rvt = al_nth(int64_t{2}, imp);
    const auto dsts = xa_air_inst_dsts(ins);
    const auto a2 = [&]() -> AlVal {
      if (al_is_null(dsts)) {
        if (al_is_null(rvt)) {
          return a1;
        } else {
          return xa_obj_wasm_drop(a1);
        }
      } else if (al_is_null(rvt)) {
        return xa_be_wasm_set(
          xa_air_v_dst_name(al_head(dsts)),
          int64_t{126},
          fx,
          xa_obj_wasm_i64_const(int64_t{0}, a1)
        );
      } else if (rvt == int64_t{127}) {
        return xa_be_wasm_set(
          xa_air_v_dst_name(al_head(dsts)),
          int64_t{126},
          fx,
          al_cons((al_truthy(al_nth(int64_t{3}, imp)) ? int64_t{172} : int64_t{173}), a1)
        );
      } else {
        return xa_be_wasm_set(xa_air_v_dst_name(al_head(dsts)), rvt, fx, a1);
      }
    }();
    return al_cons(xa_be_wasm_reload_at(bi, ii, xs, fx, a2), al_tail(r));
  }
}

/// Push extern-call arguments converted to their host valtypes (i64 raw words wrap to i32 where needed).
[[nodiscard]] AlVal xa_be_wasm_ext_args(auto ops, auto vts, auto fx, auto mc, auto acc) {
  if (al_is_null(ops) || al_is_null(vts)) {
    return al_cons(acc, mc);
  } else {
    const auto r = xa_be_wasm_op(
      al_head(ops),
      al_if((al_head(vts) == int64_t{127}), [&]() { return int64_t{126}; }, [&]() { return al_head(vts); }),
      nullptr,
      fx,
      mc,
      acc
    );
    return xa_be_wasm_ext_args(
      al_tail(ops),
      al_tail(vts),
      fx,
      al_tail(r),
      al_if((al_head(vts) == int64_t{127}), [&]() { return al_cons(int64_t{167}, al_head(r)); }, [&]() { return al_head(r); })
    );
  }
}

/// Push a host import record ({previous record, $fp, arena depth, FFI cleanup head, c-str scratch top, $act}) below
/// $ssp, publish it as $imp_rec and clear the in-wasm flag for the host call; the call arguments stay on the operand
/// stack. A record that would reach the 64 KiB red zone raises the recoverable Stack overflow error instead.
/// rt_wasm_host_return pops the record once the import returns.
[[nodiscard]] AlVal xa_be_wasm_host_enter(auto fx, auto mc, auto acc) {
  const auto ta = al_get(fx, "ta");
  return xa_be_wasm_asm(
    acc,
    gget(xa_be_wasm_g_ssp()),
    i64(xa_be_wasm_host_rec_size()),
    op(int64_t{125}),
    ltee(ta),
    i64(xa_be_wasm_shadow_soft_mc(mc)),
    op(int64_t{83}),
    trap_if("rt_sb_stack_err", mc),
    lget(ta),
    gset(xa_be_wasm_g_ssp()),
    lget(ta),
    op(int64_t{167}),
    gget(xa_be_wasm_g_imp_rec()),
    mem(int64_t{55}, int64_t{3}, int64_t{0}),
    lget(ta),
    op(int64_t{167}),
    gget(xa_be_wasm_g_fp()),
    mem(int64_t{55}, int64_t{3}, int64_t{8}),
    lget(ta),
    op(int64_t{167}),
    i32(xa_be_wasm_tc_arena_depth()),
    mem(int64_t{41}, int64_t{3}, int64_t{0}),
    mem(int64_t{55}, int64_t{3}, int64_t{16}),
    lget(ta),
    op(int64_t{167}),
    i32(xa_be_wasm_tc_ffi_top()),
    mem(int64_t{41}, int64_t{3}, int64_t{0}),
    mem(int64_t{55}, int64_t{3}, int64_t{24}),
    lget(ta),
    op(int64_t{167}),
    i32(xa_be_wasm_tc_cstr_top()),
    mem(int64_t{41}, int64_t{3}, int64_t{0}),
    mem(int64_t{55}, int64_t{3}, int64_t{32}),
    lget(ta),
    op(int64_t{167}),
    gget(xa_be_wasm_g_act()),
    op(int64_t{173}),
    mem(int64_t{55}, int64_t{3}, int64_t{40}),
    lget(ta),
    gset(xa_be_wasm_g_imp_rec()),
    i32(int64_t{0}),
    gset(xa_be_wasm_g_act())
  );
}

/// Return the `__wasm_w<sk>` stub index when slot `sk` has an outlined compact store stub outside hot loop blocks.
[[nodiscard]] AlVal xa_be_wasm_wslot_id(auto sk, auto fx) {
  if (al_is_null(sk)) {
    return nullptr;
  } else {
    const auto wm = al_get(fx, "wslot-m");
    const auto ilb = al_get(fx, "in-loop-blks");
    const auto bi = al_get(fx, "cur-bi");
    if (al_is_null(wm) ||
      ((!al_is_null(ilb)) && (!al_is_null(bi)) && (!(al_is_null(al_get(ilb, bi)))))) {
      return nullptr;
    } else {
      return al_get(wm, sk);
    }
  }
}

/// Single-level biased-memarg load stub `(base: i64) -> i64` at constant offset `off` for width `nb`.
[[nodiscard]] AlVal xa_be_wasm_ld_k_body(auto off, auto nb, auto memop, auto al, auto mc) {
  return al_list(
    al_list(int64_t{126}),
    xa_be_wasm_asm(
      nullptr,
      lget(int64_t{0}),
      i64((off - int64_t{4096})),
      op(int64_t{124}),
      ltee(int64_t{1}),
      gget(xa_be_wasm_g_lim(nb)),
      op(int64_t{86}),
      trap_if("rt_wasm_oob_trap", mc),
      lget(int64_t{1}),
      op(int64_t{167}),
      mem(memop, al, int64_t{4096})
    )
  );
}

/// Single-level biased-memarg load stub `(base: i64, off: i64) -> i64` for width `nb`.
[[nodiscard]] AlVal xa_be_wasm_ld_o_body(auto nb, auto memop, auto al, auto mc) {
  return al_list(
    al_list(int64_t{126}),
    xa_be_wasm_asm(
      nullptr,
      lget(int64_t{0}),
      lget(int64_t{1}),
      op(int64_t{124}),
      i64(int64_t{4096}),
      op(int64_t{125}),
      ltee(int64_t{2}),
      gget(xa_be_wasm_g_lim(nb)),
      op(int64_t{86}),
      trap_if("rt_wasm_oob_trap", mc),
      lget(int64_t{2}),
      op(int64_t{167}),
      mem(memop, al, int64_t{4096})
    )
  );
}

/// Single-level biased-memarg store stub `(base: i64, val: i64) -> ()` at constant offset `off` for width `nb`.
[[nodiscard]] AlVal xa_be_wasm_st_k_body(auto off, auto nb, auto memop, auto al, auto mc) {
  return al_list(
    al_list(int64_t{126}),
    xa_be_wasm_asm(
      nullptr,
      lget(int64_t{0}),
      i64((off - int64_t{4096})),
      op(int64_t{124}),
      ltee(int64_t{2}),
      gget(xa_be_wasm_g_lim(nb)),
      op(int64_t{86}),
      trap_if("rt_wasm_oob_trap", mc),
      lget(int64_t{2}),
      op(int64_t{167}),
      lget(int64_t{1}),
      mem(memop, al, int64_t{4096})
    )
  );
}

/// Single-level biased-memarg store stub `(base: i64, off: i64, val: i64) -> ()` for width `nb`.
[[nodiscard]] AlVal xa_be_wasm_st_o_body(auto nb, auto memop, auto al, auto mc) {
  return al_list(
    al_list(int64_t{126}),
    xa_be_wasm_asm(
      nullptr,
      lget(int64_t{0}),
      lget(int64_t{1}),
      op(int64_t{124}),
      i64(int64_t{4096}),
      op(int64_t{125}),
      ltee(int64_t{3}),
      gget(xa_be_wasm_g_lim(nb)),
      op(int64_t{86}),
      trap_if("rt_wasm_oob_trap", mc),
      lget(int64_t{3}),
      op(int64_t{167}),
      lget(int64_t{2}),
      mem(memop, al, int64_t{4096})
    )
  );
}

/// Single-level biased-memarg indexed load stub `(base: i64, idx: i64) -> i64` with shift `sh` and offset `off`.
[[nodiscard]] AlVal xa_be_wasm_ldx_k_body(auto sh, auto off, auto nb, auto memop, auto al, auto mc) {
  const auto idx_a = [&]() -> AlVal {
    if (sh == int64_t{0}) {
      return xa_be_wasm_asm(nullptr, lget(int64_t{0}), lget(int64_t{1}), op(int64_t{124}));
    } else {
      return xa_be_wasm_asm(
        nullptr,
        lget(int64_t{0}),
        lget(int64_t{1}),
        i64(sh),
        op(int64_t{134}),
        op(int64_t{124})
      );
    }
  }();
  return al_list(
    al_list(int64_t{126}),
    xa_be_wasm_asm(
      idx_a,
      i64((off - int64_t{4096})),
      op(int64_t{124}),
      ltee(int64_t{2}),
      gget(xa_be_wasm_g_lim(nb)),
      op(int64_t{86}),
      trap_if("rt_wasm_oob_trap", mc),
      lget(int64_t{2}),
      op(int64_t{167}),
      mem(memop, al, int64_t{4096})
    )
  );
}

/// Single-level biased-memarg indexed store stub `(base: i64, idx: i64, val: i64) -> ()` with shift `sh` and offset `off`.
[[nodiscard]] AlVal xa_be_wasm_stx_k_body(auto sh, auto off, auto nb, auto memop, auto al, auto mc) {
  const auto idx_a = [&]() -> AlVal {
    if (sh == int64_t{0}) {
      return xa_be_wasm_asm(nullptr, lget(int64_t{0}), lget(int64_t{1}), op(int64_t{124}));
    } else {
      return xa_be_wasm_asm(
        nullptr,
        lget(int64_t{0}),
        lget(int64_t{1}),
        i64(sh),
        op(int64_t{134}),
        op(int64_t{124})
      );
    }
  }();
  return al_list(
    al_list(int64_t{126}),
    xa_be_wasm_asm(
      idx_a,
      i64((off - int64_t{4096})),
      op(int64_t{124}),
      ltee(int64_t{3}),
      gget(xa_be_wasm_g_lim(nb)),
      op(int64_t{86}),
      trap_if("rt_wasm_oob_trap", mc),
      lget(int64_t{3}),
      op(int64_t{167}),
      lget(int64_t{2}),
      mem(memop, al, int64_t{4096})
    )
  );
}

/// Single-level biased-memarg indexed load stub `(base: i64, idx: i64, off: i64) -> i64` with shift `sh`.
[[nodiscard]] AlVal xa_be_wasm_ldx_o_body(auto sh, auto nb, auto memop, auto al, auto mc) {
  return al_list(
    al_list(int64_t{126}),
    xa_be_wasm_asm(
      nullptr,
      lget(int64_t{0}),
      lget(int64_t{1}),
      i64(sh),
      op(int64_t{134}),
      op(int64_t{124}),
      lget(int64_t{2}),
      op(int64_t{124}),
      i64(int64_t{4096}),
      op(int64_t{125}),
      ltee(int64_t{3}),
      gget(xa_be_wasm_g_lim(nb)),
      op(int64_t{86}),
      trap_if("rt_wasm_oob_trap", mc),
      lget(int64_t{3}),
      op(int64_t{167}),
      mem(memop, al, int64_t{4096})
    )
  );
}

/// Single-level biased-memarg indexed store stub `(base: i64, idx: i64, off: i64, val: i64) -> ()` with shift `sh`.
[[nodiscard]] AlVal xa_be_wasm_stx_o_body(auto sh, auto nb, auto memop, auto al, auto mc) {
  return al_list(
    al_list(int64_t{126}),
    xa_be_wasm_asm(
      nullptr,
      lget(int64_t{0}),
      lget(int64_t{1}),
      i64(sh),
      op(int64_t{134}),
      op(int64_t{124}),
      lget(int64_t{2}),
      op(int64_t{124}),
      i64(int64_t{4096}),
      op(int64_t{125}),
      ltee(int64_t{4}),
      gget(xa_be_wasm_g_lim(nb)),
      op(int64_t{86}),
      trap_if("rt_wasm_oob_trap", mc),
      lget(int64_t{4}),
      op(int64_t{167}),
      lget(int64_t{3}),
      mem(memop, al, int64_t{4096})
    )
  );
}

/// Resolve a specialized fixed-offset indexed load stub info for `(mty, scale, const-off)`, or nil.
[[nodiscard]] AlVal xa_be_wasm_ldx_spec_stub(auto mty, auto sk, auto ok, auto mc) {
  if (al_is_null(ok)) {
    return nullptr;
  } else if ((sk == int64_t{4}) && al_equal(mty, "i32") && (ok == int64_t{11})) {
    return xa_be_wasm_fn_info("__wasm_ld32_x4_11", mc);
  } else if ((sk == int64_t{8}) &&
    (xa_be_wasm_mem_vt(mty) == int64_t{126}) &&
    (xa_be_wasm_mem_width(mty) == int64_t{8}) &&
    (ok == int64_t{11})) {
    return xa_be_wasm_fn_info("__wasm_ld64_x8_11", mc);
  } else if ((sk == int64_t{1}) && al_equal(mty, "i8") && (ok == int64_t{14})) {
    return xa_be_wasm_fn_info("__wasm_ld8_x1_14", mc);
  } else if ((sk == int64_t{1}) && al_equal(mty, "i8") && (ok == int64_t{11})) {
    return xa_be_wasm_fn_info("__wasm_ld8_x1_11", mc);
  } else {
    return nullptr;
  }
}

/// Resolve a general indexed load stub info for `(mty, scale)`, or nil.
[[nodiscard]] AlVal xa_be_wasm_ldx_gen_stub(auto mty, auto sk, auto mc) {
  if ((sk == int64_t{8}) &&
    (xa_be_wasm_mem_vt(mty) == int64_t{126}) &&
    (xa_be_wasm_mem_width(mty) == int64_t{8})) {
    return xa_be_wasm_fn_info("__wasm_ld64_x8", mc);
  } else if ((sk == int64_t{4}) && al_equal(mty, "i32")) {
    return xa_be_wasm_fn_info("__wasm_ld32_x4", mc);
  } else {
    return nullptr;
  }
}

/// Resolve a specialized fixed-offset indexed store stub info for `(mty, scale, const-off)`, or nil.
[[nodiscard]] AlVal xa_be_wasm_stx_spec_stub(auto mty, auto sk, auto ok, auto mc) {
  if (al_is_null(ok)) {
    return nullptr;
  } else if ((sk == int64_t{4}) && al_equal(mty, "i32") && (ok == int64_t{11})) {
    return xa_be_wasm_fn_info("__wasm_st32_x4_11", mc);
  } else if ((sk == int64_t{8}) &&
    (xa_be_wasm_mem_vt(mty) == int64_t{126}) &&
    (xa_be_wasm_mem_width(mty) == int64_t{8}) &&
    (ok == int64_t{11})) {
    return xa_be_wasm_fn_info("__wasm_st64_x8_11", mc);
  } else if ((sk == int64_t{1}) && al_equal(mty, "i8") && (ok == int64_t{11})) {
    return xa_be_wasm_fn_info("__wasm_st8_x1_11", mc);
  } else if ((sk == int64_t{1}) && al_equal(mty, "i8") && (ok == int64_t{19})) {
    return xa_be_wasm_fn_info("__wasm_st8_x1_19", mc);
  } else {
    return nullptr;
  }
}

/// Resolve a general indexed store stub info for `(mty, scale)`, or nil.
[[nodiscard]] AlVal xa_be_wasm_stx_gen_stub(auto mty, auto sk, auto mc) {
  if ((sk == int64_t{8}) &&
    (xa_be_wasm_mem_vt(mty) == int64_t{126}) &&
    (xa_be_wasm_mem_width(mty) == int64_t{8})) {
    return xa_be_wasm_fn_info("__wasm_st64_x8", mc);
  } else if ((sk == int64_t{4}) && al_equal(mty, "i32")) {
    return xa_be_wasm_fn_info("__wasm_st32_x4", mc);
  } else {
    return nullptr;
  }
}

/// Record a named stub entry `(tag . aux)` into `m` when `nm` is registered in `mc`.
// local
[[nodiscard]] AlVal xa_be_wasm_sp_put(auto nm, auto tag, auto aux_nm, auto mc, auto m) {
  const auto i0 = xa_be_wasm_fn_info(nm, mc);
  if (al_is_null(i0)) {
    return m;
  } else {
    const auto aux = [&]() -> AlVal {
      if (al_is_null(aux_nm)) {
        return nullptr;
      } else {
        const auto ia = xa_be_wasm_fn_info(aux_nm, mc);
        if (al_is_null(ia)) {
          return nullptr;
        } else {
          return al_nth(int64_t{0}, ia);
        }
      }
    }();
    return al_put(m, al_nth(int64_t{0}, i0), al_cons(tag, aux));
  }
}

/// Populate `__wasm_r0..15` rslot entries into stub-peephole map `m`.
// local
[[nodiscard]] AlVal xa_be_wasm_sp_rslots(auto k, auto mc, auto m) {
  if (k >= int64_t{16}) {
    return m;
  } else {
    return xa_be_wasm_sp_rslots(
      al_fx_add(k, int64_t{1}),
      mc,
      xa_be_wasm_sp_put(al_cat("__wasm_r", al_str(k)), al_sym("rslot"), nullptr, mc, m)
    );
  }
}

/// Pure leaf body for multi-value fixnum-tag + overflow check `(x: i64) -> (cmp_i32, x << 3)` (`cmp` = 82 ne or 81 eq).
[[nodiscard]] AlVal xa_be_wasm_shl3_chk_body(auto cmp) {
  return al_list(
    al_list(int64_t{126}),
    xa_be_wasm_asm(
      nullptr,
      lget(int64_t{0}),
      i64(int64_t{3}),
      op(int64_t{134}),
      ltee(int64_t{1}),
      i64(int64_t{3}),
      op(int64_t{135}),
      lget(int64_t{0}),
      op(cmp),
      lget(int64_t{1})
    )
  );
}

/// Pure leaf body for outlined tag check `(x & 7) <cmp> k` (`cmp` = 81 eq or 82 ne).
[[nodiscard]] AlVal xa_be_wasm_tag_chk_body(auto k, auto cmp) {
  return al_list(
    nullptr,
    xa_be_wasm_asm(
      nullptr,
      lget(int64_t{0}),
      i64(int64_t{7}),
      op(int64_t{131}),
      i64(k),
      op(cmp)
    )
  );
}

/// Outlined tagged-vector writability wrapper `(v: i64) -> i64`: calls `rt_w1d_vec_writable(v - 5)`.
[[nodiscard]] AlVal xa_be_wasm_vec_wr_body(auto mc) {
  const auto wi = xa_be_wasm_fn_info("rt_w1d_vec_writable", mc);
  if (al_is_null(wi)) {
    return al_list(nullptr, xa_obj_wasm_unreachable(nullptr));
  } else {
    return al_list(
      nullptr,
      xa_be_wasm_asm(
        nullptr,
        lget(int64_t{0}),
        i64(int64_t{5}),
        op(int64_t{125}),
        rcall(al_nth(int64_t{0}, wi), mc)
      )
    );
  }
}

/// Mark every peephole-synthesizable target stub in `stub-m` live in `live-seen` so `finish-prep` builds its body
/// (any stub remaining uncalled after rewriting is still dropped by `xa-obj-wasm-pp-shake` / `xa-be-wasm-shake-compact`).
// local
[[nodiscard]] AlVal xa_be_wasm_sp_live_loop(auto ks, auto stub_m, auto seen) {
  if (al_is_null(ks)) {
    return seen;
  } else {
    const auto k = al_head(ks);
    const auto v = al_get(stub_m, k);
    const auto seen1 = [&]() -> AlVal {
      if (al_is_int(v)) {
        return al_put(seen, v, true);
      } else if (al_is_pair(v) && al_is_int(al_tail(v))) {
        return al_put(seen, al_tail(v), true);
      } else {
        return seen;
      }
    }();
    return xa_be_wasm_sp_live_loop(al_tail(ks), stub_m, seen1);
  }
}

/// Return `live-seen` augmented with peephole target stubs present in `stub-m`.
[[nodiscard]] AlVal xa_be_wasm_stub_peep_live(auto stub_m, auto live_seen) {
  if (al_is_null(stub_m) || (al_len(stub_m) == int64_t{0})) {
    return live_seen;
  } else {
    return xa_be_wasm_sp_live_loop(al_map_keys(stub_m), stub_m, live_seen);
  }
}

/// Build module-level stub index map for pre-pp narrow-load, void-pro, compact tag-check, and post-coloring rslot passes.
[[nodiscard]] AlVal xa_be_wasm_stub_peep_map(auto mc) {
  const auto m0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = AlMap{};
    [[maybe_unused]] const auto _x_th_2 = xa_be_wasm_sp_put("__wasm_ld8", al_sym("ld8"), "__wasm_ld8u", mc, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_be_wasm_sp_put("__wasm_ld8_o", al_sym("ld8"), "__wasm_ld8u_o", mc, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_be_wasm_sp_put("__wasm_ld8_x1_14", al_sym("ld8"), "__wasm_ld8u_x1_14", mc, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_be_wasm_sp_put("__wasm_ld8_x1_11", al_sym("ld8"), "__wasm_ld8u_x1_11", mc, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_be_wasm_sp_put("__wasm_ld32", al_sym("ld32"), nullptr, mc, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_be_wasm_sp_put("__wasm_ld32_o", al_sym("ld32"), nullptr, mc, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_be_wasm_sp_put("__wasm_ld32_x4", al_sym("ld32"), nullptr, mc, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_be_wasm_sp_put("__wasm_ld32_x4_11", al_sym("ld32"), nullptr, mc, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_be_wasm_sp_put("__wasm_pro", al_sym("pro"), "__wasm_pro_v", mc, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_be_wasm_sp_put("__wasm_pro_ng", al_sym("pro"), "__wasm_pro_v_ng", mc, _x_th_10);
    return xa_be_wasm_sp_rslots(int64_t{0}, mc, _x_th_11);
  }();
  if (!(al_truthy(xa_be_wasm_o(mc, "compact")))) {
    return m0;
  } else {
    const auto wi = xa_be_wasm_fn_info("rt_w1d_vec_writable", mc);
    const auto vw = xa_be_wasm_fn_info("__wasm_vec_wr", mc);
    const auto m1 = al_if(((!al_is_null(wi)) && (!al_is_null(vw))), [&]() { return al_put(m0, al_sym("vec-wr"), al_cons(al_nth(int64_t{0}, wi), al_nth(int64_t{0}, vw))); }, [&]() { return m0; });
    const auto t1n = xa_be_wasm_fn_info("__wasm_tag1_ne", mc);
    const auto t1e = xa_be_wasm_fn_info("__wasm_tag1_eq", mc);
    const auto t5n = xa_be_wasm_fn_info("__wasm_tag5_ne", mc);
    const auto t5e = xa_be_wasm_fn_info("__wasm_tag5_eq", mc);
    const auto t2n = xa_be_wasm_fn_info("__wasm_tag2_ne", mc);
    const auto t2e = xa_be_wasm_fn_info("__wasm_tag2_eq", mc);
    const auto sn = xa_be_wasm_fn_info("__wasm_shl3_ovf", mc);
    const auto se = xa_be_wasm_fn_info("__wasm_shl3_ok", mc);
    const auto m2 = al_if((al_is_null(sn) || al_is_null(se)), [&]() { return m1; }, [&]() { return al_put(al_put(m1, al_sym("sh3n"), al_nth(int64_t{0}, sn)), al_sym("sh3e"), al_nth(int64_t{0}, se)); });
    return xa_be_wasm_stub_peep_map_ext(
      mc,
      [&]() -> AlVal {
        if (al_is_null(t1n) ||
          al_is_null(t1e) ||
          al_is_null(t5n) ||
          al_is_null(t5e) ||
          al_is_null(t2n) ||
          al_is_null(t2e)) {
          return m2;
        } else {
          return al_put(al_put(al_put(al_put(al_put(al_put(m2, al_sym("t1n"), al_nth(int64_t{0}, t1n)), al_sym("t1e"), al_nth(int64_t{0}, t1e)), al_sym("t5n"), al_nth(int64_t{0}, t5n)), al_sym("t5e"), al_nth(int64_t{0}, t5e)), al_sym("t2n"), al_nth(int64_t{0}, t2n)), al_sym("t2e"), al_nth(int64_t{0}, t2e));
        }
      }()
    );
  }
}

/// Fold `call __wasm_ld8*` + `i64.const 255; i64.and` -> `call __wasm_ld8u*`, drop redundant `extend{8,32}_s`, and unscale.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_stub_call(auto fi, auto ent, auto rest, auto acc) {
  const auto tag = al_head(ent);
  const auto sk1 = xa_obj_wasm_pp_skip_dbg(rest, nullptr);
  const auto r1 = al_head(sk1);
  const auto d1 = al_tail(sk1);
  const auto hit = [&]() -> AlVal {
    if (al_eq(tag, al_sym("ld8")) &&
      (!al_is_null(al_tail(ent))) &&
      al_is_pair(r1) &&
      (!al_is_pair(al_head(r1))) &&
      (al_head(r1) == int64_t{66})) {
      const auto sl = xa_be_wasm_peep_sleb(al_tail(r1), int64_t{0}, int64_t{1});
      const auto sk2 = al_if(al_equal(al_head(sl), int64_t{255}), [&]() { return xa_obj_wasm_pp_skip_dbg(al_tail(sl), d1); }, [&]() { return nullptr; });
      const auto r2 = al_if(al_is_null(sk2), [&]() { return nullptr; }, [&]() { return al_head(sk2); });
      if (al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{131})) {
        return al_list(al_tail(ent), al_tail(r2), al_tail(sk2));
      } else {
        return nullptr;
      }
    } else if (al_eq(tag, al_sym("ld8")) &&
      al_is_pair(r1) &&
      (!al_is_pair(al_head(r1))) &&
      (al_head(r1) == int64_t{194})) {
      return al_list(fi, al_tail(r1), d1);
    } else if (al_eq(tag, al_sym("ld32")) &&
      al_is_pair(r1) &&
      (!al_is_pair(al_head(r1))) &&
      (al_head(r1) == int64_t{196})) {
      return al_list(fi, al_tail(r1), d1);
    } else {
      return nullptr;
    }
  }();
  const auto nfi = al_if(al_is_null(hit), [&]() { return fi; }, [&]() { return al_nth(int64_t{0}, hit); });
  const auto after = al_if(al_is_null(hit), [&]() { return rest; }, [&]() { return al_nth(int64_t{1}, hit); });
  const auto a1 = al_if(al_is_null(hit), [&]() { return xa_obj_wasm_call(nfi, acc); }, [&]() { return xa_obj_wasm_pp_revcat(al_reverse(al_nth(int64_t{2}, hit)), xa_obj_wasm_call(nfi, acc)); });
  const auto un = xa_be_wasm_peep_narrow_unscale(after, a1);
  if (!al_is_null(un)) {
    return al_cons(al_nth(int64_t{0}, un), al_nth(int64_t{2}, un));
  } else {
    return al_cons(after, a1);
  }
}

/// Match compact `i64.const 7; i64.and; i64.const K; i64.{eq,ne}` (+ optional `i32.eqz`) -> `call __wasm_tagK_{eq,ne}`.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_tag_chk(auto rest, auto stub_m, auto acc) {
  if (al_is_null(al_get(stub_m, al_sym("t1n"))) ||
    (!(al_is_pair(rest) && (!al_is_pair(al_head(rest))) && (al_head(rest) == int64_t{7})))) {
    return nullptr;
  } else {
    const auto sk1 = xa_obj_wasm_pp_skip_dbg(al_tail(rest), nullptr);
    const auto r1 = al_head(sk1);
    if (!(al_is_pair(r1) && (!al_is_pair(al_head(r1))) && (al_head(r1) == int64_t{131}))) {
      return nullptr;
    } else {
      const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(r1), al_tail(sk1));
      const auto r2 = al_head(sk2);
      if (!(al_is_pair(r2) &&
        (!al_is_pair(al_head(r2))) &&
        (al_head(r2) == int64_t{66}) &&
        al_is_pair(al_tail(r2)) &&
        (!al_is_pair(al_head(al_tail(r2)))))) {
        return nullptr;
      } else {
        const auto k = al_head(al_tail(r2));
        const auto sk3 = xa_obj_wasm_pp_skip_dbg(al_tail(al_tail(r2)), al_tail(sk2));
        const auto r3 = al_head(sk3);
        if (!(((k == int64_t{1}) || (k == int64_t{2}) || (k == int64_t{5})) &&
          al_is_pair(r3) &&
          (!al_is_pair(al_head(r3))) &&
          ((al_head(r3) == int64_t{81}) || (al_head(r3) == int64_t{82})))) {
          return nullptr;
        } else {
          const auto op3 = al_head(r3);
          const auto sk4 = xa_obj_wasm_pp_skip_dbg(al_tail(r3), al_tail(sk3));
          const auto r4 = al_head(sk4);
          const auto inv = (al_is_pair(r4) && (!al_is_pair(al_head(r4))) && (al_head(r4) == int64_t{69}));
          const auto eqp = (al_truthy(inv) ? (op3 == int64_t{82}) : (op3 == int64_t{81}));
          const auto key = [&]() -> AlVal {
            if (k == int64_t{1}) {
              if (al_truthy(eqp)) {
                return al_sym("t1e");
              } else {
                return al_sym("t1n");
              }
            } else if (k == int64_t{5}) {
              if (al_truthy(eqp)) {
                return al_sym("t5e");
              } else {
                return al_sym("t5n");
              }
            } else {
              if (al_truthy(eqp)) {
                return al_sym("t2e");
              } else {
                return al_sym("t2n");
              }
            }
          }();
          const auto fi = al_get(stub_m, key);
          const auto after = al_if(al_truthy(inv), [&]() { return al_tail(r4); }, [&]() { return al_tail(r3); });
          const auto dbgs = al_if(al_truthy(inv), [&]() { return al_tail(sk4); }, [&]() { return al_tail(sk3); });
          return al_cons(after, xa_obj_wasm_call(fi, xa_obj_wasm_pp_revcat(al_reverse(dbgs), acc)));
        }
      }
    }
  }
}

/// Match compact `i64.const 5; i64.sub; call rt_w1d_vec_writable` -> `call __wasm_vec_wr`.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_vec_wr(auto rest, auto stub_m, auto acc) {
  const auto vw = al_get(stub_m, al_sym("vec-wr"));
  if (al_is_null(vw) ||
    (!(al_is_pair(rest) && (!al_is_pair(al_head(rest))) && (al_head(rest) == int64_t{5})))) {
    return nullptr;
  } else {
    const auto sk1 = xa_obj_wasm_pp_skip_dbg(al_tail(rest), nullptr);
    const auto r1 = al_head(sk1);
    if (!(al_is_pair(r1) && (!al_is_pair(al_head(r1))) && (al_head(r1) == int64_t{125}))) {
      return nullptr;
    } else {
      const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(r1), al_tail(sk1));
      const auto r2 = al_head(sk2);
      if (al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{16})) {
        const auto ul = xa_obj_wasm_pp_uleb(al_tail(r2), int64_t{0}, int64_t{1});
        if (al_head(ul) == al_head(vw)) {
          return al_cons(al_tail(ul), xa_obj_wasm_call(al_tail(vw), xa_obj_wasm_pp_revcat(al_reverse(al_tail(sk2)), acc)));
        } else {
          return nullptr;
        }
      } else {
        return nullptr;
      }
    }
  }
}

/// Match either `local.tee v` (`34 v`) or `local.set v; local.get v` (`33 v; 32 v`) at head of `xs`: `(list v rest dbgs)` or nil.
// local
[[nodiscard]] AlVal xa_be_wasm_match_tee(auto xs) {
  if (al_is_null(xs) || al_is_pair(al_head(xs))) {
    return nullptr;
  } else if (al_head(xs) == int64_t{34}) {
    const auto u = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    return al_list(al_head(u), al_tail(u), nullptr);
  } else if (al_head(xs) == int64_t{33}) {
    const auto u1 = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    const auto sk = xa_obj_wasm_pp_skip_dbg(al_tail(u1), nullptr);
    const auto r1 = al_head(sk);
    if (al_is_pair(r1) && (!al_is_pair(al_head(r1))) && (al_head(r1) == int64_t{32})) {
      const auto u2 = xa_obj_wasm_pp_uleb(al_tail(r1), int64_t{0}, int64_t{1});
      if (al_head(u2) == al_head(u1)) {
        return al_list(al_head(u1), al_tail(u2), al_tail(sk));
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// Match compact `tee A; i64.const 3; i64.shl; tee B; i64.const 3; i64.shr_s; lget A; i64.{eq,ne}` (+ optional `i32.eqz`)
/// -> `ltee A; call __wasm_shl3_{ok,ovf}; lset B` (`A` becomes dead and dropped by `pp-body-rw` when 1-use).
// local
[[nodiscard]] AlVal xa_be_wasm_peep_shl3_chk(auto a, auto rest, auto d0, auto stub_m, auto acc) {
  if (al_is_null(al_get(stub_m, al_sym("sh3n")))) {
    return nullptr;
  } else {
    const auto sk1 = xa_obj_wasm_pp_skip_dbg(rest, d0);
    const auto r1 = al_head(sk1);
    if (!(al_is_pair(r1) &&
      (!al_is_pair(al_head(r1))) &&
      (al_head(r1) == int64_t{66}) &&
      al_is_pair(al_tail(r1)) &&
      (!al_is_pair(al_head(al_tail(r1)))) &&
      (al_head(al_tail(r1)) == int64_t{3}))) {
      return nullptr;
    } else {
      const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(al_tail(r1)), al_tail(sk1));
      const auto r2 = al_head(sk2);
      if (!(al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{134}))) {
        return nullptr;
      } else {
        const auto sk3 = xa_obj_wasm_pp_skip_dbg(al_tail(r2), al_tail(sk2));
        const auto tb = xa_be_wasm_match_tee(al_head(sk3));
        if (al_is_null(tb) || (al_nth(int64_t{0}, tb) == a)) {
          return nullptr;
        } else {
          const auto b = al_nth(int64_t{0}, tb);
          const auto sk4 = xa_obj_wasm_pp_skip_dbg(
            al_nth(int64_t{1}, tb),
            xa_append_fast(al_nth(int64_t{2}, tb), al_tail(sk3))
          );
          const auto r4 = al_head(sk4);
          if (!(al_is_pair(r4) &&
            (!al_is_pair(al_head(r4))) &&
            (al_head(r4) == int64_t{66}) &&
            al_is_pair(al_tail(r4)) &&
            (!al_is_pair(al_head(al_tail(r4)))) &&
            (al_head(al_tail(r4)) == int64_t{3}))) {
            return nullptr;
          } else {
            const auto sk5 = xa_obj_wasm_pp_skip_dbg(al_tail(al_tail(r4)), al_tail(sk4));
            const auto r5 = al_head(sk5);
            if (!(al_is_pair(r5) && (!al_is_pair(al_head(r5))) && (al_head(r5) == int64_t{135}))) {
              return nullptr;
            } else {
              const auto sk6 = xa_obj_wasm_pp_skip_dbg(al_tail(r5), al_tail(sk5));
              const auto r6 = al_head(sk6);
              if (!(al_is_pair(r6) && (!al_is_pair(al_head(r6))) && (al_head(r6) == int64_t{32}))) {
                return nullptr;
              } else {
                const auto ua = xa_obj_wasm_pp_uleb(al_tail(r6), int64_t{0}, int64_t{1});
                const auto sk7 = al_if((al_head(ua) == a), [&]() { return xa_obj_wasm_pp_skip_dbg(al_tail(ua), al_tail(sk6)); }, [&]() { return nullptr; });
                const auto r7 = al_if(al_is_null(sk7), [&]() { return nullptr; }, [&]() { return al_head(sk7); });
                if (al_is_pair(r7) &&
                  (!al_is_pair(al_head(r7))) &&
                  ((al_head(r7) == int64_t{81}) || (al_head(r7) == int64_t{82}))) {
                  const auto op7 = al_head(r7);
                  const auto sk8 = xa_obj_wasm_pp_skip_dbg(al_tail(r7), al_tail(sk7));
                  const auto r8 = al_head(sk8);
                  const auto inv = (al_is_pair(r8) && (!al_is_pair(al_head(r8))) && (al_head(r8) == int64_t{69}));
                  const auto eqp = (al_truthy(inv) ? (op7 == int64_t{82}) : (op7 == int64_t{81}));
                  const auto fi = al_get(stub_m, (al_truthy(eqp) ? al_sym("sh3e") : al_sym("sh3n")));
                  const auto dbgs = al_if(al_truthy(inv), [&]() { return al_tail(sk8); }, [&]() { return al_tail(sk7); });
                  [[maybe_unused]] const auto _x_th_1 = acc;
                  [[maybe_unused]] const auto _x_th_2 = xa_obj_wasm_local_tee(a, _x_th_1);
                  [[maybe_unused]] const auto _x_th_3 = xa_obj_wasm_pp_revcat(al_reverse(dbgs), _x_th_2);
                  [[maybe_unused]] const auto _x_th_4 = xa_obj_wasm_call(fi, _x_th_3);
                  [[maybe_unused]] const auto _x_th_5 = xa_obj_wasm_local_set(b, _x_th_4);
                  return al_cons(al_if(al_truthy(inv), [&]() { return al_tail(r8); }, [&]() { return al_tail(r7); }), _x_th_5);
                } else {
                  return nullptr;
                }
              }
            }
          }
        }
      }
    }
  }
}

/// Pre-pp pass rewriting compact signed-load, void-prologue, tag-check (outside loops/rt), shl3-ovf, and vec-writable stubs.
// local
[[nodiscard]] AlVal xa_be_wasm_peep_stub_loop(auto xs, auto stub_m, auto outl_p, auto cstk, auto ldepth, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs))) {
    return xa_be_wasm_peep_stub_loop(
      al_tail(xs),
      stub_m,
      outl_p,
      cstk,
      ldepth,
      al_cons(al_head(xs), acc)
    );
  } else if (al_head(xs) == int64_t{16}) {
    const auto ul = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    const auto ent = al_get(stub_m, al_head(ul));
    if ((!al_is_null(ent)) &&
      (al_eq(al_head(ent), al_sym("ld8")) || al_eq(al_head(ent), al_sym("ld32")))) {
      const auto m = xa_be_wasm_peep_stub_call(al_head(ul), ent, al_tail(ul), acc);
      return xa_be_wasm_peep_stub_loop(al_head(m), stub_m, outl_p, cstk, ldepth, al_tail(m));
    } else if ((!al_is_null(ent)) && al_eq(al_head(ent), al_sym("rpair"))) {
      const auto m = xa_be_wasm_peep_rslot_pair(ent, al_tail(ul), acc);
      if (!al_is_null(m)) {
        return xa_be_wasm_peep_stub_loop(al_head(m), stub_m, outl_p, cstk, ldepth, al_tail(m));
      } else {
        return xa_be_wasm_peep_stub_loop(
          al_tail(ul),
          stub_m,
          outl_p,
          cstk,
          ldepth,
          xa_obj_wasm_call(al_head(ul), acc)
        );
      }
    } else if ((!al_is_null(ent)) && al_eq(al_head(ent), al_sym("wpair"))) {
      const auto m = xa_be_wasm_peep_wslot_pair(ent, al_tail(ul), acc);
      if (!al_is_null(m)) {
        return xa_be_wasm_peep_stub_loop(al_head(m), stub_m, outl_p, cstk, ldepth, al_tail(m));
      } else {
        return xa_be_wasm_peep_stub_loop(
          al_tail(ul),
          stub_m,
          outl_p,
          cstk,
          ldepth,
          xa_obj_wasm_call(al_head(ul), acc)
        );
      }
    } else if ((!al_is_null(ent)) && al_eq(al_head(ent), al_sym("pro")) && (!al_is_null(al_tail(ent)))) {
      const auto sk = xa_obj_wasm_pp_skip_dbg(al_tail(ul), nullptr);
      const auto r1 = al_head(sk);
      if (al_is_pair(r1) && (!al_is_pair(al_head(r1))) && (al_head(r1) == int64_t{26})) {
        return xa_be_wasm_peep_stub_loop(
          al_tail(r1),
          stub_m,
          outl_p,
          cstk,
          ldepth,
          xa_obj_wasm_pp_revcat(al_reverse(al_tail(sk)), xa_obj_wasm_call(al_tail(ent), acc))
        );
      } else {
        return xa_be_wasm_peep_stub_loop(
          al_tail(ul),
          stub_m,
          outl_p,
          cstk,
          ldepth,
          xa_obj_wasm_call(al_head(ul), acc)
        );
      }
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{16}, al_tail(xs), al_cons(int64_t{16}, acc));
      return xa_be_wasm_peep_stub_loop(al_head(cp), stub_m, outl_p, cstk, ldepth, al_tail(cp));
    }
  } else if ((al_head(xs) == int64_t{33}) || (al_head(xs) == int64_t{34})) {
    const auto ta = al_if((al_truthy(outl_p) && (ldepth == int64_t{0})), [&]() { return xa_be_wasm_match_tee(xs); }, [&]() { return nullptr; });
    const auto m = [&]() -> AlVal {
      if (al_is_null(ta)) {
        return nullptr;
      } else {
        return xa_be_wasm_peep_shl3_chk(
          al_nth(int64_t{0}, ta),
          al_nth(int64_t{1}, ta),
          al_nth(int64_t{2}, ta),
          stub_m,
          acc
        );
      }
    }();
    if (!al_is_null(m)) {
      return xa_be_wasm_peep_stub_loop(al_head(m), stub_m, outl_p, cstk, ldepth, al_tail(m));
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(al_head(xs), al_tail(xs), al_cons(al_head(xs), acc));
      return xa_be_wasm_peep_stub_loop(al_head(cp), stub_m, outl_p, cstk, ldepth, al_tail(cp));
    }
  } else if (al_head(xs) == int64_t{66}) {
    const auto m = al_or(
      al_if((al_truthy(outl_p) && (ldepth == int64_t{0})), [&]() { return xa_be_wasm_peep_tag_chk(al_tail(xs), stub_m, acc); }, [&]() { return nullptr; }),
      [&]() -> AlVal {
        return xa_be_wasm_peep_vec_wr(al_tail(xs), stub_m, acc);
      }
    );
    if (!al_is_null(m)) {
      return xa_be_wasm_peep_stub_loop(al_head(m), stub_m, outl_p, cstk, ldepth, al_tail(m));
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{66}, al_tail(xs), al_cons(int64_t{66}, acc));
      return xa_be_wasm_peep_stub_loop(al_head(cp), stub_m, outl_p, cstk, ldepth, al_tail(cp));
    }
  } else {
    const auto op = al_head(xs);
    const auto cp = xa_obj_wasm_pp_copy_imm(op, al_tail(xs), al_cons(op, acc));
    const auto cstk2 = [&]() -> AlVal {
      if (op == int64_t{3}) {
        return al_cons(true, cstk);
      } else if ((op == int64_t{2}) || (op == int64_t{4}) || (op == int64_t{6})) {
        return al_cons(nullptr, cstk);
      } else if ((op == int64_t{11}) || (op == int64_t{24})) {
        if (al_is_pair(cstk)) {
          return al_tail(cstk);
        } else {
          return nullptr;
        }
      } else {
        return cstk;
      }
    }();
    const auto ld2 = [&]() -> AlVal {
      if (op == int64_t{3}) {
        return al_fx_add(ldepth, int64_t{1});
      } else if (((op == int64_t{11}) || (op == int64_t{24})) &&
        al_is_pair(cstk) &&
        al_truthy(al_head(cstk))) {
        return al_fx_sub(ldepth, int64_t{1});
      } else {
        return ldepth;
      }
    }();
    return xa_be_wasm_peep_stub_loop(al_head(cp), stub_m, outl_p, cstk2, ld2, al_tail(cp));
  }
}

/// Run compact narrow-load / void-pro / tag-check / shl3 stub peephole on resolved forward body `xs`.
[[nodiscard]] AlVal xa_be_wasm_peep_stub_loads(auto xs, auto stub_m, auto outl_p) {
  if (al_is_null(stub_m) || (al_len(stub_m) == int64_t{0})) {
    return xs;
  } else {
    return xa_be_wasm_peep_stub_loop(xs, stub_m, outl_p, nullptr, int64_t{0}, nullptr);
  }
}

/// Drop pure-push + non-trapping unary op + `drop` (preserving `(dbg src)` markers), or return nil.
[[nodiscard]] AlVal xa_be_wasm_peep_push_drop(auto after, auto acc) {
  const auto sk1 = xa_obj_wasm_pp_skip_dbg(after, acc);
  const auto r1 = al_head(sk1);
  if (!(al_is_pair(r1) &&
    (!al_is_pair(al_head(r1))) &&
    al_truthy([&]() -> AlVal {
      const auto u = al_head(r1);
      return ((u == int64_t{69}) ||
        (u == int64_t{80}) ||
        (u == int64_t{167}) ||
        (u == int64_t{172}) ||
        (u == int64_t{173}) ||
        (u == int64_t{194}) ||
        (u == int64_t{195}) ||
        (u == int64_t{196}));
    }()))) {
    return nullptr;
  } else {
    const auto sk2 = xa_obj_wasm_pp_skip_dbg(al_tail(r1), al_tail(sk1));
    const auto r2 = al_head(sk2);
    if (al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{26})) {
      return al_cons(al_tail(r2), al_tail(sk2));
    } else {
      return nullptr;
    }
  }
}

/// Scan entry prefix (walking through leading unconditional `block <bt>` openers) for immutable-param copies.
// local
[[nodiscard]] AlVal xa_be_wasm_cf_entry_imm(auto xs, auto np, auto sc, auto tc, auto seen, auto imm) {
  if (al_is_null(xs)) {
    return imm;
  } else if (al_is_pair(al_head(xs))) {
    if (al_eq(al_head(al_head(xs)), al_sym("dbg"))) {
      return xa_be_wasm_cf_entry_imm(al_tail(xs), np, sc, tc, seen, imm);
    } else {
      return imm;
    }
  } else if (al_head(xs) == int64_t{2}) {
    const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{2}, al_tail(xs), nullptr);
    return xa_be_wasm_cf_entry_imm(al_head(cp), np, sc, tc, seen, imm);
  } else if (al_truthy(xa_obj_wasm_pp_copy_barrier_p(al_head(xs)))) {
    return imm;
  } else if (al_head(xs) == int64_t{32}) {
    const auto r1 = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    const auto v = al_head(r1);
    const auto sk = xa_obj_wasm_pp_skip_dbg(al_tail(r1), nullptr);
    const auto r2 = al_head(sk);
    if (al_is_pair(r2) && (!al_is_pair(al_head(r2))) && (al_head(r2) == int64_t{33})) {
      const auto d1 = xa_obj_wasm_pp_uleb(al_tail(r2), int64_t{0}, int64_t{1});
      const auto d = al_head(d1);
      const auto u0 = al_get(imm, v);
      const auto u = al_if(al_is_null(u0), [&]() { return v; }, [&]() { return u0; });
      if ((d >= np) &&
        (!(d == u)) &&
        al_equal(al_get(sc, d), int64_t{1}) &&
        al_is_null(al_get(tc, d)) &&
        al_is_null(al_get(seen, d)) &&
        al_is_null(al_get(sc, u)) &&
        al_is_null(al_get(tc, u))) {
        return xa_be_wasm_cf_entry_imm(
          al_tail(d1),
          np,
          sc,
          tc,
          al_put(seen, v, true),
          al_put(imm, d, u)
        );
      } else {
        return xa_be_wasm_cf_entry_imm(al_tail(d1), np, sc, tc, al_put(seen, v, true), imm);
      }
    } else {
      return xa_be_wasm_cf_entry_imm(al_tail(r1), np, sc, tc, al_put(seen, v, true), imm);
    }
  } else {
    const auto cp = xa_obj_wasm_pp_copy_imm(al_head(xs), al_tail(xs), nullptr);
    return xa_be_wasm_cf_entry_imm(al_head(cp), np, sc, tc, seen, imm);
  }
}

/// Invalidate all straight-line copy entries whose key or source equals written local `w`.
// local
[[nodiscard]] AlVal xa_be_wasm_cf_kill(auto ks, auto w, auto av) {
  if (al_is_null(ks)) {
    return av;
  } else if ((al_head(ks) == w) || (al_get(av, al_head(ks)) == w)) {
    return xa_be_wasm_cf_kill(al_tail(ks), w, al_del(av, al_head(ks)));
  } else {
    return xa_be_wasm_cf_kill(al_tail(ks), w, av);
  }
}

/// Forward straight-line local copies (including across `call`) and entry-prefix immutable-parameter aliases.
// local
[[nodiscard]] AlVal xa_be_wasm_cf_rw(auto xs, auto imm, auto av, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_is_pair(al_head(xs))) {
    return xa_be_wasm_cf_rw(al_tail(xs), imm, av, al_cons(al_head(xs), acc));
  } else if (al_head(xs) == int64_t{32}) {
    const auto r1 = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    const auto v = al_head(r1);
    const auto u0 = [&]() -> AlVal {
      const auto h = al_get(imm, v);
      if (al_is_null(h)) {
        return v;
      } else {
        return h;
      }
    }();
    const auto u = [&]() -> AlVal {
      const auto h = al_get(av, u0);
      if (al_is_null(h)) {
        return u0;
      } else {
        return h;
      }
    }();
    const auto sk = xa_obj_wasm_pp_skip_dbg(al_tail(r1), nullptr);
    const auto r2 = al_head(sk);
    if (al_is_pair(r2) &&
      (!al_is_pair(al_head(r2))) &&
      ((al_head(r2) == int64_t{33}) || (al_head(r2) == int64_t{34}))) {
      const auto op2 = al_head(r2);
      const auto d1 = xa_obj_wasm_pp_uleb(al_tail(r2), int64_t{0}, int64_t{1});
      const auto d = al_head(d1);
      const auto da = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(sk)), acc);
      if (d == u) {
        return xa_be_wasm_cf_rw(
          al_tail(d1),
          imm,
          av,
          al_if((op2 == int64_t{33}), [&]() { return da; }, [&]() { return xa_obj_wasm_local_get(u, da); })
        );
      } else {
        const auto av1 = al_put(xa_be_wasm_cf_kill(al_map_keys(av), d, av), d, u);
        const auto a1 = xa_obj_wasm_op_u(
          op2,
          d,
          xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(sk)), xa_obj_wasm_local_get(u, acc))
        );
        return xa_be_wasm_cf_rw(al_tail(d1), imm, av1, a1);
      }
    } else {
      return xa_be_wasm_cf_rw(al_tail(r1), imm, av, xa_obj_wasm_local_get(u, acc));
    }
  } else if ((al_head(xs) == int64_t{33}) || (al_head(xs) == int64_t{34})) {
    const auto r1 = xa_obj_wasm_pp_uleb(al_tail(xs), int64_t{0}, int64_t{1});
    const auto av1 = xa_be_wasm_cf_kill(al_map_keys(av), al_head(r1), av);
    return xa_be_wasm_cf_rw(al_tail(r1), imm, av1, xa_obj_wasm_op_u(al_head(xs), al_head(r1), acc));
  } else {
    const auto op = al_head(xs);
    const auto cp = xa_obj_wasm_pp_copy_imm(op, al_tail(xs), al_cons(op, acc));
    const auto av1 = al_if(al_truthy(xa_obj_wasm_pp_copy_barrier_p(op)), [&]() { return AlMap{}; }, [&]() { return av; });
    return xa_be_wasm_cf_rw(al_head(cp), imm, av1, al_tail(cp));
  }
}

/// Entry-prefix immutable-param copy propagation and straight-line basic-block copy forwarding (pre-pp).
[[nodiscard]] AlVal xa_be_wasm_peep_copy_fwd(auto xs, auto np) {
  const auto cnt = xa_be_wasm_peep_count(xs, AlMap{}, AlMap{}, AlMap{});
  const auto imm = xa_be_wasm_cf_entry_imm(
    xs,
    np,
    al_nth(int64_t{1}, cnt),
    al_nth(int64_t{2}, cnt),
    AlMap{},
    AlMap{}
  );
  return xa_be_wasm_cf_rw(xs, imm, AlMap{}, nullptr);
}

/// Swapped-operand equivalent for integer commutative/flippable binops and NaN-exact float comparisons, or -1.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_swap_op(auto op) {
  const auto i = xa_obj_wasm_pp_swap_binop(op);
  if (i >= int64_t{0}) {
    return i;
  } else if ((op == int64_t{91}) || (op == int64_t{92}) || (op == int64_t{97}) || (op == int64_t{98})) {
    return op;
  } else if ((op == int64_t{93}) || (op == int64_t{95}) || (op == int64_t{99}) || (op == int64_t{101})) {
    return al_fx_add(op, int64_t{1});
  } else if ((op == int64_t{94}) || (op == int64_t{96}) || (op == int64_t{100}) || (op == int64_t{102})) {
    return al_fx_sub(op, int64_t{1});
  } else {
    return int64_t{-1};
  }
}

/// Count `(loc 32 v)` reads across post-coloring forward stream `xs`.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_gcnt(auto xs, auto m) {
  if (al_is_null(xs)) {
    return m;
  } else if (al_is_pair(al_head(xs))) {
    const auto x = al_head(xs);
    return xa_be_wasm_pcp_gcnt(
      al_tail(xs),
      al_if((al_eq(al_head(x), al_sym("loc")) && (al_nth(int64_t{1}, x) == int64_t{32})), [&]() { return xa_obj_wasm_pp_inc(m, al_nth(int64_t{2}, x)); }, [&]() { return m; })
    );
  } else {
    return xa_be_wasm_pcp_gcnt(
      al_head(xa_obj_wasm_pp_copy_imm(al_head(xs), al_tail(xs), nullptr)),
      m
    );
  }
}

/// Match one non-writing, non-branching +1 stack push in post-coloring stream `xs` (not reading `x`): `(rest . rev)`.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_push(auto xs, auto x, auto stub_m) {
  if (al_is_null(xs)) {
    return nullptr;
  } else {
    const auto it = al_head(xs);
    if (al_is_pair(it)) {
      if (al_eq(al_head(it), al_sym("loc")) &&
        (al_nth(int64_t{1}, it) == int64_t{32}) &&
        (!(al_nth(int64_t{2}, it) == x))) {
        return al_cons(al_tail(xs), al_list(it));
      } else if (al_eq(al_head(it), al_sym("call")) &&
        (al_nth(int64_t{1}, it) == int64_t{16}) &&
        (!al_is_null(stub_m)) &&
        al_truthy([&]() -> AlVal {
          const auto e = al_get(stub_m, al_nth(int64_t{2}, it));
          return (al_is_pair(e) &&
            (al_eq(al_head(e), al_sym("rslot")) || al_eq(al_head(e), al_sym("rpair"))));
        }())) {
        return al_cons(al_tail(xs), al_list(it));
      } else {
        return nullptr;
      }
    } else if (it == int64_t{65}) {
      const auto cp = xa_obj_wasm_pp_copy_imm(int64_t{65}, al_tail(xs), al_list(int64_t{65}));
      const auto nx = xa_be_wasm_pcp_next(al_head(cp), nullptr);
      if ((!al_is_null(nx)) &&
        (!al_is_pair(al_head(al_head(nx)))) &&
        (al_head(al_head(nx)) >= int64_t{40}) &&
        (al_head(al_head(nx)) <= int64_t{53})) {
        const auto lop = al_head(al_head(nx));
        const auto a1 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx)), al_tail(cp));
        const auto cp2 = xa_obj_wasm_pp_copy_imm(lop, al_tail(al_head(nx)), al_cons(lop, a1));
        return al_cons(al_head(cp2), al_tail(cp2));
      } else {
        return al_cons(al_head(cp), al_tail(cp));
      }
    } else if ((it == int64_t{66}) || (it == int64_t{67}) || (it == int64_t{68}) || (it == int64_t{35})) {
      const auto cp = xa_obj_wasm_pp_copy_imm(it, al_tail(xs), al_list(it));
      return al_cons(al_head(cp), al_tail(cp));
    } else {
      return nullptr;
    }
  }
}

/// Match `(loc 33 x); <push>; (loc 32 x); <swap-op>` in post-coloring stream: drop `set` when 1-use, else `tee`.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_spg(auto rest, auto x, auto np, auto gcnt, auto stub_m, auto acc) {
  const auto nx1 = xa_be_wasm_pcp_next(rest, nullptr);
  if (al_is_null(nx1)) {
    return nullptr;
  } else {
    const auto p = xa_be_wasm_pcp_push(al_head(nx1), x, stub_m);
    if (al_is_null(p)) {
      return nullptr;
    } else {
      const auto nx2 = xa_be_wasm_pcp_next(al_head(p), nullptr);
      if (!((!al_is_null(nx2)) &&
        al_is_pair(al_head(al_head(nx2))) &&
        al_eq(al_head(al_head(al_head(nx2))), al_sym("loc")) &&
        (al_nth(int64_t{1}, al_head(al_head(nx2))) == int64_t{32}) &&
        (al_nth(int64_t{2}, al_head(al_head(nx2))) == x))) {
        return nullptr;
      } else {
        const auto nx3 = xa_be_wasm_pcp_next(al_tail(al_head(nx2)), nullptr);
        if (!((!al_is_null(nx3)) && (!al_is_pair(al_head(al_head(nx3)))))) {
          return nullptr;
        } else {
          const auto sw = xa_be_wasm_pcp_swap_op(al_head(al_head(nx3)));
          if (sw < int64_t{0}) {
            return nullptr;
          } else {
            const auto a0 = al_if(((x >= np) && al_equal(al_get(gcnt, x), int64_t{1})), [&]() { return acc; }, [&]() { return al_cons(al_list(al_sym("loc"), int64_t{34}, x), acc); });
            const auto a1 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx1)), a0);
            const auto a2 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(p)), a1);
            const auto a3 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx2)), a2);
            const auto a4 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx3)), a3);
            return al_cons(al_tail(al_head(nx3)), al_cons(sw, a4));
          }
        }
      }
    }
  }
}

/// Match `(const K); (loc 33 A); (const K); (loc 33 B)` -> `(const K); (loc 34 A); (loc 33 B)`.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_dup_const(auto op, auto rest, auto acc) {
  const auto cp1 = xa_obj_wasm_pp_copy_imm(op, rest, al_list(op));
  const auto nx1 = xa_be_wasm_pcp_next(al_head(cp1), nullptr);
  if (!((!al_is_null(nx1)) &&
    al_is_pair(al_head(al_head(nx1))) &&
    al_eq(al_head(al_head(al_head(nx1))), al_sym("loc")) &&
    (al_nth(int64_t{1}, al_head(al_head(nx1))) == int64_t{33}))) {
    return nullptr;
  } else {
    const auto a = al_nth(int64_t{2}, al_head(al_head(nx1)));
    const auto nx2 = xa_be_wasm_pcp_next(al_tail(al_head(nx1)), nullptr);
    if (!((!al_is_null(nx2)) &&
      (!al_is_pair(al_head(al_head(nx2)))) &&
      (al_head(al_head(nx2)) == op))) {
      return nullptr;
    } else {
      const auto cp2 = xa_obj_wasm_pp_copy_imm(op, al_tail(al_head(nx2)), al_list(op));
      const auto nx3 = al_if(al_equal(al_tail(cp1), al_tail(cp2)), [&]() { return xa_be_wasm_pcp_next(al_head(cp2), nullptr); }, [&]() { return nullptr; });
      if ((!al_is_null(nx3)) &&
        al_is_pair(al_head(al_head(nx3))) &&
        al_eq(al_head(al_head(al_head(nx3))), al_sym("loc")) &&
        (al_nth(int64_t{1}, al_head(al_head(nx3))) == int64_t{33})) {
        const auto b = al_nth(int64_t{2}, al_head(al_head(nx3)));
        const auto a1 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(cp1)), acc);
        const auto a2 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx1)), a1);
        const auto a3 = xa_be_wasm_pcp_emit_dbg(
          al_reverse(al_tail(nx2)),
          al_cons(al_list(al_sym("loc"), int64_t{34}, a), a2)
        );
        const auto a4 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx3)), a3);
        return al_cons(al_tail(al_head(nx3)), al_cons(al_list(al_sym("loc"), int64_t{33}, b), a4));
      } else {
        return nullptr;
      }
    }
  }
}

/// Match `(loc 34 A); (loc 33 B); (loc 32 A|B)` -> `(loc 34 B); (loc 34 A)` or `(loc 34 A); (loc 34 B)`.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_tee_set_get(auto a, auto rest, auto acc) {
  const auto nx1 = xa_be_wasm_pcp_next(rest, nullptr);
  if (!((!al_is_null(nx1)) &&
    al_is_pair(al_head(al_head(nx1))) &&
    al_eq(al_head(al_head(al_head(nx1))), al_sym("loc")) &&
    (al_nth(int64_t{1}, al_head(al_head(nx1))) == int64_t{33}))) {
    return nullptr;
  } else {
    const auto b = al_nth(int64_t{2}, al_head(al_head(nx1)));
    const auto nx2 = xa_be_wasm_pcp_next(al_tail(al_head(nx1)), nullptr);
    if (!((!al_is_null(nx2)) &&
      al_is_pair(al_head(al_head(nx2))) &&
      al_eq(al_head(al_head(al_head(nx2))), al_sym("loc")) &&
      (al_nth(int64_t{1}, al_head(al_head(nx2))) == int64_t{32}))) {
      return nullptr;
    } else {
      const auto c = al_nth(int64_t{2}, al_head(al_head(nx2)));
      if ((c == a) && (!(a == b))) {
        const auto a1 = xa_be_wasm_pcp_emit_dbg(
          al_reverse(al_tail(nx1)),
          al_cons(al_list(al_sym("loc"), int64_t{34}, b), acc)
        );
        const auto a2 = xa_be_wasm_pcp_emit_dbg(
          al_reverse(al_tail(nx2)),
          al_cons(al_list(al_sym("loc"), int64_t{34}, a), a1)
        );
        return al_cons(al_tail(al_head(nx2)), a2);
      } else if (c == b) {
        const auto a1 = xa_be_wasm_pcp_emit_dbg(
          al_reverse(al_tail(nx1)),
          al_cons(al_list(al_sym("loc"), int64_t{34}, a), acc)
        );
        const auto a2 = xa_be_wasm_pcp_emit_dbg(
          al_reverse(al_tail(nx2)),
          al_cons(al_list(al_sym("loc"), int64_t{34}, b), a1)
        );
        return al_cons(al_tail(al_head(nx2)), a2);
      } else {
        return nullptr;
      }
    }
  }
}

/// Match `(loc 32 S); (loc 33 A); (loc 32 S); (loc 33 B)` (`A != S`) -> `(loc 32 S); (loc 34 A); (loc 33 B)`.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_dup_get(auto s, auto rest, auto acc) {
  const auto nx1 = xa_be_wasm_pcp_next(rest, nullptr);
  if (!((!al_is_null(nx1)) &&
    al_is_pair(al_head(al_head(nx1))) &&
    al_eq(al_head(al_head(al_head(nx1))), al_sym("loc")) &&
    (al_nth(int64_t{1}, al_head(al_head(nx1))) == int64_t{33}) &&
    (!(al_nth(int64_t{2}, al_head(al_head(nx1))) == s)))) {
    return nullptr;
  } else {
    const auto a = al_nth(int64_t{2}, al_head(al_head(nx1)));
    const auto nx2 = xa_be_wasm_pcp_next(al_tail(al_head(nx1)), nullptr);
    if (!((!al_is_null(nx2)) &&
      al_is_pair(al_head(al_head(nx2))) &&
      al_eq(al_head(al_head(al_head(nx2))), al_sym("loc")) &&
      (al_nth(int64_t{1}, al_head(al_head(nx2))) == int64_t{32}) &&
      (al_nth(int64_t{2}, al_head(al_head(nx2))) == s))) {
      return nullptr;
    } else {
      const auto nx3 = xa_be_wasm_pcp_next(al_tail(al_head(nx2)), nullptr);
      if ((!al_is_null(nx3)) &&
        al_is_pair(al_head(al_head(nx3))) &&
        al_eq(al_head(al_head(al_head(nx3))), al_sym("loc")) &&
        (al_nth(int64_t{1}, al_head(al_head(nx3))) == int64_t{33})) {
        const auto b = al_nth(int64_t{2}, al_head(al_head(nx3)));
        const auto a1 = xa_be_wasm_pcp_emit_dbg(
          al_reverse(al_tail(nx1)),
          al_cons(al_list(al_sym("loc"), int64_t{32}, s), acc)
        );
        const auto a2 = xa_be_wasm_pcp_emit_dbg(
          al_reverse(al_tail(nx2)),
          al_cons(al_list(al_sym("loc"), int64_t{34}, a), a1)
        );
        const auto a3 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx3)), a2);
        return al_cons(al_tail(al_head(nx3)), al_cons(al_list(al_sym("loc"), int64_t{33}, b), a3));
      } else {
        return nullptr;
      }
    }
  }
}

/// Match surviving `i64.const 0; i64.ne` (`66 0 82`) -> `i64.eqz; i32.eqz` (or `i64.eqz` when followed by `i32.eqz`).
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_i64ne0(auto rest, auto acc) {
  if (!(al_is_pair(rest) && (!al_is_pair(al_head(rest))) && (al_head(rest) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto nx1 = xa_be_wasm_pcp_next(al_tail(rest), nullptr);
    if (!((!al_is_null(nx1)) &&
      (!al_is_pair(al_head(al_head(nx1)))) &&
      (al_head(al_head(nx1)) == int64_t{82}))) {
      return nullptr;
    } else {
      const auto a1 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx1)), al_cons(int64_t{80}, acc));
      const auto nx2 = xa_be_wasm_pcp_next(al_tail(al_head(nx1)), nullptr);
      if ((!al_is_null(nx2)) &&
        (!al_is_pair(al_head(al_head(nx2)))) &&
        (al_head(al_head(nx2)) == int64_t{69})) {
        return al_cons(al_tail(al_head(nx2)), xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx2)), a1));
      } else {
        return al_cons(al_tail(al_head(nx1)), al_cons(int64_t{69}, a1));
      }
    }
  }
}

/// Match 0-arity pure producer `p-rev` followed by `(loc 33 X); <push Y>; (loc 32 X)` (`X >= np`, 1-use) -> `<push Y>; p-rev`.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_sink_set(auto p_rev, auto after, auto np, auto gcnt, auto stub_m, auto acc) {
  const auto nx1 = xa_be_wasm_pcp_next(after, nullptr);
  if (!((!al_is_null(nx1)) &&
    al_is_pair(al_head(al_head(nx1))) &&
    al_eq(al_head(al_head(al_head(nx1))), al_sym("loc")) &&
    (al_nth(int64_t{1}, al_head(al_head(nx1))) == int64_t{33}))) {
    return nullptr;
  } else {
    const auto x = al_nth(int64_t{2}, al_head(al_head(nx1)));
    if (!((x >= np) && al_equal(al_get(gcnt, x), int64_t{1}))) {
      return nullptr;
    } else {
      const auto nx2 = xa_be_wasm_pcp_next(al_tail(al_head(nx1)), nullptr);
      if (al_is_null(nx2)) {
        return nullptr;
      } else {
        const auto py = xa_be_wasm_pcp_push(al_head(nx2), x, stub_m);
        if (al_is_null(py)) {
          return nullptr;
        } else {
          const auto nx3 = xa_be_wasm_pcp_next(al_head(py), nullptr);
          if ((!al_is_null(nx3)) &&
            al_is_pair(al_head(al_head(nx3))) &&
            al_eq(al_head(al_head(al_head(nx3))), al_sym("loc")) &&
            (al_nth(int64_t{1}, al_head(al_head(nx3))) == int64_t{32}) &&
            (al_nth(int64_t{2}, al_head(al_head(nx3))) == x)) {
            const auto a1 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx1)), acc);
            const auto a2 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx2)), a1);
            const auto a3 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(py)), a2);
            const auto a4 = xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(nx3)), a3);
            return al_cons(al_tail(al_head(nx3)), xa_be_wasm_pcp_emit_dbg(al_reverse(p_rev), a4));
          } else {
            return nullptr;
          }
        }
      }
    }
  }
}

/// Single pass of extended post-coloring peepholes over forward `(loc/call/dbg/byte)` stream `xs`.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_ext_pass(auto xs, auto np, auto gcnt, auto stub_m, auto cstk, auto acc, auto chg) {
  if (al_is_null(xs)) {
    return al_cons(acc, chg);
  } else {
    const auto x = al_head(xs);
    if (al_is_pair(x)) {
      if (al_eq(al_head(x), al_sym("loc"))) {
        const auto op = al_nth(int64_t{1}, x);
        const auto v = al_nth(int64_t{2}, x);
        const auto m = [&]() -> AlVal {
          if (op == int64_t{34}) {
            return xa_be_wasm_pcp_tee_set_get(v, al_tail(xs), acc);
          } else if (op == int64_t{33}) {
            return xa_be_wasm_pcp_spg(al_tail(xs), v, np, gcnt, stub_m, acc);
          } else if (op == int64_t{32}) {
            return al_or(
              xa_be_wasm_pcp_dup_get(v, al_tail(xs), acc),
              [&]() -> AlVal {
                return al_or(
                  xa_be_wasm_pcp_sink_set(al_list(x), al_tail(xs), np, gcnt, stub_m, acc),
                  [&]() -> AlVal {
                    return xa_be_wasm_pcp_sink2(al_list(x), al_tail(xs), np, gcnt, stub_m, acc);
                  }
                );
              }
            );
          } else {
            return nullptr;
          }
        }();
        if (!al_is_null(m)) {
          return xa_be_wasm_pcp_ext_pass(al_head(m), np, gcnt, stub_m, cstk, al_tail(m), true);
        } else {
          return xa_be_wasm_pcp_ext_pass(al_tail(xs), np, gcnt, stub_m, cstk, al_cons(x, acc), chg);
        }
      } else {
        return xa_be_wasm_pcp_ext_pass(al_tail(xs), np, gcnt, stub_m, cstk, al_cons(x, acc), chg);
      }
    } else if ((x == int64_t{65}) || (x == int64_t{66})) {
      const auto cp0 = xa_obj_wasm_pp_copy_imm(x, al_tail(xs), al_list(x));
      const auto m = al_or(
        al_if((x == int64_t{66}), [&]() { return xa_be_wasm_pcp_i64ne0(al_tail(xs), acc); }, [&]() { return nullptr; }),
        [&]() -> AlVal {
          return al_or(
            xa_be_wasm_pcp_dup_const(x, al_tail(xs), acc),
            [&]() -> AlVal {
              return al_or(
                xa_be_wasm_pcp_sink_set(al_tail(cp0), al_head(cp0), np, gcnt, stub_m, acc),
                [&]() -> AlVal {
                  return xa_be_wasm_pcp_sink2(al_tail(cp0), al_head(cp0), np, gcnt, stub_m, acc);
                }
              );
            }
          );
        }
      );
      if (!al_is_null(m)) {
        return xa_be_wasm_pcp_ext_pass(al_head(m), np, gcnt, stub_m, cstk, al_tail(m), true);
      } else {
        return xa_be_wasm_pcp_ext_pass(
          al_head(cp0),
          np,
          gcnt,
          stub_m,
          cstk,
          xa_be_wasm_pcp_emit_dbg(al_reverse(al_tail(cp0)), acc),
          chg
        );
      }
    } else if (x == int64_t{69}) {
      const auto m = xa_be_wasm_pcp_eqz(al_tail(xs), cstk, acc);
      if (!al_is_null(m)) {
        return xa_be_wasm_pcp_ext_pass(al_head(m), np, gcnt, stub_m, cstk, al_tail(m), true);
      } else {
        return xa_be_wasm_pcp_ext_pass(
          al_tail(xs),
          np,
          gcnt,
          stub_m,
          cstk,
          al_cons(int64_t{69}, acc),
          chg
        );
      }
    } else if (x == int64_t{167}) {
      const auto m = xa_be_wasm_peep_wrap_ext(al_tail(xs), acc);
      if (!al_is_null(m)) {
        return xa_be_wasm_pcp_ext_pass(
          al_nth(int64_t{0}, m),
          np,
          gcnt,
          stub_m,
          cstk,
          al_nth(int64_t{2}, m),
          true
        );
      } else {
        return xa_be_wasm_pcp_ext_pass(
          al_tail(xs),
          np,
          gcnt,
          stub_m,
          cstk,
          al_cons(int64_t{167}, acc),
          chg
        );
      }
    } else {
      const auto cp = xa_obj_wasm_pp_copy_imm(x, al_tail(xs), al_cons(x, acc));
      const auto cstk2 = [&]() -> AlVal {
        if (x == int64_t{2}) {
          return al_cons([&]() -> AlVal {
            if (al_is_pair(al_tail(xs)) &&
              (!al_is_pair(al_head(al_tail(xs)))) &&
              (al_head(al_tail(xs)) == int64_t{64})) {
              return int64_t{0};
            } else {
              return int64_t{2};
            }
          }(), cstk);
        } else if (x == int64_t{3}) {
          return al_cons([&]() -> AlVal {
            if (al_is_pair(al_tail(xs)) &&
              (!al_is_pair(al_head(al_tail(xs)))) &&
              (al_head(al_tail(xs)) == int64_t{64})) {
              return int64_t{1};
            } else {
              return int64_t{2};
            }
          }(), cstk);
        } else if ((x == int64_t{4}) || (x == int64_t{6})) {
          return al_cons(int64_t{2}, cstk);
        } else if ((x == int64_t{11}) || (x == int64_t{24})) {
          if (al_is_pair(cstk)) {
            return al_tail(cstk);
          } else {
            return nullptr;
          }
        } else {
          return cstk;
        }
      }();
      return xa_be_wasm_pcp_ext_pass(al_head(cp), np, gcnt, stub_m, cstk2, al_tail(cp), chg);
    }
  }
}

/// Fixpoint driver for extended post-coloring peepholes on reversed `crev`.
// local
[[nodiscard]] AlVal xa_be_wasm_pcp_ext_fix(auto crev, auto np, auto stub_m, auto fuel) {
  if (fuel <= int64_t{0}) {
    return crev;
  } else {
    const auto fwd = al_reverse(crev);
    const auto gcnt = xa_be_wasm_pcp_gcnt(fwd, AlMap{});
    const auto r = xa_be_wasm_pcp_ext_pass(fwd, np, gcnt, stub_m, nullptr, nullptr, nullptr);
    if (!al_truthy(al_tail(r))) {
      return al_head(r);
    } else {
      return xa_be_wasm_pcp_ext_fix(
        xa_be_wasm_post_color_peep(al_head(r)),
        np,
        stub_m,
        al_fx_sub(fuel, int64_t{1})
      );
    }
  }
}

/// Run extended post-coloring peepholes (tee-set-get, duplicate const/get stores, generalized spg, i64ne0) on `crev`.
[[nodiscard]] AlVal xa_be_wasm_pcp_ext(auto crev, auto np, auto stub_m) {
  return xa_be_wasm_pcp_ext_fix(crev, np, stub_m, int64_t{4});
}

