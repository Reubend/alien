// [Alien pure view (cpp) | 143 fns, 0 structs | 0 effectful]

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
template <typename A, typename B> inline auto al_shl(const A& a, const B& b) {
  using DA = std::decay_t<A>; using DB = std::decay_t<B>;
  if constexpr (std::is_integral_v<DA> && !std::is_same_v<DA, bool> && std::is_integral_v<DB> && !std::is_same_v<DB, bool>) {
    return al_fx_wrap(static_cast<uint64_t>(static_cast<int64_t>(a)) << (static_cast<uint64_t>(static_cast<int64_t>(b)) & 63ULL));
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
inline std::string al_bytes_byte(int64_t b) { return std::string(1, static_cast<char>(b & 255)); }

[[nodiscard]] AlVal xa_dwc_mem_disp(auto s, auto j);
[[nodiscard]] AlVal xa_dwc_mem_rbp_p(auto s, auto j, auto rex);
[[nodiscard]] AlVal xa_dwc_step_strong(auto st, auto pk, auto a64);
[[nodiscard]] AlVal xa_dwc_step_frame(auto st, auto pk, auto a64);
[[nodiscard]] AlVal xa_dwc_rev_onto(auto rev, auto tail);
[[nodiscard]] AlVal xa_dwc_sp_walk(auto work, auto all, auto fnlen, auto fuel, auto res);
[[nodiscard]] AlVal xa_dwc_sp_merge(auto res, auto v);
[[nodiscard]] AlVal xa_dwc_evs_from(auto all, auto t2);
[[nodiscard]] AlVal xa_dwc_cs_reg_p(auto r);
[[nodiscard]] AlVal xa_dwc_cs_scan_checked(auto s, auto off, auto fnlen, auto evs, auto tgts);
[[nodiscard]] AlVal xa_dwc_cs_keep_clean(auto fwd, auto bad, auto acc);
[[nodiscard]] AlVal xa_dwc_rbp_wr_0f(auto s, auto i, auto end, auto fl, auto rex);
[[nodiscard]] AlVal xa_dwc_rbp_wr_vex(auto s, auto i, auto end, auto b);
[[nodiscard]] AlVal xa_dwc_cs_raw_clobbers(auto s, auto i, auto end, auto saves, auto dup, auto acc);
[[nodiscard]] AlVal xa_dwc_cs_consumes_p(auto phase, auto k, auto a, auto sp, auto acc);
[[nodiscard]] AlVal xa_dwc_cs_has_reg_p(auto acc, auto r);
[[nodiscard]] AlVal xa_dwc_cs_has_slot_p(auto acc, auto slot);
[[nodiscard]] AlVal xa_dwc_cs_target_in_p(auto tgts, auto p);
[[nodiscard]] AlVal xa_dwc_cs_result(auto acc);
[[nodiscard]] AlVal xa_dwc_cs_result_rsp(auto acc);
[[nodiscard]] AlVal xa_dwc_cs_offs(auto acc, auto out);
[[nodiscard]] AlVal xa_dwc_cs_saves(auto acc, auto out);
[[nodiscard]] AlVal xa_dwc_cs_mark(auto evs, auto p, auto acc);
[[nodiscard]] AlVal xa_dwc_rule(auto st0);
[[nodiscard]] AlVal xa_dwc_rule_entry(auto a64);
[[nodiscard]] AlVal xa_dwc_st_entry_a64();
[[nodiscard]] AlVal xa_dwc_emit_rule(auto prev, auto cur, auto acc, auto a64, auto cs);
[[nodiscard]] AlVal xa_dwc_emit_advance(auto d, auto acc);
[[nodiscard]] AlVal xa_dwc_bytes_loop(auto rev, auto acc);

/// One-byte opcode map. Immediate kinds: 0 none, 1 imm8, 2 imm16/32 (`66` selects 16), 3 imm16, 4 imm16/32/64
/// (`B8`-`BF`), 5 moffs (8 bytes, 4 with `67`), 6 imm16+imm8 (`enter`), 7 group (`F6`/`F7` /0 and /1 only).
[[nodiscard]] AlVal xa_dwc_op1_tbl() {
  return "1111240011112400111124001111240011112400111124001111240011112400000000000000000000000000000000000001000045230000222222222222222235331111111111110000000000000000::::000024000000222222228888888833600035<060020011112200111111112222222244020000000000?\?00000011";
}

/// Two-byte (`0F xx`) opcode map with the same encoding; `0F 38` and `0F 3A` are escapes handled by the decoder.
[[nodiscard]] AlVal xa_dwc_op2_tbl() {
  return "1111100000101103111111111111111111111111111111110000000011111111111111111111111111111111111111111111111111111111333311101111111144444444444444441111111111111111000131110001311111111111113111111131333100000000111111111111111111111111111111111111111111111111";
}

/// Pack a decoded instruction; 0 is reserved for an undecodable byte sequence.
[[nodiscard]] AlVal xa_dwc_pk(auto len, auto kind, auto arg) {
  return al_fx_add(al_fx_add(len, al_shl(kind, int64_t{5})), al_shl(al_fx_add(arg, int64_t{1099511627776LL}), int64_t{10}));
}

/// Byte length of a packed instruction record.
[[nodiscard]] AlVal xa_dwc_pk_len(auto pk) {
  return (pk & int64_t{31});
}

/// Kind code of a packed instruction record.
[[nodiscard]] AlVal xa_dwc_pk_kind(auto pk) {
  return (al_shr(pk, int64_t{5}) & int64_t{31});
}

/// Signed argument of a packed instruction record.
[[nodiscard]] AlVal xa_dwc_pk_arg(auto pk) {
  return al_fx_sub(al_shr(pk, int64_t{10}), int64_t{1099511627776LL});
}

/// Call argument of an indirect call: a displacement no function can have, so it never names an internal target.
[[nodiscard]] AlVal xa_dwc_no_target() {
  return int64_t{549755813888LL};
}

/// Read the little-endian signed immediate of `n` bytes (1, 2 or 4) at `i`.
[[nodiscard]] AlVal xa_dwc_simm(auto s, auto i, auto n) {
  if (n == int64_t{1}) {
    const auto b = al_at(s, i);
    if (b >= int64_t{128}) {
      return al_fx_sub(b, int64_t{256});
    } else {
      return b;
    }
  } else if (n == int64_t{2}) {
    const auto v = (al_at(s, i) | al_shl(al_at(s, al_fx_add(i, int64_t{1})), int64_t{8}));
    if (v >= int64_t{32768}) {
      return al_fx_sub(v, int64_t{65536});
    } else {
      return v;
    }
  } else if (n == int64_t{4}) {
    const auto v = ((al_at(s, i) | al_shl(al_at(s, al_fx_add(i, int64_t{1})), int64_t{8})) | (al_shl(al_at(s, al_fx_add(i, int64_t{2})), int64_t{16}) | al_shl(al_at(s, al_fx_add(i, int64_t{3})), int64_t{24})));
    if (v >= int64_t{2147483648LL}) {
      return al_fx_sub(v, int64_t{4294967296LL});
    } else {
      return v;
    }
  } else {
    return int64_t{0};
  }
}

/// Byte count of a ModRM byte at `j` plus its SIB byte and displacement, or -1 when they run past `end`.
[[nodiscard]] AlVal xa_dwc_modrm_size(auto s, auto j, auto end) {
  if (j >= end) {
    return int64_t{-1};
  } else {
    const auto m = al_at(s, j);
    const auto md = al_shr(m, int64_t{6});
    const auto rm = (m & int64_t{7});
    if (md == int64_t{3}) {
      return int64_t{1};
    } else {
      const auto sib_p = (rm == int64_t{4});
      const auto base = al_if((al_truthy(sib_p) && (al_fx_add(j, int64_t{1}) < end)), [&]() { return (al_at(s, al_fx_add(j, int64_t{1})) & int64_t{7}); }, [&]() { return int64_t{-1}; });
      const auto disp = [&]() -> AlVal {
        if (md == int64_t{1}) {
          return int64_t{1};
        } else if (md == int64_t{2}) {
          return int64_t{4};
        } else if (rm == int64_t{5}) {
          return int64_t{4};
        } else if (al_truthy(sib_p) && (base == int64_t{5})) {
          return int64_t{4};
        } else {
          return int64_t{0};
        }
      }();
      const auto n = al_fx_add(int64_t{1}, al_fx_add((al_truthy(sib_p) ? int64_t{1} : int64_t{0}), disp));
      if (al_fx_add(j, n) > end) {
        return int64_t{-1};
      } else {
        return n;
      }
    }
  }
}

/// Immediate byte count for immediate kind `ik` under prefix flags `fl` (1 = `66`, 2 = `67`), REX byte `rex` and
/// ModRM reg field `reg` (only the `F6`/`F7` group depends on it).
[[nodiscard]] AlVal xa_dwc_imm_size(auto ik, auto op, auto fl, auto rex, auto reg) {
  if (ik == int64_t{0}) {
    return int64_t{0};
  } else if (ik == int64_t{1}) {
    return int64_t{1};
  } else if (ik == int64_t{2}) {
    if ((fl & int64_t{1}) == int64_t{0}) {
      return int64_t{4};
    } else {
      return int64_t{2};
    }
  } else if (ik == int64_t{3}) {
    return int64_t{2};
  } else if (ik == int64_t{4}) {
    if (!((rex & int64_t{8}) == int64_t{0})) {
      return int64_t{8};
    } else if (!((fl & int64_t{1}) == int64_t{0})) {
      return int64_t{2};
    } else {
      return int64_t{4};
    }
  } else if (ik == int64_t{5}) {
    if ((fl & int64_t{2}) == int64_t{0}) {
      return int64_t{8};
    } else {
      return int64_t{4};
    }
  } else if (ik == int64_t{6}) {
    return int64_t{3};
  } else if (reg >= int64_t{2}) {
    return int64_t{0};
  } else if (op == int64_t{246}) {
    return int64_t{1};
  } else if ((fl & int64_t{1}) == int64_t{0}) {
    return int64_t{4};
  } else {
    return int64_t{2};
  }
}

/// ModRM reg field extended by REX.R.
[[nodiscard]] AlVal xa_dwc_mreg(auto m, auto rex) {
  return ((al_shr(m, int64_t{3}) & int64_t{7}) | (((rex & int64_t{4}) == int64_t{0}) ? int64_t{0} : int64_t{8}));
}

/// ModRM rm field extended by REX.B.
[[nodiscard]] AlVal xa_dwc_mrm(auto m, auto rex) {
  return ((m & int64_t{7}) | (((rex & int64_t{1}) == int64_t{0}) ? int64_t{0} : int64_t{8}));
}

/// Clobber mask (1 = rsp, 2 = rbp) of a write to register `r`; an 8-bit write without any REX prefix names
/// AH/CH rather than SPL/BPL and clobbers neither.
[[nodiscard]] AlVal xa_dwc_dest_mask(auto r, auto is8, auto rex) {
  if (al_truthy(is8) && (rex == int64_t{0})) {
    return int64_t{0};
  } else if (r == int64_t{4}) {
    return int64_t{1};
  } else if (r == int64_t{5}) {
    return int64_t{2};
  } else {
    return int64_t{0};
  }
}

/// Clobber mask of a write to the ModRM rm operand: only a register operand (mod 3) is a register write.
[[nodiscard]] AlVal xa_dwc_rm_dest_mask(auto m, auto rex, auto is8) {
  if (al_shr(m, int64_t{6}) == int64_t{3}) {
    return xa_dwc_dest_mask(xa_dwc_mrm(m, rex), is8, rex);
  } else {
    return int64_t{0};
  }
}

/// Packed record for an instruction whose only frame effect is the clobber `mask`.
[[nodiscard]] AlVal xa_dwc_clobber(auto len, auto mask) {
  if (mask == int64_t{0}) {
    return xa_dwc_pk(len, int64_t{0}, int64_t{0});
  } else {
    return xa_dwc_pk(len, al_fx_add(int64_t{12}, mask), int64_t{0});
  }
}

/// Classify the `81`/`83` group (and `80`/`82` on byte registers): 64-bit `sub`/`add rsp, imm` are tracked (the
/// immediate at `k` has `isz` bytes), a compare writes nothing and every other register write to rsp or rbp is a
/// clobber.
[[nodiscard]] AlVal xa_dwc_cls_grp1(auto s, auto k, auto isz, auto len, auto op, auto m, auto rex) {
  const auto reg = (al_shr(m, int64_t{3}) & int64_t{7});
  const auto is8 = ((op == int64_t{128}) || (op == int64_t{130}));
  const auto rsp64 = ((al_shr(m, int64_t{6}) == int64_t{3}) &&
    (xa_dwc_mrm(m, rex) == int64_t{4}) &&
    (!((rex & int64_t{8}) == int64_t{0})));
  if (reg == int64_t{7}) {
    return xa_dwc_pk(len, int64_t{0}, int64_t{0});
  } else if (al_truthy(rsp64) && (!al_truthy(is8)) && (reg == int64_t{5})) {
    return xa_dwc_pk(len, int64_t{3}, xa_dwc_simm(s, k, isz));
  } else if (al_truthy(rsp64) && (!al_truthy(is8)) && (reg == int64_t{0})) {
    return xa_dwc_pk(len, int64_t{4}, xa_dwc_simm(s, k, isz));
  } else {
    return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, is8));
  }
}

/// Classify `89`/`8B` register moves: `mov rbp, rsp` and `mov rsp, rbp` (64-bit) are tracked; any other write to
/// rsp or rbp is a clobber. `dst` and `src` are the REX-extended destination and source registers.
[[nodiscard]] AlVal xa_dwc_cls_mov(auto len, auto m, auto rex, auto dst, auto src) {
  if ((al_shr(m, int64_t{6}) == int64_t{3}) &&
    (!((rex & int64_t{8}) == int64_t{0})) &&
    (dst == int64_t{5}) &&
    (src == int64_t{4})) {
    return xa_dwc_pk(len, int64_t{5}, int64_t{0});
  } else if ((al_shr(m, int64_t{6}) == int64_t{3}) &&
    (!((rex & int64_t{8}) == int64_t{0})) &&
    (dst == int64_t{4}) &&
    (src == int64_t{5})) {
    return xa_dwc_pk(len, int64_t{6}, int64_t{0});
  } else {
    return xa_dwc_clobber(len, xa_dwc_dest_mask(dst, nullptr, rex));
  }
}

/// Classify an `89` store to memory: a 64-bit `mov [rbp-d], reg` of a callee-saved register to an 8-byte slot (a raw
/// frame's save, kind 23 with arg `reg + 32 * d`) is tracked; any other store writes no register.
[[nodiscard]] AlVal xa_dwc_cls_store(auto s, auto j, auto len, auto m, auto rex) {
  const auto src = xa_dwc_mreg(m, rex);
  const auto d = al_fx_sub(int64_t{0}, xa_dwc_mem_disp(s, j));
  if ((!((rex & int64_t{8}) == int64_t{0})) &&
    al_truthy(xa_dwc_mem_rbp_p(s, j, rex)) &&
    al_truthy(xa_dwc_cs_reg_p(src)) &&
    (d > int64_t{0}) &&
    ((d & int64_t{7}) == int64_t{0})) {
    return xa_dwc_pk(len, int64_t{23}, al_fx_add(src, al_fx_mul(int64_t{32}, d)));
  } else {
    return xa_dwc_pk(len, int64_t{0}, int64_t{0});
  }
}

/// Displacement of the memory operand whose ModRM byte is at `j` (0 when it has none).
[[nodiscard]] AlVal xa_dwc_mem_disp(auto s, auto j) {
  const auto m = al_at(s, j);
  const auto md = al_shr(m, int64_t{6});
  const auto at = al_if(((m & int64_t{7}) == int64_t{4}), [&]() { return al_fx_add(j, int64_t{2}); }, [&]() { return al_fx_add(j, int64_t{1}); });
  if (md == int64_t{1}) {
    return xa_dwc_simm(s, at, int64_t{1});
  } else if (md == int64_t{2}) {
    return xa_dwc_simm(s, at, int64_t{4});
  } else {
    return int64_t{0};
  }
}

/// True when the ModRM memory operand at `j` is exactly `[rsp + disp]` (SIB base rsp, no index, no REX.B/X).
[[nodiscard]] AlVal xa_dwc_mem_rsp_p(auto s, auto j, auto rex) {
  const auto m = al_at(s, j);
  return al_and(
    (!(al_shr(m, int64_t{6}) == int64_t{3})),
    [&]() -> AlVal {
      return al_and(
        ((m & int64_t{7}) == int64_t{4}),
        [&]() -> AlVal {
          return al_and(
            ((rex & int64_t{3}) == int64_t{0}),
            [&]() -> AlVal {
              return [&]() -> AlVal {
                const auto sib = al_at(s, al_fx_add(j, int64_t{1}));
                return (((sib & int64_t{7}) == int64_t{4}) &&
                  ((al_shr(sib, int64_t{3}) & int64_t{7}) == int64_t{4}));
              }();
            }
          );
        }
      );
    }
  );
}

/// True when the ModRM memory operand at `j` is exactly `[rbp + disp8/32]` (no SIB, no REX.B).
[[nodiscard]] AlVal xa_dwc_mem_rbp_p(auto s, auto j, auto rex) {
  const auto m = al_at(s, j);
  const auto md = al_shr(m, int64_t{6});
  return (((md == int64_t{1}) || (md == int64_t{2})) &&
    ((m & int64_t{7}) == int64_t{5}) &&
    ((rex & int64_t{1}) == int64_t{0}));
}

/// Classify `lea`: `lea rsp, [rbp+d]`, `lea rsp, [rsp+d]` and `lea rbp, [rsp+d]` (64-bit) are tracked; any other
/// `lea` into rsp or rbp is a clobber.
[[nodiscard]] AlVal xa_dwc_cls_lea(auto s, auto j, auto len, auto m, auto rex) {
  const auto dst = xa_dwc_mreg(m, rex);
  const auto w = (!((rex & int64_t{8}) == int64_t{0}));
  if (al_truthy(w) && (dst == int64_t{4}) && al_truthy(xa_dwc_mem_rbp_p(s, j, rex))) {
    return xa_dwc_pk(len, int64_t{16}, xa_dwc_mem_disp(s, j));
  } else if (al_truthy(w) && (dst == int64_t{4}) && al_truthy(xa_dwc_mem_rsp_p(s, j, rex))) {
    const auto d = xa_dwc_mem_disp(s, j);
    if (d < int64_t{0}) {
      return xa_dwc_pk(len, int64_t{3}, al_fx_sub(int64_t{0}, d));
    } else {
      return xa_dwc_pk(len, int64_t{4}, d);
    }
  } else if (al_truthy(w) && (dst == int64_t{5}) && al_truthy(xa_dwc_mem_rsp_p(s, j, rex))) {
    return xa_dwc_pk(len, int64_t{17}, xa_dwc_mem_disp(s, j));
  } else {
    return xa_dwc_clobber(len, xa_dwc_dest_mask(dst, nullptr, rex));
  }
}

/// Classify the one-byte ALU block `00`-`3F` (low three bits: 0/1 store to r/m, 2/3 load into reg, 4/5 AL/eAX
/// immediate); `cmp` (row 7) writes nothing.
[[nodiscard]] AlVal xa_dwc_cls_alu(auto len, auto op, auto m, auto rex) {
  const auto lo = (op & int64_t{7});
  if (al_shr(op, int64_t{3}) == int64_t{7}) {
    return xa_dwc_pk(len, int64_t{0}, int64_t{0});
  } else if (lo == int64_t{0}) {
    return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, true));
  } else if (lo == int64_t{1}) {
    return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, nullptr));
  } else if (lo == int64_t{2}) {
    return xa_dwc_clobber(len, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), true, rex));
  } else if (lo == int64_t{3}) {
    return xa_dwc_clobber(len, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), nullptr, rex));
  } else {
    return xa_dwc_pk(len, int64_t{0}, int64_t{0});
  }
}

/// Classify the `FF` group: inc/dec, near/far call, near/far indirect jump and push.
[[nodiscard]] AlVal xa_dwc_cls_ff(auto len, auto m, auto rex) {
  const auto reg = (al_shr(m, int64_t{3}) & int64_t{7});
  if (reg <= int64_t{1}) {
    return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, nullptr));
  } else if (reg <= int64_t{3}) {
    return xa_dwc_pk(len, int64_t{18}, xa_dwc_no_target());
  } else if (reg <= int64_t{5}) {
    return xa_dwc_pk(len, int64_t{11}, int64_t{0});
  } else if (reg == int64_t{6}) {
    return xa_dwc_pk(len, int64_t{1}, int64_t{16});
  } else {
    return xa_dwc_pk(len, int64_t{0}, int64_t{0});
  }
}

/// Classify one-byte opcodes `40`-`9F` that need special handling (push/pop, jcc, group 1, moves, lea, xchg).
[[nodiscard]] AlVal xa_dwc_cls_1b_mid(auto s, auto j, auto k, auto isz, auto len, auto op, auto m, auto rex) {
  if ((op >= int64_t{80}) && (op <= int64_t{87})) {
    return xa_dwc_pk(
      len,
      int64_t{1},
      ((op & int64_t{7}) | (((rex & int64_t{1}) == int64_t{0}) ? int64_t{0} : int64_t{8}))
    );
  } else if ((op >= int64_t{88}) && (op <= int64_t{95})) {
    return xa_dwc_pk(
      len,
      int64_t{2},
      ((op & int64_t{7}) | (((rex & int64_t{1}) == int64_t{0}) ? int64_t{0} : int64_t{8}))
    );
  } else if ((op == int64_t{99}) || (op == int64_t{105}) || (op == int64_t{107})) {
    return xa_dwc_clobber(len, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), nullptr, rex));
  } else if ((op == int64_t{104}) || (op == int64_t{106})) {
    return xa_dwc_pk(len, int64_t{1}, int64_t{16});
  } else if ((op >= int64_t{112}) && (op <= int64_t{127})) {
    return xa_dwc_pk(len, int64_t{10}, xa_dwc_simm(s, k, isz));
  } else if ((op >= int64_t{128}) && (op <= int64_t{131})) {
    return xa_dwc_cls_grp1(s, k, isz, len, op, m, rex);
  } else if ((op == int64_t{134}) || (op == int64_t{135})) {
    return xa_dwc_clobber(
      len,
      (xa_dwc_dest_mask(xa_dwc_mreg(m, rex), (op == int64_t{134}), rex) | xa_dwc_rm_dest_mask(m, rex, (op == int64_t{134})))
    );
  } else if (op == int64_t{136}) {
    return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, true));
  } else if (op == int64_t{137}) {
    if (al_shr(m, int64_t{6}) == int64_t{3}) {
      return xa_dwc_cls_mov(len, m, rex, xa_dwc_mrm(m, rex), xa_dwc_mreg(m, rex));
    } else {
      return xa_dwc_cls_store(s, j, len, m, rex);
    }
  } else if (op == int64_t{138}) {
    return xa_dwc_clobber(len, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), true, rex));
  } else if (op == int64_t{139}) {
    return xa_dwc_cls_mov(
      len,
      m,
      rex,
      xa_dwc_mreg(m, rex),
      al_if((al_shr(m, int64_t{6}) == int64_t{3}), [&]() { return xa_dwc_mrm(m, rex); }, [&]() { return int64_t{-1}; })
    );
  } else if (op == int64_t{140}) {
    return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, nullptr));
  } else if (op == int64_t{141}) {
    return xa_dwc_cls_lea(s, j, len, m, rex);
  } else if (op == int64_t{143}) {
    if (al_shr(m, int64_t{6}) == int64_t{3}) {
      return xa_dwc_pk(len, int64_t{2}, xa_dwc_mrm(m, rex));
    } else {
      return xa_dwc_pk(len, int64_t{2}, int64_t{16});
    }
  } else if ((op >= int64_t{145}) && (op <= int64_t{151})) {
    return xa_dwc_clobber(
      len,
      xa_dwc_dest_mask(
        ((op & int64_t{7}) | (((rex & int64_t{1}) == int64_t{0}) ? int64_t{0} : int64_t{8})),
        nullptr,
        rex
      )
    );
  } else if (op == int64_t{144}) {
    return xa_dwc_clobber(
      len,
      al_if(((rex & int64_t{1}) == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xa_dwc_dest_mask(int64_t{8}, nullptr, rex); })
    );
  } else if (op == int64_t{156}) {
    return xa_dwc_pk(len, int64_t{1}, int64_t{16});
  } else if (op == int64_t{157}) {
    return xa_dwc_pk(len, int64_t{2}, int64_t{16});
  } else {
    return xa_dwc_pk(len, int64_t{0}, int64_t{0});
  }
}

/// Classify one-byte opcodes `A0`-`FF`: moves of immediates, shifts, returns, `leave`, traps, relative
/// calls/jumps and the `F6`/`F7`/`FE`/`FF` groups.
[[nodiscard]] AlVal xa_dwc_cls_1b_hi(auto s, auto k, auto isz, auto len, auto op, auto m, auto rex) {
  if ((op >= int64_t{176}) && (op <= int64_t{183})) {
    return xa_dwc_clobber(
      len,
      xa_dwc_dest_mask(
        ((op & int64_t{7}) | (((rex & int64_t{1}) == int64_t{0}) ? int64_t{0} : int64_t{8})),
        true,
        rex
      )
    );
  } else if ((op >= int64_t{184}) && (op <= int64_t{191})) {
    return xa_dwc_clobber(
      len,
      xa_dwc_dest_mask(
        ((op & int64_t{7}) | (((rex & int64_t{1}) == int64_t{0}) ? int64_t{0} : int64_t{8})),
        nullptr,
        rex
      )
    );
  } else if ((op == int64_t{192}) ||
    (op == int64_t{208}) ||
    (op == int64_t{210}) ||
    (op == int64_t{198})) {
    return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, true));
  } else if ((op == int64_t{193}) ||
    (op == int64_t{209}) ||
    (op == int64_t{211}) ||
    (op == int64_t{199})) {
    return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, nullptr));
  } else if ((op == int64_t{194}) ||
    (op == int64_t{195}) ||
    (op == int64_t{202}) ||
    (op == int64_t{203})) {
    return xa_dwc_pk(len, int64_t{8}, int64_t{0});
  } else if (op == int64_t{200}) {
    return xa_dwc_pk(len, int64_t{15}, int64_t{0});
  } else if (op == int64_t{201}) {
    return xa_dwc_pk(len, int64_t{7}, int64_t{0});
  } else if ((op == int64_t{204}) || (op == int64_t{244})) {
    return xa_dwc_pk(len, int64_t{12}, int64_t{0});
  } else if ((op >= int64_t{224}) && (op <= int64_t{227})) {
    return xa_dwc_pk(len, int64_t{10}, xa_dwc_simm(s, k, isz));
  } else if (op == int64_t{232}) {
    return xa_dwc_pk(len, int64_t{18}, xa_dwc_simm(s, k, isz));
  } else if ((op == int64_t{233}) || (op == int64_t{235})) {
    return xa_dwc_pk(len, int64_t{9}, xa_dwc_simm(s, k, isz));
  } else if ((op == int64_t{246}) || (op == int64_t{247})) {
    const auto reg = (al_shr(m, int64_t{3}) & int64_t{7});
    if ((reg == int64_t{2}) || (reg == int64_t{3})) {
      return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, (op == int64_t{246})));
    } else {
      return xa_dwc_pk(len, int64_t{0}, int64_t{0});
    }
  } else if (op == int64_t{254}) {
    if ((al_shr(m, int64_t{3}) & int64_t{7}) <= int64_t{1}) {
      return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, true));
    } else {
      return xa_dwc_pk(len, int64_t{0}, int64_t{0});
    }
  } else if (op == int64_t{255}) {
    return xa_dwc_cls_ff(len, m, rex);
  } else {
    return xa_dwc_pk(len, int64_t{0}, int64_t{0});
  }
}

/// Classify a decoded one-byte-map instruction: `j` is the ModRM offset (or -1), `k` the offset of its `isz`-byte
/// immediate.
[[nodiscard]] AlVal xa_dwc_cls_1b(auto s, auto j, auto k, auto isz, auto len, auto op, auto rex) {
  const auto m = al_if((j < int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return al_at(s, j); });
  if (op < int64_t{64}) {
    if (j < int64_t{0}) {
      return xa_dwc_pk(len, int64_t{0}, int64_t{0});
    } else {
      return xa_dwc_cls_alu(len, op, m, rex);
    }
  } else if (op < int64_t{160}) {
    return xa_dwc_cls_1b_mid(s, j, k, isz, len, op, m, rex);
  } else {
    return xa_dwc_cls_1b_hi(s, k, isz, len, op, m, rex);
  }
}

/// Classify a two-byte (`0F xx`) instruction whose immediate (if any) has `isz` bytes at `k`; vector operations never
/// write a general-purpose register except the listed move-mask, extract and convert-to-integer forms.
[[nodiscard]] AlVal xa_dwc_cls_0f(auto s, auto k, auto isz, auto len, auto op, auto m, auto rex, auto fl) {
  if (op == int64_t{11}) {
    return xa_dwc_pk(len, int64_t{12}, int64_t{0});
  } else if ((op >= int64_t{128}) && (op <= int64_t{143})) {
    return xa_dwc_pk(len, int64_t{10}, xa_dwc_simm(s, k, isz));
  } else if ((op == int64_t{160}) || (op == int64_t{168})) {
    return xa_dwc_pk(len, int64_t{1}, int64_t{16});
  } else if ((op == int64_t{161}) || (op == int64_t{169})) {
    return xa_dwc_pk(len, int64_t{2}, int64_t{16});
  } else if ((op >= int64_t{200}) && (op <= int64_t{207})) {
    return xa_dwc_clobber(
      len,
      xa_dwc_dest_mask(
        ((op & int64_t{7}) | (((rex & int64_t{1}) == int64_t{0}) ? int64_t{0} : int64_t{8})),
        nullptr,
        rex
      )
    );
  } else if ((op >= int64_t{144}) && (op <= int64_t{159})) {
    return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, true));
  } else if (((op >= int64_t{64}) && (op <= int64_t{79})) ||
    (op == int64_t{175}) ||
    (op == int64_t{182}) ||
    (op == int64_t{183}) ||
    (op == int64_t{190}) ||
    (op == int64_t{191}) ||
    (op == int64_t{184}) ||
    (op == int64_t{188}) ||
    (op == int64_t{189}) ||
    (op == int64_t{80}) ||
    (op == int64_t{197}) ||
    (op == int64_t{215}) ||
    (op == int64_t{44}) ||
    (op == int64_t{45})) {
    return xa_dwc_clobber(len, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), nullptr, rex));
  } else if ((op == int64_t{171}) ||
    (op == int64_t{179}) ||
    (op == int64_t{187}) ||
    (op == int64_t{164}) ||
    (op == int64_t{165}) ||
    (op == int64_t{172}) ||
    (op == int64_t{173}) ||
    (op == int64_t{176}) ||
    (op == int64_t{177})) {
    return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, (op == int64_t{176})));
  } else if (op == int64_t{186}) {
    if ((al_shr(m, int64_t{3}) & int64_t{7}) >= int64_t{5}) {
      return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, nullptr));
    } else {
      return xa_dwc_pk(len, int64_t{0}, int64_t{0});
    }
  } else if ((op == int64_t{192}) || (op == int64_t{193})) {
    return xa_dwc_clobber(
      len,
      (xa_dwc_dest_mask(xa_dwc_mreg(m, rex), (op == int64_t{192}), rex) | xa_dwc_rm_dest_mask(m, rex, (op == int64_t{192})))
    );
  } else if (op == int64_t{126}) {
    if ((fl & int64_t{4}) == int64_t{0}) {
      return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, nullptr));
    } else {
      return xa_dwc_pk(len, int64_t{0}, int64_t{0});
    }
  } else {
    return xa_dwc_pk(len, int64_t{0}, int64_t{0});
  }
}

/// Classify a VEX/EVEX-encoded instruction of opcode map `mp` (1 = 0F, 2 = 0F38, 3 = 0F3A): the move-mask,
/// extract and BMI forms write general-purpose registers (`vv` is the decoded VEX.vvvv register).
[[nodiscard]] AlVal xa_dwc_cls_vex(auto len, auto mp, auto op, auto m, auto rex, auto pp, auto vv) {
  if ((mp == int64_t{1}) && (op == int64_t{126}) && (!(pp == int64_t{2}))) {
    return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, nullptr));
  } else if ((mp == int64_t{1}) &&
    ((op == int64_t{80}) ||
      (op == int64_t{197}) ||
      (op == int64_t{215}) ||
      (op == int64_t{147}))) {
    return xa_dwc_clobber(len, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), nullptr, rex));
  } else if ((mp == int64_t{2}) && (op == int64_t{243})) {
    return xa_dwc_clobber(len, xa_dwc_dest_mask(vv, nullptr, rex));
  } else if ((mp == int64_t{2}) && (op == int64_t{246})) {
    return xa_dwc_clobber(
      len,
      (xa_dwc_dest_mask(xa_dwc_mreg(m, rex), nullptr, rex) | xa_dwc_dest_mask(vv, nullptr, rex))
    );
  } else if ((mp == int64_t{2}) &&
    ((op == int64_t{242}) || (op == int64_t{245}) || (op == int64_t{247}))) {
    return xa_dwc_clobber(len, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), nullptr, rex));
  } else if ((mp == int64_t{3}) && (op >= int64_t{20}) && (op <= int64_t{23})) {
    return xa_dwc_clobber(len, xa_dwc_rm_dest_mask(m, rex, nullptr));
  } else if ((mp == int64_t{3}) && (op == int64_t{240})) {
    return xa_dwc_clobber(len, xa_dwc_dest_mask(xa_dwc_mreg(m, rex), nullptr, rex));
  } else {
    return xa_dwc_pk(len, int64_t{0}, int64_t{0});
  }
}

/// Decode a one-byte-map instruction whose opcode is at `i` (instruction start `st`).
[[nodiscard]] AlVal xa_dwc_dec_1b(auto s, auto st, auto i, auto end, auto fl, auto rex) {
  const auto op = al_at(s, i);
  const auto code = al_fx_sub(al_at(xa_dwc_op1_tbl(), op), int64_t{48});
  const auto j = al_fx_add(i, int64_t{1});
  if ((code & int64_t{1}) == int64_t{0}) {
    const auto isz = xa_dwc_imm_size(al_shr(code, int64_t{1}), op, fl, rex, int64_t{0});
    const auto e = al_fx_add(j, isz);
    if (e > end) {
      return int64_t{0};
    } else {
      return xa_dwc_cls_1b(s, int64_t{-1}, j, isz, al_fx_sub(e, st), op, rex);
    }
  } else {
    const auto msz = xa_dwc_modrm_size(s, j, end);
    if (msz < int64_t{0}) {
      return int64_t{0};
    } else {
      const auto k = al_fx_add(j, msz);
      const auto isz = xa_dwc_imm_size(
        al_shr(code, int64_t{1}),
        op,
        fl,
        rex,
        (al_shr(al_at(s, j), int64_t{3}) & int64_t{7})
      );
      const auto e = al_fx_add(k, isz);
      if (e > end) {
        return int64_t{0};
      } else {
        return xa_dwc_cls_1b(s, j, k, isz, al_fx_sub(e, st), op, rex);
      }
    }
  }
}

/// Decode a `0F 38` (no immediate) or `0F 3A` (imm8) instruction whose third opcode byte is at `i`.
[[nodiscard]] AlVal xa_dwc_dec_0f3(auto s, auto st, auto i, auto end, auto rex, auto imm) {
  const auto msz = xa_dwc_modrm_size(s, al_fx_add(i, int64_t{1}), end);
  if ((i >= end) || (msz < int64_t{0})) {
    return int64_t{0};
  } else {
    const auto op = al_at(s, i);
    const auto j = al_fx_add(i, int64_t{1});
    const auto m = al_at(s, j);
    const auto e = al_fx_add(al_fx_add(j, msz), imm);
    if (e > end) {
      return int64_t{0};
    } else if ((imm == int64_t{0}) && ((op == int64_t{240}) || (op == int64_t{241}))) {
      return xa_dwc_clobber(al_fx_sub(e, st), xa_dwc_dest_mask(xa_dwc_mreg(m, rex), nullptr, rex));
    } else if ((imm == int64_t{1}) && (op >= int64_t{20}) && (op <= int64_t{23})) {
      return xa_dwc_clobber(al_fx_sub(e, st), xa_dwc_rm_dest_mask(m, rex, nullptr));
    } else {
      return xa_dwc_pk(al_fx_sub(e, st), int64_t{0}, int64_t{0});
    }
  }
}

/// Decode a two-byte (`0F xx`) instruction whose second opcode byte is at `i`.
[[nodiscard]] AlVal xa_dwc_dec_0f(auto s, auto st, auto i, auto end, auto fl, auto rex) {
  if (i >= end) {
    return int64_t{0};
  } else {
    const auto op = al_at(s, i);
    if (op == int64_t{56}) {
      return xa_dwc_dec_0f3(s, st, al_fx_add(i, int64_t{1}), end, rex, int64_t{0});
    } else if (op == int64_t{58}) {
      return xa_dwc_dec_0f3(s, st, al_fx_add(i, int64_t{1}), end, rex, int64_t{1});
    } else {
      const auto code = al_fx_sub(al_at(xa_dwc_op2_tbl(), op), int64_t{48});
      const auto j = al_fx_add(i, int64_t{1});
      if ((code & int64_t{1}) == int64_t{0}) {
        const auto isz = xa_dwc_imm_size(al_shr(code, int64_t{1}), op, fl, rex, int64_t{0});
        const auto e = al_fx_add(j, isz);
        if (e > end) {
          return int64_t{0};
        } else {
          return xa_dwc_cls_0f(s, j, isz, al_fx_sub(e, st), op, int64_t{0}, rex, fl);
        }
      } else {
        const auto msz = xa_dwc_modrm_size(s, j, end);
        if (msz < int64_t{0}) {
          return int64_t{0};
        } else {
          const auto k = al_fx_add(j, msz);
          const auto isz = ((al_shr(code, int64_t{1}) == int64_t{1}) ? int64_t{1} : int64_t{0});
          const auto e = al_fx_add(k, isz);
          if (e > end) {
            return int64_t{0};
          } else {
            return xa_dwc_cls_0f(s, k, isz, al_fx_sub(e, st), op, al_at(s, j), rex, fl);
          }
        }
      }
    }
  }
}

/// True for a VEX/EVEX map-1 opcode that carries an imm8 (`pshuf*`/shift groups, `cmpps`, `pinsrw`, `pextrw`,
/// `shufps`).
[[nodiscard]] AlVal xa_dwc_vex_imm_p(auto mp, auto op) {
  return ((mp == int64_t{3}) ||
    ((mp == int64_t{1}) &&
      (((op >= int64_t{112}) && (op <= int64_t{115})) ||
        (op == int64_t{194}) ||
        (op == int64_t{196}) ||
        (op == int64_t{197}) ||
        (op == int64_t{198}))));
}

/// Decode the opcode, ModRM and immediate of a VEX/EVEX instruction once its prefix bytes end at `i`.
[[nodiscard]] AlVal xa_dwc_dec_vex_body(auto s, auto st, auto i, auto end, auto rex, auto mp, auto pp, auto vv) {
  if (i >= end) {
    return int64_t{0};
  } else {
    const auto op = al_at(s, i);
    const auto j = al_fx_add(i, int64_t{1});
    if ((mp == int64_t{1}) && (op == int64_t{119})) {
      return xa_dwc_pk(al_fx_sub(j, st), int64_t{0}, int64_t{0});
    } else {
      const auto msz = xa_dwc_modrm_size(s, j, end);
      if (msz < int64_t{0}) {
        return int64_t{0};
      } else {
        const auto e = al_fx_add(al_fx_add(j, msz), (al_truthy(xa_dwc_vex_imm_p(mp, op)) ? int64_t{1} : int64_t{0}));
        if (e > end) {
          return int64_t{0};
        } else {
          return xa_dwc_cls_vex(al_fx_sub(e, st), mp, op, al_at(s, j), rex, pp, vv);
        }
      }
    }
  }
}

/// Decode a `C5` (2-byte VEX), `C4` (3-byte VEX) or `62` (EVEX) prefixed instruction whose escape byte is at `i`.
[[nodiscard]] AlVal xa_dwc_dec_vex(auto s, auto st, auto i, auto end, auto b) {
  if ((b == int64_t{197}) && (al_fx_add(i, int64_t{1}) < end)) {
    const auto p = al_at(s, al_fx_add(i, int64_t{1}));
    return xa_dwc_dec_vex_body(
      s,
      st,
      al_fx_add(i, int64_t{2}),
      end,
      ((p >= int64_t{128}) ? int64_t{64} : int64_t{68}),
      int64_t{1},
      (p & int64_t{3}),
      ((al_shr(p, int64_t{3}) & int64_t{15}) ^ int64_t{15})
    );
  } else if ((b == int64_t{196}) && (al_fx_add(i, int64_t{2}) < end)) {
    const auto p0 = al_at(s, al_fx_add(i, int64_t{1}));
    const auto p1 = al_at(s, al_fx_add(i, int64_t{2}));
    const auto rex = (int64_t{64} | (((al_shr(p0, int64_t{5}) & int64_t{7}) ^ int64_t{7}) | ((p1 >= int64_t{128}) ? int64_t{8} : int64_t{0})));
    return xa_dwc_dec_vex_body(
      s,
      st,
      al_fx_add(i, int64_t{3}),
      end,
      rex,
      (p0 & int64_t{31}),
      (p1 & int64_t{3}),
      ((al_shr(p1, int64_t{3}) & int64_t{15}) ^ int64_t{15})
    );
  } else if ((b == int64_t{98}) && (al_fx_add(i, int64_t{3}) < end)) {
    const auto p0 = al_at(s, al_fx_add(i, int64_t{1}));
    const auto p1 = al_at(s, al_fx_add(i, int64_t{2}));
    const auto rex = (int64_t{64} | (((al_shr(p0, int64_t{5}) & int64_t{7}) ^ int64_t{7}) | ((p1 >= int64_t{128}) ? int64_t{8} : int64_t{0})));
    return xa_dwc_dec_vex_body(
      s,
      st,
      al_fx_add(i, int64_t{4}),
      end,
      rex,
      (p0 & int64_t{7}),
      (p1 & int64_t{3}),
      ((al_shr(p1, int64_t{3}) & int64_t{15}) ^ int64_t{15})
    );
  } else {
    return int64_t{0};
  }
}

/// True for a legacy prefix byte (lock, rep/repne, segment overrides, operand/address size).
[[nodiscard]] AlVal xa_dwc_legacy_pfx_p(auto b) {
  return ((b == int64_t{102}) ||
    (b == int64_t{103}) ||
    (b == int64_t{240}) ||
    (b == int64_t{242}) ||
    (b == int64_t{243}) ||
    (b == int64_t{38}) ||
    (b == int64_t{46}) ||
    (b == int64_t{54}) ||
    (b == int64_t{62}) ||
    (b == int64_t{100}) ||
    (b == int64_t{101}));
}

/// Consume legacy prefixes and an optional REX byte at `i`, then dispatch on the opcode map. Prefix flags `fl`:
/// 1 = `66`, 2 = `67`, 4 = `F3`, 8 = `F2`; a legacy prefix after REX voids the REX, as the processor does.
[[nodiscard]] AlVal xa_dwc_dec_pfx(auto s, auto st, auto i, auto end, auto fl, auto rex) {
  if ((i >= end) || (al_fx_sub(i, st) > int64_t{14})) {
    return int64_t{0};
  } else {
    const auto b = al_at(s, i);
    if (al_truthy(xa_dwc_legacy_pfx_p(b))) {
      return xa_dwc_dec_pfx(
        s,
        st,
        al_fx_add(i, int64_t{1}),
        end,
        (fl | [&]() -> AlVal {
          if (b == int64_t{102}) {
            return int64_t{1};
          } else if (b == int64_t{103}) {
            return int64_t{2};
          } else if (b == int64_t{243}) {
            return int64_t{4};
          } else if (b == int64_t{242}) {
            return int64_t{8};
          } else {
            return int64_t{0};
          }
        }()),
        int64_t{0}
      );
    } else if ((b >= int64_t{64}) && (b <= int64_t{79})) {
      return xa_dwc_dec_pfx(s, st, al_fx_add(i, int64_t{1}), end, fl, b);
    } else if (b == int64_t{15}) {
      return xa_dwc_dec_0f(s, st, al_fx_add(i, int64_t{1}), end, fl, rex);
    } else if ((b == int64_t{196}) || (b == int64_t{197}) || (b == int64_t{98})) {
      if (rex == int64_t{0}) {
        return xa_dwc_dec_vex(s, st, i, end, b);
      } else {
        return int64_t{0};
      }
    } else {
      return xa_dwc_dec_1b(s, st, i, end, fl, rex);
    }
  }
}

/// Decode the instruction at offset `i` of `s` (never reading at or past `end`) into a packed record, or 0 when the
/// bytes are not a complete instruction.
[[nodiscard]] AlVal xa_dwc_decode(auto s, auto i, auto end) {
  return xa_dwc_dec_pfx(s, i, i, end, int64_t{0}, int64_t{0});
}

/// Clamp a stack/frame offset field to its 18-bit range (up to 256 KiB), mapping out-of-range to -1 (unknown).
[[nodiscard]] AlVal xa_dwc_st_fld(auto x) {
  if ((x < int64_t{-1}) || (x > int64_t{262142})) {
    return int64_t{-1};
  } else {
    return x;
  }
}

/// Clamp a caller-rbp save-slot field to its 16-bit range (up to 64 KiB), mapping out-of-range to -1 (unknown).
[[nodiscard]] AlVal xa_dwc_st_sv_fld(auto x) {
  if ((x < int64_t{-1}) || (x > int64_t{65534})) {
    return int64_t{-1};
  } else {
    return x;
  }
}

/// Pack a strong frame state (`sp`: bits 0..17, `fp`: 18..35, `sv`: 36..51, `csm`: 52..57, `weak`: 58).
[[nodiscard]] AlVal xa_dwc_st(auto sp, auto fp, auto sv) {
  return al_fx_add(al_fx_add(al_fx_add(xa_dwc_st_fld(sp), int64_t{1}), al_shl(al_fx_add(xa_dwc_st_fld(fp), int64_t{1}), int64_t{18})), al_shl(al_fx_add(xa_dwc_st_sv_fld(sv), int64_t{1}), int64_t{36}));
}

/// CFA - rsp of a state, or -1.
[[nodiscard]] AlVal xa_dwc_st_sp(auto st) {
  return al_fx_sub((st & int64_t{262143}), int64_t{1});
}

/// CFA - rbp of a state, or -1 when rbp is not the frame pointer.
[[nodiscard]] AlVal xa_dwc_st_fp(auto st) {
  return al_fx_sub((al_shr(st, int64_t{18}) & int64_t{262143}), int64_t{1});
}

/// Caller-rbp save slot of a state (0 = in rbp, -1 = lost).
[[nodiscard]] AlVal xa_dwc_st_sv(auto st) {
  return al_fx_sub((al_shr(st, int64_t{36}) & int64_t{65535}), int64_t{1});
}

/// True when a state reached its block only through a call's fall-through.
[[nodiscard]] AlVal xa_dwc_st_weak_p(auto st) {
  return (!((st & int64_t{288230376151711744LL}) == int64_t{0}));
}

/// State without its weak bit (the saved callee-saved bitmask stays).
[[nodiscard]] AlVal xa_dwc_st_strip(auto st) {
  return (st & int64_t{288230376151711743LL});
}

/// 6-bit saved callee-saved register bitmask of state `st` (bits 0..4: rbx, r12..r15; bit 5: aggregate/AArch64).
[[nodiscard]] AlVal xa_dwc_st_csm(auto st) {
  return (al_shr(st, int64_t{52}) & int64_t{63});
}

/// True when any callee-saved register of the function is in its save slot.
[[nodiscard]] AlVal xa_dwc_st_cs_p(auto st) {
  return (!(xa_dwc_st_csm(st) == int64_t{0}));
}

/// State `st` with callee-saved bitmask `m` (0..63).
[[nodiscard]] AlVal xa_dwc_st_with_csm(auto st, auto m) {
  return ((st & int64_t{292733975779082239LL}) | al_shl((m & int64_t{63}), int64_t{52}));
}

/// State `st` with all callee-saved registers marked saved (`on`) or cleared.
[[nodiscard]] AlVal xa_dwc_st_with_cs(auto st, auto on) {
  return xa_dwc_st_with_csm(st, (al_truthy(on) ? int64_t{63} : int64_t{0}));
}

/// Weak copy of a state.
[[nodiscard]] AlVal xa_dwc_st_weak(auto st) {
  return (st | int64_t{288230376151711744LL});
}

/// Bit (1, 2, 4, 8, 16) for x86-64 callee-saved register `r` (rbx=3, r12..r15), or 0.
[[nodiscard]] AlVal xa_dwc_cs_bit(auto r) {
  if (r == int64_t{3}) {
    return int64_t{1};
  } else if ((r >= int64_t{12}) && (r <= int64_t{15})) {
    return al_shl(int64_t{1}, al_fx_sub(r, int64_t{11}));
  } else {
    return int64_t{0};
  }
}

/// Function-entry state: CFA = rsp + 8 (return address on top), caller's rbp still in rbp.
[[nodiscard]] AlVal xa_dwc_st_entry() {
  return xa_dwc_st(int64_t{8}, int64_t{-1}, int64_t{0});
}

/// State inside an established `push rbp; mov rbp, rsp` frame (continuation labels entered with that frame live).
[[nodiscard]] AlVal xa_dwc_st_frame() {
  return xa_dwc_st(int64_t{-1}, int64_t{16}, int64_t{16});
}

/// State after a push: the return address moves 8 bytes further from rsp; a push of rbp while it still holds the
/// caller's value saves it in the new slot.
[[nodiscard]] AlVal xa_dwc_st_push(auto sp, auto fp, auto sv, auto r) {
  const auto sp2 = al_if((sp < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_add(sp, int64_t{8}); });
  return xa_dwc_st(
    sp2,
    fp,
    al_if(((r == int64_t{5}) && (sv == int64_t{0}) && (sp2 > int64_t{0})), [&]() { return sp2; }, [&]() { return sv; })
  );
}

/// State after a pop into register `r` (16 = memory/flags): popping the caller-rbp slot into rbp restores it;
/// any other pop into rbp ends the frame pointer, and a pop into rsp loses rsp.
[[nodiscard]] AlVal xa_dwc_st_pop(auto sp, auto fp, auto sv, auto r) {
  const auto sp2 = al_if(((sp < int64_t{8}) || (r == int64_t{4})), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(sp, int64_t{8}); });
  if (!(r == int64_t{5})) {
    return xa_dwc_st(sp2, fp, sv);
  } else if ((sp >= int64_t{8}) && (sv == sp)) {
    return xa_dwc_st(sp2, int64_t{-1}, int64_t{0});
  } else {
    return xa_dwc_st(
      sp2,
      int64_t{-1},
      al_if((sv == int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return sv; })
    );
  }
}

/// Transfer one decoded instruction `pk` over a state; a weak state stays weak, so a path that only exists if a call
/// returns (such as the jump after a call to an error trap) never overrides a real edge. `a64` selects AArch64.
[[nodiscard]] AlVal xa_dwc_step(auto st0, auto pk, auto a64) {
  const auto r = xa_dwc_step_strong(xa_dwc_st_strip(st0), pk, a64);
  if (al_truthy(xa_dwc_st_weak_p(st0))) {
    return xa_dwc_st_weak(r);
  } else {
    return r;
  }
}

/// AArch64 frame-record push `stp x29, x30, [sp, #-n]!`: sp moves `n` bytes further from the CFA and, while x29 still
/// holds the caller's value, the pair is saved at the new top (x29 there, x30 above it).
[[nodiscard]] AlVal xa_dwc_st_pair_push(auto sp, auto fp, auto sv, auto n) {
  const auto sp2 = al_if((sp < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_add(sp, n); });
  return xa_dwc_st(
    sp2,
    fp,
    al_if(((sv == int64_t{0}) && (sp2 > int64_t{0})), [&]() { return sp2; }, [&]() { return sv; })
  );
}

/// AArch64 frame-record pop `ldp x29, x30, [sp], #n`: reloading the pair from its save slot restores it; any other
/// reload of x29 ends the frame pointer.
[[nodiscard]] AlVal xa_dwc_st_pair_pop(auto sp, [[maybe_unused]] auto fp, auto sv, auto n) {
  const auto sp2 = al_if((sp < n), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(sp, n); });
  if ((sp >= n) && (sv == sp)) {
    return xa_dwc_st(sp2, int64_t{-1}, int64_t{0});
  } else {
    return xa_dwc_st(
      sp2,
      int64_t{-1},
      al_if((sv == int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return sv; })
    );
  }
}

/// AArch64 nested call-bracket pop `ldp x29, x30, [sp], #n` closing a verified `stp x29, x30, [sp, #-n]!; bl; ldp`:
/// when it closes the outermost frame push (`sv == sp`), restore as a normal epilogue pop; inside an existing frame
/// (`sv != sp`), pop `sp` back by `n` while preserving `fp` and `sv` (the pushed `x29` was restored unchanged).
[[nodiscard]] AlVal xa_dwc_st_pair_pop_nested(auto sp, auto fp, auto sv, auto n) {
  const auto sp2 = al_if((sp < n), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(sp, n); });
  if ((sp >= n) && (sv == sp)) {
    return xa_dwc_st(sp2, int64_t{-1}, int64_t{0});
  } else {
    return xa_dwc_st(sp2, fp, sv);
  }
}

/// Transfer one decoded instruction `pk` over a strong state: the frame fields, then the saved callee-saved bitmask
/// (`k=21/25` sets all, `k=26` sets the pushed register's bit, rsp-frame `pop cs-reg` clears only that register's bit,
/// and frame teardowns clear all).
[[nodiscard]] AlVal xa_dwc_step_strong(auto st, auto pk, auto a64) {
  const auto k = xa_dwc_pk_kind(pk);
  const auto a = xa_dwc_pk_arg(pk);
  const auto r = xa_dwc_step_frame(st, pk, a64);
  const auto cm = xa_dwc_st_csm(st);
  if (k == int64_t{26}) {
    return xa_dwc_st_with_csm(r, (cm | xa_dwc_cs_bit(a)));
  } else if ((k == int64_t{21}) || (k == int64_t{25})) {
    return xa_dwc_st_with_csm(r, int64_t{63});
  } else if ((k == int64_t{6}) ||
    (k == int64_t{7}) ||
    (k == int64_t{14}) ||
    (k == int64_t{15}) ||
    (k == int64_t{20}) ||
    ((k == int64_t{22}) && (xa_dwc_st_sv(r) == int64_t{0})) ||
    ((k == int64_t{2}) && (a == int64_t{5}))) {
    return xa_dwc_st_with_csm(r, int64_t{0});
  } else if ((!al_truthy(a64)) &&
    (xa_dwc_st_fp(st) < int64_t{0}) &&
    (k == int64_t{2}) &&
    (!(xa_dwc_cs_bit(a) == int64_t{0}))) {
    return xa_dwc_st_with_csm(r, (cm & al_fx_sub(int64_t{63}, xa_dwc_cs_bit(a))));
  } else {
    return xa_dwc_st_with_csm(r, cm);
  }
}

/// Frame fields after one decoded instruction `pk`. On AArch64 a call while x30 still holds the return address
/// overwrites it, so the pair's rule is lost; kind 21 on AArch64 is a frame-slot store (sp unchanged).
[[nodiscard]] AlVal xa_dwc_step_frame(auto st, auto pk, auto a64) {
  const auto a = xa_dwc_pk_arg(pk);
  const auto sp = xa_dwc_st_sp(st);
  const auto fp = xa_dwc_st_fp(st);
  const auto sv = xa_dwc_st_sv(st);
  const auto lost = al_if((sv == int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return sv; });
  const auto xar_case_k = xa_dwc_pk_kind(pk);
  if (al_is_int(xar_case_k)) {
    switch (al_int(xar_case_k)) {
      case int64_t{1}:
      {
        return xa_dwc_st_push(sp, fp, sv, a);
      }
      case int64_t{21}:
      {
        if (al_truthy(a64)) {
          return st;
        } else {
          return xa_dwc_st_push(sp, fp, sv, a);
        }
      }
      case int64_t{26}:
      {
        return xa_dwc_st_push(sp, fp, sv, a);
      }
      case int64_t{2}:
      {
        return xa_dwc_st_pop(sp, fp, sv, a);
      }
      case int64_t{3}:
      {
        return xa_dwc_st(
          al_if((sp < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_add(sp, a); }),
          fp,
          sv
        );
      }
      case int64_t{4}:
      {
        return xa_dwc_st(
          al_if(((sp < int64_t{0}) || (sp < a)), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(sp, a); }),
          fp,
          sv
        );
      }
      case int64_t{5}:
      {
        return xa_dwc_st(sp, sp, lost);
      }
      case int64_t{6}:
      {
        return xa_dwc_st(fp, fp, sv);
      }
      case int64_t{7}:
      {
        return xa_dwc_st_pop(fp, fp, sv, int64_t{5});
      }
      case int64_t{13}:
      {
        return xa_dwc_st(int64_t{-1}, fp, sv);
      }
      case int64_t{14}:
      {
        return xa_dwc_st(sp, int64_t{-1}, lost);
      }
      case int64_t{15}:
      {
        return xa_dwc_st(int64_t{-1}, int64_t{-1}, lost);
      }
      case int64_t{16}:
      {
        return xa_dwc_st(
          al_if((fp < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(fp, a); }),
          fp,
          sv
        );
      }
      case int64_t{17}:
      {
        return xa_dwc_st(
          sp,
          al_if((sp < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(sp, a); }),
          lost
        );
      }
      case int64_t{18}:
      {
        if (al_truthy(a64) && (sv == int64_t{0})) {
          return xa_dwc_st(sp, fp, int64_t{-1});
        } else {
          return st;
        }
      }
      case int64_t{19}:
      {
        return xa_dwc_st_pair_push(sp, fp, sv, a);
      }
      case int64_t{20}:
      {
        return xa_dwc_st_pair_pop(sp, fp, sv, a);
      }
      case int64_t{22}:
      {
        return xa_dwc_st_pair_pop_nested(sp, fp, sv, a);
      }
      default: break;
    }
  }
  return st;
}

/// True for an instruction kind after which execution never falls through (return, jump, trap).
[[nodiscard]] AlVal xa_dwc_path_end_p(auto kind) {
  return ((kind == int64_t{8}) ||
    (kind == int64_t{9}) ||
    (kind == int64_t{11}) ||
    (kind == int64_t{12}));
}

/// Field-wise meet of two strong states: each of sp, fp and the rbp save slot survives only where both agree, so
/// two paths that differ only in a hidden rsp offset still share an rbp-based CFA.
[[nodiscard]] AlVal xa_dwc_meet(auto a, auto b) {
  const auto sp = xa_dwc_st_sp(a);
  const auto fp = xa_dwc_st_fp(a);
  const auto sv = xa_dwc_st_sv(a);
  return xa_dwc_st_with_csm(
    xa_dwc_st(
      al_if((sp == xa_dwc_st_sp(b)), [&]() { return sp; }, [&]() { return int64_t{-1}; }),
      al_if((fp == xa_dwc_st_fp(b)), [&]() { return fp; }, [&]() { return int64_t{-1}; }),
      al_if((sv == xa_dwc_st_sv(b)), [&]() { return sv; }, [&]() { return int64_t{-1}; })
    ),
    (xa_dwc_st_csm(a) & xa_dwc_st_csm(b))
  );
}

/// Join an incoming state into a block's state (-1 = none yet): a weak state never overrides a strong one, a strong
/// one replaces a weak one, and two states of equal strength meet field-wise.
[[nodiscard]] AlVal xa_dwc_merge(auto old, auto new_) {
  const auto ow = xa_dwc_st_weak_p(old);
  const auto nw = xa_dwc_st_weak_p(new_);
  if (old < int64_t{0}) {
    return new_;
  } else if (al_truthy(nw) && (!al_truthy(ow))) {
    return old;
  } else if (al_truthy(ow) && (!al_truthy(nw))) {
    return new_;
  } else if (al_truthy(ow)) {
    return xa_dwc_st_weak(xa_dwc_meet(xa_dwc_st_strip(old), xa_dwc_st_strip(new_)));
  } else {
    return xa_dwc_meet(old, new_);
  }
}

/// Decode `[i, end)` of `s`, collecting the non-plain instructions as reversed `(rel . pk)` events (offsets
/// relative to `base`). Returns `(ok . events)`: ok is false when a byte sequence does not decode or the last
/// instruction overruns `end`.
[[nodiscard]] AlVal xa_dwc_fn_decode(auto s, auto i, auto end, auto base, auto evs, auto a64) {
  if (i >= end) {
    return al_cons((i == end), evs);
  } else {
    const auto pk = al_if(al_truthy(a64), [&]() { return xa_dwa_decode(s, i, end); }, [&]() { return xa_dwc_decode(s, i, end); });
    if (pk == int64_t{0}) {
      return al_cons(nullptr, evs);
    } else {
      return xa_dwc_fn_decode(
        s,
        al_fx_add(i, xa_dwc_pk_len(pk)),
        end,
        base,
        al_if((xa_dwc_pk_kind(pk) == int64_t{0}), [&]() { return evs; }, [&]() { return al_cons(al_cons(al_fx_sub(i, base), pk), evs); }),
        a64
      );
    }
  }
}

/// True when every offset of the ascending list `tgts` (relative to `base`) is the start of an instruction of
/// `[i, end)`: re-decodes the function, so a branch into the middle of an instruction (a desynchronised decode)
/// is caught.
[[nodiscard]] AlVal xa_dwc_fn_check_targets(auto s, auto i, auto end, auto base, auto tgts, auto a64) {
  if (al_is_null(tgts)) {
    return true;
  } else if (al_head(tgts) < al_fx_sub(i, base)) {
    return nullptr;
  } else if (al_head(tgts) == al_fx_sub(i, base)) {
    return xa_dwc_fn_check_targets(s, i, end, base, al_tail(tgts), a64);
  } else if (i >= end) {
    return nullptr;
  } else {
    const auto pk = al_if(al_truthy(a64), [&]() { return xa_dwa_decode(s, i, end); }, [&]() { return xa_dwc_decode(s, i, end); });
    if (pk == int64_t{0}) {
      return nullptr;
    } else {
      return xa_dwc_fn_check_targets(s, al_fx_add(i, xa_dwc_pk_len(pk)), end, base, tgts, a64);
    }
  }
}

/// Internal target of a jump, conditional jump or direct call event, or -1 for any other event or a target outside
/// `[0, fnlen)`. A call with displacement 0 (or -4 on AArch64, where unrelocated `bl`/`b` has imm26 = 0) is an
/// unrelocated reference to another section or symbol in an object file, never a local subroutine.
[[nodiscard]] AlVal xa_dwc_ev_target(auto ev, auto fnlen, auto a64) {
  const auto k = xa_dwc_pk_kind(al_tail(ev));
  const auto a = xa_dwc_pk_arg(al_tail(ev));
  if (((k == int64_t{9}) && (!(al_truthy(a64) && (a == int64_t{-4})))) ||
    (k == int64_t{10}) ||
    ((k == int64_t{18}) && (!(a == int64_t{0})) && (!(al_truthy(a64) && (a == int64_t{-4}))))) {
    const auto t2 = al_fx_add(al_fx_add(al_head(ev), xa_dwc_pk_len(al_tail(ev))), a);
    if ((t2 >= int64_t{0}) && (t2 < fnlen)) {
      return t2;
    } else {
      return int64_t{-1};
    }
  } else {
    return int64_t{-1};
  }
}

/// Internal targets of the (forward) events, unsorted.
[[nodiscard]] AlVal xa_dwc_fn_targets(auto evs, auto fnlen, auto acc, auto a64) {
  if (al_is_null(evs)) {
    return acc;
  } else {
    const auto tg = xa_dwc_ev_target(al_head(evs), fnlen, a64);
    return xa_dwc_fn_targets(
      al_tail(evs),
      fnlen,
      al_if((tg < int64_t{0}), [&]() { return acc; }, [&]() { return al_cons(tg, acc); }),
      a64
    );
  }
}

/// Ascending block-start offsets contributed by the (forward) events: each event and the instruction after it.
[[nodiscard]] AlVal xa_dwc_ev_points(auto evs, auto fnlen, auto acc) {
  if (al_is_null(evs)) {
    return al_reverse(acc);
  } else {
    const auto ev = al_head(evs);
    const auto nxt = al_fx_add(al_head(ev), xa_dwc_pk_len(al_tail(ev)));
    return xa_dwc_ev_points(
      al_tail(evs),
      fnlen,
      al_if((nxt < fnlen), [&]() { return al_cons(nxt, al_cons(al_head(ev), acc)); }, [&]() { return al_cons(al_head(ev), acc); })
    );
  }
}

/// Merge two ascending integer lists onto a reversed accumulator, returning the merged ascending list.
[[nodiscard]] AlVal xa_dwc_merge_asc(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xa_dwc_rev_onto(acc, b);
  } else if (al_is_null(b)) {
    return xa_dwc_rev_onto(acc, a);
  } else if (al_head(b) < al_head(a)) {
    return xa_dwc_merge_asc(a, al_tail(b), al_cons(al_head(b), acc));
  } else {
    return xa_dwc_merge_asc(al_tail(a), b, al_cons(al_head(a), acc));
  }
}

/// Prepend the reverse of `rev` onto `tail`.
[[nodiscard]] AlVal xa_dwc_rev_onto(auto rev, auto tail) {
  if (al_is_null(rev)) {
    return tail;
  } else {
    return xa_dwc_rev_onto(al_tail(rev), al_cons(al_head(rev), tail));
  }
}

/// One pairwise merge pass over a list of ascending runs.
[[nodiscard]] AlVal xa_dwc_merge_pass(auto runs, auto acc) {
  if (al_is_null(runs)) {
    return al_reverse(acc);
  } else if (al_is_null(al_tail(runs))) {
    return al_reverse(al_cons(al_head(runs), acc));
  } else {
    return xa_dwc_merge_pass(
      al_tail(al_tail(runs)),
      al_cons(xa_dwc_merge_asc(al_head(runs), al_head(al_tail(runs)), nullptr), acc)
    );
  }
}

/// Merge passes until one run remains.
[[nodiscard]] AlVal xa_dwc_merge_runs(auto runs) {
  if (al_is_null(al_tail(runs))) {
    return al_head(runs);
  } else {
    return xa_dwc_merge_runs(xa_dwc_merge_pass(runs, nullptr));
  }
}

/// Split an integer list into ascending runs (one element each when out of order), in order.
[[nodiscard]] AlVal xa_dwc_runs(auto xs, auto cur, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(al_if(al_is_null(cur), [&]() { return acc; }, [&]() { return al_cons(al_reverse(cur), acc); }));
  } else if (al_is_null(cur) || (al_head(xs) >= al_head(cur))) {
    return xa_dwc_runs(al_tail(xs), al_cons(al_head(xs), cur), acc);
  } else {
    return xa_dwc_runs(al_tail(xs), al_list(al_head(xs)), al_cons(al_reverse(cur), acc));
  }
}

/// Ascending merge sort of an integer list (bottom-up over natural runs, tail-recursive throughout).
[[nodiscard]] AlVal xa_dwc_isort(auto xs) {
  if (al_is_null(xs) || al_is_null(al_tail(xs))) {
    return xs;
  } else {
    return xa_dwc_merge_runs(xa_dwc_runs(xs, nullptr, nullptr));
  }
}

/// Drop adjacent duplicates of an ascending integer list.
[[nodiscard]] AlVal xa_dwc_dedup(auto xs, auto prev, auto acc) {
  if (al_is_null(xs)) {
    return al_reverse(acc);
  } else if (al_head(xs) == prev) {
    return xa_dwc_dedup(al_tail(xs), prev, acc);
  } else {
    return xa_dwc_dedup(al_tail(xs), al_head(xs), al_cons(al_head(xs), acc));
  }
}

/// Join a block's fall-through state `cur` (-1 after a path end) with the state branches recorded for it (`pd`,
/// or nil); -1 when neither exists.
[[nodiscard]] AlVal xa_dwc_join_in(auto cur, auto pd) {
  if ((cur < int64_t{0}) && al_is_null(pd)) {
    return int64_t{-1};
  } else if (cur < int64_t{0}) {
    return pd;
  } else if (al_is_null(pd)) {
    return cur;
  } else {
    return xa_dwc_merge(cur, pd);
  }
}

/// Record the state flowing along an event's internal edge into `pending` (target -> joined state); returns
/// `(pending . changed-behind)`, where changed-behind is true when a target at or before `p` (already visited in
/// this sweep) received new information. An internal call's edge carries the callee's entry state, x86-64's
/// (return address pushed) or AArch64's (`a64`: return address in x30, nothing pushed).
[[nodiscard]] AlVal xa_dwc_record_edge(auto pending, auto ev, auto fnlen, auto p, auto out, auto a64) {
  const auto tg = xa_dwc_ev_target(ev, fnlen, a64);
  if (tg < int64_t{0}) {
    return al_cons(pending, nullptr);
  } else {
    const auto st = [&]() -> AlVal {
      if (xa_dwc_pk_kind(al_tail(ev)) == int64_t{18}) {
        if (al_truthy(a64)) {
          return xa_dwc_st_entry_a64();
        } else {
          return xa_dwc_st_entry();
        }
      } else {
        return out;
      }
    }();
    const auto old = al_get(pending, tg);
    const auto nw = al_if(al_is_null(old), [&]() { return st; }, [&]() { return xa_dwc_merge(old, st); });
    if ((!al_is_null(old)) && (old == nw)) {
      return al_cons(pending, nullptr);
    } else {
      return al_cons(al_put(pending, tg, nw), (tg <= p));
    }
  }
}

/// Stack depth (bytes below the CFA) right after an instruction that overwrites rsp from another register (such as
/// `mov %r10,%rsp` restoring a saved stack pointer), recovered from the stack arithmetic that follows on the way to
/// a return or an external tail jump, where the depth must be 8. `evs` are the events after the overwrite, `all`
/// every event of the function, `d` the depth change so far and `fuel` an event budget shared by all paths. Internal
/// jumps are followed, both arms of a conditional jump are explored (any path that reaches a return fixes the depth
/// at the shared start; paths that disagree give -1), and calls keep the depth. -1 when nothing decides it.
[[nodiscard]] AlVal xa_dwc_sp_lookahead(auto evs, auto all, auto fnlen, auto d, auto fuel) {
  return xa_dwc_sp_walk(al_list(al_cons(evs, d)), all, fnlen, fuel, int64_t{-1});
}

/// Worklist walk of `xa-dwc-sp-lookahead`: `work` holds `(events . depth-change)` paths, `res` the depth found so far
/// (-1 none yet, -2 two paths disagree).
[[nodiscard]] AlVal xa_dwc_sp_walk(auto work, auto all, auto fnlen, auto fuel, auto res) {
  if (res == int64_t{-2}) {
    return int64_t{-1};
  } else if (al_is_null(work) || (fuel <= int64_t{0})) {
    if (res < int64_t{0}) {
      return int64_t{-1};
    } else {
      return res;
    }
  } else if (al_is_null(al_head(al_head(work)))) {
    return xa_dwc_sp_walk(al_tail(work), all, fnlen, al_fx_sub(fuel, int64_t{1}), res);
  } else {
    const auto es = al_head(al_head(work));
    const auto d = al_tail(al_head(work));
    const auto rest = al_tail(work);
    const auto pk = al_tail(al_head(es));
    const auto k = xa_dwc_pk_kind(pk);
    const auto a = xa_dwc_pk_arg(pk);
    const auto tg = xa_dwc_ev_target(al_head(es), fnlen, nullptr);
    const auto f = al_fx_sub(fuel, int64_t{1});
    if ((k == int64_t{1}) || (k == int64_t{21}) || (k == int64_t{26})) {
      return xa_dwc_sp_walk(
        al_cons(al_cons(al_tail(es), al_fx_add(d, int64_t{8})), rest),
        all,
        fnlen,
        f,
        res
      );
    } else if (k == int64_t{2}) {
      return xa_dwc_sp_walk(
        al_cons(al_cons(al_tail(es), al_fx_sub(d, int64_t{8})), rest),
        all,
        fnlen,
        f,
        res
      );
    } else if (k == int64_t{3}) {
      return xa_dwc_sp_walk(al_cons(al_cons(al_tail(es), al_fx_add(d, a)), rest), all, fnlen, f, res);
    } else if (k == int64_t{4}) {
      return xa_dwc_sp_walk(al_cons(al_cons(al_tail(es), al_fx_sub(d, a)), rest), all, fnlen, f, res);
    } else if ((k == int64_t{18}) || (k == int64_t{23}) || (k == int64_t{25})) {
      return xa_dwc_sp_walk(al_cons(al_cons(al_tail(es), d), rest), all, fnlen, f, res);
    } else if ((k == int64_t{8}) || ((k == int64_t{9}) && (tg < int64_t{0}))) {
      return xa_dwc_sp_walk(
        rest,
        all,
        fnlen,
        f,
        xa_dwc_sp_merge(
          res,
          al_if((al_fx_sub(int64_t{8}, d) >= int64_t{8}), [&]() { return al_fx_sub(int64_t{8}, d); }, [&]() { return int64_t{-1}; })
        )
      );
    } else if (k == int64_t{9}) {
      return xa_dwc_sp_walk(al_cons(al_cons(xa_dwc_evs_from(all, tg), d), rest), all, fnlen, f, res);
    } else if (k == int64_t{10}) {
      return xa_dwc_sp_walk(
        al_cons(al_cons(al_tail(es), d), al_if((tg < int64_t{0}), [&]() { return rest; }, [&]() { return al_cons(al_cons(xa_dwc_evs_from(all, tg), d), rest); })),
        all,
        fnlen,
        f,
        res
      );
    } else {
      return xa_dwc_sp_walk(rest, all, fnlen, f, res);
    }
  }
}

/// Fold one path's depth `v` (-1 when the path decided nothing) into the walk result `res`.
[[nodiscard]] AlVal xa_dwc_sp_merge(auto res, auto v) {
  if (v < int64_t{0}) {
    return res;
  } else if (res == int64_t{-1}) {
    return v;
  } else if (res == v) {
    return res;
  } else {
    return int64_t{-2};
  }
}

/// The events of `all` from code offset `t2` on (the first event at or after it, and the rest).
[[nodiscard]] AlVal xa_dwc_evs_from(auto all, auto t2) {
  if (al_is_null(all)) {
    return nullptr;
  } else if (al_head(al_head(all)) >= t2) {
    return all;
  } else {
    return xa_dwc_evs_from(al_tail(all), t2);
  }
}

/// State after event `pk` of kind `kind` from state `in`: `xa-dwc-step`, except that an x86-64 rsp overwrite whose
/// depth `xa-dwc-sp-lookahead` recovers from the following events `rest` (of the function's events `all`) keeps a
/// known stack depth (weakness preserved).
[[nodiscard]] AlVal xa_dwc_step_ev(auto in, auto pk, auto kind, auto rest, auto all, auto fnlen, auto a64) {
  const auto out = xa_dwc_step(in, pk, a64);
  if (al_truthy(a64) || (!(kind == int64_t{13}))) {
    return out;
  } else {
    const auto v = xa_dwc_sp_lookahead(rest, all, fnlen, int64_t{0}, int64_t{64});
    if (v < int64_t{0}) {
      return out;
    } else if (al_truthy(xa_dwc_st_weak_p(out))) {
      return xa_dwc_st_weak(xa_dwc_st(v, xa_dwc_st_fp(out), xa_dwc_st_sv(out)));
    } else {
      return xa_dwc_st(v, xa_dwc_st_fp(out), xa_dwc_st_sv(out));
    }
  }
}

/// The fallback state for blocks no edge reaches, updated from the state `in` entering a block: the latest strong
/// frame-pointer state, or the first weak one while no frame-pointer state is known (code after a call that runs
/// before the frame is built, such as `rt_lib_enter` in the `export-c` wrappers, is all weak). A state whose
/// callee-saved registers are back in place (an epilogue between `mov %rbp,%rsp` and `pop %rbp`) never replaces one
/// that has them saved: blocks entered only by an indirect jump (`case` jump-table arms) run inside the frame body.
[[nodiscard]] AlVal xa_dwc_body_next(auto in, auto body) {
  if (xa_dwc_st_fp(in) < int64_t{0}) {
    return body;
  } else if (al_truthy(xa_dwc_st_cs_p(body)) && (!al_truthy(xa_dwc_st_cs_p(in)))) {
    return body;
  } else if (!al_truthy(xa_dwc_st_weak_p(in))) {
    return xa_dwc_st_strip(in);
  } else if (xa_dwc_st_fp(body) < int64_t{0}) {
    return xa_dwc_st_strip(in);
  } else {
    return body;
  }
}

/// Prune any x86-64 rsp-frame callee-saved bit whose save slot lies below the current stack pointer (`slot > sp`).
[[nodiscard]] AlVal xa_dwc_prune_csm_loop(auto cs, auto sp, auto cm) {
  if (al_is_null(cs) || (cm == int64_t{0})) {
    return cm;
  } else {
    const auto e = al_head(cs);
    const auto b = xa_dwc_cs_bit(al_head(e));
    return xa_dwc_prune_csm_loop(
      al_tail(cs),
      sp,
      al_if(((!(b == int64_t{0})) && (al_tail(e) > sp)), [&]() { return (cm & al_fx_sub(int64_t{63}, b)); }, [&]() { return cm; })
    );
  }
}

[[nodiscard]] AlVal xa_dwc_prune_csm(auto st, auto cs) {
  const auto cm = xa_dwc_st_csm(st);
  if ((cm == int64_t{0}) || al_is_null(cs)) {
    return st;
  } else {
    return xa_dwc_st_with_csm(st, xa_dwc_prune_csm_loop(cs, xa_dwc_st_sp(st), cm));
  }
}

/// One forward sweep over the ascending block starts `pts`, consuming the (forward) events in step. Each block's
/// state joins its fall-through and the edges recorded so far; a block with neither (entered only through an
/// indirect jump, such as a catch handler, or dead) gets the fallback frame-pointer state of `xa-dwc-body-next`,
/// weakly. Rows for every change of the visible rule are pushed onto `ops`. Returns `#(ops pending changed)`;
/// changed means a backward edge brought new information.
[[nodiscard]] AlVal xa_dwc_sweep(auto pts, auto evs, auto all, auto pending, auto fnlen, auto cur, auto prev, auto loc, auto body, auto changed, auto ops, auto a64, auto cs) {
  if (al_is_null(pts)) {
    return std::vector<AlVal>{ops, pending, changed};
  } else {
    const auto p = al_head(pts);
    const auto in0 = xa_dwc_join_in(cur, al_get(pending, p));
    const auto in = al_if((in0 < int64_t{0}), [&]() { return xa_dwc_st_weak(body); }, [&]() { return in0; });
    const auto rule = xa_dwc_rule(in);
    const auto moved = (!(rule == prev));
    const auto ops2 = [&]() -> AlVal {
      if (al_truthy(moved)) {
        return xa_dwc_emit_rule(
          prev,
          rule,
          xa_dwc_emit_advance(
            al_if(al_truthy(a64), [&]() { return al_shr(al_fx_sub(p, loc), int64_t{2}); }, [&]() { return al_fx_sub(p, loc); }),
            ops
          ),
          a64,
          cs
        );
      } else {
        return ops;
      }
    }();
    const auto body2 = xa_dwc_body_next(in, body);
    if (!(al_is_pair(evs) && (al_head(al_head(evs)) == p))) {
      return xa_dwc_sweep(
        al_tail(pts),
        evs,
        all,
        pending,
        fnlen,
        in,
        rule,
        al_if(al_truthy(moved), [&]() { return p; }, [&]() { return loc; }),
        body2,
        changed,
        ops2,
        a64,
        cs
      );
    } else {
      const auto pk = al_tail(al_head(evs));
      const auto kind = xa_dwc_pk_kind(pk);
      const auto out0 = xa_dwc_step_ev(in, pk, kind, al_tail(evs), all, fnlen, a64);
      const auto out = al_if(((!al_truthy(a64)) && (xa_dwc_st_fp(out0) < int64_t{0})), [&]() { return xa_dwc_prune_csm(out0, cs); }, [&]() { return out0; });
      const auto rec = xa_dwc_record_edge(pending, al_head(evs), fnlen, p, out, a64);
      const auto cur2 = [&]() -> AlVal {
        if (al_truthy(xa_dwc_path_end_p(kind))) {
          return int64_t{-1};
        } else if (kind == int64_t{18}) {
          return xa_dwc_st_weak(out);
        } else {
          return out;
        }
      }();
      return xa_dwc_sweep(
        al_tail(pts),
        al_tail(evs),
        all,
        al_head(rec),
        fnlen,
        cur2,
        rule,
        al_if(al_truthy(moved), [&]() { return p; }, [&]() { return loc; }),
        body2,
        al_or(changed, [&]() -> AlVal { return al_tail(rec); }),
        ops2,
        a64,
        cs
      );
    }
  }
}

/// Sweep until no backward edge changes a state (at most `left` more times); returns the reversed call-frame
/// instructions (a single nop when the rule never changes), or nil when the states do not settle.
[[nodiscard]] AlVal xa_dwc_sweep_fix(auto pts, auto evs, auto pending, auto fnlen, auto seed, auto left, auto a64, auto cs) {
  const auto r = xa_dwc_sweep(
    pts,
    evs,
    evs,
    pending,
    fnlen,
    seed,
    xa_dwc_rule_entry(a64),
    int64_t{0},
    xa_dwc_st_strip(seed),
    nullptr,
    nullptr,
    a64,
    cs
  );
  if (!al_truthy(al_at_c<2>(r))) {
    if (al_is_null(al_at_c<0>(r))) {
      return al_list(int64_t{0});
    } else {
      return al_at_c<0>(r);
    }
  } else if (left <= int64_t{0}) {
    return nullptr;
  } else {
    return xa_dwc_sweep_fix(
      pts,
      evs,
      al_at_c<1>(r),
      fnlen,
      seed,
      al_fx_sub(left, int64_t{1}),
      a64,
      cs
    );
  }
}

/// Reversed call-frame instructions of the function `[off, off+fnlen)` of `s` from entry state `seed`, or nil when
/// its decode is not trustworthy (undecodable bytes, an overrun of its end, or a branch into an instruction).
[[nodiscard]] AlVal xa_dwc_fn_rows(auto s, auto off, auto fnlen, auto seed, auto a64) {
  const auto dec = xa_dwc_fn_decode(s, off, al_fx_add(off, fnlen), off, nullptr, a64);
  const auto evs0 = al_reverse(al_tail(dec));
  const auto tgts = [&]() -> AlVal {
    if (al_truthy(al_head(dec))) {
      return xa_dwc_dedup(
        xa_dwc_isort(xa_dwc_fn_targets(evs0, fnlen, nullptr, a64)),
        int64_t{-1},
        nullptr
      );
    } else {
      return nullptr;
    }
  }();
  const auto evs1 = al_if((al_truthy(a64) && al_truthy(al_head(dec))), [&]() { return xa_dwa_mark_call_brackets(evs0, fnlen, tgts, nullptr); }, [&]() { return evs0; });
  const auto csr = [&]() -> AlVal {
    if (!al_truthy(al_head(dec))) {
      return nullptr;
    } else if (al_truthy(a64)) {
      if (seed == xa_dwc_st_entry_a64()) {
        return xa_dwa_cs_scan(s, off, fnlen, evs1, tgts);
      } else {
        return nullptr;
      }
    } else if (seed == xa_dwc_st_entry()) {
      return xa_dwc_cs_scan_checked(s, off, fnlen, evs1, tgts);
    } else {
      return nullptr;
    }
  }();
  const auto evs = [&]() -> AlVal {
    if (al_is_null(csr)) {
      return evs1;
    } else if (al_truthy(a64)) {
      return xa_dwa_cs_mark(evs1, al_tail(csr), nullptr);
    } else {
      return xa_dwc_cs_mark(evs1, al_tail(csr), nullptr);
    }
  }();
  if ((!al_truthy(al_head(dec))) ||
    (!(al_truthy(xa_dwc_fn_check_targets(s, off, al_fx_add(off, fnlen), off, tgts, a64))))) {
    return nullptr;
  } else {
    const auto pts = xa_dwc_dedup(
      xa_dwc_merge_asc(
        al_cons(int64_t{0}, xa_dwc_ev_points(evs, fnlen, nullptr)),
        tgts,
        nullptr
      ),
      int64_t{-1},
      nullptr
    );
    return xa_dwc_sweep_fix(
      pts,
      evs,
      AlMap{},
      fnlen,
      seed,
      int64_t{8},
      a64,
      al_if(al_is_null(csr), [&]() { return nullptr; }, [&]() { return al_head(csr); })
    );
  }
}

/// True for a register a prologue push may save: rbx (3) or r12-r15.
[[nodiscard]] AlVal xa_dwc_cs_reg_p(auto r) {
  return ((r == int64_t{3}) || ((r >= int64_t{12}) && (r <= int64_t{15})));
}

/// True when `evs` contains any rbp-frame instruction (`push rbp`, `mov rbp, rsp`, `lea rbp, [rsp+d]`).
[[nodiscard]] AlVal xa_dwc_evs_has_rbp_p(auto evs) {
  if (al_is_null(evs)) {
    return nullptr;
  } else {
    const auto pk = al_tail(al_head(evs));
    const auto k = xa_dwc_pk_kind(pk);
    if (((k == int64_t{1}) && (xa_dwc_pk_arg(pk) == int64_t{5})) ||
      (k == int64_t{5}) ||
      (k == int64_t{17})) {
      return true;
    } else {
      return xa_dwc_evs_has_rbp_p(al_tail(evs));
    }
  }
}

/// Tag returned by `xa-dwc-cs-scan-acc` for completed `phase`: `'rsp` for frameless rsp push/pop (`phase == 6`),
/// `t` for raw-frame `mov [rbp-d], reg` saves (`phase` 4..5), `nil` for rbp push saves (`phase` 3).
[[nodiscard]] AlVal xa_dwc_cs_phase_tag(auto phase) {
  if (phase == int64_t{6}) {
    return al_sym("rsp");
  } else if (phase >= int64_t{4}) {
    return true;
  } else {
    return nullptr;
  }
}

/// Scan the leading events of a function for the frame prologue: `phase` 0 before `push rbp`, 1 after it, 2 after
/// `mov rbp, rsp` (no header push yet), 3 after the optional slot-count/header push or among register pushes, 4 among
/// raw-frame `mov [rbp-d], reg` saves without a header push (`slot >= 24`), 5 after a header push (`slot >= 32`,
/// never `[rbp-8]`), 6 among a frameless rsp-based compacted prologue's distinct `push cs-reg` saves; `sp` = CFA - rsp
/// after the previous event, `end` = offset just past it (-1 before the prologue), `acc` the reversed
/// `#(dwarf-reg slot offset)` saves, `tgts` the internal branch targets. Returns `(tag . acc)` or nil.
[[nodiscard]] AlVal xa_dwc_cs_scan_acc(auto evs, auto phase, auto sp, auto end, auto acc, auto tgts) {
  if (al_is_null(evs)) {
    if (al_is_null(acc)) {
      return nullptr;
    } else {
      return al_cons(xa_dwc_cs_phase_tag(phase), acc);
    }
  } else {
    const auto ev = al_head(evs);
    const auto k = xa_dwc_pk_kind(al_tail(ev));
    const auto a = xa_dwc_pk_arg(al_tail(ev));
    const auto adj = (al_head(ev) == end);
    const auto nend = al_fx_add(al_head(ev), xa_dwc_pk_len(al_tail(ev)));
    if ((phase == int64_t{0}) && ((k == int64_t{10}) || (k == int64_t{23}))) {
      return xa_dwc_cs_scan_acc(al_tail(evs), int64_t{0}, int64_t{8}, int64_t{-1}, nullptr, tgts);
    } else if ((phase == int64_t{0}) && (k == int64_t{1}) && (a == int64_t{5})) {
      return xa_dwc_cs_scan_acc(al_tail(evs), int64_t{1}, int64_t{16}, nend, nullptr, tgts);
    } else if ((phase == int64_t{0}) &&
      (k == int64_t{1}) &&
      al_truthy(xa_dwc_cs_reg_p(a)) &&
      ((al_head(ev) == int64_t{0}) || (!(al_truthy(xa_dwc_cs_target_in_p(tgts, al_head(ev)))))) &&
      (!al_truthy(xa_dwc_evs_has_rbp_p(al_tail(evs))))) {
      return xa_dwc_cs_scan_acc(
        al_tail(evs),
        int64_t{6},
        int64_t{16},
        nend,
        al_list(std::vector<AlVal>{a, int64_t{16}, al_head(ev)}),
        tgts
      );
    } else if (phase == int64_t{0}) {
      return nullptr;
    } else if (!al_truthy(adj)) {
      if (al_is_null(acc)) {
        return nullptr;
      } else {
        return al_cons(xa_dwc_cs_phase_tag(phase), acc);
      }
    } else if (al_truthy(xa_dwc_cs_target_in_p(tgts, al_head(ev)))) {
      if ((phase >= int64_t{4}) && (phase <= int64_t{5})) {
        if (al_is_null(acc)) {
          return nullptr;
        } else {
          return al_cons(true, acc);
        }
      } else if (al_truthy(xa_dwc_cs_consumes_p(phase, k, a, sp, acc))) {
        return nullptr;
      } else {
        if (al_is_null(acc)) {
          return nullptr;
        } else {
          return al_cons(xa_dwc_cs_phase_tag(phase), acc);
        }
      }
    } else if ((phase == int64_t{1}) && (k == int64_t{5})) {
      return xa_dwc_cs_scan_acc(al_tail(evs), int64_t{2}, sp, nend, nullptr, tgts);
    } else if ((phase == int64_t{2}) && (k == int64_t{1}) && (a == int64_t{16})) {
      return xa_dwc_cs_scan_acc(
        al_tail(evs),
        int64_t{3},
        al_fx_add(sp, int64_t{8}),
        nend,
        nullptr,
        tgts
      );
    } else if ((phase >= int64_t{2}) &&
      (phase <= int64_t{3}) &&
      (k == int64_t{1}) &&
      al_truthy(xa_dwc_cs_reg_p(a))) {
      return xa_dwc_cs_scan_acc(
        al_tail(evs),
        int64_t{3},
        al_fx_add(sp, int64_t{8}),
        nend,
        al_cons(std::vector<AlVal>{a, al_fx_add(sp, int64_t{8}), al_head(ev)}, acc),
        tgts
      );
    } else if ((phase >= int64_t{2}) && (phase <= int64_t{3}) && (k == int64_t{3}) && al_is_null(acc)) {
      return xa_dwc_cs_scan_acc(
        al_tail(evs),
        ((phase == int64_t{3}) ? int64_t{5} : int64_t{4}),
        al_fx_add(sp, a),
        nend,
        nullptr,
        tgts
      );
    } else if ((phase >= int64_t{4}) &&
      (phase <= int64_t{5}) &&
      (k == int64_t{23}) &&
      al_truthy([&]() -> AlVal {
        const auto slot = al_fx_add(int64_t{16}, al_shr(a, int64_t{5}));
        const auto r = (a & int64_t{31});
        return ((slot >= ((phase == int64_t{5}) ? int64_t{32} : int64_t{24})) &&
          (slot <= sp) &&
          (!(al_truthy(xa_dwc_cs_has_reg_p(acc, r)))) &&
          (!(al_truthy(xa_dwc_cs_has_slot_p(acc, slot)))));
      }())) {
      return xa_dwc_cs_scan_acc(
        al_tail(evs),
        phase,
        sp,
        nend,
        al_cons(std::vector<AlVal>{
          (a & int64_t{31}),
          al_fx_add(int64_t{16}, al_shr(a, int64_t{5})),
          al_head(ev),
        }, acc),
        tgts
      );
    } else if ((phase == int64_t{6}) &&
      (k == int64_t{1}) &&
      al_truthy(xa_dwc_cs_reg_p(a)) &&
      (!(al_truthy(xa_dwc_cs_has_reg_p(acc, a))))) {
      return xa_dwc_cs_scan_acc(
        al_tail(evs),
        int64_t{6},
        al_fx_add(sp, int64_t{8}),
        nend,
        al_cons(std::vector<AlVal>{a, al_fx_add(sp, int64_t{8}), al_head(ev)}, acc),
        tgts
      );
    } else {
      if (al_is_null(acc)) {
        return nullptr;
      } else {
        return al_cons(xa_dwc_cs_phase_tag(phase), acc);
      }
    }
  }
}

/// Scan the leading events of a function for its callee-saved prologue; returns `(saves . mark-spec)` or nil.
[[nodiscard]] AlVal xa_dwc_cs_scan(auto evs, auto phase, auto sp, auto end, auto acc, auto tgts) {
  const auto r = xa_dwc_cs_scan_acc(evs, phase, sp, end, acc, tgts);
  if (al_is_null(r)) {
    return nullptr;
  } else if (al_eq(al_head(r), al_sym("rsp"))) {
    return xa_dwc_cs_result_rsp(al_tail(r));
  } else {
    return xa_dwc_cs_result(al_tail(r));
  }
}

/// Scan the prologue of `[off, off+fnlen)` and, for raw-frame `mov [rbp-d], reg` saves, drop any trailing candidate
/// whose `[rbp-d]` slot is written or address-taken later in the body (such as `l.cpu.has`'s `tmp0` scratch save).
[[nodiscard]] AlVal xa_dwc_cs_scan_checked(auto s, auto off, auto fnlen, auto evs, auto tgts) {
  const auto r = xa_dwc_cs_scan_acc(evs, int64_t{0}, int64_t{0}, int64_t{-1}, nullptr, tgts);
  if (al_is_null(r)) {
    return nullptr;
  } else if (al_eq(al_head(r), al_sym("rsp"))) {
    return xa_dwc_cs_result_rsp(al_tail(r));
  } else if (!al_truthy(al_head(r))) {
    return xa_dwc_cs_result(al_tail(r));
  } else {
    const auto acc = al_tail(r);
    const auto last_off = al_at_c<2>(al_head(acc));
    const auto pk = xa_dwc_decode(s, al_fx_add(off, last_off), al_fx_add(off, fnlen));
    const auto start = al_fx_add(al_fx_add(off, last_off), xa_dwc_pk_len(pk));
    const auto saves = xa_dwc_cs_saves(acc, nullptr);
    const auto bad = xa_dwc_cs_raw_clobbers(s, start, al_fx_add(off, fnlen), saves, int64_t{0}, nullptr);
    if (al_eq(bad, al_sym("all"))) {
      return nullptr;
    } else {
      return xa_dwc_cs_result(xa_dwc_cs_keep_clean(al_reverse(acc), bad, nullptr));
    }
  }
}

/// True when `saves` (`(reg . slot)` list) contains the exact `(r . slot)` pair.
[[nodiscard]] AlVal xa_dwc_cs_match_save_p(auto saves, auto r, auto slot) {
  if (al_is_null(saves)) {
    return nullptr;
  } else if ((al_head(al_head(saves)) == r) && (al_tail(al_head(saves)) == slot)) {
    return true;
  } else {
    return xa_dwc_cs_match_save_p(al_tail(saves), r, slot);
  }
}

/// True when a write/lea covering `[disp, disp+w)` relative to `rbp` overlaps CFA slot `slot` (`[rbp-(slot-16), +8)`).
[[nodiscard]] AlVal xa_dwc_cs_slot_hit_p(auto slot, auto disp, auto w) {
  const auto lo = al_fx_sub(int64_t{16}, slot);
  return ((disp < al_fx_add(lo, int64_t{8})) && (al_fx_add(disp, w) > lo));
}

/// True when any `(disp . w)` entry in `bad` overlaps CFA slot `slot`.
[[nodiscard]] AlVal xa_dwc_cs_slot_clob_p(auto slot, auto bad) {
  if (al_is_null(bad)) {
    return nullptr;
  } else if (al_truthy(xa_dwc_cs_slot_hit_p(slot, al_head(al_head(bad)), al_tail(al_head(bad))))) {
    return true;
  } else {
    return xa_dwc_cs_slot_clob_p(slot, al_tail(bad));
  }
}

/// Keep the longest forward prefix of raw-frame save records `fwd` whose slots are never clobbered in `bad`, returned
/// reversed (matching `xa-dwc-cs-result`).
[[nodiscard]] AlVal xa_dwc_cs_keep_clean(auto fwd, auto bad, auto acc) {
  if (al_is_null(fwd)) {
    return acc;
  } else if (al_truthy(xa_dwc_cs_slot_clob_p(al_at_c<1>(al_head(fwd)), bad))) {
    return acc;
  } else {
    return xa_dwc_cs_keep_clean(al_tail(fwd), bad, al_cons(al_head(fwd), acc));
  }
}

/// True when the ModRM memory operand at `j` is SIB-indexed with base `rbp` (`mod` 1 or 2, `rm=4`, `base=5`, no REX.B).
[[nodiscard]] AlVal xa_dwc_mem_rbp_sib_p(auto s, auto j, auto rex, auto end) {
  const auto m = al_at(s, j);
  const auto md = al_shr(m, int64_t{6});
  return (((md == int64_t{1}) || (md == int64_t{2})) &&
    ((m & int64_t{7}) == int64_t{4}) &&
    ((rex & int64_t{1}) == int64_t{0}) &&
    (al_fx_add(j, int64_t{1}) < end) &&
    ((al_at(s, al_fx_add(j, int64_t{1})) & int64_t{7}) == int64_t{5}));
}

/// Classify the `[rbp + disp]` write/lea range of a memory ModRM at `j` of width `w`: `(disp . w)`, `'all` for an
/// indexed `rbp` SIB write, or nil when the operand does not address `rbp`.
[[nodiscard]] AlVal xa_dwc_rbp_wr_modrm(auto s, auto j, auto rex, auto end, auto w) {
  if ((w <= int64_t{0}) || (j >= end) || (al_shr(al_at(s, j), int64_t{6}) == int64_t{3})) {
    return nullptr;
  } else if (al_truthy(xa_dwc_mem_rbp_p(s, j, rex))) {
    return al_cons(xa_dwc_mem_disp(s, j), w);
  } else if (al_truthy(xa_dwc_mem_rbp_sib_p(s, j, rex, end))) {
    return al_sym("all");
  } else {
    return nullptr;
  }
}

/// Write width (bytes) of a 1-byte opcode `op` whose ModRM reg field is `reg` when writing to memory (or `lea`), else 0.
[[nodiscard]] AlVal xa_dwc_wr_w_1b(auto op, auto reg) {
  if ((op < int64_t{56}) && ((op & int64_t{7}) <= int64_t{1})) {
    return int64_t{8};
  } else if ((op >= int64_t{128}) && (op <= int64_t{131}) && (!(reg == int64_t{7}))) {
    return int64_t{8};
  } else if ((op == int64_t{134}) ||
    (op == int64_t{135}) ||
    (op == int64_t{136}) ||
    (op == int64_t{137}) ||
    (op == int64_t{140}) ||
    (op == int64_t{141}) ||
    (op == int64_t{143}) ||
    (op == int64_t{192}) ||
    (op == int64_t{193}) ||
    (op == int64_t{198}) ||
    (op == int64_t{199}) ||
    ((op >= int64_t{208}) && (op <= int64_t{211}))) {
    return int64_t{8};
  } else if (((op == int64_t{246}) || (op == int64_t{247})) &&
    ((reg == int64_t{2}) || (reg == int64_t{3}))) {
    return int64_t{8};
  } else if (((op == int64_t{254}) || (op == int64_t{255})) && (reg <= int64_t{1})) {
    return int64_t{8};
  } else {
    return int64_t{0};
  }
}

/// Write width (bytes) of a `0F xx` opcode `op` with prefix flags `fl` and ModRM reg field `reg`, else 0.
[[nodiscard]] AlVal xa_dwc_wr_w_0f(auto op, auto reg, auto fl) {
  if ((op == int64_t{17}) ||
    (op == int64_t{19}) ||
    (op == int64_t{23}) ||
    (op == int64_t{41}) ||
    (op == int64_t{43}) ||
    (op == int64_t{127}) ||
    (op == int64_t{214}) ||
    (op == int64_t{231}) ||
    ((op == int64_t{126}) && ((fl & int64_t{4}) == int64_t{0}))) {
    return int64_t{16};
  } else if (((op >= int64_t{144}) && (op <= int64_t{159})) ||
    (op == int64_t{164}) ||
    (op == int64_t{165}) ||
    (op == int64_t{171}) ||
    (op == int64_t{172}) ||
    (op == int64_t{173}) ||
    (op == int64_t{176}) ||
    (op == int64_t{177}) ||
    (op == int64_t{179}) ||
    (op == int64_t{187}) ||
    (op == int64_t{192}) ||
    (op == int64_t{193}) ||
    ((op == int64_t{186}) && (reg >= int64_t{5}))) {
    return int64_t{8};
  } else {
    return int64_t{0};
  }
}

/// Write width (bytes) of a VEX/EVEX opcode `op` in map `mp` with pp field `pp`, else 0.
[[nodiscard]] AlVal xa_dwc_wr_w_vex(auto mp, auto op, auto pp) {
  if ((mp == int64_t{1}) &&
    ((op == int64_t{17}) ||
      (op == int64_t{19}) ||
      (op == int64_t{23}) ||
      (op == int64_t{41}) ||
      (op == int64_t{43}) ||
      (op == int64_t{127}) ||
      (op == int64_t{214}) ||
      (op == int64_t{231}) ||
      ((op == int64_t{126}) && (!(pp == int64_t{2}))))) {
    return int64_t{32};
  } else if ((mp == int64_t{3}) &&
    (((op >= int64_t{20}) && (op <= int64_t{23})) ||
      (op == int64_t{25}) ||
      (op == int64_t{29}) ||
      (op == int64_t{57}))) {
    return int64_t{16};
  } else {
    return int64_t{0};
  }
}

/// `[rbp + disp]` write/lea range `(disp . w)` or `'all` of the instruction starting at `i` (after prefixes `fl`/`rex`),
/// or nil when it does not write or take the address of an `rbp`-relative stack slot.
[[nodiscard]] AlVal xa_dwc_rbp_wr_pfx(auto s, auto st, auto i, auto end, auto fl, auto rex) {
  if ((i >= end) || (al_fx_sub(i, st) > int64_t{14})) {
    return nullptr;
  } else {
    const auto b = al_at(s, i);
    if (al_truthy(xa_dwc_legacy_pfx_p(b))) {
      return xa_dwc_rbp_wr_pfx(
        s,
        st,
        al_fx_add(i, int64_t{1}),
        end,
        (fl | [&]() -> AlVal {
          if (b == int64_t{102}) {
            return int64_t{1};
          } else if (b == int64_t{103}) {
            return int64_t{2};
          } else if (b == int64_t{243}) {
            return int64_t{4};
          } else if (b == int64_t{242}) {
            return int64_t{8};
          } else {
            return int64_t{0};
          }
        }()),
        int64_t{0}
      );
    } else if ((b >= int64_t{64}) && (b <= int64_t{79})) {
      return xa_dwc_rbp_wr_pfx(s, st, al_fx_add(i, int64_t{1}), end, fl, b);
    } else if (b == int64_t{15}) {
      return xa_dwc_rbp_wr_0f(s, al_fx_add(i, int64_t{1}), end, fl, rex);
    } else if ((rex == int64_t{0}) && ((b == int64_t{196}) || (b == int64_t{197}) || (b == int64_t{98}))) {
      return xa_dwc_rbp_wr_vex(s, i, end, b);
    } else {
      const auto code = al_fx_sub(al_at(xa_dwc_op1_tbl(), b), int64_t{48});
      const auto j = al_fx_add(i, int64_t{1});
      if (((code & int64_t{1}) == int64_t{0}) || (j >= end)) {
        return nullptr;
      } else {
        return xa_dwc_rbp_wr_modrm(
          s,
          j,
          rex,
          end,
          xa_dwc_wr_w_1b(b, (al_shr(al_at(s, j), int64_t{3}) & int64_t{7}))
        );
      }
    }
  }
}

/// `[rbp + disp]` write/lea range of a `0F` instruction whose second opcode byte is at `i`.
[[nodiscard]] AlVal xa_dwc_rbp_wr_0f(auto s, auto i, auto end, auto fl, auto rex) {
  if (i >= end) {
    return nullptr;
  } else {
    const auto op = al_at(s, i);
    if ((op == int64_t{56}) || (op == int64_t{58})) {
      if (al_fx_add(i, int64_t{2}) >= end) {
        return nullptr;
      } else {
        const auto op3 = al_at(s, al_fx_add(i, int64_t{1}));
        const auto j = al_fx_add(i, int64_t{2});
        return xa_dwc_rbp_wr_modrm(
          s,
          j,
          rex,
          end,
          [&]() -> AlVal {
            if (((op == int64_t{56}) && (op3 == int64_t{241})) ||
              ((op == int64_t{58}) && (op3 >= int64_t{20}) && (op3 <= int64_t{23}))) {
              return int64_t{8};
            } else {
              return int64_t{0};
            }
          }()
        );
      }
    } else {
      const auto code = al_fx_sub(al_at(xa_dwc_op2_tbl(), op), int64_t{48});
      const auto j = al_fx_add(i, int64_t{1});
      if (((code & int64_t{1}) == int64_t{0}) || (j >= end)) {
        return nullptr;
      } else {
        return xa_dwc_rbp_wr_modrm(
          s,
          j,
          rex,
          end,
          xa_dwc_wr_w_0f(op, (al_shr(al_at(s, j), int64_t{3}) & int64_t{7}), fl)
        );
      }
    }
  }
}

/// `[rbp + disp]` write/lea range of a VEX/EVEX instruction whose escape byte `b` is at `i`.
[[nodiscard]] AlVal xa_dwc_rbp_wr_vex(auto s, auto i, auto end, auto b) {
  if ((b == int64_t{197}) && (al_fx_add(i, int64_t{3}) < end)) {
    const auto p = al_at(s, al_fx_add(i, int64_t{1}));
    return xa_dwc_rbp_wr_modrm(
      s,
      al_fx_add(i, int64_t{3}),
      ((p >= int64_t{128}) ? int64_t{64} : int64_t{68}),
      end,
      xa_dwc_wr_w_vex(int64_t{1}, al_at(s, al_fx_add(i, int64_t{2})), (p & int64_t{3}))
    );
  } else if ((b == int64_t{196}) && (al_fx_add(i, int64_t{4}) < end)) {
    const auto p0 = al_at(s, al_fx_add(i, int64_t{1}));
    const auto p1 = al_at(s, al_fx_add(i, int64_t{2}));
    const auto rex = (int64_t{64} | (((al_shr(p0, int64_t{5}) & int64_t{7}) ^ int64_t{7}) | ((p1 >= int64_t{128}) ? int64_t{8} : int64_t{0})));
    return xa_dwc_rbp_wr_modrm(
      s,
      al_fx_add(i, int64_t{4}),
      rex,
      end,
      xa_dwc_wr_w_vex(
        (p0 & int64_t{31}),
        al_at(s, al_fx_add(i, int64_t{3})),
        (p1 & int64_t{3})
      )
    );
  } else if ((b == int64_t{98}) && (al_fx_add(i, int64_t{5}) < end)) {
    const auto p0 = al_at(s, al_fx_add(i, int64_t{1}));
    const auto p1 = al_at(s, al_fx_add(i, int64_t{2}));
    const auto rex = (int64_t{64} | (((al_shr(p0, int64_t{5}) & int64_t{7}) ^ int64_t{7}) | ((p1 >= int64_t{128}) ? int64_t{8} : int64_t{0})));
    return xa_dwc_rbp_wr_modrm(
      s,
      al_fx_add(i, int64_t{5}),
      rex,
      end,
      xa_dwc_wr_w_vex(
        (p0 & int64_t{7}),
        al_at(s, al_fx_add(i, int64_t{4})),
        (p1 & int64_t{3})
      )
    );
  } else {
    return nullptr;
  }
}

/// Scan `[i, end)` after the candidate raw-frame prologue saves and collect every `[rbp + disp]` write/lea `(disp . w)`
/// (or `'all` on an indexed `rbp` write), exempting identical saves inside a shrink-wrapped duplicate prologue (`dup`).
[[nodiscard]] AlVal xa_dwc_cs_raw_clobbers(auto s, auto i, auto end, auto saves, auto dup, auto acc) {
  if (i >= end) {
    return acc;
  } else {
    const auto pk = xa_dwc_decode(s, i, end);
    if (pk == int64_t{0}) {
      return al_sym("all");
    } else {
      const auto len = xa_dwc_pk_len(pk);
      const auto k = xa_dwc_pk_kind(pk);
      const auto a = xa_dwc_pk_arg(pk);
      const auto ni = al_fx_add(i, len);
      const auto dup_save = al_and(
        (dup == int64_t{4}),
        [&]() -> AlVal {
          return al_and(
            (k == int64_t{23}),
            [&]() -> AlVal {
              return xa_dwc_cs_match_save_p(
                saves,
                (a & int64_t{31}),
                al_fx_add(int64_t{16}, al_shr(a, int64_t{5}))
              );
            }
          );
        }
      );
      const auto ndup = [&]() -> AlVal {
        if (al_truthy(dup_save)) {
          return int64_t{4};
        } else if ((k == int64_t{1}) && (a == int64_t{5})) {
          return int64_t{1};
        } else if ((dup == int64_t{1}) && (k == int64_t{5})) {
          return int64_t{2};
        } else if ((dup == int64_t{2}) && (k == int64_t{1}) && (a == int64_t{16})) {
          return int64_t{3};
        } else if (((dup == int64_t{2}) || (dup == int64_t{3})) && (k == int64_t{3})) {
          return int64_t{4};
        } else {
          return int64_t{0};
        }
      }();
      if (al_truthy(dup_save)) {
        return xa_dwc_cs_raw_clobbers(s, ni, end, saves, int64_t{4}, acc);
      } else {
        const auto wr = xa_dwc_rbp_wr_pfx(s, i, i, end, int64_t{0}, int64_t{0});
        if (al_eq(wr, al_sym("all"))) {
          return al_sym("all");
        } else if (al_is_null(wr)) {
          return xa_dwc_cs_raw_clobbers(s, ni, end, saves, ndup, acc);
        } else {
          return xa_dwc_cs_raw_clobbers(s, ni, end, saves, ndup, al_cons(wr, acc));
        }
      }
    }
  }
}

/// True when xa-dwc-cs-scan-acc would take event kind `k` (arg `a`) into the frame setup at `phase` (1..3): a branch
/// target there enters the prologue midway (no rules), while one on the first body instruction keeps completed saves.
[[nodiscard]] AlVal xa_dwc_cs_consumes_p(auto phase, auto k, auto a, [[maybe_unused]] auto sp, auto acc) {
  return al_or(
    ((phase == int64_t{1}) && (k == int64_t{5})),
    [&]() -> AlVal {
      return al_or(
        ((phase == int64_t{2}) && (k == int64_t{1}) && (a == int64_t{16})),
        [&]() -> AlVal {
          return al_or(
            al_and(
              (phase >= int64_t{2}),
              [&]() -> AlVal {
                return al_and(
                  (phase <= int64_t{3}),
                  [&]() -> AlVal {
                    return al_or(
                      al_and((k == int64_t{1}), [&]() -> AlVal { return xa_dwc_cs_reg_p(a); }),
                      [&]() -> AlVal {
                        return ((k == int64_t{3}) && al_is_null(acc));
                      }
                    );
                  }
                );
              }
            ),
            [&]() -> AlVal {
              return al_and(
                (phase == int64_t{6}),
                [&]() -> AlVal {
                  return al_and(
                    (k == int64_t{1}),
                    [&]() -> AlVal {
                      return al_and(
                        xa_dwc_cs_reg_p(a),
                        [&]() -> AlVal {
                          return (!(al_truthy(xa_dwc_cs_has_reg_p(acc, a))));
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

/// True when the reversed save records `acc` already hold register `r` (a second store is not a prologue save).
[[nodiscard]] AlVal xa_dwc_cs_has_reg_p(auto acc, auto r) {
  if (al_is_null(acc)) {
    return nullptr;
  } else if (al_at_c<0>(al_head(acc)) == r) {
    return true;
  } else {
    return xa_dwc_cs_has_reg_p(al_tail(acc), r);
  }
}

/// True when the reversed save records `acc` already use CFA slot `slot` (overlapping saves are not a prologue).
[[nodiscard]] AlVal xa_dwc_cs_has_slot_p(auto acc, auto slot) {
  if (al_is_null(acc)) {
    return nullptr;
  } else if (al_at_c<1>(al_head(acc)) == slot) {
    return true;
  } else {
    return xa_dwc_cs_has_slot_p(al_tail(acc), slot);
  }
}

/// True when an internal branch target equals offset `p`.
[[nodiscard]] AlVal xa_dwc_cs_target_in_p(auto tgts, auto p) {
  if (al_is_null(tgts)) {
    return nullptr;
  } else if (al_head(tgts) == p) {
    return true;
  } else {
    return xa_dwc_cs_target_in_p(al_tail(tgts), p);
  }
}

/// `(saves . completing-offset)` from the reversed `#(reg slot offset)` pushes, or nil when there are none.
[[nodiscard]] AlVal xa_dwc_cs_result(auto acc) {
  if (al_is_null(acc)) {
    return nullptr;
  } else {
    return al_cons(xa_dwc_cs_saves(acc, nullptr), al_at_c<2>(al_head(acc)));
  }
}

/// `(saves . push-offsets)` for frameless rsp-based push/pop frames (each push marked kind 26 for per-register rules).
[[nodiscard]] AlVal xa_dwc_cs_result_rsp(auto acc) {
  if (al_is_null(acc)) {
    return nullptr;
  } else {
    return al_cons(xa_dwc_cs_saves(acc, nullptr), xa_dwc_cs_offs(acc, nullptr));
  }
}

/// Ascending offset list of the reversed `#(reg slot offset)` pushes.
[[nodiscard]] AlVal xa_dwc_cs_offs(auto acc, auto out) {
  if (al_is_null(acc)) {
    return out;
  } else {
    return xa_dwc_cs_offs(al_tail(acc), al_cons(al_at_c<2>(al_head(acc)), out));
  }
}

/// `(dwarf-reg . slot)` of the pushes (DWARF numbers equal hardware numbers for rbx and r12-r15).
[[nodiscard]] AlVal xa_dwc_cs_saves(auto acc, auto out) {
  if (al_is_null(acc)) {
    return out;
  } else {
    return xa_dwc_cs_saves(
      al_tail(acc),
      al_cons(al_cons(al_at_c<0>(al_head(acc)), al_at_c<1>(al_head(acc))), out)
    );
  }
}

/// Re-kind every push at an offset in ascending list `ps` as kind 26 (per-register rsp-frame callee-saved push).
[[nodiscard]] AlVal xa_dwc_cs_mark_rsp(auto evs, auto ps, auto acc) {
  if (al_is_null(evs) || al_is_null(ps)) {
    return xa_dwc_rev_onto(acc, evs);
  } else if (al_head(al_head(evs)) == al_head(ps)) {
    const auto pk = al_tail(al_head(evs));
    return xa_dwc_cs_mark_rsp(
      al_tail(evs),
      al_tail(ps),
      al_cons(al_cons(al_head(ps), xa_dwc_pk(xa_dwc_pk_len(pk), int64_t{26}, xa_dwc_pk_arg(pk))), acc)
    );
  } else {
    return xa_dwc_cs_mark_rsp(al_tail(evs), ps, al_cons(al_head(evs), acc));
  }
}

/// Events with the push (or raw-frame store) at offset `p` re-kinded 21 (or 25), or each offset in list `p` re-kinded 26.
[[nodiscard]] AlVal xa_dwc_cs_mark(auto evs, auto p, auto acc) {
  if (al_is_pair(p)) {
    return xa_dwc_cs_mark_rsp(evs, p, acc);
  } else if (al_is_null(evs)) {
    return al_reverse(acc);
  } else if (al_head(al_head(evs)) == p) {
    const auto pk = al_tail(al_head(evs));
    const auto k2 = ((xa_dwc_pk_kind(pk) == int64_t{23}) ? int64_t{25} : int64_t{21});
    return xa_dwc_rev_onto(
      al_cons(al_cons(p, xa_dwc_pk(xa_dwc_pk_len(pk), k2, xa_dwc_pk_arg(pk))), acc),
      al_tail(evs)
    );
  } else {
    return xa_dwc_cs_mark(al_tail(evs), p, al_cons(al_head(evs), acc));
  }
}

/// Push the ULEB128 encoding of a non-negative integer onto a reversed byte list.
[[nodiscard]] AlVal xa_dwc_uleb(auto v, auto acc) {
  const auto lo = (v & int64_t{127});
  const auto hi = al_shr(v, int64_t{7});
  if (hi == int64_t{0}) {
    return al_cons(lo, acc);
  } else {
    return xa_dwc_uleb(hi, al_cons((lo | int64_t{128}), acc));
  }
}

/// Push a little-endian unsigned integer of `n` bytes onto a reversed byte list.
[[nodiscard]] AlVal xa_dwc_uint(auto v, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    return xa_dwc_uint(
      al_shr(v, int64_t{8}),
      al_fx_sub(n, int64_t{1}),
      al_cons((v & int64_t{255}), acc)
    );
  }
}

/// Visible CFA rule of a state: 0 when the CFA is unknown, else `reg | off << 3 | (sv-rule + 1) << 24 | csm << 44`,
/// where reg is 6 (rbp) or 7 (rsp), the rbp rule is its save slot, 0 (same value) or -1 (undefined), and `csm` is
/// the 6-bit saved callee-saved register mask.
[[nodiscard]] AlVal xa_dwc_rule(auto st0) {
  const auto st = xa_dwc_st_strip(st0);
  const auto sp = xa_dwc_st_sp(st);
  const auto fp = xa_dwc_st_fp(st);
  const auto sv = xa_dwc_st_sv(st);
  const auto svr = al_if(((sv > int64_t{0}) && (!((sv & int64_t{7}) == int64_t{0}))), [&]() { return int64_t{-1}; }, [&]() { return sv; });
  const auto csm = al_shl(xa_dwc_st_csm(st), int64_t{44});
  if (fp >= int64_t{0}) {
    return al_fx_add(al_fx_add(al_fx_add(int64_t{6}, al_shl(fp, int64_t{3})), al_shl(al_fx_add(svr, int64_t{1}), int64_t{24})), csm);
  } else if (sp >= int64_t{0}) {
    return al_fx_add(al_fx_add(al_fx_add(int64_t{7}, al_shl(sp, int64_t{3})), al_shl(al_fx_add(svr, int64_t{1}), int64_t{24})), csm);
  } else {
    return int64_t{0};
  }
}

/// 6-bit callee-saved register bitmask of rule `r`.
[[nodiscard]] AlVal xa_dwc_rule_csm(auto r) {
  return (al_shr(r, int64_t{44}) & int64_t{63});
}

/// True when rule `r` has any callee-saved register in its save slot.
[[nodiscard]] AlVal xa_dwc_rule_cs_p(auto r) {
  return (!(xa_dwc_rule_csm(r) == int64_t{0}));
}

/// Frame-pointer rule field of rule `r` (save slot + 1).
[[nodiscard]] AlVal xa_dwc_rule_sv(auto r) {
  return (al_shr(r, int64_t{24}) & int64_t{524287});
}

/// Push the rules of the callee-saved registers `cs` (`(dwarf-reg . slot)`): in their slots, or restored.
[[nodiscard]] AlVal xa_dwc_emit_cs(auto cs, auto on, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    return xa_dwc_emit_cs(
      al_tail(cs),
      on,
      [&]() -> AlVal {
        if (al_truthy(on)) {
          return xa_dwc_uleb(
            al_fx_div(al_tail(al_head(cs)), int64_t{8}),
            al_cons((int64_t{128} | al_head(al_head(cs))), acc)
          );
        } else {
          return al_cons((int64_t{192} | al_head(al_head(cs))), acc);
        }
      }()
    );
  }
}

/// Emit per-register `DW_CFA_offset` / `DW_CFA_restore` transitions between masks `pm` and `cm`.
[[nodiscard]] AlVal xa_dwc_emit_cs_diff_x64(auto cs, auto pm, auto cm, auto acc) {
  if (al_is_null(cs)) {
    return acc;
  } else {
    const auto e = al_head(cs);
    const auto r = al_head(e);
    const auto b = xa_dwc_cs_bit(r);
    const auto on0 = (!((pm & b) == int64_t{0}));
    const auto on1 = (!((cm & b) == int64_t{0}));
    return xa_dwc_emit_cs_diff_x64(
      al_tail(cs),
      pm,
      cm,
      [&]() -> AlVal {
        if (al_eq(on0, on1)) {
          return acc;
        } else if (al_truthy(on1)) {
          return xa_dwc_uleb(al_fx_div(al_tail(e), int64_t{8}), al_cons((int64_t{128} | r), acc));
        } else {
          return al_cons((int64_t{192} | r), acc);
        }
      }()
    );
  }
}

[[nodiscard]] AlVal xa_dwc_emit_cs_diff(auto cs, auto pm, auto cm, auto a64, auto acc) {
  if (al_is_null(cs) || (pm == cm)) {
    return acc;
  } else if (al_truthy(a64)) {
    const auto on0 = (!(pm == int64_t{0}));
    const auto on1 = (!(cm == int64_t{0}));
    if (al_eq(on0, on1)) {
      return acc;
    } else {
      return xa_dwc_emit_cs(cs, on1, acc);
    }
  } else {
    return xa_dwc_emit_cs_diff_x64(cs, pm, cm, acc);
  }
}

/// Rule of the CIE's initial instructions: CFA = rsp + 8 (x86-64) or sp + 0 (AArch64), frame pointer unchanged.
[[nodiscard]] AlVal xa_dwc_rule_entry(auto a64) {
  return xa_dwc_rule(al_if(al_truthy(a64), [&]() { return xa_dwc_st_entry_a64(); }, [&]() { return xa_dwc_st_entry(); }));
}

/// AArch64 function-entry state: CFA = sp (the return address is in x30), caller's x29 still in x29.
[[nodiscard]] AlVal xa_dwc_st_entry_a64() {
  return xa_dwc_st(int64_t{0}, int64_t{-1}, int64_t{0});
}

/// Push the AArch64 rule of DWARF register `r` for save slot `slot` (0 = same value, -1 = undefined).
[[nodiscard]] AlVal xa_dwc_emit_a64_reg(auto r, auto slot, auto acc) {
  if (slot > int64_t{0}) {
    return xa_dwc_uleb(al_fx_div(slot, int64_t{8}), al_cons((int64_t{128} | r), acc));
  } else if (slot == int64_t{0}) {
    return al_cons((int64_t{192} | r), acc);
  } else {
    return al_cons(r, al_cons(int64_t{7}, acc));
  }
}

/// Push the AArch64 rules of the frame record for x29 save slot `svr`: x29 there and x30 eight bytes above it.
[[nodiscard]] AlVal xa_dwc_emit_a64_pair(auto svr, auto acc) {
  return xa_dwc_emit_a64_reg(
    int64_t{30},
    al_if((svr > int64_t{0}), [&]() { return al_fx_sub(svr, int64_t{8}); }, [&]() { return svr; }),
    xa_dwc_emit_a64_reg(int64_t{29}, svr, acc)
  );
}

/// Push the rbp rule `svr` (save slot, 0 = same value, -1 = undefined).
[[nodiscard]] AlVal xa_dwc_emit_rbp(auto svr, auto acc) {
  if (svr > int64_t{0}) {
    return xa_dwc_uleb(al_fx_div(svr, int64_t{8}), al_cons(int64_t{134}, acc));
  } else if (svr == int64_t{0}) {
    return al_cons(int64_t{198}, acc);
  } else {
    return al_cons(int64_t{6}, al_cons(int64_t{7}, acc));
  }
}

/// Push the call-frame instructions that change rule `prev` into rule `cur` (AArch64 when `a64`: the CFA register is
/// x29 or sp, and the frame-record rules cover x29 and the return-address register x30), including the rules of the
/// function's callee-saved registers `cs` when their saved state changes. An unknown CFA also restores them, so a
/// `prev` of 0 always means that none are described.
[[nodiscard]] AlVal xa_dwc_emit_rule(auto prev, auto cur, auto acc, auto a64, auto cs) {
  if (cur == int64_t{0}) {
    if (prev == int64_t{0}) {
      return acc;
    } else if (al_truthy(xa_dwc_rule_cs_p(prev))) {
      return xa_dwc_emit_cs_diff(
        cs,
        xa_dwc_rule_csm(prev),
        int64_t{0},
        a64,
        al_cons((al_truthy(a64) ? int64_t{30} : int64_t{16}), al_cons(int64_t{7}, acc))
      );
    } else {
      return al_cons((al_truthy(a64) ? int64_t{30} : int64_t{16}), al_cons(int64_t{7}, acc));
    }
  } else {
    const auto a1 = al_if(((prev == int64_t{0}) && (!al_truthy(a64))), [&]() { return al_cons(int64_t{1}, al_cons(int64_t{144}, acc)); }, [&]() { return acc; });
    const auto cfa_same = ((!(prev == int64_t{0})) && ((prev & int64_t{16777215}) == (cur & int64_t{16777215})));
    const auto reg = [&]() -> AlVal {
      if (al_truthy(a64)) {
        if ((cur & int64_t{7}) == int64_t{6}) {
          return int64_t{29};
        } else {
          return int64_t{31};
        }
      } else {
        return (cur & int64_t{7});
      }
    }();
    const auto a2 = [&]() -> AlVal {
      if (al_truthy(cfa_same)) {
        return a1;
      } else {
        return xa_dwc_uleb(
          (al_shr(cur, int64_t{3}) & int64_t{2097151}),
          xa_dwc_uleb(reg, al_cons(int64_t{12}, a1))
        );
      }
    }();
    const auto svr = al_fx_sub(xa_dwc_rule_sv(cur), int64_t{1});
    const auto a3 = [&]() -> AlVal {
      if ((!(prev == int64_t{0})) && (xa_dwc_rule_sv(prev) == xa_dwc_rule_sv(cur))) {
        return a2;
      } else if (al_truthy(a64)) {
        return xa_dwc_emit_a64_pair(svr, a2);
      } else {
        return xa_dwc_emit_rbp(svr, a2);
      }
    }();
    const auto pm = al_if((prev == int64_t{0}), [&]() { return int64_t{0}; }, [&]() { return xa_dwc_rule_csm(prev); });
    return xa_dwc_emit_cs_diff(cs, pm, xa_dwc_rule_csm(cur), a64, a3);
  }
}

/// Push a `DW_CFA_advance_loc*` moving the location forward by `d` code-alignment units (bytes on x86-64, 4-byte
/// instructions on AArch64).
[[nodiscard]] AlVal xa_dwc_emit_advance(auto d, auto acc) {
  if (d <= int64_t{0}) {
    return acc;
  } else if (d < int64_t{64}) {
    return al_cons((int64_t{64} | d), acc);
  } else if (d < int64_t{256}) {
    return al_cons(d, al_cons(int64_t{2}, acc));
  } else if (d < int64_t{65536}) {
    return xa_dwc_uint(d, int64_t{2}, al_cons(int64_t{3}, acc));
  } else {
    return xa_dwc_uint(d, int64_t{4}, al_cons(int64_t{4}, acc));
  }
}

/// Reversed call-frame instructions of one function at offset `off` of `s`, or nil when it cannot be described.
/// Seed kinds: 0 ordinary entry, 1 continuation label inside an established frame, 2 outermost (the process entry:
/// there is no return address, so unwinding stops here).
[[nodiscard]] AlVal xa_dwc_fn_ops(auto s, auto off, auto fnlen, auto seed_kind, auto a64) {
  if (seed_kind == int64_t{2}) {
    return al_list((al_truthy(a64) ? int64_t{30} : int64_t{16}), int64_t{7});
  } else if (seed_kind == int64_t{1}) {
    return xa_dwc_fn_rows(s, off, fnlen, xa_dwc_st_frame(), a64);
  } else {
    return xa_dwc_fn_rows(
      s,
      off,
      fnlen,
      al_if(al_truthy(a64), [&]() { return xa_dwc_st_entry_a64(); }, [&]() { return xa_dwc_st_entry(); }),
      a64
    );
  }
}

/// Byte string of a reversed byte list (head = last byte).
[[nodiscard]] AlVal xa_dwc_bytes(auto rev) {
  if (al_is_null(rev)) {
    return "";
  } else {
    return al_bytes_concat(xa_dwc_bytes_loop(rev, nullptr));
  }
}

/// Turn a reversed list of byte values into the forward list of their one-byte strings.
[[nodiscard]] AlVal xa_dwc_bytes_loop(auto rev, auto acc) {
  if (al_is_null(rev)) {
    return acc;
  } else {
    return xa_dwc_bytes_loop(al_tail(rev), al_cons(al_bytes_byte(al_head(rev)), acc));
  }
}

/// Push `DW_CFA_nop` padding so a record of `n` bytes grows to a multiple of 8.
[[nodiscard]] AlVal xa_dwc_pad8(auto n, auto acc) {
  if ((n & int64_t{7}) == int64_t{0}) {
    return acc;
  } else {
    return xa_dwc_pad8(al_fx_add(n, int64_t{1}), al_cons(int64_t{0}, acc));
  }
}

/// The CIE: version 1, empty augmentation, data alignment -8; x86-64: code alignment 1, return address column 16,
/// initial rule CFA = rsp + 8 with the return address at CFA - 8; AArch64: code alignment 4, return address column
/// 30 (x30), initial rule CFA = sp with x30 unchanged (24 bytes with the padding).
[[nodiscard]] AlVal xa_dwc_cie(auto a64) {
  const auto body = al_reverse([&]() -> AlVal {
    if (al_truthy(a64)) {
      return al_list(
        int64_t{255},
        int64_t{255},
        int64_t{255},
        int64_t{255},
        int64_t{1},
        int64_t{0},
        int64_t{4},
        int64_t{120},
        int64_t{30},
        int64_t{12},
        int64_t{31},
        int64_t{0},
        int64_t{8},
        int64_t{30}
      );
    } else {
      return al_list(
        int64_t{255},
        int64_t{255},
        int64_t{255},
        int64_t{255},
        int64_t{1},
        int64_t{0},
        int64_t{1},
        int64_t{120},
        int64_t{16},
        int64_t{12},
        int64_t{7},
        int64_t{8},
        int64_t{144},
        int64_t{1}
      );
    }
  }());
  const auto n = al_fx_add(int64_t{4}, al_len(body));
  const auto padded = xa_dwc_pad8(n, body);
  const auto total = al_fx_add(n, al_fx_sub(al_len(padded), al_len(body)));
  return xa_dwc_bytes(al_append(padded, xa_dwc_uint(al_fx_sub(total, int64_t{4}), int64_t{4}, nullptr)));
}

/// One FDE (CIE pointer 0) covering `flen` bytes at address `addr` with reversed instructions `ops`.
[[nodiscard]] AlVal xa_dwc_fde(auto addr, auto flen, auto ops) {
  const auto n = al_fx_add(int64_t{24}, al_len(ops));
  const auto pad = (al_fx_sub(int64_t{8}, (n & int64_t{7})) & int64_t{7});
  const auto hdr = xa_dwc_uint(
    flen,
    int64_t{8},
    xa_dwc_uint(
      addr,
      int64_t{8},
      xa_dwc_uint(
        int64_t{0},
        int64_t{4},
        xa_dwc_uint(al_fx_sub(al_fx_add(n, pad), int64_t{4}), int64_t{4}, nullptr)
      )
    )
  );
  return xa_dwc_bytes(xa_dwc_pad8(n, al_append(ops, hdr)));
}

/// Build the FDEs of `funcs` (each `(off len seed-kind)`, `off` into `s`, address `base + off`); returns
/// `#(fde-bytes count failed relocs)` where relocs lists `(field-offset . code-offset)` for every initial-location
/// field, measured from the start of the FDE list (the CIE precedes it).
[[nodiscard]] AlVal xa_dwc_frames_loop(auto s, auto base, auto funcs, auto pos, auto acc, auto rel, auto nf, auto nbad, auto a64) {
  if (al_is_null(funcs)) {
    return std::vector<AlVal>{
      al_if(al_is_null(acc), [&]() { return ""; }, [&]() { return al_bytes_concat(al_reverse(acc)); }),
      nf,
      nbad,
      al_reverse(rel),
    };
  } else {
    const auto f = al_head(funcs);
    const auto off = al_nth(int64_t{0}, f);
    const auto flen = al_nth(int64_t{1}, f);
    const auto ops = al_if((flen <= int64_t{0}), [&]() { return nullptr; }, [&]() { return xa_dwc_fn_ops(s, off, flen, al_nth(int64_t{2}, f), a64); });
    if (al_is_null(ops)) {
      return xa_dwc_frames_loop(
        s,
        base,
        al_tail(funcs),
        pos,
        acc,
        rel,
        nf,
        al_if((flen <= int64_t{0}), [&]() { return nbad; }, [&]() { return al_fx_add(nbad, int64_t{1}); }),
        a64
      );
    } else {
      const auto fde = xa_dwc_fde(al_fx_add(base, off), flen, ops);
      return xa_dwc_frames_loop(
        s,
        base,
        al_tail(funcs),
        al_fx_add(pos, al_len(fde)),
        al_cons(fde, acc),
        al_cons(al_cons(al_fx_add(pos, int64_t{8}), off), rel),
        al_fx_add(nf, int64_t{1}),
        nbad,
        a64
      );
    }
  }
}

/// Assemble `.debug_frame` for `funcs` over the code string `s` mapped at address `base` (AArch64 code when `a64`):
/// the CIE followed by one FDE per describable function. Returns `#(section fde-count failed-count loc-relocs)` with
/// relocation field offsets relative to the section start.
[[nodiscard]] AlVal xa_dwc_debug_frame(auto s, auto base, auto funcs, auto a64) {
  const auto cie = xa_dwc_cie(a64);
  const auto r = xa_dwc_frames_loop(
    s,
    base,
    funcs,
    al_len(cie),
    nullptr,
    nullptr,
    int64_t{0},
    int64_t{0},
    a64
  );
  return std::vector<AlVal>{
    al_bytes_concat(al_list(cie, al_at_c<0>(r))),
    al_at_c<1>(r),
    al_at_c<2>(r),
    al_at_c<3>(r),
  };
}

