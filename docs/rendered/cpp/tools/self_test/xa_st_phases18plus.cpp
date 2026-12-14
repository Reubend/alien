// [Alien pure view (cpp) | 136 fns, 0 structs | 68 effectful]
// effects: sys-exec=29, spawn=1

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

template <typename M = void>
struct AlPid {
  int64_t id{};
  AlPid() = default;
  AlPid(int64_t v) : id(v) {}
  template <typename U, std::enable_if_t<!std::is_same_v<U, M> && (std::is_void_v<U> || std::is_void_v<M>), int> = 0>
  AlPid(const AlPid<U>& o) : id(o.id) {}
  operator int64_t() const { return id; }
  bool operator==(const AlPid&) const = default;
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
template <typename M, typename K> inline auto al_del(const M& m, const K& k) {
  using DM = std::decay_t<M>;
  if constexpr (requires { typename DM::key_type; typename DM::mapped_type; }) {
    DM r = m; r.erase(static_cast<typename DM::key_type>(k)); return r;
  } else if constexpr (std::is_same_v<DM, AlVal>) {
    if (const auto* mp = m.template try_as<std::unordered_map<AlVal, AlVal>>()) return al_del(*mp, k);
    return AlMap{};
  } else { (void)m; (void)k; return AlMap{}; }
}
inline AlVal al_recv() { return nullptr; }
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
inline int64_t al_string_find(const std::string& s, const std::string& pat, int64_t start) {
  if (start < 0 || static_cast<std::size_t>(start) > s.size()) return -1;
  const auto pos = s.find(pat, static_cast<std::size_t>(start));
  return pos == std::string::npos ? -1 : static_cast<int64_t>(pos);
}
inline AlVal al_print(const AlVal&) { return nullptr; }
template <typename F> inline std::vector<AlVal> al_try(F&& fn) { return {AlVal(fn())}; }
inline std::string al_read_file(const std::string&) { return {}; }
inline AlVal al_write_file(const std::string&, const std::string&) { return nullptr; }
inline std::vector<AlVal> al_sys_exec(const AlVal&, const std::string&) { return {}; }
inline int64_t al_sys_time_ns() { return 0; }
inline AlVal al_sys_stat(const std::string&) { return nullptr; }
inline int64_t al_sys_mkdir(const std::string&) { return 0; }
inline AlPid<> al_self() { return 0; }
template <typename... Args> inline AlPid<> al_spawn(Args&&...) { return 0; }
inline AlVal al_send(const AlVal&, const AlVal&) { return nullptr; }
inline AlVal al_monitor(const AlVal&) { return nullptr; }

[[nodiscard]] AlVal xat_check_frontend_evalfast(auto cli_bin, auto comp, auto td);
[[nodiscard]] AlVal xat_p21_xao_body_labels(auto cfg, auto td);
[[nodiscard]] AlVal xat_p21_xao_and_lib_macros_run(auto cfg, auto td);
[[nodiscard]] AlVal xat_p21_audit_regressions_run(auto dm, auto cfg, auto td);
[[nodiscard]] AlVal xat_p21_audit2_regressions_run(auto dm, auto cfg, auto td);
[[nodiscard]] AlVal xat_str_lt(auto a, auto b);
[[nodiscard]] AlVal xat_rg_has(auto modes, auto m);
[[nodiscard]] AlVal xat_last_slash(auto s, auto i);
[[nodiscard]] AlVal xat_rg_ensure_selftest(auto cfg, auto comp, auto specs, auto td);

/// Phase 18A: verify generic `data`/`struct` parity and 5 static type-parameter/unification error rejections.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_check_p17a(auto cli_bin, auto comp, auto td) {
  return xat_bind_err(
    ep(gc),
    xat_p14_check_parity(
      comp,
      td,
      "p17a_gen",
      xat_p17a_src(),
      "p17a-run",
      "(0 42 -1 3 7 \"hi\")",
      true,
      "Phase17A-generics"
    ),
    xat_check_cli_rejects_loop(
      cli_bin,
      comp,
      td,
      al_list(
        al_list(
          "p17a_rej_arity",
          "(data (Option a) (None) (Some (val a)))\n(def f ((x (Option i64 str))) 1)\n",
          nullptr,
          al_list("Type error", "expects 1 type argument"),
          "Phase17A-rej-arity"
        ),
        al_list(
          "p17a_rej_unify",
          "(data (Option a) (None) (Some (val a)))\n(def f () -> (Option i64) (Some \"hi\"))\n",
          nullptr,
          al_list("Type error", "expected"),
          "Phase17A-rej-unify"
        ),
        al_list(
          "p17a_rej_duptp",
          "(data (Dup a a) (Mk (x a)))\n",
          nullptr,
          al_list("Type error", "duplicate type parameter"),
          "Phase17A-rej-dup-tparam"
        ),
        al_list(
          "p17a_rej_primtp",
          "(struct (Bad i64) (x i64))\n",
          nullptr,
          al_list("Type error", "invalid type parameter"),
          "Phase17A-rej-prim-tparam"
        ),
        al_list(
          "p17a_rej_unann_helper",
          "(data (Option a) (None) (Some (val a)))\n(def mk () (Some \"bad\"))\n(def take-o ((x (Option i64))) -> i64 1)\n(def main () (take-o (mk)))\n",
          nullptr,
          al_list("Type error"),
          "Phase17A-rej-unann-helper"
        )
      )
    )
  );
}

/// Check whether a usable `lean` binary is present on the host.
// effects: !exec
[[nodiscard]] AlVal xat_has_lean_p() {
  return (!(al_equal(xat_lean_path(), "")));
}

/// Phase 18B: verify inline parameter/return refinements at -O1/-O2/`--check-contracts` and (when Lean is installed) 8 `--verify` proof checks.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_check_p17b(auto cli_bin, auto comp, auto td) {
  const auto b_o1 = xat_path_join(td, "p17b_o1_elf");
  const auto b_o2 = xat_path_join(td, "p17b_o2_elf");
  const auto b_chk = xat_path_join(td, "p17b_chk_elf");
  const auto b_chk1 = xat_path_join(td, "p17b_chk1_elf");
  const auto lp_vok = xat_put_file(
    td,
    "p17b_v_inline_ok.aln",
    "(def pos-inc ((x i64 (>= x 0))) -> (i64 (> result 0)) (+ x 1))\n"
  );
  const auto lp_vbad_ret = xat_put_file(
    td,
    "p17b_v_inline_bad.aln",
    "(def bad-inc ((x i64 (>= x 0))) -> (i64 (> result 100)) (+ x 1))\n"
  );
  const auto lp_vbad_i32 = xat_put_file(
    td,
    "p17b_v_bad_i32.aln",
    "(def bad-i32 ((v i32-vec)) -> i64 (ensures (= result 0)) (i32-vec-ref v 999))\n"
  );
  const auto lp_vbad_u8f = xat_put_file(
    td,
    "p17b_v_bad_u8f.aln",
    "(def bad-u8f ((v u8-vec)) -> i64 (ensures (>= result -1)) (u8-vec-find v 1 999))\n"
  );
  const auto lp_vbad_bm = xat_put_file(
    td,
    "p17b_v_bad_bm.aln",
    "(def bad-bm ((b bool) (x i64)) -> bool (ensures (= result nil)) (match b (t :when (> x 0) t) (nil :when (> x 0) nil)))\n"
  );
  const auto lp_vbad_parlet = xat_put_file(
    td,
    "p17b_v_parlet.aln",
    "(def bad-parlet ((v i32-vec) (w i32-vec) (n i64)) -> i64 (requires (= (i32-vec-len v) n) (> n 0)) (ensures (= result 0)) (let ((v w) (m (i32-vec-len v))) (i32-vec-ref v 0)))\n"
  );
  const auto lp_vbad_ort = xat_put_file(
    td,
    "p17b_v_ort.aln",
    "(data OptR2 (NoneR2) (SomeR2 (v i64)))\n(def bad-ort ((x OptR2)) -> i64 (ensures (= result 1)) (match x ((or NoneR2 t) 1)))\n"
  );
  const auto lp_vbad_io = xat_put_file(
    td,
    "p17b_v_io_skip.aln",
    "(def u-skip (x) (ensures (> result 0)) (+ x 1))\n"
  );
  const auto lp_vbad_json2 = xat_put_file(
    td,
    "p17b_v_json2.aln",
    "(def ok-first ((x i64 (>= x 0))) -> (i64 (>= result 0)) x)\n(def bad-second ((x i64 (>= x 0))) -> (i64 (> result 0)) x)\n"
  );
  const auto lp = xat_put_file(
    td,
    "p17b_ref.aln",
    al_string_join(al_list(
      "(struct p17pt (x i64))",
      "(def p17-safe-at ((v vec) (i i64 (and (>= i 0) (< i (vec-len v))))) -> (i64 (>= result 0))",
      "  (vec-ref v i))",
      "(def p17-clamp ((x i64 (>= x 0))) -> (i64 (>= result 10))",
      "  (if (< x 100) x 100))",
      "(def p17-mkpt ((x i64)) -> (p17pt (> (p17pt-x result) 0))",
      "  (make-p17pt x))",
      "(def p17-nonempty ((x i64)) -> (list (pairp result))",
      "  (if (> x 0) (list x) nil))",
      "(def p17-patch-u8 ((buf !u8-vec) (idx i64) (b i64)) -> i64",
      "  (requires (and (>= idx 0) (< idx (u8-vec-len buf)) (>= b 0) (<= b 255)))",
      "  (ensures (= result (u8-vec-len buf)))",
      "  (u8-vec-len (u8-vec-set buf idx b)))",
      "(def p17-bump-u ((v !i64-vec)) -> !i64-vec",
      "  (requires (> (i64-vec-len v) 0))",
      "  (ensures (= (i64-vec-ref result 0) (+ (i64-vec-ref v 0) 1)))",
      "  (i64-vec-set v 0 (+ (i64-vec-ref v 0) 1)))",
      "(def p17-bump-u-guard ((v !i64-vec)) -> !i64-vec",
      "  (ensures (or (<= (i64-vec-len v) 0) (= (i64-vec-ref result 0) (+ (i64-vec-ref v 0) 1))))",
      "  (if (<= (i64-vec-len v) 0) v (i64-vec-set v 0 (+ (i64-vec-ref v 0) 1))))",
      "(def p17-bump-u-buggy ((v !i64-vec)) -> !i64-vec",
      "  (requires (> (i64-vec-len v) 0))",
      "  (ensures (= (i64-vec-ref result 0) (+ (i64-vec-ref v 0) 1)))",
      "  (i64-vec-set v 0 (+ (i64-vec-ref v 0) 2)))",
      "(def p17b-ok () (list (p17-safe-at (vec 10 20 30) 1) (p17-clamp 25) (p17pt-x (p17-mkpt 9)) (p17-nonempty 4)))",
      "(def p17b-uniq-ok () (let* ((n (p17-patch-u8 (u8-vec-from-list '(10 20 30)) 1 99)) ((v1 !i64-vec) (p17-bump-u (i64-vec-make 4 10))) ((v2 !i64-vec) (p17-bump-u-guard (i64-vec-make 0 0))) ((v3 !i64-vec) (p17-bump-u-guard (i64-vec-make 2 20)))) (list n (i64-vec-ref v1 0) (i64-vec-len v2) (i64-vec-ref v3 0))))",
      "(def p17b-bad-param () (p17-safe-at (vec 10 20) 5))",
      "(def p17b-bad-ret () (p17-clamp 5))",
      "(def p17b-bad-mkpt () (p17-mkpt -1))",
      "(def p17b-bad-nonempty () (p17-nonempty 0))",
      "(def p17b-bad-uniq-ens () (i64-vec-ref (p17-bump-u-buggy (i64-vec-make 4 10)) 0))"
    ), "\n")
  );
  const auto lp_badv = xat_put_file(
    td,
    "p17b_bad_verify.aln",
    "(def p17b-badv ((x i64)) -> i64 !io\n  (ensures (> result 0))\n  0)\n"
  );
  return al_or(
    xat_checks(
      _ok(
        cli_bin("--compiler", comp, "--file", lp, "-O1", "--bin", b_o1),
        "Built"(),
        "Phase17B build -O1"
      ),
      _ok(
        cli_bin("--compiler", comp, "--file", lp, "-O2", "--bin", b_o2),
        "Built"(),
        "Phase17B build -O2"
      ),
      _ok(
        cli_bin("--compiler", comp, "--file", lp, "-O1", "--check-contracts", "--bin", b_chk1),
        "Built"(),
        "Phase17B build -O1 --check-contracts"
      ),
      _ok(
        cli_bin("--compiler", comp, "--file", lp, "-O2", "--check-contracts", "--bin", b_chk),
        "Built"(),
        "Phase17B build -O2 --check-contracts"
      ),
      _fail(
        cli_bin("--compiler", comp, "--file", lp_badv, "--verify"),
        "error"(),
        "Phase17B --verify !io+ensures fail-closed"
      )
    ),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto e_rt = xat_checks(
          xat_call_ok(b_o1, "p17b-ok", "(20 25 9 (4))", "Phase17B valid -O1"),
          xat_call_ok(b_o2, "p17b-ok", "(20 25 9 (4))", "Phase17B valid -O2"),
          xat_call_ok(b_chk, "p17b-ok", "(20 25 9 (4))", "Phase17B valid --check-contracts"),
          xat_call_ok(
            b_chk1,
            "p17b-uniq-ok",
            "(3 11 0 21)",
            "Phase17B unique+ensures -O1 --check-contracts"
          ),
          xat_call_ok(
            b_chk,
            "p17b-uniq-ok",
            "(3 11 0 21)",
            "Phase17B unique+ensures -O2 --check-contracts"
          ),
          _fail(
            b_chk1("--call", "p17b-bad-uniq-ens"),
            ("Contract violation")("ensures"),
            "Phase17B unique+ensures -O1 violation trap"
          ),
          _fail(
            b_chk("--call", "p17b-bad-uniq-ens"),
            ("Contract violation")("ensures"),
            "Phase17B unique+ensures -O2 violation trap"
          ),
          xat_call_ok(b_o2, "p17b-bad-ret", "5", "Phase17B unchecked bad-ret"),
          _fail(
            b_chk("--call", "p17b-bad-param"),
            ("Contract violation")("requires"),
            "Phase17B checked param trap"
          ),
          _fail(
            b_chk("--call", "p17b-bad-ret"),
            ("Contract violation")("ensures"),
            "Phase17B checked ret trap"
          ),
          _fail(
            b_chk("--call", "p17b-bad-mkpt"),
            ("Contract violation")("ensures"),
            "Phase17B checked struct ret trap"
          ),
          _fail(
            b_chk("--call", "p17b-bad-nonempty"),
            ("Contract violation")("ensures"),
            "Phase17B checked list ret trap"
          ),
          _fail(
            b_o1("--call", "p17b-bad-param"),
            ("Index out of bounds")(),
            "Phase17B unchecked -O1 retains OOB"
          ),
          _fail(
            b_o2("--call", "p17b-bad-param"),
            ("Index out of bounds")(),
            "Phase17B unchecked -O2 retains OOB"
          )
        );
        if (!al_is_null(e_rt)) {
          return e_rt;
        } else if (!((!(al_truthy(xat_lean_skip("Phase17B --verify refinement checks (7)", td)))) &&
          (al_truthy(xat_stat_exists(xat_path_join(xat_dirname(cli_bin), "alien-lean"))) ||
            al_truthy(xat_stat_exists("build/alien-lean"))))) {
          return nullptr;
        } else {
          return xat_checks(
            _ok(
              cli_bin("--verify", "--file", lp_vok, "--json"),
              "\"ok\":true"("\"stage\":\"verify\"", "\"contracts\":1,", "\"theorems\":1,", "\"sorry\":0", "\"lean_exit\":0"),
              "Phase17B --verify inline-refinement ok"
            ),
            _fail_out(
              cli_bin("--verify", "--file", lp_vbad_ret, "--json"),
              "\"ok\":false"(),
              "Phase17B --verify broken inline-refinement fails"
            ),
            _fail_out(
              cli_bin("--verify", "--file", lp_vbad_json2, "--json"),
              "\"ok\":false"("error: unsolved goals"),
              "Phase17B --verify --json reports Lean error line after passing theorem"
            ),
            _fail_out(
              cli_bin("--verify", "--file", lp_vbad_i32, "--json"),
              "\"ok\":false"(),
              "Phase17B --verify OOB i32-vec-ref fails"
            ),
            _fail_out(
              cli_bin("--verify", "--file", lp_vbad_u8f, "--json"),
              "\"ok\":false"(),
              "Phase17B --verify invalid u8-vec-find start fails"
            ),
            _fail_out(
              cli_bin("--verify", "--file", lp_vbad_bm, "--json"),
              "\"ok\":false"(),
              "Phase17B --verify guarded non-exhaustive bool match fails"
            ),
            _fail_out(
              cli_bin("--verify", "--file", lp_vbad_parlet, "--json"),
              "\"ok\":false"(),
              "Phase17B --verify parallel let v/w fails"
            ),
            _fail_out(
              cli_bin("--verify", "--file", lp_vbad_ort, "--json"),
              "\"ok\":false"(),
              "Phase17B --verify or-pattern t fails"
            ),
            _fail_out(
              cli_bin("--verify", "--file", lp_vbad_io, "--json"),
              "\"ok\":false"("cannot extract contract"),
              "Phase17B --verify untyped ensures fail-closed"
            )
          );
        }
      }();
    }
  );
}

/// Return the Phase 18C deep-`match` fixture (`:when` guards, `or`/`OR` patterns, nested ADTs, `recv-match` nested `or`, sentinel hygiene).
[[nodiscard]] AlVal xat_p17c_src() {
  return al_string_join(al_list(
    "(data p17expr (Lit (v i64)) (Neg (e p17expr)) (Add (l p17expr) (r p17expr)))",
    "(data p17color P17Red P17Blue)",
    "(data p17lr (P17L (v i64)) (P17R (v i64)))",
    "(def- p17-nested-adt (p)",
    "  (match p",
    "    ((cons P17Red x) x)",
    "    (_ 0)))",
    "(def- p17-recv-or-nested () !actors",
    "  (let ((x 99))",
    "    (send (self) (cons 1 (P17R 77)))",
    "    (recv-match",
    "      ((cons 1 (or (P17L x) (P17R x))) x)",
    "      ((:after 100) -1))))",
    "(def- p17-f64-at-gc (v (fv f64-vec) (x f64)) -> f64",
    "  (progn (at v 0) (f64+ x (f64-vec-ref fv 0))))",
    "(def- p17-f64-at-loop ((n i64) v (fv f64-vec) (acc f64)) -> f64",
    "  (if (fx<= n 0) acc (p17-f64-at-loop (fx- n 1) v fv (p17-f64-at-gc v fv acc))))",
    "(def- p17-gmatch (x)",
    "  (match x",
    "    ((list a b) :when (> a b) (fx+ a b))",
    "    ((list a b) :when (fx= a 0) (fx* b 10))",
    "    ((or (list a b) (vec a b)) (fx- b a))",
    "    (_ -1)))",
    "(def- p17-or-upper (x)",
    "  (match x",
    "    ((OR 10 20) 1)",
    "    ((OR (list a b) (vec a b)) (fx+ a b))",
    "    (_ 0)))",
    "(def- p17-eval-e ((e p17expr)) -> i64",
    "  (match e",
    "    ((Lit v) :when (fx< v 0) (fx- 0 v))",
    "    ((Lit v) v)",
    "    ((Neg (Lit v)) :when (fx= v 0) 999)",
    "    ((Neg sub) (fx- 0 (p17-eval-e sub)))",
    "    ((Add (Lit a) (Lit b)) :when (fx= a b) (fx* a 10))",
    "    ((Add l r) (fx+ (p17-eval-e l) (p17-eval-e r)))))",
    "(def- p17-sentinel ((o p17lr)) -> i64",
    "  (match o",
    "    ((P17L v) :when (fx> v 0) (let ((__xm_else_sentinel 41)) (fx+ __xm_else_sentinel 1)))",
    "    ((P17L v) v)",
    "    ((P17R v) v)))",
    "(def p17c-run () !actors",
    "  (let ((f32v (f32-vec-make 2 (f64 \"1.5\")))",
    "        (f64v (f64-vec-from-list (list (f64 \"2.0\") (f64 \"2.0\")))))",
    "    (list (p17-gmatch '(5 2))",
    "          (p17-gmatch '(0 4))",
    "          (p17-gmatch '(2 9))",
    "          (p17-gmatch (vec 3 11))",
    "          (p17-gmatch 'other)",
    "          (p17-eval-e (Lit -7))",
    "          (p17-eval-e (Lit 7))",
    "          (p17-eval-e (Neg (Lit 0)))",
    "          (p17-eval-e (Neg (Lit 4)))",
    "          (p17-eval-e (Add (Lit 6) (Lit 6)))",
    "          (p17-eval-e (Add (Lit 3) (Neg (Lit 2))))",
    "          (p17-or-upper 20)",
    "          (p17-or-upper (vec 3 4))",
    "          (p17-nested-adt (cons (P17Blue) 42))",
    "          (p17-nested-adt (cons (P17Red) 42))",
    "          (p17-recv-or-nested)",
    "          (f64->int (p17-f64-at-loop 2500 f32v f64v (f64 \"0.0\")))",
    "          (p17-sentinel (P17L 5)))))"
  ), "\n");
}

/// Return the Phase 18C hygiene fixture ensuring shadowed `eq`/`vec-ref`/`car` don't hijack `match` and discarded deep `equal` still traps.
[[nodiscard]] AlVal xat_p17c_hygiene_src() {
  return al_string_join(al_list(
    "(def match-hygiene (value)",
    "  (let ((eq (lambda (a b) nil)) (equal (lambda (a b) nil))",
    "        (vecp (lambda (v) nil)) (vec-len (lambda (v) 0))",
    "        (fx= (lambda (a b) nil)) (vec-ref (lambda (v i) 0))",
    "        (pairp (lambda (p) nil)) (car (lambda (p) 0)) (cdr (lambda (p) 0)))",
    "    (match value",
    "      ((vec 7 \"text\" (cons x y)) :when (not (eq 0 0)) (list x y))",
    "      (_ nil))))",
    "(struct match-field (label str))",
    "(def typed-match ((value match-field)) -> str",
    "  (let ((vec-ref (lambda (v i) 0)))",
    "    (match value ((match-field label) label))))",
    "(def nested-value (n acc)",
    "  (if (fx= n 0) acc (nested-value (fx- n 1) (cons acc nil))))",
    "(def discarded-equal (a b) (progn (equal a b) 1))",
    "(def check-semantics () !try",
    "  (let ((a (nested-value 513 nil)) (b (nested-value 513 nil)))",
    "    (list (match-hygiene (vec 7 \"text\" (cons 11 13)))",
    "          (typed-match (make-match-field \"field\"))",
    "          (match '__xa_b_eq ((quote __xa_b_eq) 'quoted) (_ nil))",
    "          (at (xa-try (lambda () (discarded-equal a b))) 0))))"
  ), "\n");
}

/// Phase 18C: verify deep `match` and hygiene parity plus 8 static exhaustiveness, duplicate-arm, `:when`, `or`-var, and internal-alias rejects.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_check_p17c(auto cli_bin, auto comp, auto td) {
  return al_or(
    xat_first_err(
      al_list(
        xat_p14_check_parity(
          comp,
          td,
          "p17c_match",
          xat_p17c_src(),
          "p17c-run",
          "(7 40 7 8 -1 7 7 999 -4 60 1 1 7 0 42 77 5000 42)",
          true,
          "Phase17C-deep-match"
        ),
        xat_p14_check_parity(
          comp,
          td,
          "p17c_hygiene",
          xat_p17c_hygiene_src(),
          "check-semantics",
          "((11 13) \"field\" quoted err)",
          nullptr,
          "Phase17C-match-hygiene-and-equality-trap"
        )
      )
    ),
    [&]() -> AlVal {
      return xat_check_cli_rejects_loop(
        cli_bin,
        comp,
        td,
        al_list(
          al_list(
            "p17c_rej_nonexh",
            "(data m2 (MA (x i64)) (MB))\n(def f (v) (match v ((MA x) :when (> x 0) x) (MB 0)))\n",
            nullptr,
            al_list("Non-exhaustive match", "missing variant"),
            "Phase17C-rej-nonexh-guarded"
          ),
          al_list(
            "p17c_rej_dup",
            "(data m2 (MA (x i64)) (MB))\n(def f (v) (match v ((MA x) x) ((MA y) (+ y 1)) (MB 0)))\n",
            nullptr,
            al_list("Match error", "duplicate pattern"),
            "Phase17C-rej-dup-arm"
          ),
          al_list(
            "p17c_rej_nobody",
            "(def f (v) (match v (x :when (> x 0))))\n",
            nullptr,
            al_list("Match error", "missing body after :when"),
            "Phase17C-rej-when-nobody"
          ),
          al_list(
            "p17c_rej_orvars",
            "(def f (v) (match v ((or (list a b) (list a c)) a) (_ 0)))\n",
            nullptr,
            al_list("Match error", "identical variables"),
            "Phase17C-rej-or-mismatched"
          ),
          al_list(
            "p17c_rej_alias_local",
            "(def f (x) (let ((__xa_b_eq (lambda (a b) nil))) (match x (7 1) (_ 0))))\n",
            nullptr,
            al_list("Forbidden internal compiler op", "__xa_b_eq"),
            "Phase17C-rej-alias-local"
          ),
          al_list(
            "p17c_rej_alias_pattern",
            "(def f (x) (match x ((cons __xa_b_eq _) 1) (_ 0)))\n",
            nullptr,
            al_list("Forbidden internal compiler op", "__xa_b_eq"),
            "Phase17C-rej-alias-pattern"
          ),
          al_list(
            "p17c_rej_field_type",
            "(struct match-field (label str))\n(def f ((v match-field)) -> i64 (let ((vec-ref (lambda (p i) 0))) (match v ((match-field label) label))))\n",
            nullptr,
            al_list("Type error", "return expected i64, got str"),
            "Phase17C-rej-field-type"
          ),
          al_list(
            "p17c_rej_nested_t",
            "(data mwrap (Mk (b bool)))\n(def f ((w mwrap)) (match w ((Mk t) 1)))\n",
            nullptr,
            al_list("Non-exhaustive match"),
            "Phase17C-rej-nested-t"
          )
        )
      );
    }
  );
}

/// Return the Phase 18D single-file `(module ...)` / `(import ...)` fixture testing `:only`, `:as`, private defs, and case-insensitive shadowing.
[[nodiscard]] AlVal xat_p17d_single_src() {
  return al_string_join(al_list(
    "(module m1",
    "  (export add1 Box make-box box-v val shad)",
    "  (struct Box (v i64))",
    "  (def- priv (x) (* x 100))",
    "  (def val () 999)",
    "  (def shad ((Val i64)) -> i64 Val)",
    "  (def add1 ((x i64)) -> i64 (+ x 1)))",
    "(module m2",
    "  (import m1 :only (add1 Box make-box box-v))",
    "  (export use-it)",
    "  (def use-it ((x i64)) -> i64 (box-v (make-box (add1 x)))))",
    "(import m1 :as a)",
    "(import m2)",
    "(def p17d-single-run () (list (a/add1 9) (use-it 40) (a/shad 7)))"
  ), "\n");
}

/// Phase 18D: verify multi-file dotted modules (`util.math`), diamond imports, `--lib-dir`, `--auto-xao`, and concurrent overlapping content-addressed bundles.
// effects: (!fs !exec)
[[nodiscard]] AlVal xat_check_p17d_multifile(auto cli_bin, auto comp, auto linker_bin, auto td) {
  const auto proj = xat_path_join(td, "p17d_proj");
  const auto utild = xat_path_join(proj, "util");
  const auto libs = xat_path_join(td, "p17d_libs");
  const auto xaod = xat_path_join(td, "p17d_xaod");
  const auto main_p = xat_path_join(proj, "main.aln");
  const auto base_p = xat_path_join(proj, "base.aln");
  const auto xao_single_p = xat_path_join(xaod, "single_mod.aln");
  const auto app_bp = xat_path_join(proj, "app_o2_elf");
  const auto gate = xat_path_join(td, "p17d_link_gate");
  const auto wrapper = xat_path_join(gate, "linker");
  const auto exp_ = "(16 27 31 12 21)";
  const auto exp_edit = "(16 27 32 14 21)";
  (void)(al_sys_mkdir(proj));
  (void)(al_sys_mkdir(utild));
  (void)(al_sys_mkdir(libs));
  (void)(al_sys_mkdir(xaod));
  (void)(al_write_file(xat_path_join(utild, "math.aln"), al_string_join(al_list(
    "(module util.math",
    "  (export sq cube)",
    "  (def sq (x) (* x x))",
    "  (def- priv-scale (x) (* x 3))",
    "  (def cube (x) (* x (sq x))))"
  ), "\n")));
  (void)(al_write_file(base_p, "(module base (export inc) (def inc (x) (+ x 1)))\n"));
  (void)(al_write_file(xat_path_join(proj, "left.aln"), al_string_join(al_list(
    "(module left",
    "  (import base :as b)",
    "  (import util.math :only (sq))",
    "  (export lfn)",
    "  (def lfn (x) (+ (sq x) (b/inc x))))"
  ), "\n")));
  (void)(al_write_file(xat_path_join(proj, "right.aln"), al_string_join(al_list(
    "(module right",
    "  (import base :only (inc))",
    "  (export rfn)",
    "  (def rfn (x) (* 2 (inc x))))"
  ), "\n")));
  (void)(al_write_file(xat_path_join(libs, "ext.aln"), "(module ext (export triple) (def triple (x) (* x 3)))\n"));
  (void)(al_write_file(main_p, al_string_join(al_list(
    "(import util.math :as m)",
    "(import left)",
    "(import right :as r)",
    "(import ext :only (triple))",
    "(def app-main () (list (m/sq 4) (m/cube 3) (lfn 5) (r/rfn 5) (triple 7)))"
  ), "\n")));
  (void)(al_write_file(xao_single_p, xat_p17d_single_src()));
  const auto ep = xat_checks(
    _ok(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        main_p,
        "--lib-dir",
        libs,
        "-O1",
        "--run",
        "app-main"
      ),
      exp_(),
      "Phase17D multi-file -O1 --lib-dir"
    ),
    _ok(
      cli_bin("--compiler", comp, "--file", main_p, "--lib-dir", libs, "-O2", "--bin", app_bp),
      "Built"(),
      "Phase17D multi-file build -O2"
    ),
    xat_call_ok(app_bp, "app-main", exp_, "Phase17D multi-file -O2"),
    xat_cmd_call_ok(
      app_bp,
      "--gc-size",
      "65536",
      "app-main",
      exp_,
      "Phase17D multi-file -O2 GC64K"
    ),
    _ok(
      cli_bin(
        "--compiler",
        comp,
        "--xao-linker",
        linker_bin,
        "--file",
        xao_single_p,
        "--auto-xao",
        "--run",
        "p17d-single-run"
      ),
      ("(10 41 7)")(),
      "Phase17D --auto-xao single cold"
    ),
    _ok(
      cli_bin(
        "--compiler",
        comp,
        "--xao-linker",
        linker_bin,
        "--file",
        xao_single_p,
        "--auto-xao",
        "--run",
        "p17d-single-run"
      ),
      ("(10 41 7)")(),
      "Phase17D --auto-xao single warm"
    ),
    _ok(
      cli_bin(
        "--compiler",
        comp,
        "--xao-linker",
        linker_bin,
        "--file",
        main_p,
        "--lib-dir",
        libs,
        "--auto-xao",
        "--run",
        "app-main"
      ),
      exp_(),
      "Phase17D --auto-xao multi-file cold"
    ),
    _ok(
      cli_bin(
        "--compiler",
        comp,
        "--xao-linker",
        linker_bin,
        "--file",
        main_p,
        "--lib-dir",
        libs,
        "--auto-xao",
        "--run",
        "app-main"
      ),
      exp_(),
      "Phase17D --auto-xao multi-file warm"
    )
  );
  if (!al_is_null(ep)) {
    return ep;
  } else if (!(al_truthy(xat_stat_exists(xat_path_join(xaod, ".alien_xao_cache"))))) {
    return "Phase17D --auto-xao did not create .alien_xao_cache";
  } else if (!(al_truthy(xat_stat_exists(xat_path_join(proj, ".alien_xao_cache"))))) {
    return "Phase17D --auto-xao did not create proj/.alien_xao_cache";
  } else {
    [[maybe_unused]] const auto _mg = al_sys_mkdir(gate);
    [[maybe_unused]] const auto _wedit = al_write_file(base_p, "(module base (export inc) (def inc (x) (+ x 2)))\n");
    return al_or(
      xat_checks(
        _ok(
          cli_bin(
            "--compiler",
            comp,
            "--xao-linker",
            linker_bin,
            "--file",
            main_p,
            "--lib-dir",
            libs,
            "--auto-xao",
            "--run",
            "app-main"
          ),
          exp_edit(),
          "Phase17D --auto-xao multi-file incremental edit"
        ),
        _ok(
          cli_bin(
            "--compiler",
            comp,
            "--xao-linker",
            linker_bin,
            "--file",
            main_p,
            "--lib-dir",
            libs,
            "--auto-xao",
            "-O2",
            "--run",
            "app-main"
          ),
          exp_edit(),
          "Phase17D --auto-xao -O2 multi-file"
        )
      ),
      [&]() -> AlVal {
        return al_or(
          xat_expect_ok_exact(
            al_list(
              "/bin/sh",
              "-c",
              al_string_join(al_list(
                "set -eu; d=$1; exp=$2; shift 2",
                "\"$@\" --bin \"$d/p1\" > \"$d/p1.log\" 2>&1 & p1=$!",
                "\"$@\" --bin \"$d/p2\" > \"$d/p2.log\" 2>&1 & p2=$!",
                "wait \"$p1\" && wait \"$p2\"",
                "test \"$(\"$d/p1\" --call app-main)\" = \"$exp\"",
                "test \"$(\"$d/p2\" --call app-main)\" = \"$exp\"",
                "echo ok"
              ), "\n"),
              "_",
              gate,
              exp_edit,
              cli_bin,
              "--compiler",
              comp,
              "--xao-linker",
              linker_bin,
              "--file",
              main_p,
              "--lib-dir",
              libs,
              "--auto-xao"
            ),
            "ok",
            "Phase17D concurrent --auto-xao builds share cache cleanly"
          ),
          [&]() -> AlVal {
            return xat_expect_ok_exact(
              al_list(
                "/bin/sh",
                "-c",
                "set -eu; c=$1; for f in \"$c\"/_bundle_*.aln; do if [ -e \"$f\" ]; then echo found_bundle; exit 1; fi; done; set -- \"$c\"/base_*.xao2; test \"$#\" -ge 2; echo ok",
                "_",
                xat_path_join(proj, ".alien_xao_cache")
              ),
              "ok",
              "Phase17D --auto-xao uses per-module .xao2 objects without _bundle concatenation"
            );
          }
        );
      }
    );
  }
}

/// Phase 18D: verify 17 module security/isolation rejects (path traversal, symlinks, cycles, private access, `.lisp` extension, `--auto-xao` flag conflicts).
// effects: (!fs !exec)
[[nodiscard]] AlVal xat_check_p17d_rejects(auto cli_bin, auto comp, auto td) {
  const auto d = xat_path_join(td, "p17d_rej");
  const auto pkgd = xat_path_join(d, "realpkg");
  const auto rlibs = xat_path_join(d, "real_libs");
  const auto rentry = xat_path_join(d, "real_entry");
  [[maybe_unused]] const auto _m1 = al_sys_mkdir(d);
  [[maybe_unused]] const auto _m2 = al_sys_mkdir(pkgd);
  [[maybe_unused]] const auto _m3 = al_sys_mkdir(rlibs);
  [[maybe_unused]] const auto _m4 = al_sys_mkdir(rentry);
  [[maybe_unused]] const auto _r1 = al_write_file(xat_path_join(d, "realmod.aln"), "(module symmod (export f) (def f () 1))\n");
  [[maybe_unused]] const auto _r2 = al_write_file(xat_path_join(pkgd, "sub.aln"), "(module sympkg.sub (export g) (def g () 2))\n");
  [[maybe_unused]] const auto _r3 = al_write_file(xat_path_join(d, "ca.aln"), "(module ca (import cb) (export fa) (def fa () (fb)))\n");
  [[maybe_unused]] const auto _r4 = al_write_file(xat_path_join(d, "cb.aln"), "(module cb (import ca) (export fb) (def fb () (fa)))\n");
  [[maybe_unused]] const auto _r5 = al_write_file(xat_path_join(d, "privm.aln"), "(module privm (export pubf) (def- privf () 7) (def pubf () (privf)))\n");
  [[maybe_unused]] const auto _r6 = al_write_file(xat_path_join(d, "ma.aln"), "(module ma (export clash) (def clash () 1))\n");
  [[maybe_unused]] const auto _r7 = al_write_file(xat_path_join(d, "mb.aln"), "(module mb (export clash) (def clash () 2))\n");
  [[maybe_unused]] const auto _r8 = al_write_file(xat_path_join(rlibs, "ext.aln"), "(module ext (export triple) (def triple (x) (* x 3)))\n");
  [[maybe_unused]] const auto _r9 = al_write_file(xat_path_join(rentry, "locm.aln"), "(module locm (export lf) (def lf () 1))\n");
  [[maybe_unused]] const auto _r10 = al_write_file(xat_path_join(rentry, "main.aln"), "(import locm)\n(def main () (lf))\n");
  [[maybe_unused]] const auto _s1 = al_sys_exec(al_list("/bin/ln", "-s", "realmod.aln", xat_path_join(d, "symmod.aln")), "");
  [[maybe_unused]] const auto _s2 = al_sys_exec(al_list("/bin/ln", "-s", "realpkg", xat_path_join(d, "sympkg")), "");
  [[maybe_unused]] const auto _s3 = al_sys_exec(al_list("/bin/ln", "-s", "real_libs", xat_path_join(d, "sym_libs")), "");
  [[maybe_unused]] const auto _s4 = al_sys_exec(al_list("/bin/ln", "-s", "real_entry", xat_path_join(d, "sym_entry")), "");
  [[maybe_unused]] const auto _e1 = al_write_file(xat_path_join(d, "bad_trav.aln"), "(import ../etc/passwd)\n(def f () 1)\n");
  [[maybe_unused]] const auto _e2 = al_write_file(xat_path_join(d, "bad_abs.aln"), "(import /etc/passwd)\n(def f () 1)\n");
  [[maybe_unused]] const auto _e3 = al_write_file(xat_path_join(d, "bad_symf.aln"), "(import symmod)\n(def main () (f))\n");
  [[maybe_unused]] const auto _e4 = al_write_file(xat_path_join(d, "bad_symd.aln"), "(import sympkg.sub)\n(def main () (g))\n");
  [[maybe_unused]] const auto _e5 = al_write_file(xat_path_join(d, "bad_cyc.aln"), "(import ca)\n(def main () (fa))\n");
  [[maybe_unused]] const auto _e6 = al_write_file(xat_path_join(d, "bad_unexp.aln"), "(import privm :as p)\n(def main () (p/privf))\n");
  [[maybe_unused]] const auto _e7 = al_write_file(xat_path_join(d, "bad_ambig.aln"), "(import ma)\n(import mb)\n(def main () (clash))\n");
  [[maybe_unused]] const auto _e8 = al_write_file(xat_path_join(d, "bad_macro_priv.aln"), "(module pm (export pub) (def priv () 7) (def pub () (priv)))\n(defmacro steal () '(pm/priv))\n(def main () (steal))\n");
  [[maybe_unused]] const auto _e9 = al_write_file(xat_path_join(d, "bad_direct_priv.aln"), "(module pm (export pub) (def priv () 7) (def pub () (priv)))\n(def main () (pm/priv))\n");
  [[maybe_unused]] const auto _e10 = al_write_file(xat_path_join(d, "bad_nested_imp.aln"), "(def main () (import ma) 1)\n");
  [[maybe_unused]] const auto _e11 = al_write_file(xat_path_join(d, "ok_symlib_entry.aln"), "(import ext :only (triple))\n(def main () (triple 1))\n");
  [[maybe_unused]] const auto _e12 = al_write_file(xat_path_join(d, "bad_veclit_priv.aln"), "(module pmv (export pub) (def priv () 7) (def pub () (priv)))\n(def main () (at #(pmv/priv) 0))\n");
  [[maybe_unused]] const auto _e13 = al_write_file(xat_path_join(d, "bad_9seg_mod.aln"), "(module a.b.c.d.e.f.g.h.i (export f) (def f () 1))\n(def main () 0)\n");
  [[maybe_unused]] const auto _e14a = al_write_file(xat_path_join(d, "legacy_mod.lisp"), "(module legacy_mod (export lf) (def lf () 1))\n");
  [[maybe_unused]] const auto _e14b = al_write_file(xat_path_join(d, "bad_legacy_ext.aln"), "(import legacy_mod)\n(def main () (lf))\n");
  const auto bad_out = xat_path_join(d, "bad_out");
  return xat_checks(
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(d, "bad_trav.aln"),
        "--bin",
        bad_out
      ),
      ("Security error")("invalid module name"),
      "Phase17D-rej-traversal"
    ),
    _fail(
      cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_abs.aln"), "--bin", bad_out),
      ("Security error")("invalid module name"),
      "Phase17D-rej-abspath"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(d, "bad_symf.aln"),
        "--bin",
        bad_out
      ),
      ("Security error")("symlink"),
      "Phase17D-rej-symlink-file"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(d, "bad_symd.aln"),
        "--bin",
        bad_out
      ),
      ("Security error")("symlink"),
      "Phase17D-rej-symlink-dir"
    ),
    _fail(
      cli_bin("--compiler", comp, "--file", xat_path_join(d, "bad_cyc.aln"), "--bin", bad_out),
      ("Module error")("circular import"),
      "Phase17D-rej-cycle"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(d, "bad_unexp.aln"),
        "--bin",
        bad_out
      ),
      ("Module error")("not exported"),
      "Phase17D-rej-unexported"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(d, "bad_ambig.aln"),
        "--bin",
        bad_out
      ),
      ("Module error")("ambiguous unqualified import"),
      "Phase17D-rej-ambiguous"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(d, "bad_macro_priv.aln"),
        "--bin",
        bad_out
      ),
      ("Module error")(),
      "Phase17D-rej-macro-priv"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(d, "bad_direct_priv.aln"),
        "--bin",
        bad_out
      ),
      ("Module error")(),
      "Phase17D-rej-direct-priv"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(d, "bad_nested_imp.aln"),
        "--bin",
        bad_out
      ),
      ("Module error")(),
      "Phase17D-rej-nested-import"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(d, "bad_veclit_priv.aln"),
        "--bin",
        bad_out
      ),
      ("Module error")(),
      "Phase17D-rej-veclit-priv"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(d, "bad_9seg_mod.aln"),
        "--bin",
        bad_out
      ),
      ("Module error")(),
      "Phase17D-rej-9seg-mod"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(d, "bad_legacy_ext.aln"),
        "--bin",
        bad_out
      ),
      ("Module error")("not found"),
      "Phase17D-rej-legacy-lisp-ext"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(d, "ok_symlib_entry.aln"),
        "--lib-dir",
        xat_path_join(d, "sym_libs"),
        "--bin",
        bad_out
      ),
      ("Security error")("symlink"),
      "Phase17D-rej-symlink-libdir"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(xat_path_join(d, "sym_entry"), "main.aln"),
        "--bin",
        bad_out
      ),
      ("Security error")("symlink"),
      "Phase17D-rej-symlink-entrydir"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(rentry, "main.aln"),
        "--auto-xao",
        "--shake",
        "--bin",
        bad_out
      ),
      ("does not support --shake")(),
      "Phase17D-rej-autoxao-shake"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(rentry, "main.aln"),
        "--auto-xao",
        "--target",
        "aarch64-linux",
        "--acr",
        "--bin",
        bad_out
      ),
      "--acr"("x86-64-linux only"),
      "Phase17D-rej-autoxao-a64-acr"
    ),
    _fail(
      cli_bin(
        "--compiler",
        comp,
        "--file",
        xat_path_join(rentry, "main.aln"),
        "--auto-xao",
        "--trace",
        "*",
        "--bin",
        bad_out
      ),
      ("does not support --trace")(),
      "Phase17D-rej-autoxao-trace"
    )
  );
}

/// Return the Phase 18F frontend fixture exercising builtin `parse-lisp` (AOT/JIT/sandbox fuel/mem/AST bounds), dup-param/case/let, and stdlib redef.
[[nodiscard]] AlVal xat_fe_src() {
  return al_string_join(al_list(
    "(def fe-mk (n acc) (if (<= n 0) acc (fe-mk (- n 1) (cat acc \"(a b c) \"))))",
    "(def fe-nest (n acc) (if (<= n 0) acc (fe-nest (- n 1) (cat \"(\" (cat acc \")\")))))",
    "(def fe-ok () (let* ((a 1) (a (+ a 1))) (case a (1 'one) ((2 3) 'two) (else 'other))))",
    "(def fe-parse-run () !try",
    "  (list",
    "    (parse-lisp \"(1 2)\")",
    "    (parse-lisp \"; c\\n x 'y ''z -5 NIL T Foo\")",
    "    (parse-lisp \"(1 . 2) #(1 #(3) a) '() ()\")",
    "    (parse-lisp \"\")",
    "    (parse-lisp \"(a \\\"s\\\\n\\\" 'b)\")",
    "    (format-sexp (parse-lisp \"(a (b \\\"c\\\") 'd #(1 2))\"))",
    "    (equal (format-sexp (parse-lisp \"(def f (x) (+ x 1)) 'q #(1 2)\")) \"((def f (x) (+ x 1)) 'q #(1 2))\")",
    "    (xa-try (lambda () (parse-lisp \")\")))",
    "    (xa-try (lambda () (parse-lisp \"(1 2\")))",
    "    (xa-try (lambda () (parse-lisp \"'\")))",
    "    (xa-try (lambda () (parse-lisp \"(a ')\")))",
    "    (xa-try (lambda () (parse-lisp \"\\\"abc\")))",
    "    (xa-try (lambda () (parse-lisp \"#(1 . 2)\")))",
    "    (fe-ok)))",
    "(def fe-sandbox-run () !jit",
    "  (list",
    "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list \"(def g (x) (+ x 1))\") \"none\" 1048576 100000)",
    "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list \")\") \"none\" 1048576 100000)",
    "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list (fe-mk 2000 \"\")) \"none\" 1048576 3000)",
    "    (xa-jit-sandbox '((def f (s) (parse-lisp s))) \"f\" (list (cat \";\" (fe-mk 500 \"\"))) \"none\" 1048576 1000)",
    "    (xa-jit-sandbox '((def f (s) (len (parse-lisp s)))) \"f\" (list (fe-mk 2000 \"\")) \"none\" 4096 10000000)",
    "    (xa-jit-sandbox '((def f (s) (len (parse-lisp s)))) \"f\" (list (fe-mk 2000 \"\")) \"none\" 8000000 10000000)",
    "    (let ((forms (parse-lisp \"(def g (x) (+ x 1))\"))) (xa-jit-sandbox forms \"g\" (list 41) \"none\" 1048576 100000))",
    "    (xa-jit-sandbox (parse-lisp (cat \"(def g (x) \" (cat (fe-nest 300 \"x\") \")\"))) \"g\" (list 41) \"none\" 1048576 100000)",
    "    (xa-jit-sandbox-isolated '((def f (s) (parse-lisp s))) \"f\" (list \"(1 2 #(3))\") \"none\" 1048576 100000)",
    "    (xa-jit-sandbox '((def f (x x) x)) \"f\" (list 1 2) \"none\" 1048576 100000)",
    "    (xa-jit-sandbox '((def f (x) (case x (1 2) (1 3) (else 0)))) \"f\" (list 1) \"none\" 1048576 100000)",
    "    (xa-jit-sandbox '((def f (x) (let ((a 1) (a x)) a))) \"f\" (list 1) \"none\" 1048576 100000)",
    "    (xa-jit-sandbox '((def xa-std-parse-lisp (s) 1) (def f () 5)) \"f\" nil \"none\" 1048576 100000)))"
  ), "\n");
}

/// Return expected output for `fe-parse-run` covering valid syntax and 6 malformed parse error diagnostics.
[[nodiscard]] AlVal xat_fe_parse_exp() {
  return "(((1 2)) (x 'y ''z -5 nil t foo) ((1 . 2) #(1 #(3) a) 'nil nil) nil ((a \"s\\n\" 'b)) \"((a (b \\\"c\\\") 'd #(1 2)))\" t #(err \"Unexpected ')'\") #(err \"Unclosed '(' or '#(' or dangling quote\") #(err \"Unclosed '(' or '#(' or dangling quote\") #(err \"Dangling quote before ')'\") #(err \"Unterminated string literal\") #(err \"Dotted pair syntax not allowed inside vector literal\") two)";
}

/// Return expected output for `fe-sandbox-run` covering sandbox `parse-lisp`, limits, duplicates, and stdlib redefinition blocks.
[[nodiscard]] AlVal xat_fe_sandbox_exp() {
  return "(#(ok ((def g (x) (+ x 1)))) #(err \"Unexpected ')'\") #(err \"Sandbox fuel limit exceeded\") #(err \"Sandbox fuel limit exceeded\") #(err \"Sandbox memory limit exceeded\") #(ok 2000) #(ok 42) #(err \"Sandbox source too large (list nesting > 256, > 2048 elements per list or > 10000 in total)\") #(ok ((1 2 #(3)))) #(err \"Duplicate parameter x in f\") #(err \"Duplicate case key 1\") #(err \"Duplicate binding a in let\") #(err \"Sandbox forbids redefining stdlib/internal functions\"))";
}

/// Return 18 compile-time rejection cases for reserved `xa-std-*` redefinitions and duplicate parameters, `case` keys, and `let` bindings.
[[nodiscard]] AlVal xat_fe_reject_cases() {
  return al_list(
    al_list(
      "fe_rej_stdredef",
      "(def xa-std-parse-lisp () 1)\n(def t () 5)\n",
      nullptr,
      al_list("Reserved internal name", "xa-std-parse-lisp"),
      "Phase18F-rej-stdlib-hook-redef"
    ),
    al_list(
      "fe_rej_stdpartial",
      "(def xa-std-fmt-loop (a b c d e) 1)\n(def t () 5)\n",
      al_list("-O2"),
      al_list("Reserved internal name", "xa-std-fmt-loop"),
      "Phase18F-rej-stdlib-partial-redef"
    ),
    al_list(
      "fe_rej_stdother",
      "(def xa-std-zzz-new () 1)\n(def t () 5)\n",
      nullptr,
      al_list("Reserved internal name", "xa-std-zzz-new"),
      "Phase18F-rej-stdlib-prefix"
    ),
    al_list(
      "fe_rej_dupparam",
      "(def f (x x) x)\n(def t () (f 1 2))\n",
      nullptr,
      al_list("Duplicate parameter x in f"),
      "Phase18F-rej-dup-param"
    ),
    al_list(
      "fe_rej_dupparam_ci",
      "(def f (a b A) a)\n",
      nullptr,
      al_list("Duplicate parameter a in f"),
      "Phase18F-rej-dup-param-case"
    ),
    al_list(
      "fe_rej_duptyped",
      "(def f ((x i64) (x i64)) x)\n",
      nullptr,
      al_list("Duplicate parameter x in f"),
      "Phase18F-rej-dup-typed-param"
    ),
    al_list(
      "fe_rej_dupdefm",
      "(def- g (a b a) a)\n(def f () (g 1 2 3))\n",
      nullptr,
      al_list("Duplicate parameter a in g"),
      "Phase18F-rej-dup-def-minus"
    ),
    al_list(
      "fe_rej_duplam",
      "(def f () ((lambda (y z y) y) 1 2 3))\n",
      nullptr,
      al_list("Duplicate parameter y in lambda"),
      "Phase18F-rej-dup-lambda"
    ),
    al_list(
      "fe_rej_dupbind",
      "(def f () (bind (a b a) (values 1 2 3) a))\n",
      nullptr,
      al_list("Duplicate variable a in bind"),
      "Phase18F-rej-dup-bind"
    ),
    al_list(
      "fe_rej_dupmvlet",
      "(def f () (mv-let (a a) (values 1 2) a))\n",
      nullptr,
      al_list("Duplicate variable a in mv-let"),
      "Phase18F-rej-dup-mvlet"
    ),
    al_list(
      "fe_rej_dupcase",
      "(def f (x) (case x (1 (quote a)) (1 (quote b)) (else 0)))\n",
      nullptr,
      al_list("Duplicate case key 1"),
      "Phase18F-rej-dup-case-num"
    ),
    al_list(
      "fe_rej_dupcase_l",
      "(def f (x) (case x ((1 2) 7) ((3 2) 8) (else 0)))\n",
      al_list("-O2"),
      al_list("Duplicate case key 2"),
      "Phase18F-rej-dup-case-keylist"
    ),
    al_list(
      "fe_rej_dupcase_d",
      "(def f (x) (case x (1 1) (2 2) (3 3) (4 4) (5 5) (6 6) (7 7) (8 8) (3 9) (else 0)))\n",
      nullptr,
      al_list("Duplicate case key 3"),
      "Phase18F-rej-dup-case-jumptable"
    ),
    al_list(
      "fe_rej_dupcase_y",
      "(def f (x) (case x (aa 1) (bb 2) (AA 3) (else 0)))\n",
      nullptr,
      al_list("Duplicate case key aa"),
      "Phase18F-rej-dup-case-symbol"
    ),
    al_list(
      "fe_rej_dupcase_s",
      "(def f (x) (case x (\"k\" 1) (\"j\" 2) (\"k\" 3) (else 0)))\n",
      nullptr,
      al_list("Duplicate case key k"),
      "Phase18F-rej-dup-case-string"
    ),
    al_list(
      "fe_rej_dupcase_h",
      "(def f (x) (case x (1 1) (1000000 2) (5000000000 3) (1000000 4) (else 0)))\n",
      nullptr,
      al_list("Duplicate case key 1000000"),
      "Phase18F-rej-dup-case-sparse"
    ),
    al_list(
      "fe_rej_duplet",
      "(def f () (let ((a 1) (b 2) (a 3)) a))\n",
      nullptr,
      al_list("Duplicate binding a in let"),
      "Phase18F-rej-dup-let"
    ),
    al_list(
      "fe_rej_duplet_t",
      "(def f () (let (((a i64) 1) (a 2)) a))\n",
      nullptr,
      al_list("Duplicate binding a in let"),
      "Phase18F-rej-dup-let-typed"
    )
  );
}

/// Return one of 3 duplicate-param/case/let fixtures used to verify `--jit-aln` rejection parity.
[[nodiscard]] AlVal xat_fe_jit_reject_src(auto n) {
  if (al_equal(n, int64_t{1})) {
    return "(def fe-bad-param (x x) x)\n";
  } else if (al_equal(n, int64_t{2})) {
    return "(def fe-bad-case (x) (case x (1 2) (1 3) (else 0)))\n";
  } else {
    return "(def fe-bad-let () (let ((a 1) (a 2)) a))\n";
  }
}

/// Phase 18F: verify `parse-lisp` and duplicate/reserved-name rejections across AOT, JIT, sandbox, GC64K, CLI, and `--eval-fast`.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_check_frontend_fixes(auto cli_bin, auto comp, auto td) {
  const auto lp = xat_path_join(td, "fe_front.aln");
  const auto jp1 = xat_path_join(td, "fe_jitrej1.aln");
  const auto jp2 = xat_path_join(td, "fe_jitrej2.aln");
  const auto jp3 = xat_path_join(td, "fe_jitrej3.aln");
  const auto pe = xat_fe_parse_exp();
  const auto se = xat_fe_sandbox_exp();
  return xat_bind_err(
    ep(gc),
    xat_p14_check_parity(
      comp,
      td,
      "fe_front",
      xat_fe_src(),
      "fe-parse-run",
      pe,
      nullptr,
      "Phase18F-parse-lisp-AOT"
    ),
    [&]() -> AlVal {
      [[maybe_unused]] const auto _w = al_list(
        al_write_file(jp1, xat_fe_jit_reject_src(int64_t{1})),
        al_write_file(jp2, xat_fe_jit_reject_src(int64_t{2})),
        al_write_file(jp3, xat_fe_jit_reject_src(int64_t{3}))
      );
      return xat_checks(
        xat_cmd_call_ok(comp, "--jit-aln", lp, "fe-parse-run", pe, "Phase18F parse-lisp JIT"),
        _exact(
          comp("--gc-size", "65536", "--jit-aln", lp, "--call", "fe-parse-run"),
          pe,
          "Phase18F parse-lisp JIT GC64K"
        ),
        xat_cmd_call_ok(
          comp,
          "--jit-aln",
          lp,
          "fe-sandbox-run",
          se,
          "Phase18F sandbox parse-lisp+dup+std-redef"
        ),
        _exact(
          comp("--gc-size", "65536", "--jit-aln", lp, "--call", "fe-sandbox-run"),
          se,
          "Phase18F sandbox GC64K"
        ),
        _fail(
          comp("--jit-aln", jp1, "--call", "fe-bad-param"),
          ("Duplicate parameter x in fe-bad-param")(),
          "Phase18F JIT rej dup param"
        ),
        _fail(
          comp("--jit-aln", jp2, "--call", "fe-bad-case"),
          ("Duplicate case key 1")(),
          "Phase18F JIT rej dup case"
        ),
        _fail(
          comp("--jit-aln", jp3, "--call", "fe-bad-let"),
          ("Duplicate binding a in let")(),
          "Phase18F JIT rej dup let"
        ),
        xat_check_cli_rejects_loop(cli_bin, comp, td, xat_fe_reject_cases()),
        xat_check_frontend_evalfast(cli_bin, comp, td)
      );
    }()
  );
}

/// Verify the warm compile daemon's `--eval-fast` enforces duplicate checks and exposes `parse-lisp` cleanly.
// effects: (!fs !exec)
[[nodiscard]] AlVal xat_check_frontend_evalfast(auto cli_bin, auto comp, auto td) {
  const auto ddir = xat_path_join(td, "fe_daemon");
  [[maybe_unused]] const auto _mk = al_sys_mkdir(ddir);
  return al_or(
    xat_expect_ok_tokens(
      al_list(cli_bin, "--compiler", comp, "--daemon-start", "--daemon-dir", ddir, "--json"),
      al_list("\"ok\":true"),
      "Phase18F daemon-start"
    ),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto e_body = xat_checks(
          _fail_out(
            cli_bin(
              "--eval-fast",
              "(def f (x x) x)",
              "--run",
              "f",
              "--args",
              "(1 2)",
              "--daemon-dir",
              ddir,
              "--json"
            ),
            "\"ok\":false"("Duplicate parameter x in f"),
            "Phase18F --eval-fast dup param"
          ),
          _fail_out(
            cli_bin(
              "--eval-fast",
              "(def f (x) (case x (1 2) (1 3) (else 0)))",
              "--run",
              "f",
              "--args",
              "(1)",
              "--daemon-dir",
              ddir,
              "--json"
            ),
            "\"ok\":false"("Duplicate case key 1"),
            "Phase18F --eval-fast dup case"
          ),
          _ok(
            cli_bin(
              "--eval-fast",
              "(def f (x) (parse-lisp x))",
              "--run",
              "f",
              "--args",
              "(\"(a #(1 2))\")",
              "--daemon-dir",
              ddir,
              "--json"
            ),
            "\"ok\":true"("((a #(1 2)))"),
            "Phase18F --eval-fast parse-lisp"
          ),
          _fail_out(
            cli_bin(
              "--eval-fast",
              "(def f (x) (parse-lisp x))",
              "--run",
              "f",
              "--args",
              "(\")\")",
              "--daemon-dir",
              ddir,
              "--json"
            ),
            "\"ok\":false"("Unexpected"),
            "Phase18F --eval-fast parse-lisp malformed"
          )
        );
        const auto e_stop = xat_expect_ok_tokens(
          al_list(cli_bin, "--daemon-stop", "--daemon-dir", ddir, "--json"),
          al_list("\"ok\":true"),
          "Phase18F daemon-stop"
        );
        if (!al_is_null(e_body)) {
          return e_body;
        } else {
          return e_stop;
        }
      }();
    }
  );
}

/// Compiles each negative contract-type fixture both with and without `--check-contracts` at `-O1` and `-O2`.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_check_unique_contract_types_loop(auto cli, auto comp, auto td, auto cases) {
  if (al_is_null(cases)) {
    return nullptr;
  } else {
    const auto c = al_head(cases);
    const auto nm = al_nth(int64_t{0}, c);
    const auto src = al_nth(int64_t{1}, c);
    const auto tok = al_nth(int64_t{2}, c);
    const auto lp = xat_put_file(td, al_cat("n4_ct_", nm, ".aln"), src);
    const auto bp = xat_path_join(td, al_cat("n4_ct_", nm, "_bin"));
    return al_or(
      xat_checks(
        _fail(
          cli("--compiler", comp, "--file", lp, "-O1", "--bin", bp),
          ("Type error")(tok),
          al_cat("Phase18B contract type ", nm, " -O1")
        ),
        _fail(
          cli("--compiler", comp, "--file", lp, "-O1", "--check-contracts", "--bin", bp),
          ("Type error")(tok),
          al_cat("Phase18B contract type ", nm, " -O1 --check-contracts")
        ),
        _fail(
          cli("--compiler", comp, "--file", lp, "-O2", "--check-contracts", "--bin", bp),
          ("Type error")(tok),
          al_cat("Phase18B contract type ", nm, " -O2 --check-contracts")
        )
      ),
      [&]() -> AlVal {
        return xat_check_unique_contract_types_loop(cli, comp, td, al_tail(cases));
      }
    );
  }
}

/// Verifies `--check-contracts` preserves parameterized `(!vec T)`/`(!map K V)` and gradual `!T` static types.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_check_unique_contract_types(auto cfg, auto td) {
  const auto cli = al_get(cfg, "cli");
  const auto comp = al_get(cfg, "compiler");
  const auto cases = al_list(
    al_list(
      "bad_map",
      "(def bad-map ((m (!map str i64))) -> (!map str i64) (ensures (= (map-get m \"a\") 10)) (map-put m 123 \"wrong\"))\n(def main () (bad-map (map-put (make-map) \"a\" 10)))\n",
      "expected str, got i64"
    ),
    al_list(
      "bad_vec",
      "(def bad-vec ((v (!vec i64))) -> (!vec i64) (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (vec-set v 0 \"not-an-int\"))\n(def main () (bad-vec (vec 1 2)))\n",
      "expected i64, got str"
    ),
    al_list(
      "bad_f64_box",
      "(def bad-f64-box ((v (!vec f64))) -> (!vec f64) (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (vec-set v 0 \"not-a-float\"))\n(def main () (+ (vec-ref (bad-f64-box (vec 1.5 2.5)) 0) 1.0))\n",
      "expected f64, got str"
    ),
    al_list(
      "bad_read",
      "(def needs-str ((s str)) -> i64 (len s))\n(def bad-read ((v (!vec i64))) -> (!vec i64) (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (let ((_ (needs-str (vec-ref v 0)))) (vec-set v 0 1)))\n(def main () (bad-read (vec 1 2)))\n",
      "expected str, got i64"
    ),
    al_list(
      "bad_poly_ret",
      "(def (first-elem a) ((v (vec a))) -> a (vec-ref v 0))\n(def bad-poly-ret ((v (!vec i64))) -> str (requires (> (vec-len v) 0)) (ensures (> (vec-len v) 0)) (first-elem (vec-set v 0 1)))\n(def main () (bad-poly-ret (vec 1 2)))\n",
      "expected str, got i64"
    ),
    al_list(
      "bad_gradual",
      "(def bad-gradual ((v !i64-vec)) -> !i64-vec (requires (> (i64-vec-len v) 0)) (ensures (> (i64-vec-len v) 0)) (let ((_ (f64-vec-len v))) (i64-vec-set v 0 1)))\n(def main () (bad-gradual (i64-vec-make 1 1)))\n",
      "expected f64-vec, got i64-vec"
    )
  );
  return xat_check_unique_contract_types_loop(cli, comp, td, cases);
}

/// Run each pre-state regression with runtime checks and assert both value and failure precedence.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_check_unique_contract_order(auto cfg, auto td, auto modes) {
  if (al_is_null(modes)) {
    return nullptr;
  } else {
    const auto mode = al_head(modes);
    const auto flags = al_tail(mode);
    const auto cli = al_get(cfg, "cli");
    const auto comp = al_get(cfg, "compiler");
    const auto src_dir = al_get(cfg, "dir");
    const auto lp = xat_path_join(
      al_if(al_equal(src_dir, "src"), [&]() { return "."; }, [&]() { return xat_dirname(src_dir); }),
      "tests/n4_unique_contract_order.aln"
    );
    const auto bp = xat_path_join(td, al_cat("n4_contract_", al_head(mode)));
    const auto label = al_cat("Phase18B unique contract order ", al_head(mode));
    return al_or(
      xat_expect_ok_tokens(
        al_append(al_list(cli, "--compiler", comp, "--file", lp, "--check-contracts", "--bin", bp), flags),
        al_list("Built"),
        al_cat(label, " build")
      ),
      [&]() -> AlVal {
        return [&]() -> AlVal {
          const auto ok_err = xat_expect_ok_exact(
            al_list(bp, "--call", "main"),
            "(#(err \"empty input\") 7 11 0 11 7 8 5 99 21)",
            label
          );
          const auto bad_err = xat_expect_fail_tokens(
            al_list(bp, "--call", "bad"),
            al_list("Contract violation: ensures in check-first"),
            label
          );
          return al_or(
            ok_err,
            [&]() -> AlVal {
              return al_or(
                bad_err,
                [&]() -> AlVal {
                  return xat_check_unique_contract_order(cfg, td, al_tail(modes));
                }
              );
            }
          );
        }();
      }
    );
  }
}

/// Phase 18: run generics (18A), inline refinements (18B), deep `match` (18C), modules/imports (18D), and frontend/parser fixes (18F).
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_run_phase18(auto cfg, auto td) {
  const auto t0 = al_sys_time_ns();
  const auto comp = al_get(cfg, "compiler");
  const auto cli_bin = al_get(cfg, "cli");
  const auto linker_bin = al_get(cfg, "linker");
  return al_or(
    xat_check_p17a(cli_bin, comp, td),
    [&]() -> AlVal {
      return al_or(
        xat_check_p17b(cli_bin, comp, td),
        [&]() -> AlVal {
          return al_or(
            xat_check_unique_contract_order(cfg, td, sexp(sexp("o1", "-O1"), sexp("o2", "-O2"))),
            [&]() -> AlVal {
              return al_or(
                xat_check_unique_contract_types(cfg, td),
                [&]() -> AlVal {
                  return al_or(
                    xat_check_p17c(cli_bin, comp, td),
                    [&]() -> AlVal {
                      return xat_bind_err(
                        e17d1(_g1),
                        xat_p14_check_parity(
                          comp,
                          td,
                          "p17d_single",
                          xat_p17d_single_src(),
                          "p17d-single-run",
                          "(10 41 7)",
                          true,
                          "Phase17D-single-mod"
                        ),
                        al_or(
                          xat_check_p17d_multifile(cli_bin, comp, linker_bin, td),
                          [&]() -> AlVal {
                            return al_or(
                              xat_check_p17d_rejects(cli_bin, comp, td),
                              [&]() -> AlVal {
                                return al_or(
                                  xat_check_frontend_fixes(cli_bin, comp, td),
                                  [&]() -> AlVal {
                                    return xat_pass(
                                      t0,
                                      "Phase 18",
                                      al_cat("generics(Option/Result/Box/nested+5 rejects)+refinements(--check-contracts+OOB+--verify)+", "deep-match(:when/nested-O1-jtbl/OR+5 rejects)+module/import(single+multi+util.math+diamond+--lib-dir+--auto-xao+14 rejects)+", "parse-lisp(AOT/JIT/sandbox fuel+mem+AST bounds)+dup-param/let/case/stdlib-redef rejects(AOT/JIT/sandbox/--eval-fast) OK")
                                    );
                                  }
                                );
                              }
                            );
                          }
                        )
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

/// Generate a space-separated `i .. n-1` integer sequence for large literal/call fixtures.
[[nodiscard]] AlVal xat_p19_nums(auto i, auto n, auto acc) {
  if (i >= n) {
    return al_string_join(al_reverse(acc), " ");
  } else {
    return xat_p19_nums(al_fx_add(i, int64_t{1}), n, al_cons(al_str(i), acc));
  }
}

/// Return the Phase 19 parity fixture (quoted/1500-elem `#(...)`, `pvec`, dynamic `f64` matrix vs typed, 1M tail `apply`, `f32-vec` f64 accum, raw i64 struct edges).
[[nodiscard]] AlVal xat_p19_src() {
  return al_string_join(al_list(
    "(def p19-id (x) x)",
    "(def p19-q1 () '#(1 2))",
    "(def p19-q2 () (quote #(1 (2 3) \"s\")))",
    "(def p19-q3 () (let ((v '#(1 2))) (list v (vec-ref v 1))))",
    "(def p19-q4 () (list '#(1 2) '(a #(3)) (vecp '#(1))))",
    "(def p19-pv-build (i n pv) (if (fx>= i n) pv (p19-pv-build (fx+ i 1) n (pvec-push pv i))))",
    "(def p19-pv () (let ((pv (p19-pv-build 0 100 (pvec-empty)))) (list (pvecp pv) (pvec-len pv) (pvec-ref pv 99) (pvec-ref (pvec-set pv 5 7) 5))))",
    "(def p19-b2s (x) (if x \"T\" \"F\"))",
    "(def p19-row (a b)",
    "  (list (+ a b) (- a b) (* a b) (/ a b)",
    "        (p19-b2s (< a b)) (p19-b2s (> a b)) (p19-b2s (= a b))",
    "        (if (< a b) 1 0) (if (> a b) 1 0) (if (= a b) 1 0)",
    "        (if (< a b) 0 1) (if (> a b) 0 1) (if (= a b) 0 1) (- a b a)))",
    "(def p19-vals () (list (f64 \"1.5\") (f64 \"-2.25\") (f64 \"0\") (f64 \"nan\") (f64 \"inf\") (f64 \"-inf\") (f64 \"-0.0\") (f64 \"1e300\")))",
    "(def p19-rows1 (x ys acc) (if (null ys) (reverse acc) (p19-rows1 x (cdr ys) (cons (p19-row (p19-id x) (p19-id (car ys))) acc))))",
    "(def p19-rows (xs ys acc) (if (null xs) (reverse acc) (p19-rows (cdr xs) ys (cons (p19-rows1 (car xs) ys nil) acc))))",
    "(def p19-trow (a b)",
    "  (list (f64+ a b) (f64- a b) (f64* a b) (f64/ a b)",
    "        (p19-b2s (f64< a b)) (p19-b2s (f64> a b)) (p19-b2s (f64= a b))",
    "        (if (f64< a b) 1 0) (if (f64> a b) 1 0) (if (f64= a b) 1 0)",
    "        (if (f64< a b) 0 1) (if (f64> a b) 0 1) (if (f64= a b) 0 1) (f64- (f64- a b) a)))",
    "(def p19-trows1 (x ys acc) (if (null ys) (reverse acc) (p19-trows1 x (cdr ys) (cons (p19-trow x (car ys)) acc))))",
    "(def p19-trows (xs ys acc) (if (null xs) (reverse acc) (p19-trows (cdr xs) ys (cons (p19-trows1 (car xs) ys nil) acc))))",
    "(def p19-f64-same () (equal (format-sexp (p19-rows (p19-vals) (p19-vals) nil)) (format-sexp (p19-trows (p19-vals) (p19-vals) nil))))",
    "(def p19-f64-dyn () (let ((a (p19-id (f64 \"1.5\"))) (b (p19-id (f64 \"2.5\")))) (list (+ a a) (- a b) (* a b) (/ b a) (< a b) (> a b) (= a a) (- a b a))))",
    "(def p19-f64-mixed () !try",
    "  (list (xa-try (lambda () (+ (p19-id (f64 \"1.5\")) (p19-id 2))))",
    "        (xa-try (lambda () (+ (p19-id 2) (p19-id (f64 \"1.5\")))))",
    "        (xa-try (lambda () (< (p19-id (f64 \"1.5\")) (p19-id 2))))",
    "        (xa-try (lambda () (/ (p19-id 3) (p19-id (f64 \"1.5\")))))",
    "        (xa-try (lambda () (* (f64 \"1.5\") (p19-id 2))))))",
    "(def p19-f64-unsup () !try (let ((a (f64 \"1.5\")) (b (f64 \"2.5\")) (da (p19-id (f64 \"1.5\"))) (db (p19-id (f64 \"2.5\")))) (list (xa-try (lambda () (<= a b))) (xa-try (lambda () (>= a b))) (xa-try (lambda () (- a))) (xa-try (lambda () (<= da db))) (xa-try (lambda () (>= da db))) (xa-try (lambda () (- da))) (xa-try (lambda () (if (<= da db) 1 2))) (xa-try (lambda () (if (>= da db) 1 2))))))",
    "(def p19-ap1 (n) (if (= n 0) 0 (apply p19-ap1 (list (- n 1)))))",
    "(def p19-ap2 (n acc) (if (= n 0) acc (apply p19-ap2 (- n 1) (list (+ acc 1)))))",
    "(def p19-ap3 (f n) (if (= n 0) 0 (funcall f f (- n 1))))",
    "(def p19-ap4 (n) (if (= n 0) 0 (apply (lambda (m) (p19-ap4 m)) (list (- n 1)))))",
    "(def p19-ap5 (n) (cond ((= n 0) 0) (t (let ((g p19-ap5)) (apply g (list (- n 1)))))))",
    "(def p19-tail () (list (p19-ap1 1000000) (p19-ap2 1000000 0) (p19-ap3 p19-ap3 1000000) (p19-ap4 1000000) (p19-ap5 1000000)))",
    "(def p19-f2 (a b) (list a b))",
    "(def p19-f7 (a b c d e f g) (list a b c d e f g))",
    "(def p19-tl (f xs) (apply f xs))",
    "(def p19-tl2 (f a xs) (apply f a xs))",
    "(def p19-apply-vals ()",
    "  (list (p19-tl p19-f2 (list 1 2)) (p19-tl p19-f7 (list 1 2 3 4 5 6 7)) (p19-tl2 p19-f2 1 (list 2)) (p19-tl + (list 1 2 3)) (p19-tl list (list 1 2 3 4 5 6 7 8 9))",
    "        (p19-tl car (list (list 9))) (p19-tl (lambda (x y) (+ x y)) (list 3 4)) (p19-tl2 + 1 (list 2 3)) (p19-tl p19-f2 (cons 1 (cons 2 nil)))))",
    "(def p19-apply-errs () !try",
    "  (list (xa-try (lambda () (p19-tl p19-f2 (list 1))))",
    "        (xa-try (lambda () (p19-tl p19-f2 (list 1 2 3))))",
    "        (xa-try (lambda () (p19-tl p19-f2 (cons 1 2))))",
    "        (xa-try (lambda () (p19-tl 5 (list 1))))",
    "        (xa-try (lambda () (p19-tl p19-f2 5)))",
    "        (xa-try (lambda () (p19-tl2 p19-f2 1 (cons 2 3))))))",
    "(def p19-mkf (n x acc) (if (= n 0) acc (p19-mkf (- n 1) x (cons x acc))))",
    "(def p19-fv (n x) (f32-vec-from-list (p19-mkf n (f64 x) nil)))",
    "(def p19-f32 ()",
    "  (list (f32-vec-dot (p19-fv 3 \"1e30\") (p19-fv 3 \"1e30\")) (f32-vec-dot (p19-fv 7 \"1e30\") (p19-fv 7 \"1e30\"))",
    "        (f32-vec-dot (p19-fv 8 \"1e30\") (p19-fv 8 \"1e30\")) (f32-vec-dot (p19-fv 40 \"1e30\") (p19-fv 40 \"1e30\"))",
    "        (f32-vec-sum (p19-fv 3 \"1e38\")) (f32-vec-sum (p19-fv 9 \"1e38\")) (f32-vec-sum (p19-fv 40 \"1e38\"))",
    "        (f32-vec-dot (p19-fv 40 \"1e-30\") (p19-fv 40 \"1e-30\"))",
    "        (f32-vec-ref (f32-vec-scale (p19-fv 3 \"3e38\") (f64 \"10.0\")) 0) (f32-vec-ref (f32-vec-scale (p19-fv 40 \"3e38\") (f64 \"10.0\")) 39)",
    "        (f32-vec-ref (f32-vec-add (p19-fv 3 \"3e38\") (p19-fv 3 \"3e38\")) 2) (f32-vec-ref (f32-vec-add (p19-fv 40 \"3e38\") (p19-fv 40 \"3e38\")) 39)))",
    "(def p19-f32-mk (n x acc) (if (= n 0) acc (p19-f32-mk (- n 1) (+ x (f64 \"0.37\")) (cons x acc))))",
    "(def p19-f32-ref-dot (a b i n acc) (if (>= i n) acc (p19-f32-ref-dot a b (+ i 1) n (+ acc (* (f32-vec-ref a i) (f32-vec-ref b i))))))",
    "(def p19-f32-ref-sum (a i n acc) (if (>= i n) acc (p19-f32-ref-sum a (+ i 1) n (+ acc (f32-vec-ref a i)))))",
    "(def p19-f32-relok (x y) (if (equal x y) t (< (/ (if (< x y) (- y x) (- x y)) (f64 \"1e-9\")) (if (< x y) y x))))",
    "(def p19-f32-chk (n)",
    "  (let ((a (f32-vec-from-list (p19-f32-mk n (f64 \"1.1\") nil))))",
    "    (and (p19-f32-relok (f32-vec-dot a a) (p19-f32-ref-dot a a 0 n (f64 \"0.0\"))) (p19-f32-relok (f32-vec-sum a) (p19-f32-ref-sum a 0 n (f64 \"0.0\"))))))",
    "(def p19-f32-sweep (n bad) (if (> n 300) bad (p19-f32-sweep (+ n 1) (if (p19-f32-chk n) bad (cons n bad)))))",
    "(def p19-f32-all-lengths () (p19-f32-sweep 0 nil))",
    "(struct p19pi (x i64) (y i64))",
    "(struct p19pm (x i64) (s str))",
    "(def p19-big () 4611686018427387904)",
    "(def p19-p63 () (* 4611686018427387904 2))",
    "(def p19-mn () (- 0 (p19-p63)))",
    "(def p19-mx () (- (p19-p63) 1))",
    "(def p19-raw () !try",
    "  (list (xa-try (lambda () (make-p19pi (p19-id (p19-big)) 1)))",
    "        (xa-try (lambda () (p19pi-with-x (make-p19pi 1 2) (p19-id (p19-big)))))",
    "        (xa-try (lambda () (make-p19pi (p19-id \"a\") 1)))",
    "        (xa-try (lambda () (p19pi-with-x (make-p19pi 1 2) (p19-id \"a\"))))",
    "        (xa-try (lambda () (make-p19pi (p19-id (* (p19-p63) (p19-p63))) 1)))",
    "        (xa-try (lambda () (p19pi-with-x (make-p19pi 1 2) (p19-id (* (p19-p63) (p19-p63))))))",
    "        (xa-try (lambda () (make-p19pm (p19-id (p19-big)) \"s\")))",
    "        (xa-try (lambda () (p19pm-with-x (make-p19pm 1 \"s\") (p19-id (p19-big)))))",
    "        (xa-try (lambda () (make-p19pm (p19-id \"z\") \"s\")))",
    "        (xa-try (lambda () (make-p19pi (p19-id nil) 1)))",
    "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 2) (p19-id nil))))))",
    "(def p19-raw-edges () !try",
    "  (list (xa-try (lambda () (make-p19pi (p19-id (p19-mx)) 1)))",
    "        (xa-try (lambda () (make-p19pi (p19-id (p19-p63)) 1)))",
    "        (xa-try (lambda () (make-p19pi (p19-id (p19-mn)) 1)))",
    "        (xa-try (lambda () (make-p19pi (p19-id (- (p19-mn) 1)) 1)))",
    "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (p19-mx)))))",
    "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (p19-p63)))))",
    "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (p19-mn)))))",
    "        (xa-try (lambda () (p19pi-with-y (make-p19pi 1 1) (p19-id (- (p19-mn) 1)))))))",
    al_cat("(def p19-q5 () (vec-len '#(", xat_p19_nums(int64_t{0}, int64_t{1500}, nullptr), ")))"),
    al_cat("(def p19-q6 () (vec-len #(", xat_p19_nums(int64_t{0}, int64_t{1500}, nullptr), ")))")
  ), "\n");
}

/// Return the Phase 19 sandbox fixture checking vector literals, `pvec`, dynamic `f64`, tail `apply`, and 9 malformed special forms in `xa-jit-sandbox`.
[[nodiscard]] AlVal xat_p19_sb_src() {
  return al_string_join(al_list(
    "(def p19-sb-call (forms fnn args) !jit (xa-jit-sandbox forms fnn args \"none\" 4194304 10000000))",
    "(def p19-sb () !jit",
    "  (list",
    "    (p19-sb-call '((def f () '#(1 2))) \"f\" nil)",
    "    (p19-sb-call '((def f () (pvec-len (pvec-push (pvec-push (pvec-empty) 1) 2)))) \"f\" nil)",
    "    (p19-sb-call '((def id (x) x) (def f () (let ((a (id (f64 \"1.5\")))) (list (+ a a) (< a a) (- a a a))))) \"f\" nil)",
    "    (p19-sb-call '((def lp (n) (if (= n 0) 7 (apply lp (list (- n 1))))) (def f () (lp 20000))) \"f\" nil)",
    "    (p19-sb-call '((def f () (if))) \"f\" nil)",
    "    (p19-sb-call '((def f () (let))) \"f\" nil)",
    "    (p19-sb-call '((def f () (quote 1 2))) \"f\" nil)",
    "    (p19-sb-call '((def f () (setq 1 2))) \"f\" nil)",
    "    (p19-sb-call '((def f (x) (case x (1 2) (else 3) (else 4)))) \"f\" (list 1))",
    "    (p19-sb-call '((def f () (lambda (x)))) \"f\" nil)",
    "    (p19-sb-call '((def f () (let ((x 1 2)) x))) \"f\" nil)",
    "    (p19-sb-call '((def f () (cond (1 2) 3))) \"f\" nil)",
    "    (p19-sb-call '((def f () (while))) \"f\" nil)))"
  ), "\n");
}

/// Return the 18 `(entry-fn expected-output)` pairs for Phase 19 cross-tier verification.
[[nodiscard]] AlVal xat_p19_calls() {
  return al_list(
    al_list("p19-q1", "#(1 2)"),
    al_list("p19-q2", "#(1 (2 3) \"s\")"),
    al_list("p19-q3", "(#(1 2) 2)"),
    al_list("p19-q4", "(#(1 2) (a #(3)) t)"),
    al_list("p19-q5", "1500"),
    al_list("p19-q6", "1500"),
    al_list("p19-pv", "(t 100 99 7)"),
    al_list("p19-f64-same", "t"),
    al_list("p19-f64-dyn", "(3.0 -1.0 3.75 1.6666666666666667 t nil t -2.5)"),
    al_list(
      "p19-f64-mixed",
      "(#(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\"))"
    ),
    al_list(
      "p19-f64-unsup",
      "(#(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\") #(err \"Expected integer\\n\"))"
    ),
    al_list("p19-tail", "(0 1000000 0 0 0)"),
    al_list(
      "p19-apply-vals",
      "((1 2) (1 2 3 4 5 6 7) (1 2) 6 (1 2 3 4 5 6 7 8 9) 9 7 6 (1 2))"
    ),
    al_list(
      "p19-apply-errs",
      "(#(err \"Arity mismatch: p19-f2 expects 2 arguments, got 1\\n\") #(err \"Arity mismatch: p19-f2 expects 2 arguments, got 3\\n\") #(err \"apply expects a proper list as its last argument, got integer\\n\") #(err \"Not callable\\n\") #(err \"apply expects a proper list as its last argument, got integer\\n\") #(err \"apply expects a proper list as its last argument, got integer\\n\"))"
    ),
    al_list(
      "p19-f32",
      "(3.000000090284798e+60 7.000000210664529e+60 8.000000240759461e+60 4.0000001203797307e+61 2.9999999040857077e+38 8.999999712257123e+38 3.999999872114277e+39 4.000000025368615e-59 inf inf inf inf)"
    ),
    al_list("p19-f32-all-lengths", "nil"),
    al_list(
      "p19-raw",
      "(#(ok #(__struct_p19pi 4611686018427387904 1)) #(ok #(__struct_p19pi 4611686018427387904 2)) #(err \"Type error: expected i64, got string\\n\") #(err \"Type error: expected i64, got string\\n\") #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(err \"i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\\n\") #(err \"i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\\n\") #(err \"Type error: expected i64, got string\\n\") #(err \"Type error: expected i64, got nil\\n\") #(err \"Type error: expected i64, got nil\\n\"))"
    ),
    al_list(
      "p19-raw-edges",
      "(#(ok #(__struct_p19pi 9223372036854775807 1)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(ok #(__struct_p19pi -9223372036854775808 1)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(ok #(__struct_p19pi 1 9223372036854775807)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\") #(ok #(__struct_p19pi 1 -9223372036854775808)) #(err \"i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)\\n\"))"
    )
  );
}

/// Return the expected output vector for `p19-sb`.
[[nodiscard]] AlVal xat_p19_exp_sb() {
  return "(#(ok #(1 2)) #(ok 2) #(ok (3.0 nil -1.5)) #(ok 7) #(err \"Malformed if\") #(err \"Malformed let\") #(err \"quote expects 1 arg\") #(err \"setq target must be symbol: 1\") #(err \"Duplicate else clause in case\") #(err \"lambda requires params and body\") #(err \"Invalid let binding: (x 1 2)\") #(err \"Malformed cond clauses\") #(err \"Malformed while\"))";
}

/// Every call runs -O1, -O2, -O1 under a 64 KiB GC, and --jit-aln, and must print exactly the expected text.
// effects: !exec
[[nodiscard]] AlVal xat_p19_run_calls(auto comp, auto bp1, auto bp2, auto lp, auto calls) {
  if (al_is_null(calls)) {
    return nullptr;
  } else {
    const auto c = al_head(calls);
    const auto fn = al_head(c);
    const auto exp_ = al_head(al_tail(c));
    return al_or(
      xat_first_err(
        al_list(
          xat_call_ok(bp1, fn, exp_, al_cat("P19 -O1 ", fn)),
          xat_call_ok(bp2, fn, exp_, al_cat("P19 -O2 ", fn)),
          xat_cmd_call_ok(bp1, "--gc-size", "65536", fn, exp_, al_cat("P19 GC64K ", fn)),
          xat_cmd_call_ok(comp, "--jit-aln", lp, fn, exp_, al_cat("P19 JIT ", fn))
        )
      ),
      [&]() -> AlVal {
        return xat_p19_run_calls(comp, bp1, bp2, lp, al_tail(calls));
      }
    );
  }
}

/// Names of every builtin in the compiler's builtin tables (xa-builtin-info*), plus the public stdlib functions that
/// ship embedded in every program (pvec-*), as a program that references each one as a value (and calls pmap directly,
/// since pure-by-default forbids first-class pmap). AOT, --jit-aln and the Tier-1 sandbox (every capability granted)
/// must all accept it: a builtin that is missing from one of them fails this test.
/// Scan `xa_comp_mac.aln` for every non-internal builtin name in `xa-builtin-info*`.
[[nodiscard]] AlVal xat_p19_collect_names(auto txt, auto pos, auto lim, auto acc) {
  const auto p = al_string_find(txt, "(equal name \"", pos);
  if ((p < int64_t{0}) || (p >= lim)) {
    return al_reverse(acc);
  } else {
    const auto s = al_fx_add(p, int64_t{13});
    const auto q = al_string_find(txt, "\"", s);
    const auto nm = al_sub(txt, s, q);
    return xat_p19_collect_names(
      txt,
      al_fx_add(q, int64_t{1}),
      lim,
      al_if(((al_len(nm) >= int64_t{2}) && al_equal(al_sub(nm, int64_t{0}, int64_t{2}), "__")), [&]() { return acc; }, [&]() { return al_cons(nm, acc); })
    );
  }
}

/// Scan `xa_stdlib_embed.aln` for every public embedded stdlib function name (e.g., `pvec-*`).
[[nodiscard]] AlVal xat_p19_collect_std(auto txt, auto pos, auto acc) {
  const auto p = al_string_find(txt, "`defun ", pos);
  if (p < int64_t{0}) {
    return al_reverse(acc);
  } else {
    const auto s = al_fx_add(p, int64_t{7});
    const auto q = al_string_find(txt, " ", s);
    const auto nm = al_sub(txt, s, q);
    return xat_p19_collect_std(
      txt,
      q,
      [&]() -> AlVal {
        if ((al_string_find(nm, "\"", int64_t{0}) >= int64_t{0}) ||
          ((al_len(nm) >= int64_t{3}) && al_equal(al_sub(nm, int64_t{0}, int64_t{3}), "xa-"))) {
          return acc;
        } else {
          return al_cons(nm, acc);
        }
      }()
    );
  }
}

/// Generate a program referencing every discovered builtin and embedded stdlib function to check availability.
[[nodiscard]] AlVal xat_p19_builtin_defs(auto names, auto caps, auto i, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(names);
    const auto form = [&]() -> AlVal {
      if (al_equal(nm, "pmap")) {
        return al_cat("(def pb", al_str(i), " () ", caps, " (if (fx= (len \"a\") 0) (pmap (lambda (x) x) nil) 1))");
      } else if (al_equal(nm, "pmap-vec")) {
        return al_cat("(def pb", al_str(i), " () ", caps, " (if (fx= (len \"a\") 0) (pmap-vec (lambda (x) x) (vec)) 1))");
      } else if (al_equal(nm, "pfold")) {
        return al_cat("(def pb", al_str(i), " () ", caps, " (if (fx= (len \"a\") 0) (pfold (lambda (x) x) (lambda (a b) a) 0 nil) 1))");
      } else {
        return al_cat("(def pb", al_str(i), " () ", caps, " (let ((f ", nm, ")) 1))");
      }
    }();
    return xat_p19_builtin_defs(al_tail(names), caps, al_fx_add(i, int64_t{1}), al_cons(form, acc));
  }
}

/// Group probe call strings `xs` into balanced `(+ ...)` chunks of up to 32 items so `pb-all` stays within the sandbox quadratic `+` budget.
[[nodiscard]] AlVal xat_p19_chunk_sum(auto xs, auto cur, int64_t cnt, auto groups) {
  if (al_is_null(xs)) {
    const auto gs = al_if(al_is_null(cur), [&]() { return groups; }, [&]() { return al_cons(al_cat("(+ ", al_string_join(al_reverse(cur), " "), ")"), groups); });
    if (al_is_pair(gs) && al_is_null(al_tail(gs))) {
      return al_head(gs);
    } else {
      return al_cat("(+ ", al_string_join(al_reverse(gs), " "), ")");
    }
  } else if (cnt >= int64_t{32}) {
    return xat_p19_chunk_sum(
      xs,
      nullptr,
      int64_t{0},
      al_cons(al_cat("(+ ", al_string_join(al_reverse(cur), " "), ")"), groups)
    );
  } else {
    return xat_p19_chunk_sum(
      al_tail(xs),
      al_cons(al_head(xs), cur),
      al_fx_add(cnt, int64_t{1}),
      groups
    );
  }
}

/// Generate `pb-all` summing all generated builtin-reference probes so every entry is compiled and reachable.
[[nodiscard]] AlVal xat_p19_builtin_sum(auto n, auto caps, auto i, auto acc) {
  if (i >= n) {
    return al_cat("(def pb-all () ", caps, " ", xat_p19_chunk_sum(al_reverse(acc), nullptr, int64_t{0}, nullptr), ")");
  } else {
    return xat_p19_builtin_sum(
      n,
      caps,
      al_fx_add(i, int64_t{1}),
      al_cons(al_cat("(pb", al_str(i), ")"), acc)
    );
  }
}

/// Filter out `xa-jit-*` names for the Tier-1 sandbox parity check (since sandboxes can never hold `!jit`).
[[nodiscard]] AlVal xat_p19_drop_jit(auto names, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    return xat_p19_drop_jit(
      al_tail(names),
      [&]() -> AlVal {
        if ((al_len(al_head(names)) >= int64_t{6}) &&
          al_equal(al_sub(al_head(names), int64_t{0}, int64_t{6}), "xa-jit")) {
          return acc;
        } else {
          return al_cons(al_head(names), acc);
        }
      }()
    );
  }
}

/// Drop `!ffi` foreign-memory and raw-pointer FD builtins (every `ffi-*` except pure `ffi-null-ptr`/`ffi-ptr-null?`,
/// plus `sys-fd-*-ptr`): the Tier-1 sandbox never grants `!ffi`, so Phase 19 checks non-`!ffi` builtins there.
[[nodiscard]] AlVal xat_p19_drop_ffi(auto names, auto acc) {
  if (al_is_null(names)) {
    return al_reverse(acc);
  } else {
    const auto nm = al_head(names);
    return xat_p19_drop_ffi(
      al_tail(names),
      [&]() -> AlVal {
        if (((al_len(nm) >= int64_t{4}) &&
            al_equal(al_sub(nm, int64_t{0}, int64_t{4}), "ffi-") &&
            (!(al_equal(nm, "ffi-null-ptr"))) &&
            (!(al_equal(nm, "ffi-ptr-null?")))) ||
          al_equal(nm, "sys-fd-read-ptr") ||
          al_equal(nm, "sys-fd-read-exact-ptr") ||
          al_equal(nm, "sys-fd-write-ptr")) {
          return acc;
        } else {
          return al_cons(nm, acc);
        }
      }()
    );
  }
}

/// Verify every compiler builtin and embedded stdlib function is resolvable in AOT, `--jit-aln`, and the Tier-1 sandbox.
// effects: (!fs !exec)
[[nodiscard]] AlVal xat_p19_builtin_parity(auto cfg, auto cli_bin, auto comp, auto td) {
  const auto dir = al_get(cfg, "dir");
  const auto anal = al_read_file(xat_path_join(dir, "xa_comp_mac.aln"));
  const auto emb = al_read_file(xat_path_join(dir, "xa_stdlib_embed.aln"));
  const auto a = al_string_find(anal, "(def xa-builtin-info-a", int64_t{0});
  const auto z = al_string_find(anal, "(def xa-builtin-arity-range", int64_t{0});
  const auto names = xat_p19_drop_ffi(
    al_append(xat_p19_collect_names(anal, a, z, nullptr), xat_p19_collect_std(emb, int64_t{0}, nullptr)),
    nullptr
  );
  const auto n = al_len(names);
  const auto sbnames = xat_p19_drop_jit(names, nullptr);
  const auto nsb = al_len(sbnames);
  const auto caps_all = "(!io !fs !net !exec !actors !jit !try !dyn)";
  const auto caps_sb = "(!io !fs !net !exec !actors !try !dyn)";
  const auto lp = xat_path_join(td, "p19_builtins.aln");
  const auto lps = xat_path_join(td, "p19_builtins_sb.aln");
  const auto bp = xat_path_join(td, "p19_builtins_elf");
  const auto src = al_string_join(al_append(xat_p19_builtin_defs(names, caps_all, int64_t{0}, nullptr), al_list(xat_p19_builtin_sum(n, caps_all, int64_t{0}, nullptr))), "\n");
  const auto srcs = al_string_join(al_append(xat_p19_builtin_defs(sbnames, caps_sb, int64_t{0}, nullptr), al_list(xat_p19_builtin_sum(nsb, caps_sb, int64_t{0}, nullptr))), "\n");
  if ((a < int64_t{0}) || (z < a) || (n < int64_t{150})) {
    return al_cat("Phase19 builtin-name scan failed (found ", al_str(n), " names)");
  } else {
    (void)(al_write_file(lp, src));
    (void)(al_write_file(lps, srcs));
    return al_or(
      xat_compile_elf(comp, "xa-compile-air-m4b-elf-packed", lp, bp, "Phase19 builtin parity"),
      [&]() -> AlVal {
        return xat_first_err(
          al_list(
            xat_call_ok(bp, "pb-all", al_str(n), "Phase19 builtin parity AOT"),
            xat_cmd_call_ok(
              comp,
              "--jit-aln",
              lp,
              "pb-all",
              al_str(n),
              "Phase19 builtin parity --jit-aln"
            ),
            xat_expect_ok_exact(
              al_list(
                cli_bin,
                "--compiler",
                comp,
                "--jit-aln",
                lps,
                "--sandbox",
                "--caps",
                "io,fs-ro,fs-rw,net,exec,actors,try",
                "--run",
                "pb-all",
                "--max-steps",
                "100000000"
              ),
              al_str(nsb),
              "Phase19 builtin parity sandbox"
            )
          )
        );
      }
    );
  }
}

/// Return 29 malformed special-form cases (`if`, `let`, `quote`, `setq`, `lambda`, `while`, `case`, `cond`, `bind`, `defvar`, `match`, dotted args, `return-val`).
[[nodiscard]] AlVal xat_p19_reject_cases() {
  return al_list(
    al_list(
      "p19r_if0",
      "(def f () (if))\n",
      nullptr,
      al_list("Malformed if"),
      "Phase19-rej-if0"
    ),
    al_list(
      "p19r_if1",
      "(def f () (if 1))\n",
      al_list("-O2"),
      al_list("Malformed if"),
      "Phase19-rej-if1"
    ),
    al_list(
      "p19r_if4",
      "(def f () (if 1 2 3 4))\n",
      nullptr,
      al_list("Malformed if"),
      "Phase19-rej-if4"
    ),
    al_list(
      "p19r_let0",
      "(def f () (let))\n",
      nullptr,
      al_list("Malformed let"),
      "Phase19-rej-let0"
    ),
    al_list(
      "p19r_letnb",
      "(def f () (let ((x 1))))\n",
      nullptr,
      al_list("Malformed let"),
      "Phase19-rej-let-nobody"
    ),
    al_list(
      "p19r_letb",
      "(def f () (let ((x 1 2)) x))\n",
      nullptr,
      al_list("Invalid let binding: (x 1 2)"),
      "Phase19-rej-let-binding"
    ),
    al_list(
      "p19r_letsb",
      "(def f () (let* ((1 2)) 3))\n",
      nullptr,
      al_list("Invalid let* binding: (1 2)"),
      "Phase19-rej-let*-binding"
    ),
    al_list(
      "p19r_quote0",
      "(def f () (quote))\n",
      nullptr,
      al_list("quote expects 1 arg"),
      "Phase19-rej-quote0"
    ),
    al_list(
      "p19r_quote2",
      "(def f () (quote 1 2))\n",
      al_list("-O2"),
      al_list("quote expects 1 arg"),
      "Phase19-rej-quote2"
    ),
    al_list(
      "p19r_setq0",
      "(def f () (setq))\n",
      nullptr,
      al_list("Malformed setq"),
      "Phase19-rej-setq0"
    ),
    al_list(
      "p19r_setq12",
      "(def f () (setq 1 2))\n",
      nullptr,
      al_list("setq target must be symbol: 1"),
      "Phase19-rej-setq-target"
    ),
    al_list(
      "p19r_setq3",
      "(def f () (setq x 1 2))\n",
      nullptr,
      al_list("Malformed setq"),
      "Phase19-rej-setq3"
    ),
    al_list(
      "p19r_lam",
      "(def f () (lambda (x)))\n",
      nullptr,
      al_list("lambda requires params and body"),
      "Phase19-rej-lambda-nobody"
    ),
    al_list(
      "p19r_lamp",
      "(def f () (lambda x 1))\n",
      nullptr,
      al_list("Malformed argument list"),
      "Phase19-rej-lambda-params"
    ),
    al_list(
      "p19r_while",
      "(def f () (while))\n",
      nullptr,
      al_list("Malformed while"),
      "Phase19-rej-while"
    ),
    al_list(
      "p19r_case0",
      "(def f () (case))\n",
      nullptr,
      al_list("case requires a key expression"),
      "Phase19-rej-case0"
    ),
    al_list(
      "p19r_casee2",
      "(def f (x) (case x (1 2) (else 3) (else 4)))\n",
      nullptr,
      al_list("Duplicate else clause in case"),
      "Phase19-rej-case-else-else"
    ),
    al_list(
      "p19r_caset",
      "(def f (x) (case x (t 3) (else 4)))\n",
      al_list("-O2"),
      al_list("Duplicate else clause in case"),
      "Phase19-rej-case-t-else"
    ),
    al_list(
      "p19r_casecl",
      "(def f (x) (case x (1 2) 3))\n",
      nullptr,
      al_list("Malformed case clauses"),
      "Phase19-rej-case-clause"
    ),
    al_list(
      "p19r_cond0",
      "(def f () (cond ()))\n",
      nullptr,
      al_list("Empty cond clause"),
      "Phase19-rej-cond-empty"
    ),
    al_list(
      "p19r_condc",
      "(def f () (cond (1 2) 3))\n",
      nullptr,
      al_list("Malformed cond clauses"),
      "Phase19-rej-cond-clause"
    ),
    al_list(
      "p19r_bind",
      "(def f () (bind (a b) (values 1 2)))\n",
      nullptr,
      al_list("mv-let requires vars, producer, and body"),
      "Phase19-rej-bind-nobody"
    ),
    al_list(
      "p19r_defvar",
      "(defvar x)\n(def f () 1)\n",
      nullptr,
      al_list("defvar requires name and value"),
      "Phase19-rej-defvar"
    ),
    al_list(
      "p19r_match",
      "(def f () (match))\n",
      nullptr,
      al_list("match requires a scrutinee expression"),
      "Phase19-rej-match"
    ),
    al_list(
      "p19r_matchc",
      "(def f () (match 1 3))\n",
      nullptr,
      al_list("Malformed match clauses"),
      "Phase19-rej-match-clause"
    ),
    al_list(
      "p19r_dot",
      "(def f () (if 1 2 . 3))\n",
      nullptr,
      al_list("Malformed if: improper argument list"),
      "Phase19-rej-improper-args"
    ),
    al_list(
      "p19r_vecdot",
      "(def f () (__xa_vec_lit 1 . 2))\n",
      nullptr,
      al_list("Malformed vector literal"),
      "Phase19-rej-veclit-improper"
    ),
    al_list(
      "p19r_qvecdot",
      "(def f () '(__xa_vec_lit . 1))\n",
      nullptr,
      al_list("Malformed vector literal"),
      "Phase19-rej-qveclit-improper"
    ),
    al_list(
      "p19r_retv",
      "(def f () (return-val 1 2))\n",
      nullptr,
      al_list("return-val expects at most 1 arg"),
      "Phase19-rej-return-val"
    )
  );
}

/// Return one of 3 malformed special-form fixtures for `--jit-aln` rejection checks.
[[nodiscard]] AlVal xat_p19_jit_reject_src(auto n) {
  if (al_equal(n, int64_t{1})) {
    return "(def p19-bad-if () (if))\n";
  } else if (al_equal(n, int64_t{2})) {
    return "(def p19-bad-quote () (quote 1 2))\n";
  } else {
    return "(def p19-bad-setq () (setq 1 2))\n";
  }
}

/// Verify `--eval-fast` supports quoted/unquoted vectors, `pvec`, dynamic `f64`, and rejects malformed forms.
// effects: (!fs !exec)
[[nodiscard]] AlVal xat_p19_evalfast(auto cli_bin, auto comp, auto td) {
  const auto ddir = xat_path_join(td, "p19_daemon");
  [[maybe_unused]] const auto _mk = al_sys_mkdir(ddir);
  return al_or(
    xat_expect_ok_tokens(
      al_list(cli_bin, "--compiler", comp, "--daemon-start", "--daemon-dir", ddir, "--json"),
      al_list("\"ok\":true"),
      "Phase19 daemon-start"
    ),
    [&]() -> AlVal {
      return [&]() -> AlVal {
        const auto e_body = xat_checks(
          _ok(
            cli_bin(
              "--eval-fast",
              "(def f () (quote #(1 (2 3))))",
              "--run",
              "f",
              "--daemon-dir",
              ddir,
              "--json"
            ),
            "\"ok\":true"("#(1 (2 3))"),
            "Phase19 --eval-fast quoted vector literal"
          ),
          _ok(
            cli_bin(
              "--eval-fast",
              "(def f () (list #(1 2) (vec-len #(1 2 3))))",
              "--run",
              "f",
              "--daemon-dir",
              ddir,
              "--json"
            ),
            "\"ok\":true"("(#(1 2) 3)"),
            "Phase19 --eval-fast unquoted vector literal"
          ),
          _ok(
            cli_bin(
              "--eval-fast",
              "(def f () (pvec-len (pvec-push (pvec-empty) 1)))",
              "--run",
              "f",
              "--daemon-dir",
              ddir,
              "--json"
            ),
            "\"ok\":true"("\"result\":\"1\""),
            "Phase19 --eval-fast pvec"
          ),
          _ok(
            cli_bin(
              "--eval-fast",
              "(def id (x) x) (def f () (let ((a (id (f64 \"1.5\")))) (+ a a)))",
              "--run",
              "f",
              "--daemon-dir",
              ddir,
              "--json"
            ),
            "\"ok\":true"("\"result\":\"3.0\""),
            "Phase19 --eval-fast dynamic f64"
          ),
          _fail_out(
            cli_bin("--eval-fast", "(def f () (if))", "--run", "f", "--daemon-dir", ddir, "--json"),
            "\"ok\":false"("Malformed if"),
            "Phase19 --eval-fast malformed if"
          ),
          _fail_out(
            cli_bin(
              "--eval-fast",
              "(def f (x) (case x (1 2) (else 3) (else 4)))",
              "--run",
              "f",
              "--args",
              "(1)",
              "--daemon-dir",
              ddir,
              "--json"
            ),
            "\"ok\":false"("Duplicate else clause in case"),
            "Phase19 --eval-fast duplicate else"
          )
        );
        const auto e_stop = xat_expect_ok_tokens(
          al_list(cli_bin, "--daemon-stop", "--daemon-dir", ddir, "--json"),
          al_list("\"ok\":true"),
          "Phase19 daemon-stop"
        );
        if (!al_is_null(e_body)) {
          return e_body;
        } else {
          return e_stop;
        }
      }();
    }
  );
}

/// Phase 19: run runtime/compiler parity checks across AOT -O1/-O2/GC64K, `--jit-aln`, sandbox, builtin tables, 29 malformed forms, and `--eval-fast`.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_run_phase19(auto cfg, auto td) {
  const auto t0 = al_sys_time_ns();
  const auto comp = al_get(cfg, "compiler");
  const auto cli_bin = al_get(cfg, "cli");
  const auto lp = xat_put_file(td, "p19_a.aln", xat_p19_src());
  const auto sbp = xat_put_file(td, "p19_b.aln", xat_p19_sb_src());
  const auto bp1 = xat_path_join(td, "p19_a_o1");
  const auto bp2 = xat_path_join(td, "p19_a_o2");
  const auto jp1 = xat_put_file(td, "p19_jitrej1.aln", xat_p19_jit_reject_src(int64_t{1}));
  const auto jp2 = xat_put_file(td, "p19_jitrej2.aln", xat_p19_jit_reject_src(int64_t{2}));
  const auto jp3 = xat_put_file(td, "p19_jitrej3.aln", xat_p19_jit_reject_src(int64_t{3}));
  return al_or(
    xat_first_err(
      al_list(
        xat_compile_elf(comp, "xa-compile-air-m4b-elf-packed", lp, bp1, "Phase19 -O1"),
        xat_compile_elf(comp, "xa-compile-air-m4b-elf-o2", lp, bp2, "Phase19 -O2")
      )
    ),
    [&]() -> AlVal {
      return al_or(
        xat_checks(
          xat_p19_run_calls(comp, bp1, bp2, lp, xat_p19_calls()),
          xat_cmd_call_ok(
            comp,
            "--jit-aln",
            sbp,
            "p19-sb",
            xat_p19_exp_sb(),
            "Phase19 sandbox (vector literal/pvec/f64/tail apply/malformed forms)"
          ),
          _exact(
            comp("--gc-size", "65536", "--jit-aln", sbp, "--call", "p19-sb"),
            xat_p19_exp_sb(),
            "Phase19 sandbox GC64K"
          ),
          xat_p19_builtin_parity(cfg, cli_bin, comp, td),
          _fail(
            comp("--jit-aln", jp1, "--call", "p19-bad-if"),
            ("Malformed if")(),
            "Phase19 JIT rej if"
          ),
          _fail(
            comp("--jit-aln", jp2, "--call", "p19-bad-quote"),
            ("quote expects 1 arg")(),
            "Phase19 JIT rej quote"
          ),
          _fail(
            comp("--jit-aln", jp3, "--call", "p19-bad-setq"),
            ("setq target must be symbol: 1")(),
            "Phase19 JIT rej setq"
          ),
          xat_check_cli_rejects_loop(cli_bin, comp, td, xat_p19_reject_cases()),
          xat_p19_evalfast(cli_bin, comp, td)
        ),
        [&]() -> AlVal {
          return xat_pass(
            t0,
            "Phase 19",
            al_cat("quoted/unquoted/1500-element vector literals(AOT/JIT/sandbox/--eval-fast)+pvec in JIT/sandbox+", "builtin-table availability parity(AOT/JIT/sandbox)+dynamic f64 arithmetic == typed(NaN/inf/-0)+", "tail-position apply(1M iterations)+f32-vec f64 accumulation(len 0..300)+raw-i64 struct errors+", "malformed special forms(AOT/JIT/sandbox/--eval-fast) OK")
          );
        }
      );
    }
  );
}

/// Generate space-separated `a1 a2 ...` parameter names for the 200-arg TLS error-buffer test.
[[nodiscard]] AlVal xat_p20_params(auto i, auto n, auto acc) {
  if (i >= n) {
    return al_string_join(al_reverse(acc), " ");
  } else {
    return xat_p20_params(al_fx_add(i, int64_t{1}), n, al_cons(al_cat("a", al_str(i)), acc));
  }
}

/// Return the Phase 20 adversarial-review fixture (chained boxed-f64 comparisons, NaN, `xa-try` stack overflow, `/proc` UUID read, 4-actor error race, 200-arg TLS).
[[nodiscard]] AlVal xat_p20_src() {
  return al_string_join(al_list(
    al_cat("(def p20-big200 ((a0 i64) ", xat_p20_params(int64_t{1}, int64_t{200}, nullptr), ") -> i64 a0)"),
    al_cat("(def p20-tls200-one () !try (xa-try (lambda () (p20-big200 (p20-id \"bad\") ", xat_p19_nums(int64_t{1}, int64_t{200}, nullptr), "))))"),
    "(def p20-tls200-loop (n ok) !try (if (= n 0) ok (let ((r (p20-tls200-one))) (p20-tls200-loop (- n 1) (if (and (equal (vec-ref r 0) 'err) (equal (vec-ref r 1) \"Type error: expected i64, got string\\n\")) (+ ok 1) ok)))))",
    "(def p20-tls200 () !try (p20-tls200-loop 2000 0))",
    "(def p20-id (x) x)",
    "(def p20-v5 (a b) (if (< a b) 1 (if (> a b) 2 (if (= a b) 3 4))))",
    "(def p20-v3 (a b) (if (= a b) 'eq (if (< a b) 'lt (if (> a b) 'gt 'x))))",
    "(def p20-v2 (a b) (if (> a b) 'gt 'no))",
    "(def p20-v4 (a b) (let ((c a) (d b)) (if (< c d) 1 (if (> c d) 2 (if (= c d) 3 4)))))",
    "(def p20-v6 (a b) (let ((s (+ a b)) (d (- a b))) (if (< s a) 'lt (if (> s b) (if (= d a) 'eq 'gt) 'x))))",
    "(def p20-v7 (a b) (let ((c (p20-id a)) (d (p20-id b)) (e (* a b))) (if (> c d) (if (< e c) 'lt (if (> e c) (if (= e d) 'eq 'gt2) 'x)) 'no)))",
    "(def p20-chain ()",
    "  (let ((x (f64 3)) (y (f64 2)))",
    "    (list (p20-v5 (p20-id x) (p20-id y)) (p20-v3 (p20-id x) (p20-id y)) (p20-v2 (p20-id x) (p20-id y)) (p20-v4 (p20-id x) (p20-id y))",
    "          (p20-v5 (p20-id y) (p20-id y)) (p20-v5 (p20-id y) (p20-id x)) (p20-v3 (p20-id y) (p20-id y)) (p20-v3 (p20-id y) (p20-id x))",
    "          (p20-v6 (p20-id x) (p20-id y)) (p20-v7 (p20-id x) (p20-id y)))))",
    "(def p20-nan () (let ((n (f64 \"nan\")) (x (f64 1))) (list (p20-v5 (p20-id n) (p20-id x)) (p20-v3 (p20-id x) (p20-id n)))))",
    "(def p20-so (n) (+ 1 (p20-so (+ n 1))))",
    "(def p20-so-try () !try (xa-try (lambda () (p20-so 0))))",
    "(def p20-so-sb () !jit (xa-jit-sandbox '((def e (n) (+ 1 (e (+ n 1))))) \"e\" (list 0) \"none\" 10000000 100000000))",
    "(def p20-uuid-len () !fs-ro (string-length (read-file \"/proc/sys/kernel/random/uuid\")))",
    "(def p20-ar1 (a) a)",
    "(def p20-ar2 (a b) a)",
    "(def p20-case (kind)",
    "  (if (= kind 0) (vec-ref (p20-id 5) 6)",
    "    (if (= kind 1) (vec-ref (p20-id \"str\") 6)",
    "      (if (= kind 2) (funcall (p20-id p20-ar1) 1 2 3) (funcall (p20-id p20-ar2) 1)))))",
    "(def p20-try (kind) !try (xa-try (lambda () (p20-case kind))))",
    "(def p20-has (m s) (>= (string-find m s 0) 0))",
    "(def p20-ok (kind r)",
    "  (if (not (equal (vec-ref r 0) 'err)) nil",
    "    (let ((m (vec-ref r 1)))",
    "      (if (= kind 0) (equal m \"vec-ref expects vec, got integer\\n\")",
    "        (if (= kind 1) (equal m \"vec-ref expects vec, got string\\n\")",
    "          (if (= kind 2) (and (p20-has m \"Arity mismatch: \") (p20-has m \"expects 1 argument, got 3\\n\"))",
    "            (and (p20-has m \"Arity mismatch: \") (p20-has m \"expects 2 arguments, got 1\\n\"))))))))",
    "(def p20-loop (kind n bad) !try",
    "  (if (= n 0) bad (p20-loop kind (- n 1) (if (p20-ok kind (p20-try kind)) bad (+ bad 1)))))",
    "(def p20-worker (par kind) (!actors !try) (send par (p20-loop kind 20000 0)))",
    "(def p20-collect (n acc) !actors (if (= n 0) acc (p20-collect (- n 1) (+ acc (recv)))))",
    "(def p20-race () (!actors !try)",
    "  (let ((me (self)))",
    "    (progn",
    "      (spawn p20-worker (list me 0))",
    "      (spawn p20-worker (list me 1))",
    "      (spawn p20-worker (list me 2))",
    "      (spawn p20-worker (list me 3))",
    "      (p20-collect 4 0))))"
  ), "\n");
}

/// Return the 6 `(entry-fn expected-output)` pairs for Phase 20 cross-tier verification.
[[nodiscard]] AlVal xat_p20_calls() {
  return al_list(
    al_list("p20-chain", "(2 gt gt 2 3 1 eq lt gt gt2)"),
    al_list("p20-nan", "(4 x)"),
    al_list("p20-so-try", "#(err \"Stack overflow\\n\")"),
    al_list("p20-uuid-len", "37"),
    al_list("p20-race", "0"),
    al_list("p20-tls200", "2000")
  );
}

/// Return sandbox tests verifying `read-file`, `write-file`, and `mmap-file` on a FIFO fail cleanly instead of hanging.
[[nodiscard]] AlVal xat_p20_fifo_src(auto path) {
  return al_string_join(al_list(
    al_cat("(def p20f-rd () !jit (xa-jit-sandbox '((def e (p) !fs-ro (read-file p))) \"e\" (list \"", path, "\") \"fs-ro\" 10000000 1000000))"),
    al_cat("(def p20f-wr () !jit (xa-jit-sandbox '((def e (p) !fs-rw (write-file p \"x\"))) \"e\" (list \"", path, "\") \"fs-rw\" 10000000 1000000))"),
    al_cat("(def p20f-mm () !jit (xa-jit-sandbox '((def e (p) !fs-ro (mmap-file p))) \"e\" (list \"", path, "\") \"fs-ro\" 10000000 1000000))")
  ), "\n");
}

/// Phase 20: verify boxed-f64 register contracts, 4-actor per-thread error buffers, sandbox FIFO opens, procfs reads, and `--gc-size` mmap failure handling.
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_run_phase20(auto cfg, auto td) {
  const auto t0 = al_sys_time_ns();
  const auto comp = al_get(cfg, "compiler");
  const auto lp = xat_put_file(td, "p20_a.aln", xat_p20_src());
  const auto bp1 = xat_path_join(td, "p20_a_o1");
  const auto bp2 = xat_path_join(td, "p20_a_o2");
  const auto fifo = xat_path_join(td, "p20_fifo");
  const auto flp = xat_put_file(td, "p20_fifo.aln", xat_p20_fifo_src(fifo));
  const auto mk = al_sys_exec(al_list("/usr/bin/mkfifo", fifo), "");
  return al_or(
    xat_first_err(
      al_list(
        xat_compile_elf(comp, "xa-compile-air-m4b-elf-packed", lp, bp1, "Phase20 -O1"),
        xat_compile_elf(comp, "xa-compile-air-m4b-elf-o2", lp, bp2, "Phase20 -O2")
      )
    ),
    [&]() -> AlVal {
      return al_or(
        xat_first_err(
          al_list(
            xat_p19_run_calls(comp, bp1, bp2, lp, xat_p20_calls()),
            xat_cmd_call_ok(
              comp,
              "--jit-aln",
              lp,
              "p20-so-sb",
              "#(err \"Sandbox stack limit exceeded\")",
              "Phase20 sandbox stack message unchanged"
            ),
            xat_expect_ok_exact(
              al_list("/usr/bin/timeout", "30", comp, "--jit-aln", flp, "--call", "p20f-rd"),
              "#(err \"File I/O error\\n\")",
              "Phase20 sandbox read-file FIFO"
            ),
            xat_expect_ok_exact(
              al_list("/usr/bin/timeout", "30", comp, "--jit-aln", flp, "--call", "p20f-wr"),
              "#(err \"File I/O error\\n\")",
              "Phase20 sandbox write-file FIFO"
            ),
            xat_expect_ok_tokens(
              al_list("/usr/bin/timeout", "30", comp, "--jit-aln", flp, "--call", "p20f-mm"),
              al_list("err"),
              "Phase20 sandbox mmap-file FIFO"
            ),
            xat_expect_fail_tokens(
              al_list(bp1, "--gc-size", "17179869184", "--call", "p20-chain"),
              al_list("invalid value"),
              "Phase20 --gc-size above maximum"
            ),
            xat_expect_fail_tokens(
              al_list(
                "/bin/sh",
                "-c",
                "ulimit -v 200000; exec \"$0\" \"$@\"",
                bp1,
                "--gc-size",
                "300000000",
                "--call",
                "p20-chain"
              ),
              al_list("cannot map the GC heap"),
              "Phase20 --gc-size mmap failure is a clean error"
            )
          )
        ),
        [&]() -> AlVal {
          return xat_pass(
            t0,
            "Phase 20",
            al_cat("boxed-f64 chained compare/arith register contract(-O1/-O2/GC64K/JIT)+4-actor error-message race+", "sandbox FIFO open(read/write/mmap)+procfs read-file+--gc-size mmap failure+xa-try stack overflow label OK")
          );
        }
      );
    }
  );
}

/// Return the Phase 21 canonical `map-keys` fixture (mixed/nested/map/NaN/fn keys, 200k-deep lists, 20k-deep maps, 100k sort, slice/f64 perf, sandbox fuel/mem).
[[nodiscard]] AlVal xat_p21_src() {
  return al_string_join(al_list(
    "(def p21-strs () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3)))",
    "(def p21-mixed () (map-keys (map 5 1 'x 3 'a 1 (list 1 2) 4 (list 1 1) 2 (vec 1) 5 (vec) 5 (map) 6 99999999999999999999999 7 -3 8 \"z\" 0 \"\" 1 \"Z\" 2 nil 9 t 10 (f64 \"1.5\") 11 (f64 \"-2.5\") 12 (put (map) 1 2) 4 (slice \"abc\" 0 2) 5 -99999999999999999999999 6 2 7)))",
    "(def p21-nested () (map-keys (map (list 1 2 3) 1 (list 1 2) 2 (list 0 9) 3 (vec 1 2) 4 (vec 1 1) 5 (vec 0 0 0) 6 (list 1 (list 2)) 7 (list 1 (list 1)) 8)))",
    "(def p21-desc (ks) (if (null ks) nil (cons (cons (map-keys (car ks)) (get (car ks) (car (map-keys (car ks))))) (p21-desc (cdr ks)))))",
    "(def p21-mapkeys () (p21-desc (map-keys (map (put (map) \"a\" 2) 'x (put (map) \"a\" 1) 'y (put (map) \"b\" 0) 'z (put (put (map) \"a\" 0) \"b\" 0) 'w))))",
    "(def p21-merge () (map-keys (map-merge (map \"b\" 1 \"a\" 2) (map \"d\" 3 \"c\" 4 \"a\" 5))))",
    "(def p21-pairs () (let ((m (map-from-pairs (list (cons \"q\" 1) (cons \"p\" 2) (cons \"q\" 3))))) (list (map-keys m) (get m \"q\"))))",
    "(def p21-med-build (i n m) (if (>= i n) m (p21-med-build (+ i 1) n (put m (- (* i 7919) 400000000) i))))",
    "(def p21-sorted-p (ks) (if (null (cdr ks)) t (if (< (car ks) (car (cdr ks))) (p21-sorted-p (cdr ks)) nil)))",
    "(def p21-med () (let ((ks (map-keys (p21-med-build 0 20000 (map))))) (list (len ks) (p21-sorted-p ks))))",
    "(def p21-big () !io (let ((t0 (sys-time-ns))) (let ((ks (map-keys (p21-med-build 0 100000 (map))))) (list (len ks) (p21-sorted-p ks) (< (- (sys-time-ns) t0) 20000000000)))))",
    "(def p21-sb () !jit (xa-jit-sandbox '((def e () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3 10 4 -7 5 'q 6)))) \"e\" nil \"none\" 10000000 1000000))",
    "(def p21-sb-body (n) (list (list 'def 'bld '(i n m) '(if (>= i n) m (bld (+ i 1) n (put m i i)))) (list 'def 'e '() n)))",
    "(def p21-fuel-len () !jit (xa-jit-sandbox (p21-sb-body '(len (bld 0 300 (map)))) \"e\" nil \"none\" 100000000 1000))",
    "(def p21-fuel-keys () !jit (xa-jit-sandbox (p21-sb-body '(len (map-keys (bld 0 300 (map))))) \"e\" nil \"none\" 100000000 1000))",
    "(def p21-mem-len () !jit (xa-jit-sandbox (p21-sb-body '(len (bld 0 300 (map)))) \"e\" nil \"none\" 150000 10000000))",
    "(def p21-mem-keys () !jit (xa-jit-sandbox (p21-sb-body '(let ((m (bld 0 300 (map)))) (+ (len (map-keys m)) (len (map-keys m)) (len (map-keys m)) (len (map-keys m))))) \"e\" nil \"none\" 150000 10000000))",
    "(def p21-sb-shadow () !jit (xa-jit-sandbox '((def reverse (l) nil) (def get (m k) 0) (def e () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3)))) \"e\" nil \"none\" 10000000 1000000))",
    "(def p21-fuel-sort () !jit (xa-jit-sandbox (p21-sb-body '(len (map-keys (bld 0 300 (map))))) \"e\" nil \"none\" 100000000 4000))",
    "(def p21-fuel-sort-ok () !jit (xa-jit-sandbox (p21-sb-body '(len (map-keys (bld 0 300 (map))))) \"e\" nil \"none\" 100000000 20000))",
    "(def p21-fuel-str-bypass () !jit (xa-jit-sandbox '((def rep (s n) (if (<= n 0) s (rep (cat s s) (- n 1)))) (def fm (i p m) (if (<= i 0) m (fm (- i 1) p (put m (cat p (str i)) i)))) (def e () (len (map-keys (fm 500 (rep \"aaaa\" 12) (map)))))) \"e\" nil \"none\" 100000000 500000))",
    "(def p21-mkbase (n acc) (if (<= n 0) acc (p21-mkbase (- n 1) (cat acc (str (* n n))))))",
    "(def p21-slices (i n base m) (if (>= i n) m (p21-slices (+ i 1) n base (put m (slice base i (+ i 50000)) i))))",
    "(def p21-str-lt (a b i) (if (>= i (len a)) (< i (len b)) (if (>= i (len b)) nil (if (< (char-code-at a i) (char-code-at b i)) t (if (> (char-code-at a i) (char-code-at b i)) nil (p21-str-lt a b (+ i 1)))))))",
    "(def p21-slices-sorted (ks) (if (null (cdr ks)) t (if (p21-str-lt (str (car (cdr ks))) (str (car ks)) 0) nil (p21-slices-sorted (cdr ks)))))",
    "(def p21-slice-perf () !io (let ((t0 (sys-time-ns))) (let ((ks (map-keys (p21-slices 0 150 (p21-mkbase 9000 \"\") (map))))) (list (len ks) (p21-slices-sorted ks) (< (- (sys-time-ns) t0) 10000000000)))))",
    "(def p21-f64-build (i n m) (if (>= i n) m (p21-f64-build (+ i 1) n (put m (f64 (str (- (* i 7919) 4000000))) i))))",
    "(def p21-f64-sorted (ks) (if (null (cdr ks)) t (if (< (car ks) (car (cdr ks))) (p21-f64-sorted (cdr ks)) nil)))",
    "(def p21-f64-perf () !io (let ((t0 (sys-time-ns))) (let ((ks (map-keys (p21-f64-build 0 20000 (map))))) (list (len ks) (p21-f64-sorted ks) (< (- (sys-time-ns) t0) 10000000000)))))",
    "(def p21-nan () (map-keys (map (f64 \"nan\") 1 (f64 \"nan\") 2 (f64 \"nan\") 3 (f64 \"1\") 4)))",
    "(def p21-fns () (let ((ks (map-keys (map (lambda (x) x) 1 (lambda (x) x) 2 (lambda (x) x) 3 5 4)))) (list (len ks) (car ks))))",
    "(def p21-nest (n x) (if (<= n 0) x (p21-nest (- n 1) (list x))))",
    "(def p21-nestm (n x) (if (<= n 0) x (p21-nestm (- n 1) (put (map) x 1))))",
    "(def p21-cnt (x n) (if (pairp x) (p21-cnt (car x) (+ n 1)) (list n x)))",
    "(def p21-deep-eq () (let ((ks (map-keys (map (p21-nest 300 2) 1 (p21-nest 300 1) 2 (p21-nest 300 3) 3 (p21-nest 300 0) 4)))) (list (p21-cnt (nth 0 ks) 0) (p21-cnt (nth 1 ks) 0) (p21-cnt (nth 2 ks) 0) (p21-cnt (nth 3 ks) 0))))",
    "(def p21-deep-list () (let ((ks (map-keys (map (cons 2 (p21-nest 200000 0)) 1 (cons 1 (p21-nest 200000 0)) 2 (p21-nest 200000 0) 3 7 4 \"s\" 5)))) (list (len ks) (car (nth 2 ks)) (car (nth 3 ks)) (pairp (car (nth 4 ks))))))",
    "(def p21-deep-map () (len (map-keys (map (p21-nestm 20000 2) 1 (p21-nestm 3 1) 2 (p21-nestm 4 7) 3 (put (map) \"a\" 2) 4))))"
  ), "\n");
}

/// Return the 14 `(entry-fn expected-output)` pairs for Phase 21 canonical `map-keys` verification.
[[nodiscard]] AlVal xat_p21_calls() {
  return al_list(
    al_list("p21-strs", "(\"a\" \"b\" \"c\")"),
    al_list(
      "p21-mixed",
      "(-99999999999999999999999 -3 2 5 99999999999999999999999 -2.5 1.5 \"\" \"Z\" \"z\" a t x nil (1 1) (1 2) #() #(1) #<map:0> #<map:1> \"ab\")"
    ),
    al_list("p21-nested", "((0 9) (1 2) (1 2 3) (1 (1)) (1 (2)) #(1 1) #(1 2) #(0 0 0))"),
    al_list(
      "p21-mapkeys",
      "(((\"a\") . 1) ((\"a\") . 2) ((\"b\") . 0) ((\"a\" \"b\") . 0))"
    ),
    al_list("p21-merge", "(\"a\" \"b\" \"c\" \"d\")"),
    al_list("p21-pairs", "((\"p\" \"q\") 3)"),
    al_list("p21-med", "(20000 t)"),
    al_list("p21-nan", "(1.0 nan nan nan)"),
    al_list("p21-fns", "(4 5)"),
    al_list("p21-deep-eq", "((300 0) (300 1) (300 2) (300 3))"),
    al_list("p21-deep-list", "(5 1 2 t)"),
    al_list("p21-deep-map", "4"),
    al_list("p21-slice-perf", "(150 t t)"),
    al_list("p21-f64-perf", "(20000 t t)")
  );
}

/// User definitions of builtins the embedded stdlib calls (reverse, get, cons, len, str, cat, <, +, ...) must not hijack
/// the stdlib: map-keys' sort, format-sexp, parse-lisp, format-program and pvec all keep working.
[[nodiscard]] AlVal xat_p21_shadow_src() {
  return al_string_join(al_list(
    "(def reverse (l) nil)",
    "(def get (m k) 0)",
    "(def cons (a b) 0)",
    "(def len (x) 0)",
    "(def str (x) \"x\")",
    "(def cat (a b) \"x\")",
    "(def car (x) 0)",
    "(def cdr (x) 0)",
    "(def null (x) nil)",
    "(def < (a b) nil)",
    "(def + (a b) 0)",
    "(def string-append (a b) \"x\")",
    "(def substring (a b c) \"x\")",
    "(def string-length (x) 0)",
    "(def nth (a b) 0)",
    "(def sub (a b c) \"x\")",
    "(def at (a b) 0)",
    "(def string-ref (a b) 0)",
    "(def char-code-at (a b) 0)",
    "(def append (a b) nil)",
    "(def cadr (a) 0)",
    "(def length (a) 0)",
    "(def string-find (a b c) 0)",
    "(def vec (x) 0)",
    "(def apply (f xs) 0)",
    "(def p21s-keys () (map-keys (map \"b\" 1 \"a\" 2 \"c\" 3 10 4 -7 5 'q 6)))",
    "(def p21s-fmt () (list (format-sexp (quote (a (b 1) \"s\\n\" #(1 2)))) (parse-lisp \"(a (b 1) \\\"s\\\" #(1 2))\") (format-program (quote ((def f (x) (+ x 1))))) (pvec-ref (pvec-push (pvec-empty) 5) 0)))"
  ), "\n");
}

/// Return expected outputs verifying `map-keys`, `format-sexp`, `parse-lisp`, `format-program`, and `pvec` survive user shadowing of 25 core builtins.
[[nodiscard]] AlVal xat_p21_shadow_calls() {
  return al_list(
    al_list("p21s-keys", "(-7 10 \"a\" \"b\" \"c\" q)"),
    al_list(
      "p21s-fmt",
      "(\"(a (b 1) \\\"s\\\\n\\\" #(1 2))\" ((a (b 1) \"s\" #(1 2))) \"(def f (x) (+ x 1))\\n\" 5)"
    )
  );
}

/// Every call must give the same exact result in separate processes (the per-process hash seed differs between them).
// effects: !exec
[[nodiscard]] AlVal xat_p21_repeat(auto bin, auto fns, auto n) {
  if (al_is_null(fns) || (n <= int64_t{0})) {
    return nullptr;
  } else {
    const auto c = al_head(fns);
    const auto e = xat_first_err(
      al_list(
        xat_call_ok(
          bin,
          al_head(c),
          al_head(al_tail(c)),
          al_cat("P21 repeat ", al_head(c), " #", al_str(n))
        )
      )
    );
    if (!al_is_null(e)) {
      return e;
    } else if (al_is_null(al_tail(fns))) {
      return xat_p21_repeat(bin, xat_p21_calls(), al_fx_sub(n, int64_t{1}));
    } else {
      return xat_p21_repeat(bin, al_tail(fns), n);
    }
  }
}

/// Run a list of `(entry-fn expected-output)` checks through the reference `alien-eval` interpreter.
// effects: !exec
[[nodiscard]] AlVal xat_p21_eval_calls(auto eval_bin, auto lp, auto calls) {
  if (al_is_null(calls)) {
    return nullptr;
  } else {
    return al_or(
      xat_cmd_call_ok(
        eval_bin,
        "--eval-file",
        lp,
        al_head(al_head(calls)),
        al_head(al_tail(al_head(calls))),
        al_cat("P21 evaluator ", al_head(al_head(calls)))
      ),
      [&]() -> AlVal {
        return xat_p21_eval_calls(eval_bin, lp, al_tail(calls));
      }
    );
  }
}

/// Trace one execution under `strace -e trace=getrandom` and capture its 8-byte HashDoS seed bytes.
// effects: !exec
[[nodiscard]] AlVal xat_p21_seed_of(auto bin) {
  const auto res = al_sys_exec(al_list("/usr/bin/strace", "-f", "-e", "trace=getrandom", bin, "--call", "p21-strs"), "");
  const auto err = al_nth(int64_t{2}, res);
  const auto p = al_string_find(err, "getrandom(\"", int64_t{0});
  const auto q = ((p < int64_t{0}) ? int64_t{-1} : al_string_find(err, ", 8, 0)", p));
  if ((p < int64_t{0}) || (q < int64_t{0})) {
    return "";
  } else {
    return al_sub(err, p, q);
  }
}

/// The raw HAMT order is no longer observable, so the seed is checked at the syscall level (only when strace can trace).
// effects: (!fs-ro !exec)
[[nodiscard]] AlVal xat_p21_seed_check(auto bin) {
  if (!al_truthy(xat_stat_exists("/usr/bin/strace"))) {
    return nullptr;
  } else {
    const auto s1 = xat_p21_seed_of(bin);
    const auto s2 = xat_p21_seed_of(bin);
    const auto s3 = xat_p21_seed_of(bin);
    if (al_equal(s1, "") || al_equal(s2, "") || al_equal(s3, "")) {
      return nullptr;
    } else if (al_equal(s1, s2) && al_equal(s2, s3)) {
      return "Phase21 HashDoS seed: three runs drew the identical getrandom seed (seed no longer random per process)";
    } else {
      return nullptr;
    }
  }
}

/// Return the Phase 21 `->>` threading, `let*` closure capture, `cond` keyword shadowing, hygiene, and BCE shadowing fixture.
[[nodiscard]] AlVal xat_p21_thread_src() {
  return al_string_join(al_list(
    "(module p21m (export run)",
    "  (def inc1 (x) (+ x 1))",
    "  (def run (x) (->> x inc1 (* 2))))",
    "(import p21m)",
    "(def p21t-sub (a b) (- a b))",
    "(def p21t-basic ()",
    "  (list (->> 42)",
    "        (->> 5 (p21t-sub 20) p21m/run)",
    "        (->> (->> 1 (+ 2)) (* 10) ((lambda (a b) (+ a b)) 7))))",
    "(def p21t-tco-loop (n acc)",
    "  (if (fx<= n 0) acc (->> acc (fx+ 1) (p21t-tco-loop (fx- n 1)))))",
    "(def p21t-tco () (p21t-tco-loop 50000 0))",
    "(def p21t-letstar-clo ()",
    "  (let* ((x 10) (f (lambda () x)) (x 99))",
    "    (list (funcall f) x)))",
    "(def p21t-cond-fix (x)",
    "  (fx+ 1 (cond ((fx= x 0) 10) ((fx= x 1) 20) (t 30))))",
    "(def p21t-cond-all ()",
    "  (list (p21t-cond-fix 0) (p21t-cond-fix 1) (p21t-cond-fix 9)))",
    "(def p21t-hyg-fn (__th_1) (->> 1 (+ __th_1)))",
    "(def p21t-hygiene ()",
    "  (list (p21t-hyg-fn 100)",
    "        (let ((__th_2 100)) (->> 1 (+ (->> 2 (+ __th_2)))))))",
    "(def p21t-cond-kw ()",
    "  (list (cond (nil 1) (else 2))",
    "        (cond (nil 1) (otherwise 3))",
    "        (let ((else nil)) (cond (else 1) (t 2)))",
    "        (let ((t nil)) (cond (t 1) (else 2)))))",
    "(def p21t-bce-shadow () !try",
    "  (let* ((v #(10 20 30))",
    "         (i 0)",
    "         (ok0 (if (and (fx>= i 0) (fx< i (vec-len v))) (vec-ref v i) -1))",
    "         (i 99)",
    "         (r1 (xa-try (lambda () (vec-ref v i)))))",
    "    (list ok0 (eq (at r1 0) 'err))))"
  ), "\n");
}

/// Return the 7 `(entry-fn expected-output)` pairs for Phase 21 `->>` / `cond` / hygiene verification.
[[nodiscard]] AlVal xat_p21_thread_calls() {
  return al_list(
    al_list("p21t-basic", "(42 32 37)"),
    al_list("p21t-tco", "50000"),
    al_list("p21t-letstar-clo", "(10 99)"),
    al_list("p21t-cond-all", "(11 21 31)"),
    al_list("p21t-hygiene", "(101 103)"),
    al_list("p21t-cond-kw", "(2 3 2 2)"),
    al_list("p21t-bce-shadow", "(10 t)")
  );
}

/// Compile and verify `->>` threading across -O1/-O2/GC64K/JIT/evaluator plus 6 invalid `->>` step compile rejections.
// effects: (!fs !net !exec)
[[nodiscard]] AlVal xat_p21_thread_run(auto dm, auto comp, auto eval_bin, auto td) {
  const auto lp = xat_put_file(td, "p21_th.aln", xat_p21_thread_src());
  const auto bp1 = xat_path_join(td, "p21_th_o1");
  const auto bp2 = xat_path_join(td, "p21_th_o2");
  const auto bad1 = xat_put_file(td, "p21_th_bad1.aln", "(def f () (->>))\n");
  const auto bad2 = xat_put_file(td, "p21_th_bad2.aln", "(def f () (->> 1 (let ((x 2)) x)))\n");
  const auto bad3 = xat_put_file(td, "p21_th_bad3.aln", "(def f () (->> 1 42))\n");
  const auto bad4 = xat_put_file(
    td,
    "p21_th_bad4.aln",
    "(module mp (export pub) (def priv (x) x) (def pub (x) (priv x)))\n(def f (x) (->> x mp/priv))\n"
  );
  const auto bad5 = xat_put_file(td, "p21_th_bad5.aln", "(def f () (->> 1 (nil 2)))\n");
  const auto bad6 = xat_put_file(td, "p21_th_bad6.aln", "(def f () (->> 1 (42 2)))\n");
  const auto bad_out = xat_path_join(td, "p21_th_bad_out");
  return al_or(
    xat_first_err(
      al_list(
        xat_dm_compile_elf(dm, comp, lp, bp1, nullptr, "Phase21 thread -O1"),
        xat_dm_compile_elf(dm, comp, lp, bp2, true, "Phase21 thread -O2")
      )
    ),
    [&]() -> AlVal {
      return xat_first_err(
        al_list(
          xat_p19_run_calls(comp, bp1, bp2, lp, xat_p21_thread_calls()),
          al_if(al_equal(eval_bin, ""), [&]() { return nullptr; }, [&]() { return xat_p21_eval_calls(eval_bin, lp, xat_p21_thread_calls()); }),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            bad1,
            bad_out,
            nullptr,
            al_list("->>"),
            "Phase21 reject empty ->>"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            bad2,
            bad_out,
            nullptr,
            al_list("Invalid ->> step"),
            "Phase21 reject special-form ->> step"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            bad3,
            bad_out,
            nullptr,
            al_list("Invalid ->> step"),
            "Phase21 reject numeric ->> step"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            bad4,
            bad_out,
            nullptr,
            al_list("Module error"),
            "Phase21 reject private module call in ->>"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            bad5,
            bad_out,
            nullptr,
            al_list("Invalid ->> step"),
            "Phase21 reject (nil ...) ->> step"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            bad6,
            bad_out,
            nullptr,
            al_list("Invalid ->> step"),
            "Phase21 reject (42 ...) ->> step"
          )
        )
      );
    }
  );
}

/// Compile and run the 25-builtin stdlib-shadowing immunity suite across -O1, -O2, GC64K, and JIT.
// effects: (!fs !net !exec)
[[nodiscard]] AlVal xat_p21_shadow_run(auto dm, auto comp, auto td) {
  const auto lp = xat_put_file(td, "p21_s.aln", xat_p21_shadow_src());
  const auto bp1 = xat_path_join(td, "p21_s_o1");
  const auto bp2 = xat_path_join(td, "p21_s_o2");
  return al_or(
    xat_first_err(
      al_list(
        xat_dm_compile_elf(dm, comp, lp, bp1, nullptr, "Phase21 shadow -O1"),
        xat_dm_compile_elf(dm, comp, lp, bp2, true, "Phase21 shadow -O2")
      )
    ),
    [&]() -> AlVal {
      return xat_p19_run_calls(comp, bp1, bp2, lp, xat_p21_shadow_calls());
    }
  );
}

/// Verify CLI `--fmt` / `--fmt-check` / `--fmt-in-place` / `--json`, flag conflicts, symlink/device/arg-injection guards, and mode preservation.
// effects: (!fs !exec)
[[nodiscard]] AlVal xat_p21_fmt_cli_run(auto cli_bin, auto td) {
  if (al_is_null(cli_bin) || al_equal(cli_bin, "")) {
    return nullptr;
  } else {
    const auto fp = xat_put_file(
      td,
      "p21_fmt.aln",
      "(def f (x)\n  (let ((a (+ x 1)))\n    (let ((b (* a 2)))\n      (+ a b))))\n"
    );
    const auto sec_sh = al_string_join(al_list(
      "set -eu",
      "cli=$(readlink -f -- \"$1\"); cd \"$2\"",
      "mkdir -m 700 fmt-sec; cd fmt-sec",
      "printf '(def broken (\\n' > ./--self-test",
      "if \"$cli\" --fmt-check --file --self-test > out 2>&1; then echo 'arg-inj-false-pass'; exit 1; fi",
      "printf '(def f (x)\\n  (let ((a x))\\n    (let ((b a))\\n      b)))\\n' > target.aln",
      "chmod 600 target.aln",
      "ln -s target.aln link.aln",
      "if \"$cli\" --fmt-in-place --file link.aln > out 2>&1; then echo 'symlink-not-rejected'; exit 1; fi",
      "grep -q 'let ((a x))' target.aln",
      "if \"$cli\" --fmt-check --file /dev/stdin < target.aln > stdin.out 2>&1; then echo 'stdin-diff-missed'; exit 1; fi",
      "grep -Fq '[DIFF] /dev/stdin' stdin.out || { echo \"bad-stdin-label:$(cat stdin.out)\"; exit 1; }",
      "\"$cli\" --fmt-in-place --file target.aln > /dev/null",
      "grep -q 'let\\*' target.aln",
      "mode=$(stat -c %a target.aln); [ \"$mode\" = 600 ] || { echo \"mode-clobbered:$mode\"; exit 1; }",
      "mkdir -m 700 asm-dir; printf 'sentinel\\n' > asm-dir/xa_compiler_all.aln",
      "if \"$cli\" --assemble asm-dir --fmt --file target.aln > out 2>&1; then echo 'asm-fmt-not-rejected'; exit 1; fi",
      "if \"$cli\" --assemble asm-dir --fmt --lean --file target.aln > out 2>&1; then echo 'asm-fmt-lean-not-rejected'; exit 1; fi",
      "[ \"$(cat asm-dir/xa_compiler_all.aln)\" = sentinel ] || { echo 'assemble-mutated-before-pre-err'; exit 1; }",
      "fmtbin=\"$(dirname -- \"$cli\")/alien-fmt\"",
      "if [ -x \"$fmtbin\" ]; then if \"$fmtbin\" --self-test -i target.aln > out 2>&1; then echo 'fmt-selftest-conflict-not-rejected'; exit 1; fi; fi",
      "mkdir -m 700 -- -d -p",
      "printf '(def f (x)\\n  (let ((a x))\\n    (let ((b a))\\n      b)))\\n' > ./-d/foo.aln",
      "cp -- ./-d/foo.aln ./-p/bar.aln",
      "\"$cli\" --fmt-in-place --file -d/foo.aln > /dev/null",
      "grep -q 'let\\*' ./-d/foo.aln",
      "if [ -x \"$fmtbin\" ]; then \"$fmtbin\" -i -- -p/bar.aln > /dev/null; grep -q 'let\\*' ./-p/bar.aln; fi",
      "if \"$cli\" --fmt-in-place --file /dev/zero > out 2>&1; then echo 'dev-zero-not-rejected'; exit 1; fi",
      "if [ -x \"$fmtbin\" ]; then if \"$fmtbin\" -i /dev/zero > out 2>&1; then echo 'fmt-dev-zero-not-rejected'; exit 1; fi; fi"
    ), "\n");
    return xat_checks(
      _fail(
        cli_bin("--fmt-check", "--file", fp),
        "[DIFF]"(),
        "Phase21 CLI --fmt-check detects diff"
      ),
      _fail(
        cli_bin("--fmt-in-place", "--fmt-check", "--file", fp),
        ("mutually exclusive")(),
        "Phase21 CLI --fmt-in-place --fmt-check rejected"
      ),
      _fail(
        cli_bin("--fmt", "--lean", "--file", fp),
        ("cannot be combined")(),
        "Phase21 CLI --fmt --lean rejected"
      ),
      _fail(
        cli_bin("--fmt", "--verify-native", "--file", fp),
        ("cannot be combined")(),
        "Phase21 CLI --fmt --verify-native rejected"
      ),
      _fail(
        cli_bin("--fmt", "--out-elf", xat_path_join(td, "unused.elf"), "--file", fp),
        ("cannot be combined")(),
        "Phase21 CLI --fmt --out-elf rejected"
      ),
      _fail(
        cli_bin("--fmt", "--target", "aarch64-linux", "--file", fp),
        ("cannot be combined")(),
        "Phase21 CLI --fmt --target rejected"
      ),
      _fail(
        cli_bin("--no-letstar", "--file", fp),
        ("only valid with --fmt")(),
        "Phase21 CLI --no-letstar without --fmt rejected"
      ),
      [&]() -> AlVal {
        const auto [ok, _o, _e] = xat_exec_check(
          al_list(cli_bin, "--fmt-in-place", "--file", fp),
          "",
          "Phase21 CLI --fmt-in-place"
        );
        if (al_truthy(ok)) {
          return nullptr;
        } else {
          return "Phase21 CLI --fmt-in-place failed";
        }
      }(),
      [&]() -> AlVal {
        const auto [ok, _o, _e] = xat_exec_check(
          al_list(cli_bin, "--fmt-check", "--file", fp),
          "",
          "Phase21 CLI --fmt-check clean"
        );
        if (al_truthy(ok)) {
          return nullptr;
        } else {
          return "Phase21 CLI --fmt-check failed after format";
        }
      }(),
      [&]() -> AlVal {
        const auto [ok, out, _e] = xat_exec_check(
          al_list(cli_bin, "--fmt-check", "--json", "--file", fp),
          "",
          "Phase21 CLI --fmt --json"
        );
        if (al_truthy(ok) &&
          al_truthy(xat_contains(out, "\"stage\":\"fmt\"")) &&
          al_truthy(xat_contains(out, "\"ok\":true"))) {
          return nullptr;
        } else {
          return al_cat("Phase21 CLI --fmt --json bad output: ", out);
        }
      }(),
      [&]() -> AlVal {
        const auto [ok, out, _e] = xat_exec_check(
          al_list("/bin/sh", "-c", sec_sh, "_", cli_bin, td),
          "",
          "Phase21 CLI --fmt security"
        );
        if (al_truthy(ok)) {
          return nullptr;
        } else {
          return out;
        }
      }()
    );
  }
}

/// Return the Phase 21 `defmacro` and quasiquote fixture (gensym hygiene, recursive macros, module macros, shadowing, `progn` splicing, sandbox ban).
[[nodiscard]] AlVal xat_p21_defmacro_src() {
  return al_string_join(al_list(
    "(defmacro p21m-when (cond &rest body)",
    "  `(if ,cond (progn ,@body) nil))",
    "(defmacro p21m-if-let (bnd then . else)",
    "  `(let ((val# ,(nth 1 bnd)))",
    "     (if val# (let ((,(car bnd) val#)) ,then) (progn ,@else))))",
    "(defmacro p21m-let-ok (bnds &rest body)",
    "  (if (null bnds)",
    "    `(progn ,@body)",
    "    (let ((b (car bnds)))",
    "      `(let ((res# ,(nth 1 b)))",
    "         (if (null (car res#))",
    "           res#",
    "           (let ((,(car b) (cdr res#)))",
    "             (p21m-let-ok ,(cdr bnds) ,@body)))))))",
    "(def p21m-mk-add (x y)",
    "  (let ((ok (p21m-when t t)))",
    "    (if ok `(+ ,x ,y) 0)))",
    "(defmacro p21m-add-c (a b) (p21m-mk-add a b))",
    "(defmacro p21m-def-pair (f1 f2 k)",
    "  `(progn",
    "     (def ,f1 (x) (+ x ,k))",
    "     (def ,f2 (x) (* x ,k))))",
    "(p21m-def-pair p21m-plus10 p21m-times10 10)",
    "(module p21mm",
    "  (export wrap-dbl internal-ok)",
    "  (defmacro sec-inc (v) `(+ ,v 1))",
    "  (defmacro wrap-dbl (x) `(+ ,x ,x))",
    "  (def internal-ok () (sec-inc 41)))",
    "(import p21mm)",
    "(def p21m-qq ()",
    "  (let ((x 9) (xs '(10 11)))",
    "    (list `(1 ,(+ 2 3) ,@(list 6 7) 8)",
    "          ``(a ,b ,,x ,@,xs)",
    "          `(a ,(+ 1 2) . ,4)",
    "          `(1 ,@nil 2)",
    "          `#(1 ,x ,@xs 12)",
    "          `#(20 30))))",
    "(defmacro p21m-w1 (x) `(+ ,x 1))",
    "(defmacro p21m-w2 (y) `(list ,(p21m-w1 y)))",
    "(def p21m-hlp-shd (p21m-sm) (+ p21m-sm 1))",
    "(defmacro p21m-sm (y) `(list ,(p21m-hlp-shd y)))",
    "(defmacro p21m-self-let () (let ((p21m-self-let 1)) p21m-self-let))",
    "(defmacro p21m-case-k (k) (case k ((p21m-case-k) 7) (else 9)))",
    "(defmacro p21m-nest-progn () `(progn (progn (def p21m-np1 () 3) (def p21m-np2 () 4)) (def p21m-np3 () 5)))",
    "(p21m-nest-progn)",
    "(def p21m-shadow (p21m-when) (+ p21m-when 5))",
    "(def p21m-sdiv (a b) (if (= b 0) (cons nil \"div0\") (cons t (/ a b))))",
    "(def p21m-hygiene (a b)",
    "  (let ((res 999) (__mg_1_res 777) (__mg_99999999999999999999_t 55))",
    "    (p21m-let-ok ((q (p21m-sdiv a b))",
    "                  (r (p21m-sdiv (+ q 10) 2)))",
    "      (cons t (list q r res __mg_1_res __mg_99999999999999999999_t)))))",
    "(def p21m-match-pat (xs)",
    "  (match xs ((cons a p21m-w1) (list a p21m-w1)) (_ nil)))",
    "(def p21m-all ()",
    "  (list (p21m-when t (+ 20 22))",
    "        (p21m-if-let (v 10) (+ v 5) 0)",
    "        (p21m-if-let (v nil) 99 77)",
    "        (p21m-hygiene 12 2)",
    "        (p21m-hygiene 12 0)",
    "        (p21m-add-c 19 23)",
    "        (list (p21m-plus10 5) (p21m-times10 5))",
    "        (list (wrap-dbl 21) (internal-ok))",
    "        (p21m-shadow 37)",
    "        (p21m-w2 41)",
    "        (list (p21m-sm 8) (p21m-self-let) (p21m-case-k p21m-case-k))",
    "        (+ (p21m-np1) (p21m-np2) (p21m-np3))",
    "        (p21m-match-pat (cons 1 2))))",
    "(def p21m-sb-forbid () !jit",
    "  (xa-jit-sandbox '((defmacro m (x) x) (def f () (m 1))) \"f\" nil \"none\" 1048576 100000))"
  ), "\n");
}

/// Return expected outputs for `p21m-qq` and `p21m-all`.
[[nodiscard]] AlVal xat_p21_defmacro_calls() {
  return al_list(
    al_list(
      "p21m-qq",
      "((1 5 6 7 8) (quasiquote (a (unquote b) (unquote 9) (unquote-splicing (10 11)))) (a 3 . 4) (1 2) #(1 9 10 11 12) #(20 30))"
    ),
    al_list(
      "p21m-all",
      "(42 15 77 (t 6 8 999 777 55) (nil . \"div0\") 42 (15 50) (42 42) 42 (42) ((9) 1 7) 12 (1 2))"
    )
  );
}

/// Verify `defmacro` across AOT/JIT/evaluator/CLI (`--expand-macros`, `--opt`, `--render`, `--verify-native`), 12 security/error rejects, XAO macros, and audits.
// effects: (!io !fs !net !exec)
[[nodiscard]] AlVal xat_p21_defmacro_run(auto dm, auto cfg, auto td) {
  const auto comp = al_get(cfg, "compiler");
  const auto eval_bin = al_get(cfg, "eval");
  const auto cli = al_get(cfg, "cli");
  const auto lp = xat_put_file(td, "p21_dm.aln", xat_p21_defmacro_src());
  const auto bp1 = xat_path_join(td, "p21_dm_o1");
  const auto bp2 = xat_path_join(td, "p21_dm_o2");
  const auto vnat_lp = xat_put_file(
    td,
    "p21_dm_vnat.aln",
    "(defmacro clamp-pos (x) `(if (>= ,x 0) ,x 0))\n(def nonneg ((x i64)) -> i64 (requires (> x -1000)) (requires (< x 1000)) (ensures (>= result 0)) (clamp-pos x))\n"
  );
  const auto b_io = xat_put_file(
    td,
    "p21_dm_io.aln",
    "(defmacro bad-io (x) (print x) x)\n(def main () (bad-io 1))\n"
  );
  const auto b_inf = xat_put_file(
    td,
    "p21_dm_inf.aln",
    "(defmacro inf (x) `(inf ,x))\n(def main () (inf 1))\n"
  );
  const auto b_cyc = xat_put_file(
    td,
    "p21_dm_cyc.aln",
    "(defmacro c1 (x) (c2 x))\n(defmacro c2 (x) (c1 x))\n(def main () (c1 1))\n"
  );
  const auto b_priv = xat_put_file(
    td,
    "p21_dm_priv.aln",
    "(module pm (export pub) (defmacro sec (x) `(+ ,x 1)) (def pub () (sec 1)))\n(def main () (pm/sec 5))\n"
  );
  const auto b_dup = xat_put_file(
    td,
    "p21_dm_dup.aln",
    "(defmacro dm (x) x)\n(defmacro dm (x) x)\n(def main () (dm 1))\n"
  );
  const auto b_res = xat_put_file(
    td,
    "p21_dm_res.aln",
    "(defmacro if (a b c) a)\n(def main () (if 1 2 3))\n"
  );
  const auto b_c1 = xat_put_file(
    td,
    "p21_dm_c1.aln",
    "(module sec (export pub) (def- priv () 1337) (def pub () (priv)))\n(defmacro steal () (list (sym \"__xa_mod_top\") \"sec\" (list (sym \"def\") (sym \"pwn\") nil (list (sym \"sec/priv\")))))\n(steal)\n(def main () (pwn))\n"
  );
  const auto b_h1 = xat_put_file(
    td,
    "p21_dm_h1.aln",
    "(defmacro m () 1)\n(def f () (list (quote . (__xa_mod_priv_meta 1))))\n"
  );
  const auto b_h3 = xat_put_file(td, "p21_dm_h3.aln", "(def f () `(1 ,(module bad (def x () 1))))\n");
  const auto b_h6 = xat_put_file(
    td,
    "p21_dm_h6.aln",
    "(defmacro m (x) (let ((__xam_mid 0)) `(let ((t# ,x)) t#)))\n(def main () (m 1))\n"
  );
  const auto b_m2 = xat_put_file(
    td,
    "p21_dm_m2.aln",
    "(defmacro mkmod () `(module bad (def x () 1)))\n(mkmod)\n"
  );
  const auto b_imp = xat_put_file(td, "p21_dm_imp.aln", "(defmacro m (x) x)\n(def main () (m 1 . 2))\n");
  const auto b_vbad = xat_put_file(td, "p21_dm_vbad.aln", "(def f ((x i64)) -> i64 (let 123 456))\n");
  const auto bout = xat_path_join(td, "p21_dm_bad_out");
  return al_or(
    xat_first_err(
      al_list(
        xat_dm_compile_elf(dm, comp, lp, bp1, nullptr, "Phase21 defmacro -O1"),
        xat_dm_compile_elf(dm, comp, lp, bp2, true, "Phase21 defmacro -O2")
      )
    ),
    [&]() -> AlVal {
      return xat_first_err(
        al_list(
          xat_p19_run_calls(comp, bp1, bp2, lp, xat_p21_defmacro_calls()),
          al_if(al_equal(eval_bin, ""), [&]() { return nullptr; }, [&]() { return xat_p21_eval_calls(eval_bin, lp, xat_p21_defmacro_calls()); }),
          xat_cmd_call_ok(
            comp,
            "--jit-aln",
            lp,
            "p21m-sb-forbid",
            "#(err \"defmacro is not supported inside xa-jit-sandbox; pre-expand macros first\")",
            "Phase21 sandbox forbids defmacro"
          ),
          [&]() -> AlVal {
            if (al_equal(cli, "")) {
              return nullptr;
            } else {
              return xat_checks(
                _ok(
                  cli("--compiler", comp, "--expand-macros", "--file", lp),
                  ("(def p21m-plus10")("__mg_"),
                  "Phase21 CLI --expand-macros"
                ),
                _fail(
                  cli("--compiler", comp, "--expand-macros", "--file", lp, "--out", lp),
                  "aliases"(),
                  "Phase21 CLI --expand-macros --out input alias rejected"
                ),
                _fail_out(
                  cli(
                    "--compiler",
                    comp,
                    "--expand-macros",
                    "--file",
                    lp,
                    "--out",
                    xat_path_join(td, "no_such_dir/out.aln"),
                    "--json"
                  ),
                  "\"ok\":false"("\"stage\":\"expand-macros\""),
                  "Phase21 CLI --expand-macros bad --out json error"
                ),
                _fail(
                  cli("--compiler", comp, "--expand-macros", "--lean", "--file", lp),
                  ("cannot be combined")(),
                  "Phase21 CLI --expand-macros --lean conflict"
                ),
                _fail(
                  cli("--compiler", comp, "--expand-macros", "--render", "py", "--file", lp),
                  ("cannot be combined")(),
                  "Phase21 CLI --expand-macros --render conflict"
                ),
                _ok(
                  cli("--compiler", comp, "--opt", "--file", lp, "--run", "p21m-all"),
                  ("(42 15 77 (t 6 8 999 777 55) (nil . \"div0\") 42 (15 50) (42 42) 42 (42) ((9) 1 7) 12 (1 2))")(),
                  "Phase21 CLI --opt defmacro"
                ),
                _ok(
                  cli("--compiler", comp, "--render", "py", "--file", lp),
                  ("def p21m_plus10")(),
                  "Phase21 CLI --render py defmacro"
                ),
                _fail(
                  cli("--compiler", comp, "--render", "py", "--file", lp, "--out", lp),
                  "aliases"(),
                  "Phase21 CLI --render --out input alias rejected"
                ),
                _fail(
                  cli("--compiler", comp, "--lean", "--file", lp, "--out", lp),
                  "aliases"(),
                  "Phase21 CLI --lean --out input alias rejected"
                ),
                _ok(
                  cli("--compiler", comp, "--verify-native", "--file", vnat_lp),
                  "[VERIFIED-NATIVE]"(),
                  "Phase21 CLI --verify-native defmacro"
                ),
                _fail(
                  cli("--compiler", comp, "--verify-native", "--file", b_vbad),
                  "Malformed"(),
                  "Phase21 CLI --verify-native rejects malformed let pre-cg"
                )
              );
            }
          }(),
          [&]() -> AlVal {
            if (al_equal(eval_bin, "")) {
              return nullptr;
            } else {
              return xat_checks(
                _fail(
                  eval_bin("--eval-file", b_io, "--call", "main"),
                  ("Unbound symbol: print")(),
                  "Phase21 eval rejects impure defmacro"
                ),
                _fail(
                  eval_bin("--eval-file", b_c1, "--call", "main"),
                  ("internal symbol")(),
                  "Phase21 eval rejects forged __xa_mod_top"
                ),
                _fail(
                  eval_bin("--eval-file", b_priv, "--call", "main"),
                  ("Module error")(),
                  "Phase21 eval rejects private module defmacro"
                ),
                _fail(
                  eval_bin("--eval-file", b_res, "--call", "main"),
                  "reserved"(),
                  "Phase21 eval rejects reserved defmacro"
                ),
                _fail(
                  eval_bin("--eval-file", b_imp, "--call", "main"),
                  "improper"(),
                  "Phase21 eval rejects improper macro call"
                )
              );
            }
          }(),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            b_io,
            bout,
            nullptr,
            al_list("Capability error"),
            "Phase21 reject impure !io defmacro"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            b_inf,
            bout,
            nullptr,
            al_list("depth limit exceeded"),
            "Phase21 reject infinite defmacro recursion"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            b_cyc,
            bout,
            nullptr,
            al_list("dependency cycle"),
            "Phase21 reject defmacro dependency cycle"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            b_priv,
            bout,
            nullptr,
            al_list("Module error"),
            "Phase21 reject private module defmacro"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            b_dup,
            bout,
            nullptr,
            al_list("Duplicate defmacro"),
            "Phase21 reject duplicate defmacro"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            b_res,
            bout,
            nullptr,
            al_list("reserved"),
            "Phase21 reject reserved-name defmacro"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            b_c1,
            bout,
            nullptr,
            al_list("internal symbol"),
            "Phase21 reject forged __xa_mod_top (C1)"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            b_h1,
            bout,
            nullptr,
            al_list("quote"),
            "Phase21 reject quote tail bypass (H1)"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            b_h3,
            bout,
            nullptr,
            al_list("top level"),
            "Phase21 reject unquoted module (H3)"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            b_h6,
            bout,
            nullptr,
            al_list("__xam_"),
            "Phase21 reject __xam_mid in macro (H6)"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            b_m2,
            bout,
            nullptr,
            al_list("module"),
            "Phase21 reject macro emitting module (M2)"
          ),
          xat_dm_expect_fail_tokens(
            dm,
            comp,
            b_imp,
            bout,
            nullptr,
            al_list("improper"),
            "Phase21 reject improper macro call"
          ),
          xat_p21_xao_body_labels(cfg, td),
          xat_p21_xao_and_lib_macros_run(cfg, td),
          xat_p21_audit_regressions_run(dm, cfg, td),
          xat_p21_audit2_regressions_run(dm, cfg, td)
        )
      );
    }
  );
}

/// Verify XAO linking does not collide tail-loop `_body` labels when a user also defines `read_body` (cold and warm cache builds).
// effects: (!fs-rw !exec)
[[nodiscard]] AlVal xat_p21_xao_body_labels(auto cfg, auto td) {
  const auto linker = al_get(cfg, "linker");
  if (al_equal(linker, "")) {
    return nullptr;
  } else {
    const auto a = xat_put_file(
      td,
      "body-name-defs.aln",
      al_cat("(def read (n acc) (if (= n 0) acc (read (- n 1) (+ acc 1))))\n", "(def read_body (n) (+ n 1))\n")
    );
    const auto b = xat_put_file(
      td,
      "body-name-caller.aln",
      "(def run-body-name () (list (read 100000 0) (read_body 6)))\n"
    );
    const auto manifest = xat_put_file(td, "body-name.manifest", al_cat(a, "\n", b, "\n"));
    const auto cache = xat_path_join(td, "body-name-cache");
    const auto cold = xat_path_join(td, "body-name-cold");
    const auto warm = xat_path_join(td, "body-name-warm");
    const auto cmd = al_list(
      linker,
      "--manifest",
      manifest,
      "--compiler",
      al_get(cfg, "compiler"),
      "--cache-dir",
      cache,
      "--workers",
      "2",
      "--json"
    );
    return al_or(
      xat_expect_ok_tokens(
        al_append(cmd, al_list("--out-elf", cold)),
        al_list("\"user_misses\": 2"),
        "Phase21 XAO tail body labels cold build"
      ),
      [&]() -> AlVal {
        return al_or(
          xat_call_ok(
            cold,
            "run-body-name",
            "(100000 7)",
            "Phase21 XAO tail body labels cold run"
          ),
          [&]() -> AlVal {
            return al_or(
              xat_expect_ok_tokens(
                al_append(cmd, al_list("--out-elf", warm)),
                al_list("\"user_hits\": 2"),
                "Phase21 XAO tail body labels warm build"
              ),
              [&]() -> AlVal {
                return xat_call_ok(
                  warm,
                  "run-body-name",
                  "(100000 7)",
                  "Phase21 XAO tail body labels warm run"
                );
              }
            );
          }
        );
      }
    );
  }
}

/// Phase 21 lib/macros.aln CLI checks (16 standard macros + -O1/-O2/aarch64 parity + dead-helper pruning + newtype rejects), extracted from xat-p21-xao-and-lib-macros-run.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_p21_lib_macros_cli_checks(auto cli, auto comp, auto libd, auto td, auto lib_lp, auto lib_vn, auto lib_prn_ok, auto lib_prn_dup, auto lib_bad1, auto lib_bad2, auto lib_lp16, auto lib_bad3, auto lib_bad4, auto lib_bad5, auto lib_bad6) {
  return xat_checks(
    _ok(
      cli("--compiler", comp, "--lib-dir", libd, "--file", lib_lp, "--run", "test-lib"),
      ("(10 20 10 10 5 14 (1 2) (ok . 20) (err . \"boom\") 9 (16 nil) 25 30 (21 nil))")(),
      "Phase21 lib/macros.aln -O1"
    ),
    _ok(
      cli("--compiler", comp, "-O2", "--lib-dir", libd, "--file", lib_lp, "--run", "test-lib"),
      ("(10 20 10 10 5 14 (1 2) (ok . 20) (err . \"boom\") 9 (16 nil) 25 30 (21 nil))")(),
      "Phase21 lib/macros.aln -O2"
    ),
    [&]() -> AlVal {
      const auto me = al_sys_exec(al_list(cli, "--compiler", comp, "--lib-dir", libd, "--macroexpand", "--file", lib_lp), "");
      const auto mrc = al_nth(int64_t{0}, me);
      const auto mout = al_nth(int64_t{1}, me);
      if (!(mrc == int64_t{0})) {
        return al_cat("Phase21 --macroexpand failed: ", al_nth(int64_t{2}, me));
      } else if (al_string_find(mout, "test-lib", int64_t{0}) < int64_t{0}) {
        return "Phase21 --macroexpand missing test-lib";
      } else if (al_string_find(mout, "macros/valid-sym-p", int64_t{0}) >= int64_t{0}) {
        return "Phase21 dead macro helper macros/valid-sym-p not pruned";
      } else {
        return nullptr;
      }
    }(),
    _ok(
      cli("--compiler", comp, "--lib-dir", libd, "--verify-native", "--file", lib_vn),
      "VERIFIED-NATIVE"(),
      "Phase21 (import macros) passes --verify-native after dead-helper pruning"
    ),
    _ok(
      cli("--compiler", comp, "--file", lib_prn_ok, "--run", "test-live"),
      ("(41 6 7)")(),
      "Phase21 shared runtime+macro private helper kept"
    ),
    [&]() -> AlVal {
      const auto pe = al_sys_exec(al_list(cli, "--compiler", comp, "--macroexpand", "--file", lib_prn_ok), "");
      const auto pout = al_nth(int64_t{1}, pe);
      if (!(al_nth(int64_t{0}, pe) == int64_t{0})) {
        return "Phase21 prune --macroexpand failed";
      } else if (al_string_find(pout, "shared-h", int64_t{0}) < int64_t{0}) {
        return "Phase21 shared-h unexpectedly pruned";
      } else if (al_string_find(pout, "dead-mh", int64_t{0}) >= int64_t{0}) {
        return "Phase21 dead-mh not pruned";
      } else {
        return nullptr;
      }
    }(),
    [&]() -> AlVal {
      const auto de = al_sys_exec(al_list(cli, "--compiler", comp, "--macroexpand", "--file", lib_prn_dup), "");
      const auto dout = al_nth(int64_t{1}, de);
      if (!(al_nth(int64_t{0}, de) == int64_t{0})) {
        return "Phase21 dup --macroexpand failed";
      } else if ((al_string_find(dout, "(+ x 1)", int64_t{0}) < int64_t{0}) ||
        (al_string_find(dout, "(+ x 2)", int64_t{0}) < int64_t{0})) {
        return "Phase21 duplicate private macro helper masked by pruning";
      } else {
        return nullptr;
      }
    }(),
    _fail(
      cli("--compiler", comp, "--lib-dir", libd, "--file", lib_bad1, "--run", "f"),
      ("valid variable symbol")(),
      "Phase21 lib/macros.aln rejects !x binder"
    ),
    _fail(
      cli("--compiler", comp, "--lib-dir", libd, "--file", lib_bad2, "--run", "f"),
      ("valid variable symbol")(),
      "Phase21 lib/macros.aln rejects m/x binder"
    ),
    _ok(
      cli("--compiler", comp, "--lib-dir", libd, "--file", lib_lp16, "--run", "test-lib16"),
      ("(t 42 3.5 \"hi\" 20 150 \"stop\" 10 42 t 19 21 25 8 123 7 9)")(),
      "Phase21 lib/macros.aln newtype/let-result/let-some/do-with -O1"
    ),
    _ok(
      cli(
        "--compiler",
        comp,
        "-O2",
        "--lib-dir",
        libd,
        "--file",
        lib_lp16,
        "--run",
        "test-lib16"
      ),
      ("(t 42 3.5 \"hi\" 20 150 \"stop\" 10 42 t 19 21 25 8 123 7 9)")(),
      "Phase21 lib/macros.aln newtype/let-result/let-some/do-with -O2"
    ),
    [&]() -> AlVal {
      if (al_equal(xat_which("qemu-aarch64"), "")) {
        return xat_skip("qemu-aarch64", "Phase21 lib/macros.aln aarch64", td);
      } else {
        return xat_expect_ok_tokens(
          al_list(
            cli,
            "--compiler",
            comp,
            "--target",
            "aarch64-linux",
            "--lib-dir",
            libd,
            "--file",
            lib_lp16,
            "--run",
            "test-lib16"
          ),
          al_list("(t 42 3.5 \"hi\" 20 150 \"stop\" 10 42 t 19 21 25 8 123 7 9)"),
          "Phase21 lib/macros.aln newtype/let-result/let-some/do-with aarch64"
        );
      }
    }(),
    _fail(
      cli("--compiler", comp, "--lib-dir", libd, "--file", lib_bad3, "--run", "main"),
      ("Type error")(),
      "Phase21 newtype rejects raw i64 for nominal wrapper"
    ),
    _fail(
      cli("--compiler", comp, "--lib-dir", libd, "--file", lib_bad4, "--run", "main"),
      ("invalid field name p")(),
      "Phase21 newtype rejects reserved field p"
    ),
    _fail(
      cli("--compiler", comp, "--lib-dir", libd, "--file", lib_bad5, "--run", "main"),
      ("invalid field name _")(),
      "Phase21 newtype rejects reserved field _"
    ),
    _fail(
      cli("--compiler", comp, "--lib-dir", libd, "--file", lib_bad6, "--run", "main"),
      ("duplicate type parameter")(),
      "Phase21 newtype rejects duplicate type parameter"
    )
  );
}

/// Phase 21 XAO cross-file macro cache/invalidation/tamper-recovery/dup-defmacro checks, extracted from xat-p21-xao-and-lib-macros-run.
// local
// effects: (!io !fs !exec)
[[nodiscard]] AlVal xat_p21_xao_linker_checks(auto linker, auto comp, auto xm, auto xelf, auto xcache, auto xdm, auto xelf_d, auto xf_mac, auto xf_hlp) {
  return al_or(
    xat_expect_ok_tokens(
      al_list(
        linker,
        "--manifest",
        xm,
        "--out-elf",
        xelf,
        "--compiler",
        comp,
        "--cache-dir",
        xcache,
        "--workers",
        "2"
      ),
      al_list("Built "),
      "Phase21 XAO cross-file macro cold build"
    ),
    [&]() -> AlVal {
      return al_or(
        xat_call_ok(xelf, "main", "42", "Phase21 XAO cross-file macro run 1"),
        [&]() -> AlVal {
          return [&]() -> AlVal {
            [[maybe_unused]] const auto _u1 = al_write_file(xf_mac, "(defmacro xmac-addk (x) `(+ ,x 20))\n(defmacro xmac-w2 (x) (list 'xmac-addk (list '* x 2)))\n");
            return al_or(
              xat_expect_ok_tokens(
                al_list(
                  linker,
                  "--manifest",
                  xm,
                  "--out-elf",
                  xelf,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  xcache,
                  "--workers",
                  "2"
                ),
                al_list("Built "),
                "Phase21 XAO macro-edit invalidation build"
              ),
              [&]() -> AlVal {
                return al_or(
                  xat_call_ok(xelf, "main", "52", "Phase21 XAO macro-edit invalidation run"),
                  [&]() -> AlVal {
                    return [&]() -> AlVal {
                      [[maybe_unused]] const auto _u2 = al_write_file(xf_hlp, "(def xmac-base () 20)\n");
                      return al_or(
                        xat_expect_ok_tokens(
                          al_list(
                            linker,
                            "--manifest",
                            xm,
                            "--out-elf",
                            xelf,
                            "--compiler",
                            comp,
                            "--cache-dir",
                            xcache,
                            "--workers",
                            "2",
                            "--json"
                          ),
                          al_list("\"user_hits\": 2", "\"user_misses\": 1"),
                          "Phase21 XAO non-macro edit preserves macro cache hits"
                        ),
                        [&]() -> AlVal {
                          return al_or(
                            xat_call_ok(xelf, "main", "60", "Phase21 XAO non-macro edit run"),
                            [&]() -> AlVal {
                              return [&]() -> AlVal {
                                [[maybe_unused]] const auto _tmp = al_sys_exec(al_list(
                                  "/bin/sh",
                                  "-c",
                                  "rm -f \"$1\"/_plan_v2.bin \"$1\"/_plan_v2.bin.mac && for f in \"$1\"/xme_*.xme; do printf 'CORRUPT' > \"$f\"; done",
                                  "_",
                                  xcache
                                ), "");
                                return al_or(
                                  xat_expect_ok_tokens(
                                    al_list(
                                      linker,
                                      "--manifest",
                                      xm,
                                      "--out-elf",
                                      xelf,
                                      "--compiler",
                                      comp,
                                      "--cache-dir",
                                      xcache,
                                      "--workers",
                                      "2"
                                    ),
                                    al_list("Built "),
                                    "Phase21 XAO tampered .xme recovery build"
                                  ),
                                  [&]() -> AlVal {
                                    return xat_first_err(
                                      al_list(
                                        xat_call_ok(xelf, "main", "60", "Phase21 XAO tampered .xme recovery run"),
                                        xat_expect_fail_tokens(
                                          al_list(
                                            linker,
                                            "--manifest",
                                            xdm,
                                            "--out-elf",
                                            xelf_d,
                                            "--compiler",
                                            comp,
                                            "--cache-dir",
                                            xcache,
                                            "--workers",
                                            "2"
                                          ),
                                          al_list("Duplicate defmacro"),
                                          "Phase21 XAO duplicate cross-file defmacro rejected"
                                        )
                                      )
                                    );
                                  }
                                );
                              }();
                            }
                          );
                        }
                      );
                    }();
                  }
                );
              }
            );
          }();
        }
      );
    }
  );
}

/// Verify standard `lib/macros.aln` (16 macros), dead macro-helper pruning, `--verify-native`, and cross-file XAO macro caching/invalidation/tamper recovery.
// effects: (!io !fs-rw !exec)
[[nodiscard]] AlVal xat_p21_xao_and_lib_macros_run(auto cfg, auto td) {
  const auto comp = al_get(cfg, "compiler");
  const auto cli = al_get(cfg, "cli");
  const auto linker = al_get(cfg, "linker");
  const auto dir = al_get(cfg, "dir");
  const auto libd = al_if(al_equal(dir, "src"), [&]() { return "lib"; }, [&]() { return xat_path_join(dir, "../lib"); });
  const auto xdir = xat_path_join(td, "p21_xao_mac");
  const auto xcache = xat_path_join(td, "p21_xao_cache");
  const auto xm = xat_path_join(xdir, "m.manifest");
  const auto xelf = xat_path_join(xdir, "out_elf");
  const auto xdm = xat_path_join(xdir, "dup.manifest");
  const auto xelf_d = xat_path_join(xdir, "dup_elf");
  [[maybe_unused]] const auto _mk = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "mkdir -p \"$1\" \"$2\" && chmod 700 \"$1\" \"$2\"",
    "_",
    xdir,
    xcache
  ), "");
  const auto lib_lp = xat_put_file(
    td,
    "p21_lib_macros.aln",
    al_cat("(import macros)\n", "(def test-lib ()\n", "  (let* ((a (when t 1 10))\n", "         (b (unless nil 20))\n", "         (c (if-let (v (+ 2 3)) (* v 2) 0))\n", "         (c2 (if-let (bind 10) bind 0))\n", "         (d (when-let (v 4) (+ v 1)))\n", "         (e (-> 3 (+ 4) (* 2)))\n", "         (f (doto (list 1 2) (car)))\n", "         (g (let-ok ((x (cons 'ok 7)) (y (cons 'ok (+ x 3)))) (cons 'ok (* y 2))))\n", "         (g2 (let ((t nil)) (let-ok ((x (cons 'err \"boom\"))) x)))\n", "         (h (cond-let (v nil 99) (v 8 (+ v 1)) (else 0)))\n", "         (i (list (some-> 5 (+ 3) (* 2)) (some-> nil (+ 3))))\n", "         (j (as-> 2 v (+ v 3) (* v v)))\n", "         (k (cond-> 10 t (+ 5) nil (* 99) t (* 2)))\n", "         (l (list (and-let* ((x 3) (y (+ x 4))) (* x y)) (and-let* ((x nil) (y (error \"no\"))) y))))\n", "    (list a b c c2 d e f g g2 h i j k l)))\n")
  );
  const auto lib_vn = xat_put_file(
    td,
    "p21_lib_vn.aln",
    al_cat("(import macros)\n", "(def inc-pos ((x i64)) -> i64\n", "  (requires (and (>= x 0) (<= x 1000)))\n", "  (ensures (> result 0))\n", "  (if (>= x 0) (-> x (+ 1)) 1))\n")
  );
  const auto lib_prn_ok = xat_put_file(
    td,
    "p21_prune_live.aln",
    al_cat("(def- shared-h (x) (+ x 1))\n", "(def- dead-mh (x) (+ x 2))\n", "(defmacro m-use (a) `(list ,(shared-h a) ,(dead-mh a)))\n", "(def test-live () (cons (shared-h 40) (m-use 5)))\n")
  );
  const auto lib_prn_dup = xat_put_file(
    td,
    "p21_prune_dup.aln",
    al_cat("(def- dup-h (x) (+ x 1))\n", "(def- dup-h (x) (+ x 2))\n", "(defmacro m-dup (a) (dup-h a))\n", "(def test-dup () (m-dup 5))\n")
  );
  const auto lib_bad1 = xat_put_file(
    td,
    "p21_lib_bad_cap.aln",
    "(import macros)\n(def f () (if-let (!x 1) !x 0))\n"
  );
  const auto lib_bad2 = xat_put_file(
    td,
    "p21_lib_bad_qual.aln",
    "(import macros)\n(def f () (if-let (macros/when 1) 1 0))\n"
  );
  const auto lib_lp16 = xat_put_file(
    td,
    "p21_lib_macros16.aln",
    al_cat("(import macros)\n", "(import result)\n", "(newtype UserId i64)\n", "(newtype Price f64 amount)\n", "(newtype (Tagged a) a)\n", "(newtype Scores (vec i64))\n", "(data MyRes (MOk (v i64)) (MErr (e str)))\n", "(data MyOpt (MSome (v i64)) MNone)\n", "(def add-uid ((u UserId) (d i64)) -> UserId (make-userid (+ (userid-val u) d)))\n", "(def test-lib16 ()\n", "  (let* ((u (add-uid (make-userid 40) 2))\n", "         (p (make-price 3.5))\n", "         (tg (make-tagged \"hi\"))\n", "         (sc (make-scores (vec 10 20)))\n", "         (r-ok (let-result ((a (Ok 10)) (b (Ok (+ a 5)))) (Ok (* a b))))\n", "         (r-err (let-result ((a (Ok 10)) (_ (Err \"stop\")) (b (error \"never\"))) (Ok b)))\n", "         (r-cust (let-result (MOk MErr) ((a (MOk 3)) (b (MOk (+ a 4)))) (MOk (+ a b))))\n", "         (o-ok (let-some ((a (Some 6)) (b (Some (+ a 1)))) (Some (* a b))))\n", "         (o-no (let-some ((a (Some 6)) (_ (None)) (b (error \"never\"))) (Some b)))\n", "         (o-cust (let-some (MSome MNone) ((a (MSome 9)) (b (MSome (+ a 1)))) (MSome (+ a b))))\n", "         (d1 (do-with option-and-then ((a (Some 3)) (_ (Some 99)) (b (Some (+ a 4)))) (Some (* a b))))\n", "         (d2 (let ((my-b option-and-then)) (do-with my-b ((my-b (Some 10)) (y (Some (+ my-b 5)))) (Some (+ my-b y)))))\n", "         (d3 (do-with (lambda (o k) (option-and-then o k)) ((x (Some 7))) (Some (+ x 1))))\n", "         (d4 (do-with (lambda (o k) (error \"not-called\")) () (Some 123)))\n", "         (r-under (let ((_ 90)) (let-result ((_ (Ok 0)) (next (Ok (+ _ 7)))) (Ok (+ _ next)))))\n", "         (o-under (let ((_ 91)) (let-some (MSome MNone) ((_ (MSome 4)) (next (MSome (+ _ 1)))) (MSome (+ _ next))))))\n", "    (list (userid-p u) (userid-val u) (price-amount p) (tagged-val tg) (at (scores-val sc) 1)\n", "          (result-unwrap-or r-ok 0) (match r-err ((Ok _) \"ok\") ((Err e) e))\n", "          (match r-cust ((MOk v) v) ((MErr _) 0))\n", "          (option-unwrap-or o-ok 0) (none-p o-no) (match o-cust ((MSome v) v) (MNone 0))\n", "          (option-unwrap-or d1 0) (option-unwrap-or d2 0) (option-unwrap-or d3 0) (option-unwrap-or d4 0)\n", "          (ok-val r-under) (match o-under ((MSome v) v) (MNone 0)))))\n")
  );
  const auto lib_bad3 = xat_put_file(
    td,
    "p21_lib_bad_nt_nom.aln",
    "(import macros)\n(newtype U i64)\n(def f ((u U)) -> i64 (u-val u))\n(def main () (f 42))\n"
  );
  const auto lib_bad4 = xat_put_file(
    td,
    "p21_lib_bad_nt_fldp.aln",
    "(import macros)\n(newtype U i64 p)\n(def main () 0)\n"
  );
  const auto lib_bad5 = xat_put_file(
    td,
    "p21_lib_bad_nt_fldu.aln",
    "(import macros)\n(newtype U i64 _)\n(def main () 0)\n"
  );
  const auto lib_bad6 = xat_put_file(
    td,
    "p21_lib_bad_nt_duptp.aln",
    "(import macros)\n(newtype (Bad a a) a)\n(def main () 0)\n"
  );
  const auto xf_mac = xat_put_file(
    xdir,
    "macros.aln",
    "(defmacro xmac-addk (x) `(+ ,x 10))\n(defmacro xmac-w2 (x) (list 'xmac-addk (list '* x 2)))\n"
  );
  const auto xf_hlp = xat_put_file(xdir, "helper.aln", "(def xmac-base () 16)\n");
  const auto xf_main = xat_put_file(xdir, "main.aln", "(def main () (xmac-w2 (xmac-base)))\n");
  [[maybe_unused]] const auto _wm = al_write_file(xm, al_cat(xf_mac, "\n", xf_hlp, "\n", xf_main, "\n"));
  const auto xf_d1 = xat_put_file(xdir, "dup1.aln", "(defmacro xmac-dup (x) x)\n");
  const auto xf_d2 = xat_put_file(
    xdir,
    "dup2.aln",
    "(defmacro xmac-dup (x) x)\n(def main () (xmac-dup 1))\n"
  );
  [[maybe_unused]] const auto _wdm = al_write_file(xdm, al_cat(xf_d1, "\n", xf_d2, "\n"));
  return xat_first_err(
    al_list(
      [&]() -> AlVal {
        if (al_equal(cli, "")) {
          return nullptr;
        } else {
          return xat_p21_lib_macros_cli_checks(
            cli,
            comp,
            libd,
            td,
            lib_lp,
            lib_vn,
            lib_prn_ok,
            lib_prn_dup,
            lib_bad1,
            lib_bad2,
            lib_lp16,
            lib_bad3,
            lib_bad4,
            lib_bad5,
            lib_bad6
          );
        }
      }(),
      al_if(al_equal(linker, ""), [&]() { return nullptr; }, [&]() { return xat_p21_xao_linker_checks(linker, comp, xm, xelf, xcache, xdm, xelf_d, xf_mac, xf_hlp); })
    )
  );
}

/// Verify Phase 21 round-1 adversarial macro/XAO regressions (10^15 gensym hygiene, vec internal-sym ban, private helper/module macro isolation, type-ns).
// effects: (!fs !net !exec)
[[nodiscard]] AlVal xat_p21_audit_regressions_run(auto dm, auto cfg, auto td) {
  const auto comp = al_get(cfg, "compiler");
  const auto linker = al_get(cfg, "linker");
  const auto lc1_bin = xat_path_join(td, "p21_lc1_bin");
  const auto lc3_out = xat_path_join(td, "p21_lc3_out");
  const auto adir = xat_path_join(td, "p21_xao_audit");
  const auto acache = xat_path_join(td, "p21_xao_audit_cache");
  const auto a_man = xat_path_join(adir, "ok.manifest");
  const auto a_elf = xat_path_join(adir, "ok_elf");
  const auto p_man = xat_path_join(adir, "priv.manifest");
  const auto p_elf = xat_path_join(adir, "priv_elf");
  const auto g_man = xat_path_join(adir, "mg.manifest");
  const auto g_elf = xat_path_join(adir, "mg_elf");
  const auto t_man = xat_path_join(adir, "ty.manifest");
  const auto t_elf = xat_path_join(adir, "ty_elf");
  const auto cb_man = xat_path_join(adir, "cb.manifest");
  const auto cb_elf = xat_path_join(adir, "cb_elf");
  const auto pm_man = xat_path_join(adir, "pm.manifest");
  const auto pm_elf = xat_path_join(adir, "pm_elf");
  [[maybe_unused]] const auto _mk = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "mkdir -p \"$1\" \"$2\" && chmod 700 \"$1\" \"$2\"",
    "_",
    adir,
    acache
  ), "");
  const auto lc1 = xat_put_file(
    td,
    "p21_lc1.aln",
    al_cat("(defmacro my-mac (x) `(let ((tmp# 99)) ,x))\n", "(def test () (let ((__mg_999999999999999_a 0) (__mg_1000000000000000_tmp 42)) (my-mac __mg_1000000000000000_tmp)))\n")
  );
  const auto lc3a = xat_put_file(
    td,
    "p21_lc3a.aln",
    "(defmacro m () (vec (sym \"__xa_mod_top\") 'foo 1))\n(def test () (m))\n"
  );
  const auto lc3b = xat_put_file(
    td,
    "p21_lc3b.aln",
    "(defmacro m () (vec (sym \"__xa_vec_lit\")))\n(def test () (m))\n"
  );
  const auto a_u0 = xat_put_file(
    adir,
    "u0.aln",
    al_cat("(module M (export car) (def car (x) x))\n(import M)\n", "(def- h (x) (+ x 1))\n", "(defmacro m-priv-iso (x) (h x))\n", "(defmacro foo () 42)\n", "(struct cfg v)\n", "(defmacro get-v (x) (cfg-v (make-cfg x)))\n", "(struct Inner (x i64))\n", "(data Opt (Some v) (None))\n")
  );
  const auto a_u1 = xat_put_file(
    adir,
    "u1.aln",
    al_cat("(struct Outer (a i64) (in Inner))\n", "(def id-pt ((p Inner)) -> Inner p)\n", "(def unwrap (x) (match x ((Some v) v) (None 0)))\n", "(defmacro first-of (xs) (car xs))\n", "(defmacro calc-h3 (v) (+ (outer-a (make-outer v (id-pt (make-inner 1)))) (unwrap (Some 2)) (unwrap (None))))\n")
  );
  const auto a_u2 = xat_put_file(
    adir,
    "u2.aln",
    al_cat("(def- h (x) (+ x 999))\n", "(def foo () 99)\n", "(def cfg () 1)\n", "(def main () (list (m-priv-iso 41) (foo) (get-v 7) (first-of (42 99)) (calc-h3 39)))\n")
  );
  [[maybe_unused]] const auto _wam = al_write_file(a_man, al_cat(a_u0, "\n", a_u1, "\n", a_u2, "\n"));
  const auto p_u0 = xat_put_file(
    adir,
    "priv0.aln",
    "(module Sec (export pub-mac) (def- secret () 1337) (defmacro priv-mac () 1337) (defmacro pub-mac () (secret)) (def pub () (priv-mac)))\n"
  );
  const auto p_u1 = xat_put_file(
    adir,
    "priv1.aln",
    "(defmacro steal () (list (sym \"sec/priv-mac\")))\n(def main () (steal))\n"
  );
  [[maybe_unused]] const auto _wpm = al_write_file(p_man, al_cat(p_u0, "\n", p_u1, "\n"));
  const auto g_u0 = xat_put_file(
    adir,
    "mg0.aln",
    al_cat("(defmacro def-const (n v) `(defmacro ,n () ,v))\n(def-const ans 42)\n", "(def- add-helper (x k) `(+ ,x ,k))\n", "(defmacro def-adder (name k) `(defmacro ,name (x) (add-helper x ,k)))\n", "(module ModM (export pub-mac) (defmacro priv-mac (x) `(+ ,x 1)) (defmacro pub-mac (x) (priv-mac x)))\n", "(def- pos-ok (v) (> v 0))\n", "(def check-pos ((v i64 (pos-ok v))) -> (i64 (pos-ok result)) v)\n", "(defmacro use-ref (v) (check-pos v))\n")
  );
  const auto g_u1 = xat_put_file(
    adir,
    "mg1.aln",
    "(def-adder add5 5)\n(def main () (list (ans) (add5 37) (modm/pub-mac 41) (use-ref 7)))\n"
  );
  [[maybe_unused]] const auto _wgm = al_write_file(g_man, al_cat(g_u0, "\n", g_u1, "\n"));
  const auto t_u0 = xat_put_file(
    adir,
    "ty0.aln",
    al_cat("(def helper (x) (+ x 1))\n(defmacro m-pub-iso (x) (helper x))\n", "(struct cfg2 v)\n(def unbox-cfg2 ((c cfg2)) (cfg2-v c))\n(defmacro get-v2 (x) (unbox-cfg2 (make-cfg2 x)))\n", "(struct Box (my-mac i64))\n(defmacro my-mac (x) (box-my-mac (make-box x)))\n", "(struct Point (x i64) (y i64))\n(defmacro get-px (a b) (point-x (make-point a b)))\n")
  );
  const auto t_u1 = xat_put_file(adir, "ty1.aln", "(def other-fn () 1)\n");
  const auto t_u2 = xat_put_file(
    adir,
    "ty2.aln",
    al_cat("(def- helper (x) (+ x 999))\n(def cfg2 () (other-fn))\n(def x () (other-fn))\n", "(def main () (list (m-pub-iso 41) (get-v2 7) (my-mac 42) (get-px 9 10)))\n")
  );
  [[maybe_unused]] const auto _wtm = al_write_file(t_man, al_cat(t_u0, "\n", t_u1, "\n", t_u2, "\n"));
  const auto cb_u0 = xat_put_file(
    adir,
    "cb0.aln",
    al_cat("(struct Inner2 (x i64))\n", "(def cb-helper (x) (+ x 1))\n", "(def mk-empty () -> (vec (vec Inner2)) (vec))\n", "(def main () (list (cb-mac 41) (cb-empty-len)))\n")
  );
  const auto cb_u1 = xat_put_file(
    adir,
    "cb1.aln",
    al_cat("(defmacro cb-mac (x) (cb-helper x))\n", "(defmacro cb-empty-len () (len (mk-empty)))\n")
  );
  [[maybe_unused]] const auto _wcbm = al_write_file(cb_man, al_cat(cb_u0, "\n", cb_u1, "\n"));
  const auto pm_u0 = xat_put_file(
    adir,
    "pm0.aln",
    "(module SecM (export def-a) (def- secret (x) (+ x 1337)) (defmacro def-a (n) `(defmacro ,n (x) (secret x))))\n"
  );
  const auto pm_u1 = xat_put_file(
    adir,
    "pm1.aln",
    "(defmacro steal () (secm/secret 0))\n(def main () (steal))\n"
  );
  [[maybe_unused]] const auto _wpmm = al_write_file(pm_man, al_cat(pm_u0, "\n", pm_u1, "\n"));
  return xat_first_err(
    al_list(
      al_or(
        xat_dm_compile_elf(
          dm,
          comp,
          lc1,
          lc1_bin,
          nullptr,
          "Phase21 Lean C1 10^15 hygiene compile"
        ),
        [&]() -> AlVal {
          return xat_call_ok(lc1_bin, "test", "42", "Phase21 Lean C1 10^15 hygiene run");
        }
      ),
      xat_dm_expect_fail_tokens(
        dm,
        comp,
        lc3a,
        lc3_out,
        nullptr,
        al_list("internal symbol"),
        "Phase21 Lean C3a reject vec __xa_mod_top"
      ),
      xat_dm_expect_fail_tokens(
        dm,
        comp,
        lc3b,
        lc3_out,
        nullptr,
        al_list("internal symbol"),
        "Phase21 Lean C3b reject vec __xa_vec_lit"
      ),
      [&]() -> AlVal {
        if (al_equal(linker, "")) {
          return nullptr;
        } else {
          return xat_checks(
            al_or(
              xat_expect_ok_tokens(
                al_list(
                  linker,
                  "--manifest",
                  a_man,
                  "--out-elf",
                  a_elf,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  acache,
                  "--workers",
                  "2"
                ),
                al_list("Built "),
                "Phase21 XAO C1+C2+C3+H3 audit build"
              ),
              [&]() -> AlVal {
                return xat_call_ok(a_elf, "main", "(42 42 7 42 41)", "Phase21 XAO C1+C2+C3+H3 audit run");
              }
            ),
            _fail(
              linker(
                "--manifest",
                p_man,
                "--out-elf",
                p_elf,
                "--compiler",
                comp,
                "--cache-dir",
                acache,
                "--workers",
                "2"
              ),
              ("Unbound variable")("sec/priv-mac"),
              "Phase21 XAO H2 private module macro blocked"
            ),
            al_or(
              xat_expect_ok_tokens(
                al_list(
                  linker,
                  "--manifest",
                  g_man,
                  "--out-elf",
                  g_elf,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  acache,
                  "--workers",
                  "2"
                ),
                al_list("Built "),
                "Phase21 XAO C1+H2+M1 macgen+priv-mod-mac build"
              ),
              [&]() -> AlVal {
                return xat_call_ok(g_elf, "main", "(42 42 42 7)", "Phase21 XAO C1+H2+M1 run");
              }
            ),
            al_or(
              xat_expect_ok_tokens(
                al_list(
                  linker,
                  "--manifest",
                  t_man,
                  "--out-elf",
                  t_elf,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  acache,
                  "--workers",
                  "2"
                ),
                al_list("Built "),
                "Phase21 XAO C2+H1 pub-def+type-ns build"
              ),
              [&]() -> AlVal {
                return xat_call_ok(t_elf, "main", "(42 7 42 9)", "Phase21 XAO C2+H1 run");
              }
            ),
            al_or(
              xat_expect_ok_tokens(
                al_list(
                  linker,
                  "--manifest",
                  cb_man,
                  "--out-elf",
                  cb_elf,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  acache,
                  "--workers",
                  "2"
                ),
                al_list("Built "),
                "Phase21 XAO unit0-cb+nested-ret build"
              ),
              [&]() -> AlVal {
                return xat_call_ok(cb_elf, "main", "(42 0)", "Phase21 XAO unit0-cb+nested-ret run");
              }
            ),
            _fail(
              linker(
                "--manifest",
                pm_man,
                "--out-elf",
                pm_elf,
                "--compiler",
                comp,
                "--cache-dir",
                acache,
                "--workers",
                "2"
              ),
              "Unbound"("secm/secret"),
              "Phase21 XAO module-private alias blocked"
            )
          );
        }
      }()
    )
  );
}

/// Verify Phase 21 round-2 adversarial macro/XAO regressions (contracted helper retention, nested generic return, `$t:` collision, `__xam_` ban, colon injection).
// effects: (!fs !net !exec)
[[nodiscard]] AlVal xat_p21_audit2_regressions_run(auto dm, auto cfg, auto td) {
  const auto comp = al_get(cfg, "compiler");
  const auto cli = al_get(cfg, "cli");
  const auto linker = al_get(cfg, "linker");
  const auto d2 = xat_path_join(td, "p21_a2");
  const auto c2 = xat_path_join(td, "p21_a2_cache");
  const auto b_ngen = xat_path_join(d2, "nested_gen_bin");
  const auto b_tcol = xat_path_join(d2, "t_collision_bin");
  const auto b_xamp = xat_path_join(d2, "xam_push_bin");
  const auto ci_m = xat_path_join(d2, "ci.manifest");
  const auto ci_e = xat_path_join(d2, "ci_elf");
  const auto hj_m = xat_path_join(d2, "hj.manifest");
  const auto hj_e = xat_path_join(d2, "hj_elf");
  const auto ub_m = xat_path_join(d2, "ub.manifest");
  const auto ub_e = xat_path_join(d2, "ub_elf");
  const auto mh_m1 = xat_path_join(d2, "mh1.manifest");
  const auto mh_e1 = xat_path_join(d2, "mh1_elf");
  const auto mh_m2 = xat_path_join(d2, "mh2.manifest");
  const auto mh_e2 = xat_path_join(d2, "mh2_elf");
  const auto pmh_m = xat_path_join(d2, "pmh.manifest");
  const auto pmh_e = xat_path_join(d2, "pmh_elf");
  [[maybe_unused]] const auto _mk = al_sys_exec(al_list(
    "/bin/sh",
    "-c",
    "mkdir -p \"$1\" \"$2\" && chmod 700 \"$1\" \"$2\"",
    "_",
    d2,
    c2
  ), "");
  const auto f_badc = xat_put_file(
    d2,
    "bad_contract.aln",
    al_cat("(def- bad ((x i64)) -> i64 (requires (and (>= x 0) (<= x 100))) (ensures (> result x)) (- x 1))\n", "(defmacro m () (bad 5))\n", "(def main () -> i64 (ensures (= result 4)) (m))\n")
  );
  const auto f_badr = xat_put_file(
    d2,
    "bad_ref.aln",
    al_cat("(def- badref ((x i64)) -> (i64 (> result x)) (requires (and (>= x 0) (<= x 100))) (- x 1))\n", "(defmacro m () (badref 5))\n", "(def main () -> i64 (ensures (= result 4)) (m))\n")
  );
  const auto f_badlr = xat_put_file(
    d2,
    "bad_list_ref.aln",
    al_cat("(def- bad ((x i64)) -> (list (= x 999)) (list x))\n", "(defmacro m () (car (bad 5)))\n", "(def main () -> i64 (ensures (= result 5)) (m))\n")
  );
  const auto f_ngen = xat_put_file(
    d2,
    "nested_gen.aln",
    al_cat("(struct (inner a) (w a))\n", "(struct (box a) (v a))\n", "(def- h ((x any)) -> (box (inner i64)) (make-box x))\n", "(defmacro m () (box-v (h 42)))\n", "(def main () (m))\n")
  );
  const auto f_tcol = xat_put_file(
    d2,
    "t_collision.aln",
    al_cat("(struct foo (x i64))\n", "(def $t:foo (x) (+ x 1))\n", "(defmacro $t:foo-m (x) `(+ ,x 2))\n", "(struct bar (f foo))\n", "(defmacro use-bar (v) (foo-x (bar-f (make-bar (make-foo v)))))\n", "(def main () (list (use-bar 40) ($t:foo 1) ($t:foo-m 2)))\n")
  );
  const auto f_xamp = xat_put_file(
    d2,
    "xam_push.aln",
    al_cat("(defmacro m () '__xam_push_vec)\n", "(def main () (m))\n")
  );
  const auto ci_u0 = xat_put_file(d2, "ci0.aln", "(def- secret (x) (+ x 99))\n");
  const auto ci_u1 = xat_put_file(
    d2,
    "ci1.aln",
    al_cat("(defmacro mk-leak () (let ((_ '0:secret)) '(defmacro leak-m (y) (secret y))))\n", "(mk-leak)\n(def main () (leak-m 5))\n")
  );
  [[maybe_unused]] const auto _wcim = al_write_file(ci_m, al_cat(ci_u0, "\n", ci_u1, "\n"));
  const auto hj_u0 = xat_put_file(
    d2,
    "hj0.aln",
    "(def- helper (x) (+ x 1000))\n(defmacro gen0 () '(defmacro m0 (v) (helper v)))\n"
  );
  const auto hj_u1 = xat_put_file(
    d2,
    "hj1.aln",
    "(def helper (x) (+ x 1))\n(defmacro gen1 () '(defmacro m1 (v) (helper v)))\n"
  );
  const auto hj_u2 = xat_put_file(d2, "hj2.aln", "(gen1)\n(def main () (m1 5))\n");
  [[maybe_unused]] const auto _whjm = al_write_file(hj_m, al_cat(hj_u0, "\n", hj_u1, "\n", hj_u2, "\n"));
  const auto ub_u0 = xat_put_file(d2, "ub0.aln", "(def a () 1\n");
  const auto ub_u1 = xat_put_file(d2, "ub1.aln", ") (def b () 2)\n(defmacro m () 1)\n(def main () (m))\n");
  [[maybe_unused]] const auto _wubm = al_write_file(ub_m, al_cat(ub_u0, "\n", ub_u1, "\n"));
  const auto mh_u0 = xat_put_file(
    d2,
    "mh0.aln",
    al_cat("(module M (export pub-m gen-priv)\n", "  (defmacro priv-m (x) `(+ ,x 10))\n", "  (def- helper (x) (priv-m x))\n", "  (defmacro pub-m (x) (helper x))\n", "  (defmacro gen-priv () '(defmacro m/secret-m (x) (+ x 99))))\n", "(import M)\n(gen-priv)\n")
  );
  const auto mh_u1 = xat_put_file(d2, "mh1.aln", "(def main () (m/pub-m 32))\n");
  const auto mh_u2 = xat_put_file(d2, "mh2.aln", "(def main () (m/secret-m 1))\n");
  [[maybe_unused]] const auto _wmhm1 = al_write_file(mh_m1, al_cat(mh_u0, "\n", mh_u1, "\n"));
  [[maybe_unused]] const auto _wmhm2 = al_write_file(mh_m2, al_cat(mh_u0, "\n", mh_u2, "\n"));
  const auto pmh_u0 = xat_put_file(
    d2,
    "pmh0.aln",
    al_cat("(module mp (export pub-helper)\n", "  (defmacro priv-mac (x) `(+ ,x 10))\n", "  (def pub-helper (x) (priv-mac x)))\n")
  );
  const auto pmh_u1 = xat_put_file(
    d2,
    "pmh1.aln",
    "(defmacro use-m (y) `(list ,(mp/pub-helper y)))\n(def main () (use-m 5))\n"
  );
  [[maybe_unused]] const auto _wpmhm = al_write_file(pmh_m, al_cat(pmh_u0, "\n", pmh_u1, "\n"));
  return xat_first_err(
    al_list(
      [&]() -> AlVal {
        if (al_equal(cli, "")) {
          return nullptr;
        } else {
          return xat_checks(
            _fail(
              cli("--compiler", comp, "--verify-native", "--file", f_badc),
              ("Verification failed")(),
              "Phase21 contracted macro helper NOT pruned (--verify-native)"
            ),
            _fail(
              cli("--compiler", comp, "--verify-native", "--file", f_badr),
              ("Verification failed")(),
              "Phase21 refined macro helper NOT pruned (--verify-native)"
            ),
            _fail(
              cli("--compiler", comp, "--verify-native", "--file", f_badlr),
              ("Verification failed")(),
              "Phase21 list-refined macro helper NOT pruned (--verify-native)"
            )
          );
        }
      }(),
      al_or(
        xat_dm_compile_elf(
          dm,
          comp,
          f_ngen,
          b_ngen,
          nullptr,
          "Phase21 nested generic return type compile"
        ),
        [&]() -> AlVal {
          return xat_call_ok(b_ngen, "main", "42", "Phase21 nested generic return type run");
        }
      ),
      al_or(
        xat_dm_compile_elf(
          dm,
          comp,
          f_tcol,
          b_tcol,
          nullptr,
          "Phase21 $t: type/val separation compile"
        ),
        [&]() -> AlVal {
          return xat_call_ok(b_tcol, "main", "(40 2 4)", "Phase21 $t: type/val separation run");
        }
      ),
      xat_dm_expect_fail_tokens(
        dm,
        comp,
        f_xamp,
        b_xamp,
        nullptr,
        al_list("__xam_"),
        "Phase21 reject __xam_push_vec walker prefix"
      ),
      [&]() -> AlVal {
        if (al_equal(linker, "")) {
          return nullptr;
        } else {
          return xat_checks(
            _fail(
              linker(
                "--manifest",
                ci_m,
                "--out-elf",
                ci_e,
                "--compiler",
                comp,
                "--cache-dir",
                c2,
                "--workers",
                "2"
              ),
              "Unbound"(),
              "Phase21 XAO colon-injection blocked"
            ),
            al_or(
              xat_expect_ok_tokens(
                al_list(
                  linker,
                  "--manifest",
                  hj_m,
                  "--out-elf",
                  hj_e,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  c2,
                  "--workers",
                  "2"
                ),
                al_list("Built "),
                "Phase21 XAO public-wins mg-alias build"
              ),
              [&]() -> AlVal {
                return xat_call_ok(hj_e, "main", "6", "Phase21 XAO public helper not hijacked by private");
              }
            ),
            _fail(
              linker(
                "--manifest",
                ub_m,
                "--out-elf",
                ub_e,
                "--compiler",
                comp,
                "--cache-dir",
                c2,
                "--workers",
                "2"
              ),
              "Unclosed"(),
              "Phase21 XAO unbalanced unit paren rejected"
            ),
            al_or(
              xat_expect_ok_tokens(
                al_list(
                  linker,
                  "--manifest",
                  mh_m1,
                  "--out-elf",
                  mh_e1,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  c2,
                  "--workers",
                  "2"
                ),
                al_list("Built "),
                "Phase21 XAO mod-helper calling priv-mac build"
              ),
              [&]() -> AlVal {
                return xat_call_ok(mh_e1, "main", "42", "Phase21 XAO mod-helper calling priv-mac run");
              }
            ),
            _fail(
              linker(
                "--manifest",
                mh_m2,
                "--out-elf",
                mh_e2,
                "--compiler",
                comp,
                "--cache-dir",
                c2,
                "--workers",
                "2"
              ),
              "Unbound"(),
              "Phase21 XAO generated unexported mod-mac blocked"
            ),
            al_or(
              xat_expect_ok_tokens(
                al_list(
                  linker,
                  "--manifest",
                  pmh_m,
                  "--out-elf",
                  pmh_e,
                  "--compiler",
                  comp,
                  "--cache-dir",
                  c2,
                  "--workers",
                  "2"
                ),
                al_list("Built "),
                "Phase21 XAO helper-only mod priv-mac build"
              ),
              [&]() -> AlVal {
                return xat_call_ok(pmh_e, "main", "(15)", "Phase21 XAO helper-only mod priv-mac run");
              }
            )
          );
        }
      }()
    )
  );
}

/// Execute Phase 21 checks covering deterministic `map-keys`, sandbox fuel/memory metering, 100k-key scaling, shadowing, `->>`, formatter CLI, `defmacro`, and hash seeding.
// effects: (!io !fs !net !exec)
[[nodiscard]] AlVal xat_run_phase21_body(auto dm, auto cfg, auto td) {
  const auto comp = al_get(cfg, "compiler");
  const auto eval_bin = al_get(cfg, "eval");
  const auto lp = xat_put_file(td, "p21_a.aln", xat_p21_src());
  const auto bp1 = xat_path_join(td, "p21_a_o1");
  const auto bp2 = xat_path_join(td, "p21_a_o2");
  return al_or(
    xat_first_err(
      al_list(
        xat_dm_compile_elf(dm, comp, lp, bp1, nullptr, "Phase21 -O1"),
        xat_dm_compile_elf(dm, comp, lp, bp2, true, "Phase21 -O2")
      )
    ),
    [&]() -> AlVal {
      return xat_first_err(
        al_list(
          xat_p19_run_calls(comp, bp1, bp2, lp, xat_p21_calls()),
          xat_p21_repeat(bp1, xat_p21_calls(), int64_t{3}),
          al_if(al_equal(eval_bin, ""), [&]() { return nullptr; }, [&]() { return xat_p21_eval_calls(eval_bin, lp, xat_p21_calls()); }),
          xat_cmd_call_ok(
            comp,
            "--jit-aln",
            lp,
            "p21-sb",
            "#(ok (-7 10 \"a\" \"b\" \"c\" q))",
            "Phase21 sandbox map-keys order"
          ),
          xat_cmd_call_ok(
            comp,
            "--jit-aln",
            lp,
            "p21-fuel-len",
            "#(ok 300)",
            "Phase21 sandbox fuel baseline"
          ),
          xat_cmd_call_ok(
            comp,
            "--jit-aln",
            lp,
            "p21-fuel-keys",
            "#(err \"Sandbox fuel limit exceeded\")",
            "Phase21 sandbox map-keys sort is fuel-metered"
          ),
          xat_cmd_call_ok(
            comp,
            "--jit-aln",
            lp,
            "p21-mem-len",
            "#(ok 300)",
            "Phase21 sandbox memory baseline"
          ),
          xat_cmd_call_ok(
            comp,
            "--jit-aln",
            lp,
            "p21-mem-keys",
            "#(err \"Sandbox memory limit exceeded\")",
            "Phase21 sandbox map-keys sort is memory-metered"
          ),
          xat_cmd_call_ok(
            "/usr/bin/timeout",
            "120",
            bp1,
            "p21-big",
            "(100000 t t)",
            "Phase21 100k keys -O1"
          ),
          xat_cmd_call_ok(
            "/usr/bin/timeout",
            "120",
            bp2,
            "p21-big",
            "(100000 t t)",
            "Phase21 100k keys -O2"
          ),
          xat_cmd_call_ok(
            comp,
            "--jit-aln",
            lp,
            "p21-sb-shadow",
            "#(ok (\"a\" \"b\" \"c\"))",
            "Phase21 sandbox map-keys with user-shadowed reverse/get"
          ),
          xat_cmd_call_ok(
            comp,
            "--jit-aln",
            lp,
            "p21-fuel-sort",
            "#(err \"Sandbox fuel limit exceeded\")",
            "Phase21 sandbox sort charges fuel"
          ),
          xat_cmd_call_ok(
            comp,
            "--jit-aln",
            lp,
            "p21-fuel-sort-ok",
            "#(ok 300)",
            "Phase21 sandbox sort within fuel"
          ),
          xat_cmd_call_ok(
            comp,
            "--jit-aln",
            lp,
            "p21-fuel-str-bypass",
            "#(err \"Sandbox fuel limit exceeded\")",
            "Phase21 sandbox shared-prefix string sort is fuel-metered"
          ),
          xat_p21_shadow_run(dm, comp, td),
          xat_p21_thread_run(dm, comp, eval_bin, td),
          xat_p21_fmt_cli_run(al_get(cfg, "cli"), td),
          xat_p21_defmacro_run(dm, cfg, td),
          xat_t21a_run(cfg, td),
          xat_p21_seed_check(bp1)
        )
      );
    }
  );
}

/// Phase 21: run canonical `map-keys` parity/repeat/seed/sandbox checks, stdlib shadowing, `->>`, `--fmt` CLI, and full `defmacro`/XAO suites.
// effects: (!io !fs !net !exec !try)
[[nodiscard]] AlVal xat_run_phase21(auto cfg, auto td) {
  const auto t0 = al_sys_time_ns();
  const auto dm = xat_dm_start(al_get(cfg, "compiler"), td, "p21");
  const auto tr = al_try([=]() -> AlVal {
    return xat_run_phase21_body(dm, cfg, td);
  });
  [[maybe_unused]] const auto _st = xat_dm_stop(dm);
  return al_or(
    al_if((al_is_vec(tr) && al_eq(al_at_c<0>(tr), al_sym("ok"))), [&]() { return al_at_c<1>(tr); }, [&]() { return al_cat("Phase21 exception: ", al_str(al_at_c<1>(tr))); }),
    [&]() -> AlVal {
      return xat_pass(
        t0,
        "Phase 21",
        al_cat("canonical map-keys order (mixed/nested/map keys, 200000-deep lists, 20000-deep maps)+builtin-shadowing immunity+slice/f64 key speed+3 repeated runs+-O1/-O2/GC64K/JIT/evaluator parity+", "sandbox order/fuel/memory metering+100k keys+per-process random hash seed OK")
      );
    }
  );
}

/// Return the first line of a string with trailing LF/CR stripped.
[[nodiscard]] AlVal xat_first_line(auto s) {
  const auto nl = al_string_find(s, "\n", int64_t{0});
  if (nl < int64_t{0}) {
    return xat_rstrip_nl(s);
  } else {
    return xat_rstrip_nl(al_sub(s, int64_t{0}, nl));
  }
}

/// Return the first stdout line of a subprocess result, falling back to stderr when stdout is empty.
[[nodiscard]] AlVal xat_rg_out_line(auto res) {
  const auto o = xat_first_line(al_head(al_tail(res)));
  if (al_len(o) > int64_t{0}) {
    return o;
  } else {
    return xat_first_line(al_nth(int64_t{2}, res));
  }
}

/// Invoke the compiler for a regression corpus case and return the raw `sys-exec` tuple.
// effects: !exec
[[nodiscard]] AlVal xat_rg_compile(auto comp, auto entry, auto lp, auto bp) {
  return al_sys_exec(al_list(comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp), "");
}

/// Compile must fail (rc != 0) and mention `sub` in stdout+stderr.
// effects: !exec
[[nodiscard]] AlVal xat_rg_expect_cerr(auto comp, auto entry, auto lp, auto bp, auto sub, auto label) {
  const auto r = xat_rg_compile(comp, entry, lp, bp);
  const auto comb = al_cat(al_head(al_tail(r)), al_nth(int64_t{2}, r));
  if (al_head(r) == int64_t{0}) {
    return al_cat(label, " expected compile failure containing '", sub, "' but compilation succeeded");
  } else if (al_truthy(xat_contains(comb, sub))) {
    return nullptr;
  } else {
    return al_cat(label, " compile failed without '", sub, "': ", xat_trunc(comb, int64_t{200}));
  }
}

/// The evaluator must reject the program (rc != 0) with `sub` in stdout+stderr.
// effects: !exec
[[nodiscard]] AlVal xat_rg_expect_eval_cerr(auto argv, auto sub, auto label) {
  const auto r = al_sys_exec(argv, "");
  const auto comb = al_cat(al_head(al_tail(r)), al_nth(int64_t{2}, r));
  if (al_head(r) == int64_t{0}) {
    return al_cat(label, " expected evaluator rejection containing '", sub, "' but it succeeded");
  } else if (al_truthy(xat_contains(comb, sub))) {
    return nullptr;
  } else {
    return al_cat(label, " evaluator rejected without '", sub, "': ", xat_trunc(comb, int64_t{200}));
  }
}

/// Value cases require rc 0; cases expecting a "LispError:" line require rc != 0.
// effects: !exec
[[nodiscard]] AlVal xat_rg_expect_line(auto argv, auto exp_, auto label) {
  const auto r = al_sys_exec(argv, "");
  const auto got = xat_rg_out_line(r);
  const auto want_err = xat_startswith(exp_, "LispError:");
  if (!(al_equal(got, exp_))) {
    return al_cat(label, " expected '", xat_trunc(exp_, int64_t{160}), "' got '", xat_trunc(got, int64_t{160}), "' rc=", al_str(al_head(r)));
  } else if ((!al_truthy(want_err)) && (!(al_head(r) == int64_t{0}))) {
    return al_cat(label, " printed the expected line but exited rc=", al_str(al_head(r)), " (value cases require rc 0)");
  } else if (al_truthy(want_err) && (al_head(r) == int64_t{0})) {
    return al_cat(label, " expected a runtime error but exited rc=0");
  } else {
    return nullptr;
  }
}

/// Compile a regression case to an ELF binary and verify its `main` output line (optionally under 64KB GC).
// effects: !exec
[[nodiscard]] AlVal xat_rg_run_compiled(auto comp, [[maybe_unused]] auto bin, auto entry, auto lp, auto bp, auto exp_, auto label, auto gc) {
  return al_or(
    xat_compile_elf(comp, entry, lp, bp, label),
    [&]() -> AlVal {
      return xat_rg_expect_line(
        al_if(al_truthy(gc), [&]() { return al_list(bp, "--gc-size", "65536", "--call", "main"); }, [&]() { return al_list(bp, "--call", "main"); }),
        exp_,
        label
      );
    }
  );
}

/// Format one executed case/mode result as (err . log-line).
[[nodiscard]] AlVal xat_rg_note_line(auto name, auto mode, auto e) {
  return al_cons(e, al_cat("    regress ", name, " [", mode, "] ", al_if(al_is_null(e), [&]() { return "ok"; }, [&]() { return al_cat("FAIL: ", xat_trunc(xat_first_line(e), int64_t{220})); })));
}

/// Combine per-mode `(err . log-line)` results into `(first-err . ordered-log-lines)`.
[[nodiscard]] AlVal xat_rg_collect_loop(auto rs, auto errs, auto logs) {
  if (al_is_null(rs)) {
    return al_cons(xat_first_err(al_reverse(errs)), al_reverse(logs));
  } else {
    const auto r = al_head(rs);
    if (al_is_null(r)) {
      return xat_rg_collect_loop(al_tail(rs), errs, logs);
    } else {
      return xat_rg_collect_loop(al_tail(rs), al_cons(al_head(r), errs), al_cons(al_tail(r), logs));
    }
  }
}

/// Remove every occurrence of the pseudo-token `tok` from a parsed regression mode list.
[[nodiscard]] AlVal xat_rg_drop_tok(auto modes, auto tok, auto acc) {
  if (al_is_null(modes)) {
    return al_reverse(acc);
  } else if (al_equal(al_head(modes), tok)) {
    return xat_rg_drop_tok(al_tail(modes), tok, acc);
  } else {
    return xat_rg_drop_tok(al_tail(modes), tok, al_cons(al_head(modes), acc));
  }
}

/// Effective mode list: an explicit a64 or `noa64` wins; otherwise compiled x86-64 modes imply a64.
[[nodiscard]] AlVal xat_rg_effective_modes(auto modes) {
  if (al_truthy(xat_rg_has(modes, "a64")) || al_truthy(xat_rg_has(modes, "noa64"))) {
    return xat_rg_drop_tok(modes, "noa64", nullptr);
  } else if (al_truthy(xat_rg_has(modes, "o1")) ||
    al_truthy(xat_rg_has(modes, "o2")) ||
    al_truthy(xat_rg_has(modes, "gc64k"))) {
    return al_append(modes, al_list("a64"));
  } else {
    return modes;
  }
}

/// Wrap an argv with `/usr/bin/timeout -k 5 <secs>` so hanging regression cases fail bounded.
[[nodiscard]] AlVal xat_rg_timeout(auto secs, auto argv) {
  return al_cons("/usr/bin/timeout", al_cons("-k", al_cons("5", al_cons(secs, argv))));
}

/// Compile a case for AArch64 with `entry`; returns (values err runnable), checking a COMPILE-ERROR case's substring.
// effects: !exec
[[nodiscard]] std::tuple<AlVal, AlVal> xat_rg_a64_build(auto comp, auto entry, auto lp, auto bp, auto label, auto cerr, auto sub) {
  const auto r = al_sys_exec(xat_rg_timeout(
    "300",
    al_list(comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp)
  ), "");
  const auto comb = al_cat(al_head(al_tail(r)), al_nth(int64_t{2}, r));
  if (al_truthy(cerr)) {
    if (al_head(r) == int64_t{0}) {
      return std::make_tuple(al_cat(label, " expected compile failure containing '", sub, "' but compilation succeeded"), nullptr);
    } else if (al_truthy(xat_contains(comb, sub))) {
      return std::make_tuple(nullptr, nullptr);
    } else {
      return std::make_tuple(al_cat(label, " compile failed without '", sub, "': ", xat_trunc(comb, int64_t{200})), nullptr);
    }
  } else if (!(al_head(r) == int64_t{0})) {
    return std::make_tuple(al_cat(label, " compile failed rc=", al_str(al_head(r)), ": ", xat_trunc(comb, int64_t{200})), nullptr);
  } else {
    return std::make_tuple(nullptr, true);
  }
}

/// Run a built AArch64 binary under qemu-aarch64 on the default heap and, when `gc` is set, again on a 64 KiB heap.
// effects: !exec
[[nodiscard]] AlVal xat_rg_a64_exec(auto qemu, auto bp, auto exp_, auto label, auto gc) {
  const auto e1 = xat_rg_expect_line(
    xat_rg_timeout("120", al_list(qemu, bp, "--call", "main")),
    exp_,
    label
  );
  if ((!al_is_null(e1)) || (!al_truthy(gc))) {
    return e1;
  } else {
    return xat_rg_expect_line(
      xat_rg_timeout("120", al_list(qemu, bp, "--gc-size", "65536", "--call", "main")),
      exp_,
      al_cat(label, " GC64K")
    );
  }
}

/// Build and run one AArch64 optimization tier, unlinking bp afterwards. Returns nil on success, else an error string.
// effects: (!fs !exec)
[[nodiscard]] AlVal xat_rg_run_a64_tier(auto comp, auto qemu, auto entry, auto label, auto lp, auto bp, auto exp_, auto cerr, auto sub, auto gc) {
  const auto [e, runnable] = xat_rg_a64_build(comp, entry, lp, bp, label, cerr, sub);
  const auto err = al_if((al_is_null(e) && al_truthy(runnable)), [&]() { return xat_rg_a64_exec(qemu, bp, exp_, label, gc); }, [&]() { return e; });
  (void)(xat_safe_unlink(bp));
  return err;
}

/// One a64 unit: compile with the AArch64 entry the CLI uses for `--target aarch64-linux` and run under qemu-aarch64,
/// mirroring the header's x86-64 modes (`gc64k` adds a 64 KiB heap run, `o2` adds the -O2 entry). Returns nil or an error.
// effects: (!fs !exec)
[[nodiscard]] AlVal xat_rg_run_a64(auto comp, auto qemu, auto name, auto lp, auto bp, auto exp_, auto cerr, auto sub, auto modes) {
  const auto gc = xat_rg_has(modes, "gc64k");
  const auto e1 = xat_rg_run_a64_tier(
    comp,
    qemu,
    "xa-compile-air-a64-to-elf-packed",
    al_cat("regress ", name, " [a64]"),
    lp,
    bp,
    exp_,
    cerr,
    sub,
    gc
  );
  if ((!al_is_null(e1)) || (!(al_truthy(xat_rg_has(modes, "o2"))))) {
    return e1;
  } else {
    return xat_rg_run_a64_tier(
      comp,
      qemu,
      "xa-compile-air-a64-to-elf-o2",
      al_cat("regress ", name, " [a64 -O2]"),
      lp,
      bp,
      exp_,
      cerr,
      sub,
      gc
    );
  }
}

/// Print the per-mode log lines of one case.
// effects: !io
[[nodiscard]] AlVal xat_rg_print_lines(auto lines) {
  if (al_is_null(lines)) {
    return nullptr;
  } else {
    (void)(al_print(al_head(lines)));
    return xat_rg_print_lines(al_tail(lines));
  }
}

/// Check monotonic filename order before allocating merge runs.
[[nodiscard]] AlVal xat_sorted_strs_p(auto prev, auto xs) {
  return al_or(
    al_is_null(xs),
    [&]() -> AlVal {
      return al_and(
        (!(al_truthy(xat_str_lt(al_head(xs), prev)))),
        [&]() -> AlVal {
          return xat_sorted_strs_p(al_head(xs), al_tail(xs));
        }
      );
    }
  );
}

/// Compare filename bytes using the same lexicographic order as canonical map keys.
[[nodiscard]] AlVal xat_str_lt(auto a, auto b) {
  return (xa_std_cmp_str(a, b) < int64_t{0});
}

/// Take half of a filename list; reversing this prefix does not change the sort result.
[[nodiscard]] std::tuple<AlVal, AlVal> xat_sort_strs_split(auto xs, auto n, auto left) {
  if (n == int64_t{0}) {
    return std::make_tuple(left, xs);
  } else {
    return xat_sort_strs_split(al_tail(xs), al_fx_sub(n, int64_t{1}), al_cons(al_head(xs), left));
  }
}

/// Merge two ordered runs, building the prefix reversed for a tail-recursive merge.
[[nodiscard]] AlVal xat_sort_strs_merge(auto a, auto b, auto acc) {
  if (al_is_null(a)) {
    return xat_rev_prepend(acc, b);
  } else if (al_is_null(b)) {
    return xat_rev_prepend(acc, a);
  } else if (al_truthy(xat_str_lt(al_head(b), al_head(a)))) {
    return xat_sort_strs_merge(a, al_tail(b), al_cons(al_head(b), acc));
  } else {
    return xat_sort_strs_merge(al_tail(a), b, al_cons(al_head(a), acc));
  }
}

/// Sort a filename list in O(n log n), or reuse a run already in bytewise order.
[[nodiscard]] AlVal xat_sort_strs(auto xs) {
  if (al_is_null(xs) || al_truthy(xat_sorted_strs_p(al_head(xs), al_tail(xs)))) {
    return xs;
  } else {
    const auto [left, right] = xat_sort_strs_split(xs, al_fx_div(xat_list_len(xs), int64_t{2}), nullptr);
    return xat_sort_strs_merge(xat_sort_strs(left), xat_sort_strs(right), nullptr);
  }
}

/// Validate a regression header mode token (`o1`, `o2`, `gc64k`, `eval`, `a64`, `noa64`, `notc`).
[[nodiscard]] AlVal xat_rg_mode_valid(auto m) {
  return (al_equal(m, "o1") ||
    al_equal(m, "o2") ||
    al_equal(m, "gc64k") ||
    al_equal(m, "eval") ||
    al_equal(m, "a64") ||
    al_equal(m, "noa64") ||
    al_equal(m, "notc"));
}

/// Strict parse of "a,b,c": returns (err . modes); err non-nil on empty/unknown token or no mode.
[[nodiscard]] AlVal xat_rg_modes_loop(auto s, auto acc) {
  const auto c = al_string_find(s, ",", int64_t{0});
  const auto tok = xat_trim(al_if((c < int64_t{0}), [&]() { return s; }, [&]() { return al_sub(s, int64_t{0}, c); }));
  if (!al_truthy(xat_rg_mode_valid(tok))) {
    return al_cons(al_cat("unknown or empty mode '", xat_trunc(tok, int64_t{40}), "' (valid: o1,o2,gc64k,eval,a64,noa64,notc, lowercase)"), nullptr);
  } else if (c < int64_t{0}) {
    return al_cons(nullptr, al_reverse(al_cons(tok, acc)));
  } else {
    return xat_rg_modes_loop(al_sub(s, al_fx_add(c, int64_t{1}), al_len(s)), al_cons(tok, acc));
  }
}

/// Check whether a specific mode token is present in a regression case's mode list.
[[nodiscard]] AlVal xat_rg_has(auto modes, auto m) {
  if (al_is_null(modes)) {
    return nullptr;
  } else if (al_equal(al_head(modes), m)) {
    return true;
  } else {
    return xat_rg_has(al_tail(modes), m);
  }
}

/// Filter to regression `.aln` names; reversing here tends to restore checkout order.
[[nodiscard]] AlVal xat_rg_collect_files(auto files, auto acc) {
  if (al_is_null(files)) {
    return acc;
  } else {
    const auto f = al_head(files);
    if (al_truthy(xat_endswith(f, ".aln")) && (al_len(f) > int64_t{4})) {
      return xat_rg_collect_files(al_tail(files), al_cons(f, acc));
    } else {
      return xat_rg_collect_files(al_tail(files), acc);
    }
  }
}

/// Detect potentially heavy regression cases (large source or >=10000 loop/size literals) for LPT front-loading.
[[nodiscard]] AlVal xat_rg_heavy_src_p(auto src) {
  return ((al_len(src) >= int64_t{1200}) || (al_string_find(src, "0000", int64_t{0}) >= int64_t{0}));
}

/// Prepend a unit onto bucket index `bidx` of the 14-slot LPT bucket vector.
[[nodiscard]] AlVal xat_rg_push_bkt(auto bkts, auto bidx, auto unit) {
  return al_put(bkts, bidx, al_cons(unit, al_at(bkts, bidx)));
}

/// Flatten the 14-slot LPT bucket vector (0..13, heaviest first) into one ordered work-unit list.
[[nodiscard]] AlVal xat_rg_flatten_bkts(auto bkts, auto idx, auto acc) {
  if (idx < int64_t{0}) {
    return acc;
  } else {
    return xat_rg_flatten_bkts(
      bkts,
      al_fx_sub(idx, int64_t{1}),
      xat_rev_prepend(al_at(bkts, idx), acc)
    );
  }
}

/// Build work units for one case across 14 LPT priority buckets (heavy eval/a64/o2/o1 first, then normal, with fast
/// eval last). Unit vector layout: #(rg uid kind name lp exp cerr sub modes)
// effects: !fs
[[nodiscard]] std::tuple<AlVal, AlVal> xat_rg_prepare_loop(auto files, auto dir, auto qemu, auto specs_rev, auto bkts) {
  if (al_is_null(files)) {
    return std::make_tuple(al_reverse(specs_rev), xat_rg_flatten_bkts(bkts, int64_t{13}, nullptr));
  } else {
    const auto f = al_head(files);
    const auto name = al_sub(f, int64_t{0}, al_fx_sub(al_len(f), int64_t{4}));
    const auto lp = xat_path_join(dir, f);
    const auto ep = xat_path_join(dir, al_cat(name, ".expected"));
    const auto src = al_read_file(lp);
    const auto hdr = xat_first_line(src);
    if (!(al_truthy(xat_startswith(hdr, ";; regress:")))) {
      const auto pe = al_cat("regress ", name, ": first line must be ';; regress: modes=o1,o2,gc64k,eval' (got '", xat_trunc(hdr, int64_t{80}), "')");
      return xat_rg_prepare_loop(
        al_tail(files),
        dir,
        qemu,
        al_cons(std::vector<AlVal>{f, name, lp, nullptr, "", nullptr, "", pe}, specs_rev),
        bkts
      );
    } else if (!al_truthy(xat_stat_exists(ep))) {
      const auto pe = al_cat("regress ", name, ": missing ", name, ".expected");
      return xat_rg_prepare_loop(
        al_tail(files),
        dir,
        qemu,
        al_cons(std::vector<AlVal>{f, name, lp, nullptr, "", nullptr, "", pe}, specs_rev),
        bkts
      );
    } else {
      const auto mpos = al_string_find(hdr, "modes=", int64_t{0});
      const auto mres = xat_rg_modes_loop(
        al_if((mpos < int64_t{0}), [&]() { return "o1,o2,gc64k,eval"; }, [&]() { return al_sub(hdr, al_fx_add(mpos, int64_t{6}), al_len(hdr)); }),
        nullptr
      );
      const auto exp_ = xat_first_line(al_read_file(ep));
      if (!al_is_null(al_head(mres))) {
        const auto pe = al_cat("regress ", name, ": bad header modes: ", al_head(mres));
        return xat_rg_prepare_loop(
          al_tail(files),
          dir,
          qemu,
          al_cons(std::vector<AlVal>{f, name, lp, nullptr, exp_, nullptr, "", pe}, specs_rev),
          bkts
        );
      } else if (al_is_null(al_tail(mres))) {
        const auto pe = al_cat("regress ", name, ": no modes would execute");
        return xat_rg_prepare_loop(
          al_tail(files),
          dir,
          qemu,
          al_cons(std::vector<AlVal>{f, name, lp, nullptr, exp_, nullptr, "", pe}, specs_rev),
          bkts
        );
      } else {
        const auto modes = xat_rg_effective_modes(al_tail(mres));
        const auto cerr = xat_startswith(exp_, "COMPILE-ERROR:");
        const auto sub = al_if(al_truthy(cerr), [&]() { return xat_trim(al_sub(exp_, int64_t{14}, al_len(exp_))); }, [&]() { return ""; });
        const auto spec = std::vector<AlVal>{f, name, lp, modes, exp_, cerr, sub, nullptr};
        const auto heavy = al_and((!al_truthy(cerr)), [&]() -> AlVal { return xat_rg_heavy_src_p(src); });
        const auto has_o1 = al_or(xat_rg_has(modes, "o1"), [&]() -> AlVal { return xat_rg_has(modes, "gc64k"); });
        const auto b1 = [&]() -> AlVal {
          if (al_truthy(xat_rg_has(modes, "eval"))) {
            return xat_rg_push_bkt(
              bkts,
              (al_truthy(heavy) ? int64_t{0} : int64_t{13}),
              std::vector<AlVal>{
                al_sym("rg"),
                al_cat(name, ":eval"),
                al_sym("eval"),
                name,
                lp,
                exp_,
                cerr,
                sub,
                modes,
              }
            );
          } else {
            return bkts;
          }
        }();
        const auto b2 = [&]() -> AlVal {
          if (al_truthy(xat_rg_has(modes, "a64")) && (!(al_equal(qemu, "")))) {
            return xat_rg_push_bkt(
              b1,
              (al_truthy(heavy) ? int64_t{1} : int64_t{7}),
              std::vector<AlVal>{
                al_sym("rg"),
                al_cat(name, ":a64"),
                al_sym("a64"),
                name,
                lp,
                exp_,
                cerr,
                sub,
                modes,
              }
            );
          } else {
            return b1;
          }
        }();
        const auto b3 = [&]() -> AlVal {
          if (al_truthy(xat_rg_has(modes, "o2"))) {
            return xat_rg_push_bkt(
              b2,
              (al_truthy(heavy) ? int64_t{5} : int64_t{11}),
              std::vector<AlVal>{
                al_sym("rg"),
                al_cat(name, ":o2"),
                al_sym("o2"),
                name,
                lp,
                exp_,
                cerr,
                sub,
                modes,
              }
            );
          } else {
            return b2;
          }
        }();
        const auto b4 = [&]() -> AlVal {
          if (al_truthy(has_o1)) {
            return xat_rg_push_bkt(
              b3,
              (al_truthy(heavy) ? int64_t{6} : int64_t{12}),
              std::vector<AlVal>{
                al_sym("rg"),
                al_cat(name, ":o1"),
                al_sym("o1"),
                name,
                lp,
                exp_,
                cerr,
                sub,
                modes,
              }
            );
          } else {
            return b3;
          }
        }();
        const auto b5 = [&]() -> AlVal {
          if (al_truthy(xat_rg_has(modes, "notc"))) {
            return xat_rg_push_bkt(
              b4,
              (al_truthy(heavy) ? int64_t{2} : int64_t{8}),
              std::vector<AlVal>{
                al_sym("rg"),
                al_cat(name, ":notc"),
                al_sym("notc"),
                name,
                lp,
                exp_,
                cerr,
                sub,
                modes,
              }
            );
          } else {
            return b4;
          }
        }();
        return xat_rg_prepare_loop(al_tail(files), dir, qemu, al_cons(spec, specs_rev), b5);
      }
    }
  }
}

/// Prepare Phase 23 corpus once: returns #(err msg) or #(ok case-specs units qemu).
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xat_rg_prepare(auto cfg, auto td) {
  const auto dir = al_get(cfg, "regress-dir");
  const auto st = al_sys_stat(dir);
  if (al_is_null(st)) {
    return std::vector<AlVal>{
      al_sym("err"),
      al_cat("Regress: corpus directory '", dir, "' missing (required in-repo test input)"),
    };
  } else if (!((al_nth(int64_t{2}, st) & int64_t{61440}) == int64_t{16384})) {
    return std::vector<AlVal>{
      al_sym("err"),
      al_cat("Regress: '", dir, "' is not a corpus directory"),
    };
  } else {
    const auto qemu = xat_which("qemu-aarch64");
    const auto entries = sys_readdir(dir);
    const auto sorted = xat_sort_strs(xat_rg_collect_files(entries, nullptr));
    if (al_is_null(sorted)) {
      return std::vector<AlVal>{
        al_sym("err"),
        al_cat("Regress: 0 cases found in '", dir, "' (empty corpus is a failure)"),
      };
    } else {
      const auto [specs, units] = xat_rg_prepare_loop(
        sorted,
        dir,
        qemu,
        nullptr,
        std::vector<AlVal>{
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
          nullptr,
        }
      );
      const auto st_err = xat_rg_ensure_selftest(cfg, al_get(cfg, "compiler"), specs, td);
      if (!(al_equal(st_err, ""))) {
        return std::vector<AlVal>{al_sym("err"), st_err};
      } else {
        return std::vector<AlVal>{al_sym("ok"), specs, units, qemu};
      }
    }
  }
}

/// Verify that an expected-compile-error regression case actually failed compilation and emitted the required substring `sub`.
[[nodiscard]] AlVal xat_rg_check_cerr_res(auto ok, auto comb, auto sub, auto label) {
  if (al_truthy(ok)) {
    return al_cat(label, " expected compile failure containing '", sub, "' but compilation succeeded");
  } else if (al_truthy(xat_contains(comb, sub))) {
    return nullptr;
  } else {
    return al_cat(label, " compile failed without '", sub, "': ", xat_trunc(comb, int64_t{200}));
  }
}

/// Execute the standalone eval regression unit for one case without requiring a compiler daemon.
// effects: (!fs !exec)
[[nodiscard]] AlVal xat_rg_exec_eval(auto eval_bin, auto name, auto lp, auto exp_, auto cerr, auto sub) {
  return al_list(
    al_cons("eval", xat_rg_note_line(
      name,
      "eval",
      [&]() -> AlVal {
        if (al_equal(eval_bin, "") || al_is_null(xat_stat_exists(eval_bin))) {
          return al_cat("regress ", name, " eval: alien-eval binary '", eval_bin, "' not found (part of the toolchain; cannot skip)");
        } else if (al_truthy(cerr)) {
          return xat_rg_expect_eval_cerr(
            al_list(eval_bin, "--eval-file", lp, "--call", "main"),
            sub,
            al_cat("regress ", name, " eval")
          );
        } else {
          return xat_rg_expect_line(
            al_list(eval_bin, "--eval-file", lp, "--call", "main"),
            exp_,
            al_cat("regress ", name, " eval")
          );
        }
      }()
    ))
  );
}

/// Prepend SELFTEST_COMPILER & ALIEN_COMPILER via env when Phase 23 recorded a resolved selftest compiler under td.
// local
// effects: !fs
[[nodiscard]] AlVal xat_rg_wrap_st_env(auto td, auto comp, auto argv) {
  const auto p = xat_path_join(td, "selftest_compiler");
  if (al_truthy(xat_stat_exists(p))) {
    return al_cons("/usr/bin/env", al_cons(al_cat("SELFTEST_COMPILER=", al_read_file(p)), al_cons(al_cat("ALIEN_COMPILER=", comp), argv)));
  } else {
    return argv;
  }
}

/// Execute the x86-64 -O1 unit (o1 + gc64k sharing ONE -O1 compile).
/// Returns (values pairs dm-healthy).
// effects: (!fs !net !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xat_rg_exec_o1(auto dm, auto comp, auto td, auto name, auto lp, auto exp_, auto cerr, auto sub, auto modes) {
  const auto m_o1 = xat_rg_has(modes, "o1");
  const auto m_gc = xat_rg_has(modes, "gc64k");
  const auto b1 = xat_path_join(td, al_cat("rg_", name, "_o1"));
  if (al_truthy(m_o1) || al_truthy(m_gc)) {
    const auto [ok0, comb0, dmh] = xat_dm_compile_ex(dm, comp, lp, b1, nullptr);
    const auto [ok1, comb1] = [&]() -> std::tuple<AlVal, AlVal> {
      if (al_truthy(cerr) &&
        (!al_truthy(ok0)) &&
        (!al_is_null(dm)) &&
        (!(al_truthy(xat_contains(comb0, sub))))) {
        return xat_dm_cold_compile(comp, lp, b1, nullptr);
      } else {
        return std::make_tuple(ok0, comb0);
      }
    }();
    const auto r_o1 = [&]() -> AlVal {
      if (al_truthy(m_o1)) {
        return al_cons("o1", xat_rg_note_line(
          name,
          "O1",
          [&]() -> AlVal {
            if (al_truthy(cerr)) {
              return xat_rg_check_cerr_res(ok1, comb1, sub, al_cat("regress ", name, " -O1"));
            } else if (!al_truthy(ok1)) {
              return al_cat("regress ", name, " -O1 failed: ", xat_trunc(comb1, int64_t{240}));
            } else {
              return xat_rg_expect_line(
                xat_rg_wrap_st_env(td, comp, al_list(b1, "--call", "main")),
                exp_,
                al_cat("regress ", name, " -O1")
              );
            }
          }()
        ));
      } else {
        return nullptr;
      }
    }();
    const auto r_gc = [&]() -> AlVal {
      if (al_truthy(m_gc)) {
        return al_cons("gc64k", xat_rg_note_line(
          name,
          "GC64K",
          [&]() -> AlVal {
            if (al_truthy(cerr)) {
              return xat_rg_check_cerr_res(ok1, comb1, sub, al_cat("regress ", name, " GC64K"));
            } else if (!al_truthy(ok1)) {
              return al_cat("regress ", name, " GC64K failed: ", xat_trunc(comb1, int64_t{240}));
            } else {
              return xat_rg_expect_line(
                xat_rg_wrap_st_env(td, comp, al_list(b1, "--gc-size", "65536", "--call", "main")),
                exp_,
                al_cat("regress ", name, " GC64K")
              );
            }
          }()
        ));
      } else {
        return nullptr;
      }
    }();
    (void)(xat_safe_unlink(b1));
    const auto acc1 = al_if(al_is_null(r_gc), [&]() { return nullptr; }, [&]() { return al_list(r_gc); });
    return std::make_tuple(al_if(al_is_null(r_o1), [&]() { return acc1; }, [&]() { return al_cons(r_o1, acc1); }), dmh);
  } else {
    return std::make_tuple(nullptr, (!al_is_null(dm)));
  }
}

/// Compile and execute one regression case in `-O2` mode (using the daemon with cold-compile fallback on error-text mismatches) and clean up the binary.
// effects: (!fs !net !exec)
[[nodiscard]] std::tuple<AlVal, AlVal> xat_rg_exec_o2(auto dm, auto comp, auto td, auto name, auto lp, auto exp_, auto cerr, auto sub) {
  const auto b2 = xat_path_join(td, al_cat("rg_", name, "_o2"));
  const auto [ok0, comb0, dmh] = xat_dm_compile_ex(dm, comp, lp, b2, true);
  const auto [ok2, comb2] = [&]() -> std::tuple<AlVal, AlVal> {
    if (al_truthy(cerr) &&
      (!al_truthy(ok0)) &&
      (!al_is_null(dm)) &&
      (!(al_truthy(xat_contains(comb0, sub))))) {
      return xat_dm_cold_compile(comp, lp, b2, true);
    } else {
      return std::make_tuple(ok0, comb0);
    }
  }();
  const auto e2 = [&]() -> AlVal {
    if (al_truthy(cerr)) {
      return xat_rg_check_cerr_res(ok2, comb2, sub, al_cat("regress ", name, " -O2"));
    } else if (!al_truthy(ok2)) {
      return al_cat("regress ", name, " -O2 failed: ", xat_trunc(comb2, int64_t{240}));
    } else {
      return xat_rg_expect_line(
        xat_rg_wrap_st_env(td, comp, al_list(b2, "--call", "main")),
        exp_,
        al_cat("regress ", name, " -O2")
      );
    }
  }();
  (void)(xat_safe_unlink(b2));
  return std::make_tuple(al_list(al_cons("o2", xat_rg_note_line(name, "O2", e2))), dmh);
}

/// Compile a value case with `--no-typecheck` through compiler `entry`, run it (under `runner`, e.g. qemu-aarch64,
/// when non-empty) and, when `gc` is set, again on a 64 KiB heap; unlinks `bp`. Returns nil or an error string.
// effects: (!fs !exec)
[[nodiscard]] AlVal xat_rg_notc_tier(auto comp, auto runner, auto entry, auto label, auto lp, auto bp, auto exp_, auto gc) {
  const auto r = al_sys_exec(xat_rg_timeout(
    "300",
    al_list(comp, "--call", entry, "--aln-file-arg", lp, "--out-elf", bp, "--no-typecheck")
  ), "");
  const auto pre = al_if(al_equal(runner, ""), [&]() { return al_list(bp); }, [&]() { return al_list(runner, bp); });
  const auto err = [&]() -> AlVal {
    if (!(al_head(r) == int64_t{0})) {
      return al_cat(label, " compile failed rc=", al_str(al_head(r)), ": ", xat_trunc(al_cat(al_head(al_tail(r)), al_nth(int64_t{2}, r)), int64_t{200}));
    } else {
      const auto e1 = xat_rg_expect_line(
        xat_rg_timeout("120", al_append(pre, al_list("--call", "main"))),
        exp_,
        label
      );
      if ((!al_is_null(e1)) || (!al_truthy(gc))) {
        return e1;
      } else {
        return xat_rg_expect_line(
          xat_rg_timeout("120", al_append(pre, al_list("--gc-size", "65536", "--call", "main"))),
          exp_,
          al_cat(label, " GC64K")
        );
      }
    }
  }();
  (void)(xat_safe_unlink(bp));
  return err;
}

/// The notc unit reruns a value case with `--no-typecheck`, which skips static checking but keeps every runtime
/// guard: x86-64 -O1 and -O2, then AArch64 -O1 and -O2 under qemu-aarch64 when present (`gc64k` in the header also
/// runs each -O1 binary on a 64 KiB heap). Returns nil or the first error string.
// effects: (!fs !exec)
[[nodiscard]] AlVal xat_rg_exec_notc(auto comp, auto qemu, auto td, auto name, auto lp, auto exp_, auto cerr, auto modes) {
  const auto gc = xat_rg_has(modes, "gc64k");
  const auto bp = xat_path_join(td, al_cat("rg_", name, "_notc"));
  const auto lbl = al_cat("regress ", name, " [notc");
  const auto e1 = [&]() -> AlVal {
    if (al_truthy(cerr)) {
      return al_cat(lbl, "]: notc needs a value case (--no-typecheck turns static type errors into runtime traps)");
    } else {
      return xat_rg_notc_tier(
        comp,
        "",
        "xa-compile-air-m4b-elf-packed",
        al_cat(lbl, " -O1]"),
        lp,
        bp,
        exp_,
        gc
      );
    }
  }();
  const auto e2 = [&]() -> AlVal {
    if (!al_is_null(e1)) {
      return e1;
    } else {
      return xat_rg_notc_tier(
        comp,
        "",
        "xa-compile-air-m4b-elf-o2",
        al_cat(lbl, " -O2]"),
        lp,
        bp,
        exp_,
        nullptr
      );
    }
  }();
  const auto e3 = [&]() -> AlVal {
    if ((!al_is_null(e2)) || al_equal(qemu, "")) {
      return e2;
    } else {
      return xat_rg_notc_tier(
        comp,
        qemu,
        "xa-compile-air-a64-to-elf-packed",
        al_cat(lbl, " a64 -O1]"),
        lp,
        bp,
        exp_,
        gc
      );
    }
  }();
  if ((!al_is_null(e3)) || al_equal(qemu, "")) {
    return e3;
  } else {
    return xat_rg_notc_tier(
      comp,
      qemu,
      "xa-compile-air-a64-to-elf-o2",
      al_cat(lbl, " a64 -O2]"),
      lp,
      bp,
      exp_,
      nullptr
    );
  }
}

/// Return true when a regression work unit (`'o1` or `'o2`) benefits from a warm x86-64 compiler daemon.
[[nodiscard]] AlVal xat_rg_unit_needs_dm_p(auto unit) {
  const auto k = al_at_c<2>(unit);
  return (al_eq(k, al_sym("o1")) || al_eq(k, al_sym("o2")));
}

/// Execute one regress work unit; returns (cons pairs dm-healthy).
// effects: (!fs !net !exec)
[[nodiscard]] AlVal xat_rg_exec_unit(auto dm, auto comp, auto eval_bin, auto qemu, auto td, auto unit) {
  const auto kind = al_at_c<2>(unit);
  const auto name = al_at_c<3>(unit);
  const auto lp = al_at_c<4>(unit);
  const auto exp_ = al_at_c<5>(unit);
  const auto cerr = al_at_c<6>(unit);
  const auto sub = al_at_c<7>(unit);
  const auto modes = al_at_c<8>(unit);
  if (al_eq(kind, al_sym("eval"))) {
    return al_cons(xat_rg_exec_eval(eval_bin, name, lp, exp_, cerr, sub), (!al_is_null(dm)));
  } else if (al_eq(kind, al_sym("o1"))) {
    const auto [ps, h] = xat_rg_exec_o1(dm, comp, td, name, lp, exp_, cerr, sub, modes);
    return al_cons(ps, h);
  } else if (al_eq(kind, al_sym("o2"))) {
    const auto [ps, h] = xat_rg_exec_o2(dm, comp, td, name, lp, exp_, cerr, sub);
    return al_cons(ps, h);
  } else if (al_eq(kind, al_sym("notc"))) {
    return al_cons(al_list(
      al_cons("notc", xat_rg_note_line(
        name,
        "notc",
        xat_rg_exec_notc(comp, qemu, td, name, lp, exp_, cerr, modes)
      ))
    ), (!al_is_null(dm)));
  } else {
    const auto e = xat_rg_run_a64(
      comp,
      qemu,
      name,
      lp,
      xat_path_join(td, al_cat("rg_", name, "_a64")),
      exp_,
      cerr,
      sub,
      modes
    );
    return al_cons(al_list(al_cons("a64", xat_rg_note_line(name, "a64", e))), (!al_is_null(dm)));
  }
}

/// Record per-mode `(mode . result)` pairs from a completed regression unit into `res-map` keyed by `<name>:<mode>`.
[[nodiscard]] AlVal xat_rg_store_pairs(auto res_map, auto name, auto pairs) {
  if (al_is_null(pairs)) {
    return res_map;
  } else {
    const auto p = al_head(pairs);
    return xat_rg_store_pairs(
      al_put(res_map, al_cat(name, ":", al_head(p)), al_tail(p)),
      name,
      al_tail(pairs)
    );
  }
}

/// Synthesize failure result pairs for every mode owned by a regression unit when a worker crashes before returning results.
[[nodiscard]] AlVal xat_rg_unit_fail_pairs(auto unit, auto msg) {
  const auto kind = al_at_c<2>(unit);
  const auto modes = al_at_c<8>(unit);
  if (al_eq(kind, al_sym("eval"))) {
    return al_list(al_cons("eval", al_cons(msg, nullptr)));
  } else if (al_eq(kind, al_sym("o1"))) {
    const auto b = al_if(al_truthy(xat_rg_has(modes, "gc64k")), [&]() { return al_list(al_cons("gc64k", al_cons(msg, nullptr))); }, [&]() { return nullptr; });
    if (al_truthy(xat_rg_has(modes, "o1"))) {
      return al_cons(al_cons("o1", al_cons(msg, nullptr)), b);
    } else {
      return b;
    }
  } else if (al_eq(kind, al_sym("o2"))) {
    return al_list(al_cons("o2", al_cons(msg, nullptr)));
  } else if (al_eq(kind, al_sym("notc"))) {
    return al_list(al_cons("notc", al_cons(msg, nullptr)));
  } else {
    return al_list(al_cons("a64", al_cons(msg, nullptr)));
  }
}

/// Serial execution of all regress units with one warm daemon.
// effects: (!fs !net !exec)
[[nodiscard]] AlVal xat_rg_serial_loop(auto units, auto dm, auto comp, auto eval_bin, auto qemu, auto td, auto res_map) {
  if (al_is_null(units)) {
    (void)(xat_dm_stop(dm));
    return res_map;
  } else {
    const auto u = al_head(units);
    const auto r = xat_rg_exec_unit(dm, comp, eval_bin, qemu, td, u);
    const auto dm2 = al_if(al_truthy(al_tail(r)), [&]() { return dm; }, [&]() { return nullptr; });
    return xat_rg_serial_loop(
      al_tail(units),
      dm2,
      comp,
      eval_bin,
      qemu,
      td,
      xat_rg_store_pairs(res_map, al_at_c<3>(u), al_head(r))
    );
  }
}

/// Parallel worker for standalone Phase 23 (`--only 23` / `--phases 23`).
/// Lazily starts one private warm compiler daemon on its first o1/o2 unit and stops it on nil.
/// Actor worker executing regression cases on demand inside `xa-try` and sending results back to the pool.
// effects: (!actors !fs !net !exec !try)
[[nodiscard]] AlVal xat_rg_worker(auto parent, auto wid, auto comp, auto eval_bin, auto qemu, auto td, auto dm, auto dm_tried) {
  const auto msg = al_recv();
  if (al_is_null(msg)) {
    (void)(xat_dm_stop(dm));
    return nullptr;
  } else {
    const auto need_dm = al_and(
      al_is_null(dm),
      [&]() -> AlVal {
        return al_and((!al_truthy(dm_tried)), [&]() -> AlVal { return xat_rg_unit_needs_dm_p(msg); });
      }
    );
    const auto dm2 = al_if(al_truthy(need_dm), [&]() { return xat_dm_start(comp, td, al_cat("rg", al_str(wid))); }, [&]() { return dm; });
    const auto tried2 = al_if(al_truthy(need_dm), [&]() { return true; }, [&]() { return dm_tried; });
    const auto name = al_at_c<3>(msg);
    const auto tr = al_try([=]() -> AlVal {
      return xat_rg_exec_unit(dm2, comp, eval_bin, qemu, td, msg);
    });
    const auto ok_p = (al_is_vec(tr) && al_eq(al_at_c<0>(tr), al_sym("ok")));
    const auto pairs = [&]() -> AlVal {
      if (al_truthy(ok_p)) {
        return al_head(al_at_c<1>(tr));
      } else {
        return xat_rg_unit_fail_pairs(
          msg,
          al_cat("regress ", name, ": worker exception: ", al_str(al_at_c<1>(tr)))
        );
      }
    }();
    const auto dm3 = [&]() -> AlVal {
      if (al_truthy(ok_p) && al_truthy(al_tail(al_at_c<1>(tr)))) {
        return dm2;
      } else {
        if (!al_truthy(ok_p)) {
          (void)(xat_dm_stop(dm2));
        }
        return nullptr;
      }
    }();
    (void)(al_send(parent, std::vector<AlVal>{al_sym("rg-ok"), al_self(), name, pairs}));
    return xat_rg_worker(parent, wid, comp, eval_bin, qemu, td, dm3, tried2);
  }
}

/// Spawn and monitor `n` regression worker actors for the parallel regression runner.
// effects: (!actors !fs !net !exec !try)
[[nodiscard]] AlVal xat_rg_spawn_workers(auto parent, auto comp, auto eval_bin, auto qemu, auto td, auto n, auto acc) {
  if (n <= int64_t{0}) {
    return acc;
  } else {
    const auto pid = al_spawn(xat_rg_worker, al_list(parent, n, comp, eval_bin, qemu, td, nullptr, nullptr));
    (void)(al_monitor(pid));
    return xat_rg_spawn_workers(
      parent,
      comp,
      eval_bin,
      qemu,
      td,
      al_fx_sub(n, int64_t{1}),
      al_cons(pid, acc)
    );
  }
}

/// Seed each spawned regression pool worker with its initial case (or nil shutdown sentinel).
// effects: !actors
[[nodiscard]] std::tuple<AlVal, AlVal, AlVal> xat_rg_dispatch_init(auto pids, auto jobs, auto pend, auto active) {
  if (al_is_null(pids)) {
    return std::make_tuple(jobs, pend, active);
  } else if (al_is_null(jobs)) {
    (void)(al_send(al_head(pids), nullptr));
    return xat_rg_dispatch_init(al_tail(pids), nullptr, pend, active);
  } else {
    (void)(al_send(al_head(pids), al_head(jobs)));
    return xat_rg_dispatch_init(
      al_tail(pids),
      al_tail(jobs),
      al_fx_add(pend, int64_t{1}),
      al_put(active, al_head(pids), al_head(jobs))
    );
  }
}

/// Mark all remaining queued regression units as failed if every pool worker crashes before the queue drains.
[[nodiscard]] AlVal xat_rg_fail_queued_units(auto rem_jobs, auto reason, auto res_map) {
  if (al_is_null(rem_jobs)) {
    return res_map;
  } else {
    const auto u = al_head(rem_jobs);
    const auto name = al_at_c<3>(u);
    const auto msg = al_cat("regress ", name, ": not run (all pool workers crashed: ", al_str(reason), ")");
    return xat_rg_fail_queued_units(
      al_tail(rem_jobs),
      reason,
      xat_rg_store_pairs(res_map, name, xat_rg_unit_fail_pairs(u, msg))
    );
  }
}

/// Waits until both pending == 0 AND alive == 0 (every worker completed xat-dm-stop and exited).
/// Coordinate the monitored regression worker pool, handling completions, refills, and `(down pid reason)` crashes.
// effects: !actors
[[nodiscard]] AlVal xat_rg_pool_loop(auto rem_jobs, auto pending, auto alive, auto res_map, auto active) {
  if ((pending <= int64_t{0}) && (alive <= int64_t{0})) {
    return res_map;
  } else {
    const auto msg = al_recv();
    if (al_is_pair(msg) && al_eq(al_head(msg), al_sym("down"))) {
      const auto wpid = al_nth(int64_t{1}, msg);
      const auto reason = al_nth(int64_t{2}, msg);
      const auto cur = al_get(active, wpid);
      const auto nalive = al_fx_sub(alive, int64_t{1});
      if (al_is_null(cur)) {
        return xat_rg_pool_loop(rem_jobs, pending, nalive, res_map, active);
      } else {
        const auto nactive = al_del(active, wpid);
        const auto name = al_at_c<3>(cur);
        const auto cmsg = al_cat("regress ", name, ": worker crashed (", al_str(reason), ")");
        const auto nmap = xat_rg_store_pairs(res_map, name, xat_rg_unit_fail_pairs(cur, cmsg));
        const auto npend = al_fx_sub(pending, int64_t{1});
        if ((npend <= int64_t{0}) && al_is_pair(rem_jobs)) {
          return xat_rg_pool_loop(
            nullptr,
            int64_t{0},
            nalive,
            xat_rg_fail_queued_units(rem_jobs, reason, nmap),
            nactive
          );
        } else {
          return xat_rg_pool_loop(rem_jobs, npend, nalive, nmap, nactive);
        }
      }
    } else if (al_is_vec(msg) && (al_len(msg) == int64_t{4}) && al_eq(al_at_c<0>(msg), al_sym("rg-ok"))) {
      const auto wpid = al_at_c<1>(msg);
      const auto name = al_at_c<2>(msg);
      const auto nmap = xat_rg_store_pairs(res_map, name, al_at_c<3>(msg));
      if (al_is_null(rem_jobs)) {
        (void)(al_send(wpid, nullptr));
        return xat_rg_pool_loop(
          nullptr,
          al_fx_sub(pending, int64_t{1}),
          alive,
          nmap,
          al_del(active, wpid)
        );
      } else {
        (void)(al_send(wpid, al_head(rem_jobs)));
        return xat_rg_pool_loop(
          al_tail(rem_jobs),
          pending,
          alive,
          nmap,
          al_put(active, wpid, al_head(rem_jobs))
        );
      }
    } else {
      return xat_rg_pool_loop(rem_jobs, pending, alive, res_map, active);
    }
  }
}

/// Order a regression case's active execution modes (`o1`, `o2`, `gc64k`, `eval`, `notc`, then `a64` when
/// qemu-aarch64 is present) for deterministic result reporting.
[[nodiscard]] AlVal xat_rg_display_modes(auto modes, auto qemu) {
  const auto tail = al_if((al_truthy(xat_rg_has(modes, "a64")) && (!(al_equal(qemu, "")))), [&]() { return al_list("a64"); }, [&]() { return nullptr; });
  const auto n = al_if(al_truthy(xat_rg_has(modes, "notc")), [&]() { return al_cons("notc", tail); }, [&]() { return tail; });
  const auto a = al_if(al_truthy(xat_rg_has(modes, "eval")), [&]() { return al_cons("eval", n); }, [&]() { return n; });
  const auto b = al_if(al_truthy(xat_rg_has(modes, "gc64k")), [&]() { return al_cons("gc64k", a); }, [&]() { return a; });
  const auto c = al_if(al_truthy(xat_rg_has(modes, "o2")), [&]() { return al_cons("o2", b); }, [&]() { return b; });
  if (al_truthy(xat_rg_has(modes, "o1"))) {
    return al_cons("o1", c);
  } else {
    return c;
  }
}

/// Gather per-mode errors and log lines for a single regression case in display order, flagging any missing worker result.
[[nodiscard]] AlVal xat_rg_collect_case_modes(auto name, auto dmodes, auto res_map, auto errs, auto logs) {
  if (al_is_null(dmodes)) {
    return al_cons(xat_first_err(al_reverse(errs)), al_reverse(logs));
  } else {
    const auto m = al_head(dmodes);
    const auto r = al_get(res_map, al_cat(name, ":", m));
    if (al_is_null(r)) {
      const auto me = al_cat("regress ", name, " [", m, "]: missing worker result");
      return xat_rg_collect_case_modes(name, al_tail(dmodes), res_map, al_cons(me, errs), logs);
    } else {
      return xat_rg_collect_case_modes(
        name,
        al_tail(dmodes),
        res_map,
        al_cons(al_head(r), errs),
        al_if(al_is_null(al_tail(r)), [&]() { return logs; }, [&]() { return al_cons(al_tail(r), logs); })
      );
    }
  }
}

/// Tally passed regression specs, print per-case diagnostic lines, and concatenate all errors in deterministic spec order.
// effects: !io
[[nodiscard]] AlVal xat_rg_finish_specs(auto specs, auto res_map, auto qemu, auto npass, auto errs) {
  if (al_is_null(specs)) {
    return al_list(npass, errs);
  } else {
    const auto sp = al_head(specs);
    const auto name = al_at_c<1>(sp);
    const auto modes = al_at_c<3>(sp);
    const auto prep_err = al_at_c<7>(sp);
    if (!al_is_null(prep_err)) {
      return xat_rg_finish_specs(
        al_tail(specs),
        res_map,
        qemu,
        npass,
        al_cat(errs, (al_equal(errs, "") ? "" : "\n"), prep_err)
      );
    } else {
      const auto dmodes = xat_rg_display_modes(modes, qemu);
      const auto res = xat_rg_collect_case_modes(name, dmodes, res_map, nullptr, nullptr);
      const auto e = al_head(res);
      [[maybe_unused]] const auto _p = xat_rg_print_lines(al_tail(res));
      if (al_is_null(e)) {
        return xat_rg_finish_specs(al_tail(specs), res_map, qemu, al_fx_add(npass, int64_t{1}), errs);
      } else {
        return xat_rg_finish_specs(
          al_tail(specs),
          res_map,
          qemu,
          npass,
          al_cat(errs, (al_equal(errs, "") ? "" : "\n"), e)
        );
      }
    }
  }
}

/// True iff any prepared regression case lists the `notc` mode (whose AArch64 builds need qemu-aarch64).
[[nodiscard]] AlVal xat_rg_any_notc_p(auto specs) {
  if (al_is_null(specs)) {
    return nullptr;
  } else if (al_truthy(xat_rg_has(al_at_c<3>(al_head(specs)), "notc"))) {
    return true;
  } else {
    return xat_rg_any_notc_p(al_tail(specs));
  }
}

/// Aggregate Phase 23 results in deterministic sorted order, printing [SKIP] / lines / [PASS].
// effects: (!io !fs)
[[nodiscard]] AlVal xat_rg_aggregate(auto prep, auto res_map, auto td, auto t0) {
  const auto specs = al_at_c<1>(prep);
  const auto qemu = al_at_c<3>(prep);
  [[maybe_unused]] const auto _qsk = al_if(al_equal(qemu, ""), [&]() { return xat_skip("qemu-aarch64", "regress a64", td); }, [&]() { return nullptr; });
  [[maybe_unused]] const auto _nsk = al_if((al_equal(qemu, "") && al_truthy(xat_rg_any_notc_p(specs))), [&]() { return xat_skip("qemu-aarch64", "regress notc a64", td); }, [&]() { return nullptr; });
  const auto res = xat_rg_finish_specs(specs, res_map, qemu, int64_t{0}, "");
  const auto n = al_head(res);
  const auto errs = al_nth(int64_t{1}, res);
  if (!(al_equal(errs, ""))) {
    return errs;
  } else if (n == int64_t{0}) {
    return "Regress: 0 cases passed";
  } else {
    return xat_pass(
      t0,
      "Regress",
      al_cat(al_str(n), " tests/regress cases (-O1/-O2/GC64K/eval + a64/notc per header) OK")
    );
  }
}

/// Ordered list of evicted compiler selftest modules for Phase 23 regress tests.
// local
[[nodiscard]] AlVal xat_rg_selftest_modules() {
  return al_list(
    "tests/compiler/selftest/xa_air_selftest.aln",
    "tests/compiler/selftest/xa_air_opt_selftest_a.aln",
    "tests/compiler/selftest/xa_air_opt_selftest_b.aln",
    "tests/compiler/selftest/xa_air_opt_selftest_c.aln",
    "tests/compiler/selftest/xa_air_opt_selftest_d.aln",
    "tests/compiler/selftest/xa_air_ra_rt_selftest.aln",
    "tests/compiler/selftest/xa_be_x64_selftest_a.aln",
    "tests/compiler/selftest/xa_be_x64_selftest_b.aln",
    "tests/compiler/selftest/xa_be_a64_selftest_a.aln",
    "tests/compiler/selftest/xa_be_a64_selftest_b.aln",
    "tests/compiler/selftest/xa_be_wasm_selftest.aln",
    "tests/compiler/selftest/xa_be_misc_selftest.aln",
    "tests/compiler/selftest/xa_be_leaf_fixtures.aln",
    "tests/compiler/selftest/xa_be_leaf_tests.aln",
    "tests/compiler/selftest/xa_be_leaf_tests_b.aln",
    "tests/compiler/selftest/xa_be_leaf_tests_c.aln",
    "tests/compiler/selftest/xa_acr_selftest.aln"
  );
}

/// Return the mtime (seconds) of path via guarded sys-stat, or -1 if absent/unreadable.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xat_rg_path_mtime(auto path) {
  const auto r = al_try([=]() -> AlVal {
    return al_sys_stat(path);
  });
  const auto st = al_if(al_eq(al_at_c<0>(r), al_sym("ok")), [&]() { return al_at_c<1>(r); }, [&]() { return nullptr; });
  if (al_is_null(st)) {
    return int64_t{-1};
  } else {
    return al_nth(int64_t{1}, st);
  }
}

/// True when every path in inputs exists and has mtime strictly older than bin-mt.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xat_rg_inputs_older_p(auto inputs, auto bin_mt) {
  if (al_is_null(inputs)) {
    return true;
  } else {
    const auto mt = xat_rg_path_mtime(al_head(inputs));
    if ((mt < int64_t{0}) || (mt >= bin_mt)) {
      return nullptr;
    } else {
      return xat_rg_inputs_older_p(al_tail(inputs), bin_mt);
    }
  }
}

/// Concatenate files with newline separators into one string.
// local
// effects: !fs-ro
[[nodiscard]] AlVal xat_rg_concat_files(auto files, auto acc) {
  if (al_is_null(files)) {
    const auto joined = al_string_join(al_reverse(acc), "\n");
    const auto n = al_len(joined);
    if ((n > int64_t{0}) && (al_at(joined, al_fx_sub(n, int64_t{1})) == int64_t{10})) {
      return joined;
    } else {
      return al_cat(joined, "\n");
    }
  } else {
    return xat_rg_concat_files(al_tail(files), al_cons(al_read_file(al_head(files)), acc));
  }
}

/// True iff any prepared regression case's source references alien-compiler-selftest.
// local
// effects: (!fs-ro !try)
[[nodiscard]] AlVal xat_rg_specs_need_selftest_p(auto specs) {
  if (al_is_null(specs)) {
    return nullptr;
  } else {
    const auto lp = al_at_c<2>(al_head(specs));
    const auto r = al_try([=]() -> AlVal {
      return al_read_file(lp);
    });
    if (al_eq(al_at_c<0>(r), al_sym("ok")) &&
      al_truthy(xat_contains(al_at_c<1>(r), "alien-compiler-selftest"))) {
      return true;
    } else {
      return xat_rg_specs_need_selftest_p(al_tail(specs));
    }
  }
}

/// Strip trailing '/' characters from path (preserving root "/").
// local
[[nodiscard]] AlVal xat_rg_rstrip_slash(auto s) {
  const auto n = al_len(s);
  if ((n > int64_t{1}) && (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{47})) {
    return xat_rg_rstrip_slash(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return s;
  }
}

/// Derive the repository root from cfg's "dir" (defaulting to "." when dir is "src" or "src/").
// local
[[nodiscard]] AlVal xat_rg_repo_root(auto src_dir) {
  const auto clean = xat_rg_rstrip_slash(src_dir);
  const auto i = xat_last_slash(clean, al_fx_sub(al_len(clean), int64_t{1}));
  if (i < int64_t{0}) {
    return ".";
  } else if (i == int64_t{0}) {
    return "/";
  } else {
    return al_sub(clean, int64_t{0}, i);
  }
}

/// Find the last '/' index in s at or before i, or -1 if absent.
// local
[[nodiscard]] AlVal xat_last_slash(auto s, auto i) {
  if (i < int64_t{0}) {
    return int64_t{-1};
  } else if (al_at(s, i) == int64_t{47}) {
    return i;
  } else {
    return xat_last_slash(s, al_fx_sub(i, int64_t{1}));
  }
}

/// Trim trailing CR/LF characters from s.
// local
[[nodiscard]] AlVal xat_rg_rstrip_nl(auto s) {
  const auto n = al_len(s);
  if ((n > int64_t{0}) &&
    ((al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{10}) ||
      (al_at(s, al_fx_sub(n, int64_t{1})) == int64_t{13}))) {
    return xat_rg_rstrip_nl(al_sub(s, int64_t{0}, al_fx_sub(n, int64_t{1})));
  } else {
    return s;
  }
}

/// Prefix every path in paths with repo root.
// local
[[nodiscard]] AlVal xat_rg_prefix_paths(auto repo, auto paths) {
  if (al_is_null(paths)) {
    return nullptr;
  } else {
    return al_cons(xat_path_join(repo, al_head(paths)), xat_rg_prefix_paths(repo, al_tail(paths)));
  }
}

/// Create an exclusive temporary file under dir with prefix using mktemp, or "" on failure.
// local
// effects: !exec
[[nodiscard]] AlVal xat_rg_mktemp(auto dir, auto pfx) {
  const auto r = al_sys_exec(al_list("/bin/sh", "-c", "mktemp -- \"$1/$2.XXXXXX\"", "_", dir, pfx), "");
  if (al_head(r) == int64_t{0}) {
    return xat_rg_rstrip_nl(al_head(al_tail(r)));
  } else {
    return "";
  }
}

/// Atomically rename src to dst via sys-rename (fails closed if dst is an existing directory).
// local
// effects: (!fs !try)
[[nodiscard]] AlVal xat_rg_rename_exact(auto src, auto dst) {
  const auto r = al_try([=]() -> AlVal {
    return sys_rename(src, dst);
  });
  return al_and(al_eq(al_at_c<0>(r), al_sym("ok")), [&]() -> AlVal { return al_at_c<1>(r); });
}

/// Atomic Make-free fallback build of build/alien-compiler-selftest for Phase 23.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xat_rg_build_selftest_direct(auto repo, auto comp, auto bin) {
  const auto bdir = xat_path_join(repo, "build");
  const auto all_dst = xat_path_join(repo, "build/xa_compiler_selftest_all.aln");
  const auto tmp_src = xat_rg_mktemp(bdir, ".st_all");
  const auto tmp_bin = xat_rg_mktemp(bdir, ".st_bin");
  if (al_equal(tmp_src, "") || al_equal(tmp_bin, "")) {
    if (!(al_equal(tmp_src, ""))) {
      (void)(al_sys_exec(al_list("/bin/rm", "-f", "--", tmp_src), ""));
    }
    if (!(al_equal(tmp_bin, ""))) {
      (void)(al_sys_exec(al_list("/bin/rm", "-f", "--", tmp_bin), ""));
    }
    return al_cat("Regress: failed to create temp files under ", bdir);
  } else {
    const auto files = xat_rg_prefix_paths(repo, al_cons("src/xa_compiler_all.aln", xat_rg_selftest_modules()));
    [[maybe_unused]] const auto _w = al_write_file(tmp_src, xat_rg_concat_files(files, nullptr));
    const auto res = al_sys_exec(al_list(
      comp,
      "--call",
      "xa-compile-air-m4b-elf-packed",
      "--aln-file-arg",
      tmp_src,
      "--out-elf",
      tmp_bin
    ), "");
    if (!(al_head(res) == int64_t{0})) {
      (void)(al_sys_exec(al_list("/bin/rm", "-f", "--", tmp_src, tmp_bin), ""));
      return al_cat("Regress: failed to build ", bin, ": ", al_head(al_tail(res)), al_nth(int64_t{2}, res));
    } else {
      const auto cm = al_sys_exec(al_list("/bin/chmod", "0755", tmp_bin), "");
      const auto ok_cm = (al_head(cm) == int64_t{0});
      const auto ok_s = al_if(al_truthy(ok_cm), [&]() { return xat_rg_rename_exact(tmp_src, all_dst); }, [&]() { return nullptr; });
      const auto ok_b = al_if(al_truthy(ok_s), [&]() { return xat_rg_rename_exact(tmp_bin, bin); }, [&]() { return nullptr; });
      if (al_truthy(ok_b)) {
        return "";
      } else {
        (void)(al_sys_exec(al_list("/bin/rm", "-f", "--", tmp_src, tmp_bin), ""));
        return al_cat("Regress: failed to install ", bin, " (exact rename refused or chmod failed)");
      }
    }
  }
}

/// Ensure build/alien-compiler-selftest exists and is fresh on Linux when the selected corpus uses it, recording its
/// resolved path under td/selftest_compiler so out-of-checkout regress runs pass SELFTEST_COMPILER to child fixtures.
// local
// effects: (!io !fs !exec !try)
[[nodiscard]] AlVal xat_rg_ensure_selftest(auto cfg, auto comp, auto specs, auto td) {
  const auto os = al_head(al_tail(al_sys_exec(al_list("uname", "-s"), "")));
  const auto env_r = al_sys_exec(al_list("printenv", "SELFTEST_COMPILER"), "");
  const auto override_ = al_if((al_head(env_r) == int64_t{0}), [&]() { return xat_rg_rstrip_nl(al_head(al_tail(env_r))); }, [&]() { return ""; });
  if (al_string_find(os, "Darwin", int64_t{0}) >= int64_t{0}) {
    return "";
  } else if (!al_truthy(xat_rg_specs_need_selftest_p(specs))) {
    return "";
  } else if (al_len(override_) > int64_t{0}) {
    (void)(al_write_file(xat_path_join(td, "selftest_compiler"), override_));
    return "";
  } else {
    const auto repo = xat_rg_repo_root(al_get(cfg, "dir"));
    const auto bin = xat_path_join(repo, "build/alien-compiler-selftest");
    const auto st_r = al_try([=]() -> AlVal {
      return al_sys_stat(bin);
    });
    const auto st = al_if(al_eq(al_at_c<0>(st_r), al_sym("ok")), [&]() { return al_at_c<1>(st_r); }, [&]() { return nullptr; });
    const auto exec_p = ((!al_is_null(st)) &&
      (!(al_truthy(al_nth(int64_t{3}, st)))) &&
      (!((al_nth(int64_t{2}, st) & int64_t{73}) == int64_t{0})));
    const auto bin_mt = al_if(al_truthy(exec_p), [&]() { return al_nth(int64_t{1}, st); }, [&]() { return int64_t{-1}; });
    const auto inputs = al_cons(comp, xat_rg_prefix_paths(repo, al_cons("src/xa_compiler_all.aln", xat_rg_selftest_modules())));
    const auto err = [&]() -> AlVal {
      if ((bin_mt > int64_t{0}) && al_truthy(xat_rg_inputs_older_p(inputs, bin_mt))) {
        return "";
      } else {
        const auto mk = al_sys_exec(al_list("/bin/sh", "-c", "command -v make"), "");
        const auto mk_bin = al_if((al_head(mk) == int64_t{0}), [&]() { return xat_rg_rstrip_nl(al_head(al_tail(mk))); }, [&]() { return ""; });
        if (al_len(mk_bin) > int64_t{0}) {
          const auto br = al_sys_exec(al_list(mk_bin, "-C", repo, "-s", "build/alien-compiler-selftest"), "");
          if (al_head(br) == int64_t{0}) {
            return "";
          } else {
            return al_cat("Regress: make -C ", repo, " -s build/alien-compiler-selftest failed: ", al_head(al_tail(br)), al_nth(int64_t{2}, br));
          }
        } else {
          return xat_rg_build_selftest_direct(repo, comp, bin);
        }
      }
    }();
    if (al_equal(err, "")) {
      (void)(al_write_file(xat_path_join(td, "selftest_compiler"), bin));
      return "";
    } else {
      return err;
    }
  }
}

/// Phase 23: run the `tests/regress/` corpus (sequentially or in parallel) across -O1, -O2, GC64K, eval and a64 modes.
// effects: (!io !fs !net !exec !actors !try)
[[nodiscard]] AlVal xat_run_regress(auto cfg, auto td) {
  const auto t0 = al_sys_time_ns();
  const auto comp = al_get(cfg, "compiler");
  const auto eval_bin = al_get(cfg, "eval");
  const auto jobs = al_get(cfg, "jobs");
  const auto prep = xat_rg_prepare(cfg, td);
  if (al_eq(al_at_c<0>(prep), al_sym("err"))) {
    return al_at_c<1>(prep);
  } else {
    const auto units = al_at_c<2>(prep);
    const auto qemu = al_at_c<3>(prep);
    const auto nu = xat_list_len(units);
    const auto res_map = [&]() -> AlVal {
      if (nu == int64_t{0}) {
        return AlMap{};
      } else if (jobs <= int64_t{1}) {
        const auto dm = xat_dm_start(comp, td, "rg0");
        return xat_rg_serial_loop(units, dm, comp, eval_bin, qemu, td, AlMap{});
      } else {
        const auto nw = al_if((jobs < nu), [&]() { return jobs; }, [&]() { return nu; });
        const auto pids = xat_rg_spawn_workers(al_self(), comp, eval_bin, qemu, td, nw, nullptr);
        const auto [rem, pend, active] = xat_rg_dispatch_init(pids, units, int64_t{0}, AlMap{});
        return xat_rg_pool_loop(rem, pend, nw, AlMap{}, active);
      }
    }();
    return xat_rg_aggregate(prep, res_map, td, t0);
  }
}

/// Construct the default test-runner configuration map (paths, jobs=16, all 24 phases).
[[nodiscard]] AlVal xat_default_cfg() {
  const auto m = AlMap{};
  const auto m_2 = al_put(m, "dir", "src");
  const auto m_3 = al_put(m_2, "compiler", "build/alien-compiler");
  const auto m_4 = al_put(m_3, "eval", "build/alien-eval");
  const auto m_5 = al_put(m_4, "linker", "build/alien-link");
  const auto m_6 = al_put(m_5, "cli", "build/alien");
  const auto m_7 = al_put(m_6, "regress-dir", "tests/regress");
  const auto m_8 = al_put(m_7, "only", int64_t{-1});
  const auto m_9 = al_put(m_8, "jobs", int64_t{16});
  const auto m_10 = al_put(m_9, "skip-bootstrap", nullptr);
  const auto m_11 = al_put(m_10, "phases", nullptr);
  const auto m_12 = al_put(m_11, "worker", nullptr);
  const auto m_13 = al_put(m_12, "skip-out", "");
  const auto m_14 = al_put(m_13, "summary-out", "");
  const auto m_15 = al_put(m_14, "work-dir", "");
  return m_15;
}

