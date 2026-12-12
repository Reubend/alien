// [Alien pure view (cpp) | 79 fns, 0 structs | 6 effectful]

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
template <typename A, typename B> inline auto al_shr(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a))) >> (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL);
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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline bool al_string_eq_at(const std::string& s, int64_t pos, const std::string& pat) {
  if (pos < 0 || static_cast<std::size_t>(pos) + pat.size() > s.size()) return false;
  return s.compare(static_cast<std::size_t>(pos), pat.size(), pat) == 0;
}
template <typename C> inline std::string al_bytes_concat(const C& xs) {
  if constexpr (requires { xs.begin(); xs.end(); } && !std::is_same_v<std::decay_t<C>, std::string>) {
    std::string out; for (const auto& s : xs) out += al_str(s); return out;
  } else { (void)xs; return {}; }
}
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }

[[nodiscard]] AlVal xa_dwo_rd_loop(auto b, auto off, auto k, auto acc);
[[nodiscard]] AlVal xa_dwo_inl_dies(auto nodes, auto abs_map, auto pos, auto mrel1, auto acc, auto rel);
[[nodiscard]] AlVal xa_dwo_aranges_rel(auto runs, auto pos, auto acc);
[[nodiscard]] AlVal xa_dwo_zero(auto s, auto rels);
[[nodiscard]] AlVal xa_dwo_field_map(auto rels, auto m);
[[nodiscard]] AlVal xa_dwo_zero_loop(auto s, auto offs, auto m, auto pos, auto acc);
[[nodiscard]] AlVal xa_dwo_rel_runs(auto fs);
[[nodiscard]] AlVal xa_dwo_symtab_rest(auto st, auto syms, auto off, auto recs, auto spos, auto parts, auto names);
[[nodiscard]] AlVal xa_dwo_set_nth(auto xs, auto n, auto v, auto i, auto acc);
[[nodiscard]] AlVal xa_dw_patch_ehdr_n(auto h, auto shoff, auto shnum, auto shstrndx);
[[nodiscard]] AlVal xa_dwo_add_checked(auto b, auto hs, auto dbg, auto a64, auto extra);
[[nodiscard]] AlVal xa_dwo_m_leaf_d(auto b);
[[nodiscard]] AlVal xa_dwo_m_name16(auto s);
[[nodiscard]] AlVal xa_dwo_m_aranges_tuples(auto runs, auto pos, auto rel1, auto acc, auto rel);
[[nodiscard]] AlVal xa_dwo_m_push_sects(auto sects, auto acc);
[[nodiscard]] AlVal xa_dwarf_obj_macho_add_ext(auto b, auto dbg, auto sym_info, auto extra);

/// Unsigned little-endian integer of `n` bytes at `off`.
[[nodiscard]] AlVal xa_dwo_rd(auto b, auto off, auto n) {
  return xa_dwo_rd_loop(b, off, al_fx_sub(n, int64_t{1}), int64_t{0});
}

/// Accumulate bytes from the most significant one down.
[[nodiscard]] AlVal xa_dwo_rd_loop(auto b, auto off, auto k, auto acc) {
  if (k < int64_t{0}) {
    return acc;
  } else {
    return xa_dwo_rd_loop(
      b,
      off,
      al_fx_sub(k, int64_t{1}),
      al_fx_add(al_fx_mul(acc, int64_t{256}), al_at(b, al_fx_add(off, k)))
    );
  }
}

/// NUL-terminated string of `b` at `off`.
[[nodiscard]] AlVal xa_dwo_cstr_at(auto b, auto off) {
  const auto e = al_string_find(b, al_bytes_byte(int64_t{0}), off);
  return al_sub(b, off, al_if((e < int64_t{0}), [&]() { return al_len(b); }, [&]() { return e; }));
}

/// Section header `i` as `#(name type flags addr off size link info align entsize)` (name is the shstrtab offset).
[[nodiscard]] AlVal xa_dwo_shdr(auto b, auto shoff, auto i) {
  const auto h = al_fx_add(shoff, al_fx_mul(i, int64_t{64}));
  return std::vector<AlVal>{
    xa_dwo_rd(b, h, int64_t{4}),
    xa_dwo_rd(b, al_fx_add(h, int64_t{4}), int64_t{4}),
    xa_dwo_rd(b, al_fx_add(h, int64_t{8}), int64_t{8}),
    xa_dwo_rd(b, al_fx_add(h, int64_t{16}), int64_t{8}),
    xa_dwo_rd(b, al_fx_add(h, int64_t{24}), int64_t{8}),
    xa_dwo_rd(b, al_fx_add(h, int64_t{32}), int64_t{8}),
    xa_dwo_rd(b, al_fx_add(h, int64_t{40}), int64_t{4}),
    xa_dwo_rd(b, al_fx_add(h, int64_t{44}), int64_t{4}),
    xa_dwo_rd(b, al_fx_add(h, int64_t{48}), int64_t{8}),
    xa_dwo_rd(b, al_fx_add(h, int64_t{56}), int64_t{8}),
  };
}

/// All section headers of the object, in index order.
[[nodiscard]] AlVal xa_dwo_shdrs(auto b, auto shoff, auto i, auto n, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    return xa_dwo_shdrs(
      b,
      shoff,
      al_fx_add(i, int64_t{1}),
      n,
      al_cons(xa_dwo_shdr(b, shoff, i), acc)
    );
  }
}

/// Contents of a section header record ("" for SHT_NOBITS).
[[nodiscard]] AlVal xa_dwo_sec_data(auto b, auto h) {
  if (al_at_c<1>(h) == int64_t{8}) {
    return "";
  } else {
    return al_sub(b, al_at_c<4>(h), al_fx_add(al_at_c<4>(h), al_at_c<5>(h)));
  }
}

/// Names of the sections, resolved through `.shstrtab`.
[[nodiscard]] AlVal xa_dwo_sec_names(auto b, auto hs, auto stroff, auto acc) {
  if (al_is_null(hs)) {
    return al_reverse(acc);
  } else {
    return xa_dwo_sec_names(
      b,
      al_tail(hs),
      stroff,
      al_cons(xa_dwo_cstr_at(b, al_fx_add(stroff, al_at_c<0>(al_head(hs)))), acc)
    );
  }
}

/// True when the object has exactly the ten-section layout the Alien object writer emits for x86-64 (EM_X86_64) and
/// AArch64 (EM_AARCH64), optionally followed by the Wave 4A-1 `.note.alien.leaf` leaf metadata section.
[[nodiscard]] AlVal xa_dwo_layout_ok_p(auto b, auto names) {
  return al_and(
    (al_len(b) >= int64_t{64}),
    [&]() -> AlVal {
      return al_and(
        al_string_eq_at(b, int64_t{0}, al_cat(al_bytes_byte(int64_t{127}), "ELF")),
        [&]() -> AlVal {
          return al_and(
            (xa_dwo_rd(b, int64_t{16}, int64_t{2}) == int64_t{1}),
            [&]() -> AlVal {
              return al_and(
                ((xa_dwo_rd(b, int64_t{18}, int64_t{2}) == int64_t{62}) ||
                  (xa_dwo_rd(b, int64_t{18}, int64_t{2}) == int64_t{183})),
                [&]() -> AlVal {
                  return [&]() -> AlVal {
                    const auto base = al_list(
                      "",
                      ".text",
                      ".data",
                      ".bss",
                      ".rela.text",
                      ".rela.data",
                      ".symtab",
                      ".strtab",
                      ".shstrtab",
                      ".note.GNU-stack"
                    );
                    return (al_equal(names, base) ||
                      al_equal(names, xa_append_fast(base, al_list(".note.alien.leaf"))));
                  }();
                }
              );
            }
          );
        }
      );
    }
  );
}

/// Symbols of `.symtab` as `#(name info other shndx value size)` records, in index order.
[[nodiscard]] AlVal xa_dwo_syms(auto st, auto strs, auto off, auto acc) {
  if (al_fx_add(off, int64_t{24}) > al_len(st)) {
    return al_reverse(acc);
  } else {
    return xa_dwo_syms(
      st,
      strs,
      al_fx_add(off, int64_t{24}),
      al_cons(std::vector<AlVal>{
        xa_dwo_cstr_at(strs, xa_dwo_rd(st, off, int64_t{4})),
        al_at(st, al_fx_add(off, int64_t{4})),
        al_at(st, al_fx_add(off, int64_t{5})),
        xa_dwo_rd(st, al_fx_add(off, int64_t{6}), int64_t{2}),
        xa_dwo_rd(st, al_fx_add(off, int64_t{8}), int64_t{8}),
        xa_dwo_rd(st, al_fx_add(off, int64_t{16}), int64_t{8}),
      }, acc)
    );
  }
}

/// Address -> labels map of the `.text` function symbols (jump-table landing and dot labels excluded).
[[nodiscard]] AlVal xa_dwo_code_labels(auto syms, auto m) {
  if (al_is_null(syms)) {
    return m;
  } else {
    const auto s = al_head(syms);
    return xa_dwo_code_labels(
      al_tail(syms),
      [&]() -> AlVal {
        if (((al_at_c<1>(s) & int64_t{15}) == int64_t{2}) &&
          (al_at_c<3>(s) == int64_t{1}) &&
          al_truthy(xa_dw_fn_label_p(al_at_c<0>(s)))) {
          return al_put(m, al_at_c<4>(s), al_cons(al_at_c<0>(s), al_get(m, al_at_c<4>(s))));
        } else {
          return m;
        }
      }()
    );
  }
}

/// fid -> source name map from the `xen_<fid>` name strings in `.data`.
[[nodiscard]] AlVal xa_dwo_fid_names(auto syms, auto data, auto m) {
  if (al_is_null(syms)) {
    return m;
  } else {
    const auto s = al_head(syms);
    const auto fid = al_if(((al_at_c<3>(s) == int64_t{2}) && al_truthy(xa_dw_prefix_p(al_at_c<0>(s), "xen_"))), [&]() { return xa_dw_digits(al_at_c<0>(s), int64_t{4}); }, [&]() { return nullptr; });
    return xa_dwo_fid_names(
      al_tail(syms),
      data,
      al_if((al_truthy(fid) && (al_at_c<4>(s) < al_len(data))), [&]() { return al_put(m, fid, xa_dwo_cstr_at(data, al_at_c<4>(s))); }, [&]() { return m; })
    );
  }
}

/// Names of all symbols, for the lambda-owner scan.
[[nodiscard]] AlVal xa_dwo_sym_names(auto syms, auto acc) {
  if (al_is_null(syms)) {
    return acc;
  } else {
    return xa_dwo_sym_names(al_tail(syms), al_cons(al_at_c<0>(al_head(syms)), acc));
  }
}

/// Split `xdbg_*` debug labels out of an ObjBundle's `locals` symbol list: returns `(clean-bundle . xdbg-tbl)`
/// where `xdbg-tbl` maps each `xdbg_*` label name to its `.text` offset. Non-`-g` bundles have no `xdbg_*` labels.
[[nodiscard]] AlVal xa_dwo_split_xdbg_locals(auto locals, auto keep, auto tbl) {
  if (al_is_null(locals)) {
    return al_cons(al_reverse(keep), tbl);
  } else {
    const auto s = al_head(locals);
    const auto nm = xa_obj_sym_name(s);
    if (al_is_str(nm) && al_truthy(xa_dw_prefix_p(nm, "xdbg_"))) {
      return xa_dwo_split_xdbg_locals(al_tail(locals), keep, al_put(tbl, nm, xa_obj_sym_off(s)));
    } else {
      return xa_dwo_split_xdbg_locals(al_tail(locals), al_cons(s, keep), tbl);
    }
  }
}

/// Return `(clean-bundle . xdbg-tbl)` with all `xdbg_*` symbols moved out of `bundle`'s `locals` list.
[[nodiscard]] AlVal xa_dwo_split_xdbg_bundle(auto bundle) {
  const auto sp = xa_dwo_split_xdbg_locals(xa_obj_b_locals(bundle), nullptr, AlMap{});
  if (al_len(al_tail(sp)) == int64_t{0}) {
    return al_cons(bundle, al_tail(sp));
  } else {
    return al_cons(xa_dwo_set_nth(bundle, int64_t{12}, al_head(sp), int64_t{0}, nullptr), al_tail(sp));
  }
}

/// Parameter DIEs with `DW_FORM_strp` and optional `.debug_loc` / `.debug_str` relocations (`elf-rel` true for
/// ELF64/COFF, nil for Mach-O 64): returns `#(bytes st1 rels1)`.
[[nodiscard]] AlVal xa_dwo_param_dies(auto ps, auto ty_map, auto pos, auto elf_rel, auto st, auto acc, auto rel) {
  if (al_is_null(ps)) {
    return std::vector<AlVal>{xa_dw_join(al_reverse(acc)), st, rel};
  } else {
    const auto p = al_head(ps);
    const auto sr = xa_dw_strtab_add(al_head(p), st);
    const auto ty = xa_dw_param_ty(p, ty_map);
    const auto lo = xa_dw_param_loc(p);
    const auto has_loc = (!al_is_null(lo));
    const auto die = al_if(al_truthy(has_loc), [&]() { return xa_dw_join(al_list(xa_dw_u8(int64_t{5}), xa_dw_u32(al_head(sr)), xa_dw_u32(ty), xa_dw_u32(lo))); }, [&]() { return xa_dw_join(al_list(xa_dw_u8(int64_t{6}), xa_dw_u32(al_head(sr)), xa_dw_u32(ty))); });
    const auto rel0 = al_if(al_truthy(elf_rel), [&]() { return al_cons(al_list(al_fx_add(pos, int64_t{1}), int64_t{10}, al_sym("str"), al_head(sr)), rel); }, [&]() { return rel; });
    const auto rel1 = al_if((al_truthy(elf_rel) && al_truthy(has_loc)), [&]() { return al_cons(al_list(al_fx_add(pos, int64_t{9}), int64_t{10}, al_sym("loc"), lo), rel0); }, [&]() { return rel0; });
    return xa_dwo_param_dies(
      al_tail(ps),
      ty_map,
      al_fx_add(pos, al_len(die)),
      elf_rel,
      al_tail(sr),
      al_cons(die, acc),
      rel1
    );
  }
}

/// Local variable DIEs with `DW_FORM_strp`, optional `.debug_loc`, `.debug_str`, and `DW_TAG_lexical_block`
/// `low_pc` relocations: returns `#(bytes st1 rels1)`.
[[nodiscard]] AlVal xa_dwo_var_dies(auto vs, auto ty_map, auto pos, auto elf_rel, auto mrel1, auto st, auto acc, auto rel) {
  if (al_is_null(vs)) {
    return std::vector<AlVal>{xa_dw_join(al_reverse(acc)), st, rel};
  } else {
    const auto v = al_head(vs);
    const auto sr = xa_dw_strtab_add(al_at_c<0>(v), st);
    const auto ty0 = al_get(ty_map, al_at_c<3>(v));
    const auto ty = al_if(al_is_int(ty0), [&]() { return ty0; }, [&]() { return al_get(ty_map, "val"); });
    const auto file = al_if((al_at_c<1>(v) > int64_t{0}), [&]() { return al_at_c<1>(v); }, [&]() { return int64_t{1}; });
    const auto line = al_if((al_at_c<2>(v) > int64_t{0}), [&]() { return al_at_c<2>(v); }, [&]() { return int64_t{1}; });
    const auto expr = al_at_c<5>(v);
    const auto vdie = [&]() -> AlVal {
      if (al_is_str(expr)) {
        return xa_dw_join(
          al_list(
            xa_dw_u8(int64_t{9}),
            xa_dw_u32(al_head(sr)),
            xa_dw_uleb(file),
            xa_dw_uleb(line),
            xa_dw_u32(ty),
            xa_dw_uleb(al_len(expr)),
            expr
          )
        );
      } else {
        return xa_dw_join(
          al_list(
            xa_dw_u8(int64_t{8}),
            xa_dw_u32(al_head(sr)),
            xa_dw_uleb(file),
            xa_dw_uleb(line),
            xa_dw_u32(ty),
            xa_dw_u32(al_at_c<4>(v))
          )
        );
      }
    }();
    const auto blk_p = al_and((al_len(v) > int64_t{8}), [&]() -> AlVal { return al_at_c<6>(v); });
    const auto vpos = al_if(al_truthy(blk_p), [&]() { return al_fx_add(pos, int64_t{13}); }, [&]() { return pos; });
    const auto die = [&]() -> AlVal {
      if (al_truthy(blk_p)) {
        return xa_dw_join(
          al_list(
            xa_dw_u8(int64_t{13}),
            xa_dw_u64(al_at_c<7>(v)),
            xa_dw_u32(al_fx_sub(al_at_c<8>(v), al_at_c<7>(v))),
            vdie,
            xa_dw_u8(int64_t{0})
          )
        );
      } else {
        return vdie;
      }
    }();
    const auto rel0 = al_if(al_truthy(blk_p), [&]() { return al_cons(al_if(al_is_null(mrel1), [&]() { return al_list(al_fx_add(pos, int64_t{1}), int64_t{1}, al_sym("text"), al_at_c<7>(v)); }, [&]() { return al_cons(al_fx_add(pos, int64_t{1}), mrel1); }), rel); }, [&]() { return rel; });
    const auto rel1 = al_if(al_truthy(elf_rel), [&]() { return al_cons(al_list(al_fx_add(vpos, int64_t{1}), int64_t{10}, al_sym("str"), al_head(sr)), rel0); }, [&]() { return rel0; });
    const auto rel2 = [&]() -> AlVal {
      if (al_truthy(elf_rel) && (!al_is_str(expr))) {
        return al_cons(al_list(
          al_fx_add(vpos, al_fx_sub(al_len(vdie), int64_t{4})),
          int64_t{10},
          al_sym("loc"),
          al_at_c<4>(v)
        ), rel1);
      } else {
        return rel1;
      }
    }();
    return xa_dwo_var_dies(
      al_tail(vs),
      ty_map,
      al_fx_add(pos, al_len(die)),
      elf_rel,
      mrel1,
      al_tail(sr),
      al_cons(die, acc),
      rel2
    );
  }
}

/// Mutual helper for nested `DW_TAG_inlined_subroutine` DIEs with relocations (`mrel1` non-nil for Mach-O 64).
[[nodiscard]] AlVal xa_dwo_inl_dies_kids(auto kids, auto abs_map, auto pos, auto mrel1, auto rel) {
  return xa_dwo_inl_dies(kids, abs_map, pos, mrel1, nullptr, rel);
}

/// `DW_TAG_inlined_subroutine` DIEs with `DW_AT_low_pc` relocations (ELF64 when `mrel1` is nil, Mach-O 64 otherwise).
[[nodiscard]] AlVal xa_dwo_inl_dies(auto nodes, auto abs_map, auto pos, auto mrel1, auto acc, auto rel) {
  if (al_is_null(nodes)) {
    return al_cons(xa_dw_join(al_reverse(acc)), rel);
  } else {
    const auto nd = al_head(nodes);
    const auto aoff = al_get(abs_map, al_at_c<0>(nd));
    const auto kids = al_at_c<5>(nd);
    const auto cf = al_if((al_at_c<1>(nd) > int64_t{0}), [&]() { return al_at_c<1>(nd); }, [&]() { return int64_t{1}; });
    const auto cl = al_if((al_at_c<2>(nd) > int64_t{0}), [&]() { return al_at_c<2>(nd); }, [&]() { return int64_t{1}; });
    const auto lo = al_at_c<3>(nd);
    const auto hi = al_at_c<4>(nd);
    if ((!al_is_int(aoff)) || (lo >= hi)) {
      return xa_dwo_inl_dies(al_tail(nodes), abs_map, pos, mrel1, acc, rel);
    } else {
      const auto head = xa_dw_join(
        al_list(
          xa_dw_u8((al_is_null(kids) ? int64_t{11} : int64_t{12})),
          xa_dw_u32(aoff),
          xa_dw_u64(lo),
          xa_dw_u32(al_fx_sub(hi, lo)),
          xa_dw_uleb(cf),
          xa_dw_uleb(cl)
        )
      );
      const auto lp = al_fx_add(pos, int64_t{5});
      const auto rel1 = al_cons(al_if(al_is_null(mrel1), [&]() { return al_list(lp, int64_t{1}, al_sym("text"), lo); }, [&]() { return al_cons(lp, mrel1); }), rel);
      const auto kr = al_if(al_is_null(kids), [&]() { return al_cons("", rel1); }, [&]() { return xa_dwo_inl_dies_kids(kids, abs_map, al_fx_add(pos, al_len(head)), mrel1, rel1); });
      const auto die = al_if(al_is_null(kids), [&]() { return head; }, [&]() { return xa_dw_join(al_list(head, al_head(kr), xa_dw_u8(int64_t{0}))); });
      return xa_dwo_inl_dies(
        al_tail(nodes),
        abs_map,
        al_fx_add(pos, al_len(die)),
        mrel1,
        al_cons(die, acc),
        al_tail(kr)
      );
    }
  }
}

/// Subprogram DIEs of the records from DIE offset `pos` with optional children (`pm`, `vm`, `inlm`), threading
/// `.debug_str` builder `st`: returns `#(bytes-list st1 rels1)`.
[[nodiscard]] AlVal xa_dwo_dies(auto fs, auto pm, auto vm, auto inlm, auto ty_map, auto abs_map, auto pos, auto mrel1, auto st, auto parts, auto rel) {
  if (al_is_null(fs)) {
    return std::vector<AlVal>{al_reverse(parts), st, rel};
  } else {
    const auto f = al_head(fs);
    const auto elf_rel = al_is_null(mrel1);
    const auto has_line = (al_at_c<5>(f) > int64_t{0});
    const auto ps = al_if((al_truthy(has_line) && al_is_map(pm)), [&]() { return al_get(pm, al_at_c<0>(f)); }, [&]() { return nullptr; });
    const auto vs = al_if((al_truthy(has_line) && al_is_map(vm)), [&]() { return al_get(vm, al_at_c<0>(f)); }, [&]() { return nullptr; });
    const auto inls = al_if((al_truthy(has_line) && al_is_map(inlm)), [&]() { return al_get(inlm, al_at_c<0>(f)); }, [&]() { return nullptr; });
    const auto lp = al_fx_add(int64_t{5}, al_if(al_truthy(has_line), [&]() { return al_fx_add(al_len(xa_dw_uleb(al_at_c<4>(f))), al_len(xa_dw_uleb(al_at_c<5>(f)))); }, [&]() { return int64_t{0}; }));
    const auto r0 = al_cons(al_if(al_truthy(elf_rel), [&]() { return al_list(al_fx_add(pos, lp), int64_t{1}, al_sym("text"), al_at_c<0>(f)); }, [&]() { return al_cons(al_fx_add(pos, lp), mrel1); }), rel);
    if (al_is_null(ps) && al_is_null(vs) && al_is_null(inls)) {
      const auto dr = xa_dw_subprogram_die(f, st);
      const auto die = al_head(dr);
      const auto r1 = [&]() -> AlVal {
        if (al_truthy(elf_rel)) {
          return al_cons(al_list(
            al_fx_add(pos, int64_t{1}),
            int64_t{10},
            al_sym("str"),
            xa_dwo_rd(die, int64_t{1}, int64_t{4})
          ), r0);
        } else {
          return r0;
        }
      }();
      return xa_dwo_dies(
        al_tail(fs),
        pm,
        vm,
        inlm,
        ty_map,
        abs_map,
        al_fx_add(pos, al_len(die)),
        mrel1,
        al_tail(dr),
        al_cons(die, parts),
        r1
      );
    } else {
      const auto sr = xa_dw_strtab_add(al_at_c<2>(f), st);
      const auto hdr = xa_dw_join(
        al_list(
          xa_dw_u8(int64_t{4}),
          xa_dw_u32(al_head(sr)),
          xa_dw_uleb(al_at_c<4>(f)),
          xa_dw_uleb(al_at_c<5>(f)),
          xa_dw_u64(al_at_c<0>(f)),
          xa_dw_u32(al_fx_sub(al_at_c<1>(f), al_at_c<0>(f))),
          xa_dw_u8(int64_t{1}),
          xa_dw_u8(int64_t{156})
        )
      );
      const auto r1 = al_if(al_truthy(elf_rel), [&]() { return al_cons(al_list(al_fx_add(pos, int64_t{1}), int64_t{10}, al_sym("str"), al_head(sr)), r0); }, [&]() { return r0; });
      const auto p1 = al_fx_add(pos, al_len(hdr));
      const auto pr = al_if(al_is_null(ps), [&]() { return std::vector<AlVal>{"", al_tail(sr), r1}; }, [&]() { return xa_dwo_param_dies(ps, ty_map, p1, elf_rel, al_tail(sr), nullptr, r1); });
      const auto p2 = al_fx_add(p1, al_len(al_at_c<0>(pr)));
      const auto vs1 = al_if(al_is_null(vs), [&]() { return nullptr; }, [&]() { return xa_dw_filter_var_blocks(vs, xa_dw_inl_ranges(inls, nullptr), nullptr); });
      const auto vr = [&]() -> AlVal {
        if (al_is_null(vs1)) {
          return std::vector<AlVal>{"", al_at_c<1>(pr), al_at_c<2>(pr)};
        } else {
          return xa_dwo_var_dies(
            vs1,
            ty_map,
            p2,
            elf_rel,
            mrel1,
            al_at_c<1>(pr),
            nullptr,
            al_at_c<2>(pr)
          );
        }
      }();
      const auto p3 = al_fx_add(p2, al_len(al_at_c<0>(vr)));
      const auto ir = al_if(al_is_null(inls), [&]() { return al_cons("", al_at_c<2>(vr)); }, [&]() { return xa_dwo_inl_dies(inls, abs_map, p3, mrel1, nullptr, al_at_c<2>(vr)); });
      const auto die = xa_dw_join(al_list(hdr, al_at_c<0>(pr), al_at_c<0>(vr), al_head(ir), xa_dw_u8(int64_t{0})));
      return xa_dwo_dies(
        al_tail(fs),
        pm,
        vm,
        inlm,
        ty_map,
        abs_map,
        al_fx_add(pos, al_len(die)),
        mrel1,
        al_at_c<1>(vr),
        al_cons(die, parts),
        al_tail(ir)
      );
    }
  }
}

/// One compile unit at `.debug_info` offset `base`, threading `.debug_str` builder `st`: returns `#(bytes st1 relocs)`,
/// with relocations for the abbreviation offset, CU strings, CU base address, range list, line program, and optional
/// params/locals/inlines/structs (`uext`).
[[nodiscard]] AlVal xa_dwo_cu_info(auto fs, auto name, auto comp_dir, auto ranges_off, auto line_off, auto base, auto uext, auto st) {
  const auto sp0 = xa_dw_strtab_add(xa_dw_producer(), st);
  const auto sp1 = xa_dw_strtab_add(name, al_tail(sp0));
  const auto sp2 = xa_dw_strtab_add(comp_dir, al_tail(sp1));
  const auto cu_base = al_fx_add(base, int64_t{11});
  const auto lowpc = al_fx_add(cu_base, int64_t{15});
  const auto cu = xa_dw_join(
    al_list(
      xa_dw_u8(int64_t{1}),
      xa_dw_u32(al_head(sp0)),
      xa_dw_u16(xa_dw_lang()),
      xa_dw_u32(al_head(sp1)),
      xa_dw_u32(al_head(sp2)),
      xa_dw_u64(int64_t{0}),
      xa_dw_u32(ranges_off),
      xa_dw_u32(line_off)
    )
  );
  const auto pm = al_if(al_is_vec(uext), [&]() { return al_at_c<0>(uext); }, [&]() { return nullptr; });
  const auto vm = al_if(al_is_vec(uext), [&]() { return al_at_c<1>(uext); }, [&]() { return nullptr; });
  const auto inlm = al_if(al_is_vec(uext), [&]() { return al_at_c<2>(uext); }, [&]() { return nullptr; });
  const auto lmap = al_if(al_is_vec(uext), [&]() { return al_at_c<3>(uext); }, [&]() { return nullptr; });
  const auto structs = al_if((al_is_vec(uext) && (al_len(uext) > int64_t{6})), [&]() { return al_at_c<6>(uext); }, [&]() { return nullptr; });
  const auto off0 = al_fx_add(cu_base, al_len(cu));
  const auto cu_off0 = al_fx_add(int64_t{11}, al_len(cu));
  const auto need_bt = ((!al_is_null(structs)) ||
    (al_is_map(pm) && (al_len(pm) > int64_t{0})) ||
    (al_is_map(vm) && (al_len(vm) > int64_t{0})));
  const auto bt = al_if(al_truthy(need_bt), [&]() { return xa_dw_base_types_st(cu_off0, off0, al_tail(sp2), true, nullptr); }, [&]() { return std::vector<AlVal>{"", AlMap{}, al_tail(sp2), nullptr}; });
  const auto bt_len = al_len(al_at_c<0>(bt));
  const auto cu_off1 = al_fx_add(cu_off0, bt_len);
  const auto off1 = al_fx_add(off0, bt_len);
  const auto st_ty = [&]() -> AlVal {
    if (al_is_null(structs)) {
      return std::vector<AlVal>{"", al_at_c<1>(bt), al_at_c<2>(bt), al_at_c<3>(bt)};
    } else {
      return xa_dw_struct_types_st(
        structs,
        al_at_c<1>(bt),
        cu_off1,
        off1,
        int64_t{8},
        al_at_c<2>(bt),
        true,
        al_at_c<3>(bt),
        nullptr
      );
    }
  }();
  const auto st_len = al_len(al_at_c<0>(st_ty));
  const auto cu_off2 = al_fx_add(cu_off1, st_len);
  const auto off2 = al_fx_add(off1, st_len);
  const auto callees = al_if((al_is_map(inlm) && (al_len(inlm) > int64_t{0})), [&]() { return xa_dw_all_inl_callees(xa_dwc_isort(al_map_keys(inlm)), inlm, AlMap{}, nullptr); }, [&]() { return nullptr; });
  const auto ab = [&]() -> AlVal {
    if (al_is_null(callees)) {
      return std::vector<AlVal>{"", AlMap{}, al_at_c<2>(st_ty), al_at_c<3>(st_ty)};
    } else {
      return xa_dw_abstract_subs_st(
        callees,
        lmap,
        cu_off2,
        off2,
        al_at_c<2>(st_ty),
        true,
        al_at_c<3>(st_ty),
        nullptr,
        AlMap{}
      );
    }
  }();
  const auto dies = xa_dwo_dies(
    fs,
    pm,
    vm,
    inlm,
    al_at_c<1>(st_ty),
    al_at_c<1>(ab),
    al_fx_add(off2, al_len(al_at_c<0>(ab))),
    nullptr,
    al_at_c<2>(ab),
    nullptr,
    al_at_c<3>(ab)
  );
  const auto body = xa_dw_join(al_cons(cu, al_cons(al_at_c<0>(bt), al_cons(al_at_c<0>(st_ty), al_cons(al_at_c<0>(ab), al_append(al_at_c<0>(dies), al_list(xa_dw_u8(int64_t{0}))))))));
  const auto hdr = xa_dw_join(al_list(xa_dw_u16(int64_t{4}), xa_dw_u32(int64_t{0}), xa_dw_u8(int64_t{8})));
  const auto head_rels = al_list(
    al_list(al_fx_add(base, int64_t{6}), int64_t{10}, al_sym("abbrev"), int64_t{0}),
    al_list(al_fx_add(cu_base, int64_t{1}), int64_t{10}, al_sym("str"), al_head(sp0)),
    al_list(al_fx_add(cu_base, int64_t{7}), int64_t{10}, al_sym("str"), al_head(sp1)),
    al_list(al_fx_add(cu_base, int64_t{11}), int64_t{10}, al_sym("str"), al_head(sp2)),
    al_list(lowpc, int64_t{1}, al_sym("text"), int64_t{0}),
    al_list(al_fx_add(lowpc, int64_t{8}), int64_t{10}, al_sym("ranges"), ranges_off),
    al_list(al_fx_add(lowpc, int64_t{12}), int64_t{10}, al_sym("line"), line_off)
  );
  return std::vector<AlVal>{
    xa_dw_join(al_list(xa_dw_u32(al_fx_add(al_len(hdr), al_len(body))), hdr, body)),
    al_at_c<1>(dies),
    al_append(head_rels, al_at_c<2>(dies)),
  };
}

/// One compile unit at `.debug_info` offset `base` with optional parameter map `pm`.
[[nodiscard]] AlVal xa_dwo_cu_info_pm(auto fs, auto name, auto comp_dir, auto ranges_off, auto line_off, auto base, auto pm) {
  const auto r = xa_dwo_cu_info(
    fs,
    name,
    comp_dir,
    ranges_off,
    line_off,
    base,
    al_if(al_is_null(pm), [&]() { return nullptr; }, [&]() { return std::vector<AlVal>{pm, nullptr, nullptr, nullptr, "", nullptr, nullptr}; }),
    xa_dw_strtab_new()
  );
  return al_cons(al_at_c<0>(r), al_at_c<2>(r));
}

/// Line-program rows with relocations: like `xa-dw-line-rows`, tracking byte position `pos` so every sequence
/// start's address operand gets a `.text` relocation, and emitting statement rows `ss` when present.
[[nodiscard]] AlVal xa_dwo_line_rows(auto fs, auto ss, auto st, auto pos, auto acc, auto rel) {
  if (al_is_null(fs) && al_is_null(st)) {
    return al_cons(acc, rel);
  } else if (al_is_null(fs) ||
    (al_at_c<5>(al_head(fs)) == int64_t{0}) ||
    (al_is_pair(st) && (!(al_nth(int64_t{3}, st) == al_at_c<0>(al_head(fs)))))) {
    if (al_is_null(st)) {
      return xa_dwo_line_rows(al_tail(fs), ss, nullptr, pos, acc, rel);
    } else {
      const auto c = xa_dw_line_close(st);
      return xa_dwo_line_rows(fs, ss, nullptr, al_fx_add(pos, al_len(c)), al_cons(c, acc), rel);
    }
  } else {
    const auto f = al_head(fs);
    const auto row = xa_dw_line_row(f, st);
    const auto rel1 = al_if(al_is_null(st), [&]() { return al_cons(al_list(al_fx_add(pos, int64_t{3}), int64_t{1}, al_sym("text"), al_at_c<0>(f)), rel); }, [&]() { return rel; });
    const auto pos1 = al_fx_add(pos, al_len(row));
    const auto st1 = al_list(al_at_c<0>(f), al_at_c<4>(f), al_at_c<5>(f), al_at_c<1>(f));
    const auto sr = [&]() -> AlVal {
      if (al_is_null(ss)) {
        return al_list(nullptr, st1, nullptr);
      } else {
        return xa_dw_stmt_rows(
          xa_dw_rows_from(ss, al_fx_add(al_at_c<0>(f), int64_t{1})),
          al_at_c<1>(f),
          st1,
          nullptr
        );
      }
    }();
    const auto sbytes = al_if(al_is_null(al_nth(int64_t{2}, sr)), [&]() { return ""; }, [&]() { return xa_dw_join(al_reverse(al_nth(int64_t{2}, sr))); });
    return xa_dwo_line_rows(
      al_tail(fs),
      al_head(sr),
      al_head(al_tail(sr)),
      al_fx_add(pos1, al_len(sbytes)),
      al_if((al_len(sbytes) > int64_t{0}), [&]() { return al_cons(sbytes, al_cons(row, acc)); }, [&]() { return al_cons(row, acc); }),
      rel1
    );
  }
}

/// One line program at `.debug_line` offset `base` (the `xa-dw-line` layout): `(bytes . relocs)`.
[[nodiscard]] AlVal xa_dwo_line(auto fs, auto paths, auto ss, auto base) {
  const auto fixed = xa_dwc_bytes(
    al_reverse(al_list(
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{251},
      int64_t{14},
      int64_t{13},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0}
    ))
  );
  const auto hrest = al_cat(fixed, xa_dw_line_files(paths, nullptr));
  const auto rows = xa_dwo_line_rows(
    fs,
    ss,
    nullptr,
    al_fx_add(al_fx_add(base, int64_t{10}), al_len(hrest)),
    nullptr,
    nullptr
  );
  const auto prog = xa_dw_join(al_reverse(al_head(rows)));
  const auto after_len = xa_dw_join(al_list(xa_dw_u16(int64_t{4}), xa_dw_u32(al_len(hrest)), hrest, prog));
  return al_cons(al_cat(xa_dw_u32(al_len(after_len)), after_len), al_tail(rows));
}

/// One `.debug_aranges` set at offset `base` for the CU at `.debug_info` offset `cu-off`: `(bytes . relocs)`.
[[nodiscard]] AlVal xa_dwo_aranges(auto runs, auto cu_off, auto base) {
  return al_cons(xa_dw_aranges(runs, cu_off), al_cons(al_list(al_fx_add(base, int64_t{6}), int64_t{10}, al_sym("info"), cu_off), xa_dwo_aranges_rel(runs, al_fx_add(base, int64_t{16}), nullptr)));
}

/// `.text` relocations of the aranges tuple addresses from offset `pos`.
[[nodiscard]] AlVal xa_dwo_aranges_rel(auto runs, auto pos, auto acc) {
  if (al_is_null(runs)) {
    return acc;
  } else {
    return xa_dwo_aranges_rel(
      al_tail(runs),
      al_fx_add(pos, int64_t{16}),
      al_cons(al_list(pos, int64_t{1}, al_sym("text"), al_head(al_head(runs))), acc)
    );
  }
}

/// Relocations of `.debug_frame` from the builder's `(field-offset . code-offset)` list: each FDE's CIE pointer
/// (into `.debug_frame`) and initial location (into `.text`).
[[nodiscard]] AlVal xa_dwo_frame_rel(auto locs, auto acc) {
  if (al_is_null(locs)) {
    return acc;
  } else {
    const auto l = al_head(locs);
    return xa_dwo_frame_rel(
      al_tail(locs),
      al_cons(al_list(al_fx_sub(al_head(l), int64_t{4}), int64_t{10}, al_sym("frame"), int64_t{0}), al_cons(al_list(al_head(l), int64_t{1}, al_sym("text"), al_tail(l)), acc))
    );
  }
}

/// The DWARF sections of the program CU (`ufs`, `usrcs`, `comp-dir`) and the runtime CU (`rfs`, `rsrcs`,
/// `rt-comp-dir`) with their relocations: `#(info info-rel line line-rel ranges aranges aranges-rel)`.
/// Byte-string half of a `(bytes . relocs)` pair, narrowed for XAO1 unit compilation.
[[nodiscard]] AlVal xa_dwo_bytes(auto p) {
  const auto s = al_head(p);
  if (al_is_str(s)) {
    return s;
  } else {
    return "";
  }
}

[[nodiscard]] AlVal xa_dwo_debug_sections(auto ufs, auto uss, auto uext, auto usrcs, auto rfs, auto rsrcs, auto comp_dir, auto rt_comp_dir) {
  const auto l1 = xa_dwo_line(ufs, usrcs, uss, int64_t{0});
  const auto l1b = xa_dwo_bytes(l1);
  const auto l2 = xa_dwo_line(rfs, rsrcs, nullptr, al_len(l1b));
  const auto u_runs = xa_dwo_rel_runs(ufs);
  const auto r_runs = xa_dwo_rel_runs(rfs);
  const auto rg1 = xa_dw_ranges(u_runs, nullptr);
  const auto i1 = xa_dwo_cu_info(
    ufs,
    al_if(al_is_null(usrcs), [&]() { return "<unknown>"; }, [&]() { return al_head(usrcs); }),
    comp_dir,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    uext,
    xa_dw_strtab_new()
  );
  const auto i1b = al_at_c<0>(i1);
  const auto i2 = xa_dwo_cu_info(
    rfs,
    "<alien-runtime>",
    rt_comp_dir,
    al_len(rg1),
    al_len(l1b),
    al_len(i1b),
    nullptr,
    al_at_c<1>(i1)
  );
  const auto irels = al_append(al_at_c<2>(i1), al_at_c<2>(i2));
  const auto a1 = xa_dwo_aranges(xa_dw_runs(ufs, int64_t{0}, nullptr, nullptr), int64_t{0}, int64_t{0});
  const auto a1b = xa_dwo_bytes(a1);
  const auto a2 = xa_dwo_aranges(xa_dw_runs(rfs, int64_t{0}, nullptr, nullptr), al_len(i1b), al_len(a1b));
  return std::vector<AlVal>{
    xa_dwo_zero(al_cat(i1b, al_at_c<0>(i2)), irels),
    irels,
    xa_dwo_zero(al_cat(l1b, xa_dwo_bytes(l2)), al_append(al_tail(l1), al_tail(l2))),
    al_append(al_tail(l1), al_tail(l2)),
    al_cat(rg1, xa_dw_ranges(r_runs, nullptr)),
    xa_dwo_zero(al_cat(a1b, xa_dwo_bytes(a2)), al_append(al_tail(a1), al_tail(a2))),
    al_append(al_tail(a1), al_tail(a2)),
    al_if(al_is_vec(uext), [&]() { return al_at_c<4>(uext); }, [&]() { return ""; }),
    xa_dw_strtab_bytes(al_at_c<1>(i2)),
  };
}

/// Bytes of `s` with every relocated field zeroed (8 bytes for R_X86_64_64, 4 for R_X86_64_32): the value lives in
/// the RELA addend only, as assemblers write it, so linkers that add the field's contents to the addend agree with
/// those that do not.
[[nodiscard]] AlVal xa_dwo_zero(auto s, auto rels) {
  const auto m = xa_dwo_field_map(rels, AlMap{});
  return xa_dwo_zero_loop(s, xa_dwc_isort(al_map_keys(m)), m, int64_t{0}, nullptr);
}

/// Offset -> field size map of relocations.
[[nodiscard]] AlVal xa_dwo_field_map(auto rels, auto m) {
  if (al_is_null(rels)) {
    return m;
  } else {
    return xa_dwo_field_map(
      al_tail(rels),
      al_put(m, al_nth(int64_t{0}, al_head(rels)), ((al_nth(int64_t{1}, al_head(rels)) == int64_t{1}) ? int64_t{8} : int64_t{4}))
    );
  }
}

/// Copy `s` from `pos`, replacing the field at each ascending offset of `offs` with zeros.
[[nodiscard]] AlVal xa_dwo_zero_loop(auto s, auto offs, auto m, auto pos, auto acc) {
  if (al_is_null(offs)) {
    return xa_dw_join(al_reverse(al_cons(al_sub(s, pos, al_len(s)), acc)));
  } else {
    const auto o = al_head(offs);
    return xa_dwo_zero_loop(
      s,
      al_tail(offs),
      m,
      al_fx_add(o, al_get(m, o)),
      al_cons(xa_dw_zeros(al_get(m, o)), al_cons(al_sub(s, pos, o), acc))
    );
  }
}

/// Range-list runs of the records: absolute `.text` offsets, which are relative to the CU base (`.text` + 0).
[[nodiscard]] AlVal xa_dwo_rel_runs(auto fs) {
  return xa_dw_runs(fs, int64_t{0}, nullptr, nullptr);
}

/// New index of the object's symbol `i`.
[[nodiscard]] AlVal xa_dwo_sym_index(auto i) {
  if (i < int64_t{1}) {
    return i;
  } else if (i < int64_t{4}) {
    return al_fx_add(i, int64_t{1});
  } else {
    return al_fx_add(i, int64_t{8});
  }
}

/// Symbol index of a relocation target key.
[[nodiscard]] AlVal xa_dwo_target_sym(auto k) {
  if (al_eq(k, al_sym("text"))) {
    return int64_t{2};
  } else if (al_eq(k, al_sym("abbrev"))) {
    return int64_t{5};
  } else if (al_eq(k, al_sym("info"))) {
    return int64_t{6};
  } else if (al_eq(k, al_sym("line"))) {
    return int64_t{7};
  } else if (al_eq(k, al_sym("ranges"))) {
    return int64_t{8};
  } else if (al_eq(k, al_sym("frame"))) {
    return int64_t{9};
  } else if (al_eq(k, al_sym("loc"))) {
    return int64_t{10};
  } else {
    return int64_t{11};
  }
}

/// `.rela` bytes of relocations `(offset type target addend)`, type 1 (64-bit absolute), 2 (32-bit PC-relative),
/// or 10 (32-bit absolute), written as R_X86_64_64/PC32/32, or R_AARCH64_ABS64/PREL32/ABS32 (257/261/258) when `a64`.
[[nodiscard]] AlVal xa_dwo_rela(auto rels, auto acc, auto a64) {
  if (al_is_null(rels)) {
    return xa_dw_join(al_reverse(acc));
  } else {
    const auto r = al_head(rels);
    const auto rt = al_nth(int64_t{1}, r);
    const auto ty = [&]() -> AlVal {
      if (al_truthy(a64)) {
        if (rt == int64_t{1}) {
          return int64_t{257};
        } else if (rt == int64_t{2}) {
          return int64_t{261};
        } else {
          return int64_t{258};
        }
      } else {
        return rt;
      }
    }();
    return xa_dwo_rela(
      al_tail(rels),
      al_cons(xa_dw_join(
        al_list(
          xa_dw_u64(al_nth(int64_t{0}, r)),
          xa_dw_u32(ty),
          xa_dw_u32(xa_dwo_target_sym(al_nth(int64_t{2}, r))),
          xa_dw_u64(al_nth(int64_t{3}, r))
        )
      ), acc),
      a64
    );
  }
}

/// Existing `.rela` bytes with every symbol index renumbered by `xa-dwo-sym-index`.
[[nodiscard]] AlVal xa_dwo_shift_rela(auto r, auto off, auto acc) {
  if (al_fx_add(off, int64_t{24}) > al_len(r)) {
    return xa_dw_join(al_reverse(acc));
  } else {
    const auto sym = xa_dwo_rd(r, al_fx_add(off, int64_t{12}), int64_t{4});
    return xa_dwo_shift_rela(
      r,
      al_fx_add(off, int64_t{24}),
      al_cons(xa_dw_join(
        al_list(
          al_sub(r, off, al_fx_add(off, int64_t{12})),
          xa_dw_u32(xa_dwo_sym_index(sym)),
          al_sub(r, al_fx_add(off, int64_t{16}), al_fx_add(off, int64_t{24}))
        )
      ), acc)
    );
  }
}

/// Source name for a local `xfn_*` function symbol (nil to keep the name): the record at its address when that
/// record is user code.
[[nodiscard]] AlVal xa_dwo_new_name(auto s, auto recs) {
  if (((al_at_c<1>(s) & int64_t{15}) == int64_t{2}) &&
    (al_shr(al_at_c<1>(s), int64_t{4}) == int64_t{0}) &&
    al_truthy(xa_dw_prefix_p(al_at_c<0>(s), "xfn"))) {
    const auto f = al_get(recs, al_at_c<4>(s));
    if (al_truthy(f) && al_truthy(al_at_c<3>(f))) {
      return al_at_c<2>(f);
    } else {
      return nullptr;
    }
  } else {
    return nullptr;
  }
}

/// New `.symtab` and `.strtab`: the null symbol, an STT_FILE symbol named `file`, the three section symbols, the
/// seven debug section symbols (including `.debug_str`), then the object's other symbols (local `xfn_*` functions
/// renamed). Names are appended to the original `.strtab`.
[[nodiscard]] AlVal xa_dwo_symtab(auto st, auto strs, auto syms, auto recs, auto file) {
  const auto sec = [=](auto shndx) -> AlVal {
    return xa_dw_join(
      al_list(
        xa_dw_u32(int64_t{0}),
        xa_dw_u8(int64_t{3}),
        xa_dw_u8(int64_t{0}),
        xa_dw_u16(shndx),
        xa_dw_u64(int64_t{0}),
        xa_dw_u64(int64_t{0})
      )
    );
  };
  const auto fsym = xa_dw_join(
    al_list(
      xa_dw_u32(al_len(strs)),
      xa_dw_u8(int64_t{4}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u16(int64_t{65521}),
      xa_dw_u64(int64_t{0}),
      xa_dw_u64(int64_t{0})
    )
  );
  const auto head = xa_dw_join(
    al_list(
      al_sub(st, int64_t{0}, int64_t{24}),
      fsym,
      al_sub(st, int64_t{24}, int64_t{96}),
      sec(int64_t{10}),
      sec(int64_t{11}),
      sec(int64_t{13}),
      sec(int64_t{15}),
      sec(int64_t{18}),
      sec(int64_t{20}),
      sec(int64_t{21})
    )
  );
  const auto spos = al_fx_add(al_fx_add(al_len(strs), al_len(file)), int64_t{1});
  const auto rest = xa_dwo_symtab_rest(
    st,
    al_tail(al_tail(al_tail(al_tail(syms)))),
    int64_t{96},
    recs,
    spos,
    nullptr,
    nullptr
  );
  return al_cons(al_cat(head, al_head(rest)), xa_dw_join(al_list(strs, xa_dw_cstr(file), al_tail(rest))));
}

/// Copy symbol entries from offset `off`, renaming user functions with names appended at `.strtab` offset `spos`.
[[nodiscard]] AlVal xa_dwo_symtab_rest(auto st, auto syms, auto off, auto recs, auto spos, auto parts, auto names) {
  if (al_is_null(syms)) {
    return al_cons(xa_dw_join(al_reverse(parts)), xa_dw_join(al_reverse(names)));
  } else {
    const auto nn = xa_dwo_new_name(al_head(syms), recs);
    const auto ent = al_sub(st, off, al_fx_add(off, int64_t{24}));
    if (al_is_null(nn)) {
      return xa_dwo_symtab_rest(
        st,
        al_tail(syms),
        al_fx_add(off, int64_t{24}),
        recs,
        spos,
        al_cons(ent, parts),
        names
      );
    } else {
      return xa_dwo_symtab_rest(
        st,
        al_tail(syms),
        al_fx_add(off, int64_t{24}),
        recs,
        al_fx_add(al_fx_add(spos, al_len(nn)), int64_t{1}),
        al_cons(al_cat(xa_dw_u32(spos), al_sub(ent, int64_t{4}, int64_t{24})), parts),
        al_cons(xa_dw_cstr(nn), names)
      );
    }
  }
}

/// Address -> record map of the function records.
[[nodiscard]] AlVal xa_dwo_rec_map(auto fs, auto m) {
  if (al_is_null(fs)) {
    return m;
  } else {
    return xa_dwo_rec_map(al_tail(fs), al_put(m, al_at_c<0>(al_head(fs)), al_head(fs)));
  }
}

/// The original section `h` (named `nm`) as a section record carrying data `d` (nil for SHT_NOBITS).
[[nodiscard]] AlVal xa_dwo_keep(auto h, auto nm, auto d) {
  return xa_dw_sec(
    nm,
    al_at_c<1>(h),
    al_at_c<2>(h),
    al_at_c<3>(h),
    int64_t{0},
    al_at_c<5>(h),
    al_at_c<6>(h),
    al_at_c<7>(h),
    al_at_c<8>(h),
    al_at_c<9>(h),
    d
  );
}

/// Section records of the rewritten object (`.shstrtab` data filled in by `xa-dwo-assemble`).
[[nodiscard]] AlVal xa_dwo_sections(auto b, auto hs, [[maybe_unused]] auto names, auto dw, auto frames, auto frel, auto eh, auto ehrel, auto symtab, auto a64) {
  const auto h = [=](auto i) -> AlVal {
    return al_nth(i, hs);
  };
  const auto d = [=](auto i) -> AlVal {
    return xa_dwo_sec_data(b, al_nth(i, hs));
  };
  return xa_be_leaf_drop_nils(
    al_list(
      xa_dw_sec(
        "",
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        nullptr
      ),
      xa_dwo_keep(h(int64_t{1}), ".text", d(int64_t{1})),
      xa_dwo_keep(h(int64_t{2}), ".data", d(int64_t{2})),
      xa_dwo_keep(h(int64_t{3}), ".bss", nullptr),
      xa_dwo_keep(
        h(int64_t{4}),
        ".rela.text",
        xa_dwo_shift_rela(d(int64_t{4}), int64_t{0}, nullptr)
      ),
      xa_dwo_keep(
        h(int64_t{5}),
        ".rela.data",
        xa_dwo_shift_rela(d(int64_t{5}), int64_t{0}, nullptr)
      ),
      xa_dw_sec(
        ".symtab",
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{7},
        al_fx_add(al_at_c<7>(h(int64_t{6})), int64_t{8}),
        int64_t{8},
        int64_t{24},
        al_head(symtab)
      ),
      xa_dw_sec(
        ".strtab",
        int64_t{3},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        al_tail(symtab)
      ),
      xa_dw_sec(
        ".shstrtab",
        int64_t{3},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        ""
      ),
      xa_dwo_keep(h(int64_t{9}), ".note.GNU-stack", ""),
      xa_dw_sec(
        ".debug_abbrev",
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        xa_dw_abbrev()
      ),
      xa_dw_sec(
        ".debug_info",
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        al_at_c<0>(dw)
      ),
      xa_dw_sec(
        ".rela.debug_info",
        int64_t{4},
        int64_t{64},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{6},
        int64_t{11},
        int64_t{8},
        int64_t{24},
        xa_dwo_rela(al_at_c<1>(dw), nullptr, a64)
      ),
      xa_dw_sec(
        ".debug_line",
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        al_at_c<2>(dw)
      ),
      xa_dw_sec(
        ".rela.debug_line",
        int64_t{4},
        int64_t{64},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{6},
        int64_t{13},
        int64_t{8},
        int64_t{24},
        xa_dwo_rela(al_at_c<3>(dw), nullptr, a64)
      ),
      xa_dw_sec(
        ".debug_ranges",
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        al_at_c<4>(dw)
      ),
      xa_dw_sec(
        ".debug_aranges",
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        al_at_c<5>(dw)
      ),
      xa_dw_sec(
        ".rela.debug_aranges",
        int64_t{4},
        int64_t{64},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{6},
        int64_t{16},
        int64_t{8},
        int64_t{24},
        xa_dwo_rela(al_at_c<6>(dw), nullptr, a64)
      ),
      xa_dw_sec(
        ".debug_frame",
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{8},
        int64_t{0},
        frames
      ),
      xa_dw_sec(
        ".rela.debug_frame",
        int64_t{4},
        int64_t{64},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{6},
        int64_t{18},
        int64_t{8},
        int64_t{24},
        xa_dwo_rela(frel, nullptr, a64)
      ),
      xa_dw_sec(
        ".debug_loc",
        int64_t{1},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{0},
        al_at_c<7>(dw)
      ),
      xa_dw_sec(
        ".debug_str",
        int64_t{1},
        int64_t{48},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{1},
        int64_t{1},
        al_at_c<8>(dw)
      ),
      xa_dw_sec(
        ".eh_frame",
        (al_truthy(a64) ? int64_t{1} : int64_t{1879048193}),
        int64_t{2},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{8},
        int64_t{0},
        eh
      ),
      xa_dw_sec(
        ".rela.eh_frame",
        int64_t{4},
        int64_t{64},
        int64_t{0},
        int64_t{0},
        int64_t{0},
        int64_t{6},
        int64_t{22},
        int64_t{8},
        int64_t{24},
        xa_dwo_rela(ehrel, nullptr, a64)
      ),
      al_if((xa_list_len(hs) == int64_t{11}), [&]() { return xa_dwo_keep(h(int64_t{10}), ".note.alien.leaf", d(int64_t{10})); }, [&]() { return nullptr; })
    ),
    nullptr
  );
}

/// Lay the sections out after the original ELF header `ehdr`, put `.bss` right after `.data`, append the section
/// header table and point the header at it.
[[nodiscard]] AlVal xa_dwo_assemble(auto ehdr, auto secs0) {
  const auto names = xa_dw_shstrtab(secs0, int64_t{0}, nullptr, nullptr);
  const auto secs1 = xa_dwo_set_nth(
    secs0,
    int64_t{8},
    xa_dw_set_data(al_nth(int64_t{8}, secs0), al_head(names)),
    int64_t{0},
    nullptr
  );
  const auto pl = xa_dw_place(secs1, int64_t{64}, nullptr, nullptr);
  const auto data = al_nth(int64_t{2}, al_tail(pl));
  const auto bss = al_nth(int64_t{3}, al_tail(pl));
  const auto secs2 = xa_dwo_set_nth(
    al_tail(pl),
    int64_t{3},
    xa_dw_sec(
      al_at_c<0>(bss),
      al_at_c<1>(bss),
      al_at_c<2>(bss),
      al_at_c<3>(bss),
      al_fx_add(al_at_c<4>(data), al_at_c<5>(data)),
      al_at_c<5>(bss),
      al_at_c<6>(bss),
      al_at_c<7>(bss),
      al_at_c<8>(bss),
      al_at_c<9>(bss),
      nullptr
    ),
    int64_t{0},
    nullptr
  );
  const auto endpos = al_fx_add(int64_t{64}, al_len(al_head(pl)));
  const auto pad = xa_dw_pad(endpos, int64_t{8});
  const auto shoff = al_fx_add(endpos, al_len(pad));
  return xa_dw_join(
    al_list(
      xa_dw_patch_ehdr_n(ehdr, shoff, al_len(secs2), int64_t{8}),
      al_head(pl),
      pad,
      xa_dw_shdrs(secs2, al_tail(names), nullptr)
    )
  );
}

/// List `xs` with element `n` replaced by `v`.
[[nodiscard]] AlVal xa_dwo_set_nth(auto xs, auto n, auto v, auto i, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else {
    return xa_dwo_set_nth(
      al_tail(xs),
      n,
      v,
      al_fx_add(i, int64_t{1}),
      al_cons(al_if((i == n), [&]() { return v; }, [&]() { return al_head(xs); }), acc)
    );
  }
}

/// ELF header bytes with e_shoff, e_shnum and e_shstrndx replaced (e_shentsize kept).
[[nodiscard]] AlVal xa_dw_patch_ehdr_n(auto h, auto shoff, auto shnum, auto shstrndx) {
  return xa_dw_join(
    al_list(
      al_sub(h, int64_t{0}, int64_t{40}),
      xa_dw_u64(shoff),
      al_sub(h, int64_t{48}, int64_t{60}),
      xa_dw_u16(shnum),
      xa_dw_u16(shstrndx)
    )
  );
}

/// Build `uext` (`#(pm vm inlm lmap loc-bytes loc-rels structs)`) and statement rows `uss` for an object when
/// `extra` (`#(tbl dctx funs ftypes)`) is provided; returns `(uss . uext)`.
[[nodiscard]] AlVal xa_dwo_build_extra(auto ufs, auto text, auto sc, auto extra, auto a64, auto rel1, auto structs) {
  if (!al_is_vec(extra)) {
    if (al_is_null(structs)) {
      return al_cons(nullptr, nullptr);
    } else {
      return al_cons(nullptr, std::vector<AlVal>{AlMap{}, AlMap{}, AlMap{}, al_at_c<0>(sc), "", nullptr, structs});
    }
  } else {
    const auto tbl = al_at_c<0>(extra);
    const auto dctx = al_at_c<1>(extra);
    const auto funs = al_at_c<2>(extra);
    const auto ftypes = al_at_c<3>(extra);
    const auto tsz = al_len(text);
    const auto uss = al_if(al_is_map(tbl), [&]() { return xa_dws_label_rows(tbl, int64_t{0}, tsz); }, [&]() { return nullptr; });
    const auto inl_map = al_if((al_is_vec(dctx) && (al_len(dctx) > int64_t{3}) && al_is_vec(al_at_c<3>(dctx))), [&]() { return al_at_c<1>(al_at_c<3>(dctx)); }, [&]() { return nullptr; });
    const auto fn_locs = al_if((al_is_vec(dctx) && (al_len(dctx) > int64_t{4})), [&]() { return al_at_c<4>(dctx); }, [&]() { return nullptr; });
    const auto vstarts = al_if(al_is_map(tbl), [&]() { return xa_dws_var_starts(al_map_keys(tbl), tbl, int64_t{0}, tsz, AlMap{}); }, [&]() { return AlMap{}; });
    const auto jts = al_if(al_is_map(tbl), [&]() { return xa_dwl_jt_addrs(al_map_keys(tbl), tbl, int64_t{0}, tsz, nullptr); }, [&]() { return nullptr; });
    const auto inlm = al_if(al_is_map(tbl), [&]() { return xa_dws_inline_spans(tbl, inl_map, ufs, int64_t{0}, tsz); }, [&]() { return AlMap{}; });
    const auto va = xa_dwl_cu_all(
      ufs,
      funs,
      ftypes,
      text,
      int64_t{0},
      fn_locs,
      vstarts,
      jts,
      a64,
      rel1,
      AlMap{},
      AlMap{},
      int64_t{0},
      nullptr,
      nullptr
    );
    return al_cons(uss, std::vector<AlVal>{
      al_at_c<0>(va),
      al_at_c<1>(va),
      inlm,
      al_at_c<0>(sc),
      al_at_c<2>(va),
      al_at_c<3>(va),
      structs,
    });
  }
}

/// Add DWARF debug info, CFI and source-named symbols to the x86-64/AArch64 ELF object or Apple Mach-O 64 object `b`,
/// with optional in-memory `extra` (`#(tbl dctx funs ftypes)`) for statement lines, params, locals and inlined frames.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_dwarf_obj_add_ext(auto b, auto dbg, auto extra) {
  if ((al_len(b) >= int64_t{32}) &&
    (xa_dwo_rd(b, int64_t{0}, int64_t{4}) == int64_t{4277009103LL})) {
    return xa_dwarf_obj_macho_add_ext(b, dbg, nullptr, extra);
  } else {
    const auto shoff = xa_dwo_rd(b, int64_t{40}, int64_t{8});
    const auto hs = xa_dwo_shdrs(b, shoff, int64_t{0}, xa_dwo_rd(b, int64_t{60}, int64_t{2}), nullptr);
    const auto names = xa_dwo_sec_names(
      b,
      hs,
      al_at_c<4>(al_nth(xa_dwo_rd(b, int64_t{62}, int64_t{2}), hs)),
      nullptr
    );
    if (!(al_truthy(xa_dwo_layout_ok_p(b, names)))) {
      throw std::runtime_error(al_str("-g: debug info supports the x86-64/AArch64 ELF and Apple Mach-O 64 objects of the Alien object writer only"));
    } else {
      return xa_dwo_add_checked(
        b,
        hs,
        dbg,
        (xa_dwo_rd(b, int64_t{18}, int64_t{2}) == int64_t{183}),
        extra
      );
    }
  }
}

/// Add DWARF debug info, CFI and source-named symbols to the x86-64/AArch64 ELF object or Apple Mach-O 64 object `b`.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_dwarf_obj_add(auto b, auto dbg) {
  return xa_dwarf_obj_add_ext(b, dbg, nullptr);
}

/// `xa-dwarf-obj-add` once the layout is known (`a64` for an AArch64 object): function model, CFI, DWARF, symbol
/// table and the rewritten object.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_dwo_add_checked(auto b, auto hs, auto dbg, auto a64, auto extra) {
  const auto text = xa_dwo_sec_data(b, al_nth(int64_t{1}, hs));
  const auto data = xa_dwo_sec_data(b, al_nth(int64_t{2}, hs));
  const auto st = xa_dwo_sec_data(b, al_nth(int64_t{6}, hs));
  const auto strs = xa_dwo_sec_data(b, al_nth(int64_t{7}, hs));
  const auto syms = xa_dwo_syms(st, strs, int64_t{0}, nullptr);
  const auto lmap = xa_dwo_code_labels(syms, AlMap{});
  const auto usrcs = al_nth(int64_t{1}, dbg);
  const auto rsrcs = al_nth(int64_t{2}, dbg);
  const auto sc = xa_dw_scan_sources(usrcs);
  const auto ctx = std::vector<AlVal>{
    lmap,
    xa_dwo_fid_names(syms, data, AlMap{}),
    xa_dw_lam_owners(xa_dwo_sym_names(syms, nullptr), AlMap{}),
    al_at_c<0>(sc),
    al_at_c<1>(sc),
    xa_dw_scan_rt_sources(rsrcs, int64_t{1}, AlMap{}, a64),
    al_fx_add(al_len(rsrcs), int64_t{1}),
  };
  const auto fs = xa_dw_fill_lines(
    xa_dw_fn_records(xa_dwc_isort(al_map_keys(lmap)), al_len(text), ctx, nullptr),
    al_at_c<2>(sc)
  );
  const auto recs = xa_be_leaf_extra_recs(extra);
  const auto cf = xa_be_leaf_cfi_funcs(xa_dw_cfi_funcs(fs, int64_t{0}, nullptr), recs, nullptr);
  const auto fr = xa_dw_debug_frame(text, int64_t{0}, cf, a64);
  const auto frel = xa_dwo_frame_rel(al_at_c<3>(fr), nullptr);
  const auto eh = xa_dw_eh_frame(text, cf, a64);
  const auto disp = xa_dw_display(dbg);
  const auto ufs = xa_dw_filter_user(fs, true, nullptr);
  const auto ex = xa_dwo_build_extra(ufs, text, sc, extra, a64, nullptr, xa_dw_scan_structs(usrcs));
  const auto dw = xa_dwo_debug_sections(
    ufs,
    al_head(ex),
    al_tail(ex),
    al_at_c<1>(disp),
    xa_dw_filter_user(fs, nullptr, nullptr),
    al_append(al_at_c<3>(disp), al_list("<alien-runtime>")),
    al_at_c<0>(disp),
    al_at_c<2>(disp)
  );
  return xa_dwo_assemble(
    al_sub(b, int64_t{0}, int64_t{64}),
    xa_dwo_sections(
      b,
      hs,
      nullptr,
      dw,
      xa_dwo_zero(al_at_c<0>(fr), frel),
      frel,
      al_at_c<0>(eh),
      al_at_c<3>(eh),
      xa_dwo_symtab(
        st,
        strs,
        syms,
        xa_dwo_rec_map(fs, AlMap{}),
        al_if(al_is_null(al_at_c<1>(disp)), [&]() { return "<unknown>"; }, [&]() { return al_head(al_at_c<1>(disp)); })
      ),
      a64
    )
  );
}

/// True when `b` has the exact 4-command ARM64 `MH_OBJECT` layout of `xa-obj-macho-emit`: 3 sections, or 4 when
/// the Wave 4A-1 `__ALIEN,__leaf` metadata section follows `__bss` (`xa-dwo-m-leaf-d` gives the command shift).
[[nodiscard]] AlVal xa_dwo_m_layout_ok_p(auto b) {
  const auto d = xa_dwo_m_leaf_d(b);
  return ((al_len(b) >= al_fx_add(int64_t{480}, d)) &&
    (xa_dwo_rd(b, int64_t{0}, int64_t{4}) == int64_t{4277009103LL}) &&
    (xa_dwo_rd(b, int64_t{4}, int64_t{4}) == int64_t{16777228}) &&
    (xa_dwo_rd(b, int64_t{12}, int64_t{4}) == int64_t{1}) &&
    (xa_dwo_rd(b, int64_t{16}, int64_t{4}) == int64_t{4}) &&
    (xa_dwo_rd(b, int64_t{20}, int64_t{4}) == al_fx_add(int64_t{440}, d)) &&
    (xa_dwo_rd(b, int64_t{32}, int64_t{4}) == int64_t{25}) &&
    (xa_dwo_rd(b, int64_t{36}, int64_t{4}) == al_fx_add(int64_t{312}, d)) &&
    (xa_dwo_rd(b, int64_t{96}, int64_t{4}) == ((d == int64_t{0}) ? int64_t{3} : int64_t{4})) &&
    (xa_dwo_rd(b, al_fx_add(int64_t{344}, d), int64_t{4}) == int64_t{50}) &&
    (xa_dwo_rd(b, al_fx_add(int64_t{368}, d), int64_t{4}) == int64_t{2}) &&
    (xa_dwo_rd(b, al_fx_add(int64_t{392}, d), int64_t{4}) == int64_t{11}));
}

/// Load-command shift of a writer object: 80 when its segment holds the fourth section `__ALIEN,__leaf` (no
/// relocations, `S_ATTR_DEBUG`), else 0.
[[nodiscard]] AlVal xa_dwo_m_leaf_d(auto b) {
  if ((al_len(b) >= int64_t{560}) &&
    (xa_dwo_rd(b, int64_t{96}, int64_t{4}) == int64_t{4}) &&
    al_equal(al_sub(b, int64_t{344}, int64_t{360}), xa_dwo_m_name16("__leaf")) &&
    al_equal(al_sub(b, int64_t{360}, int64_t{376}), xa_dwo_m_name16("__ALIEN")) &&
    (xa_dwo_rd(b, int64_t{404}, int64_t{4}) == int64_t{0}) &&
    (xa_dwo_rd(b, int64_t{408}, int64_t{4}) == int64_t{33554432})) {
    return int64_t{80};
  } else {
    return int64_t{0};
  }
}

/// 16-byte NUL-padded Mach-O section or segment name field of s.
[[nodiscard]] AlVal xa_dwo_m_name16(auto s) {
  return xa_macho_blist_str_loop(
    al_reverse(xa_macho_push_fixed_str(s, int64_t{16}, nullptr)),
    nullptr,
    int64_t{0},
    nullptr
  );
}

/// Parse `n` `nlist_64` records starting at `off` in `b`, resolving names through `strtab`, into a list of
/// `#(name n_type n_sect n_desc n_value)` records.
[[nodiscard]] AlVal xa_dwo_m_nlists(auto b, auto off, auto i, auto n, auto strtab, auto acc) {
  if (i >= n) {
    return al_reverse(acc);
  } else {
    const auto p = al_fx_add(off, al_fx_mul(i, int64_t{16}));
    const auto strx = xa_dwo_rd(b, p, int64_t{4});
    const auto nm = al_if((strx < al_len(strtab)), [&]() { return xa_dwo_cstr_at(strtab, strx); }, [&]() { return ""; });
    return xa_dwo_m_nlists(
      b,
      off,
      al_fx_add(i, int64_t{1}),
      n,
      strtab,
      al_cons(std::vector<AlVal>{
        nm,
        al_at(b, al_fx_add(p, int64_t{4})),
        al_at(b, al_fx_add(p, int64_t{5})),
        xa_dwo_rd(b, al_fx_add(p, int64_t{6}), int64_t{2}),
        xa_dwo_rd(b, al_fx_add(p, int64_t{8}), int64_t{8}),
      }, acc)
    );
  }
}

/// Pack `r_word1` of a section-relative `ARM64_RELOC_UNSIGNED` (type 0, length 3 = 8-byte, extern = 0, pcrel = 0)
/// targeting 1-based section ordinal `sect-ord` (1 = `__TEXT,__text`), matching `llvm-mc`.
[[nodiscard]] AlVal xa_dwo_m_rel1(auto sect_ord) {
  return ((sect_ord & int64_t{16777215}) | int64_t{100663296});
}

/// Build `lmap` (`offset -> label-list`), `fidn` (`fid -> source-name`) and `all-names` from ObjBundle `locals`/`globals`.
[[nodiscard]] AlVal xa_dwo_m_bundle_syms(auto defs, auto data, auto lmap, auto fidn, auto names) {
  if (al_is_null(defs)) {
    return std::vector<AlVal>{lmap, fidn, names};
  } else {
    const auto d = al_head(defs);
    const auto nm = xa_obj_sym_name(d);
    const auto sec = xa_obj_sym_sec(d);
    const auto off = xa_obj_sym_off(d);
    const auto lmap1 = al_if((al_eq(sec, al_sym("text")) && al_truthy(xa_dw_fn_label_p(nm))), [&]() { return al_put(lmap, off, al_cons(nm, al_get(lmap, off))); }, [&]() { return lmap; });
    const auto fid = al_if((al_eq(sec, al_sym("data")) && al_truthy(xa_dw_prefix_p(nm, "xen_"))), [&]() { return xa_dw_digits(nm, int64_t{4}); }, [&]() { return nullptr; });
    const auto fidn1 = al_if((al_truthy(fid) && (off < al_len(data))), [&]() { return al_put(fidn, fid, xa_dwo_cstr_at(data, off)); }, [&]() { return fidn; });
    return xa_dwo_m_bundle_syms(al_tail(defs), data, lmap1, fidn1, al_cons(nm, names));
  }
}

/// Build fallback `lmap` from Mach-O `LC_SYMTAB` `__text` symbols when called without ObjBundle metadata.
[[nodiscard]] AlVal xa_dwo_m_symtab_lmap(auto syms, auto m) {
  if (al_is_null(syms)) {
    return m;
  } else {
    const auto s = al_head(syms);
    const auto nm0 = al_at_c<0>(s);
    const auto nty = al_at_c<1>(s);
    const auto nm = [&]() -> AlVal {
      if (((nty & int64_t{1}) == int64_t{1}) &&
        (al_len(nm0) > int64_t{1}) &&
        (al_at_c<0>(nm0) == int64_t{95})) {
        return al_sub(nm0, int64_t{1}, al_len(nm0));
      } else {
        return nm0;
      }
    }();
    return xa_dwo_m_symtab_lmap(
      al_tail(syms),
      [&]() -> AlVal {
        if ((al_at_c<2>(s) == int64_t{1}) &&
          ((nty & int64_t{14}) == int64_t{14}) &&
          al_truthy(xa_dw_fn_label_p(nm))) {
          return al_put(m, al_at_c<4>(s), al_cons(nm, al_get(m, al_at_c<4>(s))));
        } else {
          return m;
        }
      }()
    );
  }
}

/// One Mach-O compile unit at `__debug_info` offset `base`, threading `.debug_str` builder `st`: returns
/// `#(bytes st1 relocs)`. Cross-section offsets are in-place; CU `DW_AT_low_pc` is unrelocated 0.
[[nodiscard]] AlVal xa_dwo_m_cu_info(auto fs, auto name, auto comp_dir, auto ranges_off, auto line_off, auto base, auto rel1, auto uext, auto st) {
  const auto sp0 = xa_dw_strtab_add(xa_dw_producer(), st);
  const auto sp1 = xa_dw_strtab_add(name, al_tail(sp0));
  const auto sp2 = xa_dw_strtab_add(comp_dir, al_tail(sp1));
  const auto cu = xa_dw_join(
    al_list(
      xa_dw_u8(int64_t{1}),
      xa_dw_u32(al_head(sp0)),
      xa_dw_u16(xa_dw_lang()),
      xa_dw_u32(al_head(sp1)),
      xa_dw_u32(al_head(sp2)),
      xa_dw_u64(int64_t{0}),
      xa_dw_u32(ranges_off),
      xa_dw_u32(line_off)
    )
  );
  const auto pm = al_if(al_is_vec(uext), [&]() { return al_at_c<0>(uext); }, [&]() { return nullptr; });
  const auto vm = al_if(al_is_vec(uext), [&]() { return al_at_c<1>(uext); }, [&]() { return nullptr; });
  const auto inlm = al_if(al_is_vec(uext), [&]() { return al_at_c<2>(uext); }, [&]() { return nullptr; });
  const auto lmap = al_if(al_is_vec(uext), [&]() { return al_at_c<3>(uext); }, [&]() { return nullptr; });
  const auto structs = al_if((al_is_vec(uext) && (al_len(uext) > int64_t{6})), [&]() { return al_at_c<6>(uext); }, [&]() { return nullptr; });
  const auto cu_off0 = al_fx_add(int64_t{11}, al_len(cu));
  const auto need_bt = ((!al_is_null(structs)) ||
    (al_is_map(pm) && (al_len(pm) > int64_t{0})) ||
    (al_is_map(vm) && (al_len(vm) > int64_t{0})));
  const auto bt = al_if(al_truthy(need_bt), [&]() { return xa_dw_base_types_st(cu_off0, int64_t{0}, al_tail(sp2), nullptr, nullptr); }, [&]() { return std::vector<AlVal>{"", AlMap{}, al_tail(sp2), nullptr}; });
  const auto cu_off1 = al_fx_add(cu_off0, al_len(al_at_c<0>(bt)));
  const auto st_ty = [&]() -> AlVal {
    if (al_is_null(structs)) {
      return std::vector<AlVal>{"", al_at_c<1>(bt), al_at_c<2>(bt), nullptr};
    } else {
      return xa_dw_struct_types_st(
        structs,
        al_at_c<1>(bt),
        cu_off1,
        int64_t{0},
        int64_t{8},
        al_at_c<2>(bt),
        nullptr,
        nullptr,
        nullptr
      );
    }
  }();
  const auto cu_off2 = al_fx_add(cu_off1, al_len(al_at_c<0>(st_ty)));
  const auto callees = al_if((al_is_map(inlm) && (al_len(inlm) > int64_t{0})), [&]() { return xa_dw_all_inl_callees(xa_dwc_isort(al_map_keys(inlm)), inlm, AlMap{}, nullptr); }, [&]() { return nullptr; });
  const auto ab = [&]() -> AlVal {
    if (al_is_null(callees)) {
      return std::vector<AlVal>{"", AlMap{}, al_at_c<2>(st_ty), nullptr};
    } else {
      return xa_dw_abstract_subs_st(
        callees,
        lmap,
        cu_off2,
        int64_t{0},
        al_at_c<2>(st_ty),
        nullptr,
        nullptr,
        nullptr,
        AlMap{}
      );
    }
  }();
  const auto dies = xa_dwo_dies(
    fs,
    pm,
    vm,
    inlm,
    al_at_c<1>(st_ty),
    al_at_c<1>(ab),
    al_fx_add(base, al_fx_add(cu_off2, al_len(al_at_c<0>(ab)))),
    rel1,
    al_at_c<2>(ab),
    nullptr,
    nullptr
  );
  const auto body = xa_dw_join(al_cons(cu, al_cons(al_at_c<0>(bt), al_cons(al_at_c<0>(st_ty), al_cons(al_at_c<0>(ab), al_append(al_at_c<0>(dies), al_list(xa_dw_u8(int64_t{0}))))))));
  const auto hdr = xa_dw_join(al_list(xa_dw_u16(int64_t{4}), xa_dw_u32(int64_t{0}), xa_dw_u8(int64_t{8})));
  return std::vector<AlVal>{
    xa_dw_join(al_list(xa_dw_u32(al_fx_add(al_len(hdr), al_len(body))), hdr, body)),
    al_at_c<1>(dies),
    al_at_c<2>(dies),
  };
}

/// Mach-O line-program rows with section-relative `ARM64_RELOC_UNSIGNED` (`rel1`) and optional statement rows `ss`.
[[nodiscard]] AlVal xa_dwo_m_line_rows(auto fs, auto ss, auto st, auto pos, auto rel1, auto acc, auto rel) {
  if (al_is_null(fs) && al_is_null(st)) {
    return al_cons(acc, rel);
  } else if (al_is_null(fs) ||
    (al_at_c<5>(al_head(fs)) == int64_t{0}) ||
    (al_is_pair(st) && (!(al_nth(int64_t{3}, st) == al_at_c<0>(al_head(fs)))))) {
    if (al_is_null(st)) {
      return xa_dwo_m_line_rows(al_tail(fs), ss, nullptr, pos, rel1, acc, rel);
    } else {
      const auto c = xa_dw_line_close(st);
      return xa_dwo_m_line_rows(
        fs,
        ss,
        nullptr,
        al_fx_add(pos, al_len(c)),
        rel1,
        al_cons(c, acc),
        rel
      );
    }
  } else {
    const auto f = al_head(fs);
    const auto row = xa_dw_line_row(f, st);
    const auto rel2 = al_if(al_is_null(st), [&]() { return al_cons(al_cons(al_fx_add(pos, int64_t{3}), rel1), rel); }, [&]() { return rel; });
    const auto pos1 = al_fx_add(pos, al_len(row));
    const auto st1 = al_list(al_at_c<0>(f), al_at_c<4>(f), al_at_c<5>(f), al_at_c<1>(f));
    const auto sr = [&]() -> AlVal {
      if (al_is_null(ss)) {
        return al_list(nullptr, st1, nullptr);
      } else {
        return xa_dw_stmt_rows(
          xa_dw_rows_from(ss, al_fx_add(al_at_c<0>(f), int64_t{1})),
          al_at_c<1>(f),
          st1,
          nullptr
        );
      }
    }();
    const auto sbytes = al_if(al_is_null(al_nth(int64_t{2}, sr)), [&]() { return ""; }, [&]() { return xa_dw_join(al_reverse(al_nth(int64_t{2}, sr))); });
    return xa_dwo_m_line_rows(
      al_tail(fs),
      al_head(sr),
      al_head(al_tail(sr)),
      al_fx_add(pos1, al_len(sbytes)),
      rel1,
      al_if((al_len(sbytes) > int64_t{0}), [&]() { return al_cons(sbytes, al_cons(row, acc)); }, [&]() { return al_cons(row, acc); }),
      rel2
    );
  }
}

/// One Mach-O line program at `__debug_line` offset `base`: `(bytes . relocs)`.
[[nodiscard]] AlVal xa_dwo_m_line(auto fs, auto paths, auto ss, auto base, auto rel1) {
  const auto fixed = xa_dwc_bytes(
    al_reverse(al_list(
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{251},
      int64_t{14},
      int64_t{13},
      int64_t{0},
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0},
      int64_t{0},
      int64_t{1},
      int64_t{0}
    ))
  );
  const auto hrest = al_cat(fixed, xa_dw_line_files(paths, nullptr));
  const auto rows = xa_dwo_m_line_rows(
    fs,
    ss,
    nullptr,
    al_fx_add(al_fx_add(base, int64_t{10}), al_len(hrest)),
    rel1,
    nullptr,
    nullptr
  );
  const auto prog = xa_dw_join(al_reverse(al_head(rows)));
  const auto after_len = xa_dw_join(al_list(xa_dw_u16(int64_t{4}), xa_dw_u32(al_len(hrest)), hrest, prog));
  return al_cons(al_cat(xa_dw_u32(al_len(after_len)), after_len), al_tail(rows));
}

/// One Mach-O `__debug_ranges` list from offset `pos`: `(bytes . relocs)`, with `ARM64_RELOC_UNSIGNED` on every entry.
[[nodiscard]] AlVal xa_dwo_m_ranges(auto runs, auto pos, auto rel1, auto acc, auto rel) {
  if (al_is_null(runs)) {
    return al_cons(xa_dw_join(al_reverse(al_cons(xa_dw_u64(int64_t{0}), al_cons(xa_dw_u64(int64_t{0}), acc)))), rel);
  } else {
    const auto r = al_head(runs);
    return xa_dwo_m_ranges(
      al_tail(runs),
      al_fx_add(pos, int64_t{16}),
      rel1,
      al_cons(xa_dw_u64(al_tail(r)), al_cons(xa_dw_u64(al_head(r)), acc)),
      al_cons(al_cons(al_fx_add(pos, int64_t{8}), rel1), al_cons(al_cons(pos, rel1), rel))
    );
  }
}

/// One Mach-O `__debug_aranges` set at offset `base` for CU at `cu-off`: `(bytes . relocs)`.
[[nodiscard]] AlVal xa_dwo_m_aranges(auto runs, auto cu_off, auto base, auto rel1) {
  const auto tr = xa_dwo_m_aranges_tuples(runs, al_fx_add(base, int64_t{16}), rel1, nullptr, nullptr);
  const auto body = xa_dw_join(
    al_list(
      xa_dw_u16(int64_t{2}),
      xa_dw_u32(cu_off),
      xa_dw_u8(int64_t{8}),
      xa_dw_u8(int64_t{0}),
      xa_dw_u32(int64_t{0}),
      al_head(tr),
      xa_dw_u64(int64_t{0}),
      xa_dw_u64(int64_t{0})
    )
  );
  return al_cons(al_cat(xa_dw_u32(al_len(body)), body), al_tail(tr));
}

/// Mach-O aranges `(addr, len)` tuple bytes and `ARM64_RELOC_UNSIGNED` relocations from offset `pos`.
[[nodiscard]] AlVal xa_dwo_m_aranges_tuples(auto runs, auto pos, auto rel1, auto acc, auto rel) {
  if (al_is_null(runs)) {
    return al_cons(xa_dw_join(al_reverse(acc)), rel);
  } else {
    const auto r = al_head(runs);
    return xa_dwo_m_aranges_tuples(
      al_tail(runs),
      al_fx_add(pos, int64_t{16}),
      rel1,
      al_cons(al_cat(xa_dw_u64(al_head(r)), xa_dw_u64(al_fx_sub(al_tail(r), al_head(r)))), acc),
      al_cons(al_cons(pos, rel1), rel)
    );
  }
}

/// Collect Mach-O `ARM64_RELOC_UNSIGNED` relocation pairs for FDE initial locations (addresses already in place).
[[nodiscard]] AlVal xa_dwo_m_frame_rels(auto locs, auto rel1, auto acc) {
  if (al_is_null(locs)) {
    return acc;
  } else {
    return xa_dwo_m_frame_rels(
      al_tail(locs),
      rel1,
      al_cons(al_cons(al_head(al_head(locs)), rel1), acc)
    );
  }
}

/// Build all Mach-O `__DWARF` sections and their `ARM64_RELOC_UNSIGNED` relocation lists:
/// `#(info info-rel line line-rel ranges ranges-rel aranges aranges-rel loc loc-rel str)`.
[[nodiscard]] AlVal xa_dwo_m_debug_sections(auto ufs, auto uss, auto uext, auto usrcs, auto rfs, auto rsrcs, auto comp_dir, auto rt_comp_dir, auto rel1) {
  const auto l1 = xa_dwo_m_line(ufs, usrcs, uss, int64_t{0}, rel1);
  const auto l1b = xa_dwo_bytes(l1);
  const auto l2 = xa_dwo_m_line(rfs, rsrcs, nullptr, al_len(l1b), rel1);
  const auto u_runs = xa_dw_runs(ufs, int64_t{0}, nullptr, nullptr);
  const auto r_runs = xa_dw_runs(rfs, int64_t{0}, nullptr, nullptr);
  const auto rg1 = xa_dwo_m_ranges(u_runs, int64_t{0}, rel1, nullptr, nullptr);
  const auto rg1b = xa_dwo_bytes(rg1);
  const auto rg2 = xa_dwo_m_ranges(r_runs, al_len(rg1b), rel1, nullptr, nullptr);
  const auto i1 = xa_dwo_m_cu_info(
    ufs,
    al_if(al_is_null(usrcs), [&]() { return "<unknown>"; }, [&]() { return al_head(usrcs); }),
    comp_dir,
    int64_t{0},
    int64_t{0},
    int64_t{0},
    rel1,
    uext,
    xa_dw_strtab_new()
  );
  const auto i1b = al_at_c<0>(i1);
  const auto i2 = xa_dwo_m_cu_info(
    rfs,
    "<alien-runtime>",
    rt_comp_dir,
    al_len(rg1b),
    al_len(l1b),
    al_len(i1b),
    rel1,
    nullptr,
    al_at_c<1>(i1)
  );
  const auto a1 = xa_dwo_m_aranges(u_runs, int64_t{0}, int64_t{0}, rel1);
  const auto a1b = xa_dwo_bytes(a1);
  const auto a2 = xa_dwo_m_aranges(r_runs, al_len(i1b), al_len(a1b), rel1);
  return std::vector<AlVal>{
    al_cat(i1b, al_at_c<0>(i2)),
    al_append(al_at_c<2>(i1), al_at_c<2>(i2)),
    al_cat(l1b, xa_dwo_bytes(l2)),
    al_append(al_tail(l1), al_tail(l2)),
    al_cat(rg1b, xa_dwo_bytes(rg2)),
    al_append(al_tail(rg1), al_tail(rg2)),
    al_cat(a1b, xa_dwo_bytes(a2)),
    al_append(al_tail(a1), al_tail(a2)),
    al_if(al_is_vec(uext), [&]() { return al_at_c<4>(uext); }, [&]() { return ""; }),
    al_if(al_is_vec(uext), [&]() { return al_at_c<5>(uext); }, [&]() { return nullptr; }),
    xa_dw_strtab_bytes(al_at_c<1>(i2)),
  };
}

/// Collect the set of all existing symbol names in parsed `syms` to prevent rename collisions.
[[nodiscard]] AlVal xa_dwo_m_sym_name_set(auto syms, auto m) {
  if (al_is_null(syms)) {
    return m;
  } else {
    return xa_dwo_m_sym_name_set(al_tail(syms), al_put(m, al_at_c<0>(al_head(syms)), true));
  }
}

/// Map local symbol index -> `"_<source-name>"` for local `xfn_*` user functions, skipping any candidate name that
/// collides with an existing symbol (such as `_main`, `export-c` globals, libc undefs, or an earlier rename).
[[nodiscard]] AlVal xa_dwo_m_rename_map(auto locals, auto syms, auto n_anc, auto i, auto recs, auto used, auto m) {
  if (al_is_null(locals) || al_is_null(syms)) {
    return m;
  } else {
    const auto d = al_head(locals);
    const auto s = al_head(syms);
    const auto nm = xa_obj_sym_name(d);
    const auto off = xa_obj_sym_off(d);
    const auto f = [&]() -> AlVal {
      if (al_eq(xa_obj_sym_sec(d), al_sym("text")) &&
        (al_at_c<2>(s) == int64_t{1}) &&
        (al_at_c<4>(s) == off) &&
        al_truthy(xa_dw_prefix_p(nm, "xfn"))) {
        return al_get(recs, off);
      } else {
        return nullptr;
      }
    }();
    const auto cand = al_if((al_truthy(f) && al_eq(al_at_c<3>(f), true)), [&]() { return al_cat("_", al_at_c<2>(f)); }, [&]() { return nullptr; });
    const auto ok = ((!al_is_null(cand)) && (!(al_has(used, cand))));
    return xa_dwo_m_rename_map(
      al_tail(locals),
      al_tail(syms),
      n_anc,
      al_fx_add(i, int64_t{1}),
      recs,
      al_if(al_truthy(ok), [&]() { return al_put(used, cand, true); }, [&]() { return used; }),
      al_if(al_truthy(ok), [&]() { return al_put(m, al_fx_add(n_anc, i), cand); }, [&]() { return m; })
    );
  }
}

/// Shift `n_value` of every defined `__DATA,__bss` (`n_sect == 3`, `N_SECT`, non-STAB) symbol by `delta`.
[[nodiscard]] AlVal xa_dwo_m_shift_bss_syms(auto sym_list, auto delta, auto acc) {
  if (delta == int64_t{0}) {
    return sym_list;
  } else if (al_is_null(sym_list)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(sym_list);
    const auto nty = al_nth(int64_t{1}, s);
    const auto nsec = al_nth(int64_t{2}, s);
    const auto in_bss = (((nty & int64_t{224}) == int64_t{0}) &&
      ((nty & int64_t{14}) == int64_t{14}) &&
      (nsec == int64_t{3}));
    return xa_dwo_m_shift_bss_syms(
      al_tail(sym_list),
      delta,
      al_cons([&]() -> AlVal {
        if (al_truthy(in_bss)) {
          return al_list(
            al_nth(int64_t{0}, s),
            nty,
            nsec,
            al_nth(int64_t{3}, s),
            al_fx_add(al_nth(int64_t{4}, s), delta)
          );
        } else {
          return s;
        }
      }(), acc)
    );
  }
}

/// Drop the first `k` elements of list `xs`.
[[nodiscard]] AlVal xa_dwo_m_drop(auto xs, auto k) {
  if ((k <= int64_t{0}) || al_is_null(xs)) {
    return xs;
  } else {
    return xa_dwo_m_drop(al_tail(xs), al_fx_sub(k, int64_t{1}));
  }
}

/// Convert parsed `#(name n_type n_sect n_desc n_value)` records to `(name n_type n_sect n_desc n_value)` for
/// `xa-macho-build-strtab`, applying local symbol renames from `rmap` without changing any index.
[[nodiscard]] AlVal xa_dwo_m_syms_to_list(auto syms, auto i, auto rmap, auto acc) {
  if (al_is_null(syms)) {
    return al_reverse(acc);
  } else {
    const auto s = al_head(syms);
    const auto rn = al_get(rmap, i);
    const auto nm = al_if(al_is_null(rn), [&]() { return al_at_c<0>(s); }, [&]() { return rn; });
    return xa_dwo_m_syms_to_list(
      al_tail(syms),
      al_fx_add(i, int64_t{1}),
      rmap,
      al_cons(al_list(nm, al_at_c<1>(s), al_at_c<2>(s), al_at_c<3>(s), al_at_c<4>(s)), acc)
    );
  }
}

/// Sort and serialize a Mach-O relocation list `(r_address . r_word1)` into `(count . flat-bytes)`.
[[nodiscard]] AlVal xa_dwo_m_enc_rel(auto rels) {
  const auto sorted = xa_macho_sort_relocs_desc(rels);
  return al_cons(xa_list_len(sorted), xa_macho_relocs_str_loop(sorted, nullptr, int64_t{0}, nullptr));
}

/// Emit the Mach-O 64 header and load commands (`LC_SEGMENT_64` with 11 sections, or 12 with `__ALIEN,__leaf`,
/// `LC_BUILD_VERSION`, `LC_SYMTAB`, `LC_DYSYMTAB`, 8-byte pad): `hsz` bytes, 1120 or 1200.
[[nodiscard]] AlVal xa_dwo_m_header(auto mh_flags, auto lc_bver, auto lc_dysym, auto vmsize, auto filesize, auto sects, auto sym_off, auto nsyms, auto str_off, auto str_sz, auto hsz) {
  const auto a0 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = nullptr;
    [[maybe_unused]] const auto _x_th_2 = xa_macho_push_u32(int64_t{4277009103LL}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_macho_push_u32(int64_t{16777228}, _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_macho_push_u32(int64_t{0}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_macho_push_u32(int64_t{1}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_macho_push_u32(int64_t{4}, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_macho_push_u32(al_fx_sub(hsz, int64_t{40}), _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_macho_push_u32(mh_flags, _x_th_7);
    return xa_macho_push_u32(int64_t{0}, _x_th_8);
  }();
  const auto a1 = [&]() -> AlVal {
    [[maybe_unused]] const auto _x_th_1 = a0;
    [[maybe_unused]] const auto _x_th_2 = xa_macho_push_u32(int64_t{25}, _x_th_1);
    [[maybe_unused]] const auto _x_th_3 = xa_macho_push_u32(al_fx_sub(hsz, int64_t{168}), _x_th_2);
    [[maybe_unused]] const auto _x_th_4 = xa_macho_push_fixed_str("", int64_t{16}, _x_th_3);
    [[maybe_unused]] const auto _x_th_5 = xa_macho_push_u64(int64_t{0}, _x_th_4);
    [[maybe_unused]] const auto _x_th_6 = xa_macho_push_u64(vmsize, _x_th_5);
    [[maybe_unused]] const auto _x_th_7 = xa_macho_push_u64(hsz, _x_th_6);
    [[maybe_unused]] const auto _x_th_8 = xa_macho_push_u64(filesize, _x_th_7);
    [[maybe_unused]] const auto _x_th_9 = xa_macho_push_u32(int64_t{7}, _x_th_8);
    [[maybe_unused]] const auto _x_th_10 = xa_macho_push_u32(int64_t{7}, _x_th_9);
    [[maybe_unused]] const auto _x_th_11 = xa_macho_push_u32(al_div(al_fx_sub(hsz, int64_t{240}), int64_t{80}), _x_th_10);
    return xa_macho_push_u32(int64_t{0}, _x_th_11);
  }();
  const auto a2 = xa_dwo_m_push_sects(sects, a1);
  const auto head = xa_macho_blist_str_loop(al_reverse(a2), nullptr, int64_t{0}, nullptr);
  const auto symcmd = xa_macho_blist_str_loop(
    al_reverse([&]() -> AlVal {
      [[maybe_unused]] const auto _x_th_1 = nullptr;
      [[maybe_unused]] const auto _x_th_2 = xa_macho_push_u32(int64_t{2}, _x_th_1);
      [[maybe_unused]] const auto _x_th_3 = xa_macho_push_u32(int64_t{24}, _x_th_2);
      [[maybe_unused]] const auto _x_th_4 = xa_macho_push_u32(sym_off, _x_th_3);
      [[maybe_unused]] const auto _x_th_5 = xa_macho_push_u32(nsyms, _x_th_4);
      [[maybe_unused]] const auto _x_th_6 = xa_macho_push_u32(str_off, _x_th_5);
      return xa_macho_push_u32(str_sz, _x_th_6);
    }()),
    nullptr,
    int64_t{0},
    nullptr
  );
  return al_bytes_concat(al_list(head, lc_bver, symcmd, lc_dysym, xa_dw_zeros(int64_t{8})));
}

/// Push a list of 11 (or 12) section descriptors `#(sect seg addr sz off align reloff nreloc flags)` onto byte accumulator `acc`.
[[nodiscard]] AlVal xa_dwo_m_push_sects(auto sects, auto acc) {
  if (al_is_null(sects)) {
    return acc;
  } else {
    const auto s = al_head(sects);
    return xa_dwo_m_push_sects(
      al_tail(sects),
      xa_macho_push_sect64(
        al_at_c<0>(s),
        al_at_c<1>(s),
        al_at_c<2>(s),
        al_at_c<3>(s),
        al_at_c<4>(s),
        al_at_c<5>(s),
        al_at_c<6>(s),
        al_at_c<7>(s),
        al_at_c<8>(s),
        acc
      )
    );
  }
}

/// Assemble the rewritten Mach-O 64 object with untouched `__text`/`__data` bytes, 8 `__DWARF` sections (including
/// `__debug_str`), relocations, renamed `LC_SYMTAB` and `strtab`. `orig` carries `#(mh-flags lc-bver lc-dysym text
/// data bss-addr bss-sz text-pad data-addr trel-n trel-bytes drel-n drel-bytes leaf)` and `dw` carries the 8 DWARF
/// blobs + 6 encoded reloc pairs. A non-nil `leaf` (the `__ALIEN,__leaf` payload) is copied verbatim as the fourth
/// section, its bytes after `__debug_str`, with `__bss` (zerofill) still last in the address space.
[[nodiscard]] AlVal xa_dwo_m_assemble(auto orig, auto dw, auto sym_list) {
  const auto leaf = al_at_c<13>(orig);
  const auto hsz = (al_is_null(leaf) ? int64_t{1120} : int64_t{1200});
  const auto lsz = (al_is_null(leaf) ? int64_t{0} : al_len(leaf));
  const auto text = al_at_c<3>(orig);
  const auto data = al_at_c<4>(orig);
  const auto text_sz = al_len(text);
  const auto data_sz = al_len(data);
  const auto data_addr = al_at_c<8>(orig);
  const auto text_pad = al_at_c<7>(orig);
  const auto data_off = al_fx_add(hsz, data_addr);
  const auto bss_addr = al_at_c<5>(orig);
  const auto bss_sz = al_at_c<6>(orig);
  const auto ab = al_at_c<0>(dw);
  const auto inf = al_at_c<1>(dw);
  const auto ln = al_at_c<2>(dw);
  const auto rg = al_at_c<3>(dw);
  const auto ar = al_at_c<4>(dw);
  const auto fr = al_at_c<5>(dw);
  const auto lc = al_at_c<6>(dw);
  const auto dstr = al_at_c<13>(dw);
  const auto after_data = al_fx_add(data_off, data_sz);
  const auto d0_off = xa_macho_align_up(after_data, int64_t{8});
  const auto d0_pad = al_fx_sub(d0_off, after_data);
  const auto d0_addr = al_fx_sub(d0_off, hsz);
  const auto ab_off = d0_off;
  const auto ab_addr = d0_addr;
  const auto in_off = al_fx_add(ab_off, al_len(ab));
  const auto in_addr = al_fx_add(ab_addr, al_len(ab));
  const auto ln_off = al_fx_add(in_off, al_len(inf));
  const auto ln_addr = al_fx_add(in_addr, al_len(inf));
  const auto rg_off = al_fx_add(ln_off, al_len(ln));
  const auto rg_addr = al_fx_add(ln_addr, al_len(ln));
  const auto ar_off = al_fx_add(rg_off, al_len(rg));
  const auto ar_addr = al_fx_add(rg_addr, al_len(rg));
  const auto ar_end_off = al_fx_add(ar_off, al_len(ar));
  const auto ar_end_addr = al_fx_add(ar_addr, al_len(ar));
  const auto fr_off = xa_macho_align_up(ar_end_off, int64_t{8});
  const auto fr_pad = al_fx_sub(fr_off, ar_end_off);
  const auto fr_addr = xa_macho_align_up(ar_end_addr, int64_t{8});
  const auto lc_off = al_fx_add(fr_off, al_len(fr));
  const auto lc_addr = al_fx_add(fr_addr, al_len(fr));
  const auto ds_off = al_fx_add(lc_off, al_len(lc));
  const auto ds_addr = al_fx_add(lc_addr, al_len(lc));
  const auto ds_end0 = al_fx_add(ds_off, al_len(dstr));
  const auto lf_off = xa_macho_align_up(ds_end0, int64_t{4});
  const auto lf_pad = al_if(al_is_null(leaf), [&]() { return int64_t{0}; }, [&]() { return al_fx_sub(lf_off, ds_end0); });
  const auto lf_addr = al_fx_sub(lf_off, hsz);
  const auto ds_end_off = al_fx_add(al_fx_add(ds_end0, lf_pad), lsz);
  const auto new_bss_addr = xa_macho_align_up(al_fx_sub(ds_end_off, hsz), int64_t{16});
  const auto vmsize = al_fx_add(new_bss_addr, bss_sz);
  const auto filesize = al_fx_sub(ds_end_off, hsz);
  const auto rel0 = xa_macho_align_up(ds_end_off, int64_t{8});
  const auto rel0_pad = al_fx_sub(rel0, ds_end_off);
  const auto tn = al_at_c<9>(orig);
  const auto tb = al_at_c<10>(orig);
  const auto dn = al_at_c<11>(orig);
  const auto db = al_at_c<12>(orig);
  const auto in_r = al_at_c<7>(dw);
  const auto ln_r = al_at_c<8>(dw);
  const auto rg_r = al_at_c<9>(dw);
  const auto ar_r = al_at_c<10>(dw);
  const auto fr_r = al_at_c<11>(dw);
  const auto lc_r = al_at_c<12>(dw);
  const auto trel_off = al_if((tn > int64_t{0}), [&]() { return rel0; }, [&]() { return int64_t{0}; });
  const auto p1 = al_fx_add(rel0, al_len(tb));
  const auto drel_off = al_if((dn > int64_t{0}), [&]() { return p1; }, [&]() { return int64_t{0}; });
  const auto p2 = al_fx_add(p1, al_len(db));
  const auto irel_off = al_if((al_head(in_r) > int64_t{0}), [&]() { return p2; }, [&]() { return int64_t{0}; });
  const auto p3 = al_fx_add(p2, al_len(al_tail(in_r)));
  const auto lrel_off = al_if((al_head(ln_r) > int64_t{0}), [&]() { return p3; }, [&]() { return int64_t{0}; });
  const auto p4 = al_fx_add(p3, al_len(al_tail(ln_r)));
  const auto rgrel_off = al_if((al_head(rg_r) > int64_t{0}), [&]() { return p4; }, [&]() { return int64_t{0}; });
  const auto p5 = al_fx_add(p4, al_len(al_tail(rg_r)));
  const auto arel_off = al_if((al_head(ar_r) > int64_t{0}), [&]() { return p5; }, [&]() { return int64_t{0}; });
  const auto p6 = al_fx_add(p5, al_len(al_tail(ar_r)));
  const auto frel_off = al_if((al_head(fr_r) > int64_t{0}), [&]() { return p6; }, [&]() { return int64_t{0}; });
  const auto p7 = al_fx_add(p6, al_len(al_tail(fr_r)));
  const auto lcrel_off = al_if((al_head(lc_r) > int64_t{0}), [&]() { return p7; }, [&]() { return int64_t{0}; });
  const auto p8 = al_fx_add(p7, al_len(al_tail(lc_r)));
  const auto sym_off = xa_macho_align_up(p8, int64_t{8});
  const auto sym_pad = al_fx_sub(sym_off, p8);
  const auto sym_list2 = xa_dwo_m_shift_bss_syms(sym_list, al_fx_sub(new_bss_addr, bss_addr), nullptr);
  const auto nsyms = xa_list_len(sym_list2);
  const auto str_off = al_fx_add(sym_off, al_fx_mul(nsyms, int64_t{16}));
  const auto st_res = xa_macho_build_strtab(
    sym_list2,
    int64_t{1},
    al_list(al_bytes_byte(int64_t{0})),
    nullptr
  );
  const auto sects = al_list(
    std::vector<AlVal>{
      "__text",
      "__TEXT",
      int64_t{0},
      text_sz,
      hsz,
      int64_t{4},
      trel_off,
      tn,
      int64_t{2147484672LL},
    },
    std::vector<AlVal>{
      "__data",
      "__DATA",
      data_addr,
      data_sz,
      data_off,
      int64_t{4},
      drel_off,
      dn,
      int64_t{0},
    },
    std::vector<AlVal>{
      "__bss",
      "__DATA",
      new_bss_addr,
      bss_sz,
      int64_t{0},
      int64_t{4},
      int64_t{0},
      int64_t{0},
      int64_t{1},
    },
    [&]() -> AlVal {
      if (al_is_null(leaf)) {
        return nullptr;
      } else {
        return std::vector<AlVal>{
          "__leaf",
          "__ALIEN",
          lf_addr,
          lsz,
          lf_off,
          int64_t{2},
          int64_t{0},
          int64_t{0},
          int64_t{33554432},
        };
      }
    }(),
    std::vector<AlVal>{
      "__debug_abbrev",
      "__DWARF",
      ab_addr,
      al_len(ab),
      ab_off,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{33554432},
    },
    std::vector<AlVal>{
      "__debug_info",
      "__DWARF",
      in_addr,
      al_len(inf),
      in_off,
      int64_t{0},
      irel_off,
      al_head(in_r),
      int64_t{33554432},
    },
    std::vector<AlVal>{
      "__debug_line",
      "__DWARF",
      ln_addr,
      al_len(ln),
      ln_off,
      int64_t{0},
      lrel_off,
      al_head(ln_r),
      int64_t{33554432},
    },
    std::vector<AlVal>{
      "__debug_ranges",
      "__DWARF",
      rg_addr,
      al_len(rg),
      rg_off,
      int64_t{0},
      rgrel_off,
      al_head(rg_r),
      int64_t{33554432},
    },
    std::vector<AlVal>{
      "__debug_aranges",
      "__DWARF",
      ar_addr,
      al_len(ar),
      ar_off,
      int64_t{0},
      arel_off,
      al_head(ar_r),
      int64_t{33554432},
    },
    std::vector<AlVal>{
      "__debug_frame",
      "__DWARF",
      fr_addr,
      al_len(fr),
      fr_off,
      int64_t{3},
      frel_off,
      al_head(fr_r),
      int64_t{33554432},
    },
    std::vector<AlVal>{
      "__debug_loc",
      "__DWARF",
      lc_addr,
      al_len(lc),
      lc_off,
      int64_t{0},
      lcrel_off,
      al_head(lc_r),
      int64_t{33554432},
    },
    std::vector<AlVal>{
      "__debug_str",
      "__DWARF",
      ds_addr,
      al_len(dstr),
      ds_off,
      int64_t{0},
      int64_t{0},
      int64_t{0},
      int64_t{33554432},
    }
  );
  const auto hdr = xa_dwo_m_header(
    al_at_c<0>(orig),
    al_at_c<1>(orig),
    al_at_c<2>(orig),
    vmsize,
    filesize,
    xa_be_leaf_drop_nils(sects, nullptr),
    sym_off,
    nsyms,
    str_off,
    al_nth(int64_t{0}, st_res),
    hsz
  );
  return al_bytes_concat(al_list(
    hdr,
    text,
    xa_dw_zeros(text_pad),
    data,
    xa_dw_zeros(d0_pad),
    ab,
    inf,
    ln,
    rg,
    ar,
    xa_dw_zeros(fr_pad),
    fr,
    lc,
    dstr,
    xa_dw_zeros(lf_pad),
    al_if(al_is_null(leaf), [&]() { return ""; }, [&]() { return leaf; }),
    xa_dw_zeros(rel0_pad),
    tb,
    db,
    al_tail(in_r),
    al_tail(ln_r),
    al_tail(rg_r),
    al_tail(ar_r),
    al_tail(fr_r),
    al_tail(lc_r),
    xa_dw_zeros(sym_pad),
    xa_macho_nlists_str_loop(al_nth(int64_t{2}, st_res), nullptr, int64_t{0}, nullptr),
    al_nth(int64_t{1}, st_res)
  ));
}

/// Add Apple `__DWARF` 4 sections, AArch64 CFI (including callee-saved x19..x28) and `ARM64_RELOC_UNSIGNED`
/// relocations to the Mach-O 64 `MH_OBJECT` byte string `b`, with optional `sym-info` and in-memory `extra`.
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xa_dwarf_obj_macho_add_ext(auto b, auto dbg, auto sym_info, auto extra) {
  if (al_truthy(xa_obj_leaf_twin_bytes_p(b))) {
    return b;
  } else if (!al_truthy(xa_dwo_m_layout_ok_p(b))) {
    throw std::runtime_error(al_str("-g: debug info supports the ARM64 Mach-O 64 objects of the Alien object writer only"));
  } else {
    const auto d = xa_dwo_m_leaf_d(b);
    const auto text_sz = xa_dwo_rd(b, int64_t{144}, int64_t{8});
    const auto text_off = xa_dwo_rd(b, int64_t{152}, int64_t{4});
    const auto trel_off = xa_dwo_rd(b, int64_t{160}, int64_t{4});
    const auto n_trel = xa_dwo_rd(b, int64_t{164}, int64_t{4});
    const auto data_addr = xa_dwo_rd(b, int64_t{216}, int64_t{8});
    const auto data_sz = xa_dwo_rd(b, int64_t{224}, int64_t{8});
    const auto data_off = xa_dwo_rd(b, int64_t{232}, int64_t{4});
    const auto drel_off = xa_dwo_rd(b, int64_t{240}, int64_t{4});
    const auto n_drel = xa_dwo_rd(b, int64_t{244}, int64_t{4});
    const auto bss_addr = xa_dwo_rd(b, int64_t{296}, int64_t{8});
    const auto bss_sz = xa_dwo_rd(b, int64_t{304}, int64_t{8});
    const auto sym_off = xa_dwo_rd(b, al_fx_add(int64_t{376}, d), int64_t{4});
    const auto nsyms = xa_dwo_rd(b, al_fx_add(int64_t{380}, d), int64_t{4});
    const auto str_off = xa_dwo_rd(b, al_fx_add(int64_t{384}, d), int64_t{4});
    const auto str_sz = xa_dwo_rd(b, al_fx_add(int64_t{388}, d), int64_t{4});
    const auto n_loc = xa_dwo_rd(b, al_fx_add(int64_t{404}, d), int64_t{4});
    const auto leaf = al_if((d == int64_t{0}), [&]() { return nullptr; }, [&]() { return al_sub(b, xa_dwo_rd(b, int64_t{392}, int64_t{4}), al_fx_add(xa_dwo_rd(b, int64_t{392}, int64_t{4}), xa_dwo_rd(b, int64_t{384}, int64_t{8}))); });
    const auto text = al_sub(b, text_off, al_fx_add(text_off, text_sz));
    const auto data = al_sub(b, data_off, al_fx_add(data_off, data_sz));
    const auto strtab = al_sub(b, str_off, al_fx_add(str_off, str_sz));
    const auto syms = xa_dwo_m_nlists(b, sym_off, int64_t{0}, nsyms, strtab, nullptr);
    const auto rel1 = xa_dwo_m_rel1(int64_t{1});
    const auto bs = [&]() -> AlVal {
      if (al_is_pair(sym_info)) {
        return xa_dwo_m_bundle_syms(
          al_append(al_head(sym_info), al_tail(sym_info)),
          data,
          AlMap{},
          AlMap{},
          nullptr
        );
      } else {
        return std::vector<AlVal>{xa_dwo_m_symtab_lmap(syms, AlMap{}), AlMap{}, nullptr};
      }
    }();
    const auto lmap = al_at_c<0>(bs);
    const auto usrcs = al_nth(int64_t{1}, dbg);
    const auto rsrcs = al_nth(int64_t{2}, dbg);
    const auto sc = xa_dw_scan_sources(usrcs);
    const auto ctx = std::vector<AlVal>{
      lmap,
      al_at_c<1>(bs),
      xa_dw_lam_owners(al_at_c<2>(bs), AlMap{}),
      al_at_c<0>(sc),
      al_at_c<1>(sc),
      xa_dw_scan_rt_sources(rsrcs, int64_t{1}, AlMap{}, true),
      al_fx_add(al_len(rsrcs), int64_t{1}),
    };
    const auto fs = xa_dw_fill_lines(
      xa_dw_fn_records(xa_dwc_isort(al_map_keys(lmap)), text_sz, ctx, nullptr),
      al_at_c<2>(sc)
    );
    const auto fr0 = xa_dw_debug_frame(
      text,
      int64_t{0},
      xa_be_leaf_cfi_funcs(
        xa_dw_cfi_funcs(fs, int64_t{0}, nullptr),
        xa_be_leaf_extra_recs(extra),
        nullptr
      ),
      true
    );
    const auto frels = xa_dwo_m_frame_rels(al_at_c<3>(fr0), rel1, nullptr);
    const auto disp = xa_dw_display(dbg);
    const auto ufs = xa_dw_filter_user(fs, true, nullptr);
    const auto ex = xa_dwo_build_extra(ufs, text, sc, extra, true, rel1, xa_dw_scan_structs(usrcs));
    const auto dw0 = xa_dwo_m_debug_sections(
      ufs,
      al_head(ex),
      al_tail(ex),
      al_at_c<1>(disp),
      xa_dw_filter_user(fs, nullptr, nullptr),
      al_append(al_at_c<3>(disp), al_list("<alien-runtime>")),
      al_at_c<0>(disp),
      al_at_c<2>(disp),
      rel1
    );
    const auto n_anc = al_if(al_is_pair(sym_info), [&]() { return al_fx_sub(n_loc, xa_list_len(al_head(sym_info))); }, [&]() { return int64_t{-1}; });
    const auto rmap = [&]() -> AlVal {
      if (al_is_pair(sym_info) && (n_anc >= int64_t{0})) {
        return xa_dwo_m_rename_map(
          al_head(sym_info),
          xa_dwo_m_drop(syms, n_anc),
          n_anc,
          int64_t{0},
          xa_dwo_rec_map(fs, AlMap{}),
          xa_dwo_m_sym_name_set(syms, AlMap{}),
          AlMap{}
        );
      } else {
        return AlMap{};
      }
    }();
    const auto sym_list = xa_dwo_m_syms_to_list(syms, int64_t{0}, rmap, nullptr);
    const auto orig = std::vector<AlVal>{
      xa_dwo_rd(b, int64_t{24}, int64_t{4}),
      al_sub(b, al_fx_add(int64_t{344}, d), al_fx_add(int64_t{368}, d)),
      al_sub(b, al_fx_add(int64_t{392}, d), al_fx_add(int64_t{472}, d)),
      text,
      data,
      bss_addr,
      bss_sz,
      al_fx_sub(data_addr, text_sz),
      data_addr,
      n_trel,
      al_if((n_trel > int64_t{0}), [&]() { return al_sub(b, trel_off, al_fx_add(trel_off, al_fx_mul(n_trel, int64_t{8}))); }, [&]() { return ""; }),
      n_drel,
      al_if((n_drel > int64_t{0}), [&]() { return al_sub(b, drel_off, al_fx_add(drel_off, al_fx_mul(n_drel, int64_t{8}))); }, [&]() { return ""; }),
      leaf,
    };
    const auto dw = std::vector<AlVal>{
      xa_dw_abbrev(),
      al_at_c<0>(dw0),
      al_at_c<2>(dw0),
      al_at_c<4>(dw0),
      al_at_c<6>(dw0),
      al_at_c<0>(fr0),
      al_at_c<8>(dw0),
      xa_dwo_m_enc_rel(al_at_c<1>(dw0)),
      xa_dwo_m_enc_rel(al_at_c<3>(dw0)),
      xa_dwo_m_enc_rel(al_at_c<5>(dw0)),
      xa_dwo_m_enc_rel(al_at_c<7>(dw0)),
      xa_dwo_m_enc_rel(frels),
      xa_dwo_m_enc_rel(al_at_c<9>(dw0)),
      al_at_c<10>(dw0),
    };
    return xa_dwo_m_assemble(orig, dw, sym_list);
  }
}

/// Build the `-g` source description list from parsed `xa-compile-air-obj-cli` options, or nil when `-g` is off.
[[nodiscard]] AlVal xa_dwarf_obj_cli_dbg(auto opts) {
  if (al_is_null(al_get(opts, "debug-comp-dir"))) {
    return nullptr;
  } else {
    return al_list(
      al_get(opts, "debug-comp-dir"),
      al_reverse(al_get(opts, "debug-src")),
      al_reverse(al_get(opts, "debug-rt")),
      al_reverse(al_get(opts, "debug-map")),
      al_get(opts, "debug-rt-root")
    );
  }
}

/// True for an Apple Mach-O 64 target triple supported by `-g`.
[[nodiscard]] AlVal xa_dwo_apple_target_p(auto tgt) {
  return (al_equal(tgt, "aarch64-apple-darwin") ||
    al_equal(tgt, "aarch64-apple-ios") ||
    al_equal(tgt, "aarch64-apple-ios-sim"));
}

/// Options of `xa-compile-air-obj-cli` beyond its own table: the `-g` source description (`--debug-comp-dir <dir>`,
/// repeated `--debug-src <path>`, `--debug-rt <path>` and `--debug-map OLD=NEW`, and `--debug-rt-root <dir>`), and the
/// Apple qualification twin flags `--leaf-twin-elf` / `--leaf-twin-manifest` (`src/xa_be_leaf_meta.aln`); anything
/// else is the unknown-option error.
[[nodiscard]] AlVal xa_dwarf_obj_cli_opt(auto a, auto rest, auto opts) {
  if (al_equal(a, "--leaf-twin-elf")) {
    return xa_obj_cli_parse(rest, al_put(opts, "leaf-twin", al_sym("elf")));
  } else if (al_equal(a, "--leaf-twin-manifest")) {
    return xa_obj_cli_parse(rest, al_put(opts, "leaf-twin", al_sym("manifest")));
  } else if (al_is_null(rest)) {
    throw std::runtime_error(al_str(al_cat("xa-compile-air-obj-cli: unknown option: ", al_str(a))));
  } else if (al_equal(a, "--debug-comp-dir")) {
    return xa_obj_cli_parse(al_tail(rest), al_put(opts, "debug-comp-dir", al_head(rest)));
  } else if (al_equal(a, "--debug-src")) {
    return xa_obj_cli_parse(
      al_tail(rest),
      al_put(opts, "debug-src", al_cons(al_head(rest), al_get(opts, "debug-src")))
    );
  } else if (al_equal(a, "--debug-rt")) {
    return xa_obj_cli_parse(
      al_tail(rest),
      al_put(opts, "debug-rt", al_cons(al_head(rest), al_get(opts, "debug-rt")))
    );
  } else if (al_equal(a, "--debug-rt-root")) {
    return xa_obj_cli_parse(al_tail(rest), al_put(opts, "debug-rt-root", al_head(rest)));
  } else if (al_equal(a, "--debug-map")) {
    const auto eqp = al_string_find(al_head(rest), "=", int64_t{0});
    if (eqp <= int64_t{0}) {
      throw std::runtime_error(al_str(al_cat("xa-compile-air-obj-cli: --debug-map expects OLD=NEW, got: ", al_head(rest))));
    } else {
      return xa_obj_cli_parse(
        al_tail(rest),
        al_put(opts, "debug-map", al_cons(al_cons(al_sub(al_head(rest), int64_t{0}, eqp), al_sub(al_head(rest), al_fx_add(eqp, int64_t{1}), al_len(al_head(rest)))), al_get(opts, "debug-map")))
      );
    }
  } else {
    throw std::runtime_error(al_str(al_cat("xa-compile-air-obj-cli: unknown option: ", al_str(a))));
  }
}

/// Rewrite object file `path` in place with DWARF debug info using `xa-dwarf-obj-add` (auto-detecting ELF64 or
/// Mach-O 64 by magic bytes). Returns 0.
// effects: (!fs !try)
[[nodiscard]] AlVal xa_dwarf_obj_add_file(auto path, auto dbg) {
  (void)(al_write_file(path, xa_dwarf_obj_add(al_read_file(path), dbg)));
  return int64_t{0};
}

/// After `xa-compile-air-obj-cli` wrote `out-obj`: supported targets (`x86-64-linux`, `aarch64-linux`,
/// `x86-64-linux-android`, `aarch64-linux-android`, and Apple Silicon Mach-O 64) already receive full DWARF in
/// `xa-obj-finish-*`; unsupported targets fail closed here.
// effects: (!fs !try)
[[nodiscard]] AlVal xa_dwarf_obj_cli_post(auto opts, [[maybe_unused]] auto out_obj) {
  const auto tgt = al_get(opts, "target");
  if (al_is_null(al_get(opts, "debug-comp-dir"))) {
    return int64_t{0};
  } else if (al_truthy(xa_dwo_apple_target_p(tgt)) ||
    al_equal(tgt, "x86-64-linux") ||
    al_equal(tgt, "aarch64-linux") ||
    al_equal(tgt, "x86-64-linux-android") ||
    al_equal(tgt, "aarch64-linux-android")) {
    return int64_t{0};
  } else {
    throw std::runtime_error(al_str(al_cat("-g: debug info is not supported for --target ", al_str(tgt), " yet")));
  }
}

