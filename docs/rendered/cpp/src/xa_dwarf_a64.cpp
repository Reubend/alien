// [Alien pure view (cpp) | 33 fns, 0 structs | 1 effectful]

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
template <typename T> inline bool al_is_vec(const T& x) {
  using D = std::decay_t<T>;
  if constexpr (requires { x.size(); x.data(); } && !std::is_same_v<D, std::string>) { (void)x; return true; }
  else if constexpr (requires { x.has_value(); *x; }) return x.has_value() && al_is_vec(*x);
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
template <typename C> inline auto al_reverse(const C& xs) {
  using D = std::decay_t<C>;
  if constexpr (requires { xs.rbegin(); xs.rend(); } && !std::is_same_v<D, std::string>) return D(xs.rbegin(), xs.rend());
  else return AlVal(xs);
}

[[nodiscard]] AlVal xa_dwa_ffi_scan_saves(auto s, auto off, auto fnlen, auto p, auto fsz, auto gmask, auto fmask, auto acc);

/// The 32-bit word at offset `i` of `s`.
[[nodiscard]] AlVal xa_dwa_word(auto s, auto i) {
  return (al_at(s, i) | (al_shl(al_at(s, al_fx_add(i, int64_t{1})), int64_t{8}) | (al_shl(al_at(s, al_fx_add(i, int64_t{2})), int64_t{16}) | al_shl(al_at(s, al_fx_add(i, int64_t{3})), int64_t{24}))));
}

/// Sign-extend the low `n` bits of `v`.
[[nodiscard]] AlVal xa_dwa_sext(auto v, auto n) {
  const auto m = al_shl(int64_t{1}, al_fx_sub(n, int64_t{1}));
  if ((v & m) == int64_t{0}) {
    return v;
  } else {
    return al_fx_sub(v, al_shl(m, int64_t{1}));
  }
}

/// Branch record of kind `k` whose `n`-bit word offset field starts at bit `lo` of `w`.
[[nodiscard]] AlVal xa_dwa_branch(auto w, auto k, auto lo, auto n) {
  return xa_dwc_pk(
    int64_t{4},
    k,
    al_fx_sub(al_fx_mul(int64_t{4}, xa_dwa_sext((al_shr(w, lo) & al_fx_sub(al_shl(int64_t{1}, n), int64_t{1})), n)), int64_t{4})
  );
}

/// Amount of an `add`/`sub` (immediate) word: imm12, shifted left 12 when bit 22 is set.
[[nodiscard]] AlVal xa_dwa_addsub_imm(auto w) {
  const auto imm = (al_shr(w, int64_t{10}) & int64_t{4095});
  if ((w & int64_t{4194304}) == int64_t{0}) {
    return imm;
  } else {
    return al_shl(imm, int64_t{12});
  }
}

/// Classify a branch, exception or system word, or nil when it is none of them.
[[nodiscard]] AlVal xa_dwa_cls_branch(auto w) {
  if ((w & int64_t{4227858432LL}) == int64_t{335544320}) {
    return xa_dwa_branch(w, int64_t{9}, int64_t{0}, int64_t{26});
  } else if ((w & int64_t{4227858432LL}) == int64_t{2483027968LL}) {
    return xa_dwa_branch(w, int64_t{18}, int64_t{0}, int64_t{26});
  } else if ((w & int64_t{4278190096LL}) == int64_t{1409286144}) {
    return xa_dwa_branch(w, int64_t{10}, int64_t{5}, int64_t{19});
  } else if ((w & int64_t{2113929216}) == int64_t{872415232}) {
    return xa_dwa_branch(w, int64_t{10}, int64_t{5}, int64_t{19});
  } else if ((w & int64_t{2113929216}) == int64_t{905969664}) {
    return xa_dwa_branch(w, int64_t{10}, int64_t{5}, int64_t{14});
  } else if ((w & int64_t{4294966303LL}) == int64_t{3592355840LL}) {
    return xa_dwc_pk(int64_t{4}, int64_t{11}, int64_t{0});
  } else if ((w & int64_t{4294966303LL}) == int64_t{3594452992LL}) {
    return xa_dwc_pk(int64_t{4}, int64_t{18}, xa_dwc_no_target());
  } else if ((w & int64_t{4294966303LL}) == int64_t{3596550144LL}) {
    return xa_dwc_pk(int64_t{4}, int64_t{8}, int64_t{0});
  } else if ((w & int64_t{4292870175LL}) == int64_t{3558866944LL}) {
    return xa_dwc_pk(int64_t{4}, int64_t{12}, int64_t{0});
  } else if (al_shr(w, int64_t{16}) == int64_t{0}) {
    return xa_dwc_pk(int64_t{4}, int64_t{12}, int64_t{0});
  } else {
    return nullptr;
  }
}

/// Classify an `add`/`sub` (immediate) or logical (immediate) word that may name sp: the tracked frame forms, any
/// other write to sp (kind 13) or to x29 (kind 14), or nil.
[[nodiscard]] AlVal xa_dwa_cls_imm(auto w) {
  const auto rd = (w & int64_t{31});
  if (w == int64_t{2432697341LL}) {
    return xa_dwc_pk(int64_t{4}, int64_t{5}, int64_t{0});
  } else if (w == int64_t{2432697279LL}) {
    return xa_dwc_pk(int64_t{4}, int64_t{6}, int64_t{0});
  } else if ((w & int64_t{4286579711LL}) == int64_t{3506439167LL}) {
    return xa_dwc_pk(int64_t{4}, int64_t{3}, xa_dwa_addsub_imm(w));
  } else if ((w & int64_t{4286579711LL}) == int64_t{2432697343LL}) {
    return xa_dwc_pk(int64_t{4}, int64_t{4}, xa_dwa_addsub_imm(w));
  } else if (((w & int64_t{520093696}) == int64_t{285212672}) &&
    ((w & int64_t{536870912}) == int64_t{0}) &&
    (rd == int64_t{31})) {
    return xa_dwc_pk(int64_t{4}, int64_t{13}, int64_t{0});
  } else if (((w & int64_t{528482304}) == int64_t{301989888}) &&
    (!((w & int64_t{1610612736}) == int64_t{1610612736})) &&
    (rd == int64_t{31})) {
    return xa_dwc_pk(int64_t{4}, int64_t{13}, int64_t{0});
  } else if (((w & int64_t{469762048}) == int64_t{268435456}) && (rd == int64_t{29})) {
    return xa_dwc_pk(int64_t{4}, int64_t{14}, int64_t{0});
  } else {
    return nullptr;
  }
}

/// True when load/store word `w` (paired when `pair`) writes back to its base register `Rn` (GPR, FP, or `ldraa!`).
[[nodiscard]] AlVal xa_dwa_ldst_wb_p(auto w, auto pair) {
  if (al_truthy(pair)) {
    return ((!((w & int64_t{25165824}) == int64_t{16777216})) &&
      (!((w & int64_t{25165824}) == int64_t{0})));
  } else {
    return ((((w & int64_t{989855744}) == int64_t{939524096}) &&
        ((w & int64_t{2097152}) == int64_t{0}) &&
        ((w & int64_t{1024}) == int64_t{1024})) ||
      ((w & int64_t{991955968}) == int64_t{941624320}));
  }
}

/// True when AArch64 load/store word `w` (`pair` for paired forms) writes GPR `x29` (excludes FP/SIMD `V=1`
/// accesses, covers unsigned/signed single-reg loads, PC-relative literals, `ldraa`/`ldrab`, and exclusive/atomic ops).
[[nodiscard]] AlVal xa_dwa_ldst_writes_x29_p(auto w, auto pair) {
  const auto rt = (w & int64_t{31});
  const auto rt2 = (al_shr(w, int64_t{10}) & int64_t{31});
  const auto rs = (al_shr(w, int64_t{16}) & int64_t{31});
  const auto v = (!((w & int64_t{67108864}) == int64_t{0}));
  const auto load = (!((w & int64_t{4194304}) == int64_t{0}));
  if (al_truthy(v)) {
    return nullptr;
  } else if (al_truthy(pair)) {
    return al_and(load, [&]() -> AlVal { return ((rt == int64_t{29}) || (rt2 == int64_t{29})); });
  } else if ((w & int64_t{1056964608}) == int64_t{134217728}) {
    if ((w & int64_t{10485760}) == int64_t{10485760}) {
      return (rs == int64_t{29});
    } else if ((w & int64_t{2157969408LL}) == int64_t{2097152}) {
      return ((rs & int64_t{30}) == int64_t{28});
    } else if (al_truthy(load)) {
      return ((rt == int64_t{29}) || ((!((w & int64_t{2097152}) == int64_t{0})) && (rt2 == int64_t{29})));
    } else {
      return (rs == int64_t{29});
    }
  } else if (!(rt == int64_t{29})) {
    return nullptr;
  } else if ((w & int64_t{1006632960}) == int64_t{939524096}) {
    return ((!((w & int64_t{12582912}) == int64_t{0})) ||
      ((w & int64_t{991955968}) == int64_t{941621248}) ||
      ((w & int64_t{991953920}) == int64_t{941622272}));
  } else if ((w & int64_t{1056964608}) == int64_t{419430400}) {
    return (!((w & int64_t{12582912}) == int64_t{0}));
  } else if ((w & int64_t{1006632960}) == int64_t{402653184}) {
    return (!(al_shr(w, int64_t{30}) == int64_t{3}));
  } else {
    return nullptr;
  }
}

/// True when FP/SIMD data-processing word `w` writes a general register: FP-to-integer and FP-to-fixed-point
/// conversions, `fmov` to a general register, `fjcvtzs`, and Advanced SIMD `smov`/`umov` (all other forms write V regs).
[[nodiscard]] AlVal xa_dwa_fp_writes_gpr_p(auto w) {
  const auto opc = (al_shr(w, int64_t{16}) & int64_t{7});
  if ((w & int64_t{1595997184}) == int64_t{505413632}) {
    return ((opc < int64_t{2}) || (opc == int64_t{4}) || (opc == int64_t{5}) || (opc == int64_t{6}));
  } else if ((w & int64_t{1595932672}) == int64_t{503316480}) {
    return (opc < int64_t{2});
  } else {
    return (((w & int64_t{3219192832LL}) == int64_t{234892288}) ||
      ((w & int64_t{3219192832LL}) == int64_t{234896384}));
  }
}

/// Classify a load/store word: the frame-record pair forms, simultaneous x29 + sp writes (kind 15), any load or
/// write-back into x29 (kind 14), any write-back to sp (kind 13), or nil (plain).
[[nodiscard]] AlVal xa_dwa_cls_ldst(auto w) {
  const auto rt = (w & int64_t{31});
  const auto rn = (al_shr(w, int64_t{5}) & int64_t{31});
  const auto rt2 = (al_shr(w, int64_t{10}) & int64_t{31});
  const auto rs = (al_shr(w, int64_t{16}) & int64_t{31});
  if ((!(rn == int64_t{31})) &&
    (!(rn == int64_t{29})) &&
    (!(rt == int64_t{29})) &&
    (!(rt2 == int64_t{29})) &&
    (!((rs & int64_t{30}) == int64_t{28}))) {
    return nullptr;
  } else {
    const auto pair = ((w & int64_t{973078528}) == int64_t{671088640});
    const auto wb = al_if(((rn == int64_t{29}) || (rn == int64_t{31})), [&]() { return xa_dwa_ldst_wb_p(w, pair); }, [&]() { return nullptr; });
    const auto w_fp = al_or(
      al_and((rn == int64_t{29}), [&]() -> AlVal { return wb; }),
      [&]() -> AlVal {
        return al_and(
          ((rt == int64_t{29}) || (rt2 == int64_t{29}) || ((rs & int64_t{30}) == int64_t{28})),
          [&]() -> AlVal {
            return xa_dwa_ldst_writes_x29_p(w, pair);
          }
        );
      }
    );
    const auto w_sp = al_and((rn == int64_t{31}), [&]() -> AlVal { return wb; });
    if ((w & int64_t{4290805759LL}) == int64_t{2843769853LL}) {
      return xa_dwc_pk(
        int64_t{4},
        int64_t{19},
        al_fx_mul(int64_t{-8}, xa_dwa_sext((al_shr(w, int64_t{15}) & int64_t{127}), int64_t{7}))
      );
    } else if ((w & int64_t{4290805759LL}) == int64_t{2831186941LL}) {
      return xa_dwc_pk(
        int64_t{4},
        int64_t{20},
        al_fx_mul(int64_t{8}, xa_dwa_sext((al_shr(w, int64_t{15}) & int64_t{127}), int64_t{7}))
      );
    } else if (al_truthy(w_fp) && al_truthy(w_sp)) {
      return xa_dwc_pk(int64_t{4}, int64_t{15}, int64_t{0});
    } else if (al_truthy(w_fp)) {
      return xa_dwc_pk(int64_t{4}, int64_t{14}, int64_t{0});
    } else if (al_truthy(w_sp)) {
      return xa_dwc_pk(int64_t{4}, int64_t{13}, int64_t{0});
    } else {
      return nullptr;
    }
  }
}

/// Decode the AArch64 instruction at offset `i` of `s` into a packed record (0 when it runs past `end`).
[[nodiscard]] AlVal xa_dwa_decode(auto s, auto i, auto end) {
  if (al_fx_add(i, int64_t{4}) > end) {
    return int64_t{0};
  } else {
    const auto w = xa_dwa_word(s, i);
    const auto op0 = (al_shr(w, int64_t{25}) & int64_t{15});
    if ((op0 & int64_t{14}) == int64_t{10}) {
      const auto b = xa_dwa_cls_branch(w);
      if (al_is_null(b)) {
        return xa_dwc_pk(int64_t{4}, int64_t{0}, int64_t{0});
      } else {
        return b;
      }
    } else if ((op0 & int64_t{14}) == int64_t{8}) {
      const auto b = xa_dwa_cls_imm(w);
      if (al_is_null(b)) {
        return xa_dwc_pk(int64_t{4}, int64_t{0}, int64_t{0});
      } else {
        return b;
      }
    } else if ((op0 & int64_t{5}) == int64_t{4}) {
      const auto b = xa_dwa_cls_ldst(w);
      if (al_is_null(b)) {
        return xa_dwc_pk(int64_t{4}, int64_t{0}, int64_t{0});
      } else {
        return b;
      }
    } else if (((op0 & int64_t{7}) == int64_t{5}) && ((w & int64_t{31}) == int64_t{29})) {
      return xa_dwc_pk(int64_t{4}, int64_t{14}, int64_t{0});
    } else if (((op0 & int64_t{7}) == int64_t{7}) &&
      ((w & int64_t{31}) == int64_t{29}) &&
      al_truthy(xa_dwa_fp_writes_gpr_p(w))) {
      return xa_dwc_pk(int64_t{4}, int64_t{14}, int64_t{0});
    } else {
      if (al_shr(w, int64_t{16}) == int64_t{0}) {
        return xa_dwc_pk(int64_t{4}, int64_t{12}, int64_t{0});
      } else {
        return xa_dwc_pk(int64_t{4}, int64_t{0}, int64_t{0});
      }
    }
  }
}

/// Rewrite `ldp x29, x30, [sp], #16` (kind 20) to kind 22 when it immediately closes a straight-line
/// `stp x29, x30, [sp, #-16]!; bl <ext>; ldp x29, x30, [sp], #16` call bracket (such as `qs-chk`) with no internal
/// branch landing on the `bl` or `ldp`.
[[nodiscard]] AlVal xa_dwa_mark_call_brackets(auto evs, auto fnlen, auto tgts, auto acc) {
  if (al_is_null(evs)) {
    return al_reverse(acc);
  } else {
    const auto e0 = al_head(evs);
    const auto r1 = al_tail(evs);
    const auto e1 = al_if(al_is_pair(r1), [&]() { return al_head(r1); }, [&]() { return nullptr; });
    const auto r2 = al_if(al_is_pair(r1), [&]() { return al_tail(r1); }, [&]() { return nullptr; });
    const auto e2 = al_if(al_is_pair(r2), [&]() { return al_head(r2); }, [&]() { return nullptr; });
    const auto p0 = al_head(e0);
    const auto pk0 = al_tail(e0);
    if (al_is_pair(e1) &&
      al_is_pair(e2) &&
      (xa_dwc_pk_kind(pk0) == int64_t{19}) &&
      (xa_dwc_pk_arg(pk0) == int64_t{16}) &&
      (al_head(e1) == al_fx_add(p0, int64_t{4})) &&
      (xa_dwc_pk_kind(al_tail(e1)) == int64_t{18}) &&
      (xa_dwc_ev_target(e1, fnlen, true) < int64_t{0}) &&
      (!(al_truthy(xa_dwc_cs_target_in_p(tgts, al_fx_add(p0, int64_t{4}))))) &&
      (al_head(e2) == al_fx_add(p0, int64_t{8})) &&
      (xa_dwc_pk_kind(al_tail(e2)) == int64_t{20}) &&
      (xa_dwc_pk_arg(al_tail(e2)) == int64_t{16}) &&
      (!(al_truthy(xa_dwc_cs_target_in_p(tgts, al_fx_add(p0, int64_t{8})))))) {
      return xa_dwa_mark_call_brackets(
        al_tail(r2),
        fnlen,
        tgts,
        al_cons(al_cons(al_head(e2), xa_dwc_pk(int64_t{4}, int64_t{22}, int64_t{16})), al_cons(e1, al_cons(e0, acc)))
      );
    } else {
      return xa_dwa_mark_call_brackets(r1, fnlen, tgts, al_cons(e0, acc));
    }
  }
}

/// True for an AArch64 callee-saved GPR tracked in `.debug_frame` (x19..x28).
[[nodiscard]] AlVal xa_dwa_cs_reg_p(auto r) {
  return ((r >= int64_t{19}) && (r <= int64_t{28}));
}

/// True when every instruction in `[off, off + end)` leaves x19..x28 untouched and makes no calls (safe for
/// shrink-wrapped fast paths before `stp x29, x30, [sp, #-N]!`).
[[nodiscard]] AlVal xa_dwa_pre_clean_p(auto s, auto off, auto i, auto end) {
  if (i >= end) {
    return true;
  } else {
    const auto eff = xa_dwl_effect_a64(xa_dwa_word(s, al_fx_add(off, i)));
    const auto k = al_head(eff);
    if ((k == int64_t{3}) || (k == int64_t{4})) {
      return nullptr;
    } else if ((k == int64_t{1}) && (!((al_head(al_tail(eff)) & int64_t{536346624}) == int64_t{0}))) {
      return nullptr;
    } else if ((k == int64_t{2}) && al_truthy(xa_dwa_cs_reg_p(al_head(al_tail(eff))))) {
      return nullptr;
    } else {
      return xa_dwa_pre_clean_p(s, off, al_fx_add(i, int64_t{4}), end);
    }
  }
}

/// First prologue `stp x29, x30, [sp, #-N]!` event in `evs` with positive 8-byte-aligned frame push `N`
/// (skipping closed `stp; bl; ldp` call brackets marked with kind 22), or nil.
[[nodiscard]] AlVal xa_dwa_find_stp(auto evs) {
  if (al_is_null(evs)) {
    return nullptr;
  } else if (al_truthy([&]() -> AlVal {
    const auto pk = al_tail(al_head(evs));
    return ((xa_dwc_pk_kind(pk) == int64_t{19}) &&
      (xa_dwc_pk_arg(pk) > int64_t{0}) &&
      ((xa_dwc_pk_arg(pk) & int64_t{7}) == int64_t{0}));
  }())) {
    const auto r1 = al_tail(evs);
    const auto r2 = al_if(al_is_pair(r1), [&]() { return al_tail(r1); }, [&]() { return nullptr; });
    if (al_is_pair(r2) &&
      (xa_dwc_pk_kind(al_tail(al_head(r2))) == int64_t{22}) &&
      (al_head(al_head(r2)) == al_fx_add(al_head(al_head(evs)), int64_t{8}))) {
      return xa_dwa_find_stp(al_tail(r2));
    } else {
      return al_head(evs);
    }
  } else {
    return xa_dwa_find_stp(al_tail(evs));
  }
}

/// True when CFA slot `slot` already holds a recorded callee-saved register in `acc`.
[[nodiscard]] AlVal xa_dwa_cs_slot_used_p(auto acc, auto slot) {
  if (al_is_null(acc)) {
    return nullptr;
  } else if (al_tail(al_head(acc)) == slot) {
    return true;
  } else {
    return xa_dwa_cs_slot_used_p(al_tail(acc), slot);
  }
}

/// Record `(r . slot)` into `#(seen acc last-p)` when `r` is an unseen, unmodified x19..x28 register at a positive
/// 8-aligned slot; returns `'clobber` if the store overwrites an already-recorded save slot.
[[nodiscard]] AlVal xa_dwa_cs_rec(auto r, auto slot, auto p, auto dirty, auto st) {
  if (al_eq(st, al_sym("clobber"))) {
    return al_sym("clobber");
  } else {
    const auto seen = al_at_c<0>(st);
    const auto acc = al_at_c<1>(st);
    if (al_truthy(xa_dwa_cs_slot_used_p(acc, slot))) {
      return al_sym("clobber");
    } else if (al_truthy(xa_dwa_cs_reg_p(r)) &&
      (slot > int64_t{0}) &&
      ((slot & int64_t{7}) == int64_t{0}) &&
      ((seen & al_shl(int64_t{1}, r)) == int64_t{0}) &&
      ((dirty & al_shl(int64_t{1}, r)) == int64_t{0})) {
      return std::vector<AlVal>{(seen | al_shl(int64_t{1}, r)), al_cons(al_cons(r, slot), acc), p};
    } else {
      return st;
    }
  }
}

/// Try to record callee-saved GPR stores from one non-writeback `[x29]` or `[sp]` GPR store `w` at offset `p`
/// (including mixed pairs such as `stp x1, x25, [x29, #-48]`), returning updated state, `'clobber`, or nil.
[[nodiscard]] AlVal xa_dwa_cs_store(auto w, auto p, auto fp_d, auto sp_d, auto dirty, auto st) {
  const auto rt = (w & int64_t{31});
  const auto rt2 = (al_shr(w, int64_t{10}) & int64_t{31});
  if ((fp_d > int64_t{0}) && ((w & int64_t{4290773984LL}) == int64_t{2835350432LL})) {
    const auto doff = al_fx_mul(int64_t{8}, xa_dwa_sext((al_shr(w, int64_t{15}) & int64_t{127}), int64_t{7}));
    return xa_dwa_cs_rec(
      rt2,
      al_fx_sub(fp_d, al_fx_add(doff, int64_t{8})),
      p,
      dirty,
      xa_dwa_cs_rec(rt, al_fx_sub(fp_d, doff), p, dirty, st)
    );
  } else if ((fp_d > int64_t{0}) && ((w & int64_t{4292874208LL}) == int64_t{4160750496LL})) {
    return xa_dwa_cs_rec(
      rt,
      al_fx_sub(fp_d, xa_dwa_sext((al_shr(w, int64_t{12}) & int64_t{511}), int64_t{9})),
      p,
      dirty,
      st
    );
  } else if ((fp_d > int64_t{0}) && ((w & int64_t{4290773984LL}) == int64_t{4177527712LL})) {
    return xa_dwa_cs_rec(
      rt,
      al_fx_sub(fp_d, al_fx_mul(int64_t{8}, (al_shr(w, int64_t{10}) & int64_t{4095}))),
      p,
      dirty,
      st
    );
  } else if ((sp_d > int64_t{0}) && ((w & int64_t{4290773984LL}) == int64_t{2835350496LL})) {
    const auto doff = al_fx_mul(int64_t{8}, xa_dwa_sext((al_shr(w, int64_t{15}) & int64_t{127}), int64_t{7}));
    return xa_dwa_cs_rec(
      rt2,
      al_fx_sub(sp_d, al_fx_add(doff, int64_t{8})),
      p,
      dirty,
      xa_dwa_cs_rec(rt, al_fx_sub(sp_d, doff), p, dirty, st)
    );
  } else if ((sp_d > int64_t{0}) && ((w & int64_t{4290773984LL}) == int64_t{4177527776LL})) {
    return xa_dwa_cs_rec(
      rt,
      al_fx_sub(sp_d, al_fx_mul(int64_t{8}, (al_shr(w, int64_t{10}) & int64_t{4095}))),
      p,
      dirty,
      st
    );
  } else if ((sp_d > int64_t{0}) && ((w & int64_t{4292874208LL}) == int64_t{4160750560LL})) {
    return xa_dwa_cs_rec(
      rt,
      al_fx_sub(sp_d, xa_dwa_sext((al_shr(w, int64_t{12}) & int64_t{511}), int64_t{9})),
      p,
      dirty,
      st
    );
  } else {
    return nullptr;
  }
}

/// Walk up to `left` straight-line prologue instructions from offset `p` collecting callee-saved x19..x28 slot saves,
/// tracking `dirty` (x19..x28 bits overwritten so far) and stopping at any branch, call, unknown op, or frame change.
[[nodiscard]] AlVal xa_dwa_cs_walk(auto s, auto off, auto fnlen, auto p, auto fp_d, auto sp_d, auto tgts, auto left, auto dirty, auto st) {
  if ((p >= fnlen) || (left <= int64_t{0}) || al_truthy(xa_dwc_cs_target_in_p(tgts, p))) {
    if (al_is_null(al_at_c<1>(st))) {
      return nullptr;
    } else {
      return al_cons(al_reverse(al_at_c<1>(st)), al_at_c<2>(st));
    }
  } else {
    const auto w = xa_dwa_word(s, al_fx_add(off, p));
    const auto st1 = xa_dwa_cs_store(w, p, fp_d, sp_d, dirty, st);
    if (al_eq(st1, al_sym("clobber"))) {
      return nullptr;
    } else if (!al_is_null(st1)) {
      return xa_dwa_cs_walk(
        s,
        off,
        fnlen,
        al_fx_add(p, int64_t{4}),
        fp_d,
        sp_d,
        tgts,
        al_fx_sub(left, int64_t{1}),
        dirty,
        st1
      );
    } else if ((w & int64_t{4286579711LL}) == int64_t{3506439167LL}) {
      return xa_dwa_cs_walk(
        s,
        off,
        fnlen,
        al_fx_add(p, int64_t{4}),
        fp_d,
        al_if((sp_d < int64_t{0}), [&]() { return int64_t{-1}; }, [&]() { return al_fx_add(sp_d, xa_dwa_addsub_imm(w)); }),
        tgts,
        al_fx_sub(left, int64_t{1}),
        dirty,
        st
      );
    } else if ((w & int64_t{4286579711LL}) == int64_t{2432697343LL}) {
      const auto imm = xa_dwa_addsub_imm(w);
      return xa_dwa_cs_walk(
        s,
        off,
        fnlen,
        al_fx_add(p, int64_t{4}),
        fp_d,
        al_if((sp_d < imm), [&]() { return int64_t{-1}; }, [&]() { return al_fx_sub(sp_d, imm); }),
        tgts,
        al_fx_sub(left, int64_t{1}),
        dirty,
        st
      );
    } else if ((w & int64_t{4292871167LL}) == int64_t{3407873023LL}) {
      return xa_dwa_cs_walk(
        s,
        off,
        fnlen,
        al_fx_add(p, int64_t{4}),
        fp_d,
        int64_t{-1},
        tgts,
        al_fx_sub(left, int64_t{1}),
        dirty,
        st
      );
    } else {
      const auto pk = xa_dwa_decode(s, al_fx_add(off, p), al_fx_add(off, fnlen));
      const auto eff = al_if((xa_dwc_pk_kind(pk) == int64_t{0}), [&]() { return xa_dwl_effect_a64(w); }, [&]() { return al_list(int64_t{4}); });
      const auto ek = al_head(eff);
      if ((ek == int64_t{0}) || (ek == int64_t{3}) || (ek == int64_t{4})) {
        if (al_is_null(al_at_c<1>(st))) {
          return nullptr;
        } else {
          return al_cons(al_reverse(al_at_c<1>(st)), al_at_c<2>(st));
        }
      } else {
        const auto wmask = al_if((ek == int64_t{1}), [&]() { return al_head(al_tail(eff)); }, [&]() { return xa_dwl_a64_bit(al_head(al_tail(eff))); });
        if (!((wmask & int64_t{536870912}) == int64_t{0})) {
          if (al_is_null(al_at_c<1>(st))) {
            return nullptr;
          } else {
            return al_cons(al_reverse(al_at_c<1>(st)), al_at_c<2>(st));
          }
        } else {
          return xa_dwa_cs_walk(
            s,
            off,
            fnlen,
            al_fx_add(p, int64_t{4}),
            fp_d,
            sp_d,
            tgts,
            al_fx_sub(left, int64_t{1}),
            (dirty | (wmask & int64_t{536346624})),
            st
          );
        }
      }
    }
  }
}

/// Scan an AArch64 function `[off, off+fnlen)` for prologue callee-saved x19..x28 saves: `(saves . completing-offset)`
/// or nil when none exist or the prologue is unsafe.
[[nodiscard]] AlVal xa_dwa_cs_scan(auto s, auto off, auto fnlen, auto evs, auto tgts) {
  const auto stp = xa_dwa_find_stp(evs);
  if (al_is_null(stp)) {
    return nullptr;
  } else {
    const auto p0 = al_head(stp);
    const auto n = xa_dwc_pk_arg(al_tail(stp));
    if (!(al_truthy(xa_dwa_pre_clean_p(s, off, int64_t{0}, p0)))) {
      return nullptr;
    } else {
      const auto p1 = al_fx_add(p0, int64_t{4});
      const auto has_fp = ((p1 < fnlen) &&
        (!(al_truthy(xa_dwc_cs_target_in_p(tgts, p1)))) &&
        (xa_dwa_word(s, al_fx_add(off, p1)) == int64_t{2432697341LL}));
      return xa_dwa_cs_walk(
        s,
        off,
        fnlen,
        al_if(al_truthy(has_fp), [&]() { return al_fx_add(p0, int64_t{8}); }, [&]() { return p1; }),
        al_if(al_truthy(has_fp), [&]() { return n; }, [&]() { return int64_t{-1}; }),
        n,
        tgts,
        int64_t{48},
        int64_t{0},
        std::vector<AlVal>{int64_t{0}, nullptr, int64_t{-1}}
      );
    }
  }
}

/// Insert the synthetic kind-21 event at offset `p` (completing the AArch64 callee-saved set) in ascending offset order.
[[nodiscard]] AlVal xa_dwa_cs_mark(auto evs, auto p, auto acc) {
  if (al_is_null(evs)) {
    return al_reverse(al_cons(al_cons(p, xa_dwc_pk(int64_t{4}, int64_t{21}, int64_t{0})), acc));
  } else if (al_head(al_head(evs)) == p) {
    return xa_obj_wasm_bs(
      al_cons(al_cons(p, xa_dwc_pk(int64_t{4}, int64_t{21}, int64_t{0})), acc),
      al_tail(evs)
    );
  } else if (al_head(al_head(evs)) > p) {
    return xa_obj_wasm_bs(
      al_cons(al_cons(p, xa_dwc_pk(int64_t{4}, int64_t{21}, int64_t{0})), acc),
      evs
    );
  } else {
    return xa_dwa_cs_mark(al_tail(evs), p, al_cons(al_head(evs), acc));
  }
}

/// Scan AArch64 `[off + p, off + fnlen)` for the C-ABI trampoline prologue `sub sp, sp, #frame_sz` (`frame_sz >= 416`)
/// followed by sequential `stp`/`str` saves of x29, x30, x19..x28 and d8..d15. Returns `#(p frame-sz saves)` or nil.
[[nodiscard]] AlVal xa_dwa_ffi_find_pro(auto s, auto off, auto fnlen, auto p) {
  if (al_fx_add(p, int64_t{44}) > fnlen) {
    return nullptr;
  } else {
    const auto w = xa_dwa_word(s, al_fx_add(off, p));
    if ((w & int64_t{4286579711LL}) == int64_t{3506439167LL}) {
      const auto fsz = xa_dwa_addsub_imm(w);
      if ((fsz >= int64_t{416}) && ((fsz & int64_t{15}) == int64_t{0})) {
        const auto sv = xa_dwa_ffi_scan_saves(
          s,
          off,
          fnlen,
          al_fx_add(p, int64_t{4}),
          fsz,
          int64_t{0},
          int64_t{0},
          nullptr
        );
        if (!al_is_null(sv)) {
          return std::vector<AlVal>{p, fsz, sv};
        } else {
          return xa_dwa_ffi_find_pro(s, off, fnlen, al_fx_add(p, int64_t{4}));
        }
      } else {
        return xa_dwa_ffi_find_pro(s, off, fnlen, al_fx_add(p, int64_t{4}));
      }
    } else {
      return xa_dwa_ffi_find_pro(s, off, fnlen, al_fx_add(p, int64_t{4}));
    }
  }
}

/// True when `r` is a C callee-saved AArch64 GPR (`x19..x28`, `x29`, `x30`).
[[nodiscard]] AlVal xa_dwa_ffi_gpr_p(auto r) {
  return ((r >= int64_t{19}) && (r <= int64_t{30}));
}

/// True when `r` is a C callee-saved AArch64 FPR (`d8..d15`).
[[nodiscard]] AlVal xa_dwa_ffi_fpr_p(auto r) {
  return ((r >= int64_t{8}) && (r <= int64_t{15}));
}

/// Collect sequential 64-bit `stp`/`str` saves of C callee-saved regs (`x19..x30`, `d8..d15`) into `[sp, #off]`.
/// Returns ascending `(after-off . (dwreg . cfa-slot))` list once all 12 GPRs and 8 FPRs are seen, else nil.
[[nodiscard]] AlVal xa_dwa_ffi_scan_saves(auto s, auto off, auto fnlen, auto p, auto fsz, auto gmask, auto fmask, auto acc) {
  if ((gmask == int64_t{4095}) && (fmask == int64_t{255})) {
    return al_reverse(acc);
  } else if (al_fx_add(p, int64_t{4}) >= fnlen) {
    return nullptr;
  } else {
    const auto w = xa_dwa_word(s, al_fx_add(off, p));
    const auto hi = (w & int64_t{4290773984LL});
    const auto rt = (w & int64_t{31});
    const auto rt2 = (al_shr(w, int64_t{10}) & int64_t{31});
    const auto p1 = al_fx_add(p, int64_t{4});
    if ((hi == int64_t{2835350496LL}) &&
      al_truthy(xa_dwa_ffi_gpr_p(rt)) &&
      al_truthy(xa_dwa_ffi_gpr_p(rt2))) {
      const auto so = al_fx_mul(int64_t{8}, xa_dwa_sext((al_shr(w, int64_t{15}) & int64_t{127}), int64_t{7}));
      const auto s1 = al_fx_sub(fsz, so);
      const auto s2 = al_fx_sub(fsz, al_fx_add(so, int64_t{8}));
      if ((so >= int64_t{0}) && (s2 > int64_t{0}) && ((s1 & int64_t{7}) == int64_t{0})) {
        return xa_dwa_ffi_scan_saves(
          s,
          off,
          fnlen,
          p1,
          fsz,
          (gmask | (al_shl(int64_t{1}, al_fx_sub(rt, int64_t{19})) | al_shl(int64_t{1}, al_fx_sub(rt2, int64_t{19})))),
          fmask,
          al_cons(al_cons(p1, al_cons(rt2, s2)), al_cons(al_cons(p1, al_cons(rt, s1)), acc))
        );
      } else {
        return nullptr;
      }
    } else if ((hi == int64_t{1828717536}) &&
      al_truthy(xa_dwa_ffi_fpr_p(rt)) &&
      al_truthy(xa_dwa_ffi_fpr_p(rt2))) {
      const auto so = al_fx_mul(int64_t{8}, xa_dwa_sext((al_shr(w, int64_t{15}) & int64_t{127}), int64_t{7}));
      const auto s1 = al_fx_sub(fsz, so);
      const auto s2 = al_fx_sub(fsz, al_fx_add(so, int64_t{8}));
      if ((so >= int64_t{0}) && (s2 > int64_t{0}) && ((s1 & int64_t{7}) == int64_t{0})) {
        return xa_dwa_ffi_scan_saves(
          s,
          off,
          fnlen,
          p1,
          fsz,
          gmask,
          (fmask | (al_shl(int64_t{1}, al_fx_sub(rt, int64_t{8})) | al_shl(int64_t{1}, al_fx_sub(rt2, int64_t{8})))),
          al_cons(al_cons(p1, al_cons(al_fx_add(int64_t{64}, rt2), s2)), al_cons(al_cons(p1, al_cons(al_fx_add(int64_t{64}, rt), s1)), acc))
        );
      } else {
        return nullptr;
      }
    } else if ((hi == int64_t{4177527776LL}) && al_truthy(xa_dwa_ffi_gpr_p(rt))) {
      const auto slot = al_fx_sub(fsz, al_fx_mul(int64_t{8}, (al_shr(w, int64_t{10}) & int64_t{4095})));
      if ((slot > int64_t{0}) && ((slot & int64_t{7}) == int64_t{0})) {
        return xa_dwa_ffi_scan_saves(
          s,
          off,
          fnlen,
          p1,
          fsz,
          (gmask | al_shl(int64_t{1}, al_fx_sub(rt, int64_t{19}))),
          fmask,
          al_cons(al_cons(p1, al_cons(rt, slot)), acc)
        );
      } else {
        return nullptr;
      }
    } else if ((hi == int64_t{4244636640LL}) && al_truthy(xa_dwa_ffi_fpr_p(rt))) {
      const auto slot = al_fx_sub(fsz, al_fx_mul(int64_t{8}, (al_shr(w, int64_t{10}) & int64_t{4095})));
      if ((slot > int64_t{0}) && ((slot & int64_t{7}) == int64_t{0})) {
        return xa_dwa_ffi_scan_saves(
          s,
          off,
          fnlen,
          p1,
          fsz,
          gmask,
          (fmask | al_shl(int64_t{1}, al_fx_sub(rt, int64_t{8}))),
          al_cons(al_cons(p1, al_cons(al_fx_add(int64_t{64}, rt), slot)), acc)
        );
      } else {
        return nullptr;
      }
    } else {
      return nullptr;
    }
  }
}

/// Scan backward from `p` (just before `add sp, sp, #fsz; ret`) for sequential `ldp`/`ldr` restores from `[sp, #off]`.
/// Returns ascending `(after-off . dwreg)` list or nil.
[[nodiscard]] AlVal xa_dwa_ffi_scan_loads(auto s, auto off, auto p, auto acc) {
  if (p < int64_t{0}) {
    return acc;
  } else {
    const auto w = xa_dwa_word(s, al_fx_add(off, p));
    const auto hi = (w & int64_t{4290773984LL});
    const auto rt = (w & int64_t{31});
    const auto rt2 = (al_shr(w, int64_t{10}) & int64_t{31});
    const auto p1 = al_fx_add(p, int64_t{4});
    if ((hi == int64_t{2839544800LL}) &&
      al_truthy(xa_dwa_ffi_gpr_p(rt)) &&
      al_truthy(xa_dwa_ffi_gpr_p(rt2))) {
      return xa_dwa_ffi_scan_loads(
        s,
        off,
        al_fx_sub(p, int64_t{4}),
        al_cons(al_cons(p1, rt), al_cons(al_cons(p1, rt2), acc))
      );
    } else if ((hi == int64_t{1832911840}) &&
      al_truthy(xa_dwa_ffi_fpr_p(rt)) &&
      al_truthy(xa_dwa_ffi_fpr_p(rt2))) {
      return xa_dwa_ffi_scan_loads(
        s,
        off,
        al_fx_sub(p, int64_t{4}),
        al_cons(al_cons(p1, al_fx_add(int64_t{64}, rt)), al_cons(al_cons(p1, al_fx_add(int64_t{64}, rt2)), acc))
      );
    } else if ((hi == int64_t{4181722080LL}) && al_truthy(xa_dwa_ffi_gpr_p(rt))) {
      return xa_dwa_ffi_scan_loads(s, off, al_fx_sub(p, int64_t{4}), al_cons(al_cons(p1, rt), acc));
    } else if ((hi == int64_t{4248830944LL}) && al_truthy(xa_dwa_ffi_fpr_p(rt))) {
      return xa_dwa_ffi_scan_loads(
        s,
        off,
        al_fx_sub(p, int64_t{4}),
        al_cons(al_cons(p1, al_fx_add(int64_t{64}, rt)), acc)
      );
    } else {
      return acc;
    }
  }
}

/// Emit `DW_CFA_offset` (reg < 64) or `DW_CFA_offset_extended` (reg >= 64) onto reversed `ops`.
[[nodiscard]] AlVal xa_dwa_ffi_emit_off(auto r, auto slot, auto ops) {
  const auto f = al_fx_div(slot, int64_t{8});
  if (r < int64_t{64}) {
    return xa_dwc_uleb(f, al_cons((int64_t{128} | r), ops));
  } else {
    return xa_dwc_uleb(f, xa_dwc_uleb(r, al_cons(int64_t{5}, ops)));
  }
}

/// Emit `DW_CFA_restore` (reg < 64) or `DW_CFA_restore_extended` (reg >= 64) onto reversed `ops`.
[[nodiscard]] AlVal xa_dwa_ffi_emit_res(auto r, auto ops) {
  if (r < int64_t{64}) {
    return al_cons((int64_t{192} | r), ops);
  } else {
    return xa_dwc_uleb(r, al_cons(int64_t{6}, ops));
  }
}

/// Emit save rows `(off . (dwreg . slot))` onto `(loc . ops)`.
[[nodiscard]] AlVal xa_dwa_ffi_emit_saves(auto saves, auto loc, auto ops) {
  if (al_is_null(saves)) {
    return al_cons(loc, ops);
  } else {
    const auto sv = al_head(saves);
    const auto p = al_head(sv);
    const auto ops1 = xa_dwa_ffi_emit_off(
      al_head(al_tail(sv)),
      al_tail(al_tail(sv)),
      xa_dwc_emit_advance(al_shr(al_fx_sub(p, loc), int64_t{2}), ops)
    );
    return xa_dwa_ffi_emit_saves(al_tail(saves), p, ops1);
  }
}

/// Emit restore rows `(off . dwreg)` onto `(loc . ops)`.
[[nodiscard]] AlVal xa_dwa_ffi_emit_loads(auto loads, auto loc, auto ops) {
  if (al_is_null(loads)) {
    return al_cons(loc, ops);
  } else {
    const auto ld = al_head(loads);
    const auto p = al_head(ld);
    const auto ops1 = xa_dwa_ffi_emit_res(
      al_tail(ld),
      xa_dwc_emit_advance(al_shr(al_fx_sub(p, loc), int64_t{2}), ops)
    );
    return xa_dwa_ffi_emit_loads(al_tail(loads), p, ops1);
  }
}

/// Reversed CFI instructions for an AArch64 `export-c` / `ffi-callback` wrapper `[off, off+fnlen)`, or nil if not one.
[[nodiscard]] AlVal xa_dwa_ffi_fn_ops(auto s, auto off, auto fnlen) {
  if ((fnlen < int64_t{96}) || (!((fnlen & int64_t{3}) == int64_t{0}))) {
    return nullptr;
  } else {
    const auto pro = xa_dwa_ffi_find_pro(s, off, fnlen, int64_t{0});
    if (al_is_null(pro)) {
      return nullptr;
    } else {
      const auto p0 = al_at_c<0>(pro);
      const auto fsz = al_at_c<1>(pro);
      const auto saves = al_at_c<2>(pro);
      const auto add_p = al_fx_sub(fnlen, int64_t{8});
      const auto w_add = xa_dwa_word(s, al_fx_add(off, add_p));
      const auto w_ret = xa_dwa_word(s, al_fx_add(off, al_fx_sub(fnlen, int64_t{4})));
      const auto epi_ok = ((w_ret == int64_t{3596551104LL}) &&
        ((w_add & int64_t{4286579711LL}) == int64_t{2432697343LL}) &&
        (xa_dwa_addsub_imm(w_add) == fsz));
      const auto loads = al_if(al_truthy(epi_ok), [&]() { return xa_dwa_ffi_scan_loads(s, off, al_fx_sub(add_p, int64_t{4}), nullptr); }, [&]() { return nullptr; });
      if (al_is_null(loads)) {
        return nullptr;
      } else {
        const auto p1 = al_fx_add(p0, int64_t{4});
        const auto o0 = xa_dwc_uleb(
          fsz,
          al_cons(int64_t{14}, xa_dwc_emit_advance(al_shr(p1, int64_t{2}), nullptr))
        );
        const auto r1 = xa_dwa_ffi_emit_saves(saves, p1, o0);
        const auto p_end = al_fx_add(add_p, int64_t{4});
        if (al_head(al_head(loads)) < al_head(r1)) {
          return nullptr;
        } else {
          const auto r2 = xa_dwa_ffi_emit_loads(loads, al_head(r1), al_tail(r1));
          if (p_end < al_head(r2)) {
            return nullptr;
          } else {
            return xa_dwc_uleb(
              int64_t{0},
              al_cons(int64_t{14}, xa_dwc_emit_advance(al_shr(al_fx_sub(p_end, al_head(r2)), int64_t{2}), al_tail(r2)))
            );
          }
        }
      }
    }
  }
}

/// Final link of every AArch64 static ELF: an ordinary build gets `xa-be-a64-link-runtime-packed` unchanged; a module
/// flagged `:dbg` gets `#(xa-dwarf-capture parts funs ftypes dbg-ctx)` instead, matching the x86-64 finisher's shape.
[[nodiscard]] AlVal xa_dwarf_a64_link(auto cmod, auto code_chunks, auto rt_data, auto udata, auto jit_note_p) {
  if (al_is_null(xa_cmod_xcmdbg(cmod))) {
    return xa_be_a64_link_runtime_packed(code_chunks, rt_data, udata, jit_note_p);
  } else {
    return std::vector<AlVal>{
      al_sym("xa-dwarf-capture"),
      xa_be_a64_link_runtime_parts(code_chunks, rt_data, udata, jit_note_p),
      xa_cmod_xcmfuns(cmod),
      [&]() -> AlVal {
        const auto tt = xa_cmod_typtbl(cmod);
        if (al_is_pair(tt)) {
          return al_head(tt);
        } else {
          return nullptr;
        }
      }(),
      xa_cmod_xcmdbg(cmod),
    };
  }
}

/// `-g` twin of `xa-compile-air-a64-to-elf-full-prof`: compiles exactly as it does with the module flagged `:dbg`, then
/// appends DWARF 4 debug info, statement lines, formal parameters, AArch64 CFI (including callee-saved x19..x28) and a
/// symbol table to the unchanged image (`dbg` as for `xa-compile-air-m4b-elf-dbg`). Returns the finished ELF bytes.
// effects: (!jit !io !fs-ro !try)
[[nodiscard]] AlVal xa_compile_air_a64_elf_dbg(auto forms, auto caps_str, auto shk, auto prof, auto pure, auto o2, auto contracts, auto trace_fn, auto dbg) {
  const auto cmod0 = xa_be_a64_cmod_with_dotprod(
    xa_be_a64_cmod_with_lse(
      xa_air_prep_cmod_opts(forms, caps_str, shk, prof, pure, o2, contracts, trace_fn, true),
      xa_be_a64_cli_lse_p()
    ),
    xa_be_a64_cli_dotprod_p()
  );
  const auto cap = xa_be_a64_build_elf_from_cmod(
    xa_cmod_upd(cmod0, al_sym(":dbg"), xa_dws_ctx(al_nth(int64_t{1}, dbg))),
    prof
  );
  if (al_is_vec(cap) && al_eq(al_at_c<0>(cap), al_sym("xa-dwarf-capture"))) {
    return xa_dwarf_elf_from_capture(cap, dbg, true);
  } else {
    throw std::runtime_error(al_str("-g: internal error: the AArch64 pipeline dropped the debug-info request"));
  }
}

